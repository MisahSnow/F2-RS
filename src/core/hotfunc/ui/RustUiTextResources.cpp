#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <cstring>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextResources.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(AtomicIncrement3_821F7798);
DECLARE_REX_FUNC(CopyAssign_RefCounted2_82265160);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(FindChainValue_82C469F0);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(NoOp_Stub_829CE870);
DECLARE_REX_FUNC(ProcessVcall3_82C46F80);
DECLARE_REX_FUNC(ResetTreeObj_82C474C8);
DECLARE_REX_FUNC(Tree_GetOrCreate_82C46CF8);
DECLARE_REX_FUNC(Tree_Process_Wrapper_82C47470);
DECLARE_REX_FUNC(sub_82C0C568);
DECLARE_REX_FUNC(sub_82C1B180);

namespace {

struct ChildPosition { uint32_t owner, next, next_owner; };
struct Retirement { uint32_t flags, first; bool release; };
struct Descriptor { int64_t base, table; uint32_t owned; };
struct ResourcePair { uint32_t value, reference; };
struct ChildVector { uint8_t active; uint32_t receiver; };
struct Bounds { double low, high; uint32_t registers[12][4]; };
struct ChildStatus { uint32_t output; bool force_active; uint32_t count; };
struct UnlinkResult { uint32_t owner, previous, next; };
struct AppendResult {
  uint32_t tested, owner, previous_tail, tail_after_link;
  uint64_t count;
  bool owner_was_set, used_existing_tail;
};

extern "C" {
ChildPosition fable2_ui_text_resources_next(uint8_t*, uint32_t, uint32_t, uint32_t);
Retirement fable2_ui_text_resources_retirement(uint8_t*, uint32_t);
Descriptor fable2_ui_text_resources_descriptor(uint8_t*, uint32_t, bool);
Descriptor fable2_ui_text_resources_construct(uint8_t*, uint32_t);
void fable2_ui_text_resources_finish_registry(uint8_t*, uint32_t);
void fable2_ui_text_resources_set_node(uint8_t*, uint32_t, uint32_t, uint32_t);
ResourcePair fable2_ui_text_resources_copy_pair(uint8_t*, uint32_t, uint32_t, uint32_t);
ChildVector fable2_ui_text_resources_child_vector(uint8_t*, uint32_t, const uint8_t*);
void fable2_ui_text_resources_write_vector(uint8_t*, uint32_t, const uint8_t*);
void fable2_ui_text_resources_read_vector(uint8_t*, uint32_t, uint8_t*);
Bounds fable2_ui_text_resources_bounds(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
ChildStatus fable2_ui_text_resources_child_status(uint8_t*, uint32_t);
uint32_t fable2_ui_text_resources_write_status(uint8_t*, uint32_t, uint32_t, uint32_t, uint8_t);
UnlinkResult fable2_ui_unlink_node(uint8_t*, uint32_t, uint32_t, uint32_t);
AppendResult fable2_ui_append_link(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_font_set_child(uint8_t*, uint32_t, uint32_t, uint32_t);
}

struct TextResourcesCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t record, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, record, offset);
  }

  void Set(uint32_t record, uint32_t offset, uint32_t value) const {
    fable2_ui_font_set_child(base, record, offset, value);
  }

