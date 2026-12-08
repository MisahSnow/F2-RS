#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_HOOK(address, symbol, replacement) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextBuffers.inc"
#undef UI_ENTRY
#undef UI_HOOK
#undef UI_CALLEE

DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(sub_82BF8E78);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(FindChainRoot_82A596F0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2074_82BFC278);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1042_82BFCB58);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1333_82C08DC0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1942_82C08810);

namespace {

constexpr int64_t kState = -2093809664;
constexpr int64_t kTypes = -2113863680;

struct ChunkSpan { uint32_t start, end; uint64_t difference; int32_t chunks; bool carry; };
struct EventUse {
  uint64_t original_pending, remaining_after_prefix, remaining_after_event, pending_after_prefix, pending_after_event;
  uint32_t suffix;
  int32_t signed_suffix;
  uint32_t remaining, discard;
};
struct Progress { uint64_t previous, current; uint32_t size; };
struct PageWrap { uint64_t advanced; uint32_t quotient, previous; int64_t consumed_span; uint64_t index; };
struct DiscardPlan { uint64_t visible_span, total; int64_t stride; uint32_t count, first, end, width, head; };
struct DiscardUse { uint32_t available; uint64_t wanted, advanced, used, left, offset; };
struct DiscardFinish { PageWrap page; uint64_t previous_progress, progress, previous_pending, pending; };
struct PendingAppend { uint64_t previous, pending, count; };
struct Growth { uint64_t room, end; bool needs_more; };
struct PoolEntry { uint32_t pool, address, length; bool read_length, contained; };
struct ArrayBounds { uint64_t end, used_end; uint32_t used_bytes; };
struct PruneRange { uint32_t low, high; uint64_t difference; uint32_t leading_zeroes; };
struct AssignedInterface { uint32_t owner, interface; };

extern "C" {
EventUse fable2_ui_text_buffer_consume_event(uint8_t*, uint32_t, uint32_t, uint32_t);
uint64_t fable2_ui_text_buffer_drop_pending(uint8_t*, uint32_t, uint64_t, uint32_t);
uint64_t fable2_ui_text_buffer_count(uint8_t*, uint32_t, bool);
Progress fable2_ui_text_buffer_progress(uint8_t*, uint32_t);
PageWrap fable2_ui_text_buffer_advance_page(uint8_t*, uint32_t, uint32_t);
DiscardPlan fable2_ui_text_buffer_discard_plan(uint8_t*, uint32_t, uint32_t, uint32_t);
DiscardUse fable2_ui_text_buffer_discard_use(uint8_t*, uint32_t, uint64_t, uint32_t);
DiscardFinish fable2_ui_text_buffer_discard_finish(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_text_buffer_initialize_node(uint8_t*, uint32_t, uint32_t, uint32_t);
PendingAppend fable2_ui_text_buffer_append_pending(uint8_t*, uint32_t, uint32_t);
Growth fable2_ui_text_buffer_grow(uint8_t*, uint32_t, uint64_t);
PoolEntry fable2_ui_text_buffer_pool_entry(uint8_t*, uint32_t, uint32_t);
void fable2_ui_text_buffer_clear_pair(uint8_t*, uint32_t, bool);
void fable2_ui_text_buffer_clear_array(uint8_t*, uint32_t);
ChunkSpan fable2_ui_text_buffer_array_range(uint8_t*, uint32_t, bool);
ArrayBounds fable2_ui_text_buffer_install_array(uint8_t*, uint32_t, uint64_t, uint32_t, uint32_t);
PruneRange fable2_ui_text_buffer_prune_range(uint8_t*, uint32_t);
AssignedInterface fable2_ui_text_buffer_assign_interface(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_text_element_finish_region(uint8_t*, uint32_t, uint8_t);
}

struct TextBufferCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t address, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, address, offset);
  }

  void Jump(uint32_t method, uint32_t resume) const {
    ctx.ctr.u64 = method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Invoke(uint32_t slot, uint32_t resume) const {
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    Jump(method.method, resume);
  }

  void ReleaseReceiver(uint32_t resume) const {
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Invoke(4, resume);
  }

  void ConsumeEvent() const {
    Enter(__savegprlr_26, 0x82C09508, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r26.u64 = 0;
    fable2_ui_text_element_finish_region(base, ctx.r31.u32, 0);
    ctx.r11.u64 = REX_LOAD_U8(ctx.r29.u32 + 36);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r30.u64 = Field(ctx.r31.u32, 32);
      ctx.r27.u64 = ctx.r31.u64 + 32;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) ConsumeFront();
    }
    Leave(__restgprlr_26, 144);
  }

