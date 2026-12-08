#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <bit>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#include "RustUiControlState.inc"
#undef UI_ENTRY

DECLARE_REX_FUNC(LinearSearch_82284448);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);

namespace {

struct BindingPosition { uint32_t table; uint64_t tripled, address; };
struct BindingFlag { uint64_t tripled, address; uint8_t previous, updated; };
struct LinkedBindingFlag { uint64_t endpoint, node_data, span_or_flags, target_or_address; };
struct BindingValues { uint32_t first, second; };
struct BindingGroup { uint64_t start; uint32_t label; bool found; };
struct BindingWord { uint64_t address; uint32_t previous, updated; };

struct BindingLookup { uint64_t cursor; uint32_t inspected, key; bool found; };
struct BindingRange { uint16_t start, count; };
struct LinkedBindingDispatch { uint32_t last_field; uint16_t count; bool matches; };
struct BindingKeyframe { uint64_t address; uint32_t flags; };
struct BindingKeyframeValues { uint32_t first, second; uint64_t offset, address; };
struct BindingInterpolation {
  double span, zero, start_weight, end_weight, scale;
  double result_start, result_end, end, written_span, span_difference;
};

struct BindingBlock { uint64_t descriptor; uint32_t flags, first; };
struct BindingBlockPart { uint64_t payload; uint32_t entry_header; uint16_t raw_count; };
struct BindingPartEntry { uint16_t raw, flag_bits, handle; bool use_handle; };
struct BindingPacketItem { uint32_t flags, value, subcommand; };
struct BindingPacketAtom { uint16_t raw, handle; uint8_t parameter; bool alternate; };

struct BindingConfiguration {
  uint64_t span;
  uint32_t first, last, raw_flags, first_packet;
  uint8_t mode;
  bool limited, forward;
};
struct BindingPreset { uint32_t last_field, descriptor; bool compatible; };

enum class RecordSearchAction : uint32_t {
  EnterRoot, EnterChild, Visit, Match, BeginChildren, CheckResult, Advance, Leave,
};
struct RecordLookupResult { uint32_t key, value; };
struct RecordIndexRebuild {
  uint32_t cursor;
  uint64_t last;
  uint32_t next, table, displaced, offset, compared;
  bool ran, indexed, unsigned_comparison;
};
struct RecordFilter { uint32_t key, vtable, method; bool call; };

struct ControlStep { uint64_t selection, maximum; uint8_t current; };
struct ControlChoice { uint8_t limit; bool valid; };
struct ControlCode { uint16_t code; uint8_t selection; };
struct ControlFlags { uint8_t previous, updated; };
struct ControlAction { uint64_t combined; uint8_t packed, flags; };

extern "C" {
BindingConfiguration fable2_ui_binding_configuration(uint8_t*, uint32_t);
BindingPreset fable2_ui_binding_preset(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
BindingBlock fable2_ui_binding_block(uint8_t*, uint32_t, uint32_t);
BindingBlockPart fable2_ui_binding_block_part(uint8_t*, uint64_t);
uint16_t fable2_ui_binding_part_count(uint8_t*, uint32_t);
BindingPartEntry fable2_ui_binding_part_entry(uint8_t*, uint32_t, uint32_t);
BindingPacketItem fable2_ui_binding_packet_item(uint8_t*, uint32_t);
uint16_t fable2_ui_binding_packet_halfword(uint8_t*, uint32_t, uint32_t);
BindingPacketAtom fable2_ui_binding_packet_atom(uint8_t*, uint32_t, uint32_t);
BindingLookup fable2_ui_find_binding_record(uint8_t*, uint64_t, uint32_t, uint32_t);
BindingRange fable2_ui_binding_range(uint8_t*, uint32_t);
LinkedBindingDispatch fable2_ui_linked_binding_dispatch(uint8_t*, uint32_t, uint32_t, uint32_t);
BindingKeyframe fable2_ui_binding_keyframe(uint8_t*, uint32_t, uint32_t);
BindingKeyframeValues fable2_ui_keyframe_pair(uint8_t*, uint32_t, uint32_t);
BindingInterpolation fable2_ui_apply_binding_interpolation(uint8_t*, uint32_t, double);
double fable2_ui_store_binding_sample(uint8_t*, uint32_t, uint32_t);
double fable2_ui_indexed_scalar(uint8_t*, uint32_t);
BindingPosition fable2_ui_binding_position(uint8_t*, uint32_t, uint64_t);
BindingFlag fable2_ui_set_binding_flag(uint8_t*, uint32_t, uint64_t, uint8_t);
LinkedBindingFlag fable2_ui_set_linked_binding_flag(uint8_t*, uint32_t, uint32_t, uint64_t,
                                                 uint32_t, uint64_t, uint64_t);
uint8_t fable2_ui_binding_flags(uint8_t*, uint32_t);
uint32_t fable2_ui_binding_id(uint8_t*, uint32_t);
BindingValues fable2_ui_binding_values(uint8_t*, uint32_t);
BindingGroup fable2_ui_find_binding_group(uint8_t*, uint32_t, uint32_t);
BindingWord fable2_ui_set_binding_word(uint8_t*, uint64_t, uint32_t, uint8_t);
uint32_t fable2_ui_record_lookup_key(uint8_t*, uint32_t);
RecordLookupResult fable2_ui_copy_record_lookup(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
uint32_t fable2_ui_record_search_root(uint8_t*, uint32_t);
void fable2_ui_find_record_tree(uint8_t*, void*, uint64_t, uint32_t,
                                void (*)(void*, RecordSearchAction, uint64_t));
RecordIndexRebuild fable2_ui_rebuild_record_index(uint8_t*, uint32_t, uint32_t);
RecordFilter fable2_ui_filter_control_record(uint8_t*, uint32_t, uint32_t, uint32_t);
ControlStep fable2_ui_step_control(uint8_t*, uint32_t, uint64_t);
uint8_t fable2_ui_control_byte(uint8_t*, uint32_t, uint32_t);
ControlCode fable2_ui_control_code(uint8_t*, uint32_t, uint32_t);
ControlChoice fable2_ui_validate_control_choice(uint8_t*, uint32_t, uint8_t);
ControlFlags fable2_ui_control_flag(uint8_t*, uint32_t, uint32_t);
ControlFlags fable2_ui_set_control_value(uint8_t*, uint32_t, uint32_t);
uint8_t fable2_ui_set_control_flag(uint8_t*, uint32_t, uint8_t);
ControlAction fable2_ui_start_control_action(uint8_t*, uint32_t, uint32_t, uint32_t, uint64_t);
}

struct ControlCall : fable2::ui::GuestFrame {
  void LookupPackedRecord() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r5.u64;
    ctx.r3.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r6.u64;
    ctx.r11.u64 = fable2_ui_record_lookup_key(base, ctx.r31.u32);
    ctx.r4.u64 = ctx.r11.u32 >> 5;
    Call(LinearSearch_82284448, 0x82BAC8D4);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto record = fable2_ui_copy_record_lookup(base, ctx.r11.u32, ctx.r31.u32,
                                                      ctx.r30.u32, true);
      ctx.r10.u64 = record.value;
      ctx.r9.u64 = record.key;
    }
    ctx.r3.u64 = !ctx.cr6.eq;
    LeaveInline(112, true);
  }

  void LookupRecord() const {
    EnterInline(96, false);
    ctx.r3.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r5.u64;
    ctx.r31.u64 = ctx.r6.u64;
    Call(LinearSearch_82284448, 0x82BAC938);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto record = fable2_ui_copy_record_lookup(base, ctx.r3.u32, 0, ctx.r31.u32, false);
      ctx.r11.u64 = record.value;
    }
    ctx.r3.u64 = !ctx.cr6.eq;
    LeaveInline(96, false);
  }

