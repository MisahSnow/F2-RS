#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextObject.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(ProcessAndProcessAndProcess1556_82BFFD88);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(NoOp_Stub_829CE870);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1042_82BFCB58);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1558_82C04A88);
DECLARE_REX_FUNC(StoreDescriptor_Thunk_82C00008);
DECLARE_REX_FUNC(StrCmpIgnoreCase_82CA6320);

namespace {

constexpr int64_t kRenderConstants = -2113929216;
constexpr int64_t kNameConstants = -2113339392;

enum class Params { Receiver, IndexAndOutput, InputsAndOutput, IndexAndFirst };

struct TextChild { uint32_t parent, child; };
struct MethodParams { uint64_t receiver; uint32_t resource; };
struct DefaultResource { uint32_t registry; uint64_t position; double default_value, x, y; };
struct SearchProbe { int64_t middle, half; uint32_t array, offset, item; bool carry; };
struct SearchOrder { uint32_t record_key, sought_key; };
struct ObjectDescriptor { int64_t base, table; };
struct NameKey { uint32_t reference; uint64_t address; };
struct NameOrder { uint32_t first, second; int32_t result; };
struct ClampedValue { double previous, bound, value; bool tested_maximum; };
struct ChildCursor { uint32_t owner, next, next_owner; };
struct UnlinkResult { uint32_t owner, previous, next; };

extern "C" {
TextChild fable2_ui_text_object_child(uint8_t*, uint32_t, uint32_t, bool);
MethodParams fable2_ui_text_object_method(uint8_t*, uint64_t, bool);
DefaultResource fable2_ui_text_object_default_resource(uint8_t*, uint32_t, uint32_t, uint32_t, uint8_t*);
SearchProbe fable2_ui_text_object_search_probe(uint8_t*, uint32_t, uint64_t, uint64_t);
SearchOrder fable2_ui_text_object_search_order(uint8_t*, uint32_t, uint32_t);
SearchProbe fable2_ui_text_object_find_record(uint8_t*, uint32_t, uint32_t);
ObjectDescriptor fable2_ui_text_object_destroy_descriptor(uint8_t*, uint32_t);
NameKey fable2_ui_text_object_name(uint8_t*, uint32_t);
NameOrder fable2_ui_text_object_compare_keys(uint8_t*, uint32_t, uint32_t);
ClampedValue fable2_ui_text_object_clamp(uint8_t*, double);
uint32_t fable2_ui_text_object_set_vector(uint8_t*, uint32_t, const uint8_t*);
ChildCursor fable2_ui_text_object_advance(uint8_t*, uint32_t, uint32_t);
void fable2_ui_text_object_noop();
UnlinkResult fable2_ui_unlink_node(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
}

struct TextObjectCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t object, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, object, offset);
  }

  void Jump(uint32_t slot) const {
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    ctx.ctr.u64 = method.method;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void ForwardChild(uint32_t offset, bool optional) const {
    const auto receiver = fable2_ui_text_object_child(base, ctx.r3.u32, offset, optional);
    ctx.r11.u64 = receiver.parent;
    if (optional) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (ctx.cr6.eq) return;
    }
    ctx.r3.u64 = receiver.child;
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) TailCall_82C14D58(ctx, base);
  }

  void NoOp() const { fable2_ui_text_object_noop(); }

  void DispatchMethod(Params params, PPCFunc* callback) const {
    const auto method = fable2_ui_text_object_method(base, ctx.r3.u64, params != Params::Receiver);
    if (params != Params::Receiver) {
      ctx.r11.u64 = ctx.r3.u64;
      if (params == Params::IndexAndOutput) {
        ctx.r6.u64 = ctx.r5.u64;
      } else {
        ctx.r5.u64 = ctx.r4.u64;
        if (params == Params::InputsAndOutput) ctx.r7.u64 = ctx.r6.u64;
      }
      ctx.r4.u64 = method.resource;
    }
    ctx.r3.u64 = method.receiver;
    callback(ctx, base);
  }

  void ApplyResource() const {
    EnterInline(160, true);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = Field(ctx.r30.u32, 644);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, -1, ctx.xer);
    if (ctx.cr6.eq) {
      Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C0B6D0);
      ctx.r9.s64 = kRenderConstants;
      ctx.r31.s64 = -1;
      ctx.r8.u64 = 0;
      ctx.r11.u64 = 592;
      ctx.r10.u64 = ctx.r1.u64 + 80;
      ctx.fpscr.disableFlushMode();
      const auto config = fable2_ui_text_object_default_resource(
          base, ctx.r30.u32, ctx.r3.u32, ctx.r1.u32, ctx.v63.u8);
      ctx.f0.f64 = config.default_value;
      ctx.r7.u64 = ctx.r1.u64 + 80;
      ctx.r5.u64 = ctx.r1.u64 + 96;
      ctx.r3.u64 = config.registry;
      ctx.f13.f64 = config.y;
      ctx.f12.f64 = config.x;
      ctx.r4.u64 = config.position;
      Call(ProcessAndProcessAndProcess1558_82C04A88, 0x82C0B738);
      ctx.r6.u64 = ctx.r3.u8;
      ctx.r3.u64 = Field(ctx.r1.u32, 100);
      ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
      if (ctx.cr6.eq) ctx.r3.u64 = ctx.r31.u64;
    }
    Call(ProcessAndProcessAndProcess1556_82BFFD88, 0x82C0B750);
    LeaveInline(160, true);
  }

  void SearchProbeAt(uint32_t resume) const {
    const auto probe = fable2_ui_text_object_search_probe(base, ctx.r28.u32, ctx.r30.u64, ctx.r29.u64);
    ctx.r11.u64 = ctx.r30.u64 + ctx.r29.u64;
    ctx.r10.u64 = probe.array;
    ctx.r9.s64 = probe.half;
    ctx.xer.ca = probe.carry;
    ctx.r31.s64 = probe.middle;
    ctx.r8.u64 = probe.offset;
    ctx.r3.u64 = probe.item;
    Call(NoOp_Stub_829CE870, resume);
  }

  void Search() const {
    Enter(__savegprlr_26, 0x82C0BC10, 144);
    ctx.r26.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r30.u64 = 0;
    ctx.r27.u64 = ctx.r4.u64;
    REX_STORE_U8(ctx.r26.u32, 0);
    ctx.r11.u64 = Field(ctx.r28.u32, 8);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 0;
      Leave(__restgprlr_26, 144);
      return;
    }
    ctx.xer.ca = true;
    ctx.r29.u64 = ctx.r11.u64 - 1;
    ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    if (!ctx.cr0.lt) {
      do {
        SearchProbeAt(0x82C0BC64);
        const auto order = fable2_ui_text_object_search_order(base, ctx.r3.u32, ctx.r27.u32);
        ctx.r11.u64 = order.sought_key;
        ctx.r10.u64 = order.record_key;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r11.u64 = 1;
          ctx.r3.u64 = ctx.r31.u64;
          REX_STORE_U8(ctx.r26.u32, 1);
          Leave(__restgprlr_26, 144);
          return;
        }
        if (ctx.cr6.gt) ctx.r29.u64 = ctx.r31.u64 - 1;
        else ctx.r30.u64 = ctx.r31.u64 + 1;
        ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r29.s32, ctx.xer);
      } while (!ctx.cr6.gt);
    }
    SearchProbeAt(0x82C0BCA0);
    const auto order = fable2_ui_text_object_search_order(base, ctx.r3.u32, ctx.r27.u32);
    ctx.r6.u64 = order.record_key;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r7.u64 = order.sought_key;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, ctx.r6.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r3.u64 += 1;
    Leave(__restgprlr_26, 144);
  }

  void ResolveRecord() const {
    EnterInline(112, false);
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r31.u64 = ctx.r3.u64;
    Call(BinarySearch_82C0BC08, 0x82C0CC54);
    ctx.r10.u64 = REX_LOAD_U8(ctx.r1.u32 + 80);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 0;
    } else {
      const auto record = fable2_ui_text_object_find_record(base, ctx.r31.u32, ctx.r3.u32);
      ctx.r11.u64 = record.array;
      ctx.r10.u64 = record.offset;
      ctx.r3.u64 = record.item;
    }
    LeaveInline(112, false);
  }

  void Destroy() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    const auto descriptor = fable2_ui_text_object_destroy_descriptor(base, ctx.r31.u32);
    ctx.r11.s64 = descriptor.base;
    ctx.r10.s64 = descriptor.table;
    Call(StoreDescriptor_Thunk_82C00008, 0x82C0BD0C);
    ctx.r9.u64 = ctx.r30.u32 & 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      Call(Free_Thunk_824FE010, 0x82C0BD20);
      ctx.r3.u64 = ctx.r31.u64;
    }
    LeaveInline(112, true);
  }

  void Compare() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r10.s64 = kNameConstants;
    ctx.r30.u64 = ctx.r3.u64;
    const auto right = fable2_ui_text_object_name(base, ctx.r31.u32);
    ctx.r11.u64 = right.reference;
    ctx.r4.u64 = right.address;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    const auto left = fable2_ui_text_object_name(base, ctx.r30.u32);
    ctx.r11.u64 = left.reference;
    ctx.r3.u64 = left.address;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    Call(StrCmpIgnoreCase_82CA6320, 0x82C0BD8C);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      const auto order = fable2_ui_text_object_compare_keys(base, ctx.r30.u32, ctx.r31.u32);
      ctx.r11.u64 = order.first;
      ctx.r10.u64 = order.second;
      ctx.cr6.compare<uint32_t>(order.first, order.second, ctx.xer);
      if (order.result < 0) {
        ctx.r3.s64 = -1;
      } else {
        ctx.xer.ca = order.result == 0;
        ctx.r11.u64 = uint64_t(order.second) - order.first;
        ctx.r10.u64 = order.result == 0 ? 0 : UINT64_MAX;
        ctx.r3.u64 = order.result;
      }
    }
    LeaveInline(112, true);
  }

  void ComparePair() const {
    ctx.r3.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r5.u64;
    ProcessAndProcessAndProcess1724_82C0BD40(ctx, base);
  }

  void SetClamped() const {
    ctx.r3.u64 = Field(ctx.r3.u32, 76);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.fpscr.disableFlushMode();
    const auto clamped = fable2_ui_text_object_clamp(base, ctx.f1.f64);
    ctx.f0.f64 = clamped.bound;
    ctx.cr6.compare(clamped.previous, clamped.bound);
    ctx.f1.f64 = clamped.value;
    Jump(12);
  }

  void SetVector() const {
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r10.u64 = 48;
    ctx.r3.u64 = fable2_ui_text_object_set_vector(base, ctx.r11.u32, ctx.v1.u8);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Jump(0);
  }

  void DropList(uint32_t invoke, uint32_t release) const {
    ctx.r30.u64 = Field(ctx.r31.u32, 0);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      const auto links = fable2_ui_unlink_node(base, ctx.r31.u32, ctx.r30.u32, 4);
      ctx.r11.u64 = links.owner;
      ctx.r9.u64 = ctx.r30.u64 + 4;
      if (links.owner == ctx.r31.u32) {
        ctx.r10.u64 = links.previous;
        ctx.r11.u64 = links.next;
      }
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = Field(ctx.r30.u32, 0);
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r4.u64 = 1;
          ctx.lr = invoke;
          Jump(0);
          REX_STORE_U32(ctx.r30.u32, ctx.r29.u32);
        }
        ctx.r3.u64 = ctx.r30.u64;
        Call(Free_Thunk_824FE010, release);
      }
      ctx.r30.u64 = Field(ctx.r31.u32, 0);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    }
  }

  void DestroyLists() const {
    Enter(__savegprlr_26, 0x82C0C570, 144);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r29.u64 = 0;
    ctx.r27.u64 = ctx.r26.u64 + 20;
    ctx.r28.u64 = Field(ctx.r26.u32, 20);
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r31.u64 = ctx.r28.u64 + 36;
      DropList(0x82C0C62C, 0x82C0C638);
      const auto advance = fable2_ui_text_object_advance(base, ctx.r28.u32, ctx.r27.u32);
      ctx.r11.u64 = advance.owner;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
      if (!ctx.cr6.eq) break;
      ctx.r11.u64 = advance.next;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = advance.next_owner;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r27.u32, ctx.xer);
        if (!ctx.cr6.eq) break;
      }
      ctx.r28.u64 = ctx.r11.u64;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    }
    ctx.r31.u64 = ctx.r26.u64 + 12;
    DropList(0x82C0C714, 0x82C0C720);
    Leave(__restgprlr_26, 144);
  }

  void NotifyChildren() const {
    Enter(__savegprlr_28, 0x82C0C920, 128);
    ctx.r31.u64 = Field(ctx.r3.u32, 20);
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r30.u64 = ctx.r3.u64 + 20;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r28.u64;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.lr = 0x82C0C958;
      Jump(32);
      const auto advance = fable2_ui_text_object_advance(base, ctx.r31.u32, ctx.r30.u32);
      ctx.r9.u64 = advance.owner;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r30.u32, ctx.xer);
      if (!ctx.cr6.eq) break;
      ctx.r31.u64 = advance.next;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (ctx.cr6.eq) break;
      ctx.r11.u64 = advance.next_owner;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
      if (!ctx.cr6.eq) break;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    }
    Leave(__restgprlr_28, 128);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)           \
  extern "C" REX_FUNC(symbol) {                             \
    if (fable2::functrace::enabled()) {                      \
      __imp__##symbol(ctx, base);                           \
      return;                                              \
    }                                                      \
    TextObjectCall{{ctx, base}}.operation(__VA_ARGS__);      \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiTextObject.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
