#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/NoFolder.h"
#include "llvm/Support/ModRef.h"
#include <cstdint>
#include <memory>

using namespace llvm;

std::unique_ptr<Module> buildAppModule(LLVMContext &C) {
  auto M = std::make_unique<Module>("raytracing.irgen", C);
  M->setSourceFileName("raytracing.c");
  M->setDataLayout("e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128");
  M->setTargetTriple("x86_64-pc-linux-gnu");
  IRBuilder<NoFolder> B(C);
  auto f32 = [&C](uint32_t bits) {
    return ConstantFP::get(C, APFloat(APFloat::IEEEsingle(), APInt(32, bits)));
  };

  auto *g_light_orbit_radius = new GlobalVariable(*M, B.getFloatTy(), false,
      GlobalValue::ExternalLinkage, f32(0x40800000), "light_orbit_radius");
  g_light_orbit_radius->setAlignment(Align(4));
  g_light_orbit_radius->setDSOLocal(true);
  g_light_orbit_radius->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_light_orbit_height = new GlobalVariable(*M, B.getFloatTy(), false,
      GlobalValue::ExternalLinkage, f32(0x40000000), "light_orbit_height");
  g_light_orbit_height->setAlignment(Align(4));
  g_light_orbit_height->setDSOLocal(true);
  g_light_orbit_height->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_frames_per_rotation = new GlobalVariable(*M, B.getInt32Ty(), false,
      GlobalValue::ExternalLinkage, B.getInt32(60U), "frames_per_rotation");
  g_frames_per_rotation->setAlignment(Align(4));
  g_frames_per_rotation->setDSOLocal(true);
  g_frames_per_rotation->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_sphere_color_r = new GlobalVariable(*M, B.getInt32Ty(), false,
      GlobalValue::ExternalLinkage, B.getInt32(0U), "sphere_color_r");
  g_sphere_color_r->setAlignment(Align(4));
  g_sphere_color_r->setDSOLocal(true);
  g_sphere_color_r->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_sphere_color_g = new GlobalVariable(*M, B.getInt32Ty(), false,
      GlobalValue::ExternalLinkage, B.getInt32(240U), "sphere_color_g");
  g_sphere_color_g->setAlignment(Align(4));
  g_sphere_color_g->setDSOLocal(true);
  g_sphere_color_g->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_sphere_color_b = new GlobalVariable(*M, B.getInt32Ty(), false,
      GlobalValue::ExternalLinkage, B.getInt32(0U), "sphere_color_b");
  g_sphere_color_b->setAlignment(Align(4));
  g_sphere_color_b->setDSOLocal(true);
  g_sphere_color_b->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_sphere_alpha = new GlobalVariable(*M, B.getInt32Ty(), false,
      GlobalValue::ExternalLinkage, B.getInt32(255U), "sphere_alpha");
  g_sphere_alpha->setAlignment(Align(4));
  g_sphere_alpha->setDSOLocal(true);
  g_sphere_alpha->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_sphere_radius = new GlobalVariable(*M, B.getFloatTy(), false,
      GlobalValue::ExternalLinkage, f32(0x3f800000), "sphere_radius");
  g_sphere_radius->setAlignment(Align(4));
  g_sphere_radius->setDSOLocal(true);
  g_sphere_radius->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_sphere_x = new GlobalVariable(*M, B.getFloatTy(), false,
      GlobalValue::ExternalLinkage, f32(0x00000000), "sphere_x");
  g_sphere_x->setAlignment(Align(4));
  g_sphere_x->setDSOLocal(true);
  g_sphere_x->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_sphere_y = new GlobalVariable(*M, B.getFloatTy(), false,
      GlobalValue::ExternalLinkage, f32(0x00000000), "sphere_y");
  g_sphere_y->setAlignment(Align(4));
  g_sphere_y->setDSOLocal(true);
  g_sphere_y->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_sphere_z = new GlobalVariable(*M, B.getFloatTy(), false,
      GlobalValue::ExternalLinkage, f32(0x40800000), "sphere_z");
  g_sphere_z->setAlignment(Align(4));
  g_sphere_z->setDSOLocal(true);
  g_sphere_z->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_camera_x = new GlobalVariable(*M, B.getFloatTy(), false,
      GlobalValue::ExternalLinkage, f32(0x00000000), "camera_x");
  g_camera_x->setAlignment(Align(4));
  g_camera_x->setDSOLocal(true);
  g_camera_x->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_camera_y = new GlobalVariable(*M, B.getFloatTy(), false,
      GlobalValue::ExternalLinkage, f32(0x00000000), "camera_y");
  g_camera_y->setAlignment(Align(4));
  g_camera_y->setDSOLocal(true);
  g_camera_y->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_camera_z = new GlobalVariable(*M, B.getFloatTy(), false,
      GlobalValue::ExternalLinkage, f32(0x00000000), "camera_z");
  g_camera_z->setAlignment(Align(4));
  g_camera_z->setDSOLocal(true);
  g_camera_z->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_light_x = new GlobalVariable(*M, B.getFloatTy(), false,
      GlobalValue::ExternalLinkage, f32(0x00000000), "light_x");
  g_light_x->setAlignment(Align(4));
  g_light_x->setDSOLocal(true);
  g_light_x->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_light_y = new GlobalVariable(*M, B.getFloatTy(), false,
      GlobalValue::ExternalLinkage, f32(0x00000000), "light_y");
  g_light_y->setAlignment(Align(4));
  g_light_y->setDSOLocal(true);
  g_light_y->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  auto *g_light_z = new GlobalVariable(*M, B.getFloatTy(), false,
      GlobalValue::ExternalLinkage, f32(0x00000000), "light_z");
  g_light_z->setAlignment(Align(4));
  g_light_z->setDSOLocal(true);
  g_light_z->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);

  auto *fn_trace = Function::Create(
      FunctionType::get(B.getInt32Ty(), {B.getFloatTy(), B.getFloatTy(), B.getFloatTy()}, false),
      GlobalValue::ExternalLinkage, "trace", *M);
  fn_trace->setDSOLocal(true);
  fn_trace->addParamAttr(0, Attribute::NoUndef);
  fn_trace->addParamAttr(1, Attribute::NoUndef);
  fn_trace->addParamAttr(2, Attribute::NoUndef);
  fn_trace->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  fn_trace->addFnAttr(Attribute::MustProgress);
  fn_trace->addFnAttr(Attribute::NoFree);
  fn_trace->addFnAttr(Attribute::NoRecurse);
  fn_trace->addFnAttr(Attribute::NoSync);
  fn_trace->addFnAttr(Attribute::NoUnwind);
  fn_trace->addFnAttr(Attribute::WillReturn);
  fn_trace->setMemoryEffects(MemoryEffects(IRMemLocation::Other, ModRefInfo::Ref));
  fn_trace->setUWTableKind(UWTableKind::Default);
  fn_trace->addFnAttr("min-legal-vector-width", "0");
  fn_trace->addFnAttr("no-trapping-math", "true");
  fn_trace->addFnAttr("stack-protector-buffer-size", "8");
  fn_trace->addFnAttr("target-cpu", "x86-64");
  fn_trace->addFnAttr("target-features", "+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87");
  fn_trace->addFnAttr("tune-cpu", "generic");
  auto *fn_simPutPixel = Function::Create(
      FunctionType::get(B.getVoidTy(), {B.getInt32Ty(), B.getInt32Ty(), B.getInt32Ty()}, false),
      GlobalValue::ExternalLinkage, "simPutPixel", *M);
  fn_simPutPixel->addParamAttr(0, Attribute::NoUndef);
  fn_simPutPixel->addParamAttr(1, Attribute::NoUndef);
  fn_simPutPixel->addParamAttr(2, Attribute::NoUndef);
  fn_simPutPixel->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  fn_simPutPixel->addFnAttr("no-trapping-math", "true");
  fn_simPutPixel->addFnAttr("stack-protector-buffer-size", "8");
  fn_simPutPixel->addFnAttr("target-cpu", "x86-64");
  fn_simPutPixel->addFnAttr("target-features", "+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87");
  fn_simPutPixel->addFnAttr("tune-cpu", "generic");
  auto *fn_app = Function::Create(
      FunctionType::get(B.getVoidTy(), {}, false),
      GlobalValue::ExternalLinkage, "app", *M);
  fn_app->setDSOLocal(true);
  fn_app->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  fn_app->addFnAttr(Attribute::NoUnwind);
  fn_app->setUWTableKind(UWTableKind::Default);
  fn_app->addFnAttr("min-legal-vector-width", "0");
  fn_app->addFnAttr("no-trapping-math", "true");
  fn_app->addFnAttr("stack-protector-buffer-size", "8");
  fn_app->addFnAttr("target-cpu", "x86-64");
  fn_app->addFnAttr("target-features", "+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87");
  fn_app->addFnAttr("tune-cpu", "generic");
  auto *fn_simFlush = Function::Create(
      FunctionType::get(B.getVoidTy(), {}, true),
      GlobalValue::ExternalLinkage, "simFlush", *M);
  fn_simFlush->setUnnamedAddr(GlobalValue::UnnamedAddr::Local);
  fn_simFlush->addFnAttr("no-trapping-math", "true");
  fn_simFlush->addFnAttr("stack-protector-buffer-size", "8");
  fn_simFlush->addFnAttr("target-cpu", "x86-64");
  fn_simFlush->addFnAttr("target-features", "+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87");
  fn_simFlush->addFnAttr("tune-cpu", "generic");
  auto *fn_cos_taylor = Function::Create(
      FunctionType::get(B.getFloatTy(), {B.getFloatTy()}, false),
      GlobalValue::InternalLinkage, "cos_taylor", *M);
  fn_cos_taylor->setCallingConv(CallingConv::Fast);
  fn_cos_taylor->addParamAttr(0, Attribute::NoUndef);
  fn_cos_taylor->setUnnamedAddr(GlobalValue::UnnamedAddr::Global);
  fn_cos_taylor->addFnAttr(Attribute::MustProgress);
  fn_cos_taylor->addFnAttr(Attribute::NoFree);
  fn_cos_taylor->addFnAttr(Attribute::NoInline);
  fn_cos_taylor->addFnAttr(Attribute::NoRecurse);
  fn_cos_taylor->addFnAttr(Attribute::NoSync);
  fn_cos_taylor->addFnAttr(Attribute::NoUnwind);
  fn_cos_taylor->addFnAttr(Attribute::WillReturn);
  fn_cos_taylor->setMemoryEffects(MemoryEffects::none());
  fn_cos_taylor->setUWTableKind(UWTableKind::Default);
  fn_cos_taylor->addFnAttr("min-legal-vector-width", "0");
  fn_cos_taylor->addFnAttr("no-trapping-math", "true");
  fn_cos_taylor->addFnAttr("stack-protector-buffer-size", "8");
  fn_cos_taylor->addFnAttr("target-cpu", "x86-64");
  fn_cos_taylor->addFnAttr("target-features", "+cmov,+cx8,+fxsr,+mmx,+sse,+sse2,+x87");
  fn_cos_taylor->addFnAttr("tune-cpu", "generic");

  {
    // @trace
    auto *v0 = fn_trace->getArg(0);
    auto *v1 = fn_trace->getArg(1);
    auto *v2 = fn_trace->getArg(2);
    auto *bb3 = BasicBlock::Create(C, "bb3", fn_trace);
    auto *bb30 = BasicBlock::Create(C, "bb30", fn_trace);
    auto *bb48 = BasicBlock::Create(C, "bb48", fn_trace);
    auto *bb52 = BasicBlock::Create(C, "bb52", fn_trace);
    auto *bb55 = BasicBlock::Create(C, "bb55", fn_trace);
    auto *bb130 = BasicBlock::Create(C, "bb130", fn_trace);
    B.SetInsertPoint(bb52);
    auto *v53 = B.CreatePHI(B.getFloatTy(), 2);
    B.SetInsertPoint(bb130);
    auto *v131 = B.CreatePHI(B.getInt32Ty(), 4);

    B.SetInsertPoint(bb3);
    auto *v4 = B.CreateAlignedLoad(B.getFloatTy(), g_camera_x, Align(4));
    auto *v5 = B.CreateAlignedLoad(B.getFloatTy(), g_sphere_x, Align(4));
    auto *v6 = B.CreateBinOp(Instruction::FSub, v4, v5);
    auto *v7 = B.CreateAlignedLoad(B.getFloatTy(), g_camera_y, Align(4));
    auto *v8 = B.CreateAlignedLoad(B.getFloatTy(), g_sphere_y, Align(4));
    auto *v9 = B.CreateBinOp(Instruction::FSub, v7, v8);
    auto *v10 = B.CreateAlignedLoad(B.getFloatTy(), g_camera_z, Align(4));
    auto *v11 = B.CreateAlignedLoad(B.getFloatTy(), g_sphere_z, Align(4));
    auto *v12 = B.CreateBinOp(Instruction::FSub, v10, v11);
    auto *v13 = B.CreateBinOp(Instruction::FMul, v1, v1);
    auto *v14_product = B.CreateFMul(v0, v0);
    auto *v14 = B.CreateFAdd(v14_product, v13);
    auto *v15_product = B.CreateFMul(v2, v2);
    auto *v15 = B.CreateFAdd(v15_product, v14);
    auto *v16 = B.CreateBinOp(Instruction::FMul, v9, v1);
    auto *v17_product = B.CreateFMul(v6, v0);
    auto *v17 = B.CreateFAdd(v17_product, v16);
    auto *v18_product = B.CreateFMul(v12, v2);
    auto *v18 = B.CreateFAdd(v18_product, v17);
    auto *v19 = B.CreateBinOp(Instruction::FMul, v18, f32(0x40000000));
    auto *v20 = B.CreateBinOp(Instruction::FMul, v9, v9);
    auto *v21_product = B.CreateFMul(v6, v6);
    auto *v21 = B.CreateFAdd(v21_product, v20);
    auto *v22_product = B.CreateFMul(v12, v12);
    auto *v22 = B.CreateFAdd(v22_product, v21);
    auto *v23 = B.CreateAlignedLoad(B.getFloatTy(), g_sphere_radius, Align(4));
    auto *v24 = B.CreateFNeg(v23);
    auto *v25_product = B.CreateFMul(v24, v23);
    auto *v25 = B.CreateFAdd(v25_product, v22);
    auto *v26 = B.CreateBinOp(Instruction::FMul, v15, f32(0xc0800000));
    auto *v27 = B.CreateBinOp(Instruction::FMul, v26, v25);
    auto *v28_product = B.CreateFMul(v19, v19);
    auto *v28 = B.CreateFAdd(v28_product, v27);
    auto *v29 = B.CreateFCmp(CmpInst::FCMP_OLT, v28, f32(0x00000000));
    B.CreateCondBr(v29, bb130, bb30);

    B.SetInsertPoint(bb30);
    auto *v31 = B.CreateBitCast(v28, B.getInt32Ty());
    auto *v32 = B.CreateBinOp(Instruction::AShr, v31, B.getInt32(1U));
    auto *v33 = B.CreateBinOp(Instruction::Sub, B.getInt32(1597463007U), v32);
    cast<Instruction>(v33)->setHasNoSignedWrap();
    auto *v34 = B.CreateBitCast(v33, B.getFloatTy());
    auto *v35 = B.CreateBinOp(Instruction::FMul, v28, f32(0xbf000000));
    auto *v36 = B.CreateBinOp(Instruction::FMul, v35, v34);
    auto *v37_product = B.CreateFMul(v36, v34);
    auto *v37 = B.CreateFAdd(v37_product, f32(0x3fc00000));
    auto *v38 = B.CreateBinOp(Instruction::FMul, v37, v34);
    auto *v39 = B.CreateBinOp(Instruction::FMul, v35, v38);
    auto *v40_product = B.CreateFMul(v39, v38);
    auto *v40 = B.CreateFAdd(v40_product, f32(0x3fc00000));
    auto *v41 = B.CreateBinOp(Instruction::FMul, v38, v40);
    auto *v42 = B.CreateBinOp(Instruction::FMul, v28, v41);
    auto *v43 = B.CreateFNeg(v19);
    auto *v44 = B.CreateBinOp(Instruction::FSub, v43, v42);
    auto *v45 = B.CreateBinOp(Instruction::FMul, v15, f32(0x40000000));
    auto *v46 = B.CreateBinOp(Instruction::FDiv, v44, v45);
    auto *v47 = B.CreateFCmp(CmpInst::FCMP_OGT, v46, f32(0x358637bd));
    B.CreateCondBr(v47, bb52, bb48);

    B.SetInsertPoint(bb48);
    auto *v49 = B.CreateBinOp(Instruction::FSub, v42, v19);
    auto *v50 = B.CreateBinOp(Instruction::FDiv, v49, v45);
    auto *v51 = B.CreateFCmp(CmpInst::FCMP_OGT, v50, f32(0x358637bd));
    B.CreateCondBr(v51, bb52, bb130);

    B.SetInsertPoint(bb52);
    auto *v54 = B.CreateFCmp(CmpInst::FCMP_ULT, v53, f32(0x7149f2ca));
    B.CreateCondBr(v54, bb55, bb130);

    B.SetInsertPoint(bb55);
    auto *v56_product = B.CreateFMul(v53, v0);
    auto *v56 = B.CreateFAdd(v56_product, v4);
    auto *v57_product = B.CreateFMul(v53, v1);
    auto *v57 = B.CreateFAdd(v57_product, v7);
    auto *v58_product = B.CreateFMul(v53, v2);
    auto *v58 = B.CreateFAdd(v58_product, v10);
    auto *v59 = B.CreateAlignedLoad(B.getFloatTy(), g_light_x, Align(4));
    auto *v60 = B.CreateAlignedLoad(B.getFloatTy(), g_light_y, Align(4));
    auto *v61 = B.CreateAlignedLoad(B.getFloatTy(), g_light_z, Align(4));
    auto *v62 = B.CreateInsertElement(PoisonValue::get(FixedVectorType::get(B.getFloatTy(), 2)), v56, B.getInt64(0ULL));
    auto *v63 = B.CreateInsertElement(v62, v59, B.getInt64(1ULL));
    auto *v64 = B.CreateInsertElement(PoisonValue::get(FixedVectorType::get(B.getFloatTy(), 2)), v5, B.getInt64(0ULL));
    auto *v65 = B.CreateInsertElement(v64, v56, B.getInt64(1ULL));
    auto *v66 = B.CreateBinOp(Instruction::FSub, v63, v65);
    auto *v67 = B.CreateInsertElement(PoisonValue::get(FixedVectorType::get(B.getFloatTy(), 2)), v57, B.getInt64(0ULL));
    auto *v68 = B.CreateInsertElement(v67, v60, B.getInt64(1ULL));
    auto *v69 = B.CreateInsertElement(PoisonValue::get(FixedVectorType::get(B.getFloatTy(), 2)), v8, B.getInt64(0ULL));
    auto *v70 = B.CreateInsertElement(v69, v57, B.getInt64(1ULL));
    auto *v71 = B.CreateBinOp(Instruction::FSub, v68, v70);
    auto *v72 = B.CreateInsertElement(PoisonValue::get(FixedVectorType::get(B.getFloatTy(), 2)), v58, B.getInt64(0ULL));
    auto *v73 = B.CreateInsertElement(v72, v61, B.getInt64(1ULL));
    auto *v74 = B.CreateInsertElement(PoisonValue::get(FixedVectorType::get(B.getFloatTy(), 2)), v11, B.getInt64(0ULL));
    auto *v75 = B.CreateInsertElement(v74, v58, B.getInt64(1ULL));
    auto *v76 = B.CreateBinOp(Instruction::FSub, v73, v75);
    auto *v77 = B.CreateBinOp(Instruction::FMul, v71, v71);
    auto *v78_product = B.CreateFMul(v66, v66);
    auto *v78 = B.CreateFAdd(v78_product, v77);
    auto *v79_product = B.CreateFMul(v76, v76);
    auto *v79 = B.CreateFAdd(v79_product, v78);
    auto *v80 = B.CreateBitCast(v79, FixedVectorType::get(B.getInt32Ty(), 2));
    auto *v81 = B.CreateBinOp(Instruction::AShr, v80, ConstantVector::get({B.getInt32(1U), B.getInt32(1U)}));
    auto *v82 = B.CreateBinOp(Instruction::Sub, ConstantVector::get({B.getInt32(1597463007U), B.getInt32(1597463007U)}), v81);
    cast<Instruction>(v82)->setHasNoSignedWrap();
    auto *v83 = B.CreateBitCast(v82, FixedVectorType::get(B.getFloatTy(), 2));
    auto *v84 = B.CreateBinOp(Instruction::FMul, v79, ConstantVector::get({f32(0xbf000000), f32(0xbf000000)}));
    auto *v85 = B.CreateBinOp(Instruction::FMul, v84, v83);
    auto *v86_product = B.CreateFMul(v85, v83);
    auto *v86 = B.CreateFAdd(v86_product, ConstantVector::get({f32(0x3fc00000), f32(0x3fc00000)}));
    auto *v87 = B.CreateBinOp(Instruction::FMul, v86, v83);
    auto *v88 = B.CreateBinOp(Instruction::FMul, v84, v87);
    auto *v89_product = B.CreateFMul(v88, v87);
    auto *v89 = B.CreateFAdd(v89_product, ConstantVector::get({f32(0x3fc00000), f32(0x3fc00000)}));
    auto *v90 = B.CreateBinOp(Instruction::FMul, v87, v89);
    auto *v91 = B.CreateBinOp(Instruction::FMul, v79, v90);
    auto *v92 = B.CreateExtractElement(v91, B.getInt64(0ULL));
    auto *v93 = B.CreateExtractElement(v66, B.getInt64(0ULL));
    auto *v94 = B.CreateBinOp(Instruction::FDiv, v93, v92);
    auto *v95 = B.CreateExtractElement(v76, B.getInt64(0ULL));
    auto *v96 = B.CreateBinOp(Instruction::FDiv, v95, v92);
    auto *v97 = B.CreateExtractElement(v91, B.getInt64(1ULL));
    auto *v98 = B.CreateExtractElement(v66, B.getInt64(1ULL));
    auto *v99 = B.CreateBinOp(Instruction::FDiv, v98, v97);
    auto *v100 = B.CreateBinOp(Instruction::FDiv, v71, v91);
    auto *v101 = B.CreateExtractElement(v76, B.getInt64(1ULL));
    auto *v102 = B.CreateBinOp(Instruction::FDiv, v101, v97);
    auto *v103 = B.CreateShuffleVector(v100, PoisonValue::get(FixedVectorType::get(B.getFloatTy(), 2)), ConstantVector::get({B.getInt32(1U), PoisonValue::get(B.getInt32Ty())}));
    auto *v104 = B.CreateBinOp(Instruction::FMul, v100, v103);
    auto *v105 = B.CreateExtractElement(v104, B.getInt64(0ULL));
    auto *v106_product = B.CreateFMul(v94, v99);
    auto *v106 = B.CreateFAdd(v106_product, v105);
    auto *v107_product = B.CreateFMul(v96, v102);
    auto *v107 = B.CreateFAdd(v107_product, v106);
    auto *v108 = B.CreateFCmp(CmpInst::FCMP_OLT, v107, f32(0x00000000));
    auto *v109 = B.CreateSelect(v108, f32(0x00000000), v107);
    auto *v110_product = B.CreateFMul(v109, f32(0x3f666666));
    auto *v110 = B.CreateFAdd(v110_product, f32(0x3dcccccd));
    auto *v111 = B.CreateAlignedLoad(B.getInt32Ty(), g_sphere_alpha, Align(4));
    auto *v112 = B.CreateBinOp(Instruction::Shl, v111, B.getInt32(24U));
    auto *v113 = B.CreateAlignedLoad(B.getInt32Ty(), g_sphere_color_r, Align(4));
    auto *v114 = B.CreateSIToFP(v113, B.getFloatTy());
    auto *v115 = B.CreateBinOp(Instruction::FMul, v110, v114);
    auto *v116 = B.CreateFPToUI(v115, B.getInt32Ty());
    auto *v117 = B.CreateBinOp(Instruction::Shl, v116, B.getInt32(16U));
    auto *v118 = B.CreateAlignedLoad(B.getInt32Ty(), g_sphere_color_g, Align(4));
    auto *v119 = B.CreateSIToFP(v118, B.getFloatTy());
    auto *v120 = B.CreateBinOp(Instruction::FMul, v110, v119);
    auto *v121 = B.CreateFPToUI(v120, B.getInt32Ty());
    auto *v122 = B.CreateBinOp(Instruction::Shl, v121, B.getInt32(8U));
    auto *v123 = B.CreateAlignedLoad(B.getInt32Ty(), g_sphere_color_b, Align(4));
    auto *v124 = B.CreateSIToFP(v123, B.getFloatTy());
    auto *v125 = B.CreateBinOp(Instruction::FMul, v110, v124);
    auto *v126 = B.CreateFPToUI(v125, B.getInt32Ty());
    auto *v127 = B.CreateBinOp(Instruction::Or, v112, v126);
    auto *v128 = B.CreateBinOp(Instruction::Or, v127, v117);
    auto *v129 = B.CreateBinOp(Instruction::Or, v128, v122);
    B.CreateBr(bb130);

    B.SetInsertPoint(bb130);
    B.CreateRet(v131);

    // Bind PHI operands after all definitions and loop backedges exist.
    v53->addIncoming(v46, bb30);
    v53->addIncoming(v50, bb48);
    v131->addIncoming(v129, bb55);
    v131->addIncoming(B.getInt32(4278190080U), bb52);
    v131->addIncoming(B.getInt32(4278190080U), bb3);
    v131->addIncoming(B.getInt32(4278190080U), bb48);
  }

  {
    // @app
    auto *bb0 = BasicBlock::Create(C, "bb0", fn_app);
    auto *bb2 = BasicBlock::Create(C, "bb2", fn_app);
    auto *bb6 = BasicBlock::Create(C, "bb6", fn_app);
    auto *bb9 = BasicBlock::Create(C, "bb9", fn_app);
    auto *bb10 = BasicBlock::Create(C, "bb10", fn_app);
    auto *bb14 = BasicBlock::Create(C, "bb14", fn_app);
    auto *bb32 = BasicBlock::Create(C, "bb32", fn_app);
    auto *bb39 = BasicBlock::Create(C, "bb39", fn_app);
    auto *bb42 = BasicBlock::Create(C, "bb42", fn_app);
    auto *bb69 = BasicBlock::Create(C, "bb69", fn_app);
    auto *bb80 = BasicBlock::Create(C, "bb80", fn_app);
    auto *bb82 = BasicBlock::Create(C, "bb82", fn_app);
    auto *bb84 = BasicBlock::Create(C, "bb84", fn_app);
    B.SetInsertPoint(bb2);
    auto *v3 = B.CreatePHI(B.getInt32Ty(), 2);
    auto *v4 = B.CreatePHI(B.getInt32Ty(), 2);
    B.SetInsertPoint(bb10);
    auto *v11 = B.CreatePHI(B.getInt32Ty(), 2);
    B.SetInsertPoint(bb14);
    auto *v15 = B.CreatePHI(B.getFloatTy(), 2);
    auto *v16 = B.CreatePHI(B.getInt32Ty(), 2);
    auto *v17 = B.CreatePHI(B.getInt32Ty(), 2);
    B.SetInsertPoint(bb32);
    auto *v33 = B.CreatePHI(B.getInt32Ty(), 2);
    B.SetInsertPoint(bb42);
    auto *v43 = B.CreatePHI(B.getInt32Ty(), 2);
    B.SetInsertPoint(bb84);
    auto *v85 = B.CreatePHI(B.getInt32Ty(), 2);

    B.SetInsertPoint(bb0);
    auto *v1 = B.CreateAlignedLoad(B.getInt32Ty(), g_frames_per_rotation, Align(4));
    B.CreateBr(bb2);

    B.SetInsertPoint(bb2);
    auto *v5 = B.CreateICmp(CmpInst::ICMP_SGT, v3, B.getInt32(0U));
    B.CreateCondBr(v5, bb6, bb10);

    B.SetInsertPoint(bb6);
    auto *v7 = B.CreateSIToFP(v4, B.getFloatTy());
    auto *v8 = B.CreateAlignedLoad(B.getFloatTy(), g_light_orbit_radius, Align(4));
    B.CreateBr(bb14);

    B.SetInsertPoint(bb9);
    B.CreateRetVoid();

    B.SetInsertPoint(bb10);
    auto *v12 = B.CreateBinOp(Instruction::And, v4, B.getInt32(1U));
    auto *v13 = B.CreateICmp(CmpInst::ICMP_EQ, v12, B.getInt32(0U));
    B.CreateCondBr(v13, bb82, bb80);

    B.SetInsertPoint(bb14);
    auto *v18 = B.CreateSIToFP(v17, B.getFloatTy());
    auto *v19 = B.CreateBinOp(Instruction::FMul, v18, f32(0x40c90fdb));
    auto *v20 = B.CreateSIToFP(v16, B.getFloatTy());
    auto *v21 = B.CreateBinOp(Instruction::FDiv, v19, v20);
    auto *v22 = B.CreateAlignedLoad(B.getFloatTy(), g_sphere_x, Align(4));
    auto *v23 = B.CreateCall(fn_cos_taylor, {v21});
    v23->setTailCallKind(CallInst::TCK_Tail);
    v23->setCallingConv(CallingConv::Fast);
    v23->addParamAttr(0, Attribute::NoUndef);
    auto *v24_product = B.CreateFMul(v15, v23);
    auto *v24 = B.CreateFAdd(v24_product, v22);
    B.CreateAlignedStore(v24, g_light_x, Align(4));
    auto *v25 = B.CreateAlignedLoad(B.getFloatTy(), g_sphere_y, Align(4));
    auto *v26 = B.CreateAlignedLoad(B.getFloatTy(), g_light_orbit_height, Align(4));
    auto *v27 = B.CreateBinOp(Instruction::FAdd, v25, v26);
    B.CreateAlignedStore(v27, g_light_y, Align(4));
    auto *v28 = B.CreateAlignedLoad(B.getFloatTy(), g_sphere_z, Align(4));
    auto *v29 = B.CreateBinOp(Instruction::FAdd, v21, f32(0xbfc90fdb));
    auto *v30 = B.CreateCall(fn_cos_taylor, {v29});
    v30->setTailCallKind(CallInst::TCK_Tail);
    v30->setCallingConv(CallingConv::Fast);
    v30->addParamAttr(0, Attribute::NoUndef);
    auto *v31_product = B.CreateFMul(v15, v30);
    auto *v31 = B.CreateFAdd(v31_product, v28);
    B.CreateAlignedStore(v31, g_light_z, Align(4));
    B.CreateBr(bb32);

    B.SetInsertPoint(bb32);
    auto *v34 = B.CreateSIToFP(v33, B.getFloatTy());
    auto *v35 = B.CreateBinOp(Instruction::FAdd, v34, f32(0x3f000000));
    auto *v36 = B.CreateBinOp(Instruction::FDiv, v35, f32(0x44400000));
    auto *v37 = B.CreateBinOp(Instruction::FSub, f32(0x3f000000), v36);
    auto *v38 = B.CreateBinOp(Instruction::FMul, v37, v37);
    B.CreateBr(bb42);

    B.SetInsertPoint(bb39);
    auto *v40 = B.CreateBinOp(Instruction::Add, v33, B.getInt32(1U));
    cast<Instruction>(v40)->setHasNoUnsignedWrap();
    cast<Instruction>(v40)->setHasNoSignedWrap();
    auto *v41 = B.CreateICmp(CmpInst::ICMP_EQ, v40, B.getInt32(768U));
    B.CreateCondBr(v41, bb69, bb32);

    B.SetInsertPoint(bb42);
    auto *v44 = B.CreateSIToFP(v43, B.getFloatTy());
    auto *v45 = B.CreateBinOp(Instruction::FAdd, v44, f32(0x3f000000));
    auto *v46 = B.CreateBinOp(Instruction::FDiv, v45, f32(0x44c00000));
    auto *v47 = B.CreateBinOp(Instruction::FAdd, v46, f32(0xbf000000));
    auto *v48 = B.CreateBinOp(Instruction::FMul, v47, f32(0x40000000));
    auto *v49_product = B.CreateFMul(v48, v48);
    auto *v49 = B.CreateFAdd(v49_product, v38);
    auto *v50 = B.CreateBinOp(Instruction::FAdd, v49, f32(0x3f800000));
    auto *v51 = B.CreateBitCast(v50, B.getInt32Ty());
    auto *v52 = B.CreateBinOp(Instruction::AShr, v51, B.getInt32(1U));
    auto *v53 = B.CreateBinOp(Instruction::Sub, B.getInt32(1597463007U), v52);
    cast<Instruction>(v53)->setHasNoSignedWrap();
    auto *v54 = B.CreateBitCast(v53, B.getFloatTy());
    auto *v55 = B.CreateBinOp(Instruction::FMul, v50, f32(0xbf000000));
    auto *v56 = B.CreateBinOp(Instruction::FMul, v55, v54);
    auto *v57_product = B.CreateFMul(v56, v54);
    auto *v57 = B.CreateFAdd(v57_product, f32(0x3fc00000));
    auto *v58 = B.CreateBinOp(Instruction::FMul, v57, v54);
    auto *v59 = B.CreateBinOp(Instruction::FMul, v55, v58);
    auto *v60_product = B.CreateFMul(v59, v58);
    auto *v60 = B.CreateFAdd(v60_product, f32(0x3fc00000));
    auto *v61 = B.CreateBinOp(Instruction::FMul, v58, v60);
    auto *v62 = B.CreateBinOp(Instruction::FMul, v50, v61);
    auto *v63 = B.CreateBinOp(Instruction::FDiv, v48, v62);
    auto *v64 = B.CreateBinOp(Instruction::FDiv, v37, v62);
    auto *v65 = B.CreateBinOp(Instruction::FDiv, f32(0x3f800000), v62);
    auto *v66 = B.CreateCall(fn_trace, {v63, v64, v65});
    v66->setTailCallKind(CallInst::TCK_Tail);
    v66->addParamAttr(0, Attribute::NoUndef);
    v66->addParamAttr(1, Attribute::NoUndef);
    v66->addParamAttr(2, Attribute::NoUndef);
    auto *call331 = B.CreateCall(fn_simPutPixel, {v43, v33, v66});
    call331->setTailCallKind(CallInst::TCK_Tail);
    call331->addParamAttr(0, Attribute::NoUndef);
    call331->addParamAttr(1, Attribute::NoUndef);
    call331->addParamAttr(2, Attribute::NoUndef);
    call331->setDoesNotThrow();
    auto *v67 = B.CreateBinOp(Instruction::Add, v43, B.getInt32(1U));
    cast<Instruction>(v67)->setHasNoUnsignedWrap();
    cast<Instruction>(v67)->setHasNoSignedWrap();
    auto *v68 = B.CreateICmp(CmpInst::ICMP_EQ, v67, B.getInt32(1536U));
    B.CreateCondBr(v68, bb39, bb42);

    B.SetInsertPoint(bb69);
    auto *call337 = B.CreateCall(fn_simFlush, {});
    call337->setTailCallKind(CallInst::TCK_Tail);
    call337->setDoesNotThrow();
    auto *v70 = B.CreateAlignedLoad(B.getInt32Ty(), g_sphere_color_b, Align(4));
    auto *v71 = B.CreateBinOp(Instruction::Add, v70, B.getInt32(3U));
    cast<Instruction>(v71)->setHasNoSignedWrap();
    auto *v72 = B.CreateBinOp(Instruction::SRem, v71, B.getInt32(255U));
    B.CreateAlignedStore(v72, g_sphere_color_b, Align(4));
    auto *v73 = B.CreateBinOp(Instruction::FMul, v21, v7);
    auto *v74 = B.CreateBinOp(Instruction::FAdd, v73, f32(0xbfc90fdb));
    auto *v75 = B.CreateCall(fn_cos_taylor, {v74});
    v75->setTailCallKind(CallInst::TCK_Tail);
    v75->setCallingConv(CallingConv::Fast);
    v75->addParamAttr(0, Attribute::NoUndef);
    auto *v76 = B.CreateBinOp(Instruction::FAdd, v75, f32(0x40800000));
    B.CreateAlignedStore(v76, g_light_orbit_radius, Align(4));
    auto *v77 = B.CreateBinOp(Instruction::Add, v17, B.getInt32(1U));
    cast<Instruction>(v77)->setHasNoUnsignedWrap();
    cast<Instruction>(v77)->setHasNoSignedWrap();
    auto *v78 = B.CreateAlignedLoad(B.getInt32Ty(), g_frames_per_rotation, Align(4));
    auto *v79 = B.CreateICmp(CmpInst::ICMP_SLT, v77, v78);
    B.CreateCondBr(v79, bb14, bb10);

    B.SetInsertPoint(bb80);
    auto *v81 = B.CreateBinOp(Instruction::SDiv, v11, B.getInt32(2U));
    B.CreateBr(bb84);

    B.SetInsertPoint(bb82);
    auto *v83 = B.CreateBinOp(Instruction::Shl, v11, B.getInt32(1U));
    cast<Instruction>(v83)->setHasNoSignedWrap();
    B.CreateBr(bb84);

    B.SetInsertPoint(bb84);
    B.CreateAlignedStore(v85, g_frames_per_rotation, Align(4));
    auto *v86 = B.CreateBinOp(Instruction::Add, v4, B.getInt32(1U));
    cast<Instruction>(v86)->setHasNoUnsignedWrap();
    cast<Instruction>(v86)->setHasNoSignedWrap();
    auto *v87 = B.CreateICmp(CmpInst::ICMP_EQ, v86, B.getInt32(100U));
    B.CreateCondBr(v87, bb9, bb2);

    // Bind PHI operands after all definitions and loop backedges exist.
    v3->addIncoming(v1, bb0);
    v3->addIncoming(v85, bb84);
    v4->addIncoming(B.getInt32(0U), bb0);
    v4->addIncoming(v86, bb84);
    v11->addIncoming(v3, bb2);
    v11->addIncoming(v78, bb69);
    v15->addIncoming(v8, bb6);
    v15->addIncoming(v76, bb69);
    v16->addIncoming(v3, bb6);
    v16->addIncoming(v78, bb69);
    v17->addIncoming(B.getInt32(0U), bb6);
    v17->addIncoming(v77, bb69);
    v33->addIncoming(B.getInt32(0U), bb14);
    v33->addIncoming(v40, bb39);
    v43->addIncoming(B.getInt32(0U), bb32);
    v43->addIncoming(v67, bb42);
    v85->addIncoming(v83, bb82);
    v85->addIncoming(v81, bb80);
  }

  {
    // @cos_taylor
    auto *v0 = fn_cos_taylor->getArg(0);
    auto *bb1 = BasicBlock::Create(C, "bb1", fn_cos_taylor);
    auto *bb9 = BasicBlock::Create(C, "bb9", fn_cos_taylor);
    auto *bb13 = BasicBlock::Create(C, "bb13", fn_cos_taylor);
    auto *bb23 = BasicBlock::Create(C, "bb23", fn_cos_taylor);
    auto *bb25 = BasicBlock::Create(C, "bb25", fn_cos_taylor);
    auto *bb28 = BasicBlock::Create(C, "bb28", fn_cos_taylor);
    auto *bb36 = BasicBlock::Create(C, "bb36", fn_cos_taylor);
    auto *bb40 = BasicBlock::Create(C, "bb40", fn_cos_taylor);
    auto *bb42 = BasicBlock::Create(C, "bb42", fn_cos_taylor);
    auto *bb56 = BasicBlock::Create(C, "bb56", fn_cos_taylor);
    B.SetInsertPoint(bb42);
    auto *v43 = B.CreatePHI(B.getFloatTy(), 5);
    B.SetInsertPoint(bb56);
    auto *v57 = B.CreatePHI(B.getFloatTy(), 3);

    B.SetInsertPoint(bb1);
    auto *v2 = B.CreateBinOp(Instruction::FAdd, v0, f32(0x40490fdb));
    auto *v3 = B.CreateBitCast(v2, B.getInt32Ty());
    auto *v4 = B.CreateBinOp(Instruction::And, v3, B.getInt32(8388607U));
    auto *v5 = B.CreateBinOp(Instruction::And, v3, B.getInt32(2139095040U));
    auto *v6 = B.CreateICmp(CmpInst::ICMP_NE, v5, B.getInt32(2139095040U));
    auto *v7 = B.CreateICmp(CmpInst::ICMP_EQ, v4, B.getInt32(0U));
    auto *v8 = B.CreateBinOp(Instruction::Or, v6, v7);
    B.CreateCondBr(v8, bb9, bb56);

    B.SetInsertPoint(bb9);
    auto *v10_bits = B.CreateBitCast(v2, B.getInt32Ty());
    auto *v10_abs = B.CreateAnd(v10_bits, B.getInt32(0x7fffffff));
    auto *v10 = B.CreateBitCast(v10_abs, B.getFloatTy());
    auto *v11 = B.CreateBitCast(v10, B.getInt32Ty());
    auto *v12 = B.CreateICmp(CmpInst::ICMP_EQ, v11, B.getInt32(0U));
    B.CreateCondBr(v12, bb56, bb13);

    B.SetInsertPoint(bb13);
    auto *v14 = B.CreateBinOp(Instruction::FDiv, v10, f32(0x40c90fdb));
    auto *v15 = B.CreateBitCast(v14, B.getInt32Ty());
    auto *v16 = B.CreateBinOp(Instruction::And, v15, B.getInt32(8388607U));
    auto *v17 = B.CreateBinOp(Instruction::And, v15, B.getInt32(2139095040U));
    auto *v18 = B.CreateICmp(CmpInst::ICMP_NE, v17, B.getInt32(2139095040U));
    auto *v19 = B.CreateICmp(CmpInst::ICMP_EQ, v16, B.getInt32(0U));
    auto *v20 = B.CreateBinOp(Instruction::Or, v18, v19);
    auto *v21 = B.CreateFCmp(CmpInst::FCMP_ULT, v14, f32(0x4b000000));
    auto *v22 = B.CreateBinOp(Instruction::And, v21, v20);
    B.CreateCondBr(v22, bb23, bb42);

    B.SetInsertPoint(bb23);
    auto *v24 = B.CreateFCmp(CmpInst::FCMP_OLT, v14, f32(0x3f800000));
    B.CreateCondBr(v24, bb25, bb28);

    B.SetInsertPoint(bb25);
    auto *v26 = B.CreateICmp(CmpInst::ICMP_SGT, v15, B.getInt32(4294967295U));
    auto *v27 = B.CreateSelect(v26, f32(0x00000000), f32(0xbf800000));
    B.CreateBr(bb42);

    B.SetInsertPoint(bb28);
    auto *v29 = B.CreateBinOp(Instruction::LShr, v15, B.getInt32(23U));
    auto *v30 = B.CreateBinOp(Instruction::And, v29, B.getInt32(255U));
    auto *v31 = B.CreateBinOp(Instruction::Sub, B.getInt32(150U), v30);
    cast<Instruction>(v31)->setHasNoSignedWrap();
    auto *v32 = B.CreateBinOp(Instruction::Shl, B.getInt32(4294967295U), v31);
    cast<Instruction>(v32)->setHasNoSignedWrap();
    auto *v33 = B.CreateBinOp(Instruction::Xor, v32, B.getInt32(4294967295U));
    auto *v34 = B.CreateBinOp(Instruction::And, v33, v15);
    auto *v35 = B.CreateICmp(CmpInst::ICMP_EQ, v34, B.getInt32(0U));
    B.CreateCondBr(v35, bb42, bb36);

    B.SetInsertPoint(bb36);
    auto *v37 = B.CreateICmp(CmpInst::ICMP_SGT, v15, B.getInt32(4294967295U));
    auto *v38 = B.CreateBinOp(Instruction::And, v32, v15);
    auto *v39 = B.CreateBitCast(v38, B.getFloatTy());
    B.CreateCondBr(v37, bb42, bb40);

    B.SetInsertPoint(bb40);
    auto *v41 = B.CreateBinOp(Instruction::FAdd, v39, f32(0xbf800000));
    B.CreateBr(bb42);

    B.SetInsertPoint(bb42);
    auto *v44 = B.CreateFNeg(v43);
    auto *v45_product = B.CreateFMul(v44, f32(0x40c90fdb));
    auto *v45 = B.CreateFAdd(v45_product, v10);
    auto *v46 = B.CreateFCmp(CmpInst::FCMP_OLT, v45, f32(0x00000000));
    auto *v47 = B.CreateBinOp(Instruction::FAdd, v45, f32(0x40c90fdb));
    auto *v48 = B.CreateSelect(v46, v47, v45);
    auto *v49 = B.CreateFCmp(CmpInst::FCMP_ULT, v48, f32(0x40c90fdb));
    auto *v50 = B.CreateBinOp(Instruction::FAdd, v48, f32(0xc0c90fdb));
    auto *v51 = B.CreateSelect(v49, v48, v50);
    auto *v52 = B.CreateFNeg(v51);
    auto *v53 = B.CreateICmp(CmpInst::ICMP_SLT, v3, B.getInt32(0U));
    auto *v54 = B.CreateSelect(v53, v52, v51);
    auto *v55 = B.CreateBinOp(Instruction::FAdd, v54, f32(0xc0490fdb));
    B.CreateBr(bb56);

    B.SetInsertPoint(bb56);
    auto *v58_bits = B.CreateBitCast(v57, B.getInt32Ty());
    auto *v58_abs = B.CreateAnd(v58_bits, B.getInt32(0x7fffffff));
    auto *v58 = B.CreateBitCast(v58_abs, B.getFloatTy());
    auto *v59 = B.CreateFCmp(CmpInst::FCMP_OGT, v58, f32(0x3fc90fdb));
    auto *v60 = B.CreateBinOp(Instruction::FSub, f32(0x40490fdb), v58);
    auto *v61 = B.CreateSelect(v59, v60, v58);
    auto *v62 = B.CreateFNeg(v61);
    auto *v63 = B.CreateBinOp(Instruction::FMul, v61, v62);
    auto *v64 = B.CreateBinOp(Instruction::FMul, v63, f32(0x3f000000));
    auto *v65 = B.CreateBinOp(Instruction::FAdd, v64, f32(0x3f800000));
    auto *v66 = B.CreateBinOp(Instruction::FDiv, v63, f32(0x41400000));
    auto *v67 = B.CreateBinOp(Instruction::FMul, v64, v66);
    auto *v68 = B.CreateBinOp(Instruction::FAdd, v65, v67);
    auto *v69 = B.CreateBinOp(Instruction::FDiv, v63, f32(0x41f00000));
    auto *v70 = B.CreateBinOp(Instruction::FMul, v67, v69);
    auto *v71 = B.CreateBinOp(Instruction::FAdd, v68, v70);
    auto *v72 = B.CreateBinOp(Instruction::FDiv, v63, f32(0x42600000));
    auto *v73 = B.CreateBinOp(Instruction::FMul, v70, v72);
    auto *v74 = B.CreateBinOp(Instruction::FAdd, v71, v73);
    auto *v75 = B.CreateBinOp(Instruction::FDiv, v63, f32(0x42b40000));
    auto *v76 = B.CreateBinOp(Instruction::FMul, v73, v75);
    auto *v77 = B.CreateBinOp(Instruction::FAdd, v74, v76);
    auto *v78 = B.CreateFNeg(v77);
    auto *v79 = B.CreateSelect(v59, v78, v77);
    B.CreateRet(v79);

    // Bind PHI operands after all definitions and loop backedges exist.
    v43->addIncoming(v27, bb25);
    v43->addIncoming(v14, bb13);
    v43->addIncoming(v41, bb40);
    v43->addIncoming(v14, bb28);
    v43->addIncoming(v39, bb36);
    v57->addIncoming(v55, bb42);
    v57->addIncoming(f32(0x7fc00000), bb1);
    v57->addIncoming(f32(0xc0490fdb), bb9);
  }

  return M;
}