  void ConsumeFront() const {
    const auto event = fable2_ui_text_buffer_consume_event(base, ctx.r31.u32, ctx.r30.u32, ctx.r29.u32);
    ctx.r3.u64 = event.original_pending;
    ctx.r4.u64 = event.remaining_after_event;
    ctx.r5.u64 = event.suffix;
    ctx.r6.u64 = event.remaining_after_prefix;
    ctx.r7.s64 = event.signed_suffix;
    ctx.r8.u64 = static_cast<uint32_t>(event.signed_suffix);
    ctx.r9.u64 = event.pending_after_prefix;
    ctx.r10.u64 = event.remaining;
    ctx.r11.u64 = event.pending_after_event;
    ctx.cr6.compare<uint32_t>(event.remaining, 0, ctx.xer);
    if (event.remaining != 0) {
      ctx.r9.u64 = event.discard;
      ctx.cr6.compare<uint32_t>(event.discard, 0, ctx.xer);
    }
    if (event.remaining == 0 || event.discard != 0) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r9.u64 = fable2_ui_text_buffer_drop_pending(base, ctx.r31.u32, event.pending_after_event, event.remaining);
      ctx.r3.u64 = ctx.r27.u64;
      Call(ProcessAndProcessAndProcess2419_82C51E20, 0x82C095D0);
      ctx.r3.u64 = Field(ctx.r30.u32, 16);
      ctx.r28.u64 = ctx.r30.u64 + 12;
      ReleaseReceiver(0x82C095F0);
      fable2_ui_text_buffer_clear_pair(base, ctx.r28.u32, true);
      ctx.r3.u64 = ctx.r30.u64;
      Call(Free_Thunk_824FE010, 0x82C09600);
      ctx.r11.u64 = fable2_ui_text_buffer_count(base, ctx.r31.u32, false);
    }
    ctx.r5.u64 = Field(ctx.r31.u32, 120);
    ctx.r11.u64 = Field(ctx.r31.u32, 124);
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = Field(ctx.r27.u32, 0);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    }
    if (!ctx.cr6.eq) return;
    ctx.r3.u64 = Field(ctx.r31.u32, 16);
    ctx.r4.u64 = Field(ctx.r29.u32, 16);
    Invoke(44, 0x82C09640);
    const auto progress = fable2_ui_text_buffer_progress(base, ctx.r31.u32);
    ctx.r10.u64 = progress.previous;
    ctx.r11.u64 = progress.size;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r9.u64 = progress.current;
    Call(ProcessAndProcessAndProcess1333_82C08DC0, 0x82C09658);
    const auto page = fable2_ui_text_buffer_advance_page(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r11.u64 = page.previous;
    ctx.r8.u64 = page.advanced;
    ctx.r7.u64 = page.quotient;
    ctx.r6.s64 = page.consumed_span;
    ctx.r5.u64 = page.index;
  }

  void Discard() const {
    Enter(__savegprlr_25, 0x82C09688, 192);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = Field(ctx.r30.u32, 16);
    Invoke(56, 0x82C096A8);
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C096AC);
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C096B0);
    const auto plan = fable2_ui_text_buffer_discard_plan(base, ctx.r30.u32, ctx.r1.u32 + 80, ctx.r3.u32);
    ctx.r9.u64 = plan.count;
    ctx.r8.u64 = plan.end;
    ctx.r27.u64 = ctx.r30.u64 + 32;
    ctx.r7.u64 = plan.first;
    ctx.r6.u64 = plan.width;
    ctx.r11.u64 = plan.visible_span;
    ctx.r31.u64 = plan.head;
    ctx.r25.s64 = plan.stride;
    ctx.r5.u64 = plan.total;
    ctx.cr0.compare<int32_t>(ctx.r5.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) DiscardFront();
    }
    Leave(__restgprlr_25, 192);
  }

  void DiscardFront() const {
    ctx.r26.u64 = 0;
    ctx.r28.u64 = 0;
    for (;;) {
      ctx.r11.u64 = Field(ctx.r30.u32, 124);
      ctx.cr6.compare<uint32_t>(ctx.r28.u32, ctx.r11.u32, ctx.xer);
      if (!ctx.cr6.lt) break;
      const auto use = fable2_ui_text_buffer_discard_use(base, ctx.r31.u32, ctx.r28.u64, ctx.r11.u32);
      ctx.cr6.compare<uint32_t>(static_cast<uint32_t>(use.wanted), use.available, ctx.xer);
      ctx.r11.u64 = use.used;
      ctx.r10.u64 = use.left;
      ctx.cr0.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
      ctx.r28.u64 = use.advanced;
      ctx.r9.u64 = use.offset;
      if (ctx.cr0.eq) {
        ctx.r11.u64 = fable2_ui_text_buffer_count(base, ctx.r30.u32, false);
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = ctx.r27.u64;
        Call(ProcessAndProcessAndProcess2419_82C51E20, 0x82C0973C);
        ctx.r3.u64 = Field(ctx.r31.u32, 16);
        ctx.r29.u64 = ctx.r31.u64 + 12;
        ReleaseReceiver(0x82C0975C);
        fable2_ui_text_buffer_clear_pair(base, ctx.r29.u32, true);
        ctx.r3.u64 = ctx.r31.u64;
        Call(Free_Thunk_824FE010, 0x82C0976C);
        ctx.r31.u64 = Field(ctx.r27.u32, 0);
      }
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (ctx.cr6.eq) break;
    }
    ctx.r3.u64 = Field(ctx.r30.u32, 16);
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = 0;
    Invoke(44, 0x82C09794);
    const auto finish = fable2_ui_text_buffer_discard_finish(base, ctx.r30.u32, ctx.r28.u32, ctx.r25.u32);
    ctx.r10.u64 = finish.page.previous;
    ctx.r9.u64 = finish.previous_progress;
    ctx.r8.u64 = finish.page.advanced;
    ctx.r3.u64 = finish.previous_pending;
    ctx.r7.u64 = finish.progress;
    ctx.r6.u64 = finish.page.quotient;
    ctx.r11.u64 = finish.pending;
    ctx.r5.s64 = finish.page.consumed_span;
    ctx.r4.u64 = finish.page.index;
  }

  void Append() const {
    Enter(__savegprlr_27, 0x82C097D8, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r27.u64 = ctx.r5.u64;
    ctx.r29.u64 = ctx.r6.u64;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 157);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 28;
      Call(Allocate_OrDbgBreak_8221F388, 0x82C09800);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      ctx.r30.u64 = ctx.cr6.eq ? 0 : ctx.r3.u64;
      if (!ctx.cr6.eq) ctx.r11.u64 = 0;
      fable2_ui_text_buffer_initialize_node(base, ctx.r30.u32, ctx.r27.u32, ctx.r29.u32);
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = ctx.r30.u64 + 12;
      Call(ProcessAndVcallAndProcess10_82C0B768, 0x82C09840);
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64 + 32;
      Call(ProcessAndProcessAndProcess2330_82C51DB8, 0x82C0984C);
      const auto append = fable2_ui_text_buffer_append_pending(base, ctx.r31.u32, ctx.r29.u32);
      ctx.r9.u64 = append.count;
      ctx.r10.u64 = append.previous;
      ctx.r11.u64 = ctx.r29.u32;
      ctx.r8.u64 = append.pending;
    }
    Leave(__restgprlr_27, 128);
  }

  void Grow() const {
    Enter(__savegprlr_29, 0x82C09B58, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r5.u64;
    const auto growth = fable2_ui_text_buffer_grow(base, ctx.r31.u32, ctx.r4.u64);
    ctx.cr6.compare<uint32_t>(static_cast<uint32_t>(growth.room), ctx.r4.u32, ctx.xer);
    if (growth.needs_more) ctx.r9.u64 = growth.end;
    ctx.r11.u64 = Field(ctx.r29.u32, 4);
    ctx.r10.u64 = Field(ctx.r29.u32, 8);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.gt) ppc_trap(ctx, base, 22);
    ctx.r30.u64 = ctx.r11.u64;
    for (;;) {
      ctx.r11.u64 = Field(ctx.r29.u32, 8);
      ctx.r10.u64 = Field(ctx.r29.u32, 4);
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.gt) ppc_trap(ctx, base, 22);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.eq) break;
      if (!ctx.cr6.lt) ppc_trap(ctx, base, 22);
      const auto entry = fable2_ui_text_buffer_pool_entry(base, ctx.r31.u32, ctx.r30.u32);
      ctx.r3.u64 = entry.pool;
      ctx.r4.u64 = entry.address;
      if (entry.read_length) ctx.r10.u64 = entry.length;
      ctx.r11.u64 = entry.contained;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) Call(ProcessAndProcessAndProcess1942_82C08810, 0x82C09C20);
      ctx.r11.u64 = Field(ctx.r29.u32, 8);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
      if (!ctx.cr6.lt) ppc_trap(ctx, base, 22);
      ctx.r30.u64 += 4;
    }
    ctx.r5.u64 = Field(ctx.r29.u32, 8);
    ctx.r3.u64 = Field(ctx.r29.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r5.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ppc_trap(ctx, base, 22);
      ppc_trap(ctx, base, 22);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r5.u32, ctx.xer);
    }
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = 0;
      ctx.xer.ca = false;
      ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
      ctx.r6.u64 = 0;
      ctx.r31.u64 = ctx.r3.u64;
      REX_STORE_U32(ctx.r29.u32 + 8, ctx.r31.u32);
    }
    Leave(__restgprlr_29, 112);
  }

  bool LoadCapacity(uint32_t array, bool used, bool compare_count) const {
    const auto span = fable2_ui_text_buffer_array_range(base, array, !used);
    ctx.r11.u64 = span.start;
    ctx.cr6.compare<uint32_t>(span.start, 0, ctx.xer);
    if (span.start == 0) return false;
    ctx.r10.u64 = span.end;
    ctx.r9.u64 = span.difference;
    ctx.xer.ca = span.carry;
    ctx.r11.s64 = span.chunks;
    if (compare_count) ctx.cr0.compare<int32_t>(span.chunks, 0, ctx.xer);
    return span.chunks != 0;
  }

  void Destroy() const {
    Enter(__savegprlr_28, 0x82C09C88, 128);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r29.u64 + 40;
    ctx.r10.s64 = kTypes - 21928;
    REX_STORE_U32(ctx.r29.u32, ctx.r10.u32);
    if (LoadCapacity(ctx.r30.u32, true, true)) {
      ctx.r11.s64 = kState;
      ctx.r4.u64 = Field(ctx.r29.u32, 136);
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r3.u64 = Field(ctx.r11.u32, 19756);
      Call(UITextElement_GrowBuffer, 0x82C09CD0);
    }
    ctx.r3.u64 = Field(ctx.r29.u32, 64);
    ctx.r28.u64 = ctx.r29.u64 + 60;
    ReleaseReceiver(0x82C09CF0);
    ctx.r31.u64 = 0;
    fable2_ui_text_buffer_clear_pair(base, ctx.r28.u32, false);
    ctx.r3.u64 = Field(ctx.r30.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Call(Free_Thunk_824FE010, 0x82C09D0C);
    ctx.r28.u64 = ctx.r29.u64 + 24;
    fable2_ui_text_buffer_clear_array(base, ctx.r30.u32);
    ctx.r3.u64 = Field(ctx.r29.u32, 28);
    ReleaseReceiver(0x82C09D38);
    fable2_ui_text_buffer_clear_pair(base, ctx.r28.u32, true);
    ctx.r30.u64 = ctx.r29.u64 + 16;
    ctx.r3.u64 = Field(ctx.r29.u32, 20);
    ReleaseReceiver(0x82C09D60);
    ctx.r11.s64 = kTypes;
    fable2_ui_text_buffer_clear_pair(base, ctx.r30.u32, true);
    ctx.r10.s64 = kTypes;
    ctx.r9.s64 = kTypes - 23676;
    ctx.r8.s64 = kTypes - 22120;
    REX_STORE_U32(ctx.r29.u32 + 4, ctx.r9.u32);
    REX_STORE_U32(ctx.r29.u32, ctx.r8.u32);
    Leave(__restgprlr_28, 128);
  }

  void Prune() const {
    EnterInline(160, true);
    ctx.r10.u64 = Field(ctx.r3.u32, 40);
    ctx.r30.u64 = ctx.r3.u64 + 36;
    ctx.r11.u64 = ctx.r30.u64;
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
    ctx.r9.u64 = Field(ctx.r10.u32, 0);
    REX_STORE_U32(ctx.r1.u32 + 84, ctx.r9.u32);
    for (;;) {
      ctx.r10.u64 = Field(ctx.r30.u32, 4);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
      if (ctx.r11.u32 == 0 || ctx.r11.u32 != ctx.r30.u32) ppc_trap(ctx, base, 22);
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
      if (ctx.cr6.eq) break;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
      ctx.r11.u64 = Field(ctx.r11.u32, 4);
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
      ctx.r31.u64 = Field(ctx.r9.u32, 12);
      ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 158);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r3.u64 = Field(ctx.r31.u32, 16);
        ctx.r4.u64 = ctx.r1.u64 + 96;
        Invoke(56, 0x82C09E70);
        const auto range = fable2_ui_text_buffer_prune_range(base, ctx.r1.u32);
        ctx.r9.u64 = range.high;
        ctx.r8.u64 = range.low;
        ctx.r7.u64 = range.difference;
        ctx.r6.u64 = range.leading_zeroes;
        ctx.r11.u64 = range.leading_zeroes >> 5;
      } else {
        ctx.r11.u64 = 0;
      }
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) PruneElement();
      else {
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(FindChainRoot_82A596F0, 0x82C09ED8);
      }
      ctx.r9.u64 = Field(ctx.r1.u32, 84);
      ctx.r11.u64 = Field(ctx.r1.u32, 80);
    }
    LeaveInline(160, true);
  }

  void PruneElement() const {
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r5.u64 = REX_LOAD_U64(ctx.r1.u32 + 80);
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Call(ProcessAndProcessAndProcess2074_82BFC278, 0x82C09EA0);
    ctx.r11.u64 = ctx.r3.u64;
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r31.u32, 72);
    ctx.r10.u64 = method.table;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r9.u64 = REX_LOAD_U64(ctx.r11.u32);
    ctx.r8.u64 = method.method;
    REX_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
    Jump(method.method, 0x82C09EC4);
  }

  void Reserve() const {
    Enter(__savegprlr_28, 0x82C09F08, 128);
    ctx.r11.u64 = 0x3fff0000;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r10.u64 = 0x3fffffff;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.gt) {
      Call(sub_82BF8E78, 0x82C09F28);
    } else {
      LoadCapacity(ctx.r31.u32, false, false);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r28.u32, ctx.xer);
      if (ctx.cr6.lt) Reallocate();
    }
    Leave(__restgprlr_28, 128);
  }

  void Reallocate() const {
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(AllocateChecked3_82333F78, 0x82C09F5C);
    const auto used = fable2_ui_text_buffer_array_range(base, ctx.r31.u32, false);
    ctx.r5.u64 = used.start;
    ctx.r11.u64 = used.end;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(used.start, used.end, ctx.xer);
    if (ctx.cr6.gt) {
      ppc_trap(ctx, base, 22);
      ppc_trap(ctx, base, 22);
    }
    ctx.xer.ca = used.carry;
    ctx.r11.s64 = used.chunks;
    ctx.cr0.compare<int32_t>(used.chunks, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      ctx.r4.u64 = static_cast<uint32_t>(used.chunks) * 4;
      ctx.r3.u64 = ctx.r30.u64;
      ctx.r6.u64 = ctx.r4.u64;
      Call(CheckedCopy_82CA3808, 0x82C09F94);
    }
    const auto previous = fable2_ui_text_buffer_array_range(base, ctx.r31.u32, false);
    ctx.r3.u64 = previous.start;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    ctx.r29.u64 = 0;
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = previous.end;
      ctx.r10.u64 = previous.difference;
      ctx.xer.ca = previous.carry;
      ctx.r29.s64 = previous.chunks;
    }
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Call(Free_Thunk_824FE010, 0x82C09FC0);
    const auto result = fable2_ui_text_buffer_install_array(base, ctx.r31.u32, ctx.r30.u64,
                                                           ctx.r28.u32, ctx.r29.u32);
    ctx.r11.u64 = result.used_bytes;
    ctx.r10.u64 = result.end;
    ctx.r9.u64 = result.used_end;
  }

  void AssignInterface() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r31.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = Field(ctx.r30.u32, 4);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r11.u64;
        Invoke(0, 0x82C0B7AC);
      }
      ctx.r3.u64 = Field(ctx.r31.u32, 4);
      ReleaseReceiver(0x82C0B7C8);
      const auto assignment = fable2_ui_text_buffer_assign_interface(base, ctx.r31.u32, ctx.r30.u32);
      ctx.r11.u64 = assignment.interface;
      ctx.r10.u64 = assignment.owner;
    }
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, true);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)       \
  extern "C" REX_FUNC(symbol) {                    \
    if (fable2::functrace::enabled()) {             \
      __imp__##symbol(ctx, base);                   \
      return;                                      \
    }                                              \
    TextBufferCall{{ctx, base}}.operation();        \
  }
#define UI_HOOK(address, symbol, replacement)
#define UI_CALLEE(symbol, role)
#include "RustUiTextBuffers.inc"
#undef UI_CALLEE
#undef UI_HOOK
#undef UI_ENTRY

extern "C" REX_FUNC(fable2_rust_grow_text_buffer) {
  if (fable2::functrace::enabled()) {
    __imp__UITextElement_GrowBuffer(ctx, base);
    return;
  }
  TextBufferCall{{ctx, base}}.Grow();
}

#endif
