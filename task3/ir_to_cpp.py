from dataclasses import dataclass
import json
from pathlib import Path
import re
import struct

import typer


TYPE = r"<2 x (?:float|i32)>|float|i(?:1|32|64)|ptr|void"
NAME = r"[\w.]+"
FUNCTION_HEADER = (
    rf"(define|declare) ((?:(?:internal|dso_local|fastcc) )*)"
    rf"({TYPE}) @({NAME})\(([^()]*)\)([^{{]*?)( \{{)?"
)
BINARY = {
    "add": "Add", "sub": "Sub", "and": "And", "or": "Or", "xor": "Xor",
    "shl": "Shl", "ashr": "AShr", "lshr": "LShr", "sdiv": "SDiv", "srem": "SRem",
    "fadd": "FAdd", "fsub": "FSub", "fmul": "FMul", "fdiv": "FDiv",
}
CAST = {"bitcast": "BitCast", "sitofp": "SIToFP", "fptoui": "FPToUI"}
LOWERED_INTRINSICS = {"llvm.fmuladd.f32", "llvm.fmuladd.v2f32", "llvm.fabs.f32"}
WRAP_FLAGS = {"nsw": "setHasNoSignedWrap", "nuw": "setHasNoUnsignedWrap"}
FUNCTION_ATTRIBUTES = {
    "mustprogress": "MustProgress", "nocallback": "NoCallback", "nofree": "NoFree",
    "noinline": "NoInline", "norecurse": "NoRecurse", "nosync": "NoSync",
    "nounwind": "NoUnwind", "speculatable": "Speculatable", "willreturn": "WillReturn",
}


def match(pattern, text):
    result = re.fullmatch(pattern, text)
    if not result:
        raise ValueError(f"unsupported syntax: {text}")
    return result.groups()


def operands(text):
    if not text:
        return []
    parts = []
    depth = start = 0
    for index, char in enumerate(text):
        if char in "<[":
            depth += 1
        elif char in ">]":
            depth -= 1
        elif char == "," and depth == 0:
            parts.append(text[start:index].strip())
            start = index + 1
        if depth < 0:
            raise ValueError(f"unbalanced operand list: {text}")
    if depth:
        raise ValueError(f"unbalanced operand list: {text}")
    return [*parts, text[start:].strip()]


def ir_type(ty):
    if not re.fullmatch(TYPE, ty):
        raise ValueError(f"unsupported LLVM type: {ty}")
    if ty.startswith("<2 x "):
        return f"FixedVectorType::get({ir_type(ty[5:-1])}, 2)"
    if ty == "ptr":
        return "B.getPtrTy()"
    if ty.startswith("i"):
        return f"B.getInt{ty[1:]}Ty()"
    return f"B.get{ty.capitalize()}Ty()"


def typed(text):
    return match(rf"({TYPE}) (.+)", text)


def cpp_name(prefix, name):
    if not re.fullmatch(r"[a-zA-Z0-9_]+", name):
        raise ValueError(f"unsupported LLVM name for C++ identifier: {name}")
    return prefix + name


def float_bits(token):
    if token.startswith("0x"):
        bits = int(token, 16)
        raw = bits.to_bytes(8, "big")
        if bits & 0x7FF0000000000000 == 0x7FF0000000000000:
            return ((bits >> 32) & 0x80000000) | 0x7F800000 | ((bits >> 29) & 0x7FFFFF)
        number = struct.unpack(">d", raw)[0]
    else:
        match(r"[-+]?\d+\.\d+(?:[eE][-+]?\d+)?", token)
        number = float(token)
    return int.from_bytes(struct.pack(">f", number), "big")


def constant(ty, token):
    if token == "poison":
        return f"PoisonValue::get({ir_type(ty)})"
    if ty.startswith("<2 x "):
        (elements,) = match(r"<(.+)>", token)
        lanes = [typed(element) for element in operands(elements)]
        if len(lanes) != 2 or any(lane_type != ty[5:-1] for lane_type, _ in lanes):
            raise ValueError(f"expected two {ty[5:-1]} lanes in vector constant: {token}")
        values = ", ".join(constant(*lane) for lane in lanes)
        return f"ConstantVector::get({{{values}}})"
    if ty == "float":
        return f"f32(0x{float_bits(token):08x})"
    if ty in {"i1", "i32", "i64"}:
        number = {"true": "1", "false": "0"}.get(token, token) if ty == "i1" else token
        match(r"-?\d+", number)
        width = int(ty[1:])
        if not -(1 << (width - 1)) <= int(number) < (1 << width):
            raise ValueError(f"integer out of range: {ty} {token}")
        return f"B.getInt{width}({int(number) % (1 << width)}{'ULL' if width == 64 else 'U'})"
    raise ValueError(f"unsupported constant: {ty} {token}")