  void Invoke(uint32_t slot, uint32_t resume) const {
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    ctx.ctr.u64 = method.method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void BeginChildren() const {
    ctx.r31.u64 = Field(ctx.r3.u32, 28);
    ctx.r30.u64 = ctx.r3.u64 + 28;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
  }

  void AdvanceChild(uint32_t link, PPCRegister& owner) const {
    const auto position = fable2_ui_text_resources_next(base, ctx.r31.u32, ctx.r30.u32, link);
    owner.u64 = position.owner;
    ctx.cr6.compare<uint32_t>(owner.u32, ctx.r30.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r31.u64 = 0;
    } else {
      ctx.r31.u64 = position.next;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (ctx.cr6.eq) return;
      ctx.r11.u64 = position.next_owner;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
      if (!ctx.cr6.eq) ctx.r31.u64 = 0;
    }
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
  }

  void RetireChildren() const {
    Enter(__savegprlr_28, 0x82C0C740, 128);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r28.u64 + 20;
    ctx.r3.u64 = Field(ctx.r28.u32, 20);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.r31.u64 = 0;
    while (!ctx.cr6.eq) {
      const auto position = fable2_ui_text_resources_next(base, ctx.r3.u32, ctx.r30.u32, 56);
      ctx.r11.u64 = position.owner;
      ctx.r5.u64 = ctx.r3.u64 + 56;
      ctx.r29.u64 = 0;
      if (position.owner == ctx.r30.u32) {
        ctx.r11.u64 = position.next;
        if (position.next != 0) ctx.r10.u64 = position.next_owner;
        if (!position.next || position.next_owner == ctx.r30.u32) ctx.r29.u64 = position.next;
      }
      const auto retirement = fable2_ui_text_resources_retirement(base, ctx.r3.u32);
      ctx.r11.u64 = retirement.flags;
      ctx.r10.u64 = ~ctx.r11.u64;
      ctx.r9.u64 = !retirement.release;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (retirement.release) {
        ctx.r8.u64 = retirement.first;
        ctx.r6.u64 = ctx.r3.u64 + 36;
        ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) ctx.r7.u64 = ctx.r28.u64 + 12;
        while (!ctx.cr6.eq) {
          const auto detached = fable2_ui_unlink_node(base, ctx.r6.u32, ctx.r8.u32, 4);
          ctx.r11.u64 = ctx.r8.u64 + 4;
          if (detached.owner == ctx.r6.u32) ctx.r9.u64 = detached.previous;
          const auto appended = fable2_ui_append_link(base, ctx.r7.u32, ctx.r8.u32, 4, false);
          ctx.r10.u64 = appended.tested;
          if (appended.used_existing_tail) {
            ctx.r10.u64 = appended.previous_tail;
            ctx.r9.u64 = appended.tail_after_link;
          }
          ctx.r8.u64 = Field(ctx.r6.u32, 0);
          ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
        }
        const auto detached = fable2_ui_unlink_node(base, ctx.r30.u32, ctx.r3.u32, 56);
        ctx.r11.u64 = detached.owner;
        if (detached.owner == ctx.r30.u32) ctx.r10.u64 = detached.previous;
        ctx.r4.u64 = 1;
        Invoke(48, 0x82C0C904);
      }
      ctx.r3.u64 = ctx.r29.u64;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    }
    Leave(__restgprlr_28, 128);
  }

