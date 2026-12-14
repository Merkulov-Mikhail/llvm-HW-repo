#include "llvm/ExecutionEngine/GenericValue.h"
#include "llvm/ExecutionEngine/Interpreter.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Verifier.h"
#include "llvm/Support/DynamicLibrary.h"
#include "llvm/Support/raw_ostream.h"

#include <memory>
#include <string>
#include <string_view>

extern "C" {
#include "sim.h"
}

std::unique_ptr<llvm::Module> buildAppModule(llvm::LLVMContext &context);

static llvm::GenericValue putPixel(llvm::FunctionType *,
                                   llvm::ArrayRef<llvm::GenericValue> args) {
  simPutPixel(static_cast<int>(args[0].IntVal.getSExtValue()),
              static_cast<int>(args[1].IntVal.getSExtValue()),
              static_cast<int>(args[2].IntVal.getSExtValue()));
  return {};
}

static llvm::GenericValue flush(llvm::FunctionType *,
                                llvm::ArrayRef<llvm::GenericValue>) {
  simFlush();
  return {};
}

int main(int argc, char **argv) {
  const bool emitIR = argc == 2 && std::string_view(argv[1]) == "--emit-ir";
  if (argc != 1 && !emitIR) {
    llvm::errs() << "Usage: " << argv[0] << " [--emit-ir]\n";
    return 1;
  }

  llvm::LLVMContext context;
  auto module = buildAppModule(context);
  if (llvm::verifyModule(*module, &llvm::errs()))
    return 1;
  if (emitIR) {
    module->print(llvm::outs(), nullptr);
    return 0;
  }

  auto *app = module->getFunction("app");
  std::string error;
  std::unique_ptr<llvm::ExecutionEngine> engine(
      llvm::EngineBuilder(std::move(module))
          .setEngineKind(llvm::EngineKind::Interpreter)
          .setErrorStr(&error)
          .create());
  if (!engine) {
    llvm::errs() << "Could not create LLVM Interpreter: " << error << '\n';
    return 1;
  }

  llvm::sys::DynamicLibrary::AddSymbol("lle_X_simPutPixel",
                                       reinterpret_cast<void *>(putPixel));
  llvm::sys::DynamicLibrary::AddSymbol("lle_X_simFlush",
                                       reinterpret_cast<void *>(flush));

  llvm::errs() << "ExecutionEngine: LLVM Interpreter\n";
  simInit();
  engine->runFunction(app, {});
  simExit();
}