  void FindRootRecord() const {
    ctx.r5.u64 = fable2_ui_record_search_root(base, ctx.r3.u32);
    sub_82BAC9F8(ctx, base);
  }

  void FindRecordTree() const {
    struct SearchAdapter { const ControlCall& frame; } adapter{*this};
    fable2_ui_find_record_tree(
        base, &adapter, ctx.r5.u64, ctx.r4.u32,
        [](void* opaque, RecordSearchAction action, uint64_t value) {
          static_cast<SearchAdapter*>(opaque)->frame.UpdateSearch(action, value);
        });
  }

  void UpdateSearch(RecordSearchAction action, uint64_t value) const {
    switch (action) {
      case RecordSearchAction::EnterChild:
        ctx.r5.u64 = value;
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r29.u64;
        ctx.lr = 0x82BACA4C;
        [[fallthrough]];
      case RecordSearchAction::EnterRoot:
        Enter(__savegprlr_29, 0x82BACA00, 112);
        ctx.r30.u64 = ctx.r4.u64;
        ctx.r29.u64 = ctx.r3.u64;
        break;
      case RecordSearchAction::Visit:
        ctx.r11.u64 = value;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r30.s32, ctx.xer);
        break;
      case RecordSearchAction::Match:
        ctx.r3.u64 = value;
        break;
      case RecordSearchAction::BeginChildren:
        ctx.r3.u64 = 0;
        [[fallthrough]];
      case RecordSearchAction::Advance:
        ctx.r31.u64 = value;
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
        break;
      case RecordSearchAction::CheckResult:
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        break;
      case RecordSearchAction::Leave:
        Leave(__restgprlr_29, 112);
        break;
    }
  }

  void RebuildRecordIndex() const {
    const auto result = fable2_ui_rebuild_record_index(base, ctx.r3.u32, ctx.r4.u32);
    ctx.r9.u64 = result.next;
    ctx.r10.u64 = result.last;
    ctx.r11.u64 = result.cursor;
    ctx.cr0.compare<int32_t>(result.ran ? 0 : ctx.r10.s32, 0, ctx.xer);
    if (!result.ran) {
      return;
    }
    ctx.r8.u64 = 0;
    if (result.indexed) {
      ctx.r7.u64 = result.offset;
      ctx.r6.u64 = result.displaced;
      ctx.r5.u64 = result.table;
    }
    ctx.xer.ca = true;
    ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
    if (result.unsigned_comparison) {
      ctx.cr6.compare<uint32_t>(result.compared, 0, ctx.xer);
    } else {
      ctx.cr6.compare<int32_t>(static_cast<int32_t>(result.compared), 0, ctx.xer);
    }
  }

  void FilterRecord() const {
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 0;
      return;
    }
    const auto filter = fable2_ui_filter_control_record(base, ctx.r3.u32, ctx.r4.u32,
                                                       ctx.r5.u32);
    ctx.r5.u64 = filter.key;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, ctx.r4.u32, ctx.xer);
    if (!filter.call) {
      ctx.r3.u64 = 1;
      return;
    }
    ctx.r11.u64 = filter.vtable;
    ctx.r10.u64 = filter.method;
    ctx.ctr.u64 = ctx.r10.u64;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void Dispatch(uint32_t method, uint32_t resume) const {
    ctx.ctr.u64 = method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(method);
  }

  void GetState(uint32_t resume) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
    Dispatch(ctx.r10.u32, resume);
  }

  void SaveLink() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(96);
  }

  void RestoreLink() const {
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void ReadBindingEndpoint(uint64_t owner, uint32_t resume) const {
    ctx.r3.u64 = REX_LOAD_U32(static_cast<uint32_t>(owner) + 4);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
    Dispatch(ctx.r10.u32, resume);
  }

  void UpdateBindingFlag() const {
    Enter(__savegprlr_28, 0x82BB0460, 128);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r5.u64;
    ctx.r29.u64 = ctx.r6.u64;
    ReadBindingEndpoint(ctx.r30.u64, 0x82BB0488);
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      UpdateDirectBindingFlag();
    } else {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
      ctx.r5.u64 = 4;
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
      Dispatch(ctx.r10.u32, 0x82BB04A8);
      ctx.r9.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        UpdateDirectBindingFlag();
      } else {
        UpdateLinkedBindingFlags();
      }
    }
    Leave(__restgprlr_28, 128);
  }

  void UpdateDirectBindingFlag() const {
    const auto flag = fable2_ui_set_binding_flag(base, ctx.r30.u32, ctx.r31.u64, ctx.r29.u8);
    ctx.r9.u64 = ctx.r29.u8;
    ctx.r8.u64 = flag.tripled;
    ctx.r7.u64 = std::countl_zero(ctx.r9.u32);
    ctx.r6.u64 = (ctx.r7.u32 << 2) & 0x80;
    ctx.r5.u64 = ctx.r6.u64 ^ 0x80;
    ctx.r4.u64 = flag.previous;
    ctx.r3.u64 = flag.previous & 0x7f;
    ctx.r11.u64 = flag.address;
    ctx.r10.u64 = flag.updated;
  }

  void UpdateLinkedBindingFlags() const {
    ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 32);
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      return;
    }
    const auto flag = fable2_ui_set_linked_binding_flag(
        base, ctx.r9.u32, ctx.r28.u32, ctx.r31.u64, ctx.r29.u32, ctx.r7.u64, ctx.r10.u64);
    ctx.r11.u64 = flag.target_or_address;
    ctx.r10.u64 = flag.span_or_flags;
    ctx.r8.u64 = flag.node_data;
    ctx.r7.u64 = flag.endpoint;
    ctx.r9.u64 = 0;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
  }

  void DispatchIndexedBindings() const {
    Enter(__savegprlr_28, 0x82BB0570, 128);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ReadBindingEndpoint(ctx.r29.u64, 0x82BB0594);
    const auto position = fable2_ui_binding_position(base, ctx.r29.u32, ctx.r31.u64);
    ctx.r9.u64 = position.tripled;
    ctx.r10.u64 = position.table;
    ctx.r11.u64 = position.address - position.table;
    ctx.r31.u64 = position.address;
    ctx.r28.u64 = ctx.r3.u64;
    DispatchBindingRange(ctx.r29, ctx.r28, 0x82BB05DC, 0x82BB0614);
    Leave(__restgprlr_28, 128);
  }

  void DispatchDirectBindings() const {
    Enter(__savegprlr_28, 0x82BB0630, 128);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ReadBindingEndpoint(ctx.r28.u64, 0x82BB0654);
    ctx.r29.u64 = ctx.r3.u64;
    DispatchBindingRange(ctx.r28, ctx.r29, 0x82BB0688, 0x82BB06C0);
    Leave(__restgprlr_28, 128);
  }

  void DispatchBindingRange(const PPCRegister& owner, const PPCRegister& endpoint,
                            uint32_t lookup, uint32_t dispatch) const {
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    do {
      ctx.r11.u64 = fable2_ui_binding_flags(base, ctx.r31.u32);
      ctx.r10.u64 = ctx.r11.u32 & 0x80;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        DispatchEnabledBinding(owner.u32, endpoint.u64, lookup, dispatch);
      }
      ctx.xer.ca = ctx.r30.u32 > 0;
      --ctx.r30.u64;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      ctx.r31.u64 += 24;
    } while (!ctx.cr0.eq);
  }

  void DispatchEnabledBinding(uint32_t owner, uint64_t endpoint, uint32_t lookup,
                              uint32_t dispatch) const {
    ctx.r11.u64 = REX_LOAD_U32(static_cast<uint32_t>(endpoint));
    ctx.r3.u64 = endpoint;
    ctx.r4.u64 = fable2_ui_binding_id(base, ctx.r31.u32);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
    Dispatch(ctx.r10.u32, lookup);
    ctx.r9.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = REX_LOAD_U32(owner + 4);
      ctx.r9.u64 = 0;
      ctx.r8.u64 = 0;
      const auto values = fable2_ui_binding_values(base, ctx.r31.u32);
      ctx.r5.u64 = values.second;
      ctx.r4.u64 = values.first;
      ctx.r7.u64 = ctx.r31.u64 + 12;
      ctx.r6.u64 = ctx.r31.u64 + 8;
      ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 28);
      Dispatch(ctx.r10.u32, dispatch);
    }
  }

  void UpdateBindingWord() const {
    Enter(__savegprlr_28, 0x82BB06E0, 128);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r6.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      WriteBindingWord(REX_LOAD_U32(ctx.r31.u32 + 8));
    } else {
      ReadBindingEndpoint(ctx.r31.u64, 0x82BB0710);
      ctx.r9.u64 = REX_LOAD_U32(ctx.r3.u32);
      ctx.r5.u64 = 4;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 76);
      Dispatch(ctx.r8.u32, 0x82BB0728);
      ctx.r7.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        WriteBindingWord(REX_LOAD_U32(ctx.r31.u32 + 8));
      } else {
        UpdateLinkedBindingWord();
      }
    }
    Leave(__restgprlr_28, 128);
  }

  void UpdateLinkedBindingWord() const {
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      return;
    }
    const auto group = fable2_ui_find_binding_group(base, ctx.r10.u32, ctx.r30.u32);
    ctx.r9.u64 = group.label;
    ctx.r11.u64 = group.start;
    if (group.found) {
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r30.u32, ctx.xer);
      WriteBindingWord(group.start);
    } else {
      ctx.r10.u64 = 0;
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    }
  }

  void WriteBindingWord(uint64_t group) const {
    const auto word = fable2_ui_set_binding_word(base, group, ctx.r29.u32, ctx.r28.u8);
    ctx.r9.u64 = ctx.r28.u8;
    ctx.r6.u64 = word.previous;
    ctx.r11.u64 = word.address;
    ctx.r10.u64 = ctx.r11.u64 + 12;
    ctx.r8.u64 = std::countl_zero(ctx.r9.u32);
    ctx.r4.u64 = word.previous & 0x7fffffff;
    ctx.r7.u64 = (ctx.r8.u32 << 26) & 0x80000000;
    ctx.r5.u64 = ctx.r7.u64 ^ 0x80000000;
    ctx.r3.u64 = word.updated;
  }

  void DispatchBindingGroups() const {
    Enter(__savegprlr_27, 0x82BB02D8, 128);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r4.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    ctx.r28.u64 = REX_LOAD_U32(ctx.r29.u32 + 32);

    if (ctx.cr6.eq) {
      DispatchUnqualifiedBindings();
      VisitLinkedBindings(0, 0x82BB0444);
    } else {
      DispatchQualifiedBindings();
      VisitLinkedBindings(ctx.r31.u32, 0x82BB03BC);
    }
    Leave(__restgprlr_27, 128);
  }

  void DispatchQualifiedBindings() const {
    ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
    ctx.r10.u64 = 0;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (!ctx.cr6.gt || !FindQualifiedBinding(ctx.r31.u32)) {
      return;
    }
    const auto group = fable2_ui_binding_range(base, ctx.r11.u32);
    ctx.r9.u64 = group.count;
    ctx.r10.u64 = 0;
    ctx.r7.u64 = group.count;
    ctx.r6.s64 = static_cast<int16_t>(group.start);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
    ctx.r9.s64 = static_cast<int16_t>(group.count);
    ctx.r11.u64 = ctx.r8.u64 + ctx.r6.u32 * 8u;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (!ctx.cr6.gt || !FindQualifiedBinding(ctx.r27.u32)) {
      return;
    }
    const auto binding = fable2_ui_binding_range(base, ctx.r11.u32);
    ctx.r10.u64 = binding.count;
    ctx.r9.u64 = binding.start;
    DispatchBindingGroup(binding, 0x82BB0388);
  }

  bool FindQualifiedBinding(uint32_t target) const {
    const auto match = fable2_ui_find_binding_record(base, ctx.r11.u64, ctx.r9.u32, target);
    ctx.r11.u64 = match.cursor;
    ctx.r8.u64 = match.key;
    ctx.r10.u64 = match.inspected;
    if (match.found) {
      ctx.cr6.compare<uint32_t>(ctx.r8.u32, target, ctx.xer);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r9.s32, ctx.xer);
    }
    return match.found;
  }

  void DispatchUnqualifiedBindings() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
    ctx.r30.u64 = 0;
    ctx.r31.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    do {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
      if (ctx.cr6.eq) {
        const auto binding = fable2_ui_binding_range(base, ctx.r31.u32);
        ctx.r11.u64 = binding.count;
        ctx.r10.u64 = binding.start;
        DispatchBindingGroup(binding, 0x82BB0408);
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
      ++ctx.r30.u64;
      ctx.r31.u64 += 8;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void DispatchBindingGroup(BindingRange binding, uint32_t resume) const {
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r5.s64 = static_cast<int16_t>(binding.count);
    ctx.r4.s64 = static_cast<int16_t>(binding.start);
    Call(sub_82BB0568, resume);
  }

  void VisitLinkedBindings(uint32_t qualifier, uint32_t resume) const {
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      const auto binding = fable2_ui_linked_binding_dispatch(base, ctx.r28.u32, qualifier, ctx.r27.u32);
      ctx.r11.u64 = binding.last_field;
      if (binding.matches) {
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
        ctx.r11.u64 = binding.count;
        ctx.r4.u64 = ctx.r28.u64 + 20;
        ctx.r3.u64 = ctx.r29.u64;
        ctx.r5.s64 = static_cast<int16_t>(binding.count);
        Call(sub_82BB0628, resume);
      }
      ctx.r28.u64 = REX_LOAD_U32(ctx.r28.u32);
      ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    }
  }

  void ApplyBindingKeyframe() const {
    Enter(__savegprlr_29, 0x82BB0918, 128);
    ctx.r30.u64 = ctx.r3.u64;
    const auto keyframe = fable2_ui_binding_keyframe(base, ctx.r30.u32, ctx.r4.u32);
    ctx.r31.u64 = keyframe.address;
    ctx.r11.u64 = keyframe.flags;
    ctx.r10.u64 = keyframe.flags & 0x40000000;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto pair = fable2_ui_keyframe_pair(base, ctx.r30.u32, ctx.r31.u32);
      ctx.r29.u64 = pair.address;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32);
      ctx.r11.u64 = pair.offset;
      ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 32);
      Dispatch(ctx.r9.u32, 0x82BB0968);
      ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32);
      const auto arguments = fable2_ui_keyframe_pair(base, ctx.r30.u32, ctx.r31.u32);
      ctx.r5.u64 = arguments.second;
      ctx.r6.u64 = ctx.r1.u64 + 80;
      ctx.r4.u64 = arguments.first;
      ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 12);
      Dispatch(ctx.r7.u32, 0x82BB0984);
      ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
      ctx.r5.u64 = ctx.r6.u32 * 4u;
      ctx.cr6.compare<int32_t>(ctx.r5.s32, 4, ctx.xer);
      if (ctx.cr6.gt) {
        InterpolateBindingKeyframe();
      }
      ctx.fpscr.disableFlushMode();
      ctx.f0.f64 = fable2_ui_store_binding_sample(base, ctx.r29.u32, ctx.r1.u32 + 80);
    }
    Leave(__restgprlr_29, 128);
  }

  void InterpolateBindingKeyframe() const {
    constexpr int64_t parameters = -2113273856;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r8.s64 = parameters;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
    ctx.r9.u64 = ctx.r11.u32 * 2u;
    ctx.r7.s64 = parameters - 27468;
    ctx.r6.u64 = ctx.r11.u64 + ctx.r9.u64;
    ctx.fpscr.disableFlushMode();
    ctx.r11.u64 = ctx.r6.u32 * 8u + ctx.r10.u64;
    ctx.r10.u64 = ctx.r11.u64 + 24;
    const double selected = fable2_ui_indexed_scalar(base, ctx.r1.u32 + 80);
    const auto span = fable2_ui_apply_binding_interpolation(base, ctx.r11.u32, selected);
    ctx.cr6.compare(span.span, span.zero);
    ctx.f5.f64 = span.result_end;
    ctx.f6.f64 = span.end;
    ctx.f7.f64 = span.result_start;
    ctx.f8.f64 = span.written_span;
    ctx.f9.f64 = span.span_difference;
    ctx.f10.f64 = span.scale;
    ctx.f11.f64 = span.end;
    ctx.f12.f64 = span.end_weight;
    ctx.f13.f64 = span.start_weight;
  }

  void DispatchBindingBlock() const {
    Enter(__savegprlr_25, 0x82BB0030, 144);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r27.u32 + 4);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 44);
    Dispatch(ctx.r10.u32, 0x82BB0050);
    ctx.r26.u64 = ctx.r31.u32 * 32u;
    ctx.r25.u64 = ctx.r3.u64;
    const auto block = fable2_ui_binding_block(base, ctx.r27.u32, ctx.r26.u32);
    ctx.r11.u64 = block.descriptor;
    ctx.r28.u64 = 0;
    ctx.r9.u64 = block.flags;
    ctx.r31.u64 = block.first;
    ctx.r8.u64 = ctx.r9.u32 & 0x7ffffff;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      DispatchBindingParts();
    }
    Leave(__restgprlr_25, 144);
  }

  void DispatchBindingParts() const {
    do {
      const auto part = fable2_ui_binding_block_part(base, ctx.r31.u64);
      ctx.r10.u64 = part.raw_count;
      ctx.r9.u64 = part.raw_count & 0xfffe;
      ctx.r8.u64 = part.entry_header;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      ctx.r11.u64 = part.payload - ctx.r31.u64;
      ctx.r29.u64 = part.payload;
      if (!ctx.cr6.eq) {
        DispatchBindingEntries();
      }
      const auto block = fable2_ui_binding_block(base, ctx.r27.u32, ctx.r26.u32);
      ++ctx.r28.u64;
      ctx.r10.u64 = fable2_ui_binding_part_count(base, ctx.r31.u32);
      ctx.r9.u64 = block.descriptor;
      ctx.r8.u64 = (ctx.r10.u32 >> 1) + 1;
      ctx.r7.u64 = block.flags;
      ctx.r11.u64 = (ctx.r8.u32 * 2u) & 0xfffffffc;
      ctx.r6.u64 = block.flags & 0x7ffffff;
      ctx.r31.u64 = ctx.r29.u64 + ctx.r11.u64;
      ctx.cr6.compare<uint32_t>(ctx.r28.u32, ctx.r6.u32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void DispatchBindingEntries() const {
    ctx.r30.u64 = 0;
    do {
      const auto entry = fable2_ui_binding_part_entry(base, ctx.r29.u32, ctx.r30.u32);
      ctx.r11.u64 = entry.raw;
      ctx.r10.u64 = entry.flag_bits;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (entry.use_handle) {
        ctx.r10.u64 = REX_LOAD_U32(ctx.r25.u32);
        ctx.r4.u64 = entry.handle;
        ctx.r3.u64 = ctx.r25.u64;
        ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
        Dispatch(ctx.r9.u32, 0x82BB00D8);
      }
      ctx.r10.u64 = fable2_ui_binding_part_count(base, ctx.r31.u32);
      ctx.r9.u64 = ctx.r30.u64 + 1;
      ctx.r11.u64 = ctx.r9.u16;
      ctx.r8.u64 = ctx.r10.u32 >> 1;
      ctx.r30.u64 = ctx.r11.u64;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void DispatchBindingPacket() const {
    Enter(__savegprlr_25, 0x82BB0150, 144);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ReadBindingEndpoint(ctx.r30.u64, 0x82BB0170);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32);
    ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 44);
    Dispatch(ctx.r7.u32, 0x82BB018C);
    ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r6.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + 48);
    Dispatch(ctx.r4.u32, 0x82BB01A8);

    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r28.u64 = REX_LOAD_U32(ctx.r29.u32);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r10.u64 = fable2_ui_binding_packet_halfword(base, ctx.r29.u32, 6);
    ctx.r5.u64 = 8192;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 80);
    ctx.r6.u64 = ctx.r10.u32 & 1;
    Dispatch(ctx.r9.u32, 0x82BB01D4);
    ctx.r8.u64 = fable2_ui_binding_packet_halfword(base, ctx.r29.u32, 4);
    ctx.r27.u64 = ctx.r29.u64 + 8;
    ctx.r7.u64 = ctx.r8.u32 & 0xfffe;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      DispatchPacketItems();
    }

    ctx.r11.u64 = fable2_ui_binding_packet_halfword(base, ctx.r29.u32, 4);
    ctx.r10.u64 = fable2_ui_binding_packet_halfword(base, ctx.r29.u32, 6);
    ctx.r11.u64 = (ctx.r11.u32 * 4u) & 0xfffffff8;
    ctx.r9.u64 = ctx.r10.u32 & 0xfffe;
    ctx.r31.u64 = ctx.r11.u64 + ctx.r27.u64;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      DispatchPacketAtoms();
    }
    ctx.r11.u64 = fable2_ui_binding_packet_halfword(base, ctx.r29.u32, 6) >> 1;
    ctx.r10.u64 = ctx.r11.u64 + 1;
    ctx.r11.u64 = (ctx.r10.u32 * 2u) & 0xfffffffc;
    ctx.r3.u64 = ctx.r11.u64 + ctx.r31.u64;
    Leave(__restgprlr_25, 144);
  }

  void DispatchPacketItems() const {
    ctx.r30.u64 = 0;
    do {
      ctx.r11.u64 = ctx.r30.u32 * 8u;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32);
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r11.u64 += ctx.r27.u64;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 72);
      const auto item = fable2_ui_binding_packet_item(base, ctx.r11.u32);
      ctx.r8.u64 = item.flags;
      ctx.r6.u64 = item.value;
      ctx.r5.u64 = item.subcommand;
      Dispatch(ctx.r9.u32, 0x82BB0218);
      ctx.r6.u64 = fable2_ui_binding_packet_halfword(base, ctx.r29.u32, 4);
      ctx.r7.u64 = ctx.r30.u64 + 1;
      ctx.r5.u64 = ctx.r6.u32 >> 1;
      ctx.r30.u64 = ctx.r7.u16;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r5.u32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void DispatchPacketAtoms() const {
    ctx.r30.u64 = 0;
    do {
      ctx.r11.u64 = ctx.r30.u32 * 2u;
      ctx.r4.u64 = ctx.r28.u64;
      const auto atom = fable2_ui_binding_packet_atom(base, ctx.r31.u32, ctx.r11.u32);
      ctx.cr6.compare<uint32_t>(atom.alternate, 0, ctx.xer);
      ctx.r9.u64 = atom.raw;
      ctx.r6.u64 = atom.parameter;
      ctx.r5.u64 = atom.handle;
      ctx.r3.u64 = atom.alternate ? ctx.r26.u64 : ctx.r25.u64;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32);
      ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
      Dispatch(ctx.r8.u32, 0x82BB0294);
      ctx.r10.u64 = fable2_ui_binding_packet_halfword(base, ctx.r29.u32, 6);
      ctx.r9.u64 = ctx.r30.u64 + 1;
      ctx.r8.u64 = ctx.r10.u32 >> 1;
      ctx.r11.u64 = ctx.r9.u16;
      ctx.r30.u64 = ctx.r11.u64;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void ApplyBindingConfiguration() const {
    Enter(__savegprlr_26, 0x82BAFCE8, 144);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r26.u64 = ctx.r5.u64;
    ReadBindingEndpoint(ctx.r30.u64, 0x82BAFD0C);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32);
    ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 36);
    Dispatch(ctx.r7.u32, 0x82BAFD28);
    ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r5.u64 = 4;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r6.u32 + 76);
    Dispatch(ctx.r11.u32, 0x82BAFD48);
    ctx.r10.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ConfigureDefaultBinding();
      DispatchDefaultBindingPackets();
      VisitBindingPresets(ctx.r29, false);
    } else {
      VisitBindingPresets(ctx.r27, true);
    }
    Leave(__restgprlr_26, 144);
  }

  void SetBindingOptions(BindingConfiguration config) const {
    ctx.r5.u64 = config.span;
    ctx.r6.u64 = config.mode;
    ctx.r7.u64 = config.limited;
    ctx.r8.u64 = config.forward;
  }

  void ConfigureDefaultBinding() const {
    ctx.r31.u64 = ctx.r26.u32 * 32u;
    const auto block = fable2_ui_binding_block(base, ctx.r30.u32, ctx.r31.u32);
    ctx.r11.u64 = block.descriptor;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r9.u32 + 56);
    const auto config = fable2_ui_binding_configuration(base, ctx.r11.u32);
    ctx.r27.u64 = config.first_packet;
    ctx.r10.u64 = config.first;
    SetBindingOptions(config);
    Dispatch(ctx.r9.u32, 0x82BAFDA4);

    const auto current = fable2_ui_binding_block(base, ctx.r30.u32, ctx.r31.u32);
    ctx.r7.u64 = REX_LOAD_U32(ctx.r29.u32);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r8.u64 = current.descriptor;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 60);
    ctx.r6.u64 = current.flags;
    ctx.r5.u64 = (current.flags >> 29) & 1;
    Dispatch(ctx.r11.u32, 0x82BAFDCC);
  }

  void DispatchDefaultBindingPackets() const {
    const auto first = fable2_ui_binding_block(base, ctx.r30.u32, ctx.r31.u32);
    ctx.r11.u64 = first.descriptor - ctx.r31.u64;
    ctx.r29.u64 = 0;
    ctx.r10.u64 = first.descriptor;
    ctx.r9.u64 = first.flags;
    ctx.r8.u64 = first.flags & 0x7ffffff;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      do {
        ctx.r4.u64 = ctx.r27.u64;
        ctx.r3.u64 = ctx.r30.u64;
        Call(DispatchVcallSequence7_82BB0148, 0x82BAFDF4);
        const auto block = fable2_ui_binding_block(base, ctx.r30.u32, ctx.r31.u32);
        ctx.r11.u64 = block.descriptor;
        ++ctx.r29.u64;
        ctx.r27.u64 = ctx.r3.u64;
        ctx.r10.u64 = block.flags;
        ctx.r9.u64 = block.flags & 0x7ffffff;
        ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r9.u32, ctx.xer);
      } while (ctx.cr6.lt);
    }
  }

  void ConfigureBindingPreset(uint32_t descriptor) const {
    ctx.r31.u64 = descriptor;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32);
    ctx.r3.u64 = ctx.r29.u64;
    const auto config = fable2_ui_binding_configuration(base, ctx.r31.u32);
    ctx.r10.u64 = config.raw_flags;
    ctx.r9.u64 = config.last;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 56);
    SetBindingOptions(config);
    Dispatch(ctx.r11.u32, 0x82BAFECC);

    ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r5.u64 = (ctx.r9.u32 >> 29) & 1;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 60);
    Dispatch(ctx.r8.u32, 0x82BAFEEC);
  }

  void VisitBindingPresets(PPCRegister& node, bool selected) const {
    node.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
    ctx.cr6.compare<uint32_t>(node.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      const auto preset = fable2_ui_binding_preset(base, node.u32, ctx.r26.u32, ctx.r28.u32, selected);
      ctx.r11.u64 = preset.last_field;
      if (preset.compatible) {
        ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
        if (selected) {
          ConfigureBindingPreset(preset.descriptor);
        }
        DispatchLinkedBindingPackets(node.u32, selected ? 0x82BAFF04 : 0x82BAFE50);
      }
      node.u64 = REX_LOAD_U32(node.u32);
      ctx.cr6.compare<uint32_t>(node.u32, 0, ctx.xer);
    }
  }

  void DispatchLinkedBindingPackets(uint32_t node, uint32_t resume) const {
    ctx.r31.u64 = REX_LOAD_U32(node + 20);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r31.u64 + 8;
      ctx.r3.u64 = ctx.r30.u64;
      Call(DispatchVcallSequence7_82BB0148, resume);
      ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    }
  }

  void ReadByte(uint32_t field, uint32_t resume) const {
    SaveLink();
    GetState(resume);
    ctx.r3.u64 = fable2_ui_control_byte(base, ctx.r3.u32, field);
    RestoreLink();
  }

  void ReadFlag(uint32_t index, uint32_t resume) const {
    SaveLink();
    GetState(resume);
    const auto flag = fable2_ui_control_flag(base, ctx.r3.u32, index);
    ctx.r9.u64 = flag.previous;
    ctx.r3.u64 = flag.updated;
    RestoreLink();
  }

  void StepSelection(bool forward, uint32_t begin, uint32_t get, uint32_t set) const {
    Enter(__savegprlr_29, begin, 112);
    ctx.r31.u64 = ctx.r3.u64;
    if (forward) {
      ctx.r29.u64 = ctx.r4.u64;
      ctx.r30.u64 = ctx.r5.u64;
    } else {
      ctx.r30.u64 = ctx.r4.u64;
      ctx.r29.u64 = ctx.r5.u64;
    }
    GetState(get);
    const auto step = fable2_ui_step_control(
        base, ctx.r3.u32, forward ? ctx.r30.u64 : 0 - ctx.r29.u64);
    ctx.r11.u64 = step.selection;
    ctx.r10.u64 = step.maximum;
    ctx.r9.u64 = step.current;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r9.s32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32);
      ctx.r6.u64 = 1;
      ctx.r5.u64 = ctx.r11.u64;
      ctx.r4.u64 = forward ? ctx.r29.u64 : ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
      Dispatch(ctx.r9.u32, set);
    }
    Leave(__restgprlr_29, 112);
  }

  void RestoreDefaultSelection() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    GetState(0x82BAF904);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r9.u64 = ctx.r3.u64;
    ctx.r6.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r9.u64;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 8);
    ctx.r5.u64 = fable2_ui_control_byte(base, ctx.r9.u32, 44);
    Dispatch(ctx.r7.u32, 0x82BAF928);
    LeaveInline(96, false);
  }

  void WriteValue() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r5.u64;
    GetState(0x82BAF964);
    ctx.r9.u64 = ctx.r3.u64 + 48;
    const auto flags = fable2_ui_set_control_value(base, ctx.r9.u32, ctx.r31.u32);
    ctx.r8.u64 = flags.previous;
    ctx.r7.u64 = flags.updated;
    LeaveInline(96, false);
  }

  void WriteFlag() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r5.u64;
    GetState(0x82BAFABC);
    ctx.r9.u64 = ctx.r3.u64 + 48;
    ctx.r8.u64 = ctx.r31.u8;
    ctx.r7.u64 = fable2_ui_set_control_flag(base, ctx.r9.u32, ctx.r8.u8);
    LeaveInline(96, false);
  }

  void StartAction() const {
    Enter(__savegprlr_26, 0x82BAFA08, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r6.u64;
    ctx.r27.u64 = ctx.r7.u64;
    ctx.r26.u64 = ctx.r8.u64;
    GetState(0x82BAFA34);
    ctx.r9.u64 = ctx.r3.u64 + 48;
    const auto action = fable2_ui_start_control_action(
        base, ctx.r9.u32, ctx.r29.u32, ctx.r28.u32, ctx.r27.u64);
    ctx.r27.u64 = action.combined;
    ctx.r3.u64 = ctx.r31.u64 - 76;
    ctx.r6.u64 = ctx.r26.u64;
    ctx.r5.u64 = 16384;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r10.u64 = action.packed;
    ctx.r8.u64 = action.flags;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 80);
    Dispatch(ctx.r11.u32, 0x82BAFA90);
    Leave(__restgprlr_26, 144);
  }

  void ResolveSelectionTarget(PPCRegister& state, uint32_t resume) const {
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 - 72);
    state.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r9.u64;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32);
    ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 40);
    Dispatch(ctx.r7.u32, resume);
  }

  void SelectFromTarget() const {
    Enter(__savegprlr_28, 0x82BAF6B8, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    GetState(0x82BAF6D8);
    ResolveSelectionTarget(ctx.r30, 0x82BAF6F4);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
    const auto setting = fable2_ui_control_code(base, ctx.r30.u32, 42);
    ctx.r5.u64 = setting.code;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r6.u64 = setting.selection;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
    Dispatch(ctx.r10.u32, 0x82BAF710);
    ctx.r5.u64 = ctx.r3.u8;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 1, ctx.xer);
    const auto choice = fable2_ui_validate_control_choice(base, ctx.r30.u32, ctx.r5.u8);
    if (!ctx.cr6.lt) {
      ctx.r11.u64 = choice.limit;
      ctx.cr6.compare<uint32_t>(ctx.r5.u32, ctx.r11.u32, ctx.xer);
    }
    if (choice.valid) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
      ctx.r6.u64 = 1;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
      Dispatch(ctx.r10.u32, 0x82BAF744);
    } else {
      ctx.r11.s64 = -2093940736;
      ctx.r10.s64 = -2112880640;
      ctx.r3.u64 = 2;
      ctx.r4.u64 = ctx.r10.u64 - 11668;
      ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
      Dispatch(ctx.r9.u32, 0x82BAF768);
    }
    Leave(__restgprlr_28, 128);
  }

  void PublishSelection() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    GetState(0x82BAFB0C);
    ResolveSelectionTarget(ctx.r31, 0x82BAFB28);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
    const auto setting = fable2_ui_control_code(base, ctx.r31.u32, 43);
    ctx.r5.u64 = setting.selection;
    ctx.r4.u64 = setting.code;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 16);
    Dispatch(ctx.r10.u32, 0x82BAFB40);
    LeaveInline(96, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...) \
  extern "C" REX_FUNC(symbol) { \
    if (fable2::functrace::enabled()) { \
      __imp__##symbol(ctx, base); \
      return; \
    } \
    ControlCall{{ctx, base}}.operation(__VA_ARGS__); \
  }
#include "RustUiControlState.inc"
#undef UI_ENTRY

#endif
