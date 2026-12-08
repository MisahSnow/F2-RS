#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <array>
#include <bit>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiIndexedValues.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_21);
DECLARE_REX_FUNC(__restgprlr_21);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(StringInsert_82BA8850);
DECLARE_REX_FUNC(ProcessAndCompareAndProcess_82BA8AC8);
DECLARE_REX_FUNC(ProcessAndClearFields_82BA8800);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion2_82BA8F18);
DECLARE_REX_FUNC(ProcessIndexedRegion_82BA9068);
DECLARE_REX_FUNC(ProcessAndClearIndexedRegion_82BBF648);
DECLARE_REX_FUNC(sub_82BBDAE0);
DECLARE_REX_FUNC(sub_82BBDBA0);
DECLARE_REX_FUNC(MemSet_SdkRuntime_82CA3190);
DECLARE_REX_FUNC(MemCpy_SdkRuntime_82CA2C60);

DECLARE_REX_FUNC(ProcessAndProcessAndProcess52_82BB0D78);

DECLARE_REX_FUNC(MemMove_SdkRuntime_82CAA2E0);
DECLARE_REX_FUNC(ProcessAndIndexedRegion2_823F9A78);
DECLARE_REX_FUNC(sub_82BC4610);
DECLARE_REX_FUNC(sub_82BC3FB0);
DECLARE_REX_FUNC(__savegprlr_24);
DECLARE_REX_FUNC(__restgprlr_24);
DECLARE_REX_FUNC(ProcessAndIndexedRegion_82BC4328);
DECLARE_REX_FUNC(ProcessFloat_8229DE10);
DECLARE_REX_FUNC(ProcessAndGrowAndSerialize_823F99E8);
DECLARE_REX_FUNC(SerializeAndProcessIndexedRegion_82BC44F0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess51_82BACD98);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess48_82BAC658);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess47_82BAA458);
DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_19);
DECLARE_REX_FUNC(__restgprlr_19);
DECLARE_REX_FUNC(ProcessAndEraseAndProcess_82BAA3D0);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess86_82BC4880);
DECLARE_REX_FUNC(__savegprlr_20);
DECLARE_REX_FUNC(__restgprlr_20);
DECLARE_REX_FUNC(FloatToIntProcess_82284810);

DECLARE_REX_FUNC(ProcessAndProcessAndProcess85_82BC4760);

DECLARE_REX_FUNC(ProcessObject_82BAD8A8);

DECLARE_REX_FUNC(ProcessAndProcessAndProcess87_82BC4978);

