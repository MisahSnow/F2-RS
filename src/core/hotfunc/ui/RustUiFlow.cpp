#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
DECLARE_REX_FUNC(ProcessAndDispatchPositions_82BCC970);
DECLARE_REX_FUNC(ProcessAndIterateLinkedList_82BCC6F0);
#include "RustUiGuestFrame.h"
#include "core/fable2_func_trace.h"

#include <array>
#include <bit>
#include <exception>

DECLARE_REX_FUNC(ProcessAndCountAndProcess_82BC7060);
DECLARE_REX_FUNC(Free_SizeBucketed_Thunk_8221BE68);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(sub_82BC7E98);
DECLARE_REX_FUNC(sub_82BC71C0);
DECLARE_REX_FUNC(sub_82BC6AF8);
DECLARE_REX_FUNC(sub_82BCCF08);
DECLARE_REX_FUNC(sub_82BC7BB8);
DECLARE_REX_FUNC(StateDispatch2_82BCAA58);
DECLARE_REX_FUNC(StateHandler_82BCAE28);
DECLARE_REX_FUNC(ProcessStateAndRange_82BCAF40);
DECLARE_REX_FUNC(ProcessElementList_82BCAC98);
DECLARE_REX_FUNC(ProcessAndWalkTree_82C02478);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess966_82C03D10);
DECLARE_REX_FUNC(sub_82C02B20);
DECLARE_REX_FUNC(UIFont_EmitGlyphQuad);
DECLARE_REX_FUNC(UITextItem_Dispatch);
DECLARE_REX_FUNC(UIText_FrameRenderIter);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess65_82BC0CC0);
DECLARE_REX_FUNC(sub_82BA9708);
DECLARE_REX_FUNC(sub_82BAD7C8);
DECLARE_REX_FUNC(sub_82BAF038);
DECLARE_REX_FUNC(sub_82BAF110);
DECLARE_REX_FUNC(sub_82BAF318);
DECLARE_REX_FUNC(DispatchAndAdjustPos_8227BB58);
DECLARE_REX_FUNC(HashTable_Find3_821CF1D0);
DECLARE_REX_FUNC(StateDispatch_82BCA7D8);
DECLARE_REX_FUNC(sub_82BABAF0);
DECLARE_REX_FUNC(sub_82BACF08);
DECLARE_REX_FUNC(sub_82BAD6D8);
DECLARE_REX_FUNC(sub_82BAE460);
DECLARE_REX_FUNC(sub_82BAEC90);
DECLARE_REX_FUNC(sub_82BC3FB0);
DECLARE_REX_FUNC(sub_82BB3BC8);
DECLARE_REX_FUNC(sub_82BBCA68);
DECLARE_REX_FUNC(sub_82BC3398);
DECLARE_REX_FUNC(sub_82BC3AA0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1842_82BB30D8);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_20);
DECLARE_REX_FUNC(__restgprlr_20);
DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, kind, index) DECLARE_REX_FUNC(symbol);
#define UI_HOOK(address, symbol, replacement)
#include "RustUiFlow.inc"
#undef UI_HOOK
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(ProcessAndProcessAndProcess1109_82CA3B80);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess154_82BC6A18);
DECLARE_REX_FUNC(sub_82BC67F0);
DECLARE_REX_FUNC(sub_82BC68F0);
DECLARE_REX_FUNC(ProcessAndDispatchElements2_822CE098);
DECLARE_REX_FUNC(FindChar_82CA3980);
DECLARE_REX_FUNC(ProcessAndRemoveFirstElement_82BC5630);
DECLARE_REX_FUNC(DispatchValueProcess_821CF320);
DECLARE_REX_FUNC(sub_82BC5E60);
DECLARE_REX_FUNC(ProcessAndHashAndAppend_82BC6C30);
DECLARE_REX_FUNC(ProcessAndCheckAndProcess_82BC6E30);
DECLARE_REX_FUNC(ComputeStringHash_82BC5EB0);
DECLARE_REX_FUNC(ProcessAndAppendNode_82BC5CD8);
DECLARE_REX_FUNC(ProcessAndDispatchByType_82BC5FF0);
DECLARE_REX_FUNC(ProcessAndHashString2_821E1408);
DECLARE_REX_FUNC(sub_82BC6CE8);
DECLARE_REX_FUNC(sub_82BC5DD0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess342_82BC5C08);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1776_82BCBDC8);
DECLARE_REX_FUNC(SearchStringForChar_82CA70C0);
DECLARE_REX_FUNC(ProcessAndHashAndProcess3_82BDB450);
DECLARE_REX_FUNC(ProcessAndAppendAndFindChar_82BC7328);
DECLARE_REX_FUNC(ProcessAndComputeAndDispatch_82BC7950);
DECLARE_REX_FUNC(ProcessAndIterateAndProcess_82A2B3C0);
DECLARE_REX_FUNC(ProcessAndComputeAndProcess26_82BC8CB8);
DECLARE_REX_FUNC(ProcessAndHashAndProcess4_82BDB8F8);
DECLARE_REX_FUNC(ProcessAdjustPosition_82BCA340);
DECLARE_REX_FUNC(sub_82BB1180);
DECLARE_REX_FUNC(ProcessLoopDispatch_8227B8B8);
DECLARE_REX_FUNC(InsertHashEntry_8219CDA8);
DECLARE_REX_FUNC(sub_82BB1180);
DECLARE_REX_FUNC(sub_82BC0F90);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess86_82BC4880);
DECLARE_REX_FUNC(ProcessApply_8227B7E0);
DECLARE_REX_FUNC(ProcessAndDispatchAndProcess13_82BD7DD8);
DECLARE_REX_FUNC(ProcessAndStoreIndexedValue_82BC5F48);
DECLARE_REX_FUNC(ElementAccess_821E1498);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess96_82BC8490);
DECLARE_REX_FUNC(FindAndSetFlagBit_82BCD5E0);
DECLARE_REX_FUNC(IncrementAndCheckThreshold_8219EE00);
DECLARE_REX_FUNC(ProcessAndDispatchAndProcess5_82BCCD58);
DECLARE_REX_FUNC(sub_82BC9860);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess156_82BC9788);
DECLARE_REX_FUNC(sub_82BC5870);
DECLARE_REX_FUNC(sub_82BC6490);
DECLARE_REX_FUNC(ProcessAndShiftAndCopy_82BC5690);
DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(sub_82BDC730);
DECLARE_REX_FUNC(sub_82BDC878);
DECLARE_REX_FUNC(sub_82BC5510);
DECLARE_REX_FUNC(sub_82265850);
DECLARE_REX_FUNC(ProcessAndDispatchAndProcess_82BC6558);
DECLARE_REX_FUNC(ProcessAndLookupIndexedPointer_82BC5D40);
DECLARE_REX_FUNC(ProcessAndDispatchValue_82BC5C88);
DECLARE_REX_FUNC(sub_82BC5A30);
DECLARE_REX_FUNC(GetTypedField_822AF338);
DECLARE_REX_FUNC(sub_82BC58D0);
DECLARE_REX_FUNC(GetIndexedPointer_82BC5448);
DECLARE_REX_FUNC(CompareAndReturnValue_822AB768);
DECLARE_REX_FUNC(sub_82BC7748);
DECLARE_REX_FUNC(SearchElementArray_822CDF48);
DECLARE_REX_FUNC(ProcessAndCheckAndProcess3_82BCBD48);
DECLARE_REX_FUNC(ProcessAndDispatchByType3_82BC5A88);
DECLARE_REX_FUNC(sub_82BC6D80);
DECLARE_REX_FUNC(ProcessAndReadConvertedValue_82BC59D0);
DECLARE_REX_FUNC(ComputeHash_8227BA30);
DECLARE_REX_FUNC(sub_82BC7670);
DECLARE_REX_FUNC(sub_82BC75D8);
DECLARE_REX_FUNC(sub_82BC7568);
DECLARE_REX_FUNC(ProcessAndDispatchByType2_82BC5B30);
DECLARE_REX_FUNC(ProcessAndReadOrResolveValue_82BC6F00);

DECLARE_REX_FUNC(ProcessAndProcessAndProcess1989_82C0E098);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2508_82C0E6E8);
DECLARE_REX_FUNC(sub_82C0D678);
DECLARE_REX_FUNC(sub_82C0E7F0);
DECLARE_REX_FUNC(sub_82C0E990);

DECLARE_REX_FUNC(ProcessAndProcessAndProcess2383_82C09C80);
DECLARE_REX_FUNC(sub_82C0DCC0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess2001_82C0D7D8);

DECLARE_REX_FUNC(ProcessAndProcessAndProcess153_82BC6980);

DECLARE_REX_FUNC(ProcessAndDispatchAndProcess21_82BC56F8);

