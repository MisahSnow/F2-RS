#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_HOOK(address, symbol, replacement) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextElements.inc"
#undef UI_CALLEE
#undef UI_HOOK
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1042_82BFCB58);
DECLARE_REX_FUNC(ProcessAndVcallAndProcess10_82C0B768);
DECLARE_REX_FUNC(sub_82C09680);

namespace {

constexpr int64_t kTimerConstants = -2113273856;
constexpr int64_t kDrawConstants = -2113929216;

struct ChunkSpan {
  uint32_t start, end;
  uint64_t difference;
  int32_t chunks;
  bool carry;
};
struct SpanSize { int64_t bytes; uint32_t stride; };
struct StateCheck { uint64_t observed, expected, pending; uint32_t flag; };
struct LayoutSpan { uint64_t width, total; uint32_t low, high; };
struct PageOffset { ChunkSpan chunks; int64_t bytes_before_page; uint64_t relative; uint32_t stride, page; };
struct DrawRegion {
  uint64_t address, length, requested;
  int64_t row_offset;
  uint32_t byte_index, begin, end, page_base, limit;
};
struct DrawRecord { uint32_t layout_offset, start; };
struct DrawTimer { double value, threshold; uint32_t elapsed, limit; };
struct Snapshot { uint64_t pending, progress; uint32_t items, flag, interface; };
struct FieldChange { uint32_t previous; uint64_t current; };
struct ElementBound {
  uint32_t candidate, leaf, query, key, order;
  uint8_t sentinel;
  bool searched, read_order, carry;
};
struct DrawBudget { uint64_t end, remaining; uint32_t limit, count; };

extern "C" {
ChunkSpan fable2_ui_text_element_chunks(uint8_t*, uint32_t);
SpanSize fable2_ui_text_element_span_size(uint8_t*, uint32_t, int32_t);
StateCheck fable2_ui_text_element_check_state(uint8_t*, uint32_t, uint32_t);
LayoutSpan fable2_ui_text_element_layout_span(uint8_t*, uint32_t, uint64_t);
PageOffset fable2_ui_text_element_page(uint8_t*, uint32_t, uint32_t);
DrawRegion fable2_ui_text_element_region(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
DrawRecord fable2_ui_text_element_write_region(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
DrawTimer fable2_ui_text_element_draw_timer(uint8_t*, uint32_t, uint32_t, uint32_t);
Snapshot fable2_ui_text_element_snapshot(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_text_element_finish_snapshot(uint8_t*, uint32_t, uint32_t);
FieldChange fable2_ui_text_element_release(uint8_t*, uint32_t);
ElementBound fable2_ui_text_element_bound(uint8_t*, uint32_t, uint32_t, bool);
uint64_t fable2_ui_text_element_draw_argument(uint8_t, uint64_t);
DrawBudget fable2_ui_text_element_budget(uint8_t*, uint32_t);
void fable2_ui_text_element_finish_region(uint8_t*, uint32_t, uint8_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
double fable2_ui_expand_float(uint32_t);
}

struct TextElementCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t object, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, object, offset);
  }

  void Jump(uint32_t address) const {
    ctx.ctr.u64 = address;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Invoke(uint32_t object, uint32_t slot, uint32_t resume) const {
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, object, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    ctx.lr = resume;
    Jump(method.method);
  }

  void Query(uint32_t element, uint32_t stack, uint32_t slot, uint32_t resume) const {
    ctx.r3.u64 = Field(element, 16);
    ctx.r4.u64 = ctx.r1.u64 + stack;
    Invoke(ctx.r3.u32, slot, resume);
  }

  bool LoadSpan(uint32_t element, bool compare_count) const {
    const auto span = fable2_ui_text_element_chunks(base, element);
    ctx.r11.u64 = span.start;
    ctx.cr6.compare<uint32_t>(span.start, 0, ctx.xer);
    if (span.start != 0) {
      ctx.r10.u64 = span.end;
      ctx.r9.u64 = span.difference;
      ctx.xer.ca = span.carry;
      ctx.r11.s64 = span.chunks;
      if (compare_count) ctx.cr0.compare<int32_t>(span.chunks, 0, ctx.xer);
    }
    return span.start != 0 && span.chunks != 0;
  }

  void SpanSize() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    if (LoadSpan(ctx.r31.u32, true)) {
      Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C08E0C);
      LoadSpan(ctx.r31.u32, false);
      const auto span = fable2_ui_text_element_span_size(base, ctx.r3.u32, ctx.r11.s32);
      ctx.r10.u64 = span.stride;
      ctx.r3.s64 = span.bytes;
    } else {
      ctx.r3.u64 = 0;
    }
    LeaveInline(96, false);
  }

  void CheckState() const {
    EnterInline(160, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 172);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    bool complete = !ctx.cr6.eq;
    if (!complete) {
      ctx.r3.u64 = Field(ctx.r31.u32, 24);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r1.u64 + 80;
        Invoke(ctx.r3.u32, 4, 0x82C08E98);
        ctx.r9.u64 = Field(ctx.r1.u32, 88);
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
        complete = ctx.cr6.eq;
      }
    }
    if (!complete) {
      Query(ctx.r31.u32, 96, 56, 0x82C08EBC);
      const auto state = fable2_ui_text_element_check_state(base, ctx.r31.u32, ctx.r1.u32 + 96);
      ctx.r9.u64 = state.flag;
      ctx.cr6.compare<uint32_t>(state.flag, 0, ctx.xer);
      if (state.flag != 0) {
        ctx.cr6.compare<uint64_t>(state.pending, 0, ctx.xer);
        if (state.pending == 0) {
          ctx.r10.u64 = state.observed;
          ctx.r9.u64 = state.expected;
          ctx.cr6.compare<uint64_t>(state.observed, state.expected, ctx.xer);
          complete = ctx.cr6.eq;
        }
      }
      ctx.r11.u64 = complete;
    }
    ctx.r3.u64 = complete;
    LeaveInline(160, false);
  }

