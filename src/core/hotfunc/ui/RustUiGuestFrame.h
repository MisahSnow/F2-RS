#pragma once

namespace fable2::ui {

struct GuestFrame {
  PPCContext& ctx;
  uint8_t* base;

  void Frame(uint32_t bytes) const {
    const uint32_t stack = ctx.r1.u32 - bytes;
    REX_STORE_U32(stack, ctx.r1.u32);
    ctx.r1.u32 = stack;
  }

  void Enter(PPCFunc* save, uint32_t resume, uint32_t bytes) const {
    ctx.r12.u64 = ctx.lr;
    Call(save, resume);
    Frame(bytes);
  }

  void EnterInline(uint32_t bytes, bool save_r30) const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    if (save_r30) {
      REX_STORE_U64(ctx.r1.u32 - 24, ctx.r30.u64);
    }
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    Frame(bytes);
  }

  void LeaveInline(uint32_t bytes, bool save_r30) const {
    ctx.r1.u64 += bytes;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
    if (save_r30) {
      ctx.r30.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
    }
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void Leave(PPCFunc* restore, uint32_t bytes) const {
    ctx.r1.u64 += bytes;
    restore(ctx, base);
  }

  void Call(PPCFunc* function, uint32_t resume) const {
    ctx.lr = resume;
    function(ctx, base);
  }
};

}  // namespace fable2::ui
