// The PowerPC SDK's register save and restore entry points for slots 27–31.
#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"

#include <cstddef>

namespace {

static_assert(sizeof(PPCRegister) == sizeof(uint64_t));

extern "C" void fable2_guest_save_gpr(const uint64_t*, uint64_t*, size_t, uint32_t);
extern "C" uint32_t fable2_guest_restore_gpr(const uint64_t*, uint64_t*, size_t);
extern "C" void fable2_guest_save_fpr(const uint64_t*, uint64_t*, size_t);
extern "C" void fable2_guest_restore_fpr(const uint64_t*, uint64_t*, size_t);

template <uint32_t Count, bool Link, bool Restore>
void RegisterStack(PPCContext& ctx, uint8_t* base, size_t register_offset,
                   PPCFunc* original) {
  const uint32_t end = Link ? ctx.r1.u32 - 8 : ctx.r12.u32;
  const uint32_t start = end - Count * 8;
  const uint32_t last = Link ? end + 3 : end - 1;
  // Keep the original instruction sequence for page crossings, unusual
  // alignments and function tracing.
  if ((end & 7) || (start >> 12) != (last >> 12) || fable2::functrace::enabled()) {
    original(ctx, base);
    return;
  }
  auto* stack = reinterpret_cast<uint64_t*>(REX_RAW_ADDR(start));
  auto* registers = reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(&ctx) +
                                                register_offset);
  if constexpr (Link && Restore) {
    ctx.r12.u64 = fable2_guest_restore_gpr(stack, registers, Count);
    ctx.lr = ctx.r12.u64;
  } else if constexpr (Link) {
    fable2_guest_save_gpr(registers, stack, Count, ctx.r12.u32);
  } else {
    ctx.fpscr.disableFlushMode();
    if constexpr (Restore) {
      fable2_guest_restore_fpr(stack, registers, Count);
    } else {
      fable2_guest_save_fpr(registers, stack, Count);
    }
  }
}

}  // namespace

// Each symbol is a distinct entry in the guest dispatch table. Entry N
// preserves N through 31, leaving the earlier registers alone.
#define FABLE2_REGISTER_STACK(N)                                                         \
  static_assert(offsetof(PPCContext, r31) - offsetof(PPCContext, r##N) == (31 - N) * 8); \
  static_assert(offsetof(PPCContext, f31) - offsetof(PPCContext, f##N) == (31 - N) * 8); \
  DECLARE_REX_FUNC(__savegprlr_##N);                                                     \
  DECLARE_REX_FUNC(__restgprlr_##N);                                                     \
  DECLARE_REX_FUNC(__savefpr_##N);                                                       \
  DECLARE_REX_FUNC(__restfpr_##N);                                                       \
  extern "C" REX_FUNC(__savegprlr_##N) {                                                 \
    RegisterStack<32 - N, true, false>(ctx, base, offsetof(PPCContext, r##N),             \
                                       __imp____savegprlr_##N);                         \
  }                                                                                     \
  extern "C" REX_FUNC(__restgprlr_##N) {                                                 \
    RegisterStack<32 - N, true, true>(ctx, base, offsetof(PPCContext, r##N),              \
                                      __imp____restgprlr_##N);                          \
  }                                                                                     \
  extern "C" REX_FUNC(__savefpr_##N) {                                                   \
    RegisterStack<32 - N, false, false>(ctx, base, offsetof(PPCContext, f##N),            \
                                        __imp____savefpr_##N);                          \
  }                                                                                     \
  extern "C" REX_FUNC(__restfpr_##N) {                                                   \
    RegisterStack<32 - N, false, true>(ctx, base, offsetof(PPCContext, f##N),             \
                                       __imp____restfpr_##N);                           \
  }

FABLE2_REGISTER_STACK(27)
FABLE2_REGISTER_STACK(28)
FABLE2_REGISTER_STACK(29)
FABLE2_REGISTER_STACK(30)
FABLE2_REGISTER_STACK(31)
#undef FABLE2_REGISTER_STACK

#endif