  void DefaultBounds() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_29, 0x82C0CA20);
    ctx.fpscr.disableFlushMode();
    const auto bounds =
        fable2_ui_text_resources_bounds(base, ctx.r1.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32);
    ctx.f0.f64 = bounds.low;
    ctx.f13.f64 = bounds.high;
    ctx.r31.u64 = ctx.r1.u64 - 40;
    ctx.r30.u64 = ctx.r1.u64 - 36;
    ctx.r29.u64 = ctx.r30.u64;
    ctx.r11.u64 = ctx.r1.u64 - 44;
    ctx.r10.u64 = ctx.r1.u64 - 48;
    ctx.r9.u64 = ctx.r30.u64;
    ctx.r8.u64 = ctx.r31.u64;
    ctx.r7.u64 = ctx.r31.u64;
    PPCRegister& result = ctx.r3;
    result.u64 = 1;
    uint8_t* vectors[] = {ctx.v52.u8, ctx.v53.u8, ctx.v54.u8, ctx.v55.u8, ctx.v56.u8, ctx.v57.u8,
                          ctx.v58.u8, ctx.v59.u8, ctx.v60.u8, ctx.v61.u8, ctx.v62.u8, ctx.v63.u8};
    for (uint32_t index = 0; index < 12; ++index) {
      std::memcpy(vectors[index], bounds.registers[index], sizeof(bounds.registers[index]));
    }
    __restgprlr_29(ctx, base);
  }

  void DefaultChildBounds() const {
    ctx.r3.u64 = Field(ctx.r3.u32, 8);
    sub_82C0CA18(ctx, base);
  }

  void InitializeRegistry() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    Call(AtomicIncrement3_821F7798, 0x82C0CCB4);
    ctx.r30.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64 + 8;
    Set(ctx.r31.u32, 4, 0);
    Call(ResetTreeObj_82C474C8, 0x82C0CCC4);
    fable2_ui_text_resources_finish_registry(base, ctx.r31.u32);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, true);
  }

  void InsertNode() const {
    Enter(__savegprlr_26, 0x82C0CD50, 144);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = 32;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r6.u64;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C0CD6C);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      Call(ResetTreeObj_82C474C8, 0x82C0CD7C);
      ctx.r26.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64 + 24;
      Set(ctx.r31.u32, 20, 0);
      Call(AtomicIncrement3_821F7798, 0x82C0CD8C);
      Set(ctx.r31.u32, 28, 0);
    } else {
      ctx.r31.u64 = 0;
    }
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64 + 24;
    Call(CopyAssign_RefCounted2_82265160, 0x82C0CDA4);
    fable2_ui_text_resources_set_node(base, ctx.r31.u32, ctx.r28.u32, ctx.r27.u32);
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r30.u64 + 4;
    Call(Tree_GetOrCreate_82C46CF8, 0x82C0CDBC);
    Leave(__restgprlr_26, 144);
  }

  void NotifyTree() const {
    Enter(__savegprlr_29, 0x82C0CDD0, 112);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r30.u64 + 4;
    ctx.r3.u64 = ctx.r29.u64;
    Call(FindChainValue_82C469F0, 0x82C0CDE4);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = Field(ctx.r31.u32, 20);
      Invoke(0, 0x82C0CE04);
      ctx.r5.u64 = ctx.r31.u64;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r29.u64;
      Call(ProcessVcall3_82C46F80, 0x82C0CE14);
      ctx.r31.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    }
    Leave(__restgprlr_29, 112);
  }

  void ClearTree() const {
    Enter(__savegprlr_28, 0x82C0CE30, 128);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r29.u64 + 4;
    ctx.r3.u64 = ctx.r30.u64;
    Call(FindChainValue_82C469F0, 0x82C0CE44);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.r28.u64 = 0;
    while (!ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r31.u64;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r30.u64;
      Call(Tree_Process_Wrapper_82C47470, 0x82C0CE64);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = Field(ctx.r31.u32, 20);
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r4.u64 = 1;
          Invoke(4, 0x82C0CE8C);
          Set(ctx.r31.u32, 20, 0);
        }
        ctx.r3.u64 = ctx.r31.u64 + 24;
        Call(DestructRefCounted_82214F08, 0x82C0CE98);
        ctx.r3.u64 = ctx.r31.u64;
        Call(NoOp_Stub_829CE870, 0x82C0CEA0);
        ctx.r3.u64 = ctx.r31.u64;
        Call(Free_Thunk_824FE010, 0x82C0CEA8);
      }
      ctx.r3.u64 = ctx.r30.u64;
      Call(FindChainValue_82C469F0, 0x82C0CEB0);
      ctx.r31.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    }
    Leave(__restgprlr_28, 128);
  }

  void Construct() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    const auto initial = fable2_ui_text_resources_descriptor(base, ctx.r31.u32, false);
    ctx.r11.s64 = initial.base;
    ctx.r3.u64 = ctx.r31.u64 + 4;
    ctx.r10.s64 = initial.table;
    Call(ProcessAndProcessAndProcess1864_821D5BA0, 0x82C0CEF0);
    const auto initialized = fable2_ui_text_resources_construct(base, ctx.r31.u32);
    ctx.r11.u64 = 0;
    ctx.r9.s64 = initialized.base;
    ctx.r8.u64 = 1;
    ctx.r7.s64 = initialized.table;
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void CopyPair(uint32_t offset, uint32_t resume) const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    const auto pair = fable2_ui_text_resources_copy_pair(base, ctx.r31.u32, ctx.r4.u32, offset);
    ctx.r11.u64 = pair.value;
    ctx.r3.u64 = pair.reference;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Invoke(0, resume);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void ApplyVector() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_29, 0x82C0CFC8);
    ctx.r12.s64 = -48;
    fable2_ui_text_resources_write_vector(base, ctx.r1.u32 - 48, ctx.v127.u8);
    Frame(128);
    ctx.r11.u64 = 80;
    std::memcpy(ctx.v127.u8, ctx.v1.u8, 16);
    BeginChildren();
    fable2_ui_text_resources_write_vector(base, ctx.r3.u32 + 80, ctx.v127.u8);
    if (!ctx.cr6.eq) ctx.r29.u64 = 144;
    while (!ctx.cr6.eq) {
      const auto delivery = fable2_ui_text_resources_child_vector(base, ctx.r31.u32, ctx.v127.u8);
      ctx.r11.u64 = delivery.active;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = delivery.receiver;
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          std::memcpy(ctx.v1.u8, ctx.v127.u8, 16);
          Invoke(44, 0x82C0D024);
        }
      }
      AdvanceChild(84, ctx.r11);
    }
    ctx.r1.u64 += 128;
    ctx.r0.s64 = -48;
    fable2_ui_text_resources_read_vector(base, ctx.r1.u32 - 48, ctx.v127.u8);
    __restgprlr_29(ctx, base);
  }

  void AnyChild(uint32_t link, uint32_t slot, uint32_t resume) const {
    EnterInline(112, true);
    BeginChildren();
    bool found = false;
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Invoke(slot, resume);
      ctx.r9.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        found = true;
        break;
      }
      AdvanceChild(link, ctx.r11);
    }
    ctx.r3.u64 = found;
    LeaveInline(112, true);
  }

  void VisitChild(uint32_t link, uint32_t slot, uint32_t save, uint32_t resume) const {
    if (save) Enter(__savegprlr_28, save, 128);
    else EnterInline(112, true);
    if (save) {
      ctx.r29.u64 = ctx.r4.u64;
      ctx.r28.u64 = ctx.r5.u64;
    }
    BeginChildren();
    while (!ctx.cr6.eq) {
      if (save) {
        ctx.r5.u64 = ctx.r28.u64;
        ctx.r4.u64 = ctx.r29.u64;
      }
      ctx.r3.u64 = ctx.r31.u64;
      Invoke(slot, resume);
      AdvanceChild(link, ctx.r9);
    }
    if (save) Leave(__restgprlr_28, 128);
    else LeaveInline(112, true);
  }

  void Refresh() const {
    Enter(__savegprlr_28, 0x82C0D490, 128);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r29.u64 + 40;
    Call(ProcessAndProcessAndProcess869_82C0CDC8, 0x82C0D4A0);
    ctx.r30.u64 = ctx.r29.u64 + 28;
    ctx.r31.u64 = Field(ctx.r29.u32, 28);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.r28.u64 = 1;
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64 + 40;
      Call(ProcessAndProcessAndProcess869_82C0CDC8, 0x82C0D4BC);
      const auto status = fable2_ui_text_resources_child_status(base, ctx.r31.u32);
      ctx.r11.u64 = status.output;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = status.count;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
        if (status.force_active) {
          fable2_ui_text_resources_write_status(base, ctx.r31.u32, 60, 12, 1);
        } else {
          ctx.r3.u64 = ctx.r31.u64;
          Invoke(8, 0x82C0D4E8);
          ctx.r9.u64 = fable2_ui_text_resources_write_status(base, ctx.r31.u32, 60, 12, ctx.r3.u8);
        }
      }
      AdvanceChild(16, ctx.r11);
    }
    ctx.r11.u64 = Field(ctx.r29.u32, 56);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r29.u64;
      Invoke(4, 0x82C0D548);
      ctx.r9.u64 = fable2_ui_text_resources_write_status(base, ctx.r29.u32, 56, 8, ctx.r3.u8);
    }
    Leave(__restgprlr_28, 128);
  }

  void ClearChildren() const {
    Enter(__savegprlr_29, 0x82C0D560, 112);
    ctx.r29.u64 = ctx.r3.u64;
    BeginChildren();
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64 + 40;
      Call(sub_82C0CE28, 0x82C0D580);
      AdvanceChild(16, ctx.r11);
    }
    ctx.r3.u64 = ctx.r29.u64 + 40;
    Call(sub_82C0CE28, 0x82C0D5B8);
    Leave(__restgprlr_29, 112);
  }

  void Destroy() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    const auto init = fable2_ui_text_resources_descriptor(base, ctx.r31.u32, true);
    ctx.r11.s64 = init.base;
    ctx.r10.s64 = init.table;
    ctx.r30.u64 = init.owned;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Call(sub_82C1B180, 0x82C0DCF8);
      ctx.r3.u64 = ctx.r30.u64;
      Call(Free_Thunk_824FE010, 0x82C0DD00);
    }
    ctx.r11.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Set(ctx.r31.u32, 4, 0);
    Call(sub_82C0C568, 0x82C0DD10);
    ctx.r10.u64 = Field(ctx.r31.u32, 20);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82C0C738, 0x82C0DD24);
      ctx.r11.u64 = Field(ctx.r31.u32, 20);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    }
    LeaveInline(112, true);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)           \
  extern "C" REX_FUNC(symbol) {                             \
    if (fable2::functrace::enabled()) {                      \
      __imp__##symbol(ctx, base);                           \
      return;                                              \
    }                                                      \
    TextResourcesCall{{ctx, base}}.operation(__VA_ARGS__);   \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiTextResources.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
