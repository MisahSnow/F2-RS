#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <limits>

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#include "RustUiPaths.inc"
#undef UI_ENTRY

DECLARE_REX_FUNC(StringInsert_82BA8850);
DECLARE_REX_FUNC(ProcessAndCompareAndProcess_82BA8AC8);
DECLARE_REX_FUNC(EraseByteFromBuffer_82BA8938);
DECLARE_REX_FUNC(MemMove_SdkRuntime_82CAA2E0);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);

namespace {

struct PathSearch {
  uint32_t data;
  int32_t separator, last_decrement, compared;
  uint8_t backslash_scan_byte, final_scan_byte;
  bool nonempty, found_backslash;
};
struct ExtensionSlice { uint32_t data, length, skip, count; };

extern "C" {
PathSearch fable2_ui_path_separator(uint8_t*, uint32_t, bool);
void fable2_ui_init_pool_string(uint8_t*, uint32_t, bool);
ExtensionSlice fable2_ui_slice_extension(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_terminate_pool_string(uint8_t*, uint32_t, uint32_t);
}

struct PathCall : fable2::ui::GuestFrame {
  void SetSearchState(const PathSearch& search, bool extension) const {
    if (search.last_decrement != std::numeric_limits<int32_t>::min()) {
      ctx.xer.ca = search.last_decrement >= 0;
      ctx.cr0.compare<int32_t>(search.last_decrement, 0, ctx.xer);
    }
    if (!extension || search.nonempty) ctx.cr6.compare<int32_t>(search.compared, 0, ctx.xer);
    if (search.nonempty) {
      if (extension) {
        ctx.r10.u64 = search.data;
        ctx.r9.u64 = search.final_scan_byte;
      } else {
        ctx.r8.u64 = search.backslash_scan_byte;
        ctx.r9.u64 = search.found_backslash ? search.data : search.final_scan_byte;
      }
    }
  }

  void StartString(uint64_t output, uint32_t resume) const {
    fable2_ui_init_pool_string(base, static_cast<uint32_t>(output), false);
    ctx.r5.s64 = -1;
    ctx.r4.s64 = -2113929216 + 3224;
    ctx.r3.u64 = output;
    Call(StringInsert_82BA8850, resume);
  }

  void FileName() const {
    Enter(__savegprlr_29, 0x82BAA240, 112);
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    const auto search = fable2_ui_path_separator(base, ctx.r29.u32, false);
    SetSearchState(search, false);
    ctx.r31.s64 = search.separator;
    ctx.r11.u64 = 0;
    ctx.r10.s64 = -2113929216;
    StartString(ctx.r30.u64, 0x82BAA2D4);
    ctx.cr6.compare<int32_t>(ctx.r31.s32, -1, ctx.xer);
    ctx.r3.u64 = ctx.r30.u64;
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r29.u64;
      Call(ProcessAndCompareAndProcess_82BA8AC8, 0x82BAA2E8);
      ctx.r5.u64 = ctx.r31.u64 + 1;
      ctx.r4.u64 = 0;
      ctx.r3.u64 = ctx.r30.u64;
      Call(EraseByteFromBuffer_82BA8938, 0x82BAA2F8);
      ctx.r3.u64 = ctx.r30.u64;
    }
    Leave(__restgprlr_29, 112);
  }

  void Extension() const {
    Enter(__savegprlr_28, 0x82BAA318, 128);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    const auto search = fable2_ui_path_separator(base, ctx.r28.u32, true);
    SetSearchState(search, true);
    ctx.r30.s64 = search.separator;
    ctx.r29.u64 = 0;
    ctx.r11.s64 = -2113929216;
    StartString(ctx.r31.u64, 0x82BAA370);
    ctx.cr6.compare<int32_t>(ctx.r30.s32, -1, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r28.u64;
      Call(ProcessAndCompareAndProcess_82BA8AC8, 0x82BAA384);
      const auto slice = fable2_ui_slice_extension(base, ctx.r31.u32, ctx.r30.u32);
      ctx.r10.u64 = slice.length;
      ctx.cr6.compare<int32_t>(ctx.r30.s32 + 1, ctx.r10.s32, ctx.xer);
      ctx.r11.u64 = slice.skip;
      ctx.r30.u64 = slice.count;
      ctx.r3.u64 = slice.data;
      ctx.r4.u64 = ctx.r3.u64 + ctx.r11.u64;
      ctx.r5.u64 = ctx.r30.u64;
      Call(MemMove_SdkRuntime_82CAA2E0, 0x82BAA3B0);
      ctx.r9.u64 = fable2_ui_terminate_pool_string(base, ctx.r31.u32, ctx.r30.u32);
      ctx.r3.u64 = ctx.r31.u64;
    }
    Leave(__restgprlr_28, 128);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)   \
  extern "C" REX_FUNC(symbol) {                 \
    if (fable2::functrace::enabled()) {          \
      __imp__##symbol(ctx, base);               \
      return;                                  \
    }                                          \
    PathCall{{ctx, base}}.operation();          \
  }
#include "RustUiPaths.inc"
#undef UI_ENTRY

#endif
