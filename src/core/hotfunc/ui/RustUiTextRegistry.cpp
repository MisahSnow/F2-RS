#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#include <exception>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiTextRegistry.inc"
#undef UI_ENTRY
#undef UI_CALLEE

DECLARE_REX_FUNC(ProcessAndProcessAndProcess2296_82C0AF58);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1042_82BFCB58);
DECLARE_REX_FUNC(ConstructRefCounted_8222CF18);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(AtomicIncrement3_821F7798);
DECLARE_REX_FUNC(sub_82C043D0);
DECLARE_REX_FUNC(sub_82C06F70);
DECLARE_REX_FUNC(sub_82C07180);
DECLARE_REX_FUNC(sub_82C07390);
DECLARE_REX_FUNC(sub_82C04CA8);
DECLARE_REX_FUNC(sub_82C04D08);
DECLARE_REX_FUNC(sub_82C04D68);
DECLARE_REX_FUNC(sub_82C047A0);
DECLARE_REX_FUNC(sub_82C04690);
DECLARE_REX_FUNC(sub_82C068A8);
DECLARE_REX_FUNC(sub_82C06E38);
DECLARE_REX_FUNC(sub_82C06F08);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(sub_82C04C08);
DECLARE_REX_FUNC(sub_82C06EA0);
DECLARE_REX_FUNC(FindChainRoot2_823D4F20);
DECLARE_REX_FUNC(CopyAssign_RefCounted2_82265160);
DECLARE_REX_FUNC(sub_82C48700);
DECLARE_REX_FUNC(ProcessAndValidateAndProcess3_8273F9D8);