namespace {

struct HandleBatch { uint8_t first, second; };
struct WidgetChildSpan { uint32_t begin, count, bytes; uint64_t end; };
struct WidgetTransform { uint8_t flags, axes, mode; };

enum class ControlChildAction : uint32_t {
  Position, CheckRecursiveFlags, Propagate, Test, Apply,
};
struct ControlVisit { bool completed, accepted; };

struct EmbeddedMember {
  int32_t upper;
  int32_t offset;
  uint32_t address_offset;
  bool bind_before;
};

struct ReleaseRequest {
  uint64_t object;
  uint32_t mode;
  bool completed;
};

struct ScriptResult {
  double value;
  uint32_t initial_cursor;
  uint32_t cursor;
  uint64_t advanced;
};

struct ScriptClock {
  double scale;
  double ticks;
  double rounded;
  ScriptResult result;
};

struct ScriptPair {
  double first;
  double second;
  int64_t exponent;
  uint32_t cursor;
  uint64_t advanced;
};

enum class MathLibraryStep : uint32_t { Open, Pi, Huge, Resolve, Alias };

struct ScriptRegistration { uint64_t functions, name, results; };
enum class ScriptServiceOperation : uint32_t {
  StoreCurrentEnvironment, RegisterLibrary, InternName, StoreField, PushClosure, CreateTable,
  AttachMetatable,
};
struct ScriptServiceCommand {
  int64_t name, page;
  int32_t argument;
  ScriptServiceOperation operation;
};
struct ScriptServicePair { uint32_t destination, payload, tag, cursor; uint64_t advanced; };
struct ScriptCoroutineCollector { uint32_t state, bytes, limit; };
enum class ScriptCoroutineRejection : uint32_t {
  Accepted, Missing, Sentinel, WrongType, NativeFunction,
};
struct ScriptCoroutineArgument {
  uint64_t advanced;
  uint32_t bottom, tag, native_flag;
  ScriptCoroutineRejection rejection;
};
struct ScriptCoroutineTransfer {
  uint64_t advanced, source_or_destination, payload_or_destination_top;
  uint32_t tag_or_payload, transferred_tag;
};
struct ScriptCoroutineWrapper { int64_t page, function; uint32_t upvalues, results; };
struct ScriptResumeRange {
  uint64_t difference;
  uint32_t bottom, top, depth;
  int32_t slots;
  bool carry;
};
struct ScriptResumeStack { uint64_t bottom; uint32_t bytes, top; };
struct ScriptCoroutineResumeArguments {
  uint64_t difference;
  uint32_t thread, tag, top, bottom;
  int32_t slots;
  bool carry;
};
enum class ScriptCoroutineResumeStep : uint32_t {
  ResumeThread, CheckErrorText, PushErrorContext, InsertErrorContext, JoinErrorText, RaiseError,
};
struct ScriptCoroutineStatusInput { uint64_t source; uint32_t tag, thread; };
enum class ScriptCoroutineStatusProbe : uint32_t { Current, Lifecycle, ActiveFrame, Stack };
struct ScriptCoroutineStatus {
  int64_t page, text;
  uint32_t length;
  ScriptCoroutineStatusProbe probe;
  uint32_t left, right;
  uint64_t difference;
};
struct ScriptCoroutineSlots {
  uint64_t difference;
  uint32_t top, bottom;
  int32_t slots;
  bool carry;
};
struct ScriptCoroutineEligibility {
  uint64_t difference;
  uint32_t status, top, bottom, bytes;
  bool eligible;
};
struct ScriptCoroutineFailure {
  uint64_t source, destination_top;
  uint32_t destination, payload, tag;
  bool transferred;
};
struct ScriptCoroutineDispatchOutcome {
  ScriptCoroutineSlots range;
  ScriptCoroutineFailure failure;
  bool succeeded;
};
struct ScriptCoroutineResultFlag {
  uint64_t advanced, insertion_slot, results;
  uint32_t destination, cursor;
  bool succeeded;
};
struct ScriptProxyStack {
  uint64_t top, advance, bound;
  uint32_t compared_top, initial_top;
  bool filled;
};
enum class ScriptProxyMode : uint32_t { Bare, NewMetatable, ExistingMetatable };
struct ScriptProxyModeChoice {
  uint64_t slot_or_boolean;
  uint32_t top, tag, argument_or_tag, compare_left, compare_right;
  bool signed_comparison;
  ScriptProxyMode mode;
};
struct ScriptProxyRegistration { uint64_t advanced; uint32_t cursor, payload, tag; };
struct ScriptExitArgument { uint32_t start, end, tag; bool inspect, sentinel; };

struct ScriptHandle { uint32_t value; bool missing; };
struct ScriptHandleCallback {
  uint32_t top, tag, value, enabled;
  uint32_t callback;
};
struct ScriptHandleDescription { uint64_t name; uint32_t length, handle; };
struct ScriptHandleInput { ScriptExitArgument argument; bool use_default; };
struct ScriptHandleSlot { uint64_t address; bool matched; };

struct ServiceErrorSlot { uint32_t top; uint64_t slot; uint32_t tag; };
struct ServiceErrorCollection { uint32_t global, bytes, limit; bool should_collect; };
struct ScriptHandleIteration { uint32_t bottom, top, payload, cursor; uint64_t advanced; };

struct HandleScopeArgument { ScriptExitArgument argument; bool present; };
struct ScriptFileIteratorClose { uint64_t source, advanced; uint32_t cursor, payload, tag, upvalues; };
enum class ScriptFileReadFormat : uint32_t { All, Line, Number, Invalid };
struct ScriptFileFormat { ScriptFileReadFormat format; int32_t byte; };
struct ScriptPackagePathEntry { uint64_t path; uint32_t first_byte; };
struct ScriptLibraryLookup { uint64_t field; uint32_t top, global; };
struct ScriptDateName { uint64_t table, key; };
struct ScriptDateField { uint32_t raw; uint64_t value; };
struct ScriptDateText { uint64_t format, literal, difference; uint32_t last_literal; };
struct ScriptFirstArgumentStack { uint32_t bottom, before; uint64_t next; uint32_t last_filled; bool filled; };
struct ScriptFileLine { uint32_t length; uint8_t final_byte; };
struct ScriptFileChunk { uint64_t end, remaining; };
struct PushedString { uint32_t previous_top; uint64_t next_top; uint32_t previous_runs; uint64_t next_runs; };
struct ArgumentStack { uint32_t bottom, top; uint64_t delta; int32_t count; bool carry; };
struct ScriptFileSlot { uint64_t address; uint32_t top; };
struct ScriptFileOption { uint32_t offset, value; };
struct DefaultScriptFileName { uint64_t table, entry; uint32_t offset, name; };
struct ScriptFileArgument { uint64_t slot; uint32_t top, tag; };
struct HandleScopeAddress { uint32_t bottom, top, payload; uint64_t address; bool carry; };
struct HandleScopeValue { uint32_t destination, payload, tag, cursor; uint64_t advanced; };
struct HandleScopeEnvironment { uint32_t reference, holder, table, entries; };

struct ScriptFinalizers { uint32_t global, pending; };
struct ScriptNodeStep { uint32_t next; uint64_t total; };
struct ScriptCacheDispatch { uint32_t cached, argument, target, extra; };
struct ScriptIndexedResult { uint32_t owner_or_index, descriptors, table, result; };

struct ScriptFinalizerRemoval {
  uint32_t global, node, list, previous, owner, payload, flags, colors, marked, payload_flags;
};
struct ScriptFinalizerMethod { uint32_t global, method; };
struct ScriptFinalizerCall {
  uint32_t saved_threshold, saved_hook, allocated, temporary_threshold, payload, slot;
  uint64_t advanced;
};
struct ScriptThresholdArguments { uint32_t first, second; };
struct ScriptModuleValue { uint32_t state, destination, cursor; uint64_t advanced; uint32_t environment; };

struct ScriptNodeDispatch { uint32_t node, flags, marked, target; uint64_t index; };
struct ScriptNodeLink { uint32_t next, previous, flags; uint64_t cleared; };
struct ScriptNodeTableSize { uint64_t allocated, multiplied, offset, groups, bytes; };
struct ScriptNodeClosureSize { uint64_t expanded; uint32_t variable; uint64_t size; };
struct ScriptNodeThreadSize { uint32_t slots, extra; uint64_t combined, bytes; };
struct ScriptNodePrototypeSize {
  uint64_t biased;
  uint32_t slots_twice, entries, values, lines, symbols;
  uint64_t total;
  uint32_t size;
};

struct ScriptTernaryValue { uint32_t payload, kind; };
struct ScriptTernaryCall {
  uint64_t destination_offset, available;
  uint32_t top, limit;
  ScriptTernaryValue second, third;
  uint32_t third_base;
};
struct ScriptTernaryGrowth { uint32_t capacity; uint64_t requested; };
struct ScriptTernaryResult { uint64_t top, destination; ScriptTernaryValue value; };

struct ScriptFileDispatch { uint32_t argument_start; bool default_stream; };
struct ScriptDescriptorNode {
  uint32_t global, old_head, flags, color;
  uint64_t cursor;
};
struct ScriptDescriptorLink {
  uint64_t link;
  uint32_t collector, node, key, compare_left, compare_right;
  bool found, tested_key;
};
struct ScriptDescriptorRecolor {
  uint32_t current, original_flags, flags;
  bool changed;
};
struct InstalledScriptDescriptor {
  uint64_t anchor;
  uint32_t flags, head, tail;
};

struct ScriptHookUpdate { uint32_t flags, previous_pc, counter; bool notify_count; };
enum class ScriptLineTransition : uint8_t { First, Backward, Forward };
struct ScriptLineEvent {
  uint32_t metadata, program, lines, current_line;
  uint64_t delta;
  int64_t current_index;
  uint32_t current_offset;
  int64_t previous_index;
  uint32_t previous_offset;
  uint64_t previous_address;
  uint32_t previous_line;
  ScriptLineTransition transition;
  bool carry, previous_carry, notify;
};

struct ScriptFinalizerList { uint32_t collector, root, first; };
struct ScriptFinalizerCandidate { uint32_t metatable, flags, global, table; };
struct ScriptFinalizerQueue {
  uint64_t total;
  uint32_t next, tail, tail_after_update, first, flags;
};

enum class ScriptGcKind : uint8_t { Leaf, Queued, Userdata, Upvalue, Unknown };
struct ScriptGcMark {
  uint64_t index;
  uint32_t target, flags, cleaned, queue_link;
  ScriptGcKind kind;
};
struct ScriptGcUserdata { uint32_t flags, marked, metatable; };
struct ScriptGcUpvalue { uint32_t slot; int32_t tag; uint32_t value; };

struct ScriptRootReset { uint32_t collector, first_root; };
struct ScriptRootMark { uint32_t flags, active; };
struct ScriptRootValue { uint32_t owner; int32_t tag; uint32_t value; };

enum class ScriptReleaseKind : uint8_t { String, Table, Closure, Userdata, Thread, Prototype, Upvalue, Unhandled };
struct ScriptReleasePlan { uint64_t index; uint32_t target; ScriptReleaseKind kind; };
struct ScriptStringRelease { uint64_t remaining; uint32_t length; };
struct ScriptTableRelease { uint32_t storage, slots; };
struct ScriptClosureRelease { uint32_t mode, encoded_slots, bytes; };
struct ScriptUpvalueRelease { uint32_t owner, next, previous_after_unlink, next_after_unlink; bool shared_storage; };

struct ScriptWeakTableState {
  uint64_t bucket_cursor_or_mark, array_cursor_or_mark, tag_or_mark, slot_or_exponent;
  int32_t bucket_count;
};

struct ScriptSweepState { uint32_t global, first, color, mask; };
struct ScriptSweepChildren { uint64_t child_link; uint32_t kind; bool recursive; };
struct ScriptSweepMark { uint32_t previous, matched, recolored; uint64_t scratch; bool retained; };
struct ScriptSweepUnlink { uint32_t next, watched; };

struct ScriptRandomSample {
  uint32_t cursor;
  uint32_t arguments;
  uint64_t stack_delta;
  uint64_t quotient;
  uint64_t quotient_bits;
  uint64_t modulus;
  uint64_t residue;
  int64_t integral;
  double scale;
  double rounded;
  double random;
  bool carry;
};

struct ScriptRandomRange {
  uint64_t span;
  int64_t integral;
  double expanded;
  double rounded;
  double scaled;
};

struct ScriptRandomResult {
  double wide;
  ScriptResult script;
};

struct ResetLinks {
  uint32_t previous;
  uint32_t next;
  uint32_t root;
};

struct GlyphInterpolation {
  float position;
  double span_wide;
  double elapsed_wide;
  double span;
  double elapsed;
  double delta;
  double progress;
};

struct RingRecordScratch {
  uint32_t word;
  uint32_t flags;
};

struct RingRecord {
  uint64_t address;
  uint64_t cursor;
  uint32_t limit;
  int32_t comparison_cursor;
  uint64_t read_cursor;
  uint64_t position_difference;
  uint64_t count_before;
};

struct RangeAdvance {
  uint64_t start;
  uint64_t prior_limit;
  uint64_t end;
  uint64_t limit;
};

struct RangeConsume {
  uint64_t first_small;
  uint64_t remaining_small;
  uint64_t remaining_large;
  uint64_t final_remaining_before;
  uint64_t final_start_before;
  uint64_t final_start;
  uint64_t final_remaining;
};

struct BufferResize {
  uint64_t cursor;
  uint64_t segment_base;
  uint64_t initial_cursor;
  uint64_t target_or_step;
  uint64_t latest_step;
  uint64_t latest_target;
  bool wrote_entries;
};

struct LayoutSlot {
  uint32_t tested;
  uint32_t flags;
  uint32_t stage;
};

struct CounterStatus {
  uint32_t limit;
  uint32_t count;
  uint32_t owner;
  bool compared_owner;
  bool active;
};

struct MenuSlot {
  uint32_t position;
  uint32_t cursor;
  uint32_t tag;
  uint32_t result_tag;
  uint32_t value;
  uint8_t stage;
};

struct WidgetCallback {
  uint32_t receiver;
  uint32_t owner;
  uint32_t table;
  uint32_t target;
};

struct TextFrameResult {
  uint64_t elapsed;
  uint64_t completed;
  bool timeout;
  bool more;
};

extern "C" {
uint32_t fable2_ui_script_descriptor_size(uint32_t);
ScriptDescriptorNode fable2_ui_create_script_descriptor(
    uint8_t*, uint32_t, uint64_t, uint32_t, uint32_t, uint32_t);
ScriptDescriptorLink fable2_ui_find_script_descriptor_link(uint8_t*, uint64_t, uint32_t);
ScriptDescriptorRecolor fable2_ui_recolor_script_descriptor(uint8_t*, uint32_t, uint32_t);
InstalledScriptDescriptor fable2_ui_insert_script_descriptor(
    uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_render_queue_pending(uint8_t*, uint32_t);
void fable2_ui_destroy_widget(void*, ReleaseRequest (*)(void*), void (*)(void*, uint64_t, bool));
ScriptResult fable2_ui_append_script_word(uint8_t*, uint32_t, uint32_t);
ScriptResult fable2_ui_append_script_float(uint8_t*, uint32_t, double);
ScriptResult fable2_ui_append_script_absolute(uint8_t*, uint32_t, double);
ScriptResult fable2_ui_append_script_square_root(uint8_t*, uint32_t, double);
ScriptResult fable2_ui_append_script_scaled(uint8_t*, uint32_t, double, uint32_t);
ScriptPair fable2_ui_append_script_fraction(uint8_t*, uint32_t, double, double);
ScriptPair fable2_ui_append_script_mantissa(uint8_t*, uint32_t, uint32_t, double);
double fable2_ui_script_bound(void*, int32_t, double, bool, bool (*)(void*, int32_t, double, double*));
ScriptRandomSample fable2_ui_script_random_sample(uint8_t*, uint32_t, uint32_t, uint64_t);
ScriptRandomRange fable2_ui_scale_script_random(uint8_t*, uint32_t, uint64_t, uint64_t, bool, double);
ScriptRandomResult fable2_ui_append_script_random(uint8_t*, uint32_t, double, double);
void fable2_ui_register_script_math(void*, bool (*)(void*, MathLibraryStep, int64_t));
ScriptResult fable2_ui_append_script_math_constant(uint8_t*, uint32_t, MathLibraryStep);
void fable2_ui_seed_script_random(void*, bool (*)(void*, uint64_t*), void (*)(void*, uint64_t));
ScriptClock fable2_ui_append_script_clock(uint8_t*, uint32_t, uint32_t, int32_t);
uint32_t fable2_ui_initialize_handle(uint8_t*, uint32_t);
uint32_t fable2_ui_handle_virtual(uint8_t*, uint32_t);
void fable2_ui_handle_store(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_handle_callback(uint8_t*, uint32_t);
uint32_t fable2_ui_handle_read(uint8_t*, uint32_t, bool);
uint32_t fable2_ui_destroy_handle(uint8_t*, uint32_t);
uint32_t fable2_ui_initialize_owned_handle(uint8_t*, uint32_t);
HandleBatch fable2_ui_handle_batch(uint8_t*, uint32_t);
uint64_t fable2_ui_sum_widget_callbacks(void*, uint64_t, bool (*)(void*, uint64_t, uint64_t, uint64_t*));
WidgetChildSpan fable2_ui_widget_child_span(uint8_t*, uint32_t);
void fable2_ui_dispatch_widget_children(uint8_t*, uint32_t, uint64_t, uint32_t, void*,
                                         bool (*)(void*, WidgetCallback),
                                         void (*)(void*, uint64_t, WidgetChildSpan));
WidgetTransform fable2_ui_widget_transform(uint8_t*, uint32_t);
uint64_t fable2_ui_widget_control_storage(uint64_t);
uint8_t fable2_ui_widget_control_modified(uint8_t*, uint32_t);
void fable2_ui_visit_control_children(uint8_t*, uint32_t, uint32_t, bool, bool, void*,
                                      ControlVisit (*)(void*, ControlChildAction, uint32_t));
ScriptRegistration fable2_ui_script_registration(int64_t, int32_t, uint32_t, bool);
void fable2_ui_register_script_service(
    void*, bool (*)(void*, uint32_t, const ScriptServiceCommand*));
ScriptServicePair fable2_ui_push_script_service_pair(uint8_t*, uint32_t, bool);
ScriptCoroutineCollector fable2_ui_script_collector(uint8_t*, uint32_t);
ScriptCoroutineArgument fable2_ui_begin_script_coroutine(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptCoroutineTransfer fable2_ui_finish_script_coroutine(uint8_t*, uint32_t, uint32_t, uint64_t);
ScriptCoroutineWrapper fable2_ui_script_coroutine_wrapper();
ScriptResumeRange fable2_ui_script_resume_range(uint8_t*, uint32_t);
ScriptResumeStack fable2_ui_rebase_script_resume(uint8_t*, uint32_t, int32_t);
ScriptCoroutineResumeArguments fable2_ui_script_coroutine_resume_arguments(uint8_t*, uint32_t, uint32_t);
void fable2_ui_script_coroutine_resume(
    void*, bool (*)(void*, ScriptCoroutineResumeStep, int32_t*));
ScriptCoroutineStatusInput fable2_ui_script_coroutine_status_input(uint8_t*, uint32_t, uint64_t);
ScriptCoroutineStatus fable2_ui_script_coroutine_status(uint8_t*, uint32_t, uint32_t);
ScriptCoroutineSlots fable2_ui_script_coroutine_slots(uint8_t*, uint32_t);
ScriptCoroutineEligibility fable2_ui_script_coroutine_eligibility(uint8_t*, uint32_t);
ScriptCoroutineDispatchOutcome fable2_ui_script_coroutine_dispatch_outcome(uint8_t*, uint32_t, uint32_t, int32_t);
ScriptCoroutineResultFlag fable2_ui_script_coroutine_result_flag(uint8_t*, uint32_t, uint64_t);
ScriptProxyStack fable2_ui_prepare_script_proxy_stack(uint8_t*, uint32_t);
ScriptProxyModeChoice fable2_ui_script_proxy_mode(uint8_t*, uint32_t, uint64_t);
ScriptProxyRegistration fable2_ui_prepare_script_proxy_registration(uint8_t*, uint32_t);
uint64_t fable2_ui_script_step_top(uint8_t*, uint32_t, int32_t);
ScriptExitArgument fable2_ui_script_exit_argument(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_script_service_name(uint32_t);
void fable2_ui_clear_script_service(uint8_t*, uint32_t);
uint64_t fable2_ui_script_handle_type(int32_t);
ScriptHandleDescription fable2_ui_script_handle_description(uint8_t*, uint32_t);
ScriptHandle fable2_ui_read_script_handle(uint8_t*, uint32_t);
uint32_t fable2_ui_close_script_handle(uint8_t*, uint32_t, uint32_t);
ScriptHandleCallback fable2_ui_script_handle_callback(uint8_t*, uint32_t);
ScriptHandleInput fable2_ui_script_handle_input(uint8_t*, uint32_t, uint32_t);
ScriptHandleSlot fable2_ui_script_handle_slot(uint32_t, uint64_t, uint32_t);
ScriptResult fable2_ui_script_service_result(uint8_t*, uint32_t, bool);
ServiceErrorSlot fable2_ui_service_error_slot(uint8_t*, uint32_t);
ServiceErrorCollection fable2_ui_service_error_collection(uint8_t*, uint32_t);
ScriptHandleIteration fable2_ui_script_handle_iteration(uint8_t*, uint32_t, uint32_t);
HandleScopeArgument fable2_ui_handle_scope_argument(uint8_t*, uint32_t, uint32_t);
ScriptFileArgument fable2_ui_script_file_argument(uint8_t*, uint32_t, uint64_t);
void fable2_ui_store_script_handle(uint8_t*, uint32_t, uint32_t);
HandleScopeAddress fable2_ui_handle_scope_address(uint8_t*, uint32_t, uint32_t);
HandleScopeValue fable2_ui_copy_script_stack_value(uint8_t*, uint32_t, uint32_t);
void fable2_ui_register_script_package_loaders(uint8_t*, uint64_t, void*, bool (*)(void*, uint64_t, uint32_t));
uint64_t fable2_ui_register_script_file_functions(
    uint8_t*, uint64_t, void*, bool (*)(void*, uint64_t, uint32_t, uint32_t));
HandleScopeValue fable2_ui_handle_scope_push(uint8_t*, uint32_t, uint32_t);
HandleScopeEnvironment fable2_ui_handle_scope_environment(uint8_t*, uint32_t);
uint64_t fable2_ui_handle_scope_name(uint32_t);
ScriptFileIteratorClose fable2_ui_prepare_script_file_iterator_close(uint8_t*, uint32_t);
ScriptFileFormat fable2_ui_script_file_read_format(uint8_t*, uint32_t);
uint32_t fable2_ui_script_file_format_prefix(uint8_t*, uint32_t);
uint64_t fable2_ui_mark_script_file_read_missing(uint8_t*, uint32_t);
uint32_t fable2_ui_script_file_status_bits(uint32_t);
ScriptFileLine fable2_ui_script_file_line(uint8_t*, uint32_t);
ScriptFileChunk fable2_ui_script_file_chunk(uint8_t*, uint32_t, uint64_t, uint64_t);
PushedString fable2_ui_string_push_run(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
ArgumentStack fable2_ui_script_argument_stack(uint8_t*, uint32_t);
uint32_t fable2_ui_format_cstring_length(uint8_t*, uint32_t);
void fable2_ui_write_script_value(uint8_t*, uint32_t, uint32_t, uint32_t);
struct ScriptTableSortActions {
  bool (*prepare)(void*, uint64_t, uint64_t);
  int32_t (*scan)(void*, uint64_t, bool);
  bool (*exchange)(void*, uint64_t, uint64_t, bool);
  bool (*recurse)(void*, uint64_t, uint64_t, uint64_t, bool);
};
void fable2_ui_sort_script_table(void*, const ScriptTableSortActions*, uint64_t, uint64_t);
uint32_t fable2_ui_normalize_script_sort_stack(uint8_t*, uint32_t);
bool fable2_ui_visit_script_table(void*, int32_t, int32_t, bool, uint32_t (*)(void*, int32_t));
void fable2_ui_shift_script_table_entries(void*, uint64_t, int32_t, bool, bool (*)(void*, uint64_t, uint64_t));
uint32_t fable2_ui_set_script_package_stack_tag(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_script_package_guard_value(uint8_t*, uint32_t, uint32_t);
ScriptPackagePathEntry fable2_ui_script_package_path_entry(uint8_t*, uint64_t);
uint64_t fable2_ui_script_module_symbol_start(uint64_t, uint64_t);
ScriptLibraryLookup fable2_ui_script_library_lookup(uint8_t*, uint32_t);
ScriptDateName fable2_ui_script_date_name(uint32_t);
ScriptDateField fable2_ui_script_date_field(uint8_t*, uint32_t, uint32_t);
ScriptDateText fable2_ui_compare_script_date_text(uint8_t*, uint64_t, uint64_t);
ScriptResult fable2_ui_append_script_date_dst(uint8_t*, uint32_t, bool);
ScriptFirstArgumentStack fable2_ui_normalize_script_first_argument(uint8_t*, uint32_t);
uint32_t fable2_ui_string_buffer_init(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_string_buffer_put(uint8_t*, uint32_t, uint32_t);
int64_t fable2_ui_script_time_integer(double);
double fable2_ui_script_file_number(uint8_t*, uint32_t);
bool fable2_ui_write_script_file(void*, int64_t, uint64_t, bool (*)(void*, int64_t, uint64_t, bool*));
ScriptFileSlot fable2_ui_script_file_slot(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_script_file_tag(uint8_t*, uint32_t);
ScriptFileOption fable2_ui_script_file_option(uint8_t*, uint32_t, uint32_t);
DefaultScriptFileName fable2_ui_default_script_file_name(uint8_t*, uint32_t);
ScriptFinalizers fable2_ui_script_pending_finalizers(uint8_t*, uint32_t);
ScriptNodeStep fable2_ui_script_node_step(uint8_t*, uint32_t, uint64_t, uint64_t);
ScriptCacheDispatch fable2_ui_script_cache_dispatch(uint8_t*, uint32_t);
void fable2_ui_script_store_dispatch(uint8_t*, uint32_t, uint32_t);
ScriptIndexedResult fable2_ui_script_index_result(uint8_t*, uint32_t, uint32_t);
void fable2_ui_script_store_format_args(uint8_t*, uint32_t, const uint64_t*);
uint32_t fable2_ui_script_varargs_cursor(uint8_t*, uint32_t);
ScriptFinalizerRemoval fable2_ui_unlink_script_finalizer(uint8_t*, uint32_t);
ScriptFinalizerMethod fable2_ui_script_finalizer_method(uint8_t*, uint32_t);
ScriptFinalizerCall fable2_ui_prepare_script_finalizer(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
void fable2_ui_restore_script_finalizer(uint8_t*, uint32_t, uint32_t, uint32_t, uint8_t);
ScriptThresholdArguments fable2_ui_script_threshold_arguments(uint8_t*, uint32_t);
ScriptModuleValue fable2_ui_assign_script_module(uint8_t*, uint32_t, uint32_t);
ScriptNodeDispatch fable2_ui_begin_script_node_dispatch(uint8_t*, uint32_t, uint32_t);
ScriptNodeLink fable2_ui_link_script_node(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptNodeTableSize fable2_ui_script_node_table_size(uint8_t*, uint32_t, bool);
ScriptNodeClosureSize fable2_ui_script_node_closure_size(uint8_t*, uint32_t);
ScriptNodeThreadSize fable2_ui_script_node_thread_size(uint8_t*, uint32_t);
ScriptNodePrototypeSize fable2_ui_script_node_prototype_size(uint8_t*, uint32_t);
ScriptTernaryCall fable2_ui_prepare_script_ternary_call(uint8_t*, uint32_t, uint64_t, uint32_t, uint32_t, uint32_t);
ScriptTernaryGrowth fable2_ui_script_ternary_growth(uint8_t*, uint32_t);
uint64_t fable2_ui_push_script_ternary_arguments(uint8_t*, uint32_t);
ScriptTernaryResult fable2_ui_collect_script_ternary_result(uint8_t*, uint32_t, uint64_t);
ScriptFileDispatch fable2_ui_script_file_dispatch(uint32_t);
ScriptHookUpdate fable2_ui_update_script_hook_pc(uint8_t*, uint32_t, uint32_t);
ScriptLineEvent fable2_ui_script_line_event(uint8_t*, uint32_t, uint64_t, uint32_t);
ScriptFinalizerList fable2_ui_script_finalizer_list(uint8_t*, uint32_t);
ScriptFinalizerCandidate fable2_ui_script_finalizer_candidate(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_mark_script_finalizer(uint8_t*, uint32_t, uint32_t, uint8_t);
ScriptFinalizerQueue fable2_ui_queue_script_finalizer(uint8_t*, uint32_t, uint32_t, uint32_t, uint8_t, uint64_t);
ScriptGcMark fable2_ui_mark_script_gc_object(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_queue_script_gc_object(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptGcUserdata fable2_ui_mark_script_gc_userdata(uint8_t*, uint32_t);
ScriptGcUpvalue fable2_ui_script_gc_upvalue(uint8_t*, uint32_t);
uint32_t fable2_ui_mark_script_gc_closed_upvalue(uint8_t*, uint32_t);
ScriptRootReset fable2_ui_reset_script_root_lists(uint8_t*, uint32_t);
ScriptRootMark fable2_ui_script_root_mark(uint8_t*, uint32_t);
ScriptRootValue fable2_ui_script_root_value(uint8_t*, uint32_t, uint32_t, bool);
void fable2_ui_finish_script_root_marking(uint8_t*, uint32_t);
ScriptReleasePlan fable2_ui_script_release_plan(uint8_t*, uint32_t, uint32_t);
ScriptStringRelease fable2_ui_script_release_string(uint8_t*, uint32_t, uint32_t);
ScriptTableRelease fable2_ui_script_release_table_buffer(uint8_t*, uint32_t, bool, uint32_t);
ScriptClosureRelease fable2_ui_script_release_closure(uint8_t*, uint32_t);
ScriptUpvalueRelease fable2_ui_script_release_upvalue(uint8_t*, uint32_t);
void fable2_ui_clear_weak_script_tables(uint8_t*, uint32_t, ScriptWeakTableState*);
ScriptSweepState fable2_ui_script_sweep_start(uint8_t*, uint32_t, uint32_t);
ScriptSweepChildren fable2_ui_script_sweep_children(uint8_t*, uint32_t);
ScriptSweepMark fable2_ui_script_sweep_mark(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptSweepUnlink fable2_ui_script_sweep_unlink(uint8_t*, uint32_t, uint32_t, uint32_t);
ResetLinks fable2_ui_reset_tree(uint8_t*, uint32_t);
GlyphInterpolation fable2_ui_glyph_interpolate(float, float, uint32_t, uint32_t);
uint32_t fable2_ui_read_property(const uint8_t*, bool);
void fable2_ui_write_property(uint8_t*, uint32_t, bool);
double fable2_ui_expand_float(uint32_t);
RingRecordScratch fable2_ui_prepare_ring_record(uint8_t*, uint32_t, uint32_t, uint32_t,
                                                uint32_t, uint32_t, uint8_t, uint8_t, bool);
uint32_t fable2_ui_copy_ring_record(uint8_t*, uint32_t, uint32_t);
RingRecord fable2_ui_take_ring_record(uint8_t*, uint32_t);
RangeAdvance fable2_ui_advance_ranges(uint8_t*, uint32_t, uint64_t);
RangeConsume fable2_ui_consume_ranges(uint8_t*, uint32_t, uint64_t);
BufferResize fable2_ui_resize_buffer(uint8_t*, uint32_t, int32_t);
LayoutSlot fable2_ui_layout_slot(uint8_t*, uint32_t);
CounterStatus fable2_ui_counter_status(uint8_t*, uint32_t);
MenuSlot fable2_ui_menu_slot(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_init_text_record(uint8_t*, uint32_t, uint32_t, uint32_t);
WidgetCallback fable2_ui_widget_callback(uint8_t*, uint32_t, uint32_t, bool, uint32_t);
WidgetCallback fable2_ui_widget_method(uint8_t*, uint32_t, uint32_t);
void fable2_ui_bind_method_record(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, bool);
void fable2_ui_erase_tree_branch(uint8_t*, uint64_t, uint32_t, void*,
                                void (*)(void*, uint64_t, uint8_t),
                                bool (*)(void*, uint32_t),
                                bool (*)(void*, uint64_t, uint32_t));
uint32_t fable2_ui_text_batch_size(uint32_t, uint32_t);
TextFrameResult fable2_ui_text_frame_step(uint64_t, uint64_t, uint32_t, uint64_t, uint32_t);
}

// This frame is visible to the guest allocator and the recompiled callback.
struct UiFlow {
  PPCContext& ctx;
  uint8_t* base;

  void EnterFrame(bool preserve_r30, uint32_t extra = 0) const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    if (preserve_r30) {
      REX_STORE_U64(ctx.r1.u32 - 24, ctx.r30.u64);
    }
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    const uint32_t frame = ctx.r1.u32 - (preserve_r30 ? 112 : 96) - extra;
    REX_STORE_U32(frame, ctx.r1.u32);
    ctx.r1.u32 = frame;
  }

  void LeaveFrame(bool preserve_r30) const {
    ctx.r1.u64 += preserve_r30 ? 112 : 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
    if (preserve_r30) {
      ctx.r30.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
    }
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void DestroyMember(PPCFunc* destroy, PPCFunc* release, uint32_t destroy_resume,
                     uint32_t release_resume, int32_t upper, int32_t offset,
                     uint32_t address_offset, bool bind_before) const {
    const EmbeddedMember member{upper, offset, address_offset, bind_before};
    Destroy(destroy, release, destroy_resume, release_resume, &member);
  }

  void Destroy(PPCFunc* destroy, PPCFunc* release, uint32_t destroy_resume,
               uint32_t release_resume, const EmbeddedMember* member = nullptr) const {
    EnterFrame(true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    if (member) {
      ctx.r3.u64 = ctx.r31.u64 + member->address_offset;
      if (member->bind_before) {
        ctx.r11.s64 = member->upper;
        ctx.r10.s64 = ctx.r11.s64 + member->offset;
        StoreWord(ctx.r31.u32, 0, ctx.r10.u32);
      }
    }
    struct Calls {
      const UiFlow& flow;
      PPCFunc* destroy;
      PPCFunc* release;
      uint32_t destroy_resume;
      uint32_t release_resume;
      const EmbeddedMember* member;
      std::exception_ptr failure;

      bool Invoke(PPCFunc* call) {
        try {
          call(flow.ctx, flow.base);
          return true;
        } catch (...) {
          failure = std::current_exception();
          return false;
        }
      }
    } calls{*this, destroy, release, destroy_resume, release_resume, member, {}};

    fable2_ui_destroy_widget(
        &calls,
        [](void* opaque) -> ReleaseRequest {
          auto& calls = *static_cast<Calls*>(opaque);
          auto& ctx = calls.flow.ctx;
          ctx.lr = calls.destroy_resume;
          const bool completed = calls.Invoke(calls.destroy);
          return {ctx.r31.u64, ctx.r30.u32, completed};
        },
        [](void* opaque, uint64_t object, bool free_storage) {
          auto& calls = *static_cast<Calls*>(opaque);
          auto& ctx = calls.flow.ctx;
          if (!calls.member) {
            ctx.r11.u64 = free_storage;
          } else if (calls.member->bind_before) {
            ctx.r9.u64 = free_storage;
          } else {
            const auto& member = *calls.member;
            ctx.r11.s64 = member.upper;
            ctx.r10.u64 = free_storage;
            ctx.r9.s64 = ctx.r11.s64 + member.offset;
            calls.flow.StoreWord(ctx.r31.u32, 0, ctx.r9.u32);
          }
          ctx.r3.u64 = object;
          ctx.cr6.compare<uint32_t>(free_storage, 0, ctx.xer);
          if (free_storage) {
            ctx.lr = calls.release_resume;
            if (calls.Invoke(calls.release)) {
              ctx.r3.u64 = ctx.r31.u64;
            }
          }
        });
    if (calls.failure) {
      std::rethrow_exception(calls.failure);
    }
    LeaveFrame(true);
  }

  uint8_t* Field(uint32_t address, uint32_t offset = 0) const {
    const uint32_t effective = address + offset;
    return REX_RAW_ADDR(effective);
  }

  uint32_t Word(uint32_t address, uint32_t offset = 0) const {
    return fable2_ui_read_property(Field(address, offset), false);
  }

  void StoreWord(uint32_t address, uint32_t offset, uint32_t value) const {
    fable2_ui_write_property(Field(address, offset), value, false);
  }

  void AppendFloatResult(PPCFunc* evaluate, uint32_t argument_resume,
                         uint32_t result_resume) const {
    EnterFrame(false);
    ctx.r4.u64 = 1;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.lr = argument_resume;
    ProcessAndGetPointerAndProcess_821885C0(ctx, base);
    ctx.lr = result_resume;
    evaluate(ctx, base);

    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f1.f64);
    ctx.f0.f64 = result.value;
    ctx.r10.u64 = 3;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = result.cursor;
    ctx.r9.u64 = result.advanced;
    LeaveFrame(false);
  }

  void AppendNativeFloat(ScriptResult (*append)(uint8_t*, uint32_t, double),
                         uint32_t read_resume) const {
    EnterFrame(false);
    ctx.r4.u64 = 1;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.lr = read_resume;
    ProcessAndGetPointerAndProcess_821885C0(ctx, base);
    ctx.fpscr.disableFlushMode();
    CommitFloat(append(base, ctx.r31.u32, ctx.f1.f64));
    LeaveFrame(false);
  }

  void CommitFloat(const ScriptResult& result) const {
    ctx.f0.f64 = result.value;
    ctx.r10.u64 = 3;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = result.cursor;
    ctx.r9.u64 = result.advanced;
  }

  void AppendScaledFloat(uint32_t coefficient, uint32_t read_resume) const {
    EnterFrame(false);
    ctx.r4.u64 = 1;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.lr = read_resume;
    ProcessAndGetPointerAndProcess_821885C0(ctx, base);
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_append_script_scaled(base, ctx.r31.u32, ctx.f1.f64,
                                                        coefficient);
    ctx.f0.f64 = result.value;
    ctx.r10.u64 = result.initial_cursor;
    ctx.r9.u64 = 3;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = result.cursor;
    ctx.r8.u64 = result.advanced;
    LeaveFrame(false);
  }

  void AppendSplitFloat(bool exponent, uint32_t read_resume, uint32_t split_resume) const {
    EnterFrame(true, exponent ? 16 : 0);
    ctx.r4.u64 = 1;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r1.u64 + 80;
    ctx.lr = read_resume;
    ProcessAndGetPointerAndProcess_821885C0(ctx, base);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.lr = split_resume;
    if (exponent) {
      sub_82CA8E88(ctx, base);
      ctx.fpscr.disableFlushMode();
      const auto result = fable2_ui_append_script_mantissa(base, ctx.r31.u32, ctx.r1.u32,
                                                           ctx.f1.f64);
      ctx.f0.f64 = result.first;
      ctx.f13.s64 = result.exponent;
      ctx.f12.f64 = static_cast<double>(result.exponent);
      ctx.f11.f64 = result.second;
      ctx.r10.u64 = 3;
      ctx.r9.u64 = static_cast<uint32_t>(result.exponent);
      ctx.r8.s64 = result.exponent;
      ctx.r7.u64 = result.advanced;
      ctx.r11.u64 = result.cursor;
      ctx.r1.u64 += 16;
    } else {
      sub_82CA8C58(ctx, base);
      ctx.fpscr.disableFlushMode();
      ctx.f0.u64 = REX_LOAD_U64(ctx.r1.u32 + 80);
      const auto result = fable2_ui_append_script_fraction(base, ctx.r31.u32, ctx.f0.f64,
                                                           ctx.f1.f64);
      ctx.f13.f64 = result.first;
      ctx.f12.f64 = result.second;
      ctx.r10.u64 = result.advanced;
      ctx.r11.u64 = result.cursor;
    }
    ctx.r3.u64 = 2;
    LeaveFrame(true);
  }

  void AppendExponentFloat() const {
    EnterFrame(true);
    ctx.r4.u64 = 2;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.lr = 0x82BD1A70;
    ProcessAndReadOrResolveValue_82BC6F00(ctx, base);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.lr = 0x82BD1A80;
    ProcessAndGetPointerAndProcess_821885C0(ctx, base);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.lr = 0x82BD1A88;
    ProcessAndProcessAndProcess898_8227A818(ctx, base);
    ctx.fpscr.disableFlushMode();
    CommitFloat(fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f1.f64));
    LeaveFrame(true);
  }

  void AppendFloatBound(bool maximum, uint32_t save_resume, uint32_t first_resume,
                        uint32_t next_resume) const {
    ctx.r12.u64 = ctx.lr;
    ctx.lr = save_resume;
    __savegprlr_29(ctx, base);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 40, ctx.f31.u64);
    const uint32_t frame = ctx.r1.u32 - 128;
    REX_STORE_U32(frame, ctx.r1.u32);
    ctx.r1.u32 = frame;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r4.u64 = 1;
    ctx.r11.u64 = Word(ctx.r30.u32, 12);
    ctx.r10.u64 = Word(ctx.r30.u32, 8);
    ctx.r9.u64 = ctx.r10.u64 - ctx.r11.u64;
    ctx.xer.ca = ctx.r9.s32 < 0 && (ctx.r9.u32 & 7) != 0;
    ctx.r29.s64 = ctx.r9.s32 >> 3;
    ctx.lr = first_resume;
    ProcessAndGetPointerAndProcess_821885C0(ctx, base);
    ctx.fpscr.disableFlushMode();
    ctx.f31.f64 = ctx.f1.f64;
    ctx.r31.u64 = 2;
    ctx.cr6.compare<int32_t>(ctx.r29.s32, 2, ctx.xer);

    struct ReadBound {
      const UiFlow& flow;
      uint32_t resume;
      std::exception_ptr failure;
    } adapter{*this, next_resume, nullptr};
    const double bound = fable2_ui_script_bound(
        &adapter, ctx.r29.s32, ctx.f31.f64, maximum,
        [](void* opaque, int32_t index, double previous, double* value) {
          auto& read = *static_cast<ReadBound*>(opaque);
          auto& registers = read.flow.ctx;
          registers.f31.f64 = previous;
          if (index != 2) {
            registers.cr6.compare<int32_t>(index, registers.r29.s32, registers.xer);
          }
          registers.r31.s64 = index;
          registers.r4.u64 = registers.r31.u64;
          registers.r3.u64 = registers.r30.u64;
          registers.lr = read.resume;
          try {
            ProcessAndGetPointerAndProcess_821885C0(registers, read.flow.base);
          } catch (...) {
            read.failure = std::current_exception();
            return false;
          }
          registers.fpscr.disableFlushMode();
          *value = registers.f1.f64;
          return true;
        });
    if (adapter.failure) {
      std::rethrow_exception(adapter.failure);
    }
    if (ctx.r29.s32 >= 2) {
      ctx.r31.s64 = ctx.r29.s64 + 1;
      ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r29.s32, ctx.xer);
    }
    const auto result = fable2_ui_append_script_float(base, ctx.r30.u32, bound);
    ctx.r10.u64 = 3;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = result.cursor;
    ctx.r9.u64 = result.advanced;
    ctx.r1.u64 += 128;
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 40);
    __restgprlr_29(ctx, base);
  }

  void AppendRandom() const {
    ctx.r12.u64 = ctx.lr;
    ctx.lr = 0x82BD1BF0;
    __savegprlr_29(ctx, base);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 40, ctx.f31.u64);
    const uint32_t frame = ctx.r1.u32 - 144;
    REX_STORE_U32(frame, ctx.r1.u32);
    ctx.r1.u32 = frame;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.lr = 0x82BD1C00;
    ProcessAndProcessAndProcess1109_82CA3B80(ctx, base);
    ctx.fpscr.disableFlushMode();

    const auto sample = fable2_ui_script_random_sample(base, ctx.r31.u32, ctx.r1.u32, ctx.r3.u64);
    ctx.r4.u64 = sample.stack_delta;
    ctx.r5.s64 = sample.integral;
    ctx.r6.u64 = sample.residue;
    ctx.r7.u64 = sample.modulus;
    ctx.r8.u64 = sample.quotient_bits;
    ctx.r9.s64 = static_cast<int32_t>(sample.arguments);
    ctx.r10.u64 = sample.cursor;
    ctx.r11.u64 = sample.quotient;
    ctx.xer.ca = sample.carry;
    ctx.cr6.compare<uint32_t>(sample.arguments, 1, ctx.xer);
    ctx.f0.f64 = sample.scale;
    ctx.f13.s64 = sample.integral;
    ctx.f12.f64 = static_cast<double>(sample.integral);
    ctx.f11.f64 = sample.rounded;
    ctx.f31.f64 = sample.random;

    if (ctx.cr6.lt) {
      const auto result = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f31.f64);
      ctx.r3.u64 = 1;
      ctx.r11.u64 = result.cursor;
      ctx.r10.u64 = result.advanced;
    } else {
      ctx.r3.u64 = ctx.r31.u64;
      if (ctx.cr6.eq) {
        AppendBoundedRandom(false);
      } else {
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, 3, ctx.xer);
        if (ctx.cr6.lt) {
          AppendBoundedRandom(true);
        } else {
          ctx.r11.s64 = -2112946176;
          ctx.r4.s64 = ctx.r11.s64 + 10288;
          ctx.lr = 0x82BD1C80;
          ProcessAndProcessAndProcess154_82BC6A18(ctx, base);
        }
      }
    }
    ctx.r1.u64 += 144;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 40);
    __restgprlr_29(ctx, base);
  }

  void AppendBoundedRandom(bool interval) const {
    ctx.r4.u64 = 1;
    ctx.lr = interval ? 0x82BD1C94 : 0x82BD1D34;
    ProcessAndReadOrResolveValue_82BC6F00(ctx, base);
    ctx.r30.u64 = ctx.r3.u64;
    bool invalid;
    if (interval) {
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.lr = 0x82BD1CA4;
      ProcessAndReadOrResolveValue_82BC6F00(ctx, base);
      ctx.r29.u64 = ctx.r3.u64;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r29.s32, ctx.xer);
      invalid = ctx.cr6.gt;
    } else {
      ctx.cr6.compare<int32_t>(ctx.r30.s32, 1, ctx.xer);
      invalid = ctx.cr6.lt;
    }
    if (invalid) {
      ctx.r11.s64 = -2112946176;
      ctx.r4.u64 = interval ? 2 : 1;
      ctx.r5.s64 = ctx.r11.s64 + 10268;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.lr = interval ? 0x82BD1CC4 : 0x82BD1D54;
      sub_82BC67F0(ctx, base);
    }
    ctx.fpscr.disableFlushMode();
    const auto range = fable2_ui_scale_script_random(base, ctx.r1.u32, ctx.r30.u64, ctx.r29.u64,
                                                     interval, ctx.f31.f64);
    ctx.r11.u64 = interval ? range.span : range.integral;
    if (interval) {
      ctx.r10.s64 = range.integral;
    }
    ctx.f0.s64 = range.integral;
    ctx.f13.f64 = range.expanded;
    ctx.f12.f64 = range.rounded;
    ctx.f1.f64 = range.scaled;
    ctx.lr = interval ? 0x82BD1CE8 : 0x82BD1D70;
    ComputeWrapped_8222C3E8(ctx, base);
    ctx.fpscr.disableFlushMode();

    if (interval) {
      ctx.r9.s64 = ctx.r30.s32;
      REX_STORE_U64(ctx.r1.u32 + 96, ctx.r9.u64);
      ctx.f11.s64 = ctx.r9.s64;
      ctx.f10.f64 = static_cast<double>(ctx.r9.s64);
      const auto result = fable2_ui_append_script_random(base, ctx.r31.u32, ctx.f1.f64, ctx.f10.f64);
      ctx.f9.f64 = result.wide;
      ctx.f8.f64 = result.script.value;
      ctx.r8.u64 = result.script.initial_cursor;
      ctx.r7.u64 = 3;
      ctx.r6.u64 = result.script.advanced;
      ctx.r11.u64 = result.script.cursor;
    } else {
      ctx.r10.s64 = -2113273856;
      ctx.f0.u64 = REX_LOAD_U64(ctx.r10.u32 - 40);
      const auto result = fable2_ui_append_script_random(base, ctx.r31.u32, ctx.f1.f64, ctx.f0.f64);
      ctx.f11.f64 = result.wide;
      ctx.f10.f64 = result.script.value;
      ctx.r9.u64 = result.script.initial_cursor;
      ctx.r8.u64 = 3;
      ctx.r7.u64 = result.script.advanced;
      ctx.r11.u64 = result.script.cursor;
    }
    ctx.r3.u64 = 1;
  }

  void SeedRandom() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    const uint32_t frame = ctx.r1.u32 - 96;
    REX_STORE_U32(frame, ctx.r1.u32);
    ctx.r1.u32 = frame;
    struct SeedCall {
      const UiFlow& flow;
      std::exception_ptr failure;
    } state{*this, nullptr};
    fable2_ui_seed_script_random(
        &state,
        [](void* opaque, uint64_t* seed) {
          auto& call = *static_cast<SeedCall*>(opaque);
          const auto& flow = call.flow;
          flow.ctx.r4.u64 = 1;
          flow.ctx.lr = 0x82BD1DEC;
          try {
            ProcessAndReadOrResolveValue_82BC6F00(flow.ctx, flow.base);
          } catch (...) {
            call.failure = std::current_exception();
            return false;
          }
          *seed = flow.ctx.r3.u64;
          return true;
        },
        [](void* opaque, uint64_t seed) {
          auto& call = *static_cast<SeedCall*>(opaque);
          const auto& flow = call.flow;
          flow.ctx.r3.u64 = seed;
          flow.ctx.lr = 0x82BD1DF0;
          try {
            ProcessAndProcessAndProcess119_82CA3B50(flow.ctx, flow.base);
          } catch (...) {
            call.failure = std::current_exception();
          }
        });
    if (state.failure) {
      std::rethrow_exception(state.failure);
    }
    ctx.r3.u64 = 0;
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void CreateScriptProxy() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    const auto stack = fable2_ui_prepare_script_proxy_stack(base, ctx.r31.u32);
    ctx.r11.u64 = stack.top;
    ctx.r10.u64 = stack.filled ? 0 : stack.initial_top;
    ctx.r9.u64 = stack.advance;
    if (stack.filled) {
      ctx.r8.u64 = stack.compared_top;
      ctx.r7.u64 = stack.bound;
    }
    ctx.cr6.compare<uint32_t>(stack.compared_top, static_cast<uint32_t>(stack.bound), ctx.xer);
    ctx.r4.u64 = 0;
    frame.Call(ProcessAndDispatchAndProcess_82BC6558, 0x82BD711C);

    constexpr int64_t kNoValue = -2113339392 + 1876;
    const auto choice = fable2_ui_script_proxy_mode(base, ctx.r31.u32, kNoValue);
    ctx.r11.u64 = choice.argument_or_tag;
    ctx.r10.u64 = choice.slot_or_boolean;
    ctx.r9.u64 = choice.top;
    ctx.r8.u64 = choice.tag;
    ctx.r7.s64 = kNoValue;
    if (choice.signed_comparison) {
      ctx.cr6.compare<int32_t>(choice.compare_left, choice.compare_right, ctx.xer);
    } else {
      ctx.cr6.compare<uint32_t>(choice.compare_left, choice.compare_right, ctx.xer);
    }
    switch (choice.mode) {
      case ScriptProxyMode::Bare:
        break;
      case ScriptProxyMode::NewMetatable:
        RegisterScriptProxyMetatable(frame);
        break;
      case ScriptProxyMode::ExistingMetatable:
        ReuseScriptProxyMetatable(frame);
        break;
    }
    if (choice.mode != ScriptProxyMode::Bare) {
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndDispatchByType_82BC5FF0, 0x82BD723C);
    }
    ctx.r3.u64 = 1;
    frame.LeaveInline(96, false);
  }

  void RegisterScriptProxyMetatable(const fable2::ui::GuestFrame& frame) const {
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndAppendNode_82BC5CD8, 0x82BD7188);
    const auto registration = fable2_ui_prepare_script_proxy_registration(base, ctx.r31.u32);
    ctx.r11.u64 = registration.cursor;
    ctx.r10.u64 = 1;
    ctx.r9.u64 = registration.payload;
    ctx.r8.u64 = registration.tag;
    ctx.r7.u64 = registration.advanced;
    ctx.r4.s64 = -10003;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndDispatchIndexedValue_822A5E98, 0x82BD71CC);
  }

  void ReuseScriptProxyMetatable(const fable2::ui::GuestFrame& frame) const {
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndLookupIndexedPointer_82BC5D40, 0x82BD71DC);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.s64 = -10003;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndDispatchValue_82BC5C88, 0x82BD71F0);
      ctx.r4.s64 = -1;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BC5A30, 0x82BD71FC);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    }
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -2112946176;
      ctx.r4.u64 = 1;
      ctx.r5.u64 = fable2_ui_script_service_name(9000);
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BC67F0, 0x82BD7224);
    }
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndLookupIndexedPointer_82BC5D40, 0x82BD7230);
  }

  void DispatchScriptCoroutine() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BD7260, 144);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BC5510, 0x82BD727C);
    CheckScriptCoroutineCapacity(frame, 9048, 0x82BD7294);

    const auto eligibility = fable2_ui_script_coroutine_eligibility(base, ctx.r31.u32);
    ctx.r11.u64 = eligibility.status;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (eligibility.status == 0) {
      ctx.r11.u64 = eligibility.top;
      ctx.r10.u64 = eligibility.bottom;
      ctx.r9.u64 = eligibility.difference;
      ctx.r8.u64 = eligibility.bytes;
      ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
    }
    if (!eligibility.eligible) {
      ctx.r11.s64 = -2112880640;
      ctx.r5.u64 = 28;
      ctx.r4.s64 = ctx.r11.s64 - 4736;
      ctx.r3.u64 = ctx.r30.u64;
      frame.Call(InsertHashEntry_8219CDA8, 0x82BD72CC);
      ctx.r3.s64 = -1;
      frame.Leave(__restgprlr_29, 144);
      return;
    }

    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r30.u64;
    frame.Call(sub_82265850, 0x82BD72E8);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_822DDF38, 0x82BD72F4);
    const auto outcome = fable2_ui_script_coroutine_dispatch_outcome(
        base, ctx.r31.u32, ctx.r30.u32, ctx.r3.s32);
    if (!outcome.succeeded) {
      const auto& failure = outcome.failure;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r30.u32, ctx.xer);
      if (failure.transferred) {
        ctx.r11.u64 = failure.source;
        ctx.r10.u64 = failure.destination;
        ctx.r9.u64 = failure.destination_top;
        ctx.r8.u64 = failure.payload;
        ctx.r7.u64 = failure.tag;
      }
      ctx.r3.s64 = -1;
      frame.Leave(__restgprlr_29, 144);
      return;
    }

    const auto& range = outcome.range;
    ctx.cr6.compare<int32_t>(ctx.r3.s32, ctx.r3.s32, ctx.xer);
    ctx.r11.u64 = range.top;
    ctx.r10.u64 = range.bottom;
    ctx.r9.u64 = range.difference;
    ctx.xer.ca = range.carry;
    ctx.r29.s64 = range.slots;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r30.u64;
    frame.Call(sub_82BC5510, 0x82BD735C);
    CheckScriptCoroutineCapacity(frame, 9108, 0x82BD7374);
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82265850, 0x82BD7384);
    ctx.r3.u64 = ctx.r29.u64;
    frame.Leave(__restgprlr_29, 144);
  }

  void CheckScriptCoroutineCapacity(const fable2::ui::GuestFrame& frame,
                                    uint32_t name, uint32_t resume) const {
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -2112946176;
      ctx.r3.u64 = ctx.r30.u64;
      ctx.r4.u64 = fable2_ui_script_service_name(name);
      frame.Call(ProcessAndProcessAndProcess154_82BC6A18, resume);
    }
  }

  void ResumeScriptCoroutineWithFlag() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    constexpr int64_t kNoValue = -2113339392 + 1876;
    const auto input = fable2_ui_script_coroutine_status_input(base, ctx.r31.u32, kNoValue);
    ctx.r11.u64 = input.source;
    ctx.r10.u64 = input.tag;
    ctx.r30.u64 = input.thread;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 8, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    }
    if (input.thread == 0) {
      ctx.r11.s64 = -2112946176;
      ctx.r4.u64 = 1;
      ctx.r5.u64 = fable2_ui_script_service_name(9028);
      frame.Call(sub_82BC67F0, 0x82BD73F4);
    }
    const auto range = fable2_ui_script_coroutine_slots(base, ctx.r31.u32);
    ctx.r11.s64 = range.slots;
    ctx.r10.u64 = range.bottom;
    ctx.r9.u64 = range.difference;
    ctx.xer.ca = range.carry;
    ctx.r5.s64 = ctx.r11.s64 - 1;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BD7258, 0x82BD7414);

    ctx.r30.u64 = ctx.r3.u64;
    const auto result = fable2_ui_script_coroutine_result_flag(base, ctx.r31.u32, ctx.r30.u64);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    ctx.r11.u64 = result.cursor;
    ctx.r4.u64 = result.insertion_slot;
    if (result.succeeded) {
      ctx.r10.u64 = result.destination;
      ctx.r9.u64 = result.advanced;
      ctx.xer.ca = true;
      frame.Call(ProcessAndShiftAndCopy_82BC5690, 0x82BD7478);
    } else {
      ctx.r10.u64 = 1;
      ctx.r9.u64 = 0;
      ctx.r8.u64 = result.advanced;
      frame.Call(ProcessAndShiftAndCopy_82BC5690, 0x82BD744C);
    }
    ctx.r3.u64 = result.results;
    frame.LeaveInline(112, true);
  }

  void ResumeWrappedScriptCoroutine() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    struct ResumeCall {
      const UiFlow& flow;
      std::exception_ptr failure;
    } call{*this, nullptr};
    fable2_ui_script_coroutine_resume(&call,
        [](void* opaque, ScriptCoroutineResumeStep step, int32_t* result) {
          auto& resume = *static_cast<ResumeCall*>(opaque);
          try {
            *result = resume.flow.ApplyScriptCoroutineResume(step);
            return true;
          } catch (...) {
            resume.failure = std::current_exception();
            return false;
          }
        });
    if (call.failure) {
      std::rethrow_exception(call.failure);
    }
    ctx.r3.u64 = ctx.r30.u64;
    frame.LeaveInline(112, true);
  }

  int32_t ApplyScriptCoroutineResume(ScriptCoroutineResumeStep step) const {
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r3.u64 = ctx.r31.u64;
    switch (step) {
      case ScriptCoroutineResumeStep::ResumeThread: {
        const auto input = fable2_ui_script_coroutine_resume_arguments(base, ctx.r31.u32, 0x82090754);
        ctx.r11.u64 = input.top;
        ctx.r10.u64 = input.bottom;
        ctx.r9.u64 = input.difference;
        ctx.r4.u64 = input.thread;
        ctx.r5.s64 = input.slots;
        ctx.cr6.compare<int32_t>(input.tag, 8, ctx.xer);
        ctx.xer.ca = input.carry;
        frame.Call(sub_82BD7258, 0x82BD7504);
        ctx.r30.u64 = ctx.r3.u64;
        ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
        break;
      }
      case ScriptCoroutineResumeStep::CheckErrorText:
        ctx.r4.s64 = -1;
        frame.Call(sub_82BC5870, 0x82BD751C);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        break;
      case ScriptCoroutineResumeStep::PushErrorContext:
        ctx.r4.u64 = 1;
        frame.Call(ProcessAndProcessAndProcess153_82BC6980, 0x82BD7530);
        break;
      case ScriptCoroutineResumeStep::InsertErrorContext:
        ctx.r4.s64 = -2;
        frame.Call(ProcessAndShiftAndCopy_82BC5690, 0x82BD753C);
        break;
      case ScriptCoroutineResumeStep::JoinErrorText:
        ctx.r4.u64 = 2;
        frame.Call(sub_82BC6490, 0x82BD7548);
        break;
      case ScriptCoroutineResumeStep::RaiseError:
        frame.Call(ProcessAndProcessAndProcess156_82BC9788, 0x82BD7550);
        break;
    }
    return ctx.r3.s32;
  }

  void QueryScriptCoroutineStatus() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    constexpr int64_t kNoValue = -2113339392 + 1876;
    const auto input = fable2_ui_script_coroutine_status_input(base, ctx.r30.u32, kNoValue);
    ctx.r11.u64 = input.source;
    ctx.r10.u64 = input.tag;
    ctx.r31.u64 = input.thread;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 8, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    }
    if (input.thread == 0) {
      ctx.r11.s64 = -2112946176;
      ctx.r4.u64 = 1;
      ctx.r5.u64 = fable2_ui_script_service_name(9028);
      ctx.r3.u64 = ctx.r30.u64;
      frame.Call(sub_82BC67F0, 0x82BD77B4);
    }

    const auto status = fable2_ui_script_coroutine_status(base, ctx.r30.u32, ctx.r31.u32);
    switch (status.probe) {
      case ScriptCoroutineStatusProbe::Current:
      case ScriptCoroutineStatusProbe::Lifecycle:
        ctx.cr6.compare<uint32_t>(status.left, status.right, ctx.xer);
        break;
      case ScriptCoroutineStatusProbe::ActiveFrame:
        ctx.r10.u64 = status.right;
        ctx.cr6.compare<uint32_t>(status.left, status.right, ctx.xer);
        break;
      case ScriptCoroutineStatusProbe::Stack:
        ctx.r10.u64 = status.right;
        ctx.r9.u64 = status.difference;
        ctx.r8.u64 = static_cast<uint32_t>(status.difference) & 0xfffffff8;
        ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
        break;
    }
    ctx.r11.s64 = status.page;
    ctx.r4.s64 = status.text;
    ctx.r5.u64 = status.length;
    ctx.r3.u64 = ctx.r30.u64;
    frame.Call(InsertHashEntry_8219CDA8, 0x82BD785C);
    ctx.r3.u64 = 1;
    frame.LeaveInline(112, true);
  }

  void CreateScriptCoroutine() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BD7578, 112);
    ctx.r31.u64 = ctx.r3.u64;
    const auto collector = fable2_ui_script_collector(base, ctx.r31.u32);
    ctx.r11.u64 = collector.state;
    ctx.r10.u64 = collector.bytes;
    ctx.r9.u64 = collector.limit;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      frame.Call(ProcessLoopDispatch_8227B8B8, 0x82BD7598);
    }
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BC7E98, 0x82BD75A0);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.s64 = -2113339392 + 1876;
    const auto input = fable2_ui_begin_script_coroutine(base, ctx.r31.u32, ctx.r30.u32, ctx.r29.u32);
    if (input.rejection != ScriptCoroutineRejection::Accepted) {
      RaiseScriptCoroutineArgumentError(frame, input);
    }

    const auto transfer = fable2_ui_finish_script_coroutine(base, ctx.r31.u32, ctx.r30.u32, ctx.r29.u64);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r30.u32, ctx.xer);
    ctx.r11.u64 = transfer.advanced;
    ctx.r10.u64 = transfer.source_or_destination;
    ctx.r9.u64 = transfer.payload_or_destination_top;
    ctx.r8.u64 = transfer.tag_or_payload;
    if (!ctx.cr6.eq) {
      ctx.r7.u64 = transfer.transferred_tag;
    }
    ctx.r3.u64 = 1;
    frame.Leave(__restgprlr_29, 112);
  }

  void RaiseScriptCoroutineArgumentError(const fable2::ui::GuestFrame& frame,
                                        const ScriptCoroutineArgument& input) const {
    ctx.r10.u64 = input.advanced;
    ctx.r9.u64 = input.tag;
    switch (input.rejection) {
      case ScriptCoroutineRejection::Missing:
        ctx.cr6.compare<uint32_t>(input.bottom, ctx.r10.u32, ctx.xer);
        break;
      case ScriptCoroutineRejection::Sentinel:
        ctx.cr6.compare<uint32_t>(input.bottom, ctx.r29.u32, ctx.xer);
        break;
      case ScriptCoroutineRejection::WrongType:
        ctx.cr6.compare<int32_t>(ctx.r9.s32, 6, ctx.xer);
        break;
      case ScriptCoroutineRejection::NativeFunction:
        ctx.r10.u64 = input.native_flag;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
        break;
      case ScriptCoroutineRejection::Accepted:
        return;
    }
    ctx.r11.s64 = -2112946176;
    ctx.r4.u64 = 1;
    ctx.r5.u64 = fable2_ui_script_service_name(9136);
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BC67F0, 0x82BD7624);
  }

  void WrapScriptCoroutine() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(sub_82BD7570, 0x82BD76A8);
    const auto wrapper = fable2_ui_script_coroutine_wrapper();
    ctx.r11.s64 = wrapper.page;
    ctx.r5.u64 = wrapper.upvalues;
    ctx.r4.s64 = wrapper.function;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessApply_8227B7E0, 0x82BD76BC);
    ctx.r3.u64 = wrapper.results;
    frame.LeaveInline(96, false);
  }

  void RebaseScriptResume() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(128, true);
    ctx.r31.u64 = ctx.r3.u64;
    const auto range = fable2_ui_script_resume_range(base, ctx.r31.u32);
    ctx.r11.u64 = range.bottom;
    ctx.r10.u64 = range.top;
    ctx.r9.u64 = range.depth;
    ctx.r8.u64 = range.difference;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    ctx.xer.ca = range.carry;
    ctx.r30.s64 = range.slots;
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = -2112946176;
      ctx.r4.u64 = fable2_ui_script_service_name(11900);
      frame.Call(sub_82BC9860, 0x82BD7718);
    }
    const auto stack = fable2_ui_rebase_script_resume(base, ctx.r31.u32, ctx.r30.s32);
    ctx.r11.u64 = stack.top;
    ctx.r10.u64 = stack.bytes;
    ctx.r9.u64 = 1;
    ctx.r8.u64 = stack.bottom;
    ctx.r3.s64 = -1;
    frame.LeaveInline(128, true);
  }

  void OpenScriptService() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    struct RegistrationCall {
      const UiFlow& flow;
      std::exception_ptr failure;
    } call{*this, nullptr};
    fable2_ui_register_script_service(&call,
        [](void* opaque, uint32_t index, const ScriptServiceCommand* command) {
          auto& registration = *static_cast<RegistrationCall*>(opaque);
          try {
            registration.flow.ApplyScriptServiceCommand(index, *command);
            return true;
          } catch (...) {
            registration.failure = std::current_exception();
            return false;
          }
        });
    if (call.failure) {
      std::rethrow_exception(call.failure);
    }
    frame.LeaveInline(112, true);
  }

  void ApplyScriptServiceCommand(uint32_t index, const ScriptServiceCommand& command) const {
    // Scratch page registers and return addresses are part of the guest call context.
    struct GuestCall {
      uint32_t resume;
      PPCRegister PPCContext::*page;
    };
    constexpr std::array calls{
        GuestCall{0x82BD78FC, &PPCContext::r10}, GuestCall{0x82BD7914, nullptr},
        GuestCall{0x82BD7928, &PPCContext::r5}, GuestCall{0x82BD793C, &PPCContext::r4},
        GuestCall{0x82BD7950, &PPCContext::r11}, GuestCall{0x82BD7964, &PPCContext::r10},
        GuestCall{0x82BD7978, &PPCContext::r9}, GuestCall{0x82BD798C, &PPCContext::r8},
        GuestCall{0x82BD79A0, &PPCContext::r7}, GuestCall{0x82BD79B4, &PPCContext::r6},
        GuestCall{0x82BD79C4, nullptr}, GuestCall{0x82BD79F0, nullptr},
        GuestCall{0x82BD7A04, &PPCContext::r8}, GuestCall{0x82BD7A18, &PPCContext::r7},
        GuestCall{0x82BD7A2C, &PPCContext::r6}, GuestCall{0x82BD7A40, &PPCContext::r5},
    };
    const auto& call = calls[index];
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r3.u64 = ctx.r31.u64;
    if (call.page) {
      (ctx.*(call.page)).s64 = command.page;
    }
    switch (command.operation) {
      case ScriptServiceOperation::StoreCurrentEnvironment: {
        ctx.r30.s64 = command.name;
        const auto pair = fable2_ui_push_script_service_pair(base, ctx.r31.u32, false);
        ctx.r11.u64 = pair.cursor;
        ctx.r9.u64 = pair.payload;
        ctx.r8.u64 = pair.tag;
        ctx.r7.u64 = pair.advanced;
        ctx.r4.s64 = command.argument;
        ctx.r5.u64 = ctx.r30.u64;
        frame.Call(ComputeStringHash_82BC5EB0, call.resume);
        break;
      }
      case ScriptServiceOperation::RegisterLibrary:
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r5.s64 = command.name;
        ctx.r6.s64 = command.argument;
        frame.Call(ProcessAndCountAndProcess_82BC7060, call.resume);
        break;
      case ScriptServiceOperation::InternName:
        ctx.r4.s64 = command.name;
        ctx.r5.s64 = command.argument;
        frame.Call(InsertHashEntry_8219CDA8, call.resume);
        break;
      case ScriptServiceOperation::StoreField:
        ctx.r4.s64 = command.argument;
        ctx.r5.s64 = command.name;
        frame.Call(ComputeStringHash_82BC5EB0, call.resume);
        break;
      case ScriptServiceOperation::PushClosure:
        ctx.r4.s64 = command.name;
        ctx.r5.s64 = command.argument;
        frame.Call(ProcessApply_8227B7E0, call.resume);
        break;
      case ScriptServiceOperation::CreateTable:
        ctx.r4.s64 = command.name;
        ctx.r5.s64 = command.argument;
        frame.Call(ProcessAndAppendNode_82BC5CD8, call.resume);
        break;
      case ScriptServiceOperation::AttachMetatable: {
        const auto pair = fable2_ui_push_script_service_pair(base, ctx.r31.u32, true);
        ctx.r11.u64 = pair.cursor;
        ctx.r10.u64 = pair.tag;
        ctx.r9.u64 = pair.advanced;
        ctx.r4.s64 = command.argument;
        ctx.r5.u64 = pair.destination;
        frame.Call(ProcessAndDispatchByType_82BC5FF0, call.resume);
        break;
      }
    }
  }

  void RegisterScriptLibrary(int64_t page, int32_t name, uint32_t functions,
                             uint32_t register_resume, bool extended) const {
    const fable2::ui::GuestFrame frame{ctx, base};
    if (extended) {
      frame.EnterInline(96, false);
      ctx.r31.u64 = ctx.r3.u64;
      frame.Call(ProcessAndProcessAndProcess103_82BD78B0, 0x82BD7A70);
      ctx.r3.u64 = ctx.r31.u64;
    } else {
      ctx.r12.u64 = ctx.lr;
      REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
      frame.Frame(96);
    }
    const auto library = fable2_ui_script_registration(page, name, functions, extended);
    ctx.r11.s64 = -2113339392;
    ctx.r10.s64 = page;
    ctx.r5.u64 = library.functions;
    ctx.r4.u64 = library.name;
    ctx.r6.u64 = 0;
    frame.Call(ProcessAndCountAndProcess_82BC7060, register_resume);
    ctx.r3.u64 = library.results;
    if (extended) {
      frame.LeaveInline(96, false);
    } else {
      ctx.r1.u64 += 96;
      ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
      ctx.lr = ctx.r12.u64;
    }
  }

  void ExitScriptService() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    frame.Frame(96);
    constexpr int64_t kNil = -2113339392 + 1876;
    const auto argument = fable2_ui_script_exit_argument(base, ctx.r3.u32,
                                                         static_cast<uint32_t>(kNil));
    ctx.r11.u64 = argument.start;
    ctx.r10.u64 = argument.end;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (argument.inspect) {
      ctx.r10.s64 = -2113339392;
      ctx.r9.s64 = kNil;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
      if (!argument.sentinel) {
        ctx.r11.u64 = argument.tag;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      }
    }
    if (argument.inspect && !argument.sentinel && ctx.cr6.gt) {
      ctx.r4.u64 = 1;
      frame.Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BDA288);
    } else {
      ctx.r3.u64 = 0;
    }
    frame.Call(sub_82CA9798, 0x82BDA28C);
  }

  void ClearScriptService() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    frame.Frame(96);
    ctx.r11.s64 = -2112946176;
    ctx.r4.u64 = 1;
    ctx.r5.u64 = fable2_ui_script_service_name(10448);
    frame.Call(sub_82BC6CE8, 0x82BDA3F4);
    ctx.r10.u64 = ctx.r3.u64;
    ctx.r9.u64 = 0;
    ctx.r3.u64 = 0;
    fable2_ui_clear_script_service(base, ctx.r10.u32);
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void ReportScriptServiceError() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    frame.Frame(112);
    ctx.r11.s64 = -2112946176;
    ctx.r4.u64 = fable2_ui_script_service_name(9828);
    frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD3E78);
    ctx.r1.u64 += 112;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void LookupScriptHandle(const fable2::ui::GuestFrame& frame, uint32_t resume) const {
    ctx.r11.s64 = -2112880640;
    ctx.r4.u64 = 1;
    ctx.r5.u64 = fable2_ui_script_handle_type(-4576);
    frame.Call(sub_82BC6CE8, resume);
  }

  void QueryScriptHandleType() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    if (MissingScriptHandleArgument()) {
      ctx.r11.s64 = -2112946176;
      ctx.r4.u64 = 1;
      ctx.r5.u64 = fable2_ui_script_service_name(8120);
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BC67F0, 0x82BD7CA8);
    }

    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(GetTypedField_822AF338, 0x82BD7CB4);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r11.s64 = -2112880640;
    ctx.r5.u64 = fable2_ui_script_handle_type(-4576);
    ctx.r4.s64 = -10000;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BD7CCC);

    if (HasScriptHandleMetatable(frame)) {
      const auto description = fable2_ui_script_handle_description(base, ctx.r30.u32);
      ctx.cr6.compare<uint32_t>(description.handle, 0, ctx.xer);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r11.s64 = -2112880640;
      ctx.r5.u64 = description.length;
      ctx.r4.u64 = description.name;
      frame.Call(InsertHashEntry_8219CDA8, ctx.cr6.eq ? 0x82BD7D20 : 0x82BD7D34);
    } else {
      const auto nil = fable2_ui_script_service_result(base, ctx.r31.u32, false);
      ctx.r11.u64 = nil.cursor;
      ctx.r10.u64 = 0;
      ctx.r9.u64 = nil.advanced;
    }

    ctx.r3.u64 = 1;
    frame.LeaveInline(112, true);
  }

  bool HasScriptHandleMetatable(const fable2::ui::GuestFrame& frame) const {
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      return false;
    }
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndLookupIndexedPointer_82BC5D40, 0x82BD7CE0);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      return false;
    }
    ctx.r5.s64 = -1;
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BC58D0, 0x82BD7CF8);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void ReadScriptHandle() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(128, true);
    ctx.r30.u64 = ctx.r3.u64;
    LookupScriptHandle(frame, 0x82BD7D98);
    ctx.r31.u64 = ctx.r3.u64;
    const auto handle = fable2_ui_read_script_handle(base, ctx.r31.u32);
    ctx.r10.u64 = handle.value;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (handle.missing) {
      ctx.r11.s64 = -2112880640;
      ctx.r3.u64 = ctx.r30.u64;
      ctx.r4.u64 = fable2_ui_script_handle_type(-4548);
      frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD7DB8);
    }
    ctx.r3.u64 = fable2_ui_read_script_handle(base, ctx.r31.u32).value;
    frame.LeaveInline(128, true);
  }

  void InvalidateScriptHandle() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    LookupScriptHandle(frame, 0x82BD7E64);
    ctx.r10.u64 = ctx.r3.u64;
    ctx.r9.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    fable2_ui_clear_script_service(base, ctx.r10.u32);
    frame.Call(sub_82BD7AA8, 0x82BD7E80);
    frame.LeaveInline(96, false);
  }

  void CloseScriptHandle() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    LookupScriptHandle(frame, 0x82BD7EC0);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = fable2_ui_read_script_handle(base, ctx.r30.u32).value;
    frame.Call(sub_82CA49D8, 0x82BD7ECC);
    ctx.r10.u64 = 0;
    ctx.r9.u64 = fable2_ui_close_script_handle(base, ctx.r30.u32, ctx.r3.u32);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r9.u32 >> 5;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BD7AA8, 0x82BD7EE8);
    frame.LeaveInline(112, true);
  }

  void CallScriptHandle() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    ctx.r4.u64 = 1;
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(sub_82BC5DD0, 0x82BD7F1C);
    ctx.r11.s64 = -2112880640;
    ctx.r4.s64 = -1;
    ctx.r5.u64 = fable2_ui_script_handle_type(-4516);
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BD7F30);
    const auto call = fable2_ui_script_handle_callback(base, ctx.r31.u32);
    ctx.r11.u64 = call.top;
    ctx.r10.u64 = call.tag;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 6, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = call.value;
      ctx.r10.u64 = call.enabled;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    }
    ctx.r11.u64 = call.callback;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.ctr.u64 = ctx.r11.u64;
    ctx.lr = 0x82BD7F68;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    frame.LeaveInline(96, false);
  }

  bool MissingScriptHandleArgument() const {
    constexpr int64_t kNil = -2113339392 + 1876;
    const auto input = fable2_ui_script_handle_input(base, ctx.r31.u32,
                                                   static_cast<uint32_t>(kNil));
    ctx.r11.u64 = input.argument.start;
    ctx.r10.u64 = input.argument.end;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (input.argument.inspect) {
      ctx.r10.s64 = -2113339392;
      ctx.r9.s64 = kNil;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
      if (!input.argument.sentinel) {
        ctx.r11.u64 = input.argument.tag;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
      }
    }
    return input.use_default;
  }

  void DefaultScriptHandleCall() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    if (MissingScriptHandleArgument()) {
      ctx.r5.u64 = 2;
      ctx.r4.s64 = -10001;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndStoreElement2_821E1548, 0x82BD7FD0);
    }
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BD7D70, 0x82BD7FD8);
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BD7F00, 0x82BD7FE0);
    frame.LeaveInline(96, false);
  }

  void CloseOwnedScriptHandle() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    LookupScriptHandle(frame, 0x82BD8020);
    const auto handle = fable2_ui_read_script_handle(base, ctx.r3.u32);
    ctx.r31.u64 = handle.value;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!handle.missing) {
      constexpr uint32_t resumes[] = {0x82BD8030, 0x82BD803C, 0x82BD804C};
      bool matched = false;
      for (uint32_t index = 0; index < 3 && !matched; ++index) {
        frame.Call(GetGlobalPtr3_82240578, resumes[index]);
        const auto slot = fable2_ui_script_handle_slot(handle.value, ctx.r3.u64, index * 32);
        if (index != 0) {
          ctx.r11.u64 = slot.address;
        }
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, static_cast<uint32_t>(slot.address), ctx.xer);
        matched = slot.matched;
      }
      if (!matched) {
        ctx.r3.u64 = ctx.r30.u64;
        frame.Call(sub_82BD7F00, 0x82BD8060);
      }
    }
    ctx.r3.u64 = 0;
    frame.LeaveInline(112, true);
  }

  void PushScriptServiceResult() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BD7AB0, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    frame.Call(sub_82CAB770, 0x82BD7AC4);
    ctx.r29.u64 = fable2_ui_read_script_handle(base, ctx.r3.u32).value;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
    const auto result = fable2_ui_script_service_result(base, ctx.r31.u32, !ctx.cr6.eq);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = result.initial_cursor;
      ctx.r11.u64 = result.cursor;
      ctx.r9.u64 = result.advanced;
      ctx.r3.u64 = 1;
      frame.Leave(__restgprlr_28, 160);
      return;
    }
    ctx.r11.u64 = result.cursor;
    ctx.r10.u64 = 0;
    ctx.r9.u64 = result.advanced;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r29.u64;
    if (!ctx.cr6.eq) {
      frame.Call(sub_83000F30, 0x82BD7B20);
      ctx.r11.s64 = -2112880640;
      ctx.r6.u64 = ctx.r3.u64;
      ctx.r4.u64 = fable2_ui_script_handle_type(-4584);
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BD7B38);
    } else {
      frame.Call(sub_83000F30, 0x82BD7B40);
      ctx.r11.s64 = -2113208320;
      ctx.r5.u64 = ctx.r3.u64;
      ctx.r4.u64 = ctx.r11.u64 - 6332;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BD7B54);
    }
    ctx.r11.s64 = ctx.r29.s32;
    ctx.r9.u64 = 3;
    REX_STORE_U64(ctx.r1.u32 + 112, ctx.r11.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = REX_LOAD_U64(ctx.r1.u32 + 112);
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    const auto error = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f13.f64);
    ctx.f12.f64 = error.value;
    ctx.r10.u64 = error.initial_cursor;
    ctx.r11.u64 = error.cursor;
    ctx.r8.u64 = error.advanced;
    ctx.r3.u64 = 3;
    frame.Leave(__restgprlr_28, 160);
  }

  void RaiseScriptServiceFailure() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(144, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r5.u64;
    frame.Call(sub_82CAB770, 0x82BD7BB0);
    ctx.r3.u64 = fable2_ui_read_script_handle(base, ctx.r3.u32).value;
    frame.Call(sub_83000F30, 0x82BD7BB8);
    ctx.r11.s64 = -2112880640;
    ctx.r6.u64 = ctx.r3.u64;
    ctx.r4.u64 = fable2_ui_script_handle_type(-4584);
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BD7BD0);
    const auto value = fable2_ui_service_error_slot(base, ctx.r31.u32);
    ctx.r11.u64 = value.top;
    ctx.r4.u64 = value.slot;
    ctx.r10.u64 = value.tag;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    bool has_string = ctx.cr6.eq;
    if (!has_string) {
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BD7BEC);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      has_string = !ctx.cr6.eq;
      if (has_string) {
        const auto collection = fable2_ui_service_error_collection(base, ctx.r31.u32);
        ctx.r11.u64 = collection.global;
        ctx.r10.u64 = collection.bytes;
        ctx.r9.u64 = collection.limit;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
        if (collection.should_collect) {
          ctx.r3.u64 = ctx.r31.u64;
          frame.Call(ProcessLoopDispatch_8227B8B8, 0x82BD7C18);
        }
        const auto adjusted = fable2_ui_service_error_slot(base, ctx.r31.u32);
        ctx.r11.u64 = adjusted.top;
        ctx.r4.u64 = adjusted.slot;
      }
    }
    if (has_string) {
      ctx.r11.u64 = fable2_ui_read_script_handle(base, ctx.r4.u32).value;
      ctx.r5.u64 = ctx.r11.u64 + 16;
    } else {
      ctx.r5.u64 = 0;
    }
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BC67F0, 0x82BD7C34);
    frame.LeaveInline(144, true);
  }

  void DescribeScriptHandle() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(128, false);
    ctx.r31.u64 = ctx.r3.u64;
    LookupScriptHandle(frame, 0x82BD80A4);
    const auto handle = fable2_ui_read_script_handle(base, ctx.r3.u32);
    ctx.r5.u64 = handle.value;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    ctx.r11.s64 = -2112880640;
    if (handle.missing) {
      ctx.r5.u64 = 13;
      ctx.r4.u64 = fable2_ui_script_handle_type(-4508);
      frame.Call(InsertHashEntry_8219CDA8, 0x82BD80C4);
    } else {
      ctx.r4.u64 = fable2_ui_script_handle_type(-4492);
      frame.Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BD80D4);
    }
    ctx.r3.u64 = 1;
    frame.LeaveInline(128, false);
  }

  void OpenScriptFile() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BD80F8, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ReadRequiredScriptFileName(frame, 0x82BD8130, 0x82BD815C, 0x82BD8194);
    ReadScriptFileMode(frame, 0x82BD81AC);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndDispatchAndProcess13_82BD7DD8, 0x82BD81B8);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r30.u64;
    frame.Call(sub_82CA4890, 0x82BD81C8);
    fable2_ui_store_script_handle(base, ctx.r28.u32, ctx.r3.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BD7AA8, 0x82BD81E4);
    } else {
      ctx.r3.u64 = 1;
    }
    frame.Leave(__restgprlr_28, 128);
  }

  void RejectScriptProcessOpen() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BD8200, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ReadRequiredScriptFileName(frame, 0x82BD8238, 0x82BD8264, 0x82BD829C);
    ReadScriptFileMode(frame, 0x82BD82B4);
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndDispatchAndProcess13_82BD7DD8, 0x82BD82BC);
    ctx.r10.s64 = -2112880640;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r4.u64 = fable2_ui_script_handle_type(-4480);
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD82D0);
    ctx.r9.u64 = 0;
    ctx.r5.u64 = ctx.r30.u64;
    fable2_ui_store_script_handle(base, ctx.r29.u32, 0);
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BD7AA8, 0x82BD82E8);
    frame.Leave(__restgprlr_29, 128);
  }

  void CreateTemporaryScriptFile() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(144, true);
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(ProcessAndDispatchAndProcess13_82BD7DD8, 0x82BD830C);
    ctx.r30.u64 = ctx.r3.u64;
    frame.Call(sub_83000D90, 0x82BD8314);
    fable2_ui_store_script_handle(base, ctx.r30.u32, ctx.r3.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      PushScriptFileError(frame, 0x82BD8324, 0x82BD8348, 0x82BD835C);
    } else {
      ctx.r3.u64 = 1;
    }
    frame.LeaveInline(144, true);
  }

  void PushScriptFileError(const fable2::ui::GuestFrame& frame, uint32_t error_resume,
                           uint32_t text_resume, uint32_t format_resume) const {
    frame.Call(sub_82CAB770, error_resume);
    ctx.r30.u64 = fable2_ui_read_script_handle(base, ctx.r3.u32).value;
    ctx.r3.u64 = ctx.r30.u64;
    const auto nil = fable2_ui_script_service_result(base, ctx.r31.u32, false);
    ctx.r11.u64 = nil.cursor;
    ctx.r10.u64 = 0;
    ctx.r9.u64 = nil.advanced;
    frame.Call(sub_83000F30, text_resume);
    ctx.r8.s64 = -2113208320;
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r4.s64 = ctx.r8.s64 - 6332;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndProcessAndProcess342_82BC5C08, format_resume);
    ctx.r7.s64 = ctx.r30.s32;
    ctx.r6.u64 = 3;
    REX_STORE_U64(ctx.r1.u32 + 112, ctx.r7.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = REX_LOAD_U64(ctx.r1.u32 + 112);
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    const auto error = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f13.f64);
    ctx.f12.f64 = error.value;
    ctx.r5.u64 = error.initial_cursor;
    ctx.r11.u64 = error.cursor;
    ctx.r4.u64 = error.advanced;
    ctx.r3.u64 = 3;
  }

  void FlushScriptFileChunk(const fable2::ui::GuestFrame& frame, PPCRegister& length,
                            uint32_t collect_resume, uint32_t intern_resume,
                            uint32_t reduce_resume) const {
    const auto collection = fable2_ui_service_error_collection(base, ctx.r3.u32);
    ctx.r11.u64 = collection.global;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.u64 = collection.bytes;
    ctx.r9.u64 = collection.limit;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (collection.should_collect) {
      frame.Call(ProcessLoopDispatch_8227B8B8, collect_resume);
    }
    ctx.r5.u64 = length.u64;
    length.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = ctx.r1.u64 + 92;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ComputeHash_8227BA30, intern_resume);
    const auto pushed = fable2_ui_string_push_run(base, ctx.r31.u32, length.u32, ctx.r3.u32,
                                                ctx.r1.u32 + 80);
    ctx.r10.u64 = ctx.r1.u64 + 92;
    ctx.r11.u64 = pushed.previous_top;
    ctx.r9.u64 = pushed.next_top;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r8.u64 = pushed.previous_runs;
    ctx.r7.u64 = pushed.next_runs;
    frame.Call(sub_82BC75D8, reduce_resume);
  }

  void FinishScriptFileBuffer(const fable2::ui::GuestFrame& frame, uint32_t finish_resume,
                               uint32_t join_resume) const {
    ctx.r3.u64 = ctx.r1.u64 + 80;
    frame.Call(sub_82BC7568, finish_resume);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
    frame.Call(sub_82BC6490, join_resume);
  }

  void ReadScriptFileLine() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_27, 0x82BD8830, 656);
    ctx.r10.u64 = 0;
    REX_STORE_U32(ctx.r1.u32 + 88, ctx.r3.u32);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r4.u64;
    REX_STORE_U32(ctx.r1.u32 + 84, 0);
    ctx.r11.u64 = ctx.r1.u64 + 92;
    ctx.r29.u64 = 4;
    while (true) {
      ctx.r10.u64 = ctx.r1.u64 + 92;
      REX_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
      ctx.r30.u64 = ctx.r11.u64 - ctx.r10.u64;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      if (!ctx.cr0.eq) {
        FlushScriptFileChunk(frame, ctx.r30, 0x82BD887C, 0x82BD8890, 0x82BD88C0);
      }
      ctx.r5.u64 = ctx.r27.u64;
      ctx.r4.u64 = 512;
      ctx.r3.u64 = ctx.r1.u64 + 92;
      frame.Call(sub_82CA8FB8, 0x82BD88D0);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        FinishScriptFileBuffer(frame, 0x82BD892C, 0x82BD8938);
        ctx.r11.u64 = 1;
        ctx.r4.s64 = -1;
        REX_STORE_U32(ctx.r1.u32 + 84, 1);
        ctx.r3.u64 = ctx.r28.u64;
        frame.Call(ProcessAndDispatchByType2_82BC5B30, 0x82BD894C);
        ctx.r10.u64 = 0 - ctx.r3.u64;
        ctx.xer.ca = ctx.r3.u32 == 0;
        ctx.r9.s64 = ctx.xer.ca ? 0 : -1;
        ctx.r3.u64 = ctx.r9.u32 & 1;
        break;
      }

      ctx.r10.u64 = ctx.r1.u64 + 92;
      const auto line = fable2_ui_script_file_line(base, ctx.r10.u32);
      ctx.r9.u64 = 0;
      ctx.r11.u64 = line.length;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = ctx.r1.u64 + 91;
        ctx.r9.u64 = line.final_byte;
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, 10, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
          ctx.r11.u64 += ctx.r10.u64 - 1;
          REX_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
          FinishScriptFileBuffer(frame, 0x82BD8978, 0x82BD8984);
          ctx.r3.u64 = 1;
          break;
        }
      }
      ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
      ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
      ctx.r11.u64 += ctx.r10.u64;
    }
    frame.Leave(__restgprlr_27, 656);
  }

  void ReadScriptFileBytes() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_25, 0x82BD8998, 672);
    ctx.r11.u64 = ctx.r1.u64 + 92;
    REX_STORE_U32(ctx.r1.u32 + 88, ctx.r3.u32);
    ctx.r10.u64 = 0;
    ctx.r25.u64 = ctx.r3.u64;
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
    ctx.r27.u64 = ctx.r4.u64;
    REX_STORE_U32(ctx.r1.u32 + 84, 0);
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r28.u64 = 512;
    ctx.r26.u64 = 4;
    while (true) {
      ctx.r10.u64 = ctx.r1.u64 + 92;
      ctx.r29.u64 = ctx.r11.u64 - ctx.r10.u64;
      ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
      if (!ctx.cr0.eq) {
        FlushScriptFileChunk(frame, ctx.r29, 0x82BD89F4, 0x82BD8A08, 0x82BD8A38);
      }
      ctx.cr6.compare<uint32_t>(ctx.r28.u32, ctx.r30.u32, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r28.u64 = ctx.r30.u64;
      }
      ctx.r6.u64 = ctx.r27.u64;
      ctx.r5.u64 = ctx.r28.u64;
      ctx.r4.u64 = 1;
      ctx.r3.u64 = ctx.r1.u64 + 92;
      frame.Call(sub_82CAB340, 0x82BD8A58);
      const auto chunk = fable2_ui_script_file_chunk(base, ctx.r1.u32 + 80, ctx.r30.u64, ctx.r3.u64);
      ctx.r30.u64 = chunk.remaining;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      ctx.r11.u64 = chunk.end;
      if (ctx.cr0.eq) {
        break;
      }
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r28.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        break;
      }
      ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
    }
    FinishScriptFileBuffer(frame, 0x82BD8A7C, 0x82BD8A88);
    ctx.r11.u64 = 1;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    REX_STORE_U32(ctx.r1.u32 + 84, 1);
    if (!ctx.cr6.eq) {
      ctx.r4.s64 = -1;
      ctx.r3.u64 = ctx.r25.u64;
      frame.Call(ProcessAndDispatchByType2_82BC5B30, 0x82BD8AA4);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      ctx.r3.u64 = !ctx.cr6.eq;
    } else {
      ctx.r3.u64 = 1;
    }
    frame.Leave(__restgprlr_25, 672);
  }

  void IterateScriptFileLine() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BD8E48, 144);
    ctx.r4.s64 = -10003;
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(GetTypedField_822AF338, 0x82BD8E58);
    const auto handle = fable2_ui_read_script_handle(base, ctx.r3.u32);
    ctx.r30.u64 = handle.value;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (handle.missing) {
      ctx.r11.s64 = -2112880640;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.u64 = fable2_ui_script_handle_type(-4388);
      frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD8E74);
    }
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BD8828, 0x82BD8E80);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r30.u64;
    frame.Call(sub_83001448, 0x82BD8E8C);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      frame.Call(sub_82CAB770, 0x82BD8E98);
      ctx.r3.u64 = fable2_ui_read_script_handle(base, ctx.r3.u32).value;
      frame.Call(sub_83000F30, 0x82BD8EA0);
      ctx.r11.s64 = -2113208320;
      ctx.r5.u64 = ctx.r3.u64;
      ctx.r4.u64 = ctx.r11.u64 - 6332;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD8EB4);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r4.s64 = -10004;
        ctx.r3.u64 = ctx.r31.u64;
        frame.Call(sub_82BC5A30, 0x82BD8EDC);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          const auto close = fable2_ui_prepare_script_file_iterator_close(base, ctx.r31.u32);
          ctx.cr6.compare<uint32_t>(close.upvalues, 1, ctx.xer);
          ctx.r10.u64 = close.source;
          ctx.r9.u64 = close.payload;
          ctx.r8.u64 = close.tag;
          ctx.r11.u64 = close.cursor;
          ctx.r7.u64 = close.advanced;
          ctx.r3.u64 = ctx.r31.u64;
          frame.Call(sub_82BD7F00, 0x82BD8F70);
        }
        ctx.r3.u64 = 0;
      } else {
        ctx.r3.u64 = 1;
      }
    }
    frame.Leave(__restgprlr_29, 144);
  }

  void OpenScriptFileIterator() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BD86A0, 112);
    ctx.r31.u64 = ctx.r3.u64;
    constexpr int64_t kNil = -2113339392 + 1876;
    const auto path = fable2_ui_handle_scope_argument(base, ctx.r31.u32, static_cast<uint32_t>(kNil));
    ctx.r11.u64 = path.argument.start;
    ctx.r9.u64 = path.argument.end;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (path.argument.inspect) {
      ctx.r10.s64 = -2113339392;
      ctx.r30.s64 = kNil;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
      if (!path.argument.sentinel) {
        ctx.r10.u64 = path.argument.tag;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
      }
    }
    if (!path.present) {
      ctx.r5.u64 = 1;
      ctx.r4.s64 = -10001;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndStoreElement2_821E1548, 0x82BD86E4);
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BD8600, 0x82BD86EC);
    } else {
      ReadScriptLineIteratorPath(frame, path);
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndDispatchAndProcess13_82BD7DD8, 0x82BD8784);
      ctx.r11.s64 = -2113273856;
      ctx.r29.u64 = ctx.r3.u64;
      ctx.r4.u64 = fable2_ui_handle_scope_name(1);
      ctx.r3.u64 = ctx.r30.u64;
      frame.Call(sub_82CA4890, 0x82BD8798);
      fable2_ui_store_script_handle(base, ctx.r29.u32, ctx.r3.u32);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r5.u64 = ctx.r30.u64;
        ctx.r4.u64 = 1;
        ctx.r3.u64 = ctx.r31.u64;
        frame.Call(sub_82BD7B90, 0x82BD87B4);
      }
      PushOwnedScriptFileIterator(frame);
    }
    frame.Leave(__restgprlr_29, 112);
  }

  void ReadScriptLineIteratorPath(const fable2::ui::GuestFrame& frame,
                                  const HandleScopeArgument& path) const {
    constexpr int64_t kNil = -2113339392 + 1876;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    ctx.r10.u64 = path.argument.tag;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    bool converted = true;
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r11.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BD8718);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      converted = !ctx.cr6.eq;
      if (converted) {
        const auto collection = fable2_ui_service_error_collection(base, ctx.r31.u32);
        ctx.r11.u64 = collection.global;
        ctx.r10.u64 = collection.bytes;
        ctx.r9.u64 = collection.limit;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
        if (collection.should_collect) {
          ctx.r3.u64 = ctx.r31.u64;
          frame.Call(ProcessLoopDispatch_8227B8B8, 0x82BD8744);
        }
      }
    }
    if (converted) {
      const auto address = fable2_ui_handle_scope_address(base, ctx.r31.u32, static_cast<uint32_t>(kNil));
      if (path.argument.tag != 4) {
        ctx.r10.u64 = address.top;
        ctx.cr6.compare<uint32_t>(address.bottom, address.top, ctx.xer);
      }
      ctx.r11.u64 = address.payload;
      ctx.r30.u64 = address.address;
      ctx.xer.ca = address.carry;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      if (!ctx.cr0.eq) {
        return;
      }
    } else {
      ctx.r30.u64 = 0;
    }
    ctx.r11.s64 = -2113339392;
    ctx.r4.u64 = 1;
    ctx.r10.s64 = ctx.r11.s64 + 1744;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = fable2_ui_script_file_option(base, ctx.r10.u32, 4).value;
    frame.Call(sub_82BC68F0, 0x82BD877C);
  }

  void PushOwnedScriptFileIterator(const fable2::ui::GuestFrame& frame) const {
    const auto stack = fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = stack.top;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r10.u64 = stack.bottom;
    ctx.r9.u64 = stack.delta;
    ctx.xer.ca = stack.carry;
    ctx.r4.s64 = stack.count;
    frame.Call(GetIndexedPointer_82BC5448, 0x82BD87CC);
    const auto handle = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r3.u32);
    const auto owns = fable2_ui_script_service_result(base, ctx.r31.u32, true);
    ctx.r7.u64 = handle.destination;
    ctx.r10.u64 = 1;
    ctx.r6.s64 = -2101477376;
    ctx.r5.u64 = 2;
    ctx.r4.u64 = ctx.r6.u64 - 29120;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r9.u64 = handle.tag;
    ctx.r11.u64 = owns.cursor;
    ctx.r8.u64 = owns.advanced;
    frame.Call(ProcessApply_8227B7E0, 0x82BD881C);
    ctx.r3.u64 = 1;
  }

  void ReadScriptFile() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_20, 0x82BD8AC8, 224);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r22.u64 = ctx.r5.u64;
    ctx.r3.u64 = ctx.r29.u64;
    const auto stack = fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = stack.bottom;
    ctx.r10.u64 = stack.top;
    ctx.r9.u64 = stack.delta;
    ctx.xer.ca = stack.carry;
    ctx.r11.s64 = stack.count;
    ctx.r27.s64 = ctx.r11.s64 - 1;
    frame.Call(sub_83001810, 0x82BD8AF4);
    ctx.r20.u64 = 0;
    ctx.r21.u64 = 3;
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r29.u64;
      frame.Call(sub_82BD8828, 0x82BD8B10);
      ctx.r30.u64 = ctx.r3.u64;
      ctx.r28.u64 = ctx.r22.u64 + 1;
    } else {
      ctx.r11.s64 = -2112880640;
      ctx.r4.u64 = ctx.r27.u64 + 20;
      ctx.r5.u64 = fable2_ui_script_handle_type(-4424);
      frame.Call(sub_82BC6D80, 0x82BD8BA8);
      ctx.r11.s64 = -2112880640;
      ctx.r10.s64 = -2113339392;
      ctx.r9.s64 = -2112946176;
      ctx.r30.u64 = 1;
      ctx.r28.u64 = ctx.r22.u64;
      ctx.r25.s64 = -1;
      ctx.r23.u64 = fable2_ui_script_handle_type(-4428);
      ctx.r26.u64 = ctx.r10.u64 + 1876;
      ctx.r24.u64 = ctx.r9.u64 + 11164;
      do {
        --ctx.r27.u64;
        ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          break;
        }
        if (!ReadScriptFileArgument(frame)) {
          frame.Leave(__restgprlr_20, 224);
          return;
        }
        ++ctx.r28.u64;
        ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
      } while (!ctx.cr6.eq);
    }
    ctx.r3.u64 = ctx.r29.u64;
    frame.Call(sub_83001448, 0x82BD8B20);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      PushScriptFileReadError(frame);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_mark_script_file_read_missing(base, ctx.r31.u32);
      }
      ctx.r3.u64 = ctx.r28.u64 - ctx.r22.u64;
    }
    frame.Leave(__restgprlr_20, 224);
  }

  bool ReadScriptFileArgument(const fable2::ui::GuestFrame& frame) const {
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(GetIndexedPointer_82BC5448, 0x82BD8BE4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r26.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_script_file_tag(base, ctx.r3.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
      if (ctx.cr6.eq) {
        ReadScriptFileCount(frame);
        return true;
      }
    }
    ReadScriptFileFormatAddress(frame);
    const auto format = fable2_ui_script_file_read_format(base, ctx.r30.u32);
    ctx.r11.s64 = format.byte;
    switch (format.format) {
      case ScriptFileReadFormat::All:
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 'a', ctx.xer);
        ctx.r5.u64 = ctx.r25.u64;
        ctx.r4.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r31.u64;
        frame.Call(sub_82BD8990, 0x82BD8D60);
        ctx.r30.u64 = 1;
        return true;
      case ScriptFileReadFormat::Line:
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 'l', ctx.xer);
        ctx.r4.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r31.u64;
        frame.Call(sub_82BD8828, 0x82BD8D48);
        ctx.r30.u64 = ctx.r3.u64;
        return true;
      case ScriptFileReadFormat::Number:
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 'n', ctx.xer);
        ReadScriptFileNumber(frame);
        return true;
      case ScriptFileReadFormat::Invalid:
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 'n', ctx.xer);
        ctx.r11.s64 = -2112880640;
        ctx.r4.u64 = ctx.r28.u64;
        ctx.r5.u64 = fable2_ui_script_handle_type(-4404);
        ctx.r3.u64 = ctx.r31.u64;
        frame.Call(sub_82BC67F0, 0x82BD8D88);
        return false;
    }
    std::terminate();
  }

  void ReadScriptFileCount(const fable2::ui::GuestFrame& frame) const {
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndReadConvertedValue_82BC59D0, 0x82BD8C00);
    ctx.r5.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BD8990, 0x82BD8C50);
      ctx.r30.u64 = ctx.r3.u64;
      return;
    }
    ctx.r3.u64 = ctx.r29.u64;
    frame.Call(sub_830014A8, 0x82BD8C14);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r30.u64 = ctx.r3.u64;
    frame.Call(sub_82CBA2F8, 0x82BD8C20);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(InsertHashEntry_8219CDA8, 0x82BD8C30);
    ctx.r11.u64 = ctx.r30.u64 + 1;
    ctx.r10.u64 = std::countl_zero(ctx.r11.u32);
    ctx.r9.u64 = ctx.r10.u64 >> 5;
    ctx.r30.u64 = ctx.r9.u64 ^ 1;
  }

  void ReadScriptFileFormatAddress(const fable2::ui::GuestFrame& frame) const {
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(GetIndexedPointer_82BC5448, 0x82BD8C64);
    ctx.r11.u64 = fable2_ui_script_file_tag(base, ctx.r3.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    bool converted = true;
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BD8C7C);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      converted = !ctx.cr6.eq;
      if (converted) {
        const auto collection = fable2_ui_service_error_collection(base, ctx.r31.u32);
        ctx.r11.u64 = collection.global;
        ctx.r10.u64 = collection.bytes;
        ctx.r9.u64 = collection.limit;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
        if (collection.should_collect) {
          ctx.r3.u64 = ctx.r31.u64;
          frame.Call(ProcessLoopDispatch_8227B8B8, 0x82BD8CA8);
        }
        ctx.r4.u64 = ctx.r28.u64;
        ctx.r3.u64 = ctx.r31.u64;
        frame.Call(GetIndexedPointer_82BC5448, 0x82BD8CB4);
      }
    }
    if (converted) {
      ctx.r11.u64 = fable2_ui_read_script_handle(base, ctx.r3.u32).value;
      ctx.r30.u64 = ctx.r11.u64 + 16;
      ctx.xer.ca = ctx.r30.u64 > UINT32_MAX;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      if (!ctx.cr0.eq) {
        ctx.r11.u64 = fable2_ui_script_file_format_prefix(base, ctx.r30.u32);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, '*', ctx.xer);
        if (ctx.cr6.eq) {
          return;
        }
      }
    } else {
      ctx.r30.u64 = ctx.r20.u64;
    }
    ctx.r5.u64 = ctx.r24.u64;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BC67F0, 0x82BD8CDC);
  }

  void ReadScriptFileNumber(const fable2::ui::GuestFrame& frame) const {
    ctx.r4.u64 = ctx.r23.u64;
    ctx.r5.u64 = ctx.r1.u64 + 112;
    ctx.r3.u64 = ctx.r29.u64;
    frame.Call(sub_830011F8, 0x82BD8D0C);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 1, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r30.u64 = ctx.r20.u64;
      return;
    }
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_script_file_number(base, ctx.r1.u32 + 112);
    const auto result = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f0.f64);
    ctx.r11.u64 = result.cursor;
    ctx.r10.u64 = result.advanced;
    ctx.r30.u64 = 1;
  }

  void PushScriptFileReadError(const fable2::ui::GuestFrame& frame) const {
    frame.Call(sub_82CAB770, 0x82BD8B2C);
    ctx.r30.u64 = fable2_ui_read_script_handle(base, ctx.r3.u32).value;
    ctx.r3.u64 = ctx.r30.u64;
    const auto nil = fable2_ui_script_service_result(base, ctx.r31.u32, false);
    ctx.r11.u64 = nil.cursor;
    ctx.r10.u64 = nil.advanced;
    frame.Call(sub_83000F30, 0x82BD8B4C);
    ctx.r9.s64 = -2113208320;
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r4.s64 = ctx.r9.s64 - 6332;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BD8B60);
    ctx.r8.s64 = ctx.r30.s32;
    REX_STORE_U64(ctx.r1.u32 + 112, ctx.r8.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r8.u64;
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    const auto error = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f13.f64);
    ctx.f12.f64 = error.value;
    ctx.r7.u64 = error.initial_cursor;
    ctx.r11.u64 = error.cursor;
    ctx.r6.u64 = error.advanced;
    ctx.r3.u64 = 3;
  }

  void WriteScriptFile() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r12.u64 = ctx.lr;
    frame.Call(__savegprlr_23, 0x82BD8F88);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 88, ctx.f31.u64);
    frame.Frame(192);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r24.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r31.u64 = 1;
    const auto stack = fable2_ui_script_argument_stack(base, ctx.r29.u32);
    ctx.r11.u64 = stack.top;
    ctx.r10.u64 = stack.bottom;
    ctx.r9.u64 = stack.delta;
    ctx.r8.s64 = stack.count;
    ctx.xer.ca = ctx.r8.u32 != 0;
    ctx.r27.s64 = static_cast<int64_t>(stack.count) - 1;
    ctx.cr0.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      ctx.r8.s64 = -2113273856;
      ctx.r10.s64 = -2113339392;
      ctx.r9.s64 = -2113339392;
      ctx.r11.s64 = -2113929216;
      ctx.r25.s64 = ctx.r10.s64 + 1744;
      ctx.f31.f64 = fable2_ui_script_file_number(base, ctx.r8.u32 - 27468);
      ctx.r26.s64 = ctx.r9.s64 + 1876;
      ctx.r23.s64 = ctx.r11.s64 + 3920;
      struct WriteCall {
        const UiFlow& flow;
        const fable2::ui::GuestFrame& frame;
        std::exception_ptr failure;
      } call{*this, frame, nullptr};
      const bool success = fable2_ui_write_script_file(
          &call, ctx.r27.s64, ctx.r28.u64,
          [](void* opaque, int64_t remaining, uint64_t index, bool* success) {
            auto& call = *static_cast<WriteCall*>(opaque);
            const auto& flow = call.flow;
            flow.ctx.r27.s64 = remaining;
            flow.ctx.r28.u64 = index;
            try {
              *success = flow.WriteScriptFileArgument(call.frame);
              flow.ctx.r31.u64 = *success;
              flow.ctx.r28.u64 = index + 1;
              flow.ctx.cr6.compare<int32_t>(flow.ctx.r27.s32, 0, flow.ctx.xer);
              return true;
            } catch (...) {
              call.failure = std::current_exception();
              return false;
            }
          });
      if (call.failure) {
        std::rethrow_exception(call.failure);
      }
      ctx.r31.u64 = success;
    }
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r29.u64;
    frame.Call(sub_82BD7AA8, 0x82BD9070);
    ctx.r1.u64 += 192;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 88);
    __restgprlr_23(ctx, base);
  }

  bool WriteScriptFileArgument(const fable2::ui::GuestFrame& frame) const {
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r29.u64;
    frame.Call(GetIndexedPointer_82BC5448, 0x82BD8FE8);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r26.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_script_file_tag(base, ctx.r3.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
      if (ctx.cr6.eq) {
        return WriteScriptFileNumber(frame);
      }
    }
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r29.u64;
    frame.Call(ProcessAndDispatchByType3_82BC5A88, 0x82BD908C);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r5.u64 = fable2_ui_script_file_option(base, ctx.r25.u32, 4).value;
      ctx.r3.u64 = ctx.r29.u64;
      frame.Call(sub_82BC68F0, 0x82BD90A8);
    }
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      return false;
    }
    ctx.r31.u64 = fable2_ui_read_script_handle(base, ctx.r1.u32 + 80).value;
    ctx.r6.u64 = ctx.r24.u64;
    ctx.r4.u64 = 1;
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r30.u64;
    frame.Call(sub_82CA4D60, 0x82BD90C8);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r31.u32, ctx.xer);
    return ctx.cr6.eq;
  }

  bool WriteScriptFileNumber(const fable2::ui::GuestFrame& frame) const {
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      return false;
    }
    ctx.r3.u64 = ctx.r29.u64;
    frame.Call(GetIndexedPointer_82BC5448, 0x82BD900C);
    ctx.r11.u64 = fable2_ui_script_file_tag(base, ctx.r3.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
    bool numeric = ctx.cr6.eq;
    if (!numeric) {
      ctx.r4.u64 = ctx.r1.u64 + 88;
      frame.Call(ProcessAndCheckAndProcess3_82BCBD48, 0x82BD9020);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      numeric = !ctx.cr6.eq;
    }
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = numeric ? fable2_ui_script_file_number(base, ctx.r3.u32) : ctx.f31.f64;
    REX_STORE_U64(ctx.r1.u32 + 32, ctx.f1.u64);
    ctx.r5.u64 = ctx.f1.u64;
    ctx.r4.u64 = ctx.r23.u64;
    ctx.r3.u64 = ctx.r24.u64;
    frame.Call(sub_82CA7120, 0x82BD9048);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    return ctx.cr6.gt;
  }

  void DispatchScriptFileIo(PPCFunc* operation, uint32_t default_slot, uint32_t handle_resume,
                            uint32_t operation_resume) const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    const auto route = fable2_ui_script_file_dispatch(default_slot);
    if (route.default_stream) {
      ctx.r4.u64 = default_slot;
    }
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(route.default_stream ? sub_82BD83B0 : sub_82BD7D70, handle_resume);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = route.argument_start;
    frame.Call(operation, operation_resume);
    frame.LeaveInline(96, false);
  }

  void FlushScriptFile(uint32_t default_slot, uint32_t handle_resume, uint32_t flush_resume,
                       uint32_t result_resume) const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    if (default_slot != 0) {
      ctx.r4.u64 = default_slot;
    }
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(default_slot != 0 ? sub_82BD83B0 : sub_82BD7D70, handle_resume);
    frame.Call(sub_82CA5160, flush_resume);
    ctx.r11.u64 = fable2_ui_script_file_status_bits(ctx.r3.u32);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r11.u64 >> 5;
    ctx.r5.u64 = 0;
    frame.Call(sub_82BD7AA8, result_resume);
    frame.LeaveInline(96, false);
  }

  void PushScriptFilePathResult() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BD9648, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    frame.Call(sub_82CAB770, 0x82BD965C);
    ctx.r30.u64 = fable2_ui_read_script_handle(base, ctx.r3.u32).value;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto result = fable2_ui_script_service_result(base, ctx.r31.u32, true);
      ctx.r10.u64 = result.initial_cursor;
      ctx.r11.u64 = result.cursor;
      ctx.r9.u64 = result.advanced;
      ctx.r3.u64 = 1;
    } else {
      const auto nil = fable2_ui_script_service_result(base, ctx.r31.u32, false);
      ctx.r11.u64 = nil.cursor;
      ctx.r10.u64 = 0;
      ctx.r3.u64 = ctx.r30.u64;
      ctx.r9.u64 = nil.advanced;
      frame.Call(sub_83000F30, 0x82BD96B0);
      ctx.r8.s64 = -2112880640;
      ctx.r6.u64 = ctx.r3.u64;
      ctx.r4.u64 = fable2_ui_script_handle_type(-4584);
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BD96C8);
      ctx.r7.s64 = ctx.r30.s32;
      ctx.r6.u64 = 3;
      REX_STORE_U64(ctx.r1.u32 + 112, ctx.r7.u64);
      ctx.fpscr.disableFlushMode();
      ctx.f0.u64 = ctx.r7.u64;
      ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
      const auto error = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f13.f64);
      ctx.f12.f64 = error.value;
      ctx.r5.u64 = error.initial_cursor;
      ctx.r11.u64 = error.cursor;
      ctx.r4.u64 = error.advanced;
      ctx.r3.u64 = 3;
    }
    frame.Leave(__restgprlr_28, 160);
  }

  void RemoveScriptFilePath() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ReadRequiredScriptFileName(frame, 0x82BD9780, 0x82BD97AC, 0x82BD97E4);
    ctx.r3.u64 = ctx.r30.u64;
    frame.Call(sub_83001DF8, 0x82BD97EC);
    PushScriptFilePathStatus(frame, ctx.r30.u64, 0x82BD9800);
    frame.LeaveInline(112, true);
  }

  void RenameScriptFilePath() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BD9820, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = -2113339392 + 1876;
    ReadRequiredPairedScriptPath(frame, 0, ctx.r29, 0x82BD9860, 0x82BD988C, 0x82BD98BC);
    ReadRequiredPairedScriptPath(frame, 1, ctx.r30, 0x82BD98E8, 0x82BD9914, 0x82BD9948);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r29.u64;
    frame.Call(sub_83001818, 0x82BD9954);
    PushScriptFilePathStatus(frame, ctx.r29.u64, 0x82BD9968);
    frame.Leave(__restgprlr_28, 128);
  }

  void ReadRequiredPairedScriptPath(const fable2::ui::GuestFrame& frame, uint32_t index, PPCRegister& path,
                      uint32_t convert_resume, uint32_t collect_resume, uint32_t error_resume) const {
    SelectRenamePathSlot(index, false);
    auto& tag = index == 0 ? ctx.r10 : ctx.r11;
    tag.u64 = fable2_ui_script_file_tag(base, ctx.r4.u32);
    if (index == 0) {
      ctx.r11.s64 = -2113339392;
      ctx.r28.s64 = ctx.r11.s64 + 1744;
    }
    ctx.cr6.compare<int32_t>(tag.s32, 4, ctx.xer);
    bool ready = ctx.cr6.eq;
    if (!ready) {
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess1776_82BCBDC8, convert_resume);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      ready = !ctx.cr6.eq;
      if (ready) {
        const auto collection = fable2_ui_service_error_collection(base, ctx.r31.u32);
        ctx.r11.u64 = collection.global;
        ctx.r10.u64 = collection.bytes;
        ctx.r9.u64 = collection.limit;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
        if (collection.should_collect) {
          ctx.r3.u64 = ctx.r31.u64;
          frame.Call(ProcessLoopDispatch_8227B8B8, collect_resume);
        }
        SelectRenamePathSlot(index, true);
      }
    }
    if (ready) {
      ctx.r11.u64 = fable2_ui_read_script_handle(base, ctx.r4.u32).value;
      path.u64 = ctx.r11.u64 + 16;
      ctx.xer.ca = path.u64 > UINT32_MAX;
      ctx.cr0.compare<int32_t>(path.s32, 0, ctx.xer);
      if (!ctx.cr0.eq) {
        return;
      }
    } else {
      path.u64 = 0;
    }
    ctx.r4.u64 = index + 1;
    ctx.r5.u64 = fable2_ui_script_file_option(base, ctx.r28.u32, 4).value;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BC68F0, error_resume);
  }

  void SelectRenamePathSlot(uint32_t index, bool converted) const {
    const auto slot = fable2_ui_script_file_slot(base, ctx.r31.u32, index);
    auto& top = index == 0 && converted ? ctx.r11 : ctx.r10;
    top.u64 = slot.top;
    ctx.cr6.compare<uint32_t>(static_cast<uint32_t>(slot.address), top.u32, ctx.xer);
    ctx.r4.u64 = ctx.cr6.lt ? slot.address : ctx.r30.u64;
  }

  void PushScriptFilePathStatus(const fable2::ui::GuestFrame& frame, uint64_t path,
                               uint32_t resume) const {
    ctx.r11.u64 = fable2_ui_script_file_status_bits(ctx.r3.u32);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r11.u64 >> 5;
    ctx.r5.u64 = path;
    frame.Call(sub_82BD9640, resume);
  }

  void GenerateTemporaryScriptPath() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(128, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    frame.Call(sub_83000A18, 0x82BD998C);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -2112880640;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.u64 = fable2_ui_script_handle_type(-4216);
      frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD99A4);
    } else {
      ctx.r10.u64 = ctx.r1.u64 + 96;
      const auto path = fable2_ui_script_file_line(base, ctx.r10.u32);
      ctx.r9.u64 = 0;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      ctx.r4.u64 = ctx.r10.u64;
      ctx.r11.u64 = path.length;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = path.length;
      frame.Call(InsertHashEntry_8219CDA8, 0x82BD99E8);
      ctx.r3.u64 = 1;
    }
    frame.LeaveInline(128, false);
  }

  void SetScriptDateField() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    frame.Frame(96);
    ctx.r11.s64 = ctx.r5.s32;
    ctx.r9.u64 = 3;
    REX_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r11.u64;
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    ctx.r5.u64 = ctx.r4.u64;
    const auto result = fable2_ui_append_script_float(base, ctx.r3.u32, ctx.f13.f64);
    ctx.f12.f64 = result.value;
    ctx.r10.u64 = result.initial_cursor;
    ctx.r11.u64 = result.cursor;
    ctx.r8.u64 = result.advanced;
    ctx.r4.s64 = -2;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BD9AE0);
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void GetScriptDateField() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BD9AF8, 160);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.s64 = -1;
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BD9B14);
    const auto value = fable2_ui_service_error_slot(base, ctx.r31.u32);
    ctx.r3.u64 = value.slot;
    ctx.r11.u64 = value.tag;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
    bool numeric = ctx.cr6.eq;
    if (!numeric) {
      ctx.r4.u64 = ctx.r1.u64 + 112;
      frame.Call(ProcessAndCheckAndProcess3_82BCBD48, 0x82BD9B30);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      numeric = !ctx.cr6.eq;
    }
    if (numeric) {
      ctx.r4.s64 = -1;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndReadConvertedValue_82BC59D0, 0x82BD9B44);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
      if (ctx.cr6.lt) {
        ctx.r11.s64 = -2112880640;
        ctx.r5.u64 = ctx.r30.u64;
        ctx.r4.u64 = fable2_ui_script_handle_type(-4176);
        ctx.r3.u64 = ctx.r31.u64;
        frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD9B74);
        frame.Leave(__restgprlr_29, 160);
        return;
      }
      ctx.r3.u64 = ctx.r29.u64;
    }
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    frame.Leave(__restgprlr_29, 160);
  }

  bool HasSecondScriptTimeArgument() const {
    const auto slot = fable2_ui_script_file_slot(base, ctx.r31.u32, 1);
    ctx.r11.u64 = slot.address;
    ctx.r10.u64 = slot.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      return false;
    }
    ctx.r10.s64 = -2113339392;
    ctx.r9.s64 = ctx.r10.s64 + 1876;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.eq) {
      return false;
    }
    ctx.r11.u64 = fable2_ui_script_file_tag(base, ctx.r11.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    return ctx.cr6.gt;
  }

  void ScriptTimeDifference() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 24, ctx.f31.u64);
    frame.Frame(128);
    ctx.r31.u64 = ctx.r3.u64;
    if (HasSecondScriptTimeArgument()) {
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndGetPointerAndProcess_821885C0, 0x82BDA120);
      ctx.fpscr.disableFlushMode();
      ctx.f31.u64 = ctx.f1.u64;
    } else {
      ctx.r11.s64 = -2113273856;
      ctx.fpscr.disableFlushMode();
      ctx.f31.f64 = fable2_ui_script_file_number(base, ctx.r11.u32 - 27468);
    }
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndGetPointerAndProcess_821885C0, 0x82BDA130);
    ctx.fpscr.disableFlushMode();
    ctx.f0.s64 = fable2_ui_script_time_integer(ctx.f1.f64);
    ctx.f13.s64 = fable2_ui_script_time_integer(ctx.f31.f64);
    REX_STORE_U64(ctx.r1.u32 + 80, ctx.f0.u64);
    REX_STORE_U64(ctx.r1.u32 + 88, ctx.f13.u64);
    ctx.r3.u64 = ctx.f0.u64;
    ctx.r4.u64 = ctx.f13.u64;
    frame.Call(sub_83002218, 0x82BDA14C);
    ctx.r10.u64 = 3;
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f1.f64);
    ctx.f12.f64 = result.value;
    ctx.r11.u64 = result.cursor;
    ctx.r9.u64 = result.advanced;
    ctx.r3.u64 = 1;
    ctx.r1.u64 += 128;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void FormatScriptDate() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BD9BA0, 864);
    ctx.r11.s64 = -2112946176;
    ctx.r6.u64 = 0;
    ctx.r5.u64 = ctx.r11.u64 + 12872;
    ctx.r4.u64 = 1;
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(ProcessAndCheckAndProcess_82BC6E30, 0x82BD9BBC);
    ctx.r29.u64 = ctx.r3.u64;
    const bool explicit_time = HasSecondScriptTimeArgument();
    if (explicit_time) {
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndGetPointerAndProcess_821885C0, 0x82BD9C0C);
      ctx.fpscr.disableFlushMode();
      ctx.f0.s64 = fable2_ui_script_time_integer(ctx.f1.f64);
      ctx.r11.u64 = ctx.f0.u64;
    } else {
      ctx.r3.u64 = 0;
      frame.Call(sub_83000E70, 0x82BD9BF8);
    }
    REX_STORE_U64(ctx.r1.u32 + 88, explicit_time ? ctx.f0.u64 : ctx.r3.u64);
    ReadScriptCalendar(frame);
    if (ctx.cr6.eq) {
      const auto nil = fable2_ui_script_service_result(base, ctx.r31.u32, false);
      ctx.r11.u64 = nil.cursor;
      ctx.r10.u64 = 0;
      ctx.r9.u64 = nil.advanced;
    } else {
      const auto text = fable2_ui_compare_script_date_text(base, ctx.r29.u64, fable2_ui_script_handle_type(-4140));
      ctx.r11.u64 = text.format;
      ctx.r10.u64 = text.literal;
      ctx.r9.u64 = text.difference;
      ctx.r8.u64 = text.last_literal;
      ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        WriteScriptDateTable(frame);
      } else {
        WriteScriptDateText(frame);
      }
    }
    ctx.r3.u64 = 1;
    frame.Leave(__restgprlr_29, 864);
  }

  void ReadScriptCalendar(const fable2::ui::GuestFrame& frame) const {
    ctx.r11.u64 = fable2_ui_script_file_format_prefix(base, ctx.r29.u32);
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, '!', ctx.xer);
    if (ctx.cr6.eq) {
      frame.Call(sub_83001D98, 0x82BD9C30);
      ++ctx.r29.u64;
    } else {
      frame.Call(sub_830021B8, 0x82BD9C3C);
    }
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
  }

  void WriteScriptDateTable(const fable2::ui::GuestFrame& frame) const {
    ctx.r5.u64 = 9;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndAppendNode_82BC5CD8, 0x82BD9CB4);
    const std::array<PPCRegister*, 8> scratch{
        &ctx.r11, &ctx.r10, &ctx.r9, &ctx.r8, &ctx.r7, &ctx.r6, &ctx.r5, &ctx.r4,
    };
    constexpr std::array<uint32_t, 8> resumes{
        0x82BD9CC8, 0x82BD9CDC, 0x82BD9CF0, 0x82BD9D04, 0x82BD9D1C, 0x82BD9D34, 0x82BD9D4C, 0x82BD9D64,
    };
    for (uint32_t index = 0; index < resumes.size(); ++index) {
      const auto name = fable2_ui_script_date_name(index);
      const auto field = fable2_ui_script_date_field(base, ctx.r30.u32, index);
      scratch[index]->u64 = name.table;
      if (index >= 4) {
        ctx.r11.u64 = field.raw;
      }
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.u64 = name.key;
      ctx.r5.u64 = field.value;
      frame.Call(sub_82BD9A98, resumes[index]);
    }
    ctx.r11.u64 = fable2_ui_read_script_handle(base, ctx.r30.u32 + 32).value;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r11.u64 = fable2_ui_script_file_status_bits(ctx.r11.u32);
      const auto value = fable2_ui_append_script_date_dst(base, ctx.r31.u32, (ctx.r11.u64 >> 5) == 0);
      const auto name = fable2_ui_script_date_name(8);
      ctx.r10.u64 = value.initial_cursor;
      ctx.r9.u64 = 1;
      ctx.r8.u64 = ctx.r11.u64 >> 5;
      ctx.r7.u64 = name.table;
      ctx.r6.u64 = ctx.r8.u64 ^ 1;
      ctx.r5.u64 = name.key;
      ctx.r4.s64 = -2;
      ctx.r11.u64 = value.cursor;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ComputeStringHash_82BC5EB0, 0x82BD9DAC);
    }
  }

  void WriteScriptDateText(const fable2::ui::GuestFrame& frame) const {
    const uint32_t buffer = ctx.r1.u32 + 96;
    fable2_ui_string_buffer_init(base, buffer, ctx.r31.u32);
    ctx.r10.u64 = ctx.r1.u64 + 108;
    ctx.r9.u64 = '%';
    ctx.r8.u64 = fable2_ui_script_file_format_prefix(base, ctx.r29.u32);
    REX_STORE_U8(ctx.r1.u32 + 82, 0);
    REX_STORE_U8(ctx.r1.u32 + 80, ctx.r9.u8);
    ctx.r11.s64 = ctx.r8.s8;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      bool replace = false;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, '%', ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_script_file_format_prefix(base, ctx.r29.u32 + 1);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        replace = !ctx.cr6.eq;
      }
      if (replace) {
        ctx.r6.u64 = ctx.r30.u64;
        REX_STORE_U8(ctx.r1.u32 + 81, ctx.r11.u8);
        ctx.r5.u64 = ctx.r1.u64 + 80;
        ctx.r4.u64 = 200;
        ctx.r3.u64 = ctx.r1.u64 + 624;
        ++ctx.r29.u64;
        frame.Call(sub_82CB7D80, 0x82BD9E1C);
        ctx.r5.u64 = ctx.r3.u64;
        ctx.r4.u64 = ctx.r1.u64 + 624;
        ctx.r3.u64 = ctx.r1.u64 + 96;
        frame.Call(sub_82BC7670, 0x82BD9E2C);
      } else {
        ctx.r11.u64 = REX_LOAD_U32(buffer);
        ctx.r10.u64 = ctx.r1.u64 + 620;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
        if (!ctx.cr6.lt) {
          ctx.r3.u64 = ctx.r1.u64 + 96;
          frame.Call(sub_82BC7568, 0x82BD9E48);
          ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
          if (!ctx.cr6.eq) {
            ctx.r3.u64 = ctx.r1.u64 + 96;
            frame.Call(sub_82BC75D8, 0x82BD9E58);
          }
        }
        ctx.r11.u64 = fable2_ui_script_file_format_prefix(base, ctx.r29.u32);
        ctx.r10.u64 = REX_LOAD_U32(buffer);
        ctx.r8.u64 = fable2_ui_string_buffer_put(base, buffer, ctx.r11.u32);
        ctx.r9.u64 = ctx.r8.u64 - 1;
      }
      ++ctx.r29.u64;
      ctx.r11.s64 = static_cast<int8_t>(fable2_ui_script_file_format_prefix(base, ctx.r29.u32));
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    }
    ctx.r3.u64 = ctx.r1.u64 + 96;
    frame.Call(sub_82BC7568, 0x82BD9E8C);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r1.u32 + 100);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 104);
    frame.Call(sub_82BC6490, 0x82BD9E98);
  }

  void ReadScriptTime() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BD9EB0, 176);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = 0;
    const auto slot = fable2_ui_script_file_slot(base, ctx.r31.u32, 0);
    ctx.r11.u64 = slot.address;
    ctx.r10.u64 = slot.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    bool present = ctx.cr6.lt;
    if (present) {
      ctx.r9.s64 = -2113339392;
      ctx.r30.s64 = ctx.r9.s64 + 1876;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
      present = !ctx.cr6.eq;
      if (present) {
        ctx.r9.u64 = fable2_ui_script_file_tag(base, ctx.r11.u32);
        ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
        present = ctx.cr6.gt;
      }
    }
    if (present) {
      ctx.r11.u64 = fable2_ui_script_file_tag(base, ctx.r11.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.s64 = -2113339392;
        ctx.r4.u64 = 1;
        ctx.r10.u64 = ctx.r11.u64 + 1744;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r5.u64 = fable2_ui_script_file_option(base, ctx.r10.u32, 5).value;
        frame.Call(sub_82BC68F0, 0x82BD9F28);
      }
      ReadScriptTimeTable(frame);
    } else {
      ctx.r3.u64 = 0;
      frame.Call(sub_83000E70, 0x82BD9EF0);
    }

    REX_STORE_U64(ctx.r1.u32 + 80, ctx.r3.u64);
    ctx.cr6.compare<int64_t>(ctx.r3.s64, -1, ctx.xer);
    if (ctx.cr6.eq) {
      const auto nil = fable2_ui_script_service_result(base, ctx.r31.u32, false);
      ctx.r11.u64 = nil.cursor;
      ctx.r10.u64 = nil.advanced;
    } else {
      ctx.fpscr.disableFlushMode();
      ctx.f0.u64 = REX_LOAD_U64(ctx.r1.u32 + 80);
      ctx.r10.u64 = 3;
      ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
      const auto result = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f13.f64);
      ctx.f12.f64 = result.value;
      ctx.r11.u64 = result.cursor;
      ctx.r9.u64 = result.advanced;
    }
    ctx.r3.u64 = 1;
    frame.Leave(__restgprlr_29, 176);
  }

  void ReadScriptTimeTable(const fable2::ui::GuestFrame& frame) const {
    const auto stack = fable2_ui_normalize_script_first_argument(base, ctx.r31.u32);
    if (stack.filled) {
      ctx.r8.u64 = stack.next;
      ctx.cr6.compare<uint32_t>(stack.last_filled, static_cast<uint32_t>(stack.next), ctx.xer);
    } else {
      ctx.cr6.compare<uint32_t>(stack.before, static_cast<uint32_t>(stack.next), ctx.xer);
    }
    ctx.r11.u64 = stack.bottom;
    ctx.r9.u64 = stack.next;
    const std::array<PPCRegister*, 6> scratch{
        &ctx.r10, &ctx.r8, &ctx.r7, &ctx.r6, &ctx.r4, &ctx.r11,
    };
    constexpr std::array<int64_t, 6> defaults{0, 0, 12, -1, -1, -1};
    constexpr std::array<uint32_t, 6> resumes{
        0x82BD9F84, 0x82BD9F9C, 0x82BD9FB4, 0x82BD9FCC, 0x82BD9FE4, 0x82BDA000,
    };
    for (uint32_t index = 0; index < resumes.size(); ++index) {
      const auto name = fable2_ui_script_date_name(index);
      scratch[index]->u64 = name.table;
      ctx.r4.u64 = name.key;
      ctx.r5.s64 = defaults[index];
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BD9AF0, resumes[index]);
      uint32_t value = ctx.r3.u32;
      if (index == 4) {
        --ctx.r3.u64;
        ctx.r11.s64 = -2112880640;
        value = ctx.r3.u32;
      } else if (index == 5) {
        ctx.r10.u64 = ctx.r3.u64 - 1900;
        value = ctx.r10.u32;
      }
      REX_STORE_U32(ctx.r1.u32 + 96 + 4 * index, value);
    }
    const auto dst = fable2_ui_script_date_name(8);
    ctx.r9.u64 = dst.table;
    ctx.r4.s64 = -1;
    ctx.r5.u64 = dst.key;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BDA01C);
    const auto slot = fable2_ui_service_error_slot(base, ctx.r31.u32);
    ctx.r11.u64 = slot.slot;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = slot.tag;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    }
    if (static_cast<uint32_t>(slot.slot) != ctx.r30.u32 && slot.tag == 0) {
      ctx.r10.s64 = -1;
    } else {
      ctx.r4.s64 = -1;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BC5A30, 0x82BDA04C);
      ctx.r10.u64 = ctx.r3.u64;
    }
    ctx.r3.u64 = ctx.r1.u64 + 96;
    REX_STORE_U32(ctx.r1.u32 + 128, ctx.r10.u32);
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    frame.Call(sub_83001B08, 0x82BDA068);
  }

  void RegisterScriptFileLibrary() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BD93F8, 112);
    ctx.r11.s64 = -2112880640;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = fable2_ui_script_handle_type(-4576);
    frame.Call(ProcessAndHashAndAppend_82BC6C30, 0x82BD940C);
    ctx.r10.s64 = -2113142784;
    ctx.r4.s64 = -2;
    ctx.r5.u64 = ctx.r10.u64 - 9496;
    ctx.r3.u64 = ctx.r31.u64;
    const auto receiver = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 8);
    ctx.r9.u64 = receiver.destination;
    ctx.r8.u64 = receiver.payload;
    ctx.r7.u64 = receiver.tag;
    ctx.r11.u64 = receiver.cursor;
    ctx.r6.u64 = receiver.advanced;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BD9440);
    ctx.r11.s64 = -2113339392;
    ctx.r29.u64 = ctx.r11.u64 + 720;
    RegisterNamedScriptFunctions(frame, 0x82BD9468, 0x82BD9478);

    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(GrowAndZeroBuffer_82BC55B8, 0x82BD9494);
    ctx.r5.u64 = 1;
    ctx.r4.u64 = 2;
    frame.Call(ProcessAndAppendNode_82BC5CD8, 0x82BD94A0);
    ctx.r4.s64 = -10001;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndDispatchAndProcess21_82BC56F8, 0x82BD94AC);
    ctx.r11.s64 = -2112880640;
    ctx.r5.u64 = ctx.r29.u64 - 96;
    ctx.r4.u64 = fable2_ui_script_handle_type(-4740);
    ctx.r6.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndCountAndProcess_82BC7060, 0x82BD94C4);

    AllocateRegisteredScriptFile(frame, 0, 0x82BD94C8, 0x82BD94D4);
    RegisterDefaultScriptFile(frame, false);
    AllocateRegisteredScriptFile(frame, 32, 0x82BD9524, 0x82BD9530);
    RegisterDefaultScriptFile(frame, true);
    AllocateRegisteredScriptFile(frame, 64, 0x82BD9580, 0x82BD958C);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r10.s64 = -2112880640;
    ctx.r4.s64 = -2;
    ctx.r5.u64 = fable2_ui_script_handle_type(-4348);
    ctx.r3.u64 = ctx.r31.u64;
    fable2_ui_store_script_handle(base, ctx.r11.u32, ctx.r30.u32);
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BD95A8);

    FinishScriptFileLibrary(frame);
    ctx.r3.u64 = 1;
    frame.Leave(__restgprlr_29, 112);
  }

  void RegisterNamedScriptFunctions(const fable2::ui::GuestFrame& frame, uint32_t create_resume,
                                    uint32_t store_resume) const {
    ctx.r30.u64 = ctx.r29.u64;
    struct RegisterCall {
      const UiFlow& flow;
      const fable2::ui::GuestFrame& frame;
      uint32_t create_resume, store_resume;
      std::exception_ptr failure;
    } call{*this, frame, create_resume, store_resume, nullptr};
    const auto end = fable2_ui_register_script_file_functions(
        base, ctx.r30.u64, &call,
        [](void* opaque, uint64_t entry, uint32_t name, uint32_t target) {
          auto& call = *static_cast<RegisterCall*>(opaque);
          const auto& flow = call.flow;
          auto& ctx = flow.ctx;
          ctx.r30.u64 = entry;
          ctx.r11.u64 = name;
          ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
          ctx.r5.u64 = 0;
          ctx.r4.u64 = target;
          ctx.r3.u64 = ctx.r31.u64;
          try {
            call.frame.Call(ProcessApply_8227B7E0, call.create_resume);
            ctx.r4.s64 = -2;
            ctx.r3.u64 = ctx.r31.u64;
            ctx.r5.u64 = fable2_ui_read_script_handle(flow.base, ctx.r30.u32).value;
            call.frame.Call(ComputeStringHash_82BC5EB0, call.store_resume);
            return true;
          } catch (...) {
            call.failure = std::current_exception();
            return false;
          }
        });
    if (call.failure) {
      std::rethrow_exception(call.failure);
    }
    ctx.r30.u64 = end;
    ctx.r11.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
  }

  void AllocateRegisteredScriptFile(const fable2::ui::GuestFrame& frame, uint32_t offset,
                                    uint32_t global_resume, uint32_t allocate_resume) const {
    frame.Call(GetGlobalPtr3_82240578, global_resume);
    ctx.r30.u64 = ctx.r3.u64 + offset;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndDispatchAndProcess13_82BD7DD8, allocate_resume);
  }

  void RegisterDefaultScriptFile(const fable2::ui::GuestFrame& frame, bool output) const {
    auto& userdata = output ? ctx.r11 : ctx.r10;
    userdata.u64 = ctx.r3.u64;
    ctx.r5.u64 = output ? 2 : 1;
    ctx.r4.s64 = -10001;
    ctx.r3.u64 = ctx.r31.u64;
    fable2_ui_store_script_handle(base, userdata.u32, ctx.r30.u32);
    const auto value = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 8);
    if (output) {
      ctx.r10.u64 = value.destination;
      ctx.r9.u64 = value.payload;
      ctx.r8.u64 = value.tag;
      ctx.r7.u64 = value.advanced;
    } else {
      ctx.r9.u64 = value.destination;
      ctx.r8.u64 = value.payload;
      ctx.r7.u64 = value.tag;
      ctx.r6.u64 = value.advanced;
    }
    ctx.r11.u64 = value.cursor;
    frame.Call(ProcessAndStoreIndexedValue_82BC5F48, output ? 0x82BD9568 : 0x82BD950C);
    if (output) {
      ctx.r6.s64 = -2112880640;
    }
    ctx.r4.s64 = -2;
    ctx.r5.u64 = fable2_ui_script_handle_type(output ? -4356 : -4364);
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ComputeStringHash_82BC5EB0, output ? 0x82BD957C : 0x82BD9520);
  }

  void FinishScriptFileLibrary(const fable2::ui::GuestFrame& frame) const {
    ctx.r9.s64 = -2112880640;
    ctx.r4.s64 = -1;
    ctx.r5.u64 = fable2_ui_script_handle_type(-4636);
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BD95BC);
    ctx.r5.u64 = 1;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndAppendNode_82BC5CD8, 0x82BD95CC);
    ctx.r8.s64 = -2101542912;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r8.u64 + 32320;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessApply_8227B7E0, 0x82BD95E0);
    ctx.r7.s64 = -2112880640;
    ctx.r4.s64 = -2;
    ctx.r30.u64 = fable2_ui_script_handle_type(-4516);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r30.u64;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BD95F8);
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndCheckAndProcess2_822C06C0, 0x82BD9604);
    const auto top = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    ctx.r11.u64 = top + 8;
    ctx.r6.s64 = -2101542912;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r6.u64 + 32408;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessApply_8227B7E0, 0x82BD9624);
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.s64 = -10001;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BD9634);
  }

  void SelectScriptLocale() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BDA190, 112);
    ctx.r6.u64 = 0;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 1;
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(ProcessAndCheckAndProcess_82BC6E30, 0x82BDA1A8);
    ctx.r11.s64 = -2113339392;
    ctx.r10.s64 = -2113011712;
    ctx.r30.u64 = ctx.r11.u64 + 412;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r6.u64 = ctx.r30.u64 + 24;
    ctx.r5.u64 = ctx.r10.u64 - 11820;
    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BC6AF8, 0x82BDA1CC);
    const auto option = fable2_ui_script_file_option(base, ctx.r30.u32, ctx.r3.u32);
    ctx.r9.u64 = option.offset;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = option.value;
    frame.Call(sub_82FFFB68, 0x82BDA1DC);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      const auto nil = fable2_ui_script_service_result(base, ctx.r31.u32, false);
      ctx.r11.u64 = nil.cursor;
      ctx.r10.u64 = 0;
      ctx.r9.u64 = nil.advanced;
    } else {
      const auto text = fable2_ui_script_file_line(base, ctx.r4.u32);
      ctx.r10.u64 = 0;
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
      ctx.r11.u64 = text.length;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = text.length;
      frame.Call(InsertHashEntry_8219CDA8, 0x82BDA234);
    }
    ctx.r3.u64 = 1;
    frame.Leave(__restgprlr_29, 112);
  }

  void FindScriptLibraryHandle() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_27, 0x82BDA2D0, 160);
    ctx.r11.s64 = -2112946176;
    ctx.r10.s64 = -2112946176;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r11.u64 + 10428;
    ctx.r28.u64 = ctx.r10.u64 + 10440;
    ctx.r31.u64 = ctx.r3.u64;
    FormatScriptLibraryKey(frame, 0x82BDA2FC);
    const auto lookup = fable2_ui_script_library_lookup(base, ctx.r31.u32);
    ctx.r11.u64 = lookup.top;
    ctx.r10.u64 = lookup.global;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r6.u64 = lookup.field;
    ctx.r4.u64 = ctx.r10.u64 + 92;
    ctx.r5.u64 = ctx.r6.u64;
    frame.Call(DispatchValueProcess_821CF320, 0x82BDA318);
    const auto result = fable2_ui_service_error_slot(base, ctx.r31.u32);
    ctx.r11.u64 = result.slot;
    ctx.r10.s64 = -2113339392;
    ctx.r9.u64 = ctx.r10.u64 + 1876;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    const bool sentinel = ctx.cr6.eq;
    if (!sentinel) {
      ctx.r10.u64 = result.tag;
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    }
    if (sentinel || !ctx.cr6.eq) {
      ctx.r4.s64 = -1;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(GetTypedField_822AF338, 0x82BDA348);
    } else {
      CreateScriptLibraryHandle(frame);
    }
    frame.Leave(__restgprlr_27, 160);
  }

  void FormatScriptLibraryKey(const fable2::ui::GuestFrame& frame, uint32_t resume) const {
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndProcessAndProcess342_82BC5C08, resume);
  }

  void CreateScriptLibraryHandle(const fable2::ui::GuestFrame& frame) const {
    fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    ctx.r4.u64 = 4;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndDispatchAndProcess_82BC6558, 0x82BDA360);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r11.u64 = 0;
    ctx.r10.s64 = -2112946176;
    ctx.r4.s64 = -10000;
    ctx.r5.u64 = ctx.r10.u64 + 10448;
    fable2_ui_store_script_handle(base, ctx.r27.u32, 0);
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BDA380);
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndDispatchByType_82BC5FF0, 0x82BDA38C);
    FormatScriptLibraryKey(frame, 0x82BDA3A0);
    const auto value = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 16);
    ctx.r9.u64 = value.destination;
    ctx.r4.s64 = -10000;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r8.u64 = value.payload;
    ctx.r7.u64 = value.tag;
    ctx.r11.u64 = value.cursor;
    ctx.r6.u64 = value.advanced;
    frame.Call(sub_82BC5E60, 0x82BDA3CC);
    ctx.r3.u64 = ctx.r27.u64;
  }

  void ReadScriptLibraryLoadError() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(sub_82BDA2C8, 0x82BDA434);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r5.u64 = 58;
    ctx.r3.u64 = ctx.r31.u64;
    const auto handle = fable2_ui_read_script_handle(base, ctx.r30.u32);
    ctx.cr6.compare<uint32_t>(handle.value, 0, ctx.xer);
    ctx.r11.s64 = -2112946176;
    ctx.r4.u64 = ctx.r11.u64 + 10368;
    if (handle.missing) {
      frame.Call(InsertHashEntry_8219CDA8, 0x82BDA458);
      ctx.r10.u64 = 0;
      ctx.r3.u64 = 1;
      fable2_ui_store_script_handle(base, ctx.r30.u32, 0);
    } else {
      frame.Call(InsertHashEntry_8219CDA8, 0x82BDA46C);
      ctx.r3.u64 = 2;
    }
    frame.LeaveInline(112, true);
  }

  void LoadScriptLibrary() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BDA490, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = -2113339392 + 1876;
    ReadRequiredPairedScriptPath(frame, 0, ctx.r29, 0x82BDA4D0, 0x82BDA4FC, 0x82BDA52C);
    ReadRequiredPairedScriptPath(frame, 1, ctx.r30, 0x82BDA558, 0x82BDA584, 0x82BDA5B8);
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BDA418, 0x82BDA5C8);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 1;
    } else {
      const auto nil = fable2_ui_script_service_result(base, ctx.r31.u32, false);
      ctx.r11.u64 = nil.cursor;
      ctx.r10.u64 = 0;
      ctx.r4.s64 = -2;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r9.u64 = nil.advanced;
      frame.Call(ProcessAndShiftAndCopy_82BC5690, 0x82BDA604);
      ctx.cr6.compare<int32_t>(ctx.r30.s32, 1, ctx.xer);
      ctx.r11.s64 = -2112946176;
      ctx.r4.u64 = ctx.r11.u64 + (ctx.cr6.eq ? 10460 : 10468);
      PushScriptText(frame, 0x82BDA648);
      ctx.r3.u64 = 3;
    }
    frame.Leave(__restgprlr_28, 128);
  }

  void PushScriptText(const fable2::ui::GuestFrame& frame, uint32_t resume) const {
    const auto text = fable2_ui_script_file_line(base, ctx.r4.u32);
    ctx.r10.u64 = 0;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ctx.r11.u64 = text.length;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = text.length;
    frame.Call(InsertHashEntry_8219CDA8, resume);
  }

  void CollectScriptPackageStrings(const fable2::ui::GuestFrame& frame, uint32_t resume) const {
    const auto collection = fable2_ui_service_error_collection(base, ctx.r31.u32);
    ctx.r11.u64 = collection.global;
    ctx.r10.u64 = collection.bytes;
    ctx.r9.u64 = collection.limit;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (collection.should_collect) {
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessLoopDispatch_8227B8B8, resume);
    }
  }

  bool ReadScriptPackageTopString(const fable2::ui::GuestFrame& frame, PPCRegister& tag,
                                  uint32_t convert_resume, uint32_t collect_resume) const {
    const auto value = fable2_ui_service_error_slot(base, ctx.r31.u32);
    ctx.r11.u64 = value.top;
    ctx.r4.u64 = value.slot;
    tag.u64 = value.tag;
    ctx.cr6.compare<int32_t>(tag.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess1776_82BCBDC8, convert_resume);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        return false;
      }
      CollectScriptPackageStrings(frame, collect_resume);
      ctx.r4.u64 = fable2_ui_service_error_slot(base, ctx.r31.u32).slot;
    }
    ctx.r11.u64 = fable2_ui_read_script_handle(base, ctx.r4.u32).value;
    return true;
  }

  bool ReadScriptPackageName(const fable2::ui::GuestFrame& frame, PPCRegister& value,
                             PPCRegister& sentinel, uint32_t convert_resume,
                             uint32_t collect_resume, bool check_address) const {
    ctx.r11.s64 = -2113339392;
    sentinel.u64 = ctx.r11.u64 + 1876;
    const auto arg = fable2_ui_script_file_argument(base, ctx.r31.u32, sentinel.u64);
    ctx.r4.u64 = arg.slot;
    ctx.r10.u64 = arg.top;
    ctx.r11.u64 = arg.tag;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess1776_82BCBDC8, convert_resume);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        value.u64 = 0;
        return false;
      }
      CollectScriptPackageStrings(frame, collect_resume);
      const auto index = fable2_ui_script_file_slot(base, ctx.r31.u32, 0);
      ctx.r11.u64 = index.top;
      ctx.cr6.compare<uint32_t>(static_cast<uint32_t>(index.address), ctx.r11.u32, ctx.xer);
      ctx.r4.u64 = ctx.cr6.lt ? index.address : sentinel.u64;
    }
    ctx.r11.u64 = fable2_ui_read_script_handle(base, ctx.r4.u32).value;
    value.u64 = ctx.r11.u64 + 16;
    if (check_address) {
      ctx.xer.ca = value.u64 > UINT32_MAX;
      ctx.cr0.compare<int32_t>(value.s32, 0, ctx.xer);
      return !ctx.cr0.eq;
    }
    return true;
  }

  void ReportScriptPackageArgumentError(const fable2::ui::GuestFrame& frame, uint32_t resume) const {
    ctx.r11.s64 = -2113339392;
    ctx.r4.u64 = 1;
    ctx.r10.u64 = ctx.r11.u64 + 1744;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = fable2_ui_script_file_option(base, ctx.r10.u32, 4).value;
    frame.Call(sub_82BC68F0, resume);
  }

  void ReportScriptModuleLoadError() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BDA8F8, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r29.u64 = ReadScriptPackageTopString(frame, ctx.r11, 0x82BDA91C, 0x82BDA948) ? ctx.r11.u64 + 16 : 0;
    ReadScriptPackageName(frame, ctx.r5, ctx.r30, 0x82BDA988, 0x82BDA9B4, false);
    ctx.r11.s64 = -2112946176;
    ctx.r7.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r11.u64 + 10524;
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BDA9E8);
    frame.Leave(__restgprlr_28, 160);
  }

  void BuildScriptModuleSymbol() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(128, true);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r4.u64 = '-';
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(FindChar_82CA3980, 0x82BDAB20);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    ctx.r31.u64 = fable2_ui_script_module_symbol_start(ctx.r31.u64, ctx.r3.u64);
    ctx.r11.s64 = -2113929216;
    ctx.r10.s64 = -2113208320;
    ctx.r6.u64 = ctx.r11.u64 + 2924;
    ctx.r5.u64 = ctx.r10.u64 - 6348;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r30.u64;
    frame.Call(sub_82BC71C0, 0x82BDAB48);
    ctx.r9.s64 = -2112946176;
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r9.u64 + 10580;
    ctx.r3.u64 = ctx.r30.u64;
    frame.Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BDAB5C);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r30.u64;
    frame.Call(ProcessAndRemoveFirstElement_82BC5630, 0x82BDAB6C);
    ctx.r3.u64 = ctx.r31.u64;
    frame.LeaveInline(128, true);
  }

  bool CompareScriptPackageTopTag(uint32_t tag) const {
    const auto top = fable2_ui_service_error_slot(base, ctx.r31.u32);
    ctx.r11.u64 = top.slot;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r29.u32, ctx.xer);
    if (ctx.cr6.eq) {
      return false;
    }
    ctx.r11.u64 = top.tag;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, tag, ctx.xer);
    return ctx.cr6.eq;
  }

  void FindPreloadedScriptModule() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BDAE30, 144);
    ctx.r31.u64 = ctx.r3.u64;
    if (!ReadScriptPackageName(frame, ctx.r30, ctx.r29, 0x82BDAE68, 0x82BDAE94, true)) {
      ReportScriptPackageArgumentError(frame, 0x82BDAECC);
    }
    ctx.r11.s64 = -2112946176;
    ctx.r4.s64 = -10001;
    ctx.r5.u64 = ctx.r11.u64 + 10632;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BDAEE0);
    if (!CompareScriptPackageTopTag(5)) {
      ctx.r11.s64 = -2112946176;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.u64 = ctx.r11.u64 + 10640;
      frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BDAF0C);
    }
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BDAF1C);
    if (CompareScriptPackageTopTag(0)) {
      ctx.r11.s64 = -2112946176;
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r11.u64 + 10676;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BDAF4C);
    }
    ctx.r3.u64 = 1;
    frame.Leave(__restgprlr_29, 144);
  }

  void FindScriptPackagePath() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_23, 0x82BDA660, 192);
    ctx.r11.s64 = -2113929216;
    ctx.r10.s64 = -2113208320;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r6.u64 = ctx.r11.u64 + 3060;
    ctx.r5.u64 = ctx.r10.u64 - 6348;
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(sub_82BC71C0, 0x82BDA680);
    ctx.r24.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.s64 = -10001;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BDA694);
    bool path_valid = ReadScriptPackageTopString(frame, ctx.r9, 0x82BDA6B0, 0x82BDA6DC);
    if (path_valid) {
      ctx.r30.u64 = ctx.r11.u64 + 16;
      ctx.xer.ca = ctx.r30.u64 > UINT32_MAX;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      path_valid = !ctx.cr0.eq;
    } else {
      ctx.r30.u64 = 0;
    }
    if (!path_valid) {
      ctx.r11.s64 = -2112946176;
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = ctx.r11.u64 + 10476;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BDA704);
    }
    ctx.r11.s64 = -2113929216;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r11.u64 + 3224;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(InsertHashEntry_8219CDA8, 0x82BDA718);
    ctx.r11.s64 = -2112946176;
    ctx.r10.s64 = -2112946176;
    ctx.r27.s64 = -2091909120;
    ctx.r26.u64 = 4;
    ctx.r25.u64 = ctx.r11.u64 + 10508;
    ctx.r28.u64 = ctx.r10.u64 + 7948;
    ctx.r3.u64 = SearchScriptPackagePaths(frame);
    frame.Leave(__restgprlr_23, 192);
  }

  uint64_t SearchScriptPackagePaths(const fable2::ui::GuestFrame& frame) const {
    while (true) {
      const auto entry = fable2_ui_script_package_path_entry(base, ctx.r30.u64);
      ctx.r30.u64 = entry.path;
      ctx.r11.u64 = entry.first_byte;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        return 0;
      }
      ctx.r4.u64 = ';';
      ctx.r3.u64 = ctx.r30.u64;
      frame.Call(FindChar_82CA3980, 0x82BDA764);
      ctx.r29.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        const auto line = fable2_ui_script_file_line(base, ctx.r30.u32);
        ctx.r10.u64 = 0;
        ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
        ctx.r11.u64 = line.length;
        ctx.r29.u64 = ctx.r30.u64 + line.length;
      }
      CollectScriptPackageStrings(frame, 0x82BDA7B0);
      ctx.r5.u64 = ctx.r29.u64 - ctx.r30.u64;
      ctx.r23.u64 = fable2_ui_script_library_lookup(base, ctx.r31.u32).top;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ComputeHash_8227BA30, 0x82BDA7C4);
      const auto piece = fable2_ui_string_push_run(base, ctx.r31.u32, ctx.r23.u32, ctx.r3.u32, 0);
      ctx.r30.u64 = ctx.r29.u64;
      ctx.r11.u64 = piece.next_top;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        return 0;
      }
      ctx.r4.u64 = ReadScriptPackageTopString(frame, ctx.r10, 0x82BDA7FC, 0x82BDA828) ? ctx.r11.u64 + 16 : 0;
      ctx.r5.u64 = ctx.r28.u64;
      ctx.r6.u64 = ctx.r24.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BC71C0, 0x82BDA848);
      ctx.r29.u64 = ctx.r3.u64;
      ctx.r4.s64 = -2;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndRemoveFirstElement_82BC5630, 0x82BDA858);
      ctx.r11.u64 = fable2_ui_read_script_handle(base, ctx.r27.u32 - 18972).value;
      ctx.r3.u64 = ctx.r29.u64;
      ctx.ctr.u64 = ctx.r11.u64;
      ctx.lr = 0x82BDA868;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        return ctx.r29.u64;
      }
      AppendScriptPackagePathError(frame);
    }
  }

  void AppendScriptPackagePathError(const fable2::ui::GuestFrame& frame) const {
    ctx.r4.u64 = ctx.r25.u64;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BDA880);
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndRemoveFirstElement_82BC5630, 0x82BDA88C);
    CollectScriptPackageStrings(frame, 0x82BDA8A8);
    JoinScriptPackageStack(frame, 0x82BDA8C8);
    ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    ctx.r11.u64 = ctx.r8.u64 + 8;
  }

  void JoinScriptPackageStack(const fable2::ui::GuestFrame& frame, uint32_t resume) const {
    const auto stack = fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r4.u64 = 2;
    ctx.r10.u64 = stack.bottom;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r9.u64 = stack.delta;
    ctx.xer.ca = stack.carry;
    ctx.r11.s64 = stack.count;
    ctx.r5.s64 = static_cast<int64_t>(stack.count) - 1;
    frame.Call(ProcessAndDispatchElements2_822CE098, resume);
  }

  void SearchScriptSourceModule() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ReadRequiredScriptFileName(frame, 0x82BDAA38, 0x82BDAA64, 0x82BDAA9C);
    ctx.r11.s64 = -2112946176;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r11.u64 + 10572;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BDA658, 0x82BDAAB0);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndComputeAndDispatch_82BC7950, 0x82BDAAC8);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r31.u64;
        frame.Call(sub_82BDA8F0, 0x82BDAADC);
      }
    }
    ctx.r3.u64 = 1;
    frame.LeaveInline(112, true);
  }

  void SearchScriptNativeModule(bool root_only) const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, root_only ? 0x82BDAC90 : 0x82BDAB90, root_only ? 144 : 112);
    ctx.r31.u64 = ctx.r3.u64;
    if (!ReadScriptPackageName(frame, ctx.r29, ctx.r30, root_only ? 0x82BDACC8 : 0x82BDABC8,
                              root_only ? 0x82BDACF4 : 0x82BDABF4, true)) {
      ReportScriptPackageArgumentError(frame, root_only ? 0x82BDAD2C : 0x82BDAC2C);
    }
    if (root_only) {
      ctx.r4.u64 = '.';
      ctx.r3.u64 = ctx.r29.u64;
      frame.Call(FindChar_82CA3980, 0x82BDAD38);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        frame.Leave(__restgprlr_29, 144);
        return;
      }
      ctx.r5.u64 = ctx.r3.u64 - ctx.r29.u64;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(InsertHashEntry_8219CDA8, 0x82BDAD58);
      ctx.r4.u64 = ReadScriptPackageTopString(frame, ctx.r11, 0x82BDAD74, 0x82BDADA0) ? ctx.r11.u64 + 16 : 0;
    } else {
      ctx.r4.u64 = ctx.r29.u64;
    }
    ctx.r11.s64 = -2112946176;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r11.u64 + 10592;
    frame.Call(sub_82BDA658, root_only ? 0x82BDADC0 : 0x82BDAC40);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      LoadScriptNativeModule(frame, root_only);
    }
    ctx.r3.u64 = 1;
    frame.Leave(__restgprlr_29, root_only ? 144 : 112);
  }

  void LoadScriptNativeModule(const fable2::ui::GuestFrame& frame, bool root_only) const {
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BDAAF8, root_only ? 0x82BDADD8 : 0x82BDAC58);
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BDA418, root_only ? 0x82BDADE8 : 0x82BDAC68);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      return;
    }
    if (root_only) {
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 2, ctx.xer);
    }
    if (!root_only || !ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BDA8F0, root_only ? 0x82BDAE04 : 0x82BDAC7C);
    }
    if (root_only) {
      ctx.r11.s64 = -2112946176;
      ctx.r6.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r11.u64 + 10600;
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BDAE1C);
    }
  }

  void RequireScriptModule() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_23, 0x82BDAF60, 192);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r23.u64 = 0;
    if (!ReadScriptPackageName(frame, ctx.r29, ctx.r25, 0x82BDAF9C, 0x82BDAFC8, true)) {
      ReportScriptPackageArgumentError(frame, 0x82BDB000);
    }
    const auto stack = fable2_ui_normalize_script_first_argument(base, ctx.r31.u32);
    ctx.r11.u64 = stack.bottom;
    ctx.r10.s64 = -2112946176;
    ctx.r4.s64 = -10000;
    ctx.r9.u64 = stack.next;
    ctx.r5.u64 = ctx.r10.u64 + 8136;
    if (stack.filled) {
      ctx.r8.u64 = stack.next;
      ctx.cr6.compare<uint32_t>(stack.last_filled, static_cast<uint32_t>(stack.next), ctx.xer);
    } else {
      ctx.cr6.compare<uint32_t>(stack.before, static_cast<uint32_t>(stack.next), ctx.xer);
    }
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BDB05C);
    LookupRequiredScriptModule(frame, 0x82BDB06C);
    if (!HasLoadedScriptModule()) {
      RequireScriptModuleFromLoaders(frame);
    } else {
      ctx.r4.s64 = -1;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(GetTypedField_822AF338, 0x82BDB09C);
      ctx.r11.s64 = -2113339392;
      ctx.r10.u64 = ctx.r11.u64 + 260;
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r10.u32, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.s64 = -2112946176;
        ctx.r5.u64 = ctx.r29.u64;
        ctx.r4.u64 = ctx.r11.u64 + 10712;
        ctx.r3.u64 = ctx.r31.u64;
        frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BDB0C0);
      }
    }
    ctx.r3.u64 = 1;
    frame.Leave(__restgprlr_23, 192);
  }

  void LookupRequiredScriptModule(const fable2::ui::GuestFrame& frame, uint32_t resume) const {
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, resume);
  }

  bool HasLoadedScriptModule() const {
    const auto cached = fable2_ui_service_error_slot(base, ctx.r31.u32);
    ctx.r10.u64 = cached.top;
    ctx.r11.u64 = cached.tag;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      return false;
    }
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 1, ctx.xer);
    if (!ctx.cr6.eq) {
      return true;
    }
    ctx.r11.u64 = fable2_ui_read_script_handle(base, static_cast<uint32_t>(cached.slot)).value;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void RequireScriptModuleFromLoaders(const fable2::ui::GuestFrame& frame) const {
    ctx.r11.s64 = -2112946176;
    ctx.r4.s64 = -10001;
    ctx.r5.u64 = ctx.r11.u64 + 10756;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BDB0E0);
    if (!CompareScriptRequireTopTag(5)) {
      ctx.r11.s64 = -2112946176;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.u64 = ctx.r11.u64 + 10764;
      frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BDB10C);
    }
    ctx.r11.s64 = -2113929216;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r11.u64 + 3224;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(InsertHashEntry_8219CDA8, 0x82BDB120);
    ctx.r24.u64 = 1;
    ctx.r11.s64 = -2112946176;
    ctx.r28.u64 = ctx.r24.u64;
    ctx.r27.u64 = 4;
    ctx.r26.u64 = ctx.r11.u64 + 10800;
    FindScriptModuleLoader(frame);
    InvokeScriptModuleLoader(frame);
  }

  bool CompareScriptRequireTopTag(uint32_t tag) const {
    const auto top = fable2_ui_service_error_slot(base, ctx.r31.u32);
    ctx.r11.u64 = top.slot;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r25.u32, ctx.xer);
    if (ctx.cr6.eq) {
      return false;
    }
    ctx.r11.u64 = top.tag;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, tag, ctx.xer);
    return ctx.cr6.eq;
  }

  void FindScriptModuleLoader(const fable2::ui::GuestFrame& frame) const {
    while (true) {
      const auto stack = fable2_ui_script_library_lookup(base, ctx.r31.u32);
      ctx.r11.u64 = stack.top;
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = fable2_ui_read_script_handle(base, stack.top - 16).value;
      frame.Call(ElementAccess_821E1498, 0x82BDB144);
      const auto value = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r3.u32);
      ctx.r9.u64 = value.tag;
      ctx.r11.u64 = value.advanced;
      ctx.r10.u64 = value.cursor;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r25.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = fable2_ui_script_file_tag(base, ctx.r10.u32);
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ReportMissingScriptModuleLoader(frame);
        }
      }
      PushScriptModuleLoaderName(frame);
      ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
      ctx.r5.u64 = 1;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.u64 = ctx.r11.u64 - 16;
      frame.Call(IncrementAndCheckThreshold_8219EE00, 0x82BDB268);
      const auto result = fable2_ui_service_error_slot(base, ctx.r31.u32);
      ctx.r11.u64 = result.slot;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r25.u32, ctx.xer);
      bool join = false;
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = result.tag;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 6, ctx.xer);
        if (ctx.cr6.eq) {
          break;
        }
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
        }
        join = ctx.cr6.eq;
      }
      if (join) {
        CollectScriptPackageStrings(frame, 0x82BDB2BC);
        JoinScriptPackageStack(frame, 0x82BDB2DC);
        ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
        ctx.r11.u64 = ctx.r8.u64 + 8;
      } else {
        fable2_ui_script_step_top(base, ctx.r31.u32, -8);
      }
      ++ctx.r28.u64;
    }
  }

  void ReportMissingScriptModuleLoader(const fable2::ui::GuestFrame& frame) const {
    ctx.r4.u64 = ctx.r11.u64 - 16;
    ctx.r10.u64 = fable2_ui_script_file_tag(base, ctx.r4.u32);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    bool text = ctx.cr6.eq;
    if (!text) {
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BDB194);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      text = !ctx.cr6.eq;
      if (text) {
        CollectScriptPackageStrings(frame, 0x82BDB1C0);
        ctx.r4.u64 = fable2_ui_script_library_lookup(base, ctx.r31.u32).top - uint64_t{16};
      }
    }
    if (text) {
      ctx.r11.u64 = fable2_ui_read_script_handle(base, ctx.r4.u32).value;
      ctx.r6.u64 = ctx.r11.u64 + 16;
    } else {
      ctx.r6.u64 = ctx.r23.u64;
    }
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BDB1E0);
  }

  void PushScriptModuleLoaderName(const fable2::ui::GuestFrame& frame) const {
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_set_script_package_stack_tag(base, ctx.r31.u32, ctx.r23.u32);
      return;
    }
    const auto text = fable2_ui_script_file_line(base, ctx.r29.u32);
    const auto collection = fable2_ui_service_error_collection(base, ctx.r31.u32);
    ctx.r10.u64 = collection.global;
    ctx.r11.u64 = uint64_t{text.length} + 1;
    ctx.r9.u64 = text.length;
    ctx.r30.u64 = text.length;
    ctx.r8.u64 = collection.bytes;
    ctx.r7.u64 = collection.limit;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r7.u32, ctx.xer);
    if (collection.should_collect) {
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessLoopDispatch_8227B8B8, 0x82BDB230);
    }
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r30.u64 = fable2_ui_script_library_lookup(base, ctx.r31.u32).top;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ComputeHash_8227BA30, 0x82BDB244);
    fable2_ui_write_script_value(base, ctx.r30.u32, ctx.r3.u32, ctx.r27.u32);
  }

  void InvokeScriptModuleLoader(const fable2::ui::GuestFrame& frame) const {
    ctx.r11.s64 = -2113339392;
    ctx.r9.u64 = 2;
    ctx.r30.u64 = ctx.r11.u64 + 260;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r31.u64;
    const auto marker = fable2_ui_append_script_word(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r10.u64 = marker.initial_cursor;
    ctx.r11.u64 = marker.cursor;
    ctx.r8.u64 = marker.advanced;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BDB330);

    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      const auto nil = fable2_ui_script_service_result(base, ctx.r31.u32, false);
      ctx.r11.u64 = nil.cursor;
      ctx.r10.u64 = nil.advanced;
    } else {
      ctx.r4.u64 = ctx.r29.u64;
      PushScriptText(frame, 0x82BDB37C);
    }
    ctx.r11.u64 = fable2_ui_script_library_lookup(base, ctx.r31.u32).top;
    ctx.r5.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r11.u64 - 16;
    frame.Call(IncrementAndCheckThreshold_8219EE00, 0x82BDB390);
    if (!CompareScriptRequireTopTag(0)) {
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ComputeStringHash_82BC5EB0, 0x82BDB3BC);
    }
    LookupRequiredScriptModule(frame, 0x82BDB3CC);
    const auto result = fable2_ui_service_error_slot(base, ctx.r31.u32);
    ctx.r11.u64 = result.top;
    ctx.r10.u64 = result.tag;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 7, ctx.xer);
    }
    ctx.r10.u64 = fable2_ui_script_package_guard_value(base, static_cast<uint32_t>(result.slot), result.tag);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r30.u32, ctx.xer);
    if (ctx.cr6.eq) {
      fable2_ui_script_service_result(base, ctx.r31.u32, true);
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      const auto value = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 8);
      ctx.r10.u64 = value.payload;
      ctx.r9.u64 = value.tag;
      ctx.r11.u64 = value.cursor;
      ctx.r8.u64 = value.advanced;
      frame.Call(ComputeStringHash_82BC5EB0, 0x82BDB444);
    }
  }

  void DeclareScriptModule() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BDB560, 256);
    ctx.r31.u64 = ctx.r3.u64;
    if (!ReadScriptPackageName(frame, ctx.r30, ctx.r28, 0x82BDB598, 0x82BDB5C4, true)) {
      ReportScriptPackageArgumentError(frame, 0x82BDB5FC);
    }
    if (!FindOrCreateScriptModule(frame)) {
      frame.Leave(__restgprlr_28, 256);
      return;
    }

    ctx.r11.s64 = -2112946176;
    ctx.r4.s64 = -1;
    ctx.r5.u64 = ctx.r11.u64 + 10828;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BDB6C8);
    const bool has_metadata = PopScriptModuleValueWithTag(0);
    if (has_metadata) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndHashAndProcess3_82BDB450, 0x82BDB6FC);
    }

    SetDeclaringScriptEnvironment(frame);
    RunScriptModuleOptions(frame);
    ctx.r3.u64 = 0;
    frame.Leave(__restgprlr_28, 256);
  }

  bool PopScriptModuleValueWithTag(int32_t tag, bool always_pop = true) const {
    const uint64_t top = fable2_ui_script_file_slot(base, ctx.r31.u32, 0).top;
    ctx.r11.u64 = top - 8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r28.u32, ctx.xer);
    bool matches = false;
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = fable2_ui_script_file_tag(base, ctx.r11.u32);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, tag, ctx.xer);
      matches = ctx.cr6.eq;
    }
    if (always_pop || !matches) {
      fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    }
    return matches;
  }

  bool FindOrCreateScriptModule(const fable2::ui::GuestFrame& frame) const {
    const auto stack = fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r10.s64 = -2112946176;
    ctx.r9.u64 = stack.bottom;
    ctx.r4.s64 = -10000;
    ctx.r5.u64 = ctx.r10.u64 + 8136;
    ctx.r8.u64 = stack.delta;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.xer.ca = stack.carry;
    ctx.r11.s64 = stack.count;
    ctx.r29.u64 = ctx.r11.u64 + 1;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BDB624);
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashString2_821E1408, 0x82BDB634);
    if (PopScriptModuleValueWithTag(5, false)) {
      return true;
    }

    ctx.r6.u64 = 1;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.s64 = -10002;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndAppendAndFindChar_82BC7328, 0x82BDB668);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = -2112946176;
      ctx.r4.u64 = ctx.r11.u64 + 8144;
      frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BDB684);
      return false;
    }
    ctx.r4.u64 = ctx.r29.u64;
    const auto module = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 8);
    ctx.r10.u64 = module.payload;
    ctx.r9.u64 = module.tag;
    ctx.r11.u64 = module.cursor;
    ctx.r8.u64 = module.advanced;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BDB6B4);
    return true;
  }

  void SetDeclaringScriptEnvironment(const fable2::ui::GuestFrame& frame) const {
    ctx.r5.u64 = ctx.r1.u64 + 112;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    const auto module = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 8);
    ctx.r10.u64 = module.payload;
    ctx.r9.u64 = module.tag;
    ctx.r11.u64 = module.cursor;
    ctx.r8.u64 = module.advanced;
    frame.Call(ProcessAndIterateAndProcess_82A2B3C0, 0x82BDB72C);
    ctx.r7.s64 = -2112946176;
    ctx.r5.u64 = ctx.r1.u64 + 112;
    ctx.r4.u64 = ctx.r7.u64 + 8680;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndComputeAndProcess26_82BC8CB8, 0x82BDB740);
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    const auto environment = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 16);
    ctx.r6.u64 = environment.destination;
    ctx.r5.u64 = environment.payload;
    ctx.r11.u64 = environment.cursor;
    ctx.r10.u64 = environment.advanced;
    frame.Call(ProcessAndCheckAndProcess2_822C06C0, 0x82BDB76C);
  }

  void RunScriptModuleOptions(const fable2::ui::GuestFrame& frame) const {
    ctx.r11.u64 = fable2_ui_script_file_slot(base, ctx.r31.u32, 0).top;
    --ctx.r29.u64;
    ctx.r9.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    ctx.r30.u64 = 2;
    ctx.cr6.compare<int32_t>(ctx.r29.s32, 2, ctx.xer);
    struct OptionCall {
      const UiFlow& flow;
      const fable2::ui::GuestFrame& frame;
      std::exception_ptr failure;
    } call{*this, frame, nullptr};
    fable2_ui_visit_script_table(&call, 2, ctx.r29.s32, true, [](void* opaque, int32_t index) -> uint32_t {
      auto& call = *static_cast<OptionCall*>(opaque);
      try {
        call.flow.CallScriptModuleOption(call.frame, index);
        return 1;
      } catch (...) {
        call.failure = std::current_exception();
        return 0;
      }
    });
    if (call.failure) {
      std::rethrow_exception(call.failure);
    }
  }

  void CallScriptModuleOption(const fable2::ui::GuestFrame& frame, int32_t index) const {
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(GetIndexedPointer_82BC5448, 0x82BDB794);
    const auto option = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = option.destination;
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r9.u64 = option.payload;
    ctx.r8.u64 = option.tag;
    const auto module = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 16);
    ctx.r7.u64 = module.payload;
    ctx.r6.u64 = module.tag;
    ctx.r11.u64 = module.advanced;
    ctx.r4.u64 = ctx.r11.u64 - 16;
    frame.Call(IncrementAndCheckThreshold_8219EE00, 0x82BDB7E4);
    ctx.r30.u64 = static_cast<uint64_t>(index) + 1;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r29.s32, ctx.xer);
  }

  void RegisterScriptPackageLibrary() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BDB998, 112);
    ctx.r11.s64 = -2112946176;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r11.u64 + 10448;
    frame.Call(ProcessAndHashAndAppend_82BC6C30, 0x82BDB9AC);
    ctx.r10.s64 = -2101477376;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r10.u64 - 23592;
    frame.Call(ProcessApply_8227B7E0, 0x82BDB9C0);
    ctx.r9.s64 = -2113142784;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r9.u64 - 9316;
    ctx.r4.s64 = -2;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BDB9D4);

    ctx.r11.s64 = -2113339392;
    ctx.r8.s64 = -2112946176;
    ctx.r29.u64 = ctx.r11.u64 + 368;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r29.u64 - 24;
    ctx.r4.u64 = ctx.r8.u64 + 10848;
    ctx.r6.u64 = 0;
    frame.Call(ProcessAndCountAndProcess_82BC7060, 0x82BDB9F4);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.s64 = -10001;
    const auto package = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 8);
    ctx.r7.u64 = package.destination;
    ctx.r6.u64 = package.payload;
    ctx.r5.u64 = package.tag;
    ctx.r11.u64 = package.advanced;
    frame.Call(ProcessAndDispatchAndProcess21_82BC56F8, 0x82BDBA20);
    ctx.r5.u64 = 4;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndAppendNode_82BC5CD8, 0x82BDBA30);
    RegisterScriptPackageLoaders(frame);
    ctx.r11.s64 = -2112946176;
    ctx.r4.s64 = -2;
    ctx.r5.u64 = ctx.r11.u64 + 10756;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BDBA88);

    RegisterScriptPackagePaths(frame);
    RegisterScriptPackageFields(frame);
    const auto globals = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r31.u32 + 68);
    ctx.r8.u64 = globals.destination;
    ctx.r7.u64 = globals.payload;
    ctx.r6.u64 = globals.tag;
    ctx.r11.u64 = globals.cursor;
    ctx.r5.u64 = globals.advanced;
    RegisterNamedScriptFunctions(frame, 0x82BDBBF0, 0x82BDBC00);
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(GrowAndZeroBuffer_82BC55B8, 0x82BDBC1C);
    ctx.r3.u64 = 1;
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    frame.Leave(__restgprlr_29, 112);
  }

  void RegisterScriptPackageLoaders(const fable2::ui::GuestFrame& frame) const {
    const uint64_t list = ctx.r29.u64 + 24;
    ctx.r4.u64 = fable2_ui_read_script_handle(base, static_cast<uint32_t>(list)).value;
    ctx.r30.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    struct LoaderCall {
      const UiFlow& flow;
      const fable2::ui::GuestFrame& frame;
      std::exception_ptr failure;
    } call{*this, frame, nullptr};
    fable2_ui_register_script_package_loaders(base, list, &call, [](void* opaque, uint64_t index, uint32_t function) {
      auto& call = *static_cast<LoaderCall*>(opaque);
      const auto& flow = call.flow;
      auto& ctx = flow.ctx;
      ctx.r4.u64 = function;
      ctx.r5.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64;
      try {
        call.frame.Call(ProcessApply_8227B7E0, 0x82BDBA4C);
        ctx.r30.u64 = index;
        flow.StoreScriptTableElement(call.frame, ctx.r30.u64, 0x82BDBA60, -2);
        ctx.r11.u64 = (ctx.r30.u32 * 4u);
        ctx.r10.u64 = ctx.r29.u64 + 24;
        ctx.r4.u64 = fable2_ui_read_script_handle(flow.base, ctx.r11.u32 + ctx.r10.u32).value;
        ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
        return true;
      } catch (...) {
        call.failure = std::current_exception();
        return false;
      }
    });
    if (call.failure) {
      std::rethrow_exception(call.failure);
    }
  }

  void RegisterScriptPackagePaths(const fable2::ui::GuestFrame& frame) const {
    ctx.r10.s64 = -2112946176;
    ctx.r9.s64 = -2112946176;
    ctx.r8.s64 = -2112946176;
    ctx.r6.u64 = ctx.r10.u64 + 10856;
    ctx.r5.u64 = ctx.r9.u64 + 10916;
    ctx.r4.u64 = ctx.r8.u64 + 10572;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashAndProcess4_82BDB8F8, 0x82BDBAA8);
    ctx.r7.s64 = -2112946176;
    ctx.r5.s64 = -2112946176;
    ctx.r4.s64 = -2112946176;
    ctx.r6.u64 = ctx.r7.u64 + 10928;
    ctx.r5.u64 += 10960;
    ctx.r4.u64 += 10592;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndHashAndProcess4_82BDB8F8, 0x82BDBAC8);
  }

  void RegisterScriptPackageFields(const fable2::ui::GuestFrame& frame) const {
    const auto first = fable2_ui_service_error_collection(base, ctx.r31.u32);
    ctx.r3.u64 = first.global;
    ctx.r11.u64 = first.bytes;
    ctx.r10.u64 = first.limit;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (first.should_collect) {
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessLoopDispatch_8227B8B8, 0x82BDBAE4);
    }
    ctx.r11.s64 = -2112946176;
    ctx.r30.u64 = fable2_ui_script_file_slot(base, ctx.r31.u32, 0).top;
    ctx.r5.u64 = 9;
    ctx.r4.u64 = ctx.r11.u64 + 10972;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ComputeHash_8227BA30, 0x82BDBAFC);
    ctx.r10.u64 = 4;
    ctx.r9.s64 = -2112946176;
    fable2_ui_write_script_value(base, ctx.r30.u32, ctx.r3.u32, ctx.r10.u32);
    ctx.r4.s64 = -2;
    ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.u64 = ctx.r8.u64 - 8;
    ctx.r5.u64 = ctx.r9.u64 + 10984;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BDBB28);
    ctx.r7.s64 = -2112946176;
    ctx.r6.u64 = 2;
    ctx.r5.u64 = ctx.r7.u64 + 8136;
    ctx.r4.s64 = -10000;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndAppendAndFindChar_82BC7328, 0x82BDBB40);
    ctx.r6.s64 = -2112946176;
    ctx.r4.s64 = -2;
    ctx.r5.u64 = ctx.r6.u64 + 10992;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BDBB54);

    const auto second = fable2_ui_service_error_collection(base, ctx.r31.u32);
    ctx.r5.u64 = second.global;
    ctx.r4.u64 = second.bytes;
    ctx.r3.u64 = second.limit;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r3.u32, ctx.xer);
    if (second.should_collect) {
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessLoopDispatch_8227B8B8, 0x82BDBB70);
    }
    ctx.r5.u64 = 0;
    ctx.r30.u64 = fable2_ui_script_file_slot(base, ctx.r31.u32, 0).top;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAdjustPosition_82BCA340, 0x82BDBB84);
    ctx.r11.u64 = 5;
    ctx.r10.s64 = -2112946176;
    fable2_ui_write_script_value(base, ctx.r30.u32, ctx.r3.u32, ctx.r11.u32);
    ctx.r4.s64 = -2;
    ctx.r9.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.u64 = ctx.r9.u64 - 8;
    ctx.r5.u64 = ctx.r10.u64 + 10632;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BDBBB0);
  }

  void SetScriptModuleMetadata() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = -2113077248;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r4.s64 = -2;
    ctx.r5.u64 = ctx.r10.u64 + 6552;
    const auto module = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 8);
    ctx.r9.u64 = module.payload;
    ctx.r8.u64 = module.tag;
    ctx.r11.u64 = module.cursor;
    ctx.r7.u64 = module.advanced;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BDB49C);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      PushScriptTableCursor();
    } else {
      ctx.r11.u64 = fable2_ui_format_cstring_length(base, ctx.r30.u32);
      ctx.r10.u64 = 0;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = ctx.r11.u32;
      frame.Call(InsertHashEntry_8219CDA8, 0x82BDB4EC);
    }
    ctx.r11.s64 = -2112946176;
    ctx.r4.s64 = -2;
    ctx.r5.u64 = ctx.r11.u64 + 10828;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BDB500);
    ctx.r4.u64 = '.';
    ctx.r3.u64 = ctx.r30.u64;
    frame.Call(SearchStringForChar_82CA70C0, 0x82BDB50C);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    ctx.r11.u64 = ctx.cr6.eq ? ctx.r30.u64 : ctx.r3.u64 + 1;
    ctx.r5.u64 = ctx.r11.u64 - ctx.r30.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(InsertHashEntry_8219CDA8, 0x82BDB52C);
    ctx.r11.s64 = -2112946176;
    ctx.r4.s64 = -2;
    ctx.r5.u64 = ctx.r11.u64 + 10836;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BDB540);
    frame.LeaveInline(112, true);
  }

  void SetScriptModuleFallback() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    RequireScriptTableArgument(frame, 0x82BDB858, nullptr);
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndLookupIndexedPointer_82BC5D40, 0x82BDB864);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r5.u64 = 1;
      ctx.r4.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndAppendNode_82BC5CD8, 0x82BDB87C);
      ctx.r4.u64 = 1;
      ctx.r3.u64 = ctx.r31.u64;
      const auto metatable = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 8);
      ctx.r10.u64 = metatable.payload;
      ctx.r9.u64 = metatable.tag;
      ctx.r11.u64 = metatable.cursor;
      ctx.r8.u64 = metatable.advanced;
      frame.Call(ProcessAndDispatchByType_82BC5FF0, 0x82BDB8A8);
    }
    ctx.r10.s64 = -2113142784;
    ctx.r4.s64 = -2;
    ctx.r5.u64 = ctx.r10.u64 - 9496;
    ctx.r3.u64 = ctx.r31.u64;
    const auto globals = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r31.u32 + 68);
    ctx.r9.u64 = globals.payload;
    ctx.r8.u64 = globals.tag;
    ctx.r11.u64 = globals.cursor;
    ctx.r7.u64 = globals.advanced;
    frame.Call(ComputeStringHash_82BC5EB0, 0x82BDB8DC);
    ctx.r3.u64 = 0;
    frame.LeaveInline(96, false);
  }

  void RequireScriptTableArgument(const fable2::ui::GuestFrame& frame, uint32_t resume,
                                  PPCRegister* saved_nil) const {
    if (saved_nil) {
      ctx.r11.s64 = -2113339392;
      saved_nil->u64 = ctx.r11.u64 + 1876;
    }
    const auto slot = fable2_ui_script_file_slot(base, ctx.r31.u32, 0);
    ctx.r11.u64 = slot.address;
    ctx.r10.u64 = slot.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.lt) {
      if (!saved_nil) {
        ctx.r10.s64 = -2113339392;
        ctx.r9.u64 = ctx.r10.u64 + 1876;
      }
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, saved_nil ? saved_nil->u32 : ctx.r9.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_script_file_tag(base, ctx.r11.u32);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
        if (ctx.cr6.eq) {
          return;
        }
      }
    }
    ctx.r11.s64 = -2113339392;
    ctx.r4.u64 = 1;
    ctx.r10.u64 = ctx.r11.u64 + 1744;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = fable2_ui_script_file_option(base, ctx.r10.u32, 5).value;
    frame.Call(sub_82BC68F0, resume);
  }

  void ReadFirstScriptTableLength(const fable2::ui::GuestFrame& frame, uint32_t resume) const {
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndDispatchByType2_82BC5B30, resume);
  }

  enum class TableVisit { Indexed, Keyed, Maximum, Concatenate };

  void RequireScriptTableVisitorArgument(const fable2::ui::GuestFrame& frame, uint32_t index,
                                         int32_t tag, uint32_t resume, const PPCRegister& nil,
                                         const PPCRegister& types) const {
    const auto arg = fable2_ui_script_file_slot(base, ctx.r31.u32, index);
    ctx.r11.u64 = arg.address;
    PPCRegister& top = index == 0 ? ctx.r9 : ctx.r10;
    top.u64 = arg.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, top.u32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, nil.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_script_file_tag(base, ctx.r11.u32);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, tag, ctx.xer);
        if (ctx.cr6.eq) {
          return;
        }
      }
    }
    ctx.r4.u64 = index + 1;
    ctx.r5.u64 = fable2_ui_script_file_option(base, types.u32, tag).value;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BC68F0, resume);
  }

  void PrepareScriptTableVisitors() const {
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = -2113339392;
    ctx.r10.s64 = -2113339392;
    ctx.r29.u64 = ctx.r11.u64 + 1876;
    ctx.r30.u64 = ctx.r10.u64 + 1744;
  }

  void VisitIndexedScriptTable() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_27, 0x82BDBC40, 144);
    PrepareScriptTableVisitors();
    RequireScriptTableVisitorArgument(frame, 0, 5, 0x82BDBC8C, ctx.r29, ctx.r30);
    ReadFirstScriptTableLength(frame, 0x82BDBC98);
    ctx.r27.u64 = ctx.r3.u64;
    RequireScriptTableVisitorArgument(frame, 1, 6, 0x82BDBCD4, ctx.r29, ctx.r30);
    ctx.r30.u64 = 1;
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 1, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r28.u64 = 3;
    }
    ctx.r3.u64 = WalkScriptTable(frame, TableVisit::Indexed, ctx.r27.s32);
    frame.Leave(__restgprlr_27, 144);
  }

  void VisitKeyedScriptTable() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BDBDE0, 112);
    PrepareScriptTableVisitors();
    RequireScriptTableVisitorArgument(frame, 0, 5, 0x82BDBE2C, ctx.r29, ctx.r30);
    RequireScriptTableVisitorArgument(frame, 1, 6, 0x82BDBE64, ctx.r29, ctx.r30);
    PushScriptTableCursor();
    ctx.r3.u64 = WalkScriptTable(frame, TableVisit::Keyed, 0);
    frame.Leave(__restgprlr_29, 112);
  }

  void ReadLargestScriptTableKey() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    REX_STORE_U64(ctx.r1.u32 - 24, ctx.r30.u64);
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 40, ctx.f30.u64);
    REX_STORE_U64(ctx.r1.u32 - 32, ctx.f31.u64);
    frame.Frame(128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r9.s64 = -2113273856;
    ctx.r10.s64 = -2113339392;
    ctx.r30.u64 = ctx.r10.u64 + 1876;
    const auto first = fable2_ui_script_file_slot(base, ctx.r31.u32, 0);
    ctx.r11.u64 = first.address;
    ctx.r8.u64 = first.top;
    ctx.f30.f64 = fable2_ui_expand_float(fable2_ui_read_script_handle(base, ctx.r9.u32 - 27468).value);
    ctx.f31.f64 = ctx.f30.f64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
    bool valid = false;
    if (ctx.cr6.lt) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_script_file_tag(base, ctx.r11.u32);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
        valid = ctx.cr6.eq;
      }
    }
    if (!valid) {
      ctx.r11.s64 = -2113339392;
      ctx.r4.u64 = 1;
      ctx.r10.u64 = ctx.r11.u64 + 1744;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = fable2_ui_script_file_option(base, ctx.r10.u32, 5).value;
      frame.Call(sub_82BC68F0, 0x82BDBFE8);
    }
    PushScriptTableCursor();
    WalkScriptTable(frame, TableVisit::Maximum, 0);
    fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    const auto result = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f31.f64);
    ctx.fpscr.disableFlushMode();
    ctx.r11.u64 = result.cursor;
    ctx.r10.u64 = 3;
    ctx.r9.u64 = result.advanced;
    ctx.r3.u64 = 1;
    ctx.f30.u64 = REX_LOAD_U64(ctx.r1.u32 + 88);
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 + 96);
    frame.LeaveInline(128, true);
  }

  void PushScriptTableCursor() const {
    const auto nil = fable2_ui_script_service_result(base, ctx.r31.u32, false);
    ctx.r11.u64 = nil.cursor;
    ctx.r10.u64 = 0;
    ctx.r9.u64 = nil.advanced;
  }

  bool WalkScriptTable(const fable2::ui::GuestFrame& frame, TableVisit mode, int32_t last,
                       int32_t first = 1) const {
    struct TableWalk {
      const UiFlow& flow;
      const fable2::ui::GuestFrame& frame;
      TableVisit mode;
      std::exception_ptr failure;
    } walk{*this, frame, mode, nullptr};
    const bool result = fable2_ui_visit_script_table(
        &walk, first, last, mode == TableVisit::Indexed || mode == TableVisit::Concatenate,
        [](void* opaque, int32_t index) -> uint32_t {
          auto& walk = *static_cast<TableWalk*>(opaque);
          try {
            switch (walk.mode) {
              case TableVisit::Indexed: return walk.flow.CallIndexedScriptVisitor(walk.frame, index);
              case TableVisit::Keyed: return walk.flow.CallKeyedScriptVisitor(walk.frame);
              case TableVisit::Maximum: return walk.flow.CheckScriptTableKey(walk.frame);
              case TableVisit::Concatenate: return walk.flow.AppendScriptTableEntry(walk.frame);
            }
          } catch (...) {
            walk.failure = std::current_exception();
          }
          return 0;
        });
    if (walk.failure) {
      std::rethrow_exception(walk.failure);
    }
    return result;
  }

  uint64_t ResolveScriptTableVisitorSlot(uint32_t index, PPCRegister& slot, PPCRegister& top,
                                         const PPCRegister& nil) const {
    const auto value = fable2_ui_script_file_slot(base, ctx.r31.u32, index);
    slot.u64 = value.address;
    top.u64 = value.top;
    ctx.cr6.compare<uint32_t>(slot.u32, top.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      slot.u64 = nil.u64;
    }
    return slot.u64;
  }

  uint32_t CallIndexedScriptVisitor(const fable2::ui::GuestFrame& frame, int32_t index) const {
    ResolveScriptTableVisitorSlot(1, ctx.r10, ctx.r11, ctx.r29);
    ctx.r9.s64 = index;
    REX_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r9.u64;
    ctx.f13.f64 = static_cast<double>(index);
    const auto callable = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r10.u32);
    ctx.r8.u64 = callable.payload;
    ctx.r7.u64 = callable.tag;
    const auto key = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f13.f64);
    ctx.f12.f64 = key.value;
    ResolveScriptTableVisitorSlot(0, ctx.r10, ctx.r11, ctx.r29);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = fable2_ui_read_script_handle(base, ctx.r10.u32).value;
    frame.Call(ElementAccess_821E1498, 0x82BDBD5C);
    const auto value = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = value.destination;
    ctx.r9.u64 = value.payload;
    ctx.r8.u64 = value.tag;
    ctx.r11.u64 = value.advanced;
    if (CallScriptTableVisitor(frame, 0x82BDBD90, ctx.r11)) {
      return 2;
    }
    ++ctx.r30.u64;
    fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r27.s32, ctx.xer);
    return 1;
  }

  bool SearchNextScriptTableElement(const fable2::ui::GuestFrame& frame, const PPCRegister& nil,
                                    uint32_t resume) const {
    ResolveScriptTableVisitorSlot(0, ctx.r11, ctx.r10, nil);
    ctx.r5.u64 = ctx.r10.u64 - 8;
    ctx.r4.u64 = fable2_ui_read_script_handle(base, ctx.r11.u32).value;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(SearchElementArray_822CDF48, resume);
    return ctx.r3.s32 != 0;
  }

  uint32_t CallKeyedScriptVisitor(const fable2::ui::GuestFrame& frame) const {
    const bool found = SearchNextScriptTableElement(frame, ctx.r29, 0x82BDBEA0);
    ctx.r11.u64 = fable2_ui_script_file_slot(base, ctx.r31.u32, 0).top;
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!found) {
      ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
      return 0;
    }
    fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ResolveScriptTableVisitorSlot(1, ctx.r10, ctx.r11, ctx.r29);
    const auto callable = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r10.u32);
    ctx.r9.u64 = callable.payload;
    ctx.r8.u64 = callable.tag;
    const auto key = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 24);
    ctx.r7.u64 = key.payload;
    ctx.r6.u64 = key.tag;
    const auto value = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 24);
    ctx.r11.u64 = value.advanced;
    ctx.r10.u64 = value.tag;
    if (CallScriptTableVisitor(frame, 0x82BDBF2C, ctx.r10)) {
      return 2;
    }
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -16);
    return 1;
  }

  bool CallScriptTableVisitor(const fable2::ui::GuestFrame& frame, uint32_t resume,
                              PPCRegister& result) const {
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = 1;
    ctx.r4.u64 = ctx.r11.u64 - 24;
    frame.Call(IncrementAndCheckThreshold_8219EE00, resume);
    ctx.r11.u64 = fable2_ui_script_file_slot(base, ctx.r31.u32, 0).top;
    result.u64 = ctx.r11.u64 - 8;
    ctx.cr6.compare<uint32_t>(result.u32, ctx.r29.u32, ctx.xer);
    if (ctx.cr6.eq) {
      return true;
    }
    ctx.r10.u64 = fable2_ui_script_file_tag(base, result.u32);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  uint32_t CheckScriptTableKey(const fable2::ui::GuestFrame& frame) const {
    const bool found = SearchNextScriptTableElement(frame, ctx.r30, 0x82BDC024);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!found) {
      return 0;
    }
    ctx.r10.u64 = fable2_ui_script_file_slot(base, ctx.r31.u32, 0).top;
    ctx.r11.u64 = ctx.r10.u64 - 8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = fable2_ui_script_file_tag(base, ctx.r11.u32);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r11.u64;
        ctx.fpscr.disableFlushMode();
        ctx.f0.f64 = fable2_ui_expand_float(fable2_ui_read_script_handle(base, ctx.r3.u32).value);
        ctx.cr6.compare(ctx.f0.f64, ctx.f31.f64);
        if (ctx.cr6.gt) {
          ctx.f31.f64 = ctx.f0.f64;
        }
      }
    }
    return 1;
  }

  bool HasOptionalScriptTableArgument(uint32_t index, const PPCRegister& nil) const {
    const auto arg = fable2_ui_script_file_slot(base, ctx.r31.u32, index);
    ctx.r11.u64 = arg.address;
    ctx.r10.u64 = arg.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      return false;
    }
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, nil.u32, ctx.xer);
    if (ctx.cr6.eq) {
      return false;
    }
    ctx.r11.u64 = fable2_ui_script_file_tag(base, ctx.r11.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    return ctx.cr6.gt;
  }

  void ConcatenateScriptTable() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_25, 0x82BDC4F0, 688);
    ctx.r11.s64 = -2113929216;
    ctx.r6.u64 = ctx.r1.u64 + 80;
    ctx.r5.u64 = ctx.r11.u64 + 3224;
    ctx.r4.u64 = 2;
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(ProcessAndCheckAndProcess_82BC6E30, 0x82BDC50C);
    ctx.r25.u64 = ctx.r3.u64;
    RequireScriptTableArgument(frame, 0x82BDC554, &ctx.r28);
    ctx.r30.u64 = 1;
    if (HasOptionalScriptTableArgument(2, ctx.r28)) {
      ctx.r4.u64 = 3;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BDC590);
      ctx.r30.u64 = ctx.r3.u64;
    }
    if (HasOptionalScriptTableArgument(3, ctx.r28)) {
      ctx.r4.u64 = 4;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BDC5D8);
    } else {
      ReadFirstScriptTableLength(frame, 0x82BDC5C8);
    }
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r11.u64 = fable2_ui_string_buffer_init(base, ctx.r1.u32 + 96, ctx.r3.u32);
    ctx.r10.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r29.s32, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r11.s64 = -2112880640;
      ctx.r26.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
      ctx.r27.u64 = ctx.r11.u64 - 4044;
      WalkScriptTable(frame, TableVisit::Concatenate, ctx.r29.s32, ctx.r30.s32);
      ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 104);
    }
    FinishScriptTableConcatenation(frame);
    ctx.r3.u64 = 1;
    frame.Leave(__restgprlr_25, 688);
  }

  uint32_t AppendScriptTableEntry(const fable2::ui::GuestFrame& frame) const {
    ResolveScriptTableVisitorSlot(0, ctx.r11, ctx.r10, ctx.r28);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = fable2_ui_read_script_handle(base, ctx.r11.u32).value;
    frame.Call(ElementAccess_821E1498, 0x82BDC628);
    const auto value = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r9.u64 = value.tag;
    ctx.r11.u64 = value.advanced;
    ctx.r10.u64 = ctx.r11.u64 - 8;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r28.u32, ctx.xer);
    bool valid = false;
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = value.tag;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
      }
      valid = ctx.cr6.eq;
    }
    if (!valid) {
      ctx.r5.u64 = ctx.r27.u64;
      ctx.r4.u64 = 1;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BC67F0, 0x82BDC678);
    }
    ctx.r3.u64 = ctx.r1.u64 + 96;
    frame.Call(sub_82BC7748, 0x82BDC680);
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r29.s32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r26.u64;
      ctx.r4.u64 = ctx.r25.u64;
      ctx.r3.u64 = ctx.r1.u64 + 96;
      frame.Call(sub_82BC7670, 0x82BDC698);
    }
    ++ctx.r30.u64;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r29.s32, ctx.xer);
    return 1;
  }

  void FinishScriptTableConcatenation(const fable2::ui::GuestFrame& frame) const {
    const uint32_t buffer = ctx.r1.u32 + 96;
    ctx.r11.u64 = REX_LOAD_U32(buffer);
    ctx.r10.u64 = ctx.r1.u64 + 108;
    ctx.r30.u64 = ctx.r11.u64 - ctx.r10.u64;
    ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      const auto collection = fable2_ui_service_error_collection(base, ctx.r3.u32);
      ctx.r11.u64 = collection.global;
      ctx.r31.u64 = ctx.r3.u64;
      ctx.r10.u64 = collection.bytes;
      ctx.r9.u64 = collection.limit;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
      if (collection.should_collect) {
        frame.Call(ProcessLoopDispatch_8227B8B8, 0x82BDC6D4);
      }
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r30.u64 = fable2_ui_script_file_slot(base, ctx.r31.u32, 0).top;
      ctx.r4.u64 = ctx.r1.u64 + 108;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ComputeHash_8227BA30, 0x82BDC6E8);
      const auto pushed = fable2_ui_string_push_run(base, ctx.r31.u32, ctx.r30.u32, ctx.r3.u32, buffer);
      ctx.r10.u64 = ctx.r1.u64 + 108;
      ctx.r11.u64 = pushed.previous_top;
      ctx.r9.u64 = pushed.next_top;
      ctx.r8.u64 = pushed.previous_runs;
      ctx.r7.u64 = pushed.next_runs;
      ctx.r3.u64 = REX_LOAD_U32(buffer + 8);
    }
    ctx.r4.u64 = REX_LOAD_U32(buffer + 4);
    frame.Call(sub_82BC6490, 0x82BDC720);
  }

  void SortScriptTable() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BDCDD8, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = -2113339392;
    ctx.r10.s64 = -2113339392;
    ctx.r30.u64 = ctx.r11.u64 + 1876;
    ctx.r29.u64 = ctx.r10.u64 + 1744;
    RequireScriptTableVisitorArgument(frame, 0, 5, 0x82BDCE24, ctx.r30, ctx.r29);
    ReadFirstScriptTableLength(frame, 0x82BDCE30);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r4.u64 = 40;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BC5510, 0x82BDCE40);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -2113929216;
      ctx.r10.s64 = -2112946176;
      ctx.r5.u64 = ctx.r11.u64 + 3224;
      ctx.r4.u64 = ctx.r10.u64 + 8100;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BDCE60);
    }
    ValidateScriptSortComparator(frame);
    const auto stack = fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = stack.bottom;
    ctx.r10.u64 = stack.top;
    ctx.r9.u64 = ctx.r11.u64 + 16;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    const uint64_t end = ctx.r9.u64;
    const uint32_t filled = fable2_ui_normalize_script_sort_stack(base, ctx.r31.u32);
    if (ctx.cr6.lt) {
      ctx.r10.u64 = 0;
      ctx.r9.u64 = filled;
      ctx.r8.u64 = filled;
      ctx.r7.u64 = end;
      ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r7.u32, ctx.xer);
    }
    ctx.r11.u64 = end;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BDC878, 0x82BDCF10);
    ctx.r3.u64 = 0;
    frame.Leave(__restgprlr_28, 144);
  }

  void ValidateScriptSortComparator(const fable2::ui::GuestFrame& frame) const {
    const auto comparator = fable2_ui_script_file_slot(base, ctx.r31.u32, 1);
    ctx.r11.u64 = comparator.address;
    ctx.r10.u64 = comparator.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      return;
    }
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
    if (ctx.cr6.eq) {
      return;
    }
    ctx.r9.u64 = fable2_ui_script_file_tag(base, ctx.r11.u32);
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    ctx.r11.u64 = ctx.r9.u32;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 6, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = 2;
      ctx.r5.u64 = fable2_ui_script_file_option(base, ctx.r29.u32, 6).value;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BC68F0, 0x82BDCEB4);
    }
  }

  struct TableSort {
    const UiFlow& flow;
    const fable2::ui::GuestFrame& frame;
    std::exception_ptr failure;

    template<class Operation>
    auto Run(Operation operation, decltype(operation()) on_failure) {
      try {
        return operation();
      } catch (...) {
        failure = std::current_exception();
        return on_failure;
      }
    }
  };

  void SortScriptTableRange() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_24, 0x82BDC880, 176);
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r26.u64 = ctx.r5.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r26.s32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.r11.s64 = -2113339392;
      ctx.r10.s64 = -2112946176;
      ctx.r25.u64 = ctx.r11.u64 + 1876;
      ctx.r24.u64 = ctx.r10.u64 + 9388;
      TableSort sort{*this, frame, nullptr};
      const ScriptTableSortActions actions{
          [](void* opaque, uint64_t first, uint64_t last) {
            auto& sort = *static_cast<TableSort*>(opaque);
            return sort.Run([&] { return sort.flow.PrepareScriptSortPartition(sort.frame, first, last); }, false);
          },
          [](void* opaque, uint64_t index, bool forward) {
            auto& sort = *static_cast<TableSort*>(opaque);
            return sort.Run([&] { return sort.flow.ScanScriptSortPartition(sort.frame, index, forward); }, -1);
          },
          [](void* opaque, uint64_t left, uint64_t right, bool crossed) {
            auto& sort = *static_cast<TableSort*>(opaque);
            return sort.Run([&] {
              sort.flow.ExchangeScriptSortEntries(sort.frame, left, right, crossed);
              return true;
            }, false);
          },
          [](void* opaque, uint64_t first, uint64_t last, uint64_t pivot, bool shorter_left) {
            auto& sort = *static_cast<TableSort*>(opaque);
            return sort.Run([&] {
              sort.flow.SortSmallerScriptPartition(sort.frame, first, last, pivot, shorter_left);
              return true;
            }, false);
          },
      };
      fable2_ui_sort_script_table(&sort, &actions, ctx.r27.u64, ctx.r26.u64);
      if (sort.failure) {
        std::rethrow_exception(sort.failure);
      }
    }
    frame.Leave(__restgprlr_24, 176);
  }

  void ReadScriptSortEntry(const fable2::ui::GuestFrame& frame, uint64_t index,
                           uint32_t resume, bool table_in_r10 = false) const {
    auto& table = table_in_r10 ? ctx.r10 : ctx.r11;
    auto& top = table_in_r10 ? ctx.r11 : ctx.r10;
    ResolveScriptTableVisitorSlot(0, table, top, ctx.r25);
    ctx.r4.u64 = index;
    ctx.r3.u64 = fable2_ui_read_script_handle(base, table.u32).value;
    frame.Call(ElementAccess_821E1498, resume);
  }

  void PushScriptSortEntry() const {
    const auto value = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = value.payload;
    ctx.r9.u64 = value.tag;
    ctx.r11.u64 = value.advanced;
  }

  void PushSecondScriptSortEntry() const {
    ctx.r11.u64 = ctx.r3.u64;
    const auto value = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = value.destination;
    ctx.r9.u64 = value.payload;
    ctx.r8.u64 = value.tag;
    ctx.r11.u64 = value.cursor;
    ctx.r7.u64 = value.advanced;
    ctx.r3.u64 = ctx.r31.u64;
  }

  bool CompareScriptSortEntries(const fable2::ui::GuestFrame& frame, int32_t first, int32_t second,
                                uint32_t resume) const {
    PushSecondScriptSortEntry();
    ctx.r4.s64 = first;
    ctx.r5.s64 = second;
    frame.Call(sub_82BDC730, resume);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  bool PrepareScriptSortPartition(const fable2::ui::GuestFrame& frame, uint64_t first,
                                  uint64_t last) const {
    ReadScriptSortEntry(frame, first, 0x82BDC8C8);
    PushScriptSortEntry();
    ReadScriptSortEntry(frame, last, 0x82BDC904, true);
    if (CompareScriptSortEntries(frame, -1, -2, 0x82BDC938)) {
      StoreScriptTableElement(frame, first, 0x82BDC950);
      StoreScriptTableElement(frame, last, 0x82BDC960);
    } else {
      ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -16);
    }
    ctx.r29.u64 = last - first;
    ctx.cr6.compare<int32_t>(ctx.r29.s32, 1, ctx.xer);
    if (ctx.cr6.eq) {
      return false;
    }

    ctx.r10.u64 = first + last;
    const auto stack = fable2_ui_script_file_slot(base, ctx.r31.u32, 0);
    ctx.r11.u64 = stack.address;
    ctx.r9.u64 = stack.top;
    ctx.r8.s64 = ctx.r10.s32 >> 1;
    const auto midpoint = ctx.r10.s32 / 2;
    ctx.r30.s64 = midpoint;
    ctx.xer.ca = ctx.r30.u32 < ctx.r8.u32;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r11.u64 = ctx.r25.u64;
    }
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = fable2_ui_read_script_handle(base, ctx.r11.u32).value;
    frame.Call(ElementAccess_821E1498, 0x82BDC9A8);
    PushScriptSortEntry();
    ReadScriptSortEntry(frame, first, 0x82BDC9E4, true);
    if (CompareScriptSortEntries(frame, -2, -1, 0x82BDCA18)) {
      StoreScriptTableElement(frame, ctx.r30.u64, 0x82BDCA30);
      StoreScriptTableElement(frame, first, 0x82BDCA40);
    } else {
      fable2_ui_script_step_top(base, ctx.r31.u32, -8);
      ReadScriptSortEntry(frame, last, 0x82BDCA6C, true);
      if (CompareScriptSortEntries(frame, -1, -2, 0x82BDCAA0)) {
        StoreScriptTableElement(frame, ctx.r30.u64, 0x82BDCAB8);
        StoreScriptTableElement(frame, last, 0x82BDCAC8);
      } else {
        ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -16);
      }
    }
    ctx.cr6.compare<int32_t>(ctx.r29.s32, 2, ctx.xer);
    if (ctx.cr6.eq) {
      return false;
    }

    ReadScriptSortEntry(frame, ctx.r30.u64, 0x82BDCB00);
    PushScriptSortEntry();
    const auto pivot = fable2_ui_copy_script_stack_value(base, ctx.r31.u32, 8);
    ctx.r8.u64 = pivot.destination;
    ctx.r7.u64 = pivot.payload;
    ctx.r6.u64 = pivot.tag;
    ctx.r28.u64 = last - 1;
    ReadScriptSortEntry(frame, ctx.r28.u64, 0x82BDCB60, true);
    PushSecondScriptSortEntry();
    StoreScriptTableElement(frame, ctx.r30.u64, 0x82BDCB94);
    StoreScriptTableElement(frame, ctx.r28.u64, 0x82BDCBA4);
    ctx.r30.u64 = first;
    ctx.r29.u64 = ctx.r28.u64;
    return true;
  }

  int32_t ScanScriptSortPartition(const fable2::ui::GuestFrame& frame, uint64_t index, bool forward) const {
    (forward ? ctx.r30 : ctx.r29).u64 = index;
    ReadScriptSortEntry(frame, index, forward ? 0x82BDCBD0 : 0x82BDCC54);
    if (!CompareScriptSortEntries(frame, forward ? -1 : -3, forward ? -2 : -1,
                                  forward ? 0x82BDCC04 : 0x82BDCC88)) {
      return 0;
    }
    if (forward) {
      ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r26.s32, ctx.xer);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r27.s32, ctx.xer);
    }
    if (forward ? ctx.cr6.gt : ctx.cr6.lt) {
      ctx.r4.u64 = ctx.r24.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess154_82BC6A18, forward ? 0x82BDCC20 : 0x82BDCCA4);
    }
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    return 1;
  }

  void ExchangeScriptSortEntries(const fable2::ui::GuestFrame& frame, uint64_t left, uint64_t right,
                                 bool crossed) const {
    ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r30.s32, ctx.xer);
    if (!crossed) {
      StoreScriptTableElement(frame, left, 0x82BDCCCC);
      StoreScriptTableElement(frame, right, 0x82BDCCDC);
      return;
    }

    fable2_ui_script_step_top(base, ctx.r31.u32, -24);
    const auto stack = fable2_ui_script_file_slot(base, ctx.r31.u32, 0);
    ctx.r10.u64 = stack.address;
    ctx.r11.u64 = stack.top;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    ctx.r11.u64 = ctx.cr6.lt ? ctx.r10.u64 : ctx.r25.u64;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = fable2_ui_read_script_handle(base, ctx.r11.u32).value;
    frame.Call(ElementAccess_821E1498, 0x82BDCD0C);
    PushScriptSortEntry();
    ReadScriptSortEntry(frame, left, 0x82BDCD48, true);
    PushSecondScriptSortEntry();
    StoreScriptTableElement(frame, ctx.r28.u64, 0x82BDCD7C);
    StoreScriptTableElement(frame, left, 0x82BDCD8C);
  }

  void SortSmallerScriptPartition(const fable2::ui::GuestFrame& frame, uint64_t first, uint64_t last,
                                  uint64_t pivot, bool shorter_left) const {
    ctx.r6.u64 = last - pivot;
    ctx.r5.u64 = pivot - first;
    ctx.cr6.compare<int32_t>(ctx.r5.s32, ctx.r6.s32, ctx.xer);
    if (shorter_left) {
      ctx.r5.u64 = pivot - 1;
      ctx.r4.u64 = first;
      ctx.r27.u64 = pivot + 1;
    } else {
      ctx.r4.u64 = pivot + 1;
      ctx.r5.u64 = last;
      ctx.r26.u64 = pivot - 1;
    }
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BDC878, 0x82BDCDC0);
    ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r26.s32, ctx.xer);
  }

  void CompareScriptTableEntries() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BDC738, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r9.s64 = -2113339392;
    ctx.r30.u64 = ctx.r9.u64 + 1876;
    const auto comparator = fable2_ui_script_file_slot(base, ctx.r31.u32, 1);
    ctx.r10.u64 = comparator.address;
    ctx.r11.u64 = comparator.top;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r30.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r9.u64 = fable2_ui_script_file_tag(base, ctx.r10.u32);
        ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          CompareDefaultScriptTableEntries(frame);
          frame.Leave(__restgprlr_29, 112);
          return;
        }
      }
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    }
    if (!ctx.cr6.lt) {
      ctx.r10.u64 = ctx.r30.u64;
    }
    const auto callable = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r10.u32);
    ctx.r9.u64 = callable.payload;
    --ctx.r4.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r8.u64 = callable.tag;
    ctx.r11.u64 = callable.cursor;
    ctx.r7.u64 = callable.advanced;
    frame.Call(GetIndexedPointer_82BC5448, 0x82BDC7A4);
    ctx.r6.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r5.u64 - 2;
    ctx.r3.u64 = ctx.r31.u64;
    const auto left = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r6.u32);
    ctx.r10.u64 = left.payload;
    ctx.r9.u64 = left.tag;
    ctx.r11.u64 = left.cursor;
    ctx.r8.u64 = left.advanced;
    frame.Call(GetIndexedPointer_82BC5448, 0x82BDC7D4);
    ctx.r7.u64 = ctx.r3.u64;
    ctx.r5.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    const auto right = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r7.u32);
    ctx.r6.u64 = right.destination;
    ctx.r11.u64 = right.advanced;
    ctx.r4.u64 = ctx.r11.u64 - 24;
    frame.Call(IncrementAndCheckThreshold_8219EE00, 0x82BDC808);
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(sub_82BC5A30, 0x82BDC814);
    ctx.r11.u64 = fable2_ui_script_file_slot(base, ctx.r31.u32, 0).top;
    ctx.r10.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    frame.Leave(__restgprlr_29, 112);
  }

  void CompareDefaultScriptTableEntries(const fable2::ui::GuestFrame& frame) const {
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(GetIndexedPointer_82BC5448, 0x82BDC830);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r5.u64;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(GetIndexedPointer_82BC5448, 0x82BDC840);
    ctx.r5.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r30.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r5.u32, ctx.r30.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r31.u64;
        frame.Call(CompareAndReturnValue_822AB768, 0x82BDC860);
        return;
      }
    }
    ctx.r3.u64 = 0;
  }

  void ReadScriptTableLength() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    RequireScriptTableArgument(frame, 0x82BDC128, nullptr);
    ReadFirstScriptTableLength(frame, 0x82BDC134);
    ctx.r11.s64 = ctx.r3.s32;
    ctx.r9.u64 = 3;
    REX_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r11.u64;
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    const auto value = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f13.f64);
    ctx.f12.f64 = value.value;
    ctx.r10.u64 = value.initial_cursor;
    ctx.r11.u64 = value.cursor;
    ctx.r8.u64 = value.advanced;
    ctx.r3.u64 = 1;
    frame.LeaveInline(112, false);
  }

  void RejectScriptTableLengthUpdate() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(128, true);
    ctx.r31.u64 = ctx.r3.u64;
    RequireScriptTableArgument(frame, 0x82BDC1DC, &ctx.r30);
    ctx.r11.s64 = -2112880640;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = fable2_ui_script_handle_type(-4064);
    frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BDC1EC);
    const auto first = fable2_ui_script_file_slot(base, ctx.r31.u32, 0);
    ctx.cr6.compare<uint32_t>(static_cast<uint32_t>(first.address), first.top, ctx.xer);
    ctx.r10.u64 = ctx.cr6.lt ? first.address : ctx.r30.u64;
    const auto value = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r10.u32);
    ctx.r9.u64 = value.payload;
    ctx.r8.u64 = value.tag;
    ctx.r11.u64 = value.cursor;
    ctx.r7.u64 = value.advanced;
    ctx.r3.u64 = 1;
    frame.LeaveInline(128, true);
  }

  void InsertScriptTableElement() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_27, 0x82BDC240, 144);
    ctx.r31.u64 = ctx.r3.u64;
    RequireScriptTableArgument(frame, 0x82BDC28C, &ctx.r27);
    ReadFirstScriptTableLength(frame, 0x82BDC298);
    const auto stack = fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r10.u64 = stack.bottom;
    ctx.r29.u64 = ctx.r3.u64 + 1;
    ctx.r9.u64 = stack.delta;
    ctx.xer.ca = stack.carry;
    ctx.r11.s64 = stack.count;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 2, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r28.u64 = ctx.r29.u64;
    } else {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
      ctx.r3.u64 = ctx.r31.u64;
      if (!ctx.cr6.eq) {
        ctx.r11.s64 = -2112946176;
        ctx.r4.u64 = ctx.r11.u64 + 9292;
        frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BDC2CC);
        frame.Leave(__restgprlr_27, 144);
        return;
      }
      ctx.r4.u64 = 2;
      frame.Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BDC2DC);
      ctx.r28.u64 = ctx.r3.u64;
      ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r28.s32, ctx.xer);
      if (ctx.cr6.lt) {
        ctx.r29.u64 = ctx.r28.u64;
        ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r28.s32, ctx.xer);
      }
      ShiftScriptTableEntries(frame, true, 0x82BDC318, 0x82BDC34C);
    }
    StoreScriptTableElement(frame, ctx.r28.u64, 0x82BDC370);
    ctx.r3.u64 = 0;
    frame.Leave(__restgprlr_27, 144);
  }

  void RemoveScriptTableElement() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_27, 0x82BDC388, 128);
    ctx.r31.u64 = ctx.r3.u64;
    RequireScriptTableArgument(frame, 0x82BDC3D4, &ctx.r27);
    ReadFirstScriptTableLength(frame, 0x82BDC3E0);
    ctx.r28.u64 = ctx.r3.u64;
    const auto second = fable2_ui_script_file_slot(base, ctx.r31.u32, 1);
    ctx.r11.u64 = second.address;
    ctx.r10.u64 = second.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    bool explicit_position = ctx.cr6.lt;
    if (explicit_position) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r27.u32, ctx.xer);
      explicit_position = !ctx.cr6.eq;
      if (explicit_position) {
        ctx.r11.u64 = fable2_ui_script_file_tag(base, ctx.r11.u32);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
        explicit_position = ctx.cr6.gt;
      }
    }
    if (explicit_position) {
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BDC420);
      ctx.r29.u64 = ctx.r3.u64;
    } else {
      ctx.r29.u64 = ctx.r28.u64;
    }
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 0;
    } else {
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = 1;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndStoreElement2_821E1548, 0x82BDC448);
      ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r28.s32, ctx.xer);
      ShiftScriptTableEntries(frame, false, 0x82BDC474, 0x82BDC4A8);
      const auto nil = fable2_ui_script_service_result(base, ctx.r31.u32, false);
      ctx.r11.u64 = nil.cursor;
      ctx.r10.u64 = 0;
      ctx.r9.u64 = nil.advanced;
      StoreScriptTableElement(frame, ctx.r28.u64, 0x82BDC4DC);
      ctx.r3.u64 = 1;
    }
    frame.Leave(__restgprlr_27, 128);
  }

  void ShiftScriptTableEntries(const fable2::ui::GuestFrame& frame, bool backwards,
                               uint32_t read_resume, uint32_t store_resume) const {
    struct ShiftCall {
      const UiFlow& flow;
      const fable2::ui::GuestFrame& frame;
      uint32_t read_resume, store_resume;
      std::exception_ptr failure;
    } call{*this, frame, read_resume, store_resume, nullptr};
    fable2_ui_shift_script_table_entries(
        &call, ctx.r29.u64, ctx.r28.s32, backwards,
        [](void* opaque, uint64_t target, uint64_t source) {
          auto& call = *static_cast<ShiftCall*>(opaque);
          try {
            call.flow.CopyShiftedScriptTableElement(call.frame, target, source, call.read_resume, call.store_resume);
            return true;
          } catch (...) {
            call.failure = std::current_exception();
            return false;
          }
        });
    if (call.failure) {
      std::rethrow_exception(call.failure);
    }
  }

  void CopyShiftedScriptTableElement(const fable2::ui::GuestFrame& frame, uint64_t target,
                                     uint64_t source, uint32_t read_resume,
                                     uint32_t store_resume) const {
    const auto first = fable2_ui_script_file_slot(base, ctx.r31.u32, 0);
    ctx.r11.u64 = first.address;
    ctx.r10.u64 = first.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r11.u64 = ctx.r27.u64;
    }
    ctx.r30.u64 = source;
    ctx.r3.u64 = fable2_ui_read_script_handle(base, ctx.r11.u32).value;
    ctx.r4.u64 = ctx.r30.u64;
    frame.Call(ElementAccess_821E1498, read_resume);
    const auto element = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = element.destination;
    ctx.r9.u64 = element.payload;
    ctx.r8.u64 = element.tag;
    ctx.r11.u64 = element.cursor;
    ctx.r7.u64 = element.advanced;
    StoreScriptTableElement(frame, target, store_resume);
    ctx.r29.u64 = ctx.r30.u64;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r28.s32, ctx.xer);
  }

  void StoreScriptTableElement(const fable2::ui::GuestFrame& frame, uint64_t index,
                               uint32_t resume, int32_t table = 1) const {
    ctx.r5.u64 = index;
    ctx.r4.s64 = table;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndStoreIndexedValue_82BC5F48, resume);
  }

  void ReadScriptFileOption(const fable2::ui::GuestFrame& frame, int64_t table, int64_t fallback,
                            uint32_t validate_resume, uint32_t option_resume) const {
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(sub_82BD7D70, validate_resume);
    ctx.r11.s64 = -2113339392;
    if (fallback != 0) {
      ctx.r10.s64 = -2112880640;
    }
    ctx.r30.s64 = table;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r6.s64 = table + 12;
    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.s64 = fallback;
    frame.Call(sub_82BC6AF8, option_resume);
    ctx.r28.u64 = ctx.r3.u64;
  }

  uint64_t ReadOptionalScriptFileInteger(const fable2::ui::GuestFrame& frame, PPCRegister& top,
                                        uint64_t fallback, uint32_t resume) const {
    constexpr int64_t kNil = -2113339392 + 1876;
    const auto slot = fable2_ui_script_file_slot(base, ctx.r31.u32, 2);
    ctx.r11.u64 = slot.address;
    top.u64 = slot.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, top.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      return fallback;
    }
    ctx.r10.s64 = -2113339392;
    ctx.r9.s64 = kNil;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.eq) {
      return fallback;
    }
    ctx.r11.u64 = fable2_ui_script_file_tag(base, ctx.r11.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return fallback;
    }
    ctx.r4.u64 = 3;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndReadOrResolveValue_82BC6F00, resume);
    return ctx.r3.u64;
  }

  void RestoreScriptFileOption() const {
    const auto option = fable2_ui_script_file_option(base, ctx.r30.u32, ctx.r28.u32);
    ctx.r11.u64 = option.offset;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r5.u64 = option.value;
  }

  void SeekScriptFile() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BD9160, 160);
    ReadScriptFileOption(frame, -2113339392 + 568, -2112880640 - 4596, 0x82BD916C, 0x82BD9190);
    ctx.r4.u64 = ReadOptionalScriptFileInteger(frame, ctx.r9, 0, 0x82BD91D8);
    RestoreScriptFileOption();
    frame.Call(sub_82CA5338, 0x82BD91EC);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r29.u64;
      frame.Call(sub_82CA5670, 0x82BD9274);
      ctx.r11.s64 = ctx.r3.s32;
      ctx.r9.u64 = 3;
      REX_STORE_U64(ctx.r1.u32 + 112, ctx.r11.u64);
      ctx.fpscr.disableFlushMode();
      ctx.f0.u64 = REX_LOAD_U64(ctx.r1.u32 + 112);
      ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
      const auto position = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f13.f64);
      ctx.f12.f64 = position.value;
      ctx.r10.u64 = position.initial_cursor;
      ctx.r11.u64 = position.cursor;
      ctx.r8.u64 = position.advanced;
      ctx.r3.u64 = 1;
    } else {
      PushScriptFileError(frame, 0x82BD91F8, 0x82BD921C, 0x82BD9230);
    }
    frame.Leave(__restgprlr_28, 160);
  }

  void BufferScriptFile() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BD92B8, 128);
    ReadScriptFileOption(frame, -2113339392 + 596, 0, 0x82BD92C4, 0x82BD92E4);
    ctx.r6.u64 = ReadOptionalScriptFileInteger(frame, ctx.r10, 512, 0x82BD932C);
    ctx.r4.u64 = 0;
    RestoreScriptFileOption();
    frame.Call(sub_83001260, 0x82BD9344);
    ctx.r10.u64 = std::countl_zero(ctx.r3.u32);
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r10.u64 >> 5;
    frame.Call(sub_82BD7AA8, 0x82BD9358);
    frame.Leave(__restgprlr_28, 128);
  }

  void LookupDefaultScriptFile() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BD83B8, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    const auto environment = fable2_ui_handle_scope_environment(base, ctx.r31.u32);
    ctx.r9.u64 = 5;
    ctx.r11.u64 = ctx.r31.u64 + 76;
    ctx.r10.u64 = environment.reference;
    ctx.r8.u64 = environment.holder;
    ctx.r7.u64 = environment.table;
    ctx.r6.u64 = environment.entries;
    ctx.r3.u64 = environment.entries;
    frame.Call(ElementAccess_821E1498, 0x82BD83EC);
    const auto value = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r5.u64 = value.destination;
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r10.u64 = value.tag;
    ctx.r11.u64 = value.cursor;
    ctx.r9.u64 = value.advanced;
    frame.Call(GetTypedField_822AF338, 0x82BD8418);
    const auto handle = fable2_ui_read_script_handle(base, ctx.r3.u32);
    ctx.r30.u64 = handle.value;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (handle.missing) {
      const auto file = fable2_ui_default_script_file_name(base, ctx.r29.u32);
      ctx.r11.u64 = file.table;
      ctx.r10.u64 = file.offset;
      ctx.r9.s64 = -2112880640;
      ctx.r8.u64 = file.entry;
      ctx.r4.u64 = fable2_ui_script_handle_type(-4456);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = file.name;
      frame.Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD8448);
    }
    ctx.r3.u64 = ctx.r30.u64;
    frame.Leave(__restgprlr_29, 144);
  }

  void ReadScriptFileMode(const fable2::ui::GuestFrame& frame, uint32_t resume) const {
    ctx.r11.s64 = -2113273856;
    ctx.r6.u64 = 0;
    ctx.r5.u64 = fable2_ui_handle_scope_name(1);
    ctx.r4.u64 = 2;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndCheckAndProcess_82BC6E30, resume);
  }

  void ReadRequiredScriptFileName(const fable2::ui::GuestFrame& frame, uint32_t convert_resume,
                                 uint32_t collect_resume, uint32_t error_resume) const {
    if (ReadScriptFileName(frame, convert_resume, collect_resume)) {
      return;
    }
    ctx.r11.s64 = -2113339392;
    ctx.r4.u64 = 1;
    ctx.r10.s64 = ctx.r11.s64 + 1744;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
    frame.Call(sub_82BC68F0, error_resume);
  }

  bool ReadScriptFileName(const fable2::ui::GuestFrame& frame, uint32_t convert_resume,
                          uint32_t collect_resume) const {
    constexpr int64_t kNil = -2113339392 + 1876;
    ctx.r30.s64 = kNil;
    const auto input = fable2_ui_script_file_argument(base, ctx.r31.u32, ctx.r30.u64);
    ctx.r4.u64 = input.slot;
    ctx.r10.u64 = input.top;
    ctx.r11.u64 = input.tag;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess1776_82BCBDC8, convert_resume);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r30.u64 = 0;
        return false;
      }
      const auto collection = fable2_ui_service_error_collection(base, ctx.r31.u32);
      ctx.r11.u64 = collection.global;
      ctx.r10.u64 = collection.bytes;
      ctx.r9.u64 = collection.limit;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
      if (collection.should_collect) {
        ctx.r3.u64 = ctx.r31.u64;
        frame.Call(ProcessLoopDispatch_8227B8B8, collect_resume);
      }
    }
    const auto name = fable2_ui_handle_scope_address(base, ctx.r31.u32, static_cast<uint32_t>(kNil));
    if (input.tag != 4) {
      ctx.cr6.compare<uint32_t>(name.bottom, name.top, ctx.xer);
      ctx.r4.u64 = ctx.cr6.lt ? name.bottom : ctx.r30.u64;
    }
    ctx.r11.u64 = name.payload;
    ctx.xer.ca = name.carry;
    ctx.r30.u64 = name.address;
    ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    return !ctx.cr0.eq;
  }

  void PushScriptHandleIterator() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(sub_82BD7D70, 0x82BD8618);
    constexpr uint32_t kNil = 0x82090754;
    const auto iteration = fable2_ui_script_handle_iteration(base, ctx.r31.u32, kNil);
    ctx.cr6.compare<uint32_t>(iteration.bottom, iteration.top, ctx.xer);
    ctx.r9.u64 = iteration.payload;
    ctx.r8.u64 = 0;
    ctx.r7.u64 = 1;
    ctx.r6.s64 = -2101477376;
    ctx.r5.u64 = 2;
    ctx.r4.u64 = ctx.r6.u64 - 29120;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r11.u64 = iteration.cursor;
    ctx.r10.u64 = iteration.advanced;
    frame.Call(ProcessApply_8227B7E0, 0x82BD867C);
    ctx.r3.u64 = 1;
    frame.LeaveInline(96, false);
  }

  void SelectScriptHandleScope() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_27, 0x82BD8460, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    constexpr int64_t kNil = -2113339392 + 1876;
    const auto input = fable2_ui_handle_scope_argument(base, ctx.r31.u32, static_cast<uint32_t>(kNil));
    ctx.r11.u64 = input.argument.start;
    ctx.r10.u64 = input.argument.end;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (input.argument.inspect) {
      ctx.r9.s64 = -2113339392;
      ctx.r29.s64 = kNil;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r29.u32, ctx.xer);
      if (!input.argument.sentinel) {
        ctx.r9.u64 = input.argument.tag;
        ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
      }
    }
    if (input.present) {
      SetScriptHandleScope(frame, input.argument.tag);
    }
    const auto environment = fable2_ui_handle_scope_environment(base, ctx.r31.u32);
    ctx.r10.u64 = environment.reference;
    ctx.r9.u64 = 5;
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r11.u64 = ctx.r31.u64 + 76;
    ctx.r8.u64 = environment.holder;
    ctx.r7.u64 = environment.table;
    ctx.r6.u64 = environment.entries;
    ctx.r3.u64 = environment.entries;
    frame.Call(ElementAccess_821E1498, 0x82BD85B0);
    ctx.r5.u64 = ctx.r3.u64;
    const auto value = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r5.u32);
    ctx.r4.u64 = value.destination;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = value.cursor;
    ctx.r10.u64 = value.tag;
    ctx.r9.u64 = value.advanced;
    frame.Leave(__restgprlr_27, 128);
  }

  void SetScriptHandleScope(const fable2::ui::GuestFrame& frame, uint32_t tag) const {
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    ctx.r10.u64 = tag;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    bool has_name = ctx.cr6.eq;
    if (!has_name) {
      ctx.r4.u64 = ctx.r11.u64;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BD84C0);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      has_name = !ctx.cr6.eq;
      if (has_name) {
        const auto collection = fable2_ui_service_error_collection(base, ctx.r31.u32);
        ctx.r11.u64 = collection.global;
        ctx.r10.u64 = collection.bytes;
        ctx.r9.u64 = collection.limit;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
        if (collection.should_collect) {
          ctx.r3.u64 = ctx.r31.u64;
          frame.Call(ProcessLoopDispatch_8227B8B8, 0x82BD84E4);
        }
      }
    }
    if (has_name) {
      const auto name = fable2_ui_handle_scope_address(base, ctx.r31.u32, ctx.r29.u32);
      if (tag != 4) {
        ctx.r10.u64 = name.top;
        ctx.cr6.compare<uint32_t>(name.bottom, name.top, ctx.xer);
      }
      ctx.r11.u64 = name.payload;
      ctx.xer.ca = name.carry;
      ctx.r30.u64 = name.address;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      has_name = !ctx.cr0.eq;
    }
    ctx.r3.u64 = ctx.r31.u64;
    if (has_name) {
      frame.Call(ProcessAndDispatchAndProcess13_82BD7DD8, 0x82BD850C);
      ctx.r29.u64 = ctx.r3.u64;
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = ctx.r30.u64;
      frame.Call(sub_82CA4890, 0x82BD851C);
      REX_STORE_U32(ctx.r29.u32, ctx.r3.u32);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r5.u64 = ctx.r30.u64;
        ctx.r4.u64 = 1;
        ctx.r3.u64 = ctx.r31.u64;
        frame.Call(sub_82BD7B90, 0x82BD8538);
      }
    } else {
      frame.Call(sub_82BD7D70, 0x82BD8544);
      constexpr uint32_t kNil = 0x82090754;
      const auto input = fable2_ui_handle_scope_argument(base, ctx.r31.u32, kNil);
      ctx.cr6.compare<uint32_t>(input.argument.start, input.argument.end, ctx.xer);
      ctx.r10.u64 = input.argument.inspect ? input.argument.start : ctx.r29.u64;
      const auto value = fable2_ui_handle_scope_push(base, ctx.r31.u32, ctx.r10.u32);
      ctx.r9.u64 = value.payload;
      ctx.r8.u64 = value.tag;
      ctx.r11.u64 = value.cursor;
      ctx.r7.u64 = value.advanced;
    }
    ctx.r5.u64 = ctx.r27.u64;
    ctx.r4.s64 = -10001;
    ctx.r3.u64 = ctx.r31.u64;
    frame.Call(ProcessAndStoreIndexedValue_82BC5F48, 0x82BD8584);
  }

  void SelectScriptHandleSlot(uint32_t scope) const {
    ctx.r11.s64 = -2113273856;
    ctx.r4.u64 = scope;
    ctx.r5.u64 = fable2_ui_handle_scope_name(scope);
    sub_82BD8458(ctx, base);
  }

  void DrainScriptFinalizers() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    for (;;) {
      const auto list = fable2_ui_script_pending_finalizers(base, ctx.r31.u32);
      ctx.r11.u64 = list.global;
      ctx.r10.u64 = list.pending;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (list.pending == 0) {
        break;
      }
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BCB6E0, 0x82BC8154);
    }
    frame.LeaveInline(96, false);
  }

  void ProcessScriptNodes() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    auto step = fable2_ui_script_node_step(base, ctx.r30.u32, 0, 0);
    ctx.r31.u64 = step.total;
    ctx.r11.u64 = step.next;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    while (step.next != 0) {
      ctx.r3.u64 = ctx.r30.u64;
      frame.Call(StateDispatch_82BCB0A8, 0x82BCB2D0);
      step = fable2_ui_script_node_step(base, ctx.r30.u32, ctx.r31.u64, ctx.r3.u64);
      ctx.r11.u64 = step.next;
      ctx.r31.u64 = step.total;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    }
    ctx.r3.u64 = ctx.r31.u64;
    frame.LeaveInline(112, true);
  }

  void CacheScriptDispatch() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    ctx.r31.u64 = ctx.r5.u64;
    ctx.r11.u64 = ctx.r3.u64;
    const auto dispatch = fable2_ui_script_cache_dispatch(base, ctx.r31.u32);
    ctx.r10.u64 = dispatch.cached;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (dispatch.cached == 0) {
      ctx.r5.u64 = ctx.r4.u64;
      ctx.r6.u64 = dispatch.extra;
      ctx.r4.u64 = ctx.r11.u64;
      ctx.r3.u64 = dispatch.argument;
      ctx.r11.u64 = dispatch.target;
      ctx.ctr.u64 = ctx.r11.u64;
      ctx.lr = 0x82BC9980;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
      fable2_ui_script_store_dispatch(base, ctx.r31.u32, ctx.r3.u32);
    }
    frame.LeaveInline(96, false);
  }

  void LookupScriptIndex() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    frame.Frame(96);
    frame.Call(ProcessAndProcessAndProcess147_82A2B328, 0x82BC88C8);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.r3.s64 = -1;
    } else {
      const auto index = fable2_ui_script_index_result(base, ctx.r4.u32, ctx.r3.u32);
      ctx.r10.u64 = index.owner_or_index;
      ctx.r9.u64 = index.descriptors;
      ctx.r11.u64 = index.table;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      ctx.r3.u64 = index.result;
    }
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void FormatScriptVarargs() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    const uint64_t arguments[] = {ctx.r5.u64, ctx.r6.u64, ctx.r7.u64, ctx.r8.u64, ctx.r9.u64, ctx.r10.u64};
    fable2_ui_script_store_format_args(base, ctx.r1.u32, arguments);
    frame.Frame(96);
    ctx.r11.u64 = ctx.r1.u64 + 80;
    ctx.r10.u64 = ctx.r1.u64 + 128;
    ctx.r5.u64 = fable2_ui_script_varargs_cursor(base, ctx.r1.u32);
    frame.Call(ProcessAndProcessAndProcess96_82BC8490, 0x82BC88A8);
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void FinishScriptFinalizer() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_26, 0x82BCB6E8, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = 0;
    const auto removed = fable2_ui_unlink_script_finalizer(base, ctx.r31.u32);
    ctx.r30.u64 = removed.global;
    ctx.r29.u64 = removed.node;
    ctx.r11.u64 = removed.list;
    ctx.r10.u64 = removed.previous;
    ctx.r9.u64 = removed.owner;
    ctx.r3.u64 = removed.payload;
    ctx.r8.u64 = removed.colors;
    ctx.r7.u64 = removed.flags;
    ctx.r6.u64 = (uint64_t{removed.colors} << 32) | removed.marked;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (removed.payload != 0) {
      ctx.r11.u64 = removed.payload_flags;
      ctx.r10.u64 = removed.payload_flags & 4;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        const auto method = fable2_ui_script_finalizer_method(base, ctx.r31.u32);
        ctx.r11.u64 = method.global;
        ctx.r4.u64 = 2;
        ctx.r5.u64 = method.method;
        frame.Call(FindAndSetFlagBit_82BCD5E0, 0x82BCB770);
        ctx.r11.u64 = ctx.r3.u64;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          const auto callback = fable2_ui_prepare_script_finalizer(
              base, ctx.r31.u32, ctx.r30.u32, ctx.r29.u32, ctx.r11.u32);
          ctx.r27.u64 = callback.saved_threshold;
          ctx.r26.u64 = callback.saved_hook;
          ctx.r10.u64 = 7;
          ctx.r5.u64 = 0;
          ctx.r3.u64 = ctx.r31.u64;
          ctx.r9.u64 = callback.allocated;
          ctx.r8.u64 = callback.temporary_threshold;
          ctx.r6.u64 = callback.payload;
          ctx.r7.u64 = callback.slot;
          ctx.r11.u64 = callback.advanced;
          ctx.r4.u64 = ctx.r11.u64 - 16;
          frame.Call(IncrementAndCheckThreshold_8219EE00, 0x82BCB7D4);
          fable2_ui_restore_script_finalizer(base, ctx.r31.u32, ctx.r30.u32, ctx.r27.u32, ctx.r26.u8);
        }
      }
    }
    frame.Leave(__restgprlr_26, 144);
  }

  void DispatchScriptThreshold() const {
    const auto arguments = fable2_ui_script_threshold_arguments(base, ctx.r4.u32);
    ctx.r5.u64 = arguments.second;
    ctx.r4.u64 = arguments.first;
    IncrementAndCheckThreshold_8219EE00(ctx, base);
  }

  void AssignScriptModuleValue() const {
    const auto value = fable2_ui_assign_script_module(base, ctx.r3.u32, ctx.r4.u32);
    ctx.r10.u64 = value.state;
    ctx.r9.u64 = 2;
    ctx.r5.u64 = 3;
    ctx.r4.s64 = -10000;
    ctx.r8.u64 = value.destination;
    ctx.r11.u64 = value.cursor;
    ctx.r7.u64 = value.advanced;
    ctx.r3.u64 = value.environment;
    ProcessAndStoreIndexedValue_82BC5F48(ctx, base);
  }

  void DispatchScriptNode() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    constexpr int64_t kTypeJumpTable = -2101542912 - 20240;
    const auto dispatch = fable2_ui_begin_script_node_dispatch(base, ctx.r3.u32,
                                                              static_cast<uint32_t>(kTypeJumpTable));
    ctx.r31.u64 = dispatch.node;
    ctx.r10.u64 = dispatch.flags;
    ctx.r11.u64 = dispatch.index;
    ctx.r9.u64 = dispatch.marked;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 4, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r12.s64 = kTypeJumpTable;
      ctx.r0.u64 = dispatch.target;
      ctx.ctr.u64 = ctx.r0.u64;
    }
    switch (ctx.r11.u32) {
      case 0: {
        const auto link = fable2_ui_link_script_node(base, ctx.r3.u32, ctx.r31.u32, 0);
        ctx.r11.u64 = link.next;
        ctx.r4.u64 = ctx.r31.u64;
        frame.Call(StateDispatch2_82BCAA58, 0x82BCB114);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        const auto size = fable2_ui_script_node_table_size(base, ctx.r31.u32, !ctx.cr6.eq);
        ctx.r11.u64 = size.allocated;
        ctx.r10.u64 = size.bytes;
        ctx.r9.u64 = size.multiplied;
        ctx.r8.u64 = size.offset;
        ctx.r7.u64 = size.groups;
        ctx.r3.u64 = size.allocated + size.bytes;
        break;
      }
      case 1: {
        const auto link = fable2_ui_link_script_node(base, ctx.r3.u32, ctx.r31.u32, 1);
        ctx.r11.u64 = link.next;
        ctx.r4.u64 = ctx.r31.u64;
        frame.Call(StateHandler_82BCAE28, 0x82BCB178);
        const auto size = fable2_ui_script_node_closure_size(base, ctx.r31.u32);
        ctx.r10.u64 = size.variable;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
        ctx.r11.u64 = size.expanded;
        ctx.r3.u64 = size.size;
        break;
      }
      case 3: {
        const auto link = fable2_ui_link_script_node(base, ctx.r3.u32, ctx.r31.u32, 3);
        ctx.r10.u64 = link.next;
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r11.u64 = link.previous;
        ctx.r9.u64 = link.flags;
        ctx.r8.u64 = link.cleared;
        frame.Call(ProcessStateAndRange_82BCAF40, 0x82BCB1F0);
        const auto size = fable2_ui_script_node_thread_size(base, ctx.r31.u32);
        ctx.r10.u64 = size.extra;
        ctx.r9.u64 = size.slots << 1;
        ctx.r7.u64 = size.combined;
        ctx.r11.u64 = size.bytes;
        ctx.r3.u64 = size.bytes + 100;
        break;
      }
      case 4: {
        const auto link = fable2_ui_link_script_node(base, ctx.r3.u32, ctx.r31.u32, 4);
        ctx.r11.u64 = link.next;
        ctx.r4.u64 = ctx.r31.u64;
        frame.Call(ProcessElementList_82BCAC98, 0x82BCB230);
        const auto size = fable2_ui_script_node_prototype_size(base, ctx.r31.u32);
        ctx.r5.u64 = size.biased;
        ctx.r6.u64 = size.slots_twice;
        ctx.r7.u64 = size.entries;
        ctx.r8.u64 = size.values;
        ctx.r9.u64 = size.lines;
        ctx.r10.u64 = size.symbols;
        ctx.r11.u64 = size.total;
        ctx.r3.u64 = size.size;
        break;
      }
      default:
        ctx.r3.u64 = 0;
        break;
    }
    frame.LeaveInline(96, false);
  }

  void InvokeScriptTernaryValue() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    const auto call = fable2_ui_prepare_script_ternary_call(
        base, ctx.r31.u32, ctx.r4.u64, ctx.r5.u32, ctx.r6.u32, ctx.r7.u32);
    ctx.r30.u64 = call.destination_offset;
    ctx.r11.u64 = call.third_base;
    ctx.r10.u64 = call.third.kind;
    ctx.r9.u64 = call.limit;
    ctx.r8.u64 = call.top;
    ctx.r7.u64 = call.available;
    ctx.r5.u64 = call.second.payload;
    ctx.r4.u64 = call.second.kind;
    ctx.r3.u64 = call.third.payload;
    ctx.cr6.compare<int32_t>(ctx.r7.s32, 24, ctx.xer);
    if (!ctx.cr6.gt) {
      const auto growth = fable2_ui_script_ternary_growth(base, ctx.r31.u32);
      ctx.r11.u64 = growth.capacity;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
      ctx.r4.u64 = growth.requested;
      frame.Call(ProcessAndDispatchAndProcess5_82BCCD58, 0x82BCBFDC);
    }
    ctx.r11.u64 = fable2_ui_push_script_ternary_arguments(base, ctx.r31.u32);
    ctx.r5.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r11.u64 - 24;
    frame.Call(IncrementAndCheckThreshold_8219EE00, 0x82BCBFF8);
    const auto result = fable2_ui_collect_script_ternary_result(base, ctx.r31.u32, ctx.r30.u64);
    ctx.r11.u64 = result.top;
    ctx.r10.u64 = result.destination;
    ctx.r9.u64 = result.value.payload;
    ctx.r8.u64 = result.value.kind;
    frame.LeaveInline(112, true);
  }

  void CreateScriptDescriptor() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BCC5A0, 128);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r11.u64 = ctx.r31.u64 + 5;
    ctx.r5.u64 = 0;
    ctx.r30.u64 = fable2_ui_script_descriptor_size(ctx.r31.u32);
    ctx.r4.u64 = 0;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r29.u64 = ctx.r3.u64;
    frame.Call(DispatchAndAdjustPos_8227BB58, 0x82BCC5C8);
    const auto descriptor = fable2_ui_create_script_descriptor(
        base, ctx.r29.u32, ctx.r3.u64, ctx.r30.u32, ctx.r31.u32, ctx.r28.u32);
    ctx.r9.u64 = descriptor.global;
    ctx.r10.u64 = 0;
    ctx.r8.u64 = 6;
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    ctx.r6.u64 = descriptor.old_head;
    ctx.r5.u64 = descriptor.flags;
    ctx.r4.u64 = descriptor.color;
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = descriptor.cursor;
      ctx.xer.ca = true;
      ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
    }
    frame.Leave(__restgprlr_28, 128);
  }

  void SearchScriptDescriptor() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BCC628, 112);
    ctx.r30.u64 = ctx.r4.u64;
    const auto search = fable2_ui_find_script_descriptor_link(base, ctx.r3.u64, ctx.r30.u32);
    ctx.r29.u64 = search.collector;
    ctx.r31.u64 = search.link;
    ctx.r11.u64 = search.node;
    if (search.tested_key) {
      ctx.r10.u64 = search.key;
    }
    ctx.cr6.compare<uint32_t>(search.compare_left, search.compare_right, ctx.xer);
    if (search.found) {
      const auto recolor = fable2_ui_recolor_script_descriptor(base, ctx.r29.u32, ctx.r11.u32);
      ctx.r9.u64 = recolor.changed ? recolor.original_flags ^ 3 : recolor.current;
      ctx.r10.u64 = recolor.original_flags;
      ctx.r8.u64 = recolor.flags;
      ctx.r7.u64 = recolor.flags & 3;
      ctx.cr6.compare<int32_t>(ctx.r7.s32, 0, ctx.xer);
      ctx.r3.u64 = ctx.r11.u64;
    } else {
      ctx.r6.u64 = 20;
      ctx.r5.u64 = 0;
      ctx.r4.u64 = 0;
      frame.Call(DispatchAndAdjustPos_8227BB58, 0x82BCC678);
      const auto installed = fable2_ui_insert_script_descriptor(
          base, ctx.r29.u32, ctx.r31.u32, ctx.r3.u32, ctx.r30.u32);
      ctx.r11.u64 = 10;
      ctx.r10.u64 = installed.anchor;
      ctx.r9.u64 = installed.flags;
      ctx.r8.u64 = installed.flags & 3;
      ctx.r7.u64 = installed.head;
      ctx.r6.u64 = installed.tail;
    }
    frame.Leave(__restgprlr_29, 112);
  }

  void UpdateScriptInstructionHook() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BCBE78, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    const auto update = fable2_ui_update_script_hook_pc(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r29.u64 = update.flags;
    ctx.r28.u64 = update.previous_pc;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 4, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.u64 = update.counter;
      ctx.cr6.compare<int32_t>(update.notify_count ? 0 : ctx.r11.s32, 0, ctx.xer);
      if (update.notify_count) {
        ctx.r5.s64 = -1;
        ctx.r4.u64 = 3;
        frame.Call(sub_82BCCF08, 0x82BCBEB8);
      }
    }
    ctx.r11.u64 = ctx.r29.u32 & 4;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      UpdateScriptLineHook(frame);
    }
    frame.Leave(__restgprlr_28, 128);
  }

  void UpdateScriptLineHook(const fable2::ui::GuestFrame& frame) const {
    const auto event = fable2_ui_script_line_event(base, ctx.r31.u32, ctx.r30.u64, ctx.r28.u32);
    ctx.r9.u64 = event.program;
    ctx.r11.u64 = event.lines;
    ctx.r7.u64 = event.delta;
    ctx.xer.ca = event.carry;
    ctx.r10.s64 = event.current_index;
    ctx.r8.u64 = event.lines ? event.current_offset : event.metadata;
    ctx.r5.u64 = event.current_line;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (event.transition != ScriptLineTransition::First) {
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r28.u32, ctx.xer);
    }
    if (event.transition == ScriptLineTransition::Forward) {
      if (event.lines) {
        ctx.xer.ca = event.previous_carry;
        ctx.r9.s64 = event.previous_index;
        ctx.r10.u64 = event.previous_offset;
        ctx.r8.u64 = event.previous_address;
      }
      ctx.r11.u64 = event.previous_line;
      ctx.cr6.compare<int32_t>(ctx.r5.s32, ctx.r11.s32, ctx.xer);
    }
    if (event.notify) {
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      frame.Call(sub_82BCCF08, 0x82BCBF48);
    }
  }

  void CollectScriptFinalizers() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_26, 0x82BCA950, 144);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r4.u64;
    ctx.r28.u64 = 0;
    const auto list = fable2_ui_script_finalizer_list(base, ctx.r27.u32);
    ctx.r29.u64 = list.collector;
    ctx.r30.u64 = list.root;
    ctx.r6.u64 = list.first;
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      const auto mark = fable2_ui_script_root_mark(base, ctx.r6.u32);
      ctx.r31.u64 = mark.flags;
      ctx.r11.u64 = mark.active;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.cr6.compare<int32_t>(ctx.r26.s32, 0, ctx.xer);
      }
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = mark.flags & 8;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ProcessScriptFinalizer(frame);
        } else {
          ctx.r30.u64 = ctx.r6.u64;
        }
      } else {
        ctx.r30.u64 = ctx.r6.u64;
      }
      ctx.r6.u64 = fable2_ui_read_script_handle(base, ctx.r30.u32).value;
      ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    }
    ctx.r3.u64 = ctx.r28.u64;
    frame.Leave(__restgprlr_26, 144);
  }

  void ProcessScriptFinalizer(const fable2::ui::GuestFrame& frame) const {
    const auto candidate = fable2_ui_script_finalizer_candidate(base, ctx.r27.u32, ctx.r6.u32);
    ctx.r5.u64 = candidate.metatable;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = candidate.flags;
      ctx.r10.u64 = candidate.flags & 4;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.u64 = candidate.global;
        ctx.r3.u64 = ctx.r5.u64;
        ctx.r4.u64 = candidate.table;
        frame.Call(HashTable_Find3_821CF1D0, 0x82BCA9CC);
        ctx.r10.u64 = fable2_ui_read_script_handle(base, ctx.r3.u32 + 4).value;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          const auto queue = fable2_ui_queue_script_finalizer(base, ctx.r29.u32, ctx.r30.u32,
                                                           ctx.r6.u32, ctx.r31.u8, ctx.r28.u64);
          ctx.r10.u64 = ctx.r31.u8;
          ctx.r11.u64 = queue.tail;
          ctx.r9.u64 = queue.next;
          ctx.r8.u64 = queue.flags;
          ctx.r28.u64 = queue.total;
          ctx.cr6.compare<uint32_t>(queue.tail, 0, ctx.xer);
          if (!ctx.cr6.eq) {
            ctx.r11.u64 = queue.first;
            ctx.r10.u64 = queue.tail_after_update;
          }
          return;
        }
        ctx.r11.u64 = fable2_ui_mark_script_finalizer(base, ctx.r5.u32, 6, 4);
        ctx.r10.u64 = ctx.r11.u64 | 4;
      }
    }
    ctx.r11.u64 = fable2_ui_mark_script_finalizer(base, ctx.r6.u32, 5, 8);
    ctx.r30.u64 = ctx.r6.u64;
    ctx.r10.u64 = ctx.r11.u64 | 8;
  }

  void MarkScriptGcObject() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    constexpr int64_t kGcJumpTable = -2101542912 - 22484;
    bool first = true;
    while (true) {
      const auto mark = fable2_ui_mark_script_gc_object(
          base, ctx.r31.u32, static_cast<uint32_t>(kGcJumpTable));
      ctx.r11.u64 = ctx.r31.u64 + 5;
      ctx.r10.u64 = mark.index;
      ctx.r9.u64 = first ? mark.flags : mark.cleaned;
      if (first) {
        ctx.r8.u64 = mark.cleaned;
      }
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 6, ctx.xer);
      if (mark.kind == ScriptGcKind::Unknown) {
        break;
      }
      ctx.r12.s64 = kGcJumpTable;
      ctx.r0.u64 = mark.target;
      ctx.ctr.u64 = mark.target;
      switch (mark.kind) {
        case ScriptGcKind::Queued:
          ctx.r11.u64 = fable2_ui_queue_script_gc_object(base, ctx.r30.u32, ctx.r31.u32, mark.queue_link);
          break;
        case ScriptGcKind::Userdata:
          if (MarkScriptGcUserdata(frame)) {
            first = false;
            continue;
          }
          break;
        case ScriptGcKind::Upvalue:
          MarkScriptGcUpvalue(frame);
          break;
        case ScriptGcKind::Leaf:
        case ScriptGcKind::Unknown:
          break;
      }
      break;
    }
    frame.LeaveInline(112, true);
  }

  void MarkScriptGcTarget(const fable2::ui::GuestFrame& frame, uint32_t resume) const {
    const auto mark = fable2_ui_script_root_mark(base, ctx.r4.u32);
    ctx.r11.u64 = mark.flags;
    ctx.r10.u64 = mark.active;
    ctx.cr6.compare<uint32_t>(mark.active, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      frame.Call(StateDispatch_82BCA7D8, resume);
    }
  }

  bool MarkScriptGcUserdata(const fable2::ui::GuestFrame& frame) const {
    const auto userdata = fable2_ui_mark_script_gc_userdata(base, ctx.r31.u32);
    ctx.r10.u64 = userdata.flags;
    ctx.r9.u64 = userdata.marked;
    ctx.r4.u64 = userdata.metatable;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      MarkScriptGcTarget(frame, 0x82BCA878);
    }
    ctx.r31.u64 = fable2_ui_read_script_handle(base, ctx.r31.u32 + 12).value;
    const auto mark = fable2_ui_script_root_mark(base, ctx.r31.u32);
    ctx.r11.u64 = mark.flags;
    ctx.r10.u64 = mark.active;
    ctx.cr6.compare<uint32_t>(mark.active, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void MarkScriptGcUpvalue(const fable2::ui::GuestFrame& frame) const {
    const auto value = fable2_ui_script_gc_upvalue(base, ctx.r31.u32);
    ctx.r11.u64 = value.slot;
    ctx.r10.u64 = static_cast<uint32_t>(value.tag);
    ctx.cr6.compare<int32_t>(value.tag, 4, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r4.u64 = value.value;
      MarkScriptGcTarget(frame, 0x82BCA8DC);
    }
    ctx.r11.u64 = fable2_ui_read_script_handle(base, ctx.r31.u32 + 8).value;
    ctx.r10.u64 = ctx.r31.u64 + 12;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_mark_script_gc_closed_upvalue(base, ctx.r31.u32);
      ctx.r10.u64 = ctx.r11.u64 | 4;
    }
  }

  void MarkScriptCollectorRoots() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    frame.Frame(96);
    ctx.r6.u64 = ctx.r3.u64;
    const auto reset = fable2_ui_reset_script_root_lists(base, ctx.r6.u32);
    ctx.r7.u64 = reset.collector;
    ctx.r4.u64 = reset.first_root;
    MarkScriptCollectorRoot(frame, 0x82BCB828);
    MarkScriptRootValue(frame, false, 0x82BCB854);
    MarkScriptRootValue(frame, true, 0x82BCB880);
    ctx.r6.u64 = ctx.r7.u64 + 124;
    ctx.r5.u64 = 9;
    do {
      ctx.r4.u64 = fable2_ui_read_script_handle(base, ctx.r6.u32).value;
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        MarkScriptCollectorRoot(frame, 0x82BCB8AC);
      }
      ctx.xer.ca = ctx.r5.u32 > 0;
      ctx.r5.u64 -= 1;
      ctx.cr0.compare<int32_t>(ctx.r5.s32, 0, ctx.xer);
      ctx.r6.u64 += 4;
    } while (!ctx.cr0.eq);
    fable2_ui_finish_script_root_marking(base, ctx.r7.u32);
    ctx.r11.u64 = 1;
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void MarkScriptRootValue(const fable2::ui::GuestFrame& frame, bool environment, uint32_t resume) const {
    const auto root = fable2_ui_script_root_value(base, ctx.r6.u32, ctx.r7.u32, environment);
    ctx.r11.u64 = root.owner;
    ctx.r10.u64 = static_cast<uint32_t>(root.tag);
    ctx.cr6.compare<int32_t>(root.tag, 4, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r4.u64 = root.value;
      MarkScriptCollectorRoot(frame, resume);
    }
  }

  void MarkScriptCollectorRoot(const fable2::ui::GuestFrame& frame, uint32_t resume) const {
    const auto mark = fable2_ui_script_root_mark(base, ctx.r4.u32);
    ctx.r11.u64 = mark.flags;
    ctx.r10.u64 = mark.active;
    ctx.cr6.compare<uint32_t>(mark.active, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r7.u64;
      frame.Call(StateDispatch_82BCA7D8, resume);
    }
  }

  void ReleaseScriptObject() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    constexpr int64_t kReleaseJumpTable = -2101542912 - 19260;
    const auto plan = fable2_ui_script_release_plan(base, ctx.r31.u32, static_cast<uint32_t>(kReleaseJumpTable));
    ctx.r11.u64 = plan.index;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 6, ctx.xer);
    if (plan.kind != ScriptReleaseKind::Unhandled) {
      ctx.r12.s64 = kReleaseJumpTable;
      ctx.r0.u64 = plan.target;
      ctx.ctr.u64 = plan.target;
    }
    bool release = true;
    switch (plan.kind) {
      case ScriptReleaseKind::String: {
        const auto string = fable2_ui_script_release_string(base, ctx.r30.u32, ctx.r31.u32);
        ctx.r10.u64 = string.remaining;
        ctx.r11.u64 = string.length;
        ctx.r5.u64 = ctx.r11.u64 + 17;
        break;
      }
      case ScriptReleaseKind::Table:
        ReleaseScriptTableBuffers(frame);
        ctx.r5.u64 = 32;
        break;
      case ScriptReleaseKind::Closure: {
        const auto closure = fable2_ui_script_release_closure(base, ctx.r31.u32);
        ctx.cr6.compare<uint32_t>(closure.mode, 0, ctx.xer);
        ctx.r11.u64 = closure.encoded_slots;
        ctx.r5.u64 = closure.bytes;
        break;
      }
      case ScriptReleaseKind::Userdata:
        ctx.r11.u64 = fable2_ui_read_script_handle(base, ctx.r31.u32 + 16).value;
        ctx.r5.u64 = ctx.r11.u64 + 24;
        break;
      case ScriptReleaseKind::Thread:
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r4.u64 = fable2_ui_read_script_handle(base, ctx.r31.u32 + 32).value;
        frame.Call(ProcessAndIterateLinkedList_82BCC6F0, 0x82BCB5B0);
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = ctx.r30.u64;
        frame.Call(sub_82BC7BB8, 0x82BCB5BC);
        ctx.r5.u64 = 100;
        break;
      case ScriptReleaseKind::Prototype:
        frame.Call(ProcessAndDispatchPositions_82BCC970, 0x82BCB4EC);
        release = false;
        break;
      case ScriptReleaseKind::Upvalue: {
        const auto value = fable2_ui_script_release_upvalue(base, ctx.r31.u32);
        ctx.r10.u64 = value.owner;
        ctx.r11.u64 = ctx.r31.u64 + 12;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
        if (value.shared_storage) {
          ctx.r10.u64 = value.next;
          ctx.r9.u64 = value.previous_after_unlink;
          ctx.r8.u64 = value.previous_after_unlink;
          ctx.r7.u64 = value.next_after_unlink;
        }
        ctx.r5.u64 = 20;
        break;
      }
      case ScriptReleaseKind::Unhandled:
        release = false;
        break;
    }
    if (release) {
      ctx.r6.u64 = 0;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r30.u64;
      frame.Call(DispatchAndAdjustPos_8227BB58, 0x82BCB5F8);
    }
    frame.LeaveInline(112, true);
  }

  void ReleaseScriptTableBuffers(const fable2::ui::GuestFrame& frame) const {
    constexpr uint64_t kEmpty = static_cast<uint64_t>(-2113339392ll + 1788);
    const auto hash = fable2_ui_script_release_table_buffer(base, ctx.r31.u32, true, static_cast<uint32_t>(kEmpty));
    ctx.r4.u64 = hash.storage;
    ctx.r10.u64 = kEmpty;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = hash.slots;
      ctx.r10.u64 = hash.slots << 2;
      ctx.r3.u64 = ctx.r30.u64;
      ctx.r6.u64 = 0;
      ctx.r9.u64 = ctx.r11.u64 + ctx.r10.u64;
      ctx.r5.u64 = ctx.r9.u32 << 2;
      frame.Call(DispatchAndAdjustPos_8227BB58, 0x82BCB584);
    }
    const auto array = fable2_ui_script_release_table_buffer(base, ctx.r31.u32, false, 0);
    ctx.r11.u64 = array.slots;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r6.u64 = 0;
    ctx.r4.u64 = array.storage;
    ctx.r5.u64 = array.slots << 3;
    frame.Call(DispatchAndAdjustPos_8227BB58, 0x82BCB59C);
  }

  void ClearWeakScriptTables() const {
    REX_STORE_U64(ctx.r1.u32 - 8, ctx.r31.u64);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ScriptWeakTableState state{ctx.r7.u64, ctx.r9.u64, ctx.r10.u64, ctx.r11.u64, 0};
      ctx.r4.u64 = 1;
      ctx.r5.u64 = 11;
      ctx.r6.u64 = 0;
      fable2_ui_clear_weak_script_tables(base, ctx.r3.u32, &state);
      ctx.r3.u64 = 0;
      ctx.r7.u64 = state.bucket_cursor_or_mark;
      ctx.r8.u64 = 0;
      ctx.r9.u64 = state.array_cursor_or_mark;
      ctx.r10.u64 = state.tag_or_mark;
      ctx.r11.u64 = state.slot_or_exponent;
      ctx.cr0.compare<int32_t>(state.bucket_count, 0, ctx.xer);
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    }
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 8);
  }

  void SweepScriptStructure() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_25, 0x82BCB618, 144);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r26.u64 = ctx.r5.u64;
    const auto state = fable2_ui_script_sweep_start(base, ctx.r28.u32, ctx.r30.u32);
    ctx.r29.u64 = state.global;
    ctx.r31.u64 = state.first;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    ctx.r11.u64 = state.color;
    ctx.r27.u64 = state.mask;
    if (state.first != 0) {
      ctx.r25.s64 = -3;
    }
    while (ctx.r31.u32 != 0) {
      ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
      ctx.r26.u64 -= 1;
      if (ctx.cr6.eq) {
        break;
      }
      const auto children = fable2_ui_script_sweep_children(base, ctx.r31.u32);
      ctx.r11.u64 = children.kind;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 8, ctx.xer);
      if (children.recursive) {
        ctx.r5.u64 = ctx.r25.u64;
        ctx.r4.u64 = children.child_link;
        ctx.r3.u64 = ctx.r28.u64;
        frame.Call(ProcessStructure_Recursive_82BCB610, 0x82BCB66C);
      }
      const auto mark = fable2_ui_script_sweep_mark(base, ctx.r31.u32, ctx.r29.u32, ctx.r27.u32);
      ctx.r11.u64 = mark.previous;
      ctx.r10.u64 = mark.recolored;
      ctx.r9.u64 = mark.matched;
      ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
      if (mark.retained) {
        ctx.r30.u64 = ctx.r31.u64;
        ctx.r9.u64 = mark.scratch;
      } else {
        const auto removed = fable2_ui_script_sweep_unlink(base, ctx.r29.u32,
                                                            ctx.r30.u32, ctx.r31.u32);
        ctx.r11.u64 = removed.next;
        ctx.r10.u64 = removed.watched;
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r10.u32, ctx.xer);
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = ctx.r28.u64;
        frame.Call(DispatchOnKind7_82BCB480, 0x82BCB6C4);
      }
      ctx.r31.u64 = fable2_ui_read_script_handle(base, ctx.r30.u32).value;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    }
    ctx.r3.u64 = ctx.r30.u64;
    frame.Leave(__restgprlr_25, 144);
  }

  void RegisterMathLibrary() const {
    EnterFrame(true);
    ctx.r30.u64 = ctx.r3.u64;
    struct LibraryCall {
      const UiFlow& flow;
      std::exception_ptr failure;
    } call{*this, nullptr};
    fable2_ui_register_script_math(
        &call, [](void* opaque, MathLibraryStep step, int64_t name) {
          auto& current = *static_cast<LibraryCall*>(opaque);
          try {
            current.flow.ApplyMathLibraryStep(step, name);
          } catch (...) {
            current.failure = std::current_exception();
            return false;
          }
          return true;
        });
    if (call.failure) {
      std::rethrow_exception(call.failure);
    }
    ctx.r3.u64 = 1;
    LeaveFrame(true);
  }

  void ApplyMathLibraryStep(MathLibraryStep step, int64_t name) const {
    constexpr int64_t kNames = -2112946176;
    ctx.r3.u64 = ctx.r30.u64;
    if (step == MathLibraryStep::Open) {
      ctx.r11.s64 = -2113339392;
      ctx.r10.s64 = kNames;
      ctx.r5.s64 = ctx.r11.s64 + 1264;
      ctx.r4.s64 = name;
      ctx.r6.u64 = 0;
      ctx.lr = 0x82BD1E38;
      ProcessAndCountAndProcess_82BC7060(ctx, base);
      return;
    }

    ctx.r5.s64 = name;
    ctx.r4.s64 = -2;
    if (step == MathLibraryStep::Pi || step == MathLibraryStep::Huge) {
      ctx.fpscr.disableFlushMode();
      const auto value = fable2_ui_append_script_math_constant(base, ctx.r30.u32, step);
      ctx.f0.f64 = value.value;
      ctx.r11.u64 = value.cursor;
      if (step == MathLibraryStep::Pi) {
        ctx.r9.s64 = -2113273856;
        ctx.r7.u64 = value.initial_cursor;
        ctx.r31.u64 = 3;
        ctx.r8.s64 = kNames;
        ctx.r6.u64 = value.advanced;
        ctx.lr = 0x82BD1E70;
      } else {
        ctx.r9.u64 = value.initial_cursor;
        ctx.r10.s64 = kNames;
        ctx.r8.u64 = value.advanced;
        ctx.lr = 0x82BD1EA8;
      }
    } else if (step == MathLibraryStep::Resolve) {
      ctx.r7.s64 = kNames;
      ctx.r4.s64 = -1;
      ctx.lr = 0x82BD1EBC;
      ProcessAndHashString2_821E1408(ctx, base);
      return;
    } else {
      ctx.r6.s64 = -2112880640;
      ctx.lr = 0x82BD1ED0;
    }
    ComputeStringHash_82BC5EB0(ctx, base);
  }

  void AppendScriptClock() const {
    constexpr uint32_t kFrameSize = 112;
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(kFrameSize, false);
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(GetCurrentTimeMillis_821882B0, 0x82BD9A40);
    ctx.fpscr.disableFlushMode();
    const auto clock = fable2_ui_append_script_clock(base, ctx.r31.u32, ctx.r1.u32, ctx.r3.s32);
    ctx.f0.f64 = clock.scale;
    ctx.f13.f64 = clock.ticks;
    ctx.f12.f64 = clock.rounded;
    ctx.f11.f64 = clock.result.value;
    ctx.r10.s64 = -2113273856;
    ctx.r9.u64 = clock.result.initial_cursor;
    ctx.r8.u64 = 3;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = clock.result.cursor;
    ctx.r7.u64 = clock.result.advanced;
    frame.LeaveInline(kFrameSize, false);
  }

  void SetupHandle(bool initialize, uint32_t save_resume, uint32_t clear_resume,
                   uint32_t create_resume) const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, save_resume, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;

    if (initialize) {
      ctx.r10.u64 = 0;
      ctx.r11.s64 = static_cast<int32_t>(fable2_ui_initialize_handle(base, ctx.r31.u32));
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        frame.Leave(__restgprlr_29, 112);
        return;
      }
      ctx.r11.u64 = fable2_ui_handle_virtual(base, ctx.r11.u32);
      ctx.ctr.u64 = ctx.r11.u64;
    } else {
      ctx.r11.u64 = Word(ctx.r31.u32);
      ctx.r10.u64 = fable2_ui_handle_virtual(base, ctx.r11.u32);
      ctx.ctr.u64 = ctx.r10.u64;
    }
    ctx.lr = clear_resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);

    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r30.u64;
    if (initialize) {
      ctx.r10.s64 = -2093940736;
      ctx.r9.u64 = fable2_ui_handle_callback(base, 0);
      ctx.ctr.u64 = ctx.r9.u64;
    } else {
      ctx.r9.s64 = -2093940736;
      ctx.r8.u64 = fable2_ui_handle_callback(base, 0);
      ctx.ctr.u64 = ctx.r8.u64;
    }
    ctx.lr = create_resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    fable2_ui_handle_store(base, ctx.r31.u32, ctx.r3.u32);
    if (initialize) {
      ctx.r3.u64 = ctx.r31.u64;
    }
    frame.Leave(__restgprlr_29, 112);
  }

  void ReleaseHandle(bool destroy, uint32_t resume) const {
    EnterFrame(false);
    ctx.r31.u64 = ctx.r3.u64;
    if (destroy) {
      ctx.r11.s64 = -2112880640;
      ctx.r10.s64 = ctx.r11.s64 - 7716;
    }
    ctx.r3.u64 = fable2_ui_handle_read(base, ctx.r31.u32, destroy);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = -2093940736;
      ctx.r10.u64 = fable2_ui_handle_callback(base, 1);
      ctx.ctr.u64 = ctx.r10.u64;
      ctx.lr = resume;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
      ctx.r9.u64 = 0;
      fable2_ui_handle_store(base, ctx.r31.u32, 0);
    }
    if (destroy) {
      ctx.r11.s64 = -2112880640;
      ctx.r10.s64 = static_cast<int32_t>(fable2_ui_destroy_handle(base, ctx.r31.u32));
    }
    LeaveFrame(false);
  }

  void SumHandleCallbacks(uint32_t callback, uint32_t save_resume, uint32_t dispatch,
                          uint32_t single) const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_27, save_resume, 128);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r30.u64 = 0;
    const auto batch = fable2_ui_handle_batch(base, ctx.r29.u32);
    ctx.r11.u64 = batch.second;
    ctx.r10.u64 = batch.first;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r5.u32, 1, ctx.xer);
    }
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -2093940736;
      ctx.r6.u64 = fable2_ui_handle_read(base, ctx.r29.u32, false);
      ctx.r4.u64 = 1;
      ctx.r3.u64 = ctx.r28.u64;
      ctx.r10.u64 = fable2_ui_handle_callback(base, callback);
      ctx.ctr.u64 = ctx.r10.u64;
      ctx.lr = single;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    } else {
      ctx.xer.ca = ctx.r5.u32 > 0;
      ctx.r31.u64 = ctx.r5.u64 - 1;
      ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
      if (!ctx.cr0.lt) {
        ctx.r27.s64 = -2093940736;
        struct BatchCall {
          const UiFlow& flow;
          uint32_t callback, dispatch;
          std::exception_ptr failure;
        } state{*this, callback, dispatch, nullptr};
        ctx.r30.u64 = fable2_ui_sum_widget_callbacks(
            &state, ctx.r31.u64,
            [](void* opaque, uint64_t index, uint64_t total, uint64_t* value) {
              auto& call = *static_cast<BatchCall*>(opaque);
              auto& ctx = call.flow.ctx;
              auto* base = call.flow.base;
              ctx.r31.u64 = index;
              ctx.r30.u64 = total;
              ctx.xer.ca = true;
              ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
              ctx.r6.u64 = fable2_ui_handle_read(base, ctx.r29.u32, false);
              ctx.r5.u64 = 1;
              ctx.r11.u64 = fable2_ui_handle_callback(base, call.callback);
              ctx.r4.u64 = 1;
              ctx.r3.u64 = ctx.r31.u64 + ctx.r28.u64;
              ctx.ctr.u64 = ctx.r11.u64;
              ctx.lr = call.dispatch;
              try {
                REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
              } catch (...) {
                call.failure = std::current_exception();
                return false;
              }
              *value = ctx.r3.u64;
              return true;
            });
        if (state.failure) {
          std::rethrow_exception(state.failure);
        }
        ctx.xer.ca = false;
        --ctx.r31.u64;
        ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
      }
      ctx.r3.u64 = ctx.r30.u64;
    }
    frame.Leave(__restgprlr_27, 128);
  }

  void DispatchChildDirect(uint32_t link, uint32_t slot) const {
    const auto child = fable2_ui_widget_callback(base, ctx.r3.u32, link, false, slot);
    ctx.r3.u64 = child.receiver;
    ctx.r11.u64 = child.table;
    ctx.r10.u64 = child.target;
    ctx.ctr.u64 = ctx.r10.u64;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void DispatchChildList() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BC3ED8, 128);
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r30.u64 = ctx.r3.u64 + 4;
    const auto initial = fable2_ui_widget_child_span(base, ctx.r30.u32);
    ctx.r11.u64 = initial.bytes;
    ctx.r31.s64 = static_cast<int32_t>(initial.begin);
    ctx.r10.u64 = initial.end;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r10.u32, ctx.xer);
    struct ListCall { const UiFlow& flow; std::exception_ptr failure; } state{*this, nullptr};
    fable2_ui_dispatch_widget_children(
        base, ctx.r30.u32, ctx.r31.u64, ctx.r10.u32, &state,
        [](void* opaque, WidgetCallback child) {
          auto& call = *static_cast<ListCall*>(opaque);
          auto& ctx = call.flow.ctx;
          auto* base = call.flow.base;
          ctx.r3.u64 = child.receiver;
          ctx.r5.u64 = ctx.r28.u64;
          ctx.r4.u64 = ctx.r29.u64;
          ctx.r11.u64 = child.table;
          ctx.r10.u64 = child.target;
          ctx.ctr.u64 = ctx.r10.u64;
          ctx.lr = 0x82BC3F20;
          try {
            REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
          } catch (...) {
            call.failure = std::current_exception();
            return false;
          }
          return true;
        },
        [](void* opaque, uint64_t cursor, WidgetChildSpan span) {
          auto& ctx = static_cast<ListCall*>(opaque)->flow.ctx;
          ctx.r9.u64 = span.count;
          ctx.r10.u64 = span.begin;
          ctx.r31.u64 = cursor;
          ctx.r11.u64 = span.bytes;
          ctx.r8.u64 = span.end;
          ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r8.u32, ctx.xer);
        });
    if (state.failure) {
      std::rethrow_exception(state.failure);
    }
    frame.Leave(__restgprlr_28, 128);
  }

  void AssignWidgetControl() const {
    EnterFrame(true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r3.u64 = fable2_ui_widget_control_storage(ctx.r31.u64);
    ctx.lr = 0x82BACB44;
    sub_82BAF110(ctx, base);
    NotifyWidgetControl(true, 0x82BACB64);
    LeaveFrame(true);
  }

  void RemoveWidgetControl() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BACB88, 128);
    ctx.r11.u64 = 0;
    ctx.r31.u64 = ctx.r3.u64;
    REX_STORE_U8(ctx.r1.u32 + 80, 0);
    ctx.r7.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = fable2_ui_widget_control_storage(ctx.r31.u64);
    ctx.r30.u64 = ctx.r4.u64;
    frame.Call(sub_82BAF318, 0x82BACBA8);
    ctx.r9.u64 = fable2_ui_widget_control_modified(base, ctx.r1.u32);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      NotifyWidgetControl(false, 0x82BACBD8);
    }
    ctx.r3.u64 = ctx.r29.u64;
    frame.Leave(__restgprlr_29, 128);
  }

  void NotifyWidgetControl(bool assigned, uint32_t resume) const {
    ctx.r6.u64 = assigned;
    ctx.r5.u64 = 64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    CallWidgetMethod(ctx.r31.u32, 80, resume);
  }

  void PropagateWidgetControl() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r6.u64 = 0;
    REX_STORE_U32(ctx.r1.u32 + 140, ctx.r31.u32);
    ctx.r5.u64 = 4096;
    CallWidgetMethod(ctx.r30.u32, 80, 0x82BACC20);
    const auto method = fable2_ui_widget_callback(base, ctx.r30.u32, 4, false, 116);
    ctx.r3.u64 = method.receiver;
    ctx.r9.u64 = method.table;
    ctx.r8.u64 = method.target;
    ctx.ctr.u64 = ctx.r8.u64;
    ctx.lr = 0x82BACC34;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.r4.u64 = ctx.r1.u64 + 140;
    ctx.r3.u64 += 144;
    frame.Call(FloatToIntProcess_82284810, 0x82BACC40);
    VisitWidgetControlChildren(ctx.r31.u32, true, false);
    frame.LeaveInline(112, true);
  }

  void CheckWidgetControls() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_28, 0x82BACCE8, 128);
    const uint32_t parent = ctx.r4.u32;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r6.u64;
    VisitWidgetControlChildren(parent, false, ctx.r28.u8 != 0);
    frame.Leave(__restgprlr_28, 128);
  }

  void VisitWidgetControlChildren(uint32_t parent, bool recursive, bool force) const {
    struct Call {
      const UiFlow& flow;
      std::exception_ptr failure;
    } state{*this, nullptr};
    fable2_ui_visit_control_children(
        base, parent, ctx.r1.u32, recursive, force, &state,
        [](void* opaque, ControlChildAction action, uint32_t value) -> ControlVisit {
          auto& call = *static_cast<Call*>(opaque);
          try {
            return {true, call.flow.DispatchControlChild(action, value)};
          } catch (...) {
            call.failure = std::current_exception();
            return {false, false};
          }
        });
    if (state.failure) {
      std::rethrow_exception(state.failure);
    }
  }

  bool DispatchControlChild(ControlChildAction action, uint32_t value) const {
    const fable2::ui::GuestFrame frame{ctx, base};
    switch (action) {
      case ControlChildAction::Position:
        ctx.r31.u64 = value;
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
        break;
      case ControlChildAction::CheckRecursiveFlags:
        ctx.r11.u64 = value;
        ctx.r10.u64 = value & 0x1000;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
        break;
      case ControlChildAction::Propagate:
        ctx.r4.u64 = value;
        ctx.r3.u64 = ctx.r30.u64;
        frame.Call(ProcessAndProcessAndProcess2236_82BACBE8, 0x82BACC68);
        break;
      case ControlChildAction::Test:
        ctx.r4.u64 = value;
        ctx.r3.u64 = ctx.r30.u64;
        CallWidgetMethod(ctx.r30.u32, 4, 0x82BACD20);
        ctx.r9.u64 = ctx.r3.u8;
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r11.u64 = ctx.r28.u8;
          ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        }
        return ctx.r9.u32 != 0;
      case ControlChildAction::Apply:
        ctx.r4.u64 = ctx.r1.u64 + 80;
        ctx.r3.u64 = ctx.r29.u64;
        frame.Call(FloatToIntProcess_82284810, 0x82BACD44);
        break;
    }
    return false;
  }

  void ComposeWidgetTransform() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.Enter(__savegprlr_29, 0x82BC3998, 112);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r4.u64 = Word(ctx.r31.u32, 12);
    ctx.cr6.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      CallWidgetMethod(ctx.r30.u32, 40, 0x82BC39C4);
    }
    ctx.r31.u64 = Word(ctx.r31.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_read_property(Field(ctx.r31.u32, 9), true);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = ctx.r30.u64;
        CallWidgetMethod(ctx.r30.u32, 52, 0x82BC39F4);
        const auto transform = fable2_ui_widget_transform(base, ctx.r31.u32);
        ctx.r9.u64 = transform.flags;
        ctx.r8.u64 = ctx.r9.u64 & 0x20;
        ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r7.u64 = ctx.r31.u64 + 48;
          ctx.r9.u64 = transform.axes;
          ctx.r6.u64 = ctx.r31.u64 + 36;
          ctx.r8.u64 = transform.mode;
          ctx.r5.u64 = ctx.r31.u64 + 24;
          ctx.r4.u64 = ctx.r31.u64 + 12;
          ctx.r3.u64 = ctx.r31.u64 + 60;
          frame.Call(ProcessMatrix2_8229E148, 0x82BC3A24);
        }
        ctx.r4.u64 = ctx.r31.u64 + 60;
        ctx.r3.u64 = ctx.r29.u64;
        frame.Call(ProcessMatrix_8229DBD8, 0x82BC3A30);
      }
    }
    frame.Leave(__restgprlr_29, 112);
  }

  void CallWidgetMethod(uint32_t object, uint32_t slot, uint32_t resume) const {
    const auto method = fable2_ui_widget_method(base, object, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.target;
    ctx.ctr.u64 = ctx.r10.u64;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void DispatchHandle(uint32_t callback) const {
    ctx.r10.s64 = -2093940736;
    ctx.r6.u64 = fable2_ui_handle_read(base, ctx.r3.u32, false);
    ctx.r11.u64 = ctx.r4.u64;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r11.u64;
    ctx.r9.u64 = fable2_ui_handle_callback(base, callback);
    ctx.ctr.u64 = ctx.r9.u64;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void InitializeOwnedHandle() const {
    const fable2::ui::GuestFrame frame{ctx, base};
    frame.EnterInline(96, false);
    ctx.r11.s64 = -2113273856;
    ctx.r4.u64 = 0;
    ctx.r5.s64 = ctx.r11.s64 + 11936;
    ctx.r31.u64 = ctx.r3.u64;
    frame.Call(ProcessAndVcallAndProcess33_82BBC6B8, 0x82BC303C);
    ctx.r10.s64 = -2112880640;
    ctx.r11.u64 = 1;
    ctx.r9.s64 = static_cast<int32_t>(fable2_ui_initialize_owned_handle(base, ctx.r31.u32));
    ctx.r3.u64 = ctx.r31.u64;
    frame.LeaveInline(96, false);
  }

  void AppendBinaryFloat(PPCFunc* evaluate, uint32_t second_resume,
                         uint32_t first_resume, uint32_t result_resume) const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 24, ctx.f31.u64);
    const uint32_t frame = ctx.r1.u32 - 112;
    REX_STORE_U32(frame, ctx.r1.u32);
    ctx.r1.u32 = frame;
    ctx.r4.u64 = 2;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.lr = second_resume;
    ProcessAndGetPointerAndProcess_821885C0(ctx, base);
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.fpscr.disableFlushMode();
    ctx.f31.f64 = ctx.f1.f64;
    ctx.lr = first_resume;
    ProcessAndGetPointerAndProcess_821885C0(ctx, base);
    ctx.fpscr.disableFlushMode();
    ctx.f2.f64 = ctx.f31.f64;
    ctx.lr = result_resume;
    evaluate(ctx, base);

    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_append_script_float(base, ctx.r31.u32, ctx.f1.f64);
    ctx.f0.f64 = result.value;
    ctx.r10.u64 = 3;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = result.cursor;
    ctx.r9.u64 = result.advanced;
    ctx.r1.u64 += 112;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void BindMethod(int32_t menu_base, int32_t menu_offset, int32_t descriptor_base,
                  int32_t descriptor_offset, bool binary, uint32_t save_resume,
                  uint32_t prepare_resume, uint32_t finish_resume) const {
    if (binary) {
      ctx.r12.u64 = ctx.lr;
      ctx.lr = save_resume;
      __savegprlr_29(ctx, base);
      const uint32_t frame = ctx.r1.u32 - 112;
      REX_STORE_U32(frame, ctx.r1.u32);
      ctx.r1.u32 = frame;
      ctx.r29.u64 = ctx.r4.u64;
    } else {
      EnterFrame(true);
    }
    ctx.r11.s64 = menu_base;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.s64 = ctx.r11.s64 + menu_offset;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.lr = prepare_resume;
    ProcessAndCallMethods_8223E958(ctx, base);

    const uint32_t record = ctx.r3.u32;
    if (binary) {
      ctx.r11.u64 = ctx.r3.u64;
    }
    ctx.cr6.compare<uint32_t>(record, 0, ctx.xer);
    const int64_t descriptor = static_cast<int64_t>(descriptor_base) + descriptor_offset;
    if (!ctx.cr6.eq) {
      if (binary) {
        ctx.r10.s64 = descriptor_base;
        ctx.r9.s64 = descriptor;
      } else {
        ctx.r11.s64 = descriptor_base;
        ctx.r10.s64 = descriptor;
      }
    }
    fable2_ui_bind_method_record(base, record, static_cast<uint32_t>(descriptor),
                                 ctx.r30.u32, ctx.r29.u32, binary);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.lr = finish_resume;
    ProcessAndCheckMethod_8223E820(ctx, base);
    if (binary) {
      ctx.r1.u64 += 112;
      __restgprlr_29(ctx, base);
    } else {
      LeaveFrame(true);
    }
  }

  void AppendWordResult(int32_t slot, PPCFunc* evaluate, uint32_t resume) const {
    EnterFrame(false);
    ctx.r11.s64 = -2092171264;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = Word(ctx.r11.u32, slot);
    ctx.lr = resume;
    evaluate(ctx, base);

    const auto result = fable2_ui_append_script_word(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r9.u64 = ctx.r3.u64;
    ctx.r8.u64 = 2;
    ctx.r3.u64 = 1;
    ctx.r10.u64 = result.initial_cursor;
    ctx.r11.u64 = result.cursor;
    ctx.r7.u64 = result.advanced;
    LeaveFrame(false);
  }

  void EraseTreeBranch(uint32_t nil_flag, PPCFunc* cleanup, uint32_t save_resume,
                       uint32_t right_resume, uint32_t cleanup_resume, uint32_t free_resume) const {
    const bool has_payload = cleanup != nullptr;
    if (has_payload) {
      ctx.r12.u64 = ctx.lr;
      ctx.lr = save_resume;
      __savegprlr_29(ctx, base);
      const uint32_t frame = ctx.r1.u32 - 112;
      REX_STORE_U32(frame, ctx.r1.u32);
      ctx.r1.u32 = frame;
      ctx.r30.u64 = ctx.r4.u64;
      ctx.r29.u64 = ctx.r3.u64;
    } else {
      EnterFrame(true);
      ctx.r30.u64 = ctx.r3.u64;
    }
    ctx.r31.u64 = ctx.r4.u64;
    struct Walker {
      const UiFlow& flow;
      uint32_t nil_flag;
      PPCFunc* cleanup;
      uint32_t save_resume;
      uint32_t right_resume;
      uint32_t cleanup_resume;
      uint32_t free_resume;
      std::exception_ptr failure;
    } state{*this, nil_flag, cleanup, save_resume, right_resume, cleanup_resume, free_resume, {}};

    fable2_ui_erase_tree_branch(
        base, ctx.r31.u64, nil_flag, &state,
        [](void* opaque, uint64_t node, uint8_t flag) {
          const auto& state = *static_cast<Walker*>(opaque);
          auto& ctx = state.flow.ctx;
          ctx.r11.u64 = flag;
          if (state.cleanup) {
            ctx.r30.u64 = node;
          }
          ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        },
        [](void* opaque, uint32_t right) -> bool {
          auto& state = *static_cast<Walker*>(opaque);
          auto& ctx = state.flow.ctx;
          ctx.r3.u64 = state.cleanup ? ctx.r29.u64 : ctx.r30.u64;
          ctx.r4.u64 = right;
          ctx.lr = state.right_resume;
          try {
            state.flow.EraseTreeBranch(state.nil_flag, state.cleanup, state.save_resume,
                                       state.right_resume, state.cleanup_resume, state.free_resume);
            return true;
          } catch (...) {
            state.failure = std::current_exception();
            return false;
          }
        },
        [](void* opaque, uint64_t node, uint32_t left) -> bool {
          auto& state = *static_cast<Walker*>(opaque);
          auto& ctx = state.flow.ctx;
          ctx.r31.u64 = left;
          try {
            if (state.cleanup) {
              ctx.r3.u64 = node + 16;
              ctx.lr = state.cleanup_resume;
              state.cleanup(ctx, state.flow.base);
            }
            ctx.r3.u64 = node;
            ctx.lr = state.free_resume;
            Free_Thunk_824FE010(ctx, state.flow.base);
            return true;
          } catch (...) {
            state.failure = std::current_exception();
            return false;
          }
        });
    if (state.failure) {
      std::rethrow_exception(state.failure);
    }
    if (has_payload) {
      ctx.r1.u64 += 112;
      __restgprlr_29(ctx, base);
    } else {
      LeaveFrame(true);
    }
  }

  void ClearTree(PPCFunc* clear, uint32_t resume) const {
    EnterFrame(false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = Word(ctx.r31.u32, 4);
    ctx.r4.u64 = Word(ctx.r11.u32, 4);
    ctx.lr = resume;
    clear(ctx, base);

    const auto links = fable2_ui_reset_tree(base, ctx.r31.u32);
    ctx.r9.u64 = links.previous;
    ctx.r10.u64 = 0;
    ctx.r8.u64 = links.next;
    ctx.r7.u64 = links.root;
    LeaveFrame(false);
  }

  void RenderTextFrame() const {
    ctx.r12.u64 = ctx.lr;
    ctx.lr = 0x82190768;
    __savegprlr_26(ctx, base);
    const uint32_t frame = ctx.r1.u32 - 144;
    REX_STORE_U32(frame, ctx.r1.u32);
    ctx.r1.u32 = frame;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r30.u64 + 56;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.lr = 0x82190784;
    CriticalSection_EnterOrTry_82200688(ctx, base);

    ctx.r11.u64 = fable2_ui_read_property(Field(ctx.r30.u32, 24), true);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = Word(ctx.r30.u32, 4);
      ctx.r10.u64 = Word(ctx.r30.u32, 20);
      ctx.r11.u64 = Word(ctx.r11.u32);
      ctx.r9.u64 = fable2_ui_render_queue_pending(base, ctx.r11.u32);
      ctx.r26.u64 = fable2_ui_text_batch_size(ctx.r9.u32, ctx.r10.u32);
      ctx.lr = 0x821907A8;
      GetCurrentTimeMillis_821882B0(ctx, base);
      ctx.r29.u64 = ctx.r3.u64;
      ctx.r27.u64 = 0;
      ctx.cr6.compare<int32_t>(ctx.r26.s32, 0, ctx.xer);
      bool more = ctx.cr6.gt;
      while (more) {
        ctx.r11.u64 = Word(Word(ctx.r30.u32, 4));
        ctx.r10.u64 = ctx.r11.u64 + 272;
        ctx.r11.u64 = Word(ctx.r11.u32, 264);
        ctx.r31.u64 = ctx.r11.u64 + ctx.r10.u64;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r10.u64 = Word(ctx.r31.u32);
        ctx.r9.u64 = Word(ctx.r10.u32, 8);
        ctx.ctr.u64 = ctx.r9.u64;
        ctx.lr = 0x821907E0;
        REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
        ctx.r8.u64 = Word(ctx.r31.u32);
        ctx.r4.u64 = 0;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r7.u64 = Word(ctx.r8.u32);
        ctx.ctr.u64 = ctx.r7.u64;
        ctx.lr = 0x821907F8;
        REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
        ctx.r4.u64 = Word(ctx.r30.u32, 20);
        ctx.r3.u64 = Word(ctx.r30.u32, 4);
        ctx.lr = 0x82190804;
        ProcessAndProcessAndProcess966_82C03D10(ctx, base);
        ctx.lr = 0x82190808;
        GetCurrentTimeMillis_821882B0(ctx, base);
        const auto result = fable2_ui_text_frame_step(
            ctx.r29.u64, ctx.r3.u64, ctx.r28.u32, ctx.r27.u64, ctx.r26.u32);
        ctx.r6.u64 = result.elapsed;
        ctx.r27.u64 = result.completed;
        if (result.timeout) {
          ctx.cr6.compare<uint32_t>(ctx.r6.u32, ctx.r28.u32, ctx.xer);
        } else {
          ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r26.s32, ctx.xer);
        }
        more = result.more;
      }
    }

    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.lr = 0x82190828;
    ProcessAndLeaveCritical_821C3628(ctx, base);
    ctx.r1.u64 += 144;
    __restgprlr_26(ctx, base);
  }

  void CallChild(uint32_t link, uint32_t slot, bool receiver_in_r3) const {
    const auto callback = fable2_ui_widget_callback(base, ctx.r3.u32, link, false, slot);
    if (receiver_in_r3) {
      ctx.r3.u64 = callback.receiver;
    } else {
      ctx.r11.u64 = callback.receiver;
    }
    if (!PrepareCallback(callback)) {
      return;
    }
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void CallNestedChild(uint32_t slot) const {
    const auto callback = fable2_ui_widget_callback(base, ctx.r3.u32, 4, true, slot);
    ctx.r11.u64 = callback.owner;
    ctx.r10.u64 = callback.receiver;
    if (!PrepareCallback(callback)) {
      return;
    }
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void CallEnabledWidget(uint32_t slot) const {
    const auto callback = fable2_ui_widget_method(base, ctx.r3.u32, slot);
    const auto original_r3 = ctx.r3.u64;
    if (!PrepareCallback(callback)) {
      return;
    }
    ctx.r3.u64 = original_r3;
    ctx.r4.u64 = 1;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  bool PrepareCallback(const WidgetCallback& callback) const {
    ctx.cr6.compare<uint32_t>(callback.receiver, 0, ctx.xer);
    if (ctx.cr6.eq) {
      return false;
    }
    ctx.r3.u64 = callback.receiver;
    ctx.r11.u64 = callback.table;
    ctx.r10.u64 = callback.target;
    ctx.ctr.u64 = callback.target;
    return true;
  }

  void CallTextHandler() const {
    ctx.r11.u64 = Word(ctx.r3.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.ctr.u64 = ctx.r11.u64;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    }
  }

  void QueueRingRecord(bool locked, uint32_t resume) const {
    const fable2::ui::GuestFrame frame{ctx, base};
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    frame.Frame(112);
    const auto scratch = fable2_ui_prepare_ring_record(
        base, ctx.r1.u32, ctx.r5.u32, ctx.r4.u32, ctx.r6.u32, ctx.r7.u32, ctx.r8.u8,
        ctx.r9.u8, locked);
    ctx.r10.u64 = locked ? scratch.flags : ctx.r1.u64 + 88;
    ctx.r11.u64 = scratch.word;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    ctx.r3.u64 += 324;
    frame.Call(ProcessAndProcessAndProcess335_82BAA1D0, resume);
    ctx.r9.u64 = fable2_ui_copy_ring_record(base, ctx.r3.u32, ctx.r1.u32);
    ctx.r10.u64 = ctx.r3.u64 + 20;
    ctx.r11.u64 = ctx.r1.u64 + 100;
    ctx.ctr.u64 = 0;
    ctx.r1.u64 += 112;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void TakeRingRecord() const {
    ctx.r11.u64 = ctx.r3.u64;
    const auto record = fable2_ui_take_ring_record(base, ctx.r3.u32);
    ctx.r3.u64 = record.address;
    ctx.r9.u64 = record.cursor;
    ctx.r8.u64 = record.read_cursor;
    ctx.r10.u64 = record.count_before;
    ctx.r7.u64 = record.position_difference;
    ctx.r6.u64 = record.count_before + 1;
    ctx.r5.u64 = std::countl_zero(ctx.r7.u32);
    ctx.r4.u64 = ctx.r7.u32 == 0;
    ctx.cr6.compare<int32_t>(record.comparison_cursor, record.limit, ctx.xer);
  }

  void AdvanceRanges(bool consume) const {
    ctx.cr6.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    if (consume) {
      const auto result = fable2_ui_consume_ranges(base, ctx.r3.u32, ctx.r4.u64);
      ctx.r5.u64 = result.first_small;
      ctx.r6.u64 = result.remaining_small;
      ctx.r7.u64 = result.remaining_large;
      ctx.r10.u64 = result.final_remaining_before;
      ctx.r11.u64 = result.final_start_before;
      ctx.r9.u64 = result.final_start;
      ctx.r8.u64 = result.final_remaining;
    } else {
      const auto result = fable2_ui_advance_ranges(base, ctx.r3.u32, ctx.r4.u64);
      ctx.cr6.compare<int32_t>(result.prior_limit, result.end, ctx.xer);
      ctx.r11.u64 = result.limit;
      ctx.r10.u64 = result.prior_limit;
      ctx.r9.u64 = result.start;
      ctx.r8.u64 = ctx.r3.u64 + 48;
    }
  }

  void ResizeBuffer() const {
    ctx.cr6.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
    const auto result = fable2_ui_resize_buffer(base, ctx.r3.u32, ctx.r4.s32);
    if (ctx.cr6.lt) {
      ctx.r10.u64 = result.cursor;
      ctx.r11.u64 = result.target_or_step;
      return;
    }
    ctx.r10.u64 = result.segment_base;
    ctx.r11.u64 = result.cursor;
    if (result.wrote_entries) {
      ctx.r9.u64 = 0;
      ctx.r8.u64 = result.latest_step;
      ctx.r7.u64 = ctx.r8.u32;
      ctx.r6.u64 = result.latest_target;
      ctx.cr6.compare<uint32_t>(ctx.r7.u32, ctx.r6.u32, ctx.xer);
    } else {
      ctx.r9.u64 = result.initial_cursor;
      ctx.r8.u64 = result.target_or_step;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
    }
  }

  void LayoutSlotAddress() const {
    const auto slot = fable2_ui_layout_slot(base, ctx.r3.u32);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r3.u64 = 0;
    switch (slot.stage) {
      case 0:
        ctx.r10.u64 = slot.tested;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
        break;
      case 1:
        ctx.r10.u64 = slot.tested;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, -1, ctx.xer);
        break;
      case 2:
        ctx.r10.u64 = slot.tested;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
        break;
      case 3:
        ctx.r10.u64 = slot.flags;
        if (slot.tested != 0) {
          ctx.r3.u64 = ctx.r11.u64 + 324;
        }
        ctx.r11.u64 = slot.tested;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        break;
    }
  }

  void CounterStatusValue() const {
    const auto status = fable2_ui_counter_status(base, ctx.r3.u32);
    ctx.r11.u64 = status.limit;
    ctx.r3.u64 = status.active;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      return;
    }
    ctx.r10.u64 = status.count;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (status.compared_owner) {
      ctx.r9.u64 = status.owner;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.eq) {
        return;
      }
    }
    ctx.r11.u64 = std::countl_zero(ctx.r10.u32);
    ctx.r10.u64 = std::countl_zero(ctx.r11.u32);
    ctx.r9.u64 = ctx.r10.u32 >> 5;
  }

  void ReadMenuSlot() const {
    constexpr int64_t kSentinel = -2113339392 + 1876;
    const auto slot = fable2_ui_menu_slot(
        base, ctx.r3.u32, ctx.r4.u32, static_cast<uint32_t>(kSentinel));
    ctx.r11.u64 = 0;
    ctx.r10.u64 = slot.cursor;
    if (slot.stage == 0) {
      ctx.cr6.compare<uint32_t>(slot.position, slot.cursor, ctx.xer);
      return;
    }
    ctx.r9.s64 = kSentinel;
    if (slot.stage == 1) {
      ctx.cr6.compare<uint32_t>(slot.position, ctx.r9.u32, ctx.xer);
      return;
    }
    ctx.r8.u64 = slot.tag;
    if (slot.stage == 2) {
      ctx.cr6.compare<int32_t>(ctx.r8.s32, 8, ctx.xer);
      return;
    }
    ctx.r8.u64 = 1;
    ctx.r11.u64 = slot.position;
    ctx.r10.u64 = slot.result_tag;
    ctx.r3.u64 = slot.value;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 8, ctx.xer);
  }

  void InitializeTextRecord() const {
    ctx.r11.u64 = 0;
    ctx.r10.s64 = -2113863680;
    ctx.r9.s64 = ctx.r10.s64 - 21928;
    ctx.r8.s64 = ctx.r10.s64 - 22044;
    ctx.r7.s64 = -1;
    ctx.r6.u64 = 1;
    fable2_ui_init_text_record(base, ctx.r3.u32, ctx.r9.u32, ctx.r8.u32);
  }

  void EmitGlyph() const {
    ctx.r11.u64 = ctx.r4.u64 - Word(ctx.r3.u32);
    ctx.r10.u64 = Word(ctx.r3.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    ctx.fpscr.disableFlushMode();
    if (ctx.cr6.lt) {
      const float from = std::bit_cast<float>(Word(ctx.r3.u32, 8));
      const float to = std::bit_cast<float>(Word(ctx.r3.u32, 12));
      ctx.r9.u64 = ctx.r11.u32;
      ctx.f13.f64 = fable2_ui_expand_float(std::bit_cast<uint32_t>(to));
      REX_STORE_U64(ctx.r1.u32 - 16, ctx.r10.u64);
      ctx.f12.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
      REX_STORE_U64(ctx.r1.u32 - 16, ctx.r9.u64);
      ctx.f11.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
      const auto result = fable2_ui_glyph_interpolate(
          from, to, ctx.f12.u32, ctx.f11.u32);
      ctx.f9.f64 = result.span_wide;
      ctx.f10.f64 = result.elapsed_wide;
      ctx.f6.f64 = result.span;
      ctx.f7.f64 = result.delta;
      ctx.f8.f64 = result.elapsed;
      ctx.f5.f64 = result.progress;
      StoreWord(ctx.r3.u32, 8, std::bit_cast<uint32_t>(result.position));
    } else {
      StoreWord(ctx.r3.u32, 8, Word(ctx.r3.u32, 12));
    }
    StoreWord(ctx.r3.u32, 4, ctx.r6.u32);
    const uint32_t destination = Word(ctx.r5.u32);
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    StoreWord(ctx.r3.u32, 12, destination);
    if (ctx.cr6.eq) {
      const uint32_t repeated = Word(ctx.r5.u32);
      ctx.f0.f64 = fable2_ui_expand_float(repeated);
      StoreWord(ctx.r3.u32, 8, repeated);
    } else {
      ctx.f0.f64 = fable2_ui_expand_float(destination);
    }
    StoreWord(ctx.r3.u32, 0, ctx.r4.u32);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)                \
  DECLARE_REX_FUNC(symbol);                                      \
  extern "C" REX_FUNC(symbol) {                                 \
    if (fable2::functrace::enabled()) {                          \
      __imp__##symbol(ctx, base);                                \
      return;                                                   \
    }                                                           \
    UiFlow{ctx, base}.operation(__VA_ARGS__);                    \
  }
#define UI_CALLEE(symbol, kind, index)
#define UI_HOOK(address, symbol, replacement)
#include "RustUiFlow.inc"
#undef UI_HOOK
#undef UI_CALLEE
#undef UI_ENTRY

extern "C" REX_FUNC(fable2_rust_emit_glyph_quad) {
  if (fable2::functrace::enabled()) {
    __imp__UIFont_EmitGlyphQuad(ctx, base);
    return;
  }
  UiFlow{ctx, base}.EmitGlyph();
}

extern "C" REX_FUNC(fable2_rust_dispatch_text_item) {
  if (fable2::functrace::enabled()) {
    __imp__UITextItem_Dispatch(ctx, base);
    return;
  }
  UiFlow{ctx, base}.CallTextHandler();
}

extern "C" REX_FUNC(fable2_rust_render_text_frame) {
  if (fable2::functrace::enabled()) {
    __imp__UIText_FrameRenderIter(ctx, base);
    return;
  }
  UiFlow{ctx, base}.RenderTextFrame();
}

#endif