namespace {

constexpr int64_t kDiagnosticPage = -2093940736;
constexpr int64_t kDiagnosticStrings = -2112880640;
constexpr int64_t kTextPage = -2113929216;
constexpr int64_t kDefaultsPage = -2113273856;
constexpr int64_t kCollectionFormat = -2113208320;
constexpr uint32_t kSearchFrame = 384;
constexpr int64_t kNumberSelector = kDiagnosticStrings + 368;
constexpr uint32_t kTableLoadFrame = 4336;
constexpr int64_t kWidgetReader = kDiagnosticStrings - 5636;

enum class IndexedRecordStage : uint8_t { Negative, OutOfRange, Slot };

struct IndexedRecord {
  uint32_t row, pointers, offset_or_count;
  IndexedRecordStage stage;
};

struct IndexedCell {
  uint64_t index3;
  uint32_t record_offset, record, offset, cells;
};

struct WidgetTableAppend { uint32_t storage, offset, inserted_count; };
struct WidgetTableDimensions { int64_t entries; uint32_t rows, columns; };
struct WidgetColumnTypes {
  uint64_t offset, iterator, last_descriptor;
  int32_t count;
  uint8_t last_byte;
};
struct WidgetTableCellRead {
  uint64_t descriptor, value;
  int64_t row_offset;
  uint32_t columns, kind;
};
struct WidgetTableSlot { uint32_t values, offset; };

enum class SearchRoute : uint8_t { MissingTable, MissingCell, WrongType, Ready };

struct SearchColumn {
  uint64_t cursor;
  uint32_t table, table_offset, cell_type;
  int32_t rows;
  uint32_t stride;
  SearchRoute route;
};

struct NumericSearch {
  uint64_t cursor;
  double zero, value, difference, negated_difference, selector, distance;
  int32_t row;
  uint32_t flags, negative_offset, unordered_offset;
};

struct LabelSearch {
  uint64_t cursor, query, candidate;
  int64_t difference;
  int32_t row;
  uint8_t last_byte;
};

enum class IndexedValueKind : uint8_t { NegativeRow, RowOutOfRange, TypeMismatch, Found };

struct IndexedValue {
  uint64_t column_index;
  uint32_t offset, base_or_type, record, count;
  IndexedValueKind kind;
};

struct IndexedChild { uint64_t last; uint32_t storage, offset, child; };
struct IndexedChildSlot { uint32_t storage, child; };
struct IndexedCollectionBacking { uint32_t storage, capacity; };
struct StringCapacity { uint16_t available; bool needs_growth; };

struct IndexedRecordWalk { uint64_t record, remaining, stride; bool moved; };
struct IndexedWidgetGroupLabels { std::array<int64_t, 4> labels; };
struct WidgetVirtualMethod { uint32_t table, method; };
struct IndexedWidgetRowRelease { uint64_t extended_entries; uint32_t capacity, storage, capacity_bytes; };
struct IndexedWidgetFragment { uint64_t next; uint16_t flags, active; uint8_t counted; bool zero_flag; };
struct IndexedWidgetPackedAttribute { uint32_t packed, field, shifted, type; };
struct IndexedWidgetAttributeAppend { uint64_t next; uint32_t previous, slot; uint16_t flags; };
struct IndexedWidgetFlagAppend { uint64_t next; uint32_t previous; uint16_t packed; uint8_t first, second; };
struct IndexedWidgetRecordIndex { uint32_t index, storage, offset; uint8_t kind; };
struct IndexedWidgetRecordMapping { uint32_t storage, offset, value; };
struct IndexedWidgetCloneRequest {
  uint64_t payload;
  uint32_t initial_bytes, source_base, sizes, bytes, source;
};
struct IndexedWidgetCloneLink { uint32_t base, value; };
struct IndexedWidgetCloneParent { uint32_t child, compared, sibling; };
struct IndexedWidgetNameAppend { uint64_t record, next; uint32_t count, offset; };
struct IndexedWidgetNameComparison { uint64_t cursor, difference; uint8_t right; };
struct IndexedWidgetReferenceSpan { uint64_t end; uint32_t storage, bytes; };
struct IndexedWidgetRemovalRange { uint64_t remaining, start; uint32_t bytes; };
struct IndexedBufferState { uint32_t storage, capacity, count; };
struct IndexedGrowth {
  double scale, capacity_float, scaled_capacity;
  uint64_t reservation;
  int64_t truncated_capacity;
};
struct IndexedBufferAppend {
  uint64_t address;
  uint32_t count, storage, offset, previous_offset;
};

struct IndexedHashSearch {
  uint64_t cursor;
  uint32_t count, index, element, hash;
  bool found;
};

struct IndexedLabel { uint32_t holder, bytes; };

extern "C" {
IndexedRecord fable2_ui_indexed_record(uint8_t*, uint32_t, int32_t);
IndexedCell fable2_ui_indexed_cell(uint8_t*, uint32_t, uint32_t, uint64_t);
double fable2_ui_initialize_widget_table(uint8_t*, uint32_t);
void fable2_ui_initialize_widget_table_values(uint8_t*, uint32_t, double);
WidgetTableAppend fable2_ui_append_widget_table(uint8_t*, uint32_t, uint32_t);
WidgetTableDimensions fable2_ui_widget_table_dimensions(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_initialize_widget_table_reader(uint8_t*, uint32_t, uint32_t);
uint8_t fable2_ui_widget_table_reader_mode(uint8_t*, uint32_t);
void fable2_ui_set_widget_table_hash(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_store_widget_column_field(uint8_t*, uint32_t, uint64_t, uint32_t, uint32_t);
WidgetColumnTypes fable2_ui_apply_widget_column_types(uint8_t*, uint32_t, uint32_t);
WidgetTableCellRead fable2_ui_widget_table_cell_read(uint8_t*, uint32_t, int32_t, uint64_t, uint64_t);
WidgetTableSlot fable2_ui_widget_table_slot(uint8_t*, uint32_t, uint32_t);
WidgetTableSlot fable2_ui_store_widget_table_label(uint8_t*, uint32_t, uint32_t, uint32_t);
SearchColumn fable2_ui_indexed_search_column(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
NumericSearch fable2_ui_find_indexed_number(uint8_t*, const SearchColumn&, double, double,
                                         uint32_t, uint32_t, uint32_t);
LabelSearch fable2_ui_find_indexed_label(uint8_t*, const SearchColumn&, uint64_t, uint64_t);
IndexedValue fable2_ui_indexed_value(uint8_t*, uint32_t, uint32_t, uint32_t, uint64_t, int32_t, int32_t);
double fable2_ui_expand_float(uint32_t);
double fable2_ui_initialize_indexed_widget_view(uint8_t*, uint32_t, uint32_t, uint32_t);
double fable2_ui_initialize_indexed_widget_matrix(uint8_t*, uint32_t);
IndexedWidgetGroupLabels fable2_ui_initialize_indexed_widget_group_labels(uint8_t*, uint32_t);
WidgetVirtualMethod fable2_ui_widget_virtual_method(uint8_t*, uint32_t, uint32_t);
IndexedWidgetRowRelease fable2_ui_begin_indexed_widget_row_release(uint8_t*, uint32_t);
void fable2_ui_finish_indexed_widget_row_release(uint8_t*, uint32_t);
IndexedWidgetFragment fable2_ui_append_indexed_widget_fragment(uint8_t*, uint32_t, uint32_t, uint32_t);
IndexedWidgetPackedAttribute fable2_ui_decode_indexed_widget_attribute(uint32_t);
IndexedWidgetAttributeAppend fable2_ui_append_indexed_widget_attribute(uint8_t*, uint32_t, uint32_t, uint32_t);
IndexedWidgetFlagAppend fable2_ui_append_indexed_widget_flag(uint8_t*, uint32_t, uint32_t);
IndexedWidgetRecordIndex fable2_ui_index_widget_record(uint8_t*, uint32_t, uint32_t);
IndexedWidgetRecordMapping fable2_ui_bind_indexed_widget_record(uint8_t*, uint32_t, uint32_t, uint32_t);
IndexedWidgetRecordMapping fable2_ui_remap_indexed_widget_record(uint8_t*, uint32_t, uint32_t, uint32_t);
uint8_t fable2_ui_indexed_widget_record_kind(uint8_t*, uint32_t);
IndexedWidgetCloneRequest fable2_ui_prepare_indexed_widget_clone(uint8_t*, uint64_t, uint32_t, uint32_t, uint32_t);
void fable2_ui_track_indexed_widget_clones(uint8_t*, uint32_t, uint32_t, uint32_t);
IndexedWidgetCloneLink fable2_ui_relink_indexed_widget_clone(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
IndexedWidgetCloneParent fable2_ui_insert_indexed_widget_clone(uint8_t*, uint32_t, uint32_t, uint32_t);
IndexedWidgetNameAppend fable2_ui_append_indexed_widget_name(uint8_t*, uint32_t, uint32_t);
IndexedWidgetNameComparison fable2_ui_compare_indexed_widget_name(uint8_t*, uint32_t, uint64_t);
IndexedWidgetReferenceSpan fable2_ui_indexed_widget_reference_span(uint8_t*, uint32_t);
IndexedWidgetRemovalRange fable2_ui_indexed_widget_removal_range(uint8_t*, uint32_t, uint64_t, uint64_t);
uint64_t fable2_ui_decrement_indexed_widget_references(uint8_t*, uint32_t);
void fable2_ui_start_indexed_collection_owner(uint8_t*, uint32_t, uint32_t);
void fable2_ui_init_indexed_collection_owner_header(uint8_t*, uint32_t, uint32_t);
void fable2_ui_init_indexed_owner_buffer(uint8_t*, uint32_t);
double fable2_ui_init_indexed_owner_primary_section(uint8_t*, uint32_t, uint32_t);
void fable2_ui_init_indexed_owner_member(uint8_t*, uint32_t, double);
void fable2_ui_init_indexed_owner_members(uint8_t*, uint32_t, double);
uint32_t fable2_ui_finish_indexed_collection_owner(uint8_t*, uint32_t);
uint32_t fable2_ui_indexed_word(uint8_t*, uint32_t, uint32_t);
IndexedLabel fable2_ui_indexed_label(uint8_t*, uint32_t);
double fable2_ui_indexed_scalar(uint8_t*, uint32_t);
void fable2_ui_set_indexed_scalar(uint8_t*, uint32_t, double);
uint64_t fable2_ui_indexed_diagnostic_template(int32_t);
void fable2_ui_init_pool_string(uint8_t*, uint32_t, bool);
uint64_t fable2_ui_write_indexed_header(uint8_t*, uint64_t, uint32_t, bool);
double fable2_ui_start_indexed_table(uint8_t*, uint32_t);
void fable2_ui_set_indexed_table_owner(uint8_t*, uint32_t, uint32_t);
double fable2_ui_init_indexed_collection(uint8_t*, uint32_t);
double fable2_ui_start_indexed_collections(uint8_t*, uint32_t, uint32_t, uint32_t);
void fable2_ui_reset_indexed_collection(uint8_t*, uint32_t, double);
void fable2_ui_invalidate_indexed_selection(uint8_t*, uint32_t);
IndexedRecordWalk fable2_ui_walk_indexed_records(uint8_t*, uint32_t, uint64_t);
IndexedBufferState fable2_ui_indexed_buffer_state(uint8_t*, uint32_t);
IndexedHashSearch fable2_ui_find_indexed_hash(uint8_t*, uint32_t, uint32_t, bool);
uint32_t fable2_ui_prepare_named_index(uint8_t*, uint32_t, uint32_t, uint32_t);
IndexedGrowth fable2_ui_indexed_growth(uint8_t*, uint32_t, int32_t);
void fable2_ui_set_indexed_backing(uint8_t*, uint32_t, uint32_t, uint32_t);
IndexedBufferAppend fable2_ui_append_indexed_value(uint8_t*, uint32_t, uint32_t);
IndexedChild fable2_ui_pop_indexed_child(uint8_t*, uint32_t);
IndexedChildSlot fable2_ui_read_indexed_child(uint8_t*, uint32_t, uint32_t, uint32_t);
IndexedCollectionBacking fable2_ui_begin_indexed_collection_release(uint8_t*, uint32_t);
void fable2_ui_finish_indexed_collection_release(uint8_t*, uint32_t);
StringCapacity fable2_ui_pool_string_capacity(uint8_t*, uint32_t, int32_t);
void fable2_ui_clear_pool_string(uint8_t*, uint32_t);
}

struct IndexedCall : fable2::ui::GuestFrame {
  void SaveLink(uint32_t bytes) const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    Frame(bytes);
  }

  void RestoreLink(uint32_t bytes) const {
    ctx.r1.u64 += bytes;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
  }

  void ReadField(PPCFunc* lookup, uint32_t resume, uint32_t offset) const {
    SaveLink(96);
    Call(lookup, resume);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    ctx.r3.u64 = ctx.cr6.eq ? 0 : fable2_ui_indexed_word(base, ctx.r3.u32, offset);
    RestoreLink(96);
  }

  void ReadLabel(PPCFunc* lookup, uint32_t resume, bool typed) const {
    SaveLink(96);
    if (typed) {
      ctx.r7.u64 = 1;
    }
    Call(lookup, resume);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto label = fable2_ui_indexed_label(base, ctx.r3.u32);
      ctx.r11.u64 = label.holder;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = label.bytes;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (ctx.cr6.eq) {
          ctx.r11.s64 = kTextPage + 3224;
        }
      }
      ctx.r3.u64 = ctx.r11.u64;
    } else {
      ctx.r3.u64 = 0;
    }
    RestoreLink(96);
  }

  void ReadScalar() const {
    SaveLink(96);
    ctx.r7.u64 = 0;
    Call(sub_82BBD9A0, 0x82BBD6DC);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    uint32_t address = ctx.r3.u32;
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kDefaultsPage;
      address = ctx.r11.u32 - 27468;
    }
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = fable2_ui_indexed_scalar(base, address);
    RestoreLink(96);
  }

  void WriteScalar() const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.f31.u64);
    Frame(96);
    ctx.r7.u64 = 0;
    ctx.f31.u64 = ctx.f1.u64;
    Call(sub_82BBD9A0, 0x82BBD794);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.fpscr.disableFlushMode();
      fable2_ui_set_indexed_scalar(base, ctx.r3.u32, ctx.f31.f64);
    }
    RestoreLink(96);
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void WriteLabel() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r7.u64;
    ctx.r7.u64 = 1;
    Call(sub_82BBD9A0, 0x82BBD7D8);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 0);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        AssignLabel();
      }
    }
    LeaveInline(112, true);
  }

  void AssignLabel() const {
    ctx.r11.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    fable2_ui_init_pool_string(base, ctx.r1.u32 + 80, false);
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(StringInsert_82BA8850, 0x82BBD818);
    }
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 0);
    Call(ProcessAndCompareAndProcess_82BA8AC8, 0x82BBD824);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndClearFields_82BA8800, 0x82BBD82C);
  }

  void ReadRecord() const {
    SaveLink(352);
    ctx.r7.u64 = ctx.r4.u64;
    const auto record = fable2_ui_indexed_record(base, ctx.r3.u32, ctx.r7.s32);
    switch (record.stage) {
      case IndexedRecordStage::Negative:
        ctx.cr6.compare<int32_t>(ctx.r7.s32, 0, ctx.xer);
        break;
      case IndexedRecordStage::OutOfRange:
        ctx.cr6.compare<int32_t>(ctx.r7.s32, static_cast<int32_t>(record.offset_or_count), ctx.xer);
        break;
      case IndexedRecordStage::Slot:
        ctx.cr6.compare<uint32_t>(record.row, 0, ctx.xer);
        break;
    }
    if (record.row != 0) {
      ctx.r10.u64 = record.pointers;
      ctx.r11.u64 = record.offset_or_count;
      ctx.r9.u64 = record.row;
      ctx.r3.u64 = record.row;
    } else {
      ReportIndex(-7352, 0, 0x82BBD8C0, 0x82BBD8D8);
      ctx.r3.u64 = 0;
    }
    RestoreLink(352);
  }

  void ReadCell() const {
    Enter(__savegprlr_29, 0x82BBD8F8, 368);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r5.u64;
    Call(sub_82BBD848, 0x82BBD90C);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
      if (!ctx.cr6.lt) {
        ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r3.u32, 56);
        ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r11.s32, ctx.xer);
      }
      if (ctx.r31.s32 < 0 || !ctx.cr6.lt) {
        ctx.r7.u64 = ctx.r30.u64;
        ReportIndex(-7332, ctx.r31.u64, 0x82BBD960, 0x82BBD978);
      }
      const auto cell = fable2_ui_indexed_cell(base, ctx.r29.u32, ctx.r30.u32, ctx.r31.u64);
      ctx.r9.u64 = cell.record_offset;
      ctx.r8.u64 = cell.index3;
      ctx.r7.u64 = cell.record;
      ctx.r11.u64 = cell.offset;
      ctx.r10.u64 = cell.cells;
      ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
    }
    Leave(__restgprlr_29, 368);
  }

  SearchColumn StartColumnSearch(uint32_t owner, uint32_t type, uint32_t format,
                                 uint32_t report) const {
    const auto column = fable2_ui_indexed_search_column(base, owner, ctx.r31.u32, ctx.r30.u32,
                                                        ctx.r3.u32, type);
    ctx.r11.u64 = column.table;
    ctx.r10.u64 = column.table_offset;
    switch (column.route) {
      case SearchRoute::MissingTable:
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        break;
      case SearchRoute::MissingCell:
        ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
        break;
      case SearchRoute::WrongType:
        ctx.r11.s64 = type == 0 ? -2112946176 : kDiagnosticStrings;
        ctx.r10.u64 = fable2_ui_indexed_diagnostic_template(type);
        ctx.cr6.compare<int32_t>(static_cast<int32_t>(column.cell_type), type, ctx.xer);
        ctx.r6.s64 = kDiagnosticStrings - 7368;
        ctx.r5.s64 = kDiagnosticStrings - 7280;
        ctx.r9.u64 = 0;
        ctx.r8.u64 = ctx.r30.u64;
        ctx.r7.u64 = ctx.r31.u64;
        FormatDiagnostic(format);
        ctx.r7.s64 = kDiagnosticPage;
        ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 19068);
        DispatchDiagnostic(ctx.r6.u32, report);
        break;
      case SearchRoute::Ready:
        ctx.r10.u64 = column.cell_type;
        ctx.cr6.compare<int32_t>(column.rows, 0, ctx.xer);
        break;
    }
    return column;
  }

  void FindNumber() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_29, 0x82BBD350);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 48, ctx.f30.u64);
    REX_STORE_U64(ctx.r1.u32 - 40, ctx.f31.u64);
    Frame(kSearchFrame);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.f31.u64 = ctx.f1.u64;
    ctx.f30.u64 = ctx.f2.u64;
    Call(sub_82BBD8F0, 0x82BBD374);
    const auto column = StartColumnSearch(ctx.r29.u32, 0, 0x82BBD3CC, 0x82BBD3E4);
    ctx.r3.s64 = -1;
    if (column.route == SearchRoute::Ready) {
      ctx.r8.u64 = static_cast<uint32_t>(column.rows);
      if (column.rows > 0) {
        ApplyNumberSearch(column);
      }
    }
    ctx.r1.u64 += kSearchFrame;
    ctx.fpscr.disableFlushMode();
    ctx.f30.u64 = REX_LOAD_U64(ctx.r1.u32 - 48);
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 40);
    __restgprlr_29(ctx, base);
  }

  void ApplyNumberSearch(const SearchColumn& column) const {
    const uint32_t flags = (ctx.cr0.raw() << 28) | (ctx.cr1.raw() << 24) | (ctx.cr2.raw() << 20) |
                           (ctx.cr3.raw() << 16) | (ctx.cr4.raw() << 12) | (ctx.cr5.raw() << 8) |
                           ctx.cr7.raw();
    ctx.fpscr.disableFlushMode();
    const auto match = fable2_ui_find_indexed_number(
        base, column, ctx.f31.f64, ctx.f30.f64, flags,
        static_cast<uint32_t>(kDefaultsPage - 27468), static_cast<uint32_t>(kNumberSelector));
    ctx.r3.s64 = match.row;
    ctx.r4.u64 = match.negative_offset | match.unordered_offset;
    ctx.r5.u64 = match.unordered_offset;
    ctx.r6.u64 = match.negative_offset;
    ctx.r7.u64 = match.flags;
    ctx.r9.u64 = column.stride;
    ctx.r10.s64 = kNumberSelector;
    ctx.r11.u64 = match.cursor;
    ctx.f0.f64 = match.zero;
    ctx.f9.f64 = match.distance;
    ctx.f10.f64 = match.selector;
    ctx.f11.f64 = match.negated_difference;
    ctx.f12.f64 = match.difference;
    ctx.f13.f64 = match.value;
    if (match.row >= 0) {
      ctx.cr6.compare(match.distance, ctx.f30.f64);
    } else {
      ctx.cr6.compare<int32_t>(column.rows, column.rows, ctx.xer);
    }
  }

  void FindLabel() const {
    Enter(__savegprlr_28, 0x82BBD488, kSearchFrame);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r5.u64;
    ctx.r29.u64 = ctx.r6.u64;
    Call(sub_82BBD8F0, 0x82BBD4A0);
    const auto column = StartColumnSearch(ctx.r28.u32, 1, 0x82BBD4F8, 0x82BBD510);
    ctx.r3.s64 = -1;
    if (column.route == SearchRoute::Ready) {
      ctx.r6.u64 = static_cast<uint32_t>(column.rows);
      if (column.rows > 0) {
        const auto match = fable2_ui_find_indexed_label(base, column, ctx.r29.u64, kTextPage + 3224);
        ctx.r3.s64 = match.row;
        ctx.r4.u64 = match.last_byte;
        ctx.r5.s64 = kTextPage + 3224;
        ctx.r7.u64 = column.stride;
        ctx.r8.u64 = match.cursor;
        ctx.r9.s64 = match.difference;
        ctx.r10.u64 = match.candidate;
        ctx.r11.u64 = match.query;
        ctx.cr6.compare<int32_t>(0, 0, ctx.xer);
      }
    }
    Leave(__restgprlr_28, kSearchFrame);
  }

  void ReportIndex(int32_t message, uint64_t inner, uint32_t format, uint32_t report) const {
    ctx.r11.s64 = -2112946176;
    ctx.r10.u64 = fable2_ui_indexed_diagnostic_template(0);
    ctx.r6.s64 = kDiagnosticStrings + message;
    ctx.r5.s64 = kDiagnosticStrings - 7280;
    ctx.r9.u64 = 0;
    ctx.r8.u64 = inner;
    FormatDiagnostic(format);
    ctx.r7.s64 = kDiagnosticPage;
    ctx.r6.u64 = REX_LOAD_U32(ctx.r7.u32 + 19068);
    DispatchDiagnostic(ctx.r6.u32, report);
  }

  void ReadValue() const {
    Enter(__savegprlr_27, 0x82BBD9A8, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r30.u64 = ctx.r6.u64;
    ctx.r27.u64 = ctx.r7.u64;
    Call(sub_82BBD8F0, 0x82BBD9C4);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto value = fable2_ui_indexed_value(base, ctx.r31.u32, ctx.r29.u32, ctx.r3.u32,
                                                 ctx.r28.u64, ctx.r30.s32, ctx.r27.s32);
      FinishValue(value);
    }
    Leave(__restgprlr_27, 128);
  }

  void FinishValue(const IndexedValue& value) const {
    switch (value.kind) {
      case IndexedValueKind::NegativeRow:
        ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
        break;
      case IndexedValueKind::RowOutOfRange:
        ctx.r9.u64 = value.record;
        ctx.r8.u64 = value.count;
        ctx.r10.u64 = value.base_or_type;
        ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r8.s32, ctx.xer);
        break;
      case IndexedValueKind::TypeMismatch:
        ctx.r9.u64 = value.record;
        ctx.r8.u64 = value.count;
        ctx.r10.u64 = value.base_or_type;
        ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r27.s32, ctx.xer);
        break;
      case IndexedValueKind::Found:
        ctx.r7.u64 = value.column_index;
        ctx.r8.u64 = value.count;
        ctx.r9.u64 = value.record;
        ctx.r10.u64 = value.base_or_type;
        ctx.r11.u64 = value.offset;
        ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r27.s32, ctx.xer);
        ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
        return;
    }
    ctx.r11.s64 = kDiagnosticStrings;
    ctx.r4.s64 = kDiagnosticStrings + (value.kind == IndexedValueKind::TypeMismatch ? -7368 : -7308);
    ctx.r8.u64 = ctx.r27.u64;
    ctx.r7.u64 = ctx.r30.u64;
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BBDA60, 0x82BBDA54);
  }

  void ReportValue() const {
    SaveLink(352);
    ctx.r11.u64 = ctx.r5.u64;
    ctx.r9.u64 = ctx.r7.u64;
    ctx.cr6.compare<int32_t>(ctx.r8.s32, 1, ctx.xer);
    ctx.r10.u64 = fable2_ui_indexed_diagnostic_template(ctx.r8.s32);
    ctx.r8.u64 = ctx.r6.u64;
    ctx.r6.u64 = ctx.r4.u64;
    ctx.r5.s64 = kDiagnosticStrings - 7280;
    ctx.r7.u64 = ctx.r11.u64;
    FormatDiagnostic(0x82BBDAB0);
    ctx.r6.s64 = kDiagnosticPage;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r6.u32 + 19068);
    DispatchDiagnostic(ctx.r5.u32, 0x82BBDAC8);
    ctx.r3.u64 = 0;
    RestoreLink(352);
  }

  void CreateIndexedView() const {
    constexpr int64_t files = kDiagnosticStrings;
    Enter(__savegprlr_28, 0x82BBDC98, 128);
    ctx.r11.s64 = files;
    ctx.r10.s64 = files;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.s64 = files - 7128;
    ctx.r28.s64 = files - 7012;
    AllocateIndexedStorage(1796, 55, ctx.r28.u64, ctx.r29.u64, 0x82BBDCB8, 0x82BBDCCC);
    if (SetViewAllocation(1796)) {
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r4.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess79_82BC3248, 0x82BBDCF8);
    }
    Leave(__restgprlr_28, 128);
  }

  void CreateIndexedRows() const {
    constexpr int64_t files = kDiagnosticStrings;
    Enter(__savegprlr_29, 0x82BBDDF0, 112);
    ctx.r11.s64 = files;
    ctx.r10.s64 = files;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.s64 = files - 7128;
    ctx.r29.s64 = files - 6976;
    AllocateIndexedStorage(136, 77, ctx.r29.u64, ctx.r30.u64, 0x82BBDE0C, 0x82BBDE20);
    if (SetViewAllocation(136)) {
      ctx.r4.u64 = ctx.r31.u64;
      Call(ProcessAndProcessAndProcess52_82BB0D78, 0x82BBDE48);
    }
    Leave(__restgprlr_29, 112);
  }

  bool SetViewAllocation(uint32_t bytes) const {
    ctx.r9.u64 = ctx.r3.u64;
    ctx.r8.u64 = 0x13370000;
    ctx.r7.u64 = bytes;
    ctx.r6.u64 = ctx.r8.u64 | 0xf1d0;
    ctx.xer.ca = ctx.r9.u32 > UINT32_MAX - 16;
    ctx.r3.u64 = fable2_ui_write_indexed_header(base, ctx.r9.u64, bytes, false);
    ctx.cr0.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (ctx.cr0.eq) {
      ctx.r3.u64 = 0;
    }
    return !ctx.cr0.eq;
  }

  void AllocateIndexedStorage(uint32_t bytes, uint32_t line, uint64_t file, uint64_t source,
                              uint32_t pool, uint32_t allocated) const {
    Call(GetSingleton_82BA8718, pool);
    ctx.r4.u64 = bytes;
    ctx.r5.u64 = file;
    ctx.r6.u64 = source;
    ctx.r7.u64 = line;
    Call(ProcessIndexedRegion2_82BA8F18, allocated);
  }

  void CreateIndexedTable() const {
    constexpr int64_t files = kDiagnosticStrings;
    Enter(__savegprlr_29, 0x82BBDD18, 112);
    ctx.r11.s64 = files;
    ctx.r10.s64 = files;
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r31.s64 = files - 7128;
    ctx.r30.s64 = files - 6996;
    AllocateIndexedStorage(288, 66, ctx.r30.u64, ctx.r31.u64, 0x82BBDD34, 0x82BBDD48);
    ctx.r9.u64 = 0x13370000;
    ctx.r8.u64 = 288;
    ctx.r7.u64 = ctx.r9.u64 | 0xf1d0;
    ctx.xer.ca = ctx.r3.u32 > UINT32_MAX - 16;
    ctx.r31.u64 = fable2_ui_write_indexed_header(base, ctx.r3.u64, 288, true);
    ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    if (ctx.cr0.eq) {
      ctx.r3.u64 = 0;
    } else {
      InitializeIndexedTable();
    }
    Leave(__restgprlr_29, 112);
  }

  void InitializeIndexedTable() const {
    ctx.r10.s64 = kDefaultsPage;
    ctx.r9.s64 = kTextPage + 9540;
    ctx.r11.u64 = 0;
    ctx.r8.s64 = kDiagnosticStrings;
    ctx.r7.s64 = kCollectionFormat;
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_start_indexed_table(base, ctx.r31.u32);
    ctx.r30.u64 = ctx.r31.u64 + 4;
    FormatCollection(ctx.r30.u64, ctx.r8.u64 - 5544, ctx.r7.u64 - 6332, 0x82BBDDAC);
    ResizeIndexedCollection(ctx.r30.u64, 0, 0x82BBDDBC);
    ctx.r5.u64 = 216;
    ctx.r4.u64 = 0;
    fable2_ui_set_indexed_table_owner(base, ctx.r31.u32, ctx.r29.u32);
    ctx.r3.u64 = ctx.r31.u64 + 56;
    Call(MemSet_SdkRuntime_82CA3190, 0x82BBDDD0);
    ctx.r3.u64 = ctx.r31.u64;
  }

  void InitializeCollectionOwner() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_27, 0x82BA92E8);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 56, ctx.f31.u64);
    Frame(144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTextPage;
    ctx.r30.u64 = 0;
    ctx.r10.u64 = ctx.r11.u64 + 28008;
    ctx.r29.u64 = ctx.r5.u64;
    fable2_ui_start_indexed_collection_owner(base, ctx.r31.u32, ctx.r10.u32);
    ctx.r3.u64 = ctx.r31.u64 + 4;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      Call(StringInsert_82BA8850, 0x82BA9328);
    }

    fable2_ui_init_indexed_collection_owner_header(base, ctx.r31.u32, ctx.r29.u32);
    ctx.r3.u64 = ctx.r31.u64 + 36;
    Call(ProcessAndProcessAndProcess51_82BACD98, 0x82BA934C);
    fable2_ui_init_indexed_owner_buffer(base, ctx.r31.u32);
    ctx.r11.s64 = kCollectionFormat;
    ctx.r10.s64 = kDiagnosticStrings;
    ctx.r27.u64 = ctx.r11.u64 - 6332;
    ctx.r29.u64 = ctx.r31.u64 + 324;
    FormatCollection(ctx.r29.u64, ctx.r10.u64 - 15396, ctx.r27.u64, 0x82BA9388);
    ctx.r9.s64 = kDiagnosticStrings;
    ctx.r28.u64 = ctx.r9.u64 - 15120;
    Call(GetSingleton_82BA8718, 0x82BA9394);
    ctx.r4.u64 = 10240;
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r6.u64 = ctx.r28.u64;
    ctx.r7.u64 = 111;
    Call(ProcessIndexedRegion2_82BA8F18, 0x82BA93A8);

    ctx.r28.s64 = kDefaultsPage;
    ctx.r8.u64 = 512;
    ctx.r7.u64 = ctx.r28.u64 - 27468;
    ctx.r29.u64 = ctx.r31.u64 + 380;
    ctx.r6.s64 = kDiagnosticStrings;
    ctx.fpscr.disableFlushMode();
    ctx.f31.f64 = fable2_ui_init_indexed_owner_primary_section(base, ctx.r31.u32, ctx.r3.u32);
    FormatCollection(ctx.r29.u64, ctx.r6.u64 - 13164, ctx.r27.u64, 0x82BA93EC);
    ResizeIndexedCollection(ctx.r29.u64, 0, 0x82BA93FC);
    ctx.r5.s64 = kDiagnosticStrings;
    ctx.r4.u64 = 0;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r28.u32 - 27468));
    ctx.r6.u64 = ctx.r5.u64 - 13144;
    ctx.r3.u64 = ctx.r29.u64 + 48;
    Call(ProcessAndProcessAndProcess48_82BAC658, 0x82BA9414);

    ctx.r29.u64 = ctx.r31.u64 + 492;
    ctx.r28.u64 = ctx.r29.u64 + 24;
    ctx.r11.s64 = kDiagnosticStrings;
    ctx.fpscr.disableFlushMode();
    fable2_ui_init_indexed_owner_member(base, ctx.r31.u32, ctx.f31.f64);
    FormatCollection(ctx.r28.u64, ctx.r11.u64 - 11896, ctx.r27.u64, 0x82BA9468);
    ResizeIndexedCollection(ctx.r28.u64, 0, 0x82BA9478);

    ctx.r10.s64 = kDiagnosticStrings - 12344;
    ctx.r9.s64 = kTextPage;
    ctx.r8.s64 = kDiagnosticStrings - 12184;
    ctx.r7.s64 = kDiagnosticStrings;
    ctx.r6.s64 = kDiagnosticStrings - 12040;
    ctx.r11.s64 = kDiagnosticStrings;
    ctx.r29.u64 = ctx.r31.u64 + 784;
    ctx.fpscr.disableFlushMode();
    fable2_ui_init_indexed_owner_members(base, ctx.r31.u32, ctx.f31.f64);
    FormatCollection(ctx.r29.u64, ctx.r11.u64 - 13616, ctx.r27.u64, 0x82BA95CC);
    ResizeIndexedCollection(ctx.r29.u64, 0, 0x82BA95DC);

    ctx.r10.s64 = kDiagnosticStrings;
    ctx.r9.u64 = 3;
    ctx.r8.u64 = ctx.r10.u64 - 13172;
    ctx.r7.u64 = 53;
    ctx.r6.s64 = -1;
    ctx.r11.u64 = ctx.r31.u64 + 852;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.u64 = fable2_ui_finish_indexed_collection_owner(base, ctx.r31.u32);
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 + 88);
    Leave(__restgprlr_27, 144);
  }

  void InitializeCollections() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_27, 0x82BBDE68);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 56, ctx.f31.u64);
    Frame(144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kDefaultsPage;
    ctx.r30.u64 = 0;
    ctx.r10.s64 = kCollectionFormat;
    ctx.r9.s64 = kCollectionFormat;
    ctx.r28.s64 = kCollectionFormat - 6344;
    ctx.f31.f64 = fable2_ui_start_indexed_collections(base, ctx.r31.u32, ctx.r4.u32, ctx.r5.u32);
    ctx.r27.s64 = kCollectionFormat - 6332;
    ctx.r29.u64 = ctx.r31.u64 + 8;
    FormatCollection(ctx.r29.u64, ctx.r28.u64, ctx.r27.u64, 0x82BBDEC0);
    ResizeIndexedCollection(ctx.r29.u64, 0, 0x82BBDED0);
    ctx.fpscr.disableFlushMode();
    ctx.r29.u64 = ctx.r31.u64 + 56;
    fable2_ui_reset_indexed_collection(base, ctx.r29.u32, ctx.f31.f64);
    FormatCollection(ctx.r29.u64, ctx.r28.u64, ctx.r27.u64, 0x82BBDEF8);
    ResizeIndexedCollection(ctx.r29.u64, 0, 0x82BBDF08);
    ctx.r3.u64 = ctx.r31.u64 + 104;
    ctx.r6.u64 = 0;
    ctx.fpscr.disableFlushMode();
    ctx.f1.u64 = ctx.f31.u64;
    ctx.r4.u64 = 0;
    Call(ProcessAndSerializeAndProcess3_82BAE2E8, 0x82BBDF1C);
    ctx.r8.s64 = -1;
    ctx.r3.u64 = ctx.r31.u64;
    fable2_ui_invalidate_indexed_selection(base, ctx.r31.u32);
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 + 144 - 56);
    Leave(__restgprlr_27, 144);
  }

  void InitializeCollection() const {
    EnterInline(112, true);
    ctx.r10.s64 = kDefaultsPage;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = 0;
    ctx.r9.s64 = kCollectionFormat;
    ctx.r8.s64 = kCollectionFormat;
    ctx.fpscr.disableFlushMode();
    ctx.r30.u64 = ctx.r4.u64;
    ctx.f0.f64 = fable2_ui_init_indexed_collection(base, ctx.r31.u32);
    FormatCollection(ctx.r31.u64, ctx.r9.u64 - 6344, ctx.r8.u64 - 6332, 0x82BAE338);
    ResizeIndexedCollection(ctx.r31.u64, ctx.r30.u64, 0x82BAE348);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, true);
  }

  void FormatCollection(uint64_t object, uint64_t format_argument, uint64_t format,
                        uint32_t resume) const {
    ctx.r3.u64 = object;
    ctx.r4.u64 = 32;
    ctx.r5.u64 = format;
    ctx.r6.u64 = format_argument;
    Call(Serialize_82CA3EB8, resume);
  }

  void ResizeIndexedCollection(uint64_t object, uint64_t count, uint32_t resume) const {
    ctx.r3.u64 = object;
    ctx.r4.u64 = count;
    ctx.r5.u64 = 0;
    Call(ProcessAndClearIndexedRegion_82BBF648, resume);
  }

  void LoadWidgetTable() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_21, 0x82BBCD08);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 104, ctx.f31.u64);
    ctx.r12.u64 = REX_LOAD_U64(ctx.r1.u32 - 4096);
    Frame(kTableLoadFrame);
    ctx.r11.s64 = kDiagnosticStrings;
    ctx.r10.s64 = kDiagnosticStrings;
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r21.s64 = kDiagnosticStrings - 7528;
    ctx.r31.s64 = kDiagnosticStrings - 7420;
    AllocateIndexedStorage(112, 101, ctx.r31.u64, ctx.r21.u64, 0x82BBCD34, 0x82BBCD48);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kCollectionFormat;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    ctx.r30.s64 = kCollectionFormat - 6332;
    ctx.r25.u64 = 0;
    if (ctx.cr6.eq) {
      ctx.r31.u64 = 0;
    } else {
      InitializeWidgetTable();
    }
    NameWidgetTable();
    ReserveWidgetTableSlot();
    OpenWidgetTableReader();
    LoadWidgetTableDimensions();
    LoadWidgetTableColumns();
    LoadWidgetTableRows();
    CloseWidgetTableReader();
    ctx.r1.u64 += kTableLoadFrame;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 104);
    __restgprlr_21(ctx, base);
  }

  void InitializeWidgetTable() const {
    ctx.r11.s64 = kDefaultsPage;
    ctx.r10.s64 = kCollectionFormat;
    ctx.r29.u64 = ctx.r31.u64 + 16;
    ctx.r24.s64 = kCollectionFormat - 6344;
    ctx.fpscr.disableFlushMode();
    ctx.f31.f64 = fable2_ui_initialize_widget_table(base, ctx.r31.u32);
    FormatCollection(ctx.r29.u64, ctx.r24.u64, ctx.r30.u64, 0x82BBCDA4);
    ResizeWidgetArray(sub_82BBDAE0, ctx.r29.u64, 0, false, 0x82BBCDB4);
    ctx.fpscr.disableFlushMode();
    fable2_ui_initialize_widget_table_values(base, ctx.r31.u32, ctx.f31.f64);
    ctx.r29.u64 = ctx.r31.u64 + 64;
    FormatCollection(ctx.r29.u64, ctx.r24.u64, ctx.r30.u64, 0x82BBCDDC);
    ResizeWidgetArray(sub_82BBDBA0, ctx.r29.u64, 0, false, 0x82BBCDEC);
  }

  void NameWidgetTable() const {
    ctx.r29.u64 = 0;
    fable2_ui_init_pool_string(base, ctx.r1.u32 + 104, false);
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = ctx.r1.u64 + 104;
      Call(StringInsert_82BA8850, 0x82BBCE1C);
      ctx.r29.u64 = REX_LOAD_U32(ctx.r1.u32 + 104);
    }
    ctx.r4.u64 = ctx.r1.u64 + 104;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndCompareAndProcess_82BA8AC8, 0x82BBCE2C);
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U16(ctx.r1.u32 + 110);
      ctx.r24.u64 = ctx.r11.u64 + 1;
      ReleaseIndexedStorage(ctx.r29.u64, ctx.r24.u64, 0x82BBCE40, 0x82BBCE4C);
    }
    ctx.r3.u64 = ctx.r28.u64;
    Call(HashCstring_82188CF0, 0x82BBCE54);
    fable2_ui_set_widget_table_hash(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r11.s64 = kDiagnosticStrings;
    ctx.r29.u64 = ctx.r31.u64 + 16;
    FormatCollection(ctx.r29.u64, kDiagnosticStrings - 7404, ctx.r30.u64, 0x82BBCE74);
    ctx.r10.s64 = kDiagnosticStrings;
    ctx.r28.u64 = ctx.r31.u64 + 64;
    FormatCollection(ctx.r28.u64, kDiagnosticStrings - 7384, ctx.r30.u64, 0x82BBCE90);
  }

  void ReserveWidgetTableSlot() const {
    ctx.r30.u64 = ctx.r27.u64 + 4;
    const auto list = fable2_ui_indexed_buffer_state(base, ctx.r30.u32);
    ctx.r11.u64 = list.capacity;
    ctx.r9.u64 = list.count;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, ctx.r11.s32, ctx.xer);
    if (!ctx.cr6.eq) {
      return;
    }
    ctx.r11.s64 = ctx.r11.s32;
    ctx.fpscr.disableFlushMode();
    const auto growth = fable2_ui_indexed_growth(base, ctx.r30.u32, ctx.r11.s32);
    ctx.f0.f64 = growth.scale;
    ctx.r5.u64 = 0;
    REX_STORE_U64(ctx.r1.u32 + 104, ctx.r11.u64);
    ctx.f13.u64 = ctx.r11.u64;
    ctx.f12.f64 = static_cast<double>(ctx.f13.s64);
    ctx.f11.f64 = growth.capacity_float;
    ctx.f10.f64 = growth.scaled_capacity;
    ctx.f9.s64 = growth.truncated_capacity;
    REX_STORE_U64(ctx.r1.u32 + 104, ctx.f9.u64);
    ctx.r11.u64 = ctx.f9.u32;
    ResizeIndexedCollection(ctx.r30.u64, growth.reservation, 0x82BBCEDC);
  }

  void OpenWidgetTableReader() const {
    const auto slot = fable2_ui_append_widget_table(base, ctx.r30.u32, ctx.r31.u32);
    ctx.r11.u64 = slot.inserted_count;
    ctx.r9.s64 = kDiagnosticStrings;
    ctx.r8.u64 = slot.storage;
    ctx.r10.u64 = 1;
    ctx.r7.u64 = slot.offset;
    ctx.r6.s64 = kWidgetReader;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.r5.u64 = ctx.r11.u64 + 1;
    ctx.r4.u64 = fable2_ui_initialize_widget_table_reader(base, ctx.r3.u32, ctx.r6.u32);
    CallWidgetReader(ctx.r4.u32, 0x82BBCF24);

    ctx.r11.s64 = kDiagnosticPage;
    ctx.r10.s64 = kDefaultsPage;
    ctx.r3.u64 = ctx.r26.u64;
    ctx.r4.s64 = kDefaultsPage + 11936;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 19048);
    CallWidgetReader(ctx.r9.u32, 0x82BBCF40);
    REX_STORE_U32(ctx.r1.u32 + 92, ctx.r3.u32);
    ReadWidgetTableBytes(ctx.r1.u64 + 84, 1, ctx.r8, ctx.r7, 0x82BBCF60);

    ctx.r10.u64 = fable2_ui_widget_table_reader_mode(base, ctx.r1.u32 + 88);
    ctx.r9.u64 = std::countl_zero(ctx.r10.u32);
    ctx.r8.u64 = ctx.r10.u32 == 0;
    ctx.r6.u64 = !ctx.r8.u64;
  }

  void LoadWidgetTableDimensions() const {
    ReadWidgetTableBytes(ctx.r1.u64 + 80, 4, ctx.r11, ctx.r7, 0x82BBCF90);
    ctx.r22.u64 = ctx.r31.u64 + 12;
    ReadWidgetTableBytes(ctx.r22.u64, 4, ctx.r11, ctx.r10, 0x82BBCFB0);
    const uint32_t columns = REX_LOAD_U32(ctx.r1.u32 + 80);
    ResizeWidgetArray(sub_82BBDAE0, ctx.r29.u64, columns, true, 0x82BBCFC0);
    const auto size = fable2_ui_widget_table_dimensions(base, ctx.r31.u32, ctx.r1.u32);
    ctx.r9.u64 = size.rows;
    ctx.r8.u64 = size.columns;
    ResizeWidgetArray(sub_82BBDBA0, ctx.r28.u64, static_cast<uint64_t>(size.entries),
                       true, 0x82BBCFD8);
  }

  void LoadWidgetTableColumns() const {
    ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r11.s64 = kDiagnosticStrings;
    ctx.r24.s64 = kDiagnosticPage;
    ctx.r28.u64 = 0;
    ctx.r23.s64 = kDiagnosticStrings - 15140;
    ctx.cr6.compare<int32_t>(ctx.r5.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r29.u64 = 0;
      do {
        ReadWidgetTableBytes(ctx.r1.u64 + 112, 4, ctx.r11, ctx.r10, 0x82BBD014);
        ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
        ReadWidgetTableToken(ctx.r9, 0x82BBD030);
        AllocateWidgetTableLabel(132, 0x82BBD034, 0x82BBD048, 0x82BBD06C);
        ctx.r11.u64 = fable2_ui_store_widget_column_field(base, ctx.r31.u32, ctx.r29.u64,
                                                          0, ctx.r30.u32);
        ctx.r3.u64 = ctx.r1.u64 + 128;
        Call(HashCstring_82188CF0, 0x82BBD084);
        ctx.r11.u64 = fable2_ui_store_widget_column_field(base, ctx.r31.u32, ctx.r29.u64,
                                                          4, ctx.r3.u32);
        ctx.r28.u64 += 1;
        ctx.r10.u64 = ctx.r29.u64 + ctx.r11.u64;
        ctx.r29.u64 += 12;
        ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
        ctx.cr6.compare<int32_t>(ctx.r28.s32, ctx.r5.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ReadWidgetTableToken(ctx.r11, 0x82BBD0BC);
    const auto types = fable2_ui_apply_widget_column_types(base, ctx.r31.u32, ctx.r1.u32);
    ctx.r9.u64 = static_cast<uint32_t>(types.count);
    ctx.r11.u64 = types.iterator;
    if (types.iterator != 0) {
      ctx.r10.u64 = types.offset;
      ctx.r8.u64 = ctx.r1.u64 + 128;
      ctx.r7.u64 = types.last_descriptor;
      ctx.r6.u64 = types.last_byte;
      ctx.r5.s64 = static_cast<int8_t>(types.last_byte);
      ctx.r4.u64 = std::countl_zero(ctx.r5.u32);
      ctx.r3.u64 = types.last_byte == 0;
    }
  }

  void LoadWidgetTableRows() const {
    ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r22.u32, 0);
    ctx.r26.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    do {
      ctx.r28.u64 = 0;
      ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
      if (ctx.cr6.gt) {
        ctx.r27.u64 = 0;
        do {
          LoadWidgetTableCell();
          ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
          ctx.r28.u64 += 1;
          ctx.r27.u64 += 12;
          ctx.cr6.compare<int32_t>(ctx.r28.s32, ctx.r9.s32, ctx.xer);
        } while (ctx.cr6.lt);
      }
      ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r22.u32, 0);
      ctx.r26.u64 += 1;
      ctx.cr6.compare<int32_t>(ctx.r26.s32, ctx.r11.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void LoadWidgetTableCell() const {
    const auto cell = fable2_ui_widget_table_cell_read(base, ctx.r31.u32, ctx.r26.s32,
                                                       ctx.r28.u64, ctx.r27.u64);
    ctx.r5.u64 = 4;
    ctx.r10.u64 = cell.columns;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.r9.u64 = cell.descriptor;
    ctx.r11.s64 = cell.row_offset;
    ctx.r8.u64 = cell.kind;
    ctx.r29.u64 = cell.value;
    ctx.cr6.compare<int32_t>(ctx.r8.s32, 1, ctx.xer);
    if (ctx.cr6.eq) {
      ReadWidgetTableBytes(ctx.r1.u64 + 112, 4, ctx.r11, ctx.r10, 0x82BBD184);
      ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
      ReadWidgetTableToken(ctx.r9, 0x82BBD1A0);
      AllocateWidgetTableLabel(152, 0x82BBD1A4, 0x82BBD1B8, 0x82BBD1DC);
      const auto slot = fable2_ui_store_widget_table_label(base, ctx.r31.u32, ctx.r29.u32,
                                                           ctx.r30.u32);
      ctx.r11.u64 = slot.values;
      ctx.r10.u64 = slot.offset;
    } else {
      const auto slot = fable2_ui_widget_table_slot(base, ctx.r31.u32, ctx.r29.u32);
      ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
      ctx.r11.u64 = slot.offset;
      ctx.r10.u64 = slot.values;
      ctx.r4.u64 = ctx.r11.u64 + ctx.r10.u64;
      ctx.r8.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
      CallWidgetReader(ctx.r8.u32, 0x82BBD16C);
    }
  }

  void CloseWidgetTableReader() const {
    ctx.r11.s64 = kDiagnosticStrings;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 92);
    ctx.r10.s64 = kDiagnosticStrings - 7716;
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    REX_STORE_U32(ctx.r1.u32 + 88, ctx.r10.u32);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kDiagnosticPage;
      ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 19052);
      CallWidgetReader(ctx.r10.u32, 0x82BBD23C);
    }
  }

  void ResizeWidgetArray(PPCFunc* resize, uint64_t array, uint64_t count, bool populate,
                         uint32_t resume) const {
    ctx.r3.u64 = array;
    ctx.r4.u64 = count;
    ctx.r5.u64 = populate;
    Call(resize, resume);
  }

  void CallWidgetReader(uint32_t address, uint32_t resume) const {
    ctx.ctr.u64 = address;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(address);
  }

  void ReadWidgetTableBytes(uint64_t destination, uint32_t count, PPCRegister& reader,
                            PPCRegister& function, uint32_t resume) const {
    reader.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
    ctx.r5.u64 = count;
    ctx.r4.u64 = destination;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    function.u64 = REX_LOAD_U32(reader.u32 + 4);
    CallWidgetReader(function.u32, resume);
  }

  void ReadWidgetTableToken(PPCRegister& function, uint32_t resume) const {
    ctx.r6.u64 = REX_LOAD_U32(ctx.r1.u32 + 92);
    ctx.r4.u64 = 1;
    function.u64 = REX_LOAD_U32(ctx.r24.u32 + 19056);
    ctx.r3.u64 = ctx.r1.u64 + 128;
    CallWidgetReader(function.u32, resume);
  }

  void AllocateWidgetTableLabel(uint32_t line, uint32_t pool, uint32_t allocation,
                                uint32_t insert) const {
    AllocateIndexedStorage(8, line, ctx.r23.u64, ctx.r21.u64, pool, allocation);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r30.u64 = 0;
      return;
    }
    fable2_ui_init_pool_string(base, ctx.r30.u32, false);
    ctx.r5.s64 = -1;
    ctx.r4.u64 = ctx.r1.u64 + 128;
    Call(StringInsert_82BA8850, insert);
  }

  void DecodeIndexedWidgetData() const {
    Enter(__savegprlr_23, 0x82BC2868, 224);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    CallIndexedWidgetReference(60, 0x82BC2888);
    const auto decoder = fable2_ui_widget_virtual_method(base, ctx.r31.u32, 128);
    ctx.r9.u64 = decoder.table;
    ctx.r26.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r8.u64 = decoder.method;
    CallWidgetReader(ctx.r8.u32, 0x82BC28A0);
    ctx.r7.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 12);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r5.u64 = 4;
    ctx.r4.u64 = ctx.r1.u64 + 124;
    ctx.r3.u64 = ctx.r7.u64;
    const auto header = fable2_ui_widget_virtual_method(base, ctx.r7.u32, 4);
    ctx.r6.u64 = header.table;
    ctx.r11.u64 = header.method;
    CallWidgetReader(ctx.r11.u32, 0x82BC28C4);
    ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 72);
    ctx.r29.u64 = 0;
    ctx.r23.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r24.s64 = kDiagnosticPage;
      do {
        DecodeIndexedWidgetObject();
        ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 72);
        ++ctx.r23.u64;
        ctx.cr6.compare<int32_t>(ctx.r23.s32, ctx.r11.s32, ctx.xer);
      } while (ctx.cr6.lt);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 124);
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 1;
    } else {
      ctx.r11.s64 = kDiagnosticPage;
      ctx.r10.s64 = kDiagnosticStrings;
      ctx.r3.u64 = 2;
      ctx.r4.s64 = kDiagnosticStrings - 5764;
      ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
      CallWidgetReader(ctx.r9.u32, 0x82BC2D84);
      ctx.r3.u64 = 0;
    }
    Leave(__restgprlr_23, 224);
  }

  enum class StreamRegisters { Direct, R9R8R7, R6R11R10, R3R10R9 };

  void ReadIndexedWidgetDataField(uint32_t offset, uint32_t bytes, uint32_t resume,
                                  PPCRegister& total, StreamRegisters registers = StreamRegisters::Direct) const {
    const uint32_t stream = fable2_ui_indexed_word(base, ctx.r30.u32, 12);
    const auto field = fable2_ui_widget_virtual_method(base, stream, 4);
    ctx.r5.u64 = bytes;
    ctx.r4.u64 = ctx.r1.u64 + offset;
    ctx.r3.u64 = stream;
    switch (registers) {
      case StreamRegisters::Direct:
        ctx.r11.u64 = field.table;
        ctx.r10.u64 = field.method;
        break;
      case StreamRegisters::R9R8R7:
        ctx.r9.u64 = stream;
        ctx.r8.u64 = field.table;
        ctx.r7.u64 = field.method;
        break;
      case StreamRegisters::R6R11R10:
        ctx.r6.u64 = stream;
        ctx.r11.u64 = field.table;
        ctx.r10.u64 = field.method;
        break;
      case StreamRegisters::R3R10R9:
        ctx.r10.u64 = field.table;
        ctx.r9.u64 = field.method;
        break;
    }
    CallWidgetReader(field.method, resume);
    total.u64 += ctx.r3.u64;
  }

  void DecodeIndexedWidgetObject() const {
    ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 12);
    ctx.r5.u64 = 16;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r24.u32 + 19056);
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r1.u64 + 128;
    ctx.r6.u64 = fable2_ui_indexed_word(base, ctx.r11.u32, 4);
    CallWidgetReader(ctx.r10.u32, 0x82BC28FC);
    ctx.r29.u64 += ctx.r3.u64;
    ReadIndexedWidgetDataField(104, 4, 0x82BC2920, ctx.r29, StreamRegisters::R9R8R7);
    ReadIndexedWidgetDataField(80, 1, 0x82BC2944, ctx.r29, StreamRegisters::R6R11R10);
    ReadIndexedWidgetDataField(112, 4, 0x82BC2968, ctx.r29, StreamRegisters::R9R8R7);
    ReadIndexedWidgetDataField(108, 4, 0x82BC298C, ctx.r29, StreamRegisters::R6R11R10);
    ReadIndexedWidgetDataField(100, 4, 0x82BC29B0, ctx.r29, StreamRegisters::R9R8R7);
    ctx.r6.u64 = REX_LOAD_U32(ctx.r1.u32 + 104);
    ctx.r4.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 124);
    ctx.r11.u64 = ctx.r6.u32 << 2;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r1.u32 + 108);
    ctx.r5.u64 = ctx.r1.u64 + 128;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r1.u32 + 112);
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r6.u64 = REX_LOAD_U8(ctx.r1.u32 + 80);
    ctx.r4.u64 = fable2_ui_indexed_word(base, ctx.r4.u32, ctx.r11.u32);
    Call(ProcessObject_82BAD8A8, 0x82BC29DC);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 100);
    ctx.r25.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      do {
        DecodeIndexedWidgetFragment();
        ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 100);
        ++ctx.r25.u64;
        ctx.cr6.compare<uint32_t>(ctx.r25.u32, ctx.r11.u32, ctx.xer);
      } while (ctx.cr6.lt);
    }
  }

  void DecodeIndexedWidgetFragment() const {
    ReadIndexedWidgetDataField(116, 4, 0x82BC2A08, ctx.r29);
    ReadIndexedWidgetDataField(81, 1, 0x82BC2A2C, ctx.r29, StreamRegisters::R9R8R7);
    const auto fragment = fable2_ui_append_indexed_widget_fragment(base, ctx.r31.u32, ctx.r30.u32, ctx.r1.u32);
    ctx.xer.ca = fragment.zero_flag;
    ctx.cr6.compare<uint32_t>(fragment.counted, 0, ctx.xer);
    ctx.r11.u64 = fragment.next;
    ctx.r8.u64 = fragment.flags;
    ctx.r7.u64 = fragment.flags & 1;
    ctx.r6.u64 = fragment.active;
    PPCRegister bytes{};
    bytes.u64 = ctx.r29.u64;
    ReadIndexedWidgetDataField(92, 4, 0x82BC2B2C, bytes, StreamRegisters::R3R10R9);
    ctx.r27.u64 = bytes.u64;
    ctx.r8.u64 = REX_LOAD_U32(ctx.r1.u32 + 92);
    ctx.r29.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      do {
        DecodeIndexedWidgetAttribute();
      } while (ctx.cr6.lt);
    }

    bytes.u64 = ctx.r27.u64;
    ReadIndexedWidgetDataField(96, 4, 0x82BC2C38, bytes);
    ctx.r29.u64 = bytes.u64;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 96);
    ctx.r28.u64 = 0;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      do {
        DecodeIndexedWidgetFlag();
      } while (ctx.cr6.lt);
    }
  }

  void DecodeIndexedWidgetAttribute() const {
    ReadIndexedWidgetDataField(120, 4, 0x82BC2B5C, ctx.r27);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 120);
    const auto coded = fable2_ui_decode_indexed_widget_attribute(ctx.r11.u32);
    ctx.r7.u64 = coded.field;
    ctx.r6.u64 = coded.shifted;
    ctx.r10.u64 = coded.type;
    ctx.r28.u64 = coded.packed;
    const uint32_t stream = fable2_ui_indexed_word(base, ctx.r30.u32, 12);
    ctx.r9.u64 = stream;
    ctx.r5.u64 = 4;
    ctx.r4.u64 = ctx.r1.u64 + 88;
    const auto value = fable2_ui_widget_virtual_method(base, stream, 4);
    ctx.r8.u64 = value.method;
    ctx.r3.u64 = stream;
    CallWidgetReader(ctx.r8.u32, 0x82BC2BA0);
    ctx.r7.u64 = ctx.r28.u32 & 0x1c;
    ctx.r27.u64 += ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r7.u32, 20, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r26.u64;
      ctx.r4.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
      CallIndexedWidgetReference(4, 0x82BC2BC8);
      REX_STORE_U32(ctx.r1.u32 + 88, ctx.r3.u32);
    }
    ++ctx.r29.u64;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
    const auto appended = fable2_ui_append_indexed_widget_attribute(base, ctx.r31.u32, ctx.r28.u32, ctx.r9.u32);
    ctx.r11.u64 = appended.previous;
    ctx.r8.u64 = appended.flags;
    ctx.r10.u64 = appended.flags & 0xfffe;
    ctx.r7.u64 = (ctx.r10.u64 + 2) | (ctx.r8.u64 & 1);
    ctx.r5.u64 = appended.slot;
    ctx.r4.u64 = appended.next;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r1.u32 + 92);
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r3.u32, ctx.xer);
  }

  void DecodeIndexedWidgetFlag() const {
    ReadIndexedWidgetDataField(83, 1, 0x82BC2C68, ctx.r29);
    ReadIndexedWidgetDataField(82, 1, 0x82BC2C8C, ctx.r29, StreamRegisters::R9R8R7);
    ReadIndexedWidgetDataField(84, 2, 0x82BC2CB0, ctx.r29, StreamRegisters::R6R11R10);
    const auto appended = fable2_ui_append_indexed_widget_flag(base, ctx.r31.u32, ctx.r1.u32);
    ++ctx.r28.u64;
    ctx.xer.ca = appended.second == 0;
    ctx.r3.u64 = appended.first == 0;
    ctx.r8.u64 = appended.first != 0;
    ctx.r5.u64 = appended.second ? 2 : 0;
    ctx.r6.u64 = ctx.r3.u64;
    ctx.r4.u64 = ctx.r6.u64 | ctx.r5.u64;
    ctx.r7.u64 = appended.packed;
    ctx.r11.u64 = appended.previous;
    ctx.r10.u64 = appended.next;
    ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 96);
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, ctx.r9.u32, ctx.xer);
  }

  void ReindexWidgetRecords() const {
    Enter(__savegprlr_26, 0x82BC3570, 208);
    ctx.r11.s64 = kDefaultsPage;
    ctx.r29.u64 = ctx.r4.u64 + 1;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r6.u64 = 0;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r11.u32 - 16596));
    Call(ProcessAndSerializeAndProcess3_82BAE2E8, 0x82BC3594);
    IndexWidgetRecords();

    ctx.r3.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 4);
    CallIndexedWidgetReference(32, 0x82BC35F0);
    const auto resolve = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 56);
    ctx.r9.u64 = resolve.table;
    ctx.r4.u64 = ctx.r1.u64 + 96;
    ctx.r8.u64 = resolve.method;
    CallWidgetReader(ctx.r8.u32, 0x82BC3604);
    BindIndexedWidgetRecords();

    ctx.r11.u64 = ctx.r29.u64;
    ctx.r28.u64 = 0;
    REX_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
    ctx.r10.s64 = kDiagnosticStrings;
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r28.u32);
    ctx.r9.s64 = kDiagnosticStrings;
    ctx.r29.s64 = kDiagnosticStrings - 10552;
    ctx.r27.s64 = kDiagnosticStrings - 10432;
    ctx.r26.u64 = ctx.r11.u32 << 4;
    AllocateIndexedStorage(ctx.r26.u32, 46, ctx.r27.u64, ctx.r29.u64, 0x82BC3684, 0x82BC3698);
    ctx.r5.u64 = ctx.r26.u64;
    ctx.r4.u64 = 0;
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r3.u32);
    Call(MemSet_SdkRuntime_82CA3190, 0x82BC36A8);
    ctx.r3.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 8);
    ctx.r5.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r30.u64;
    const auto mapping = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 8);
    ctx.r8.u64 = mapping.table;
    ctx.r7.u64 = mapping.method;
    CallWidgetReader(ctx.r7.u32, 0x82BC36C4);
    RemapIndexedWidgetRecords();

    ctx.r31.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ReleaseIndexedStorage(ctx.r30.u64, ctx.r31.u32 << 4, 0x82BC3778, 0x82BC3784);
    const auto lookup = fable2_ui_begin_indexed_collection_release(base, ctx.r1.u32 + 96);
    ctx.r31.u64 = lookup.capacity;
    ctx.r30.u64 = lookup.storage;
    ReleaseIndexedStorage(ctx.r30.u64, ctx.r31.u32 << 2, 0x82BC3794, 0x82BC37A0);
    Leave(__restgprlr_26, 208);
  }

  void IndexWidgetRecords() const {
    ctx.r9.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 32);
    ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 24);
    ctx.r31.u64 = ctx.r30.u64 + 16;
    ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 36);
    ctx.r10.u64 += ctx.r9.u64;
    ctx.cr0.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (!ctx.cr0.gt) return;
    do {
      const auto row = fable2_ui_index_widget_record(base, ctx.r11.u32, ctx.r1.u32 + 128);
      ctx.r9.u64 = row.index;
      ctx.r8.u64 = row.storage;
      ctx.r7.u64 = row.offset;
      ctx.r6.u64 = row.kind;
      ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
      ctx.r11.u64 += ctx.cr6.eq ? 12 : 256;
      ContinueIndexedRelease(ctx.r10);
    } while (!ctx.cr0.eq);
  }

  void BindIndexedWidgetRecords() const {
    ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r31.u32, 8);
    ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r31.u32, 16);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 132);
    ctx.r10.u64 += ctx.r11.u64;
    ctx.cr0.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r31.u32, 20);
    if (!ctx.cr0.gt) return;
    ctx.r8.u64 = ctx.r10.u64;
    do {
      ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r11.u32, 0);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r9.s32, ctx.xer);
      if (ctx.cr6.lt) {
        const auto item = fable2_ui_bind_indexed_widget_record(base, ctx.r11.u32, ctx.r1.u32 + 128, ctx.r10.u32);
        ctx.r7.u64 = item.storage;
        ctx.r6.u64 = item.offset;
        ctx.r5.u64 = item.value;
      }
      ctx.r10.u64 = fable2_ui_indexed_widget_record_kind(base, ctx.r11.u32);
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      ctx.r11.u64 += ctx.cr6.eq ? 12 : 256;
      ContinueIndexedRelease(ctx.r8);
    } while (!ctx.cr0.eq);
  }

  void RemapIndexedWidgetRecords() const {
    ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r31.u32, 16);
    ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r31.u32, 8);
    ctx.r6.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
    ctx.r7.u64 = fable2_ui_indexed_word(base, ctx.r31.u32, 20);
    ctx.r11.u64 += ctx.r10.u64;
    ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr0.gt) return;
    ctx.r5.u64 = ctx.r11.u64;
    do {
      ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r7.u32, 0);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r6.s32, ctx.xer);
      if (ctx.cr6.lt) {
        const auto item = fable2_ui_remap_indexed_widget_record(base, ctx.r7.u32, ctx.r1.u32 + 80, ctx.r10.u32);
        ctx.r11.u64 = item.storage;
        ctx.r9.u64 = item.offset;
        ctx.r8.u64 = item.value;
      }
      ctx.r11.u64 = fable2_ui_indexed_widget_record_kind(base, ctx.r7.u32);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) RemapIndexedWidgetAliases();
      ctx.r11.u64 = fable2_ui_indexed_widget_record_kind(base, ctx.r7.u32);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      ctx.r7.u64 += ctx.cr6.eq ? 12 : 256;
      ContinueIndexedRelease(ctx.r5);
    } while (!ctx.cr0.eq);
  }

  void RemapIndexedWidgetAliases() const {
    ctx.r9.u64 = ctx.r10.u32 << 1;
    ctx.r11.u64 = ctx.r28.u64;
    ctx.r8.u64 = ctx.r10.u64 + ctx.r9.u64;
    ctx.r9.u64 = ctx.r7.u64 + 236;
    do {
      ctx.r10.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
      ctx.r4.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
      ctx.r10.u64 += ctx.r8.u64;
      ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
      ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r4.u32, ctx.r3.u32 << 2);
      ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
      if (ctx.cr6.eq) break;
      ++ctx.r11.u64;
      REX_STORE_U32(ctx.r9.u32, ctx.r10.u32);
      ctx.r9.u64 += 4;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void CloneIndexedWidgetRecords() const {
    Enter(__savegprlr_20, 0x82BC4048, 256);
    ctx.r23.u64 = ctx.r4.u64;
    ctx.r11.s64 = kDefaultsPage;
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r21.u64 = ctx.r6.u64;
    ctx.r6.u64 = 0;
    ctx.r29.u64 = fable2_ui_indexed_word(base, ctx.r23.u32, 40);
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r11.u32 - 16596));
    ctx.r24.u64 = ctx.r5.u64;
    ctx.r4.u64 = ctx.r29.u64;
    Call(ProcessAndSerializeAndProcess3_82BAE2E8, 0x82BC4078);
    ctx.r22.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    if (ctx.cr6.gt) SizeIndexedWidgetClones();
    ctx.r30.u64 = ctx.r22.u64;
    ctx.r26.u64 = ctx.r22.u64;
    ctx.cr6.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
    if (ctx.cr6.gt) AllocateIndexedWidgetClones();

    fable2_ui_track_indexed_widget_clones(base, ctx.r25.u32, ctx.r26.u32, ctx.r30.u32);
    ctx.r11.u64 = 0;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    RelinkIndexedWidgetClones();
    const auto parent = fable2_ui_insert_indexed_widget_clone(base, ctx.r23.u32, ctx.r24.u32, ctx.r21.u32);
    ctx.r9.u64 = parent.child;
    ctx.r10.u64 = parent.compared;
    ctx.r11.u64 = parent.sibling;
    ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    const auto sizes = fable2_ui_begin_indexed_collection_release(base, ctx.r1.u32 + 96);
    ctx.r31.u64 = sizes.capacity;
    ctx.r30.u64 = sizes.storage;
    ReleaseIndexedStorage(ctx.r30.u64, ctx.r31.u32 << 2, 0x82BC4314, 0x82BC4320);
    Leave(__restgprlr_20, 256);
  }

  void SizeIndexedWidgetClones() const {
    ctx.r31.u64 = ctx.r22.u64;
    ctx.r30.u64 = ctx.r29.u64;
    do {
      const auto slot = fable2_ui_read_indexed_child(base, ctx.r23.u32, 32, ctx.r31.u32);
      ctx.r11.u64 = slot.storage;
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r1.u64 + 96;
      ctx.r10.u64 = slot.child;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = fable2_ui_indexed_widget_record_kind(base, slot.child);
        ctx.xer.ca = ctx.r10.u32 == 0;
        ctx.r9.u64 = 0 - ctx.r10.u64;
        ctx.r8.u64 = ctx.xer.ca ? 0 : UINT64_MAX;
        ctx.r11.u64 = ctx.r8.u32 & 0xf4;
        ctx.r7.u64 = ctx.r11.u64 + 12;
      }
      REX_STORE_U32(ctx.r1.u32 + 80, slot.child ? ctx.r7.u32 : ctx.r22.u32);
      Call(ProcessFloatToInt_82BAE368, 0x82BC40D0);
      ContinueIndexedRelease(ctx.r30);
      ctx.r31.u64 += 4;
    } while (!ctx.cr0.eq);
  }

  void AllocateIndexedWidgetClones() const {
    ctx.r10.s64 = kDiagnosticStrings;
    ctx.r11.s64 = kDiagnosticStrings;
    ctx.r31.u64 = ctx.r22.u64;
    ctx.r28.s64 = kDiagnosticStrings - 5340;
    ctx.r27.s64 = kDiagnosticStrings - 5464;
    do {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 128);
      ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r11.u32, ctx.r31.u32);
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (ctx.cr6.gt) {
        AllocateIndexedWidgetClone();
      } else {
        REX_STORE_U32(ctx.r1.u32 + 80, ctx.r22.u32);
      }
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r24.u64;
      Call(ProcessFloatToInt_82BAE368, 0x82BC41A8);
      ContinueIndexedRelease(ctx.r29);
      ctx.r31.u64 += 4;
    } while (!ctx.cr0.eq);
  }

  void AllocateIndexedWidgetClone() const {
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    ctx.r11.u64 = ctx.r10.u32;
    if (!ctx.cr6.eq) {
      ctx.r20.u64 = ctx.r11.u64 + 8;
      AllocateIndexedStorage(ctx.r20.u32, 266, ctx.r28.u64, ctx.r27.u64, 0x82BC4124, 0x82BC4138);
      REX_STORE_U32(ctx.r30.u32, ctx.r3.u32);
      ctx.r30.u64 = ctx.r3.u64;
    } else {
      ctx.r30.u64 = ctx.r11.u64 + 8;
      AllocateIndexedStorage(ctx.r30.u32, 271, ctx.r28.u64, ctx.r27.u64, 0x82BC414C, 0x82BC4160);
      ctx.r30.u64 = ctx.r3.u64;
      ctx.r26.u64 = ctx.r30.u64;
    }
    const auto copy = fable2_ui_prepare_indexed_widget_clone(base, ctx.r30.u64, ctx.r23.u32,
                                                             ctx.r31.u32, ctx.r1.u32 + 80);
    ctx.r3.u64 = copy.payload;
    ctx.r11.u64 = copy.initial_bytes;
    ctx.r10.u64 = uint64_t{copy.initial_bytes} + 8;
    ctx.r9.u64 = copy.source_base;
    ctx.r8.u64 = copy.sizes;
    ctx.r5.u64 = copy.bytes;
    ctx.r4.u64 = copy.source;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BC4194);
  }

  void RelinkIndexedWidgetClones() const {
    ctx.r6.u64 = fable2_ui_indexed_word(base, ctx.r23.u32, 40);
    ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    ctx.r7.u64 = ctx.r22.u64;
    ctx.r5.u64 = ctx.r6.u64;
    do {
      const auto child = fable2_ui_read_indexed_child(base, ctx.r24.u32, 32, ctx.r7.u32);
      ctx.r11.u64 = child.storage;
      ctx.r9.u64 = child.child;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_indexed_widget_record_kind(base, ctx.r9.u32);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) RelinkIndexedWidgetClone();
      }
      ContinueIndexedRelease(ctx.r5);
      ctx.r7.u64 += 4;
    } while (!ctx.cr0.eq);
  }

  void RelinkIndexedWidgetClone() const {
    ctx.r11.u64 = ctx.r22.u64;
    ctx.r8.u64 = ctx.r6.u64;
    do {
      const auto neighbor = fable2_ui_relink_indexed_widget_clone(base, ctx.r9.u32, ctx.r23.u32,
                                                                  ctx.r24.u32, ctx.r11.u32);
      ctx.r10.u64 = neighbor.base;
      ctx.r4.u64 = neighbor.value;
      ContinueIndexedRelease(ctx.r8);
      ctx.r11.u64 += 4;
    } while (!ctx.cr0.eq);
  }

  void CloneIndexedWidgetBindings() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_24, 0x82BC37C0);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 80, ctx.f31.u64);
    Frame(272);
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r11.s64 = kDefaultsPage;
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r26.u64 = ctx.r6.u64;
    ctx.r30.u64 = fable2_ui_indexed_word(base, ctx.r28.u32, 40);
    ctx.f31.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r11.u32 - 16596));
    ctx.r27.u64 = ctx.r5.u64;
    InitializeCloneBindingArray(144, 0x82BC37F8);
    InitializeCloneBindingArray(96, 0x82BC380C);

    ctx.r24.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (ctx.cr6.gt) CollectClonedIndexedWidgetBindings();
    ctx.r6.u64 = ctx.r24.u64;
    ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) ctx.r6.u64 = fable2_ui_indexed_word(base, ctx.r26.u32, 4);
    ctx.r5.u64 = ctx.r1.u64 + 96;
    ctx.r4.u64 = ctx.r1.u64 + 144;
    ctx.r3.u64 = ctx.r25.u64 + 16;
    Call(sub_82BC4040, 0x82BC3868);

    ctx.cr6.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
    if (ctx.cr6.gt) NotifyClonedIndexedWidgetBindings();
    ctx.r3.u64 = fable2_ui_indexed_word(base, ctx.r25.u32, 8);
    ctx.r5.u64 = ctx.r1.u64 + 96;
    ctx.r4.u64 = ctx.r25.u64;
    CallIndexedWidgetReference(60, 0x82BC38FC);
    UpdateClonedIndexedWidgetBindings();
    ReleaseCloneBindingArray(96, 0x82BC3950, 0x82BC395C);
    fable2_ui_finish_indexed_collection_release(base, ctx.r1.u32 + 96);
    ReleaseCloneBindingArray(144, 0x82BC3974, 0x82BC3980);
    ctx.r1.u64 += 272;
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 80);
    __restgprlr_24(ctx, base);
  }

  void InitializeCloneBindingArray(uint32_t offset, uint32_t resume) const {
    ctx.r6.u64 = 0;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = ctx.f31.f64;
    ctx.r3.u64 = ctx.r1.u64 + offset;
    Call(ProcessAndSerializeAndProcess3_82BAE2E8, resume);
  }

  void CollectClonedIndexedWidgetBindings() const {
    ctx.r29.u64 = ctx.r24.u64;
    ctx.r31.u64 = ctx.r30.u64;
    do {
      const auto slot = fable2_ui_read_indexed_child(base, ctx.r28.u32, 32, ctx.r29.u32);
      ctx.r11.u64 = slot.storage;
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r1.u64 + 144;
      ctx.r10.u64 = slot.child;
      ctx.r9.u64 = fable2_ui_indexed_word(base, ctx.r10.u32, 4);
      REX_STORE_U32(ctx.r1.u32 + 80, ctx.r9.u32);
      Call(ProcessFloatToInt_82BAE368, 0x82BC383C);
      ContinueIndexedRelease(ctx.r31);
      ctx.r29.u64 += 4;
    } while (!ctx.cr0.eq);
  }

  void NotifyClonedIndexedWidgetBindings() const {
    ctx.r31.u64 = ctx.r24.u64;
    ctx.r29.u64 = ctx.r30.u64;
    do {
      const auto from = fable2_ui_read_indexed_child(base, ctx.r1.u32 + 144, 32, ctx.r31.u32);
      const auto target = fable2_ui_read_indexed_child(base, ctx.r27.u32, 32, ctx.r31.u32);
      ctx.r11.u64 = from.child;
      ctx.r10.u64 = target.storage;
      ctx.r30.u64 = target.child;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 4);
        ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
        if (ctx.cr6.eq) ApplyClonedIndexedWidgetBinding();
      }
      ContinueIndexedRelease(ctx.r29);
      ctx.r31.u64 += 4;
    } while (!ctx.cr0.eq);
  }

  void ApplyClonedIndexedWidgetBinding() const {
    ctx.r3.u64 = fable2_ui_indexed_word(base, ctx.r25.u32, 4);
    const auto clone = fable2_ui_read_indexed_child(base, ctx.r1.u32 + 96, 32, ctx.r31.u32);
    ctx.r11.u64 = clone.storage;
    const auto manager = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 32);
    ctx.r10.u64 = manager.table;
    ctx.r28.u64 = clone.child;
    ctx.r9.u64 = manager.method;
    CallWidgetReader(ctx.r9.u32, 0x82BC38B8);
    const auto bind = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 32);
    ctx.r8.u64 = bind.table;
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r7.u64 = bind.method;
    CallWidgetReader(ctx.r7.u32, 0x82BC38D0);
    REX_STORE_U32(ctx.r28.u32 + 4, ctx.r30.u32);
  }

  void UpdateClonedIndexedWidgetBindings() const {
    auto span = fable2_ui_indexed_widget_reference_span(base, ctx.r27.u32);
    ctx.r9.u64 = fable2_ui_indexed_word(base, ctx.r27.u32, 40);
    ctx.r11.u64 = span.bytes;
    ctx.r31.u64 = span.storage;
    ctx.r8.u64 = span.end;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r8.u32, ctx.xer);
    if (ctx.cr6.eq) return;
    ctx.r30.u64 = ctx.r25.u64 + 1728;
    do {
      ctx.r4.u64 = ctx.r31.u64;
      ctx.r3.u64 = ctx.r30.u64;
      Call(FloatToIntProcess_82284810, 0x82BC3924);
      const auto fresh = fable2_ui_indexed_widget_reference_span(base, ctx.r27.u32);
      ctx.r11.u64 = fresh.storage;
      ctx.r31.u64 += 4;
      ctx.r10.u64 = fresh.bytes;
      ctx.r9.u64 = fresh.end;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r9.u32, ctx.xer);
    } while (!ctx.cr6.eq);
  }

  void ReleaseCloneBindingArray(uint32_t offset, uint32_t lookup, uint32_t release) const {
    const auto list = fable2_ui_begin_indexed_collection_release(base, ctx.r1.u32 + offset);
    ctx.r31.u64 = list.capacity;
    ctx.r30.u64 = list.storage;
    ReleaseIndexedStorage(ctx.r30.u64, ctx.r31.u32 << 2, lookup, release);
  }

  void ReadIndexedWidgetNames() const {
    Enter(__savegprlr_19, 0x82BC2DA8, 208);
    ctx.r25.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r4.u64;
    ReadIndexedWidgetNameWord(84, 0x82BC2DD0);
    ctx.r11.s64 = kDiagnosticStrings;
    ctx.r10.s64 = kDiagnosticStrings;
    ctx.r28.u64 = 0;
    ctx.r22.s64 = kDiagnosticStrings - 6528;
    ctx.r21.s64 = kDiagnosticStrings - 9404;
    ctx.r30.u64 = 0;
    ctx.r24.u64 = 256;
    ctx.r31.u64 = fable2_ui_indexed_word(base, ctx.r25.u32, 40);
    AllocateIndexedWidgetNames(746, 0x82BC2DF4, 0x82BC2E08);
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.s64 = kTextPage;
      ctx.r19.u64 = ctx.r31.u64;
      ctx.r23.s64 = kDiagnosticPage;
      ctx.r20.s64 = kTextPage + 3224;
      do {
        ReadIndexedWidgetName();
        ctx.xer.ca = ctx.r19.u32 > 0;
        --ctx.r19.u64;
        ctx.cr0.compare<int32_t>(ctx.r19.s32, 0, ctx.xer);
      } while (!ctx.cr0.eq);
    }
    ReleaseIndexedStorage(ctx.r29.u64, ctx.r24.u64, 0x82BC2FC8, 0x82BC2FD4);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 1;
    } else {
      ctx.r11.s64 = kDiagnosticPage;
      ctx.r10.s64 = kDiagnosticStrings;
      ctx.r3.u64 = 2;
      ctx.r4.s64 = kDiagnosticStrings - 5736;
      ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
      CallWidgetReader(ctx.r9.u32, 0x82BC2FFC);
      ctx.r3.u64 = 0;
    }
    Leave(__restgprlr_19, 208);
  }

  void ReadIndexedWidgetNameWord(uint32_t offset, uint32_t resume) const {
    ctx.r5.u64 = 4;
    ctx.r4.u64 = ctx.r1.u64 + offset;
    ctx.r3.u64 = fable2_ui_indexed_word(base, ctx.r25.u32, 12);
    CallIndexedWidgetReference(4, resume);
  }

  void AllocateIndexedWidgetNames(uint32_t line, uint32_t lookup, uint32_t allocate) const {
    Call(GetSingleton_82BA8718, lookup);
    ctx.r4.u64 = ctx.r24.u64;
    ctx.r5.u64 = ctx.r21.u64;
    ctx.r6.u64 = ctx.r22.u64;
    ctx.r7.u64 = line;
    Call(ProcessIndexedRegion2_82BA8F18, allocate);
    ctx.r29.u64 = ctx.r3.u64;
  }

  void ReadIndexedWidgetName() const {
    ReadIndexedWidgetNameWord(80, 0x82BC2E40);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r30.u64 += ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r24.u32, ctx.xer);
    if (!ctx.cr6.lt) {
      ReleaseIndexedStorage(ctx.r29.u64, ctx.r24.u64, 0x82BC2E54, 0x82BC2E60);
      ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
      ctx.r24.u64 = ctx.r11.u64 + 1;
      AllocateIndexedWidgetNames(757, 0x82BC2E6C, 0x82BC2E80);
    }

    ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r25.u32, 12);
    ctx.r4.u64 = 1;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r23.u32 + 19056);
    ctx.r6.u64 = fable2_ui_indexed_word(base, ctx.r11.u32, 4);
    CallWidgetReader(ctx.r10.u32, 0x82BC2EA4);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    ctx.r26.u64 = ctx.r28.u64;
    ctx.r30.u64 += ctx.r3.u64;
    fable2_ui_clear_pool_string(base, ctx.r1.u32 + 88);
    ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
    const auto entry = fable2_ui_append_indexed_widget_name(base, ctx.r27.u32, ctx.r29.u32 + ctx.r9.u32);
    ctx.r8.u64 = entry.count;
    ctx.r10.u64 = entry.offset;
    ctx.r31.u64 = entry.record;
    ctx.r7.u64 = entry.next;
    ctx.r11.u64 = entry.next - 1;
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r1.u64 + 88;
      Call(StringInsert_82BA8850, 0x82BC2F00);
      ctx.r26.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
    }
    CopyIndexedWidgetNameIfChanged();
    ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U16(ctx.r1.u32 + 94);
      ctx.r31.u64 = ctx.r11.u64 + 1;
      ReleaseIndexedStorage(ctx.r26.u64, ctx.r31.u64, 0x82BC2FA4, 0x82BC2FB0);
      fable2_ui_clear_pool_string(base, ctx.r1.u32 + 88);
    }
  }

  void CopyIndexedWidgetNameIfChanged() const {
    ctx.r5.u64 = REX_LOAD_U16(ctx.r1.u32 + 92);
    ctx.r10.u64 = REX_LOAD_U16(ctx.r31.u32 + 4);
    ctx.cr6.compare<uint32_t>(ctx.r5.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = 0;
    } else if (ctx.r5.u32 == 0) {
      ctx.r11.u64 = 1;
    } else {
      ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r31.u32, 0);
      if (!ctx.r10.u32) ctx.r10.u64 = ctx.r20.u64;
      const auto comparison = fable2_ui_compare_indexed_widget_name(base, ctx.r26.u32, ctx.r10.u64);
      ctx.r10.u64 = comparison.cursor;
      ctx.r9.u64 = comparison.difference;
      ctx.r8.u64 = comparison.right;
      ctx.r11.u64 = comparison.difference == 0;
    }
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
      ctx.r4.u64 = ctx.cr6.eq ? ctx.r20.u64 : ctx.r26.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(StringInsert_82BA8850, 0x82BC2F90);
    }
  }

  void OpenIndexedWidgetResources() const {
    Enter(__savegprlr_27, 0x82BC3438, 224);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    ctx.r30.u64 = 0;
    Call(ProcessAndProcessAndProcess85_82BC4760, 0x82BC344C);
    ctx.r4.u64 = fable2_ui_indexed_word(base, ctx.r28.u32, 4);
    ctx.r11.s64 = kDiagnosticStrings;
    ctx.r3.u64 = ctx.r1.u64 + 88;
    ctx.r31.s64 = kDiagnosticStrings - 5592;
    const auto name = fable2_ui_widget_virtual_method(base, ctx.r4.u32, 76);
    ctx.r10.u64 = name.table;
    ctx.r9.u64 = name.method;
    CallWidgetReader(ctx.r9.u32, 0x82BC346C);
    ctx.r4.u64 = ctx.r31.u64;
    Call(ProcessAndEraseAndProcess_82BAA3D0, 0x82BC3474);
    ctx.r4.u64 = fable2_ui_indexed_word(base, ctx.r3.u32, 0);
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kTextPage;
      ctx.r4.s64 = kTextPage + 3224;
    }
    ctx.r31.u64 = ctx.r30.u64;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    fable2_ui_clear_pool_string(base, ctx.r1.u32 + 80);
    if (!ctx.cr6.eq) {
      ctx.r5.s64 = -1;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(StringInsert_82BA8850, 0x82BC34AC);
      ctx.r31.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
    }
    ctx.r6.u64 = ctx.r28.u64 + 12;
    ctx.r5.u64 = ctx.r28.u64 + 16;
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndProcessAndProcess87_82BC4978, 0x82BC34C4);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U16(ctx.r1.u32 + 86);
      ctx.r27.u64 = ctx.r11.u64 + 1;
      ReleaseIndexedStorage(ctx.r31.u64, ctx.r27.u64, 0x82BC34DC, 0x82BC34E8);
    }
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 88);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r10.u64 = REX_LOAD_U16(ctx.r1.u32 + 94);
      ctx.r31.u64 = ctx.r11.u64;
      ctx.r11.u64 = ctx.r10.u64;
      ctx.r27.u64 = ctx.r11.u64 + 1;
      ReleaseIndexedStorage(ctx.r31.u64, ctx.r27.u64, 0x82BC3508, 0x82BC3514);
      fable2_ui_clear_pool_string(base, ctx.r1.u32 + 88);
    }
    ctx.r11.u64 = ctx.r29.u32 & 0xff;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = fable2_ui_indexed_word(base, ctx.r28.u32, 8);
      ctx.r4.u64 = ctx.r28.u64;
      CallIndexedWidgetReference(4, 0x82BC3544);
      ctx.r9.u64 = ctx.r3.u32 & 0xff;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) ctx.r30.u64 = 1;
    }
    ctx.r3.u64 = ctx.r1.u64 + 96;
    Call(ProcessAndProcessAndProcess86_82BC4880, 0x82BC355C);
    ctx.r3.u64 = ctx.r30.u64;
    Leave(__restgprlr_27, 224);
  }

  void ConstructIndexedWidgetView() const {
    Enter(__savegprlr_27, 0x82BC3250, 208);
    ctx.r28.s64 = kDefaultsPage;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTextPage;
    ctx.r10.s64 = kDiagnosticStrings;
    ctx.r27.s64 = kDefaultsPage - 27468;
    ctx.r30.u64 = 0;
    ctx.r9.s64 = kTextPage + 15960;
    ctx.r8.s64 = kDiagnosticStrings - 5328;
    ctx.r7.s64 = kDiagnosticStrings;
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_initialize_indexed_widget_view(base, ctx.r31.u32, ctx.r4.u32, ctx.r5.u32);
    ctx.r29.u64 = ctx.r31.u64 + 44;
    ctx.r6.s64 = kDiagnosticStrings - 5324;
    ctx.r5.s64 = kCollectionFormat - 6332;
    ctx.r4.u64 = 32;
    ctx.r3.u64 = ctx.r29.u64;
    Call(Serialize_82CA3EB8, 0x82BC32D4);
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    Call(ProcessAndIndexedRegion_82BC4328, 0x82BC32E4);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r4.s64 = -2092171264 - 6944;
    ctx.r5.u64 = 64;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BC32F8);
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_initialize_indexed_widget_matrix(base, ctx.r1.u32 + 80);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r29.u64;
    Call(ProcessFloat_8229DE10, 0x82BC3314);
    ctx.r3.u64 = ctx.r31.u64 + 92;
    Call(ProcessAndProcessAndProcess83_82BC43D0, 0x82BC331C);
    ctx.r11.s64 = kDiagnosticStrings;
    ctx.r3.u64 = ctx.r31.u64 + 1728;
    ctx.fpscr.disableFlushMode();
    ctx.f1.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r28.u32 - 27468));
    ctx.r6.s64 = kDiagnosticStrings - 5612;
    ctx.r4.u64 = 0;
    Call(ProcessAndGrowAndSerialize_823F99E8, 0x82BC3334);
    REX_STORE_U32(ctx.r31.u32 + 1776, ctx.r30.u32);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_27, 208);
  }

  void ConstructIndexedWidgetGroups() const {
    Enter(__savegprlr_24, 0x82BC43D8, 192);
    ctx.r24.u64 = ctx.r3.u64;
    ctx.r31.u64 = 7;
    ctx.r30.u64 = ctx.r24.u64;
    do {
      ctx.r3.u64 = ctx.r30.u64;
      Call(SerializeAndProcessIndexedRegion_82BC44F0, 0x82BC43F0);
      ctx.xer.ca = ctx.r31.u32 > 0;
      --ctx.r31.u64;
      ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
      ctx.r30.u64 += 204;
    } while (!ctx.cr0.lt);

    ctx.r31.u64 = 0;
    ctx.r7.s64 = kCollectionFormat;
    ctx.r8.s64 = kDiagnosticStrings;
    ctx.r9.s64 = kDiagnosticStrings;
    ctx.r10.s64 = kDiagnosticStrings;
    ctx.r11.s64 = kDiagnosticStrings;
    const auto labels = fable2_ui_initialize_indexed_widget_group_labels(base, ctx.r24.u32).labels;
    ctx.r30.u64 = ctx.r24.u64 + 60;
    ctx.r29.s64 = kCollectionFormat - 6332;
    ctx.r28.s64 = labels[3];
    ctx.r27.s64 = labels[2];
    ctx.r26.s64 = labels[1];
    ctx.r25.s64 = labels[0];
    do {
      const std::array offsets{-48, 0, 48, 96};
      for (uint32_t field = 0; field < offsets.size(); ++field) {
        const uint32_t resume = 0x82BC4444 + field * 40;
        FormatIndexedWidgetGroupLabel(labels[field], ctx.r30.u64 + offsets[field], resume);
      }
      ++ctx.r31.u64;
      ctx.r30.u64 += 204;
      ctx.cr6.compare<int32_t>(ctx.r31.s32, 8, ctx.xer);
    } while (ctx.cr6.lt);
    ctx.r3.u64 = ctx.r24.u64;
    Leave(__restgprlr_24, 192);
  }

  void FormatIndexedWidgetGroupLabel(int64_t label, uint64_t destination, uint32_t resume) const {
    ctx.r5.s64 = label;
    ctx.r6.u64 = ctx.r31.u64;
    ctx.r4.u64 = 32;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(Serialize_82CA3EB8, resume);
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r6.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = 32;
    ctx.r3.u64 = destination;
    Call(Serialize_82CA3EB8, resume + 20);
  }

  void DestroyIndexedWidget() const {
    Enter(__savegprlr_28, 0x82BC33A0, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTextPage;
    ctx.r4.u64 = ctx.r31.u64;
    ctx.r10.s64 = kTextPage + 15960;
    ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    REX_STORE_U32(ctx.r31.u32, ctx.r10.u32);
    const auto owner = fable2_ui_widget_virtual_method(base, ctx.r3.u32, 12);
    ctx.r9.u64 = owner.table;
    ctx.r8.u64 = owner.method;
    CallWidgetReader(ctx.r8.u32, 0x82BC33CC);
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r31.u64 + 1728;
    Call(ProcessAndIndexedRegion2_823F9A78, 0x82BC33D8);
    ctx.r3.u64 = ctx.r31.u64 + 92;
    Call(sub_82BC4610, 0x82BC33E0);
    ctx.r30.u64 = 0;
    const auto rows = fable2_ui_begin_indexed_widget_row_release(base, ctx.r31.u32);
    ctx.r11.u64 = rows.capacity;
    ctx.r29.u64 = rows.storage;
    ctx.r10.u64 = rows.capacity_bytes;
    ctx.r28.u64 = rows.extended_entries;
    ReleaseIndexedStorage(ctx.r29.u64, ctx.r28.u32 << 3, 0x82BC3400, 0x82BC340C);
    fable2_ui_finish_indexed_widget_row_release(base, ctx.r31.u32);
    ctx.r3.u64 = ctx.r31.u64 + 16;
    Call(sub_82BC3FB0, 0x82BC341C);
    ctx.r7.s64 = kDiagnosticStrings;
    ctx.r6.s64 = kDiagnosticStrings - 5588;
    REX_STORE_U32(ctx.r31.u32, ctx.r6.u32);
    Leave(__restgprlr_28, 128);
  }

  void DestroyIndexedWidgetReferences() const {
    Enter(__savegprlr_28, 0x82BC3AA8, 128);
    ctx.r11.s64 = kTextPage;
    ctx.r30.u64 = ctx.r3.u64 + 4;
    ctx.r10.s64 = kTextPage + 9540;
    const auto objects = fable2_ui_indexed_buffer_state(base, ctx.r30.u32);
    ctx.r31.u64 = objects.storage;
    REX_STORE_U32(ctx.r3.u32, ctx.r10.u32);
    ctx.r10.u64 = ctx.r31.u64;
    ctx.r9.u64 = objects.count;
    ctx.r11.u64 = objects.count << 2;
    ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r8.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = fable2_ui_indexed_word(base, ctx.r31.u32, 0);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        DestroyIndexedWidgetReference(0x82BC3AF8);
        ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r31.u32, 0);
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r28.u64 = fable2_ui_indexed_word(base, ctx.r11.u32, -12);
          ctx.r29.u64 = ctx.r11.u64 - 16;
          ReleaseIndexedStorage(ctx.r29.u64, ctx.r28.u64, 0x82BC3B10, 0x82BC3B1C);
        }
      }
      AdvanceIndexedWidgetReference(ctx.r30.u32, ctx.r31);
    }
    ctx.r31.u64 = 0;
    const auto backing = fable2_ui_begin_indexed_collection_release(base, ctx.r30.u32);
    ctx.r29.u64 = backing.capacity;
    ctx.r28.u64 = backing.storage;
    ReleaseIndexedStorage(ctx.r28.u64, ctx.r29.u32 << 2, 0x82BC3B4C, 0x82BC3B58);
    fable2_ui_finish_indexed_collection_release(base, ctx.r30.u32);
    Leave(__restgprlr_28, 128);
  }

  void DestroyIndexedWidgetReference(uint32_t resume) const {
    ctx.r4.u64 = 0;
    CallIndexedWidgetReference(0, resume);
  }

  void CallIndexedWidgetReference(uint32_t slot, uint32_t resume) const {
    const auto method = fable2_ui_widget_virtual_method(base, ctx.r3.u32, slot);
    ctx.r11.u64 = method.table;
    ctx.r10.u64 = method.method;
    CallWidgetReader(ctx.r10.u32, resume);
  }

  void AdvanceIndexedWidgetReference(uint32_t collection, PPCRegister& cursor) const {
    const auto objects = fable2_ui_indexed_widget_reference_span(base, collection);
    cursor.u64 += 4;
    ctx.r11.u64 = objects.bytes;
    ctx.r10.u64 = objects.end;
    ctx.cr6.compare<uint32_t>(cursor.u32, ctx.r10.u32, ctx.xer);
  }

  void RemoveIndexedWidgetReference() const {
    Enter(__savegprlr_27, 0x82BC3CC8, 128);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r27.u64 = ctx.r4.u64;
    ctx.r31.u64 = ctx.r28.u64 + 4;
    ctx.r29.u64 = 0;
    const auto objects = fable2_ui_indexed_buffer_state(base, ctx.r31.u32);
    ctx.r11.u64 = objects.storage;
    ctx.r10.u64 = objects.count << 2;
    ctx.r30.s64 = ctx.r11.s32;
    ctx.r9.u64 = ctx.r10.u64 + ctx.r11.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r9.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      ctx.r3.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 0);
      CallIndexedWidgetReference(12, 0x82BC3D0C);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, ctx.r27.u32, ctx.xer);
      if (ctx.cr6.eq) break;
      ++ctx.r29.u64;
      AdvanceIndexedWidgetReference(ctx.r31.u32, ctx.r30);
    }
    ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r28.u32, 44);
    ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r11.s32, ctx.xer);
    if (ctx.cr6.lt) RemoveIndexedWidgetReferenceAt();
    Leave(__restgprlr_27, 128);
  }

  void RemoveIndexedWidgetReferenceAt() const {
    ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r28.u32, 36);
    ctx.r30.u64 = ctx.r29.u32 << 2;
    ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r11.u32, ctx.r30.u32);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r10.u32;
      DestroyIndexedWidgetReference(0x82BC3D6C);
      ctx.r9.u64 = fable2_ui_indexed_word(base, ctx.r28.u32, 36);
      ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r9.u32, ctx.r30.u32);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r27.u64 = fable2_ui_indexed_word(base, ctx.r11.u32, -12);
        ctx.r28.u64 = ctx.r11.u64 - 16;
        ReleaseIndexedStorage(ctx.r28.u64, ctx.r27.u64, 0x82BC3D88, 0x82BC3D94);
      }
    }

    const auto removed = fable2_ui_indexed_widget_removal_range(base, ctx.r31.u32, ctx.r29.u64, ctx.r30.u64);
    ctx.r11.u64 = removed.remaining;
    ctx.r3.u64 = removed.start;
    ctx.r10.u64 = removed.remaining - 1;
    ctx.r4.u64 = removed.start + 4;
    ctx.r5.u64 = removed.bytes;
    Call(MemMove_SdkRuntime_82CAA2E0, 0x82BC3DB4);
    ctx.r9.u64 = fable2_ui_decrement_indexed_widget_references(base, ctx.r31.u32);
    ctx.r11.u64 = (ctx.r9.u64 + 1) & 0xffffffffu;
  }

  void AddIndexedWidgetReference() const {
    Enter(__savegprlr_29, 0x82BC3B70, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kDiagnosticPage;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r4.u64 = fable2_ui_indexed_word(base, ctx.r31.u32, 52);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 18808);
    CallWidgetReader(ctx.r10.u32, 0x82BC3B94);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kDiagnosticPage;
      ctx.r10.s64 = kDiagnosticStrings;
      ctx.r3.u64 = 2;
      ctx.r4.s64 = kDiagnosticStrings - 5488;
      ctx.r9.u64 = REX_LOAD_U32(ctx.r11.u32 + 19068);
      CallWidgetReader(ctx.r9.u32, 0x82BC3CB0);
      ctx.r3.u64 = ctx.r30.u64;
    } else {
      CallIndexedWidgetReference(4, 0x82BC3BB0);
      ctx.r9.u64 = ctx.r3.u32 & 0xff;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (ctx.cr6.eq) {
        RejectIndexedWidgetReference();
      } else {
        AppendIndexedWidgetReference();
      }
    }
    Leave(__restgprlr_29, 128);
  }

  void AppendIndexedWidgetReference() const {
    ctx.r31.u64 += 4;
    const auto list = fable2_ui_indexed_buffer_state(base, ctx.r31.u32);
    ctx.r11.u64 = list.capacity;
    ctx.r10.u64 = list.count;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = ctx.r11.s32;
      ctx.fpscr.disableFlushMode();
      const auto growth = fable2_ui_indexed_growth(base, ctx.r31.u32, ctx.r11.s32);
      ctx.f0.f64 = growth.scale;
      ctx.r5.u64 = 0;
      REX_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
      ctx.f13.u64 = ctx.r11.u64;
      ctx.f12.f64 = static_cast<double>(ctx.f13.s64);
      ctx.r3.u64 = ctx.r31.u64;
      ctx.f11.f64 = growth.capacity_float;
      ctx.f10.f64 = growth.scaled_capacity;
      ctx.f9.s64 = growth.truncated_capacity;
      REX_STORE_U64(ctx.r1.u32 + 80, ctx.f9.u64);
      ctx.r11.u64 = ctx.f9.u32;
      ctx.r4.u64 = growth.reservation;
      Call(ProcessAndClearIndexedRegion_82BBF648, 0x82BC3C08);
    }
    const auto entry = fable2_ui_append_widget_table(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r10.u64 = entry.storage;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r9.u64 = entry.offset;
    ctx.r11.u64 = entry.inserted_count;
    ctx.r8.u64 = ctx.r11.u64 + 1;
    const auto registered = fable2_ui_widget_virtual_method(base, ctx.r29.u32, 8);
    ctx.r7.u64 = registered.table;
    ctx.r6.u64 = registered.method;
    CallWidgetReader(ctx.r6.u32, 0x82BC3C3C);
    ctx.r3.u64 = ctx.r30.u64;
  }

  void RejectIndexedWidgetReference() const {
    ctx.r3.u64 = ctx.r30.u64;
    DestroyIndexedWidgetReference(0x82BC3C60);
    ctx.r3.u64 = ctx.r30.u64;
    Call(ProcessAndProcessAndProcess47_82BAA458, 0x82BC3C68);
    ctx.r9.s64 = kDiagnosticPage;
    ctx.r8.s64 = kDiagnosticStrings;
    ctx.r31.u64 = 0;
    ctx.r4.s64 = kDiagnosticStrings - 5532;
    ctx.r3.u64 = 2;
    ctx.r7.u64 = REX_LOAD_U32(ctx.r9.u32 + 19068);
    CallWidgetReader(ctx.r7.u32, 0x82BC3C88);
    ctx.r3.u64 = ctx.r31.u64;
  }

  void DispatchIndexedWidgetReferences() const {
    Enter(__savegprlr_23, 0x82BC3DD0, 160);
    ctx.r25.u64 = ctx.r4.u64;
    ctx.r24.u64 = ctx.r5.u64;
    ctx.r23.u64 = ctx.r6.u64;
    ctx.r26.u64 = ctx.r3.u64 + 4;
    const auto objects = fable2_ui_indexed_widget_reference_span(base, ctx.r26.u32);
    ctx.r11.u64 = objects.bytes;
    ctx.r28.s64 = static_cast<int32_t>(objects.storage);
    ctx.r10.u64 = objects.end;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, ctx.r10.u32, ctx.xer);
    while (!ctx.cr6.eq) {
      DispatchIndexedWidgetReference();
      AdvanceIndexedWidgetReference(ctx.r26.u32, ctx.r28);
    }
    Leave(__restgprlr_23, 160);
  }

  void DispatchIndexedWidgetReference() const {
    ctx.r3.u64 = fable2_ui_indexed_word(base, ctx.r28.u32, 0);
    CallIndexedWidgetReference(12, 0x82BC3E14);
    ctx.r31.u64 = ctx.r3.u64;
    const auto services = fable2_ui_widget_virtual_method(base, ctx.r31.u32, 56);
    ctx.r9.u64 = services.table;
    ctx.r8.u64 = services.method;
    CallWidgetReader(ctx.r8.u32, 0x82BC3E28);
    ctx.r30.u64 = ctx.r3.u64;
    const auto count = fable2_ui_widget_virtual_method(base, ctx.r30.u32, 4);
    ctx.r7.u64 = count.table;
    ctx.r6.u64 = count.method;
    CallWidgetReader(ctx.r6.u32, 0x82BC3E3C);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r29.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r27.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) return;
    do {
      ctx.r5.u64 = 0;
      ctx.r4.u64 = ctx.r29.u64;
      ctx.r3.u64 = ctx.r30.u64;
      CallIndexedWidgetReference(12, 0x82BC3E68);
      ctx.r5.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r9.u64 = 1;
        ctx.r8.u64 = 1;
        ctx.r7.u64 = ctx.r23.u64;
        ctx.r6.u64 = ctx.r24.u64;
        ctx.r4.u64 = ctx.r25.u64;
        ctx.r3.u64 = ctx.r31.u64;
        CallIndexedWidgetReference(24, 0x82BC3E9C);
      }
      ++ctx.r29.u64;
      ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r27.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void DestroyIndexedCollections() const {
    Enter(__savegprlr_21, 0x82BBDF40, 176);
    ctx.r24.u64 = ctx.r3.u64;
    ctx.r26.u64 = 0;
    DropIndexedLabels();
    DropIndexedRows();
    ReleaseCollectionBacking(ctx.r24.u64 + 104, ctx.r31, ctx.r30, 0x82BBE1B4, 0x82BBE1C0);
    ReleaseCollectionBacking(ctx.r24.u64 + 56, ctx.r31, ctx.r30, 0x82BBE1DC, 0x82BBE1E8);
    ReleaseCollectionBacking(ctx.r24.u64 + 8, ctx.r31, ctx.r30, 0x82BBE204, 0x82BBE210);
    Leave(__restgprlr_21, 176);
  }

  void DropIndexedLabels() const {
    ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r24.u32, 48);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    ctx.r29.u64 = ctx.r24.u64 + 8;
    ctx.r27.u64 = ctx.r11.u64;
    do {
      PopIndexedChild(ctx.r29.u32, ctx.r28);
      ctx.r31.u64 = fable2_ui_indexed_word(base, ctx.r28.u32, 12);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        DropIndexedLabelString();
        ctx.r31.u64 = fable2_ui_indexed_word(base, ctx.r28.u32, 12);
        ReleaseIndexedStorage(ctx.r31.u64, 8, 0x82BBDFBC, 0x82BBDFC8);
      }
      ReleaseIndexedStorage(ctx.r28.u64, 16, 0x82BBDFCC, 0x82BBDFD8);
    } while (ContinueIndexedRelease(ctx.r27));
  }

  void DropIndexedLabelString() const {
    ctx.r30.u64 = fable2_ui_indexed_word(base, ctx.r31.u32, 0);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = fable2_ui_pool_string_capacity(base, ctx.r31.u32, 0).available;
      ctx.r25.u64 = ctx.r11.u64 + 1;
      ReleaseIndexedStorage(ctx.r30.u64, ctx.r25.u64, 0x82BBDF9C, 0x82BBDFA8);
      fable2_ui_clear_pool_string(base, ctx.r31.u32);
    }
  }

  void DropIndexedRows() const {
    ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r24.u32, 96);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    ctx.r22.u64 = ctx.r24.u64 + 56;
    ctx.r23.u64 = ctx.r11.u64;
    do {
      PopIndexedChild(ctx.r22.u32, ctx.r31);
      ReleaseIndexedChildren(ctx.r31.u32, 36, ctx.r28, 0x82BBE038, 0x82BBE044);
      ReleaseIndexedChildren(ctx.r31.u32, 84, ctx.r28, 0x82BBE07C, 0x82BBE088);
      DropIndexedNestedRows();
      ReleaseCollectionBacking(ctx.r31.u64 + 100, ctx.r30, ctx.r29, 0x82BBE124, 0x82BBE130);
      ReleaseCollectionBacking(ctx.r31.u64 + 52, ctx.r30, ctx.r29, 0x82BBE14C, 0x82BBE158);
      ReleaseCollectionBacking(ctx.r31.u64 + 4, ctx.r30, ctx.r29, 0x82BBE174, 0x82BBE180);
      ReleaseIndexedStorage(ctx.r31.u64, 148, 0x82BBE18C, 0x82BBE198);
    } while (ContinueIndexedRelease(ctx.r23));
  }

  void DropIndexedNestedRows() const {
    ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r31.u32, 140);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    ctx.r27.u64 = ctx.r26.u64;
    ctx.r25.u64 = ctx.r11.u64;
    bool more;
    do {
      const auto slot = fable2_ui_read_indexed_child(base, ctx.r31.u32, 132, ctx.r27.u32);
      ctx.r11.u64 = slot.storage;
      ctx.r28.u64 = slot.child;
      ReleaseIndexedChildren(ctx.r28.u32, 40, ctx.r21, 0x82BBE0DC, 0x82BBE0E8);
      ReleaseIndexedStorage(ctx.r28.u64, 8, 0x82BBE0F8, 0x82BBE104);
      more = ContinueIndexedRelease(ctx.r25);
      ctx.r27.u64 += 4;
    } while (more);
  }

  void PopIndexedChild(uint32_t collection, PPCRegister& child) const {
    const auto popped = fable2_ui_pop_indexed_child(base, collection);
    ctx.r11.u64 = popped.last;
    ctx.r10.u64 = popped.storage;
    ctx.r9.u64 = popped.offset;
    child.u64 = popped.child;
  }

  void ReleaseIndexedChildren(uint32_t object, uint32_t field, PPCRegister& child,
                              uint32_t pool, uint32_t release) const {
    ctx.r11.u64 = fable2_ui_indexed_word(base, object, field + 8);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    ctx.r30.u64 = ctx.r26.u64;
    ctx.r29.u64 = ctx.r11.u64;
    bool more;
    do {
      const auto slot = fable2_ui_read_indexed_child(base, object, field, ctx.r30.u32);
      ctx.r11.u64 = slot.storage;
      ctx.r10.u64 = slot.child;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        child.u64 = ctx.r10.u32;
        ReleaseIndexedStorage(child.u64, 8, pool, release);
      }
      more = ContinueIndexedRelease(ctx.r29);
      ctx.r30.u64 += 4;
    } while (more);
  }

  bool ContinueIndexedRelease(PPCRegister& entries) const {
    ctx.xer.ca = entries.u32 > 0;
    --entries.u64;
    ctx.cr0.compare<int32_t>(entries.s32, 0, ctx.xer);
    return !ctx.cr0.eq;
  }

  void ReleaseCollectionBacking(uint64_t collection, PPCRegister& capacity, PPCRegister& storage,
                                uint32_t pool, uint32_t release) const {
    ctx.r11.u64 = collection;
    const auto backing = fable2_ui_begin_indexed_collection_release(base, ctx.r11.u32);
    capacity.u64 = backing.capacity;
    storage.u64 = backing.storage;
    ReleaseIndexedStorage(storage.u64, capacity.u32 * 4u, pool, release);
    fable2_ui_finish_indexed_collection_release(base, static_cast<uint32_t>(collection));
  }

  void ReleaseIndexedStorage(uint64_t address, uint64_t bytes, uint32_t pool, uint32_t release) const {
    Call(GetSingleton_82BA8718, pool);
    ctx.r4.u64 = address;
    ctx.r5.u64 = bytes;
    Call(ProcessIndexedRegion_82BA9068, release);
  }

  void ReadIndexedRecord() const {
    Enter(__savegprlr_28, 0x82BAFB60, 128);
    ctx.r10.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    const auto walked = fable2_ui_walk_indexed_records(base, ctx.r3.u32, ctx.r10.u64);
    ctx.r11.u64 = walked.record;
    ctx.r10.u64 = walked.remaining;
    if (walked.moved) {
      ctx.xer.ca = true;
      ctx.cr0.compare<int32_t>(0, 0, ctx.xer);
      ctx.r9.u64 = walked.stride;
    }
    ctx.r29.u64 = ctx.r11.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      CopyIndexedRecordItems();
    }
    ctx.r3.u64 = fable2_ui_indexed_word(base, ctx.r29.u32, 0);
    Leave(__restgprlr_28, 128);
  }

  void CopyIndexedRecordItems() const {
    ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r29.u32, 4);
    ctx.r30.u64 = ctx.r11.u64 + 8;
    ctx.r31.u64 = 0;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    do {
      ctx.r11.u64 = fable2_ui_indexed_word(base, ctx.r30.u32, 0);
      ctx.r4.u64 = ctx.r1.u64 + 80;
      ctx.r3.u64 = ctx.r28.u64;
      REX_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
      Call(sub_82BAFBE8, 0x82BAFBC4);
      ctx.r10.u64 = fable2_ui_indexed_word(base, ctx.r29.u32, 4);
      ++ctx.r31.u64;
      ctx.r30.u64 += 4;
      ctx.cr6.compare<int32_t>(ctx.r31.s32, ctx.r10.s32, ctx.xer);
    } while (ctx.cr6.lt);
  }

  void AppendRecordValue(uint32_t resize_resume) const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    const auto old = fable2_ui_indexed_buffer_state(base, ctx.r31.u32);
    ctx.r11.u64 = old.capacity;
    ctx.r10.u64 = old.count;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = ctx.r11.s32;
      ctx.fpscr.disableFlushMode();
      const auto growth = fable2_ui_indexed_growth(base, ctx.r31.u32, ctx.r11.s32);
      ctx.f0.f64 = growth.scale;
      ctx.r5.u64 = 0;
      REX_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
      ctx.f13.u64 = ctx.r11.u64;
      ctx.f12.f64 = static_cast<double>(ctx.f13.s64);
      ctx.f11.f64 = growth.capacity_float;
      ctx.f10.f64 = growth.scaled_capacity;
      ctx.f9.s64 = growth.truncated_capacity;
      REX_STORE_U64(ctx.r1.u32 + 80, ctx.f9.u64);
      ctx.r11.u64 = ctx.f9.u32;
      ctx.r4.u64 = growth.reservation;
      Call(ProcessAndClearIndexedRegion_82BBF648, resize_resume);
    }
    const auto appended = fable2_ui_append_indexed_value(base, ctx.r31.u32, ctx.r30.u32);
    ctx.r8.u64 = appended.previous_offset;
    ctx.r9.u64 = appended.storage;
    ctx.r10.u64 = appended.offset;
    ctx.r11.u64 = appended.count;
    ctx.r7.u64 = ctx.r11.u64 + 1;
    ctx.r3.u64 = appended.address;
    LeaveInline(112, true);
  }

  void AppendRecordName() const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r4.u64;
    Call(HashCstring_82188CF0, 0x82BB3E5C);
    ctx.r11.u64 = fable2_ui_prepare_named_index(base, ctx.r31.u32, ctx.r1.u32, ctx.r3.u32);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r11.u64 + 104;
    Call(ProcessFloatToInt_82BAE368, 0x82BB3E70);
    LeaveInline(112, false);
  }

  void SearchRecordName(bool pointed_records, uint32_t hash_resume) const {
    const uint32_t frame_bytes = pointed_records ? 96 : 112;
    EnterInline(frame_bytes, !pointed_records);
    if (pointed_records) {
      ctx.r31.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r4.u64;
    } else {
      ctx.r30.u64 = ctx.r5.u64;
      Call(sub_82BBD848, 0x82BBD2E4);
      ctx.r31.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r30.u64;
    }
    Call(HashCstring_82188CF0, hash_resume);
    const auto result = fable2_ui_find_indexed_hash(base, ctx.r31.u32, ctx.r3.u32,
                                                    pointed_records);
    ctx.r9.u64 = result.count;
    ctx.r10.u64 = result.index;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (ctx.cr6.gt) {
      ctx.r11.u64 = result.cursor;
      ctx.r8.u64 = result.element;
      if (pointed_records) {
        ctx.r7.u64 = result.hash;
      }
      if (result.found) {
        ctx.cr6.compare<uint32_t>(result.hash, ctx.r3.u32, ctx.xer);
      } else {
        ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r9.s32, ctx.xer);
      }
    }
    ctx.r3.s64 = result.found ? result.index : int64_t{-1};
    LeaveInline(frame_bytes, !pointed_records);
  }

  void AppendIndexedValue() const {
    Enter(__savegprlr_26, 0x82BAFBF0, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    const auto old = fable2_ui_indexed_buffer_state(base, ctx.r31.u32);
    ctx.r10.u64 = old.count;
    ctx.r11.u64 = old.capacity;
    ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r11.s32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r10.s64 = ctx.r11.s32;
      ctx.fpscr.disableFlushMode();
      const auto growth = fable2_ui_indexed_growth(base, ctx.r31.u32, ctx.r11.s32);
      ctx.f0.f64 = growth.scale;
      REX_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
      ctx.f13.u64 = ctx.r10.u64;
      ctx.f12.f64 = static_cast<double>(ctx.f13.s64);
      ctx.f11.f64 = growth.capacity_float;
      ctx.f10.f64 = growth.scaled_capacity;
      ctx.f9.s64 = growth.truncated_capacity;
      REX_STORE_U64(ctx.r1.u32 + 80, ctx.f9.u64);
      ctx.r10.u64 = ctx.f9.u32;
      ctx.r30.u64 = growth.reservation;
      ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
      if (ctx.cr6.gt) {
        GrowIndexedBuffer();
      }
    }
    const auto appended = fable2_ui_append_indexed_value(base, ctx.r31.u32, ctx.r29.u32);
    ctx.r8.u64 = appended.previous_offset;
    ctx.r10.u64 = appended.storage;
    ctx.r11.u64 = appended.count;
    ctx.r9.u64 = appended.offset;
    ctx.r7.u64 = ctx.r11.u64 + 1;
    ctx.r3.u64 = appended.address;
    Leave(__restgprlr_26, 144);
  }

  void GrowIndexedBuffer() const {
    ctx.r11.s64 = kDiagnosticStrings;
    ctx.r28.u64 = ctx.r30.u32 * 4u;
    ctx.r27.s64 = kDiagnosticStrings - 13456;
    AllocateIndexedStorage(ctx.r28.u32, 141, ctx.r31.u64, ctx.r27.u64, 0x82BAFC50, 0x82BAFC64);
    ctx.r5.u64 = ctx.r28.u64;
    ctx.r4.u64 = 0;
    ctx.r27.u64 = ctx.r3.u64;
    Call(MemSet_SdkRuntime_82CA3190, 0x82BAFC74);
    const auto occupied = fable2_ui_indexed_buffer_state(base, ctx.r31.u32);
    ctx.r10.u64 = occupied.count;
    ctx.r3.u64 = ctx.r27.u64;
    ctx.r4.u64 = occupied.storage;
    ctx.r5.u64 = occupied.count * 4u;
    Call(MemCpy_SdkRuntime_82CA2C60, 0x82BAFC88);
    const auto old = fable2_ui_indexed_buffer_state(base, ctx.r31.u32);
    ctx.r28.u64 = old.capacity;
    ctx.r26.u64 = old.storage;
    ReleaseIndexedStorage(ctx.r26.u64, old.capacity * 4u, 0x82BAFC94, 0x82BAFCA0);
    fable2_ui_set_indexed_backing(base, ctx.r31.u32, ctx.r27.u32, ctx.r30.u32);
  }

  void FormatDiagnostic(uint32_t resume) const {
    ctx.r4.u64 = 256;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(Serialize_82CA3EB8, resume);
  }

  void DispatchDiagnostic(uint32_t address, uint32_t resume) const {
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = 2;
    ctx.ctr.u64 = address;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(address);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)         \
  extern "C" REX_FUNC(symbol) {                          \
    if (fable2::functrace::enabled()) {                   \
      __imp__##symbol(ctx, base);                         \
      return;                                            \
    }                                                    \
    IndexedCall{{ctx, base}}.operation(__VA_ARGS__);         \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiIndexedValues.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