namespace {

constexpr int64_t kState = -2093809664;
constexpr int64_t kTypes = -2113863680;
struct EmptyList { uint32_t first_anchor, first, last_anchor, end_anchor; };
struct RequestStorage { uint32_t capacity, allocation; };
struct RequestResult { uint32_t value, status, release; };
struct InitialIterator { uint32_t head, node; uint64_t cursor; };
struct RegistryHead { uint32_t parent, first, last; };
struct CacheLookup {
  uint32_t head, candidate, key, candidate_key;
  bool insert, tested_key;
};
struct RichPayload {
  uint32_t last_kind, byte, extra, payload;
  double first, second;
};

struct RegistryProbe {
  uint32_t owner, node, sentinel;
  bool missing;
};
struct DrawAssetPolicy {
  uint32_t handle;
  int64_t name;
  uint32_t flags_clz;
  bool use_default_flags;
};
struct ProviderRegistration {
  uint32_t status_clz, nested_clz;
  bool failed;
};
enum class RegistrationStep : uint8_t {
  Probe, Load, Construct, Validate, Commit, DropRejected, CheckTracking, Track, Release
};
enum class RegistrationResult : uint8_t { No, Yes, Interrupted };
using RegistrationCallback = RegistrationResult (*)(void*, RegistrationStep);
using ReplayCallback = bool (*)(void*, uint32_t, uint32_t, uint32_t);

extern "C" {
EmptyList fable2_ui_text_registry_clear_list(uint8_t*, uint32_t);
void fable2_ui_text_registry_prepare_request(uint8_t*, uint32_t, uint32_t, uint32_t);
RequestStorage fable2_ui_text_registry_request_storage(uint8_t*, uint32_t);
uint32_t fable2_ui_text_registry_finish_request(uint8_t*, uint32_t);
RequestResult fable2_ui_text_registry_request_result(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_text_registry_result_pointer(uint8_t*, uint32_t, uint32_t);
InitialIterator fable2_ui_text_registry_begin(uint8_t*, uint32_t, uint32_t, bool);
uint64_t fable2_ui_text_registry_cursor(uint8_t*, uint32_t);
uint64_t fable2_ui_text_registry_copy_cursor(uint8_t*, uint32_t, uint32_t);
RegistryHead fable2_ui_text_registry_initialize_tree(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_text_registry_reset_tree(uint8_t*, uint32_t);
CacheLookup fable2_ui_text_registry_lookup(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
RichPayload fable2_ui_text_registry_rich_payload(uint8_t*, uint32_t, uint32_t, uint32_t);
int64_t fable2_ui_text_registry_state(uint32_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_font_set_child(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_read_property(const uint8_t*, bool);
RegistryProbe fable2_ui_text_registry_probe(uint8_t*, uint32_t, uint32_t);
DrawAssetPolicy fable2_ui_text_registry_draw_asset(uint8_t*, uint32_t, uint32_t);
ProviderRegistration fable2_ui_text_registry_provider_status(uint32_t);
uint64_t fable2_ui_text_registry_add_footprint(uint8_t*, uint64_t);
bool fable2_ui_text_registry_register(void*, bool, RegistrationCallback);
void fable2_ui_text_registry_replay(uint8_t*, uint32_t, uint32_t, uint32_t, void*, ReplayCallback);
}

struct TextRegistryCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t object, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, object, offset);
  }

  void Store(uint32_t object, uint32_t offset, uint32_t value) const {
    fable2_ui_font_set_child(base, object, offset, value);
  }

  void Jump(uint32_t target, uint32_t resume) const {
    ctx.ctr.u64 = target;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Invoke(uint32_t object, uint32_t slot, uint32_t resume) const {
    const auto method = fable2::ui::fable2_ui_text_widget_method(base, object, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    Jump(method.method, resume);
  }

  void RequireOwner(uint32_t owner, uint32_t tree) const {
    ctx.cr6.compare<uint32_t>(owner, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(owner, tree, ctx.xer);
      if (ctx.cr6.eq) return;
    }
    ppc_trap(ctx, base, 22);
  }

  void RequireNode(uint32_t owner, uint32_t node, PPCRegister& head) const {
    ctx.cr6.compare<uint32_t>(owner, 0, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    head.u64 = Field(owner, 4);
    ctx.cr6.compare<uint32_t>(node, head.u32, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
  }

  void ClearList() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r10.u64 = 0;
    const auto list = fable2_ui_text_registry_clear_list(base, ctx.r30.u32);
    ctx.r11.u64 = list.first_anchor;
    ctx.r3.u64 = list.first;
    ctx.r9.u64 = list.last_anchor;
    ctx.r8.u64 = list.end_anchor;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r8.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r31.u64 = Field(ctx.r3.u32, 0);
      Call(Free_Thunk_824FE010, 0x82C04600);
      ctx.r11.u64 = Field(ctx.r30.u32, 4);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
    }
    LeaveInline(112, true);
  }

  void Acquire() const {
    Enter(__savegprlr_28, 0x82C04908, 176);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C04918);
    ctx.r31.u64 = 0;
    ctx.r29.u64 = 7;
    ctx.r6.u64 = 1;
    ctx.r5.u64 = ctx.r1.u64 + 96;
    fable2_ui_text_registry_prepare_request(base, ctx.r1.u32, ctx.r28.u32, ctx.r30.u32);
    ctx.r4.u64 = Field(ctx.r3.u32, 0);
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Invoke(ctx.r4.u32, 16, 0x82C04958);

    const auto allocation = fable2_ui_text_registry_request_storage(base, ctx.r1.u32);
    ctx.r9.u64 = allocation.capacity;
    ctx.cr6.compare<uint32_t>(allocation.capacity, 8, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = allocation.allocation;
      Call(Free_Thunk_824FE010, 0x82C0496C);
    }
    ctx.r3.u64 = fable2_ui_text_registry_finish_request(base, ctx.r1.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r31.u64 = ctx.r3.u64;
      Invoke(ctx.r3.u32, 24, 0x82C049A4);
      ctx.r6.u64 = ctx.r3.u64;
      ctx.r5.u64 = 4;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r1.u64 + 84;
      Call(ProcessAndAllocateAndDispatch_82B4DB48, 0x82C049B8);
      ctx.r9.s64 = kTypes;
      ctx.r5.s64 = -1;
      ctx.r4.s64 = kTypes - 22240;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(ConstructRefCounted_8222CF18, 0x82C049CC);
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = Field(ctx.r1.u32, 84);
      Call(ProcessAndProcessAndProcess2296_82C0AF58, 0x82C049D8);
      Store(ctx.r30.u32, 0, ctx.r3.u32);
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(DestructRefCounted_82214F08, 0x82C049E4);

      const auto result = fable2_ui_text_registry_request_result(base, ctx.r30.u32, ctx.r1.u32);
      ctx.r8.u64 = result.value;
      ctx.r3.u64 = result.release;
      ctx.xer.ca = result.value == 0;
      ctx.r7.u64 = 0 - ctx.r8.u64;
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      ctx.r6.u64 = result.status ? UINT64_MAX : 0;
      ctx.r31.u64 = result.status;
      if (!ctx.cr6.eq) Invoke(ctx.r3.u32, 8, 0x82C04A10);
      ctx.r3.u64 = Field(ctx.r1.u32, 88);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) Invoke(ctx.r3.u32, 8, 0x82C04A2C);
      ctx.r3.u64 = ctx.r31.u64;
    }
    Leave(__restgprlr_28, 176);
  }

  void AcquireValue() const {
    EnterInline(112, false);
    ctx.r11.u64 = 0;
    ctx.r31.u64 = ctx.r3.u64;
    Store(ctx.r1.u32, 80, 0);
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C04A58);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess2285_82C04900, 0x82C04A64);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    ctx.r3.u64 = fable2_ui_text_registry_result_pointer(base, ctx.r1.u32 + 80, ctx.r3.u32);
    LeaveInline(112, false);
  }

  void WalkDrawResources(bool collect) const {
    PPCRegister& tree = collect ? ctx.r31 : ctx.r30;
    const uint32_t frame = collect ? 128 : 144;
    Enter(collect ? __savegprlr_28 : __savegprlr_27, collect ? 0x82C04B60 : 0x82C04A90, frame);
    if (collect) ctx.r30.u64 = ctx.r5.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    if (collect) {
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess2075_82C045B8, 0x82C04B78);
    } else {
      ctx.r27.u64 = ctx.r5.u64;
    }
    ctx.r11.s64 = kState;
    tree.s64 = fable2_ui_text_registry_state(2);
    const auto start = fable2_ui_text_registry_begin(base, tree.u32, ctx.r1.u32 + 80, true);
    ctx.r11.u64 = start.head;
    ctx.r10.u64 = start.node;
    ctx.r9.u64 = start.cursor;
    while (true) {
      ctx.r9.u64 = Field(ctx.r1.u32, 80);
      RequireOwner(ctx.r9.u32, tree.u32);
      ctx.r10.u64 = Field(ctx.r1.u32, 84);
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.eq) {
        if (!collect) ctx.r3.u64 = 0;
        break;
      }
      RequireNode(ctx.r9.u32, ctx.r10.u32, ctx.r11);
      if (collect) {
        ctx.r6.u64 = ctx.r30.u64;
        ctx.r5.u64 = ctx.r28.u64;
        ctx.r4.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r10.u64 + 16;
        Call(sub_82C48D58, 0x82C04BEC);
      } else {
        ctx.r31.u64 = ctx.r10.u64 + 16;
        ctx.r5.u64 = ctx.r28.u64;
        ctx.r4.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82C485E8, 0x82C04B14);
        ctx.r11.u64 = ctx.r3.u8;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r6.u64 = ctx.r27.u64;
          ctx.r5.u64 = ctx.r28.u64;
          ctx.r4.u64 = ctx.r29.u64;
          ctx.r3.u64 = ctx.r31.u64;
          Call(sub_82C48B28, 0x82C04B44);
          break;
        }
      }
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(sub_82C043D0, collect ? 0x82C04BF4 : 0x82C04B28);
      ctx.r11.u64 = Field(tree.u32, 4);
    }
    Leave(collect ? __restgprlr_28 : __restgprlr_27, frame);
  }

  void FindResource() const { WalkDrawResources(false); }
  void CollectResources() const { WalkDrawResources(true); }

  void ConstructTree() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = 60;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C04DE4);
    ctx.r11.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    ctx.xer.ca = ctx.r3.u32 > UINT32_MAX - 8;
    ctx.cr0.compare<int32_t>(static_cast<int32_t>(ctx.r3.u32 + 8), 0, ctx.xer);
    const auto head = fable2_ui_text_registry_initialize_tree(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = head.parent;
    ctx.r9.u64 = head.first;
    ctx.r8.u64 = head.last;
    LeaveInline(96, false);
  }

  void Reset(PPCRegister& tree) const {
    ctx.r10.u64 = 0;
    ctx.r11.u64 = fable2_ui_text_registry_reset_tree(base, tree.u32);
  }

  void RemoveRecordReference(uint32_t record, uint32_t resume) const {
    ctx.r3.u64 = Field(record, 16);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      Invoke(ctx.r3.u32, 8, resume);
      Store(record, 16, 0);
    }
  }

  void ClearResourceCache() const {
    Enter(__savegprlr_26, 0x82C04F60, 144);
    ctx.r27.u64 = ctx.r3.u64;
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C04F6C);
    ctx.r11.s64 = kState;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r31.s64 = fable2_ui_text_registry_state(0);
    ctx.r26.u64 = 0;
    ctx.r29.u64 = ctx.r31.u64;
    const auto start = fable2_ui_text_registry_begin(base, ctx.r31.u32, ctx.r1.u32 + 80, false);
    ctx.r11.u64 = start.head;
    ctx.r30.u64 = start.node;
    while (true) {
      RequireOwner(ctx.r29.u32, ctx.r31.u32);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.eq) break;
      ctx.r3.u64 = Field(ctx.r28.u32, 0);
      RequireNode(ctx.r29.u32, ctx.r30.u32, ctx.r11);
      ctx.r4.u64 = Field(ctx.r30.u32, 16);
      Invoke(ctx.r3.u32, 40, 0x82C04FE0);
      ctx.r9.u64 = Field(ctx.r29.u32, 4);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r9.u32, ctx.xer);
      if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
      RemoveRecordReference(ctx.r30.u32, 0x82C0500C);
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(ProcessAndValidateAndProcess3_8273F9D8, 0x82C05018);
      ctx.r11.u64 = Field(ctx.r31.u32, 4);
      ctx.r30.u64 = Field(ctx.r1.u32, 84);
      ctx.r29.u64 = Field(ctx.r1.u32, 80);
    }
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = Field(ctx.r11.u32, 4);
    Call(sub_82B5EC10, 0x82C05034);
    ctx.r9.u64 = ctx.r27.u8;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    Reset(ctx.r31);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kState;
      ctx.r31.s64 = fable2_ui_text_registry_state(1);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r11.u64 = Field(ctx.r31.u32, 4);
      ctx.r4.u64 = Field(ctx.r11.u32, 4);
      Call(sub_82C04CA8, 0x82C05078);
      Reset(ctx.r31);
    }
    Leave(__restgprlr_26, 144);
  }

  void ClearDrawCaches() const {
    EnterInline(112, true);
    ctx.r11.s64 = kState;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = fable2_ui_text_registry_state(2);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r11.u64 = Field(ctx.r30.u32, 4);
    ctx.r4.u64 = Field(ctx.r11.u32, 4);
    Call(sub_82C04D08, 0x82C050D8);
    ctx.r9.u64 = ctx.r31.u8;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    Reset(ctx.r30);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kState;
      ctx.r31.s64 = fable2_ui_text_registry_state(3);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r11.u64 = Field(ctx.r31.u32, 4);
      ctx.r4.u64 = Field(ctx.r11.u32, 4);
      Call(sub_82C04D68, 0x82C0511C);
      Reset(ctx.r31);
    }
    LeaveInline(112, true);
  }

  void ReleaseResource() const {
    Enter(__savegprlr_28, 0x82C075A8, 128);
    Store(ctx.r1.u32, 148, ctx.r3.u32);
    ctx.r11.s64 = kState;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r29.s64 = fable2_ui_text_registry_state(0);
    ctx.r5.u64 = ctx.r1.u64 + 148;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r29.u64;
    Call(FindTreeLeaf_825CB448, 0x82C075CC);
    ctx.r30.u64 = Field(ctx.r1.u32, 80);
    RequireOwner(ctx.r30.u32, ctx.r29.u32);
    ctx.r11.u64 = Field(ctx.r29.u32, 4);
    ctx.r31.u64 = Field(ctx.r1.u32, 84);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C075F8);
      ctx.r3.u64 = Field(ctx.r3.u32, 0);
      RequireNode(ctx.r30.u32, ctx.r31.u32, ctx.r11);
      ctx.r4.u64 = Field(ctx.r31.u32, 16);
      Invoke(ctx.r3.u32, 40, 0x82C0762C);
      ctx.r9.u64 = Field(ctx.r30.u32, 4);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r9.u32, ctx.xer);
      if (ctx.cr6.eq) ppc_trap(ctx, base, 22);

      ctx.r3.u64 = Field(ctx.r31.u32, 16);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        Invoke(ctx.r3.u32, 8, 0x82C07658);
        ctx.r9.u64 = 0;
        Store(ctx.r31.u32, 16, 0);
      }
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r5.u64 = fable2_ui_text_registry_cursor(base, ctx.r1.u32 + 80);
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(sub_823776F8, 0x82C07670);
      ctx.r11.u64 = ctx.r28.u8;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.s64 = kState;
        ctx.r4.u64 = ctx.r1.u64 + 148;
        ctx.r3.s64 = fable2_ui_text_registry_state(1);
        Call(sub_82C06E38, 0x82C0768C);
      }
    }
    Leave(__restgprlr_28, 128);
  }

  void EraseDrawResources() const {
    Enter(__savegprlr_28, 0x82C076A0, 160);
    Store(ctx.r1.u32, 180, ctx.r3.u32);
    ctx.r11.s64 = kState;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.s64 = fable2_ui_text_registry_state(2);
    ctx.r5.u64 = ctx.r1.u64 + 180;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r4.u64 = ctx.r28.u64;
    Call(sub_82C047A0, 0x82C076C4);
    ctx.r10.u64 = 0;
    ctx.r5.u64 = ctx.r1.u64 + 88;
    ctx.r6.u64 = fable2_ui_read_property(REX_RAW_ADDR(ctx.r1.u32 + 80), true);
    Store(ctx.r1.u32, 88, 0);
    ctx.r31.u64 = fable2_ui_text_registry_cursor(base, ctx.r1.u32 + 104);
    ctx.r30.u64 = fable2_ui_text_registry_cursor(base, ctx.r1.u32 + 96);
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(sub_82C04690, 0x82C076E8);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r6.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    Call(sub_82C068A8, 0x82C076FC);
    ctx.r9.u64 = ctx.r29.u8;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kState;
      ctx.r4.u64 = ctx.r1.u64 + 180;
      ctx.r3.s64 = fable2_ui_text_registry_state(3);
      Call(sub_82C06F08, 0x82C07718);
    }
    Leave(__restgprlr_28, 160);
  }

  void InsertSimple(uint32_t kind, uint32_t cursor) const {
    const bool first = kind == 0;
    const uint32_t temporary = first ? 88 : 80;
    const uint32_t payload = first ? 104 : 96;
    const uint32_t result = first ? 96 : 104;
    ctx.r3.u64 = ctx.r1.u64 + temporary;
    Call(AtomicIncrement3_821F7798, first ? 0x82C077B0 : 0x82C07A28);
    ctx.r11.u64 = Field(ctx.r30.u32, 0);
    ctx.r4.u64 = ctx.r1.u64 + temporary;
    ctx.r3.u64 = ctx.r1.u64 + payload + 4;
    Store(ctx.r1.u32, payload, ctx.r11.u32);
    Call(CopyAssign_RefCounted_821F0108, first ? 0x82C077C4 : 0x82C07A3C);
    if (first) {
      ctx.r10.u64 = Field(ctx.r1.u32, 92);
      Store(ctx.r1.u32, 112, ctx.r10.u32);
    }
    ctx.r6.u64 = ctx.r1.u64 + payload;
    ctx.r5.u64 = fable2_ui_text_registry_cursor(base, ctx.r1.u32 + cursor);
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r1.u64 + result;
    Call(first ? sub_82C06F70 : sub_82C07390, first ? 0x82C077E0 : 0x82C07A50);
    if (first) {
      ctx.r9.u64 = ctx.r3.u64;
      ctx.r8.u64 = fable2_ui_text_registry_copy_cursor(base, ctx.r1.u32 + cursor, ctx.r9.u32);
    } else {
      ctx.r10.u64 = ctx.r3.u64;
      ctx.r9.u64 = fable2_ui_text_registry_copy_cursor(base, ctx.r1.u32 + cursor, ctx.r10.u32);
    }
    ctx.r3.u64 = ctx.r1.u64 + payload + 4;
    Call(DestructRefCounted_82214F08, first ? 0x82C077F4 : 0x82C07A64);
    ctx.r3.u64 = ctx.r1.u64 + temporary;
    Call(DestructRefCounted_82214F08, first ? 0x82C077FC : 0x82C07A6C);
  }

  void InsertRich(uint32_t cursor) const {
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(sub_82C48320, 0x82C078D0);
    ctx.r5.u64 = fable2_ui_text_registry_cursor(base, ctx.r1.u32 + cursor);
    ctx.r9.u64 = ctx.r3.u64;
    ctx.r6.u64 = ctx.r1.u64 + 144;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.fpscr.disableFlushMode();
    const auto payload = fable2_ui_text_registry_rich_payload(base, ctx.r30.u32, ctx.r9.u32, ctx.r6.u32);
    ctx.f0.f64 = payload.first;
    ctx.f13.f64 = payload.second;
    ctx.r7.u64 = payload.last_kind;
    ctx.r8.u64 = payload.extra;
    ctx.r10.u64 = payload.payload;
    ctx.r11.u64 = payload.byte;
    Call(sub_82C07180, 0x82C0793C);
    ctx.r10.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 148;
    ctx.r9.u64 = fable2_ui_text_registry_copy_cursor(base, ctx.r1.u32 + cursor, ctx.r10.u32);
    Call(sub_82C48700, 0x82C07950);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(sub_82C48700, 0x82C07958);
  }

  void FindOrInsert(uint32_t kind) const {
    const uint32_t frame = kind == 1 ? 224 : 144;
    const uint32_t cursor = kind == 2 ? 88 : 80;
    const uint32_t nil[] = {25, 57, 21};
    EnterInline(frame, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    const auto result = fable2_ui_text_registry_lookup(base, ctx.r31.u32, ctx.r30.u32,
                                                       ctx.r1.u32 + cursor, nil[kind]);
    ctx.r10.u64 = result.candidate;
    ctx.r11.u64 = result.candidate;
    ctx.r9.u64 = ctx.r31.u64;
    ctx.r8.u64 = result.head;
    ctx.cr6.compare<uint32_t>(result.candidate, result.head, ctx.xer);
    if (result.tested_key) {
      ctx.r8.u64 = result.key;
      ctx.r7.u64 = result.candidate_key;
      ctx.cr6.compare<uint32_t>(result.key, result.candidate_key, ctx.xer);
    }
    if (result.insert) {
      if (kind == 1) InsertRich(cursor);
      else InsertSimple(kind, cursor);
      ctx.r11.u64 = Field(ctx.r1.u32, cursor + 4);
      ctx.r9.u64 = Field(ctx.r1.u32, cursor);
    }
    RequireNode(ctx.r9.u32, ctx.r11.u32, ctx.r10);
    ctx.r3.u64 = ctx.r11.u64 + 16;
    LeaveInline(frame, true);
  }

  bool CacheMiss(PPCRegister& tree) const {
    const auto probe = fable2_ui_text_registry_probe(base, tree.u32, ctx.r3.u32);
    ctx.r11.u64 = probe.owner;
    RequireOwner(probe.owner, tree.u32);
    ctx.r10.u64 = probe.node;
    ctx.r11.u64 = probe.sentinel;
    ctx.cr6.compare<uint32_t>(probe.node, probe.sentinel, ctx.xer);
    return probe.missing;
  }

  void DropCachedInterface(uint32_t offset, uint32_t resume) const {
    ctx.r3.u64 = Field(ctx.r1.u32, offset);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) Invoke(ctx.r3.u32, 8, resume);
  }

  bool ProbeResource() const {
    Store(ctx.r1.u32, 260, ctx.r3.u32);
    ctx.r11.s64 = kState;
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r29.s64 = fable2_ui_text_registry_state(0);
    ctx.r26.u64 = ctx.r5.u64;
    ctx.r5.u64 = ctx.r1.u64 + 260;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r25.u64 = ctx.r6.u64;
    Call(FindTreeLeaf_825CB448, 0x82C07AE4);
    return CacheMiss(ctx.r29);
  }

  bool LoadResource() const {
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C07B10);
    const auto asset = fable2_ui_text_registry_draw_asset(base, ctx.r27.u32, ctx.r26.u32);
    ctx.r11.u64 = asset.handle;
    ctx.r28.u64 = 0;
    ctx.r10.u64 = asset.flags_clz;
    ctx.r30.u64 = ctx.r3.u64;
    Store(ctx.r1.u32, 80, 0);
    ctx.r31.u64 = asset.use_default_flags;
    ctx.cr6.compare<uint32_t>(asset.handle, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r11.s64 = -2113339392;
    ctx.r4.s64 = asset.name;
    ctx.r3.u64 = ctx.r1.u64 + 128;
    Call(ConstructString_8217AB58, 0x82C07B48);
    ctx.r6.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r1.u64 + 128;
    ctx.r4.u64 = Field(ctx.r30.u32, 0);
    ctx.r3.u64 = ctx.r1.u64 + 84;
    Call(ProcessAndConstructAndProcess9_82C686B0, 0x82C07B5C);
    ctx.r31.u64 = Field(ctx.r3.u32, 0);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    Store(ctx.r1.u32, 88, ctx.r31.u32);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Invoke(ctx.r31.u32, 4, 0x82C07B80);
    }
    DropCachedInterface(84, 0x82C07B9C);
    const uint32_t string_frame = ctx.r1.u32 + 32;
    const auto allocation = fable2_ui_text_registry_request_storage(base, string_frame);
    ctx.r11.u64 = allocation.capacity;
    ctx.cr6.compare<uint32_t>(allocation.capacity, 8, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = allocation.allocation;
      Call(Free_Thunk_824FE010, 0x82C07BB0);
    }
    fable2_ui_text_registry_finish_request(base, string_frame);
    ctx.r11.u64 = 7;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  bool ValidateResource() const {
    ctx.r11.s64 = -2113929216;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r4.u64 = ctx.r11.u64 + 2804;
    Call(sub_822F2180, 0x82C07BD8);
    ctx.r3.u64 = Field(ctx.r30.u32, 0);
    ctx.r7.u64 = 1;
    ctx.r6.u64 = 0;
    ctx.r5.u64 = ctx.r1.u64 + 96;
    ctx.r4.u64 = ctx.r31.u64;
    const auto provider = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, 36);
    ctx.r10.u64 = provider.table;
    ctx.r9.u64 = provider.method;
    Jump(provider.method, 0x82C07BFC);
    const auto status = fable2_ui_text_registry_provider_status(ctx.r3.u32);
    ctx.r8.u64 = status.status_clz;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r7.u64 = status.nested_clz;
    ctx.r30.u64 = status.failed;
    Call(Destruct3_822F5208, 0x82C07C10);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    return ctx.cr6.eq;
  }

  void CommitResource() const {
    ctx.r4.u64 = ctx.r1.u64 + 88;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(VirtualCall4_8260C130, 0x82C07C44);
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r1.u64 + 260;
    ctx.r30.u64 = ctx.r1.u64 + 80;
    Call(sub_82375D40, 0x82C07C54);
    ctx.r4.u64 = ctx.r30.u64;
    Call(VirtualCall4_8260C130, 0x82C07C5C);
  }

  void TrackResource() const {
    ctx.r11.s64 = kState;
    ctx.r4.u64 = ctx.r1.u64 + 260;
    ctx.r3.s64 = fable2_ui_text_registry_state(1);
    Call(sub_82C07720, 0x82C07C78);
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r30.u64 = ctx.r3.u64;
    Call(CopyAssign_RefCounted2_82265160, 0x82C07C84);
    Store(ctx.r30.u32, 4, ctx.r26.u32);
  }

  bool ProbeTransform() const {
    Store(ctx.r1.u32, 196, ctx.r3.u32);
    ctx.r11.s64 = kState;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r30.s64 = fable2_ui_text_registry_state(2);
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r5.u64 = ctx.r1.u64 + 196;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.r4.u64 = ctx.r30.u64;
    Call(sub_82C04C08, 0x82C07DB0);
    return CacheMiss(ctx.r30);
  }

  bool LoadTransform() const {
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C07DDC);
    const auto asset = fable2_ui_text_registry_draw_asset(base, ctx.r29.u32, 0);
    ctx.r11.u64 = asset.handle;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(asset.handle, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r11.s64 = -2113339392;
    ctx.r4.s64 = asset.name;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ConstructString_8217AB58, 0x82C07E04);
    ctx.r4.u64 = Field(ctx.r31.u32, 0);
    ctx.r6.u64 = 1;
    ctx.r5.u64 = ctx.r1.u64 + 96;
    ctx.r3.u64 = ctx.r1.u64 + 84;
    Invoke(ctx.r4.u32, 16, 0x82C07E24);
    const auto allocation = fable2_ui_text_registry_request_storage(base, ctx.r1.u32);
    ctx.r9.u64 = allocation.capacity;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 8, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = allocation.allocation;
      Call(Free_Thunk_824FE010, 0x82C07E38);
    }

    ctx.r4.u64 = Field(ctx.r1.u32, 84);
    fable2_ui_text_registry_finish_request(base, ctx.r1.u32);
    ctx.r11.u64 = 0;
    ctx.r10.u64 = 7;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  bool ConstructTransform() const {
    ctx.r6.u64 = 65536;
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(Construct104ByteObject_82B48E30, 0x82C07E68);
    ctx.r11.u64 = Field(ctx.r1.u32, 80);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  bool ValidateTransform() const {
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r1.u64 + 196;
    Call(sub_82C07840, 0x82C07EA8);
    ctx.r4.u64 = Field(ctx.r1.u32, 80);
    ctx.r31.u64 = ctx.r3.u64;
    Call(sub_82C48768, 0x82C07EB4);
    ctx.r11.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void CommitTransform() const {
    ctx.r30.s64 = kState;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = Field(ctx.r30.u32, 19188);
    Call(sub_82C48360, 0x82C07ED0);
    ctx.r11.u64 = fable2_ui_text_registry_add_footprint(base, ctx.r3.u64);
  }

  void TrackTransform() const {
    ctx.r11.s64 = kState;
    ctx.r4.u64 = ctx.r1.u64 + 196;
    ctx.r3.s64 = fable2_ui_text_registry_state(3);
    Call(sub_82C07998, 0x82C07F08);
    ctx.r4.u64 = ctx.r29.u64;
    Call(CopyAssign_RefCounted2_82265160, 0x82C07F10);
  }

  template <bool Transform>
  bool RegisterStep(RegistrationStep step) const {
    switch (step) {
      case RegistrationStep::Probe:
        return Transform ? ProbeTransform() : ProbeResource();
      case RegistrationStep::Load:
        return Transform ? LoadTransform() : LoadResource();
      case RegistrationStep::Construct:
        return ConstructTransform();
      case RegistrationStep::Validate:
        return Transform ? ValidateTransform() : ValidateResource();
      case RegistrationStep::Commit:
        if constexpr (Transform) CommitTransform();
        else CommitResource();
        break;
      case RegistrationStep::DropRejected:
        if constexpr (Transform) {
          if (Field(ctx.r1.u32, 80) == 0) {
            DropCachedInterface(84, 0x82C07E90);
          } else {
            ctx.r3.u64 = ctx.r30.u64;
            ctx.r4.u64 = ctx.r1.u64 + 196;
            Call(sub_82C06EA0, 0x82C07EEC);
          }
        } else {
          ctx.r3.u64 = ctx.r31.u64;
          Invoke(ctx.r31.u32, 8, 0x82C07C2C);
        }
        break;
      case RegistrationStep::CheckTracking:
        ctx.r11.u64 = Transform ? ctx.r28.u8 : ctx.r25.u8;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        return !ctx.cr6.eq;
      case RegistrationStep::Track:
        if constexpr (Transform) TrackTransform();
        else TrackResource();
        break;
      case RegistrationStep::Release:
        if constexpr (Transform) {
          DropCachedInterface(80, 0x82C07F2C);
          DropCachedInterface(84, 0x82C07F48);
        } else {
          ctx.r3.u64 = ctx.r31.u64;
          Invoke(ctx.r31.u32, 8, 0x82C07C9C);
          DropCachedInterface(80, 0x82C07CB8);
        }
        break;
    }
    return true;
  }

  // A guest callback can abort the operation. Preserve the C++ unwind
  // boundary while Rust decides which registration or replay step runs next.
  struct RegistrationContext {
    const TextRegistryCall& guest;
    std::exception_ptr failure;
  };

  template <bool Transform>
  static RegistrationResult DispatchRegistration(void* registration, RegistrationStep step) noexcept {
    auto& call = *static_cast<RegistrationContext*>(registration);
    try {
      return call.guest.RegisterStep<Transform>(step)
          ? RegistrationResult::Yes : RegistrationResult::No;
    } catch (...) {
      call.failure = std::current_exception();
      return RegistrationResult::Interrupted;
    }
  }

  template <bool Transform>
  void Register() const {
    if constexpr (Transform) Enter(__savegprlr_28, 0x82C07D88, 176);
    else Enter(__savegprlr_25, 0x82C07AB8, 240);
    RegistrationContext call{*this, {}};
    const bool registered =
        fable2_ui_text_registry_register(&call, Transform, DispatchRegistration<Transform>);
    if (call.failure) std::rethrow_exception(call.failure);
    ctx.r3.u64 = registered;
    if constexpr (Transform) Leave(__restgprlr_28, 176);
    else Leave(__restgprlr_25, 240);
  }

  template <bool Transform>
  void ReplaySource(uint32_t owner, uint32_t node, uint32_t head) const {
    ctx.r10.u64 = head;
    ctx.r9.u64 = owner;
    RequireOwner(owner, ctx.r31.u32);
    ctx.r11.u64 = node;
    ctx.cr6.compare<uint32_t>(node, head, ctx.xer);
    if (ctx.cr6.eq) return;
    RequireNode(owner, node, ctx.r10);
    ctx.r4.u64 = ctx.r11.u64 + 16;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    if constexpr (Transform) {
      ctx.r5.u64 = 0;
    } else {
      ctx.r6.u64 = 0;
      ctx.r5.u64 = Field(ctx.r4.u32, 4);
    }
    ctx.r3.u64 = Field(ctx.r11.u32, 12);
    Call(Transform ? sub_82C07D80 : sub_82C07AB0, Transform ? 0x82C07FEC : 0x82C07D58);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(Transform ? ProcessAndValidateAndProcess3_8273F9D8 : FindChainRoot2_823D4F20,
         Transform ? 0x82C07FF4 : 0x82C07D60);
  }

  template <bool Transform>
  static bool DispatchReplay(void* registration, uint32_t owner, uint32_t node,
                             uint32_t head) noexcept {
    auto& call = *static_cast<RegistrationContext*>(registration);
    try {
      call.guest.ReplaySource<Transform>(owner, node, head);
      return true;
    } catch (...) {
      call.failure = std::current_exception();
      return false;
    }
  }

  template <bool Transform>
  void RebuildRegistry() const {
    EnterInline(112, false);
    if constexpr (Transform) {
      ctx.r3.u64 = 0;
      Call(sub_82C050A8, 0x82C07F70);
    }
    ctx.r11.s64 = kState;
    ctx.r31.s64 = fable2_ui_text_registry_state(Transform ? 3 : 1);
    const auto start = fable2_ui_text_registry_begin(base, ctx.r31.u32, ctx.r1.u32 + 80, true);
    ctx.r10.u64 = start.head;
    ctx.r11.u64 = start.node;
    ctx.r9.u64 = start.cursor;
    RegistrationContext call{*this, {}};
    fable2_ui_text_registry_replay(base, ctx.r31.u32, ctx.r1.u32 + 80, start.head,
                                  &call, DispatchReplay<Transform>);
    if (call.failure) std::rethrow_exception(call.failure);
    LeaveInline(112, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)           \
  extern "C" REX_FUNC(symbol) {                              \
    if (fable2::functrace::enabled()) {                       \
      __imp__##symbol(ctx, base);                             \
      return;                                               \
    }                                                       \
    TextRegistryCall{{ctx, base}}.operation(__VA_ARGS__);    \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiTextRegistry.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