@dataclass
class Function:
    name: str
    prefix: str
    result: str
    params: str
    suffix: str
    blocks: dict[str, list[tuple[int, str]]] | None


def read_module(text):
    settings, globals_, functions, attributes = {}, {}, {}, {}
    current = None
    for number, line in enumerate(text.splitlines(), 1):
        line = line.partition(";")[0].strip()
        if not line:
            continue
        try:
            if current is not None:
                if line == "}":
                    current = None
                elif line.endswith(":"):
                    (label,) = match(rf"({NAME}):", line)
                    block = current.blocks[label] = []
                else:
                    if not current.blocks:
                        entry = str(sum(bool(re.search(r" %\d+$", arg))
                                        for arg in operands(current.params)))
                        block = current.blocks[entry] = []
                    block.append((number, line))
            elif line.startswith(("define ", "declare ")):
                kind, prefix, result, name, params, suffix, opening = match(FUNCTION_HEADER, line)
                if (kind == "define") != bool(opening):
                    raise ValueError(f"invalid function header: {line}")
                blocks = {} if opening else None
                function = functions[name] = Function(name, prefix, result, params, suffix, blocks)
                if blocks is not None:
                    current = function
            elif line.startswith("@"):
                name, prefix, ty, init, alignment = match(
                    rf"@({NAME}) = ((?:dso_local )?(?:local_unnamed_addr )?)"
                    rf"global ({TYPE}) (.+), (align \d+)", line
                )
                globals_[name] = (prefix, ty, init, alignment)
            elif line.startswith("attributes "):
                group, flags = match(r"attributes #(\d+) = \{ (.*) \}", line)
                attributes[group] = flags
            elif not line.startswith("!"):
                key, value = match(r'(source_filename|target datalayout|target triple) = "([^"]+)"', line)
                settings[key] = value
        except ValueError as error:
            raise ValueError(f"line {number}: {error}") from None
    if current is not None:
        raise ValueError(f"unterminated function @{current.name}")
    return settings, globals_, functions, attributes


def split_instruction(line):
    dest, separator, expr = line.partition(" = ")
    return (dest, expr) if separator else (None, line)


def reachable_functions(functions):
    pending = ["app"]
    reachable = set()
    globals_used = set()
    while pending:
        name = pending.pop()
        if name in reachable:
            continue
        if name not in functions:
            raise ValueError(f"missing function @{name}")
        reachable.add(name)
        for block in (functions[name].blocks or {}).values():
            for _, line in block:
                _, expr = split_instruction(line)
                if expr.startswith(("call ", "tail call ")):
                    callee = re.search(rf"@({NAME})\(", expr)
                    if callee:
                        pending.append(callee[1])
                else:
                    globals_used.update(re.findall(rf"@({NAME})", expr))
    return reachable, globals_used


def function_attrs(name, suffix, groups):
    for flag in suffix.split():
        if flag in {"unnamed_addr", "local_unnamed_addr"}:
            scope = "Global" if flag == "unnamed_addr" else "Local"
            yield f"{name}->setUnnamedAddr(GlobalValue::UnnamedAddr::{scope});"
        elif flag.startswith("#") and flag[1:] in groups:
            group = flag[1:]
            for attr in re.findall(r'"[^"]+"="[^"]+"|memory\([^)]*\)|[^\s]+', groups[group]):
                if attr in FUNCTION_ATTRIBUTES:
                    yield f"{name}->addFnAttr(Attribute::{FUNCTION_ATTRIBUTES[attr]});"
                elif attr == "uwtable":
                    yield f"{name}->setUWTableKind(UWTableKind::Default);"
                elif attr == "memory(none)":
                    yield f"{name}->setMemoryEffects(MemoryEffects::none());"
                elif attr == "memory(read, argmem: none, inaccessiblemem: none)":
                    yield f"{name}->setMemoryEffects(MemoryEffects(IRMemLocation::Other, ModRefInfo::Ref));"
                elif re.fullmatch(r'"[^"]+"="[^"]+"', attr):
                    attr_name, attr_value = attr.split("=", 1)
                    yield f"{name}->addFnAttr({attr_name}, {attr_value});"
                else:
                    raise ValueError(f"unsupported function attribute: {attr}")
        else:
            raise ValueError(f"unsupported function suffix: {flag}")


