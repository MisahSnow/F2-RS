#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextProvider.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(Construct16Byte_82275368);
DECLARE_REX_FUNC(Construct20ByteNode_82C474E0);
DECLARE_REX_FUNC(CopyAssign_RefCounted_821F0108);
DECLARE_REX_FUNC(Destruct20ByteNode_82C475D8);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(FindChainValue_82C469F0);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(NoOp_Stub_829CE870);
DECLARE_REX_FUNC(ProcessElements_Vcall4_82C46C10);
DECLARE_REX_FUNC(ResetTreeObj_82C474C8);
DECLARE_REX_FUNC(Tree_GetOrCreate_82C46CF8);

namespace {

constexpr int64_t kState = -2093809664;

enum class NameMatch : uint32_t { SameRecord, MissingRecord, DifferentLengths, CompareData };
enum class Route : uint32_t { Direct, Unlocked, Embedded, Nested, NestedOffset };

struct RegistryTables { int64_t base, owner, tree; };
struct NamePair {
  uint32_t provided, sought, provided_length, sought_length, provided_bytes, sought_bytes;
  NameMatch action;
};
struct DispatchTarget { uint32_t interface, flags, table, method; uint64_t receiver; };
struct StyleFields { uint32_t words[4], last[2]; uint8_t bytes[2]; double floats[4]; };

extern "C" {
uint32_t fable2_ui_text_provider_registry(uint8_t*);
void fable2_ui_text_provider_set_registry(uint8_t*, uint32_t);
RegistryTables fable2_ui_text_provider_tables(uint8_t*, uint32_t, bool);
uint32_t fable2_ui_text_provider_node_payload(uint8_t*, uint32_t, uint32_t, bool);
NamePair fable2_ui_text_provider_names(uint8_t*, uint32_t, uint32_t);
DispatchTarget fable2_ui_text_provider_dispatch(uint8_t*, uint32_t, Route, uint32_t);
uint64_t fable2_ui_text_provider_member(uint64_t, uint32_t);
uint32_t fable2_ui_text_provider_copy_header(uint8_t*, uint32_t, uint32_t, bool);
StyleFields fable2_ui_text_provider_copy_style(uint8_t*, uint32_t, uint32_t);
}

struct TextProviderCall : fable2::ui::GuestFrame {
  uint32_t Registry() const {
    return fable2_ui_text_provider_registry(base);
  }

  uint32_t Payload(uint32_t node) const {
    return fable2_ui_text_provider_node_payload(base, node, 0, false);
  }

  void SetPayload(uint32_t node, uint32_t payload) const {
    fable2_ui_text_provider_node_payload(base, node, payload, true);
  }

  void Invoke(uint32_t slot, uint32_t resume) const {
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    ctx.ctr.u64 = method.method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void GetName() const {
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, 0);
    ctx.r12.u64 = method.table;
    ctx.r11.u64 = method.method;
    ctx.ctr.u64 = method.method;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void GetNodeName() const {
    ctx.r3.u64 = Payload(ctx.r4.u32);
    sub_82C0AE90(ctx, base);
  }

  void AddNode() const {
    Enter(__savegprlr_29, 0x82C0AF08, 112);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = 24;
    ctx.r29.u64 = ctx.r4.u64;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C0AF1C);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      Call(ResetTreeObj_82C474C8, 0x82C0AF2C);
      ctx.r11.u64 = 0;
      ctx.r5.u64 = ctx.r31.u64;
      SetPayload(ctx.r31.u32, 0);
    } else {
      ctx.r5.u64 = 0;
    }
    SetPayload(ctx.r5.u32, ctx.r29.u32);
    ctx.r4.u64 = ctx.r30.u64 + 8;
    ctx.r3.u64 = ctx.r4.u64 + 4;
    Call(Tree_GetOrCreate_82C46CF8, 0x82C0AF50);
    Leave(__restgprlr_29, 112);
  }

