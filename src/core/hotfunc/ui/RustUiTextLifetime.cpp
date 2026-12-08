#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextLifetime.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(ProcessAndProcessAndProcess1990_82C0EEC8);

DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(AtomicIncrement3_821F7798);
DECLARE_REX_FUNC(BinarySearch_82C0BC08);
DECLARE_REX_FUNC(CopyAssign_RefCounted2_82265160);
DECLARE_REX_FUNC(Destruct20ByteNode_82C475D8);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(NoOp_Stub_829CE870);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1802_82289530);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2051_82C0B208);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2203_82C0CF68);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2506_82C0BA60);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2611_82C0CD48);
DECLARE_REX_FUNC(ProcessAndVcallAndClear3_822ADE08);
DECLARE_REX_FUNC(ProcessElements_Vcall4_82C46C10);
DECLARE_REX_FUNC(ResetTreeObj_82C474C8);
DECLARE_REX_FUNC(StoreDescriptor_Thunk_82C00008);
DECLARE_REX_FUNC(Tree_Process_Wrapper_82C47470);
DECLARE_REX_FUNC(sub_82C0BAF8);
DECLARE_REX_FUNC(sub_82C0CE28);

namespace {

constexpr int64_t kTextTables = -2113863680;

enum class Query { Values, Retain, Release };
struct EventOwner { int64_t table; uint64_t reference; bool carry; };
struct QueryResult { uint32_t record, index_offset; uint8_t status; };
struct Pair { uint32_t first, second; };
struct Tally { uint32_t previous, updated; };
struct CopiedResource { uint32_t inner, data, reference; };
struct ChildPosition { uint32_t owner, next, next_owner; };
struct UnlinkResult { uint32_t owner, previous, next; };

extern "C" {
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_font_set_child(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_text_buffer_clear_pair(uint8_t*, uint32_t, bool);
ChildPosition fable2_ui_text_resources_next(uint8_t*, uint32_t, uint32_t, uint32_t);
UnlinkResult fable2_ui_unlink_node(uint8_t*, uint32_t, uint32_t, uint32_t);
double fable2_ui_expand_float(uint32_t);
int64_t fable2_ui_text_lifetime_install_table(uint8_t*, uint32_t, uint32_t, int32_t);
void fable2_ui_text_lifetime_open_renderer(uint8_t*, uint32_t);
void fable2_ui_text_lifetime_finish_renderer(uint8_t*, uint32_t);
uint64_t fable2_ui_text_lifetime_decrement(uint8_t*, uint32_t, uint32_t);
EventOwner fable2_ui_text_lifetime_open_event(uint8_t*, uint32_t, uint64_t, uint32_t, uint32_t);
void fable2_ui_text_lifetime_attach_event(uint8_t*, uint32_t, uint32_t, uint32_t);
int64_t fable2_ui_text_lifetime_notification(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, bool);
void fable2_ui_text_lifetime_begin_query(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, bool);
QueryResult fable2_ui_text_lifetime_query_result(uint8_t*, uint32_t, uint32_t, uint32_t);
Pair fable2_ui_text_lifetime_query_values(uint8_t*, uint32_t, uint32_t, uint32_t);
Tally fable2_ui_text_lifetime_query_tally(uint8_t*, uint32_t, bool);
CopiedResource fable2_ui_text_lifetime_copy_inner(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_text_lifetime_distance(uint8_t*, uint32_t, uint32_t, const uint8_t*, uint8_t*,
                                       uint8_t*, uint8_t*);
double fable2_ui_text_lifetime_distance_root(double);
}

struct TextLifetimeCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t object, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, object, offset);
  }

  void Set(uint32_t object, uint32_t offset, uint32_t value) const {
    fable2_ui_font_set_child(base, object, offset, value);
  }

  void Compare(uint32_t value) const {
    ctx.cr6.compare<uint32_t>(value, 0, ctx.xer);
  }

  int64_t InstallTable(uint32_t object, uint32_t field, int32_t delta) const {
    return fable2_ui_text_lifetime_install_table(base, object, field, delta);
  }

  void Invoke(uint32_t slot, uint32_t resume, PPCRegister& table, PPCRegister& method) const {
    const auto callback = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, slot);
    table.u64 = callback.table;
    method.u64 = callback.method;
    ctx.ctr.u64 = callback.method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Invoke(uint32_t slot, uint32_t resume) const {
    Invoke(slot, resume, ctx.r11, ctx.r10);
  }