def emit_body(function, symbols, groups):
    name = symbols[function.name]
    body = function.blocks
    blocks = {label: cpp_name("bb", label) for label in body}
    available = {}
    out = ["  {", f"    // @{function.name}"]
    for index, param in enumerate(operands(function.params)):
        _, argument = match(rf"({TYPE})(?: noundef)? %({NAME})", param)
        cpp = available[argument] = cpp_name("v", argument)
        out.append(f"    auto *{cpp} = {name}->getArg({index});")
    for cpp in blocks.values():
        out.append(f'    auto *{cpp} = BasicBlock::Create(C, "{cpp}", {name});')

    def value(ty, token):
        if token.startswith("%"):
            if token[1:] not in available:
                raise ValueError(f"unknown or forward SSA value: {token}")
            return available[token[1:]]
        if token.startswith("@"):
            if token[1:] not in symbols:
                raise ValueError(f"unknown global: {token}")
            return symbols[token[1:]]
        return constant(ty, token)

    def label(block_name):
        if block_name not in blocks:
            raise ValueError(f"unknown block: %{block_name}")
        return blocks[block_name]

    def branch_target(token):
        (block_name,) = match(rf"label %({NAME})", token)
        return label(block_name)

    def emit_call(expr, result, number):
        tail, cc, defined, _, callee, args, attr = match(
            rf"(tail )?call (fastcc )?(noundef )?({TYPE})(?: \(\.\.\.\))? "
            rf"@({NAME})\(([^()]*)\)(?: #(\d+))?", expr
        )
        params = [typed(part) for part in operands(args)]
        values = [value(ty, token.removeprefix("noundef ")) for ty, token in params]
        call = result or f"call{number}"
        if callee == "llvm.fabs.f32":
            (operand,) = values
            return [
                f"auto *{call}_bits = B.CreateBitCast({operand}, B.getInt32Ty());",
                f"auto *{call}_abs = B.CreateAnd({call}_bits, B.getInt32(0x7fffffff));",
                f"auto *{call} = B.CreateBitCast({call}_abs, B.getFloatTy());",
            ]
        if callee in LOWERED_INTRINSICS:
            lhs, rhs, addend = values
            return [
                f"auto *{call}_product = B.CreateFMul({lhs}, {rhs});",
                f"auto *{call} = B.CreateFAdd({call}_product, {addend});",
            ]
        if callee not in symbols:
            raise ValueError(f"unknown callee @{callee}")

        flags = []
        if tail:
            flags.append(f"{call}->setTailCallKind(CallInst::TCK_Tail);")
        if cc:
            flags.append(f"{call}->setCallingConv(CallingConv::Fast);")
        if defined:
            flags.append(f"{call}->addRetAttr(Attribute::NoUndef);")
        for index, (_, param) in enumerate(params):
            if param.startswith("noundef "):
                flags.append(f"{call}->addParamAttr({index}, Attribute::NoUndef);")
        if attr is not None:
            if groups.get(attr) != "nounwind":
                raise ValueError(f"unsupported call attribute group #{attr}")
            flags.append(f"{call}->setDoesNotThrow();")
        assignment = f"auto *{call} = " if result is not None or flags else ""
        return [f"{assignment}B.CreateCall({symbols[callee]}, {{{', '.join(values)}}});", *flags]

    phis = []
    for block, lines in body.items():
        declarations = []
        for number, source in lines:
            if " = phi " not in source:
                continue
            try:
                dest, ty, pairs = match(rf"%({NAME}) = phi ({TYPE}) (.+)", source)
                incoming = [match(rf"\[ (.+), %({NAME}) \]", pair) for pair in operands(pairs)]
                result = cpp_name("v", dest)
            except ValueError as error:
                raise ValueError(f"line {number} in @{function.name}: {error}") from None
            available[dest] = result
            phis.append((number, result, ty, incoming))
            declarations.append(f"    auto *{result} = B.CreatePHI({ir_type(ty)}, {len(incoming)});")
        if declarations:
            out.extend([f"    B.SetInsertPoint({blocks[block]});", *declarations])

    for block, lines in body.items():
        out.append(f"\n    B.SetInsertPoint({blocks[block]});")
        for number, source in lines:
            if " = phi " in source:
                continue
            try:
                line = re.sub(r", !(?:tbaa|llvm\.loop) !\d+", "", source)
                dest, expr = split_instruction(line)
                if dest is not None:
                    (dest,) = match(rf"%({NAME})", dest)
                opcode, _, args = expr.partition(" ")
                result = cpp_name("v", dest) if dest is not None else None
                statements = None
                emit_flags = []
                if opcode in BINARY:
                    flags, ty, args = match(rf"((?:(?:nuw|nsw) )*)({TYPE}) (.+)", args)
                    lhs, rhs = [value(ty, part) for part in operands(args)]
                    cpp = f"CreateBinOp(Instruction::{BINARY[opcode]}, {lhs}, {rhs})"
                    emit_flags = [
                        f"cast<Instruction>({result})->{WRAP_FLAGS[flag]}();" for flag in flags.split()
                    ]
                elif opcode in CAST:
                    origin, target = args.split(" to ")
                    cpp = f"Create{CAST[opcode]}({value(*typed(origin))}, {ir_type(target)})"
                elif opcode in {"icmp", "fcmp"}:
                    pred, args = args.split(" ", 1)
                    ty, args = typed(args)
                    lhs, rhs = [value(ty, part) for part in operands(args)]
                    kind = opcode.upper()
                    predicates = {"eq", "ne", "sgt", "slt"} if opcode == "icmp" else {"olt", "ogt", "ult"}
                    if pred not in predicates:
                        raise ValueError(f"unsupported {opcode} predicate: {pred}")
                    cpp = f"Create{opcode[0].upper()}Cmp(CmpInst::{kind}_{pred.upper()}, {lhs}, {rhs})"
                elif opcode == "load":
                    ty, address, alignment = operands(args)
                    cpp = f"CreateAlignedLoad({ir_type(ty)}, {value(*typed(address))}, {align(alignment)})"
                elif opcode == "store":
                    data, address, alignment = operands(args)
                    cpp = f"CreateAlignedStore({value(*typed(data))}, {value(*typed(address))}, {align(alignment)})"
                elif opcode == "br":
                    targets = operands(args)
                    if len(targets) == 1:
                        cpp = f"CreateBr({branch_target(targets[0])})"
                    else:
                        condition, yes, no = targets
                        cpp = f"CreateCondBr({value(*typed(condition))}, {branch_target(yes)}, {branch_target(no)})"
                elif opcode == "ret":
                    cpp = "CreateRetVoid()" if args == "void" else f"CreateRet({value(*typed(args))})"
                elif opcode == "fneg":
                    cpp = f"CreateFNeg({value(*typed(args))})"
                elif opcode in {"select", "insertelement", "extractelement", "shufflevector"}:
                    builder = {"select": "Select", "insertelement": "InsertElement",
                               "extractelement": "ExtractElement", "shufflevector": "ShuffleVector"}
                    values = ", ".join(value(*typed(part)) for part in operands(args))
                    cpp = f"Create{builder[opcode]}({values})"
                elif opcode in {"call", "tail"}:
                    statements = emit_call(expr, result, number)
                else:
                    raise ValueError(f"unsupported instruction: {opcode}")

                if statements is None:
                    assignment = f"auto *{result} = " if result is not None else ""
                    statements = [f"{assignment}B.{cpp};", *emit_flags]
                out.extend(f"    {statement}" for statement in statements)
                if dest is not None:
                    available[dest] = result
            except (ValueError, KeyError) as error:
                raise ValueError(f"line {number} in @{function.name}: {error}\n  {source}") from None

    if phis:
        out.append("\n    // Bind PHI operands after all definitions and loop backedges exist.")
    for number, result, ty, incoming in phis:
        try:
            for token, predecessor in incoming:
                out.append(f"    {result}->addIncoming({value(ty, token)}, {label(predecessor)});")
        except ValueError as error:
            raise ValueError(f"line {number} in @{function.name}: {error}") from None
    return [*out, "  }", ""]


