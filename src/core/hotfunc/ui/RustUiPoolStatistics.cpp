#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol) DECLARE_REX_FUNC(symbol);
#include "RustUiPoolStatistics.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);

namespace {

struct CounterMerge { uint64_t sum[16]; uint32_t before[4]; };
struct PoolPeaks {
  uint32_t scratch_offset, scratch_score, replacement_index, previous_score;
  bool has_source;
};
extern "C" {
CounterMerge fable2_ui_merge_pool_counters(uint8_t*, uint32_t, uint32_t);
PoolPeaks fable2_ui_select_pool_peaks(uint8_t*, uint32_t, uint32_t, uint32_t);
}

struct StatisticsCall : fable2::ui::GuestFrame {
  void MergeCounters() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_27, 0x82BAA838);
    const auto merged = fable2_ui_merge_pool_counters(base, ctx.r3.u32, ctx.r4.u32);
    ctx.r11.u64 = merged.sum[15];
    ctx.r10.u64 = merged.before[3];
    ctx.r9.u64 = merged.before[2];
    ctx.r8.u64 = merged.before[1];
    ctx.r7.u64 = merged.before[0];
    ctx.r6.u64 = merged.sum[11];
    ctx.r5.u64 = merged.sum[12];
    ctx.r4.u64 = merged.sum[13];
    ctx.r3.u64 = merged.sum[14];
    __restgprlr_27(ctx, base);
  }

  void SelectPeaks() const {
    EnterInline(96, false);
    ctx.r7.u64 = ctx.r5.u64;
    ctx.r5.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    const auto peaks = fable2_ui_select_pool_peaks(base, ctx.r3.u32, ctx.r4.u32, ctx.r7.u32);
    if (peaks.has_source) {
      ctx.r8.u64 = peaks.scratch_offset;
      ctx.r9.u64 = peaks.scratch_score;
      ctx.r10.u64 = peaks.replacement_index;
      ctx.r31.u64 = peaks.previous_score;
      ctx.r11.s64 = -2101673984;
      ctx.r6.s64 = ctx.r11.s64 - 21056;
      ctx.r5.u64 = 8;
      ctx.r4.u64 = 10;
      ctx.r3.u64 = ctx.r7.u64;
      ctx.cr6.compare<uint32_t>(512, 512, ctx.xer);
      Call(sub_82CA5868, 0x82BAADAC);
    }
    LeaveInline(96, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)       \
  extern "C" REX_FUNC(symbol) {                     \
    if (fable2::functrace::enabled()) {              \
      __imp__##symbol(ctx, base);                   \
      return;                                      \
    }                                              \
    StatisticsCall{{ctx, base}}.operation();       \
  }
#define UI_CALLEE(symbol)
#include "RustUiPoolStatistics.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