  void PrepareRegion() const {
    Enter(__savegprlr_28, 0x82C08F10, 160);
    ctx.r31.u64 = ctx.r3.u64;
    Query(ctx.r31.u32, 80, 56, 0x82C08F30);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess1333_82C08DC0, 0x82C08F38);
    const auto layout = fable2_ui_text_element_layout_span(base, ctx.r1.u32 + 80, ctx.r3.u64);
    ctx.r9.u64 = layout.high;
    ctx.r8.u64 = layout.low;
    ctx.r11.u64 = layout.width;
    ctx.r7.u64 = layout.total;
    ctx.cr0.compare<int32_t>(ctx.r7.s32, 0, ctx.xer);
    if (!ctx.cr0.eq && LoadSpan(ctx.r31.u32, true)) {
      ctx.r28.u64 = Field(ctx.r31.u32, 32);
      ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) PublishRegion();
    }
    Leave(__restgprlr_28, 160);
  }

  void PublishRegion() const {
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C08F78);
    const auto offset = fable2_ui_text_element_page(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r8.u64 = offset.stride;
    ctx.r10.u64 = offset.chunks.start;
    ctx.r7.u64 = offset.page;
    ctx.r11.u64 = offset.page;
    ctx.r6.s64 = offset.bytes_before_page;
    ctx.cr6.compare<uint32_t>(offset.chunks.start, 0, ctx.xer);
    ctx.r9.u64 = offset.relative;
    bool valid = offset.chunks.start != 0;
    if (valid) {
      ctx.r7.u64 = offset.chunks.difference;
      ctx.xer.ca = offset.chunks.carry;
      ctx.r8.s64 = offset.chunks.chunks;
      ctx.cr6.compare<uint32_t>(offset.page, ctx.r8.u32, ctx.xer);
      valid = ctx.cr6.lt;
    }
    if (!valid) ppc_trap(ctx, base, 22);
    const auto region = fable2_ui_text_element_region(base, ctx.r31.u32, ctx.r28.u32,
                                                     ctx.r10.u32, ctx.r11.u32, ctx.r9.u32);
    ctx.r8.u64 = region.byte_index;
    ctx.r7.u64 = region.end;
    ctx.r6.u64 = region.begin;
    ctx.r11.u64 = region.limit;
    ctx.r9.s64 = region.row_offset;
    ctx.r10.u64 = region.page_base;
    ctx.r30.u64 = region.length;
    ctx.r29.u64 = region.address;
    ctx.cr6.compare<uint32_t>(static_cast<uint32_t>(region.requested), region.limit, ctx.xer);
    ctx.r4.u64 = ctx.r28.u64 + 12;
    ctx.r3.u64 = ctx.r31.u64 + 60;
    Call(ProcessAndVcallAndProcess10_82C0B768, 0x82C08FEC);
    const auto record = fable2_ui_text_element_write_region(base, ctx.r31.u32, ctx.r28.u32,
                                                          ctx.r29.u32, ctx.r30.u32);
    ctx.r11.u64 = record.layout_offset;
    ctx.r10.u64 = record.start;
    ctx.r3.u64 = ctx.r31.u64 + 56;
    Call(ProcessAndProcessAndProcess1744_82C49228, 0x82C0900C);
    fable2_ui_text_element_finish_region(base, ctx.r31.u32, ctx.r3.u8);
  }

  void Draw() const {
    EnterInline(128, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    Query(ctx.r31.u32, 80, 52, 0x82C0904C);
    ctx.r9.s64 = kTimerConstants;
    ctx.fpscr.disableFlushMode();
    const auto timer = fable2_ui_text_element_draw_timer(base, ctx.r31.u32, ctx.r1.u32 + 96, ctx.r30.u32);
    ctx.f13.f64 = timer.value;
    ctx.f0.f64 = timer.threshold;
    ctx.cr6.compare<uint32_t>(timer.elapsed, timer.limit, ctx.xer);
    ctx.r11.u64 = 0;
    LeaveInline(128, true);
  }

  void Dispatch() const {
    ctx.r3.u64 = Field(ctx.r3.u32, 16);
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, 8);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    Jump(method.method);
  }

  void Snapshot() const {
    EnterInline(144, false);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    const auto data = fable2_ui_text_element_snapshot(base, ctx.r3.u32, ctx.r31.u32);
    ctx.r11.u64 = data.items;
    ctx.r10.u64 = data.flag;
    ctx.r9.u64 = data.pending;
    ctx.r8.u64 = data.progress;
    ctx.r3.u64 = data.interface;
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, 56);
    ctx.r7.u64 = method.table;
    ctx.r6.u64 = method.method;
    ctx.lr = 0x82C0912C;
    Jump(method.method);
    ctx.r5.u64 = fable2_ui_text_element_finish_snapshot(base, ctx.r31.u32, ctx.r1.u32 + 88);
    LeaveInline(144, false);
  }

  void Release() const {
    const auto release = fable2_ui_text_element_release(base, ctx.r3.u32);
    ctx.xer.ca = release.previous != 0;
    ctx.r11.u64 = release.current;
    ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) return;
    ctx.r3.u64 = Field(ctx.r3.u32, 4);
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, 68);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    Jump(method.method);
  }

  void Bound(bool upper) const {
    const auto bound = fable2_ui_text_element_bound(base, ctx.r3.u32, ctx.r4.u32, upper);
    ctx.r3.u64 = bound.candidate;
    ctx.r8.u64 = bound.leaf;
    ctx.r11.u64 = bound.sentinel;
    if (bound.searched) {
      ctx.r6.u64 = bound.query;
      ctx.r7.u64 = bound.key;
      ctx.r10.u64 = bound.carry ? 0 : UINT64_MAX;
      ctx.xer.ca = bound.carry;
      if (bound.read_order) ctx.r9.u64 = bound.order;
    }
    ctx.cr6.compare<uint32_t>(bound.sentinel, 0, ctx.xer);
  }

  void CopyInterface() const {
    EnterInline(96, false);
    ctx.r4.u64 = Field(ctx.r4.u32, 16);
    ctx.r31.u64 = ctx.r3.u64;
    Invoke(ctx.r4.u32, 20, 0x82C09418);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void DrawFromInterface() const {
    Enter(__savegprlr_29, 0x82C09438, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    Invoke(ctx.r31.u32, 28, 0x82C09454);
    ctx.r9.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Invoke(ctx.r31.u32, 12, 0x82C09474);
      ctx.r9.u64 = Field(ctx.r31.u32, 24);
      ctx.r30.u64 = ctx.r31.u64 + 24;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r4.u64 = Field(ctx.r31.u32, 16);
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Invoke(ctx.r4.u32, 16, 0x82C0949C);
        ctx.r4.u64 = ctx.r3.u64;
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndVcallAndProcess10_82C0B768, 0x82C094A8);
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(ProcessAndVcallAndClear3_822ADE08, 0x82C094B0);
      }
      ctx.r3.u64 = ctx.r31.u64;
      Invoke(ctx.r31.u32, 60, 0x82C094C4);
      ctx.r9.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      ctx.r5.u64 = fable2_ui_text_element_draw_argument(ctx.r3.u8, ctx.r29.u64);
      ctx.r3.u64 = Field(ctx.r30.u32, 0);
      ctx.r11.s64 = kDrawConstants;
      const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, 0);
      ctx.r10.u64 = method.table;
      ctx.fpscr.disableFlushMode();
      ctx.f1.f64 = fable2_ui_expand_float(Field(ctx.r11.u32, 3084));
      ctx.r9.u64 = method.method;
      ctx.lr = 0x82C094F4;
      Jump(method.method);
    }
    Leave(__restgprlr_29, 128);
  }

  void PostQuery() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = Field(ctx.r31.u32, 32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      Invoke(ctx.r31.u32, 52, 0x82C098A0);
      ctx.r9.u64 = ctx.r3.u8;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (ctx.cr6.eq) Call(ProcessAndProcessAndProcess1640_82C08F08, 0x82C098B4);
      else Call(sub_82C09680, 0x82C098CC);
    }
    LeaveInline(96, false);
  }

  void ClearSpace() const {
    Enter(__savegprlr_29, 0x82C098E8, 112);
    ctx.r31.u64 = ctx.r3.u64;
    const auto budget = fable2_ui_text_element_budget(base, ctx.r31.u32);
    ctx.r9.u64 = budget.count;
    ctx.r10.u64 = budget.end;
    ctx.r11.u64 = budget.limit;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, budget.limit, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.r30.u64 = budget.remaining;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      while (ctx.cr0.gt) {
        ctx.r11.u64 = Field(ctx.r31.u32, 8);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (ctx.cr6.eq) break;
        ctx.r10.u64 = Field(ctx.r31.u32, 4);
        ctx.r11.u64 = Field(ctx.r10.u32, 0);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
        if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
        ctx.r29.u64 = Field(ctx.r11.u32, 12);
        ctx.r5.u64 = 0;
        ctx.r4.u64 = 1;
        ctx.r3.u64 = ctx.r29.u64;
        Invoke(ctx.r3.u32, 56, 0x82C09950);
        ctx.r9.u64 = Field(ctx.r29.u32, 136);
        ctx.r30.u64 -= ctx.r9.u64;
        ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      }
    }
    Leave(__restgprlr_29, 112);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)          \
  extern "C" REX_FUNC(symbol) {                            \
    if (fable2::functrace::enabled()) {                     \
      __imp__##symbol(ctx, base);                           \
      return;                                              \
    }                                                      \
    TextElementCall{{ctx, base}}.operation(__VA_ARGS__);    \
  }
#define UI_HOOK(address, symbol, replacement)
#define UI_CALLEE(symbol, role)
#include "RustUiTextElements.inc"
#undef UI_CALLEE
#undef UI_HOOK
#undef UI_ENTRY

extern "C" REX_FUNC(fable2_rust_draw_text_element) {
  if (fable2::functrace::enabled()) {
    __imp__UITextElement_Draw(ctx, base);
    return;
  }
  TextElementCall{{ctx, base}}.Draw();
}

extern "C" REX_FUNC(fable2_rust_post_query_text_element) {
  if (fable2::functrace::enabled()) {
    __imp__UITextElement_PostQuery(ctx, base);
    return;
  }
  TextElementCall{{ctx, base}}.PostQuery();
}

#endif