  bool MatchName() const {
    const auto names = fable2_ui_text_provider_names(base, ctx.r3.u32, ctx.r1.u32 + 80);
    ctx.r11.u64 = names.provided;
    ctx.r10.u64 = names.sought;
    ctx.cr6.compare<uint32_t>(names.provided, names.sought, ctx.xer);
    if (names.action != NameMatch::SameRecord) {
      ctx.cr6.compare<uint32_t>(names.provided, 0, ctx.xer);
      if (names.provided) ctx.cr6.compare<uint32_t>(names.sought, 0, ctx.xer);
    }
    if (names.action == NameMatch::DifferentLengths || names.action == NameMatch::CompareData) {
      ctx.r9.u64 = names.provided_length;
      ctx.r8.u64 = names.sought_length;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
    }
    bool equal = names.action == NameMatch::SameRecord;
    if (names.action == NameMatch::CompareData) {
      ctx.r4.u64 = names.sought_bytes;
      ctx.r3.u64 = names.provided_bytes;
      Call(StrCmp_Signed_8226D7A8, 0x82C0AFF8);
      equal = ctx.r3.u32 == 0;
    }
    ctx.r11.u64 = equal;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    return equal;
  }

  void Find() const {
    Enter(__savegprlr_28, 0x82C0AF60, 128);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessToLower_821EEA00, 0x82C0AF70);
    ctx.r29.s64 = kState;
    ctx.r11.u64 = Registry();
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    bool found = false;
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r11.u64 + 12;
        Call(FindChainValue_82C469F0, 0x82C0AF90);
        ctx.r31.u64 = ctx.r3.u64;
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
        while (!ctx.cr6.eq) {
          ctx.r30.u64 = Payload(ctx.r31.u32);
          ctx.r3.u64 = ctx.r30.u64;
          Invoke(4, 0x82C0AFB4);
          if (MatchName()) {
            found = true;
            break;
          }
          ctx.r11.u64 = Registry();
          ctx.r5.u64 = ctx.r31.u64;
          ctx.r4.u64 = ctx.r11.u64 + 8;
          ctx.r3.u64 = ctx.r4.u64 + 4;
          Call(ProcessVcall3_82C46F80, 0x82C0B028);
          ctx.r31.u64 = ctx.r3.u64;
          ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
        }
      }
    }
    if (found) {
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = ctx.r30.u64;
      Invoke(8, 0x82C0B060);
      ctx.r31.u64 = ctx.r3.u64;
    }
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(DestructRefCounted_82214F08, found ? 0x82C0B06C : 0x82C0B03C);
    ctx.r3.u64 = found ? ctx.r31.u64 : 0;
    Leave(__restgprlr_28, 128);
  }

  void SetTables() const {
    const auto tables = fable2_ui_text_provider_tables(base, ctx.r31.u32, false);
    ctx.r10.s64 = tables.base;
    ctx.r9.s64 = tables.owner;
    ctx.r8.s64 = tables.tree;
    ctx.r11.u64 = ctx.r31.u64 + 8;
  }

  void ConstructRegistry() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    SetTables();
    ctx.r3.u64 = ctx.r11.u64 + 4;
    Call(Construct20ByteNode_82C474E0, 0x82C0B0B8);
    const auto tables = fable2_ui_text_provider_tables(base, ctx.r31.u32, true);
    ctx.r7.s64 = tables.base;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r6.s64 = tables.owner;
    LeaveInline(96, false);
  }

  void DestroyRegistry() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    SetTables();
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r3.u64 = ctx.r11.u64 + 4;
    Call(Destruct20ByteNode_82C475D8, 0x82C0B120);
    ctx.r7.u64 = ctx.r30.u32 & 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      Call(Free_Thunk_824FE010, 0x82C0B134);
      ctx.r3.u64 = ctx.r31.u64;
    }
    LeaveInline(112, true);
  }

  void Register() const {
    EnterInline(112, true);
    ctx.r31.s64 = kState;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r11.u64 = Registry();
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 20;
      Call(Allocate_OrDbgBreak_8221F388, 0x82C0B180);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (ctx.cr6.eq) ctx.r11.u64 = 0;
      else Call(sub_82C0B080, 0x82C0B18C);
      fable2_ui_text_provider_set_registry(base, ctx.r3.u32);
    }
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    bool added = false;
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Invoke(0, 0x82C0B1C0);
      ctx.r11.u64 = Registry();
      ctx.r6.u64 = ctx.r3.u64;
      ctx.r4.u64 = ctx.r11.u64 + 8;
      ctx.r5.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r4.u64 + 4;
      Call(ProcessElements_Vcall4_82C46C10, 0x82C0B1D8);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = Registry();
        Call(sub_82C0AF00, 0x82C0B1EC);
        added = true;
      }
    }
    ctx.r3.u64 = added;
    LeaveInline(112, true);
  }

  void DestroyMember() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = Payload(ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = 1;
      Invoke(4, 0x82C0B23C);
      ctx.r9.u64 = 0;
      SetPayload(ctx.r31.u32, 0);
    }
    ctx.r3.u64 = ctx.r31.u64 + 24;
    Call(DestructRefCounted_82214F08, 0x82C0B24C);
    ctx.r3.u64 = ctx.r31.u64;
    Call(NoOp_Stub_829CE870, 0x82C0B254);
    LeaveInline(96, false);
  }

  void CopyStyle() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r30.u64 + 4;
    ctx.r3.u64 = ctx.r31.u64 + 4;
    ctx.r11.u64 = fable2_ui_text_provider_copy_header(base, ctx.r31.u32, ctx.r30.u32, false);
    Call(CopyAssign_RefCounted_821F0108, 0x82C0B2B8);
    ctx.fpscr.disableFlushMode();
    const auto fields = fable2_ui_text_provider_copy_style(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r7.u64 = fields.words[0];
    ctx.r6.u64 = fields.words[1];
    ctx.r5.u64 = fields.words[2];
    ctx.r4.u64 = fields.words[3];
    ctx.f0.f64 = fields.floats[0];
    ctx.f13.f64 = fields.floats[1];
    ctx.f12.f64 = fields.floats[2];
    ctx.f11.f64 = fields.floats[3];
    ctx.r11.u64 = fields.last[0];
    ctx.r10.u64 = fields.last[1];
    ctx.r9.u64 = fields.bytes[0];
    ctx.r8.u64 = fields.bytes[1];
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, true);
  }

  void ConstructMember(uint32_t offset) const {
    ctx.r3.u64 = fable2_ui_text_provider_member(ctx.r3.u64, offset);
    Construct16Byte_82275368(ctx, base);
  }

  void CopyMember(uint32_t offset, uint32_t resume) const {
    EnterInline(96, false);
    ctx.r4.u64 = fable2_ui_text_provider_member(ctx.r4.u64, offset);
    ctx.r31.u64 = ctx.r3.u64;
    Call(CopyAssign_RefCounted_821F0108, resume);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void Dispatch(Route route, uint32_t slot, uint32_t absent) const {
    const auto target = fable2_ui_text_provider_dispatch(base, ctx.r3.u32, route, slot);
    ctx.r11.u64 = target.interface;
    if (route != Route::NestedOffset) {
      if (route == Route::Nested) ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      else ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        if (route != Route::Unlocked) ctx.r3.u64 = absent;
        return;
      }
    }
    if (route == Route::Unlocked) {
      ctx.r11.u64 = target.flags;
      ctx.r10.u64 = target.flags & 1;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) return;
    }
    ctx.r3.u64 = target.receiver;
    if (route == Route::Nested || route == Route::NestedOffset) {
      ctx.r10.u64 = target.table;
      ctx.r9.u64 = target.method;
    } else {
      ctx.r11.u64 = target.table;
      ctx.r10.u64 = target.method;
    }
    ctx.ctr.u64 = target.method;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void CopyRetained() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = fable2_ui_text_provider_copy_header(base, ctx.r31.u32, ctx.r4.u32, true);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Invoke(0, 0x82C0B834);
    else ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)            \
  extern "C" REX_FUNC(symbol) {                              \
    if (fable2::functrace::enabled()) {                       \
      __imp__##symbol(ctx, base);                            \
      return;                                               \
    }                                                       \
    TextProviderCall{{ctx, base}}.operation(__VA_ARGS__);     \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiTextProvider.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