def align(text):
    (amount,) = match(r"align (\d+)", text)
    return f"Align({amount})"


def generate(text):
    settings, globals_, functions, groups = read_module(text)
    reachable, globals_used = reachable_functions(functions)
    if functions["app"].blocks is None or functions["app"].result != "void" or functions["app"].params:
        raise ValueError("expected defined void @app()")
    kept = [
        function for name, function in functions.items()
        if name in reachable and name not in LOWERED_INTRINSICS
    ]
    for function in kept:
        if function.blocks is None and function.name not in {"simPutPixel", "simFlush"}:
            raise ValueError(f"unsupported external function @{function.name}")
    symbols = {function.name: cpp_name("fn_", function.name) for function in kept}

    out = [
        '#include "llvm/IR/IRBuilder.h"',
        '#include "llvm/IR/Module.h"',
        '#include "llvm/IR/NoFolder.h"',
        '#include "llvm/Support/ModRef.h"',
        "#include <cstdint>",
        "#include <memory>",
        "",
        "using namespace llvm;",
        "",
        "std::unique_ptr<Module> buildAppModule(LLVMContext &C) {",
        '  auto M = std::make_unique<Module>("raytracing.irgen", C);',
    ]
    for key, setter in (("source_filename", "SourceFileName"), ("target datalayout", "DataLayout"),
                        ("target triple", "TargetTriple")):
        if key in settings:
            out.append(f"  M->set{setter}({json.dumps(settings[key])});")
    out.extend([
        "  IRBuilder<NoFolder> B(C);",
        "  auto f32 = [&C](uint32_t bits) {",
        "    return ConstantFP::get(C, APFloat(APFloat::IEEEsingle(), APInt(32, bits)));",
        "  };",
        "",
    ])
    for name, (prefix, ty, init, alignment) in globals_.items():
        if name in globals_used:
            cpp = symbols[name] = cpp_name("g_", name)
            out.append(f"  auto *{cpp} = new GlobalVariable(*M, {ir_type(ty)}, false,")
            out.append(f'      GlobalValue::ExternalLinkage, {constant(ty, init)}, "{name}");')
            out.append(f"  {cpp}->setAlignment({align(alignment)});")
            if "dso_local " in prefix:
                out.append(f"  {cpp}->setDSOLocal(true);")
            if "local_unnamed_addr " in prefix:
                out.append(f"  {cpp}->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);")
    out.append("")
    for function in kept:
        name = symbols[function.name]
        params = operands(function.params)
        variadic = params[-1:] == ["..."]
        if variadic:
            params.pop()
        param_types = [match(rf"({TYPE})( noundef)?(?: %{NAME})?", part) for part in params]
        types = ", ".join(ir_type(ty) for ty, _ in param_types)
        linkage = "Internal" if "internal " in function.prefix else "External"
        out.append(f"  auto *{name} = Function::Create(")
        out.append(f"      FunctionType::get({ir_type(function.result)}, {{{types}}}, {str(variadic).lower()}),")
        out.append(f'      GlobalValue::{linkage}Linkage, "{function.name}", *M);')
        if "dso_local " in function.prefix:
            out.append(f"  {name}->setDSOLocal(true);")
        if "fastcc " in function.prefix:
            out.append(f"  {name}->setCallingConv(CallingConv::Fast);")
        for index, (_, noundef) in enumerate(param_types):
            if noundef:
                out.append(f"  {name}->addParamAttr({index}, Attribute::NoUndef);")
        out.extend(f"  {statement}" for statement in function_attrs(name, function.suffix, groups))
    out.append("")
    for function in kept:
        if function.blocks is not None:
            out.extend(emit_body(function, symbols, groups))
    return "\n".join([*out, "  return M;", "}", ""])


def main(ir: Path) -> None:
    try:
        typer.echo(generate(ir.read_text(encoding="utf-8")), nl=False)
    except (OSError, ValueError, OverflowError) as error:
        typer.echo(f"{ir}: {error}", err=True)
        raise typer.Exit(1) from error


if __name__ == "__main__":
    typer.run(main)
