#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <array>
#include <bit>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiScriptValues.inc"
#undef UI_CALLEE
#undef UI_ENTRY

extern "C" void fable2_gui_release_menu_render_state(uint32_t);

DECLARE_REX_FUNC(ProcessAndGetPointerAndProcess_821885C0);
DECLARE_REX_FUNC(DispatchAndAdjustPos_8227BB58);
DECLARE_REX_FUNC(sub_82BC9860);
DECLARE_REX_FUNC(__savegprlr_17);
DECLARE_REX_FUNC(__restgprlr_17);
DECLARE_REX_FUNC(ProcessFloatToInt_82BAE368);
DECLARE_REX_FUNC(sub_82BBF2E8);
DECLARE_REX_FUNC(FloatToIntProcess_82284810);
DECLARE_REX_FUNC(ProcessAndIndexedRegion2_823F9A78);
DECLARE_REX_FUNC(__savegprlr_20);
DECLARE_REX_FUNC(__restgprlr_20);
DECLARE_REX_FUNC(MemMove_SdkRuntime_82CAA2E0);
DECLARE_REX_FUNC(ProcessAndComputeAndProcess29_82BBA130);
DECLARE_REX_FUNC(ProcessIndexedRegion_82BA9068);
DECLARE_REX_FUNC(IncrementAndCheckThreshold_8219EE00);
DECLARE_REX_FUNC(ProcessApply_8227B7E0);
DECLARE_REX_FUNC(ProcessAndCountAndProcess_82BC7060);
DECLARE_REX_FUNC(ProcessAndDispatchIndexedValue_822A5E98);
DECLARE_REX_FUNC(ProcessAndGuardedDispatch_822C05F8);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(ElementAccess_821E1498);
DECLARE_REX_FUNC(ProcessAndStoreElement_82BB1E58);
DECLARE_REX_FUNC(sub_82BAB958);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess151_82BB1ED0);
DECLARE_REX_FUNC(ProcessAndStoreElement2_821E1548);
DECLARE_REX_FUNC(__savegprlr_22);
DECLARE_REX_FUNC(__restgprlr_22);
DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(HashCstring_82188CF0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess342_82BC5C08);
DECLARE_REX_FUNC(ProcessAndLookupAndDispatch_82BCA5F8);
DECLARE_REX_FUNC(ProcessAndHashString2_821E1408);
DECLARE_REX_FUNC(InsertHashEntry_8219CDA8);
DECLARE_REX_FUNC(GetIndexedPointer_82BC5448);
DECLARE_REX_FUNC(SearchElementArray_822CDF48);
DECLARE_REX_FUNC(GetTypedField_822AF338);
DECLARE_REX_FUNC(GrowAndZeroBuffer_82BC55B8);
DECLARE_REX_FUNC(sub_82BC6680);
DECLARE_REX_FUNC(ProcessAndConvertFloat_82BCA588);
DECLARE_REX_FUNC(sub_82BC68F0);
DECLARE_REX_FUNC(StateDispatch_82BCA7D8);
DECLARE_REX_FUNC(ProcessAndGrowAndSerialize_823F99E8);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(sub_82188568);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion2_82BA8F18);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1776_82BCBDC8);
DECLARE_REX_FUNC(StringInsert_82BA8850);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess154_82BC6A18);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1815_82BB3368);
DECLARE_REX_FUNC(ProcessAndVcallAndProcess33_82BBC6B8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess47_82BAA458);
DECLARE_REX_FUNC(FindChar_82CA3980);
DECLARE_REX_FUNC(ProcessAndDispatchByType2_82BC5B30);
DECLARE_REX_FUNC(StringCopyN_822CD828);
DECLARE_REX_FUNC(GrowRegion_823F9AE0);
DECLARE_REX_FUNC(Serialize_82CA3EB8);
DECLARE_REX_FUNC(sub_82BB5BD0);
DECLARE_REX_FUNC(sub_82BB43A0);
DECLARE_REX_FUNC(ProcessAndCopyFloats_82BB42A0);
DECLARE_REX_FUNC(ProcessAndClearFields_82BA8800);
DECLARE_REX_FUNC(ProcessAndCompareAndProcess_82BA8AC8);
DECLARE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60);
DECLARE_REX_FUNC(sub_82BBC658);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess158_82BCCB88);
DECLARE_REX_FUNC(ProcessAndIterateLinkedList_82BCC6F0);
DECLARE_REX_FUNC(ProcessStructure_Recursive_82BCB610);
DECLARE_REX_FUNC(ProcessAndDispatchAndAdjust_82BCD698);

extern "C" void fable2_gui_prepare_widget_script_call(PPCContext&, uint8_t*);

DECLARE_REX_FUNC(sub_82BC67F0);

DECLARE_REX_FUNC(ProcessAdjustPosition_82BCA340);

DECLARE_REX_FUNC(GetGlobalValue_82CB7D90);
DECLARE_REX_FUNC(sub_82CA6300);
namespace {

constexpr int64_t kWidgetCollectionLabels = -2113208320;

constexpr int64_t kWidgetActionPage = -2092171264;
constexpr int64_t kWidgetActionScalePage = -2113273856;
constexpr int64_t kWidgetClassPage = -2093940736;
constexpr int64_t kWidgetMemberReadJump = -2101673984 + 28396;
constexpr int64_t kWidgetMemberWriteJump = -2101673984 + 29452;

constexpr int64_t kScriptConstants = -2113339392;
constexpr int64_t kNoValue = kScriptConstants + 1876;
constexpr int64_t kEqualityJumpTable = -2101542912 - 32112;
constexpr int64_t kNamedLookupPage = -2093875200;
constexpr int64_t kPrimaryLookupKey = -2113929216 + 3488;
constexpr int64_t kTypedLookupKey = -2112880640 - 11556;

constexpr int64_t kHostValueJumpTable = -2101608448 - 25236;
constexpr int64_t kScriptExportJumpTable = -2101608448 - 24684;
constexpr int64_t kBridgeMessages = -2112880640;

struct ScriptStackRelocation {
  uint64_t frame_limit_register, last_relocated_slot, stack_base;
  int64_t base_slot;
  uint64_t base_distance, allocation, base_offset;
  uint32_t comparison_frame, comparison_limit;
  bool carry;
};
struct ScriptStackResize {
  uint64_t capacity, capacity_with_sentinel, new_bytes;
  uint32_t old_capacity, allocation;
};
struct ParsedScriptNumber { double rounded; uint32_t stored_bits; };
struct ScriptValue { uint32_t payload, kind; };
enum class BridgeValueKind : uint8_t {
  Nil, Integer, Number, Boolean, String, Handle, Unsupported, Missing,
};
struct ScriptBridgeValueKind { uint32_t tag; BridgeValueKind kind; };
struct HostValuePush {
  uint64_t next;
  double number, rounded;
  uint32_t slot, input, tag;
};
struct ScriptPoolString { uint64_t bytes; uint32_t length; };
struct StackShift {
  uint64_t position;
  uint32_t payload, tag, compare_left, compare_right, scratch;
  bool moved;
};
struct StackReservation {
  uint64_t used_bytes, free_bytes, requested_slots;
  uint32_t requested_bytes, top, limit;
  int32_t depth_with_request;
  uint32_t capacity;
  bool carry, allowed, grow;
};
struct FrameLimit { uint32_t previous, frame; uint64_t required; };
struct Predicate { uint32_t tested, compare_to; bool tag_read, result; };
struct Equivalence {
  double left_number, right_number;
  uint32_t left, right, jump_entry, tag;
  uint8_t kind;
  bool equal;
};
struct ScriptInteger { double number; int64_t integer; };
struct Metatable { uint64_t next; uint32_t tag, table, global_state, global_offset, destination; bool reads_object; };
struct Environment { uint64_t next; uint32_t object, output, payload, tag, kind; };
struct Collector { uint32_t global_state, current, threshold; };
struct WriteBarrier {
  uint32_t source, source_mark, target, target_mark, global_state, previous, recolor,
      cleared_mark, collector_phase, tag;
  uint8_t stage;
};

struct ScriptHashMargin { uint32_t limit, top; uint64_t bytes; };
struct ScriptHashGrowth { uint32_t capacity; uint64_t request; };
struct ScriptNamedTable { uint64_t position; uint32_t tag; bool exists; };
struct ScriptDuplicate { uint32_t payload, tag; uint64_t top; };
struct CallbackReferenceNumber { double exact, rounded; };
struct ScriptLookupCheckpoint {
  uint64_t difference;
  uint32_t top, base;
  int32_t depth;
  bool carry;
};
constexpr int64_t kWidgetDiagnosticsPage = -2093940736;
constexpr int64_t kWidgetJumpPage = -2101608448;

struct WidgetCallbackCalls {
  uint32_t find_options, read_options, find_index, read_index, convert_index, read_integer;
  uint32_t error_pool, error_free, error_table, error_missing_resume, error_type_resume, error_finish;
  int32_t error_missing, error_type;
};

constexpr WidgetCallbackCalls kNamedWidgetCallbacks{
    0x82BB9308, 0x82BB9314, 0x82BB932C, 0x82BB9338, 0x82BB9354, 0x82BB9368,
    0x82BB954C, 0x82BB9558, 0x82BB956C, 0x82BB95A0, 0x82BB95C4, 0x82BB95D8,
    -8536, -8584,
};

constexpr WidgetCallbackCalls kWidgetCallbacks{
    0x82BB9838, 0x82BB9844, 0x82BB985C, 0x82BB9868, 0x82BB9884, 0x82BB9898,
    0x82BB9AA8, 0x82BB9AB4, 0x82BB9AC8, 0x82BB9AFC, 0x82BB9B20, 0x82BB9B34,
    -8416, -8464,
};

struct WidgetPropertyNameCall {
  uint32_t argument, convert, collect, error;
  bool type_in_r10, reload_error_table;
};
struct WidgetScriptProperty { int32_t callback_offset, name_offset; };
struct WidgetParentCheck { uint64_t last_parent; bool found; };
struct WidgetCallbackProbe { uint32_t matched_or_last; bool reserved; };
struct WidgetCallbackRecord { uint32_t state, widget, hash; };
struct WidgetCallbackShift {
  uint32_t count, table;
  uint64_t destination, source, remaining;
  uint32_t bytes;
};
struct WidgetCallbackStatus { uint32_t top, leading_zeros; bool accepted; };
struct WidgetRawFilter { uint32_t expected, packed_value, actual; };
struct WidgetRawInteger { double number, rounded; };
struct WidgetRawBooleans {
  uint32_t left_leading_zeros, right_leading_zeros, left_value, right_value;
};
struct WidgetEventFlags { uint32_t descriptor; uint16_t flags; uint8_t family; bool active; };
struct WidgetEventValue { uint32_t top, value; uint64_t next; };
struct WidgetEventCall { uint64_t first, anchor_offset; uint32_t top, anchor; };
struct WidgetRegistration {
  int64_t callback_page, finish_page;
  int32_t scope_name, methods, finish_scope, finish_class;
};
struct WidgetFieldRegistration { int64_t name_page; int32_t name_offset, value_offset; uint32_t index; };
struct WidgetMethodRegistration { uint32_t name, value; };
struct WidgetFieldPair { uint64_t first, last; uint32_t top, base; };
struct WidgetArgumentName { uint64_t characters; uint32_t object; bool carry; };
enum class WidgetActionKey : uint8_t { Scaled, Default, Text };
struct WidgetChildBounds { uint32_t entry, bounds; uint8_t visible; };
struct WidgetMatrixScale { std::array<double, 5> input, output; double scale; };
struct IndexedBufferState { uint32_t storage, capacity, count; };
struct WidgetClassName { uint32_t name, offset; uint8_t type; };
struct WidgetStatusNumber { double scale, exact, rounded, scaled; int32_t value; };
struct ScriptWidgetStackReset { uint64_t top; uint32_t base, compared_top, compared_base; bool grew; };
struct WidgetVirtualMethod { uint32_t table, method; };
struct WidgetArgumentSlot { uint64_t position; uint32_t top; };
struct BufferResize {
  uint64_t cursor, segment_base, initial_cursor, target_or_step, latest_step, latest_target;
  bool wrote_entries;
};
struct WidgetDescriptorMatch {
  uint32_t candidate, input_field, candidate_field, value_index;
  bool matches, input_is_first_word;
};
struct ScriptLookupArgument { uint64_t slot; uint32_t top, table; };
struct ScriptLookupValue { uint64_t next_top; uint32_t top, nil_slot; ScriptValue value; };
enum class ScriptLookupAction : uint8_t { Exhausted, Compare, Retry, Found };
struct ScriptLookupStep { uint64_t top; ScriptLookupAction action; };
struct ScriptStackAllocation {
  uint32_t bytes;
  uint64_t limit;
};

struct ScriptStackInitialization {
  uint32_t bytes;
  uint64_t limit;
  uint64_t first;
  uint64_t end;
};

struct ScriptCoroutineLink {
  uint32_t previous;
  uint8_t mark;
};

struct ScriptCoroutineInheritance {
  uint32_t environment;
  uint32_t environment_tag;
  uint8_t hook_mask;
  uint32_t hook_delay;
  uint32_t hook;
};

struct ScriptBufferRelease {
  uint32_t address;
  uint32_t count;
  uint64_t units;
  uint32_t bytes;
};


extern "C" {
ParsedScriptNumber fable2_ui_round_parsed_script_number(double);
uint32_t fable2_ui_script_number_suffix_class(uint8_t*, uint32_t, uint8_t);
uint32_t fable2_ui_store_widget_name_hash(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_copy_widget_path_tail(uint8_t*, uint32_t, uint64_t);
uint32_t fable2_ui_widget_path_lookup_key(uint8_t*, bool);
void fable2_ui_initialize_widget_asset_array(uint8_t*, uint32_t, double);
IndexedBufferState fable2_ui_indexed_buffer_state(uint8_t*, uint32_t);
WidgetMatrixScale fable2_ui_scale_widget_matrix(uint8_t*, uint32_t);
WidgetChildBounds fable2_ui_widget_child_bounds(uint8_t*, uint32_t);
WidgetMatrixScale fable2_ui_scale_widget_matrix_by(uint8_t*, uint32_t, double);
void fable2_ui_seed_widget_child_bounds(uint8_t*, uint32_t, double, double);
void fable2_ui_widget_copy_point(uint8_t*, uint32_t, uint32_t, std::array<double, 3>*);
WidgetClassName fable2_ui_widget_class_name(uint8_t*, uint32_t);
uint32_t fable2_ui_widget_member_flag_key(uint8_t*, bool);
int64_t fable2_ui_widget_member_type(uint8_t*, uint32_t);
void fable2_ui_clear_widget_display_name(uint8_t*, uint32_t);
WidgetStatusNumber fable2_ui_push_widget_status_number(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
uint32_t fable2_ui_widget_action_key(uint8_t*, WidgetActionKey);
ScriptInteger fable2_ui_widget_action_scaled_value(uint8_t*, double);
WidgetVirtualMethod fable2_ui_widget_virtual_method(uint8_t*, uint32_t, uint32_t);
ScriptWidgetStackReset fable2_ui_reset_widget_load_stack(uint8_t*, uint32_t);
uint64_t fable2_ui_write_indexed_header(uint8_t*, uint64_t, uint32_t, bool);
WidgetDescriptorMatch fable2_ui_match_widget_descriptor(uint8_t*, uint32_t, uint32_t, uint32_t);
WidgetArgumentName fable2_ui_widget_argument_name(uint8_t*, uint32_t);
WidgetArgumentSlot fable2_ui_widget_argument_slot(uint8_t*, uint32_t, uint32_t);
uint8_t fable2_ui_widget_optional_arguments(int32_t);
WidgetRegistration fable2_ui_widget_registration(uint32_t);
bool fable2_ui_widget_field_registration(uint32_t, uint32_t, WidgetFieldRegistration*);
WidgetMethodRegistration fable2_ui_widget_method_registration(uint8_t*, uint32_t);
WidgetFieldPair fable2_ui_widget_field_pair(uint8_t*, uint32_t);
BufferResize fable2_ui_resize_buffer(uint8_t*, uint32_t, int32_t);
BridgeValueKind fable2_ui_host_value_kind(uint8_t);
ScriptBridgeValueKind fable2_ui_script_bridge_value_kind(uint8_t*, uint32_t);
HostValuePush fable2_ui_push_host_value(uint8_t*, uint32_t, uint32_t, BridgeValueKind);
ScriptPoolString fable2_ui_host_pool_string(uint8_t*, uint32_t);
uint32_t fable2_ui_script_string_payload(uint8_t*, uint32_t);
void fable2_ui_export_script_value(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_export_script_boolean(uint8_t*, uint32_t, uint32_t);
void fable2_ui_init_pool_string(uint8_t*, uint32_t, bool);
void fable2_ui_store_float(uint8_t*, double);
ScriptLookupCheckpoint fable2_ui_script_lookup_checkpoint(uint8_t*, uint32_t);
WidgetScriptProperty fable2_ui_widget_script_property(uint32_t);
WidgetParentCheck fable2_ui_widget_parent_check(uint8_t*, uint64_t, uint32_t);
uint8_t fable2_ui_widget_parent_kind(uint8_t*, uint32_t);
uint64_t fable2_ui_widget_assignment_depth(uint8_t*, bool);
WidgetCallbackProbe fable2_ui_widget_callback_probe(uint8_t*, uint32_t);
void fable2_ui_widget_write_callback_record(uint8_t*, uint32_t, WidgetCallbackRecord);
void fable2_ui_widget_write_callback_options(uint8_t*, uint32_t, uint16_t, bool);
WidgetCallbackShift fable2_ui_widget_callback_shift(uint8_t*, uint32_t, uint64_t, uint32_t);
WidgetCallbackStatus fable2_ui_widget_push_callback_status(uint8_t*, uint32_t, uint32_t, uint32_t);
WidgetRawFilter fable2_ui_widget_raw_filter(uint8_t*, uint32_t, uint32_t);
WidgetRawInteger fable2_ui_widget_raw_integer(int64_t);
WidgetRawBooleans fable2_ui_widget_raw_booleans(uint32_t, uint32_t);
WidgetEventFlags fable2_ui_widget_event_flags(uint8_t*, uint32_t);
WidgetEventValue fable2_ui_push_widget_event_value(uint8_t*, uint32_t, uint32_t);
WidgetEventCall fable2_ui_widget_event_call(uint8_t*, uint32_t, uint64_t, uint32_t);
ScriptLookupArgument fable2_ui_script_lookup_argument(uint8_t*, uint32_t, bool);
ScriptLookupValue fable2_ui_script_lookup_store_value(uint8_t*, uint32_t, uint32_t, bool);
ScriptLookupStep fable2_ui_script_lookup_step(uint8_t*, uint32_t, int32_t, bool);
uint32_t fable2_ui_script_hash_target(uint8_t*, uint32_t, bool);
ScriptHashMargin fable2_ui_store_script_hash(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptHashGrowth fable2_ui_script_hash_growth(uint8_t*, uint32_t);
uint32_t fable2_ui_init_script_hash_slot(uint8_t*, uint32_t);
ScriptNamedTable fable2_ui_provision_script_table(uint8_t*, uint32_t, uint32_t);
ScriptDuplicate fable2_ui_duplicate_script_table(uint8_t*, uint32_t);
uint64_t fable2_ui_push_nil_tag(uint8_t*, uint32_t);
ScriptValue fable2_ui_copy_script_value(uint8_t*, uint32_t, uint32_t);
void fable2_ui_write_script_value(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_script_value_tag(uint8_t*, uint32_t);
ScriptBufferRelease fable2_ui_script_buffer_release(uint8_t*, uint32_t, bool);
uint32_t fable2_ui_begin_script_teardown(uint8_t*, uint32_t);
uint32_t fable2_ui_subtract_script_allocation(uint8_t*, uint32_t, uint32_t);
void fable2_ui_clear_script_buffer(uint8_t*, uint32_t, uint32_t);
uint8_t fable2_ui_mark_script_init_name(uint8_t*, uint32_t, uint32_t, uint32_t, uint8_t);
uint32_t fable2_ui_set_script_initial_limit(uint8_t*, uint32_t);
ScriptStackAllocation fable2_ui_install_script_frames(uint8_t*, uint32_t, uint32_t, uint64_t);
ScriptStackInitialization fable2_ui_install_script_stack(uint8_t*, uint32_t, uint32_t, uint64_t);
ScriptCoroutineLink fable2_ui_link_script_coroutine(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptCoroutineInheritance fable2_ui_inherit_script_coroutine(uint8_t*, uint32_t, uint32_t);
CallbackReferenceNumber fable2_ui_push_script_callback_reference(uint8_t*, uint32_t, int32_t);
uint64_t fable2_ui_script_step_top(uint8_t*, uint32_t, int32_t);
uint64_t fable2_ui_script_push_table(uint8_t*, uint32_t, uint32_t, uint32_t);
StackShift fable2_ui_script_remove_slot(uint8_t*, uint32_t, uint64_t);
StackShift fable2_ui_script_insert_slot(uint8_t*, uint32_t, uint64_t);
StackReservation fable2_ui_script_reserve_slots(uint8_t*, uint32_t, uint64_t);
FrameLimit fable2_ui_script_update_frame_limit(uint8_t*, uint32_t, uint32_t);
Predicate fable2_ui_script_has_number_or_string(uint8_t*, uint32_t);
Predicate fable2_ui_script_truthiness(uint8_t*, uint32_t);
Equivalence fable2_ui_script_value_equivalence(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptInteger fable2_ui_script_integer(uint8_t*, uint32_t);
Metatable fable2_ui_script_push_metatable(uint8_t*, uint32_t, uint32_t);
Environment fable2_ui_script_push_environment(uint8_t*, uint32_t, uint32_t);
Collector fable2_ui_script_collector(uint8_t*, uint32_t);
WriteBarrier fable2_ui_script_assignment_barrier(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
uint32_t fable2_ui_measure_pool_string(uint8_t*, uint32_t);
double fable2_ui_expand_float(uint32_t);
ScriptStackRelocation fable2_ui_relocate_script_stack(uint8_t*, uint32_t, uint64_t, uint64_t, uint64_t);
ScriptStackResize fable2_ui_plan_script_stack_resize(uint8_t*, uint32_t, uint64_t);
uint64_t fable2_ui_replace_script_stack_allocation(uint8_t*, uint32_t, uint64_t, uint32_t, uint32_t);
}

struct ValueCall : fable2::ui::GuestFrame {
  void EnterBare() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(96);
  }

  void LeaveBare() const {
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void RelocateScriptStack() const {
    const auto relocation = fable2_ui_relocate_script_stack(base, ctx.r3.u32, ctx.r4.u64,
                                                            ctx.r5.u64, ctx.r6.u64);
    ctx.r5.u64 = relocation.frame_limit_register;
    ctx.r6.u64 = relocation.last_relocated_slot;
    ctx.r7.u64 = relocation.stack_base;
    ctx.r8.s64 = relocation.base_slot;
    ctx.r9.u64 = relocation.base_distance;
    ctx.r10.u64 = relocation.allocation;
    ctx.r11.u64 = relocation.base_offset;
    ctx.cr6.compare<uint32_t>(relocation.comparison_frame, relocation.comparison_limit, ctx.xer);
    ctx.xer.ca = relocation.carry;
  }

  void ResizeScriptStack() const {
    Enter(__savegprlr_28, 0x82BCCD60, 128);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    const auto plan = fable2_ui_plan_script_stack_resize(base, ctx.r31.u32, ctx.r28.u64);
    ctx.r30.u64 = plan.capacity;
    ctx.r10.u64 = plan.capacity_with_sentinel;
    ctx.r9.u64 = 0x1fffffff;
    ctx.r29.u64 = plan.allocation;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = -2112946176;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.s64 = ctx.r11.s64 + 11760;
      Call(sub_82BC9860, 0x82BCCDB0);
      ctx.r3.u64 = 0;
    } else {
      ctx.r11.u64 = plan.old_capacity;
      ctx.r6.u64 = plan.new_bytes;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r5.u64 = uint32_t(plan.old_capacity << 3);
      Call(DispatchAndAdjustPos_8227BB58, 0x82BCCD9C);
    }
    ctx.r11.u64 = fable2_ui_replace_script_stack_allocation(base, ctx.r31.u32, ctx.r3.u64,
                                                             ctx.r28.u32, ctx.r30.u32);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.lr = 0x82BCCDD4;
    RelocateScriptStack();
    Leave(__restgprlr_28, 128);
  }

  void PrepareBridgeJump(int64_t table, uint32_t kind) const {
    ctx.r12.s64 = table;
    ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + kind * 4);
    ctx.ctr.u64 = ctx.r0.u64;
  }

  void ReportBridgeValue(int32_t message, uint32_t resume) const {
    ctx.r11.s64 = -2093940736;
    ctx.r10.s64 = kBridgeMessages;
    ctx.r3.u64 = 2;
    ctx.r4.s64 = kBridgeMessages + message;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
    ctx.ctr.u64 = ctx.r9.u64;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void PushHostValue() const {
    EnterInline(112, false);
    ctx.r10.u64 = ctx.r4.u8;
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r31.u64 = 1;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 6, ctx.xer);
    const auto kind = fable2_ui_host_value_kind(ctx.r4.u8);
    if (kind == BridgeValueKind::Unsupported) {
      ReportBridgeValue(-8336, 0x82BB9F28);
      ctx.r3.u64 = 0;
    } else {
      PrepareBridgeJump(kHostValueJumpTable, ctx.r10.u32);
      if (kind == BridgeValueKind::String) {
        PushHostString();
      } else {
        PushHostScalar(kind);
      }
      ctx.r3.u64 = ctx.r31.u64;
    }
    LeaveInline(112, false);
  }

  void PushHostString() const {
    const auto text = fable2_ui_host_pool_string(base, ctx.r5.u32);
    ctx.r4.u64 = text.bytes;
    ctx.r10.u64 = text.length;
    ctx.r9.u64 = 0;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ctx.r3.u64 = ctx.r11.u64;
    ctx.r5.u64 = text.length;
    Call(InsertHashEntry_8219CDA8, 0x82BB9E8C);
  }

  void PushHostScalar(BridgeValueKind kind) const {
    if (kind == BridgeValueKind::Integer || kind == BridgeValueKind::Number) {
      ctx.fpscr.disableFlushMode();
    }
    const auto value = fable2_ui_push_host_value(base, ctx.r11.u32, ctx.r5.u32, kind);
    ctx.r9.u64 = value.tag;
    ctx.r10.u64 = value.next - 8;
    switch (kind) {
      case BridgeValueKind::Integer:
        ctx.r8.u64 = value.slot;
        ctx.r7.s64 = static_cast<int32_t>(value.input);
        ctx.f0.u64 = ctx.r7.u64;
        REX_STORE_U64(ctx.r1.u32 + 80, ctx.f0.u64);
        ctx.f13.f64 = value.number;
        ctx.f12.f64 = value.rounded;
        ctx.r6.u64 = value.next;
        break;
      case BridgeValueKind::Number:
        ctx.f0.f64 = value.number;
        ctx.r8.u64 = value.next;
        break;
      case BridgeValueKind::Boolean:
        ctx.r9.u64 = value.slot;
        ctx.r8.u64 = std::countl_zero(value.input);
        ctx.r7.u64 = value.input == 0;
        ctx.r6.u64 = !ctx.r7.u64;
        ctx.r5.u64 = value.next;
        break;
      case BridgeValueKind::Handle:
        ctx.r8.u64 = value.input;
        ctx.r7.u64 = value.next;
        break;
      case BridgeValueKind::Nil:
        ctx.r8.u64 = value.next;
        break;
      default:
        break;
    }
  }

  void ExportScriptValue() const {
    Enter(__savegprlr_26, 0x82BB9F48, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r27.u64 = ctx.r5.u64;
    ctx.r29.u64 = 0;
    Call(GetIndexedPointer_82BC5448, 0x82BB9F60);
    ctx.r11.s64 = kScriptConstants;
    ctx.r10.s64 = kNoValue;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r10.u32, ctx.xer);
    const auto value = fable2_ui_script_bridge_value_kind(base, ctx.r3.u32);
    if (value.kind != BridgeValueKind::Missing) {
      ctx.r11.u64 = value.tag;
      ctx.cr6.compare<uint32_t>(value.tag, 7, ctx.xer);
      if (!ctx.cr6.gt) {
        PrepareBridgeJump(kScriptExportJumpTable, value.tag);
      }
    }
    switch (value.kind) {
      case BridgeValueKind::Number:
        ReadBridgeSlot(sub_82188568, 0x82BB9FC0);
        ctx.fpscr.disableFlushMode();
        fable2_ui_store_float(REX_RAW_ADDR(ctx.r27.u32), ctx.f1.f64);
        ctx.r3.u64 = 3;
        break;
      case BridgeValueKind::Boolean:
        ReadBridgeSlot(sub_82BC5A30, 0x82BB9FDC);
        ctx.r11.u64 = std::countl_zero(ctx.r3.u32);
        ctx.r10.u64 = ctx.r3.u32 == 0;
        ctx.r9.u64 = fable2_ui_export_script_boolean(base, ctx.r27.u32, ctx.r3.u32);
        ctx.r3.u64 = 4;
        break;
      case BridgeValueKind::Handle:
        ReadBridgeSlot(GetTypedField_822AF338, 0x82BBA0E4);
        ctx.r11.u64 = 6;
        fable2_ui_export_script_value(base, ctx.r27.u32, ctx.r3.u32);
        ctx.r3.u64 = ctx.r11.u64;
        break;
      case BridgeValueKind::String:
        ExportScriptString();
        break;
      case BridgeValueKind::Nil:
        fable2_ui_export_script_value(base, ctx.r27.u32, 0);
        ctx.r3.u64 = 0;
        break;
      default:
        ReportBridgeValue(-8312, 0x82BBA124);
        ctx.r3.u64 = 0;
        break;
    }
    Leave(__restgprlr_26, 144);
  }

  void ReadBridgeSlot(PPCFunc* function, uint32_t resume) const {
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(function, resume);
  }

  void ExportScriptString() const {
    ctx.r11.s64 = kBridgeMessages;
    ctx.r10.s64 = kBridgeMessages;
    ctx.r28.s64 = kBridgeMessages - 8728;
    ctx.r26.s64 = kBridgeMessages - 15140;
    Call(GetSingleton_82BA8718, 0x82BBA00C);
    ctx.r4.u64 = 8;
    ctx.r5.u64 = ctx.r26.u64;
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r7.u64 = 766;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BBA020);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ReadBridgeSlot(GetIndexedPointer_82BC5448, 0x82BBA038);
      ResolveExportString();
      fable2_ui_init_pool_string(base, ctx.r28.u32, false);
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r5.s64 = -1;
        ctx.r3.u64 = ctx.r28.u64;
        Call(StringInsert_82BA8850, 0x82BBA0B0);
      }
    }
    ctx.r11.u64 = ctx.r28.u64;
    ctx.r3.u64 = 5;
    fable2_ui_export_script_value(base, ctx.r27.u32, ctx.r11.u32);
  }

  void ResolveExportString() const {
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BBA050);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r4.u64 = 0;
        return;
      }
      const auto collector = fable2_ui_script_collector(base, ctx.r31.u32);
      ctx.r11.u64 = collector.global_state;
      ctx.r10.u64 = collector.current;
      ctx.r9.u64 = collector.threshold;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
      if (!ctx.cr6.lt) {
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessLoopDispatch_8227B8B8, 0x82BBA07C);
      }
      ReadBridgeSlot(GetIndexedPointer_82BC5448, 0x82BBA088);
    }
    ctx.r11.u64 = fable2_ui_script_string_payload(base, ctx.r3.u32);
    ctx.r4.u64 = ctx.r11.u64 + 16;
  }

