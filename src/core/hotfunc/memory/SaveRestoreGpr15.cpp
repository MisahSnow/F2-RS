#include "fable_2_pch.h"

#if defined(__SSSE3__) && defined(__x86_64__) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)
#include "core/fable2_func_trace.h"
#include <cstddef>
#include <tmmintrin.h>

extern "C" void __imp____savegprlr_15(PPCContext&, uint8_t*);
extern "C" void __imp____restgprlr_15(PPCContext&, uint8_t*);

namespace {
static_assert(sizeof(PPCRegister) == 8);
static_assert(offsetof(PPCContext, r31) - offsetof(PPCContext, r15) == 16 * 8);

// Leave unusual stack addresses and page crossings to the original stores.
// An ordinary spill is 17 doublewords and the low word of the link register.
bool IsSingleStackPage(uint32_t stack) {
  return !(stack & 7) && ((stack - 144u) >> 12) == ((stack - 5u) >> 12);
}

void CopyGuestDoublewords(const uint8_t* source, uint8_t* dest) {
  const __m128i reverse = _mm_setr_epi8(7, 6, 5, 4, 3, 2, 1, 0,
                                         15, 14, 13, 12, 11, 10, 9, 8);
  for (size_t offset = 0; offset < 16 * 8; offset += 16) {
    const __m128i pair = _mm_loadu_si128(reinterpret_cast<const __m128i*>(source + offset));
    _mm_storeu_si128(reinterpret_cast<__m128i*>(dest + offset),
                     _mm_shuffle_epi8(pair, reverse));
  }
}
}  // namespace

extern "C" void __savegprlr_15(PPCContext& ctx, uint8_t* base) {
  const uint32_t stack = ctx.r1.u32;
  if (!IsSingleStackPage(stack) || fable2::functrace::enabled()) {
    __imp____savegprlr_15(ctx, base);
    return;
  }
  const auto* regs = reinterpret_cast<const uint8_t*>(&ctx) + offsetof(PPCContext, r15);
  CopyGuestDoublewords(regs, REX_RAW_ADDR(stack - 144));
  REX_STORE_U64(stack - 16, ctx.r31.u64);
  REX_STORE_U32(stack - 8, ctx.r12.u32);
}

extern "C" void __restgprlr_15(PPCContext& ctx, uint8_t* base) {
  const uint32_t stack = ctx.r1.u32;
  if (!IsSingleStackPage(stack) || fable2::functrace::enabled()) {
    __imp____restgprlr_15(ctx, base);
    return;
  }
  auto* regs = reinterpret_cast<uint8_t*>(&ctx) + offsetof(PPCContext, r15);
  CopyGuestDoublewords(REX_RAW_ADDR(stack - 144), regs);
  ctx.r31.u64 = REX_LOAD_U64(stack - 16);
  ctx.r12.u64 = REX_LOAD_U32(stack - 8);
  ctx.lr = ctx.r12.u64;
}
#endif