  void ReleaseReference(uint32_t reference, uint32_t resume) const {
    ctx.r3.u64 = reference;
    Compare(reference);
    if (!ctx.cr6.eq) Invoke(4, resume);
  }

  void ReleaseIndirectPair(uint32_t record, uint32_t field, uint32_t pair, uint32_t resume) const {
    Compare(pair);
    if (!ctx.cr6.eq) {
      ReleaseReference(Field(pair, 4), resume);
      fable2_ui_text_buffer_clear_pair(base, pair, true);
      Set(record, field, 0);
    }
  }

  void DisconnectParent(uint64_t child, uint32_t owner_field, uint32_t link, PPCFunc* unlink,
                        uint32_t resume) const {
    ctx.r11.u64 = Field(static_cast<uint32_t>(child), owner_field);
    Compare(ctx.r11.u32);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r11.u64 + link;
      ctx.r4.u64 = child;
      ctx.r10.u64 = fable2_ui_text_lifetime_decrement(base, ctx.r11.u32, link + 8);
      Call(unlink, resume);
    }
  }

  void ReleaseVector() const {
    Enter(__savegprlr_29, 0x82C0D680, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTextTables;
    ctx.r29.u64 = 0;
    ctx.r30.u64 = Field(ctx.r31.u32, 32);
    ctx.r10.s64 = InstallTable(ctx.r31.u32, 0, -21408);
    ReleaseIndirectPair(ctx.r31.u32, 32, ctx.r30.u32, 0x82C0D6C0);
    DisconnectParent(ctx.r31.u64, 28, 72, sub_82C0BAF8, 0x82C0D6F0);
    ctx.r30.u64 = ctx.r31.u64 + 36;
    ReleaseReference(Field(ctx.r31.u32, 40), 0x82C0D710);
    ctx.r11.s64 = kTextTables;
    fable2_ui_text_buffer_clear_pair(base, ctx.r30.u32, true);
    ctx.r10.s64 = kTextTables;
    ctx.r9.s64 = InstallTable(ctx.r31.u32, 4, -23676);
    ctx.r8.s64 = InstallTable(ctx.r31.u32, 0, -21116);
    Leave(__restgprlr_29, 112);
  }

  void InitializeRenderer() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTextTables;
    ctx.r30.u64 = 0;
    ctx.r10.s64 = kTextTables - 21400;
    ctx.r9.s64 = kTextTables;
    ctx.r3.u64 = ctx.r31.u64 + 68;
    ctx.r8.s64 = kTextTables - 21464;
    fable2_ui_text_lifetime_open_renderer(base, ctx.r31.u32);
    Call(AtomicIncrement3_821F7798, 0x82C0D7B0);
    fable2_ui_text_lifetime_finish_renderer(base, ctx.r31.u32);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, true);
  }

  uint32_t NextNotification(uint32_t node, uint32_t list) const {
    const auto step = fable2_ui_text_resources_next(base, node, list, 4);
    ctx.r11.u64 = step.owner;
    ctx.cr6.compare<uint32_t>(step.owner, list, ctx.xer);
    if (!ctx.cr6.eq) return 0;
    ctx.r11.u64 = step.next;
    Compare(step.next);
    if (!step.next) return 0;
    ctx.r10.u64 = step.next_owner;
    ctx.cr6.compare<uint32_t>(step.next_owner, list, ctx.xer);
    return ctx.cr6.eq ? step.next : 0;
  }

  bool NotifyChild(uint32_t node, uint32_t resume) const {
    ctx.r3.u64 = Field(node, 0);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    Invoke(4, resume);
    ctx.r3.u64 = Field(node, 0);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    Invoke(8, resume + 0x18, ctx.r9, ctx.r8);
    ctx.r7.u64 = ctx.r3.u8;
    Compare(ctx.r7.u32);
    return !ctx.cr6.eq;
  }

  void DestroyChild(uint64_t node, uint32_t resume) const {
    ctx.r3.u64 = Field(static_cast<uint32_t>(node), 0);
    Compare(ctx.r3.u32);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = 1;
      Invoke(0, resume);
      Set(static_cast<uint32_t>(node), 0, 0);
    }
    ctx.r3.u64 = node;
    Call(Free_Thunk_824FE010, resume + 0x0c);
  }

  void UpdateRenderer() const {
    Enter(__savegprlr_27, 0x82C0D9D8, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r6.u64;
    ctx.r3.u64 = Field(ctx.r31.u32, 4);
    Compare(ctx.r3.u32);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = Field(ctx.r31.u32, 16);
      ctx.r10.u64 = ctx.r11.u64 & 2;
      Compare(ctx.r10.u32);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 |= 4;
        Set(ctx.r31.u32, 16, ctx.r11.u32);
      }
    } else {
      Invoke(8, 0x82C0DA28);
      ctx.r9.u64 = ctx.r3.u8;
      ctx.r3.u64 = Field(ctx.r31.u32, 4);
      Compare(ctx.r9.u32);
      if (!ctx.cr6.eq) {
        Compare(ctx.r3.u32);
        if (!ctx.cr6.eq) {
          ctx.r4.u64 = 1;
          Invoke(0, 0x82C0DA54);
        }
        ctx.r11.u64 = 0;
        Set(ctx.r31.u32, 4, 0);
      } else {
        ctx.r4.u64 = ctx.r30.u64;
        Invoke(4, 0x82C0DA78);
        ctx.r9.u64 = Field(ctx.r31.u32, 4);
        ctx.r11.s64 = kTextTables;
        ctx.r27.u64 = ctx.r31.u64 + 36;
        ctx.r28.s64 = fable2_ui_text_lifetime_notification(
            base, ctx.r1.u32 + 80, ctx.r9.u32, ctx.r29.u32, ctx.r28.u32, true);
        ctx.r31.u64 = Field(ctx.r31.u32, 36);
        Compare(ctx.r31.u32);
        if (!ctx.cr6.eq) ctx.r29.u64 = 0;
        while (!ctx.cr6.eq) {
          ctx.r30.u64 = NextNotification(ctx.r31.u32, ctx.r27.u32);
          if (NotifyChild(ctx.r31.u32, 0x82C0DAF4)) {
            ctx.r4.u64 = ctx.r31.u64;
            ctx.r3.u64 = ctx.r27.u64;
            Call(ProcessAndProcessAndProcess1817_82C55338, 0x82C0DB24);
            DestroyChild(ctx.r31.u64, 0x82C0DB44);
          }
          ctx.r31.u64 = ctx.r30.u64;
          Compare(ctx.r30.u32);
        }
        Set(ctx.r1.u32, 80, ctx.r28.u32);
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(StoreDescriptor_Thunk_82C00008, 0x82C0DB68);
      }
    }
    Leave(__restgprlr_27, 144);
  }

  void UnlinkChild(uint32_t node, uint32_t list, uint32_t link, PPCRegister& owner) const {
    const auto detached = fable2_ui_unlink_node(base, list, node, link);
    owner.u64 = detached.owner;
    ctx.cr6.compare<uint32_t>(detached.owner, list, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r10.u64 = detached.previous;
      ctx.r11.u64 = detached.next;
      Compare(detached.next);
    }
  }

  void UpdateChildren() const {
    Enter(__savegprlr_26, 0x82C0DD50, 160);
    ctx.r11.s64 = kTextTables;
    ctx.r28.u64 = Field(ctx.r3.u32, 12);
    ctx.r30.u64 = 0;
    ctx.r29.u64 = ctx.r3.u64 + 12;
    ctx.r26.s64 = fable2_ui_text_lifetime_notification(
        base, ctx.r1.u32 + 80, 0, ctx.r4.u32, ctx.r3.u32, false);
    Compare(ctx.r28.u32);
    while (!ctx.cr6.eq) {
      ctx.r31.u64 = ctx.r28.u64 + 4;
      ctx.r27.u64 = NextNotification(ctx.r28.u32, ctx.r29.u32);
      if (NotifyChild(ctx.r28.u32, 0x82C0DDD0)) {
        UnlinkChild(ctx.r28.u32, ctx.r29.u32, 4, ctx.r11);
        DestroyChild(ctx.r28.u64, 0x82C0DE78);
      }
      ctx.r28.u64 = ctx.r27.u64;
      Compare(ctx.r27.u32);
    }
    Set(ctx.r1.u32, 80, ctx.r26.u32);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(StoreDescriptor_Thunk_82C00008, 0x82C0DE9C);
    Leave(__restgprlr_26, 160);
  }

  void QueryResource(Query operation, uint32_t resume) const {
    const bool values = operation == Query::Values;
    const uint32_t key_slot = values ? 156 : 140;
    if (values) {
      Enter(__savegprlr_29, 0x82C0DEB0, 128);
      ctx.r30.u64 = ctx.r5.u64;
      ctx.r29.u64 = ctx.r6.u64;
    } else {
      EnterInline(112, false);
      ctx.r31.u64 = Field(ctx.r3.u32, 4);
    }
    fable2_ui_text_lifetime_begin_query(base, ctx.r1.u32 + key_slot, ctx.r4.u32, ctx.r30.u32,
                                       ctx.r29.u32, values);
    if (values) ctx.r11.u64 = Field(ctx.r3.u32, 4);
    const uint32_t table_owner = values ? ctx.r11.u32 : ctx.r31.u32;
    Compare(table_owner);
    if (!ctx.cr6.eq) {
      ctx.r31.u64 = static_cast<uint64_t>(table_owner) + (values ? 80u : 0u);
      ctx.r5.u64 = ctx.r1.u64 + 80;
      ctx.r4.u64 = ctx.r1.u64 + key_slot;
      ctx.r3.u64 = ctx.r31.u64;
      Call(BinarySearch_82C0BC08, resume);
      const auto result =
          fable2_ui_text_lifetime_query_result(base, ctx.r31.u32, ctx.r1.u32 + 80, ctx.r3.u32);
      ctx.r10.u64 = result.status;
      Compare(result.status);
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = result.index_offset;
        ctx.r11.u64 = result.record;
        Compare(result.record);
        if (!ctx.cr6.eq && values) {
          const auto pair =
              fable2_ui_text_lifetime_query_values(base, result.record, ctx.r30.u32, ctx.r29.u32);
          ctx.r10.u64 = pair.first;
          ctx.r9.u64 = pair.second;
        } else if (!ctx.cr6.eq) {
          const bool retain = operation == Query::Retain;
          const auto tally = fable2_ui_text_lifetime_query_tally(base, result.record, retain);
          if (!retain) Compare(tally.previous);
          ctx.r10.u64 = retain || tally.previous != 0 ? tally.updated : 0;
        }
      }
    }
    if (values) Leave(__restgprlr_29, 128);
    else LeaveInline(112, false);
  }

  void ConstructEvent() const {
    Enter(__savegprlr_28, 0x82C0E018, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = kTextTables;
    ctx.r11.u64 = 0;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r31.u64 + 12;
    const auto event =
        fable2_ui_text_lifetime_open_event(base, ctx.r31.u32, ctx.r28.u64, ctx.r5.u32, ctx.r6.u32);
    ctx.r9.s64 = event.table;
    ctx.xer.ca = event.carry;
    ctx.r29.u64 = event.reference;
    ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      ctx.r3.u64 = ctx.r29.u64;
      Invoke(0, 0x82C0E064);
    }
    ReleaseReference(Field(ctx.r30.u32, 4), 0x82C0E080);
    fable2_ui_text_lifetime_attach_event(base, ctx.r30.u32, ctx.r28.u32, ctx.r29.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_28, 128);
  }

  void DestroyEvent() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTextTables;
    ctx.r30.u64 = ctx.r31.u64 + 12;
    ctx.r10.s64 = InstallTable(ctx.r31.u32, 0, -21344);
    ReleaseReference(Field(ctx.r31.u32, 16), 0x82C0E0DC);
    ctx.r11.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    fable2_ui_text_buffer_clear_pair(base, ctx.r30.u32, true);
    Call(StoreDescriptor_Thunk_82C00008, 0x82C0E0F0);
    LeaveInline(112, true);
  }

  void SelectRegistry() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = Field(ctx.r3.u32, 8);
      ctx.r3.u64 = ctx.r11.u64 + 572;
    } else {
      ctx.r4.u64 = Field(ctx.r3.u32, 12);
      Compare(ctx.r4.u32);
      uint64_t result = 0;
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(ProcessAndProcessAndProcess2203_82C0CF68, 0x82C0E148);
        ctx.r11.u64 = Field(ctx.r1.u32, 80);
        Compare(ctx.r11.u32);
        uint32_t release = 0x82C0E1A0;
        if (!ctx.cr6.eq) {
          ctx.r31.u64 = ctx.r11.u64;
          ctx.cr6.compare<int32_t>(ctx.r30.s32, 2, ctx.xer);
          if (ctx.cr6.eq) {
            release = 0x82C0E168;
            result = ctx.r31.u64 + 40;
          } else {
            ctx.r11.u64 = Field(ctx.r11.u32, 52);
            Compare(ctx.r11.u32);
            if (!ctx.cr6.eq) {
              ctx.cr6.compare<int32_t>(ctx.r30.s32, 1, ctx.xer);
              if (ctx.cr6.eq) {
                release = 0x82C0E190;
                ctx.r31.u64 = ctx.r11.u64 + 40;
                result = ctx.r31.u64;
              }
            }
          }
        }
        ctx.r3.u64 = ctx.r1.u64 + 80;
        Call(ProcessAndVcallAndClear3_822ADE08, release);
      }
      ctx.r3.u64 = result;
    }
    LeaveInline(112, true);
  }

  void InvokeRegistry(PPCFunc* target, uint32_t save, uint32_t resume) const {
    if (save) Enter(__savegprlr_29, save, 112);
    else EnterInline(112, true);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    if (save) ctx.r29.u64 = ctx.r7.u64;
    ctx.r4.u64 = ctx.r6.u64;
    Invoke(68, resume);
    Compare(ctx.r3.u32);
    if (!ctx.cr6.eq) {
      if (save) ctx.r6.u64 = ctx.r29.u64;
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r31.u64;
      Call(target, resume + (save ? 0x18 : 0x14));
    }
    if (save) Leave(__restgprlr_29, 112);
    else LeaveInline(112, true);
  }

  void CopyInnerResource() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    const auto copy = fable2_ui_text_lifetime_copy_inner(base, ctx.r31.u32, ctx.r4.u32);
    ctx.r11.u64 = copy.inner;
    Compare(copy.inner);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = copy.data;
      ctx.r3.u64 = copy.reference;
      Compare(copy.reference);
      if (!ctx.cr6.eq) Invoke(0, 0x82C0E264);
    }
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  double MeasureDistance(uint32_t point, uint8_t* reference, uint8_t* delta, uint8_t* dot) const {
    ctx.fpscr.enableFlushMode();
    const auto bits = fable2_ui_text_lifetime_distance(
        base, point, ctx.r1.u32 - 16, ctx.v1.u8, reference, delta, dot);
    ctx.fpscr.disableFlushModeUnconditional();
    return fable2_ui_expand_float(bits);
  }

  void Distance() const {
    ctx.r11.u64 = 592;
    ctx.r10.u64 = ctx.r1.u64 - 16;
    ctx.r9.u64 = ctx.r4.u8;
    Compare(ctx.r9.u32);
    ctx.f0.f64 = MeasureDistance(ctx.r3.u32 + 592, ctx.v63.u8, ctx.v62.u8, ctx.v61.u8);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = Field(ctx.r3.u32, 72);
      ctx.r10.u64 = ctx.r3.u64 + 72;
      Compare(ctx.r11.u32);
      if (!ctx.cr6.eq) ctx.r9.u64 = 48;
      while (!ctx.cr6.eq) {
        ctx.r8.u64 = ctx.r1.u64 - 16;
        ctx.f13.f64 = MeasureDistance(ctx.r11.u32 + 48, ctx.v60.u8, ctx.v59.u8, ctx.v58.u8);
        ctx.cr6.compare(ctx.f13.f64, ctx.f0.f64);
        if (!ctx.cr6.gt) ctx.f0.f64 = ctx.f13.f64;
        const auto next = fable2_ui_text_resources_next(base, ctx.r11.u32, ctx.r10.u32, 16);
        ctx.r8.u64 = next.owner;
        ctx.r11.u64 = next.next;
        if (next.next) {
          ctx.r8.u64 = next.next_owner;
          if (next.next_owner != ctx.r10.u32) ctx.r11.u64 = 0;
        }
        Compare(ctx.r11.u32);
      }
    }
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = fable2_ui_text_lifetime_distance_root(ctx.f0.f64);
  }

  void DistanceWrapped() const {
    ctx.r3.u64 = Field(ctx.r3.u32, 8);
    sub_82C0E288(ctx, base);
  }

  void LookupTree() const {
    Enter(__savegprlr_28, 0x82C0E550, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    // The zero register is set after the tree initializer returns.
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ResetTreeObj_82C474C8, 0x82C0E568);
    ctx.r30.u64 = 0;
    FinishKey(ctx.r29.u64, ctx.r28.u32, 0x82C0E578);
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r31.u64 + 4;
    Call(ProcessElements_Vcall4_82C46C10, 0x82C0E5A0);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Compare(ctx.r11.u32);
    if (ctx.cr6.eq) {
      Call(ProcessAndProcessAndProcess2051_82C0B208, 0x82C0E5B4);
      ctx.r3.u64 = 0;
    } else {
      ctx.r31.u64 = Field(ctx.r11.u32, 20);
      Call(ProcessAndProcessAndProcess2051_82C0B208, 0x82C0E5C8);
      ctx.r3.u64 = ctx.r31.u64;
    }
    Leave(__restgprlr_28, 160);
  }

  void FinishKey(uint64_t input, uint32_t key, uint32_t retain) const {
    ctx.r3.u64 = ctx.r1.u64 + 104;
    Set(ctx.r1.u32, 100, 0);
    Call(AtomicIncrement3_821F7798, retain);
    Set(ctx.r1.u32, 108, 0);
    ctx.r4.u64 = input;
    ctx.r3.u64 = ctx.r1.u64 + 104;
    Call(CopyAssign_RefCounted2_82265160, retain + 0x10);
    Set(ctx.r1.u32, 108, key);
    ctx.r6.u64 = ctx.r1.u64 + 80;
    ctx.r5.u64 = ctx.r6.u64;
  }

  void RemoveTree() const {
    Enter(__savegprlr_28, 0x82C0E5E0, 160);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ResetTreeObj_82C474C8, 0x82C0E5F8);
    ctx.r28.u64 = 0;
    FinishKey(ctx.r31.u64, ctx.r29.u32, 0x82C0E608);
    ctx.r29.u64 = ctx.r30.u64 + 4;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessElements_Vcall4_82C46C10, 0x82C0E634);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r29.u64;
    Call(Tree_Process_Wrapper_82C47470, 0x82C0E648);
    ctx.r3.u64 = Field(ctx.r31.u32, 20);
    Compare(ctx.r3.u32);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = 1;
      Invoke(4, 0x82C0E668);
    }
    ctx.r3.u64 = 0;
    Set(ctx.r31.u32, 20, 0);
    Compare(0);
    ctx.r3.u64 = ctx.r31.u64 + 24;
    Call(DestructRefCounted_82214F08, 0x82C0E698);
    ctx.r3.u64 = ctx.r31.u64;
    Call(NoOp_Stub_829CE870, 0x82C0E6A0);
    ctx.r3.u64 = ctx.r31.u64;
    Call(Free_Thunk_824FE010, 0x82C0E6A8);
    ctx.r3.u64 = Field(ctx.r1.u32, 100);
    Compare(ctx.r3.u32);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = 1;
      Invoke(4, 0x82C0E6C8);
      Set(ctx.r1.u32, 100, 0);
    }
    ctx.r3.u64 = ctx.r1.u64 + 104;
    Call(DestructRefCounted_82214F08, 0x82C0E6D4);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(NoOp_Stub_829CE870, 0x82C0E6DC);
    Leave(__restgprlr_28, 160);
  }

  void DestroyEntry() const {
    Enter(__savegprlr_28, 0x82C0E6F0, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTextTables;
    ctx.r29.u64 = 0;
    ctx.r30.u64 = Field(ctx.r31.u32, 132);
    ctx.r10.s64 = InstallTable(ctx.r31.u32, 0, -21452);
    ReleaseIndirectPair(ctx.r31.u32, 132, ctx.r30.u32, 0x82C0E730);
    ctx.r28.u64 = ctx.r31.u64 + 120;
    DisconnectParent(ctx.r31.u64, 120, 28, ProcessAndProcessAndProcess2506_82C0BA60, 0x82C0E764);
    ctx.r3.u64 = Field(ctx.r31.u32, 128);
    Compare(ctx.r3.u32);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = Field(ctx.r31.u32, 72);
      Call(ProcessAndProcessAndProcess2507_82C0DF98, 0x82C0E778);
      Set(ctx.r31.u32, 128, 0);
    }
    ReleaseReference(Field(ctx.r28.u32, 4), 0x82C0E798);
    ctx.r11.s64 = kTextTables;
    fable2_ui_text_buffer_clear_pair(base, ctx.r28.u32, true);
    ctx.r30.u64 = ctx.r31.u64 + 76;
    ctx.r10.s64 = InstallTable(ctx.r31.u32, 108, -23676);
    ReleaseReference(Field(ctx.r31.u32, 80), 0x82C0E7CC);
    fable2_ui_text_buffer_clear_pair(base, ctx.r30.u32, true);
    ctx.r3.u64 = ctx.r31.u64 + 4;
    Call(ProcessAndProcessAndProcess1802_82289530, 0x82C0E7DC);
    ctx.r11.s64 = kTextTables;
    ctx.r10.s64 = InstallTable(ctx.r31.u32, 0, -23664);
    Leave(__restgprlr_28, 128);
  }

  void DestroyContainer(bool extended, uint32_t save) const {
    const uint32_t frame = extended ? 144 : 128;
    Enter(extended ? __savegprlr_26 : __savegprlr_27, save, frame);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTextTables;
    ctx.r28.u64 = 0;
    const uint32_t owned_pair = extended ? 60 : 56;
    ctx.r31.u64 = Field(ctx.r27.u32, owned_pair);
    ctx.r10.s64 = InstallTable(ctx.r27.u32, 0, extended ? -21176 : -21148);
    ReleaseIndirectPair(ctx.r27.u32, owned_pair, ctx.r31.u32, save + 0x40);
    if (extended) ctx.r26.u64 = ctx.r27.u64 + 52;
    DisconnectParent(ctx.r27.u64, 52, extended ? 28 : 60, sub_82C0BAF8, save + (extended ? 0x74 : 0x70));
    ctx.r29.u64 = Field(ctx.r27.u32, 28);
    ctx.r31.u64 = ctx.r27.u64 + 28;
    Compare(ctx.r29.u32);
    const uint32_t child_pair = extended ? 120 : 52;
    const uint32_t child_link = extended ? 84 : 16;
    while (!ctx.cr6.eq) {
      ctx.r30.u64 = ctx.r29.u64 + child_pair;
      ReleaseReference(Field(ctx.r29.u32, child_pair + 4), save + (extended ? 0xa4 : 0xa0));
      fable2_ui_text_buffer_clear_pair(base, ctx.r30.u32, true);
      ctx.r9.u64 = ctx.r29.u64 + child_link;
      ctx.r11.u64 = fable2_ui_text_lifetime_decrement(base, ctx.r31.u32, 8);
      UnlinkChild(ctx.r29.u32, ctx.r31.u32, child_link, ctx.r10);
      ctx.r29.u64 = Field(ctx.r31.u32, 0);
      Compare(ctx.r29.u32);
    }
    ctx.r3.u64 = ctx.r27.u64 + (extended ? 96 : 60);
    Call(DestructRefCounted_82214F08, save + (extended ? 0x134 : 0x130));
    if (extended) {
      ReleaseReference(Field(ctx.r26.u32, 4), 0x82C0E948);
      fable2_ui_text_buffer_clear_pair(base, ctx.r26.u32, true);
    }
    ctx.r31.u64 = ctx.r27.u64 + 40;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82C0CE28, save + (extended ? 0x164 : 0x13c));
    ctx.r11.s64 = kTextTables;
    ctx.r3.u64 = ctx.r31.u64 + 4;
    ctx.r10.s64 = InstallTable(ctx.r27.u32, 40, -21216);
    Call(Destruct20ByteNode_82C475D8, save + (extended ? 0x178 : 0x150));
    ctx.r9.s64 = kTextTables;
    ctx.r8.s64 = kTextTables;
    ctx.r7.s64 = InstallTable(ctx.r27.u32, 4, -23676);
    ctx.r6.s64 = InstallTable(ctx.r27.u32, 0, extended ? -23624 : -14068);
    Leave(extended ? __restgprlr_26 : __restgprlr_27, frame);
  }

  void ConstructWrapped() const {
    EnterInline(96, false);
    ctx.r9.u64 = Field(ctx.r4.u32, 8);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = Field(ctx.r4.u32, 4);
    Call(ProcessAndProcessAndProcess1990_82C0EEC8, 0x82C0F220);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)           \
  extern "C" REX_FUNC(symbol) {                             \
    if (fable2::functrace::enabled()) {                      \
      __imp__##symbol(ctx, base);                           \
      return;                                              \
    }                                                      \
    TextLifetimeCall{{ctx, base}}.operation(__VA_ARGS__);    \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiTextLifetime.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