  void ListUpdatedWidgetProperty() const {
    Enter(__savegprlr_24, 0x82BBFDB0, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ResolveWidgetPropertyOwner(0x82BBFDC8, 0x82BBFDD4);
    ctx.r11.s64 = kScriptConstants;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r26.s64 = kNoValue;
    ctx.r24.u64 = 0;
    ctx.r25.s64 = kScriptConstants + 1744;
    ReadWidgetPropertyName(ctx.r28, ctx.r26.u64,
                           {0, 0x82BBFE14, 0x82BBFE40, 0x82BBFE70, true, false}, ctx.r25);
    ReadWidgetPropertyName(ctx.r30, ctx.r26.u64,
                           {1, 0x82BBFE9C, 0x82BBFEC8, 0x82BBFEFC, false, false}, ctx.r25);
    CallWidgetSingleProperty(ctx.r29.u64, ctx.r28.u64, 20, 0x82BBFF14);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, -1, ctx.xer);
    if (!ctx.cr6.eq) {
      CallWidgetMember(ctx.r29.u64, ctx.r28.u64, ctx.r30.u64, 24, 0x82BBFF5C);
      ctx.r27.u64 = ctx.r3.u64;
      ctx.cr6.compare<int32_t>(ctx.r27.s32, -1, ctx.xer);
    }
    if (!ctx.cr6.eq) {
      CallWidgetMember(ctx.r29.u64, ctx.r28.u64, ctx.r27.u64, 12, 0x82BBFF84);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r4.u64 = 3;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndGetPointerAndProcess_821885C0, 0x82BBFF98);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32);
        ctx.r11.s64 = -2113273856;
        ctx.r5.u64 = ctx.r27.u64;
        ctx.r4.u64 = ctx.r28.u64;
        ctx.r3.u64 = ctx.r29.u64;
        ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 32);
        ctx.fpscr.disableFlushMode();
        ctx.f2.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r11.u32 - 2932));
        CallWidgetVirtual(ctx.r9.u32, 0x82BBFFBC);
      } else {
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 1, ctx.xer);
        if (!ctx.cr6.eq) {
          PushWidgetListNil();
          ctx.r3.u64 = 1;
          Leave(__restgprlr_24, 160);
          return;
        }
        ReadWidgetPropertyName(ctx.r30, ctx.r26.u64,
                               {2, 0x82BBFFF4, 0x82BC0020, 0x82BC0054, false, false}, ctx.r25);
        ctx.r6.u64 = ctx.r30.u64;
        CallWidgetMember(ctx.r29.u64, ctx.r28.u64, ctx.r27.u64, 28, 0x82BC0074);
      }
      ctx.r27.u64 = ctx.r3.u64;
      ctx.cr6.compare<int32_t>(ctx.r27.s32, -1, ctx.xer);
    }
    if (ctx.cr6.eq) {
      PushWidgetListNil();
      ctx.r3.u64 = 1;
      Leave(__restgprlr_24, 160);
      return;
    }

    ResetWidgetListFrame(true);
    AppendWidgetListTable(0x82BC00CC);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
    CallWidgetVirtual(ctx.r9.u32, 0x82BC00E4);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r24.u64;
    ctx.cr6.compare<int32_t>(ctx.r26.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r25.u64 = 3;
      do {
        CallWidgetMember(ctx.r29.u64, ctx.r28.u64, ctx.r30.u64, 12, 0x82BC0114);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r6.u64 = ctx.r27.u64;
          CallWidgetMember(ctx.r29.u64, ctx.r28.u64, ctx.r30.u64, 36, 0x82BC013C);
          PushWidgetListFloat(ctx.r25.u32);
        } else {
          ctx.cr6.compare<int32_t>(ctx.r3.s32, 1, ctx.xer);
          if (ctx.cr6.eq) {
            ctx.r6.u64 = ctx.r27.u64;
            CallWidgetMember(ctx.r29.u64, ctx.r28.u64, ctx.r30.u64, 40, 0x82BC0180);
            ctx.r4.u64 = ctx.r3.u64;
            ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
            if (ctx.cr6.eq) {
              PushWidgetListNil();
            } else {
              InternWidgetListString(0x82BC01CC);
            }
          }
        }
        CallWidgetMember(ctx.r29.u64, ctx.r28.u64, ctx.r30.u64, 16, 0x82BC01E8);
        ctx.r5.u64 = ctx.r3.u64;
        ctx.r4.u64 = 1;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ComputeStringHash_82BC5EB0, 0x82BC01F8);
        ++ctx.r30.u64;
        ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r26.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r3.u64 = 1;
    Leave(__restgprlr_24, 160);
  }

  void ListWidgetRows() const {
    Enter(__savegprlr_17, 0x82BC0218, 224);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kScriptConstants;
    ctx.r17.s64 = kNoValue;
    ctx.r18.u64 = 0;
    ReadWidgetPropertyName(ctx.r30, ctx.r17.u64,
                           {0, 0x82BC0254, 0x82BC0280, 0x82BC02B8, false, true}, ctx.r10);
    ResolveWidgetPropertyOwner(0x82BC02CC, 0x82BC02D8);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
    CallWidgetVirtual(ctx.r9.u32, 0x82BC02F0);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r26.s32, -1, ctx.xer);
    if (ctx.cr6.eq) {
      PushWidgetListNil();
      ctx.r3.u64 = 1;
      Leave(__restgprlr_17, 224);
      return;
    }

    CallWidgetSingleProperty(ctx.r28.u64, ctx.r26.u64, 8, 0x82BC0334);
    ctx.r22.u64 = ctx.r3.u64;
    ResetWidgetListFrame(false);
    AppendWidgetListTable(0x82BC0384);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r3.u64 = ctx.r28.u64;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
    CallWidgetVirtual(ctx.r9.u32, 0x82BC039C);
    ctx.r20.u64 = ctx.r3.u64;
    ctx.r25.u64 = ctx.r18.u64;
    ctx.cr6.compare<int32_t>(ctx.r20.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r24.u64 = 3;
      ctx.r19.u64 = 5;
      ctx.r21.u64 = 4;
      do {
        ctx.r23.u64 = ctx.r25.u64 + 1;
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        PushWidgetListIndex(ctx.r23.s32, ctx.r24.u32, ctx.r8);
        ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
        ctx.r7.u64 = REX_LOAD_U32(ctx.r9.u32 + 68);
        ctx.r6.u64 = REX_LOAD_U32(ctx.r9.u32 + 64);
        ctx.cr6.compare<uint32_t>(ctx.r7.u32, ctx.r6.u32, ctx.xer);
        if (!ctx.cr6.lt) {
          ctx.r3.u64 = ctx.r31.u64;
          Call(ProcessLoopDispatch_8227B8B8, 0x82BC0404);
        }
        ctx.r5.u64 = 0;
        ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r4.u64 = 0;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAdjustPosition_82BCA340, 0x82BC0418);
        fable2_ui_write_script_value(base, ctx.r30.u32, ctx.r3.u32, ctx.r19.u32);
        ctx.r30.u64 = ctx.r18.u64;
        ctx.cr6.compare<int32_t>(ctx.r22.s32, 0, ctx.xer);
        ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
        if (ctx.cr6.gt) {
          do {
            AppendWidgetRowField();
            ++ctx.r30.u64;
            ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r22.s32, ctx.xer);
          } while (ctx.cr6.lt);
        }
        ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r11.u32, ctx.xer);
        if (!ctx.cr6.lt) ctx.r4.u64 = ctx.r17.u64;
        ctx.r6.u64 = ctx.r11.u64 - 8;
        ctx.r5.u64 = ctx.r11.u64 - 16;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessDispatchLoop_8229A518, 0x82BC05A4);
        ctx.r25.u64 = ctx.r23.u64;
        ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -16);
        ctx.cr6.compare<int32_t>(ctx.r23.s32, ctx.r20.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r3.u64 = 1;
    Leave(__restgprlr_17, 224);
  }

  void AppendWidgetRowField() const {
    CallWidgetMember(ctx.r28.u64, ctx.r26.u64, ctx.r30.u64, 12, 0x82BC0454);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r6.u64 = ctx.r25.u64;
      CallWidgetMember(ctx.r28.u64, ctx.r26.u64, ctx.r30.u64, 36, 0x82BC047C);
      PushWidgetListFloat(ctx.r24.u32);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 1, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r6.u64 = ctx.r25.u64;
        CallWidgetMember(ctx.r28.u64, ctx.r26.u64, ctx.r30.u64, 40, 0x82BC04C0);
        ctx.r29.u64 = ctx.r3.u64;
        ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          PushWidgetListNil();
        } else {
          HashWidgetRowString();
        }
      }
    }
    CallWidgetMember(ctx.r28.u64, ctx.r26.u64, ctx.r30.u64, 16, 0x82BC0564);
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r4.u64 = 3;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ComputeStringHash_82BC5EB0, 0x82BC0574);
  }

  void HashWidgetRowString() const {
    const uint32_t length = fable2_ui_measure_pool_string(base, ctx.r29.u32);
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    const auto gc = fable2_ui_script_collector(base, ctx.r31.u32);
    ctx.r10.u64 = gc.global_state;
    ctx.r11.u64 = uint64_t{length} + 1;
    ctx.r9.u64 = length;
    ctx.r27.u64 = length;
    ctx.r8.u64 = gc.current;
    ctx.r7.u64 = gc.threshold;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r7.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessLoopDispatch_8227B8B8, 0x82BC0520);
    }
    ctx.r5.u64 = ctx.r27.u64;
    ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ComputeHash_8227BA30, 0x82BC0534);
    fable2_ui_write_script_value(base, ctx.r27.u32, ctx.r3.u32, ctx.r21.u32);
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
  }

  void ResolveWidgetPropertyOwner(uint32_t resolve, uint32_t typed) const {
    ctx.r11.s64 = kBridgeMessages;
    ctx.r4.s64 = -10002;
    ctx.r5.s64 = kBridgeMessages - 6624;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndHashString2_821E1408, resolve);
    CallWidgetTypedField(-1, typed);
  }

  void CallWidgetSingleProperty(uint64_t object, uint64_t argument, uint32_t method,
                                uint32_t resume) const {
    ctx.r11.u64 = REX_LOAD_U32(static_cast<uint32_t>(object));
    ctx.r4.u64 = argument;
    ctx.r3.u64 = object;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + method);
    CallWidgetVirtual(ctx.r10.u32, resume);
  }

  void AppendWidgetListTable(uint32_t resume) const {
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndAppendNode_82BC5CD8, resume);
  }

  void ListWidgetPropertyValues() const {
    Enter(__savegprlr_22, 0x82BBFA30, 176);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kScriptConstants;
    ctx.r22.s64 = kNoValue;
    ctx.r23.u64 = 0;
    ctx.r30.s64 = kScriptConstants + 1744;
    ReadWidgetPropertyName(ctx.r28, ctx.r22.u64,
                           {0, 0x82BBFA74, 0x82BBFAA0, 0x82BBFAD0, true, false}, ctx.r30);
    ReadWidgetPropertyName(ctx.r29, ctx.r22.u64,
                           {1, 0x82BBFAFC, 0x82BBFB28, 0x82BBFB5C, false, false}, ctx.r30);
    ctx.r11.s64 = kBridgeMessages;
    ctx.r4.s64 = -10002;
    ctx.r5.s64 = kBridgeMessages - 6624;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndHashString2_821E1408, 0x82BBFB70);
    CallWidgetTypedField(-1, 0x82BBFB7C);

    ctx.r30.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
    CallWidgetVirtual(ctx.r9.u32, 0x82BBFB94);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, -1, ctx.xer);
    if (!ctx.cr6.eq) {
      CallWidgetMember(ctx.r30.u64, ctx.r28.u64, ctx.r29.u64, 24, 0x82BBFBDC);
      ctx.r26.u64 = ctx.r3.u64;
      ctx.cr6.compare<int32_t>(ctx.r26.s32, -1, ctx.xer);
    }
    if (ctx.cr6.eq) {
      PushWidgetListNil();
      ctx.r3.u64 = 1;
      Leave(__restgprlr_22, 176);
      return;
    }

    CallWidgetMember(ctx.r30.u64, ctx.r28.u64, ctx.r26.u64, 12, 0x82BBFC04);
    ctx.r24.u64 = ctx.r3.u64;
    ResetWidgetListFrame(false);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndAppendNode_82BC5CD8, 0x82BBFC54);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 4);
    CallWidgetVirtual(ctx.r9.u32, 0x82BBFC6C);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r6.u64 = ctx.r23.u64;
    ctx.cr6.compare<int32_t>(ctx.r25.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r27.u64 = 3;
      do {
        ctx.r29.u64 = ctx.r6.u64 + 1;
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.cr6.compare<int32_t>(ctx.r24.s32, 0, ctx.xer);
        PushWidgetListIndex(ctx.r29.s32, ctx.r27.u32, ctx.r9);
        if (ctx.cr6.eq) {
          CallWidgetMember(ctx.r30.u64, ctx.r28.u64, ctx.r26.u64, 36, 0x82BBFCD4);
          PushWidgetListFloat(ctx.r27.u32);
        } else {
          ctx.cr6.compare<int32_t>(ctx.r24.s32, 1, ctx.xer);
          if (ctx.cr6.eq) {
            CallWidgetMember(ctx.r30.u64, ctx.r28.u64, ctx.r26.u64, 40, 0x82BBFD14);
            ctx.r4.u64 = ctx.r3.u64;
            ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
            if (ctx.cr6.eq) {
              PushWidgetListNil();
            } else {
              InternWidgetListString(0x82BBFD60);
            }
          }
        }
        ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r11.u32, ctx.xer);
        if (!ctx.cr6.lt) ctx.r4.u64 = ctx.r22.u64;
        ctx.r6.u64 = ctx.r11.u64 - 8;
        ctx.r5.u64 = ctx.r11.u64 - 16;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessDispatchLoop_8229A518, 0x82BBFD84);
        ctx.r6.u64 = ctx.r29.u64;
        ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -16);
        ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r25.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r3.u64 = 1;
    Leave(__restgprlr_22, 176);
  }

  void CallWidgetMember(uint64_t object, uint64_t field, uint64_t member,
                        uint32_t method, uint32_t resume) const {
    ctx.r11.u64 = REX_LOAD_U32(static_cast<uint32_t>(object));
    ctx.r5.u64 = member;
    ctx.r4.u64 = field;
    ctx.r3.u64 = object;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + method);
    CallWidgetVirtual(ctx.r10.u32, resume);
  }

  void PushWidgetListNil() const {
    ctx.r10.u64 = fable2_ui_push_nil_tag(base, ctx.r31.u32);
    ctx.r11.u64 = ctx.r10.u64 - 8;
  }

  void ResetWidgetListFrame(bool compare_r11_r10) const {
    const auto frame = fable2_ui_script_lookup_checkpoint(base, ctx.r31.u32);
    if (compare_r11_r10) {
      ctx.r11.u64 = frame.top;
      ctx.r10.u64 = frame.base;
    } else {
      ctx.r9.u64 = frame.top;
      ctx.r8.u64 = frame.base;
    }
    ctx.cr6.compare<uint32_t>(frame.top, frame.base, ctx.xer);
    const auto reset = fable2_ui_resize_buffer(base, ctx.r31.u32, 0);
    if (reset.wrote_entries) {
      ctx.r10.u64 = reset.latest_step;
      ctx.r9.u64 = ctx.r10.u32;
      ctx.r8.u64 = reset.latest_target;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
    }
    ctx.r11.u64 = reset.segment_base;
  }

  void PushWidgetListIndex(int32_t index, uint32_t tag, PPCRegister& new_top) const {
    ctx.r10.s64 = index;
    REX_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r10.u64;
    const auto value = fable2_ui_widget_raw_integer(index);
    ctx.f13.f64 = value.number;
    REX_STORE_U32(ctx.r11.u32 + 4, tag);
    ctx.f12.f64 = value.rounded;
    fable2_ui_store_float(REX_RAW_ADDR(ctx.r11.u32), ctx.f12.f64);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    new_top.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
  }

  void PushWidgetListFloat(uint32_t tag) const {
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.fpscr.disableFlushMode();
    fable2_ui_store_float(REX_RAW_ADDR(ctx.r9.u32), ctx.f1.f64);
    REX_STORE_U32(ctx.r9.u32 + 4, tag);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
  }

  void InternWidgetListString(uint32_t resume) const {
    ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r4.u32);
    ctx.r10.u64 = 0;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r11.u32;
    Call(InsertHashEntry_8219CDA8, resume);
  }

  void IndexWidgetProperty() const {
    Enter(__savegprlr_29, 0x82BBF3F8, 128);
    GetWidgetPropertyOwner(0x82BBF410, 0x82BBF41C);
    ctx.r11.s64 = kScriptConstants;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.s64 = kNoValue;
    ReadWidgetPropertyName(ctx.r30, ctx.r30.u64,
                           {0, 0x82BBF450, 0x82BBF47C, 0x82BBF4B4, false, true}, ctx.r10);

    ctx.r3.u64 = ctx.r30.u64;
    Call(HashCstring_82188CF0, 0x82BBF4BC);
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r3.u32);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r29.u64 + 104;
    Call(ProcessFloatToInt_82BAE368, 0x82BBF4CC);
    ctx.r3.u64 = 0;
    Leave(__restgprlr_29, 128);
  }

  void DispatchWidgetProperty() const {
    Enter(__savegprlr_27, 0x82BBF4E0, 128);
    GetWidgetPropertyOwner(0x82BBF4F8, 0x82BBF504);
    ctx.r11.s64 = kScriptConstants;
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r30.s64 = kNoValue;
    ctx.r28.s64 = kScriptConstants + 1744;
    ReadWidgetPropertyName(ctx.r29, ctx.r30.u64,
                           {0, 0x82BBF540, 0x82BBF56C, 0x82BBF59C, true, false}, ctx.r28);
    ReadWidgetPropertyName(ctx.r30, ctx.r30.u64,
                           {1, 0x82BBF5C8, 0x82BBF5F4, 0x82BBF628, false, false}, ctx.r28);
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r27.u64;
    Call(sub_82BBF2E8, 0x82BBF638);
    ctx.r3.u64 = 0;
    Leave(__restgprlr_27, 128);
  }

  void GetWidgetPropertyOwner(uint32_t read_resume, uint32_t resolve_resume) const {
    ctx.r11.s64 = kBridgeMessages;
    ctx.r4.s64 = -10002;
    ctx.r5.s64 = kBridgeMessages - 6680;
    ctx.r31.u64 = ctx.r3.u64;
    Call(ProcessAndHashString2_821E1408, read_resume);
    CallWidgetTypedField(-1, resolve_resume);
  }

  void SetWidgetPropertyNameSlot(uint32_t index, uint64_t sentinel, bool after_conversion) const {
    const auto slot = fable2_ui_widget_argument_slot(base, ctx.r31.u32, index);
    ctx.r4.u64 = slot.position;
    if (index != 0) {
      ctx.r11.u64 = slot.position - 8;
      ctx.r10.u64 = slot.top;
    } else if (after_conversion) {
      ctx.r11.u64 = slot.top;
    } else {
      ctx.r10.u64 = slot.top;
    }
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, slot.top, ctx.xer);
    if (!ctx.cr6.lt) ctx.r4.u64 = sentinel;
  }

  bool SelectWidgetPropertyString(uint32_t argument, uint64_t sentinel, bool type_in_r10,
                                  uint32_t convert, uint32_t collect) const {
    SetWidgetPropertyNameSlot(argument, sentinel, false);
    auto& tag = type_in_r10 ? ctx.r10 : ctx.r11;
    tag.u64 = fable2_ui_script_value_tag(base, ctx.r4.u32);
    ctx.cr6.compare<int32_t>(tag.s32, 4, ctx.xer);
    bool valid = ctx.cr6.eq;
    if (!valid) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, convert);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      valid = !ctx.cr6.eq;
      if (valid) {
        CheckWidgetCollector(collect);
        SetWidgetPropertyNameSlot(argument, sentinel, true);
      }
    }
    return valid;
  }

  void ReadWidgetPropertyName(PPCRegister& result, uint64_t sentinel, const WidgetPropertyNameCall& call,
                              PPCRegister& error_table) const {
    bool valid = SelectWidgetPropertyString(call.argument, sentinel, call.type_in_r10, call.convert, call.collect);
    if (valid) {
      SetWidgetNameAddress(result);
      valid = !ctx.cr0.eq;
    } else {
      result.u64 = 0;
    }
    if (!valid) {
      if (call.reload_error_table) {
        ctx.r11.s64 = kScriptConstants;
        ctx.r10.s64 = kScriptConstants + 1744;
      }
      RaiseWidgetArgumentError(call.argument + 1, error_table.u32 + 16, call.error);
    }
  }

  void RegisterWidgetData() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r9.u64 = 2;
    ctx.r8.s64 = kBridgeMessages;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r5.s64 = kBridgeMessages - 6624;
    ctx.r4.s64 = -10002;
    fable2_ui_write_script_value(base, ctx.r10.u32, ctx.r11.u32, ctx.r9.u32);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r7.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    Call(ComputeStringHash_82BC5EB0, 0x82BBF720);

    const std::array callback_pages{&ctx.r6, &ctx.r4, &ctx.r10, &ctx.r8, &ctx.r6, &ctx.r4};
    const std::array property_pages{&ctx.r5, &ctx.r11, &ctx.r9, &ctx.r7, &ctx.r5, &ctx.r3};
    for (uint32_t i = 0; i < callback_pages.size(); ++i) {
      const auto property = fable2_ui_widget_script_property(i);
      callback_pages[i]->s64 = kWidgetJumpPage;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = 0;
      ctx.r4.s64 = kWidgetJumpPage + property.callback_offset;
      Call(ProcessApply_8227B7E0, 0x82BBF734 + i * 40);
      property_pages[i]->s64 = kBridgeMessages;
      ctx.r5.s64 = kBridgeMessages + property.name_offset;
      ctx.r4.s64 = -10002;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ComputeStringHash_82BC5EB0, 0x82BBF748 + i * 40);
    }
    LeaveInline(96, false);
  }

  void ReadWidgetProperty() const {
    Enter(__savegprlr_26, 0x82BBF830, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kScriptConstants;
    ctx.r30.s64 = kNoValue;
    ctx.r26.u64 = 0;
    ReadWidgetPropertyName(ctx.r29, ctx.r30.u64,
                           {0, 0x82BBF86C, 0x82BBF898, 0x82BBF8D0, false, true}, ctx.r10);
    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BBF8DC);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r4.u64 = 3;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BBF8EC);
    ctx.r11.s64 = kBridgeMessages;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r5.s64 = kBridgeMessages - 6624;
    ctx.r4.s64 = -10002;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndHashString2_821E1408, 0x82BBF904);
    CallWidgetTypedField(-1, 0x82BBF910);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
    CallWidgetVirtual(ctx.r9.u32, 0x82BBF928);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r29.s32, -1, ctx.xer);
    if (ctx.cr6.eq) {
      PushMissingWidgetProperty();
      return;
    }

    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
    CallWidgetVirtual(ctx.r10.u32, 0x82BBF950);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      CallWidgetPropertyReader(36, 0x82BBF978);
      ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r8.u64 = 3;
      ctx.r3.u64 = 1;
      ctx.fpscr.disableFlushMode();
      fable2_ui_store_float(REX_RAW_ADDR(ctx.r9.u32), ctx.f1.f64);
      REX_STORE_U32(ctx.r9.u32 + 4, ctx.r8.u32);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r7.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 1, ctx.xer);
      if (ctx.cr6.eq) {
        CallWidgetPropertyReader(40, 0x82BBF9C8);
        ctx.r4.u64 = ctx.r3.u64;
        ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          PushMissingWidgetProperty();
          return;
        }
        ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r4.u32);
        ctx.r10.u64 = 0;
        ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r5.u64 = ctx.r11.u32;
        Call(InsertHashEntry_8219CDA8, 0x82BBFA1C);
      }
      ctx.r3.u64 = 1;
    }
    Leave(__restgprlr_26, 144);
  }

  void CallWidgetPropertyReader(uint32_t method, uint32_t resume) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.r6.u64 = ctx.r27.u64;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + method);
    CallWidgetVirtual(ctx.r10.u32, resume);
  }

  void PushMissingWidgetProperty() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = 1;
    ctx.r10.u64 = fable2_ui_push_nil_tag(base, ctx.r31.u32);
    ctx.r11.u64 = ctx.r10.u64 - 8;
    Leave(__restgprlr_26, 144);
  }

  void AssignScriptWidget() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_22, 0x82BB80F8);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 96, ctx.f31.u64);
    Frame(288);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kScriptConstants;
    ctx.r10.s64 = kScriptConstants;
    ctx.r29.s64 = kNoValue;
    ctx.r28.s64 = kScriptConstants + 1744;
    const auto stack = fable2_ui_script_lookup_checkpoint(base, ctx.r31.u32);
    ctx.r9.u64 = stack.top;
    ctx.r11.u64 = stack.base;
    ctx.r8.u64 = stack.difference;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    ctx.xer.ca = stack.carry;
    ctx.r22.s64 = stack.depth;
    if (!IsWidgetTypedSlot(ctx.r29.u32, 2)) {
      RaiseWidgetArgumentError(1, ctx.r28.u32 + 8, 0x82BB8150);
    }
    CallWidgetTypedField(1, 0x82BB815C);
    ctx.r23.u64 = ctx.r3.u64;
    ctx.r30.u64 = 0;
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r23.u32);
    ctx.r25.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r22.s32, 1, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC5870, 0x82BB8180);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ReadWidgetAssignmentName();
      } else {
        ctx.r11.u64 += 8;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
        if (!IsWidgetTypedSlot(ctx.r29.u32, 2)) {
          RejectWidgetAssignment(-9236, 0x82BB8334, 0x82BB8340);
          return;
        }
        CallWidgetTypedField(2, 0x82BB8310);
        ctx.r25.u64 = ctx.r3.u64;
      }
    }

    ctx.cr6.compare<int32_t>(ctx.r22.s32, 3, ctx.xer);
    if (ctx.cr6.eq) {
      RequireWidgetArgument(3, 2, ctx.r29.u32, ctx.r28.u32 + 8, 0x82BB8254);
      CallWidgetTypedField(3, 0x82BB8260);
      ctx.r25.u64 = ctx.r3.u64;
    }
    ctx.r24.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Call(HashCstring_82188CF0, 0x82BB8278);
      ctx.r24.u64 = ctx.r3.u64;
    }
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB8284);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 32);
    CallWidgetVirtual(ctx.r10.u32, 0x82BB8298);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r25.u32, 0, ctx.xer);
    if (!ctx.cr6.eq && !CheckWidgetAssignment()) return;

    PrepareWidgetAssignment();
    constexpr int64_t kAssignmentStatePage = -2092367872;
    ctx.r30.s64 = kAssignmentStatePage;
    ctx.r11.u64 = fable2_ui_widget_assignment_depth(base, true);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 2, ctx.xer);
    if (ctx.cr6.gt) {
      WarnWidgetAssignment(-8916, 0x82BB8628);
      RestoreWidgetAssignmentStack(0x82BB8634);
      ReleaseWidgetAssignment(144, 0x82BB8640);
      ReleaseWidgetAssignment(96, 0x82BB864C);
      LeaveWidgetAssignment(0);
      return;
    }

    DispatchWidgetAssignment();
    ctx.r11.u64 = fable2_ui_widget_assignment_depth(base, false);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r5.u64 = 2;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r1.u64 + 144;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 176);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32);
    REX_STORE_U32(ctx.r10.u32 + 4, ctx.r5.u32);
    REX_STORE_U32(ctx.r10.u32, ctx.r9.u32);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    Call(ProcessAndIndexedRegion2_823F9A78, 0x82BB8770);
    ReleaseWidgetAssignment(96, 0x82BB877C);
    LeaveWidgetAssignment(1);
  }

  void RequireWidgetObject(uint32_t resume) const {
    const auto first = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 0);
    ctx.r11.u64 = first.position;
    ctx.r10.u64 = first.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.r10.s64 = kScriptConstants;
      ctx.r9.s64 = kNoValue;
      if (IsWidgetTypedSlot(ctx.r9.u32, 2)) return;
    }
    ctx.r11.s64 = kScriptConstants;
    ctx.r10.s64 = kScriptConstants + 1744;
    RaiseWidgetArgumentError(1, ctx.r10.u32 + 8, resume);
  }

  void ReadWidgetNamedProperty() const {
    Enter(__savegprlr_27, 0x82BB6CA8, 176);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = kScriptConstants;
    ctx.r27.s64 = kNoValue;
    ctx.r29.s64 = kScriptConstants + 1744;
    RequireWidgetPropertyReceiver(ctx.r27.u32, ctx.r29.u32 + 8, 0x82BB6CF4);
    CallWidgetTypedField(1, 0x82BB6D00);
    ctx.r28.u64 = ctx.r3.u64;
    ReadWidgetPropertyName(ctx.r30, ctx.r27.u64, {1, 0x82BB6D30, 0x82BB6D5C, 0x82BB6D90, false, false}, ctx.r29);
    HashWidgetMemberName(0x82BB6D98, 0x82BB6DAC);

    ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 116);
    ctx.r11.u64 = ctx.r9.u32 >> 5;
    ctx.r10.u64 = fable2_ui_widget_member_flag_key(base, false);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.eq) {
      CallWidgetObjectMethod(32, 0x82BB6DD4);
      ReadWidgetMemberFlag(4096, 0x82BB6DEC);
    } else {
      ctx.r10.u64 = fable2_ui_widget_member_flag_key(base, true);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
      const bool second_flag = ctx.cr6.eq;
      CallWidgetObjectMethod(32, second_flag ? 0x82BB6E44 : 0x82BB6E98);
      if (second_flag) {
        ReadWidgetMemberFlag(8192, 0x82BB6E5C);
      } else {
        ReadWidgetMemberValue();
      }
    }
    ctx.r3.u64 = 1;
    Leave(__restgprlr_27, 176);
  }

  void WriteWidgetNamedProperty() const {
    Enter(__savegprlr_25, 0x82BB7108, 192);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = kScriptConstants;
    ctx.r29.s64 = kNoValue;
    ctx.r26.s64 = kScriptConstants + 1744;
    RequireWidgetPropertyReceiver(ctx.r29.u32, ctx.r26.u32 + 8, 0x82BB7154);
    CallWidgetTypedField(1, 0x82BB7160);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r27.u64 = 0;
    ReadWidgetPropertyName(ctx.r30, ctx.r29.u64, {1, 0x82BB7194, 0x82BB71C0, 0x82BB71F4, false, false}, ctx.r26);
    HashWidgetMemberName(0x82BB71FC, 0x82BB7210);

    const auto receiver = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 32);
    ctx.r10.u64 = receiver.table;
    ctx.r9.u64 = receiver.method;
    CallWidgetVirtual(ctx.r9.u32, 0x82BB7220);
    ctx.r8.s64 = kWidgetActionPage;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r1.u32 + 116);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r6.u64 = ctx.r7.u32 >> 5;
    ctx.r11.u64 = fable2_ui_widget_member_flag_key(base, true);
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) {
      WriteWidgetMemberFlag();
    } else {
      const auto lookup = fable2_ui_widget_virtual_method(base, ctx.r28.u32, 16);
      ctx.r6.u64 = ctx.r1.u64 + 112;
      ctx.r5.u64 = ctx.r1.u64 + 116;
      ctx.r4.u64 = ctx.r25.u64;
      ctx.r3.u64 = ctx.r28.u64;
      ctx.r11.u64 = lookup.table;
      ctx.r10.u64 = lookup.method;
      CallWidgetVirtual(ctx.r10.u32, 0x82BB72D4);
      ctx.r9.u64 = ctx.r3.u32 & 0xff;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        RaiseMissingWidgetMember(ctx.r29.u64, -9276, 0x82BB7524, 0x82BB7550, 0x82BB7580);
      } else {
        WriteWidgetMemberValue();
      }
    }
    ctx.r3.u64 = 0;
    Leave(__restgprlr_25, 192);
  }

  void RequireWidgetPropertyReceiver(uint32_t sentinel, uint32_t error, uint32_t resume) const {
    const auto first = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 0);
    ctx.r9.u64 = first.top;
    ctx.r11.u64 = first.position;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (!IsWidgetTypedSlot(sentinel, 2)) RaiseWidgetArgumentError(1, error, resume);
  }

  void HashWidgetMemberName(uint32_t hash_resume, uint32_t widget_resume) const {
    ctx.r3.u64 = ctx.r30.u64;
    Call(HashCstring_82188CF0, hash_resume);
    ctx.r11.u64 = fable2_ui_store_widget_name_hash(base, ctx.r1.u32 + 116, ctx.r3.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndStoreElement_82BB1E58, widget_resume);
  }

  void ReadWidgetMemberFlag(uint32_t flag, uint32_t resume) const {
    const auto test = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 76);
    ctx.r9.u64 = test.table;
    ctx.r5.u64 = flag;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r8.u64 = test.method;
    CallWidgetVirtual(ctx.r8.u32, resume);
    ctx.r7.u64 = ctx.r3.u32 & 0xff;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r5.u64 = 1;
    ctx.r4.u64 = std::countl_zero(ctx.r7.u32);
    ctx.r11.u64 = (ctx.r4.u32 >> 5) ^ 1;
    fable2_ui_write_script_value(base, ctx.r6.u32, ctx.r11.u32, 1);
    ctx.r10.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.u64 = ctx.r10.u64 - 8;
  }

  void WriteWidgetMemberFlag() const {
    RequireWidgetArgument(3, 1, ctx.r29.u32, ctx.r26.u32 + 4, 0x82BB7274);
    ctx.r4.u64 = 3;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC5A30, 0x82BB7284);
    ctx.r11.u64 = std::countl_zero(ctx.r3.u32);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r5.u32 + 80);
    ctx.r5.u64 = 8192;
    ctx.r9.u64 = ctx.r11.u32 >> 5;
    ctx.r4.u64 = ctx.r25.u64;
    ctx.r6.u64 = ctx.r9.u32 ^ 1;
    ctx.r3.u64 = ctx.r28.u64;
    CallWidgetVirtual(ctx.r10.u32, 0x82BB72A8);
  }

  bool PrepareWidgetMemberDispatch(int64_t table) const {
    ctx.r11.s64 = fable2_ui_widget_member_type(base, ctx.r1.u32 + 116);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 5, ctx.xer);
    if (ctx.cr6.gt) return false;
    PrepareBridgeJump(table, ctx.r11.u32);
    return true;
  }

  void RaiseMissingWidgetMember(uint64_t sentinel, int32_t message, uint32_t convert,
                                uint32_t collect, uint32_t resume) const {
    const bool named = SelectWidgetPropertyString(1, sentinel, false, convert, collect);
    ctx.r5.u64 = 0;
    if (named) {
      ctx.r11.u64 = fable2_ui_script_string_payload(base, ctx.r4.u32);
      ctx.r5.u64 = ctx.r11.u64 + 16;
    }
    RaiseWidgetMemberError(message, resume);
  }

  void RaiseWidgetMemberError(int32_t message, uint32_t resume) const {
    ctx.r11.s64 = kBridgeMessages;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.s64 = kBridgeMessages + message;
    Call(ProcessAndProcessAndProcess154_82BC6A18, resume);
  }

  void ReadWidgetMemberValue() const {
    const auto lookup = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 16);
    ctx.r9.u64 = lookup.table;
    ctx.r6.u64 = ctx.r1.u64 + 112;
    ctx.r5.u64 = ctx.r1.u64 + 116;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r8.u64 = lookup.method;
    CallWidgetVirtual(ctx.r8.u32, 0x82BB6EB4);
    ctx.r7.u64 = ctx.r3.u32 & 0xff;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      RaiseMissingWidgetMember(ctx.r27.u64, -9356, 0x82BB7098, 0x82BB70C4, 0x82BB70F4);
      return;
    }
    if (!PrepareWidgetMemberDispatch(kWidgetMemberReadJump)) {
      RaiseWidgetMemberError(-9396, 0x82BB7060);
      return;
    }
    switch (ctx.r11.u32) {
      case 0:
      case 1: PushIntegerWidgetMember(); break;
      case 2: PushFloatWidgetMember(); break;
      case 3: PushBooleanWidgetMember(); break;
      case 4: PushStringWidgetMember(); break;
      case 5: PushHandleWidgetMember(); break;
    }
  }

  void PushIntegerWidgetMember() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.r10.u64 = 3;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = 1;
    ctx.r8.s64 = ctx.r11.s32;
    REX_STORE_U64(ctx.r1.u32 + 120, ctx.r8.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r8.u64;
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    const float rounded = static_cast<float>(ctx.f13.f64);
    ctx.f12.f64 = rounded;
    fable2_ui_write_script_value(base, ctx.r9.u32, std::bit_cast<uint32_t>(rounded), 3);
    ctx.r7.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.u64 = ctx.r7.u64 - 8;
  }

  void PushFloatWidgetMember() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r10.u64 = 3;
    ctx.fpscr.disableFlushMode();
    const uint32_t number = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.f0.f64 = fable2_ui_expand_float(number);
    ctx.r3.u64 = 1;
    fable2_ui_write_script_value(base, ctx.r11.u32, number, 3);
    ctx.r9.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.u64 = ctx.r9.u64 - 8;
  }

  void PushBooleanWidgetMember() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.r10.u64 = 1;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = 1;
    ctx.r8.u64 = std::countl_zero(ctx.r11.u32);
    ctx.r7.u64 = ctx.r8.u32 >> 5;
    ctx.r6.u64 = ctx.r7.u32 ^ 1;
    fable2_ui_write_script_value(base, ctx.r9.u32, ctx.r6.u32, 1);
    ctx.r5.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.u64 = ctx.r5.u64 - 8;
  }

  void PushStringWidgetMember() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.s64 = -2113929216 + 3224;
    } else {
      ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32);
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    }
    if (ctx.r4.u32) {
      ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r4.u32);
      ctx.r10.u64 = 0;
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = ctx.r11.u32;
      Call(InsertHashEntry_8219CDA8, 0x82BB6FE8);
    } else {
      ctx.r10.u64 = 0;
      ctx.r9.u64 = fable2_ui_push_nil_tag(base, ctx.r31.u32);
      ctx.r11.u64 = ctx.r9.u64 - 8;
    }
  }

  void PushHandleWidgetMember() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r10.u64 = 2;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.r3.u64 = 1;
    fable2_ui_write_script_value(base, ctx.r11.u32, ctx.r9.u32, 2);
    ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.u64 = ctx.r8.u64 - 8;
  }

  void WriteWidgetMemberValue() const {
    if (!PrepareWidgetMemberDispatch(kWidgetMemberWriteJump)) {
      RaiseWidgetMemberError(-9316, 0x82BB74C8);
    } else {
      switch (ctx.r11.u32) {
        case 0:
        case 1:
          ctx.r4.u64 = 3;
          ctx.r3.u64 = ctx.r31.u64;
          Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BB7330);
          REX_STORE_U32(ctx.r1.u32 + 112, ctx.r3.u32);
          break;
        case 2:
          ctx.r4.u64 = 3;
          ctx.r3.u64 = ctx.r31.u64;
          Call(ProcessAndGetPointerAndProcess_821885C0, 0x82BB7344);
          ctx.fpscr.disableFlushMode();
          REX_STORE_U32(ctx.r1.u32 + 112, std::bit_cast<uint32_t>(static_cast<float>(ctx.f1.f64)));
          break;
        case 3:
          RequireWidgetArgument(3, 1, ctx.r29.u32, ctx.r26.u32 + 4, 0x82BB7384);
          ctx.r4.u64 = 3;
          ctx.r3.u64 = ctx.r31.u64;
          Call(sub_82BC5A30, 0x82BB7390);
          ctx.r11.u64 = std::countl_zero(ctx.r3.u32);
          ctx.r10.u64 = ctx.r11.u32 >> 5;
          ctx.r9.u64 = ctx.r10.u32 ^ 1;
          REX_STORE_U32(ctx.r1.u32 + 112, ctx.r9.u32);
          break;
        case 4: WriteStringWidgetMember(); break;
        case 5:
          RequireWidgetArgument(3, 2, ctx.r29.u32, ctx.r26.u32 + 8, 0x82BB74A4);
          CallWidgetTypedField(3, 0x82BB74B0);
          REX_STORE_U32(ctx.r1.u32 + 112, ctx.r3.u32);
          break;
      }
    }

    const auto write = fable2_ui_widget_virtual_method(base, ctx.r28.u32, 72);
    ctx.r11.u64 = write.table;
    ctx.r4.u64 = ctx.r25.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 116);
    ctx.r3.u64 = ctx.r28.u64;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.r5.u64 = ctx.r10.u32 >> 5;
    ctx.r9.u64 = write.method;
    CallWidgetVirtual(ctx.r9.u32, 0x82BB74EC);
  }

  void WriteStringWidgetMember() const {
    ReadWidgetPropertyName(ctx.r30, ctx.r29.u64, {2, 0x82BB73D0, 0x82BB73FC, 0x82BB7430, false, false}, ctx.r26);
    fable2_ui_clear_widget_display_name(base, ctx.r1.u32 + 120);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r1.u64 + 120;
      Call(StringInsert_82BA8850, 0x82BB7454);
    }
    ctx.r4.u64 = ctx.r1.u64 + 120;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    Call(ProcessAndCompareAndProcess_82BA8AC8, 0x82BB7460);
    ctx.r3.u64 = ctx.r1.u64 + 120;
    Call(ProcessAndClearFields_82BA8800, 0x82BB7468);
  }

  void ReadWidgetChildBounds() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_22, 0x82BB7B70);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 96, ctx.f31.u64);
    Frame(352);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r10.s64 = kScriptConstants;
    ctx.r22.s64 = kNoValue;
    ctx.r29.s64 = kScriptConstants + 1744;
    const auto start = fable2_ui_script_lookup_checkpoint(base, ctx.r26.u32);
    ctx.r9.u64 = start.top;
    ctx.r11.u64 = start.base;
    ctx.r8.u64 = start.difference;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    ctx.xer.ca = start.carry;
    ctx.r31.s64 = start.depth;
    if (!IsWidgetTypedSlot(ctx.r22.u32, 2)) {
      RaiseWidgetBoundsArgument(1, ctx.r29.u32 + 8, 0x82BB7BC8);
    }
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r26.u64;
    Call(GetTypedField_822AF338, 0x82BB7BD4);
    REX_STORE_U32(ctx.r1.u32 + 136, ctx.r3.u32);
    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r26.u64;
    Call(sub_82BB5BD0, 0x82BB7BE4);
    ctx.r24.u64 = ctx.r3.u64;
    ctx.r4.u64 = 3;
    ctx.r3.u64 = ctx.r26.u64;
    Call(sub_82BB5BD0, 0x82BB7BF4);
    ctx.r25.u64 = 0;
    ctx.r23.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r25.u64;
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 4, ctx.xer);
    if (ctx.cr6.eq) ReadWidgetBoundsRecursiveFlag();
    CollectWidgetBoundsChildren();
    PrepareWidgetChildBounds();
    AddWidgetChildBounds();
    WriteWidgetChildBounds();

    ctx.r1.u64 += 352;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 96);
    __restgprlr_22(ctx, base);
  }

  void RaiseWidgetBoundsArgument(uint32_t argument, uint32_t error, uint32_t resume) const {
    ctx.r4.u64 = argument;
    ctx.r5.u64 = REX_LOAD_U32(error);
    ctx.r3.u64 = ctx.r26.u64;
    Call(sub_82BC68F0, resume);
  }

  void ReadWidgetBoundsRecursiveFlag() const {
    const auto selected = fable2_ui_widget_argument_slot(base, ctx.r26.u32, 3);
    ctx.r11.u64 = selected.position;
    ctx.r10.u64 = selected.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!IsWidgetTypedSlot(ctx.r22.u32, 1)) {
      RaiseWidgetBoundsArgument(4, ctx.r29.u32 + 4, 0x82BB7C40);
    }
    ctx.r4.u64 = 4;
    ctx.r3.u64 = ctx.r26.u64;
    Call(sub_82BC5A30, 0x82BB7C4C);
    ctx.r11.u64 = std::countl_zero(ctx.r3.u32);
    ctx.r10.u64 = ctx.r11.u32 >> 5;
    ctx.r30.u64 = ctx.r10.u32 ^ 1;
  }

  void CollectWidgetBoundsChildren() const {
    ctx.r3.u64 = ctx.r26.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB7C60);
    ctx.r11.s64 = kWidgetActionScalePage;
    ctx.r10.s64 = kWidgetCollectionLabels;
    ctx.r28.s64 = kWidgetActionScalePage - 8700;
    ctx.r9.s64 = kWidgetCollectionLabels;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r6.s64 = kWidgetCollectionLabels - 6344;
    ctx.r5.s64 = kWidgetCollectionLabels - 6332;
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r28.u32 - 7896));
    ctx.r4.u64 = 32;
    ctx.r3.u64 = ctx.r1.u64 + 144;
    fable2_ui_initialize_widget_asset_array(base, ctx.r3.u32, ctx.f0.f64);
    Call(Serialize_82CA3EB8, 0x82BB7C9C);
    ReserveWidgetResultCollection(144, 0x82BB7CAC);
    ctx.r4.u64 = ctx.r1.u64 + 136;
    ctx.r3.u64 = ctx.r1.u64 + 144;
    Call(FloatToIntProcess_82284810, 0x82BB7CB8);
    ctx.r8.u64 = ctx.r30.u32 & 0xff;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) return;

    ctx.r3.u64 = ctx.r31.u64;
    CallWidgetObjectMethod(32, 0x82BB7CD8);
    const uint32_t collection = ctx.r1.u32 + 144;
    auto view = fable2_ui_indexed_buffer_state(base, collection);
    ctx.r9.u64 = view.count;
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r25.u64;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    ctx.r29.u64 = ctx.r25.u64;
    do {
      const auto method = fable2_ui_widget_virtual_method(base, ctx.r27.u32, 92);
      ctx.r11.u64 = method.table;
      ctx.r6.u64 = 0;
      ctx.r10.u64 = view.storage;
      ctx.r5.u64 = ctx.r1.u64 + 144;
      ctx.r3.u64 = ctx.r27.u64;
      ctx.r9.u64 = method.method;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r10.u32);
      CallWidgetVirtual(ctx.r9.u32, 0x82BB7D14);
      view = fable2_ui_indexed_buffer_state(base, collection);
      ctx.r8.u64 = view.count;
      ++ctx.r30.u64;
      ctx.r29.u64 += 4;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r8.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void PrepareWidgetChildBounds() const {
    ctx.r11.s64 = kWidgetActionPage;
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r28.u32 - 18756));
    ctx.f31.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r28.u32));
    ctx.r3.u64 = ctx.r1.u64 + 192;
    ctx.r28.s64 = kWidgetActionPage - 6944;
    ctx.r5.u64 = 64;
    ctx.r4.u64 = ctx.r28.u64;
    fable2_ui_seed_widget_child_bounds(base, ctx.r1.u32 + 80, ctx.f0.f64, ctx.f31.f64);
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BB7D78);
    const auto renderer = fable2_ui_widget_virtual_method(base, ctx.r31.u32, 12);
    ctx.r10.u64 = renderer.table;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r9.u64 = renderer.method;
    CallWidgetVirtual(ctx.r9.u32, 0x82BB7D8C);
    const auto view = fable2_ui_indexed_buffer_state(base, ctx.r1.u32 + 144);
    ctx.r8.u64 = view.count;
    ctx.r30.u64 = view.storage;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r11.u64 = view.count << 2;
    ctx.r7.u64 = ctx.r11.u64 + ctx.r30.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r7.u32, ctx.xer);
  }

  void AddWidgetChildBounds() const {
    while (!ctx.cr6.eq) {
      const auto child = fable2_ui_widget_child_bounds(base, ctx.r30.u32);
      ctx.r11.u64 = child.entry;
      ctx.r31.u64 = child.bounds;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = child.visible;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) AddTransformedWidgetChild();
      }
      const auto view = fable2_ui_indexed_buffer_state(base, ctx.r1.u32 + 144);
      ctx.r30.u64 += 4;
      ctx.r10.u64 = view.storage;
      ctx.r11.u64 = view.count << 2;
      ctx.r9.u64 = ctx.r11.u64 + ctx.r10.u64;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r9.u32, ctx.xer);
    }
  }

  void AddTransformedWidgetChild() const {
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r1.u64 + 192;
    ctx.r5.u64 = 64;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BB7DD4);
    const auto renderer = fable2_ui_widget_virtual_method(base, ctx.r29.u32, 40);
    ctx.r10.u64 = renderer.table;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.r5.u64 = ctx.r1.u64 + 192;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r9.u64 = renderer.method;
    CallWidgetVirtual(ctx.r9.u32, 0x82BB7DF0);
    ctx.fpscr.disableFlushMode();
    const auto scaled = fable2_ui_scale_widget_matrix_by(base, ctx.r1.u32 + 192, ctx.f31.f64);
    ctx.f0.f64 = scaled.input[0];
    ctx.f13.f64 = scaled.input[1];
    ctx.f11.f64 = scaled.input[2];
    ctx.f9.f64 = scaled.input[3];
    ctx.f7.f64 = scaled.input[4];
    ctx.f12.f64 = scaled.output[0];
    ctx.f10.f64 = scaled.output[1];
    ctx.f8.f64 = scaled.output[2];
    ctx.f6.f64 = scaled.output[3];
    ctx.f5.f64 = scaled.output[4];
    ctx.r11.u64 = ctx.r31.u64 + 188;
    ctx.r8.u64 = ctx.r1.u64 + 80;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
    if (!ctx.cr6.eq) CopyWidgetBoundsCoordinates(ctx.r8.u32, ctx.r11.u32);
    ctx.r11.u64 += 12;
    ctx.r10.u64 = ctx.r1.u64 + 92;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.eq) CopyWidgetBoundsCoordinates(ctx.r10.u32, ctx.r11.u32);

    ctx.r4.u64 = ctx.r1.u64 + 192;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(sub_82BB43A0, 0x82BB7E88);
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r1.u32 + 92));
    ctx.f13.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r1.u32 + 80));
    ctx.cr6.compare(ctx.f13.f64, ctx.f0.f64);
    ctx.r11.u64 = ctx.cr6.gt ? 1 : ctx.r25.u32 & 0xff;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r1.u64 + 112;
      Call(ProcessAndCopyFloats_82BB42A0, 0x82BB7EB8);
      ctx.r4.u64 = ctx.r1.u64 + 92;
      ctx.r3.u64 = ctx.r1.u64 + 112;
      Call(ProcessAndCopyFloats_82BB42A0, 0x82BB7EC4);
    }
  }

  void CopyWidgetBoundsCoordinates(uint32_t destination, uint32_t source) const {
    ctx.fpscr.disableFlushMode();
    std::array<double, 3> coords;
    fable2_ui_widget_copy_point(base, destination, source, &coords);
    ctx.f0.f64 = coords[0];
    ctx.f13.f64 = coords[1];
    ctx.f12.f64 = coords[2];
  }

  void WriteWidgetChildBounds() const {
    ctx.r11.u64 = ctx.r1.u64 + 112;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r24.u32, ctx.xer);
    if (!ctx.cr6.eq) CopyWidgetBoundsCoordinates(ctx.r24.u32, ctx.r11.u32);
    ctx.r11.u64 = ctx.r1.u64 + 124;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r23.u32, ctx.xer);
    if (!ctx.cr6.eq) CopyWidgetBoundsCoordinates(ctx.r23.u32, ctx.r11.u32);

    const auto slot = fable2_ui_widget_argument_slot(base, ctx.r26.u32, 1);
    ctx.r10.u64 = slot.position;
    ctx.r11.u64 = slot.top;
    CopyWidgetBoundsResult();
    ctx.r10.u64 = fable2_ui_widget_argument_slot(base, ctx.r26.u32, 2).position;
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r26.u32, 8);
    CopyWidgetBoundsResult();
    ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 8);
    ctx.r7.u64 = ctx.r11.u64 + 8;
    REX_STORE_U32(ctx.r1.u32 + 184, ctx.r25.u32);
    REX_STORE_U32(ctx.r26.u32 + 8, ctx.r7.u32);
    const auto view = fable2_ui_indexed_buffer_state(base, ctx.r1.u32 + 144);
    ctx.r31.u64 = view.capacity;
    ctx.r30.u64 = view.storage;
    Call(GetSingleton_82BA8718, 0x82BB7F9C);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r31.u32 << 2;
    Call(ProcessIndexedRegion_82BA9068, 0x82BB7FA8);
    ctx.r3.u64 = 2;
  }

  void CopyWidgetBoundsResult() const {
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r10.u64 = ctx.r22.u64;
    const auto result = fable2_ui_copy_script_value(base, ctx.r11.u32, ctx.r10.u32);
    ctx.r9.u64 = result.payload;
    ctx.r8.u64 = result.kind;
  }

  void ListWidgetChildren() const {
    Enter(__savegprlr_27, 0x82BB7708, 176);
    ctx.r31.u64 = ctx.r3.u64;
    RequireWidgetObject(0x82BB7754);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB775C);
    ctx.r11.s64 = kWidgetActionScalePage;
    ctx.r27.u64 = 0;
    ctx.r10.s64 = kWidgetCollectionLabels;
    ctx.r9.s64 = kWidgetCollectionLabels;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r11.u32 - 16596));
    ctx.r6.s64 = kWidgetCollectionLabels - 6344;
    ctx.r5.s64 = kWidgetCollectionLabels - 6332;
    ctx.r4.u64 = 32;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    fable2_ui_initialize_widget_asset_array(base, ctx.r3.u32, ctx.f0.f64);
    Call(Serialize_82CA3EB8, 0x82BB7798);
    ReserveWidgetResultCollection(80, 0x82BB77A8);
    CallWidgetTypedField(1, 0x82BB77B4);
    const auto manager = fable2_ui_widget_virtual_method(base, ctx.r30.u32, 32);
    ctx.r8.u64 = manager.table;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r7.u64 = manager.method;
    CallWidgetVirtual(ctx.r7.u32, 0x82BB77CC);
    ctx.r6.u64 = 0;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r29.u64;
    CallWidgetObjectMethod(92, 0x82BB77E8);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r29.u64 = ctx.r27.u64;
    Call(ProcessAndAppendNode_82BC5CD8, 0x82BB77FC);

    const uint32_t collection = ctx.r1.u32 + 80;
    auto view = fable2_ui_indexed_buffer_state(base, collection);
    ctx.r9.u64 = view.count;
    ctx.r11.u64 = view.storage;
    ctx.r10.u64 = view.count << 2;
    ctx.r30.u64 = ctx.r11.u64;
    ctx.r8.u64 = ctx.r10.u64 + ctx.r11.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r28.u64 = 2;
      do {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ++ctx.r29.u64;
        ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32);
        ctx.r4.u64 = 2;
        ctx.r5.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r31.u64;
        fable2_ui_write_script_value(base, ctx.r11.u32, ctx.r10.u32, ctx.r28.u32);
        ctx.r9.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
        ctx.r11.u64 = ctx.r9.u64 - 8;
        Call(ProcessAndStoreIndexedValue_82BC5F48, 0x82BB784C);
        view = fable2_ui_indexed_buffer_state(base, collection);
        ctx.r8.u64 = view.count;
        ctx.r11.u64 = view.storage;
        ctx.r30.u64 += 4;
        ctx.r10.u64 = view.count << 2;
        ctx.r7.u64 = ctx.r10.u64 + ctx.r11.u64;
        ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r7.u32, ctx.xer);
      } while (!ctx.cr6.eq);
    }
    REX_STORE_U32(collection + 40, ctx.r27.u32);
    ctx.r31.u64 = ctx.r11.u64;
    ctx.r30.u64 = view.capacity;
    Call(GetSingleton_82BA8718, 0x82BB7878);
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r30.u32 << 2;
    Call(ProcessIndexedRegion_82BA9068, 0x82BB7884);
    ctx.r3.u64 = 1;
    Leave(__restgprlr_27, 176);
  }

  void ReserveWidgetResultCollection(uint32_t offset, uint32_t resume) const {
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r1.u64 + offset;
    Call(GrowRegion_823F9AE0, resume);
  }

  void ReadWidgetMatrix() const {
    Enter(__savegprlr_28, 0x82BB7FC0, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = kNoValue;
    const auto first = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 0);
    ctx.r10.u64 = first.top;
    ctx.r11.u64 = first.position;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!IsWidgetTypedSlot(ctx.r30.u32, 2)) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r10.s64 = kScriptConstants + 1744;
      RaiseWidgetArgumentError(1, ctx.r10.u32 + 8, 0x82BB800C);
    }
    CallWidgetTypedField(1, 0x82BB8018);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BBC658, 0x82BB8028);
    ctx.r11.s64 = kWidgetActionPage;
    ctx.r5.u64 = 64;
    ctx.r4.s64 = kWidgetActionPage - 6944;
    ctx.r28.u64 = ctx.r3.u64;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BB803C);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB8044);
    const auto widget = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 12);
    ctx.r10.u64 = widget.table;
    ctx.r9.u64 = widget.method;
    CallWidgetVirtual(ctx.r9.u32, 0x82BB8054);
    const auto matrix = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 40);
    ctx.r8.u64 = matrix.table;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r7.u64 = matrix.method;
    CallWidgetVirtual(ctx.r7.u32, 0x82BB806C);
    ctx.r6.s64 = kWidgetActionScalePage;
    ctx.fpscr.disableFlushMode();
    const auto scaled = fable2_ui_scale_widget_matrix(base, ctx.r28.u32);
    ctx.f0.f64 = scaled.scale;
    ctx.f13.f64 = scaled.input[0];
    ctx.f12.f64 = scaled.input[1];
    ctx.f10.f64 = scaled.input[2];
    ctx.f8.f64 = scaled.input[3];
    ctx.f6.f64 = scaled.input[4];
    ctx.f11.f64 = scaled.output[0];
    ctx.f9.f64 = scaled.output[1];
    ctx.f7.f64 = scaled.output[2];
    ctx.f5.f64 = scaled.output[3];
    ctx.f4.f64 = scaled.output[4];

    const auto second = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 1);
    ctx.r11.u64 = second.top;
    ctx.r10.u64 = second.position;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r10.u64 = ctx.r30.u64;
    const auto copied = fable2_ui_copy_script_value(base, ctx.r11.u32, ctx.r10.u32);
    ctx.r9.u64 = copied.payload;
    ctx.r3.u64 = 1;
    ctx.r8.u64 = copied.kind;
    ctx.r7.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.u64 = ctx.r7.u64 - 8;
    Leave(__restgprlr_28, 128);
  }

  void ReadNamedWidgetFlag() const {
    Enter(__savegprlr_28, 0x82BB7598, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = kScriptConstants;
    ctx.r30.s64 = kNoValue;
    ctx.r28.s64 = kScriptConstants + 1744;
    const auto first = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 0);
    ctx.r9.u64 = first.top;
    ctx.r11.u64 = first.position;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (!IsWidgetTypedSlot(ctx.r30.u32, 2)) RaiseWidgetArgumentError(1, ctx.r28.u32 + 8, 0x82BB75E4);
    CallWidgetTypedField(1, 0x82BB75F0);
    ctx.r29.u64 = ctx.r3.u64;
    ReadWidgetPropertyName(ctx.r30, ctx.r30.u64, {1, 0x82BB7620, 0x82BB764C, 0x82BB7680, false, false}, ctx.r28);

    ctx.r3.u64 = ctx.r30.u64;
    Call(HashCstring_82188CF0, 0x82BB7688);
    ctx.r11.u64 = fable2_ui_store_widget_name_hash(base, ctx.r1.u32 + 80, ctx.r3.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB769C);
    const auto owner = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 32);
    ctx.r10.u64 = owner.table;
    ctx.r9.u64 = owner.method;
    CallWidgetVirtual(ctx.r9.u32, 0x82BB76AC);
    const auto check = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 16);
    ctx.r8.u64 = check.table;
    ctx.r6.u64 = ctx.r1.u64 + 84;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r7.u64 = check.method;
    CallWidgetVirtual(ctx.r7.u32, 0x82BB76C8);
    ctx.r6.u64 = ctx.r3.u32 & 0xff;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = 1;
    ctx.r11.u64 = std::countl_zero(ctx.r6.u32);
    ctx.r3.u64 = 1;
    ctx.r10.u64 = ctx.r11.u32 >> 5;
    ctx.r9.u64 = ctx.r10.u32 ^ 1;
    fable2_ui_write_script_value(base, ctx.r5.u32, ctx.r9.u32, 1);
    ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.u64 = ctx.r8.u64 - 8;
    Leave(__restgprlr_28, 128);
  }

  void FindWidgetByScriptPath() const {
    Enter(__savegprlr_20, 0x82BB68E0, 192);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r11.s64 = kScriptConstants;
    ctx.r27.s64 = kNoValue;
    ReadWidgetScriptPath();
    ctx.r29.u64 = ctx.r31.u64;
    ctx.r30.u64 = ctx.r21.u64;
    const auto arguments = fable2_ui_script_lookup_checkpoint(base, ctx.r25.u32);
    ctx.r11.u64 = arguments.top;
    ctx.r10.u64 = arguments.base;
    ctx.r9.u64 = arguments.difference;
    ctx.r8.u64 = ctx.r9.u32 & 0xfffffff8u;
    ctx.cr6.compare<int32_t>(ctx.r8.s32, 16, ctx.xer);
    if (ctx.cr6.eq) FindWidgetScriptPathRoot();

    ctx.r3.u64 = ctx.r25.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB69E8);
    CallWidgetObjectMethod(32, 0x82BB69F8);
    ctx.r27.u64 = ctx.r3.u64;
    const uint32_t length = fable2_ui_measure_pool_string(base, ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ctx.r10.s64 = kBridgeMessages;
    ctx.r9.u64 = length;
    ctx.r8.s64 = kBridgeMessages;
    ctx.r11.u64 = length;
    ctx.r28.s64 = kBridgeMessages - 9520;
    ctx.r26.s64 = kBridgeMessages - 9404;
    ctx.r22.u64 = uint64_t{length} + 1;
    Call(GetSingleton_82BA8718, 0x82BB6A34);
    ctx.r4.u64 = ctx.r22.u64;
    ctx.r5.u64 = ctx.r26.u64;
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r7.u64 = 93;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BB6A48);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r21.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r24.s64 = kWidgetActionPage;
      ctx.r23.s64 = kWidgetActionPage;
      do {
        SplitWidgetScriptPath();
        if (!AdvanceWidgetScriptPath()) break;
        ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      } while (!ctx.cr6.eq);
    }

    Call(GetSingleton_82BA8718, 0x82BB6B68);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r5.u64 = ctx.r22.u64;
    Call(ProcessIndexedRegion_82BA9068, 0x82BB6B74);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    ctx.r3.u64 = 1;
    if (ctx.cr6.eq) {
      ctx.r10.u64 = fable2_ui_push_nil_tag(base, ctx.r25.u32);
      ctx.r11.u64 = ctx.r10.u64 - 8;
    } else {
      ctx.r10.u64 = 2;
      fable2_ui_write_script_value(base, ctx.r11.u32, ctx.r30.u32, 2);
      ctx.r9.u64 = fable2_ui_script_step_top(base, ctx.r25.u32, 8);
      ctx.r11.u64 = ctx.r9.u64 - 8;
    }
    Leave(__restgprlr_20, 192);
  }

  void ReadWidgetScriptPath() const {
    const auto first = fable2_ui_widget_argument_slot(base, ctx.r25.u32, 0);
    ctx.r4.u64 = first.position;
    ctx.r10.u64 = first.top;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r4.u64 = ctx.r27.u64;
    ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r4.u32);
    ctx.r11.s64 = kScriptConstants;
    ctx.r21.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    ctx.r28.s64 = kScriptConstants + 1744;
    bool valid = ctx.cr6.eq;
    if (!valid) {
      ctx.r3.u64 = ctx.r25.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BB6924);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      valid = !ctx.cr6.eq;
      if (valid) {
        CheckWidgetCollector(0x82BB6950, ctx.r25.u64);
        const auto converted = fable2_ui_widget_argument_slot(base, ctx.r25.u32, 0);
        ctx.r4.u64 = converted.position;
        ctx.r11.u64 = converted.top;
        ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r11.u32, ctx.xer);
        if (!ctx.cr6.lt) ctx.r4.u64 = ctx.r27.u64;
      }
    }
    if (valid) {
      SetWidgetNameAddress(ctx.r31);
      valid = !ctx.cr0.eq;
    } else {
      ctx.r31.u64 = ctx.r21.u64;
    }
    if (!valid) {
      ctx.r4.u64 = 1;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
      ctx.r3.u64 = ctx.r25.u64;
      Call(sub_82BC68F0, 0x82BB6980);
    }
  }

  void FindWidgetScriptPathRoot() const {
    ctx.r10.u64 += 8;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    bool root = ctx.cr6.lt;
    if (root) {
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r27.u32, ctx.xer);
      root = !ctx.cr6.eq;
      if (root) {
        ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r10.u32);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 2, ctx.xer);
        root = ctx.cr6.eq;
      }
    }
    if (!root) {
      ctx.r4.u64 = 2;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r28.u32 + 8);
      ctx.r3.u64 = ctx.r25.u64;
      Call(sub_82BC68F0, 0x82BB69D0);
    }
    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r25.u64;
    Call(GetTypedField_822AF338, 0x82BB69DC);
    ctx.r30.u64 = ctx.r3.u64;
  }

  void SplitWidgetScriptPath() const {
    ctx.r4.u64 = '.';
    ctx.r3.u64 = ctx.r29.u64;
    ++ctx.r26.u64;
    Call(FindChar_82CA3980, 0x82BB6A70);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r20.u64 = ctx.r31.u64 - ctx.r29.u64;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r5.u64 = ctx.r20.u64;
      ctx.r3.u64 = ctx.r28.u64;
      Call(StringCopyN_822CD828, 0x82BB6A90);
      ctx.r29.u64 = ctx.r31.u64 + 1;
      REX_STORE_U8(ctx.r20.u32 + ctx.r28.u32, ctx.r21.u8);
    } else {
      ctx.r10.u64 = ctx.r28.u64 - ctx.r29.u64;
      ctx.r11.u64 = fable2_ui_copy_widget_path_tail(base, ctx.r28.u32, ctx.r29.u64);
      ctx.r9.u64 = 0;
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
      ctx.r29.u64 = ctx.r21.u64;
    }
    ctx.r3.u64 = ctx.r28.u64;
    Call(HashCstring_82188CF0, 0x82BB6AC4);
    ctx.r31.u64 = ctx.r3.u64;
  }

  bool AdvanceWidgetScriptPath() const {
    ctx.r11.u64 = fable2_ui_widget_path_lookup_key(base, false);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
      if (ctx.cr6.eq) return false;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r27.u64;
      CallWidgetObjectMethod(88, 0x82BB6AF4);
      ctx.r30.u64 = ctx.r3.u64;
    } else {
      LookupWidgetPathChild(0x82BB6B14);
      ctx.r11.u64 = fable2_ui_widget_path_lookup_key(base, true);
      ctx.r30.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) return true;
        ctx.cr6.compare<int32_t>(ctx.r26.s32, 1, ctx.xer);
        if (ctx.cr6.eq) {
          LookupWidgetPathChild(0x82BB6B50);
          ctx.r30.u64 = ctx.r3.u64;
        }
      }
    }
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void LookupWidgetPathChild(uint32_t resume) const {
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r27.u64;
    CallWidgetObjectMethod(84, resume);
  }

  void ReadWidgetClassName() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    RequireWidgetObject(0x82BB6C18);
    CallWidgetTypedField(1, 0x82BB6C24);
    const auto name = fable2_ui_widget_class_name(base, ctx.r3.u32);
    ctx.r11.u64 = name.type;
    ctx.r10.s64 = kWidgetClassPage;
    ctx.r9.u64 = name.offset;
    ctx.r8.s64 = kWidgetClassPage + 18856;
    ctx.r4.u64 = name.name;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r10.u64 = 0;
      ctx.r9.u64 = fable2_ui_push_nil_tag(base, ctx.r31.u32);
      ctx.r11.u64 = ctx.r9.u64 - 8;
    } else {
      ctx.r5.u64 = fable2_ui_measure_pool_string(base, ctx.r4.u32);
      ctx.r10.u64 = 0;
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r11.u64 = ctx.r5.u64;
      Call(InsertHashEntry_8219CDA8, 0x82BB6C84);
    }
    ctx.r3.u64 = 1;
    LeaveInline(96, false);
  }

  void ReadWidgetState() const {
    Enter(__savegprlr_29, 0x82BB7898, 128);
    ctx.r31.u64 = ctx.r3.u64;
    RequireWidgetObject(0x82BB78E4);
    CallWidgetTypedField(1, 0x82BB78F0);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB78FC);
    ctx.r29.u64 = ctx.r3.u64;
    CallWidgetObjectMethod(32, 0x82BB7910);
    ctx.r4.u64 = ctx.r30.u64;
    Call(ProcessAndProcessAndProcess1815_82BB3368, 0x82BB7918);
    ctx.r30.u64 = ctx.r3.u64;

    ReadWidgetStateService(0x82BB7930);
    auto query = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 32);
    ctx.r7.u64 = query.table;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r6.u64 = query.method;
    CallWidgetVirtual(ctx.r6.u32, 0x82BB7944);
    ctx.r11.u64 = ctx.r3.u32 & 0xff;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = 3;
    REX_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r11.u64;
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    ctx.f12.f64 = ctx.f13.f64;
    fable2_ui_write_script_value(base, ctx.r4.u32, std::bit_cast<uint32_t>(static_cast<float>(ctx.f12.f64)), 3);
    ctx.r10.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.u64 = ctx.r10.u64 - 8;

    ReadWidgetStateService(0x82BB7988);
    query = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 36);
    ctx.r7.u64 = query.table;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r6.u64 = query.method;
    CallWidgetVirtual(ctx.r6.u32, 0x82BB799C);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = 16;
    Call(InsertHashEntry_8219CDA8, 0x82BB79AC);
    ctx.r3.u64 = 2;
    Leave(__restgprlr_29, 128);
  }

  void ReadWidgetStateService(uint32_t resume) const {
    const auto service = fable2_ui_widget_virtual_method(base, ctx.r29.u32, 36);
    ctx.r9.u64 = service.table;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r8.u64 = service.method;
    CallWidgetVirtual(ctx.r8.u32, resume);
  }

  void CallWidgetObjectMethod(uint32_t slot, uint32_t resume) const {
    const auto method = fable2_ui_widget_virtual_method(base, ctx.r3.u32, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    CallWidgetVirtual(ctx.r10.u32, resume);
  }

  void ReadWidgetStatus() const {
    Enter(__savegprlr_27, 0x82BB79C0, 144);
    ctx.r31.u64 = ctx.r3.u64;
    RequireWidgetObject(0x82BB7A0C);
    CallWidgetTypedField(1, 0x82BB7A18);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB7A24);
    CallWidgetObjectMethod(120, 0x82BB7A34);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r5.u64 = 1;
    ctx.r4.u64 = ctx.r29.u64;
    const auto belongs = fable2_ui_widget_virtual_method(base, ctx.r30.u32, 76);
    ctx.r9.u64 = belongs.table;
    ctx.r8.u64 = belongs.method;
    CallWidgetVirtual(ctx.r8.u32, 0x82BB7A50);
    ctx.r7.u64 = ctx.r3.u32 & 0xff;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    const bool member = !ctx.cr6.eq;
    ctx.r10.s64 = member ? kWidgetActionScalePage : 3;
    ctx.r8.s64 = member ? 3 : kWidgetActionScalePage;
    ctx.fpscr.disableFlushMode();
    const auto number = fable2_ui_push_widget_status_number(base, ctx.r29.u32, ctx.r9.u32,
                                                            ctx.r1.u32 + 80, member);
    ctx.r7.s64 = number.value;
    ctx.f0.f64 = number.scale;
    ctx.f13.f64 = number.exact;
    ctx.f12.f64 = number.rounded;
    ctx.f11.f64 = number.scaled;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r6.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.u64 = ctx.r6.u64 - 8;
    Call(ProcessAndProcessAndProcess1815_82BB3368, 0x82BB7AD0);

    ctx.r27.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r30.u64 + 76;
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r3.u64 = ctx.r29.u64;
    CallWidgetObjectMethod(48, 0x82BB7AF0);
    ctx.r9.u64 = ctx.r3.u32 & 0xff;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r28.u64 = 1;
    ctx.r7.u64 = std::countl_zero(ctx.r9.u32);
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r6.u64 = ctx.r7.u32 >> 5;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r5.u64 = ctx.r6.u32 ^ 1;
    fable2_ui_write_script_value(base, ctx.r8.u32, ctx.r5.u32, ctx.r28.u32);
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    const auto second = fable2_ui_widget_virtual_method(base, ctx.r29.u32, 52);
    ctx.r10.u64 = second.table;
    ctx.r9.u64 = second.method;
    CallWidgetVirtual(ctx.r9.u32, 0x82BB7B34);
    ctx.r8.u64 = ctx.r3.u32 & 0xff;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = 3;
    ctx.r6.u64 = std::countl_zero(ctx.r8.u32);
    ctx.r5.u64 = ctx.r6.u32 >> 5;
    ctx.r4.u64 = ctx.r5.u32 ^ 1;
    fable2_ui_write_script_value(base, ctx.r7.u32, ctx.r4.u32, ctx.r28.u32);
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    Leave(__restgprlr_27, 144);
  }

  void LoadScriptWidgetResource() const {
    Enter(__savegprlr_27, 0x82BB2A78, 128);
    ctx.r28.u64 = 0;
    ctx.r4.s64 = -1;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = 0;
    Call(sub_82BC5870, 0x82BB2A90);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ReadWidgetResourceName();
      AllocateWidgetResource();
      const auto ready = fable2_ui_widget_virtual_method(base, ctx.r30.u32, 20);
      ctx.r11.u64 = ready.table;
      ctx.r3.u64 = ctx.r30.u64;
      ctx.r10.u64 = ready.method;
      CallWidgetVirtual(ctx.r10.u32, 0x82BB2B68);
      ctx.r9.u64 = ctx.r3.u32 & 0xff;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ReportWidgetResourceFailure();
        DisposeWidgetResource(true);
        ctx.r30.u64 = ctx.r28.u64;
      }
    }

    ctx.r3.u64 = ctx.r30.u64;
    Call(sub_82BAB958, 0x82BB2BD0);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) DisposeWidgetResource(false);
    const auto reset = fable2_ui_reset_widget_load_stack(base, ctx.r31.u32);
    ctx.r11.u64 = reset.base;
    ctx.r10.u64 = reset.top;
    if (reset.grew) {
      ctx.r9.u64 = reset.compared_top;
      ctx.r8.u64 = reset.compared_base;
    }
    ctx.cr6.compare<uint32_t>(reset.compared_top, reset.compared_base, ctx.xer);
    ctx.r3.u64 = 0;
    Leave(__restgprlr_27, 128);
  }

  void ReadWidgetResourceName() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = ctx.r11.u64 - 8;
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r4.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BB2AB4);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r29.u64 = ctx.r28.u64;
        return;
      }
      CheckWidgetCollector(0x82BB2AE0);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r4.u64 = ctx.r11.u64 - 8;
    }
    ctx.r11.u64 = fable2_ui_script_string_payload(base, ctx.r4.u32);
    ctx.r29.u64 = ctx.r11.u64 + 16;
  }

  void AllocateWidgetResource() const {
    ctx.r11.s64 = kBridgeMessages;
    ctx.r10.s64 = kBridgeMessages;
    ctx.r30.s64 = kBridgeMessages - 10856;
    ctx.r27.s64 = kBridgeMessages - 10748;
    Call(GetSingleton_82BA8718, 0x82BB2B04);
    ctx.r4.u64 = 24;
    ctx.r5.u64 = ctx.r27.u64;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r7.u64 = 810;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BB2B18);
    ctx.r9.u64 = ctx.r3.u64;
    ctx.r8.u64 = 322371584;
    ctx.r7.u64 = 24;
    ctx.r6.u64 = 0x1337f1d0;
    ctx.xer.ca = ctx.r9.u32 > 4294967279u;
    ctx.r3.u64 = fable2_ui_write_indexed_header(base, ctx.r9.u64, ctx.r7.u32, false);
    ctx.cr0.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr0.eq) {
      ctx.r30.u64 = ctx.r28.u64;
    } else {
      ctx.r11.s64 = -2113273856;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r5.s64 = ctx.r11.s64 + 11952;
      Call(ProcessAndVcallAndProcess33_82BBC6B8, 0x82BB2B48);
      ctx.r30.u64 = ctx.r3.u64;
    }
  }

  void ReportWidgetResourceFailure() const {
    ctx.r27.s64 = -2093940736;
    ctx.r11.s64 = kBridgeMessages;
    ctx.r3.u64 = 2;
    ctx.r4.s64 = kBridgeMessages - 10728;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r27.u32 + 19068);
    CallWidgetVirtual(ctx.r10.u32, 0x82BB2B90);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r27.u32 + 19068);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = 2;
    CallWidgetVirtual(ctx.r9.u32, 0x82BB2BA4);
  }

  void DisposeWidgetResource(bool failed) const {
    const auto destroy = fable2_ui_widget_virtual_method(base, ctx.r30.u32, 0);
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r30.u64;
    if (failed) {
      ctx.r8.u64 = destroy.table;
      ctx.r7.u64 = destroy.method;
      CallWidgetVirtual(ctx.r7.u32, 0x82BB2BBC);
    } else {
      ctx.r11.u64 = destroy.table;
      ctx.r10.u64 = destroy.method;
      CallWidgetVirtual(ctx.r10.u32, 0x82BB2BF0);
    }
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndProcessAndProcess47_82BAA458, failed ? 0x82BB2BC4 : 0x82BB2BF8);
  }

  void RunDefaultWidgetAction() const {
    EnterBare();
    ctx.r11.s64 = kWidgetActionPage;
    ctx.r4.u64 = fable2_ui_widget_action_key(base, WidgetActionKey::Default);
    Call(ProcessAndProcessAndProcess1842_82BB30D8, 0x82BB2FB8);
    ctx.r3.u64 = 0;
    LeaveBare();
  }

  void ApplyWidgetAction() const {
    Enter(__savegprlr_25, 0x82BB30E0, 192);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = kScriptConstants;
    ctx.r28.s64 = kNoValue;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r30.s64 = kScriptConstants + 1744;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (!IsWidgetTypedSlot(ctx.r28.u32, 2)) {
      RaiseWidgetArgumentError(1, ctx.r30.u32 + 8, 0x82BB3130);
    }

    CallWidgetTypedField(1, 0x82BB313C);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB3148);
    ctx.r27.u64 = ctx.r3.u64;
    const auto manager = fable2_ui_widget_virtual_method(base, ctx.r27.u32, 32);
    ctx.r11.u64 = manager.table;
    ctx.r10.u64 = manager.method;
    CallWidgetVirtual(ctx.r10.u32, 0x82BB315C);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r5.u64 = 4096;
    ctx.r4.u64 = ctx.r25.u64;
    const auto check = fable2_ui_widget_virtual_method(base, ctx.r26.u32, 76);
    ctx.r9.u64 = check.table;
    ctx.r8.u64 = check.method;
    CallWidgetVirtual(ctx.r8.u32, 0x82BB3178);
    ctx.r7.u64 = ctx.r3.u32 & 0xff;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r25.u64;
      Leave(__restgprlr_25, 192);
      return;
    }

    ctx.r11.u64 = fable2_ui_widget_action_key(base, WidgetActionKey::Scaled);
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) {
      SetScaledWidgetActionValue();
    } else {
      ctx.r11.u64 = fable2_ui_widget_action_key(base, WidgetActionKey::Default);
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.eq) SetDefaultWidgetActionValue();
    }

    ctx.r4.u64 = ctx.r25.u64;
    ctx.r3.u64 = ctx.r26.u64;
    Call(ProcessAndProcessAndProcess1815_82BB3368, 0x82BB331C);
    const auto dispatch = fable2_ui_widget_virtual_method(base, ctx.r27.u32, 28);
    ctx.r11.u64 = dispatch.table;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r9.u64 = 0;
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r8.u64 = 0;
    ctx.r10.u64 = dispatch.method;
    ctx.r7.u64 = ctx.r1.u64 + 104;
    ctx.r6.u64 = ctx.r1.u64 + 96;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r27.u64;
    CallWidgetVirtual(ctx.r10.u32, 0x82BB334C);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_25, 192);
  }

  void SetScaledWidgetActionValue() const {
    RequireWidgetArgument(2, 3, ctx.r28.u32, ctx.r30.u32 + 12, 0x82BB31CC);
    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82188568, 0x82BB31D8);
    ctx.r11.s64 = kWidgetActionScalePage;
    ctx.fpscr.disableFlushMode();
    const auto scaled = fable2_ui_widget_action_scaled_value(base, ctx.f1.f64);
    ctx.f0.f64 = scaled.number;
    ctx.f13.s64 = scaled.integer;
    REX_STORE_U64(ctx.r1.u32 + 96, ctx.f13.u64);
    ctx.r10.u64 = ctx.f13.u32;
    REX_STORE_U32(ctx.r1.u32 + 96, ctx.r10.u32);
  }

  void SetDefaultWidgetActionValue() const {
    const auto slot = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 1);
    ctx.r11.u64 = slot.position;
    ctx.r10.u64 = slot.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r28.u64;
    ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
    bool is_number = ctx.cr6.eq;
    if (!is_number) {
      ctx.r4.u64 = ctx.r1.u64 + 112;
      ctx.r3.u64 = ctx.r11.u64;
      Call(ProcessAndCheckAndProcess3_82BCBD48, 0x82BB3238);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      is_number = !ctx.cr6.eq;
    }
    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r31.u64;
    if (is_number) {
      Call(ProcessAndReadConvertedValue_82BC59D0, 0x82BB324C);
      REX_STORE_U32(ctx.r1.u32 + 96, ctx.r3.u32);
      return;
    }

    Call(sub_82BC5870, 0x82BB3260);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kBridgeMessages;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.s64 = kBridgeMessages - 10660;
      Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BB3310);
      return;
    }

    SetWidgetPropertyNameSlot(1, ctx.r28.u64, false);
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r4.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BB3294);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        Call(HashCstring_82188CF0, 0x82BB32A0);
        StoreHashedWidgetActionValue();
        return;
      }
      CheckWidgetCollector(0x82BB32CC);
      SetWidgetPropertyNameSlot(1, ctx.r28.u64, true);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32);
    ctx.r3.u64 = ctx.r11.u64 + 16;
    Call(HashCstring_82188CF0, 0x82BB32F0);
    StoreHashedWidgetActionValue();
  }

  void StoreHashedWidgetActionValue() const {
    ctx.r11.s64 = kWidgetActionPage;
    REX_STORE_U32(ctx.r1.u32 + 96, ctx.r3.u32);
    ctx.r29.u64 = fable2_ui_widget_action_key(base, WidgetActionKey::Text);
  }

  bool IsWidgetTypedSlot(uint32_t sentinel, uint32_t tag) const {
    if (!ctx.cr6.lt) return false;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, sentinel, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, tag, ctx.xer);
    return ctx.cr6.eq;
  }

  void ReadWidgetAssignmentName() const {
    ctx.r4.u64 = ctx.r11.u64 + 8;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r4.u64 = ctx.r29.u64;
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r4.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    bool has_name = ctx.cr6.eq;
    if (!has_name) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BB81B4);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      has_name = !ctx.cr6.eq;
      if (has_name) {
        CheckWidgetCollector(0x82BB81E0);
        const auto second = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 1);
        ctx.r11.u64 = second.position - 8;
        ctx.r10.u64 = second.top;
        ctx.r4.u64 = second.position;
        ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r10.u32, ctx.xer);
        if (!ctx.cr6.lt) ctx.r4.u64 = ctx.r29.u64;
      }
    }
    if (has_name) {
      SetWidgetNameAddress(ctx.r30);
      has_name = !ctx.cr0.eq;
    } else {
      ctx.r30.u64 = 0;
    }
    if (!has_name) RaiseWidgetArgumentError(2, ctx.r28.u32 + 16, 0x82BB8214);
  }

  bool CheckWidgetAssignment() const {
    ctx.cr6.compare<uint32_t>(ctx.r25.u32, ctx.r23.u32, ctx.xer);
    if (ctx.cr6.eq) {
      RejectWidgetAssignment(-9204, 0x82BB82C8, 0x82BB82D4);
      return false;
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 12);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      RejectWidgetAssignment(-9164, 0x82BB8378, 0x82BB8384);
      return false;
    }
    const auto parent = fable2_ui_widget_parent_check(base, ctx.r25.u64, ctx.r23.u32);
    ctx.r11.u64 = parent.last_parent;
    if (parent.found) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r23.u32, ctx.xer);
      RejectWidgetAssignment(-9124, 0x82BB841C, 0x82BB8428);
      return false;
    }
    ctx.r11.u64 = fable2_ui_widget_parent_kind(base, ctx.r23.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 1, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r11.s32, 7, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) {
      RejectWidgetAssignment(-9072, 0x82BB83E4, 0x82BB83F0);
      return false;
    }
    ctx.r11.u64 = fable2_ui_widget_parent_kind(base, ctx.r25.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 9, ctx.xer);
    if (ctx.cr6.gt) {
      RejectWidgetAssignment(-9028, 0x82BB8550, 0x82BB855C);
      return false;
    }
    for (const int32_t kind : {5, 6, 8, 0}) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, kind, ctx.xer);
      if (ctx.cr6.eq) {
        RejectWidgetAssignment(-9028, 0x82BB8550, 0x82BB855C);
        return false;
      }
    }

    ctx.r26.u64 = 0;
    ctx.r28.u64 = 0;
    ctx.r30.u64 = ctx.r25.u64;
    FindWidgetAssignmentRoot(ctx.r26, 0x82BB848C);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r23.u32 + 12);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) FindWidgetAssignmentRoot(ctx.r28, 0x82BB84D4);
    ctx.cr6.compare<uint32_t>(ctx.r26.u32, ctx.r28.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      RejectWidgetAssignment(-8972, 0x82BB8518, 0x82BB8524);
      return false;
    }
    return true;
  }

  void FindWidgetAssignmentRoot(PPCRegister& root, uint32_t resume) const {
    do {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32);
      ctx.r5.u64 = 1;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r27.u64;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 76);
      CallWidgetVirtual(ctx.r10.u32, resume);
      ctx.r9.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        root.u64 = ctx.r30.u64;
        return;
      }
      ctx.r30.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    } while (!ctx.cr6.eq);
  }

  void PrepareWidgetAssignment() const {
    ctx.r11.s64 = -2113273856;
    ctx.r6.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.fpscr.disableFlushMode();
    ctx.f31.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r11.u32 - 16596));
    ctx.f1.f64 = ctx.f31.f64;
    Call(ProcessAndGrowAndSerialize_823F99E8, 0x82BB8588);
    ctx.r6.u64 = 0;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = ctx.f31.f64;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r1.u64 + 144;
    Call(ProcessAndGrowAndSerialize_823F99E8, 0x82BB859C);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(FloatToIntProcess_82284810, 0x82BB85A8);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 136);
    ctx.r28.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r30.u64 = 0;
      do {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32);
        ctx.r6.u64 = 1;
        ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 128);
        ctx.r5.u64 = ctx.r1.u64 + 96;
        ctx.r3.u64 = ctx.r27.u64;
        ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 92);
        ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + ctx.r10.u32);
        CallWidgetVirtual(ctx.r9.u32, 0x82BB85E0);
        ctx.r8.u64 = REX_LOAD_U32(ctx.r1.u32 + 136);
        ++ctx.r28.u64;
        ctx.r30.u64 += 4;
        ctx.cr6.compare<int32_t>(ctx.r28.s32, ctx.r8.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
  }

  void DispatchWidgetAssignment() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r27.u32);
    ctx.r7.u64 = ctx.r25.u64;
    ctx.r6.u64 = ctx.r24.u64;
    LoadWidgetAssignmentArguments();
    ctx.r3.u64 = ctx.r27.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 104);
    CallWidgetVirtual(ctx.r10.u32, 0x82BB8680);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32);
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 12);
    CallWidgetVirtual(ctx.r8.u32, 0x82BB8694);
    ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r6.u64 = ctx.r25.u64;
    LoadWidgetAssignmentArguments();
    ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 36);
    CallWidgetVirtual(ctx.r11.u32, 0x82BB86B0);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32);
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 44);
    CallWidgetVirtual(ctx.r9.u32, 0x82BB86C4);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32);
    LoadWidgetAssignmentArguments();
    ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 + 16);
    CallWidgetVirtual(ctx.r7.u32, 0x82BB86DC);
    ctx.r6.u64 = REX_LOAD_U32(ctx.r29.u32);
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 48);
    CallWidgetVirtual(ctx.r5.u32, 0x82BB86F0);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
    LoadWidgetAssignmentArguments();
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
    CallWidgetVirtual(ctx.r10.u32, 0x82BB8708);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r29.u32);
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 40);
    CallWidgetVirtual(ctx.r8.u32, 0x82BB871C);
    ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32);
    LoadWidgetAssignmentArguments();
    ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 20);
    CallWidgetVirtual(ctx.r6.u32, 0x82BB8734);
  }

  void LoadWidgetAssignmentArguments() const {
    ctx.r5.u64 = ctx.r1.u64 + 144;
    ctx.r4.u64 = ctx.r1.u64 + 96;
  }

  void WarnWidgetAssignment(int32_t message, uint32_t resume) const {
    ctx.r11.s64 = kWidgetDiagnosticsPage;
    ctx.r10.s64 = kBridgeMessages;
    ctx.r3.u64 = 2;
    ctx.r4.s64 = kBridgeMessages + message;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
    CallWidgetVirtual(ctx.r9.u32, resume);
  }

  void RestoreWidgetAssignmentStack(uint32_t resume) const {
    ctx.r4.u64 = ctx.r22.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowAndZeroBuffer_82BC55B8, resume);
  }

  void ReleaseWidgetAssignment(uint32_t local, uint32_t resume) const {
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r1.u64 + local;
    Call(ProcessAndIndexedRegion2_823F9A78, resume);
  }

  void LeaveWidgetAssignment(uint64_t result) const {
    ctx.r3.u64 = result;
    ctx.r1.u64 += 288;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 96);
    __restgprlr_22(ctx, base);
  }

  void RejectWidgetAssignment(int32_t message, uint32_t warning, uint32_t restore) const {
    WarnWidgetAssignment(message, warning);
    RestoreWidgetAssignmentStack(restore);
    LeaveWidgetAssignment(0);
  }

  void ForwardWidgetCallback(PPCFunc* handler, uint32_t mode, uint32_t resume) const {
    EnterBare();
    ctx.r4.u64 = mode;
    Call(handler, resume);
    ctx.r3.u64 = 1;
    LeaveBare();
  }

  void SetNamedWidgetCallback() const {
    Enter(__savegprlr_20, 0x82BB9070, 240);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r21.u64 = ctx.r4.u64;
    ctx.r11.s64 = kScriptConstants;
    ctx.r20.s64 = kNoValue;
    const auto first = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 0);
    ctx.r4.u64 = first.position;
    ctx.r10.u64 = first.top;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r4.u64 = ctx.r20.u64;
    ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r4.u32);
    ctx.r11.s64 = kScriptConstants;
    ctx.r27.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    ctx.r30.s64 = kScriptConstants + 1744;
    bool has_name = ctx.cr6.eq;
    if (!has_name) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BB90B8);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      has_name = !ctx.cr6.eq;
      if (has_name) {
        CheckWidgetCollector(0x82BB90E4);
        const auto current = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 0);
        ctx.r4.u64 = current.position;
        ctx.r11.u64 = current.top;
        ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r11.u32, ctx.xer);
        if (!ctx.cr6.lt) ctx.r4.u64 = ctx.r20.u64;
      }
    }
    if (has_name) {
      SetWidgetNameAddress(ctx.r26);
      has_name = !ctx.cr0.eq;
    } else {
      ctx.r26.u64 = ctx.r27.u64;
    }
    if (!has_name) RaiseWidgetArgumentError(1, ctx.r30.u32 + 16, 0x82BB9114);
    ctx.r3.u64 = ctx.r26.u64;
    Call(HashCstring_82188CF0, 0x82BB911C);
    ctx.r24.u64 = ctx.r3.u32 & 0x7fffffff;
    ctx.cr6.compare<int32_t>(ctx.r21.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      const auto key = fable2_ui_widget_callback_probe(base, ctx.r24.u32);
      ctx.r11.u64 = key.matched_or_last;
      ctx.cr6.compare<uint32_t>(ctx.r24.u32, ctx.r11.u32, ctx.xer);
      if (key.reserved) {
        GetWidgetCallbackErrorTable(0x82BB917C);
        ctx.r10.s64 = kWidgetDiagnosticsPage;
        ctx.r9.s64 = kBridgeMessages;
        ctx.r6.u64 = ctx.r26.u64;
        ctx.r4.s64 = kBridgeMessages - 8792;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 18848);
        Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BB9198);
        ResolveWidgetCallbackError(0x82BB91AC);
        ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r8.u64 = 1;
        fable2_ui_write_script_value(base, ctx.r7.u32, ctx.r27.u32, ctx.r8.u32);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r6.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
        Leave(__restgprlr_20, 240);
        return;
      }
    }

    RequireWidgetArgument(3, 6, ctx.r20.u32, ctx.r30.u32 + 24, 0x82BB9208);
    RequireWidgetArgument(2, 2, ctx.r20.u32, ctx.r30.u32 + 8, 0x82BB9240);
    CallWidgetTypedField(2, 0x82BB924C);
    ctx.r25.u64 = ctx.r3.u64;
    LoadWidgetEventElement(-10000, 4, 0x82BB9260);
    CallWidgetTypedField(-1, 0x82BB926C);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r10.s64 = kBridgeMessages;
    ctx.r9.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    ctx.r8.s64 = kBridgeMessages;
    ctx.r30.s64 = kBridgeMessages - 8728;
    ctx.r28.s64 = kBridgeMessages - 8612;
    ctx.r29.u64 = ctx.r3.u64;
    Call(GetSingleton_82BA8718, 0x82BB9290);
    ctx.r4.u64 = 24;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r7.u64 = 387;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BB92A4);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    REX_STORE_U32(ctx.r1.u32 + 112, ctx.r30.u32);
    fable2_ui_widget_write_callback_record(base, ctx.r30.u32, {ctx.r31.u32, ctx.r25.u32, ctx.r24.u32});
    Call(ProcessAndInsertAndProcess3_82BB9C50, 0x82BB92C0);
    REX_STORE_U32(ctx.r30.u32 + 8, ctx.r3.u32);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r23.u64 = ctx.r27.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB92D0);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r4.u64 = 3;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndInsertAndProcess2_82BB9B60, 0x82BB92E0);
    ctx.r7.u64 = ctx.r3.u8;
    ctx.r22.u64 = 1;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (!ReadWidgetCallbackOptions(kNamedWidgetCallbacks)) {
      ctx.r23.u64 = 2;
      ReleaseWidgetCallbackWithError(kNamedWidgetCallbacks, ctx.r23.u32, ctx.r21.u32, ctx.r26.u64);
    } else {
      ctx.r6.u64 = 3;
      FindExistingWidgetCallback(0x82BB9398);
      ctx.cr6.compare<int32_t>(ctx.r21.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
        if (ctx.cr6.lt) {
          AddNamedWidgetCallback();
        } else {
          ReplaceNamedWidgetCallback();
        }
      } else {
        ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
        if (ctx.cr6.lt) {
          ctx.r23.u64 = 3;
          ReleaseWidgetCallbackWithError(kNamedWidgetCallbacks, ctx.r23.u32, ctx.r21.u32, ctx.r26.u64);
        } else {
          RemoveNamedWidgetCallback();
        }
      }
    }
    PushWidgetCallbackStatus(ctx.r23.u32, ctx.r22.u32);
    Leave(__restgprlr_20, 240);
  }

  void AddNamedWidgetCallback() const {
    LoadWidgetEventElement(-10000, 6, 0x82BB93BC);
    const auto slot = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 2);
    ctx.r10.u64 = slot.position;
    ctx.r11.u64 = slot.top;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r10.u64 = ctx.r20.u64;
    const auto value = fable2_ui_copy_script_value(base, ctx.r11.u32, ctx.r10.u32);
    ctx.r9.u64 = value.payload;
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r8.u64 = value.kind;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r7.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    Call(ProcessAndCheckAndProcess2_82BC77F0, 0x82BB93FC);
    REX_STORE_U32(ctx.r30.u32, ctx.r3.u32);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r10.s64 = kWidgetJumpPage;
    ctx.r7.u64 = ctx.r30.u64;
    SetNamedWidgetVirtualArguments(ctx.r25.u64);
    const uint32_t method = REX_LOAD_U32(ctx.r11.u32 + 108);
    ctx.r9.u64 = method;
    CallWidgetVirtual(method, 0x82BB9428);
    AppendWidgetCallback(0x82BB9434);
  }

  void ReplaceNamedWidgetCallback() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 32);
    ctx.r10.u64 = ctx.r27.u32 << 2;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r8.s64 = kWidgetJumpPage;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
    SetNamedWidgetVirtualArguments(ctx.r25.u64);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r9.u32 + 112);
    ctx.r7.u64 = ctx.r30.u64;
    CallWidgetVirtual(ctx.r11.u32, 0x82BB946C);

    ctx.r9.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r10.s64 = kWidgetJumpPage;
    ctx.r7.u64 = ctx.r30.u64;
    SetNamedWidgetVirtualArguments(ctx.r25.u64);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 108);
    CallWidgetVirtual(ctx.r8.u32, 0x82BB9494);
  }

  void RemoveNamedWidgetCallback() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 32);
    ctx.r26.u64 = ctx.r27.u32 << 2;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r4.u64 = ctx.r25.u64;
    ctx.r9.s64 = kWidgetJumpPage;
    ctx.r25.u64 = REX_LOAD_U32(ctx.r26.u32 + ctx.r11.u32);
    SetNamedWidgetVirtualArguments(ctx.r4.u64);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + 112);
    ctx.r7.u64 = ctx.r25.u64;
    CallWidgetVirtual(ctx.r8.u32, 0x82BB94D4);

    const auto shift = fable2_ui_widget_callback_shift(base, ctx.r29.u32, ctx.r27.u64, ctx.r26.u32);
    ctx.r7.u64 = shift.count;
    ctx.r11.u64 = shift.table;
    ctx.r10.u64 = shift.remaining;
    ctx.r3.u64 = shift.destination;
    ctx.r6.u64 = shift.remaining - 1;
    ctx.r4.u64 = shift.source;
    ctx.r5.u64 = shift.bytes;
    Call(MemMove_SdkRuntime_82CAA2E0, 0x82BB94F4);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 40);
    ctx.r3.u64 = ctx.r11.u64 - 1;
    REX_STORE_U32(ctx.r29.u32 + 40, ctx.r3.u32);
    LoadWidgetEventElement(-10000, 6, 0x82BB9510);
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r25.u32);
    Call(sub_82BC78C0, 0x82BB9520);
    FreeWidgetCallback(ctx.r25.u64, 0x82BB9524, 0x82BB9530);
    FreeWidgetCallback(ctx.r30.u64, 0x82BB9534, 0x82BB9540);
  }

  void CreateWidgetCallbackReference() const {
    Enter(__savegprlr_29, 0x82BC77F8, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r8.s64 = kNoValue;
    const auto stack = fable2_ui_script_lookup_checkpoint(base, ctx.r31.u32);
    ctx.r9.u64 = stack.base;
    ctx.r7.u64 = stack.difference;
    ctx.r11.u64 = uint64_t{stack.top} - 8;
    ctx.xer.ca = stack.carry;
    ctx.r10.s64 = stack.depth;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
    ctx.r29.s64 = ctx.r10.s64 - 1;
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
        ctx.r3.s64 = -1;
        Leave(__restgprlr_29, 112);
        return;
      }
    }
    LoadWidgetEventElement(ctx.r29.u64, 0, 0x82BC7854);
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndReadConvertedValue_82BC59D0, 0x82BC7860);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    if (ctx.cr6.eq) {
      Call(ProcessAndDispatchByType2_82BC5B30, 0x82BC78A0);
      ctx.r30.u64 = ctx.r3.u64 + 1;
    } else {
      LoadWidgetEventElement(ctx.r29.u64, ctx.r30.u64, 0x82BC7888);
      StoreWidgetCallbackReference(ctx.r29.u64, 0, 0x82BC7898);
    }
    StoreWidgetCallbackReference(ctx.r29.u64, ctx.r30.u64, 0x82BC78B4);
    ctx.r3.u64 = ctx.r30.u64;
    Leave(__restgprlr_29, 112);
  }

  void ReleaseWidgetCallbackReference() const {
    Enter(__savegprlr_29, 0x82BC78C8, 128);
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    if (!ctx.cr6.lt) {
      const auto stack = fable2_ui_script_lookup_checkpoint(base, ctx.r31.u32);
      ctx.r11.u64 = stack.top;
      ctx.r10.u64 = stack.base;
      ctx.r9.u64 = stack.difference;
      ctx.xer.ca = stack.carry;
      ctx.r30.s64 = stack.depth;
      LoadWidgetEventElement(ctx.r30.u64, 0, 0x82BC78F8);
      StoreWidgetCallbackReference(ctx.r30.u64, ctx.r29.u64, 0x82BC7908);
      ctx.r8.s64 = ctx.r29.s32;
      ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r7.u64 = 3;
      REX_STORE_U64(ctx.r1.u32 + 80, ctx.r8.u64);
      ctx.fpscr.disableFlushMode();
      ctx.f0.u64 = ctx.r8.u64;
      const auto number = fable2_ui_push_script_callback_reference(base, ctx.r6.u32, ctx.r29.s32);
      ctx.f13.f64 = number.exact;
      ctx.f12.f64 = number.rounded;
      ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
      StoreWidgetCallbackReference(ctx.r30.u64, 0, 0x82BC7948);
    }
    Leave(__restgprlr_29, 128);
  }

  void StoreWidgetCallbackReference(uint64_t table, uint64_t reference, uint32_t resume) const {
    ctx.r4.u64 = table;
    ctx.r5.u64 = reference;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndStoreIndexedValue_82BC5F48, resume);
  }

  void SetWidgetCallback() const {
    Enter(__savegprlr_22, 0x82BB9608, 224);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = kScriptConstants;
    ctx.r9.s64 = kScriptConstants;
    ctx.r22.u64 = ctx.r4.u64;
    ctx.r26.u64 = 2;
    const auto first = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 0);
    ctx.r11.u64 = first.position;
    ctx.r30.s64 = kNoValue;
    ctx.r8.u64 = first.top;
    ctx.r29.s64 = kScriptConstants + 1744;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
    bool typed = false;
    if (ctx.cr6.lt) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 2, ctx.xer);
        typed = ctx.cr6.eq;
      }
    }
    if (!typed) RaiseWidgetArgumentError(1, ctx.r29.u32 + 8, 0x82BB965C);

    const auto checkpoint = fable2_ui_script_lookup_checkpoint(base, ctx.r31.u32);
    ctx.r11.u64 = checkpoint.base;
    ctx.r24.u64 = 0;
    ctx.r10.u64 = checkpoint.top;
    ctx.r28.u64 = ctx.r24.u64;
    ctx.r9.u64 = checkpoint.difference;
    ctx.r8.u64 = ctx.r9.u32 & ~7u;
    ctx.cr6.compare<int32_t>(ctx.r8.s32, 24, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r11.u64 + 8;
      ctx.r26.u64 = 3;
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r10.u32, ctx.xer);
      if (!ctx.cr6.lt) ctx.r4.u64 = ctx.r30.u64;
      ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r4.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
      bool has_name = ctx.cr6.eq;
      if (!has_name) {
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BB96A4);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        has_name = !ctx.cr6.eq;
        if (has_name) {
          CheckWidgetCollector(0x82BB96D0);
          const auto current = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 1);
          ctx.r11.u64 = current.position - 8;
          ctx.r10.u64 = current.top;
          ctx.r4.u64 = current.position;
          ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r10.u32, ctx.xer);
          if (!ctx.cr6.lt) ctx.r4.u64 = ctx.r30.u64;
        }
      }
      if (has_name) {
        SetWidgetNameAddress(ctx.r28);
        has_name = !ctx.cr0.eq;
      } else {
        ctx.r28.u64 = ctx.r24.u64;
      }
      if (!has_name) RaiseWidgetArgumentError(2, ctx.r29.u32 + 16, 0x82BB9704);
    }

    ctx.r4.u64 = ctx.r26.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BB9710);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r30.u32, ctx.xer);
    bool callable = !ctx.cr6.eq;
    if (callable) {
      ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 6, ctx.xer);
      callable = ctx.cr6.eq;
    }
    if (!callable) RaiseWidgetArgumentError(ctx.r26.u64, ctx.r29.u32 + 24, 0x82BB9734);

    CallWidgetTypedField(1, 0x82BB9740);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r4.u64 = 5;
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 92);
    Call(ElementAccess_821E1498, 0x82BB9754);
    PushWidgetCallbackSlot(ctx.r3.u64, -1);
    Call(GetTypedField_822AF338, 0x82BB9784);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r6.s64 = kBridgeMessages;
    ctx.r5.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    ctx.r4.s64 = kBridgeMessages;
    ctx.r30.s64 = kBridgeMessages - 8728;
    ctx.r27.s64 = kBridgeMessages - 8612;
    ctx.r29.u64 = ctx.r3.u64;
    Call(GetSingleton_82BA8718, 0x82BB97A8);
    ctx.r4.u64 = 24;
    ctx.r5.u64 = ctx.r27.u64;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r7.u64 = 525;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BB97BC);

    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    REX_STORE_U32(ctx.r1.u32 + 112, ctx.r30.u32);
    REX_STORE_U32(ctx.r30.u32 + 4, ctx.r25.u32);
    REX_STORE_U32(ctx.r30.u32 + 16, ctx.r31.u32);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r28.u64;
      Call(HashCstring_82188CF0, 0x82BB97DC);
      ctx.r11.u64 = ctx.r3.u32 & 0x7ffffff;
      REX_STORE_U32(ctx.r30.u32 + 12, ctx.r11.u32);
    } else {
      REX_STORE_U32(ctx.r30.u32 + 12, ctx.r24.u32);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndInsertAndProcess3_82BB9C50, 0x82BB97F4);
    REX_STORE_U32(ctx.r30.u32 + 8, ctx.r3.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB9800);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndInsertAndProcess2_82BB9B60, 0x82BB9810);
    ctx.r11.u64 = ctx.r3.u8;
    ctx.r23.u64 = 1;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ReadWidgetCallbackOptions(kWidgetCallbacks)) {
      ctx.r24.u64 = 2;
      ReleaseWidgetCallbackWithError(kWidgetCallbacks, ctx.r24.u32, ctx.r22.u32, ctx.r25.u64);
    } else {
      ctx.r6.u64 = ctx.r26.u64;
      FindExistingWidgetCallback(0x82BB98C8);
      ctx.cr6.compare<int32_t>(ctx.r22.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
        if (ctx.cr6.lt) {
          AddWidgetCallback();
        } else {
          ReplaceWidgetCallback();
        }
      } else {
        ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
        if (ctx.cr6.lt) {
          ctx.r24.u64 = 3;
          ReleaseWidgetCallbackWithError(kWidgetCallbacks, ctx.r24.u32, ctx.r22.u32, ctx.r25.u64);
        } else {
          RemoveWidgetCallback();
        }
      }
    }
    PushWidgetCallbackStatus(ctx.r24.u32, ctx.r23.u32);
    Leave(__restgprlr_22, 224);
  }

  void PushWidgetCallbackSlot(uint64_t source, int64_t index) const {
    ctx.r11.u64 = source;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.s64 = index;
    ctx.r3.u64 = ctx.r31.u64;
    const auto value = fable2_ui_copy_script_value(base, ctx.r10.u32, ctx.r11.u32);
    ctx.r9.u64 = value.payload;
    ctx.r8.u64 = value.kind;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r7.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
  }

  void AddWidgetCallback() const {
    LoadWidgetEventElement(-10000, 6, 0x82BB98EC);
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BB98F8);
    PushWidgetCallbackSlot(ctx.r3.u64, -2);
    Call(ProcessAndCheckAndProcess2_82BC77F0, 0x82BB9928);
    REX_STORE_U32(ctx.r30.u32, ctx.r3.u32);
    ctx.r6.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r3.u64 = ctx.r28.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 32);
    CallWidgetVirtual(ctx.r5.u32, 0x82BB9940);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r4.s64 = kWidgetJumpPage;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r5.s64 = kWidgetJumpPage - 29712;
    ctx.r4.u64 = ctx.r25.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 60);
    CallWidgetVirtual(ctx.r10.u32, 0x82BB9960);
    AppendWidgetCallback(0x82BB996C);
  }

  void ReplaceWidgetCallback() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 32);
    ctx.r10.u64 = ctx.r27.u32 << 2;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r3.u64 = ctx.r28.u64;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 32);
    CallWidgetVirtual(ctx.r8.u32, 0x82BB9990);
    ChangeWidgetCallback(64, 0x82BB99B0);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r3.u64 = ctx.r28.u64;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 32);
    CallWidgetVirtual(ctx.r8.u32, 0x82BB99C4);
    ChangeWidgetCallback(60, 0x82BB99E4);
  }

  void ChangeWidgetCallback(uint32_t slot, uint32_t resume) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r7.s64 = kWidgetJumpPage;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r5.s64 = kWidgetJumpPage - 29712;
    ctx.r4.u64 = ctx.r25.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + slot);
    CallWidgetVirtual(ctx.r10.u32, resume);
  }

  void RemoveWidgetCallback() const {
    ctx.r10.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r26.u64 = ctx.r27.u32 << 2;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 32);
    ctx.r3.u64 = ctx.r28.u64;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 32);
    ctx.r28.u64 = REX_LOAD_U32(ctx.r26.u32 + ctx.r11.u32);
    CallWidgetVirtual(ctx.r9.u32, 0x82BB9A10);
    ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r8.s64 = kWidgetJumpPage;
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r5.s64 = kWidgetJumpPage - 29712;
    ctx.r4.u64 = ctx.r25.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 64);
    CallWidgetVirtual(ctx.r11.u32, 0x82BB9A30);

    const auto shift = fable2_ui_widget_callback_shift(base, ctx.r29.u32, ctx.r27.u64, ctx.r26.u32);
    ctx.r10.u64 = shift.remaining;
    ctx.r11.u64 = shift.table;
    ctx.r3.u64 = shift.destination;
    ctx.r9.u64 = shift.remaining - 1;
    ctx.r4.u64 = shift.source;
    ctx.r5.u64 = shift.bytes;
    Call(MemMove_SdkRuntime_82CAA2E0, 0x82BB9A50);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 40);
    ctx.r8.u64 = ctx.r11.u64 - 1;
    REX_STORE_U32(ctx.r29.u32 + 40, ctx.r8.u32);
    LoadWidgetEventElement(-10000, 6, 0x82BB9A6C);
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r28.u32);
    Call(sub_82BC78C0, 0x82BB9A7C);
    FreeWidgetCallback(ctx.r28.u64, 0x82BB9A80, 0x82BB9A8C);
    FreeWidgetCallback(ctx.r30.u64, 0x82BB9A90, 0x82BB9A9C);
  }

  void CheckWidgetCollector(uint32_t resume) const {
    CheckWidgetCollector(resume, ctx.r31.u64);
  }

  void CheckWidgetCollector(uint32_t resume, uint64_t state) const {
    const auto gc = fable2_ui_script_collector(base, static_cast<uint32_t>(state));
    ctx.r11.u64 = gc.global_state;
    ctx.r10.u64 = gc.current;
    ctx.r9.u64 = gc.threshold;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = state;
      Call(ProcessLoopDispatch_8227B8B8, resume);
    }
  }

  void SetWidgetNameAddress(PPCRegister& destination) const {
    const auto name = fable2_ui_widget_argument_name(base, ctx.r4.u32);
    ctx.r11.u64 = name.object;
    destination.u64 = name.characters;
    ctx.xer.ca = name.carry;
    ctx.cr0.compare<int32_t>(destination.s32, 0, ctx.xer);
  }

  void RaiseWidgetArgumentError(uint64_t argument, uint32_t error, uint32_t resume) const {
    ctx.r4.u64 = argument;
    ctx.r5.u64 = REX_LOAD_U32(error);
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC68F0, resume);
  }

  void RequireWidgetArgument(uint32_t argument, uint32_t tag, uint32_t sentinel,
                             uint32_t error, uint32_t resume) const {
    const auto slot = fable2_ui_widget_argument_slot(base, ctx.r31.u32, argument - 1);
    ctx.r11.u64 = slot.position;
    ctx.r10.u64 = slot.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, sentinel, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, tag, ctx.xer);
        if (ctx.cr6.eq) return;
      }
    }
    RaiseWidgetArgumentError(argument, error, resume);
  }

  void CallWidgetTypedField(int64_t argument, uint32_t resume) const {
    ctx.r4.s64 = argument;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetTypedField_822AF338, resume);
  }

  void GetWidgetCallbackErrorTable(uint32_t resume) const {
    ctx.r11.s64 = kBridgeMessages;
    ctx.r4.s64 = -10002;
    ctx.r5.s64 = kBridgeMessages - 10936;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndHashString2_821E1408, resume);
  }

  void ResolveWidgetCallbackError(uint32_t resume) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r11.u64 - 16;
    Call(IncrementAndCheckThreshold_8219EE00, resume);
  }

  void SetNamedWidgetVirtualArguments(uint64_t target) const {
    ctx.r5.u64 = ctx.r24.u64;
    ctx.r6.s64 = kWidgetJumpPage - 30128;
    ctx.r4.u64 = target;
    ctx.r3.u64 = ctx.r28.u64;
  }

  void CallWidgetVirtual(uint32_t address, uint32_t resume) const {
    ctx.ctr.u64 = address;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(address);
  }

  void AppendWidgetCallback(uint32_t resume) const {
    ctx.r4.u64 = ctx.r1.u64 + 112;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndComputeAndProcess29_82BBA130, resume);
  }

  void FreeWidgetCallback(uint64_t descriptor, uint32_t lookup, uint32_t release) const {
    Call(GetSingleton_82BA8718, lookup);
    ctx.r4.u64 = descriptor;
    ctx.r5.u64 = 24;
    Call(ProcessIndexedRegion_82BA9068, release);
  }

  bool ReadWidgetCallbackOptions(const WidgetCallbackCalls& route) const {
    if (ctx.cr6.eq) {
      fable2_ui_widget_write_callback_options(base, ctx.r30.u32, 0, false);
      return true;
    }

    ctx.r11.s64 = kNamedLookupPage;
    ctx.r10.s64 = -2113929216;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.s64 = kPrimaryLookupKey;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 - 10068);
    Call(InsertHashEntry_8219CDA8, route.find_options);
    ctx.r4.s64 = -10002;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchValue_82BC5C88, route.read_options);
    ctx.r9.s64 = kNamedLookupPage;
    ctx.r8.s64 = kBridgeMessages;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.s64 = kBridgeMessages - 11572;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r9.u32 - 10064);
    Call(InsertHashEntry_8219CDA8, route.find_index);
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchValue_82BC5C88, route.read_index);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = ctx.r11.u64 - 8;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r11.u32 - 4);
    ctx.cr6.compare<int32_t>(ctx.r7.s32, 3, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r1.u64 + 120;
      Call(ProcessAndCheckAndProcess3_82BCBD48, route.convert_index);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (ctx.cr6.eq) return false;
    }
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndReadConvertedValue_82BC59D0, route.read_integer);
    fable2_ui_widget_write_callback_options(base, ctx.r30.u32, ctx.r3.u16, true);
    return true;
  }

  void FindExistingWidgetCallback(uint32_t resume) const {
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndGrowAndProcess2_82BB8F50, resume);
    ctx.r27.u64 = ctx.r3.u64;
  }

  void ReleaseWidgetCallbackWithError(const WidgetCallbackCalls& route, uint32_t status,
                                      uint32_t mode, uint64_t context) const {
    FreeWidgetCallback(ctx.r30.u64, route.error_pool, route.error_free);
    GetWidgetCallbackErrorTable(route.error_table);
    ctx.cr6.compare<int32_t>(status, 2, ctx.xer);
    const bool conversion = ctx.cr6.eq;
    if (!conversion) ctx.cr6.compare<int32_t>(status, 3, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kWidgetDiagnosticsPage;
      ctx.r10.u64 = mode << 2;
      ctx.r9.s64 = kWidgetDiagnosticsPage + 18848;
      ctx.r8.s64 = kBridgeMessages;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.s64 = kBridgeMessages + (conversion ? route.error_type : route.error_missing);
      if (!conversion) ctx.r6.u64 = context;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
      Call(ProcessAndProcessAndProcess342_82BC5C08, conversion ? route.error_type_resume : route.error_missing_resume);
    }
    ResolveWidgetCallbackError(route.error_finish);
  }

  void PushWidgetCallbackStatus(uint32_t status, uint32_t tag) const {
    const auto result = fable2_ui_widget_push_callback_status(base, ctx.r31.u32, status, tag);
    ctx.r11.u64 = result.top;
    ctx.r10.u64 = result.leading_zeros;
    ctx.r9.u64 = result.accepted;
    ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
  }

  void DispatchWidgetRawEvent() const {
    Enter(__savegprlr_24, 0x82BB8BF8, 160);
    ctx.r30.u64 = ctx.r6.u64;
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r25.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r3.u64;
    REX_STORE_U32(ctx.r1.u32 + 188, ctx.r27.u32);
    REX_STORE_U32(ctx.r1.u32 + 196, ctx.r25.u32);
    const auto event = fable2_ui_widget_event_flags(base, ctx.r30.u32);
    ctx.r11.u64 = event.descriptor;
    ctx.r10.u64 = event.flags;
    ctx.r9.u64 = event.family;
    ctx.r8.u64 = event.active;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      Leave(__restgprlr_24, 160);
      return;
    }

    const auto filter = fable2_ui_widget_raw_filter(base, ctx.r30.u32, ctx.r28.u32);
    ctx.r11.u64 = filter.expected;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = filter.packed_value;
      ctx.r9.u64 = filter.actual;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        Leave(__restgprlr_24, 160);
        return;
      }
    }

    ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
    ctx.r11.s64 = -2101673984;
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.s64 = -2101673984 + 10704;
    ctx.r29.u64 = 0;
    const auto checkpoint = fable2_ui_script_lookup_checkpoint(base, ctx.r31.u32);
    ctx.r10.u64 = checkpoint.base;
    ctx.r9.u64 = checkpoint.top;
    ctx.r8.u64 = checkpoint.difference;
    ctx.xer.ca = checkpoint.carry;
    ctx.r24.s64 = checkpoint.depth;
    Call(ProcessApply_8227B7E0, 0x82BB8C74);

    LoadWidgetEventElement(-10000, 2, 0x82BB8C84);
    LoadWidgetEventElement(-10000, 6, 0x82BB8C94);
    LoadWidgetEventElement(-1, REX_LOAD_U32(ctx.r30.u32), 0x82BB8CA4);
    ctx.r7.u64 = REX_LOAD_U16(ctx.r30.u32 + 20);
    ctx.r26.u64 = 1;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kNamedLookupPage;
      ctx.r10.s64 = -2113929216;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.s64 = kPrimaryLookupKey;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 - 10068);
      Call(InsertHashEntry_8219CDA8, 0x82BB8CCC);
      ctx.r9.u64 = REX_LOAD_U16(ctx.r30.u32 + 22);
      ctx.r29.u64 = ctx.r24.u64 + 2;
      LoadWidgetEventElement(ctx.r29.u64, ctx.r9.s16, 0x82BB8CE4);
      ctx.r4.s64 = -10002;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndDispatchIndexedValue_822A5E98, 0x82BB8CF0);
      ctx.r8.u64 = REX_LOAD_U16(ctx.r30.u32 + 22);
      LoadWidgetEventElement(ctx.r29.u64, ctx.r8.s16, 0x82BB8D04);
      ctx.r29.u64 = ctx.r26.u64;
    }

    const auto widget = fable2_ui_push_widget_event_value(base, ctx.r31.u32, ctx.r30.u32 + 4);
    ctx.r9.u64 = 2;
    ctx.r8.u64 = widget.value;
    ctx.r10.u64 = 3;
    ctx.r11.u64 = widget.next;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r5.u64 = ctx.r7.u32 >> 5;
    REX_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r5.u64;
    const auto key = fable2_ui_widget_raw_integer(ctx.f0.s64);
    ctx.f13.f64 = key.number;
    ctx.f12.f64 = key.rounded;
    REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
    REX_STORE_U32(ctx.r11.u32, std::bit_cast<uint32_t>(static_cast<float>(ctx.f12.f64)));
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.r8.u64 = uint64_t{(ctx.r4.u32 >> 2) & 7} - 1;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 5, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = -2093940736;
      ctx.r10.s64 = kBridgeMessages;
      ctx.r3.u64 = 2;
      ctx.r4.s64 = kBridgeMessages - 8852;
      ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
      ctx.ctr.u64 = ctx.r9.u64;
      ctx.lr = 0x82BB8F48;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
      Leave(__restgprlr_24, 160);
      return;
    }

    ctx.r12.s64 = -2101608448 - 29308;
    ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + 4 * ctx.r8.u32);
    ctx.ctr.u64 = ctx.r0.u64;
    switch (ctx.r8.u32) {
      case 0:
      case 1:
        PushWidgetRawIntegers();
        break;
      case 2:
        PushWidgetRawFloats();
        break;
      case 3:
        PushWidgetRawBooleans();
        break;
      case 4:
        PushWidgetRawStrings();
        break;
      case 5:
        fable2_ui_write_script_value(base, ctx.r11.u32, ctx.r27.u32, ctx.r9.u32);
        ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
        fable2_ui_write_script_value(base, ctx.r11.u32, ctx.r25.u32, ctx.r9.u32);
        ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
        break;
    }
    ctx.r6.u64 = ctx.r24.u64 + 1;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r29.u64 + 4;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_821931E8, 0x82BB8F18);
    ctx.r4.u64 = ctx.r24.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowAndZeroBuffer_82BC55B8, 0x82BB8F24);
    Leave(__restgprlr_24, 160);
  }

  void PushWidgetRawIntegers() const {
    ctx.r9.s64 = ctx.r25.s32;
    REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
    ctx.r8.s64 = ctx.r27.s32;
    REX_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r9.u64;
    REX_STORE_U64(ctx.r1.u32 + 80, ctx.r8.u64);
    ctx.f13.u64 = ctx.r8.u64;
    const auto right = fable2_ui_widget_raw_integer(ctx.f0.s64);
    const auto left = fable2_ui_widget_raw_integer(ctx.f13.s64);
    ctx.f10.f64 = right.number;
    ctx.f12.f64 = left.number;
    ctx.f9.f64 = right.rounded;
    ctx.f11.f64 = left.rounded;
    REX_STORE_U32(ctx.r11.u32, std::bit_cast<uint32_t>(static_cast<float>(ctx.f11.f64)));
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    fable2_ui_write_script_value(base, ctx.r11.u32,
                                std::bit_cast<uint32_t>(static_cast<float>(ctx.f9.f64)), ctx.r10.u32);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r7.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
  }

  void PushWidgetRawFloats() const {
    ctx.fpscr.disableFlushMode();
    const uint32_t left = REX_LOAD_U32(ctx.r1.u32 + 188);
    ctx.f0.f64 = fable2_ui_expand_float(left);
    REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
    REX_STORE_U32(ctx.r11.u32, left);
    const uint32_t right = REX_LOAD_U32(ctx.r1.u32 + 196);
    ctx.f13.f64 = fable2_ui_expand_float(right);
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    fable2_ui_write_script_value(base, ctx.r11.u32, right, ctx.r10.u32);
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
  }

  void PushWidgetRawBooleans() const {
    REX_STORE_U32(ctx.r11.u32 + 4, ctx.r26.u32);
    const auto booleans = fable2_ui_widget_raw_booleans(ctx.r27.u32, ctx.r25.u32);
    ctx.r10.u64 = booleans.left_leading_zeros;
    ctx.r9.u64 = booleans.right_leading_zeros;
    ctx.r8.u64 = 1 - booleans.left_value;
    ctx.r7.u64 = 1 - booleans.right_value;
    ctx.r6.u64 = booleans.left_value;
    ctx.r5.u64 = booleans.right_value;
    REX_STORE_U32(ctx.r11.u32, ctx.r6.u32);
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    fable2_ui_write_script_value(base, ctx.r11.u32, ctx.r5.u32, ctx.r26.u32);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
  }

  void PushWidgetRawStrings() const {
    ctx.r4.u64 = REX_LOAD_U32(ctx.r27.u32);
    ctx.r11.s64 = -2113929216;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    ctx.r30.s64 = -2113929216 + 3224;
    if (ctx.cr6.eq) ctx.r4.u64 = ctx.r30.u64;
    ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r4.u32);
    ctx.r10.u64 = 0;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r11.u32;
    Call(InsertHashEntry_8219CDA8, 0x82BB8E9C);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r11.u64 = ctx.r30.u64;
    ctx.r10.u64 = uint64_t{fable2_ui_measure_pool_string(base, ctx.r11.u32)} + 1;
    ctx.r9.u64 = 0;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ctx.r4.u64 = ctx.r11.u64;
    ctx.r11.u64 = ctx.r10.u64 - 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r11.u32;
    Call(InsertHashEntry_8219CDA8, 0x82BB8ED8);
  }

  void DispatchWidgetEvent() const {
    Enter(__savegprlr_27, 0x82BB8A58, 144);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    const auto event = fable2_ui_widget_event_flags(base, ctx.r30.u32);
    ctx.r11.u64 = event.descriptor;
    ctx.r10.u64 = event.flags;
    ctx.r9.u64 = event.family;
    ctx.r8.u64 = event.active;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      Leave(__restgprlr_27, 144);
      return;
    }

    ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
    ctx.r11.s64 = -2101673984;
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.s64 = -2101673984 + 10704;
    ctx.r27.u64 = 0;
    const auto checkpoint = fable2_ui_script_lookup_checkpoint(base, ctx.r31.u32);
    ctx.r10.u64 = checkpoint.base;
    ctx.r9.u64 = checkpoint.top;
    ctx.r8.u64 = checkpoint.difference;
    ctx.xer.ca = checkpoint.carry;
    ctx.r28.s64 = checkpoint.depth;
    Call(ProcessApply_8227B7E0, 0x82BB8AA8);

    LoadWidgetEventElement(-10000, 2, 0x82BB8AB8);
    LoadWidgetEventElement(-10000, 6, 0x82BB8AC8);
    LoadWidgetEventElement(-1, REX_LOAD_U32(ctx.r30.u32), 0x82BB8AD8);
    ctx.r7.u64 = REX_LOAD_U16(ctx.r30.u32 + 20);
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kNamedLookupPage;
      ctx.r10.s64 = -2113929216;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.s64 = kPrimaryLookupKey;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 - 10068);
      Call(InsertHashEntry_8219CDA8, 0x82BB8AFC);
      ctx.r9.u64 = REX_LOAD_U16(ctx.r30.u32 + 22);
      ctx.r27.u64 = ctx.r28.u64 + 2;
      LoadWidgetEventElement(ctx.r27.u64, ctx.r9.s16, 0x82BB8B14);
      ctx.r4.s64 = -10002;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndDispatchIndexedValue_822A5E98, 0x82BB8B20);
      ctx.r8.u64 = REX_LOAD_U16(ctx.r30.u32 + 22);
      LoadWidgetEventElement(ctx.r27.u64, ctx.r8.s16, 0x82BB8B34);
      ctx.r27.u64 = 1;
    }

    const auto input = fable2_ui_push_widget_event_value(base, ctx.r31.u32, ctx.r29.u32);
    ctx.r11.u64 = input.top;
    ctx.r10.u64 = 2;
    ctx.r9.u64 = input.value;
    ctx.r5.u64 = ctx.r29.u64 + 8;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r8.u64 = input.next;
    ctx.r4.u64 = REX_LOAD_U8(ctx.r29.u32 + 16);
    Call(ProcessAndProcessAndProcess1956_82BB9D30, 0x82BB8B68);
    ctx.r11.u64 = ctx.r3.u64 + ctx.r27.u64;
    ctx.r5.u64 = ctx.r29.u64 + 12;
    ctx.r4.u64 = REX_LOAD_U8(ctx.r29.u32 + 17);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r30.u64 = ctx.r11.u64 + 1;
    Call(ProcessAndProcessAndProcess1956_82BB9D30, 0x82BB8B80);
    ctx.xer.ca = ctx.r28.u32 == UINT32_MAX;
    ctx.r4.u64 = ctx.r28.u64 + 1;
    ctx.cr0.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
    ctx.r5.u64 = ctx.r3.u64 + ctx.r30.u64;
    if (!ctx.cr0.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(GetIndexedPointer_82BC5448, 0x82BB8B9C);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
      ctx.r7.u64 = ctx.r3.u64 - ctx.r11.u64;
    } else {
      ctx.r7.u64 = 0;
    }

    const auto call = fable2_ui_widget_event_call(base, ctx.r31.u32, ctx.r5.u64, ctx.r1.u32 + 80);
    ctx.r11.u64 = call.first;
    ctx.r10.u64 = call.top;
    ctx.r9.u64 = 0;
    ctx.r8.u64 = call.anchor;
    ctx.r4.s64 = -2101608448 + 24864;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r6.u64 = call.anchor_offset;
    Call(ProcessAndGuardedDispatch_822C05F8, 0x82BB8BDC);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowAndZeroBuffer_82BC55B8, 0x82BB8BE8);
    Leave(__restgprlr_27, 144);
  }

  void LoadWidgetEventElement(uint64_t slot, uint64_t index, uint32_t resume) const {
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = slot;
    ctx.r5.u64 = index;
    Call(ProcessAndStoreElement2_821E1548, resume);
  }

  void RegisterWidgetFields(uint32_t entry) const {
    const auto registration = fable2_ui_widget_registration(entry);
    Enter(__savegprlr_29, entry + 8, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = kBridgeMessages;
    ctx.r4.s64 = kBridgeMessages + registration.scope_name;
    const auto checkpoint = fable2_ui_script_lookup_checkpoint(base, ctx.r31.u32);
    ctx.r11.u64 = checkpoint.base;
    ctx.r9.u64 = checkpoint.top;
    ctx.r8.u64 = checkpoint.difference;
    ctx.xer.ca = checkpoint.carry;
    ctx.r29.s64 = checkpoint.depth;
    Call(ProcessAndHashAndAppend_82BC6C30, entry + 0x2c);

    ctx.r7.s64 = kBridgeMessages;
    ctx.r30.s64 = kBridgeMessages + registration.methods;
    for (;;) {
      const auto method = fable2_ui_widget_method_registration(base, ctx.r30.u32);
      ctx.r11.u64 = method.name;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (ctx.cr6.eq) break;
      ctx.r5.u64 = 0;
      ctx.r4.u64 = method.value;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessApply_8227B7E0, entry + 0x50);
      ctx.r4.s64 = -2;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32);
      Call(ComputeStringHash_82BC5EB0, entry + 0x60);
      ctx.r30.u64 += 8;
    }

    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowAndZeroBuffer_82BC55B8, entry + 0x7c);

    const int64_t callback_page = registration.callback_page;
    WidgetFieldRegistration field;
    uint32_t dispatch_resume = entry + 0xd0;
    for (uint32_t index = 0; fable2_ui_widget_field_registration(entry, index, &field); ++index) {
      const bool first = index == 0;
      if (first) {
        ctx.r11.s64 = field.name_page;
      } else {
        DropWidgetFieldPair(field.name_page);
      }
      ctx.r5.u64 = field.index;
      ctx.r4.s64 = field.name_page + field.name_offset;
      const uint32_t preamble = first ? 0 : 8;
      Call(InsertHashEntry_8219CDA8, dispatch_resume - 0x44 + preamble);

      if (first) {
        ctx.r10.s64 = callback_page;
      } else {
        ctx.r8.s64 = callback_page;
      }
      ctx.r5.u64 = 0;
      ctx.r4.s64 = callback_page + field.value_offset;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessApply_8227B7E0, dispatch_resume - 0x30 + preamble);

      if (first) ctx.r30.s64 = kNoValue;
      const auto pair = fable2_ui_widget_field_pair(base, ctx.r31.u32);
      ctx.r11.u64 = pair.top;
      ctx.r10.u64 = pair.base;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
      if (!ctx.cr6.lt) ctx.r10.u64 = ctx.r30.u64;
      ctx.r6.u64 = pair.last;
      ctx.r5.u64 = pair.first;
      ctx.r4.u64 = ctx.r10.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessDispatchLoop_8229A518, dispatch_resume);
      dispatch_resume += 0x5c;
    }

    DropWidgetFieldPair(kBridgeMessages);
    ctx.r8.s64 = registration.finish_page;
    ctx.r5.s64 = kBridgeMessages + registration.finish_scope;
    ctx.r4.s64 = registration.finish_page + registration.finish_class;
    ctx.r6.u64 = 0;
    Call(ProcessAndCountAndProcess_82BC7060, dispatch_resume - 0x34);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowAndZeroBuffer_82BC55B8, dispatch_resume - 0x28);
    Leave(__restgprlr_29, 112);
  }

  void DropWidgetFieldPair(int64_t page) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r10.s64 = page;
    ctx.r9.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -16);
    ctx.r3.u64 = ctx.r31.u64;
  }

  void ReadWidgetArguments() const {
    Enter(__savegprlr_22, 0x82BB8798, 208);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.s64 = kNoValue;
    const auto checkpoint = fable2_ui_script_lookup_checkpoint(base, ctx.r31.u32);
    ctx.r10.u64 = checkpoint.top;
    ctx.r11.u64 = checkpoint.base;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    ctx.xer.ca = checkpoint.carry;
    ctx.r28.s64 = checkpoint.depth;
    if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r29.u64;
    ctx.r9.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
    ctx.r10.s64 = kScriptConstants;
    ctx.r23.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 4, ctx.xer);
    ctx.r30.s64 = kScriptConstants + 1744;

    bool has_name = ctx.cr6.eq;
    if (!has_name) {
      ctx.r4.u64 = ctx.r11.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BB87E8);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      has_name = !ctx.cr6.eq;
      if (has_name) {
        const auto gc = fable2_ui_script_collector(base, ctx.r31.u32);
        ctx.r11.u64 = gc.global_state;
        ctx.r10.u64 = gc.current;
        ctx.r9.u64 = gc.threshold;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
        if (!ctx.cr6.lt) {
          ctx.r3.u64 = ctx.r31.u64;
          Call(ProcessLoopDispatch_8227B8B8, 0x82BB8814);
        }
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
        if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r29.u64;
      }
    }
    if (has_name) {
      const auto name = fable2_ui_widget_argument_name(base, ctx.r11.u32);
      ctx.r11.u64 = name.object;
      ctx.r24.u64 = name.characters;
      ctx.xer.ca = name.carry;
      ctx.cr0.compare<int32_t>(ctx.r24.s32, 0, ctx.xer);
      has_name = !ctx.cr0.eq;
    } else {
      ctx.r24.u64 = ctx.r23.u64;
    }
    if (!has_name) {
      ctx.r4.u64 = 1;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC68F0, 0x82BB8844);
    }

    const auto second = fable2_ui_widget_argument_slot(base, ctx.r31.u32, 1);
    ctx.r11.u64 = second.position;
    ctx.r10.u64 = second.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    bool typed = false;
    if (ctx.cr6.lt) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r29.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 2, ctx.xer);
        typed = ctx.cr6.eq;
      }
    }
    if (!typed) {
      ctx.r4.u64 = 2;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC68F0, 0x82BB887C);
    }

    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetTypedField_822AF338, 0x82BB8888);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r23.u64;
    ctx.r30.u64 = ctx.r23.u64;
    const auto exports = fable2_ui_widget_optional_arguments(ctx.r28.s32);
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 3, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r28.s32, 4, ctx.xer);
    if (exports != 0) {
      ctx.r5.u64 = ctx.r1.u64 + 112;
      ctx.r4.u64 = 3;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BB9F40, exports == 1 ? 0x82BB88AC : 0x82BB88CC);
      ctx.r29.u64 = ctx.r3.u64;
      if (exports == 2) {
        ctx.r5.u64 = ctx.r1.u64 + 116;
        ctx.r4.u64 = 4;
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BB9F40, 0x82BB88E0);
        ctx.r30.u64 = ctx.r3.u64;
      }
    }

    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndStoreElement_82BB1E58, 0x82BB88EC);
    ctx.r27.u64 = ctx.r30.u8;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r27.u32, 0, ctx.xer);
    ctx.r26.u64 = ctx.cr6.eq ? ctx.r23.u64 : ctx.r1.u64 + 116;
    ctx.r28.u64 = ctx.r29.u8;
    ctx.r29.u64 = ctx.r23.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.r29.u64 = ctx.r1.u64 + 112;
    ctx.r3.u64 = ctx.r24.u64;
    ctx.r22.u64 = REX_LOAD_U32(ctx.r30.u32);
    Call(HashCstring_82188CF0, 0x82BB8924);
    ctx.r4.u64 = ctx.r3.u32 & 0x7fffffff;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r22.u32 + 24);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r25.u64;
    ctx.r6.u64 = ctx.r29.u64;
    ctx.r7.u64 = ctx.r26.u64;
    ctx.r8.u64 = ctx.r28.u64;
    ctx.r9.u64 = ctx.r27.u64;
    ctx.ctr.u64 = ctx.r11.u64;
    ctx.lr = 0x82BB894C;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);

    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    const auto restore = fable2_ui_resize_buffer(base, ctx.r31.u32, 0);
    if (restore.wrote_entries) {
      ctx.r9.u64 = static_cast<uint32_t>(restore.latest_step);
      ctx.r8.u64 = restore.latest_target;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
    }
    ctx.r11.u64 = restore.segment_base;
    ctx.r10.s64 = kBridgeMessages;
    ctx.r5.u64 = ctx.r24.u64;
    ctx.r4.s64 = kBridgeMessages - 8868;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BB899C);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess151_82BB1ED0, 0x82BB89A4);
    ctx.r3.u64 = 0;
    Leave(__restgprlr_22, 208);
  }

  void FindWidgetDescriptor() const {
    Enter(__savegprlr_24, 0x82BB8F58, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r4.u64 = 6;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r25.u64 = ctx.r6.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    const auto checkpoint = fable2_ui_script_lookup_checkpoint(base, ctx.r31.u32);
    ctx.r10.u64 = checkpoint.top;
    ctx.r9.u64 = checkpoint.base;
    ctx.r8.u64 = checkpoint.difference;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 + 92);
    ctx.xer.ca = checkpoint.carry;
    ctx.r26.s64 = checkpoint.depth;
    Call(ElementAccess_821E1498, 0x82BB8F8C);
    ctx.r24.s64 = -1;
    ctx.r27.u64 = 0;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    const auto initial = fable2_ui_copy_script_value(base, ctx.r7.u32, ctx.r3.u32);
    ctx.r6.u64 = initial.payload;
    ctx.r5.u64 = initial.kind;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 40);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r28.u64 = 0;
      do {
        const auto match =
            fable2_ui_match_widget_descriptor(base, ctx.r29.u32, ctx.r30.u32, ctx.r28.u32);
        ctx.r11.u64 = match.candidate;
        ctx.r10.u64 = match.candidate_field;
        ctx.r9.u64 = match.input_field;
        if (match.matches) {
          ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
          ctx.r4.s64 = ctx.r26.s64 + 1;
          ctx.r5.u64 = match.value_index;
          ctx.r3.u64 = ctx.r31.u64;
          Call(ProcessAndStoreElement2_821E1548, 0x82BB901C);
          ctx.r5.u64 = ctx.r25.u64;
          ctx.r4.s64 = -1;
          ctx.r3.u64 = ctx.r31.u64;
          Call(CompareIndexedPointers_82BC5940, 0x82BB902C);
          ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
          if (!ctx.cr6.eq) {
            ctx.r24.u64 = ctx.r27.u64;
            break;
          }
        } else if (match.input_is_first_word) {
          std::swap(ctx.r9.u64, ctx.r10.u64);
        }
        ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 40);
        ++ctx.r27.u64;
        ctx.r28.u64 += 4;
        ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r11.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowAndZeroBuffer_82BC55B8, 0x82BB905C);
    ctx.r3.u64 = ctx.r24.u64;
    Leave(__restgprlr_24, 160);
  }

  void PushScriptHash(bool restore_frame, uint32_t hash_resume, uint32_t grow_resume) const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = ctx.r4.u64;
    ctx.r30.u64 = fable2_ui_script_hash_target(base, ctx.r31.u32, restore_frame);
    ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r4.u32);
    ctx.r10.u64 = 0;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r11.u32;
    Call(ComputeHash_8227BA30, hash_resume);
    ctx.r10.u64 = 4;
    const auto margin = fable2_ui_store_script_hash(base, ctx.r31.u32, ctx.r30.u32, ctx.r3.u32);
    ctx.r9.u64 = margin.limit;
    ctx.r8.u64 = margin.top;
    ctx.r7.u64 = margin.bytes;
    ctx.cr6.compare<int32_t>(ctx.r7.s32, 8, ctx.xer);
    if (!ctx.cr6.gt) {
      const auto growth = fable2_ui_script_hash_growth(base, ctx.r31.u32);
      ctx.r11.u64 = growth.capacity;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 1, ctx.xer);
      ctx.r4.u64 = growth.request;
      Call(ProcessAndDispatchAndProcess5_82BCCD58, grow_resume);
    }
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    if (restore_frame) {
      ctx.r3.u64 = 2;
    }
    LeaveInline(112, true);
  }

  void EnsureHashedScriptSlot() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r3.u64 = ctx.r30.u64;
    Call(ComputeHash_8227BA30, 0x82BCDBCC);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
    Call(ProcessAndLookupAndDispatch_82BCA5F8, 0x82BCDBE4);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    const auto tag = fable2_ui_init_script_hash_slot(base, ctx.r11.u32);
    ctx.cr6.compare<int32_t>(static_cast<int32_t>(tag), 0, ctx.xer);
    ctx.r10.u64 = tag == 0 ? 1 : tag;
    LeaveInline(112, true);
  }

  void EnsureNamedScriptTable() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r4.s64 = -10000;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r31.u64 = ctx.r3.u64;
    Call(ProcessAndHashString2_821E1408, 0x82BC6C58);
    const auto table = fable2_ui_provision_script_table(base, ctx.r31.u32, kNoValue);
    ctx.r11.u64 = table.position;
    ctx.r10.s64 = kScriptConstants;
    ctx.r9.s64 = kNoValue;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (!table.exists) {
      ctx.r10.u64 = table.tag;
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    }
    if (!table.exists && ctx.cr6.eq) {
      ctx.r5.u64 = 0;
      ctx.r4.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndAppendNode_82BC5CD8, 0x82BC6C98);
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.s64 = -10000;
      ctx.r3.u64 = ctx.r31.u64;
      const auto duplicate = fable2_ui_duplicate_script_table(base, ctx.r31.u32);
      ctx.r10.u64 = duplicate.payload;
      ctx.r9.u64 = duplicate.tag;
      ctx.r8.u64 = duplicate.top;
      ctx.r11.u64 = duplicate.top - 8;
      Call(ComputeStringHash_82BC5EB0, 0x82BC6CC8);
      ctx.r3.u64 = 1;
    } else {
      ctx.r3.u64 = 0;
    }
    LeaveInline(112, true);
  }

  void SetNamedScriptValue() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r10.u64 = 0;
      ctx.r9.u64 = fable2_ui_push_nil_tag(base, ctx.r31.u32);
      ctx.r11.u64 = ctx.r9.u64 - 8;
    } else {
      ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r6.u32);
      ctx.r10.u64 = 0;
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
      ctx.r4.u64 = ctx.r6.u64;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = ctx.r11.u32;
      Call(InsertHashEntry_8219CDA8, 0x82BDB964);
    }
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ComputeStringHash_82BC5EB0, 0x82BDB974);
    LeaveInline(112, true);
  }

  void ReserveSlots() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    const auto space = fable2_ui_script_reserve_slots(base, ctx.r31.u32, ctx.r4.u64);
    ctx.r11.u64 = space.top;
    ctx.r9.u64 = space.used_bytes;
    ctx.xer.ca = space.carry;
    ctx.r10.s64 = ctx.r9.s32 >> 3;
    ctx.r8.u64 = ctx.r10.u64 + ctx.r4.u64;
    ctx.cr6.compare<int32_t>(space.depth_with_request, 2048, ctx.xer);
    if (space.allowed) {
      ctx.r10.u64 = space.limit;
      ctx.r30.u64 = space.requested_bytes;
      ctx.r9.u64 = space.free_bytes;
      ctx.cr6.compare<int32_t>(ctx.r9.s32, ctx.r30.s32, ctx.xer);
      if (space.grow) {
        ctx.r11.u64 = space.capacity;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.cr6.compare<int32_t>(ctx.r4.s32, ctx.r11.s32, ctx.xer);
        ctx.r4.u64 = space.requested_slots;
        Call(ProcessAndDispatchAndProcess5_82BCCD58, 0x82BC5580);
      }
      const auto limit = fable2_ui_script_update_frame_limit(base, ctx.r31.u32, ctx.r30.u32);
      ctx.r10.u64 = limit.frame;
      ctx.r11.u64 = limit.required;
      ctx.r9.u64 = limit.previous;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r11.u32, ctx.xer);
    }
    ctx.r3.u64 = space.allowed;
    LeaveInline(112, true);
  }

  void ShiftSlot(bool remove, uint32_t address) const {
    EnterBare();
    ctx.r5.u64 = ctx.r3.u64;
    Call(GetIndexedPointer_82BC5448, address);
    const auto move = remove ? fable2_ui_script_remove_slot(base, ctx.r5.u32, ctx.r3.u64)
                             : fable2_ui_script_insert_slot(base, ctx.r5.u32, ctx.r3.u64);
    ctx.r11.u64 = move.position;
    ctx.r10.u64 = move.payload;
    if (move.moved || !remove) {
      ctx.r9.u64 = move.tag;
    }
    if (move.moved) {
      ctx.r8.u64 = move.scratch;
    }
    ctx.cr6.compare<uint32_t>(move.compare_left, move.compare_right, ctx.xer);
    LeaveBare();
  }

  void AcceptNumberOrString() const {
    EnterBare();
    Call(GetIndexedPointer_82BC5448, 0x82BC5880);
    const auto predicate = fable2_ui_script_has_number_or_string(base, ctx.r3.u32);
    ctx.r10.s64 = kNoValue;
    if (predicate.tag_read) {
      ctx.r11.u64 = predicate.tested;
      ctx.cr6.compare<int32_t>(predicate.tested, predicate.compare_to, ctx.xer);
    } else {
      ctx.r11.s64 = kScriptConstants;
      ctx.cr6.compare<uint32_t>(predicate.tested, predicate.compare_to, ctx.xer);
    }
    ctx.r3.u64 = predicate.result;
    LeaveBare();
  }

  void Truthiness() const {
    EnterBare();
    Call(GetIndexedPointer_82BC5448, 0x82BC5A40);
    const auto predicate = fable2_ui_script_truthiness(base, ctx.r3.u32);
    ctx.r11.u64 = predicate.tested;
    ctx.cr6.compare<int32_t>(predicate.tested, predicate.compare_to, ctx.xer);
    ctx.r3.u64 = predicate.result;
    LeaveBare();
  }

  void CompareSlots(bool dispatch_tag, uint32_t first, uint32_t second, uint32_t compare) const {
    EnterInline(112, true);
    auto& state = dispatch_tag ? ctx.r31 : ctx.r30;
    auto& left = dispatch_tag ? ctx.r30 : ctx.r31;
    auto& right = dispatch_tag ? ctx.r5 : ctx.r4;
    if (dispatch_tag) {
      ctx.r4.s64 = -1;
    }
    state.u64 = ctx.r3.u64;
    Call(GetIndexedPointer_82BC5448, first);
    left.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r5.u64;
    ctx.r3.u64 = state.u64;
    Call(GetIndexedPointer_82BC5448, second);
    right.u64 = ctx.r3.u64;
    ctx.r11.s64 = kNoValue;
    ctx.cr6.compare<uint32_t>(left.u32, ctx.r11.u32, ctx.xer);
    bool valid = !ctx.cr6.eq;
    if (valid) {
      ctx.cr6.compare<uint32_t>(right.u32, ctx.r11.u32, ctx.xer);
      valid = !ctx.cr6.eq;
    }
    if (valid && dispatch_tag) {
      ctx.r11.u64 = fable2_ui_script_value_tag(base, left.u32);
      ctx.r10.u64 = fable2_ui_script_value_tag(base, right.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
      valid = ctx.cr6.eq;
    }
    if (valid) {
      if (dispatch_tag) {
        ctx.r4.u64 = left.u64;
        ctx.r3.u64 = state.u64;
        Call(DispatchTypeTag2_822D8298, compare);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        ctx.r3.u64 = !ctx.cr6.eq;
      } else {
        ctx.r3.u64 = left.u64;
        Call(SwitchDispatch_82BC8260, compare);
      }
    } else {
      ctx.r3.u64 = 0;
    }
    LeaveInline(112, true);
  }

  void CompareValues() const {
    const auto left_tag = fable2_ui_script_value_tag(base, ctx.r3.u32);
    const auto right_tag = fable2_ui_script_value_tag(base, ctx.r4.u32);
    if (left_tag == 3 && right_tag == 3) {
      ctx.fpscr.disableFlushMode();
    }
    const auto eq = fable2_ui_script_value_equivalence(base, ctx.r3.u32, ctx.r4.u32,
                                                       static_cast<uint32_t>(kEqualityJumpTable));
    ctx.r11.u64 = eq.left;
    ctx.r10.u64 = eq.right;
    if (eq.kind == 0) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
    } else {
      ctx.cr6.compare<uint32_t>(eq.tag, 3, ctx.xer);
      if (eq.kind <= 3) {
        ctx.r12.s64 = kEqualityJumpTable;
        ctx.r0.u64 = eq.jump_entry;
        ctx.ctr.u64 = ctx.r0.u64;
      }
      if (eq.kind == 2) {
        ctx.f0.f64 = eq.left_number;
        ctx.f13.f64 = eq.right_number;
        ctx.cr6.compare(ctx.f0.f64, ctx.f13.f64);
      } else if (eq.kind >= 3) {
        ctx.r9.u64 = ctx.r10.u64 - ctx.r11.u64;
        ctx.r8.u64 = std::countl_zero(ctx.r9.u32);
      }
    }
    ctx.r3.u64 = eq.equal;
  }

  bool NumberOrConvert(uint32_t resume) const {
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
    if (ctx.cr6.eq) {
      return true;
    }
    ctx.r4.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndCheckAndProcess3_82BCBD48, resume);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void ReadNumber() const {
    EnterBare();
    Call(GetIndexedPointer_82BC5448, 0x82BC59E0);
    if (NumberOrConvert(0x82BC59F4)) {
      ctx.fpscr.disableFlushMode();
      const auto value = fable2_ui_script_integer(base, ctx.r3.u32);
      ctx.f0.f64 = value.number;
      ctx.f13.s64 = value.integer;
      REX_STORE_U64(ctx.r1.u32 + 80, ctx.f13.u64);
      ctx.r3.u64 = ctx.f13.u32;
    }
    LeaveBare();
  }

  void ParseScriptNumber() const {
    EnterInline(128, true);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r31.u64 = ctx.r3.u64;
    Call(sub_82CA99C0, 0x82BC8304);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.fpscr.disableFlushMode();
    const auto decimal = fable2_ui_round_parsed_script_number(ctx.f1.f64);
    ctx.f0.f64 = decimal.rounded;
    REX_STORE_U32(ctx.r30.u32, decimal.stored_bits);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r31.u32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 0;
      LeaveInline(128, true);
      return;
    }
    ctx.r10.s64 = static_cast<int8_t>(REX_LOAD_U8(ctx.r11.u32));
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 'x', ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r10.s32, 'X', ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r5.u64 = 16;
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82CA6300, 0x82BC8348);
      ctx.r10.u64 = ctx.r3.u32;
      ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
      REX_STORE_U64(ctx.r1.u32 + 88, ctx.r10.u64);
      ctx.fpscr.disableFlushMode();
      ctx.f0.u64 = ctx.r10.u64;
      ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
      const auto hexadecimal = fable2_ui_round_parsed_script_number(ctx.f13.f64);
      ctx.f12.f64 = hexadecimal.rounded;
      REX_STORE_U32(ctx.r30.u32, hexadecimal.stored_bits);
    }
    ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 1;
    } else {
      uint32_t resume = 0x82BC837C;
      do {
        Call(GetGlobalValue_82CB7D90, resume);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
        ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32);
        ctx.r9.u64 = ctx.r10.u32 * 2;
        ctx.r8.u64 = fable2_ui_script_number_suffix_class(base, ctx.r3.u32, ctx.r10.u8);
        ctx.r7.u64 = ctx.r8.u32 & 8;
        ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
        if (ctx.cr6.eq) break;
        ++ctx.r11.u64;
        REX_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
        resume = 0x82BC83A4;
      } while (true);
      ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32);
      ctx.r10.s64 = ctx.r11.s8;
      ctx.r9.u64 = std::countl_zero(ctx.r10.u32);
      ctx.r3.u64 = ctx.r9.u32 >> 5;
    }
    LeaveInline(128, true);
  }

  void ConvertToNumber() const {
    EnterInline(112, false);
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
        ctx.r4.u64 = ctx.r1.u64 + 80;
        ctx.r3.u64 = ctx.r11.u64 + 16;
        Call(sub_82BC82E0, 0x82BCBD80);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r11.u64 = 3;
          ctx.fpscr.disableFlushMode();
          const uint32_t payload = REX_LOAD_U32(ctx.r1.u32 + 80);
          ctx.f0.f64 = fable2_ui_expand_float(payload);
          ctx.r3.u64 = ctx.r31.u64;
          fable2_ui_write_script_value(base, ctx.r31.u32, payload, 3);
          LeaveInline(112, false);
          return;
        }
      }
      ctx.r3.u64 = 0;
    }
    LeaveInline(112, false);
  }

  void ReadOrResolveValue() const {
    Enter(__savegprlr_29, 0x82BC6F08, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    Call(ProcessAndReadConvertedValue_82BC59D0, 0x82BC6F18);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(GetIndexedPointer_82BC5448, 0x82BC6F30);
      if (!NumberOrConvert(0x82BC6F44)) {
        ctx.r11.s64 = kScriptConstants;
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r10.u64 = ctx.r11.u64 + 1744;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 12);
        Call(sub_82BC68F0, 0x82BC6F64);
      }
    }
    ctx.r3.u64 = ctx.r29.u64;
    Leave(__restgprlr_29, 128);
  }

  void RequireSlot() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC6DF0);
    ctx.r11.s64 = kScriptConstants;
    ctx.r10.s64 = kNoValue;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    }
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -2112946176;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = ctx.r11.u64 + 8120;
      Call(sub_82BC67F0, 0x82BC6E1C);
    }
    LeaveInline(96, false);
  }

  void BeginScriptLookup(uint32_t state, PPCRegister& checkpoint, bool reversed_registers,
                         uint32_t resume) const {
    const auto stack = fable2_ui_script_lookup_checkpoint(base, state);
    ctx.r11.s64 = kNamedLookupPage;
    ctx.r8.s64 = -2113929216;
    ctx.r4.s64 = kPrimaryLookupKey;
    ctx.r10.u64 = reversed_registers ? stack.top : stack.base;
    ctx.r9.u64 = reversed_registers ? stack.base : stack.top;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 - 10068);
    ctx.r7.u64 = stack.difference;
    ctx.xer.ca = stack.carry;
    checkpoint.s64 = stack.depth;
    Call(InsertHashEntry_8219CDA8, resume);
  }

  void DispatchLookupValue(uint32_t state, bool use_environment, uint32_t resume) const {
    const auto argument = fable2_ui_script_lookup_argument(base, state, use_environment);
    ctx.r11.u64 = argument.top;
    ctx.r3.u64 = argument.table;
    ctx.r4.u64 = argument.slot;
    Call(DispatchValue_821CF230, resume);
  }

  void ContainsScriptTableValue() const {
    Enter(__savegprlr_28, 0x82BB9B68, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    BeginScriptLookup(ctx.r31.u32, ctx.r28, false, 0x82BB9B98);
    DispatchLookupValue(ctx.r31.u32, true, 0x82BB9BA8);
    const auto value = fable2_ui_script_lookup_store_value(base, ctx.r31.u32, ctx.r3.u32, true);
    ctx.r6.u64 = value.value.payload;
    ctx.r29.u64 = 0;
    ctx.r5.u64 = value.value.kind;
    ctx.r4.u64 = value.nil_slot;
    ctx.r11.u64 = value.next_top - 8;
    ctx.r3.u64 = value.next_top;

    for (;;) {
      const auto argument = fable2_ui_script_lookup_argument(base, ctx.r31.u32, false);
      ctx.r11.u64 = argument.top;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = argument.slot;
      ctx.r4.u64 = argument.table;
      Call(SearchElementArray_822CDF48, 0x82BB9BE8);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      const auto search = fable2_ui_script_lookup_step(base, ctx.r31.u32, ctx.r3.s32, false);
      ctx.r11.u64 = search.top;
      if (search.action == ScriptLookupAction::Exhausted) {
        break;
      }

      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.s64 = -1;
      ctx.r3.u64 = ctx.r31.u64;
      Call(CompareIndexedPointers_82BC5940, 0x82BB9C0C);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      const auto comparison = fable2_ui_script_lookup_step(base, ctx.r31.u32, ctx.r3.s32, true);
      if (comparison.action == ScriptLookupAction::Found) {
        ctx.r29.u64 = 1;
        break;
      }
      ctx.r11.u64 = comparison.top;
    }

    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowAndZeroBuffer_82BC55B8, 0x82BB9C40);
    ctx.r3.u64 = ctx.r29.u64;
    Leave(__restgprlr_28, 128);
  }

  void LookupTypedScriptField() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    BeginScriptLookup(ctx.r30.u32, ctx.r31, true, 0x82BB9C8C);
    DispatchLookupValue(ctx.r30.u32, true, 0x82BB9C9C);
    ctx.r6.u64 = ctx.r3.u64;
    const auto table = fable2_ui_script_lookup_store_value(base, ctx.r30.u32, ctx.r6.u32, false);
    ctx.r11.u64 = table.top;
    ctx.r5.s64 = kNamedLookupPage;
    ctx.r4.s64 = kTypedLookupKey;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r10.u64 = table.value.payload;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r5.u32 - 10072);
    ctx.r9.u64 = table.value.kind;
    Call(InsertHashEntry_8219CDA8, 0x82BB9CCC);

    DispatchLookupValue(ctx.r30.u32, false, 0x82BB9CDC);
    ctx.r8.u64 = ctx.r3.u64;
    const auto field = fable2_ui_script_lookup_store_value(base, ctx.r30.u32, ctx.r8.u32, false);
    ctx.r11.u64 = field.top;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r4.s64 = -1;
    ctx.r7.u64 = field.value.payload;
    ctx.r6.u64 = field.value.kind;
    Call(GetTypedField_822AF338, 0x82BB9D00);
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(GrowAndZeroBuffer_82BC55B8, 0x82BB9D10);
    ctx.r3.u64 = ctx.r5.u64;
    LeaveInline(112, true);
  }

  void DispatchValue() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC5CA0);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r4.u64 = ctx.r11.u64 - 8;
    Call(DispatchValue_821CF230, 0x82BC5CB0);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    const auto value = fable2_ui_copy_script_value(base, ctx.r11.u32 - 8, ctx.r3.u32);
    ctx.r10.u64 = value.payload;
    ctx.r9.u64 = value.kind;
    LeaveInline(96, false);
  }

  void AppendTable() const {
    Enter(__savegprlr_29, 0x82BC5CE0, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    const auto gc = fable2_ui_script_collector(base, ctx.r31.u32);
    ctx.r11.u64 = gc.global_state;
    ctx.r10.u64 = gc.current;
    ctx.r9.u64 = gc.threshold;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      Call(ProcessLoopDispatch_8227B8B8, 0x82BC5D08);
    }
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAdjustPosition_82BCA340, 0x82BC5D1C);
    ctx.r10.u64 = fable2_ui_script_push_table(base, ctx.r31.u32, ctx.r29.u32, ctx.r3.u32);
    ctx.r11.u64 = ctx.r10.u64 - 8;
    Leave(__restgprlr_29, 112);
  }

  void PushMetatable() const {
    EnterBare();
    ctx.r5.u64 = ctx.r3.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC5D54);
    const auto table = fable2_ui_script_push_metatable(base, ctx.r5.u32, ctx.r3.u32);
    if (!table.reads_object) {
      ctx.r10.u64 = table.global_state;
      ctx.r9.u64 = table.global_offset;
    }
    ctx.r11.u64 = table.table;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = table.destination;
      ctx.r9.u64 = 5;
      ctx.r11.u64 = table.next - 8;
      ctx.r8.u64 = table.next;
    }
    ctx.r3.u64 = table.table != 0;
    LeaveBare();
  }

  void PushEnvironment() const {
    EnterBare();
    ctx.r5.u64 = ctx.r3.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC5DE4);
    const auto environment = fable2_ui_script_push_environment(base, ctx.r5.u32, ctx.r3.u32);
    if (environment.kind == 6 || environment.kind == 7) {
      ctx.cr6.compare<int32_t>(environment.kind, environment.kind, ctx.xer);
      ctx.r10.u64 = environment.tag;
      ctx.r9.u64 = environment.output;
      ctx.r8.u64 = environment.payload;
    } else {
      ctx.cr6.compare<int32_t>(environment.kind, 8, ctx.xer);
      if (environment.kind == 8) {
        ctx.r10.u64 = environment.output;
        ctx.r9.u64 = environment.payload;
        ctx.r8.u64 = environment.tag;
      } else {
        ctx.r10.u64 = 0;
      }
    }
    ctx.r11.u64 = environment.next;
    LeaveBare();
  }

  void AllocateScriptMemory(uint32_t globals, uint32_t bytes, uint32_t resume,
                            PPCRegister& allocator) const {
    ctx.r6.u64 = bytes;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = REX_LOAD_U32(globals + 16);
    allocator.u64 = REX_LOAD_U32(globals + 12);
    ctx.ctr.u64 = allocator.u64;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void CheckScriptAllocation(uint64_t parent, uint32_t resume) const {
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = 4;
      ctx.r3.u64 = parent;
      Call(ProcessAndProcessAndProcess158_82BCCB88, resume);
    }
  }

  void InitializeScriptStack() const {
    Enter(__savegprlr_29, 0x82BC7AB0, 112);
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
    AllocateScriptMemory(ctx.r30.u32, 192, 0x82BC7ADC, ctx.r11);
    CheckScriptAllocation(ctx.r29.u64, 0x82BC7AF0);
    const auto frames = fable2_ui_install_script_frames(base, ctx.r31.u32, ctx.r30.u32, ctx.r3.u64);
    ctx.r11.u64 = frames.bytes;
    ctx.r10.u64 = frames.limit;
    ctx.r9.u64 = 8;
    ctx.r8.u64 = uint64_t{frames.bytes} + 192;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
    AllocateScriptMemory(ctx.r30.u32, 360, 0x82BC7B34, ctx.r7);
    CheckScriptAllocation(ctx.r29.u64, 0x82BC7B48);
    const auto stack = fable2_ui_install_script_stack(base, ctx.r31.u32, ctx.r30.u32, ctx.r3.u64);
    ctx.r11.u64 = stack.end;
    ctx.r10.u64 = stack.first;
    ctx.r9.u64 = stack.limit;
    ctx.r8.u64 = uint64_t{stack.bytes} + 360;
    ctx.r7.u64 = 0;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
    ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r4.u64 = ctx.r6.u64;
    ctx.r3.u64 = ctx.r6.u64;
    Leave(__restgprlr_29, 112);
  }

  void ReleaseScriptStack() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r6.u64 = 0;
    ctx.r31.u64 = ctx.r3.u64;
    const auto frames = fable2_ui_script_buffer_release(base, ctx.r30.u32, true);
    ctx.r4.u64 = frames.address;
    ctx.r10.u64 = frames.units - frames.count;
    ctx.r11.u64 = frames.units;
    ctx.r5.u64 = frames.bytes;
    Call(DispatchAndAdjustPos_8227BB58, 0x82BC7BF0);
    const auto stack = fable2_ui_script_buffer_release(base, ctx.r30.u32, false);
    ctx.r10.u64 = stack.count;
    ctx.r6.u64 = 0;
    ctx.r4.u64 = stack.address;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = stack.bytes;
    Call(DispatchAndAdjustPos_8227BB58, 0x82BC7C08);
    LeaveInline(112, true);
  }

  void FreeScriptMemory(uint32_t globals, uint32_t resume, PPCRegister& allocator) const {
    ctx.r3.u64 = REX_LOAD_U32(globals + 16);
    allocator.u64 = REX_LOAD_U32(globals + 12);
    ctx.ctr.u64 = allocator.u64;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void DestroyScriptState() const {
    Enter(__savegprlr_26, 0x82BC7D88, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r26.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    Call(ProcessAndIterateLinkedList_82BCC6F0, 0x82BC7D9C);
    ctx.r11.u64 = 67;
    ctx.r27.s64 = -3;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r27.u64;
    ctx.r30.u64 = fable2_ui_begin_script_teardown(base, ctx.r31.u32);
    ctx.r4.u64 = ctx.r30.u64 + 28;
    Call(ProcessStructure_Recursive_82BCB610, 0x82BC7DBC);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
    ctx.r29.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r28.u64 = 0;
      do {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32);
        ctx.r5.u64 = ctx.r27.u64;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r4.u64 = ctx.r11.u64 + ctx.r28.u64;
        Call(ProcessStructure_Recursive_82BCB610, 0x82BC7DE4);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
        ctx.r29.u64 += 1;
        ctx.r28.u64 += 4;
        ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r11.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r6.u64 = 0;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.r29.u64 = ctx.r11.u32 << 2;
    ctx.r5.u64 = ctx.r29.u64;
    FreeScriptMemory(ctx.r30.u32, 0x82BC7E20, ctx.r10);
    ctx.r9.u64 = fable2_ui_subtract_script_allocation(base, ctx.r30.u32, ctx.r29.u32);
    ctx.r6.u64 = 0;
    ctx.r8.u64 = ctx.r9.u64 - ctx.r29.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r26.u32 + 52);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r26.u32 + 60);
    ctx.r5.u64 = ctx.r29.u64;
    FreeScriptMemory(ctx.r30.u32, 0x82BC7E50, ctx.r7);
    ctx.r6.u64 = fable2_ui_subtract_script_allocation(base, ctx.r30.u32, ctx.r29.u32);
    ctx.r5.u64 = 0;
    ctx.r11.u64 = ctx.r6.u64 - ctx.r29.u64;
    ctx.r4.u64 = ctx.r31.u64;
    fable2_ui_clear_script_buffer(base, ctx.r26.u32, ctx.r3.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC7BB8, 0x82BC7E74);
    ctx.r6.u64 = 0;
    ctx.r5.u64 = 328;
    ctx.r4.u64 = ctx.r31.u64;
    FreeScriptMemory(ctx.r26.u32, 0x82BC7E90, ctx.r10);
    Leave(__restgprlr_26, 144);
  }

  void InternScriptInitName(uint32_t resume) const {
    ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r4.u32);
    ctx.r10.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r11.u32;
    Call(ComputeHash_8227BA30, resume);
  }

  void InitializeScriptState() const {
    Enter(__savegprlr_27, 0x82BC7C28, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    Call(ProcessAndProcessAndProcess92_82BC7AA8, 0x82BC7C3C);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = 2;
    ctx.r4.u64 = 0;
    Call(ProcessAdjustPosition_82BCA340, 0x82BC7C4C);
    ctx.r29.u64 = 5;
    fable2_ui_write_script_value(base, ctx.r31.u32 + 68, ctx.r3.u32, ctx.r29.u32);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = 2;
    ctx.r4.u64 = 0;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    Call(ProcessAdjustPosition_82BCA340, 0x82BC7C6C);
    fable2_ui_write_script_value(base, ctx.r30.u32 + 92, ctx.r3.u32, ctx.r29.u32);
    ctx.r4.u64 = 32;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchAndAdjust_82BCD698, 0x82BC7C80);
    ctx.r11.s64 = kScriptConstants + 1808;
    ctx.r30.u64 = 160;
    ctx.r29.s64 = ctx.r11.s64 - 160;
    do {
      ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + ctx.r30.u32);
      InternScriptInitName(0x82BC7CBC);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
      ctx.r9.u64 = ctx.r10.u64;
      ctx.r11.u64 = ctx.r3.u32;
      const auto mark = fable2_ui_mark_script_init_name(
          base, ctx.r31.u32, ctx.r11.u32, ctx.r30.u32, 0);
      ctx.r30.u64 += 4;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, 228, ctx.xer);
      ctx.r8.u64 = mark;
      ctx.r7.u64 = ctx.r8.u64 | 32;
    } while (ctx.cr6.lt);

    ctx.r11.s64 = kScriptConstants;
    ctx.r29.u64 = 0;
    ctx.r28.s64 = ctx.r11.s64 + 1616;
    ctx.r30.u64 = ctx.r28.u64;
    do {
      ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32);
      InternScriptInitName(0x82BC7D20);
      ctx.r11.u64 = ctx.r29.u64 + 1;
      ctx.r30.u64 += 4;
      ctx.r9.u64 = ctx.r28.u64 + 84;
      ctx.r8.u64 = fable2_ui_mark_script_init_name(
          base, ctx.r31.u32, ctx.r3.u32, 0, ctx.r11.u8);
      ctx.r7.u64 = ctx.r8.u64 | 32;
      ctx.r29.u64 = ctx.r11.u64;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r9.s32, ctx.xer);
    } while (ctx.cr6.lt);
    ctx.r11.s64 = -2112946176;
    ctx.r5.u64 = 17;
    ctx.r4.s64 = ctx.r11.s64 + 8176;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ComputeHash_8227BA30, 0x82BC7D5C);
    ctx.r10.u64 = ctx.r3.u64 + 5;
    ctx.r9.u64 = fable2_ui_mark_script_init_name(base, ctx.r31.u32, ctx.r3.u32, 0, 0);
    ctx.r8.u64 = ctx.r9.u64 | 32;
    ctx.r7.u64 = fable2_ui_set_script_initial_limit(base, ctx.r27.u32);
    ctx.r6.u64 = ctx.r7.u32 << 2;
    Leave(__restgprlr_27, 128);
  }

  void NewScriptCoroutine() const {
    Enter(__savegprlr_29, 0x82BC7EA0, 112);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
    AllocateScriptMemory(ctx.r29.u32, 100, 0x82BC7EC8, ctx.r11);
    ctx.r31.u64 = ctx.r3.u64;
    CheckScriptAllocation(ctx.r30.u64, 0x82BC7EE0);
    const auto link = fable2_ui_link_script_coroutine(base, ctx.r30.u32, ctx.r29.u32, ctx.r31.u32);
    ctx.r11.u64 = 0;
    ctx.r10.u64 = link.mark;
    ctx.r9.u64 = 8;
    ctx.r8.u64 = link.mark & 3;
    ctx.r7.u64 = 1;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r5.u64 = link.previous;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess92_82BC7AA8, 0x82BC7F70);
    const auto inherited = fable2_ui_inherit_script_coroutine(base, ctx.r30.u32, ctx.r31.u32);
    ctx.r11.u64 = inherited.hook_mask;
    ctx.r10.u64 = inherited.hook_delay;
    ctx.r9.u64 = inherited.hook_delay;
    ctx.r8.u64 = inherited.hook;
    ctx.r5.u64 = inherited.environment;
    ctx.r4.u64 = inherited.environment_tag;
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_29, 112);
  }

  void SetTable() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC5E78);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r6.u64 = ctx.r11.u64 - 8;
    ctx.r5.u64 = ctx.r11.u64 - 16;
    Call(ProcessDispatchLoop_8229A518, 0x82BC5E90);
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -16);
    LeaveInline(96, false);
  }

  void SetNamedField() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC5ECC);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r5.u32);
    ctx.r10.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    ctx.r4.u64 = ctx.r5.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r11.u32;
    Call(ComputeHash_8227BA30, 0x82BC5EFC);
    ctx.r10.u64 = 4;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    fable2_ui_write_script_value(base, ctx.r5.u32, ctx.r3.u32, ctx.r10.u32);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r6.u64 = ctx.r11.u64 - 8;
    Call(ProcessDispatchLoop_8229A518, 0x82BC5F20);
    ctx.r9.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    ctx.r11.u64 = ctx.r9.u64 + 8;
    LeaveInline(112, true);
  }

  void SetIndexedValue() const {
    Enter(__savegprlr_29, 0x82BC5F50, 112);
    ctx.r31.u64 = ctx.r3.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC5F5C);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32);
    Call(ProcessAndConvertFloat_82BCA588, 0x82BC5F70);
    const auto value = fable2_ui_copy_script_value(base, ctx.r3.u32, ctx.r30.u32 - 8);
    ctx.r10.u64 = value.kind;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    const auto barrier = fable2_ui_script_assignment_barrier(base, ctx.r31.u32, ctx.r11.u32 - 8,
                                                              ctx.r29.u32, false);
    ctx.r9.u64 = barrier.tag;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 4, ctx.xer);
    if (barrier.stage >= 1) {
      ctx.r10.u64 = barrier.source_mark;
      ctx.r9.u64 = barrier.source_mark & 3;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    }
    if (barrier.stage >= 2) {
      ctx.r10.u64 = barrier.target_mark;
      ctx.r9.u64 = barrier.target_mark & 4;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    }
    if (barrier.stage == 4) {
      ctx.r9.u64 = barrier.global_state;
      ctx.r8.u64 = (uint64_t{barrier.target_mark} << 32) | barrier.cleared_mark;
      ctx.r7.u64 = barrier.previous;
    }
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    Leave(__restgprlr_29, 112);
  }

  void SetUpvalue() const {
    Enter(__savegprlr_29, 0x82BC6720, 128);
    ctx.r4.u64 = 1;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r5.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC6734);
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r30.u64 = ctx.r3.u64;
    Call(sub_82BC6680, 0x82BC6744);
    ctx.r7.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      UpdateUpvalue();
    }
    ctx.r3.u64 = ctx.r7.u64;
    Leave(__restgprlr_29, 128);
  }

  void UpdateUpvalue() const {
    ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    const auto value = fable2_ui_copy_script_value(base, ctx.r10.u32, ctx.r11.u32);
    ctx.r9.u64 = value.payload;
    ctx.r8.u64 = value.kind;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    const auto barrier = fable2_ui_script_assignment_barrier(base, ctx.r31.u32, ctx.r11.u32,
                                                              ctx.r30.u32, true);
    ctx.r6.u64 = barrier.tag;
    ctx.cr6.compare<int32_t>(ctx.r6.s32, 4, ctx.xer);
    if (barrier.stage >= 1) {
      ctx.r4.u64 = barrier.source;
      ctx.r11.u64 = barrier.source_mark;
      ctx.r10.u64 = barrier.source_mark & 3;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    }
    if (barrier.stage >= 2) {
      ctx.r11.u64 = barrier.target;
      ctx.r10.u64 = barrier.target_mark;
      ctx.r9.u64 = barrier.target_mark & 4;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    }
    if (barrier.stage == 3) {
      ctx.r3.u64 = barrier.global_state;
      ctx.r10.u64 = barrier.collector_phase;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 1, ctx.xer);
      if (ctx.cr6.eq) {
        Call(StateDispatch_82BCA7D8, 0x82BC67BC);
      } else {
        ctx.r10.u64 = barrier.recolor;
        ctx.r9.u64 = barrier.previous;
        ctx.r8.u64 = (uint64_t{barrier.recolor} << 32) | barrier.cleared_mark;
      }
    }
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)  \
  extern "C" REX_FUNC(symbol) {                   \
    if constexpr ((address == 0x82BB68D8 || address == 0x82BB6CA0 || address == 0x82BB7100)) {        \
      fable2_gui_prepare_widget_script_call(ctx, base);   \
    }                                              \
    if constexpr (address == 0x82BC7D80) {       \
      fable2_gui_release_menu_render_state(ctx.r3.u32); \
    }                                            \
    if (fable2::functrace::enabled()) {            \
      __imp__##symbol(ctx, base);                  \
      return;                                     \
    }                                             \
    ValueCall{{ctx, base}}.operation(__VA_ARGS__); \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiScriptValues.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
