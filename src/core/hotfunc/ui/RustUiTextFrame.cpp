#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_HOOK(address, symbol, replacement) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextFrame.inc"
#undef UI_ENTRY
#undef UI_HOOK
#undef UI_CALLEE

DECLARE_REX_FUNC(ProcessAndProcessAndProcess2284_82BFFE50);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1553_82BFFB10);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1554_82BFFB88);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(FindChainRoot_82A596F0);
DECLARE_REX_FUNC(InitializeObject_82C0A368);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1042_82BFCB58);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1559_82C098E0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1561_82C09DD8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1741_82C09500);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2290_82C09F00);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2292_82C0A828);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2386_82C0A590);
DECLARE_REX_FUNC(ProcessAndVcallAndProcess10_82C0B768);
DECLARE_REX_FUNC(UITextElement_Draw);
DECLARE_REX_FUNC(UITextElement_FieldByIndex);
DECLARE_REX_FUNC(UITextElement_GrowBuffer);
DECLARE_REX_FUNC(UITextElement_PostQuery);
DECLARE_REX_FUNC(sub_82C08530);
DECLARE_REX_FUNC(sub_82C0A420);

namespace {

constexpr int64_t kState = -2093809664;
constexpr int64_t kRoot = -2094202880 + 24672;
constexpr int64_t kTypes = -2101280768 - 21152;

struct InitialIterator { uint32_t head, node; uint64_t cursor; };
struct Stamp { uint64_t incoming, previous, age; bool changed; };
struct ElementAction { uint8_t ready, follow; };
struct Refresh { uint64_t delta, compare_word; uint32_t group; bool flagged, enabled, carry; };
struct ConfiguredElement { uint32_t flags, color, weight, key; };
struct Capacity { uint32_t unaligned, weight, stride, quotient; int64_t product; uint64_t slack, aligned; };

extern "C" {
InitialIterator fable2_ui_text_registry_begin(uint8_t*, uint32_t, uint32_t, bool);
Stamp fable2_ui_text_frame_stamp(uint8_t*, uint32_t, uint32_t, uint64_t);
ElementAction fable2_ui_text_frame_finish_draw(uint8_t*, uint32_t);
Refresh fable2_ui_text_frame_refresh(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_text_frame_manager(uint8_t*);
void fable2_ui_text_frame_install_manager(uint8_t*, uint32_t);
void fable2_ui_text_frame_bind_root(uint8_t*, uint32_t);
ConfiguredElement fable2_ui_text_frame_configure(uint8_t*, uint32_t, uint32_t);
Capacity fable2_ui_text_frame_capacity(uint8_t*, uint32_t, uint32_t);
void fable2_ui_text_frame_publish(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_text_buffer_clear_pair(uint8_t*, uint32_t, bool);
}

struct TextFrameCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t address, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, address, offset);
  }

