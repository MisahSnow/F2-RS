#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"

DECLARE_REX_FUNC(CreateDescriptorNode_82BCC598);
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiScriptFrame.h"

#include <bit>
#include <exception>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiScriptTables.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(ProcessApply_8227B7E0);
DECLARE_REX_FUNC(ProcessDispatchLoop_8229A518);
DECLARE_REX_FUNC(sub_82CAB770);
DECLARE_REX_FUNC(sub_83000F30);
DECLARE_REX_FUNC(ProcessAndDispatchAndProcess5_82BCCD58);
DECLARE_REX_FUNC(ProcessValidate_82BC8DD0);
DECLARE_REX_FUNC(ProcessAndComputeAndProcess26_82BC8CB8);
DECLARE_REX_FUNC(ProcessAndComputeAndDispatch_82BC7950);
DECLARE_REX_FUNC(FindChar_82CA3980);
DECLARE_REX_FUNC(sub_82BC82E0);
DECLARE_REX_FUNC(ProcessAdjustPosition_82BCA340);
DECLARE_REX_FUNC(GetGlobalValue_82CB7D90);
DECLARE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60);
DECLARE_REX_FUNC(sub_82BC8870);
DECLARE_REX_FUNC(ProcessAndDispatchElements2_822CE098);
DECLARE_REX_FUNC(ProcessAndClearTypeFlag_82BCB300);
DECLARE_REX_FUNC(ProcessAndDispatchState_82BCB7E8);
DECLARE_REX_FUNC(ProcessStructure_Recursive_82BCB610);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess158_82BCCB88);
DECLARE_REX_FUNC(ComputeHash_8227BA30);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess96_82BC8490);
DECLARE_REX_FUNC(sub_82BC9860);
DECLARE_REX_FUNC(__savegprlr_21);
DECLARE_REX_FUNC(__restgprlr_21);
DECLARE_REX_FUNC(__savegprlr_22);
DECLARE_REX_FUNC(__restgprlr_22);
DECLARE_REX_FUNC(sub_82BC6AF8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess153_82BC6980);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess156_82BC9788);
DECLARE_REX_FUNC(sub_82CA8FB8);
DECLARE_REX_FUNC(ProcessAndDispatchIndexedValue_822A5E98);
DECLARE_REX_FUNC(GetIndexedPointer_82BC5448);
DECLARE_REX_FUNC(SwitchDispatch_82BC8260);
DECLARE_REX_FUNC(StateDispatch_82BCA7D8);
DECLARE_REX_FUNC(sub_82BD9A98);
DECLARE_REX_FUNC(ProcessAndCheckAndProcess2_822C06C0);
DECLARE_REX_FUNC(sub_82BC5510);
DECLARE_REX_FUNC(sub_82BC67F0);
DECLARE_REX_FUNC(ProcessLoopDispatch_8227B8B8);
DECLARE_REX_FUNC(DispatchValue_821CF230);
DECLARE_REX_FUNC(ProcessAndRemoveFirstElement_82BC5630);
DECLARE_REX_FUNC(ProcessAndLookupIndexedPointer_82BC5D40);
DECLARE_REX_FUNC(sub_82BC5DD0);
DECLARE_REX_FUNC(ComputeStringHash_82BC5EB0);
DECLARE_REX_FUNC(sub_82BCFC68);
DECLARE_REX_FUNC(ProcessAndReadOrResolveValue_82BC6F00);
DECLARE_REX_FUNC(ProcessAndIterateAndProcess_82A2B3C0);
DECLARE_REX_FUNC(sub_82BC6DD8);
DECLARE_REX_FUNC(GrowAndZeroBuffer_82BC55B8);
DECLARE_REX_FUNC(sub_82BC6680);
DECLARE_REX_FUNC(sub_82BC6718);
DECLARE_REX_FUNC(ProcessAndShiftAndCopy_82BC5690);
DECLARE_REX_FUNC(ProcessAndCheckAndProcess3_82BCBD48);
DECLARE_REX_FUNC(ProcessAndReadConvertedValue_82BC59D0);
DECLARE_REX_FUNC(ProcessAndAppendNode_82BC5CD8);
DECLARE_REX_FUNC(IncrementAndCheckThreshold_8219EE00);
DECLARE_REX_FUNC(GetGlobalPtr3_82240578);
DECLARE_REX_FUNC(ProcessAndGuardedDispatch_822C05F8);
DECLARE_REX_FUNC(ProcessAndCountAndProcess_82BC7060);
DECLARE_REX_FUNC(ProcessAndHashString2_821E1408);
DECLARE_REX_FUNC(sub_82BC5870);
DECLARE_REX_FUNC(sub_82BC6490);
DECLARE_REX_FUNC(sub_82BC58D0);
DECLARE_REX_FUNC(sub_82BC5A30);
DECLARE_REX_FUNC(sub_82BC6D80);
DECLARE_REX_FUNC(ProcessAndCheckAndProcess_82BC6E30);
DECLARE_REX_FUNC(GetTypedField_822AF338);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1765_8223F888);
DECLARE_REX_FUNC(sub_82BCD638);
DECLARE_REX_FUNC(DispatchAndAdjustPos_8227BB58);
DECLARE_REX_FUNC(ProcessConversion_82BC9D70);
DECLARE_REX_FUNC(ProcessNodeList_82BCB2A0);
DECLARE_REX_FUNC(StateDispatch_82BCB0A8);
DECLARE_REX_FUNC(sub_82BCB6E0);
DECLARE_REX_FUNC(sub_82CA9798);
DECLARE_REX_FUNC(ComputeWrapped_8222C3E8);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess504_821FE378);
DECLARE_REX_FUNC(__savegprlr_19);
DECLARE_REX_FUNC(__savegprlr_20);
DECLARE_REX_FUNC(__restgprlr_20);
DECLARE_REX_FUNC(__restgprlr_19);
DECLARE_REX_FUNC(sub_82BD5590);
DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_16);
DECLARE_REX_FUNC(__restgprlr_16);
DECLARE_REX_FUNC(ProcessAndHashAndLookup_82BCDBA8);
DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(sub_82BC9708);
DECLARE_REX_FUNC(sub_82BC9640);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);

DECLARE_REX_FUNC(ProcessAndConstructAndDispatch_82BC6130);
DECLARE_REX_FUNC(ProcessAndDispatchAndProcess27_82BC62B8);



DECLARE_REX_FUNC(ProcessAndDispatchAndProcess7_82BE1720);

DECLARE_REX_FUNC(ProcessAndComputeAndProcess10_82BDE878);

DECLARE_REX_FUNC(sub_82BDE5B0);

DECLARE_REX_FUNC(ProcessAndDispatchAndProcess10_82BE2368);

DECLARE_REX_FUNC(sub_82BDEE48);

DECLARE_REX_FUNC(sub_82BE1DD0);

DECLARE_REX_FUNC(ProcessAndProcessAndProcess97_82BCBF50);

namespace {

constexpr int64_t kScriptConstants = -2113339392;
constexpr int64_t kNoValue = kScriptConstants + 1876;
constexpr int64_t kEmptyNode = kScriptConstants + 1788;
constexpr int64_t kHashJumpTable = -2101542912 - 25776;
constexpr int64_t kNumberHashBias = -2113273856 - 27456;
constexpr int64_t kScriptTypeNames = kScriptConstants + 1744;
constexpr int64_t kScriptErrors = -2112946176;
constexpr int64_t kScriptHookCallback = -2101542912 + 1448;

constexpr int64_t kPackedReadWidthTable = -2101477376 - 12200;

struct PackedRecordClear { uint64_t last, span; };
enum class ScriptExpressionSuffix : uint32_t { End, Call, Field, Index, Method };
struct ScriptCallInstruction {
  uint64_t arguments;
  uint32_t base_register, argument_field, instruction;
};
struct ScriptCallResult {
  uint32_t function, next_instruction, displacement;
  uint64_t line_slot;
};
struct ScriptParameterExtent {
  uint32_t vararg, active;
  uint64_t parameters;
  uint32_t function, maximum;
  uint64_t required;
};
struct ScriptReceiverLocal {
  uint32_t compiler;
  uint64_t incremented;
  uint32_t locals, table, slot, index, offset;
  uint64_t target;
};
struct ScriptOptionMatch {
  uint64_t index, option, input_cursor, difference;
  uint8_t input_byte;
  bool compared, found;
};


struct PackedReadOrder { uint64_t index; uint32_t order, jump; };
struct PackedReadSwap { uint64_t cursor; uint8_t last[8]; };
struct PackedReadError { uint32_t owner, status; uint64_t message, detail; };
struct PackedReadCount { uint32_t count; uint64_t remaining; uint32_t owner, limit; };

struct ScriptParserLocation { uint32_t owner; uint64_t next; };
struct ScriptLocationRecord { uint64_t position, offset; uint32_t displacement; };

struct ScriptPackedReservation { uint64_t minimum, successor; uint32_t capacity, pointer; };
struct ScriptPackedHeader { uint64_t source; int64_t indicator; uint8_t prefix; };

struct ScriptPackedStream { uint32_t available, cursor; };
struct ScriptStreamChunk { uint32_t source, first, available; uint64_t bytes; };
struct ScriptStreamAdvance { uint64_t remaining, destination, cursor, left; uint32_t available; };

struct ScriptHeaderCheck { uint64_t expected, input; int32_t difference; uint32_t last_input, marker; };

struct ScriptStreamCallback { uint32_t context, user_data, function; };
struct ScriptStreamRefill { uint64_t remaining, cursor; uint32_t byte; };

struct ScriptParserCounts { uint64_t count, auxiliary; };
struct ScriptParserDepth { uint32_t owner, next, active, depth; };
struct ScriptParserOperands { uint32_t left, right, state; };

struct ScriptParserShift { uint32_t position, token, payload; };
struct ScriptScopeExit {
  uint32_t block, compiler, count, limit, restored, location;
  uint64_t argument, displacement, index, entry;
};
struct ScriptScopeInstruction { uint32_t enabled, slot, context, line, encoded; };
struct ScriptScopeExitState { uint32_t depth, previous, argument; };
struct ScriptScopeEntry { uint32_t previous, position; };
struct ScriptScopeStack { uint64_t slot; uint32_t current, limit; uint64_t free; };
struct ScriptScopeGrowth { uint32_t current; uint64_t size; };

struct ScriptParserCharacter { uint32_t offset, category, owner, printable; };
struct ScriptParserKeyword { uint64_t index; uint32_t offset, name; };
struct ScriptParserCurrentName { uint32_t descriptor, name; };
struct ScriptParserLimit { uint32_t owner, parser, source_line; };

struct ScriptDiagnosticBuffer { uint32_t descriptor, capacity; uint64_t needed; };
struct ScriptDiagnosticGrowth { uint32_t capacity, owner, resized, pointer; uint64_t needed; };
struct ScriptDiagnosticByte { uint32_t index, pointer; uint64_t next; };

struct ScriptLocationCapacity { uint32_t scope, source; uint64_t field; int64_t count; uint32_t capacity; };
struct ScriptLocationKey { int64_t count; uint32_t table, doubled; uint64_t triple; uint32_t slot, flags; };
struct ScriptLocationBarrier { uint32_t flags, state, global, phase, mixed; uint64_t cleared; };
struct ScriptLocationIndex { uint32_t previous; int64_t sign_extended, next; };
struct ScriptOperandPlan { uint32_t kind; uint64_t slots; uint32_t scope; };
struct ScriptOperandReservation { uint32_t compiler, current; uint64_t proposed; uint32_t maximum; };

struct ScriptChunkAllocation { uint32_t global, descriptor, previous_size, previous_bytes, user_data, allocator; };
struct ScriptChunkInput {
  uint64_t usage;
  uint32_t bytes_descriptor, size_descriptor, stream, count;
  uint64_t remaining;
};
struct ScriptChunkByte { uint32_t stream, cursor; uint64_t next; uint32_t byte; };
struct ScriptBoundedCapacity { int64_t half, threshold; uint32_t capacity, doubled; bool carry; };
struct ScriptAllocationLimit { uint64_t next; uint32_t limit; };
struct ScriptAllocationBytes { uint32_t previous_count; int64_t previous, requested; };

struct ScriptAssignmentInstruction {
  uint32_t key, source, target, line;
  uint64_t operands;
  uint32_t shifted;
  uint64_t combined;
  uint32_t encoded;
};

struct ScriptLocalSearch { int64_t index; uint64_t slot; uint32_t depth, names, triple, offset, name; };
struct ScriptCaptureSearch {
  uint32_t source, count, capacity, kind, index, compared_index, compared_value, compared_slot;
  uint64_t key;
  bool found, compared_binding;
};
struct ScriptClearedWordSlots {
  uint64_t end, offset;
  uint32_t capacity, array;
  bool cleared;
};
struct ScriptChildPrototypeCapacity { uint64_t next; uint32_t outer, owner, capacity; };
struct ScriptChildPrototype {
  uint64_t next;
  uint32_t array, previous, offset, child, flags;
};
struct ScriptClosureInstruction { int64_t position; uint32_t context, line, encoded; };
struct ScriptClosureCapture {
  int64_t kind_delta;
  uint32_t index, context, line, index_bits, leading_bits, opcode;
};
struct ScriptClosedLocals { uint32_t depth, names, doubled, line, slot, index_offset; };
struct ScriptPrototypeResize { int64_t count; uint32_t raw, found, limit; };
struct ScriptPrototypeAllocation { uint32_t capacity, array, old_bytes, new_bytes; };
struct ScriptRestoredCompilerScope { int64_t top; uint32_t previous, token; };
struct ScriptTableConstructorSize { uint32_t encoded, mantissa, code, offset, instruction, field; };
struct ScriptCaptureKey { uint32_t count, array, offset, flags; };
struct ScriptCaptureRecord {
  uint64_t pair;
  uint32_t kind, value, second, index, offset;
};
struct ScriptScannerByte { int64_t next; uint32_t available, stream, cursor, byte; };
struct ScriptScannerRewrite { uint32_t buffer, count, previous, separator, last; };
struct ScriptScannerClassification { uint32_t category, offset; };
enum class ScriptLongStringCharacter : uint32_t { Body, Newline, Opening, Closing, End };
struct ScriptLongStringToken { uint64_t jump_index; uint32_t character; ScriptLongStringCharacter kind; };
struct ScriptLongStringSlice { uint64_t start, length; uint32_t end; };
enum class ScriptQuotedEscape : uint32_t { Literal, Line, DecimalOrLiteral, End };
struct ScriptQuotedCharacter { uint32_t byte; ScriptQuotedEscape action; };
struct ScriptQuotedDigit { uint64_t times_five, combined, value; };
struct ScriptQuotedSlice { int64_t length; uint32_t buffer, count; };
enum class ScriptLexerAction : uint32_t { Ordinary, Line, Minus, LongString, Operator, QuotedString, Dot, End };
struct ScriptLexerToken {
  uint64_t jump_index;
  ScriptLexerAction action;
  uint32_t single, double_token, operator_index;
};
struct ScriptIdentifierToken { uint32_t keyword, token; };
struct ScriptLibraryArgument { uint64_t slot; uint32_t top, tag; };
struct ScriptLibraryStack {
  uint64_t initial_limit, final_limit, next;
  uint32_t top;
  bool padded;
};
struct ScriptLibraryBoolean { uint64_t top; uint32_t slot, leading, boolean; };
struct ScriptLibraryMove { uint64_t from, next; uint32_t to, value, tag; };
struct ScriptDebugFrame { uint64_t address; uint32_t table, doubled, offset; };
struct ScriptDebugLocalValue { uint64_t limit, slot, next; uint32_t top, value, tag; };
struct ScriptDebugClosure { uint32_t first, top, slot, tag, closure, native_closure; };
struct ScriptDebugInfoField { int64_t key; uint64_t value; };
struct ScriptDebugRegistryKey { uint64_t top; uint32_t global, registry; };
struct ScriptDebugHookRecord { uint64_t next; uint32_t slot, registry, payload, tag; };
struct ScriptDebugHookEvent { uint32_t event, offset, name; };
struct ScriptDebugHookLine { int32_t line; uint32_t slot, raw; };
struct ScriptDebugTablePair { uint64_t next; uint32_t payload, tag; };
struct ScriptDebugThreadReference { uint64_t next; uint32_t slot; };
struct ScriptDebugHookCount { uint64_t next, before; int32_t count; uint32_t slot, raw; };
struct ScriptDebugConsoleComparison { uint64_t input, command; int64_t difference; uint32_t last; };
struct ScriptDebugConsoleCall { int64_t function; uint32_t base; uint64_t displacement; };
struct ScriptLibraryPush { uint64_t next; uint32_t top, value, tag; };
struct ScriptLibraryNumericResult { uint64_t next; uint32_t slot; };
struct ScriptLibraryIteratorCapture { uint32_t closure, captures; };
struct ScriptLibraryFrameLimit { uint32_t previous, frame; uint64_t required; };
struct ScriptLibraryArrayNext { uint64_t negated_tag, nonempty; };
struct ScriptLibraryArrayRange { uint64_t delta, count; bool carry; };
struct ScriptLibraryNumberSuffix { uint32_t string, byte, offset, category; };
struct ScriptTracebackLevel { uint64_t difference; uint32_t leading, depth; };
enum class ScriptTracebackFrameKind : uint32_t { Named, MainChunk, Native, Lua };
struct ScriptTracebackFrame {
  uint32_t text, character, name, definition_line;
  ScriptTracebackFrameKind kind;
};
struct ScriptCaptureBlock { uint32_t block, first, depth; };

struct HashBucket {
  uint64_t node, mask, product;
  uint32_t quotient, divisor, end_offset, four_times_index, index, nodes, hash, jump;
  double number, bias, biased_number;
  uint32_t tag;
};
struct ScriptInteger { double number; int64_t integer; };
struct ArrayIndex { ScriptInteger integer; double rounded; uint32_t length; uint8_t stage; };
struct ArrayBoundaryResult { uint32_t last_occupied, upper, array; uint64_t inspected; uint32_t tag; uint8_t stage; };
struct TableProbe { uint32_t tag; bool completed; };
struct TableBoundary { uint64_t lower, upper; uint8_t stage; };
struct FreeNode { uint64_t cursor; uint32_t compared, node_base; bool reload_base; uint8_t stage; };
struct NodeMove { uint64_t predecessor; uint32_t scratch; bool moved; };
struct NodeIdentity {
  uint32_t tag, other_tag, stored, requested, next;
  bool checked_tag, checked_payload, matched;
};
struct NodeIndex { uint32_t length, index; uint64_t distance; };
struct ScriptValue { uint32_t payload, kind; };
struct WriteBarrier {
  uint32_t source, source_mark, target, target_mark, global_state, previous, recolor,
      cleared_mark, collector_phase, tag;
  uint8_t stage;
};
struct AssignedKey { ScriptValue key; WriteBarrier barrier; };
struct Metamethod { uint32_t table, type_table, type_offset, registry, key_offset, key; bool object_table; };
struct MissingMetamethod { uint32_t tag, previous, mask; };
struct ScriptTableArrayResize { uint64_t last, offset; uint32_t previous; };
struct ScriptHashExponent { int32_t exponent, bias; };
struct ScriptTableHashHeader { uint64_t words, end; uint32_t bytes, nodes; };
struct ScriptTableCreation { uint32_t globals, mark; };
struct ScriptArrayOccupancy { uint64_t next_index, next_tag, occupied; uint32_t last_tag; };
struct ScriptOpenUpvalueColor { uint32_t white, mark; };
struct ScriptOpenUpvalueLink { uint32_t previous, next, previous_after, next_after; };
struct ScriptClosedUpvalueValue { uint32_t previous, next, source, value, tag, globals, mark; };
struct ScriptPrototypeArray { uint32_t count, bytes, buffer; };
struct ScriptFixedArguments { uint64_t source_end, next; uint32_t payload, tag; };
struct ScriptCallMethod { uint64_t next, position; uint32_t stack, payload, tag; };
struct ScriptActiveCallFrame { uint64_t delta; uint32_t active, frames, index; };
struct ScriptRootUpvalue { uint64_t allocated; uint32_t globals, previous, mark; };
struct ScriptPrototypeCreation { uint64_t allocated; uint32_t globals, previous, mark; };
struct ScriptFrameRelocation { uint64_t delta, words; uint32_t index; };
struct ScriptDebugEvent {
  uint64_t top_delta, limit_delta, frame_delta;
  uint32_t frame, stack, top, frame_limit, frames, frame_index;
};
struct ScriptDebugEventLimit { uint64_t frame_limit; uint32_t frame, top; };
struct ScriptDebugEventRestored { uint64_t limit_delta, top_delta; uint32_t frame, stack; };
struct ScriptInternRebucket { uint32_t old_table, old_count, last_offset; bool moved; };
struct ScriptInternHeader { uint32_t globals, mark; };
struct ScriptInternInsertion {
  uint64_t mask, bucket, count;
  uint32_t globals, buckets, capacity;
};
struct ScriptGcWeakTable { uint32_t previous_table, previous_mark, mark; };
struct ScriptGcFinalizerLink { uint32_t next, bytes, previous_tail, previous_head; };
struct ScriptGcFinalizerColor { uint32_t previous, merged, final_mark; };
struct ScriptGcSweepStart { uint32_t allocated, white; };
struct ScriptGcStringBucket { uint64_t next; uint32_t storage, allocated, offset; };
struct ScriptGcSweepCost { uint64_t delta, total; };
struct ScriptGcThreadExtent {
  uint64_t frame;
  uint32_t top, frame_end, live_limit, last_limit;
  bool walked_frames;
};
struct MetatableUpdate { uint32_t table, tag, value_tag, target, global_state, offset; WriteBarrier barrier; };
struct Collector { uint32_t global_state, current, threshold; };
struct ScriptString { uint32_t object, length; uint64_t data; };
struct ScriptTypeName { uint64_t name; uint32_t offset; bool missing; };
struct ScriptNameRecord { uint64_t difference, length, start; uint32_t owner; };

extern "C" {
bool fable2_ui_script_parse_suffixes(uint8_t*, uint32_t, void*,
                                    bool (*)(void*, uint32_t, ScriptExpressionSuffix));
uint32_t fable2_ui_script_unary_operator(uint32_t);
void fable2_ui_script_expression_literal(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_script_primary_kind(uint32_t);
uint32_t fable2_ui_script_mark_vararg_used(uint8_t*, uint32_t);
uint64_t fable2_ui_script_parse_binary_operators(uint8_t*, uint32_t, uint32_t, uint64_t, void*,
                                               uint64_t (*)(void*, uint32_t));
uint32_t fable2_ui_script_leave_expression(uint8_t*, uint32_t);
ScriptCallInstruction fable2_ui_script_call_instruction(uint64_t, uint64_t, bool);
ScriptCallResult fable2_ui_script_finish_call_instruction(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void fable2_ui_script_visit_parser_parameters(void*, bool (*)(void*, uint64_t));
void fable2_ui_script_visit_parser_operands(uint8_t*, uint32_t, void*, bool (*)(void*, uint64_t));
ScriptParameterExtent fable2_ui_script_parameter_extent(uint8_t*, uint32_t, uint32_t);
ScriptReceiverLocal fable2_ui_script_add_receiver_local(uint8_t*, uint32_t);
PackedRecordClear fable2_ui_script_clear_packed_records(uint8_t*, uint32_t, uint32_t, int32_t, uint32_t, uint32_t);
void fable2_ui_script_set_prototype_source(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_script_set_prototype_value(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
void fable2_ui_script_packed_record_loop(void*, int32_t, uint32_t, bool (*)(void*, uint64_t, uint64_t));
uint64_t fable2_ui_script_update_packed_allocation(uint8_t*, uint32_t, uint64_t);
int64_t fable2_ui_script_read_span(int32_t, int32_t);
PackedReadOrder fable2_ui_script_read_order(uint8_t*, uint32_t, uint64_t, uint32_t);
PackedReadSwap fable2_ui_script_reverse_elements(uint8_t*, uint64_t, uint32_t, uint32_t);
PackedReadError fable2_ui_script_packed_error(uint8_t*, uint32_t, uint32_t);
PackedReadCount fable2_ui_script_packed_count(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_script_parser_expected(uint8_t*, uint32_t);
uint32_t fable2_ui_script_parser_log(uint8_t*, uint32_t);
uint32_t fable2_ui_script_prepare_tagged_record(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_script_finish_tagged_record(uint8_t*, uint32_t, uint32_t);
ScriptParserLocation fable2_ui_script_parser_location(uint8_t*, uint32_t, uint64_t);
ScriptLocationRecord fable2_ui_script_set_location_record(uint8_t*, uint32_t, uint64_t, uint16_t);
ScriptPackedReservation fable2_ui_script_packed_reservation(uint8_t*, uint32_t, uint64_t);
void fable2_ui_script_publish_reservation(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_script_reservation_pointer(uint8_t*, uint32_t);
uint32_t fable2_ui_script_parser_precedence(uint8_t*, uint32_t);
ScriptPackedHeader fable2_ui_script_packed_header(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint64_t);
uint32_t fable2_ui_script_packed_stream(uint8_t*, uint32_t);
uint32_t fable2_ui_script_stream_available(uint8_t*, uint32_t);
ScriptPackedStream fable2_ui_script_stream_rewind(uint8_t*, uint32_t);
ScriptStreamChunk fable2_ui_script_stream_chunk(uint8_t*, uint32_t, uint64_t);
ScriptStreamAdvance fable2_ui_script_stream_advance(uint8_t*, uint32_t, uint64_t, uint64_t, uint64_t);
uint32_t fable2_ui_script_expected_header(uint8_t*, uint32_t, uint32_t);
ScriptHeaderCheck fable2_ui_script_check_header(uint8_t*, uint32_t, uint64_t, uint64_t);
ScriptStreamCallback fable2_ui_script_stream_callback(uint8_t*, uint32_t);
ScriptStreamRefill fable2_ui_script_accept_refill(uint8_t*, uint32_t, uint64_t, uint32_t);
uint32_t fable2_ui_script_parser_state(uint8_t*, uint32_t);
uint32_t fable2_ui_script_parser_value(uint8_t*, uint32_t);
void fable2_ui_script_parser_branch_value(uint8_t*, uint32_t, uint32_t);
void fable2_ui_script_parser_branch_result(uint8_t*, uint32_t, uint32_t);
void fable2_ui_script_parser_instruction_result(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_script_parser_count(uint8_t*, uint32_t);
ScriptParserCounts fable2_ui_script_increment_parser_counts(uint8_t*, uint32_t, uint64_t);
ScriptParserDepth fable2_ui_script_increment_parser_depth(uint8_t*, uint32_t);
ScriptParserOperands fable2_ui_script_parser_operands(uint8_t*, uint32_t, uint32_t);
ScriptParserShift fable2_ui_script_shift_parser_token(uint8_t*, uint32_t);
void fable2_ui_script_store_parser_token(uint8_t*, uint32_t, uint32_t);
ScriptScopeExit fable2_ui_script_exit_parser_scope(uint8_t*, uint32_t);
ScriptScopeInstruction fable2_ui_script_exit_scope_instruction(uint8_t*, uint32_t, uint32_t);
ScriptScopeExitState fable2_ui_script_finish_scope_exit(uint8_t*, uint32_t, uint32_t);
ScriptScopeEntry fable2_ui_script_enter_parser_scope(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
ScriptScopeStack fable2_ui_script_attach_scope_record(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptScopeStack fable2_ui_script_push_scope_record(uint8_t*, uint32_t, uint32_t);
ScriptScopeGrowth fable2_ui_script_scope_growth(uint8_t*, uint32_t);
ScriptParserCharacter fable2_ui_script_parser_character(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptParserKeyword fable2_ui_script_parser_keyword(uint8_t*, uint64_t, uint32_t);
ScriptParserCurrentName fable2_ui_script_parser_current_name(uint8_t*, uint32_t);
uint32_t fable2_ui_script_parser_source(uint8_t*, uint32_t);
ScriptParserLimit fable2_ui_script_parser_limit(uint8_t*, uint32_t);
uint32_t fable2_ui_script_scope_diagnostic_parser(uint8_t*, uint32_t);
ScriptDiagnosticBuffer fable2_ui_script_diagnostic_buffer(uint8_t*, uint32_t);
ScriptDiagnosticGrowth fable2_ui_script_grow_diagnostic_buffer(uint8_t*, uint32_t, uint32_t);
ScriptDiagnosticByte fable2_ui_script_push_diagnostic_byte(uint8_t*, uint32_t, uint8_t);
ScriptLocationCapacity fable2_ui_script_parser_location_capacity(uint8_t*, uint32_t);
uint64_t fable2_ui_script_clear_location_slots(uint8_t*, uint32_t, uint64_t);
ScriptLocationKey fable2_ui_script_write_location_key(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptLocationBarrier fable2_ui_script_location_barrier(uint8_t*, uint32_t, uint32_t);
ScriptLocationIndex fable2_ui_script_finish_location_key(uint8_t*, uint32_t);
ScriptOperandPlan fable2_ui_script_operand_plan(uint8_t*, uint32_t, uint64_t, uint64_t, uint32_t);
ScriptOperandReservation fable2_ui_script_operand_reservation(uint8_t*, uint32_t, uint64_t);
void fable2_ui_script_operand_limit(uint8_t*, uint32_t, uint8_t);
uint64_t fable2_ui_script_advance_operands(uint8_t*, uint32_t, uint64_t);
uint32_t fable2_ui_script_set_chunk_kind(uint8_t*, uint32_t);
ScriptChunkAllocation fable2_ui_script_initialize_chunk(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
ScriptChunkInput fable2_ui_script_publish_chunk_buffer(uint8_t*, uint32_t, uint32_t, uint64_t, uint32_t);
ScriptChunkByte fable2_ui_script_take_chunk_byte(uint8_t*, uint32_t);
ScriptBoundedCapacity fable2_ui_script_bounded_capacity(uint8_t*, uint32_t, int32_t);
ScriptAllocationLimit fable2_ui_script_allocation_limit(uint64_t, uint32_t);
ScriptAllocationBytes fable2_ui_script_allocation_bytes(uint8_t*, uint32_t, int32_t, int32_t);
uint64_t fable2_ui_script_increment_assignment_count(uint8_t*, uint32_t);
ScriptAssignmentInstruction fable2_ui_script_encode_assignment(uint8_t*, uint32_t, uint32_t, uint32_t, uint64_t);
ScriptLocalSearch fable2_ui_script_find_local(uint8_t*, uint64_t, uint32_t);
ScriptCaptureSearch fable2_ui_script_find_capture(uint8_t*, uint64_t, uint32_t);
ScriptClearedWordSlots fable2_ui_script_clear_word_slots(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
ScriptChildPrototypeCapacity fable2_ui_script_child_prototype_capacity(uint8_t*, uint32_t);
ScriptChildPrototype fable2_ui_script_append_child_prototype(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptClosureInstruction fable2_ui_script_closure_instruction(uint8_t*, uint32_t);
void fable2_ui_script_store_closure_operand(uint8_t*, uint32_t, uint32_t);
ScriptClosureCapture fable2_ui_script_closure_capture(uint8_t*, uint32_t, uint32_t);
ScriptClosedLocals fable2_ui_script_close_compiler_locals(uint8_t*, uint32_t);
ScriptPrototypeResize fable2_ui_script_prototype_resize(uint8_t*, uint32_t, uint32_t, size_t);
ScriptPrototypeAllocation fable2_ui_script_prototype_allocation(uint8_t*, uint32_t, size_t, uint32_t);
uint32_t fable2_ui_script_publish_prototype_resize(uint8_t*, uint32_t, uint32_t, size_t, uint32_t);
ScriptRestoredCompilerScope fable2_ui_script_restore_compiler_scope(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_script_initialize_table_constructor(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptTableConstructorSize fable2_ui_script_commit_table_constructor(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptCaptureKey fable2_ui_script_write_capture_key(uint8_t*, uint32_t, uint32_t);
ScriptLocationBarrier fable2_ui_script_capture_barrier(uint8_t*, uint32_t, uint32_t);
ScriptCaptureRecord fable2_ui_script_finish_capture(uint8_t*, uint64_t, uint32_t, uint32_t);
ScriptScannerByte fable2_ui_script_take_scanner_byte(uint8_t*, uint32_t);
uint64_t fable2_ui_script_advance_scanner_line(uint8_t*, uint32_t);
uint64_t fable2_ui_script_delimiter_width(uint32_t, uint32_t, uint64_t);
ScriptScannerRewrite fable2_ui_script_localize_scanner_decimal(uint8_t*, uint32_t, uint32_t);
ScriptScannerRewrite fable2_ui_script_restore_scanner_decimal(uint8_t*, uint32_t, bool);
ScriptScannerClassification fable2_ui_script_classify_scanner_character(uint8_t*, uint32_t, uint32_t);
ScriptLongStringToken fable2_ui_script_long_string_token(uint8_t*, uint32_t);
ScriptLongStringSlice fable2_ui_script_long_string_slice(uint8_t*, uint32_t, uint64_t);
ScriptQuotedCharacter fable2_ui_script_quoted_character(uint32_t);
ScriptQuotedDigit fable2_ui_script_quoted_digit(uint64_t, uint64_t);
ScriptQuotedSlice fable2_ui_script_quoted_slice(uint8_t*, uint32_t);
ScriptLexerToken fable2_ui_script_lexer_token(uint8_t*, uint32_t);
ScriptIdentifierToken fable2_ui_script_lexer_identifier(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_script_reset_scanner_buffer(uint8_t*, uint32_t, uint32_t);
ScriptLibraryArgument fable2_ui_script_library_argument(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptLibraryStack fable2_ui_script_pad_library_stack(uint8_t*, uint32_t, uint32_t);
ScriptLibraryBoolean fable2_ui_script_push_library_boolean(uint8_t*, uint32_t, uint32_t);
ScriptLibraryBoolean fable2_ui_script_push_protected_call_status(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_script_protected_call_frame(uint8_t*, uint32_t, uint32_t, uint64_t);
ScriptLibraryMove fable2_ui_script_push_library_pair(uint8_t*, uint32_t, uint32_t);
ScriptDebugFrame fable2_ui_script_debug_frame(uint8_t*, uint32_t, uint32_t);
ScriptDebugLocalValue fable2_ui_script_get_debug_local(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptDebugLocalValue fable2_ui_script_set_debug_local(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptDebugClosure fable2_ui_script_debug_closure(uint8_t*, uint32_t, uint32_t);
ScriptDebugInfoField fable2_ui_script_debug_info_field(uint8_t*, uint64_t, uint64_t, size_t);
ScriptDebugRegistryKey fable2_ui_script_debug_registry_key(uint8_t*, uint32_t, uint32_t, bool);
ScriptDebugHookRecord fable2_ui_script_debug_hook_record(uint8_t*, uint32_t, uint32_t);
ScriptDebugHookEvent fable2_ui_script_debug_hook_event(uint8_t*, uint32_t, uint32_t);
ScriptDebugHookLine fable2_ui_script_debug_hook_line(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptDebugTablePair fable2_ui_script_debug_table_pair(uint8_t*, uint32_t, uint32_t);
void fable2_ui_script_store_hook_settings(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
ScriptDebugThreadReference fable2_ui_script_push_thread_reference(uint8_t*, uint32_t, bool, uint32_t);
uint32_t fable2_ui_script_write_hook_mask(uint8_t*, uint32_t, uint32_t);
ScriptDebugHookCount fable2_ui_script_push_hook_count(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptDebugConsoleComparison fable2_ui_script_compare_debug_command(uint8_t*, uint64_t, uint64_t);
uint32_t fable2_ui_script_prepare_debug_command(uint8_t*, uint32_t, uint32_t);
ScriptDebugConsoleCall fable2_ui_script_prepare_debug_call(uint8_t*, uint32_t, uint32_t);
ScriptLibraryPush fable2_ui_script_push_stack_relative(uint8_t*, uint32_t, int32_t);
ScriptLibraryPush fable2_ui_script_push_library_value(uint8_t*, uint32_t, uint32_t);
ScriptLibraryNumericResult fable2_ui_script_push_library_number(uint8_t*, uint32_t, double);
ScriptLibraryIteratorCapture fable2_ui_script_library_iterator_capture(uint8_t*, uint32_t);
double fable2_ui_script_gc_total(double, double, double);
uint32_t fable2_ui_script_set_library_load_buffer(uint8_t*, uint32_t, uint32_t);
ScriptLibraryFrameLimit fable2_ui_script_update_frame_limit(uint8_t*, uint32_t, uint32_t);
ScriptLibraryArrayNext fable2_ui_script_array_next_result(uint64_t);
ScriptLibraryArrayRange fable2_ui_script_library_array_range(uint64_t, uint64_t);
uint64_t fable2_ui_script_library_select_index(uint64_t, uint64_t);
ScriptLibraryNumberSuffix fable2_ui_script_library_number_suffix(uint8_t*, uint32_t, uint32_t);
ScriptTracebackLevel fable2_ui_script_traceback_level(uint64_t, uint64_t);
ScriptTracebackFrame fable2_ui_script_traceback_frame(uint8_t*, uint32_t);
ScriptCaptureBlock fable2_ui_script_mark_captured_local(uint8_t*, uint32_t, int32_t);
void fable2_ui_script_store_local_binding(uint8_t*, uint32_t, uint32_t);
void fable2_ui_script_store_missing_binding(uint8_t*, uint32_t);
void fable2_ui_script_store_captured_binding(uint8_t*, uint32_t, uint32_t);
void fable2_ui_write_script_value(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptValue fable2_ui_copy_script_value(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_script_value_tag(uint8_t*, uint32_t);
uint64_t fable2_ui_script_step_top(uint8_t*, uint32_t, int32_t);
HashBucket fable2_ui_script_hash_bucket(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
ArrayIndex fable2_ui_script_array_index(uint8_t*, uint32_t, uint32_t);
ArrayBoundaryResult fable2_ui_script_array_boundary(uint8_t*, uint32_t);
TableBoundary fable2_ui_script_find_table_boundary(uint64_t, void*, TableProbe (*)(void*, uint64_t, uint64_t, uint64_t, uint8_t));
FreeNode fable2_ui_script_take_free_node(uint8_t*, uint32_t);
NodeMove fable2_ui_script_relocate_node(uint8_t*, uint64_t, uint32_t, uint32_t);
NodeIdentity fable2_ui_script_node_identity(uint8_t*, uint32_t, uint32_t);
NodeIndex fable2_ui_script_node_index(uint8_t*, uint32_t, uint64_t);
AssignedKey fable2_ui_script_commit_table_key(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
Metamethod fable2_ui_script_find_metamethod(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptTableArrayResize fable2_ui_script_publish_table_array(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptHashExponent fable2_ui_script_hash_exponent(uint8_t*, uint32_t);
uint32_t fable2_ui_script_hash_power_of_two(uint8_t);
void fable2_ui_script_initialize_hash_nodes(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptTableHashHeader fable2_ui_script_publish_hash_header(uint8_t*, uint32_t, uint8_t, uint64_t);
ScriptTableCreation fable2_ui_script_initialize_table(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_script_clear_table_histogram(uint8_t*, uint32_t);
uint64_t fable2_ui_script_add_table_histogram(uint8_t*, uint32_t, uint32_t);
ScriptArrayOccupancy fable2_ui_script_count_array_slots(uint8_t*, uint32_t, uint64_t, uint64_t);
uint32_t fable2_ui_script_gc_read_mark(uint8_t*, uint32_t);
uint32_t fable2_ui_script_gc_clear_white(uint8_t*, uint32_t);
ScriptGcThreadExtent fable2_ui_script_gc_thread_extent(uint8_t*, uint32_t);
uint64_t fable2_ui_script_gc_clear_stack_tail(uint8_t*, uint64_t, uint32_t);
ScriptOpenUpvalueColor fable2_ui_script_pop_open_upvalue(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptOpenUpvalueLink fable2_ui_script_unlink_open_upvalue(uint8_t*, uint32_t);
ScriptClosedUpvalueValue fable2_ui_script_close_upvalue(uint8_t*, uint32_t, uint32_t);
ScriptPrototypeArray fable2_ui_script_prototype_array(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
uint64_t fable2_ui_script_append_nil_values(uint8_t*, uint32_t, uint32_t);
ScriptFixedArguments fable2_ui_script_move_fixed_arguments(uint8_t*, uint32_t, uint64_t, uint32_t);
uint64_t fable2_ui_script_push_tail_table(uint8_t*, uint32_t, uint32_t);
ScriptValue fable2_ui_script_shift_call_arguments(uint8_t*, uint64_t, uint64_t);
ScriptCallMethod fable2_ui_script_insert_call_method(uint8_t*, uint32_t, uint64_t, uint32_t);
ScriptActiveCallFrame fable2_ui_script_active_call_frame(uint8_t*, uint32_t);
ScriptRootUpvalue fable2_ui_script_create_root_upvalue(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
ScriptPrototypeCreation fable2_ui_script_initialize_prototype(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_script_prepare_panic_stack(uint8_t*, uint32_t);
uint64_t fable2_ui_script_advance_call_frame(uint8_t*, uint32_t);
ScriptFrameRelocation fable2_ui_script_relocate_call_frames(uint8_t*, uint32_t, uint64_t, uint32_t, uint64_t);
ScriptDebugEvent fable2_ui_script_debug_event(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
ScriptDebugEventLimit fable2_ui_script_set_debug_event_limit(uint8_t*, uint32_t);
ScriptDebugEventRestored fable2_ui_script_restore_debug_event_limit(uint8_t*, uint32_t, uint64_t, uint64_t);
ScriptInternRebucket fable2_ui_script_rebucket_strings(uint8_t*, uint32_t, uint32_t, uint64_t);
void fable2_ui_script_publish_intern_table(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptInternHeader fable2_ui_script_initialize_intern_string(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
ScriptInternInsertion fable2_ui_script_link_intern_string(uint8_t*, uint32_t, uint32_t, uint32_t, uint64_t);
double fable2_ui_script_arithmetic(uint32_t, double, double);
double fable2_ui_script_arithmetic_remainder(double, double, double);
ScriptGcWeakTable fable2_ui_script_gc_link_weak_table(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_script_gc_transfer_gray_list(uint8_t*, uint32_t, uint32_t);
ScriptGcFinalizerLink fable2_ui_script_gc_queue_finalizer(uint8_t*, uint32_t, uint32_t, uint32_t);
ScriptGcFinalizerColor fable2_ui_script_gc_recolor_finalizer(uint8_t*, uint32_t, uint32_t);
ScriptGcSweepStart fable2_ui_script_gc_start_sweep(uint8_t*, uint32_t, uint64_t);
ScriptGcStringBucket fable2_ui_script_gc_next_bucket(uint8_t*, uint32_t);
ScriptGcSweepCost fable2_ui_script_gc_account_sweep(uint8_t*, uint32_t, uint64_t);
MissingMetamethod fable2_ui_script_mark_missing_method(uint8_t*, uint32_t, uint32_t, uint32_t);
MetatableUpdate fable2_ui_script_assign_metatable(uint8_t*, uint32_t, uint32_t);
Collector fable2_ui_script_collector(uint8_t*, uint32_t);
uint64_t fable2_ui_count_script_entries(uint8_t*, uint32_t);
uint32_t fable2_ui_script_string_payload(uint8_t*, uint32_t);
ScriptOptionMatch fable2_ui_find_script_option(uint8_t*, uint32_t, uint64_t);
ScriptString fable2_ui_script_string_data(uint8_t*, uint32_t, uint32_t);
uint64_t fable2_ui_script_frame_string_length(uint8_t*, uint32_t);
uint64_t fable2_ui_script_frame_user_size(uint8_t*, uint32_t);
void fable2_ui_script_store_format_args(uint8_t*, uint32_t, const uint64_t*);
ScriptTypeName fable2_ui_script_type_name(uint8_t*, uint32_t, uint32_t, uint32_t, uint64_t);
uint32_t fable2_ui_measure_pool_string(uint8_t*, uint32_t);
uint64_t fable2_ui_script_push_nil(uint8_t*, uint32_t);
ScriptNameRecord fable2_ui_script_name_record(uint8_t*, uint64_t);
uint64_t fable2_ui_script_finish_name_record(uint8_t*, uint32_t, uint32_t);
}

struct TableCall : fable2::ui::GuestFrame {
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

  bool Missing(uint32_t value) const {
    ctx.r11.s64 = kScriptConstants;
    ctx.r10.s64 = kNoValue;
    ctx.cr6.compare<uint32_t>(value, ctx.r10.u32, ctx.xer);
    return ctx.cr6.eq;
  }

  void HashBucket() const {
    const auto tag = fable2_ui_script_value_tag(base, ctx.r4.u32);
    if (tag == 3) {
      ctx.fpscr.disableFlushMode();
    }
    const auto bucket = fable2_ui_script_hash_bucket(base, ctx.r3.u32, ctx.r4.u32, ctx.r1.u32 - 16,
        static_cast<uint32_t>(kNumberHashBias), static_cast<uint32_t>(kHashJumpTable));
    ctx.cr6.compare<uint32_t>(tag - 1, 3, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r12.s64 = kHashJumpTable;
      ctx.r0.u64 = bucket.jump;
      ctx.ctr.u64 = ctx.r0.u64;
    }
    const uint64_t remainder = uint64_t{bucket.hash} - bucket.product;
    ctx.r11.u64 = bucket.end_offset;
    ctx.r3.u64 = bucket.node;
    switch (tag) {
      case 1:
        ctx.r10.u64 = bucket.nodes;
        ctx.r8.u64 = bucket.mask;
        ctx.r9.u64 = bucket.four_times_index;
        ctx.r7.u64 = uint64_t{bucket.index} + ctx.r9.u64;
        break;
      case 3:
        ctx.r8.s64 = -2113273856;
        ctx.r9.u64 = bucket.nodes;
        ctx.r10.u64 = bucket.four_times_index;
        ctx.r7.u64 = bucket.mask;
        ctx.r6.u64 = bucket.mask | 1;
        ctx.r5.u64 = bucket.quotient;
        ctx.r4.u64 = bucket.product;
        ctx.f13.f64 = bucket.number;
        ctx.f0.f64 = bucket.bias;
        ctx.f12.f64 = bucket.biased_number;
        break;
      case 4:
        ctx.r10.u64 = bucket.nodes;
        ctx.r8.u64 = bucket.hash;
        ctx.r7.u64 = bucket.mask;
        ctx.r9.u64 = bucket.four_times_index;
        ctx.r6.u64 = uint64_t{bucket.index} + ctx.r9.u64;
        break;
      default:
        ctx.r8.u64 = bucket.mask;
        ctx.r7.u64 = bucket.mask | 1;
        ctx.r10.u64 = bucket.nodes;
        ctx.r6.u64 = bucket.quotient;
        ctx.r5.u64 = bucket.product;
        ctx.r9.u64 = bucket.four_times_index;
        ctx.r4.u64 = remainder + ctx.r9.u64;
        break;
    }
  }

  bool LocateArrayKey() const {
    ctx.fpscr.disableFlushMode();
    const auto key = fable2_ui_script_array_index(base, ctx.r30.u32, ctx.r31.u32);
    ctx.f0.f64 = key.integer.number;
    ctx.f13.s64 = key.integer.integer;
    REX_STORE_U64(ctx.r1.u32 + 112, ctx.f13.u64);
    ctx.r11.u64 = ctx.f13.u32;
    ctx.r10.s64 = ctx.r11.s32;
    REX_STORE_U64(ctx.r1.u32 + 112, ctx.r10.u64);
    ctx.f12.u64 = ctx.r10.u64;
    ctx.f11.f64 = static_cast<double>(ctx.f12.s64);
    ctx.f10.f64 = key.rounded;
    ctx.cr6.compare(ctx.f10.f64, ctx.f0.f64);
    if (key.stage >= 1) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    }
    if (key.stage >= 2) {
      ctx.r10.u64 = key.length;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
    }
    return key.stage == 3;
  }

  void LocateKey() const {
    Enter(__savegprlr_29, 0x82BC9C58, 160);
    ctx.r31.u64 = ctx.r5.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.s64 = -1;
    } else {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
      if (ctx.cr6.eq && LocateArrayKey()) {
        ctx.r3.u64 = ctx.r11.u64 - 1;
      } else {
        LocateHashKey();
      }
    }
    Leave(__restgprlr_29, 160);
  }

  void LocateHashKey() const {
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(SwitchDispatch_82BC9B28, 0x82BC9CE0);
    ctx.r7.u64 = ctx.r3.u64;
    for (;;) {
      ctx.r6.u64 = ctx.r7.u64 + 8;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r6.u64;
      Call(SwitchDispatch_82BC8260, 0x82BC9CF4);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        break;
      }
      const auto key = fable2_ui_script_node_identity(base, ctx.r7.u32, ctx.r31.u32);
      ctx.r11.u64 = key.tag;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 11, ctx.xer);
      if (key.checked_tag) {
        ctx.r11.u64 = key.other_tag;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
      }
      if (key.checked_payload) {
        ctx.r11.u64 = key.stored;
        ctx.r10.u64 = key.requested;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
      }
      if (key.matched) {
        break;
      }
      ctx.r7.u64 = key.next;
      ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.s64 = -2112946176;
        ctx.r3.u64 = ctx.r29.u64;
        ctx.r4.u64 = ctx.r11.u64 + 12244;
        Call(sub_82BC9860, 0x82BC9D40);
        ctx.r3.u64 = 0;
        return;
      }
    }
    const auto index = fable2_ui_script_node_index(base, ctx.r30.u32, ctx.r7.u64);
    ctx.r9.u64 = 20;
    ctx.r11.u64 = index.length;
    ctx.r8.u64 = index.distance;
    ctx.r10.u64 = index.index;
    ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
  }

  void InsertKey() const {
    Enter(__savegprlr_27, 0x82BCA3F0, 128);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(SwitchDispatch_82BC9B28, 0x82BCA40C);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r30.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    bool needs_slot = !ctx.cr6.eq;
    if (!needs_slot) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r10.s64 = kEmptyNode;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r10.u32, ctx.xer);
      needs_slot = ctx.cr6.eq;
    }
    if (needs_slot && !InsertKeyNode()) {
      Leave(__restgprlr_27, 128);
      return;
    }
    CommitKey();
    Leave(__restgprlr_27, 128);
  }

  bool InsertKeyNode() const {
    const auto node = fable2_ui_script_take_free_node(base, ctx.r31.u32);
    ctx.r11.u64 = node.cursor;
    ctx.r10.u64 = node.stage == 0 ? node.node_base : node.stage == 1 ? 0 : node.compared;
    if (node.reload_base) {
      ctx.r9.u64 = node.node_base;
    }
    if (node.stage == 1) {
      ctx.r29.u64 = node.cursor & UINT32_MAX;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    } else {
      ctx.cr6.compare<uint32_t>(node.compared, node.node_base, ctx.xer);
    }
    if (node.stage != 1 || ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r28.u64;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r27.u64;
      Call(ProcessConvertElements_82BCA180, 0x82BCA48C);
      ctx.r5.u64 = ctx.r28.u64;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r27.u64;
      Call(ProcessDispatchValue_8229A488, 0x82BCA49C);
      return false;
    }

    ctx.r4.u64 = ctx.r30.u64 + 8;
    ctx.r3.u64 = ctx.r31.u64;
    Call(SwitchDispatch_82BC9B28, 0x82BCA4B0);
    const auto moved = fable2_ui_script_relocate_node(base, ctx.r3.u64, ctx.r30.u32, ctx.r29.u32);
    if (moved.moved) {
      ctx.r3.u64 = moved.predecessor;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r30.u32, ctx.xer);
      ctx.r9.u64 = moved.scratch;
      ctx.r10.u64 = ctx.r29.u64 + 20;
      ctx.r11.u64 = 0;
      ctx.ctr.u64 = 0;
    } else {
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r30.u32, ctx.xer);
      ctx.r11.u64 = moved.scratch;
      ctx.r30.u64 = ctx.r29.u64;
    }
    return true;
  }

  void CommitKey() const {
    const auto assigned = fable2_ui_script_commit_table_key(base, ctx.r27.u32, ctx.r31.u32, ctx.r30.u32, ctx.r28.u32);
    ctx.r11.u64 = assigned.key.payload;
    ctx.r10.u64 = assigned.key.kind;
    const auto& barrier = assigned.barrier;
    ctx.r9.u64 = barrier.tag;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 4, ctx.xer);
    if (barrier.stage >= 1) {
      ctx.r11.u64 = barrier.source;
      ctx.r10.u64 = barrier.source_mark;
      ctx.r9.u64 = barrier.source_mark & 3;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    }
    if (barrier.stage >= 2) {
      ctx.r11.u64 = barrier.target_mark;
      ctx.r10.u64 = barrier.target_mark & 4;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    }
    if (barrier.stage == 4) {
      ctx.r11.u64 = (uint64_t{barrier.target_mark} << 32) | barrier.cleared_mark;
      ctx.r10.u64 = barrier.global_state;
      ctx.r9.u64 = barrier.previous;
    }
    ctx.r3.u64 = ctx.r30.u64;
  }

  void ArrayBoundary() const {
    const auto result = fable2_ui_script_array_boundary(base, ctx.r3.u32);
    ctx.r4.u64 = result.upper;
    if (result.stage >= 2) {
      ctx.r9.u64 = result.array;
      ctx.r3.u64 = result.last_occupied;
      ctx.r11.u64 = result.inspected;
      ctx.r10.u64 = result.tag;
      if (result.stage == 3) {
        ctx.r8.u64 = result.tag;
        ctx.r10.u64 = result.inspected;
        ctx.r11.u64 = ctx.r4.u64 - ctx.r3.u64;
      }
      ctx.cr6.compare<uint32_t>(ctx.r4.u32 - ctx.r3.u32, 1, ctx.xer);
      return;
    }
    ctx.r11.s64 = kScriptConstants;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 16);
    ctx.r9.s64 = kEmptyNode;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r4.u64;
    } else {
      sub_82BCA660(ctx, base);
    }
  }

  void ProbeArrayBoundary() const {
    Enter(__savegprlr_28, 0x82BCA668, 128);
    ctx.r28.u64 = ctx.r3.u64;
    struct Calls {
      const TableCall& call;
      std::exception_ptr failure;
      bool expanded = false;
    } selection{*this, {}};
    const auto result = fable2_ui_script_find_table_boundary(ctx.r4.u64, &selection,
        [](void* opaque, uint64_t lower, uint64_t upper, uint64_t probe, uint8_t phase) -> TableProbe {
          auto& selection = *static_cast<Calls*>(opaque);
          try {
            return {selection.call.ReadArrayElement(lower, upper, probe, phase, selection.expanded), true};
          } catch (...) {
            selection.failure = std::current_exception();
            return {0, false};
          }
        });
    if (selection.failure) {
      std::rethrow_exception(selection.failure);
    }
    if (result.stage == 0) {
      ctx.r29.u64 = result.lower;
      ctx.r31.u64 = result.upper;
      ctx.r11.u64 = ctx.r31.u64 - ctx.r29.u64;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 1, ctx.xer);
    }
    ctx.r3.u64 = result.lower;
    Leave(__restgprlr_28, 128);
  }

  uint32_t ReadArrayElement(uint64_t lower, uint64_t upper, uint64_t probe,
                            uint8_t phase, bool& expanded) const {
    constexpr uint32_t resume[] = {0x82BCA680, 0x82BCA6B0, 0x82BCA6DC, 0x82BCA6FC, 0x82BCA718};
    ctx.r29.u64 = lower;
    ctx.r31.u64 = phase >= 3 ? probe : upper;
    ctx.r4.u64 = probe;
    ctx.r3.u64 = ctx.r28.u64;
    if (phase == 1 || phase == 3) {
      if (!expanded) {
        ctx.r11.u64 = 2147418112;
        ctx.r30.u64 = 2147483645;
        expanded = true;
      }
      ctx.cr6.compare<uint32_t>(upper, ctx.r30.u32, ctx.xer);
    }
    if (phase == 2) {
      ctx.cr6.compare<uint32_t>(upper - lower, 1, ctx.xer);
      ctx.r11.u64 = probe;
      ctx.r30.u64 = probe;
    }
    Call(ElementAccess_821E1498, resume[phase]);
    auto& tag = phase == 2 ? ctx.r10 : ctx.r11;
    tag.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
    ctx.cr6.compare<int32_t>(tag.s32, 0, ctx.xer);
    return tag.u32;
  }

  void MarkMissingMethod() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r5.u64;
    ctx.r6.u64 = ctx.r3.u64;
    Call(HashTable_Find3_821CF1D0, 0x82BCD600);
    const auto missing = fable2_ui_script_mark_missing_method(base, ctx.r6.u32, ctx.r3.u32, ctx.r31.u32);
    ctx.r11.u64 = missing.tag;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = 1;
      ctx.r10.u64 = missing.previous;
      ctx.r3.u64 = 0;
      ctx.r9.u64 = missing.mask;
      ctx.r8.u64 = ctx.r9.u64 | ctx.r10.u64;
    }
    LeaveInline(96, false);
  }

  void FindMetamethod() const {
    const auto method = fable2_ui_script_find_metamethod(base, ctx.r3.u32, ctx.r4.u32, ctx.r5.u32);
    if (!method.object_table) {
      ctx.r10.u64 = method.type_table;
      ctx.r9.u64 = method.type_offset;
    }
    ctx.r11.u64 = method.table;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = ctx.r5.u64 + 40;
      ctx.r9.u64 = method.registry;
      ctx.r3.u64 = method.table;
      ctx.r8.u64 = method.key_offset;
      ctx.r4.u64 = method.key;
      HashTable_Find3_821CF1D0(ctx, base);
    } else {
      ctx.r11.s64 = kScriptConstants;
      ctx.r3.s64 = kNoValue;
    }
  }

  void ReportTableAllocationError(uint32_t text, uint32_t resume) const {
    ctx.r11.s64 = kScriptErrors;
    ctx.r4.u64 = ctx.r11.u64 + text;
    Call(sub_82BC9860, resume);
  }

  void ResizeScriptTableArray() const {
    Enter(__savegprlr_29, 0x82BC9E18, 112);
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r10.u64 = 536805376;
    ctx.r11.u64 = ctx.r30.u64 + 1;
    ctx.r9.u64 = ctx.r10.u64 | 65535;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r29.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ReportTableAllocationError(11760, 0x82BC9E60);
      ctx.r3.u64 = 0;
    } else {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
      ctx.r6.u64 = ctx.r30.u32 * 8u;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
      ctx.r5.u64 = ctx.r11.u32 * 8u;
      Call(DispatchAndAdjustPos_8227BB58, 0x82BC9E50);
    }
    const auto resize = fable2_ui_script_publish_table_array(base, ctx.r31.u32, ctx.r3.u32, ctx.r30.u32);
    ctx.r11.u64 = resize.previous;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r30.s32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.r10.u64 = resize.offset;
      ctx.r9.u64 = resize.last;
      ctx.r11.u64 = 0;
      ctx.xer.ca = true;
      ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
    }
    Leave(__restgprlr_29, 112);
  }

  void AllocateScriptHashNodes() const {
    ctx.r11.u64 = 1;
    ctx.r10.u64 = 214695936;
    ctx.r30.u64 = fable2_ui_script_hash_power_of_two(ctx.r27.u8);
    ctx.r9.u64 = ctx.r10.u64 | 52428;
    ctx.r8.u64 = ctx.r30.u64 + 1;
    ctx.r31.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r9.u32, ctx.xer);
    ctx.r3.u64 = ctx.r28.u64;
    if (ctx.cr6.gt) {
      ReportTableAllocationError(11760, 0x82BC9F70);
      ctx.r3.u64 = 0;
    } else {
      ctx.r11.u64 = uint64_t{ctx.r30.u32 * 4u} + ctx.r30.u64;
      ctx.r5.u64 = 0;
      ctx.r4.u64 = 0;
      ctx.r6.u64 = ctx.r11.u32 * 4u;
      Call(DispatchAndAdjustPos_8227BB58, 0x82BC9F60);
    }
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    fable2_ui_script_initialize_hash_nodes(base, ctx.r29.u32, ctx.r3.u32, ctx.r30.u32);
    if (ctx.cr6.gt) {
      ctx.r9.u64 = ctx.r30.u64 * 20u;
      ctx.r10.u64 = 0;
      ctx.xer.ca = true;
      ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
    }
  }

  void ResizeScriptTableHash() const {
    Enter(__savegprlr_27, 0x82BC9EA8, 128);
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r27.u64 = 0;
      ctx.r11.s64 = kScriptConstants + 1888;
      ctx.r10.s64 = kEmptyNode;
      fable2_ui_script_initialize_hash_nodes(base, ctx.r29.u32, ctx.r10.u32, 0);
    } else {
      const auto size = fable2_ui_script_hash_exponent(base, ctx.r30.u32);
      ctx.r10.s64 = size.bias;
      ctx.r9.s64 = kScriptConstants;
      ctx.r8.s64 = kScriptConstants + 1888;
      ctx.r11.s64 = size.exponent - 1;
      ctx.r27.s64 = size.exponent;
      ctx.cr6.compare<int32_t>(ctx.r27.s32, 26, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r3.u64 = ctx.r28.u64;
        ReportTableAllocationError(12268, 0x82BC9F24);
      }
      AllocateScriptHashNodes();
    }
    const auto result = fable2_ui_script_publish_hash_header(base, ctx.r29.u32, ctx.r27.u8, ctx.r30.u64);
    ctx.r10.u64 = result.nodes;
    ctx.r8.u64 = result.words;
    ctx.r11.u64 = result.bytes;
    ctx.r7.u64 = result.end;
    Leave(__restgprlr_27, 128);
  }

  void CreateScriptTable() const {
    Enter(__savegprlr_28, 0x82BCA348, 128);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r6.u64 = 32;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r31.u64 = ctx.r3.u64;
    Call(DispatchAndAdjustPos_8227BB58, 0x82BCA368);
    ctx.r28.u64 = ctx.r3.u64;
    const auto created = fable2_ui_script_initialize_table(base, ctx.r31.u32, ctx.r28.u32,
                                                         static_cast<uint32_t>(kEmptyNode));
    ctx.r10.u64 = created.globals;
    ctx.r11.u64 = 0;
    ctx.r6.s64 = kEmptyNode;
    ctx.r9.u64 = created.mark;
    ctx.r7.u64 = created.mark & 3;
    ctx.r8.u64 = 5;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r28.u64;
    Call(ProcessElements8_82BC9E10, 0x82BCA3C8);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessSize_82BC9EA0, 0x82BCA3D8);
    ctx.r3.u64 = ctx.r28.u64;
    Leave(__restgprlr_28, 128);
  }

  void MoveDiscardedTableArrayValues() const {
    ctx.r21.u64 = ctx.r31.u64 + 1;
    REX_STORE_U32(ctx.r30.u32 + 28, ctx.r31.u32);
    ctx.r22.u64 = ctx.r31.u32 * 8u;
    ctx.r29.u64 = ctx.r21.u64;
    ctx.r28.u64 = ctx.r22.u64;
    ctx.r27.u64 = ctx.r26.u64 - ctx.r31.u64;
    ctx.r24.u64 = 3;
    ctx.r23.s64 = kNoValue;
    do {
      ctx.r31.u64 = uint64_t{REX_LOAD_U32(ctx.r30.u32 + 12)} + ctx.r28.u64;
      ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r31.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r30.u64;
        Call(ElementAccess_821E1498, 0x82BCA060);
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r23.u32, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r11.s64 = ctx.r29.s32;
          ctx.r5.u64 = ctx.r1.u64 + 80;
          REX_STORE_U32(ctx.r1.u32 + 84, ctx.r24.u32);
          REX_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
          ctx.fpscr.disableFlushMode();
          ctx.f0.u64 = ctx.r11.u64;
          ctx.f13.f64 = double(ctx.f0.s64);
          ctx.r4.u64 = ctx.r30.u64;
          ctx.f12.f64 = float(ctx.f13.f64);
          REX_STORE_U32(ctx.r1.u32 + 80, std::bit_cast<uint32_t>(float(ctx.f12.f64)));
          ctx.r3.u64 = ctx.r25.u64;
          Call(StateDispatch3_82BCA3E8, 0x82BCA094);
        }
        const auto value = fable2_ui_copy_script_value(base, ctx.r3.u32, ctx.r31.u32);
        ctx.r11.u64 = value.payload;
        ctx.r10.u64 = value.kind;
      }
      ctx.xer.ca = ctx.r27.u32 != 0;
      --ctx.r27.u64;
      ctx.cr0.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
      ctx.r28.u64 += 8;
      ++ctx.r29.u64;
    } while (!ctx.cr0.eq);

    ctx.r11.u64 = 536805376;
    ctx.r3.u64 = ctx.r25.u64;
    ctx.r10.u64 = ctx.r11.u64 | 65535;
    ctx.cr6.compare<uint32_t>(ctx.r21.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ReportTableAllocationError(11760, 0x82BCA0E8);
      ctx.r3.u64 = 0;
    } else {
      ctx.r6.u64 = ctx.r22.u64;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
      ctx.r5.u64 = ctx.r26.u32 * 8u;
      Call(DispatchAndAdjustPos_8227BB58, 0x82BCA0D8);
    }
    REX_STORE_U32(ctx.r30.u32 + 12, ctx.r3.u32);
  }

  void ReinsertOldTableNodes() const {
    ctx.r11.u64 = 1;
    ctx.r28.u64 = fable2_ui_script_hash_power_of_two(ctx.r20.u8);
    ctx.xer.ca = ctx.r28.u32 != 0;
    ctx.r29.u64 = ctx.r28.u64 - 1;
    ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    if (!ctx.cr0.lt) {
      const auto offset = ctx.r29.u32 * 20u;
      ctx.r11.u64 = uint64_t{offset} + ctx.r19.u64;
      ctx.r31.u64 = ctx.r11.u64 + 4;
      do {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r5.u64 = ctx.r31.u64 + 4;
          ctx.r4.u64 = ctx.r30.u64;
          ctx.r3.u64 = ctx.r25.u64;
          Call(ProcessDispatchValue_8229A488, 0x82BCA130);
          const auto value = fable2_ui_copy_script_value(base, ctx.r3.u32, ctx.r31.u32 - 4);
          ctx.r11.u64 = value.payload;
          ctx.r10.u64 = value.kind;
        }
        ctx.xer.ca = ctx.r29.u32 != 0;
        --ctx.r29.u64;
        ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
        ctx.r31.u64 -= 20;
      } while (!ctx.cr0.lt);
    }
    ctx.r11.s64 = kScriptConstants;
    ctx.r10.s64 = kEmptyNode;
    ctx.cr6.compare<uint32_t>(ctx.r19.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r6.u64 = 0;
      ctx.r11.u64 = uint64_t{ctx.r28.u32 * 4u} + ctx.r28.u64;
      ctx.r4.u64 = ctx.r19.u64;
      ctx.r5.u64 = ctx.r11.u32 * 4u;
      ctx.r3.u64 = ctx.r25.u64;
      Call(DispatchAndAdjustPos_8227BB58, 0x82BCA178);
    }
  }

  void ResizeScriptTableStorage() const {
    Enter(__savegprlr_19, 0x82BC9FD8, 208);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r5.u64;
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r6.u64;
    ctx.r26.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
    ctx.r20.u64 = REX_LOAD_U8(ctx.r30.u32 + 7);
    ctx.r19.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
    ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r26.s32, ctx.xer);
    if (ctx.cr6.gt) {
      Call(ProcessElements8_82BC9E10, 0x82BCA004);
    }
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r25.u64;
    Call(ProcessSize_82BC9EA0, 0x82BCA014);
    ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r26.s32, ctx.xer);
    if (ctx.cr6.lt) {
      MoveDiscardedTableArrayValues();
    }
    ReinsertOldTableNodes();
    Leave(__restgprlr_19, 208);
  }

  void CountScriptTableArrayBuckets() const {
    fable2_ui_script_clear_table_histogram(base, ctx.r1.u32 + 80);
    ctx.ctr.u64 = 0;
    ctx.r31.u64 = REX_LOAD_U32(ctx.r26.u32 + 28);
    ctx.r27.u64 = 0;
    ctx.r11.u64 = 1;
    ctx.r3.u64 = 0;
    ctx.r7.u64 = 1;
    ctx.r6.u64 = ctx.r1.u64 + 80;
    do {
      ctx.r4.u64 = 0;
      ctx.r10.u64 = ctx.r7.u64;
      ctx.cr6.compare<int32_t>(ctx.r7.s32, ctx.r31.s32, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r10.u64 = ctx.r31.u64;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r31.s32, ctx.xer);
        if (ctx.cr6.gt) break;
      } else {
        ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r7.s32, ctx.xer);
      }
      if (!ctx.cr6.gt) {
        const auto values = fable2_ui_script_count_array_slots(base, ctx.r26.u32, ctx.r11.u64, ctx.r10.u64);
        ctx.r4.u64 = values.occupied;
        ctx.r11.u64 = values.next_index;
        ctx.r9.u64 = values.next_tag;
        ctx.r8.u64 = values.last_tag;
        ctx.xer.ca = true;
        ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
      }
      ctx.r10.u64 = fable2_ui_script_add_table_histogram(base, ctx.r6.u32, ctx.r4.u32);
      ++ctx.r3.u64;
      ctx.r27.u64 += ctx.r4.u64;
      ctx.r7.u64 = ctx.r7.u32 * 2u;
      ctx.r6.u64 += 4;
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 26, ctx.xer);
    } while (!ctx.cr6.gt);
  }

  void CountScriptTableHashBuckets() const {
    ctx.r11.u64 = REX_LOAD_U8(ctx.r26.u32 + 7);
    ctx.r10.u64 = 1;
    ctx.r28.u64 = 0;
    ctx.r31.u64 = fable2_ui_script_hash_power_of_two(ctx.r11.u8);
    ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    ctx.r29.u64 = 0;
    if (ctx.cr0.eq) return;
    ctx.r11.u64 = ctx.r31.u64 + uint64_t{ctx.r31.u32 * 4u};
    ctx.r30.u64 = ctx.r11.u32 * 4u;
    do {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 16);
      ctx.r30.u64 -= 20;
      --ctx.r31.u64;
      ctx.r11.u64 += ctx.r30.u64;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r1.u64 + 80;
        ctx.r3.u64 = ctx.r11.u64 + 8;
        Call(ProcessConversion_82BC9D70, 0x82BCA298);
        ctx.r29.u64 += ctx.r3.u64;
        ++ctx.r28.u64;
      }
      ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    } while (!ctx.cr6.eq);
  }

  uint64_t HalfScriptTableSize() const {
    const int32_t size = ctx.r11.s32;
    ctx.xer.ca = size < 0 && (ctx.r11.u32 & 1u);
    const int64_t half = size >> 1;
    const int64_t rounded = half + ctx.xer.ca;
    ctx.xer.ca = static_cast<uint32_t>(rounded) < static_cast<uint32_t>(half);
    return static_cast<uint64_t>(rounded);
  }

  void SelectScriptTableArraySize() const {
    ctx.r3.u64 = ctx.r5.u64;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    Call(ProcessConversion_82BC9D70, 0x82BCA2B4);
    ctx.r10.u64 = ctx.r3.u64 + ctx.r29.u64;
    ctx.r11.u64 = ctx.r28.u64 + ctx.r27.u64;
    ctx.r9.u64 = ctx.r10.u64 + ctx.r27.u64;
    ctx.cr0.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    ctx.r4.u64 = ctx.r11.u64 + 1;
    ctx.r10.u64 = 0;
    ctx.r7.u64 = 0;
    ctx.r5.u64 = 0;
    ctx.r11.u64 = 1;
    if (!ctx.cr0.gt) return;

    ctx.r6.u64 = ctx.r1.u64 + 80;
    do {
      ctx.r8.u64 = REX_LOAD_U32(ctx.r6.u32);
      ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
      if (ctx.cr6.gt) {
        const auto bin = ctx.r8.u64;
        ctx.r3.s64 = ctx.r11.s32 >> 1;
        ctx.r8.u64 = HalfScriptTableSize();
        ctx.r10.u64 += bin;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r8.s32, ctx.xer);
        if (ctx.cr6.gt) {
          ctx.r5.u64 = ctx.r11.u64;
          ctx.r7.u64 = ctx.r10.u64;
        }
      }
      ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r9.s32, ctx.xer);
      if (ctx.cr6.eq) break;
      ctx.r11.u64 = ctx.r11.u32 * 2u;
      ctx.r6.u64 += 4;
      ctx.r8.s64 = ctx.r11.s32 >> 1;
      ctx.r3.u64 = HalfScriptTableSize();
      ctx.cr6.compare<int32_t>(ctx.r3.s32, ctx.r9.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void RehashScriptTable() const {
    Enter(__savegprlr_25, 0x82BCA188, 256);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r4.u64;
    CountScriptTableArrayBuckets();
    CountScriptTableHashBuckets();
    SelectScriptTableArraySize();
    ctx.r6.u64 = ctx.r4.u64 - ctx.r7.u64;
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r3.u64 = ctx.r25.u64;
    Call(InsertElementAt_82BC9FD0, 0x82BCA334);
    Leave(__restgprlr_25, 256);
  }

  void MarkWhiteScriptObject(uint64_t collector, uint32_t resume) const {
    ctx.r11.u64 = fable2_ui_script_gc_read_mark(base, ctx.r4.u32);
    ctx.r10.u64 = ctx.r11.u32 & 3u;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = collector;
      Call(StateDispatch_82BCA7D8, resume);
    }
  }

  void MarkTaggedScriptObject(uint32_t value, PPCRegister& tag, uint64_t collector, uint32_t resume) const {
    tag.u64 = fable2_ui_script_value_tag(base, value);
    ctx.cr6.compare<int32_t>(tag.s32, 4, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r4.u64 = REX_LOAD_U32(value);
      MarkWhiteScriptObject(collector, resume);
    }
  }

  void MarkPrototypeConstantValues() const {
    constexpr uint32_t constants = 8;
    constexpr uint32_t constant_count = 40;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + constant_count);
    ctx.r5.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;

    ctx.r6.u64 = 0;
    do {
      ctx.r11.u64 = uint64_t{REX_LOAD_U32(ctx.r7.u32 + constants)} + ctx.r6.u64;
      MarkTaggedScriptObject(ctx.r11.u32, ctx.r10, ctx.r31.u64, 0x82BCAD10);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + constant_count);
      ++ctx.r5.u64;
      ctx.r6.u64 += 8;
      ctx.cr6.compare<int32_t>(ctx.r5.s32, ctx.r11.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void ClearPrototypeUpvalueNameMarks() const {
    constexpr uint32_t names = 28;
    constexpr uint32_t name_count = 36;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + name_count);
    ctx.r9.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;

    ctx.r11.u64 = 0;
    do {
      ctx.r10.u64 = REX_LOAD_U32(ctx.r7.u32 + names);
      ctx.r8.u64 = REX_LOAD_U32(ctx.r10.u32 + ctx.r11.u32);
      ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = ctx.r8.u64;
        ctx.r8.u64 = fable2_ui_script_gc_clear_white(base, ctx.r10.u32);
        ctx.r6.u64 = ctx.r8.u32 & ~3u;
      }
      ctx.r10.u64 = REX_LOAD_U32(ctx.r7.u32 + name_count);
      ++ctx.r9.u64;
      ctx.r11.u64 += 4;
      ctx.cr6.compare<int32_t>(ctx.r9.s32, ctx.r10.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void MarkNestedScriptPrototypes() const {
    constexpr uint32_t prototypes = 16;
    constexpr uint32_t prototype_count = 52;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + prototype_count);
    ctx.r5.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;

    ctx.r6.u64 = 0;
    do {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + prototypes);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r6.u32 + ctx.r11.u32);
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r10.u64;
        MarkWhiteScriptObject(ctx.r31.u64, 0x82BCADB0);
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + prototype_count);
      ++ctx.r5.u64;
      ctx.r6.u64 += 4;
      ctx.cr6.compare<int32_t>(ctx.r5.s32, ctx.r11.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void ClearPrototypeLocalNameMarks() const {
    constexpr uint32_t locals = 24;
    constexpr uint32_t local_count = 56;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + local_count);
    ctx.r9.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;

    ctx.r11.u64 = 0;
    do {
      ctx.r10.u64 = REX_LOAD_U32(ctx.r7.u32 + locals);
      ctx.r8.u64 = REX_LOAD_U32(ctx.r11.u32 + ctx.r10.u32);
      ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r6.u64 = ctx.r8.u64;
        ctx.r5.u64 = fable2_ui_script_gc_clear_white(base, ctx.r6.u32);
        ctx.r4.u64 = ctx.r5.u32 & ~3u;
      }
      ctx.r10.u64 = REX_LOAD_U32(ctx.r7.u32 + local_count);
      ++ctx.r9.u64;
      ctx.r11.u64 += 12;
      ctx.cr6.compare<int32_t>(ctx.r9.s32, ctx.r10.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void MarkScriptPrototype() const {
    EnterInline(96, false);
    ctx.r7.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = fable2_ui_script_gc_clear_white(base, ctx.r11.u32);
      ctx.r9.u64 = ctx.r10.u32 & ~3u;
    }
    MarkPrototypeConstantValues();
    ClearPrototypeUpvalueNameMarks();
    MarkNestedScriptPrototypes();
    ClearPrototypeLocalNameMarks();
    LeaveInline(96, false);
  }

  void MarkScriptClosure() const {
    EnterInline(96, false);
    ctx.r5.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + 12);
    MarkWhiteScriptObject(ctx.r31.u64, 0x82BCAE58);
    ctx.r11.u64 = REX_LOAD_U8(ctx.r5.u32 + 6);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    const bool is_native = !ctx.cr6.eq;
    if (!is_native) {
      ctx.r4.u64 = REX_LOAD_U32(ctx.r5.u32 + 16);
      MarkWhiteScriptObject(ctx.r31.u64, 0x82BCAEE4);
    }
    ctx.r11.u64 = REX_LOAD_U8(ctx.r5.u32 + 7);
    ctx.r6.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r7.u64 = ctx.r5.u64 + 20;
      do {
        if (is_native) {
          MarkTaggedScriptObject(ctx.r7.u32, ctx.r11, ctx.r31.u64, 0x82BCAEA0);
        } else {
          ctx.r4.u64 = REX_LOAD_U32(ctx.r7.u32);
          MarkWhiteScriptObject(ctx.r31.u64, 0x82BCAF14);
        }
        ctx.r11.u64 = REX_LOAD_U8(ctx.r5.u32 + 7);
        ++ctx.r6.u64;
        ctx.r7.u64 += is_native ? 8 : 4;
        ctx.cr6.compare<int32_t>(ctx.r6.s32, ctx.r11.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    LeaveInline(96, false);
  }

  void ShrinkScriptThreadStorage() const {
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
    ctx.r9.u64 = ctx.r6.u64 - ctx.r10.u64;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 20000, ctx.xer);
    ctx.xer.ca = ctx.r9.s32 < 0 && (ctx.r9.u32 & 7u);
    ctx.r30.s64 = ctx.r9.s32 >> 3;
    if (ctx.cr6.gt) return;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
    ctx.r9.u64 = 24;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
    ctx.r7.u64 = ctx.r10.u64 - ctx.r8.u64;
    ctx.r6.u64 = static_cast<uint32_t>(ctx.r7.s32 / 24);
    ctx.r5.u64 = ctx.r6.u32 * 4u;
    ctx.cr6.compare<int32_t>(ctx.r5.s32, ctx.r11.s32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 16, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r11.s64 >>= 1;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.xer.ca = false;
        ctx.r4.u64 = ctx.r11.u64;
        Call(ProcessAndProcessAndProcess159_82BCCDE0, 0x82BCB064);
      }
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
    ctx.r10.u64 = ctx.r30.u32 * 4u;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 90, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r11.s64 >>= 1;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.xer.ca = false;
        ctx.r4.u64 = ctx.r11.u64;
        Call(ProcessAndDispatchAndProcess5_82BCCD58, 0x82BCB08C);
      }
    }
  }

  void MarkScriptThread() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r5.u64 = ctx.r3.u64;
    MarkTaggedScriptObject(ctx.r31.u32 + 68, ctx.r11, ctx.r5.u64, 0x82BCAF80);

    const auto span = fable2_ui_script_gc_thread_extent(base, ctx.r31.u32);
    ctx.r8.u64 = span.top;
    ctx.r11.u64 = span.frame;
    ctx.r9.u64 = span.frame_end;
    ctx.r6.u64 = span.live_limit;
    if (span.walked_frames) ctx.r10.u64 = span.last_limit;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, ctx.r8.u32, ctx.xer);
    while (ctx.cr6.lt) {
      MarkTaggedScriptObject(ctx.r7.u32, ctx.r11, ctx.r5.u64, 0x82BCAFE8);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r7.u64 += 8;
      ctx.cr6.compare<uint32_t>(ctx.r7.u32, ctx.r11.u32, ctx.xer);
    }
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, ctx.r6.u32, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r11.u64 = 0;
      ctx.r7.u64 = fable2_ui_script_gc_clear_stack_tail(base, ctx.r7.u64, ctx.r6.u32);
      ctx.cr6.compare<uint32_t>(ctx.r7.u32, ctx.r6.u32, ctx.xer);
    }

    ShrinkScriptThreadStorage();
    LeaveInline(112, true);
  }

  bool ReadScriptTableWeakMode() const {
    ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) MarkWhiteScriptObject(ctx.r29.u64, 0x82BCAA94);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r3.u32 + 6);
    ctx.r10.u64 = ctx.r11.u32 & 8;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) return false;

    ctx.r4.u64 = 3;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r29.u32 + 172);
    Call(FindAndSetFlagBit_82BCD5E0, 0x82BCAABC);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) return false;

    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r4.u64 = 'k';
    ctx.r3.u64 = ctx.r11.u64 + 16;
    Call(FindChar_82CA3980, 0x82BCAAE4);
    ctx.r10.u64 = std::countl_zero(ctx.r3.u32);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r4.u64 = 'v';
    ctx.r9.u64 = uint32_t(ctx.r3.u32 == 0);
    ctx.r3.u64 = ctx.r11.u64 + 16;
    ctx.r28.u64 = ctx.r9.u64 ^ 1;
    Call(FindChar_82CA3980, 0x82BCAB00);
    ctx.r8.u64 = std::countl_zero(ctx.r3.u32);
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
    ctx.r7.u64 = uint32_t(ctx.r3.u32 == 0);
    ctx.r27.u64 = ctx.r7.u64 ^ 1;
    if (ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto weak = fable2_ui_script_gc_link_weak_table(base, ctx.r29.u32, ctx.r30.u32,
                                                           ctx.r28.u32, ctx.r27.u32);
      ctx.r10.u64 = weak.previous_mark;
      ctx.r11.u64 = ctx.r27.u32 << 1;
      ctx.r9.u64 = ctx.r11.u64 | ctx.r28.u64;
      ctx.r8.u64 = (ctx.r10.u64 << 32) | (ctx.r10.u32 & ~24u);
      ctx.r7.u64 = ctx.r9.u32 << 3;
      ctx.r6.u64 = (uint64_t{weak.previous_mark} << 32) | weak.mark;
      ctx.r4.u64 = weak.previous_table;
    }
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = 1;
        return true;
      }
    } else {
      ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    }
    return false;
  }

  void MarkScriptTableArray() const {
    ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
    ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r7.u64 = ctx.r6.u32 * 8u;
    do {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
      ctx.r7.u64 -= 8;
      --ctx.r6.u64;
      ctx.r11.u64 += ctx.r7.u64;
      MarkTaggedScriptObject(ctx.r11.u32, ctx.r10, ctx.r29.u64, 0x82BCABB4);
      ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
    } while (!ctx.cr6.eq);
  }

  void MarkScriptTableNodes() const {
    ctx.r11.u64 = REX_LOAD_U8(ctx.r30.u32 + 7);
    ctx.r10.u64 = 1;
    ctx.r6.u64 = fable2_ui_script_hash_power_of_two(ctx.r11.u8);
    ctx.cr0.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
    if (ctx.cr0.eq) return;

    ctx.r11.u64 = ctx.r6.u64 + uint64_t{ctx.r6.u32 * 4u};
    ctx.r31.u64 = 11;
    ctx.r5.u64 = ctx.r11.u32 * 4u;
    do {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
      ctx.r5.u64 -= 20;
      --ctx.r6.u64;
      ctx.r7.u64 = ctx.r11.u64 + ctx.r5.u64;
      ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r7.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r7.u32 + 8);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
        if (!ctx.cr6.lt) REX_STORE_U32(ctx.r7.u32 + 12, ctx.r31.u32);
      } else {
        ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          MarkTaggedScriptObject(ctx.r7.u32 + 8, ctx.r11, ctx.r29.u64, 0x82BCAC3C);
        }
        ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          MarkTaggedScriptObject(ctx.r7.u32, ctx.r11, ctx.r29.u64, 0x82BCAC6C);
        }
      }
      ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
    } while (!ctx.cr6.eq);
  }

  void MarkScriptTable() const {
    Enter(__savegprlr_27, 0x82BCAA60, 128);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r28.u64 = 0;
    ctx.r27.u64 = 0;
    if (!ReadScriptTableWeakMode()) {
      if (!ctx.r27.u32) MarkScriptTableArray();
      MarkScriptTableNodes();
      ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
      if (ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
      ctx.r3.u64 = !ctx.cr6.eq;
    }
    Leave(__restgprlr_27, 128);
  }

  void MarkScriptOpenUpvalues() const {
    ctx.r6.u64 = ctx.r31.u64 + 104;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 120);
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, ctx.r6.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_script_gc_read_mark(base, ctx.r7.u32);
      ctx.r10.u64 = ctx.r11.u32 & 4u;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.u64 &= 3u;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r11.u64 = REX_LOAD_U32(ctx.r7.u32 + 8);
          MarkTaggedScriptObject(ctx.r11.u32, ctx.r10, ctx.r31.u64, 0x82BCB93C);
        }
      }
      ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32 + 16);
      ctx.cr6.compare<uint32_t>(ctx.r7.u32, ctx.r6.u32, ctx.xer);
    }
  }

  void MarkScriptRegistryRoots() const {
    ctx.r10.u64 = fable2_ui_script_gc_read_mark(base, ctx.r26.u32);
    ctx.r9.u64 = ctx.r10.u32 & 3u;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r26.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(StateDispatch_82BCA7D8, 0x82BCB97C);
    }

    ctx.r7.u64 = ctx.r31.u64 + 124;
    ctx.r6.u64 = 9;
    do {
      ctx.r4.u64 = REX_LOAD_U32(ctx.r7.u32);
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) MarkWhiteScriptObject(ctx.r31.u64, 0x82BCB9A8);
      ctx.xer.ca = ctx.r6.u32 != 0;
      --ctx.r6.u64;
      ctx.cr0.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
      ctx.r7.u64 += 4;
    } while (!ctx.cr0.eq);
  }

  bool FindScriptFinalizer() const {
    ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 8);
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r5.u32 + 6);
    ctx.r10.u64 = ctx.r11.u32 & 4u;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) return false;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 16);
    ctx.r3.u64 = ctx.r5.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 168);
    Call(HashTable_Find3_821CF1D0, 0x82BCBA38);
    ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) return true;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r5.u32 + 6);
    ctx.r10.u64 = ctx.r11.u64 | 4u;
    REX_STORE_U8(ctx.r5.u32 + 6, ctx.r10.u8);
    return false;
  }

  void QueueScriptFinalizers() const {
    ctx.r27.u64 = 0;
    ctx.r28.u64 = REX_LOAD_U32(ctx.r26.u32 + 16);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r28.u32 + 100);
    ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r29.u64 = fable2_ui_script_gc_read_mark(base, ctx.r6.u32);
      ctx.r11.u64 = ctx.r29.u32 & 3u;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      bool pending = !ctx.cr6.eq;
      if (pending) {
        ctx.r11.u64 = ctx.r29.u32 & 8u;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        pending = ctx.cr6.eq;
      }
      if (!pending) {
        ctx.r30.u64 = ctx.r6.u64;
      } else if (FindScriptFinalizer()) {
        const auto link = fable2_ui_script_gc_queue_finalizer(base, ctx.r28.u32, ctx.r30.u32, ctx.r6.u32);
        ctx.r10.u64 = ctx.r29.u8;
        ctx.r9.u64 = link.next;
        ctx.r8.u64 = ctx.r10.u64 | 8;
        ctx.r27.u64 += uint64_t{link.bytes} + 24;
        ctx.r11.u64 = link.previous_tail;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r11.u64 = link.previous_head;
          ctx.r10.u64 = link.previous_tail;
        }
      } else {
        ctx.r11.u64 = fable2_ui_script_gc_read_mark(base, ctx.r6.u32);
        ctx.r30.u64 = ctx.r6.u64;
        ctx.r10.u64 = ctx.r11.u64 | 8u;
        REX_STORE_U8(ctx.r6.u32 + 5, ctx.r10.u8);
      }
      ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32);
      ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    }
  }

  void MarkPendingScriptFinalizers() const {
    ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    do {
      ctx.r7.u64 = REX_LOAD_U32(ctx.r7.u32);
      ctx.r3.u64 = ctx.r31.u64;
      const auto color = fable2_ui_script_gc_recolor_finalizer(base, ctx.r31.u32, ctx.r7.u32);
      ctx.r4.u64 = ctx.r7.u64;
      ctx.r10.u64 = color.previous;
      ctx.r11.u64 = color.merged;
      ctx.r9.u64 = (uint64_t{color.merged} << 32) | color.final_mark;
      Call(StateDispatch_82BCA7D8, 0x82BCBAEC);
      ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
      ctx.cr6.compare<uint32_t>(ctx.r7.u32, ctx.r8.u32, ctx.xer);
    } while (!ctx.cr6.eq);
  }

  void CompleteScriptMarking() const {
    Enter(__savegprlr_25, 0x82BCB8D8, 144);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r31.u64 = REX_LOAD_U32(ctx.r26.u32 + 16);
    MarkScriptOpenUpvalues();
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessNodeList_82BCB2A0, 0x82BCB950);
    ctx.r11.u64 = fable2_ui_script_gc_transfer_gray_list(base, ctx.r31.u32, 44);
    ctx.r25.u64 = 0;
    MarkScriptRegistryRoots();
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessNodeList_82BCB2A0, 0x82BCB9BC);
    ctx.r11.u64 = fable2_ui_script_gc_transfer_gray_list(base, ctx.r31.u32, 40);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessNodeList_82BCB2A0, 0x82BCB9D0);
    QueueScriptFinalizers();
    MarkPendingScriptFinalizers();
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessNodeList_82BCB2A0, 0x82BCBB00);
    ctx.r30.u64 = ctx.r3.u64 + ctx.r27.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
    Call(ProcessAndClearTypeFlag_82BCB300, 0x82BCBB0C);
    const auto sweep = fable2_ui_script_gc_start_sweep(base, ctx.r31.u32, ctx.r30.u64);
    ctx.r7.u64 = sweep.white;
    ctx.r11.u64 = ctx.r31.u64 + 28;
    ctx.r8.u64 = sweep.allocated;
    ctx.r10.u64 = 2;
    ctx.r5.u64 = ctx.r7.u64 ^ 3u;
    ctx.r6.u64 = ctx.r8.u64 - ctx.r30.u64;
    Leave(__restgprlr_25, 144);
  }

  void SweepScriptStringBucket() const {
    const auto bucket = fable2_ui_script_gc_next_bucket(base, ctx.r31.u32);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r10.u64 = bucket.storage;
    ctx.r5.s64 = -3;
    ctx.r9.u64 = bucket.next;
    ctx.r30.u64 = bucket.allocated;
    ctx.r11.u64 = bucket.offset;
    ctx.r4.u64 = ctx.r11.u64 + ctx.r10.u64;
    Call(ProcessStructure_Recursive_82BCB610, 0x82BCBBF8);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 24);
    ctx.r7.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.cr6.compare<int32_t>(ctx.r8.s32, ctx.r7.s32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r11.u64 = 3;
      REX_STORE_U8(ctx.r31.u32 + 21, ctx.r11.u8);
    }
    ApplyScriptGcSweepCost(10, ctx.r30.u64);
  }

  int64_t DivideScriptGcCount(int32_t input, unsigned shift, PPCRegister& floor) const {
    floor.s64 = input >> shift;
    const auto rounded = int64_t{input} / (int64_t{1} << shift);
    ctx.xer.ca = static_cast<uint32_t>(rounded) < floor.u32;
    return rounded;
  }

  void ShrinkScriptCollectorBuffers() const {
    ctx.r29.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 8);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
    ctx.r8.s64 = DivideScriptGcCount(ctx.r11.s32, 2, ctx.r9);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r8.u32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 64, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r4.s64 = DivideScriptGcCount(ctx.r11.s32, 1, ctx.r11);
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndDispatchAndAdjust_82BCD698, 0x82BCBC88);
      }
    }
    ctx.r5.u64 = REX_LOAD_U32(ctx.r29.u32 + 60);
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 64, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r28.u64 = ctx.r5.u32 >> 1;
      ctx.r11.s64 = -3;
      ctx.r10.u64 = ctx.r28.u64 + 1;
      ctx.r3.u64 = ctx.r30.u64;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.gt) {
        ReportTableAllocationError(11760, 0x82BCBCC8);
        ctx.r3.u64 = 0;
      } else {
        ctx.r6.u64 = ctx.r28.u64;
        ctx.r4.u64 = REX_LOAD_U32(ctx.r29.u32 + 52);
        Call(DispatchAndAdjustPos_8227BB58, 0x82BCBCB8);
      }
      REX_STORE_U32(ctx.r29.u32 + 52, ctx.r3.u32);
      REX_STORE_U32(ctx.r29.u32 + 60, ctx.r28.u32);
    }
    ctx.r11.u64 = 4;
    REX_STORE_U8(ctx.r31.u32 + 21, ctx.r11.u8);
  }

  void ApplyScriptGcSweepCost(uint32_t work, uint64_t prior) const {
    const auto debt = fable2_ui_script_gc_account_sweep(base, ctx.r31.u32, prior);
    ctx.r11.u64 = debt.delta;
    ctx.r3.u64 = work;
    ctx.r10.u64 = debt.total;
  }

  void SweepScriptObjectList() const {
    ctx.r5.u64 = 40;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 68);
    Call(ProcessStructure_Recursive_82BCB610, 0x82BCBC44);
    REX_STORE_U32(ctx.r31.u32 + 32, ctx.r3.u32);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ShrinkScriptCollectorBuffers();
    ApplyScriptGcSweepCost(400, ctx.r27.u64);
  }

  void RunScriptFinalizationStep() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r30.u64;
      Call(sub_82BCB6E0, 0x82BCBD10);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 72);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 100, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r11.u64 -= 100;
        REX_STORE_U32(ctx.r31.u32 + 72, ctx.r11.u32);
      }
      ctx.r3.u64 = 100;
    } else {
      ctx.r11.u64 = 0;
      REX_STORE_U8(ctx.r31.u32 + 21, 0);
      REX_STORE_U32(ctx.r31.u32 + 76, 0);
      ctx.r3.u64 = 0;
    }
  }

  void StepScriptCollector() const {
    Enter(__savegprlr_27, 0x82BCBB48, 128);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 21);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 4, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r3.u64 = 0;
      Leave(__restgprlr_27, 128);
      return;
    }
    const auto phase = ctx.r11.u32;
    ctx.r12.s64 = -2101542912 - 17544;
    ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + phase * 4);
    ctx.ctr.u64 = ctx.r0.u64;
    switch (phase) {
      case 0:
        Call(ProcessAndDispatchState_82BCB7E8, 0x82BCBB94);
        ctx.r3.u64 = 0;
        break;
      case 1:
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r3.u64 = ctx.r31.u64;
          Call(StateDispatch_82BCB0A8, 0x82BCBBB4);
        } else {
          Call(ProcessAndDispatchNodeList_82BCB8D0, 0x82BCBBC4);
          ctx.r3.u64 = 0;
        }
        break;
      case 2:
        SweepScriptStringBucket();
        break;
      case 3:
        SweepScriptObjectList();
        break;
      case 4:
        RunScriptFinalizationStep();
        break;
    }
    Leave(__restgprlr_27, 128);
  }

  void ReallocateScriptCallFrames() const {
    Enter(__savegprlr_29, 0x82BCCDE8, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r10.u64 = 178913280;
    ctx.r11.u64 = ctx.r30.u64 + 1;
    ctx.r9.u64 = ctx.r10.u64 | 43690;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r3.u64 = ctx.r31.u64;
      ReportTableAllocationError(11760, 0x82BCCE44);
      ctx.r3.u64 = 0;
    } else {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
      ctx.r10.u64 = ctx.r30.u64 + uint64_t{ctx.r30.u32 * 2u};
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r9.u64 = ctx.r11.u64 * 3u;
      ctx.r6.u64 = ctx.r10.u32 * 8u;
      ctx.r5.u64 = ctx.r9.u32 * 8u;
      Call(DispatchAndAdjustPos_8227BB58, 0x82BCCE30);
    }

    const auto count = fable2_ui_script_relocate_call_frames(base, ctx.r31.u32, ctx.r30.u64,
                                                            ctx.r29.u32, ctx.r3.u64);
    ctx.r8.u64 = count.delta;
    ctx.r7.u64 = count.words;
    ctx.r9.u64 = count.index * 2u;
    ctx.r6.u64 = uint64_t{count.index} + ctx.r9.u64;
    ctx.r10.u64 = uint64_t{ctx.r7.u32 * 8u} + ctx.r3.u64;
    ctx.r5.u64 = ctx.r10.u64 - 24;
    ctx.r11.u64 = ctx.r6.u32 * 8u;
    ctx.r4.u64 = ctx.r11.u64 + ctx.r3.u64;
    Leave(__restgprlr_29, 112);
  }

  void DispatchScriptDebugHook() const {
    Enter(__savegprlr_27, 0x82BCCF10, 240);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r27.u64 = REX_LOAD_U32(ctx.r31.u32 + 64);
    ctx.cr6.compare<uint32_t>(ctx.r27.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      Leave(__restgprlr_27, 240);
      return;
    }
    ctx.r11.u64 = REX_LOAD_U8(ctx.r31.u32 + 55);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      Leave(__restgprlr_27, 240);
      return;
    }
    const auto hook = fable2_ui_script_debug_event(base, ctx.r31.u32, ctx.r1.u32 + 80,
                                                 ctx.r4.u32, ctx.r5.u32);
    ctx.r11.u64 = hook.frame;
    ctx.r28.u64 = 0;
    ctx.r9.u64 = hook.stack;
    ctx.cr6.compare<int32_t>(ctx.r4.s32, 4, ctx.xer);
    ctx.r10.u64 = hook.top;
    ctx.r30.u64 = hook.top_delta;
    ctx.r8.u64 = hook.frame_limit;
    ctx.r29.u64 = hook.limit_delta;
    if (!ctx.cr6.eq) {
      ctx.r9.u64 = hook.frames;
      ctx.r8.u64 = 24;
      ctx.r7.u64 = hook.frame_delta;
      ctx.r6.u64 = hook.frame_index;
    }

    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    ctx.r10.u64 = ctx.r11.u64 - ctx.r10.u64;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 160, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 20, ctx.xer);
      ctx.r4.u64 = ctx.cr6.lt ? ctx.r11.u64 + 20 : ctx.r11.u32 * 2u;
      Call(ProcessAndDispatchAndProcess5_82BCCD58, 0x82BCCFA4);
    }

    const auto limit = fable2_ui_script_set_debug_event_limit(base, ctx.r31.u32);
    ctx.r11.u64 = limit.top;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r10.u64 = limit.frame;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r9.u64 = limit.frame_limit;
    ctx.ctr.u64 = ctx.r27.u64;
    ctx.lr = 0x82BCCFC8;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    const auto restored = fable2_ui_script_restore_debug_event_limit(base, ctx.r31.u32, ctx.r29.u64, ctx.r30.u64);
    ctx.r11.u64 = restored.stack;
    ctx.r6.u64 = restored.frame;
    ctx.r8.u64 = 1;
    ctx.r7.u64 = restored.limit_delta;
    ctx.r5.u64 = restored.top_delta;
    Leave(__restgprlr_27, 240);
  }

  void ResizeScriptInternTable() const {
    Enter(__savegprlr_28, 0x82BCD6A0, 128);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
    ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 21);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 2, ctx.xer);
    if (ctx.cr6.eq) {
      Leave(__restgprlr_28, 128);
      return;
    }
    ctx.r11.u64 = 1073676288;
    ctx.r10.u64 = ctx.r29.u64 + 1;
    ctx.r9.u64 = ctx.r11.u64 | 65535;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ReportTableAllocationError(11760, 0x82BCD6F4);
      ctx.r31.u64 = 0;
    } else {
      ctx.r6.u64 = ctx.r29.u32 * 4u;
      ctx.r5.u64 = 0;
      ctx.r4.u64 = 0;
      Call(DispatchAndAdjustPos_8227BB58, 0x82BCD6E0);
      ctx.r31.u64 = ctx.r3.u64;
    }
    ctx.r30.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
    ctx.cr6.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.u64 = ctx.r31.u64 + ctx.r29.u64 * 4;
      ctx.r10.u64 = 0;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      ctx.ctr.u64 = 0;
    }
    const auto resized = fable2_ui_script_rebucket_strings(base, ctx.r30.u32, ctx.r31.u32, ctx.r29.u64);
    ctx.r11.u64 = resized.old_count;
    ctx.r6.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r7.u64 = uint64_t{resized.old_count} * 4;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r11.s32, ctx.xer);
      if (resized.moved) {
        ctx.r8.u64 = ctx.r29.u64 - 1;
        ctx.r10.u64 = 0;
        ctx.r9.u64 = resized.last_offset;
      }
    }
    ctx.r3.u64 = ctx.r28.u64;
    ctx.r4.u64 = resized.old_table;
    ctx.r5.u64 = resized.old_count * 4u;
    Call(DispatchAndAdjustPos_8227BB58, 0x82BCD7A0);
    fable2_ui_script_publish_intern_table(base, ctx.r30.u32, ctx.r31.u32, ctx.r29.u32);
    Leave(__restgprlr_28, 128);
  }

  void CreateInternedScriptString() const {
    Enter(__savegprlr_26, 0x82BCD7B8, 176);
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r10.s64 = -19;
    ctx.r11.u64 = ctx.r30.u64 + 1;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r6.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.gt) ReportTableAllocationError(11760, 0x82BCD7E8);
    ctx.r6.u64 = ctx.r30.u64 + 17;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r29.u64;
    Call(DispatchAndAdjustPos_8227BB58, 0x82BCD7FC);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = 4;
    ctx.r27.u64 = 0;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r3.u64 = ctx.r31.u64 + 16;
    const auto header = fable2_ui_script_initialize_intern_string(base, ctx.r29.u32, ctx.r31.u32,
                                                                ctx.r30.u32, ctx.r28.u32);
    ctx.r10.u64 = header.globals;
    ctx.r9.u64 = header.mark;
    ctx.r8.u64 = ctx.r9.u32 & 3u;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BCD838);

    const auto inserted = fable2_ui_script_link_intern_string(base, ctx.r29.u32, ctx.r31.u32,
                                                            ctx.r30.u32, ctx.r28.u64);
    ctx.r7.u64 = ctx.r31.u64 + ctx.r30.u64;
    ctx.r6.u64 = inserted.globals;
    ctx.r5.u64 = inserted.buckets;
    ctx.r4.u64 = inserted.mask;
    ctx.r3.u64 = inserted.bucket;
    ctx.r9.u64 = inserted.buckets;
    ctx.r10.u64 = inserted.capacity;
    ctx.r11.u64 = inserted.count;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.u64 = 1073676288;
      ctx.r9.u64 = ctx.r11.u64 | 65534;
      ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r9.s32, ctx.xer);
      if (!ctx.cr6.gt) {
        ctx.r4.u64 = ctx.r10.u32 * 2u;
        ctx.r3.u64 = ctx.r29.u64;
        Call(ProcessAndDispatchAndAdjust_82BCD698, 0x82BCD89C);
      }
    }
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_26, 176);
  }

  bool HasScriptEqualityMetamethod(PPCRegister& table, uint32_t resume) const {
    ctx.cr6.compare<uint32_t>(table.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r11.u64 = REX_LOAD_U8(table.u32 + 6);
    ctx.r10.u64 = ctx.r11.u32 & 16u;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) return false;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
    ctx.r4.u64 = 4;
    ctx.r3.u64 = table.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 176);
    Call(FindAndSetFlagBit_82BCD5E0, resume);
    return true;
  }

  void FindSharedScriptEqualityMetamethod() const {
    Enter(__savegprlr_28, 0x82BCC110, 128);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r5.u64;
    bool shared = HasScriptEqualityMetamethod(ctx.r31, 0x82BCC14C);
    if (shared) {
      ctx.r28.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
      shared = !ctx.cr6.eq;
      if (shared) {
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r30.u32, ctx.xer);
        if (!ctx.cr6.eq) {
          shared = HasScriptEqualityMetamethod(ctx.r30, 0x82BCC194);
          if (shared) {
            ctx.r4.u64 = ctx.r3.u64;
            ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
            shared = !ctx.cr6.eq;
            if (shared) {
              ctx.r3.u64 = ctx.r28.u64;
              Call(SwitchDispatch_82BC8260, 0x82BCC1A8);
              ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
              shared = !ctx.cr6.eq;
            }
          }
        }
      }
    }
    ctx.r3.u64 = shared ? ctx.r28.u64 : 0;
    Leave(__restgprlr_28, 128);
  }

  void InvokeScriptOrderingMetamethod() const {
    Enter(__savegprlr_28, 0x82BCC1C8, 128);
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r5.u64;
    const auto method = fable2_ui_script_find_metamethod(base, ctx.r31.u32, ctx.r29.u32, ctx.r6.u32);
    if (method.object_table) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32);
    } else {
      ctx.r11.u64 = uint64_t{fable2_ui_script_value_tag(base, ctx.r29.u32)} + 31;
      ctx.r10.u64 = method.type_table;
      ctx.r9.u64 = method.type_offset;
    }
    ctx.r3.u64 = method.table;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r30.s64 = kNoValue;
    } else {
      ctx.r11.u64 = ctx.r6.u64 + 40;
      ctx.r10.u64 = method.registry;
      ctx.r9.u64 = method.key_offset;
      ctx.r4.u64 = method.key;
      Call(HashTable_Find3_821CF1D0, 0x82BCC224);
      ctx.r30.u64 = ctx.r3.u64;
    }
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r30.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    bool compatible = !ctx.cr6.eq;
    if (compatible) {
      ctx.r5.u64 = ctx.r6.u64;
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BCD638, 0x82BCC25C);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r30.u64;
      Call(SwitchDispatch_82BC8260, 0x82BCC268);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      compatible = !ctx.cr6.eq;
    }
    if (!compatible) {
      ctx.r3.s64 = -1;
    } else {
      ctx.r7.u64 = ctx.r28.u64;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r6.u64 = ctx.r29.u64;
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess97_82BCBF50, 0x82BCC288);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r10.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      bool result = !ctx.cr6.eq;
      if (result) {
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 1, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r11.u64 = REX_LOAD_U32(ctx.r10.u32);
          ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
          result = !ctx.cr6.eq;
        }
      }
      ctx.r3.u64 = result;
    }
    Leave(__restgprlr_28, 128);
  }

  void CompareScriptLessOrEqual() const {
    Enter(__savegprlr_29, 0x82BCC2D0, 112);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r31.u32);
    ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r30.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
    bool resolved = ctx.cr6.eq;
    if (resolved) {
      const auto tag = ctx.r11.s32;
      ctx.cr6.compare<int32_t>(tag, 3, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.fpscr.disableFlushMode();
        ctx.f0.f64 = double(std::bit_cast<float>(REX_LOAD_U32(ctx.r31.u32)));
        ctx.f13.f64 = double(std::bit_cast<float>(REX_LOAD_U32(ctx.r30.u32)));
        ctx.cr6.compare(ctx.f0.f64, ctx.f13.f64);
        ctx.r3.u64 = !ctx.cr6.gt;
      } else {
        ctx.cr6.compare<int32_t>(tag, 4, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32);
          ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
          Call(sub_82A301A0, 0x82BCC32C);
          ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
          ctx.r3.u64 = !ctx.cr6.gt;
        } else {
          ctx.r6.u64 = 14;
          ctx.r5.u64 = ctx.r30.u64;
          ctx.r4.u64 = ctx.r31.u64;
          ctx.r3.u64 = ctx.r29.u64;
          Call(sub_82BCC1C0, 0x82BCC358);
          ctx.cr6.compare<int32_t>(ctx.r3.s32, -1, ctx.xer);
          if (ctx.cr6.eq) {
            ctx.r6.u64 = 13;
            ctx.r5.u64 = ctx.r31.u64;
            ctx.r4.u64 = ctx.r30.u64;
            ctx.r3.u64 = ctx.r29.u64;
            Call(sub_82BCC1C0, 0x82BCC374);
            ctx.cr6.compare<int32_t>(ctx.r3.s32, -1, ctx.xer);
            resolved = !ctx.cr6.eq;
            if (resolved) {
              ctx.r11.u64 = std::countl_zero(ctx.r3.u32);
              ctx.r3.u64 = ctx.r3.u32 == 0;
            }
          }
        }
      }
    }
    if (!resolved) {
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r29.u64;
      Call(sub_82BC9708, 0x82BCC39C);
    }
    Leave(__restgprlr_29, 112);
  }

  void ApplyScriptArithmetic() const {
    ctx.r11.u64 = ctx.r27.u64 - 5;
    ctx.fpscr.disableFlushMode();
    ctx.f31.f64 = double(std::bit_cast<float>(REX_LOAD_U32(ctx.r28.u32)));
    ctx.f30.f64 = double(std::bit_cast<float>(REX_LOAD_U32(ctx.r3.u32)));
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 6, ctx.xer);
    if (ctx.cr6.gt) return;
    const auto operation = ctx.r11.u32;
    ctx.r12.s64 = -2101542912 - 15320;
    ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + operation * 4);
    ctx.ctr.u64 = ctx.r0.u64;
    ctx.fpscr.disableFlushMode();
    double value;
    switch (operation) {
      case 4:
        ctx.f1.f64 = fable2_ui_script_arithmetic(3, ctx.f31.f64, ctx.f30.f64);
        Call(ComputeWrapped_8222C3E8, 0x82BCC4CC);
        ctx.fpscr.disableFlushMode();
        ctx.f0.f64 = fable2_ui_script_arithmetic_remainder(ctx.f31.f64, ctx.f30.f64, ctx.f1.f64);
        ctx.f13.f64 = double(float(ctx.f0.f64));
        value = ctx.f13.f64;
        break;
      case 5:
        ctx.f2.f64 = ctx.f30.f64;
        ctx.f1.f64 = ctx.f31.f64;
        Call(ProcessAndProcessAndProcess504_821FE378, 0x82BCC4FC);
        ctx.fpscr.disableFlushMode();
        ctx.f0.f64 = double(float(ctx.f1.f64));
        value = ctx.f0.f64;
        break;
      default:
        ctx.f0.f64 = fable2_ui_script_arithmetic(operation, ctx.f31.f64, ctx.f30.f64);
        value = ctx.f0.f64;
        break;
    }
    ctx.r11.u64 = 3;
    fable2_ui_write_script_value(base, ctx.r30.u32, std::bit_cast<uint32_t>(float(value)), ctx.r11.u32);
  }

  void ApplyScriptArithmeticMetamethod() const {
    ctx.r7.u64 = ctx.r27.u64;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r26.u64;
    Call(sub_82BCC038, 0x82BCC554);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) return;
    ctx.r4.u64 = ctx.r1.u64 + 96;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndCheckAndProcess3_82BCBD48, 0x82BCC568);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ctx.r29.u64 = ctx.r31.u64;
    ctx.r11.s64 = kScriptErrors;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r5.u64 = ctx.r11.u64 + 11656;
    ctx.r3.u64 = ctx.r26.u64;
    Call(sub_82BC9640, 0x82BCC588);
  }

  void EvaluateScriptArithmetic() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_26, 0x82BCC3B0);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 72, ctx.f30.u64);
    REX_STORE_U64(ctx.r1.u32 - 64, ctx.f31.u64);
    Frame(176);
    ctx.r31.u64 = ctx.r5.u64;
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r29.u64 = ctx.r6.u64;
    ctx.r27.u64 = ctx.r7.u64;
    Call(ProcessAndCheckAndProcess3_82BCBD48, 0x82BCC3DC);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    bool numeric = !ctx.cr6.eq;
    if (numeric) {
      ctx.r4.u64 = ctx.r1.u64 + 88;
      ctx.r3.u64 = ctx.r29.u64;
      Call(ProcessAndCheckAndProcess3_82BCBD48, 0x82BCC3F4);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      numeric = !ctx.cr6.eq;
    }
    if (numeric) {
      ApplyScriptArithmetic();
    } else {
      ApplyScriptArithmeticMetamethod();
    }
    ctx.fpscr.disableFlushMode();
    ctx.f30.u64 = REX_LOAD_U64(ctx.r1.u32 + 104);
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 + 112);
    Leave(__restgprlr_26, 176);
  }

  void RecolorClosedUpvalue(PPCRegister& mark) const {
    ctx.r10.u64 = REX_LOAD_U8(ctx.r10.u32 + 20);
    ctx.r10.u64 = (ctx.r9.u32 & 0xf8u) | (ctx.r10.u32 & 7u);
    mark.u64 = (ctx.r10.u64 << 32) | (ctx.r10.u32 & ~4u);
    REX_STORE_U8(ctx.r11.u32 + 5, mark.u8);
  }

  void MarkClosedScriptUpvalue() const {
    ctx.r8.u64 = REX_LOAD_U8(ctx.r10.u32 + 21);
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 1, ctx.xer);
    if (!ctx.cr6.eq) {
      RecolorClosedUpvalue(ctx.r9);
      return;
    }
    ctx.r9.u64 = (ctx.r9.u32 & 0xffu) | 4u;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
    REX_STORE_U8(ctx.r11.u32 + 5, ctx.r9.u8);
    ctx.r8.u64 = fable2_ui_script_value_tag(base, ctx.r10.u32);
    ctx.cr6.compare<int32_t>(ctx.r8.s32, 4, ctx.xer);
    if (ctx.cr6.lt) return;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r10.u32);
    ctx.r10.u64 = fable2_ui_script_gc_read_mark(base, ctx.r4.u32);
    ctx.r8.u64 = ctx.r10.u32 & 3u;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r10.u64 = ctx.r9.u32 & 4u;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return;

    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r10.u64 = REX_LOAD_U8(ctx.r3.u32 + 21);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 1, ctx.xer);
    if (ctx.cr6.eq) {
      Call(StateDispatch_82BCA7D8, 0x82BCC83C);
    } else {
      ctx.r10.u64 = ctx.r3.u64;
      ctx.r9.u64 = fable2_ui_script_gc_read_mark(base, ctx.r11.u32);
      RecolorClosedUpvalue(ctx.r8);
    }
  }

  void CloseScriptUpvalues() const {
    Enter(__savegprlr_29, 0x82BCC6F8, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r30.u32, ctx.xer);
      if (ctx.cr6.lt) break;
      const auto head = fable2_ui_script_pop_open_upvalue(base, ctx.r31.u32, ctx.r29.u32, ctx.r11.u32);
      ctx.r10.u64 = ctx.r11.u64 + 12;
      ctx.r9.u64 = head.white;
      ctx.r8.u64 = head.mark;
      ctx.r7.u64 = head.mark & 3u;
      ctx.r6.u64 = ctx.r7.u64 & ~ctx.r9.u64;
      ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r10.u32, ctx.xer);
        if (!ctx.cr6.eq) {
          const auto link = fable2_ui_script_unlink_open_upvalue(base, ctx.r11.u32);
          ctx.r9.u64 = link.previous;
          ctx.r8.u64 = link.next;
          ctx.r7.u64 = link.next_after;
        }
        ctx.r6.u64 = 0;
        ctx.r5.u64 = 20;
        ctx.r4.u64 = ctx.r11.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(DispatchAndAdjustPos_8227BB58, 0x82BCC780);
      } else {
        const auto closed = fable2_ui_script_close_upvalue(base, ctx.r31.u32, ctx.r11.u32);
        ctx.r7.u64 = closed.previous;
        ctx.r6.u64 = closed.next;
        ctx.r5.u64 = closed.source;
        ctx.r4.u64 = closed.value;
        ctx.r3.u64 = closed.tag;
        ctx.r10.u64 = closed.globals;
        ctx.r9.u64 = closed.mark;
        ctx.r8.u64 = closed.mark & 4u;
        ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r8.u64 = closed.mark & 3u;
          ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
          if (ctx.cr6.eq) MarkClosedScriptUpvalue();
        }
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 84);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    }
    Leave(__restgprlr_29, 112);
  }

  void ReleasePrototypeArray(uint32_t pointer_field, uint32_t count_field, uint32_t stride,
                             uint32_t resume, PPCRegister& count) const {
    const auto array = fable2_ui_script_prototype_array(base, ctx.r30.u32, pointer_field, count_field, stride);
    count.u64 = array.count;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = array.buffer;
    ctx.r5.u64 = array.bytes;
    ctx.r6.u64 = 0;
    Call(DispatchAndAdjustPos_8227BB58, resume);
  }

  void ReleaseScriptPrototype() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ReleasePrototypeArray(12, 44, 4, 0x82BCC9A0, ctx.r11);
    ReleasePrototypeArray(16, 52, 4, 0x82BCC9B8, ctx.r10);
    ReleasePrototypeArray(8, 40, 8, 0x82BCC9D0, ctx.r9);
    ReleasePrototypeArray(20, 48, 4, 0x82BCC9E8, ctx.r8);
    const auto locals = fable2_ui_script_prototype_array(base, ctx.r30.u32, 24, 56, 12);
    ctx.r11.u64 = locals.count;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = locals.buffer;
    ctx.r10.u64 = locals.count * 2u;
    ctx.r6.u64 = 0;
    ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
    ctx.r5.u64 = locals.bytes;
    Call(DispatchAndAdjustPos_8227BB58, 0x82BCCA08);
    ReleasePrototypeArray(28, 36, 4, 0x82BCCA20, ctx.r5);
    ctx.r6.u64 = 0;
    ctx.r5.u64 = 76;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(DispatchAndAdjustPos_8227BB58, 0x82BCCA34);
    LeaveInline(112, true);
  }

  void SetScriptErrorObject() const {
    EnterInline(112, true);
    ctx.r11.u64 = ctx.r4.u64 - 2;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r5.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 3, ctx.xer);
    if (!ctx.cr6.gt) {
      const auto kind = ctx.r11.u32;
      ctx.r12.s64 = -2101542912 - 13576;
      ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + kind * 4);
      ctx.ctr.u64 = ctx.r0.u64;
      if (kind < 2) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
        const auto copy = fable2_ui_copy_script_value(base, ctx.r31.u32, ctx.r11.u32 - 8);
        ctx.r10.u64 = copy.payload;
        ctx.r9.u64 = copy.kind;
      } else {
        ctx.r11.s64 = kScriptErrors;
        ctx.r3.u64 = ctx.r30.u64;
        if (kind == 2) {
          ctx.r5.u64 = 17;
          ctx.r4.u64 = ctx.r11.u64 + 8176;
          Call(ComputeHash_8227BA30, 0x82BCCB1C);
        } else {
          ctx.r5.u64 = 23;
          ctx.r4.u64 = ctx.r11.u64 + 11800;
          Call(ComputeHash_8227BA30, 0x82BCCB40);
        }
        ctx.r10.u64 = 4;
        fable2_ui_write_script_value(base, ctx.r31.u32, ctx.r3.u32, ctx.r10.u32);
      }
    }
    ctx.r11.u64 = ctx.r31.u64 + 8;
    REX_STORE_U32(ctx.r30.u32 + 8, ctx.r11.u32);
    LeaveInline(112, true);
  }

  void AllocateScriptPrototype() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r6.u64 = 76;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.ctr.u64 = ctx.r11.u64;
    ctx.lr = 0x82BCC8C0;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = 4;
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BCC8D4);
    }
    const auto result = fable2_ui_script_initialize_prototype(base, ctx.r30.u32, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = result.allocated;
    ctx.r11.u64 = 0;
    ctx.r9.u64 = 9;
    ctx.r8.u64 = result.globals;
    ctx.r7.u64 = result.previous;
    ctx.r6.u64 = result.mark;
    ctx.r5.u64 = ctx.r6.u32 & 3u;
    LeaveInline(112, true);
  }

  void RunScriptPanicCallback() const {
    ctx.r11.u64 = fable2_ui_script_prepare_panic_stack(base, ctx.r31.u32);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32);
    Call(ProcessAndIterateLinkedList_82BCC6F0, 0x82BCCBF0);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    Call(ProcessAndProcessAndProcess157_82BCCAB8, 0x82BCCC00);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
    ctx.r30.u64 = 0;
    ctx.r10.u64 = 1;
    REX_STORE_U16(ctx.r31.u32 + 52, 0);
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 20000, ctx.xer);
    REX_STORE_U8(ctx.r31.u32 + 55, 1);
    if (ctx.cr6.gt) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
      ctx.r10.u64 = 24;
      ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
      ctx.r8.u64 = ctx.r11.u64 - ctx.r9.u64;
      ctx.r11.u64 = static_cast<uint32_t>(ctx.r8.s32 / 24);
      ctx.r7.u64 = ctx.r11.u64 + 1;
      ctx.cr6.compare<int32_t>(ctx.r7.s32, 20000, ctx.xer);
      if (ctx.cr6.lt) {
        ctx.r4.u64 = 20000;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess159_82BCCDE0, 0x82BCCC48);
      }
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r3.u64 = ctx.r31.u64;
    REX_STORE_U32(ctx.r31.u32 + 96, 0);
    REX_STORE_U32(ctx.r31.u32 + 92, 0);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 88);
    ctx.ctr.u64 = ctx.r10.u64;
    ctx.lr = 0x82BCCC64;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void RaiseScriptRuntimeFailure() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      REX_STORE_U32(ctx.r11.u32 + 1360, ctx.r30.u32);
      ctx.r4.u64 = 1;
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 92);
      ctx.r3.u64 = ctx.r11.u64 + 16;
      ctx.lr = 0x82BCCBC4;
      ppc_longjmp(ctx.r3.u32, ctx.r4.s32);
    }
    REX_STORE_U8(ctx.r31.u32 + 6, ctx.r30.u8);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r10.u32 + 88);
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) RunScriptPanicCallback();
    ctx.r3.u64 = 1;
    Call(sub_82CA9798, 0x82BCCC6C);
  }

  void GrowScriptCallFrames() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 20000, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r4.u64 = 5;
      Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BCCEC0);
    } else {
      ctx.r4.u64 = ctx.r11.u32 * 2u;
      Call(ProcessAndProcessAndProcess159_82BCCDE0, 0x82BCCECC);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 48);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 20000, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r3.u64 = ctx.r31.u64;
        ReportTableAllocationError(11824, 0x82BCCEE8);
      }
    }
    ctx.r3.u64 = fable2_ui_script_advance_call_frame(base, ctx.r31.u32);
    ctx.r11.u64 = ctx.r3.u64 - 24;
    LeaveInline(96, false);
  }

  void AddScriptTailTableValues() const {
    ctx.r11.s64 = kScriptConstants;
    ctx.r23.u64 = 3;
    ctx.r25.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r24.s32, 0, ctx.xer);
    ctx.r26.s64 = kNoValue;
    if (ctx.cr6.gt) {
      ctx.r11.u64 = 0 - ctx.r24.u64;
      ctx.r30.u64 = 1;
      ctx.r29.u64 = ctx.r11.u32 * 8u;
      ctx.r27.u64 = ctx.r24.u64;
      do {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r25.u64;
        ctx.r28.u64 = ctx.r29.u64 + ctx.r11.u64;
        Call(ElementAccess_821E1498, 0x82BCD0C0);
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r26.u32, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r11.s64 = ctx.r30.s32;
          REX_STORE_U32(ctx.r1.u32 + 84, ctx.r23.u32);
          ctx.r5.u64 = ctx.r1.u64 + 80;
          REX_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
          ctx.fpscr.disableFlushMode();
          ctx.f0.u64 = ctx.r11.u64;
          ctx.f13.f64 = double(ctx.f0.s64);
          ctx.r4.u64 = ctx.r25.u64;
          ctx.f12.f64 = float(ctx.f13.f64);
          REX_STORE_U32(ctx.r1.u32 + 80, std::bit_cast<uint32_t>(float(ctx.f12.f64)));
          ctx.r3.u64 = ctx.r31.u64;
          Call(StateDispatch3_82BCA3E8, 0x82BCD0F4);
        }
        ctx.xer.ca = ctx.r27.u32 != 0;
        --ctx.r27.u64;
        ctx.cr0.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
        ctx.r29.u64 += 8;
        ++ctx.r30.u64;
        const auto value = fable2_ui_copy_script_value(base, ctx.r3.u32, ctx.r28.u32);
        ctx.r11.u64 = value.payload;
        ctx.r10.u64 = value.kind;
      } while (!ctx.cr0.eq);
    }
    ctx.r11.s64 = kScriptErrors;
    ctx.r5.u64 = 1;
    ctx.r4.u64 = ctx.r11.u64 + 7976;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ComputeHash_8227BA30, 0x82BCD128);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r25.u64;
    Call(HashTable_Find3_821CF1D0, 0x82BCD134);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r26.u32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = 4;
      ctx.r5.u64 = ctx.r1.u64 + 80;
      fable2_ui_write_script_value(base, ctx.r5.u32, ctx.r4.u32, ctx.r11.u32);
      ctx.r4.u64 = ctx.r25.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(StateDispatch3_82BCA3E8, 0x82BCD158);
    }
    ctx.r11.s64 = ctx.r24.s32;
    REX_STORE_U32(ctx.r3.u32 + 4, ctx.r23.u32);
    REX_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r11.u64;
    ctx.f13.f64 = double(ctx.f0.s64);
    ctx.f12.f64 = float(ctx.f13.f64);
    REX_STORE_U32(ctx.r3.u32, std::bit_cast<uint32_t>(float(ctx.f12.f64)));
  }

  void PrepareScriptArguments() const {
    Enter(__savegprlr_20, 0x82BCD000, 208);
    ctx.r21.u64 = REX_LOAD_U8(ctx.r4.u32 + 73);
    ctx.r22.u64 = ctx.r5.u64;
    ctx.r20.u64 = 0;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r25.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r22.s32, ctx.r21.s32, ctx.xer);
    if (ctx.cr6.lt) {
      const uint64_t needed = ctx.r21.u64 - ctx.r22.u64;
      ctx.r22.u64 += needed;
      const auto next = fable2_ui_script_append_nil_values(base, ctx.r31.u32, static_cast<uint32_t>(needed));
      ctx.r9.u64 = next;
      ctx.r10.u64 = next - 8;
      ctx.r11.u64 = 0;
      ctx.xer.ca = true;
      ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
    }

    ctx.r11.u64 = REX_LOAD_U8(ctx.r4.u32 + 74);
    ctx.r10.u64 = ctx.r11.u32 & 4u;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r24.u64 = ctx.r22.u64 - ctx.r21.u64;
      CollectIfNeeded(0x82BCD074);
      ctx.r5.u64 = 1;
      ctx.r4.u64 = ctx.r24.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAdjustPosition_82BCA340, 0x82BCD084);
      AddScriptTailTableValues();
    }

    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r11.u64 = ctx.r22.u32 * 8u;
    ctx.cr6.compare<int32_t>(ctx.r21.s32, 0, ctx.xer);
    ctx.r11.u64 = ctx.r3.u64 - ctx.r11.u64;
    if (ctx.cr6.gt) {
      const auto moved = fable2_ui_script_move_fixed_arguments(base, ctx.r31.u32, ctx.r11.u64, ctx.r21.u32);
      ctx.r11.u64 = moved.source_end + 4;
      ctx.r9.u64 = 0;
      ctx.r10.u64 = moved.next - 8;
      ctx.r8.u64 = moved.next;
      ctx.r7.u64 = moved.payload;
      ctx.r6.u64 = moved.tag;
      ctx.xer.ca = true;
      ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
    }

    ctx.cr6.compare<uint32_t>(ctx.r25.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto table = fable2_ui_script_push_tail_table(base, ctx.r31.u32, ctx.r25.u32);
      ctx.r11.u64 = table - 8;
      ctx.r10.u64 = 5;
      ctx.r9.u64 = table;
    }
    Leave(__restgprlr_20, 208);
  }

  void GrowScriptStackIfNeeded(uint32_t resume, PPCRegister& bytes) const {
    ctx.cr6.compare<int32_t>(bytes.s32, 8, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 1, ctx.xer);
      ctx.r4.u64 = ctx.cr6.lt ? ctx.r11.u64 + 1 : ctx.r11.u32 * 2u;
      Call(ProcessAndDispatchAndProcess5_82BCCD58, resume);
    }
  }

  void ResolveScriptCallable() const {
    Enter(__savegprlr_28, 0x82BCD1F0, 128);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    const auto method = fable2_ui_script_find_metamethod(base, ctx.r31.u32, ctx.r30.u32, 16);
    if (method.object_table) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32);
    } else {
      ctx.r11.u64 = uint64_t{fable2_ui_script_value_tag(base, ctx.r30.u32)} + 31;
      ctx.r10.u64 = method.type_table;
      ctx.r9.u64 = method.type_offset;
    }
    ctx.r3.u64 = method.table;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r29.s64 = kNoValue;
    } else {
      ctx.r11.u64 = method.registry;
      ctx.r4.u64 = method.key;
      Call(HashTable_Find3_821CF1D0, 0x82BCD240);
      ctx.r29.u64 = ctx.r3.u64;
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r29.u32);
    ctx.r28.u64 = ctx.r30.u64 - ctx.r11.u64;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 6, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r5.u64 = ctx.r11.u64 + 11116;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC9640, 0x82BCD278);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
    if (ctx.cr6.gt) {
      const auto moved = fable2_ui_script_shift_call_arguments(base, ctx.r30.u64, ctx.r11.u64);
      ctx.r9.u64 = moved.payload;
      ctx.r8.u64 = moved.kind;
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r9.u64 = ctx.r11.u64 - ctx.r10.u64;
    GrowScriptStackIfNeeded(0x82BCD2D4, ctx.r9);

    const auto inserted = fable2_ui_script_insert_call_method(base, ctx.r31.u32, ctx.r28.u64, ctx.r29.u32);
    ctx.r11.u64 = inserted.next;
    ctx.r10.u64 = inserted.stack;
    ctx.r3.u64 = inserted.position;
    ctx.r9.u64 = inserted.payload;
    ctx.r8.u64 = inserted.tag;
    Leave(__restgprlr_28, 128);
  }

  void ResumeScriptState() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.u64 = REX_LOAD_U8(ctx.r31.u32 + 6);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r4.u64 -= 8;
      Call(ProcessState_8219F010, 0x82BCD330);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        LeaveInline(96, false);
        return;
      }
    } else {
      ctx.r10.u64 = 0;
      REX_STORE_U8(ctx.r31.u32 + 6, 0);
      ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
      ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32);
      ctx.r7.u64 = REX_LOAD_U8(ctx.r8.u32 + 6);
      ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessState2_8219EEC0, 0x82BCD360);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 20);
          ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
          REX_STORE_U32(ctx.r31.u32 + 8, ctx.r10.u32);
        }
      } else {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32);
        REX_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
      }
    }
    const auto frame = fable2_ui_script_active_call_frame(base, ctx.r31.u32);
    ctx.r11.u64 = frame.active;
    ctx.r10.u64 = 24;
    ctx.r9.u64 = frame.frames;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r8.u64 = frame.delta;
    ctx.r4.u64 = frame.index;
    Call(ProcessAndDispatchElements_822DF280, 0x82BCD39C);
    LeaveInline(96, false);
  }

  bool AllocateRootScriptUpvalue() const {
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r6.u64 = 20;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 16);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 12);
    ctx.ctr.u64 = ctx.r11.u64;
    ctx.lr = 0x82BCD528;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) return false;
    const auto cell = fable2_ui_script_create_root_upvalue(base, ctx.r31.u32, ctx.r29.u32, ctx.r3.u32, ctx.r28.u32);
    ctx.r10.u64 = cell.allocated;
    ctx.r11.u64 = ctx.r3.u64 + 12;
    ++ctx.r30.u64;
    ctx.r9.u64 = cell.globals;
    ctx.r8.u64 = cell.previous;
    ctx.r7.u64 = cell.mark;
    ctx.r6.u64 = cell.mark & 3u;
    ctx.r28.u64 += 4;
    ctx.r5.u64 = REX_LOAD_U8(ctx.r27.u32 + 72);
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r5.s32, ctx.xer);
    return true;
  }

  void LoadRootScriptClosure() const {
    Enter(__savegprlr_24, 0x82BCD468, 160);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32);
    Call(ProcessAndQueryAndAdvance_82A2C6E0, 0x82BCD47C);
    ctx.r29.u64 = ctx.r3.u64;
    CollectIfNeeded(0x82BCD49C);
    ctx.cr6.compare<int32_t>(ctx.r29.s32, 27, ctx.xer);
    ctx.r11.s64 = -2101477376 + (ctx.cr6.eq ? -9336 : -5352);
    ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
    ctx.r5.u64 = ctx.r30.u64 + 4;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.ctr.u64 = ctx.r11.u64;
    ctx.lr = 0x82BCD4D0;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 68);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = REX_LOAD_U8(ctx.r27.u32 + 72);
    Call(CreateDescriptorNode_82BCC598, 0x82BCD4E4);
    ctx.r24.u64 = ctx.r3.u64;
    ctx.r25.u64 = 0;
    ctx.r30.u64 = 0;
    REX_STORE_U32(ctx.r24.u32 + 16, ctx.r27.u32);
    ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32 + 72);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r28.u64 = ctx.r24.u64 + 20;
      ctx.r26.u64 = 10;
      do {
        if (!AllocateRootScriptUpvalue()) {
          ctx.r4.u64 = 4;
          ctx.r3.u64 = ctx.r31.u64;
          Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BCD5E0);
          FindAndSetFlagBit_82BCD5E0(ctx, base);
          return;
        }
      } while (ctx.cr6.lt);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r10.u64 = 6;
    fable2_ui_write_script_value(base, ctx.r11.u32, ctx.r24.u32, ctx.r10.u32);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    ctx.r7.u64 = ctx.r8.u64 - ctx.r9.u64;
    GrowScriptStackIfNeeded(0x82BCD5C0, ctx.r7);
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    Leave(__restgprlr_24, 160);
  }

  void InvokeBinaryScriptMetamethod() const {
    Enter(__savegprlr_28, 0x82BCC040, 128);
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r6.u64;
    ctx.r5.u64 = ctx.r7.u64;
    const auto method = fable2_ui_script_find_metamethod(base, ctx.r31.u32, ctx.r30.u32, ctx.r5.u32);
    if (method.object_table) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32);
    } else {
      ctx.r11.u64 = uint64_t{fable2_ui_script_value_tag(base, ctx.r30.u32)} + 31;
      ctx.r10.u64 = method.type_table;
      ctx.r9.u64 = method.type_offset;
    }
    ctx.r3.u64 = method.table;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = ctx.r5.u64 + 40;
      ctx.r10.u64 = method.registry;
      ctx.r9.u64 = method.key_offset;
      ctx.r4.u64 = method.key;
      Call(HashTable_Find3_821CF1D0, 0x82BCC0A4);
    } else {
      ctx.r11.s64 = kScriptConstants;
      ctx.r3.s64 = kNoValue;
    }
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BCD638, 0x82BCC0C8);
    }

    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 0;
    } else {
      ctx.r5.u64 = ctx.r3.u64;
      ctx.r7.u64 = ctx.r29.u64;
      ctx.r6.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess97_82BCBF50, 0x82BCC0F8);
      ctx.r3.u64 = 1;
    }
    Leave(__restgprlr_28, 128);
  }

  void ConvertScriptNumberToText() const {
    EnterInline(144, true);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = 0;
      LeaveInline(144, true);
      return;
    }
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = double(std::bit_cast<float>(REX_LOAD_U32(ctx.r31.u32)));
    ctx.r11.s64 = -2113929216;
    REX_STORE_U64(ctx.r1.u32 + 32, ctx.f1.u64);
    ctx.r5.u64 = ctx.f1.u64;
    ctx.r4.u64 = ctx.r11.u64 + 3920;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndProcessAndProcess1765_8223F888, 0x82BCBE14);
    ctx.r10.u64 = ctx.r1.u64 + 80;
    const uint32_t length = fable2_ui_measure_pool_string(base, ctx.r10.u32);
    ctx.r9.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    ctx.r4.u64 = ctx.r10.u64;
    ctx.r11.u64 = length;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r5.u64 = length;
    Call(ComputeHash_8227BA30, 0x82BCBE44);
    ctx.r10.u64 = 4;
    fable2_ui_write_script_value(base, ctx.r31.u32, ctx.r3.u32, ctx.r10.u32);
    ctx.r3.u64 = 1;
    LeaveInline(144, true);
  }

  void AssignMetatable() const {
    EnterBare();
    ctx.r5.u64 = ctx.r3.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC6004);
    const auto data = fable2_ui_script_assign_metatable(base, ctx.r5.u32, ctx.r3.u32);
    ctx.r4.u64 = data.table;
    ctx.r10.u64 = data.value_tag;
    if (data.tag == 5 || data.tag == 7) {
      ctx.r11.u64 = data.target;
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
      MetatableBarrier(data.barrier);
    } else {
      ctx.cr6.compare<int32_t>(data.tag, 7, ctx.xer);
      ctx.r10.u64 = data.global_state;
      ctx.r9.u64 = data.offset;
    }
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r5.u32, -8);
    ctx.r3.u64 = 1;
    LeaveBare();
  }

  void MetatableBarrier(const WriteBarrier& barrier) const {
    if (barrier.stage >= 1) {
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
        Call(StateDispatch_82BCA7D8, 0x82BC608C);
      } else {
        ctx.r10.u64 = barrier.recolor;
        ctx.r9.u64 = barrier.previous;
        ctx.r8.u64 = (uint64_t{barrier.recolor} << 32) | barrier.cleared_mark;
      }
    } else if (barrier.stage == 4) {
      ctx.r9.u64 = barrier.global_state;
      ctx.r8.u64 = (uint64_t{barrier.target_mark} << 32) | barrier.cleared_mark;
      ctx.r7.u64 = barrier.previous;
    }
  }

  void EnsureNumericKey() const {
    Enter(__savegprlr_29, 0x82BCA590, 128);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ElementAccess_821E1498, 0x82BCA5AC);
    if (Missing(ctx.r3.u32)) {
      ctx.r11.s64 = ctx.r30.s32;
      ctx.r10.u64 = 3;
      REX_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
      ctx.fpscr.disableFlushMode();
      ctx.f0.u64 = REX_LOAD_U64(ctx.r1.u32 + 80);
      ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
      const auto value = static_cast<float>(ctx.f13.f64);
      ctx.f12.f64 = static_cast<double>(value);
      ctx.r5.u64 = ctx.r1.u64 + 80;
      fable2_ui_write_script_value(base, ctx.r5.u32, std::bit_cast<uint32_t>(value), 3);
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r29.u64;
      Call(StateDispatch3_82BCA3E8, 0x82BCA5EC);
    }
    Leave(__restgprlr_29, 128);
  }

  void EnsureStringKey() const {
    EnterInline(112, false);
    ctx.r6.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r5.u64;
    ctx.r3.u64 = ctx.r6.u64;
    Call(HashTable_Find3_821CF1D0, 0x82BCA61C);
    if (Missing(ctx.r3.u32)) {
      ctx.r11.u64 = 4;
      const uint32_t payload = ctx.r5.u32;
      ctx.r5.u64 = ctx.r1.u64 + 80;
      fable2_ui_write_script_value(base, ctx.r5.u32, payload, 4);
      ctx.r4.u64 = ctx.r6.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(StateDispatch3_82BCA3E8, 0x82BCA648);
    }
    LeaveInline(112, false);
  }

  void CollectIfNeeded(uint32_t resume) const {
    const auto gc = fable2_ui_script_collector(base, ctx.r31.u32);
    ctx.r11.u64 = gc.global_state;
    ctx.r10.u64 = gc.current;
    ctx.r9.u64 = gc.threshold;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessLoopDispatch_8227B8B8, resume);
    }
  }

  void ReadString() const {
    Enter(__savegprlr_29, 0x82BC5A90, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC5AA4);
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BC5ABC);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r11.u64 = 0;
          REX_STORE_U32(ctx.r29.u32, ctx.r11.u32);
        }
        ctx.r3.u64 = 0;
        Leave(__restgprlr_29, 112);
        return;
      }
      CollectIfNeeded(0x82BC5AFC);
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(GetIndexedPointer_82BC5448, 0x82BC5B08);
    }
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    const auto text = fable2_ui_script_string_data(base, ctx.r3.u32, ctx.r29.u32);
    ctx.r11.u64 = text.object;
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = text.length;
    }
    ctx.r3.u64 = text.data;
    Leave(__restgprlr_29, 112);
  }

  void ReadLength() const {
    EnterInline(96, false);
    ctx.r5.u64 = ctx.r3.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC5B48);
    ctx.r31.u64 = ctx.r3.u64;
    const uint32_t tag = fable2_ui_script_value_tag(base, ctx.r31.u32);
    ctx.r11.u64 = uint64_t{tag} - 3;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 4, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r12.s64 = -2101608448 + 23412;
      ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + (ctx.r11.u32 << 2));
      ctx.ctr.u64 = ctx.r0.u64;
    }
    switch (tag) {
      case 3:
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = ctx.r5.u64;
        Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BC5BE8);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r3.u64 = 0;
          break;
        }
        [[fallthrough]];
      case 4:
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
        ctx.r3.u64 = fable2_ui_script_frame_string_length(base, ctx.r31.u32);
        break;
      case 5:
        ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
        Call(ProcessAndBinarySearchIndex_82BCA750, 0x82BC5BC8);
        break;
      case 7:
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
        ctx.r3.u64 = fable2_ui_script_frame_user_size(base, ctx.r31.u32);
        break;
      default:
        ctx.r3.u64 = 0;
        break;
    }
    LeaveInline(96, false);
  }

  void ReadOptionalString() const {
    Enter(__savegprlr_29, 0x82BC6E38, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r6.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC6E4C);
    bool use_default = Missing(ctx.r3.u32);
    if (!use_default) {
      ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      use_default = !ctx.cr6.gt;
    }
    if (use_default) {
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r11.u64 = 0;
        } else {
          ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r5.u32);
          ctx.r10.u64 = 0;
          ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
        }
        REX_STORE_U32(ctx.r29.u32, ctx.r11.u32);
      }
      ctx.r3.u64 = ctx.r5.u64;
    } else {
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndDispatchByType3_82BC5A88, 0x82BC6ECC);
      ctx.r29.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.s64 = kScriptConstants;
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r10.s64 = kScriptTypeNames;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
        Call(sub_82BC68F0, 0x82BC6EF0);
      }
      ctx.r3.u64 = ctx.r29.u64;
    }
    Leave(__restgprlr_29, 112);
  }

  void RegisterScriptEntries() const {
    Enter(__savegprlr_28, 0x82BC7068, 160);
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) RegisterNamedScriptLibrary();
    ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r5.u64 = 0;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32 + 4);
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessApply_8227B7E0, 0x82BC718C);
      ctx.r4.s64 = -2;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r28.u32);
      Call(ComputeStringHash_82BC5EB0, 0x82BC719C);
      ctx.r28.u64 += 8;
      ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    }
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowAndZeroBuffer_82BC55B8, 0x82BC71B8);
    Leave(__restgprlr_28, 160);
  }

  void RegisterNamedScriptLibrary() const {
    ctx.r30.u64 = fable2_ui_count_script_entries(base, ctx.r28.u32);
    ctx.r10.u64 = 0;
    ctx.r11.s64 = kScriptErrors;
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r5.s64 = ctx.r11.s64 + 8136;
    ctx.r4.s64 = -10000;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndAppendAndFindChar_82BC7328, 0x82BC70C0);
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndHashString2_821E1408, 0x82BC70D0);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r10.s64 = kScriptConstants;
    ctx.r11.u64 -= 8;
    ctx.r9.s64 = kNoValue;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    bool needs_table = ctx.cr6.eq;
    if (!needs_table) {
      ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 5, ctx.xer);
      needs_table = !ctx.cr6.eq;
    }
    if (needs_table) {
      fable2_ui_script_step_top(base, ctx.r31.u32, -8);
      ctx.r6.u64 = ctx.r30.u64;
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.s64 = -10002;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndAppendAndFindChar_82BC7328, 0x82BC710C);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r5.u64 = ctx.r29.u64;
        ctx.r4.s64 = ctx.r11.s64 + 8144;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BC7128);
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.s64 = -3;
      ctx.r3.u64 = ctx.r31.u64;
      const auto pair = fable2_ui_copy_script_value(base, ctx.r11.u32, ctx.r11.u32 - 8);
      ctx.r10.u64 = pair.payload;
      ctx.r9.u64 = pair.kind;
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
      Call(ComputeStringHash_82BC5EB0, 0x82BC7158);
    }
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndRemoveFirstElement_82BC5630, 0x82BC7164);
    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndShiftAndCopy_82BC5690, 0x82BC7170);
  }

  void LookupOrCreateScriptNamespace() const {
    Enter(__savegprlr_23, 0x82BC7330, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r23.u64 = ctx.r6.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC7344);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r26.u64 = 4;
    ctx.r24.u64 = 5;
    const auto source = fable2_ui_copy_script_value(base, ctx.r11.u32, ctx.r3.u32);
    ctx.r10.u64 = source.payload;
    ctx.r9.u64 = source.kind;
    ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.s64 = kScriptConstants;
    ctx.r25.s64 = kNoValue;
    for (;;) {
      ctx.r4.u64 = 46;
      ctx.r3.u64 = ctx.r30.u64;
      Call(FindChar_82CA3980, 0x82BC7380);
      ctx.r27.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r27.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r30.u32);
        ctx.r10.u64 = 0;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
        ctx.r27.u64 = ctx.r30.u64 + ctx.r11.u64;
      }
      CollectIfNeeded(0x82BC73CC);
      ctx.r29.u64 = ctx.r27.u64 - ctx.r30.u64;
      ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ComputeHash_8227BA30, 0x82BC73E4);
      fable2_ui_write_script_value(base, ctx.r28.u32, ctx.r3.u32, ctx.r26.u32);
      ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
      ctx.r4.u64 = ctx.r11.u64 - 8;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 - 16);
      Call(DispatchValue_821CF230, 0x82BC7404);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      const auto value = fable2_ui_copy_script_value(base, ctx.r11.u32 - 8, ctx.r3.u32);
      ctx.r10.u64 = value.payload;
      ctx.r9.u64 = value.kind;
      ctx.r11.u64 = uint64_t{REX_LOAD_U32(ctx.r31.u32 + 8)} - 8;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r25.u32, ctx.xer);
      bool conflicted = ctx.cr6.eq;
      if (!conflicted) {
        ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          CreateScriptNamespace();
        } else {
          ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r25.u32, ctx.xer);
          if (!ctx.cr6.eq) {
            ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
            ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
            conflicted = !ctx.cr6.eq;
          } else {
            conflicted = true;
          }
        }
      }
      if (conflicted) {
        ctx.r3.u64 = ctx.r30.u64;
        ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -16);
        break;
      }
      ctx.r4.s64 = -2;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndRemoveFirstElement_82BC5630, 0x82BC7534);
      ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32);
      ctx.r30.u64 = ctx.r27.u64 + 1;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 46, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = 0;
        break;
      }
    }
    Leave(__restgprlr_23, 160);
  }

  void CreateScriptNamespace() const {
    fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    ctx.r28.u64 = 1;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r27.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 46, ctx.xer);
    if (!ctx.cr6.eq) ctx.r28.u64 = ctx.r23.u64;
    CollectIfNeeded(0x82BC7468);
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAdjustPosition_82BCA340, 0x82BC747C);
    fable2_ui_write_script_value(base, ctx.r28.u32, ctx.r3.u32, ctx.r24.u32);
    const auto collector = fable2_ui_script_collector(base, ctx.r31.u32);
    ctx.r10.u64 = collector.global_state;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r9.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r8.u64 = collector.current;
    ctx.r7.u64 = collector.threshold;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r7.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessLoopDispatch_8227B8B8, 0x82BC74AC);
    }
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ComputeHash_8227BA30, 0x82BC74C0);
    fable2_ui_write_script_value(base, ctx.r29.u32, ctx.r3.u32, ctx.r26.u32);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    const auto table = fable2_ui_copy_script_value(base, ctx.r11.u32, ctx.r11.u32 - 16);
    ctx.r10.u64 = table.payload;
    ctx.r9.u64 = table.kind;
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r4.u64 = ctx.r11.u64 - 32;
    ctx.r6.u64 = ctx.r11.u64 - 8;
    ctx.r5.u64 = ctx.r11.u64 - 16;
    Call(ProcessDispatchLoop_8229A518, 0x82BC7504);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -16);
  }

  void ReadScriptFile() const {
    Enter(__savegprlr_29, 0x82BC7958, 192);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = -2091909120;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r6.u64 = ctx.r1.u64 + 132;
    ctx.r5.u64 = ctx.r1.u64 + 128;
    const auto stack = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r4.u64 = ctx.r1.u64 + 136;
    ctx.r9.u64 = stack.bottom;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r10.u32 - 18976);
    ctx.r8.u64 = stack.delta;
    ctx.xer.ca = stack.carry;
    ctx.r11.s64 = stack.count;
    ctx.r29.s64 = static_cast<int64_t>(stack.count) + 1;
    ctx.ctr.u64 = ctx.r7.u64;
    ctx.lr = 0x82BC7998;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    if (ctx.cr6.eq) {
      ReadScriptFileError();
    } else {
      const auto reader = fable2_ui_copy_script_value(base, ctx.r1.u32 + 144, ctx.r1.u32 + 128);
      ctx.r11.u64 = reader.payload;
      ctx.r10.s64 = -2103312384;
      ctx.r9.u64 = reader.kind;
      ctx.r6.u64 = ctx.r30.u64;
      ctx.r5.u64 = ctx.r1.u64 + 144;
      ctx.r4.s64 = ctx.r10.s64 - 152;
      Call(ProcessAndConstructAndDispatch_82BC6130, 0x82BC79C8);
      ctx.r8.s64 = -2091909120;
      ctx.r31.u64 = ctx.r3.u64;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 136);
      ctx.r7.u64 = REX_LOAD_U32(ctx.r8.u32 - 18968);
      ctx.ctr.u64 = ctx.r7.u64;
      ctx.lr = 0x82BC79E0;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
      ctx.r3.u64 = ctx.r31.u64;
    }
    Leave(__restgprlr_29, 192);
  }

  void ReadScriptFileError() const {
    ctx.r11.s64 = -2112880640;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.s64 = ctx.r11.s64 - 4756;
    Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BC79FC);
    Call(sub_82CAB770, 0x82BC7A00);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r3.u32);
    Call(sub_83000F30, 0x82BC7A08);
    ctx.r30.u64 = ctx.r3.u64;
    ReadFileErrorSlot(0x82BC7A18);
    ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    bool has_string = ctx.cr6.eq;
    if (!has_string) {
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BC7A30);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      has_string = !ctx.cr6.eq;
      if (has_string) {
        CollectIfNeeded(0x82BC7A5C);
        ReadFileErrorSlot(0x82BC7A68);
      }
    }
    ctx.r11.u64 = has_string ? fable2_ui_script_string_payload(base, ctx.r3.u32) + uint64_t{16} : 0;
    ctx.r10.s64 = -2112880640;
    ctx.r9.s64 = -2112880640;
    ctx.r5.s64 = ctx.r10.s64 - 4752;
    ctx.r4.s64 = ctx.r9.s64 - 4776;
    ctx.r7.u64 = ctx.r30.u64;
    ctx.r6.u64 = ctx.r11.u64 + 1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BC7A90);
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndRemoveFirstElement_82BC5630, 0x82BC7A9C);
    ctx.r3.u64 = 6;
  }

  void ReadFileErrorSlot(uint32_t resume) const {
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetIndexedPointer_82BC5448, resume);
  }

  void RaiseFormattedScriptError() const {
    const uint64_t arguments[]{ctx.r5.u64, ctx.r6.u64, ctx.r7.u64, ctx.r8.u64, ctx.r9.u64, ctx.r10.u64};
    fable2_ui_script_store_format_args(base, ctx.r1.u32, arguments);
    EnterInline(112, true);
    ctx.r11.u64 = ctx.r1.u64 + 80;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r10.u64 = ctx.r1.u64 + 144;
    ctx.r4.u64 = 1;
    ctx.r31.u64 = ctx.r3.u64;
    REX_STORE_U32(ctx.r11.u32, ctx.r10.u32);
    Call(ProcessAndProcessAndProcess153_82BC6980, 0x82BC6A60);
    const auto collector = fable2_ui_script_collector(base, ctx.r31.u32);
    ctx.r9.u64 = collector.global_state;
    ctx.r8.u64 = collector.current;
    ctx.r7.u64 = collector.threshold;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r7.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessLoopDispatch_8227B8B8, 0x82BC6A7C);
    }
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess96_82BC8490, 0x82BC6A8C);
    CollectIfNeeded(0x82BC6AA8);
    const auto position = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r4.u64 = 2;
    ctx.r10.u64 = position.bottom;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r9.u64 = position.delta;
    ctx.xer.ca = position.carry;
    ctx.r11.s64 = position.count;
    ctx.r5.s64 = position.count - 1ll;
    Call(ProcessAndDispatchElements2_822CE098, 0x82BC6AC8);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    Call(ProcessAndProcessAndProcess156_82BC9788, 0x82BC6ADC);
    ctx.r3.u64 = 0;
    LeaveInline(112, true);
  }

  void ReadScriptOption() const {
    Enter(__savegprlr_28, 0x82BC6B00, 160);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r6.u64;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r6.u64 = 0;
      Call(ProcessAndCheckAndProcess_82BC6E30, 0x82BC6B20);
      ctx.r5.u64 = ctx.r3.u64;
    } else {
      ReadRequiredOptionText();
      ctx.r5.u64 = ctx.r31.u64;
    }
    const auto match = fable2_ui_find_script_option(base, ctx.r28.u32, ctx.r5.u64);
    ctx.r11.u64 = match.option;
    ctx.r8.u64 = match.index;
    if (match.compared) {
      ctx.r10.u64 = match.input_cursor;
      ctx.r9.u64 = match.difference;
      ctx.r7.u64 = match.input_byte;
    }
    if (match.found) {
      ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
      ctx.r3.u64 = ctx.r8.u64;
    } else {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      ctx.r11.s64 = kScriptErrors;
      ctx.r3.u64 = ctx.r30.u64;
      ctx.r4.s64 = ctx.r11.s64 + 8080;
      Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BC6C08);
      ctx.r5.u64 = ctx.r3.u64;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r30.u64;
      Call(sub_82BC67F0, 0x82BC6C18);
    }
    Leave(__restgprlr_28, 160);
  }

  void ReadRequiredOptionText() const {
    Call(GetIndexedPointer_82BC5448, 0x82BC6B2C);
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    bool is_string = ctx.cr6.eq;
    if (!is_string) {
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BC6B44);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      is_string = !ctx.cr6.eq;
      if (is_string) {
        const auto collector = fable2_ui_script_collector(base, ctx.r30.u32);
        ctx.r11.u64 = collector.global_state;
        ctx.r10.u64 = collector.current;
        ctx.r9.u64 = collector.threshold;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
        if (!ctx.cr6.lt) {
          ctx.r3.u64 = ctx.r30.u64;
          Call(ProcessLoopDispatch_8227B8B8, 0x82BC6B70);
        }
        ctx.r4.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r30.u64;
        Call(GetIndexedPointer_82BC5448, 0x82BC6B7C);
      }
    }
    if (is_string) {
      ctx.r11.u64 = fable2_ui_script_string_payload(base, ctx.r3.u32);
      ctx.xer.ca = ctx.r11.u32 > UINT32_MAX - 16;
      ctx.r31.u64 = ctx.r11.u64 + 16;
      ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
      if (!ctx.cr0.eq) return;
    } else {
      ctx.r31.u64 = 0;
    }
    ctx.r11.s64 = kScriptConstants;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r10.s64 = kScriptTypeNames;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
    Call(sub_82BC68F0, 0x82BC6BA0);
  }

  void FormatString() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    REX_STORE_U64(ctx.r1.u32 - 24, ctx.r30.u64);
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    const uint64_t arguments[] = {ctx.r5.u64, ctx.r6.u64, ctx.r7.u64, ctx.r8.u64, ctx.r9.u64, ctx.r10.u64};
    fable2_ui_script_store_format_args(base, ctx.r1.u32, arguments);
    Frame(112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    CollectIfNeeded(0x82BC5C54);
    ctx.r11.u64 = ctx.r1.u64 + 80;
    ctx.r10.u64 = ctx.r1.u64 + 144;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    REX_STORE_U32(ctx.r11.u32, ctx.r10.u32);
    ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    Call(ProcessAndProcessAndProcess96_82BC8490, 0x82BC5C70);
    LeaveInline(112, true);
  }

  void RaiseTypeError() const {
    EnterInline(144, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BC6910);
    if (!Missing(ctx.r3.u32)) {
      ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r3.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    }
    const auto type = fable2_ui_script_type_name(base, ctx.r3.u32, static_cast<uint32_t>(kNoValue),
        static_cast<uint32_t>(kScriptTypeNames), kScriptErrors + 7936);
    if (!type.missing) {
      ctx.r10.s64 = kScriptConstants;
      ctx.r9.u64 = type.offset;
      ctx.r8.s64 = kScriptTypeNames;
    }
    ctx.r6.u64 = type.name;
    ctx.r11.s64 = kScriptErrors;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r11.u64 + 8052;
    Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BC6958);
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC67F0, 0x82BC6968);
    LeaveInline(144, true);
  }

  void RequireStackSpace() const {
    EnterInline(128, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r5.u64;
    Call(sub_82BC5510, 0x82BC6DA0);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r11.u64 + 8100;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BC6DBC);
    }
    LeaveInline(128, true);
  }

  void InsertHashValue() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r10.u64 = 0;
      ctx.r9.u64 = fable2_ui_script_push_nil(base, ctx.r31.u32);
      ctx.r11.u64 = ctx.r9.u64 - 8;
    } else {
      ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r4.u32);
      ctx.r10.u64 = 0;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = ctx.r11.u32;
      Call(InsertHashEntry_8219CDA8, 0x82BC6FD0);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = ctx.r11.u64 - 8;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 - 16);
    Call(DispatchValue_821CF230, 0x82BC6FE0);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r9.s64 = kNoValue;
    const auto updated = fable2_ui_copy_script_value(base, ctx.r11.u32 - 8, ctx.r3.u32);
    ctx.r8.u64 = updated.payload;
    ctx.r7.u64 = updated.kind;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r10.u64 = ctx.r11.u64 - 8;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    const bool exists = !ctx.cr6.eq;
    if (exists) {
      ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r10.u32);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    }
    if (exists && ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -16);
      ctx.r3.u64 = 0;
    } else {
      ctx.r4.s64 = -2;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndRemoveFirstElement_82BC5630, 0x82BC7044);
      ctx.r3.u64 = 1;
    }
    LeaveInline(96, false);
  }

  void PackedReadErrorMessage(uint32_t reader, uint32_t detail, uint32_t format_resume,
                              uint32_t failure_resume) const {
    const auto error = fable2_ui_script_packed_error(base, reader, detail);
    ctx.r11.s64 = kScriptErrors;
    ctx.r5.u64 = error.status;
    ctx.r10.s64 = kScriptErrors;
    ctx.r3.u64 = error.owner;
    ctx.r6.u64 = error.detail;
    ctx.r4.u64 = error.message;
    Call(sub_82BC8870, format_resume);
    ctx.r4.u64 = 3;
    ctx.r3.u64 = REX_LOAD_U32(reader);
    Call(ProcessAndProcessAndProcess158_82BCCB88, failure_resume);
  }

  void RefillPackedStream() const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    const auto callback = fable2_ui_script_stream_callback(base, ctx.r31.u32);
    ctx.r3.u64 = callback.context;
    ctx.r4.u64 = callback.user_data;
    ctx.r11.u64 = callback.function;
    ctx.ctr.u64 = ctx.r11.u64;
    ctx.lr = 0x82BCD8D4;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);

    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        const auto refill = fable2_ui_script_accept_refill(base, ctx.r31.u32, ctx.r3.u64, ctx.r11.u32);
        ctx.r11.u64 = refill.remaining;
        ctx.r10.u64 = refill.cursor;
        ctx.r3.u64 = refill.byte;
        LeaveInline(112, false);
        return;
      }
    }
    ctx.r3.s64 = -1;
    LeaveInline(112, false);
  }

  ScriptScannerByte TakeScannerByte(uint32_t parser, uint32_t resume) const {
    ctx.r10.u64 = REX_LOAD_U32(parser + 36);
    const auto byte = fable2_ui_script_take_scanner_byte(base, parser);
    ctx.cr6.compare<uint32_t>(byte.available, 0, ctx.xer);
    ctx.r9.s64 = byte.next;
    if (ctx.cr6.eq) {
      ctx.r11.u64 = byte.available;
      ctx.r3.u64 = byte.stream;
      Call(ProcessAndQueryIndex_82BCD8A8, resume);
    } else {
      ctx.r11.u64 = byte.stream;
      ctx.r10.u64 = byte.cursor;
    }
    return byte;
  }

  void ReadScannerCharacter(uint32_t parser, uint32_t resume) const {
    const auto byte = TakeScannerByte(parser, resume);
    if (byte.available != 0) ctx.r3.u64 = byte.byte;
    REX_STORE_U32(parser, ctx.r3.u32);
  }

  void ContinueParserLine() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32);
    ReadScannerCharacter(ctx.r31.u32, 0x82BCDC74);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 10, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r3.s32, 13, ctx.xer);
    if (ctx.cr6.eq && ctx.r3.u32 != ctx.r30.u32) {
      ReadScannerCharacter(ctx.r31.u32, 0x82BCDCC8);
    }
    ctx.r11.u64 = fable2_ui_script_advance_scanner_line(base, ctx.r31.u32);
    ctx.r10.u64 = 0x7fff0000;
    ctx.r9.u64 = 0x7ffffffd;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r9.s32, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.u64 = ctx.r11.u64 + 12892;
      Call(sub_82BCDAF8, 0x82BCDCFC);
    }
    LeaveInline(112, true);
  }

  void AppendParserCharacter() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
    Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCDE24);
    const auto byte = TakeScannerByte(ctx.r31.u32, 0x82BCDE60);
    if (byte.available == 0) {
      ctx.r11.u64 = ctx.r3.u64;
      REX_STORE_U32(ctx.r31.u32, ctx.r11.u32);
    } else {
      ctx.r8.u64 = byte.byte;
      REX_STORE_U32(ctx.r31.u32, ctx.r8.u32);
    }
    ctx.r3.u64 = 1;
    LeaveInline(96, false);
  }

  void ReadParserDelimiter() const {
    Enter(__savegprlr_29, 0x82BCE180, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = 0;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r4.u64 = ctx.r29.u64;
    Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCE198);
    ReadScannerCharacter(ctx.r31.u32, 0x82BCE1D0);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, '=', ctx.xer);
    while (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
      Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCE1E8);
      ReadScannerCharacter(ctx.r31.u32, 0x82BCE220);
      ctx.r11.u64 = ctx.r3.u32;
      ++ctx.r30.u64;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, '=', ctx.xer);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r29.s32, ctx.xer);
    if (!ctx.cr6.eq) ctx.xer.ca = 1;
    ctx.r3.u64 = fable2_ui_script_delimiter_width(ctx.r29.u32, ctx.r11.u32, ctx.r30.u64);
    Leave(__restgprlr_29, 112);
  }

  void AppendLongStringByte(uint32_t append_resume, uint32_t refill_resume) const {
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
    Call(GrowCounterIfNeeded_82BCD9B8, append_resume);
    ReadScannerCharacter(ctx.r31.u32, refill_resume);
  }

  void ReportLongStringEnd() const {
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    ctx.r30.s64 = kScriptErrors + (ctx.cr6.eq ? 12972 : 12948);
    CopyParserDiagnosticSource(ctx.r31.u32, 0x82BCE624);
    FormatParserSourceDiagnostic(ctx.r31.u32, ctx.r30.u64, 0x82BCE640);
    ctx.r10.s64 = kScriptConstants;
    ctx.r9.s64 = kScriptErrors;
    ctx.r8.u64 = ctx.r10.u64 + 1616;
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r4.u64 = ctx.r9.u64 + 12876;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r8.u32 + 120);
    Call(sub_82BC8870, 0x82BCE660);
    ctx.r4.u64 = 3;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BCE66C);
    ctx.r11.s64 = kScriptErrors;
    ctx.r4.u64 = ctx.r11.u64 + 12872;
  }

  void ReportNestedLongString() const {
    CopyParserDiagnosticSource(ctx.r31.u32, 0x82BCE4E0);
    ctx.r10.s64 = kScriptErrors;
    FormatParserSourceDiagnostic(ctx.r31.u32, kScriptErrors + 12996, 0x82BCE500);
    ctx.r30.u64 = ctx.r3.u64;
    Call(GetGlobalValue_82CB7D90, 0x82BCE508);
    const auto token = fable2_ui_script_classify_scanner_character(base, ctx.r3.u32, '[');
    ctx.r9.u64 = token.category;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r5.u64 = '[';
    ctx.r8.u64 = token.category & 0x20;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    ctx.r11.s64 = kScriptErrors;
    ctx.r4.u64 = ctx.r11.u64 + (ctx.cr6.eq ? 12872 : 12860);
  }

  void FinishLongStringDiagnostic() const {
    Call(sub_82BC8870, 0x82BCE678);
    ctx.r11.s64 = kScriptErrors;
    ctx.r6.u64 = ctx.r3.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r4.u64 = ctx.r11.u64 + 12876;
    ctx.r5.u64 = ctx.r30.u64;
    Call(sub_82BC8870, 0x82BCE690);
    ctx.r4.u64 = 3;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BCE69C);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
    Call(ProcessAndQueryIndex_82BCD8A8, 0x82BCE6A4);
    REX_STORE_U32(ctx.r31.u32, ctx.r3.u32);
  }

  void ReadLongParserString() const {
    Enter(__savegprlr_28, 0x82BCE258, 256);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    AppendLongStringByte(0x82BCE270, 0x82BCE2A8);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 10, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r3.s32, 13, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess161_82BCDC20, 0x82BCE2C4);
    }
    ctx.r29.u64 = 0;
    constexpr int64_t kLongStringJumpTable = -2101542912 - 7440;
    bool finished = false;
    while (!finished) {
      const auto token = fable2_ui_script_long_string_token(base, ctx.r31.u32);
      ctx.r4.u64 = token.character;
      ctx.r11.u64 = token.jump_index;
      LoadScannerJumpTarget(kLongStringJumpTable, 94);
      switch (token.kind) {
        case ScriptLongStringCharacter::Body:
          ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
          if (!ctx.cr6.eq) {
            ctx.r3.u64 = ctx.r31.u64;
            Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCE5B0);
          }
          ReadScannerCharacter(ctx.r31.u32, 0x82BCE5EC);
          break;
        case ScriptLongStringCharacter::Newline:
          ctx.r4.u64 = 10;
          ctx.r3.u64 = ctx.r31.u64;
          Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCE584);
          ctx.r3.u64 = ctx.r31.u64;
          Call(ProcessAndProcessAndProcess161_82BCDC20, 0x82BCE58C);
          ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
          if (ctx.cr6.eq) {
            ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
            REX_STORE_U32(ctx.r11.u32 + 4, ctx.r29.u32);
          }
          break;
        case ScriptLongStringCharacter::Opening:
          ctx.r3.u64 = ctx.r31.u64;
          Call(sub_82BCE178, 0x82BCE474);
          ctx.cr6.compare<int32_t>(ctx.r3.s32, ctx.r30.s32, ctx.xer);
          if (ctx.cr6.eq) {
            AppendLongStringByte(0x82BCE488, 0x82BCE4C0);
            ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
            if (ctx.cr6.eq) {
              ReportNestedLongString();
              FinishLongStringDiagnostic();
              finished = true;
            }
          }
          break;
        case ScriptLongStringCharacter::Closing:
          ctx.r3.u64 = ctx.r31.u64;
          Call(sub_82BCE178, 0x82BCE534);
          ctx.cr6.compare<int32_t>(ctx.r3.s32, ctx.r30.s32, ctx.xer);
          if (ctx.cr6.eq) {
            AppendLongStringByte(0x82BCE548, 0x82BCE6A4);
            finished = true;
          }
          break;
        case ScriptLongStringCharacter::End:
          ReportLongStringEnd();
          FinishLongStringDiagnostic();
          finished = true;
          break;
      }
    }
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto slice = fable2_ui_script_long_string_slice(base, ctx.r31.u32, ctx.r30.u64);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r9.u64 = slice.end;
      ctx.r10.u64 = slice.length;
      ctx.r11.u64 = slice.start;
      ctx.r5.u64 = slice.length - 4;
      ctx.r4.u64 = slice.start + 2;
      Call(ProcessAndHashAndLookup_82BCDBA8, 0x82BCE6D8);
      REX_STORE_U32(ctx.r28.u32, ctx.r3.u32);
    }
    Leave(__restgprlr_28, 256);
  }

  void LoadScannerJumpTarget(int64_t table, uint32_t last) const {
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, last, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r12.s64 = table;
      ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r11.u32 * 4);
      ctx.ctr.u64 = ctx.r0.u64;
    }
  }

  void TakeQuotedDecimalDigit() const {
    const auto decimal = fable2_ui_script_quoted_digit(ctx.r29.u64, ctx.r30.u64);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
    const auto next = fable2_ui_script_take_scanner_byte(base, ctx.r31.u32);
    ctx.r8.u64 = decimal.times_five;
    ctx.r10.u64 = decimal.combined;
    ctx.r29.u64 = decimal.value;
    ctx.r11.u64 = next.available;
    ctx.r7.s64 = ctx.r11.s64 - 1;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = next.stream;
      Call(ProcessAndQueryIndex_82BCD8A8, 0x82BCEC5C);
    } else {
      ctx.r11.u64 = next.stream;
      ctx.r10.u64 = next.cursor;
      ctx.r9.s64 = next.next;
      ctx.r3.u64 = next.byte;
    }
    ++ctx.r28.u64;
    REX_STORE_U32(ctx.r31.u32, ctx.r3.u32);
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 3, ctx.xer);
  }

  void ReportQuotedStringEnd() const {
    CopyParserDiagnosticSource(ctx.r31.u32, 0x82BCED08);
    ctx.r10.s64 = kScriptErrors;
    FormatParserSourceDiagnostic(ctx.r31.u32, kScriptErrors + 13032, 0x82BCED28);
    ctx.r9.s64 = kScriptConstants;
    ctx.r8.s64 = kScriptErrors;
    ctx.r7.u64 = ctx.r9.u64 + 1616;
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r4.u64 = ctx.r8.u64 + 12876;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 120);
    Call(sub_82BC8870, 0x82BCED48);
    ctx.r4.u64 = 3;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BCED54);
  }

  void ReportQuotedStringBuffer(int64_t description, uint32_t copy, uint32_t format,
                                uint32_t append, uint32_t detail, uint32_t error) const {
    CopyParserDiagnosticSource(ctx.r31.u32, copy);
    ctx.r10.s64 = kScriptErrors;
    FormatParserSourceDiagnostic(ctx.r31.u32, kScriptErrors + description, format);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowCounterIfNeeded_82BCD9B8, append);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
    ctx.r9.s64 = kScriptErrors;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r9.u64 + 12876;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r8.u32);
    Call(sub_82BC8870, detail);
    ctx.r4.u64 = 3;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    Call(ProcessAndProcessAndProcess158_82BCCB88, error);
  }

  bool ReadQuotedEscape() const {
    ReadScannerCharacter(ctx.r31.u32, 0x82BCE924);
    ctx.r11.u64 = ctx.r3.u64 + 1;
    LoadScannerJumpTarget(-2101542912 - 5812, 119);
    const auto escape = fable2_ui_script_quoted_character(ctx.r3.u32);
    switch (escape.action) {
      case ScriptQuotedEscape::End:
        return true;
      case ScriptQuotedEscape::Line:
        ctx.r4.u64 = 10;
        ctx.r3.u64 = ctx.r31.u64;
        Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCEBA4);
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess161_82BCDC20, 0x82BCEBAC);
        return true;
      case ScriptQuotedEscape::Literal:
        ctx.r4.u64 = escape.byte;
        break;
      case ScriptQuotedEscape::DecimalOrLiteral:
        ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32);
        ReadScannerClassification(0x82BCEBB8, 4);
        if (ctx.cr6.eq) {
          ctx.r4.u64 = ctx.r30.u64;
          ctx.r3.u64 = ctx.r31.u64;
          Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCEBD8);
          ReadScannerCharacter(ctx.r31.u32, 0x82BCECA8);
          return true;
        }
        ctx.r28.u64 = 0;
        ctx.r29.u64 = 0;
        do {
          TakeQuotedDecimalDigit();
          if (!ctx.cr6.lt) break;
          ctx.r30.u64 = ctx.r3.u32;
          ReadScannerClassification(0x82BCEC74, 4);
        } while (!ctx.cr6.eq);
        ctx.cr6.compare<int32_t>(ctx.r29.s32, 255, ctx.xer);
        if (ctx.cr6.gt) return false;
        ctx.r4.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCEC9C);
        return true;
    }
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCEB68);
    ReadScannerCharacter(ctx.r31.u32, 0x82BCECA8);
    return true;
  }

  void ReadQuotedParserString() const {
    Enter(__savegprlr_26, 0x82BCE6F0, 272);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r26.u64 = ctx.r5.u64;
    AppendLongStringByte(0x82BCE708, 0x82BCE740);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, ctx.r27.s32, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
      ctx.r11.u64 = ctx.r4.u64 + 1;
      LoadScannerJumpTarget(-2101542912 - 6284, 93);
      const bool end = ctx.r4.u32 == UINT32_MAX;
      const bool line = ctx.r4.u32 == 10 || ctx.r4.u32 == 13;
      const bool escaped = ctx.r4.u32 == '\\';
      if (end || line || (escaped && !ReadQuotedEscape())) {
        if (end) ReportQuotedStringEnd();
        if (end || line) {
          ReportQuotedStringBuffer(13032, 0x82BCED68, 0x82BCED88,
                                   0x82BCED98, 0x82BCEDB4, 0x82BCEDC0);
        }
        ReportQuotedStringBuffer(13052, 0x82BCEDD4, 0x82BCEDF4,
                                 0x82BCEE04, 0x82BCEE20, 0x82BCEE2C);
        ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
        Call(ProcessAndQueryIndex_82BCD8A8, 0x82BCEE34);
        REX_STORE_U32(ctx.r31.u32, ctx.r3.u32);
        PublishQuotedParserString();
        Leave(__restgprlr_26, 272);
        return;
      }
      if (!escaped) {
        ctx.r3.u64 = ctx.r31.u64;
        Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCEB68);
        ReadScannerCharacter(ctx.r31.u32, 0x82BCECA8);
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r27.s32, ctx.xer);
    }
    AppendLongStringByte(0x82BCECC4, 0x82BCEE34);
    PublishQuotedParserString();
    Leave(__restgprlr_26, 272);
  }

  void PublishQuotedParserString() const {
    const auto token = fable2_ui_script_quoted_slice(base, ctx.r31.u32);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r10.u64 = token.buffer;
    ctx.r11.u64 = token.count;
    ctx.r5.s64 = token.length;
    ctx.r4.u64 = ctx.r10.u64 + 1;
    Call(ProcessAndHashAndLookup_82BCDBA8, 0x82BCEE54);
    REX_STORE_U32(ctx.r26.u32, ctx.r3.u32);
  }

  uint32_t ReadLexerOperator(uint32_t single, uint32_t twice, uint32_t index) const {
    struct Resume { uint32_t first, second; };
    constexpr Resume resumes[]{
      {0x82BCF324, 0x82BCF380}, {0x82BCF3C8, 0x82BCF424},
      {0x82BCF46C, 0x82BCF4C8}, {0x82BCF510, 0x82BCF56C},
    };
    ReadScannerCharacter(ctx.r31.u32, resumes[index].first);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, '=', ctx.xer);
    if (!ctx.cr6.eq) return single;
    ReadScannerCharacter(ctx.r31.u32, resumes[index].second);
    return twice;
  }

  bool SkipLexerComment() const {
    ReadScannerCharacter(ctx.r31.u32, 0x82BCF0EC);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, '-', ctx.xer);
    if (!ctx.cr6.eq) return false;
    ReadScannerCharacter(ctx.r31.u32, 0x82BCF130);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, '[', ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BCE178, 0x82BCF144);
      ctx.r5.u64 = ctx.r3.u64;
      ctx.cr6.compare<int32_t>(ctx.r5.s32, 0, ctx.xer);
      ctx.r11.u64 = fable2_ui_script_reset_scanner_buffer(base, ctx.r31.u32, ctx.r30.u32);
      if (!ctx.cr6.lt) {
        ctx.r4.u64 = 0;
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BCE250, 0x82BCF164);
        ctx.r11.u64 = fable2_ui_script_reset_scanner_buffer(base, ctx.r31.u32, ctx.r30.u32);
        return true;
      }
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 10, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 13, ctx.xer);
      if (ctx.cr6.eq) break;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
      if (ctx.cr6.eq) break;
      ReadScannerCharacter(ctx.r31.u32, 0x82BCF1C0);
      ctx.r11.u64 = ctx.r3.u32;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 10, ctx.xer);
    }
    return true;
  }

  bool CheckLexerCharacter(uint32_t mask, uint32_t resume) const {
    Call(GetGlobalValue_82CB7D90, resume);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
    const auto info = fable2_ui_script_classify_scanner_character(base, ctx.r3.u32, ctx.r11.u32);
    ctx.r10.u64 = info.offset;
    ctx.r9.u64 = info.category;
    ctx.r8.u64 = info.category & mask;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  uint32_t ReadLexerNumber() const {
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BCDFC8, 0x82BCF67C);
    return 284;
  }

  uint32_t ReadLexerDot() const {
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
    Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCF5A4);
    const auto byte = TakeScannerByte(ctx.r31.u32, 0x82BCF5DC);
    ctx.r4.u64 = byte.available == 0 ? ctx.r3.u64 : byte.byte;
    REX_STORE_U32(ctx.r31.u32, ctx.r4.u32);
    ctx.r11.s64 = -2113208320;
    ctx.r30.s64 = ctx.r11.s64 - 6348;
    ctx.r3.u64 = ctx.r30.u64;
    Call(FindChar_82CA3980, 0x82BCF5F4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BCDE08, 0x82BCF604);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r30.u64;
        ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
        Call(FindChar_82CA3980, 0x82BCF618);
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        if (ctx.cr6.eq) return 278;
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BCDE08, 0x82BCF628);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        return ctx.cr6.eq ? 278 : 279;
      }
    }
    return CheckLexerCharacter(4, 0x82BCF64C) ? ReadLexerNumber() : 46;
  }

  uint32_t ReadLexerIdentifier() const {
    ctx.r30.u64 = ctx.r11.u32;
    ReadScannerClassification(0x82BCF6B8, 0x103);
    if (ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r30.s32, '_', ctx.xer);
    if (ctx.r9.u32 == 0 && !ctx.cr6.eq) {
      ReadScannerCharacter(ctx.r31.u32, 0x82BCF71C);
      return ctx.r30.u32;
    }
    do {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCF738);
      ReadScannerCharacter(ctx.r31.u32, 0x82BCF770);
      ctx.r30.u64 = ctx.r3.u32;
      ReadScannerClassification(0x82BCF77C, 0x107);
      if (ctx.cr6.eq) {
        ctx.cr6.compare<int32_t>(ctx.r30.s32, '_', ctx.xer);
        if (!ctx.cr6.eq) break;
      }
    } while (true);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32);
    Call(ProcessAndHashAndLookup_82BCDBA8, 0x82BCF7B0);
    const auto identifier = fable2_ui_script_lexer_identifier(base, ctx.r3.u32, ctx.r29.u32);
    ctx.r11.u64 = identifier.keyword;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    return identifier.token;
  }

  uint32_t ScanParserToken() const {
    ctx.r11.u64 = fable2_ui_script_reset_scanner_buffer(base, ctx.r31.u32, ctx.r30.u32);
    while (true) {
      const auto token = fable2_ui_script_lexer_token(base, ctx.r31.u32);
      ctx.r11.u64 = token.jump_index;
      LoadScannerJumpTarget(-2101542912 - 4440, 127);
      switch (token.action) {
        case ScriptLexerAction::End:
          return 287;
        case ScriptLexerAction::Line:
          ctx.r3.u64 = ctx.r31.u64;
          Call(ProcessAndProcessAndProcess161_82BCDC20, 0x82BCF0B0);
          break;
        case ScriptLexerAction::Minus:
          if (!SkipLexerComment()) return '-';
          break;
        case ScriptLexerAction::LongString:
          ctx.r3.u64 = ctx.r31.u64;
          Call(sub_82BCE178, 0x82BCF248);
          ctx.r5.u64 = ctx.r3.u64;
          ctx.cr6.compare<int32_t>(ctx.r5.s32, 0, ctx.xer);
          if (!ctx.cr6.lt) {
            ctx.r4.u64 = ctx.r29.u64;
            ctx.r3.u64 = ctx.r31.u64;
            Call(sub_82BCE250, 0x82BCF260);
            return 286;
          }
          ctx.cr6.compare<int32_t>(ctx.r5.s32, -1, ctx.xer);
          if (ctx.cr6.eq) return '[';
          ReportQuotedStringBuffer(13080, 0x82BCF294, 0x82BCF2B4,
                                   0x82BCF2C4, 0x82BCF2E0, 0x82BCF2EC);
          return ReadLexerOperator('=', 280, 0);
        case ScriptLexerAction::Operator:
          return ReadLexerOperator(token.single, token.double_token, token.operator_index);
        case ScriptLexerAction::QuotedString:
          ctx.r5.u64 = ctx.r29.u64;
          ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
          ctx.r3.u64 = ctx.r31.u64;
          Call(sub_82BCE6E8, 0x82BCF58C);
          return 286;
        case ScriptLexerAction::Dot:
          return ReadLexerDot();
        case ScriptLexerAction::Ordinary:
          if (CheckLexerCharacter(8, 0x82BCF1D8)) {
            ReadScannerCharacter(ctx.r31.u32, 0x82BCF22C);
            break;
          }
          return CheckLexerCharacter(4, 0x82BCF698) ? ReadLexerNumber() : ReadLexerIdentifier();
      }
    }
  }

  void ReadNextParserToken() const {
    Enter(__savegprlr_29, 0x82BCEE68, 240);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r30.u64 = 0;
    ctx.r3.u64 = ScanParserToken();
    Leave(__restgprlr_29, 240);
  }

  bool CheckLibraryArgument(uint32_t offset) const {
    const auto argument = fable2_ui_script_library_argument(
        base, ctx.r31.u32, offset, static_cast<uint32_t>(kNoValue));
    ctx.r11.u64 = argument.slot;
    ctx.r10.u64 = argument.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) return false;
    ctx.r10.s64 = kScriptConstants;
    ctx.r9.s64 = kNoValue;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r11.u64 = argument.tag;
    return true;
  }

  void NormalizeLibraryStack(uint32_t bytes) const {
    const auto stack = fable2_ui_script_pad_library_stack(base, ctx.r31.u32, bytes);
    ctx.r9.u64 = stack.initial_limit;
    ctx.r10.u64 = stack.top;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (stack.padded) {
      ctx.r10.u64 = 0;
      ctx.r9.u64 = stack.next;
      ctx.r8.u64 = static_cast<uint32_t>(stack.next);
      ctx.r7.u64 = stack.final_limit;
      ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r7.u32, ctx.xer);
    }
    ctx.r11.u64 = stack.final_limit;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
  }

  void PushLibraryMetatable() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    const bool valid = CheckLibraryArgument(0);
    if (valid) ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    if (!valid || ctx.cr6.eq) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = 1;
      ctx.r5.u64 = ctx.r11.u64 + 8120;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC67F0, 0x82BCF984);
    }
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndLookupIndexedPointer_82BC5D40, 0x82BCF990);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    ctx.r3.u64 = 1;
    if (ctx.cr6.eq) {
      ctx.r10.u64 = 0;
      ctx.r9.u64 = fable2_ui_script_push_nil(base, ctx.r31.u32);
      ctx.r11.u64 = ctx.r9.u64 - 8;
    }
    LeaveInline(96, false);
  }

  void AssignLibraryMetatable() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    const bool valid = CheckLibraryArgument(8);
    if (valid) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
    }
    if (!valid || !ctx.cr6.eq) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = 2;
      ctx.r5.u64 = ctx.r11.u64 + 8576;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC67F0, 0x82BCFA28);
    }
    NormalizeLibraryStack(16);
    Call(ProcessAndDispatchByType_82BC5FF0, 0x82BCFA80);
    const auto result = fable2_ui_script_push_library_boolean(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = result.leading;
    ctx.r9.u64 = result.slot;
    ctx.r8.u64 = 1;
    ctx.r7.u64 = result.boolean ^ 1;
    ctx.r6.u64 = result.boolean;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = result.top - 8;
    ctx.r5.u64 = result.top;
    LeaveInline(96, false);
  }

  void PushLibraryEnvironment() const {
    EnterBare();
    ctx.r4.u64 = 1;
    Call(sub_82BC5DD0, 0x82BCFAD4);
    ctx.r3.u64 = 1;
    LeaveBare();
  }

  void AssignLibraryEnvironment() const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    const bool valid = CheckLibraryArgument(8);
    if (valid) ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
    if (!valid || !ctx.cr6.eq) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r4.u64 = 2;
      ctx.r10.s64 = kScriptTypeNames;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 20);
      Call(sub_82BC68F0, 0x82BCFB44);
    }
    NormalizeLibraryStack(16);
    Call(ProcessAndCheckAndProcess2_822C06C0, 0x82BCFB9C);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.u64 = ctx.r11.u64 + 8736;
      Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BCFBB4);
    }
    ctx.r3.u64 = 1;
    LeaveInline(112, false);
  }

  void AssignLibraryString() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r10.u64 = 0;
      ctx.r9.u64 = fable2_ui_script_push_nil(base, ctx.r31.u32);
      ctx.r11.u64 = ctx.r9.u64 - 8;
    } else {
      ctx.r10.u64 = 0;
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
      ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r5.u32);
      ctx.r4.u64 = ctx.r5.u64;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = ctx.r11.u32;
      Call(InsertHashEntry_8219CDA8, 0x82BCFC3C);
    }
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ComputeStringHash_82BC5EB0, 0x82BCFC4C);
    LeaveInline(112, true);
  }

  void AssignLibraryStackValue() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r4.u32, ctx.xer);
    const bool shared_state = ctx.cr6.eq;
    const auto value = fable2_ui_script_push_library_pair(base, ctx.r31.u32, ctx.r4.u32);
    if (shared_state) {
      ctx.r4.s64 = -3;
      ctx.r10.u64 = value.value;
      ctx.r9.u64 = value.tag;
      ctx.r11.u64 = value.next - 8;
      ctx.r8.u64 = value.next;
      Call(ProcessAndRemoveFirstElement_82BC5630, 0x82BCFD1C);
    } else {
      ctx.r11.u64 = value.from;
      ctx.r10.u64 = value.to;
      ctx.r9.u64 = value.next;
      ctx.r8.u64 = value.value;
      ctx.r7.u64 = value.tag;
    }
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ComputeStringHash_82BC5EB0, 0x82BCFD58);
    LeaveInline(112, true);
  }

  void MoveLibraryStackTop(uint32_t state, uint32_t source) const {
    const auto moved = fable2_ui_script_push_library_pair(base, state, source);
    ctx.r11.u64 = moved.from;
    ctx.r10.u64 = moved.to;
    ctx.r9.u64 = moved.next;
    ctx.r8.u64 = moved.value;
    ctx.r7.u64 = moved.tag;
  }

  struct DebugLocalCalls {
    uint32_t save, thread, depth, frame, missing_depth, index, lookup, intern;
  };

  bool ReadDebugLocalFrame(const DebugLocalCalls& calls) const {
    Enter(__savegprlr_27, calls.save, 256);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r30.u64 = ctx.r3.u64;
    Call(sub_82BCFC68, calls.thread);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r29.u64 + 1;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r27.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndReadOrResolveValue_82BC6F00, calls.depth);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r27.u64;
    Call(ProcessAndIterateAndProcess_82A2B3C0, calls.frame);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r30.u64;
    if (!ctx.cr6.eq) return true;
    ctx.r11.s64 = kScriptErrors;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r5.u64 = ctx.r11.u64 + 11288;
    Call(sub_82BC67F0, calls.missing_depth);
    Leave(__restgprlr_27, 256);
    return false;
  }

  bool FindDebugLocal(const DebugLocalCalls& calls) const {
    ctx.r4.u64 = ctx.r29.u64 + 2;
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndReadOrResolveValue_82BC6F00, calls.index);
    const auto frame = fable2_ui_script_debug_frame(base, ctx.r31.u32, ctx.r27.u32);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r10.u64 = frame.doubled;
    ctx.r9.u64 = frame.table;
    ctx.r11.u64 = frame.offset;
    ctx.r28.u64 = frame.address;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r28.u64;
    Call(sub_82A2B450, calls.lookup);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void PublishMissingDebugLocal() const {
    ctx.r10.u64 = 0;
    ctx.r3.u64 = 1;
    ctx.r9.u64 = fable2_ui_script_push_nil(base, ctx.r30.u32);
    ctx.r11.u64 = ctx.r9.u64 - 8;
  }

  void InternLibraryName(uint64_t owner, uint32_t resume) const {
    ctx.r10.u64 = 0;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ctx.r11.u64 = fable2_ui_measure_pool_string(base, ctx.r4.u32);
    ctx.r3.u64 = owner;
    ctx.r5.u64 = ctx.r11.u32;
    Call(InsertHashEntry_8219CDA8, resume);
  }

  void GetLibraryLocal() const {
    constexpr DebugLocalCalls calls{
      0x82BD00D8, 0x82BD00E8, 0x82BD0104, 0x82BD0114,
      0x82BD0130, 0x82BD0140, 0x82BD016C, 0x82BD01FC,
    };
    if (!ReadDebugLocalFrame(calls)) return;
    if (!FindDebugLocal(calls)) {
      PublishMissingDebugLocal();
      Leave(__restgprlr_27, 256);
      return;
    }
    const auto value = fable2_ui_script_get_debug_local(base, ctx.r31.u32, ctx.r28.u32, ctx.r29.u32);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r30.u32, ctx.xer);
    ctx.r10.u64 = value.slot;
    ctx.r9.u64 = value.top;
    ctx.r8.u64 = value.value;
    ctx.r7.u64 = value.tag;
    ctx.r11.u64 = value.next;
    if (!ctx.cr6.eq) {
      MoveLibraryStackTop(ctx.r30.u32, ctx.r31.u32);
      ctx.r11.u64 = value.next;
    }
    InternLibraryName(ctx.r30.u64, calls.intern);
    const auto result = fable2_ui_script_push_library_pair(base, ctx.r30.u32, ctx.r30.u32);
    ctx.r10.u64 = result.to;
    ctx.r9.u64 = result.value;
    ctx.r8.u64 = result.tag;
    ctx.r11.u64 = result.next - 8;
    ctx.r7.u64 = result.next;
    ctx.r3.u64 = 2;
    Leave(__restgprlr_27, 256);
  }

  void SetLibraryLocal() const {
    constexpr DebugLocalCalls calls{
      0x82BD0258, 0x82BD0268, 0x82BD0284, 0x82BD0294,
      0x82BD02B0, 0x82BD030C, 0x82BD0338, 0x82BD03C8,
    };
    if (!ReadDebugLocalFrame(calls)) return;
    ctx.r28.u64 = ctx.r29.u64 + 3;
    ctx.r4.u64 = ctx.r28.u64;
    Call(sub_82BC6DD8, 0x82BD02C4);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(GrowAndZeroBuffer_82BC55B8, 0x82BD02D0);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r31.u32, ctx.xer);
    if (!ctx.cr6.eq) MoveLibraryStackTop(ctx.r31.u32, ctx.r30.u32);
    const bool found = FindDebugLocal(calls);
    if (found) {
      const auto value =
          fable2_ui_script_set_debug_local(base, ctx.r31.u32, ctx.r28.u32, ctx.r29.u32);
      ctx.r10.u64 = value.top;
      ctx.r9.u64 = value.slot;
      ctx.r8.u64 = value.value;
      ctx.r7.u64 = value.tag;
    }
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    if (found) {
      InternLibraryName(ctx.r30.u64, calls.intern);
      ctx.r3.u64 = 1;
    } else {
      PublishMissingDebugLocal();
    }
    Leave(__restgprlr_27, 256);
  }

  void ReadWriteLibraryUpvalue() const {
    Enter(__savegprlr_27, 0x82BD03E0, 144);
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r4.u64 = 2;
    ctx.r31.u64 = ctx.r3.u64;
    Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BD03F4);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r29.s64 = kNoValue;
    const auto argument =
        fable2_ui_script_library_argument(base, ctx.r31.u32, 0, ctx.r29.u32);
    ctx.r10.u64 = argument.top;
    ctx.r11.u64 = argument.slot;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    bool valid = false;
    if (ctx.cr6.lt) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r29.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = argument.tag;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 6, ctx.xer);
        valid = ctx.cr6.eq;
      }
    }
    if (!valid) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r4.u64 = 1;
      ctx.r10.s64 = kScriptTypeNames;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 24);
      Call(sub_82BC68F0, 0x82BD043C);
    }
    const auto closure = fable2_ui_script_debug_closure(base, ctx.r31.u32, ctx.r29.u32);
    ctx.r3.u64 = closure.first;
    ctx.r30.u64 = closure.top;
    ctx.r11.u64 = closure.first < closure.top ? closure.slot : ctx.r29.u64;
    ctx.r10.u64 = closure.tag;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 6, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = closure.closure;
      ctx.r10.u64 = closure.native_closure;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r3.u64 = 0;
        Leave(__restgprlr_27, 144);
        return;
      }
    }
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r30.u32, ctx.xer);
      if (!ctx.cr6.lt) ctx.r3.u64 = ctx.r29.u64;
      ctx.r5.u64 = ctx.r1.u64 + 80;
      ctx.r4.u64 = ctx.r28.u64;
      Call(sub_82BC6680, 0x82BD049C);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        const auto value =
            fable2_ui_copy_script_value(base, ctx.r30.u32, REX_LOAD_U32(ctx.r1.u32 + 80));
        ctx.r10.u64 = value.payload;
        ctx.r9.u64 = value.kind;
        ctx.r8.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
        ctx.r11.u64 = ctx.r8.u64 - 8;
      }
    } else {
      ctx.r5.u64 = ctx.r28.u64;
      ctx.r4.u64 = 1;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC6718, 0x82BD04DC);
      ctx.r4.u64 = ctx.r3.u64;
    }
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 0;
    } else {
      InternLibraryName(ctx.r31.u64, 0x82BD0510);
      ctx.xer.ca = 1;
      ctx.r4.u64 = UINT64_MAX - ctx.r27.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndShiftAndCopy_82BC5690, 0x82BD051C);
      ctx.r3.u64 = ctx.r27.u64 + 1;
    }
    Leave(__restgprlr_27, 144);
  }

  void GetLibraryUpvalue() const {
    ctx.r4.u64 = 1;
    sub_82BD03D8(ctx, base);
  }

  void SetLibraryUpvalue() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    const bool valid = CheckLibraryArgument(16);
    if (valid) ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    if (!valid || ctx.cr6.eq) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = 3;
      ctx.r5.u64 = ctx.r11.u64 + 8120;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC67F0, 0x82BD0588);
    }
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BD03D8, 0x82BD0594);
    LeaveInline(96, false);
  }

  void PushDebugRegistryKey(uint32_t key, bool tag_first, uint32_t resume) const {
    const auto entry = fable2_ui_script_debug_registry_key(base, ctx.r31.u32, key, tag_first);
    ctx.r10.u64 = entry.global;
    ctx.r11.u64 = entry.top;
    ctx.r4.u64 = entry.top - 8;
    ctx.r3.u64 = entry.registry;
    Call(DispatchValue_821CF230, resume);
  }

  void DispatchLibraryHook() const {
    Enter(__savegprlr_28, 0x82BD05B0, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kScriptConstants;
    ctx.r29.u64 = 2;
    ctx.r30.u64 = ctx.r11.u64 + 860;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r9.u64 = ctx.r30.u64 - 798;
    PushDebugRegistryKey(ctx.r9.u32, true, 0x82BD05F4);
    const auto record = fable2_ui_script_debug_hook_record(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r8.u64 = record.payload;
    ctx.r7.u64 = record.tag;
    ctx.r6.u64 = record.slot;
    ctx.r11.u64 = record.next;
    ctx.r4.u64 = record.next - 8;
    ctx.r3.u64 = record.registry;
    Call(DispatchValue_821CF230, 0x82BD062C);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    const auto hook = fable2_ui_copy_script_value(base, ctx.r11.u32 - 8, ctx.r3.u32);
    ctx.r4.u64 = hook.payload;
    ctx.r5.s64 = kScriptConstants;
    ctx.r9.s64 = kNoValue;
    ctx.r8.u64 = hook.kind;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r11.u64 = ctx.r10.u64 - 8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 6, ctx.xer);
      if (ctx.cr6.eq) DispatchLibraryHookEvent();
    }
    Leave(__restgprlr_28, 128);
  }

  void DispatchLibraryHookEvent() const {
    const auto event = fable2_ui_script_debug_hook_event(base, ctx.r28.u32, ctx.r30.u32);
    ctx.r11.u64 = event.event;
    ctx.r29.u64 = 0;
    ctx.r9.u64 = event.offset;
    ctx.r4.u64 = event.name;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_script_push_nil(base, ctx.r31.u32);
    } else {
      InternLibraryName(ctx.r31.u64, 0x82BD06B8);
    }
    const auto line =
        fable2_ui_script_debug_hook_line(base, ctx.r31.u32, ctx.r28.u32, ctx.r1.u32 + 80);
    ctx.r11.u64 = static_cast<uint32_t>(line.line);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r11.s64 = line.line;
      ctx.r10.u64 = line.slot;
      ctx.r9.u64 = 3;
      ctx.fpscr.disableFlushMode();
      ctx.f0.u64 = ctx.r11.u64;
      ctx.f13.f64 = static_cast<double>(line.line);
      ctx.f12.f64 = static_cast<double>(std::bit_cast<float>(line.raw));
    }
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r4.u64 = ctx.r11.u64 - 24;
    Call(IncrementAndCheckThreshold_8219EE00, 0x82BD0710);
  }

  void PushLibraryHookTable() const {
    Enter(__savegprlr_29, 0x82BD0720, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kScriptConstants;
    ctx.r29.u64 = 2;
    ctx.r30.u64 = ctx.r11.u64 + 62;
    PushDebugRegistryKey(ctx.r30.u32, false, 0x82BD075C);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    const auto value = fable2_ui_copy_script_value(base, ctx.r11.u32 - 8, ctx.r3.u32);
    ctx.r8.u64 = value.payload;
    ctx.r9.s64 = kScriptConstants;
    ctx.r7.s64 = kNoValue;
    ctx.r6.u64 = value.kind;
    ctx.r11.u64 = uint64_t{REX_LOAD_U32(ctx.r31.u32 + 8)} - 8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r7.u32, ctx.xer);
    bool has_table = false;
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 5, ctx.xer);
      has_table = ctx.cr6.eq;
    }
    if (!has_table) {
      REX_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
      ctx.r5.u64 = 1;
      ctx.r4.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndAppendNode_82BC5CD8, 0x82BD07A8);
      const auto pair = fable2_ui_script_debug_table_pair(base, ctx.r31.u32, ctx.r30.u32);
      ctx.r4.s64 = -10000;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r10.u64 = pair.payload;
      ctx.r9.u64 = pair.tag;
      ctx.r11.u64 = pair.next - 8;
      ctx.r8.u64 = pair.next;
      Call(ProcessAndDispatchIndexedValue_822A5E98, 0x82BD07E8);
    }
    Leave(__restgprlr_29, 112);
  }

  bool CheckLibraryHookParameter(uint32_t resume) const {
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetIndexedPointer_82BC5448, resume);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r27.u32, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    return ctx.cr6.gt;
  }

  bool FindLibraryHookOption(char option, uint32_t resume) const {
    ctx.r4.u64 = static_cast<uint8_t>(option);
    ctx.r3.u64 = ctx.r25.u64;
    Call(FindChar_82CA3980, resume);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void ApplyLibraryHookSettings() const {
    ctx.r29.u64 = ctx.r28.u64 + 2;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r29.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BD0870);
    ctx.r23.u64 = 0;
    ctx.r26.s64 = kScriptTypeNames;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    bool has_string = ctx.cr6.eq;
    if (!has_string) {
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BD0894);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      has_string = !ctx.cr6.eq;
      if (has_string) {
        CollectIfNeeded(0x82BD08C0);
        ctx.r4.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(GetIndexedPointer_82BC5448, 0x82BD08CC);
      }
    }
    if (has_string) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
      ctx.xer.ca = ctx.r11.u32 > UINT32_MAX - 16;
      ctx.r25.u64 = ctx.r11.u64 + 16;
      ctx.cr0.compare<int32_t>(ctx.r25.s32, 0, ctx.xer);
      has_string = !ctx.cr0.eq;
    } else {
      ctx.r25.u64 = 0;
    }
    if (!has_string) {
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r26.u32 + 16);
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC68F0, 0x82BD08E8);
    }
    ctx.r4.u64 = ctx.r28.u64 + 3;
    if (CheckLibraryHookParameter(0x82BD08F4)) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BD0918);
      ctx.r28.u64 = ctx.r3.u64;
    } else {
      ctx.r28.u64 = 0;
    }
    ctx.r4.u64 = ctx.r24.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BD0928);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r27.u32, ctx.xer);
    bool has_function = false;
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 6, ctx.xer);
      has_function = ctx.cr6.eq;
    }
    if (!has_function) {
      ctx.r4.u64 = ctx.r24.u64;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r26.u32 + 24);
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC68F0, 0x82BD094C);
    }
    ctx.r29.u64 = 0;
    if (FindLibraryHookOption('c', 0x82BD095C)) ctx.r29.u64 = 1;
    if (FindLibraryHookOption('r', 0x82BD0974)) ctx.r29.u64 |= 2;
    if (FindLibraryHookOption('l', 0x82BD098C)) ctx.r29.u64 |= 4;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
    if (ctx.cr6.gt) ctx.r29.u64 |= 8;
    ctx.r10.u64 = ctx.r29.u64;
    ctx.r11.s64 = kScriptHookCallback;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r10.u64 = 0;
      ctx.r11.u64 = 0;
    }
    fable2_ui_script_store_hook_settings(base, ctx.r30.u32, ctx.r11.u32, ctx.r28.u32,
                                         ctx.r10.u32);
  }

  void SetLibraryHook() const {
    Enter(__savegprlr_23, 0x82BD07F8, 176);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r31.u64 = ctx.r3.u64;
    Call(sub_82BCFC68, 0x82BD0808);
    ctx.r28.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r24.u64 = ctx.r28.u64 + 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r24.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BD0820);
    ctx.r11.s64 = kScriptConstants;
    ctx.r27.s64 = kNoValue;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r27.u32, ctx.xer);
    bool enabled = false;
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      enabled = ctx.cr6.gt;
    }
    if (enabled) {
      ApplyLibraryHookSettings();
    } else {
      ctx.r4.u64 = ctx.r24.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(GrowAndZeroBuffer_82BC55B8, 0x82BD0848);
      ctx.r23.u64 = 0;
      fable2_ui_script_store_hook_settings(base, ctx.r30.u32, 0, 0, 0);
    }
    ctx.r3.u64 = ctx.r30.u64;
    Call(sub_82BD0718, 0x82BD09E0);
    const auto thread = fable2_ui_script_push_thread_reference(base, ctx.r30.u32, false, 2);
    ctx.r10.u64 = thread.slot;
    ctx.r11.u64 = thread.next - 8;
    ctx.r9.u64 = thread.next;
    ctx.r4.u64 = ctx.r24.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BD0A08);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    const auto value = fable2_ui_copy_script_value(base, ctx.r8.u32, ctx.r3.u32);
    ctx.r7.u64 = value.payload;
    ctx.r6.u64 = value.kind;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r30.u32, ctx.xer);
    const auto advanced = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r11.u64 = advanced;
    if (!ctx.cr6.eq) {
      MoveLibraryStackTop(ctx.r30.u32, ctx.r31.u32);
      ctx.r11.u64 = advanced;
    }
    ctx.r4.s64 = -3;
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndDispatchIndexedValue_822A5E98, 0x82BD0A60);
    ctx.r3.u64 = 0;
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r30.u32, -8);
    Leave(__restgprlr_23, 176);
  }

  void PushConfiguredLibraryHook() const {
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BD0718, 0x82BD0AD4);
    const auto reference = fable2_ui_script_push_thread_reference(base, ctx.r31.u32, true, 2);
    ctx.r10.u64 = reference.slot;
    ctx.r11.u64 = reference.next;
    ctx.r4.u64 = reference.next - 8;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32 - 16);
    Call(DispatchValue_821CF230, 0x82BD0AFC);
    ctx.r9.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    const auto value = fable2_ui_copy_script_value(base, ctx.r11.u32 - 8, ctx.r9.u32);
    ctx.r4.s64 = -2;
    ctx.r8.u64 = value.payload;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r7.u64 = value.kind;
    Call(ProcessAndRemoveFirstElement_82BC5630, 0x82BD0B20);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r30.u32, ctx.xer);
    if (!ctx.cr6.eq) MoveLibraryStackTop(ctx.r30.u32, ctx.r31.u32);
  }

  void GetLibraryHook() const {
    Enter(__savegprlr_29, 0x82BD0A80, 128);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r30.u64 = ctx.r3.u64;
    Call(sub_82BCFC68, 0x82BD0A90);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 64);
    ctx.r29.u64 = REX_LOAD_U8(ctx.r31.u32 + 54);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.s64 = -2101542912;
      ctx.r9.s64 = kScriptHookCallback;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    }
    if (ctx.cr6.eq) {
      PushConfiguredLibraryHook();
    } else {
      ctx.r11.s64 = kScriptErrors;
      ctx.r5.u64 = 13;
      ctx.r4.u64 = ctx.r11.u64 + 11328;
      ctx.r3.u64 = ctx.r30.u64;
      Call(InsertHashEntry_8219CDA8, 0x82BD0AC8);
    }
    const auto scratch = ctx.r1.u64 + 80;
    ctx.r11.u64 = fable2_ui_script_write_hook_mask(base, static_cast<uint32_t>(scratch),
                                                  ctx.r29.u32);
    ctx.r8.u64 = scratch;
    ctx.r7.u64 = 0;
    ctx.r9.u64 = scratch;
    ctx.r4.u64 = scratch;
    ctx.r5.u64 = ctx.r11.u32;
    ctx.r10.u64 = 0;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    Call(InsertHashEntry_8219CDA8, 0x82BD0BE0);
    const auto count = fable2_ui_script_push_hook_count(
        base, ctx.r30.u32, ctx.r31.u32, static_cast<uint32_t>(scratch));
    ctx.r9.u64 = static_cast<uint32_t>(count.count);
    ctx.r8.u64 = count.slot;
    ctx.r10.u64 = 3;
    ctx.r7.s64 = count.count;
    ctx.r3.u64 = 3;
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r7.u64;
    ctx.f13.f64 = static_cast<double>(count.count);
    ctx.f12.f64 = static_cast<double>(std::bit_cast<float>(count.raw));
    ctx.r11.u64 = count.before;
    ctx.r6.u64 = count.next;
    Leave(__restgprlr_29, 128);
  }

  void WriteDebugConsole(uint64_t message, uint32_t lookup, uint32_t write,
                         uint32_t stream_offset = 64) const {
    Call(GetGlobalPtr3_82240578, lookup);
    ctx.r4.u64 = ctx.r3.u64 + stream_offset;
    ctx.r3.u64 = message;
    Call(sub_82CA89A0, write);
  }

  bool ReadDebugConsoleLine(uint32_t lookup, uint32_t read) const {
    Call(GetGlobalPtr3_82240578, lookup);
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r4.u64 = 250;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(sub_82CA8FB8, read);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  bool RunDebugConsoleLine() const {
    const auto comparison =
        fable2_ui_script_compare_debug_command(base, ctx.r1.u64 + 96, ctx.r27.u64);
    ctx.r11.u64 = comparison.input;
    ctx.r10.u64 = comparison.command;
    ctx.r9.s64 = comparison.difference;
    ctx.r8.u64 = comparison.last;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r10.u64 = ctx.r1.u64 + 96;
    const auto length = fable2_ui_script_prepare_debug_command(
        base, ctx.r10.u32, ctx.r1.u32 + 88);
    ctx.r11.u64 = uint64_t{length} + 1;
    ctx.r9.u64 = length;
    ctx.r8.s64 = -2103312384;
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r5.u64 = ctx.r1.u64 + 88;
    ctx.r4.u64 = ctx.r8.u64 - 152;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    Call(ProcessAndConstructAndDispatch_82BC6130, 0x82BD0CF8);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      const auto call = fable2_ui_script_prepare_debug_call(base, ctx.r31.u32, ctx.r1.u32 + 80);
      ctx.r11.s64 = call.function;
      ctx.r10.s64 = -2101608448;
      ctx.r7.u64 = 0;
      ctx.r9.u64 = call.base;
      ctx.r5.u64 = ctx.r1.u64 + 80;
      ctx.r4.u64 = ctx.r10.u64 + 24864;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r6.u64 = call.displacement;
      Call(ProcessAndGuardedDispatch_822C05F8, 0x82BD0D30);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    }
    if (!ctx.cr6.eq) ReportDebugConsoleError();

    const auto stack = fable2_ui_script_pad_library_stack(base, ctx.r31.u32, 0);
    ctx.r11.u64 = stack.top;
    ctx.r10.u64 = stack.initial_limit;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (stack.padded) {
      ctx.r10.u64 = stack.next;
      ctx.r9.u64 = static_cast<uint32_t>(stack.next);
      ctx.r8.u64 = stack.final_limit;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
    }
    ctx.r11.u64 = stack.final_limit;
    return true;
  }

  void ReportDebugConsoleError() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = ctx.r11.u64 - 8;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 - 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    bool text = ctx.cr6.eq;
    if (!text) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BD0D54);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      text = !ctx.cr6.eq;
      if (text) {
        CollectIfNeeded(0x82BD0D80);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r4.u64 = ctx.r11.u64 - 8;
      }
    }
    if (text) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32);
      ctx.r30.u64 = ctx.r11.u64 + 16;
    } else {
      ctx.r30.u64 = 0;
    }
    WriteDebugConsole(ctx.r30.u64, 0x82BD0D94, 0x82BD0DA0);
    WriteDebugConsole(ctx.r26.u64, 0x82BD0DA4, 0x82BD0DB0);
  }

  void RunLibraryDebugConsole() const {
    Enter(__savegprlr_25, 0x82BD0C28, 416);
    ctx.r31.u64 = ctx.r3.u64;
    Call(GetGlobalPtr3_82240578, 0x82BD0C34);
    ctx.r11.s64 = kScriptErrors;
    ctx.r4.u64 = ctx.r3.u64 + 64;
    ctx.r25.u64 = ctx.r11.u64 + 11344;
    ctx.r3.u64 = ctx.r25.u64;
    Call(sub_82CA89A0, 0x82BD0C48);
    if (ReadDebugConsoleLine(0x82BD0C4C, 0x82BD0C5C)) {
      ctx.r11.s64 = -2113929216;
      ctx.r10.s64 = kScriptErrors;
      ctx.r9.s64 = kScriptErrors;
      ctx.r29.u64 = 0;
      ctx.r26.u64 = ctx.r11.u64 + 3200;
      ctx.r28.u64 = ctx.r10.u64 + 11364;
      ctx.r27.u64 = ctx.r9.u64 + 11356;
      while (RunDebugConsoleLine()) {
        WriteDebugConsole(ctx.r25.u64, 0x82BD0DF0, 0x82BD0DFC);
        if (!ReadDebugConsoleLine(0x82BD0E00, 0x82BD0E10)) break;
      }
    }
    ctx.r3.u64 = 0;
    Leave(__restgprlr_25, 416);
  }

  void InitializeLibraryMetatable() const {
    EnterInline(96, false);
    ctx.r11.s64 = kScriptConstants;
    ctx.r10.s64 = -2113929216;
    ctx.r5.u64 = ctx.r11.u64 + 1136;
    ctx.r4.u64 = ctx.r10.u64 + 3336;
    ctx.r6.u64 = 0;
    ctx.r31.u64 = ctx.r3.u64;
    Call(ProcessAndCountAndProcess_82BC7060, 0x82BD4DCC);
    ctx.r9.s64 = kScriptErrors;
    ctx.r4.s64 = -1;
    ctx.r5.u64 = ctx.r9.u64 + 9476;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndHashString2_821E1408, 0x82BD4DE0);
    ctx.r8.s64 = kScriptErrors;
    ctx.r4.s64 = -2;
    ctx.r5.u64 = ctx.r8.u64 + 9484;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ComputeStringHash_82BC5EB0, 0x82BD4DF4);
    ctx.r5.u64 = 1;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndAppendNode_82BC5CD8, 0x82BD4E04);
    ctx.r7.s64 = -2113929216;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r7.u64 + 3224;
    ctx.r3.u64 = ctx.r31.u64;
    Call(InsertHashEntry_8219CDA8, 0x82BD4E18);
    const auto metatable = fable2_ui_script_push_stack_relative(base, ctx.r31.u32, -16);
    ctx.r6.u64 = metatable.top;
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = metatable.value;
    ctx.r11.u64 = metatable.next - 8;
    ctx.r10.u64 = metatable.next;
    Call(ProcessAndDispatchByType_82BC5FF0, 0x82BD4E44);
    ctx.r9.s64 = -2113142784;
    fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    ctx.r4.s64 = -2;
    ctx.r5.u64 = ctx.r9.u64 - 9496;
    ctx.r3.u64 = ctx.r31.u64;
    const auto library = fable2_ui_script_push_stack_relative(base, ctx.r31.u32, -16);
    ctx.r8.u64 = library.value;
    ctx.r7.u64 = library.tag;
    ctx.r6.u64 = library.next;
    ctx.r11.u64 = library.next - 8;
    Call(ComputeStringHash_82BC5EB0, 0x82BD4E80);
    ctx.r3.u64 = 1;
    ctx.r5.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    ctx.r11.u64 = ctx.r5.u64 + 8;
    LeaveInline(96, false);
  }

  bool ConvertLibraryPrintArgument() const {
    const auto conversion = fable2_ui_script_push_stack_relative(base, ctx.r31.u32, -8);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r10.u64 = conversion.value;
    ctx.r9.u64 = conversion.tag;
    ctx.r11.u64 = conversion.next - 8;
    ctx.r8.u64 = conversion.next;
    Call(GetIndexedPointer_82BC5448, 0x82BD4F18);
    ctx.r7.u64 = ctx.r3.u64;
    const auto argument = fable2_ui_script_push_library_value(base, ctx.r31.u32, ctx.r7.u32);
    ctx.r6.u64 = argument.top;
    ctx.r5.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r11.u64 = argument.next;
    ctx.r4.u64 = argument.next - 16;
    Call(IncrementAndCheckThreshold_8219EE00, 0x82BD4F4C);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r4.u64 = ctx.r11.u64 - 8;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 - 4);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BD4F68);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) return false;
      CollectIfNeeded(0x82BD4F8C);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r4.u64 = ctx.r11.u64 - 8;
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32);
    ctx.xer.ca = ctx.r11.u32 > UINT32_MAX - 16;
    ctx.r29.u64 = ctx.r11.u64 + 16;
    ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    return !ctx.cr0.eq;
  }

  void PrintLibraryArguments() const {
    Enter(__savegprlr_27, 0x82BD4EB0, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = kScriptErrors;
    ctx.r4.s64 = -10002;
    ctx.r5.u64 = ctx.r10.u64 + 7616;
    const auto args = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = args.bottom;
    ctx.r9.u64 = args.top;
    ctx.r8.u64 = args.delta;
    ctx.xer.ca = args.carry;
    ctx.r28.s64 = args.count;
    Call(ProcessAndHashString2_821E1408, 0x82BD4ED8);
    ctx.r30.u64 = 1;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 1, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r11.s64 = -2113208320;
      ctx.r27.u64 = ctx.r11.u64 - 27472;
      do {
        if (!ConvertLibraryPrintArgument()) {
          ctx.r11.s64 = kScriptErrors;
          ctx.r3.u64 = ctx.r31.u64;
          ctx.r4.u64 = ctx.r11.u64 + 8500;
          Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD5010);
          Leave(__restgprlr_27, 144);
          return;
        }
        ctx.cr6.compare<int32_t>(ctx.r30.s32, 1, ctx.xer);
        if (ctx.cr6.gt) WriteDebugConsole(ctx.r27.u64, 0x82BD4FAC, 0x82BD4FB8, 32);
        WriteDebugConsole(ctx.r29.u64, 0x82BD4FBC, 0x82BD4FC8, 32);
        ++ctx.r30.u64;
        ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
        ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r28.s32, ctx.xer);
      } while (!ctx.cr6.gt);
    }
    Call(GetGlobalPtr3_82240578, 0x82BD4FE4);
    ctx.r11.s64 = -2113929216;
    ctx.r4.u64 = ctx.r3.u64 + 32;
    ctx.r3.u64 = ctx.r11.u64 + 3200;
    Call(sub_82CA89A0, 0x82BD4FF4);
    ctx.r3.u64 = 0;
    Leave(__restgprlr_27, 144);
  }

  bool HasPositiveLibraryArgument(uint32_t field) const {
    const auto argument = fable2_ui_script_library_argument(base, ctx.r31.u32, field, ctx.r30.u32);
    ctx.r11.u64 = argument.slot;
    ctx.r10.u64 = argument.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) return false;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r11.u64 = argument.tag;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    return ctx.cr6.gt;
  }

  void ReadFirstLibraryArgument(PPCRegister& result) const {
    result.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.cr6.compare<uint32_t>(result.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.lt) result.u64 = ctx.r30.u64;
  }

  void PushLibraryNumericNil() const {
    ctx.r10.u64 = 0;
    ctx.r3.u64 = 1;
    ctx.r9.u64 = fable2_ui_script_push_nil(base, ctx.r31.u32);
    ctx.r11.u64 = ctx.r9.u64 - 8;
  }

  void ConvertLibraryDecimal() const {
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC6DD8, 0x82BD5078);
    ReadFirstLibraryArgument(ctx.r3);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r1.u64 + 88;
      Call(ProcessAndCheckAndProcess3_82BCBD48, 0x82BD50A0);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        PushLibraryNumericNil();
        return;
      }
    }
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82188568, 0x82BD50B4);
    ctx.fpscr.disableFlushMode();
    const auto result = fable2_ui_script_push_library_number(base, ctx.r31.u32, ctx.f1.f64);
    ctx.r10.u64 = 3;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = result.next - 8;
    ctx.r9.u64 = result.next;
  }

  void ReadLibraryIntegerText() const {
    ReadFirstLibraryArgument(ctx.r4);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    bool text = ctx.cr6.eq;
    if (!text) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BD50EC);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      text = !ctx.cr6.eq;
      if (text) {
        CollectIfNeeded(0x82BD5118);
        ReadFirstLibraryArgument(ctx.r4);
      }
    }
    if (text) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32);
      ctx.xer.ca = ctx.r11.u32 > UINT32_MAX - 16;
      ctx.r30.u64 = ctx.r11.u64 + 16;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      text = !ctx.cr0.eq;
    } else {
      ctx.r30.u64 = 0;
    }
    if (!text) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r4.u64 = 1;
      ctx.r10.s64 = kScriptTypeNames;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
      Call(sub_82BC68F0, 0x82BD5150);
    }
  }

  void ReadLibraryIntegerSuffix(uint32_t resume) const {
    Call(GetGlobalValue_82CB7D90, resume);
    const auto suffix =
        fable2_ui_script_library_number_suffix(base, ctx.r1.u32 + 80, ctx.r3.u32);
    ctx.r11.u64 = suffix.string;
    ctx.r10.u64 = suffix.byte;
    ctx.r9.u64 = suffix.offset;
    ctx.r8.u64 = suffix.category;
    ctx.r7.u64 = suffix.category & 8;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
  }

  void ConvertLibraryInteger() const {
    ReadLibraryIntegerText();
    ctx.cr6.compare<int32_t>(ctx.r29.s32, 2, ctx.xer);
    bool valid = !ctx.cr6.lt;
    if (valid) {
      ctx.cr6.compare<int32_t>(ctx.r29.s32, 36, ctx.xer);
      valid = !ctx.cr6.gt;
    }
    if (!valid) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = 2;
      ctx.r5.u64 = ctx.r11.u64 + 8544;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC67F0, 0x82BD5174);
    }
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r30.u64;
    Call(sub_82CA6300, 0x82BD5184);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) {
      PushLibraryNumericNil();
      return;
    }
    ReadLibraryIntegerSuffix(0x82BD5198);
    while (!ctx.cr6.eq) {
      ++ctx.r11.u64;
      REX_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
      ReadLibraryIntegerSuffix(0x82BD51C0);
    }
    ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      PushLibraryNumericNil();
      return;
    }
    ctx.r11.u64 = ctx.r29.u32;
    ctx.r9.u64 = 3;
    REX_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
    ctx.fpscr.disableFlushMode();
    ctx.f0.u64 = ctx.r11.u64;
    ctx.f13.f64 = static_cast<double>(ctx.r29.u32);
    ctx.f12.f64 = static_cast<double>(static_cast<float>(ctx.f13.f64));
    const auto result = fable2_ui_script_push_library_number(base, ctx.r31.u32, ctx.f12.f64);
    ctx.r10.u64 = result.slot;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = result.next - 8;
    ctx.r8.u64 = result.next;
  }

  void ConvertLibraryNumber() const {
    Enter(__savegprlr_29, 0x82BD5020, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = kNoValue;
    bool integer = HasPositiveLibraryArgument(8);
    if (integer) {
      ctx.r4.u64 = 2;
      Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BD5060);
      ctx.r29.u64 = ctx.r3.u64;
      ctx.cr6.compare<int32_t>(ctx.r29.s32, 10, ctx.xer);
      integer = !ctx.cr6.eq;
    }
    if (integer) ConvertLibraryInteger();
    else ConvertLibraryDecimal();
    Leave(__restgprlr_29, 128);
  }

  void RaiseLibraryError() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = kNoValue;
    if (HasPositiveLibraryArgument(8)) {
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BD52A4);
      ctx.r5.u64 = ctx.r3.u64;
    } else {
      ctx.r5.u64 = 1;
    }
    NormalizeLibraryStack(8);
    Call(sub_82BC5870, 0x82BD5300);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<int32_t>(ctx.r5.s32, 0, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r4.u64 = ctx.r5.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess153_82BC6980, 0x82BD531C);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
        if (!ctx.cr6.lt) ctx.r10.u64 = ctx.r30.u64;
        const auto argument = fable2_ui_script_push_library_value(base, ctx.r31.u32, ctx.r10.u32);
        ctx.r9.u64 = argument.value;
        ctx.r4.u64 = 2;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r8.u64 = argument.tag;
        ctx.r11.u64 = argument.next - 8;
        ctx.r7.u64 = argument.next;
        Call(sub_82BC6490, 0x82BD5358);
      }
    }
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess156_82BC9788, 0x82BD5360);
    ctx.r3.u64 = 0;
    LeaveInline(112, true);
  }

  void ReportLibraryMissingArgument(uint32_t index, uint32_t resume) const {
    ctx.r11.s64 = kScriptErrors;
    ctx.r4.u64 = index;
    ctx.r5.u64 = ctx.r11.u64 + 8120;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC67F0, resume);
  }

  bool ReadLibraryValueArgument(uint32_t offset, PPCRegister& top, uint32_t missing) const {
    const auto arg = fable2_ui_script_library_argument(base, ctx.r31.u32, offset, missing);
    ctx.r11.u64 = arg.slot;
    top.u64 = arg.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, top.u32, ctx.xer);
    if (!ctx.cr6.lt) return false;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, missing, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r11.u64 = arg.tag;
    return true;
  }

  void ReportLibraryArgumentType(uint32_t index, uint32_t tag, uint32_t resume) const {
    ctx.r11.s64 = kScriptConstants;
    ctx.r4.u64 = index;
    ctx.r10.s64 = kScriptTypeNames;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + tag * 4);
    Call(sub_82BC68F0, resume);
  }

  void RequireLibraryTable(PPCRegister& sentinel, uint32_t resume) const {
    sentinel.s64 = kNoValue;
    const bool valid = ReadLibraryValueArgument(0, ctx.r10, sentinel.u32);
    if (valid) ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
    if (!valid || !ctx.cr6.eq) ReportLibraryArgumentType(1, 5, resume);
  }

  bool ReadLibraryMetatable(uint32_t resume) const {
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndLookupIndexedPointer_82BC5D40, resume);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void ReadLibraryMetatableProtection(uint32_t resume) const {
    ctx.r11.s64 = kScriptErrors;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r11.u64 + 8564;
    Call(ProcessAndInsertHash_82BC6F70, resume);
  }

  void GetProtectedLibraryMetatable() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    const bool valid = CheckLibraryArgument(0);
    if (valid) ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    if (!valid || ctx.cr6.eq) ReportLibraryMissingArgument(1, 0x82BD53D4);
    if (!ReadLibraryMetatable(0x82BD53E0)) {
      ctx.r10.u64 = 0;
      ctx.r9.u64 = fable2_ui_script_push_nil(base, ctx.r31.u32);
      ctx.r11.u64 = ctx.r9.u64 - 8;
    } else if (ReadLibraryMetatable(0x82BD5410)) {
      ReadLibraryMetatableProtection(0x82BD5428);
    }
    ctx.r3.u64 = 1;
    LeaveInline(96, false);
  }

  void SetProtectedLibraryMetatable() const {
    EnterInline(128, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r8.s64 = kNoValue;
    const auto replacement = fable2_ui_script_library_argument(base, ctx.r31.u32, 8, ctx.r8.u32);
    ctx.r10.u64 = replacement.slot - 8;
    ctx.r9.u64 = replacement.top;
    ctx.r11.u64 = replacement.slot;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    bool present = ctx.cr6.lt;
    if (present) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r8.u32, ctx.xer);
      present = !ctx.cr6.eq;
    }
    if (present) ctx.r30.u64 = replacement.tag;
    else ctx.r30.s64 = -1;
    const bool valid = ReadLibraryValueArgument(0, ctx.r9, ctx.r8.u32);
    if (valid) ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
    if (!valid || !ctx.cr6.eq) ReportLibraryArgumentType(1, 5, 0x82BD54BC);
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r30.s32, 5, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = 2;
      ctx.r5.u64 = ctx.r11.u64 + 8576;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC67F0, 0x82BD54E0);
    }
    if (ReadLibraryMetatable(0x82BD54EC)) {
      ReadLibraryMetatableProtection(0x82BD5504);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r4.u64 = ctx.r11.u64 + 8600;
        Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD551C);
      }
    }
    NormalizeLibraryStack(16);
    Call(ProcessAndDispatchByType_82BC5FF0, 0x82BD5574);
    ctx.r3.u64 = 1;
    LeaveInline(128, true);
  }

  void ResolveLibraryEnvironmentTarget() const {
    Enter(__savegprlr_29, 0x82BD5598, 256);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.s64 = kNoValue;
    const auto arg = fable2_ui_script_library_argument(base, ctx.r31.u32, 0, ctx.r29.u32);
    ctx.r11.u64 = arg.slot;
    ctx.r10.u64 = arg.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    bool present = ctx.cr6.lt;
    if (present) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r29.u32, ctx.xer);
      present = !ctx.cr6.eq;
      if (present) {
        ctx.r9.u64 = arg.tag;
        ctx.cr6.compare<int32_t>(ctx.r9.s32, 6, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
          const auto result = fable2_ui_script_push_library_value(base, ctx.r31.u32, ctx.r11.u32);
          ctx.r9.u64 = result.value;
          ctx.r8.u64 = result.tag;
          ctx.r11.u64 = result.next - 8;
          ctx.r7.u64 = result.next;
          Leave(__restgprlr_29, 256);
          return;
        }
      }
    }
    ctx.cr6.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
    bool read_depth = ctx.cr6.eq;
    if (!read_depth) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
      if (ctx.cr6.lt) ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r29.u32, ctx.xer);
      if (present) {
        ctx.r11.u64 = arg.tag;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
        read_depth = ctx.cr6.gt;
      }
    }
    if (read_depth) {
      ctx.r4.u64 = 1;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BD5634);
      ctx.r30.u64 = ctx.r3.u64;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      if (ctx.cr6.lt) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r4.u64 = 1;
        ctx.r5.u64 = ctx.r11.u64 + 8636;
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BC67F0, 0x82BD5654);
      }
    } else {
      ctx.r30.u64 = 1;
    }
    ctx.r5.u64 = ctx.r1.u64 + 112;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndIterateAndProcess_82A2B3C0, 0x82BD5664);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = 1;
      ctx.r5.u64 = ctx.r11.u64 + 8664;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC67F0, 0x82BD5680);
    }
    ctx.r11.s64 = kScriptErrors;
    ctx.r4.u64 = ctx.r11.u64 + 8680;
    ctx.r5.u64 = ctx.r1.u64 + 112;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndComputeAndProcess26_82BC8CB8, 0x82BD5694);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8) - uint64_t{8};
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r29.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r5.u64 = ctx.r30.u64;
        ctx.r4.u64 = ctx.r11.u64 + 8684;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD56C4);
      }
    }
    Leave(__restgprlr_29, 256);
  }

  void ReadLibraryEnvironment() const {
    EnterInline(96, false);
    ctx.r4.u64 = 1;
    ctx.r31.u64 = ctx.r3.u64;
    Call(sub_82BD5590, 0x82BD56EC);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32 - 8);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 6, ctx.xer);
    bool use_state_environment = false;
    if (ctx.cr6.eq) {
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 - 8);
      ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + 6);
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      use_state_environment = !ctx.cr6.eq;
    }
    if (use_state_environment) {
      const auto result = fable2_ui_script_push_library_value(base, ctx.r31.u32, ctx.r31.u32 + 68);
      ctx.r10.u64 = result.value;
      ctx.r9.u64 = result.tag;
      ctx.r11.u64 = result.next - 8;
      ctx.r8.u64 = result.next;
    } else {
      ctx.r4.s64 = -1;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC5DD0, 0x82BD5738);
    }
    ctx.r3.u64 = 1;
    LeaveInline(96, false);
  }

  bool WantsThreadEnvironment() const {
    ReadFirstLibraryArgument(ctx.r10);
    ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r10.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r1.u64 + 96;
      ctx.r3.u64 = ctx.r10.u64;
      Call(ProcessAndCheckAndProcess3_82BCBD48, 0x82BD5818);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (ctx.cr6.eq) return false;
    }
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82188568, 0x82BD582C);
    ctx.r11.s64 = -2113273856;
    ctx.fpscr.disableFlushMode();
    PPCRegister zero;
    zero.u32 = REX_LOAD_U32(ctx.r11.u32 - 27468);
    ctx.f0.f64 = double(zero.f32);
    ctx.cr6.compare(ctx.f1.f64, ctx.f0.f64);
    return ctx.cr6.eq;
  }

  void WriteLibraryEnvironment() const {
    EnterInline(128, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = kNoValue;
    const bool present = ReadLibraryValueArgument(8, ctx.r10, ctx.r30.u32);
    if (present) ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
    if (!present || !ctx.cr6.eq) ReportLibraryArgumentType(2, 5, 0x82BD57B0);

    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BD5590, 0x82BD57BC);
    const auto arg = fable2_ui_script_library_argument(base, ctx.r31.u32, 8, ctx.r30.u32);
    ctx.r10.u64 = arg.slot;
    ctx.r11.u64 = arg.top;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r10.u64 = ctx.r30.u64;
    const auto buffer = fable2_ui_script_push_library_value(base, ctx.r31.u32, ctx.r10.u32);
    ctx.r9.u64 = buffer.value;
    ctx.r8.u64 = buffer.tag;
    if (WantsThreadEnvironment()) {
      const auto thread = fable2_ui_script_push_thread_reference(base, ctx.r31.u32, true, 8);
      ctx.r11.u64 = thread.next - 8;
      ctx.r10.u64 = 8;
      ctx.r4.s64 = -2;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r9.u64 = thread.next;
      Call(ProcessAndShiftAndCopy_82BC5690, 0x82BD5864);
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndCheckAndProcess2_822C06C0, 0x82BD586C);
      ctx.r3.u64 = 0;
    } else {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32 - 16);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 6, ctx.xer);
      bool read_only = false;
      if (ctx.cr6.eq) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 - 16);
        ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 6);
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
        read_only = !ctx.cr6.eq;
      }
      if (!read_only) {
        ctx.r4.s64 = -2;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndCheckAndProcess2_822C06C0, 0x82BD58A0);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        read_only = ctx.cr6.eq;
      }
      if (read_only) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r4.u64 = ctx.r11.u64 + 8736;
        Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD58B8);
      }
      ctx.r3.u64 = 1;
    }
    LeaveInline(128, true);
  }

  void CompareLibraryRawEquality() const {
    Enter(__savegprlr_29, 0x82BD58E0, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = kScriptErrors;
    ctx.r30.s64 = kNoValue;
    ctx.r29.u64 = ctx.r10.u64 + 8120;
    const bool left = ReadLibraryValueArgument(0, ctx.r9, ctx.r30.u32);
    if (left) ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    if (!left || ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = 1;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC67F0, 0x82BD592C);
    }
    const bool right = ReadLibraryValueArgument(8, ctx.r10, ctx.r30.u32);
    if (right) ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    if (!right || ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC67F0, 0x82BD5964);
    }
    ctx.r5.u64 = 2;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC58D0, 0x82BD5974);
    const auto equal = fable2_ui_script_push_library_boolean(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = equal.slot;
    ctx.r9.u64 = 1;
    ctx.r8.u64 = equal.boolean ^ 1;
    ctx.r3.u64 = 1;
    ctx.r7.u64 = equal.boolean;
    ctx.r11.u64 = equal.top - 8;
    ctx.r6.u64 = equal.top;
    Leave(__restgprlr_29, 112);
  }

  void GetLibraryRawValue() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    RequireLibraryTable(ctx.r30, 0x82BD5A04);
    const bool key = ReadLibraryValueArgument(8, ctx.r10, ctx.r30.u32);
    if (key) ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    if (!key || ctx.cr6.eq) ReportLibraryMissingArgument(2, 0x82BD5A40);
    NormalizeLibraryStack(16);
    ctx.r10.u64 = ctx.r11.u64;
    ctx.r11.u64 -= 16;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r10.u64 - 8;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32);
    Call(DispatchValue_821CF230, 0x82BD5AA4);
    ctx.r10.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = 1;
    const auto result = fable2_ui_copy_script_value(base, ctx.r11.u32 - 8, ctx.r10.u32);
    ctx.r9.u64 = result.payload;
    ctx.r8.u64 = result.kind;
    LeaveInline(112, true);
  }

  void SetLibraryRawValue() const {
    Enter(__savegprlr_29, 0x82BD5AE0, 112);
    ctx.r31.u64 = ctx.r3.u64;
    RequireLibraryTable(ctx.r29, 0x82BD5B2C);
    ctx.r10.s64 = kScriptErrors;
    ctx.r30.u64 = ctx.r10.u64 + 8120;
    const bool key = ReadLibraryValueArgument(8, ctx.r9, ctx.r29.u32);
    if (key) ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    if (!key || ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC67F0, 0x82BD5B6C);
    }
    const bool value = ReadLibraryValueArgument(16, ctx.r10, ctx.r29.u32);
    if (value) ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    if (!value || ctx.cr6.eq) {
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = 3;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BC67F0, 0x82BD5BA4);
    }
    NormalizeLibraryStack(24);
    Call(ProcessAndDispatchIndexedValue_822A5E98, 0x82BD5BFC);
    ctx.r3.u64 = 1;
    Leave(__restgprlr_29, 112);
  }

  void CallLibraryCollector(uint32_t resume) const {
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchAndProcess27_82BC62B8, resume);
  }

  void ReadLibraryCollectorCount() const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r7.u64 = 3;
    ctx.r4.u64 = 0;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    CallLibraryCollector(0x82BD5C30);
    ctx.r11.s64 = ctx.r3.s32;
    StoreLibraryInteger(ctx.r11, 80);
    ctx.f0.u64 = ctx.r11.u64;
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    ctx.f12.f64 = static_cast<float>(ctx.f13.f64);
    const auto result = fable2_ui_script_push_library_number(base, ctx.r31.u32, ctx.f12.f64);
    ctx.r10.u64 = result.slot;
    ctx.r9.u64 = 3;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = result.next - 8;
    ctx.r8.u64 = result.next;
    LeaveInline(112, false);
  }

  void StoreLibraryInteger(const PPCRegister& value, uint32_t offset) const {
    REX_STORE_U64(ctx.r1.u32 + offset, value.u64);
    ctx.fpscr.disableFlushMode();
  }

  void PushLibraryCollectorNumeric() const {
    ctx.r11.s64 = ctx.r30.s32;
    ctx.r9.u64 = 3;
    StoreLibraryInteger(ctx.r11, 80);
    ctx.f0.u64 = ctx.r11.u64;
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    ctx.f12.f64 = static_cast<float>(ctx.f13.f64);
    const auto result = fable2_ui_script_push_library_number(base, ctx.r31.u32, ctx.f12.f64);
    ctx.r11.u64 = result.next - 8;
    ctx.r8.u64 = result.next;
  }

  void PushLibraryCollectorTotal() const {
    ctx.r7.u64 = 4;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r4.u64 = 0;
    CallLibraryCollector(0x82BD5DB0);
    ctx.r10.s64 = ctx.r3.s32;
    ctx.r11.s64 = ctx.r30.s32;
    StoreLibraryInteger(ctx.r10, 80);
    ctx.f0.u64 = ctx.r10.u64;
    REX_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
    ctx.f12.u64 = ctx.r11.u64;
    ctx.f10.f64 = static_cast<double>(ctx.f12.s64);
    ctx.r8.s64 = -2113273856;
    ctx.f13.f64 = static_cast<double>(ctx.f0.s64);
    PPCRegister scale;
    scale.u32 = REX_LOAD_U32(ctx.r8.u32 - 2112);
    ctx.f0.f64 = double(scale.f32);
    ctx.f9.f64 = static_cast<float>(ctx.f10.f64);
    ctx.r7.u64 = 3;
    ctx.r3.u64 = 1;
    ctx.f11.f64 = static_cast<float>(ctx.f13.f64);
    ctx.f8.f64 = fable2_ui_script_gc_total(ctx.f11.f64, ctx.f0.f64, ctx.f9.f64);
    const auto result = fable2_ui_script_push_library_number(base, ctx.r31.u32, ctx.f8.f64);
    ctx.r9.u64 = result.slot;
    ctx.r11.u64 = result.next - 8;
    ctx.r6.u64 = result.next;
  }

  void RunLibraryCollector() const {
    Enter(__savegprlr_28, 0x82BD5C80, 144);
    ctx.r11.s64 = kScriptConstants;
    ctx.r10.s64 = kScriptErrors;
    ctx.r29.s64 = kScriptConstants + 832;
    ctx.r5.u64 = ctx.r10.u64 + 8476;
    ctx.r6.u64 = ctx.r29.u64 - 32;
    ctx.r4.u64 = 1;
    ctx.r31.u64 = ctx.r3.u64;
    Call(sub_82BC6AF8, 0x82BD5CA4);
    ctx.r30.u64 = ctx.r3.u64;
    const auto arg = fable2_ui_script_library_argument(base, ctx.r31.u32, 8, static_cast<uint32_t>(kNoValue));
    ctx.r11.u64 = arg.slot;
    ctx.r9.u64 = arg.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    bool has_parameter = false;
    if (ctx.cr6.lt) {
      ctx.r10.s64 = kScriptConstants;
      ctx.r9.s64 = kNoValue;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = arg.tag;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
        has_parameter = ctx.cr6.gt;
      }
    }
    if (has_parameter) {
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BD5CEC);
      ctx.r4.u64 = ctx.r3.u64;
    } else {
      ctx.r4.u64 = 0;
    }
    ctx.r28.u64 = ctx.r30.u32 * 4u;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    ctx.r7.u64 = REX_LOAD_U32(ctx.r28.u32 + ctx.r29.u32);
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 7, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r30.s64 = -1;
    } else {
      CallLibraryCollector(0x82BD5D10);
      ctx.r30.u64 = ctx.r3.u64;
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + ctx.r29.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
    if (ctx.cr6.eq) {
      PushLibraryCollectorTotal();
    } else {
      ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
      ctx.r3.u64 = 1;
      if (ctx.cr6.eq) {
        const auto result = fable2_ui_script_push_library_boolean(base, ctx.r31.u32, ctx.r30.u32);
        ctx.r9.u64 = 1;
        ctx.r8.u64 = result.boolean ^ 1;
        ctx.r7.u64 = result.boolean;
        ctx.r11.u64 = result.top - 8;
        ctx.r6.u64 = result.top;
      } else {
        PushLibraryCollectorNumeric();
      }
    }
    Leave(__restgprlr_28, 144);
  }

  bool HasRequiredLibraryArgument() const {
    if (!ReadLibraryValueArgument(0, ctx.r10, ctx.r30.u32)) return false;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    return !ctx.cr6.eq;
  }

  void PushLibraryCString(uint32_t resume) const {
    const uint32_t length = fable2_ui_measure_pool_string(base, ctx.r4.u32);
    ctx.r10.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r11.u64 = length;
    ctx.r5.u64 = length;
    Call(InsertHashEntry_8219CDA8, resume);
  }

  void ReadLibraryTypeName() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = kNoValue;
    if (!HasRequiredLibraryArgument()) ReportLibraryMissingArgument(1, 0x82BD5E68);
    bool push_name = true;
    if (HasRequiredLibraryArgument()) {
      ctx.r9.s64 = kScriptConstants;
      ctx.r8.u64 = ctx.r11.u32 * 4u;
      ctx.r7.s64 = kScriptTypeNames;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r7.u32);
      ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
      push_name = !ctx.cr6.eq;
    } else {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = ctx.r11.u64 + 7936;
    }
    if (push_name) {
      PushLibraryCString(0x82BD5EBC);
    } else {
      ctx.r10.u64 = fable2_ui_script_push_nil(base, ctx.r31.u32);
      ctx.r11.u64 = ctx.r10.u64 - 8;
    }
    ctx.r3.u64 = 1;
    LeaveInline(112, true);
  }

  void ReadLibraryTableNext() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    const bool present = CheckLibraryArgument(0);
    if (present) ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
    if (!present || !ctx.cr6.eq) ReportLibraryArgumentType(1, 5, 0x82BD5F64);
    ctx.r30.u64 = 0;
    const auto stack = fable2_ui_script_pad_library_stack(base, ctx.r31.u32, 16);
    ctx.r10.u64 = stack.top;
    ctx.r9.u64 = stack.initial_limit;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (stack.padded) {
      ctx.r10.u64 = stack.next;
      ctx.r9.u64 = static_cast<uint32_t>(stack.next);
      ctx.r8.u64 = stack.final_limit;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
    }
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r11.u64 = stack.final_limit;
    Call(ProcessAndSearchAndAdjustCounter_82188508, 0x82BD5FBC);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 1;
      ctx.r10.u64 = fable2_ui_script_push_nil(base, ctx.r31.u32);
      ctx.r11.u64 = ctx.r10.u64 - 8;
    } else {
      ctx.r3.u64 = 2;
    }
    LeaveInline(112, true);
  }

  ScriptLibraryPush PushLibraryIteratorState(uint32_t argument_error) const {
    RequireLibraryTable(ctx.r30, argument_error);
    const auto iterator = fable2_ui_script_library_iterator_capture(base, ctx.r31.u32);
    ctx.r9.u64 = iterator.captures;
    ctx.r11.u64 = uint64_t{iterator.closure} + 20;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 1, ctx.xer);
    if (ctx.cr6.lt) ctx.r11.u64 = ctx.r30.u64;
    const auto capture = fable2_ui_script_push_library_value(base, ctx.r31.u32, ctx.r11.u32);
    ctx.r8.u64 = capture.tag;
    ReadFirstLibraryArgument(ctx.r10);
    return fable2_ui_script_push_library_value(base, ctx.r31.u32, ctx.r10.u32);
  }

  void PushLibraryPairsIterator() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    const auto table = PushLibraryIteratorState(0x82BD605C);
    ctx.r9.u64 = table.value;
    ctx.r8.u64 = 0;
    ctx.r3.u64 = 3;
    ctx.r7.u64 = table.tag;
    ctx.r6.u64 = fable2_ui_script_push_nil(base, ctx.r31.u32);
    ctx.r11.u64 = ctx.r6.u64 - 8;
    LeaveInline(112, true);
  }

  void ReadLibraryArrayNext() const {
    Enter(__savegprlr_29, 0x82BD6100, 128);
    ctx.r4.u64 = 2;
    ctx.r31.u64 = ctx.r3.u64;
    Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BD6110);
    ctx.r30.u64 = ctx.r3.u64;
    RequireLibraryTable(ctx.r29, 0x82BD6158);
    ctx.r4.u64 = ctx.r30.u64 + 1;
    ctx.r9.s64 = ctx.r4.s32;
    StoreLibraryInteger(ctx.r9, 80);
    ctx.f0.u64 = ctx.r9.u64;
    ctx.f13.f64 = double(ctx.f0.s64);
    ctx.f12.f64 = float(ctx.f13.f64);
    const auto key = fable2_ui_script_push_library_number(base, ctx.r31.u32, ctx.f12.f64);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.r11.u64 = key.next;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r10.u64 = ctx.r29.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r10.u32);
    Call(ElementAccess_821E1498, 0x82BD61A4);
    const auto value = fable2_ui_script_push_library_value(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r9.u64 = value.tag;
    ctx.r10.u64 = value.next - 8;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r29.u32, ctx.xer);
    ctx.r11.u64 = ctx.cr6.eq ? UINT64_MAX : value.tag;
    const auto result = fable2_ui_script_array_next_result(ctx.r11.u64);
    ctx.r11.u64 = result.negated_tag;
    ctx.r10.u64 = result.nonempty;
    ctx.xer.ca = result.nonempty == 0;
    ctx.r3.u64 = result.nonempty & 2;
    Leave(__restgprlr_29, 128);
  }

  void PushLibraryIpairsIterator() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    const auto table = PushLibraryIteratorState(0x82BD624C);
    ctx.r9.u64 = table.value;
    ctx.r8.s64 = -2113273856;
    ctx.r7.u64 = 3;
    ctx.r3.u64 = 3;
    ctx.fpscr.disableFlushMode();
    PPCRegister zero;
    zero.u32 = REX_LOAD_U32(ctx.r8.u32 - 27468);
    ctx.f0.f64 = double(zero.f32);
    ctx.r6.u64 = table.tag;
    const auto initial = fable2_ui_script_push_library_number(base, ctx.r31.u32, ctx.f0.f64);
    ctx.r11.u64 = initial.next - 8;
    ctx.r5.u64 = initial.next;
    LeaveInline(112, true);
  }

  void UnpackLibraryArray() const {
    Enter(__savegprlr_27, 0x82BD6830, 128);
    ctx.r31.u64 = ctx.r3.u64;
    RequireLibraryTable(ctx.r27, 0x82BD687C);
    const bool has_start = ReadLibraryValueArgument(8, ctx.r10, ctx.r27.u32);
    if (has_start) ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (has_start && ctx.cr6.gt) {
      ctx.r4.u64 = 2;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BD68B8);
      ctx.r30.u64 = ctx.r3.u64;
    } else {
      ctx.r30.u64 = 1;
    }
    const bool has_end = ReadLibraryValueArgument(16, ctx.r10, ctx.r27.u32);
    if (has_end) ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    if (has_end && ctx.cr6.gt) {
      ctx.r4.u64 = 3;
      Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BD6900);
    } else {
      ctx.r4.u64 = 1;
      Call(ProcessAndDispatchByType2_82BC5B30, 0x82BD68F0);
    }
    ctx.r29.u64 = ctx.r3.u64;
    const auto range = fable2_ui_script_library_array_range(ctx.r30.u64, ctx.r29.u64);
    ctx.r11.u64 = range.delta;
    ctx.xer.ca = range.carry;
    ctx.r28.u64 = range.count;
    ctx.cr0.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
    if (!ctx.cr0.gt) {
      ctx.r3.u64 = 0;
      Leave(__restgprlr_27, 128);
      return;
    }
    ctx.r11.s64 = -2112880640;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r5.u64 = ctx.r11.u64 - 4700;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC6D80, 0x82BD6930);
    ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r29.s32, ctx.xer);
    while (!ctx.cr6.gt) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
      if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r27.u64;
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32);
      Call(ElementAccess_821E1498, 0x82BD6958);
      ctx.r30.u64 += 1;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r29.s32, ctx.xer);
      const auto value = fable2_ui_script_push_library_value(base, ctx.r31.u32, ctx.r3.u32);
      ctx.r10.u64 = value.value;
      ctx.r9.u64 = value.tag;
      ctx.r11.u64 = value.next - 8;
      ctx.r8.u64 = value.next;
    }
    ctx.r3.u64 = ctx.r28.u64;
    Leave(__restgprlr_27, 128);
  }

  bool LibrarySelectWantsCount() const {
    if (!ctx.cr6.lt) return false;
    ctx.r9.s64 = kScriptConstants;
    ctx.r31.s64 = kNoValue;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r31.u32, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r9.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 4, ctx.xer);
    if (!ctx.cr6.eq) return false;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r31.u64;
    ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    bool readable = true;
    if (!ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r11.u64;
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BD69F8);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      readable = !ctx.cr6.eq;
      if (readable) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 68);
        ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 64);
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
        if (!ctx.cr6.lt) {
          ctx.r3.u64 = ctx.r30.u64;
          Call(ProcessLoopDispatch_8227B8B8, 0x82BD6A24);
        }
        ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
        if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r31.u64;
      }
    }
    ctx.r11.u64 = readable ? uint64_t{REX_LOAD_U32(ctx.r11.u32)} + 16 : 0;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r11.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, '#', ctx.xer);
    return ctx.cr6.eq;
  }

  void SelectLibraryArguments() const {
    Enter(__savegprlr_29, 0x82BD6998, 128);
    ctx.r30.u64 = ctx.r3.u64;
    const auto args = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r30.u32);
    ctx.r11.u64 = args.bottom;
    ctx.r10.u64 = args.top;
    ctx.r9.u64 = args.delta;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    ctx.xer.ca = args.carry;
    ctx.r29.s64 = args.count;
    if (LibrarySelectWantsCount()) {
      ctx.r11.u64 = ctx.r29.u64 - 1;
      ctx.r9.u64 = 3;
      ctx.r8.s64 = ctx.r11.s32;
      ctx.r3.u64 = 1;
      StoreLibraryInteger(ctx.r8, 80);
      ctx.f0.u64 = ctx.r8.u64;
      ctx.f13.f64 = double(ctx.f0.s64);
      ctx.f12.f64 = float(ctx.f13.f64);
      const auto count = fable2_ui_script_push_library_number(base, ctx.r30.u32, ctx.f12.f64);
      ctx.r10.u64 = count.slot;
      ctx.r11.u64 = count.next - 8;
      ctx.r7.u64 = count.next;
    } else {
      ctx.r4.u64 = 1;
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BD6A98);
      ctx.r31.u64 = fable2_ui_script_library_select_index(ctx.r3.u64, ctx.r29.u64);
      ctx.cr6.compare<int32_t>(ctx.r31.s32, 1, ctx.xer);
      if (ctx.cr6.lt) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r4.u64 = 1;
        ctx.r5.u64 = ctx.r11.u64 + 8972;
        ctx.r3.u64 = ctx.r30.u64;
        Call(sub_82BC67F0, 0x82BD6AD4);
      }
      ctx.r3.u64 = ctx.r29.u64 - ctx.r31.u64;
    }
    Leave(__restgprlr_29, 128);
  }

  void ReadOptionalLibraryText(uint32_t argument, uint64_t default_text, uint32_t resume) const {
    ctx.r6.u64 = 0;
    ctx.r5.u64 = default_text;
    ctx.r4.u64 = argument;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndCheckAndProcess_82BC6E30, resume);
  }

  bool LibraryLoadSucceeded() const {
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) return false;
    ctx.r3.u64 = 1;
    return true;
  }

  void ReturnLibraryLoadError(uint32_t resume, PPCRegister& advanced) const {
    ctx.r10.u64 = 0;
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    const auto top = fable2_ui_script_push_nil(base, ctx.r31.u32);
    ctx.r11.u64 = top - 8;
    advanced.u64 = top;
    Call(ProcessAndShiftAndCopy_82BC5690, resume);
    ctx.r3.u64 = 2;
  }

  void LoadLibraryString() const {
    EnterInline(112, true);
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = 1;
    ctx.r31.u64 = ctx.r3.u64;
    Call(ProcessAndDispatchByType3_82BC5A88, 0x82BD631C);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ReportLibraryArgumentType(1, 4, 0x82BD6340);
    ReadOptionalLibraryText(2, ctx.r30.u64, 0x82BD6354);
    const uint32_t buffer = ctx.r1.u32 + 80;
    ctx.r11.u64 = fable2_ui_script_set_library_load_buffer(base, buffer, ctx.r30.u32);
    ctx.r10.s64 = -2103312384;
    ctx.r6.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r10.u64 - 152;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndConstructAndDispatch_82BC6130, 0x82BD6378);
    if (!LibraryLoadSucceeded()) ReturnLibraryLoadError(0x82BD63AC, ctx.r9);
    LeaveInline(112, true);
  }

  void LoadLibraryFile() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ReadOptionalLibraryText(1, 0, 0x82BD63EC);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndComputeAndDispatch_82BC7950, 0x82BD63F8);
    if (!LibraryLoadSucceeded()) ReturnLibraryLoadError(0x82BD643C, ctx.r9);
    LeaveInline(96, false);
  }

  void ReportLibraryReaderError(uint32_t text_offset, uint32_t resume) const {
    ctx.r11.s64 = kScriptErrors;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r11.u64 + text_offset;
    Call(ProcessAndProcessAndProcess154_82BC6A18, resume);
  }

  void ReadLibraryLoadInput() const {
    Enter(__savegprlr_29, 0x82BD6460, 144);
    ctx.r4.u64 = 2;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r5.u64;
    Call(sub_82BC5510, 0x82BD6474);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r10.s64 = kScriptErrors;
      ctx.r5.u64 = ctx.r10.u64 + 8848;
      ReportLibraryReaderError(8100, 0x82BD6494);
    }

    ctx.r30.s64 = kNoValue;
    ReadFirstLibraryArgument(ctx.r10);
    const auto reader = fable2_ui_script_push_library_value(base, ctx.r31.u32, ctx.r10.u32);
    ctx.r9.u64 = reader.value;
    ctx.r5.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r8.u64 = reader.tag;
    ctx.r11.u64 = reader.next;
    ctx.r4.u64 = reader.next - 8;
    Call(IncrementAndCheckThreshold_8219EE00, 0x82BD64DC);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8) - uint64_t{8};
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        REX_STORE_U32(ctx.r29.u32, 0);
        ctx.r3.u64 = 0;
        Leave(__restgprlr_29, 144);
        return;
      }
    }

    ctx.r4.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC5870, 0x82BD6514);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ReportLibraryReaderError(8876, 0x82BD6578);
      ctx.r3.u64 = 0;
    } else {
      const auto arg = fable2_ui_script_library_argument(base, ctx.r31.u32, 16, ctx.r30.u32);
      ctx.r11.u64 = arg.slot;
      ctx.r10.u64 = arg.top;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
      if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r30.u64;
      const auto data = fable2_ui_copy_script_value(base, ctx.r11.u32, ctx.r10.u32 - 8);
      ctx.r9.u64 = data.payload;
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = 3;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r8.u64 = data.kind;
      ctx.r7.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
      ctx.r11.u64 = ctx.r7.u64 + 8;
      Call(ProcessAndDispatchByType3_82BC5A88, 0x82BD6560);
    }
    Leave(__restgprlr_29, 144);
  }

  void LoadLibraryFromReader() const {
    Enter(__savegprlr_29, 0x82BD6590, 112);
    ctx.r11.s64 = kScriptErrors;
    ctx.r31.u64 = ctx.r3.u64;
    ReadOptionalLibraryText(2, ctx.r11.u64 + 8916, 0x82BD65AC);
    ctx.r29.u64 = ctx.r3.u64;
    const bool reader = CheckLibraryArgument(0);
    if (reader) ctx.cr6.compare<int32_t>(ctx.r11.s32, 6, ctx.xer);
    if (!reader || !ctx.cr6.eq) ReportLibraryArgumentType(1, 6, 0x82BD65F4);

    const auto stack = fable2_ui_script_pad_library_stack(base, ctx.r31.u32, 24);
    ctx.r30.u64 = 0;
    ctx.r10.u64 = stack.top;
    ctx.r9.u64 = stack.initial_limit;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (stack.padded) {
      ctx.r8.u64 = stack.final_limit;
      ctx.cr6.compare<uint32_t>(static_cast<uint32_t>(stack.next), ctx.r8.u32, ctx.xer);
    }
    ctx.r11.u64 = stack.final_limit - 24;
    ctx.r10.s64 = -2101542912;
    ctx.r6.u64 = ctx.r29.u64;
    ctx.r9.u64 = stack.final_limit;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r10.u64 + 25688;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndConstructAndDispatch_82BC6130, 0x82BD6658);
    if (!LibraryLoadSucceeded()) ReturnLibraryLoadError(0x82BD668C, ctx.r10);
    Leave(__restgprlr_29, 112);
  }

  void RunLibraryFile() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ReadOptionalLibraryText(1, 0, 0x82BD66C0);
    const auto before = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = before.bottom;
    ctx.r10.u64 = before.top;
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r9.u64 = before.delta;
    ctx.xer.ca = before.carry;
    ctx.r30.s64 = before.count;
    Call(ProcessAndComputeAndDispatch_82BC7950, 0x82BD66DC);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess156_82BC9788, 0x82BD66EC);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r5.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r11.u64 - 8;
    Call(IncrementAndCheckThreshold_8219EE00, 0x82BD6700);
    const auto frame = fable2_ui_script_update_frame_limit(base, ctx.r31.u32, 0);
    ctx.r9.u64 = frame.previous;
    ctx.cr6.compare<uint32_t>(frame.required, frame.previous, ctx.xer);
    const auto after = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = after.top;
    ctx.r10.u64 = after.bottom;
    ctx.r9.u64 = after.delta;
    ctx.xer.ca = after.carry;
    ctx.r8.s64 = after.count;
    ctx.r3.u64 = ctx.r8.u64 - ctx.r30.u64;
    LeaveInline(112, true);
  }

  void AssertLibraryArgument() const {
    EnterInline(128, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = kNoValue;
    if (!HasRequiredLibraryArgument()) ReportLibraryMissingArgument(1, 0x82BD67A0);
    const auto args = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r9.u64 = args.bottom;
    ctx.r8.u64 = args.top;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
    ctx.r11.u64 = ctx.cr6.lt ? ctx.r9.u64 : ctx.r30.u64;
    ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    bool failed = ctx.cr6.eq;
    if (!failed) {
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
        failed = ctx.cr6.eq;
      }
    }
    if (failed) {
      ctx.r11.s64 = kScriptErrors;
      ReadOptionalLibraryText(2, ctx.r11.u64 + 8924, 0x82BD67F0);
      ctx.r10.s64 = -2113208320;
      ctx.r5.u64 = ctx.r3.u64;
      ctx.r4.u64 = ctx.r10.u64 - 6332;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BD6804);
    } else {
      ctx.r11.u64 = args.delta;
      ctx.xer.ca = args.carry;
      ctx.r3.s64 = args.count;
    }
    LeaveInline(128, true);
  }

  void CallLibraryProtectedFunction(uint32_t resume) const {
    ctx.r6.u64 = fable2_ui_script_protected_call_frame(base, ctx.r31.u32, ctx.r1.u32 + 80, ctx.r11.u64);
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.s64 = -2101608448 + 24864;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndGuardedDispatch_822C05F8, resume);
  }

  ScriptLibraryBoolean PushLibraryProtectedStatus(PPCRegister& previous_limit) const {
    const auto frame = fable2_ui_script_update_frame_limit(base, ctx.r31.u32, 0);
    ctx.r10.u64 = frame.frame;
    ctx.r11.u64 = frame.required;
    previous_limit.u64 = frame.previous;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, previous_limit.u32, ctx.xer);
    const auto status = fable2_ui_script_push_protected_call_status(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = status.leading;
    ctx.r9.u64 = 1;
    ctx.r8.u64 = status.boolean;
    return status;
  }

  void CallLibraryProtected() const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    const bool function = CheckLibraryArgument(0);
    if (function) ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    if (!function || ctx.cr6.eq) ReportLibraryMissingArgument(1, 0x82BD6B34);

    const auto args = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = args.top;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r7.u64 = 0;
    ctx.xer.ca = args.carry;
    ctx.r9.s64 = args.count;
    ctx.r8.u64 = ctx.r9.u32 * 8u;
    ctx.r11.u64 -= ctx.r8.u64;
    CallLibraryProtectedFunction(0x82BD6B78);
    const auto result = PushLibraryProtectedStatus(ctx.r7);
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r11.u64 = result.top - 8;
    ctx.r7.u64 = result.top;
    Call(ProcessAndShiftAndCopy_82BC5690, 0x82BD6BC0);
    const auto returns = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r6.u64 = returns.top;
    ctx.r5.u64 = returns.bottom;
    ctx.r4.u64 = returns.delta;
    ctx.xer.ca = returns.carry;
    ctx.r3.s64 = returns.count;
    LeaveInline(112, false);
  }

  void CallLibraryProtectedWithHandler() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = kNoValue;
    const bool handler = ReadLibraryValueArgument(8, ctx.r10, ctx.r30.u32);
    if (handler) ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
    if (!handler || ctx.cr6.eq) ReportLibraryMissingArgument(2, 0x82BD6C44);

    NormalizeLibraryStack(16);
    Call(ProcessAndShiftAndCopy_82BC5690, 0x82BD6C9C);
    ReadFirstLibraryArgument(ctx.r10);
    ctx.r11.u64 -= 8;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
    ctx.r8.s64 = -1;
    ctx.r7.u64 = ctx.r10.u64 - ctx.r9.u64;
    CallLibraryProtectedFunction(0x82BD6CE0);
    const auto result = PushLibraryProtectedStatus(ctx.r5);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.r11.u64 = result.top;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r10.u64 = ctx.r30.u64;
    const auto copied = fable2_ui_copy_script_value(base, ctx.r10.u32, ctx.r11.u32 - 8);
    ctx.r9.u64 = copied.payload;
    ctx.r8.u64 = copied.kind;
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    const auto returns = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r7.u64 = returns.bottom;
    ctx.r6.u64 = returns.delta;
    ctx.xer.ca = returns.carry;
    ctx.r3.s64 = returns.count;
    LeaveInline(112, true);
  }

  bool CallLibraryStringMetamethod() const {
    if (!ReadLibraryMetatable(0x82BD6DD4)) return false;
    ctx.r11.s64 = -2113929216;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r11.u64 + 4196;
    Call(ProcessAndInsertHash_82BC6F70, 0x82BD6DEC);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) return false;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BD6E00);
    ctx.r11.u64 = ctx.r3.u64;
    const auto value = fable2_ui_script_push_library_value(base, ctx.r31.u32, ctx.r11.u32);
    ctx.r10.u64 = value.top;
    ctx.r5.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r9.u64 = value.value;
    ctx.r8.u64 = value.tag;
    ctx.r11.u64 = value.next;
    ctx.r4.u64 = value.next - 16;
    Call(IncrementAndCheckThreshold_8219EE00, 0x82BD6E34);
    return true;
  }

  void CopyLibraryStringArgument() const {
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r30.u64;
    const auto value = fable2_ui_script_push_library_value(base, ctx.r31.u32, ctx.r11.u32);
    ctx.r9.u64 = value.value;
    ctx.r8.u64 = value.tag;
    ctx.r11.u64 = value.next - 8;
    ctx.r7.u64 = value.next;
  }

  void ConvertLibraryNumberToString() const {
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r30.u64;
    ctx.r10.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
    bool converted = ctx.cr6.eq;
    if (!converted) {
      ctx.r4.u64 = ctx.r11.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BD6EAC);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      converted = !ctx.cr6.eq;
      if (converted) {
        CollectIfNeeded(0x82BD6ED0);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
        if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r30.u64;
      }
    }
    if (converted) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32);
      ctx.xer.ca = ctx.r11.u32 > UINT32_MAX - 16;
      ctx.r4.u64 = ctx.r11.u64 + 16;
      ctx.cr0.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
      if (!ctx.cr0.eq) {
        PushLibraryCString(0x82BD6F34);
        return;
      }
    }
    ctx.r10.u64 = 0;
    ctx.r9.u64 = fable2_ui_script_push_nil(base, ctx.r31.u32);
    ctx.r11.u64 = ctx.r9.u64 - 8;
  }

  void ConvertLibraryBooleanToString() const {
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC5A30, 0x82BD6F70);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -2113273856;
      ctx.r4.u64 = ctx.r11.u64 + 5664;
    } else {
      ctx.r11.s64 = -2113929216;
      ctx.r4.u64 = ctx.r11.u64 + 3900;
    }
    PushLibraryCString(0x82BD6FB4);
  }

  void FormatLibraryObjectString() const {
    ctx.r10.u64 = uint64_t{fable2_ui_script_value_tag(base, ctx.r11.u32)} - 2;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 6, ctx.xer);
    uint32_t type = UINT32_MAX;
    if (!ctx.cr6.gt) {
      type = ctx.r10.u32;
      ctx.r12.s64 = -2101542912 + 28676;
      ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + type * 4u);
      ctx.ctr.u64 = ctx.r0.u64;
    }
    switch (type) {
      case 3:
      case 4:
      case 6:
        ctx.r6.u64 = REX_LOAD_U32(ctx.r11.u32);
        break;
      case 0:
      case 5:
        ctx.r4.u64 = 1;
        ctx.r3.u64 = ctx.r31.u64;
        Call(GetTypedField_822AF338, 0x82BD7034);
        ctx.r6.u64 = ctx.r3.u64;
        break;
      default:
        ctx.r6.u64 = 0;
        break;
    }
    if (!HasRequiredLibraryArgument()) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r5.u64 = ctx.r11.u64 + 7936;
    } else {
      ctx.r10.s64 = kScriptConstants;
      ctx.r9.u64 = ctx.r11.u32 * 4u;
      ctx.r8.s64 = kScriptTypeNames;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r8.u32 + ctx.r9.u32);
    }
    ctx.r11.s64 = kScriptErrors;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r11.u64 + 8992;
    Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BD7090);
  }

  void ConvertLibraryValueToString() const {
    EnterInline(144, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = kNoValue;
    if (!HasRequiredLibraryArgument()) ReportLibraryMissingArgument(1, 0x82BD6DC8);
    if (CallLibraryStringMetamethod()) {
      ctx.r3.u64 = 1;
      LeaveInline(144, true);
      return;
    }
    const auto args = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = args.bottom;
    ctx.r10.u64 = args.top;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    uint32_t type = UINT32_MAX;
    if (ctx.cr6.lt) {
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r9.u64 = fable2_ui_script_value_tag(base, ctx.r11.u32);
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, 4, ctx.xer);
        if (!ctx.cr6.gt) {
          type = ctx.r9.u32;
          ctx.r12.s64 = -2101542912 + 28276;
          ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + type * 4u);
          ctx.ctr.u64 = ctx.r0.u64;
        }
      }
    }
    switch (type) {
      case 0:
        ctx.r11.s64 = -2113208320;
        ctx.r5.u64 = 3;
        ctx.r4.u64 = ctx.r11.u64 + 2228;
        ctx.r3.u64 = ctx.r31.u64;
        Call(InsertHashEntry_8219CDA8, 0x82BD6FCC);
        break;
      case 1:
        ConvertLibraryBooleanToString();
        break;
      case 3:
        ConvertLibraryNumberToString();
        break;
      case 4:
        CopyLibraryStringArgument();
        break;
      default:
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
        if (!ctx.cr6.lt) ctx.r11.u64 = ctx.r30.u64;
        FormatLibraryObjectString();
        break;
    }
    ctx.r3.u64 = 1;
    LeaveInline(144, true);
  }

  bool ProbeTracebackFrame(uint64_t depth, uint32_t resume) const {
    ctx.r5.u64 = ctx.r1.u64 + 128;
    ctx.r4.u64 = depth;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndIterateAndProcess_82A2B3C0, resume);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void JoinTracebackFragments(uint32_t resume) const {
    const auto stack = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = stack.top;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r10.u64 = stack.bottom;
    ctx.r9.u64 = stack.delta;
    ctx.xer.ca = stack.carry;
    ctx.r8.s64 = stack.count;
    ctx.r4.u64 = ctx.r8.u64 - ctx.r16.u64;
    Call(sub_82BC6490, resume);
  }

  void FormatTracebackFrame() const {
    CollectIfNeeded(0x82BD1010);
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r5.u64 = 2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ComputeHash_8227BA30, 0x82BD1024);
    fable2_ui_write_script_value(base, ctx.r30.u32, ctx.r3.u32, ctx.r22.u32);
    ctx.r4.u64 = ctx.r27.u64;
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    ctx.r5.u64 = ctx.r1.u64 + 128;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndComputeAndProcess26_82BC8CB8, 0x82BD1048);
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r5.u64 = ctx.r1.u64 + 164;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BD1058);
    ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 148);
    ctx.cr6.compare<int32_t>(ctx.r5.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r4.u64 = ctx.r23.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BD1070);
    }
    const auto frame = fable2_ui_script_traceback_frame(base, ctx.r1.u32 + 128);
    ctx.r10.u64 = frame.character;
    if (frame.kind == ScriptTracebackFrameKind::Named) {
      ctx.r11.u64 = frame.text;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      ctx.r4.u64 = ctx.r18.u64;
      ctx.r5.u64 = frame.name;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BD1090);
    } else {
      ctx.r11.s64 = ctx.r10.s8;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 'm', ctx.xer);
      if (frame.kind == ScriptTracebackFrameKind::MainChunk) {
        ctx.r4.u64 = ctx.r19.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BD10B4);
      } else {
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 'C', ctx.xer);
        if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r11.s32, 't', ctx.xer);
        if (frame.kind == ScriptTracebackFrameKind::Native) {
          ctx.r4.u64 = ctx.r20.u64;
          ctx.r5.u64 = 2;
          ctx.r3.u64 = ctx.r31.u64;
          Call(InsertHashEntry_8219CDA8, 0x82BD10F0);
        } else {
          ctx.r4.u64 = ctx.r21.u64;
          ctx.r6.u64 = frame.definition_line;
          ctx.r5.u64 = ctx.r1.u64 + 164;
          ctx.r3.u64 = ctx.r31.u64;
          Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BD10DC);
        }
      }
    }
    JoinTracebackFragments(0x82BD110C);
  }

  void SkipTracebackMiddle() const {
    ctx.r30.u64 = ctx.r25.u64 + 10;
    if (!ProbeTracebackFrame(ctx.r30.u64, 0x82BD0F94)) {
      --ctx.r25.u64;
    } else {
      ctx.r4.u64 = ctx.r24.u64;
      ctx.r5.u64 = 5;
      ctx.r3.u64 = ctx.r31.u64;
      Call(InsertHashEntry_8219CDA8, 0x82BD0FB8);
      if (ProbeTracebackFrame(ctx.r30.u64, 0x82BD0FC8)) {
        do {
          ++ctx.r25.u64;
        } while (ProbeTracebackFrame(ctx.r25.u64 + 10, 0x82BD0FE4));
      }
    }
    ctx.r17.u64 = 0;
  }

  void AppendTracebackFrames() const {
    if (!ProbeTracebackFrame(ctx.r25.u64, 0x82BD0F18)) return;
    ctx.r6.s64 = kScriptErrors;
    ctx.r5.s64 = kScriptErrors;
    ctx.r4.s64 = kScriptErrors;
    ctx.r3.s64 = kScriptErrors;
    ctx.r7.s64 = kScriptErrors;
    ctx.r8.s64 = kScriptErrors;
    ctx.r9.s64 = kScriptErrors;
    ctx.r10.s64 = kScriptErrors;
    ctx.r11.s64 = kScriptErrors;
    ctx.r22.u64 = 4;
    ctx.r21.u64 = ctx.r6.u64 + 11468;
    ctx.r20.u64 = ctx.r5.u64 + 11464;
    ctx.r19.u64 = ctx.r4.u64 + 11448;
    ctx.r18.u64 = ctx.r3.u64 + 11428;
    ctx.r23.u64 = ctx.r7.u64 + 11424;
    ctx.r28.u64 = ctx.r8.u64 + 11420;
    ctx.r27.u64 = ctx.r9.u64 + 11416;
    ctx.r26.u64 = ctx.r10.u64 + 11412;
    ctx.r24.u64 = ctx.r11.u64 + 11404;
    do {
      ++ctx.r25.u64;
      ctx.cr6.compare<int32_t>(ctx.r25.s32, 12, ctx.xer);
      bool elide = ctx.cr6.gt;
      if (elide) {
        ctx.cr6.compare<int32_t>(ctx.r17.s32, 0, ctx.xer);
        elide = !ctx.cr6.eq;
      }
      if (elide) SkipTracebackMiddle();
      else FormatTracebackFrame();
    } while (ProbeTracebackFrame(ctx.r25.u64, 0x82BD111C));
  }

  bool PushTracebackHeader() const {
    const auto stack = fable2::ui::fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = stack.bottom;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r10.u64 = stack.top;
    ctx.r9.u64 = stack.delta;
    ctx.xer.ca = stack.carry;
    ctx.r8.s64 = stack.count;
    ctx.cr6.compare<int32_t>(ctx.r8.s32, ctx.r16.s32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -2113929216;
      ctx.r5.u64 = 0;
      ctx.r4.u64 = ctx.r11.u64 + 3224;
    } else {
      ctx.r4.u64 = ctx.r16.u64 + 1;
      Call(sub_82BC5870, 0x82BD0ED8);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) return false;
      ctx.r11.s64 = -2113929216;
      ctx.r5.u64 = 1;
      ctx.r4.u64 = ctx.r11.u64 + 3200;
      ctx.r3.u64 = ctx.r31.u64;
    }
    Call(InsertHashEntry_8219CDA8, 0x82BD0EF4);
    ctx.r11.s64 = kScriptErrors;
    ctx.r5.u64 = 16;
    ctx.r4.u64 = ctx.r11.u64 + 11384;
    ctx.r3.u64 = ctx.r31.u64;
    Call(InsertHashEntry_8219CDA8, 0x82BD0F08);
    return true;
  }

  void BuildLibraryTraceback() const {
    Enter(__savegprlr_16, 0x82BD0E30, 368);
    ctx.r4.u64 = ctx.r1.u64 + 112;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r17.u64 = 1;
    Call(sub_82BCFC68, 0x82BD0E44);
    ctx.r16.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r30.u64 = ctx.r16.u64 + 2;
    ctx.r4.u64 = ctx.r30.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BD0E5C);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
    bool numeric = ctx.cr6.eq;
    if (!numeric) {
      ctx.r4.u64 = ctx.r1.u64 + 112;
      Call(ProcessAndCheckAndProcess3_82BCBD48, 0x82BD0E70);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      numeric = !ctx.cr6.eq;
    }
    if (numeric) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndReadConvertedValue_82BC59D0, 0x82BD0E84);
      ctx.r25.u64 = ctx.r3.u64;
      ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, -8);
    } else {
      const auto level = fable2_ui_script_traceback_level(ctx.r29.u64, ctx.r31.u64);
      ctx.r11.u64 = level.difference;
      ctx.r10.u64 = level.leading;
      ctx.r25.u64 = level.depth;
    }
    if (PushTracebackHeader()) {
      AppendTracebackFrames();
      JoinTracebackFragments(0x82BD1140);
    }
    ctx.r3.u64 = 1;
    Leave(__restgprlr_16, 368);
  }

  bool DebugInfoOption(char option, uint32_t resume) const {
    ctx.r4.u64 = static_cast<uint8_t>(option);
    ctx.r3.u64 = ctx.r28.u64;
    Call(FindChar_82CA3980, resume);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void WriteDebugInfoField(size_t field, PPCRegister& key_base, PPCFunc* writer,
                           uint32_t resume) const {
    const auto entry =
        fable2_ui_script_debug_info_field(base, ctx.r1.u64 + 128, ctx.r29.u64, field);
    if (field >= 9) {
      ctx.r4.u64 = entry.value;
      ctx.r5.s64 = entry.key;
    } else {
      ctx.r4.s64 = entry.key;
      ctx.r5.u64 = entry.value;
    }
    key_base.s64 = field == 7 ? -2113273856 : kScriptErrors;
    ctx.r3.u64 = ctx.r31.u64;
    Call(writer, resume);
  }

  void PublishDebugInfo() const {
    ctx.r5.u64 = 2;
    ctx.r4.u64 = 0;
    Call(ProcessAndAppendNode_82BC5CD8, 0x82BCFF54);
    if (DebugInfoOption('S', 0x82BCFF60)) {
      WriteDebugInfoField(0, ctx.r11, sub_82BCFBD0, 0x82BCFF7C);
      WriteDebugInfoField(1, ctx.r10, sub_82BCFBD0, 0x82BCFF90);
      WriteDebugInfoField(2, ctx.r9, sub_82BD9A98, 0x82BCFFA4);
      WriteDebugInfoField(3, ctx.r8, sub_82BD9A98, 0x82BCFFB8);
      WriteDebugInfoField(4, ctx.r7, sub_82BCFBD0, 0x82BCFFCC);
    }
    if (DebugInfoOption('l', 0x82BCFFD8)) {
      WriteDebugInfoField(5, ctx.r11, sub_82BD9A98, 0x82BCFFF4);
    }
    if (DebugInfoOption('u', 0x82BD0000)) {
      WriteDebugInfoField(6, ctx.r11, sub_82BD9A98, 0x82BD001C);
    }
    if (DebugInfoOption('n', 0x82BD0028)) {
      WriteDebugInfoField(7, ctx.r11, sub_82BCFBD0, 0x82BD0044);
      WriteDebugInfoField(8, ctx.r10, sub_82BCFBD0, 0x82BD0058);
    }
    if (DebugInfoOption('L', 0x82BD0064)) {
      WriteDebugInfoField(9, ctx.r11, sub_82BCFCD0, 0x82BD0080);
    }
    if (DebugInfoOption('f', 0x82BD008C)) {
      WriteDebugInfoField(10, ctx.r11, sub_82BCFCD0, 0x82BD00A8);
    }
    ctx.r3.u64 = 1;
  }

  bool PrepareDebugInfoFunction() const {
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BCFE34);
    ctx.r11.s64 = kScriptConstants;
    ctx.r10.s64 = kNoValue;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 6, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r5.u64 = ctx.r28.u64;
        ctx.r4.u64 = ctx.r11.u64 + 11132;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BCFE64);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        ctx.r4.u64 = ctx.r11.u64 - 8;
        ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 - 4);
        ctx.cr6.compare<int32_t>(ctx.r10.s32, 4, ctx.xer);
        bool has_options = ctx.cr6.eq;
        if (!has_options) {
          ctx.r3.u64 = ctx.r31.u64;
          Call(ProcessAndProcessAndProcess1776_82BCBDC8, 0x82BCFE80);
          ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
          has_options = !ctx.cr6.eq;
          if (has_options) {
            CollectIfNeeded(0x82BCFEAC);
            ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
            ctx.r4.u64 = ctx.r11.u64 - 8;
          }
        }
        if (has_options) {
          ctx.r11.u64 = REX_LOAD_U32(ctx.r4.u32);
          ctx.r28.u64 = ctx.r11.u64 + 16;
        } else {
          ctx.r28.u64 = 0;
        }
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(GetIndexedPointer_82BC5448, 0x82BCFEC8);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
        const auto closure = fable2_ui_copy_script_value(base, ctx.r11.u32, ctx.r3.u32);
        ctx.r10.u64 = closure.payload;
        ctx.r9.u64 = closure.kind;
        ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r29.u32, ctx.xer);
        const auto advanced = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
        ctx.r11.u64 = advanced;
        if (!ctx.cr6.eq) {
          MoveLibraryStackTop(ctx.r29.u32, ctx.r31.u32);
          ctx.r11.u64 = advanced;
        }
        return true;
      }
    }
    ctx.r11.s64 = kScriptErrors;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r5.u64 = ctx.r11.u64 + 11136;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC67F0, 0x82BD00C8);
    return false;
  }

  void ReadLibraryDebugInfo() const {
    Enter(__savegprlr_27, 0x82BCFD78, 288);
    ctx.r4.u64 = ctx.r1.u64 + 112;
    ctx.r31.u64 = ctx.r3.u64;
    Call(sub_82BCFC68, 0x82BCFD88);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.r11.s64 = kScriptErrors;
    ctx.r27.u64 = ctx.r30.u64 + 2;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = ctx.r11.u64 + 11124;
    ctx.r6.u64 = 0;
    ctx.r4.u64 = ctx.r27.u64;
    Call(ProcessAndCheckAndProcess_82BC6E30, 0x82BCFDAC);
    ++ctx.r30.u64;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GetIndexedPointer_82BC5448, 0x82BCFDC0);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
    bool numeric = ctx.cr6.eq;
    if (!numeric) {
      ctx.r4.u64 = ctx.r1.u64 + 112;
      Call(ProcessAndCheckAndProcess3_82BCBD48, 0x82BCFDD4);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      numeric = !ctx.cr6.eq;
    }
    if (numeric) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r30.u64 = ctx.r1.u64 + 128;
      Call(ProcessAndReadConvertedValue_82BC59D0, 0x82BCFDEC);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r29.u64;
      ctx.r5.u64 = ctx.r30.u64;
      Call(ProcessAndIterateAndProcess_82A2B3C0, 0x82BCFDFC);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r10.u64 = 0;
        ctx.r3.u64 = 1;
        ctx.r9.u64 = fable2_ui_script_push_nil(base, ctx.r31.u32);
        ctx.r11.u64 = ctx.r9.u64 - 8;
        Leave(__restgprlr_27, 288);
        return;
      }
    } else if (!PrepareDebugInfoFunction()) {
      Leave(__restgprlr_27, 288);
      return;
    }
    ctx.r5.u64 = ctx.r1.u64 + 128;
    ctx.r4.u64 = ctx.r28.u64;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndComputeAndProcess26_82BC8CB8, 0x82BCFF24);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = ctx.r27.u64;
      ctx.r5.u64 = ctx.r11.u64 + 11164;
      Call(sub_82BC67F0, 0x82BCFF40);
    } else {
      PublishDebugInfo();
    }
    Leave(__restgprlr_27, 288);
  }

  void RetryParserNumber() const {
    Enter(__savegprlr_29, 0x82BCDE88, 240);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    Call(sub_82CA5E20, 0x82BCDE98);
    ctx.r29.u64 = '.';
    const auto buffer = fable2_ui_script_localize_scanner_decimal(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r10.u64 = buffer.buffer;
    ctx.r11.u64 = 0;
    ctx.r8.u64 = buffer.previous;
    ctx.r9.s64 = static_cast<int8_t>(buffer.separator);
    if (buffer.count != 0) {
      ctx.r8.s64 = ctx.r8.s8;
      ctx.r7.u64 = buffer.last;
      ctx.r6.s64 = ctx.r7.s8;
    }
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ParseScannerNumber(0x82BCDF0C, ctx.r30.u64);
    if (ctx.cr6.eq) {
      const auto original = fable2_ui_script_restore_scanner_decimal(base, ctx.r31.u32, true);
      ctx.r10.u64 = original.buffer;
      ctx.r11.u64 = 0;
      ctx.r9.u64 = original.previous;
      if (original.count != 0) {
        ctx.r9.s64 = ctx.r9.s8;
        ctx.r8.u64 = original.last;
        ctx.r7.s64 = ctx.r8.s8;
      }
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
      CopyParserDiagnosticSource(ctx.r31.u32, 0x82BCDF64);
      ctx.r10.s64 = kScriptErrors;
      FormatParserSourceDiagnostic(ctx.r31.u32, kScriptErrors + 12920, 0x82BCDF84);
      ctx.r30.u64 = ctx.r3.u64;
      ctx.r4.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64;
      Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCDF94);
      ctx.r8.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
      ctx.r9.s64 = kScriptErrors;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r9.u64 + 12876;
      ctx.r6.u64 = REX_LOAD_U32(ctx.r8.u32);
      Call(sub_82BC8870, 0x82BCDFB0);
      ctx.r4.u64 = 3;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 32);
      Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BCDFBC);
    }
    Leave(__restgprlr_29, 240);
  }

  void ParseScannerNumber(uint32_t resume, uint64_t output) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 40);
    ctx.r4.u64 = output;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r11.u32);
    Call(sub_82BC82E0, resume);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
  }

  void ReadScannerClassification(uint32_t resume, uint32_t mask) const {
    Call(GetGlobalValue_82CB7D90, resume);
    const auto character = fable2_ui_script_classify_scanner_character(base, ctx.r3.u32, ctx.r30.u32);
    ctx.r11.u64 = character.offset;
    ctx.r10.u64 = character.category;
    ctx.r9.u64 = character.category & mask;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
  }

  void ReadParserNumber() const {
    Enter(__savegprlr_29, 0x82BCDFD0, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    do {
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
      Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCDFE8);
      ReadScannerCharacter(ctx.r31.u32, 0x82BCE020);
      ctx.r30.u64 = ctx.r3.u32;
      ReadScannerClassification(0x82BCE02C, 4);
      if (ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r30.s32, '.', ctx.xer);
      else continue;
      if (!ctx.cr6.eq) break;
    } while (true);
    ctx.r11.s64 = kScriptErrors;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r3.u64 = ctx.r11.u64 + 12940;
    Call(FindChar_82CA3980, 0x82BCE058);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BCDE08, 0x82BCE068);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32);
        ctx.r3.u64 = ctx.r11.u64 + 12944;
        Call(FindChar_82CA3980, 0x82BCE080);
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r3.u64 = ctx.r31.u64;
          Call(sub_82BCDE08, 0x82BCE090);
        }
      }
    }
    while (true) {
      ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32);
      ReadScannerClassification(0x82BCE098, 0x107);
      if (ctx.cr6.eq) {
        ctx.cr6.compare<int32_t>(ctx.r30.s32, '_', ctx.xer);
        if (!ctx.cr6.eq) break;
      }
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCE0C4);
      ReadScannerCharacter(ctx.r31.u32, 0x82BCE100);
    }
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCE114);
    const auto buffer = fable2_ui_script_restore_scanner_decimal(base, ctx.r31.u32, false);
    ctx.r10.u64 = buffer.buffer;
    ctx.r11.u64 = 0;
    ctx.r9.u64 = buffer.separator;
    if (buffer.count != 0) ctx.r8.u64 = buffer.last;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ParseScannerNumber(0x82BCE158, ctx.r29.u64);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BCDE80, 0x82BCE16C);
    }
    Leave(__restgprlr_29, 112);
  }

  void ReadPackedBytes() const {
    Enter(__savegprlr_27, 0x82BDCF28, 160);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    ctx.r31.u64 = fable2_ui_script_packed_stream(base, ctx.r27.u32);
    if (ctx.cr6.eq) {
      Leave(__restgprlr_27, 160);
      return;
    }

    while (true) {
      ctx.r11.u64 = fable2_ui_script_stream_available(base, ctx.r31.u32);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndQueryIndex_82BCD8A8, 0x82BDCF58);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, -1, ctx.xer);
        if (ctx.cr6.eq) break;
        const auto refill = fable2_ui_script_stream_rewind(base, ctx.r31.u32);
        ctx.r10.u64 = uint64_t{refill.available} + 1;
        ctx.r11.u64 = refill.cursor;
        ctx.r9.u64 = uint64_t{refill.cursor} - 1;
      }

      const auto chunk = fable2_ui_script_stream_chunk(base, ctx.r31.u32, ctx.r29.u64);
      ctx.r4.u64 = chunk.source;
      ctx.r11.u64 = chunk.first;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, chunk.available, ctx.xer);
      ctx.r30.u64 = chunk.bytes;
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r28.u64;
      Call(MemCpy_SdkRuntime_82CA2C60, 0x82BDCFA4);

      const auto advance = fable2_ui_script_stream_advance(
          base, ctx.r31.u32, ctx.r28.u64, ctx.r29.u64, ctx.r30.u64);
      ctx.r10.u64 = advance.available;
      ctx.r29.u64 = advance.remaining;
      ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
      ctx.r11.u64 = advance.cursor;
      ctx.r9.u64 = advance.left;
      ctx.r28.u64 = advance.destination;
      if (ctx.cr0.eq) {
        Leave(__restgprlr_27, 160);
        return;
      }
    }

    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      Leave(__restgprlr_27, 160);
      return;
    }
    PackedReadErrorMessage(ctx.r27.u32, 14044, 0x82BDCFF4, 0x82BDD000);
    ReadPackedElements();
  }

  void ReadPackedElements() const {
    Enter(__savegprlr_28, 0x82BDD008, 160);
    ctx.r31.u64 = ctx.r5.u64;
    ctx.r29.u64 = ctx.r6.u64;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r5.s64 = fable2_ui_script_read_span(ctx.r31.s32, ctx.r29.s32);
    ctx.r30.u64 = ctx.r4.u64;
    Call(ProcessElements_82BDCF20, 0x82BDD024);

    const auto order = fable2_ui_script_read_order(
        base, ctx.r28.u32, ctx.r29.u64, static_cast<uint32_t>(kPackedReadWidthTable));
    ctx.r11.u64 = order.order;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      Leave(__restgprlr_28, 160);
      return;
    }
    ctx.r10.u64 = order.index;
    ctx.r11.u64 = ctx.r30.u64;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 7, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r12.s64 = kPackedReadWidthTable;
      ctx.r0.u64 = order.jump;
      ctx.ctr.u64 = order.jump;
    }
    const auto width = ctx.r29.u32;
    if (width != 1 && width != 2 && width != 4 && width != 8) {
      PackedReadErrorMessage(ctx.r28.u32, 14060, 0x82BDD160, 0x82BDD16C);
      return;
    }
    if (width != 1) {
      ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        const auto swap = fable2_ui_script_reverse_elements(base, ctx.r30.u64, ctx.r31.u32, width);
        ctx.r31.u64 = 0;
        ctx.xer.ca = true;
        ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
        ctx.r11.u64 = swap.cursor;
        ctx.r10.u64 = swap.last[0];
        ctx.r9.u64 = swap.last[width - 1];
        if (width >= 4) {
          ctx.r8.u64 = swap.last[width - 2];
          ctx.r7.u64 = swap.last[width - 3];
        }
        if (width == 8) {
          ctx.r6.u64 = swap.last[4];
          ctx.r5.u64 = swap.last[1];
          ctx.r4.u64 = swap.last[2];
          ctx.r3.u64 = swap.last[3];
        }
      }
    }
    Leave(__restgprlr_28, 160);
  }

  void ReadPackedCount() const {
    EnterInline(144, false);
    ctx.r6.u64 = 4;
    ctx.r5.u64 = 1;
    ctx.r4.u64 = ctx.r1.u64 + 112;
    ctx.r31.u64 = ctx.r3.u64;
    Call(Process2DStrided_82BDD000, 0x82BDD194);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr6.lt) {
      PackedReadErrorMessage(ctx.r31.u32, 14072, 0x82BDD1BC, 0x82BDD1C8);
    }
    LeaveInline(144, false);
  }

  void ReadPackedArray() const {
    Enter(__savegprlr_29, 0x82BDD1E8, 128);
    ctx.r6.u64 = 4;
    ctx.r5.u64 = 1;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r31.u64 = ctx.r3.u64;
    Call(Process2DStrided_82BDD000, 0x82BDD200);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 0;
      Leave(__restgprlr_29, 128);
      return;
    }
    const auto array = fable2_ui_script_packed_count(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r5.u64 = array.count;
    ctx.r4.u64 = array.limit;
    ctx.r3.u64 = array.owner;
    Call(ClampAndDispatch_82BCD930, 0x82BDD228);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r5.u64 = array.count;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessElements_82BDCF20, 0x82BDD23C);
    ctx.r5.u64 = array.remaining;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
    Call(ComputeHash_8227BA30, 0x82BDD24C);
    Leave(__restgprlr_29, 128);
  }

  template<class Read>
  void ReadPackedRecords(int32_t count, uint32_t stride, Read read) const {
    struct ReadCall {
      Read read;
      std::exception_ptr failure;
    } call{read, nullptr};
    fable2_ui_script_packed_record_loop(&call, count, stride, [](void* opaque, uint64_t index, uint64_t offset) {
      auto& call = *static_cast<ReadCall*>(opaque);
      try {
        call.read(index, offset);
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

  void ReadPackedField(uint64_t reader, uint32_t frame_offset, uint32_t width, uint32_t resume) const {
    ctx.r6.u64 = width;
    ctx.r5.u64 = 1;
    ctx.r4.u64 = ctx.r1.u64 + frame_offset;
    ctx.r3.u64 = reader;
    Call(Process2DStrided_82BDD000, resume);
  }

  void ClearPackedRecordArray(uint32_t owner, uint32_t field, int32_t count,
                              uint32_t stride, uint32_t member, bool offset_pointer) const {
    if (count > 0) {
      const auto clear = fable2_ui_script_clear_packed_records(base, owner, field, count, stride, member);
      ctx.r9.u64 = offset_pointer ? clear.last : REX_LOAD_U32(owner + field);
      ctx.r10.u64 = clear.span;
      ctx.r11.u64 = 0;
      ctx.xer.ca = true;
      ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
    }
  }

  void CallPackedAllocator(PPCRegister& owner, PPCRegister& global, const PPCRegister& bytes,
                           uint32_t allocate, uint32_t failed) const {
    ctx.r5.u64 = 0;
    ctx.r6.u64 = bytes.u64;
    ctx.r4.u64 = 0;
    global.u64 = REX_LOAD_U32(owner.u32 + 16);
    ctx.r3.u64 = REX_LOAD_U32(global.u32 + 16);
    ctx.r11.u64 = REX_LOAD_U32(global.u32 + 12);
    ctx.ctr.u64 = ctx.r11.u64;
    ctx.lr = allocate;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(bytes.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = 4;
        ctx.r3.u64 = owner.u64;
        Call(ProcessAndProcessAndProcess158_82BCCB88, failed);
      }
    }
    ctx.r11.u64 = fable2_ui_script_update_packed_allocation(base, global.u32, bytes.u64);
  }

  void ReadPackedConstants() const {
    Enter(__savegprlr_21, 0x82BDD260, 224);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r25.u64 = ctx.r4.u64;
    Call(Process2DStrided2_82BDD170, 0x82BDD270);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r26.u32);
    ctx.r9.u64 = 0x1fffffff;
    ctx.r10.u64 = ctx.r27.u64 + 1;
    ctx.r11.s64 = kScriptErrors;
    ctx.r30.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    ctx.r21.u64 = ctx.r11.u64 + 11760;
    if (ctx.cr6.gt) {
      ctx.r4.u64 = ctx.r21.u64;
      Call(sub_82BC9860, 0x82BDD2B4);
      ctx.r3.u64 = ctx.r30.u64;
    } else {
      ctx.r6.u64 = ctx.r27.u32 * 8u;
      ctx.r5.u64 = 0;
      ctx.r4.u64 = 0;
      Call(DispatchAndAdjustPos_8227BB58, 0x82BDD2A8);
    }
    REX_STORE_U32(ctx.r25.u32 + 40, ctx.r27.u32);
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    REX_STORE_U32(ctx.r25.u32 + 8, ctx.r3.u32);
    ClearPackedRecordArray(ctx.r25.u32, 8, ctx.r27.s32, 8, 4, true);
    ctx.r28.u64 = ctx.r30.u64;
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r29.u64 = ctx.r30.u64;
      ctx.r22.u64 = 1;
      ctx.r23.u64 = 3;
      ctx.r24.u64 = 4;
      ReadPackedRecords(ctx.r27.s32, 8, [&](uint64_t index, uint64_t offset) {
        ReadPackedConstant(index, offset);
      });
    }
    ReadPackedChildFunctions();
    Leave(__restgprlr_21, 224);
  }

  void ReadPackedConstant(uint64_t index, uint64_t offset) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 8);
    ctx.r31.u64 = offset + ctx.r11.u64;
    ReadPackedField(ctx.r26.u64, 112, 1, 0x82BDD320);
    ctx.r11.s64 = static_cast<int8_t>(REX_LOAD_U8(ctx.r1.u32 + 112));
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 4, ctx.xer);
    bool valid = false;
    if (!ctx.cr6.gt) {
      ctx.r12.s64 = -2101477376 - 11448;
      ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r11.u32 * 4);
      ctx.ctr.u64 = ctx.r0.u64;
      valid = true;
      switch (ctx.r11.u32) {
        case 0:
          REX_STORE_U32(ctx.r31.u32 + 4, ctx.r30.u32);
          break;
        case 1:
          ReadPackedField(ctx.r26.u64, 113, 1, 0x82BDD378);
          ctx.r11.u64 = REX_LOAD_U8(ctx.r1.u32 + 113);
          REX_STORE_U32(ctx.r31.u32 + 4, ctx.r22.u32);
          ctx.r10.s64 = ctx.r11.s8;
          REX_STORE_U32(ctx.r31.u32, ctx.r10.u32);
          break;
        case 3:
          ReadPackedField(ctx.r26.u64, 116, 4, 0x82BDD3A0);
          ctx.fpscr.disableFlushMode();
          ctx.f0.f64 = static_cast<double>(std::bit_cast<float>(REX_LOAD_U32(ctx.r1.u32 + 116)));
          REX_STORE_U32(ctx.r31.u32, std::bit_cast<uint32_t>(static_cast<float>(ctx.f0.f64)));
          REX_STORE_U32(ctx.r31.u32 + 4, ctx.r23.u32);
          break;
        case 4:
          ctx.r3.u64 = ctx.r26.u64;
          Call(Process2DStrided2_82BDD1E0, 0x82BDD3B8);
          REX_STORE_U32(ctx.r31.u32, ctx.r3.u32);
          REX_STORE_U32(ctx.r31.u32 + 4, ctx.r24.u32);
          break;
        default:
          valid = false;
          break;
      }
    }
    if (!valid) {
      PackedReadErrorMessage(ctx.r26.u32, 14084, 0x82BDD434, 0x82BDD440);
      return;
    }
    ctx.r28.u64 = index + 1;
    ctx.r29.u64 = offset + 8;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, ctx.r27.s32, ctx.xer);
  }

  void ReadPackedChildFunctions() const {
    ReadPackedField(ctx.r26.u64, 116, 4, 0x82BDD3E4);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r1.u32 + 116);
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    if (ctx.cr6.lt) {
      PackedReadErrorMessage(ctx.r26.u32, 14072, 0x82BDD40C, 0x82BDD418);
      PackedReadErrorMessage(ctx.r26.u32, 14084, 0x82BDD434, 0x82BDD440);
    }
    ctx.r11.u64 = 0x3fff0000;
    ctx.r10.u64 = ctx.r31.u64 + 1;
    ctx.r9.u64 = 0x3fffffff;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r4.u64 = ctx.r21.u64;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r26.u32);
      Call(sub_82BC9860, 0x82BDD4B4);
      ctx.r3.u64 = ctx.r30.u64;
    } else {
      ctx.r27.u64 = REX_LOAD_U32(ctx.r26.u32);
      ctx.r28.u64 = ctx.r31.u32 * 4u;
      CallPackedAllocator(ctx.r27, ctx.r29, ctx.r28, 0x82BDD47C, 0x82BDD498);
    }
    REX_STORE_U32(ctx.r25.u32 + 52, ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    REX_STORE_U32(ctx.r25.u32 + 16, ctx.r3.u32);
    if (ctx.cr6.gt) {
      ClearPackedRecordArray(ctx.r25.u32, 16, ctx.r31.s32, 4, 0, false);
      ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
      ReadPackedRecords(ctx.r31.s32, 4, [&](uint64_t, uint64_t offset) {
        ctx.r3.u64 = ctx.r26.u64;
        ctx.r4.u64 = REX_LOAD_U32(ctx.r25.u32 + 32);
        Call(DispatchElement_82BDD8A8, 0x82BDD4F8);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r25.u32 + 16);
        ctx.xer.ca = ctx.r31.u32 > 0;
        --ctx.r31.u64;
        ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
        REX_STORE_U32(ctx.r11.u32 + static_cast<uint32_t>(offset), ctx.r3.u32);
        ctx.r30.u64 = offset + 4;
      });
    }
  }

  void ReadPackedDebugInfo() const {
    Enter(__savegprlr_22, 0x82BDD520, 224);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r4.u64;
    Call(Process2DStrided2_82BDD170, 0x82BDD530);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r24.u64 = 0x3fffffff;
    ctx.r10.u64 = ctx.r30.u64 + 1;
    ctx.r11.s64 = kScriptErrors;
    ctx.r23.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r24.u32, ctx.xer);
    ctx.r25.u64 = ctx.r11.u64 + 11760;
    if (ctx.cr6.gt) {
      ctx.r4.u64 = ctx.r25.u64;
      Call(sub_82BC9860, 0x82BDD578);
      ctx.r4.u64 = ctx.r23.u64;
    } else {
      ctx.r6.u64 = ctx.r30.u32 * 4u;
      ctx.r5.u64 = 0;
      ctx.r4.u64 = 0;
      Call(DispatchAndAdjustPos_8227BB58, 0x82BDD568);
      ctx.r4.u64 = ctx.r3.u64;
    }
    REX_STORE_U32(ctx.r26.u32 + 20, ctx.r4.u32);
    ctx.r6.u64 = 4;
    REX_STORE_U32(ctx.r26.u32 + 48, ctx.r30.u32);
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(Process2DStrided_82BDD000, 0x82BDD594);
    ReadPackedLocalVariables();
    ReadPackedUpvalues();
    Leave(__restgprlr_22, 224);
  }

  void ReadPackedLocalVariables() const {
    ctx.r3.u64 = ctx.r31.u64;
    Call(Process2DStrided2_82BDD170, 0x82BDD59C);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r11.u64 = 0x15550000;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r10.u64 = ctx.r27.u64 + 1;
    ctx.r9.u64 = 0x15555555;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r4.u64 = ctx.r25.u64;
      Call(sub_82BC9860, 0x82BDD5DC);
      ctx.r3.u64 = ctx.r23.u64;
    } else {
      ctx.r5.u64 = 0;
      ctx.r11.u64 = ctx.r27.u64 + ctx.r27.u32 * 2u;
      ctx.r4.u64 = 0;
      ctx.r6.u64 = ctx.r11.u32 * 4u;
      Call(DispatchAndAdjustPos_8227BB58, 0x82BDD5D0);
    }
    REX_STORE_U32(ctx.r26.u32 + 56, ctx.r27.u32);
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    REX_STORE_U32(ctx.r26.u32 + 24, ctx.r3.u32);
    ClearPackedRecordArray(ctx.r26.u32, 24, ctx.r27.s32, 12, 0, false);
    ctx.r28.u64 = ctx.r23.u64;
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r30.u64 = ctx.r23.u64;
      ReadPackedRecords(ctx.r27.s32, 12, [&](uint64_t index, uint64_t offset) {
        ReadPackedLocalVariable(index, offset);
      });
    }
  }

  void ReadPackedLocalVariable(uint64_t index, uint64_t offset) const {
    ReadPackedField(ctx.r31.u64, 112, 4, 0x82BDD630);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = ctx.r23.u64;
    } else {
      ReadPackedDebugString(ctx.r29.u64, ctx.r22, 0x82BDD654, 0x82BDD668, 0x82BDD678);
      ctx.r11.u64 = ctx.r3.u64;
    }
    ctx.r10.u64 = REX_LOAD_U32(ctx.r26.u32 + 24);
    REX_STORE_U32(ctx.r10.u32 + static_cast<uint32_t>(offset), ctx.r11.u32);
    ReadPackedField(ctx.r31.u64, 116, 4, 0x82BDD698);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 116);
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (ctx.cr6.lt) {
      PackedReadErrorMessage(ctx.r31.u32, 14072, 0x82BDD750, 0x82BDD75C);
      PackedReadErrorMessage(ctx.r31.u32, 14072, 0x82BDD778, 0x82BDD784);
      return;
    }
    ctx.r11.u64 = offset + REX_LOAD_U32(ctx.r26.u32 + 24);
    REX_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
    ReadPackedField(ctx.r31.u64, 120, 4, 0x82BDD6C4);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 120);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.lt) {
      PackedReadErrorMessage(ctx.r31.u32, 14072, 0x82BDD778, 0x82BDD784);
      return;
    }
    ctx.r10.u64 = offset + REX_LOAD_U32(ctx.r26.u32 + 24);
    ctx.r28.u64 = index + 1;
    ctx.r30.u64 = offset + 12;
    ctx.cr6.compare<int32_t>(ctx.r28.s32, ctx.r27.s32, ctx.xer);
    REX_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
  }

  void ReadPackedDebugString(uint64_t length, PPCRegister& buffer, uint32_t allocate,
                             uint32_t read, uint32_t intern) const {
    ctx.r5.u64 = length;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
    Call(ClampAndDispatch_82BCD930, allocate);
    buffer.u64 = ctx.r3.u64;
    ctx.r5.u64 = length;
    ctx.r4.u64 = buffer.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessElements_82BDCF20, read);
    ctx.r5.u64 = length - 1;
    ctx.r4.u64 = buffer.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
    Call(ComputeHash_8227BA30, intern);
  }

  void ReadPackedUpvalues() const {
    ReadPackedField(ctx.r31.u64, 120, 4, 0x82BDD700);
    ctx.r27.u64 = REX_LOAD_U32(ctx.r1.u32 + 120);
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    if (ctx.cr6.lt) {
      PackedReadErrorMessage(ctx.r31.u32, 14072, 0x82BDD728, 0x82BDD734);
      PackedReadErrorMessage(ctx.r31.u32, 14072, 0x82BDD750, 0x82BDD75C);
      PackedReadErrorMessage(ctx.r31.u32, 14072, 0x82BDD778, 0x82BDD784);
    }
    ctx.r11.u64 = ctx.r27.u64 + 1;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r24.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r4.u64 = ctx.r25.u64;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
      Call(sub_82BC9860, 0x82BDD7F0);
      ctx.r3.u64 = ctx.r23.u64;
    } else {
      ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32);
      ctx.r29.u64 = ctx.r27.u32 * 4u;
      CallPackedAllocator(ctx.r28, ctx.r30, ctx.r29, 0x82BDD7B8, 0x82BDD7D4);
    }
    REX_STORE_U32(ctx.r26.u32 + 36, ctx.r27.u32);
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    REX_STORE_U32(ctx.r26.u32 + 28, ctx.r3.u32);
    if (ctx.cr6.gt) {
      ClearPackedRecordArray(ctx.r26.u32, 28, ctx.r27.s32, 4, 0, false);
      ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
      ctx.r28.u64 = ctx.r23.u64;
      ctx.r29.u64 = ctx.r27.u64;
      ReadPackedRecords(ctx.r27.s32, 4, [&](uint64_t, uint64_t offset) {
        ReadPackedField(ctx.r31.u64, 120, 4, 0x82BDD844);
        ctx.r30.u64 = REX_LOAD_U32(ctx.r1.u32 + 120);
        ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r3.u64 = ctx.r23.u64;
        } else {
          ReadPackedDebugString(ctx.r30.u64, ctx.r27, 0x82BDD868, 0x82BDD87C, 0x82BDD88C);
        }
        ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 28);
        ctx.xer.ca = ctx.r29.u32 > 0;
        --ctx.r29.u64;
        ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
        REX_STORE_U32(ctx.r11.u32 + static_cast<uint32_t>(offset), ctx.r3.u32);
        ctx.r28.u64 = offset + 4;
      });
    }
  }

  struct ParserList {
    const TableCall& tables;
    std::exception_ptr failure;
  };

  void ReadScriptFunctionBody() const {
    Enter(__savegprlr_28, 0x82BDF228, 704);
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r30.u64 = ctx.r6.u64;
    Call(ProcessAndStoreAndProcess3_82BDE750, 0x82BDF244);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = 40;
    fable2_ui_script_set_prototype_value(base, ctx.r11.u32, 60, ctx.r30.u32, false);
    Call(ProcessAndProcessAndProcess2_82BDDCC8, 0x82BDF258);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDF260);
    ctx.cr6.compare<int32_t>(ctx.r28.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ReadScriptReceiverLocal();
    }
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BDF0D8, 0x82BDF2D4);
    ctx.r4.u64 = 41;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess2_82BDDCC8, 0x82BDF2E0);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDF2E8);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchAndProcess7_82BE1720, 0x82BDF2F0);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r6.u64 = ctx.r30.u64;
    ctx.r5.u64 = 265;
    ctx.r4.u64 = 262;
    ctx.r3.u64 = ctx.r31.u64;
    fable2_ui_script_set_prototype_value(base, ctx.r10.u32, 64, ctx.r11.u32, false);
    Call(ProcessAndDispatchAndProcess14_82BDDD28, 0x82BDF310);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndComputeAndProcess10_82BDE878, 0x82BDF318);
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BDE5B0, 0x82BDF328);
    Leave(__restgprlr_28, 704);
  }

  void ReadScriptReceiverLocal() const {
    ctx.r11.s64 = -2113929216;
    ctx.r5.u64 = 4;
    ctx.r4.u64 = ctx.r11.u64 + 3488;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndHashAndLookup_82BCDBA8, 0x82BDF27C);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = 0;
    Call(sub_82BDDF58, 0x82BDF28C);
    const auto receiver = fable2_ui_script_add_receiver_local(base, ctx.r31.u32);
    ctx.r8.u64 = receiver.incremented;
    ctx.r7.u64 = receiver.locals;
    ctx.r6.u64 = receiver.slot;
    ctx.r5.u64 = receiver.slot * 2;
    ctx.r9.u64 = receiver.table;
    ctx.r10.u64 = receiver.index * 2;
    ctx.r4.u64 = receiver.index * 3;
    ctx.r11.u64 = receiver.offset;
    ctx.r3.u64 = receiver.target;
  }

  void ReadScriptParameters() const {
    Enter(__savegprlr_25, 0x82BDF0E0, 176);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = 0;
    ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r28.u32);
    fable2_ui_script_set_prototype_value(base, ctx.r29.u32, 74, 0, true);
    ctx.r11.u64 = fable2_ui_script_parser_expected(base, ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 41, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = -2112880640;
      ctx.r26.u64 = 7;
      ctx.r27.u64 = ctx.r11.u64 - 4016;
      ParserList list{*this, nullptr};
      fable2_ui_script_visit_parser_parameters(&list, [](void* opaque, uint64_t index) {
        auto& list = *static_cast<ParserList*>(opaque);
        try {
          return list.tables.ReadScriptParameter(index);
        } catch (...) {
          list.failure = std::current_exception();
          return false;
        }
      });
      if (list.failure) {
        std::rethrow_exception(list.failure);
      }
    }
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82A32768, 0x82BDF1B8);
    FinishScriptParameters();
    Leave(__restgprlr_25, 176);
  }

  bool ReadScriptParameter(uint64_t index) const {
    ctx.r11.u64 = fable2_ui_script_parser_expected(base, ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 279, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndShiftFields_82BCF7D8, 0x82BDF14C);
      ctx.r4.u64 = ctx.r27.u64;
      ctx.r5.u64 = 3;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndHashAndLookup_82BCDBA8, 0x82BDF15C);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = ctx.r30.u64;
      Call(sub_82BDDF58, 0x82BDF16C);
      fable2_ui_script_set_prototype_value(base, ctx.r29.u32, 74, ctx.r26.u32, true);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 285, ctx.xer);
      ctx.r3.u64 = ctx.r31.u64;
      if (!ctx.cr6.eq) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r5.u64 = fable2_ui_script_parser_expected(base, ctx.r31.u32);
        ctx.r4.u64 = ctx.r11.u64 + 13680;
        Call(sub_82BCDAF8, 0x82BDF1AC);
        return false;
      }
      ctx.r25.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
      Call(ProcessAndShiftFields_82BCF7D8, 0x82BDF130);
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r25.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BDDF58, 0x82BDF140);
    }
    ctx.r11.u64 = REX_LOAD_U8(ctx.r29.u32 + 74);
    ctx.r30.u64 = index + 1;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      return false;
    }
    ctx.r11.u64 = fable2_ui_script_parser_expected(base, ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 44, ctx.xer);
    if (!ctx.cr6.eq) {
      return false;
    }
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDF194);
    return true;
  }

  void FinishScriptParameters() const {
    const auto parameters = fable2_ui_script_parameter_extent(base, ctx.r28.u32, ctx.r29.u32);
    ctx.r9.u64 = parameters.active;
    ctx.r8.u64 = parameters.parameters;
    ctx.r10.u64 = parameters.function;
    ctx.r11.u64 = parameters.required;
    ctx.r6.u64 = parameters.maximum;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r6.s32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 250, ctx.xer);
      if (!ctx.cr6.lt) {
        ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 12);
        ctx.r11.s64 = kScriptErrors;
        ctx.r4.u64 = ctx.r11.u64 + 14188;
        ctx.r5.u64 = fable2_ui_script_parser_expected(base, ctx.r3.u32);
        Call(sub_82BCDAF8, 0x82BDF204);
      }
      fable2_ui_script_set_prototype_value(base, ctx.r10.u32, 75, ctx.r11.u32, true);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r28.u32 + 36) + ctx.r9.u64;
    fable2_ui_script_set_prototype_value(base, ctx.r28.u32, 36, ctx.r11.u32, false);
  }

  void ReadScriptOperandList() const {
    Enter(__savegprlr_29, 0x82BDF338, 112);
    ctx.r5.u64 = 0;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = 1;
    Call(ProcessAndProcessAndProcess165_82BDFEB8, 0x82BDF350);
    ParserList list{*this, nullptr};
    fable2_ui_script_visit_parser_operands(base, ctx.r31.u32, &list, [](void* opaque, uint64_t count) {
      auto& list = *static_cast<ParserList*>(opaque);
      try {
        list.tables.ReadNextScriptOperand(count);
        return true;
      } catch (...) {
        list.failure = std::current_exception();
        return false;
      }
    });
    if (list.failure) {
      std::rethrow_exception(list.failure);
    }
    ctx.r11.u64 = fable2_ui_script_parser_expected(base, ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 44, ctx.xer);
    ctx.r3.u64 = ctx.r29.u64;
    Leave(__restgprlr_29, 112);
  }

  void ReadNextScriptOperand(uint64_t count) const {
    ctx.r11.u64 = 44;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 44, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDF364);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    Call(ProcessAndDispatchAndProcess10_82BE2368, 0x82BDF370);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess165_82BDFEB8, 0x82BDF380);
    ctx.r29.u64 = count + 1;
  }

  void ReadScriptCallArguments() const {
    Enter(__savegprlr_27, 0x82BDF3A0, 160);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r5.u64 = fable2_ui_script_parser_expected(base, ctx.r30.u32);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
    ctx.r27.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r5.s32, 40, ctx.xer);
    if (ctx.cr6.eq) {
      ReadParenthesizedScriptCall();
    } else {
      ctx.cr6.compare<int32_t>(ctx.r5.s32, 123, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r1.u64 + 80;
        Call(sub_82BDEE48, 0x82BDF3FC);
      } else {
        ctx.cr6.compare<int32_t>(ctx.r5.s32, 286, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r11.s64 = kScriptErrors;
          ctx.r4.u64 = ctx.r11.u64 + 13760;
          Call(sub_82BCDAF8, 0x82BDF3DC);
        }
        ctx.r4.u64 = ctx.r1.u64 + 80;
        ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
        Call(sub_82BDDDD8, 0x82BDF3E8);
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndShiftFields_82BCF7D8, 0x82BDF3F0);
      }
    }
    EmitScriptCallInstruction();
    Leave(__restgprlr_27, 160);
  }

  void ReadParenthesizedScriptCall() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r11.s32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = ctx.r11.u64 + 13708;
      Call(sub_82BCDAF8, 0x82BDF41C);
    }
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDF420);
    ctx.r11.u64 = fable2_ui_script_parser_expected(base, ctx.r30.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 41, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = 0;
      REX_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
    } else {
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess163_82BDF330, 0x82BDF444);
      ctx.r5.s64 = -1;
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BE1DD0, 0x82BDF454);
    }
    ctx.r6.u64 = ctx.r27.u64;
    ctx.r5.u64 = 40;
    ctx.r4.u64 = 41;
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndDispatchAndProcess14_82BDDD28, 0x82BDF468);
  }

  void EmitScriptCallInstruction() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r28.s64 = -1;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 13, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 14, ctx.xer);
    }
    const bool open_arguments = ctx.cr6.eq;
    if (!open_arguments) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r1.u64 + 80;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndDispatchAndProcess10_82BE2368, 0x82BDF498);
      }
    }
    const uint32_t registers = open_arguments ? 0 : REX_LOAD_U32(ctx.r31.u32 + 36);
    const auto encoding = fable2_ui_script_call_instruction(ctx.r30.u64, registers, open_arguments);
    ctx.r11.u64 = encoding.arguments;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.r9.u64 = encoding.base_register;
    ctx.r8.u64 = encoding.argument_field;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r7.u64 = ctx.r8.u64 | ctx.r9.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 8);
    ctx.r4.u64 = encoding.instruction;
    Call(ProcessAndComputeAndStore_82BE3410, 0x82BDF4D0);
    const auto result = fable2_ui_script_finish_call_instruction(
        base, ctx.r31.u32, ctx.r29.u32, ctx.r3.u32, ctx.r30.u32, ctx.r27.u32);
    ctx.r6.u64 = 13;
    ctx.r5.u64 = ctx.r30.u64 + 1;
    ctx.r4.u64 = result.function;
    ctx.r3.u64 = result.next_instruction;
    ctx.r10.u64 = result.displacement;
    ctx.r11.u64 = result.line_slot;
  }

  void ParseScriptExpression() const {
    Enter(__savegprlr_26, 0x82BDFEC0, 160);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r26.u64 = ctx.r5.u64;
    Call(ProcessAndIncrementAndProcess2_82BDE440, 0x82BDFED4);
    ctx.r11.u64 = fable2_ui_script_parser_expected(base, ctx.r29.u32);
    const uint32_t unary = fable2_ui_script_unary_operator(ctx.r11.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, unary == 2 ? 35 : unary == 0 ? 45 : 270, ctx.xer);
    if (unary == 3) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r29.u64;
      Call(ProcessAndProcessAndProcess164_82BDFA98, 0x82BDFFC4);
    } else {
      ctx.r28.u64 = unary;
      ReadScriptUnaryExpression();
    }
    ctx.r3.u64 = fable2_ui_script_parser_expected(base, ctx.r29.u32);
    Call(SwitchDispatch_82A34680, 0x82BDFFCC);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 15, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r27.u64 = ctx.r11.u64 + 32;
      ParserList list{*this, nullptr};
      fable2_ui_script_parse_binary_operators(
          base, ctx.r27.u32, ctx.r26.u32, ctx.r31.u64, &list, [](void* opaque, uint32_t priority) -> uint64_t {
            auto& list = *static_cast<ParserList*>(opaque);
            try {
              return list.tables.ReadScriptBinaryExpression(priority);
            } catch (...) {
              list.failure = std::current_exception();
              return 15;
            }
          });
      if (list.failure) {
        std::rethrow_exception(list.failure);
      }
      if (!ctx.cr6.eq) {
        ctx.r28.u64 = ctx.r31.u32 * 2u;
        ctx.r11.u64 = REX_LOAD_U8(ctx.r28.u32 + ctx.r27.u32);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r26.u32, ctx.xer);
      }
    }
    ctx.r11.u64 = fable2_ui_script_parser_log(base, ctx.r29.u32);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r10.u64 = fable2_ui_script_leave_expression(base, ctx.r11.u32);
    ctx.r9.u64 = ctx.r10.u64 + 65535;
    Leave(__restgprlr_26, 160);
  }

  void ReadScriptUnaryExpression() const {
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDFF0C);
    ctx.r5.u64 = 8;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndProcessAndProcess165_82BDFEB8, 0x82BDFF1C);
    ctx.r10.s64 = -2113273856;
    ctx.r11.s64 = -1;
    ctx.r9.u64 = 5;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 1, ctx.xer);
    ctx.fpscr.disableFlushMode();
    const uint32_t word = REX_LOAD_U32(ctx.r10.u32 - 27468);
    ctx.f0.f64 = static_cast<double>(std::bit_cast<float>(word));
    fable2_ui_script_expression_literal(base, ctx.r1.u32 + 80, 5,
                                  std::bit_cast<uint32_t>(static_cast<float>(ctx.f0.f64)));
    ctx.r31.u64 = REX_LOAD_U32(ctx.r29.u32 + 28);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BE2BE0, 0x82BDFF84);
      return;
    }
    const bool negate = ctx.cr6.lt;
    if (negate) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 4, ctx.xer);
    } else {
      ctx.cr6.compare<uint32_t>(ctx.r28.u32, 3, ctx.xer);
    }
    if (!negate || ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r30.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndDispatchAndProcess11_82BE2428, negate ? 0x82BDFFA0 : 0x82BDFF60);
    }
    ctx.r6.u64 = ctx.r1.u64 + 80;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = negate ? 18 : 20;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BE2EE0, negate ? 0x82BDFFB4 : 0x82BDFF74);
  }

  uint64_t ReadScriptBinaryExpression(uint32_t priority) const {
    ctx.r28.u64 = ctx.r31.u32 * 2u;
    ctx.r11.u64 = REX_LOAD_U8(ctx.r28.u32 + ctx.r27.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r26.u32, ctx.xer);
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDFFF8);
    PrepareScriptBinaryOperand();
    ctx.r11.u64 = ctx.r27.u64 + 1;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r5.u64 = priority;
    Call(ProcessAndProcessAndProcess165_82BDFEB8, 0x82BE00BC);
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r6.u64 = ctx.r1.u64 + 80;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 28);
    Call(sub_82BE3140, 0x82BE00D4);
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 15, ctx.xer);
    return ctx.r31.u64;
  }

  void PrepareScriptBinaryOperand() const {
    ctx.r3.u64 = REX_LOAD_U32(ctx.r29.u32 + 28);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 14, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r12.s64 = -2101477376 + 28;
      ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r31.u32 * 4u);
      ctx.ctr.u64 = ctx.r0.u64;
      if (ctx.r31.u32 >= 13) {
        ctx.r4.u64 = ctx.r30.u64;
        if (ctx.r31.u32 == 13) {
          Call(sub_82BE2A08, 0x82BE0060);
        } else {
          Call(sub_82BE2AF8, 0x82BE006C);
        }
        return;
      }
      if (ctx.r31.u32 == 6) {
        ctx.r4.u64 = ctx.r30.u64;
        Call(ProcessAndDispatchAndProcess10_82BE2368, 0x82BE0078);
        return;
      }
      if (ctx.r31.u32 < 6) {
        ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
          ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
          if (ctx.cr6.eq) {
            ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
            ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
            if (ctx.cr6.eq) {
              return;
            }
          }
        }
      }
    }
    ctx.r4.u64 = ctx.r30.u64;
    Call(ProcessAndDispatchAndProcess16_82BE24B0, 0x82BE00A8);
  }

  void ReadScriptPrimaryExpression() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r5.u64 = fable2_ui_script_parser_expected(base, ctx.r30.u32);
    ctx.r11.u64 = ctx.r5.u64 - 123;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 163, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r12.s64 = -2101477376 - 1316;
      ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + ctx.r11.u32 * 4u);
      ctx.ctr.u64 = ctx.r0.u64;
    }
    switch (fable2_ui_script_primary_kind(ctx.r5.u32)) {
      case 1: case 2: case 3:
        ctx.r10.u64 = fable2_ui_script_primary_kind(ctx.r5.u32);
        ctx.r9.u64 = 0;
        ctx.r11.s64 = -1;
        ctx.r3.u64 = ctx.r30.u64;
        fable2_ui_script_expression_literal(base, ctx.r31.u32, ctx.r10.u32, ctx.r9.u32);
        Call(ProcessAndShiftFields_82BCF7D8, 0x82BDFE5C);
        break;
      case 4:
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = ctx.r30.u64;
        Call(sub_82BDEE48, 0x82BDFE6C);
        break;
      case 5:
        ctx.r11.s64 = -1;
        ctx.r10.u64 = 5;
        ctx.r9.u64 = 0;
        ctx.r3.u64 = ctx.r30.u64;
        ctx.fpscr.disableFlushMode();
        ctx.f0.f64 = static_cast<double>(std::bit_cast<float>(REX_LOAD_U32(ctx.r30.u32 + 16)));
        fable2_ui_script_expression_literal(base, ctx.r31.u32, ctx.r10.u32,
                                          std::bit_cast<uint32_t>(static_cast<float>(ctx.f0.f64)));
        Call(ProcessAndShiftFields_82BCF7D8, 0x82BDFD98);
        break;
      case 6:
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r5.u64 = REX_LOAD_U32(ctx.r30.u32 + 16);
        ctx.r3.u64 = ctx.r30.u64;
        Call(sub_82BDDDD8, 0x82BDFDAC);
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndShiftFields_82BCF7D8, 0x82BDFDB4);
        break;
      case 7:
        ReadScriptVarargExpression();
        break;
      case 8:
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndShiftFields_82BCF7D8, 0x82BDFE78);
        ctx.r5.u64 = 0;
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r6.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
        ctx.r3.u64 = ctx.r30.u64;
        Call(sub_82BDF220, 0x82BDFE8C);
        break;
      default:
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndDispatchAndProcess4_82BDF510, 0x82BDFE9C);
        break;
    }
    LeaveInline(112, true);
  }

  void ReadScriptVarargExpression() const {
    ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 28);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32);
    ctx.r10.u64 = REX_LOAD_U8(ctx.r11.u32 + 74);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r3.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r11.u64 + 13808;
      Call(sub_82BCDAF8, 0x82BDFE18);
    }
    ctx.r10.u64 = fable2_ui_script_mark_vararg_used(base, ctx.r11.u32);
    ctx.r4.u64 = 0x800025;
    ctx.r9.u64 = (ctx.r10.u64 | (ctx.r10.u64 << 32)) & ~uint64_t{4};
    ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 12);
    ctx.r5.u64 = REX_LOAD_U32(ctx.r8.u32 + 8);
    Call(ProcessAndComputeAndStore_82BE3410, 0x82BDFE3C);
    ctx.r7.u64 = 14;
    fable2_ui_script_expression_literal(base, ctx.r31.u32, ctx.r7.u32, ctx.r3.u32);
    ctx.r11.s64 = -1;
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDFE5C);
  }

  void ReadScriptPrefixExpression() const {
    Enter(__savegprlr_25, 0x82BDF518, 256);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r5.u64 = fable2_ui_script_parser_expected(base, ctx.r31.u32);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    ctx.cr6.compare<int32_t>(ctx.r5.s32, 40, ctx.xer);
    if (ctx.cr6.eq) {
      ReadGroupedScriptExpression();
    } else {
      ctx.cr6.compare<int32_t>(ctx.r5.s32, 285, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r4.u64 = ctx.r11.u64 + 13788;
        Call(sub_82BCDAF8, 0x82BDF548);
      }
      ctx.r4.u64 = ctx.r30.u64;
      Call(ProcessAndShiftAndProcess_82BDE2A8, 0x82BDF550);
    }
    ctx.r11.u64 = fable2_ui_script_parser_expected(base, ctx.r31.u32) - uint64_t{40};
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 246, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r26.u64 = 9;
      ctx.r27.u64 = 4;
      ctx.r28.s64 = -1;
      ParserList list{*this, nullptr};
      const bool completed = fable2_ui_script_parse_suffixes(
          base, ctx.r31.u32, &list, [](void* opaque, uint32_t offset, ScriptExpressionSuffix suffix) {
            auto& list = *static_cast<ParserList*>(opaque);
            try {
              return list.tables.ReadScriptExpressionSuffix(offset, suffix);
            } catch (...) {
              list.failure = std::current_exception();
              return false;
            }
          });
      if (list.failure) {
        std::rethrow_exception(list.failure);
      }
      if (!completed) {
        return;
      }
    }
    Leave(__restgprlr_25, 256);
  }

  void ReadGroupedScriptExpression() const {
    ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDF55C);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndProcessAndProcess165_82BDFEB8, 0x82BDF56C);
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r5.u64 = 40;
    ctx.r4.u64 = 41;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchAndProcess14_82BDDD28, 0x82BDF580);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    Call(ProcessAndDispatchByValue_82BE1F00, 0x82BDF58C);
  }

  bool ReadScriptExpressionSuffix(uint32_t offset, ScriptExpressionSuffix suffix) const {
    ctx.r12.s64 = -2101477376 - 2624;
    ctx.r0.u64 = REX_LOAD_U32(ctx.r12.u32 + offset * 4u);
    ctx.ctr.u64 = ctx.r0.u64;
    switch (suffix) {
      case ScriptExpressionSuffix::End:
        return true;
      case ScriptExpressionSuffix::Field:
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BDEBD0, 0x82BDF9A8);
        break;
      case ScriptExpressionSuffix::Index:
        ReadScriptIndexSuffix();
        break;
      case ScriptExpressionSuffix::Method:
        if (!ReadScriptMethodSuffix()) {
          return false;
        }
        break;
      case ScriptExpressionSuffix::Call:
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r29.u64;
        Call(ProcessAndDispatchAndProcess10_82BE2368, 0x82BDFA44);
        CallScriptExpressionSuffix();
        break;
    }
    ctx.r11.u64 = fable2_ui_script_parser_expected(base, ctx.r31.u32) - uint64_t{40};
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 246, ctx.xer);
    return true;
  }

  void ReadScriptIndexSuffix() const {
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndDispatchAndProcess11_82BE2428, 0x82BDF9B8);
    ctx.r4.u64 = ctx.r1.u64 + 160;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BDEC40, 0x82BDF9C4);
    ctx.r4.u64 = ctx.r1.u64 + 160;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndDispatchAndProcess16_82BE24B0, 0x82BDF9D0);
    fable2_ui_script_set_prototype_value(base, ctx.r30.u32, 8, ctx.r3.u32, false);
    fable2_ui_script_set_prototype_value(base, ctx.r30.u32, 0, ctx.r26.u32, false);
  }

  bool ReadScriptMethodSuffix() const {
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDF9E4);
    ctx.r11.u64 = fable2_ui_script_parser_expected(base, ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 285, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kScriptConstants;
      ctx.r3.u64 = fable2_ui_script_parser_log(base, ctx.r31.u32);
      ctx.r10.s64 = kScriptErrors;
      ctx.r9.u64 = ctx.r11.u64 + 1616;
      ctx.r4.u64 = ctx.r10.u64 + 13404;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r9.u32 + 112);
      Call(sub_82BC8870, 0x82BDFA84);
      ReportParserDiagnostic(ctx.r31.u64, 0x82BDFA94);
      return false;
    }
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r25.u64 = REX_LOAD_U32(ctx.r31.u32 + 16);
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDF9FC);
    ctx.r5.u64 = ctx.r1.u64 + 112;
    ctx.r4.u64 = ctx.r5.u64;
    ctx.r3.u64 = fable2_ui_script_prepare_tagged_record(base, ctx.r31.u32, ctx.r4.u32, ctx.r25.u32);
    REX_STORE_U32(ctx.r1.u32 + 140, ctx.r28.u32);
    REX_STORE_U32(ctx.r1.u32 + 144, ctx.r28.u32);
    REX_STORE_U32(ctx.r1.u32 + 128, ctx.r27.u32);
    Call(ProcessAndDispatchAndCheck_82BE1C40, 0x82BDFA20);
    REX_STORE_U32(ctx.r1.u32 + 132, ctx.r3.u32);
    ctx.r5.u64 = ctx.r1.u64 + 128;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndDispatchAndProcess17_82BE2758, 0x82BDFA34);
    CallScriptExpressionSuffix();
    return true;
  }

  void CallScriptExpressionSuffix() const {
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchAndProcess15_82BDF398, 0x82BDFA50);
  }

  void ReadPackedPrototype() const {
    Enter(__savegprlr_29, 0x82BDD8B0, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
    Call(ProcessElement76_82BCC888, 0x82BDD8C4);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r10.u64 = 9;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
    fable2_ui_write_script_value(base, ctx.r9.u32, ctx.r30.u32, ctx.r10.u32);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 28);
    ctx.r7.u64 = REX_LOAD_U32(ctx.r3.u32 + 8);
    ctx.r6.u64 = ctx.r8.u64 - ctx.r7.u64;
    ctx.cr6.compare<int32_t>(ctx.r6.s32, 8, ctx.xer);
    if (!ctx.cr6.gt) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 44);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 1, ctx.xer);
      ctx.r4.u64 = ctx.cr6.lt ? ctx.r11.u64 + 1 : ctx.r11.u32 * 2u;
      Call(ProcessAndDispatchAndProcess5_82BCCD58, 0x82BDD90C);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r10.u64 = fable2_ui_script_step_top(base, ctx.r11.u32, 8);
    Call(Process2DStrided2_82BDD1E0, 0x82BDD924);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    fable2_ui_script_set_prototype_source(base, ctx.r30.u32, ctx.r3.u32, ctx.r29.u32);

    ctx.r3.u64 = ctx.r31.u64;
    Call(Process2DStrided2_82BDD170, 0x82BDD93C);
    fable2_ui_script_set_prototype_value(base, ctx.r30.u32, 60, ctx.r3.u32, false);
    ctx.r3.u64 = ctx.r31.u64;
    Call(Process2DStrided2_82BDD170, 0x82BDD948);
    fable2_ui_script_set_prototype_value(base, ctx.r30.u32, 64, ctx.r3.u32, false);
    constexpr uint32_t resumes[] = {0x82BDD960, 0x82BDD97C, 0x82BDD998, 0x82BDD9B4};
    PPCRegister* const bytes[] = {&ctx.r11, &ctx.r10, &ctx.r9, &ctx.r8};
    for (uint32_t index = 0; index < 4; ++index) {
      const uint32_t slot = 112 + (index & 1);
      ReadPackedField(ctx.r31.u64, slot, 1, resumes[index]);
      bytes[index]->u64 = REX_LOAD_U8(ctx.r1.u32 + slot);
      fable2_ui_script_set_prototype_value(base, ctx.r30.u32, 72 + index, bytes[index]->u32, true);
    }

    ReadPackedInstructions();
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessStridedElement_82BDD258, 0x82BDDA2C);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessStridedElement2_82BDD518, 0x82BDDA38);
    ctx.r5.u64 = 255;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 44);
    Call(ProcessValidate_82BC8DD0, 0x82BDDA48);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      PackedReadErrorMessage(ctx.r31.u32, 14116, 0x82BDDA6C, 0x82BDDA78);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r10.u64 = fable2_ui_script_step_top(base, ctx.r11.u32, -8);
    Leave(__restgprlr_29, 160);
  }

  void ReadPackedInstructions() const {
    ctx.r3.u64 = ctx.r31.u64;
    Call(Process2DStrided2_82BDD170, 0x82BDD9C4);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r7.u64 = 0x3fff0000;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32);
    ctx.r6.u64 = ctx.r29.u64 + 1;
    ctx.r5.u64 = 0x3fffffff;
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, ctx.r5.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = ctx.r11.u64 + 11760;
      Call(sub_82BC9860, 0x82BDDA04);
      ctx.r4.u64 = 0;
    } else {
      ctx.r6.u64 = ctx.r29.u32 * 4u;
      ctx.r5.u64 = 0;
      ctx.r4.u64 = 0;
      Call(DispatchAndAdjustPos_8227BB58, 0x82BDD9F0);
      ctx.r4.u64 = ctx.r3.u64;
    }
    fable2_ui_script_set_prototype_value(base, ctx.r30.u32, 12, ctx.r4.u32, false);
    ctx.r6.u64 = 4;
    fable2_ui_script_set_prototype_value(base, ctx.r30.u32, 44, ctx.r29.u32, false);
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(Process2DStrided_82BDD000, 0x82BDDA20);
  }

  void ReservePackedArray() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    const auto reservation = fable2_ui_script_packed_reservation(base, ctx.r31.u32, ctx.r30.u64);
    ctx.r5.u64 = reservation.capacity;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r5.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, 32, ctx.xer);
      ctx.r30.u64 = reservation.minimum;
      ctx.r11.u64 = reservation.successor;
      ctx.r10.s64 = -3;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r4.u64 = ctx.r11.u64 + 11760;
        Call(sub_82BC9860, 0x82BCD990);
        ctx.r3.u64 = 0;
      } else {
        ctx.r6.u64 = ctx.r30.u64;
        ctx.r4.u64 = reservation.pointer;
        Call(DispatchAndAdjustPos_8227BB58, 0x82BCD980);
      }
      fable2_ui_script_publish_reservation(base, ctx.r31.u32, ctx.r3.u32, ctx.r30.u32);
    }
    ctx.r3.u64 = fable2_ui_script_reservation_pointer(base, ctx.r31.u32);
    LeaveInline(112, true);
  }

  void FormatParserDiagnostic(uint32_t parser, uint32_t message, uint32_t resume) const {
    ctx.r11.s64 = kScriptErrors;
    ctx.r5.u64 = ctx.r3.u64;
    ctx.r3.u64 = fable2_ui_script_parser_log(base, parser);
    ctx.r4.u64 = ctx.r11.u64 + message;
    Call(sub_82BC8870, resume);
  }

  void ReportParserDiagnostic(uint64_t parser, uint32_t resume) const {
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = parser;
    ctx.r5.u64 = fable2_ui_script_parser_expected(base, static_cast<uint32_t>(parser));
    Call(sub_82BCDAF8, resume);
  }

  void CheckParserToken() const {
    EnterInline(128, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = fable2_ui_script_parser_expected(base, ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r4.s32, ctx.xer);
    if (!ctx.cr6.eq) {
      Call(sub_82BCDA68, 0x82BDDCEC);
      FormatParserDiagnostic(ctx.r31.u32, 13404, 0x82BDDD00);
      ReportParserDiagnostic(ctx.r31.u64, 0x82BDDD10);
    }
    LeaveInline(128, false);
  }

  void DispatchParserToken() const {
    Enter(__savegprlr_28, 0x82BDDD30, 160);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r6.u64;
    ctx.r11.u64 = fable2_ui_script_parser_expected(base, ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r30.s32, ctx.xer);
    if (ctx.cr6.eq) {
      Call(ProcessAndShiftFields_82BCF7D8, 0x82BDDD50);
      Leave(__restgprlr_28, 160);
      return;
    }
    ctx.r11.u64 = fable2_ui_script_parser_precedence(base, ctx.r31.u32);
    ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r11.s32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r30.u64;
      Call(sub_82BCDA68, 0x82BDDD6C);
      FormatParserDiagnostic(ctx.r31.u32, 13404, 0x82BDDD80);
      ReportParserDiagnostic(ctx.r31.u64, 0x82BDDD90);
    }
    ctx.r4.u64 = ctx.r5.u64;
    Call(sub_82BCDA68, 0x82BDDD98);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BCDA68, 0x82BDDDA8);
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r7.u64 = ctx.r29.u64;
    FormatParserDiagnostic(ctx.r31.u32, 13496, 0x82BDDDC4);
    ReportParserDiagnostic(ctx.r31.u64, 0x82BDDDD4);
  }

  void ValidatePackedHeader() const {
    EnterInline(176, true);
    ctx.r11.u64 = 4;
    ctx.r31.u64 = 0;
    ctx.r9.u64 = 81;
    ctx.r5.u64 = 12;
    ctx.r10.u64 = fable2_ui_script_expected_header(base, ctx.r1.u32 + 112,
                                                   static_cast<uint32_t>(kScriptErrors + 11952));
    ctx.r4.u64 = ctx.r1.u64 + 128;
    ctx.r30.u64 = ctx.r3.u64;
    Call(ProcessElements_82BDCF20, 0x82BDDAF4);

    const auto result = fable2_ui_script_check_header(base, ctx.r30.u32, ctx.r1.u64 + 112,
                                                        ctx.r1.u64 + 128);
    ctx.r11.u64 = result.expected;
    ctx.r10.u64 = result.input;
    ctx.r9.s64 = result.difference;
    ctx.r8.u64 = ctx.r1.u64 + 124;
    ctx.r7.u64 = result.last_input;
    ctx.r6.s64 = static_cast<int8_t>(result.marker);
    ctx.r5.u64 = std::countl_zero(ctx.r6.u32);
    ctx.r4.u64 = ctx.r5.u32 == 32;
    ctx.r3.u64 = ctx.r4.u64 ^ 1;
    ctx.cr0.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      PackedReadErrorMessage(ctx.r30.u32, 14128, 0x82BDDB60, 0x82BDDB6C);
    }
    LeaveInline(176, true);
  }

  void DispatchPackedHeader() const {
    EnterInline(128, false);
    ctx.r31.u64 = ctx.r3.u64;
    const auto header = fable2_ui_script_packed_header(
        base, ctx.r31.u32, ctx.r1.u32 + 80, ctx.r4.u32, ctx.r5.u32, ctx.r6.u64);
    ctx.r11.s64 = header.indicator;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 64, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 61, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 27, ctx.xer);
      }
    }
    if (header.prefix == 1) {
      ctx.r11.u64 = header.source;
    } else if (header.prefix == 2) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r10.u64 = header.source;
    }
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndInitializeAndProcessElements_82BDDA98, 0x82BDDBF0);
    ctx.r11.s64 = kScriptErrors;
    ctx.r5.u64 = 2;
    ctx.r4.u64 = ctx.r11.u64 + 14156;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ComputeHash_8227BA30, 0x82BDDC04);
    ctx.r4.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(DispatchElement_82BDD8A8, 0x82BDDC10);
    LeaveInline(128, false);
  }

  void InitializeParserStringRecord() const {
    EnterInline(112, true);
    ctx.r31.u64 = 4;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r3.u64 = fable2_ui_script_prepare_tagged_record(base, ctx.r3.u32, ctx.r1.u32 + 80, ctx.r5.u32);
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndDispatchAndCheck_82BE1C40, 0x82BDDE0C);
    ctx.r11.s64 = -1;
    fable2_ui_script_finish_tagged_record(base, ctx.r30.u32, ctx.r3.u32);
    LeaveInline(112, true);
  }

  void RecordParserLocation() const {
    EnterInline(112, true);
    const auto location = fable2_ui_script_parser_location(base, ctx.r3.u32, ctx.r5.u64);
    ctx.r31.u64 = location.owner;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r11.u64 = location.next;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 200, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = 200;
      ctx.r5.u64 = ctx.r11.u64 + 13568;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BDDC28, 0x82BDDF9C);
    }
    Call(sub_82BDDE38, 0x82BDDFA0);
    const auto record = fable2_ui_script_set_location_record(base, ctx.r31.u32, ctx.r30.u64, ctx.r3.u16);
    ctx.r11.u64 = record.position;
    ctx.r9.u64 = record.offset;
    ctx.r8.u64 = record.displacement;
    LeaveInline(112, true);
  }

  void ResolveParserBranch() const {
    Enter(__savegprlr_29, 0x82BDE2B0, 128);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r4.u64 = 285;
    ctx.r29.u64 = ctx.r3.u64;
    Call(ProcessAndProcessAndProcess2_82BDDCC8, 0x82BDE2C4);
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r30.u64 = fable2_ui_script_parser_value(base, ctx.r29.u32);
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDE2D0);
    ctx.r6.u64 = 1;
    ctx.r5.u64 = ctx.r31.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r29.u64 = fable2_ui_script_parser_state(base, ctx.r29.u32);
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndRecurseAndProcess_82BDE160, 0x82BDE2E8);
    ctx.cr6.compare<int32_t>(ctx.r3.s32, 8, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = 4;
      fable2_ui_script_parser_branch_value(base, ctx.r1.u32 + 80, ctx.r30.u32);
      ctx.r5.u64 = ctx.r1.u64 + 80;
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r29.u64;
      Call(ProcessAndDispatchAndCheck_82BE1C40, 0x82BDE30C);
      fable2_ui_script_parser_branch_result(base, ctx.r31.u32, ctx.r3.u32);
    }
    Leave(__restgprlr_29, 128);
  }

  void ResolveParserVariable() const {
    Enter(__savegprlr_29, 0x82BDE168, 112);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r5.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -1;
      ctx.r10.u64 = 8;
      ctx.r9.u64 = 255;
      ctx.r3.u64 = 8;
      fable2_ui_script_store_missing_binding(base, ctx.r31.u32);
      Leave(__restgprlr_29, 112);
      return;
    }

    const auto local = fable2_ui_script_find_local(base, ctx.r30.u64, ctx.r29.u32);
    ctx.r11.u64 = local.depth;
    ctx.r8.s64 = local.index;
    ctx.xer.ca = local.index >= 0;
    ctx.cr0.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
    if (local.depth != 0) {
      ctx.r7.u64 = local.names;
      ctx.r10.u64 = local.slot;
      ctx.r11.u64 = local.triple;
      ctx.r9.u64 = local.offset;
      ctx.r5.u64 = local.name;
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r5.u32, ctx.xer);
    }

    if (local.index >= 0) {
      ctx.r11.s64 = -1;
      ctx.r10.u64 = 6;
      ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
      fable2_ui_script_store_local_binding(base, ctx.r31.u32, ctx.r8.u32);
      if (ctx.cr6.eq) {
        const auto capture = fable2_ui_script_mark_captured_local(base, ctx.r30.u32, ctx.r8.s32);
        ctx.r11.u64 = capture.block;
        if (capture.first != 0) ctx.r10.u64 = capture.depth;
        if (capture.block != 0) {
          ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r8.s32, ctx.xer);
          ctx.r10.u64 = 1;
        } else {
          ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        }
      }
      ctx.r3.u64 = 6;
    } else {
      ctx.r6.u64 = 0;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r30.u32 + 8);
      ctx.r5.u64 = ctx.r31.u64;
      ctx.r4.u64 = ctx.r29.u64;
      Call(ProcessAndRecurseAndProcess_82BDE160, 0x82BDE204);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 8, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r5.u64 = ctx.r31.u64;
        ctx.r4.u64 = ctx.r29.u64;
        ctx.r3.u64 = ctx.r30.u64;
        Call(sub_82BDDFD0, 0x82BDE290);
        fable2_ui_script_store_captured_binding(base, ctx.r31.u32, ctx.r3.u32);
        ctx.r11.u64 = 7;
        ctx.r3.u64 = 7;
      }
    }
    Leave(__restgprlr_29, 112);
  }

  void RegisterParserCapture() const {
    Enter(__savegprlr_25, 0x82BDDFD8, 144);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r26.u64 = 0;
    ctx.r25.u64 = ctx.r4.u64;
    ctx.r27.u64 = ctx.r5.u64;
    const auto search = fable2_ui_script_find_capture(base, ctx.r28.u64, ctx.r27.u32);
    ctx.r3.u64 = search.index;
    ctx.r31.u64 = search.source;
    ctx.r29.u64 = ctx.r31.u64 + 36;
    ctx.r10.u64 = search.count;
    ctx.r30.u64 = search.capacity;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (search.count != 0) {
      ctx.r9.u64 = search.kind;
      ctx.r11.u64 = search.key;
      if (search.compared_binding) ctx.r7.u64 = search.compared_value;
      if (search.found) {
        ctx.r8.u64 = search.compared_slot;
        ctx.cr6.compare<int32_t>(ctx.r8.s32, ctx.r7.s32, ctx.xer);
        Leave(__restgprlr_25, 144);
        return;
      }
      ctx.r8.u64 = search.compared_index;
    }

    ctx.r11.u64 = ctx.r10.u64 + 1;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 60, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = 60;
      ctx.r5.u64 = ctx.r11.u64 + 13584;
      ctx.r3.u64 = ctx.r28.u64;
      Call(sub_82BDDC28, 0x82BDE060);
    }
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r30.s32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = -2113929216;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
      ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
      ctx.r8.u64 = ctx.r11.u64 + 3224;
      ctx.r7.u64 = 0x7ffffffd;
      ctx.r6.u64 = 4;
      ctx.r5.u64 = ctx.r29.u64;
      Call(ProcessAndCheckAndProcess5_82BCF850, 0x82BDE08C);
      REX_STORE_U32(ctx.r31.u32 + 28, ctx.r3.u32);
    }
    ClearCompilerWordSlots(ctx.r31.u32, 36, 28);
    const auto key = fable2_ui_script_write_capture_key(base, ctx.r31.u32, ctx.r25.u32);
    ctx.r11.u64 = key.count;
    ctx.r10.u64 = key.array;
    ctx.r9.u64 = key.offset;
    ctx.r8.u64 = key.flags;
    ctx.r7.u64 = key.flags & 3;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto barrier = fable2_ui_script_capture_barrier(base, ctx.r28.u32, ctx.r31.u32);
      ctx.r11.u64 = barrier.flags;
      ctx.r10.u64 = barrier.flags & 4;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = barrier.state;
        ctx.r3.u64 = barrier.global;
        ctx.r9.u64 = barrier.phase;
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, 1, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r4.u64 = ctx.r25.u64;
          Call(StateDispatch_82BCA7D8, 0x82BDE108);
        } else {
          ctx.r10.u64 = barrier.mixed;
          ctx.r9.u64 = barrier.cleared;
        }
      }
    }
    const auto capture = fable2_ui_script_finish_capture(
        base, ctx.r28.u64, ctx.r31.u32, ctx.r27.u32);
    ctx.r8.u64 = capture.pair;
    ctx.r10.u64 = capture.kind;
    ctx.r7.u64 = capture.value;
    ctx.r6.u64 = capture.second;
    ctx.r5.u64 = capture.offset;
    ctx.r3.u64 = capture.index;
    ctx.r11.u64 = ctx.r3.u64 + 1;
    Leave(__restgprlr_25, 144);
  }

  void ClearCompilerWordSlots(uint32_t owner, uint32_t capacity_field, uint32_t array_field) const {
    const auto slots =
        fable2_ui_script_clear_word_slots(base, owner, ctx.r30.u32, capacity_field, array_field);
    if (slots.cleared) {
      ctx.r30.u64 = slots.end;
      ctx.r11.u64 = slots.offset;
      ctx.r10.u64 = slots.array;
      ctx.r9.u64 = slots.capacity;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r9.s32, ctx.xer);
    } else {
      ctx.r11.u64 = slots.capacity;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
    }
  }

  void AppendParserChildPrototype() const {
    Enter(__savegprlr_24, 0x82BDE5B8, 160);
    ctx.r24.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r4.u64;
    ctx.r25.u64 = ctx.r5.u64;
    const auto allocation = fable2_ui_script_child_prototype_capacity(base, ctx.r24.u32);
    ctx.r31.u64 = allocation.outer;
    ctx.r28.u64 = allocation.owner;
    ctx.r27.u64 = ctx.r28.u64 + 52;
    ctx.r11.u64 = allocation.next;
    ctx.r30.u64 = allocation.capacity;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r30.s32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r24.u32 + 32);
      ctx.r7.u64 = 0x3ffff;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r28.u32 + 16);
      ctx.r8.u64 = ctx.r11.u64 + 13632;
      ctx.r6.u64 = 4;
      ctx.r5.u64 = ctx.r27.u64;
      Call(ProcessAndCheckAndProcess5_82BCF850, 0x82BDE60C);
      REX_STORE_U32(ctx.r28.u32 + 16, ctx.r3.u32);
    }
    ctx.r29.u64 = 0;
    ClearCompilerWordSlots(ctx.r28.u32, 52, 16);
    const auto prototype =
        fable2_ui_script_append_child_prototype(base, ctx.r31.u32, ctx.r28.u32, ctx.r26.u32);
    ctx.r11.u64 = prototype.next - 1;
    ctx.r10.u64 = prototype.array;
    ctx.r9.u64 = prototype.previous;
    ctx.r8.u64 = prototype.offset;
    ctx.r7.u64 = prototype.next;
    ctx.r4.u64 = prototype.child;
    ctx.r6.u64 = prototype.flags;
    ctx.r5.u64 = prototype.flags & 3;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto barrier = fable2_ui_script_location_barrier(base, ctx.r24.u32, ctx.r28.u32);
      ctx.r11.u64 = barrier.flags;
      ctx.r10.u64 = barrier.flags & 4;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = barrier.state;
        ctx.r3.u64 = barrier.global;
        ctx.r9.u64 = barrier.phase;
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, 1, ctx.xer);
        if (ctx.cr6.eq) {
          Call(StateDispatch_82BCA7D8, 0x82BDE69C);
        } else {
          ctx.r10.u64 = barrier.mixed;
          ctx.r9.u64 = barrier.cleared;
        }
      }
    }
    const auto closure = fable2_ui_script_closure_instruction(base, ctx.r31.u32);
    ctx.r11.s64 = closure.position;
    ctx.r10.u64 = closure.context;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = closure.encoded;
    ctx.r5.u64 = closure.line;
    Call(ProcessAndComputeAndStore_82BE3410, 0x82BDE6D4);
    ctx.r11.s64 = -1;
    ctx.r9.u64 = 11;
    fable2_ui_script_store_closure_operand(base, ctx.r25.u32, ctx.r3.u32);
    ctx.r8.u64 = REX_LOAD_U32(ctx.r26.u32);
    ctx.r7.u64 = REX_LOAD_U8(ctx.r8.u32 + 72);
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r30.u64 = ctx.r26.u64 + 52;
      do {
        const auto capture = fable2_ui_script_closure_capture(base, ctx.r31.u32, ctx.r30.u32);
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r10.u64 = capture.index;
        ctx.r9.s64 = capture.kind_delta;
        ctx.r8.u64 = capture.context;
        ctx.r7.u64 = capture.index_bits;
        ctx.r6.u64 = capture.leading_bits;
        ctx.r5.u64 = capture.line;
        ctx.r11.u64 = capture.opcode;
        ctx.r4.u64 = capture.opcode | capture.index_bits;
        Call(ProcessAndComputeAndStore_82BE3410, 0x82BDE730);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r26.u32);
        ++ctx.r29.u64;
        ctx.r30.u64 += 2;
        ctx.r9.u64 = REX_LOAD_U8(ctx.r10.u32 + 72);
        ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r9.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    Leave(__restgprlr_24, 160);
  }

  void ShrinkCompilerPrototype() const {
    struct Resume { uint32_t allocated, overflow; };
    constexpr Resume resumes[]{
      {0x82BDE938, 0x82BDE944}, {0x82BDE980, 0x82BDE98C}, {0x82BDE9CC, 0x82BDE9D8},
      {0x82BDEA10, 0x82BDEA1C}, {0x82BDEA70, 0x82BDEA7C}, {0x82BDEAB8, 0x82BDEAC4},
    };
    ctx.r27.s64 = kScriptErrors + 11760;
    ctx.r28.u64 = 0x3fffffff;
    ctx.r10.u64 = 0x3fff0000;
    for (size_t stage = 0; stage < std::size(resumes); ++stage) {
      const auto resize = fable2_ui_script_prototype_resize(base, ctx.r31.u32, ctx.r30.u32, stage);
      const int64_t next = resize.count + 1;
      ctx.r3.u64 = ctx.r29.u64;
      ctx.r11.s64 = resize.count;
      switch (stage) {
        case 0:
          ctx.r9.s64 = next;
          break;
        case 2:
          ctx.r9.u64 = resize.limit;
          ctx.r8.s64 = next;
          break;
        case 4:
          ctx.r10.u64 = resize.limit;
          ctx.r8.u64 = resize.raw;
          ctx.r7.s64 = next;
          break;
        default:
          ctx.r10.s64 = next;
          break;
      }
      ctx.cr6.compare<uint32_t>(static_cast<uint32_t>(next), resize.limit, ctx.xer);
      if (stage == 5) {
        ctx.r9.u64 = resize.found;
        ctx.r8.s64 = static_cast<int16_t>(resize.found);
      }
      if (ctx.cr6.gt) {
        ctx.r4.u64 = ctx.r27.u64;
        Call(sub_82BC9860, resumes[stage].overflow);
        ctx.r3.u64 = 0;
      } else {
        const auto allocation = fable2_ui_script_prototype_allocation(
            base, ctx.r30.u32, stage, static_cast<uint32_t>(resize.count));
        ctx.r10.u64 = allocation.capacity;
        ctx.r4.u64 = allocation.array;
        ctx.r5.u64 = allocation.old_bytes;
        ctx.r6.u64 = allocation.new_bytes;
        if (stage == 4) {
          ctx.r8.u64 = static_cast<uint32_t>(resize.count) * 2;
          ctx.r9.u64 = allocation.capacity * 2;
          ctx.r11.u64 += ctx.r8.u64;
          ctx.r10.u64 += ctx.r9.u64;
        }
        Call(DispatchAndAdjustPos_8227BB58, resumes[stage].allocated);
      }
      const auto published = fable2_ui_script_publish_prototype_resize(
          base, ctx.r31.u32, ctx.r30.u32, stage, ctx.r3.u32);
      switch (stage) {
        case 1: ctx.r10.u64 = published; break;
        case 3: ctx.r9.u64 = published; break;
        case 4: break;
        default: ctx.r11.u64 = published; break;
      }
    }
  }

  void FinalizeParserCompilerScope() const {
    Enter(__savegprlr_26, 0x82BDE880, 160);
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r31.u64 = REX_LOAD_U32(ctx.r26.u32 + 28);
    ctx.r29.u64 = REX_LOAD_U32(ctx.r26.u32 + 32);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32);
    const auto locals = fable2_ui_script_close_compiler_locals(base, ctx.r31.u32);
    if (locals.depth != 0) {
      ctx.r10.u64 = locals.names;
      ctx.r9.u64 = locals.doubled;
      ctx.r8.u64 = locals.line;
      ctx.r7.u64 = locals.slot;
      ctx.r6.u64 = locals.index_offset;
    }
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
    ctx.r4.u64 = 0x80001e;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
    Call(ProcessAndComputeAndStore_82BE3410, 0x82BDE900);
    ShrinkCompilerPrototype();
    const auto restored =
        fable2_ui_script_restore_compiler_scope(base, ctx.r26.u32, ctx.r31.u32, ctx.r29.u32);
    ctx.r10.u64 = restored.previous;
    ctx.r9.s64 = restored.top;
    ctx.r11.u64 = restored.token;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 285, ctx.xer);
    if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r11.s32, 286, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r26.u32 + 16);
      ctx.r3.u64 = ctx.r26.u64;
      ctx.r4.u64 = ctx.r11.u64 + 16;
      ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 12);
      Call(ProcessAndHashAndLookup_82BCDBA8, 0x82BDEB10);
    }
    Leave(__restgprlr_26, 160);
  }

  void BuildParserInstruction() const {
    Enter(__savegprlr_28, 0x82BDEBD8, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = fable2_ui_script_parser_state(base, ctx.r31.u32);
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndDispatchAndProcess11_82BE2428, 0x82BDEBF0);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDEBF8);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = 285;
    Call(ProcessAndProcessAndProcess2_82BDDCC8, 0x82BDEC04);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r28.u64 = fable2_ui_script_parser_value(base, ctx.r31.u32);
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDEC10);
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BDDDD8, 0x82BDEC20);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessAndDispatchAndProcess16_82BE24B0, 0x82BDEC2C);
    ctx.r11.u64 = 9;
    fable2_ui_script_parser_instruction_result(base, ctx.r30.u32, ctx.r3.u32);
    Leave(__restgprlr_28, 144);
  }

  void FlushParserTableValues(uint64_t count, uint32_t resume) const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 100);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r6.u64 = count;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 108);
    ctx.r4.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
    Call(sub_82BE34F8, resume);
  }

  void CompileParserTableConstructor() const {
    Enter(__savegprlr_26, 0x82BDEE50, 176);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r4.u64;
    ctx.r4.u64 = 10;
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 12);
    ctx.r5.u64 = REX_LOAD_U32(ctx.r11.u32 + 8);
    Call(ProcessAndComputeAndStore_82BE3410, 0x82BDEE78);
    ctx.r29.u64 = 0;
    ctx.r11.s64 = -1;
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r10.u64 = 11;
    fable2_ui_script_initialize_table_constructor(base, ctx.r1.u32 + 80, ctx.r26.u32, ctx.r27.u32);
    ctx.r4.u64 = ctx.r26.u64;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 28);
    Call(ProcessAndDispatchAndProcess10_82BE2368, 0x82BDEEC4);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.u64 = 123;
    Call(ProcessAndProcessAndProcess2_82BDDCC8, 0x82BDEED0);
    while (true) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndShiftFields_82BCF7D8, 0x82BDEED8);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 125, ctx.xer);
      if (ctx.cr6.eq) break;

      ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r1.u64 + 80;
        ctx.r3.u64 = ctx.r30.u64;
        Call(ProcessAndDispatchAndProcess10_82BE2368, 0x82BDEEFC);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
        REX_STORE_U32(ctx.r1.u32 + 80, ctx.r29.u32);
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 50, ctx.xer);
        if (ctx.cr6.eq) {
          FlushParserTableValues(50, 0x82BDEF24);
          REX_STORE_U32(ctx.r1.u32 + 112, ctx.r29.u32);
        }
      }

      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 91, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r1.u64 + 80;
        Call(sub_82BDECC0, 0x82BDEF78);
      } else {
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 285, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r4.u64 = ctx.r31.u64 + 24;
          Call(ProcessAndDispatchByCounter_82BCEE60, 0x82BDEF54);
          REX_STORE_U32(ctx.r31.u32 + 20, ctx.r3.u32);
          ctx.cr6.compare<int32_t>(ctx.r3.s32, 61, ctx.xer);
          ctx.r4.u64 = ctx.r1.u64 + 80;
          ctx.r3.u64 = ctx.r31.u64;
          if (ctx.cr6.eq) Call(sub_82BDECC0, 0x82BDEF78);
          else Call(sub_82BDEDD0, 0x82BDEF6C);
        } else {
          ctx.r4.u64 = ctx.r1.u64 + 80;
          Call(sub_82BDEDD0, 0x82BDEF48);
        }
      }
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 44, ctx.xer);
      if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r11.s32, 59, ctx.xer);
      if (!ctx.cr6.eq) break;
    }
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r5.u64 = 123;
    ctx.r4.u64 = 125;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchAndProcess14_82BDDD28, 0x82BDEFA0);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 13, ctx.xer);
      if (!ctx.cr6.eq) ctx.cr6.compare<int32_t>(ctx.r11.s32, 14, ctx.xer);
      if (ctx.cr6.eq) {
        ctx.r5.s64 = -1;
        ctx.r4.u64 = ctx.r1.u64 + 80;
        ctx.r3.u64 = ctx.r30.u64;
        Call(sub_82BE1DD0, 0x82BDF000);
        FlushParserTableValues(UINT64_MAX, 0x82BDF018);
        ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 108);
        ctx.r9.s64 = ctx.r10.s64 - 1;
        REX_STORE_U32(ctx.r1.u32 + 108, ctx.r9.u32);
      } else {
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r4.u64 = ctx.r1.u64 + 80;
          ctx.r3.u64 = ctx.r30.u64;
          Call(ProcessAndDispatchAndProcess10_82BE2368, 0x82BDEFD4);
        }
        FlushParserTableValues(REX_LOAD_U32(ctx.r1.u32 + 112), 0x82BDEFEC);
      }
    }
    const auto size =
        fable2_ui_script_commit_table_constructor(base, ctx.r1.u32 + 80, ctx.r30.u32, ctx.r27.u32);
    ctx.r11.u64 = size.encoded;
    ctx.r10.u64 = size.offset;
    ctx.r9.u64 = size.code;
    ctx.r8.u64 = size.instruction;
    ctx.r7.u64 = size.field;
    ctx.cr6.compare<uint32_t>(size.mantissa, 8, ctx.xer);
    Leave(__restgprlr_26, 176);
  }

  void IncrementParserCounts() const {
    EnterInline(112, true);
    ctx.r5.u64 = 0;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    Call(ProcessAndProcessAndProcess165_82BDFEB8, 0x82BDEDF4);
    ctx.r10.u64 = 0x7fff0000;
    ctx.r11.u64 = fable2_ui_script_parser_count(base, ctx.r31.u32);
    ctx.r4.u64 = ctx.r10.u64 | 65533;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r4.s32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r3.u64 = fable2_ui_script_parser_state(base, ctx.r30.u32);
      ctx.r5.u64 = ctx.r11.u64 + 13656;
      Call(sub_82BDDC28, 0x82BDEE18);
    }
    const auto counts = fable2_ui_script_increment_parser_counts(base, ctx.r31.u32, ctx.r11.u64);
    ctx.r11.u64 = counts.count;
    ctx.r10.u64 = counts.auxiliary;
    LeaveInline(112, true);
  }

  void IncrementParserDepth() const {
    EnterInline(224, false);
    ctx.r31.u64 = ctx.r3.u64;
    const auto depth = fable2_ui_script_increment_parser_depth(base, ctx.r31.u32);
    ctx.r11.u64 = depth.owner;
    ctx.r10.u64 = depth.next;
    ctx.r8.u64 = depth.active;
    ctx.r7.u64 = depth.depth;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 200, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r31.u32 + 44);
      ctx.r5.u64 = 80;
      ctx.r3.u64 = ctx.r1.u64 + 128;
      ctx.r4.u64 = ctx.r11.u64 + 16;
      Call(ProcessAndProcessAndProcess148_82A2ED70, 0x82BDE488);
      ctx.r11.s64 = kScriptErrors;
      ctx.r10.s64 = kScriptErrors;
      ctx.r6.u64 = fable2_ui_script_parser_precedence(base, ctx.r31.u32);
      ctx.r7.u64 = ctx.r11.u64 + 13596;
      ctx.r3.u64 = fable2_ui_script_parser_log(base, ctx.r31.u32);
      ctx.r4.u64 = ctx.r10.u64 + 11748;
      ctx.r5.u64 = ctx.r1.u64 + 128;
      Call(sub_82BC8870, 0x82BDE4A8);
      ctx.r4.u64 = 3;
      ctx.r3.u64 = fable2_ui_script_parser_log(base, ctx.r31.u32);
      Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BDE4B4);
    }
    LeaveInline(224, false);
  }

  void EmitBracketedParserOperand() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDEC60);
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndProcessAndProcess165_82BDFEB8, 0x82BDEC70);
    const auto operands = fable2_ui_script_parser_operands(base, ctx.r30.u32, ctx.r31.u32);
    ctx.r11.u64 = operands.left;
    ctx.r10.u64 = operands.right;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r3.u64 = operands.state;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
    if (!ctx.cr6.eq) {
      Call(ProcessAndDispatchAndProcess11_82BE2428, 0x82BDEC8C);
    } else {
      Call(ProcessAndDispatchByValue_82BE1F00, 0x82BDEC94);
    }
    ctx.r4.u64 = 93;
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndProcessAndProcess2_82BDDCC8, 0x82BDECA0);
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDECA8);
    LeaveInline(112, true);
  }

  void EmitParserFieldAssignment() const {
    Enter(__savegprlr_27, 0x82BDECC8, 192);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r31.u64 = fable2_ui_script_parser_state(base, ctx.r30.u32);
    ctx.r11.u64 = fable2_ui_script_parser_expected(base, ctx.r30.u32);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 285, ctx.xer);
    ctx.r28.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = 2147418112;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r29.u32 + 24);
      ctx.r4.u64 = ctx.r11.u64 | 65533;
      ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r4.s32, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r5.u64 = ctx.r11.u64 + 13656;
        Call(sub_82BDDC28, 0x82BDED0C);
      }
      ctx.r4.u64 = 285;
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndProcessAndProcess2_82BDDCC8, 0x82BDED18);
      ctx.r3.u64 = ctx.r30.u64;
      ctx.r27.u64 = fable2_ui_script_parser_value(base, ctx.r30.u32);
      Call(ProcessAndShiftFields_82BCF7D8, 0x82BDED24);
      ctx.r5.u64 = ctx.r27.u64;
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r30.u64;
      Call(sub_82BDDDD8, 0x82BDED34);
    } else {
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r30.u64;
      Call(sub_82BDEC40, 0x82BDED44);
    }

    ctx.r11.u64 = fable2_ui_script_increment_assignment_count(base, ctx.r29.u32);
    ctx.r4.u64 = 61;
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndProcessAndProcess2_82BDDCC8, 0x82BDED5C);
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDED64);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchAndProcess16_82BE24B0, 0x82BDED70);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = ctx.r1.u64 + 112;
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndProcessAndProcess165_82BDFEB8, 0x82BDED84);
    ctx.r4.u64 = ctx.r1.u64 + 112;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchAndProcess16_82BE24B0, 0x82BDED90);

    const auto instruction = fable2_ui_script_encode_assignment(
        base, ctx.r29.u32, ctx.r31.u32, ctx.r27.u32, ctx.r3.u64);
    ctx.r9.u64 = instruction.key;
    ctx.r8.u64 = instruction.source;
    ctx.r7.u64 = instruction.operands;
    ctx.r6.u64 = instruction.target;
    ctx.r5.u64 = instruction.line;
    ctx.r11.u64 = instruction.shifted;
    ctx.r10.u64 = instruction.combined;
    ctx.r4.u64 = instruction.encoded;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndComputeAndStore_82BE3410, 0x82BDEDC0);
    REX_STORE_U32(ctx.r31.u32 + 36, ctx.r28.u32);
    Leave(__restgprlr_27, 192);
  }

  void ShiftParserToken() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    const auto shift = fable2_ui_script_shift_parser_token(base, ctx.r31.u32);
    ctx.r11.u64 = shift.position;
    ctx.r10.u64 = shift.token;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 287, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = ctx.r31.u64 + 16;
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndDispatchByCounter_82BCEE60, 0x82BCF838);
      fable2_ui_script_store_parser_token(base, ctx.r31.u32, ctx.r3.u32);
    } else {
      ctx.r9.u64 = shift.payload;
      ctx.r11.u64 = shift.token;
      ctx.r10.u64 = 287;
    }
    LeaveInline(96, false);
  }

  void ExitParserScope() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    const auto scope = fable2_ui_script_exit_parser_scope(base, ctx.r31.u32);
    ctx.r30.u64 = scope.block;
    ctx.r11.u64 = scope.compiler;
    ctx.r10.u64 = scope.entry;
    ctx.r7.u64 = scope.limit;
    ctx.r9.u64 = scope.count;
    if (scope.restored > scope.limit) {
      ctx.r8.u64 = scope.index * 2;
      ctx.r6.u64 = scope.location;
      ctx.r5.u64 = scope.argument;
      ctx.r4.u64 = scope.displacement;
      ctx.r3.u64 = scope.index * 3;
    }
    const auto instruction = fable2_ui_script_exit_scope_instruction(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r11.u64 = instruction.enabled;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = instruction.context;
      ctx.r4.u64 = instruction.encoded;
      ctx.r11.u64 = instruction.slot;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r5.u64 = instruction.line;
      Call(ProcessAndComputeAndStore_82BE3410, 0x82BDE574);
    }
    const auto finish = fable2_ui_script_finish_scope_exit(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r11.u64 = finish.depth;
    ctx.r4.u64 = ctx.r31.u64 + 32;
    ctx.r10.u64 = finish.previous;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = finish.argument;
    Call(sub_82BE1B98, 0x82BDE594);
    LeaveInline(112, true);
  }

  void GrowScopeStack(uint32_t resume) const {
    const auto growth = fable2_ui_script_scope_growth(base, ctx.r31.u32);
    ctx.r11.u64 = growth.current;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 1, ctx.xer);
    ctx.r4.u64 = growth.size;
    Call(ProcessAndDispatchAndProcess5_82BCCD58, resume);
  }

  void EnterParserScope() const {
    Enter(__savegprlr_28, 0x82BDE758, 128);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r31.u64 = fable2_ui_script_parser_log(base, ctx.r29.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessElement76_82BCC888, 0x82BDE770);
    ctx.r30.u64 = ctx.r3.u64;
    const auto scope = fable2_ui_script_enter_parser_scope(base, ctx.r29.u32, ctx.r28.u32,
                                                          ctx.r31.u32, ctx.r30.u32);
    ctx.r11.u64 = 0;
    ctx.r10.s64 = -1;
    ctx.r9.u64 = scope.previous;
    ctx.r8.u64 = 2;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r7.u64 = scope.position;
    Call(ProcessAdjustPosition_82BCA340, 0x82BDE7D8);

    const auto first = fable2_ui_script_attach_scope_record(base, ctx.r31.u32, ctx.r28.u32, ctx.r3.u32);
    ctx.r5.u64 = first.slot;
    ctx.r6.u64 = 5;
    ctx.r4.u64 = first.limit;
    ctx.r3.u64 = first.current;
    ctx.r11.u64 = first.free;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 8, ctx.xer);
    if (!ctx.cr6.gt) {
      GrowScopeStack(0x82BDE81C);
    }

    const auto second = fable2_ui_script_push_scope_record(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r11.u64 = second.slot;
    ctx.r10.u64 = 9;
    ctx.r9.u64 = second.current;
    ctx.r8.u64 = second.limit;
    ctx.r7.u64 = second.free;
    ctx.cr6.compare<int32_t>(ctx.r7.s32, 8, ctx.xer);
    if (!ctx.cr6.gt) {
      GrowScopeStack(0x82BDE864);
    }
    ctx.r11.u64 = fable2_ui_script_step_top(base, ctx.r31.u32, 8);
    Leave(__restgprlr_28, 128);
  }

  void DescribeParserToken() const {
    EnterInline(128, true);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 257, ctx.xer);
    if (ctx.cr6.lt) {
      Call(GetGlobalValue_82CB7D90, 0x82BCDA90);
      const auto character = fable2_ui_script_parser_character(base, ctx.r30.u32, ctx.r3.u32,
                                                               ctx.r31.u32);
      ctx.r11.u64 = character.offset;
      ctx.r5.u64 = ctx.r31.u64;
      ctx.r10.u64 = character.category;
      ctx.r3.u64 = character.owner;
      ctx.r9.u64 = character.printable;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      ctx.r11.s64 = kScriptErrors;
      if (ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r11.u64 + 12872;
        Call(sub_82BC8870, 0x82BCDAC8);
      } else {
        ctx.r4.u64 = ctx.r11.u64 + 12860;
        Call(sub_82BC8870, 0x82BCDAB8);
      }
    } else {
      constexpr uint64_t kKeywords = static_cast<uint64_t>(kScriptConstants + 1616);
      const auto keyword = fable2_ui_script_parser_keyword(base, ctx.r31.u64,
                                                           static_cast<uint32_t>(kKeywords));
      ctx.r11.u64 = keyword.index;
      ctx.r10.s64 = kScriptConstants;
      ctx.r9.u64 = keyword.offset;
      ctx.r8.u64 = kKeywords;
      ctx.r3.u64 = keyword.name;
    }
    LeaveInline(128, true);
  }

  void CopyParserDiagnosticSource(uint32_t parser, uint32_t resume) const {
    ctx.r5.u64 = 80;
    ctx.r3.u64 = ctx.r1.u64 + 128;
    ctx.r11.u64 = fable2_ui_script_parser_source(base, parser);
    ctx.r4.u64 = ctx.r11.u64 + 16;
    Call(ProcessAndProcessAndProcess148_82A2ED70, resume);
  }

  void FormatParserSourceDiagnostic(uint32_t parser, uint64_t text, uint32_t resume) const {
    ctx.r11.s64 = kScriptErrors;
    ctx.r7.u64 = text;
    ctx.r6.u64 = fable2_ui_script_parser_precedence(base, parser);
    ctx.r4.u64 = ctx.r11.u64 + 11748;
    ctx.r3.u64 = fable2_ui_script_parser_log(base, parser);
    ctx.r5.u64 = ctx.r1.u64 + 128;
    Call(sub_82BC8870, resume);
  }

  void GrowDiagnosticBuffer() const {
    Enter(__savegprlr_28, 0x82BCD9C0, 144);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    const auto buffer = fable2_ui_script_diagnostic_buffer(base, ctx.r30.u32);
    ctx.r31.u64 = buffer.descriptor;
    ctx.r10.u64 = buffer.needed;
    ctx.r11.u64 = buffer.capacity;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r10.u64 = 0x7fff0000;
      ctx.r9.u64 = ctx.r10.u64 | 65534;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
      if (!ctx.cr6.lt) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r5.u64 = 0;
        ctx.r4.u64 = ctx.r11.u64 + 12832;
        Call(sub_82BCDAF8, 0x82BCDA04);
      }
      const auto growth = fable2_ui_script_grow_diagnostic_buffer(base, ctx.r30.u32, ctx.r31.u32);
      ctx.r5.u64 = growth.capacity;
      ctx.r11.s64 = -3;
      ctx.r3.u64 = growth.owner;
      ctx.r29.u64 = growth.resized;
      ctx.r10.u64 = growth.needed;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r11.s64 = kScriptErrors;
        ctx.r4.u64 = ctx.r11.u64 + 11760;
        Call(sub_82BC9860, 0x82BCDA3C);
        ctx.r3.u64 = 0;
      } else {
        ctx.r6.u64 = ctx.r29.u64;
        ctx.r4.u64 = growth.pointer;
        Call(DispatchAndAdjustPos_8227BB58, 0x82BCDA2C);
      }
      fable2_ui_script_publish_reservation(base, ctx.r31.u32, ctx.r3.u32, ctx.r29.u32);
    }
    const auto result = fable2_ui_script_push_diagnostic_byte(base, ctx.r31.u32, ctx.r28.u8);
    ctx.r11.u64 = result.index;
    ctx.r9.u64 = result.pointer;
    ctx.r8.u64 = result.next;
    Leave(__restgprlr_28, 144);
  }

  void ReportParserTokenError() const {
    Enter(__savegprlr_29, 0x82BCDB00, 240);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    CopyParserDiagnosticSource(ctx.r31.u32, 0x82BCDB24);
    FormatParserSourceDiagnostic(ctx.r31.u32, ctx.r29.u64, 0x82BCDB40);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<int32_t>(ctx.r30.s32, 284, ctx.xer);
      bool current_name = !ctx.cr6.lt;
      if (current_name) {
        ctx.cr6.compare<int32_t>(ctx.r30.s32, 286, ctx.xer);
        current_name = !ctx.cr6.gt;
      }
      if (current_name) {
        ctx.r4.u64 = 0;
        ctx.r3.u64 = ctx.r31.u64;
        Call(GrowCounterIfNeeded_82BCD9B8, 0x82BCDB68);
        const auto current = fable2_ui_script_parser_current_name(base, ctx.r31.u32);
        ctx.r11.u64 = current.descriptor;
        ctx.r6.u64 = current.name;
      } else {
        ctx.r4.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BCDA68, 0x82BCDB80);
        ctx.r6.u64 = ctx.r3.u64;
      }
      ctx.r11.s64 = kScriptErrors;
      ctx.r3.u64 = fable2_ui_script_parser_log(base, ctx.r31.u32);
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = ctx.r11.u64 + 12876;
      Call(sub_82BC8870, 0x82BCDB98);
    }
    ctx.r4.u64 = 3;
    ctx.r3.u64 = fable2_ui_script_parser_log(base, ctx.r31.u32);
    Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BCDBA4);
  }

  void ReportParserLimit() const {
    EnterInline(240, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r7.u64 = ctx.r5.u64;
    ctx.r11.u64 = ctx.r4.u64;
    const auto limit = fable2_ui_script_parser_limit(base, ctx.r31.u32);
    ctx.r10.u64 = limit.owner;
    ctx.r3.u64 = limit.parser;
    ctx.r5.u64 = limit.source_line;
    ctx.cr6.compare<int32_t>(ctx.r5.s32, 0, ctx.xer);
    ctx.r10.s64 = kScriptErrors;
    if (ctx.cr6.eq) {
      ctx.r6.u64 = ctx.r7.u64;
      ctx.r4.u64 = ctx.r10.u64 + 13420;
      ctx.r5.u64 = ctx.r11.u64;
      Call(sub_82BC8870, 0x82BDDC70);
    } else {
      ctx.r6.u64 = ctx.r11.u64;
      ctx.r4.u64 = ctx.r10.u64 + 13456;
      Call(sub_82BC8870, 0x82BDDC84);
    }
    ctx.r31.u64 = fable2_ui_script_scope_diagnostic_parser(base, ctx.r31.u32);
    ctx.r30.u64 = ctx.r3.u64;
    CopyParserDiagnosticSource(ctx.r31.u32, 0x82BDDCA0);
    FormatParserSourceDiagnostic(ctx.r31.u32, ctx.r30.u64, 0x82BDDCBC);
    ctx.r4.u64 = 3;
    ctx.r3.u64 = fable2_ui_script_parser_log(base, ctx.r31.u32);
    Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BDDCC8);
  }

  void GrowBoundedArray() const {
    Enter(__savegprlr_27, 0x82BCF858, 176);
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r31.u64 = ctx.r7.u64;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r6.u64;
    const auto growth = fable2_ui_script_bounded_capacity(base, ctx.r30.u32, ctx.r31.s32);
    ctx.r10.s64 = growth.half;
    ctx.r11.u64 = growth.capacity;
    ctx.r9.s64 = growth.threshold;
    ctx.xer.ca = growth.carry;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r9.s32, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.r31.u64 = growth.doubled;
      ctx.cr6.compare<int32_t>(ctx.r31.s32, 4, ctx.xer);
      if (ctx.cr6.lt) ctx.r31.u64 = 4;
    } else {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r31.s32, ctx.xer);
      if (!ctx.cr6.lt) {
        ctx.r4.u64 = ctx.r8.u64;
        Call(sub_82BC9860, 0x82BCF894);
      }
    }

    const auto limit = fable2_ui_script_allocation_limit(ctx.r31.u64, ctx.r29.u32);
    ctx.r11.s64 = -3;
    ctx.r10.u64 = limit.next;
    ctx.r9.u64 = limit.limit;
    ctx.r3.u64 = ctx.r28.u64;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r4.u64 = ctx.r11.u64 + 11760;
      Call(sub_82BC9860, 0x82BCF8EC);
      ctx.r3.u64 = 0;
    } else {
      const auto bytes = fable2_ui_script_allocation_bytes(base, ctx.r30.u32, ctx.r31.s32, ctx.r29.s32);
      ctx.r11.u64 = bytes.previous_count;
      ctx.r6.s64 = bytes.requested;
      ctx.r5.s64 = bytes.previous;
      ctx.r4.u64 = ctx.r27.u64;
      Call(DispatchAndAdjustPos_8227BB58, 0x82BCF8D4);
    }
    REX_STORE_U32(ctx.r30.u32, ctx.r31.u32);
    Leave(__restgprlr_27, 176);
  }

  void RegisterParserLocation() const {
    Enter(__savegprlr_26, 0x82BDDE40, 144);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r4.u64;
    const auto capacity = fable2_ui_script_parser_location_capacity(base, ctx.r27.u32);
    ctx.r28.u64 = capacity.scope;
    ctx.r30.u64 = capacity.source;
    ctx.r29.u64 = capacity.field;
    ctx.r11.s64 = capacity.count;
    ctx.r31.u64 = capacity.capacity;
    ctx.r10.s64 = ctx.r11.s64 + 1;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r31.s32, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = kScriptErrors;
      ctx.r3.u64 = fable2_ui_script_parser_log(base, ctx.r27.u32);
      ctx.r7.u64 = 32767;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r30.u32 + 24);
      ctx.r8.u64 = ctx.r11.u64 + 13540;
      ctx.r6.u64 = 12;
      ctx.r5.u64 = ctx.r29.u64;
      Call(ProcessAndCheckAndProcess5_82BCF850, 0x82BDDE90);
      REX_STORE_U32(ctx.r30.u32 + 24, ctx.r3.u32);
    }
    ctx.r31.u64 = fable2_ui_script_clear_location_slots(base, ctx.r30.u32, ctx.r31.u64);
    const auto key = fable2_ui_script_write_location_key(base, ctx.r28.u32, ctx.r30.u32, ctx.r26.u32);
    ctx.r11.s64 = key.count;
    ctx.r9.u64 = key.table;
    ctx.r10.u64 = key.doubled;
    ctx.r8.u64 = key.triple;
    ctx.r7.u64 = key.slot;
    ctx.r6.u64 = key.flags;
    ctx.r5.u64 = key.flags & 3;
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto barrier = fable2_ui_script_location_barrier(base, ctx.r27.u32, ctx.r30.u32);
      ctx.r11.u64 = barrier.flags;
      ctx.r10.u64 = barrier.flags & 4;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = barrier.state;
        ctx.r3.u64 = barrier.global;
        ctx.r9.u64 = barrier.phase;
        ctx.cr6.compare<uint32_t>(ctx.r9.u32, 1, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r4.u64 = ctx.r26.u64;
          Call(StateDispatch_82BCA7D8, 0x82BDDF24);
        } else {
          ctx.r10.u64 = barrier.mixed;
          ctx.r9.u64 = barrier.cleared;
        }
      }
    }
    const auto index = fable2_ui_script_finish_location_key(base, ctx.r28.u32);
    ctx.r11.u64 = index.previous;
    ctx.r3.s64 = index.sign_extended;
    ctx.r10.s64 = index.next;
    Leave(__restgprlr_26, 144);
  }

  void CheckOperandMaximum(uint32_t resume) const {
    if (ctx.cr6.gt) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 250, ctx.xer);
      if (!ctx.cr6.lt) {
        ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 12);
        ctx.r11.s64 = kScriptErrors;
        ctx.r4.u64 = ctx.r11.u64 + 14188;
        ctx.r5.u64 = fable2_ui_script_parser_expected(base, ctx.r3.u32);
        Call(sub_82BCDAF8, resume);
      }
      fable2_ui_script_operand_limit(base, ctx.r10.u32, ctx.r11.u8);
    }
  }

  void ReserveParserOperands() const {
    EnterInline(112, true);
    const auto plan = fable2_ui_script_operand_plan(base, ctx.r3.u32, ctx.r4.u64, ctx.r5.u64, ctx.r6.u32);
    ctx.r11.u64 = plan.kind;
    ctx.r30.u64 = plan.slots;
    ctx.r31.u64 = plan.scope;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 13, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 14, ctx.xer);
    }
    if (ctx.cr6.eq) {
      ctx.xer.ca = ctx.r30.u32 > 0xfffffffeu;
      ctx.r30.u64 += 1;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      if (ctx.cr0.lt) ctx.r30.u64 = 0;
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r6.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82BE1DD0, 0x82BDE3D4);
      ctx.cr6.compare<int32_t>(ctx.r30.s32, 1, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r9.u64 = ctx.r30.u64 - 1;
        const auto reserve = fable2_ui_script_operand_reservation(base, ctx.r31.u32, ctx.r9.u64);
        ctx.r10.u64 = reserve.compiler;
        ctx.r11.u64 = reserve.proposed;
        ctx.r8.u64 = reserve.maximum;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r8.s32, ctx.xer);
        CheckOperandMaximum(0x82BDE414);
        ctx.r11.u64 = fable2_ui_script_advance_operands(base, ctx.r31.u32, ctx.r9.u64);
      }
    } else {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = ctx.r6.u64;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndDispatchAndProcess10_82BE2368, 0x82BDE35C);
      }
      ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      if (ctx.cr6.gt) {
        const auto reserve = fable2_ui_script_operand_reservation(base, ctx.r31.u32, ctx.r30.u64);
        ctx.r10.u64 = reserve.compiler;
        ctx.r4.u64 = reserve.current;
        ctx.r11.u64 = reserve.proposed;
        ctx.r9.u64 = reserve.maximum;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r9.s32, ctx.xer);
        CheckOperandMaximum(0x82BDE398);
        ctx.r5.u64 = ctx.r30.u64;
        ctx.r3.u64 = ctx.r31.u64;
        ctx.r11.u64 = fable2_ui_script_advance_operands(base, ctx.r31.u32, ctx.r30.u64);
        Call(sub_82BE17B0, 0x82BDE3B4);
      }
    }
    LeaveInline(112, true);
  }

  void InitializeParserChunk() const {
    Enter(__savegprlr_28, 0x82BCDD20, 128);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r3.u64;
    const auto allocation = fable2_ui_script_initialize_chunk(
        base, ctx.r31.u32, ctx.r29.u32, ctx.r5.u32, ctx.r6.u32);
    ctx.r30.u64 = allocation.global;
    ctx.r7.u64 = allocation.descriptor;
    ctx.r28.u64 = allocation.previous_size;
    ctx.r5.u64 = allocation.previous_size;
    ctx.r4.u64 = allocation.previous_bytes;
    ctx.r3.u64 = allocation.user_data;
    ctx.r11.u64 = allocation.allocator;
    ctx.r10.u64 = 46;
    ctx.r9.u64 = 287;
    ctx.r8.u64 = 0;
    ctx.r6.u64 = 32;
    ctx.ctr.u64 = ctx.r11.u64;
    ctx.lr = 0x82BCDD84;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r4.u64 = 4;
      ctx.r3.u64 = ctx.r29.u64;
      Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BCDD98);
    }

    const auto input = fable2_ui_script_publish_chunk_buffer(
        base, ctx.r31.u32, ctx.r30.u32, ctx.r28.u64, ctx.r3.u32);
    ctx.r9.u64 = input.usage;
    ctx.r10.u64 = 32;
    ctx.r8.u64 = input.bytes_descriptor;
    ctx.r7.u64 = input.size_descriptor;
    ctx.r6.u64 = input.stream;
    ctx.r11.u64 = input.count;
    ctx.r5.u64 = input.remaining;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 36);
      Call(ProcessAndQueryIndex_82BCD8A8, 0x82BCDDFC);
    } else {
      const auto next = fable2_ui_script_take_chunk_byte(base, ctx.r31.u32);
      ctx.r11.u64 = next.stream;
      ctx.r10.u64 = next.cursor;
      ctx.r9.u64 = next.next;
      ctx.r3.u64 = next.byte;
    }
    REX_STORE_U32(ctx.r31.u32, ctx.r3.u32);
    Leave(__restgprlr_28, 128);
  }

  void CompileNamedParserChunk() const {
    EnterInline(752, true);
    ctx.r31.u64 = ctx.r3.u64;
    REX_STORE_U32(ctx.r1.u32 + 120, ctx.r5.u32);
    ctx.r30.u64 = ctx.r4.u64;
    const uint32_t length = fable2_ui_measure_pool_string(base, ctx.r6.u32);
    ctx.r10.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    ctx.r11.u64 = length;
    ctx.r4.u64 = ctx.r6.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = length;
    Call(ComputeHash_8227BA30, 0x82BDEB64);
    ctx.r6.u64 = ctx.r3.u64;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndInitializeAndProcess3_82BCDD18, 0x82BDEB78);
    ctx.r4.u64 = ctx.r1.u64 + 144;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndStoreAndProcess3_82BDE750, 0x82BDEB84);
    ctx.r9.u64 = fable2_ui_script_set_chunk_kind(base, ctx.r1.u32 + 144);
    ctx.r10.u64 = 2;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndShiftFields_82BCF7D8, 0x82BDEB98);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndDispatchAndProcess7_82BE1720, 0x82BDEBA0);
    ctx.r4.u64 = 287;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndProcessAndProcess2_82BDDCC8, 0x82BDEBAC);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndComputeAndProcess10_82BDE878, 0x82BDEBB4);
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 144);
    LeaveInline(752, true);
  }

  void FinishNameRecord() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    const auto name = fable2_ui_script_name_record(base, ctx.r31.u64);
    ctx.r11.u64 = name.difference + ctx.r31.u64;
    ctx.r10.u64 = name.difference;
    ctx.xer.ca = ctx.r10.u32 > 11;
    ctx.r5.u64 = name.length;
    ctx.cr0.compare<int32_t>(ctx.r5.s32, 0, ctx.xer);
    if (ctx.cr0.eq) {
      ctx.r3.u64 = 0;
    } else {
      ctx.r30.u64 = name.start;
      ctx.r3.u64 = name.owner;
      ctx.r4.u64 = ctx.r30.u64;
      Call(InsertHashEntry_8219CDA8, 0x82BC75A8);
      ctx.r11.u64 = fable2_ui_script_finish_name_record(base, ctx.r31.u32, ctx.r30.u32);
      ctx.r3.u64 = 1;
    }
    LeaveInline(112, true);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)  \
  extern "C" REX_FUNC(symbol) {                   \
    if (fable2::functrace::enabled()) {            \
      __imp__##symbol(ctx, base);                  \
      return;                                     \
    }                                             \
    TableCall{{ctx, base}}.operation(__VA_ARGS__); \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiScriptTables.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