  void Invoke(uint32_t slot, uint32_t resume) const {
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    ctx.ctr.u64 = method.method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void BeginTree(uint64_t tree, PPCRegister& current, PPCRegister& head) const {
    const auto cursor = fable2_ui_text_registry_begin(base, static_cast<uint32_t>(tree), ctx.r1.u32 + 80, false);
    ctx.r11.u64 = tree;
    head.u64 = cursor.head;
    current.u64 = cursor.node;
  }

  bool HasElement(uint32_t tree, uint32_t node, PPCRegister& head) const {
    head.u64 = Field(tree, 4);
    const uint32_t owner = ctx.r11.u32;
    ctx.cr6.compare<uint32_t>(owner, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<uint32_t>(owner, tree, ctx.xer);
    if (!owner || owner != tree) ppc_trap(ctx, base, 22);
    ctx.cr6.compare<uint32_t>(node, head.u32, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.cr6.compare<uint32_t>(owner, 0, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    ctx.r11.u64 = Field(owner, 4);
    ctx.cr6.compare<uint32_t>(node, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    return true;
  }

  void RefreshTree(bool enabled, uint32_t advance, uint32_t notify) const {
    BeginTree(ctx.r30.u64, ctx.r9, ctx.r10);
    while (HasElement(ctx.r30.u32, ctx.r9.u32, ctx.r10)) {
      ctx.r3.u64 = ctx.r1.u64 + 80;
      ctx.r31.u64 = Field(ctx.r9.u32, 12);
      Call(FindChainRoot_82A596F0, advance);
      const auto decision = fable2_ui_text_frame_refresh(base, ctx.r31.u32, ctx.r28.u32, ctx.r29.u32);
      if (decision.flagged && (decision.group == 1 || decision.group == 2)) {
        ctx.r10.u64 = decision.delta;
        ctx.xer.ca = decision.carry;
        if (decision.group == 1) ctx.r9.u64 = decision.compare_word;
      }
      ctx.r11.u64 = decision.enabled;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (decision.enabled == enabled) {
        ctx.r5.u64 = enabled ? 0 : 1000;
        ctx.r4.u64 = enabled;
        ctx.r3.u64 = ctx.r31.u64;
        Invoke(56, notify);
      }
      ctx.r11.u64 = Field(ctx.r1.u32, 80);
      ctx.r9.u64 = Field(ctx.r1.u32, 84);
    }
  }

  void Refresh() const {
    Enter(__savegprlr_28, 0x82C09970, 128);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = 3000;
    ctx.r28.u64 = 100;
    RefreshTree(true, 0x82C099E8, 0x82C09A5C);
    ctx.r30.u64 += 12;
    RefreshTree(false, 0x82C09ACC, 0x82C09B40);
    Leave(__restgprlr_28, 128);
  }

  void TickStamp() const {
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 172);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) return;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 157);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r3.u64 = Field(ctx.r31.u32, 16);
    Invoke(36, 0x82C0A6E4);
    ctx.r9.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) return;
    ctx.r3.u64 = Field(ctx.r31.u32, 16);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    Invoke(56, 0x82C0A708);
    const auto stamp = fable2_ui_text_frame_stamp(base, ctx.r31.u32, ctx.r1.u32 + 80, ctx.r30.u64);
    ctx.r10.u64 = stamp.incoming;
    ctx.r9.u64 = stamp.previous;
    ctx.cr6.compare<uint64_t>(stamp.previous, stamp.incoming, ctx.xer);
    ctx.r11.u64 = stamp.age;
    if (!stamp.changed) ctx.cr6.compare<uint32_t>(ctx.r11.u32, 7000, ctx.xer);
  }

  void RenderElement() const {
    Enter(__savegprlr_29, 0x82C0A6A8, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = 1;
    TickStamp();
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(UITextElement_Draw, 0x82C0A750);
    const auto action = fable2_ui_text_frame_finish_draw(base, ctx.r31.u32);
    ctx.r11.u64 = action.follow;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!action.ready) {
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess2386_82C0A590, 0x82C0A788);
      } else {
        ctx.r3.u64 = Field(ctx.r31.u32, 16);
        Invoke(28, 0x82C0A7A4);
        MoveAfterDraw();
        ctx.r3.u64 = ctx.r31.u64;
        Call(UITextElement_PostQuery, 0x82C0A81C);
      }
    }
    Leave(__restgprlr_29, 160);
  }

  void MoveAfterDraw() const {
    ctx.r9.u64 = Field(ctx.r31.u32, 152);
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 3, ctx.xer);
    if (!ctx.cr6.eq) return;
    ctx.r11.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r11.u64 = Field(ctx.r31.u32, 32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = Field(ctx.r11.u32, 12);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) Invoke(8, 0x82C0A7E4);
    }
    ctx.r30.s64 = kState;
    ctx.r4.u64 = Field(ctx.r31.u32, 136);
    ctx.r5.u64 = ctx.r31.u64 + 40;
    ctx.r3.u64 = fable2_ui_text_frame_manager(base);
    Call(UITextElement_GrowBuffer, 0x82C0A7F8);
    ctx.r5.u64 = Field(ctx.r31.u32, 152);
    ctx.cr6.compare<int32_t>(ctx.r5.s32, 1, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r6.u64 = 1;
      ctx.r3.u64 = fable2_ui_text_frame_manager(base);
      ctx.r4.u64 = ctx.r31.u64;
      Call(UITextElement_FieldByIndex, 0x82C0A814);
    }
  }

  void RenderSegment() const {
    Enter(__savegprlr_29, 0x82C0A900, 128);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    BeginTree(ctx.r31.u64, ctx.r10, ctx.r9);
    while (HasElement(ctx.r31.u32, ctx.r10.u32, ctx.r9)) {
      ctx.r3.u64 = ctx.r1.u64 + 80;
      ctx.r29.u64 = Field(ctx.r10.u32, 12);
      Call(FindChainRoot_82A596F0, 0x82C0A968);
      ctx.r3.u64 = ctx.r29.u64;
      ctx.r4.u64 = Field(ctx.r30.u32, 80);
      Call(UIText_RenderElement, 0x82C0A974);
      ctx.r10.u64 = Field(ctx.r1.u32, 84);
      ctx.r11.u64 = Field(ctx.r1.u32, 80);
    }
    Leave(__restgprlr_29, 128);
  }

  void RenderCurrentObject() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    Call(ProcessAndProcessAndProcess1553_82BFFB10, 0x82C0ACE8);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess1561_82C09DD8, 0x82C0ACF0);
    Call(ProcessAndProcessAndProcess1321_82C492A0, 0x82C0ACF4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = Field(ctx.r3.u32, 0);
      Call(ProcessAndProcessAndProcess1741_82C09500, 0x82C0AD08);
      Call(ProcessAndProcessAndProcess1321_82C492A0, 0x82C0AD0C);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess1559_82C098E0, 0x82C0AD1C);
    for (uint32_t group = 0; group < 3; ++group) {
      ctx.r4.u64 = ctx.r31.u64 + group * 12;
      ctx.r3.u64 = ctx.r31.u64;
      Call(UIText_RenderSegment, 0x82C0AD28 + group * 12);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess1560_82C09968, 0x82C0AD48);
    Call(ProcessAndProcessAndProcess1554_82BFFB88, 0x82C0AD4C);
    LeaveInline(96, false);
  }

  void RenderCurrent() const {
    ctx.r11.s64 = kState;
    ctx.r3.u64 = fable2_ui_text_frame_manager(base);
    UIText_RenderCurrentObject(ctx, base);
  }

  void ChooseGroup() const {
    ctx.r9.u64 = REX_LOAD_U8(ctx.r31.u32 + 156);
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = ctx.r27.u32 & 8;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r5.u64 = Field(ctx.r31.u32, 152);
        ctx.cr6.compare<int32_t>(ctx.r5.s32, 1, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r11.s64 = kState;
          MoveToGroup(1);
        }
        return;
      }
    }
    ctx.r29.s64 = kState;
    ctx.r6.u64 = Field(ctx.r30.u32, 4);
    ctx.r7.u64 = ctx.r28.u64;
    ctx.r5.u64 = Field(ctx.r30.u32, 12);
    ctx.r4.u64 = 1;
    ctx.r3.u64 = fable2_ui_text_frame_manager(base);
    Call(ProcessAndProcessAndProcess2292_82C0A828, 0x82C0ABA8);
    ctx.r11.u64 = ctx.r3.u8;
    ctx.r5.u64 = Field(ctx.r31.u32, 152);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    const uint32_t group = ctx.cr6.eq ? 1 : 2;
    if (ctx.cr6.eq) ctx.r27.u64 |= 8;
    ctx.cr6.compare<int32_t>(ctx.r5.s32, group, ctx.xer);
    if (!ctx.cr6.eq) MoveToGroup(group);
  }

  void MoveToGroup(uint32_t group) const {
    ctx.r3.u64 = fable2_ui_text_frame_manager(base);
    ctx.r6.u64 = group;
    ctx.r4.u64 = ctx.r31.u64;
    Call(UITextElement_FieldByIndex, 0x82C0ABE8);
  }

  void Configure() const {
    Enter(__savegprlr_27, 0x82C0AA68, 144);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    const auto config = fable2_ui_text_frame_configure(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r27.u64 = config.flags;
    ctx.r11.u64 = config.color;
    ctx.r10.u64 = config.weight;
    ctx.r9.u64 = config.key;
    ctx.cr6.compare<uint32_t>(config.flags & 32, 0, ctx.xer);
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C0AB30);
    const auto capacity = fable2_ui_text_frame_capacity(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r4.u64 = capacity.weight;
    ctx.r8.u64 = capacity.unaligned;
    ctx.r28.u64 = ctx.r31.u64 + 40;
    ctx.r7.u64 = capacity.stride;
    ctx.r3.u64 = ctx.r28.u64;
    ctx.r6.u64 = capacity.quotient;
    ctx.r5.s64 = capacity.product;
    ctx.r11.u64 = capacity.slack;
    ctx.r10.u64 = capacity.aligned;
    Call(ProcessAndProcessAndProcess2290_82C09F00, 0x82C0AB5C);
    ChooseGroup();
    ctx.r6.u64 = ctx.r27.u64;
    ctx.r8.u64 = Field(ctx.r30.u32, 20);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r7.u64 = Field(ctx.r30.u32, 16);
    ctx.r5.u64 = Field(ctx.r30.u32, 4);
    ctx.r4.u64 = Field(ctx.r30.u32, 0);
    Call(ProcessAndProcessAndProcess2284_82BFFE50, 0x82C0AC04);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64 + 16;
    Call(ProcessAndVcallAndProcess10_82C0B768, 0x82C0AC10);
    ctx.r3.u64 = Field(ctx.r1.u32, 84);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Invoke(4, 0x82C0AC2C);
    Leave(__restgprlr_27, 144);
  }

  void Create() const {
    Enter(__savegprlr_28, 0x82C0AC40, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = 176;
    ctx.r29.u64 = ctx.r5.u64;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C0AC54);
    ctx.r28.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      Call(InitializeObject_82C0A368, 0x82C0AC64);
      ctx.r30.u64 = ctx.r3.u64;
    } else {
      ctx.r30.u64 = 0;
    }
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndProcessAndProcess2293_82C0AA60, 0x82C0AC7C);
    ctx.xer.ca = ctx.r30.u32 > UINT32_MAX - 4;
    ctx.r29.u64 = ctx.r30.u64 + 4;
    ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    fable2_ui_text_buffer_clear_pair(base, ctx.r31.u32, false);
    if (!ctx.cr0.eq) {
      ctx.r3.u64 = ctx.r29.u64;
      Invoke(0, 0x82C0ACA0);
    }
    ctx.r3.u64 = Field(ctx.r31.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Invoke(4, 0x82C0ACBC);
    fable2_ui_text_frame_publish(base, ctx.r31.u32, ctx.r30.u32, ctx.r29.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_28, 128);
  }

  void Initialize() const {
    EnterInline(96, false);
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C0AD84);
    ctx.r31.u64 = ctx.r3.u64;
    Call(sub_82C48FE0, 0x82C0AD8C);
    ctx.r3.u64 = 84;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C0AD94);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r6.u64 = Field(ctx.r31.u32, 24);
      ctx.r5.u64 = Field(ctx.r31.u32, 20);
      ctx.r4.u64 = Field(ctx.r31.u32, 4);
      Call(sub_82C0A420, 0x82C0ADAC);
    }
    fable2_ui_text_frame_install_manager(base, ctx.r3.u32);
    ctx.r10.s64 = -2094202880;
    ctx.r9.s64 = kRoot;
    ctx.r11.s64 = kTypes;
    ctx.r3.u64 = ctx.r9.u64;
    ctx.r4.u64 = 0;
    fable2_ui_text_frame_bind_root(base, ctx.r11.u32);
    Call(sub_82C08530, 0x82C0ADE4);
    LeaveInline(96, false);
  }

  void CreateCurrent() const {
    EnterInline(96, false);
    ctx.r11.s64 = kState;
    ctx.r5.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = fable2_ui_text_frame_manager(base);
    Call(ProcessAndProcessAndProcess2294_82C0AC38, 0x82C0AE1C);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }
};

}  // namespace

#define TEXT_FRAME_ENTRY(exposed, original, operation)     \
  extern "C" REX_FUNC(exposed) {                            \
    if (fable2::functrace::enabled()) {                     \
      __imp__##original(ctx, base);                         \
      return;                                              \
    }                                                      \
    TextFrameCall{{ctx, base}}.operation();                 \
  }
#define UI_ENTRY(address, symbol, operation) TEXT_FRAME_ENTRY(symbol, symbol, operation)
#define UI_HOOK(address, symbol, replacement)
#define UI_CALLEE(symbol, role)
#include "RustUiTextFrame.inc"
#undef UI_CALLEE
#undef UI_HOOK
#undef UI_ENTRY

TEXT_FRAME_ENTRY(fable2_rust_render_text_element, UIText_RenderElement, RenderElement)
TEXT_FRAME_ENTRY(fable2_rust_render_text_segment, UIText_RenderSegment, RenderSegment)
TEXT_FRAME_ENTRY(fable2_rust_render_current_text_object, UIText_RenderCurrentObject, RenderCurrentObject)
TEXT_FRAME_ENTRY(fable2_rust_render_current_text, UIText_RenderCurrent, RenderCurrent)
#undef TEXT_FRAME_ENTRY

#endif
