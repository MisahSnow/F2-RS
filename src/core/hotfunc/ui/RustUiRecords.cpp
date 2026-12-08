#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"

#include <bit>

DECLARE_REX_FUNC(Free_SizeBucketed_Thunk_8221BE68);
DECLARE_REX_FUNC(Free_Thunk_824FE010);

namespace {

struct FieldChange {
  uint32_t previous;
  uint64_t current;
};

struct AppendResult {
  uint32_t tested;
  uint32_t owner;
  uint32_t previous_tail;
  uint32_t tail_after_link;
  uint64_t count;
  bool owner_was_set;
  bool used_existing_tail;
};

struct UnlinkResult {
  uint32_t owner;
  uint32_t previous;
  uint32_t next;
};

struct RotationResult {
  uint32_t pivot;
  uint32_t parent;
  uint32_t previous_child;
};

struct RecordComparison {
  uint32_t matched;
  int32_t difference;
  uint32_t right_byte;
  uint32_t left_word;
  uint32_t right_word;
};

struct FindRecordResult {
  uint64_t index;
  uint64_t address;
  uint32_t tested;
};

struct FindLinkResult {
  uint64_t node;
  uint64_t start;
  uint32_t tested;
  bool tested_key;
};

struct TextComparison {
  uint64_t right_advance;
  int32_t difference;
  uint32_t right_byte;
  bool stopped_at_null;
};

struct TreeSearch {
  uint32_t candidate;
  uint32_t nil_flag;
  uint32_t key;
  bool visited_nodes;
};

struct QuotaDebit {
  uint64_t grant;
  uint64_t remainder;
  uint64_t second_capacity;
  uint64_t second_taken;
  uint64_t used_before;
  uint64_t used_after;
};

struct QuotaCredit {
  uint64_t accepted;
  uint64_t available;
  uint64_t unused;
  uint64_t used_before;
  uint64_t first_before;
  uint64_t first_after;
};

extern "C" {
uint32_t fable2_ui_read_property(const uint8_t*, bool);
void fable2_ui_write_property(uint8_t*, uint32_t, bool);
uint16_t fable2_ui_read_half(const uint8_t*);
uint32_t fable2_ui_indexed_offset(uint32_t, uint32_t);
uint32_t fable2_ui_copy_property(const uint8_t*, uint8_t*);
FieldChange fable2_ui_update_flags(uint8_t*, uint64_t, bool);
FieldChange fable2_ui_change_counter(uint8_t*, int32_t);
FieldChange fable2_ui_write_flagged_properties(uint8_t*, uint32_t, uint8_t*, uint32_t, bool,
                                               uint8_t*, uint32_t, bool);
AppendResult fable2_ui_append_link(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
UnlinkResult fable2_ui_unlink_node(uint8_t*, uint32_t, uint32_t, uint32_t);
RotationResult fable2_ui_rotate_tree(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
RecordComparison fable2_ui_compare_records(uint8_t*, uint32_t, uint32_t);
void fable2_ui_store_vector(uint8_t*, const uint8_t*);
void fable2_ui_copy_vector(const uint8_t*, uint8_t*, uint8_t*);
double fable2_ui_read_float(const uint8_t*);
double fable2_ui_expand_float(uint32_t);
void fable2_ui_store_float(uint8_t*, double);
uint32_t fable2_ui_float_bits(double);
bool fable2_ui_bounded_float(double, double, bool);
bool fable2_ui_lookup_code_valid(int32_t);
uint64_t fable2_ui_format_pair_offset(uint32_t, bool);
void fable2_ui_init_layout_table(uint8_t*, uint32_t);
FindRecordResult fable2_ui_find_record(uint8_t*, uint32_t, uint32_t, uint32_t);
FindLinkResult fable2_ui_find_link(uint8_t*, uint32_t, uint32_t, uint64_t);
void fable2_ui_clear_record_words(uint8_t*, uint32_t, uint32_t);
void fable2_ui_append_record(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
bool fable2_ui_release_descriptor(uint8_t*, uint32_t, uint32_t);
TextComparison fable2_ui_compare_text(uint8_t*, uint32_t, uint32_t);
TreeSearch fable2_ui_tree_bound(uint8_t*, uint32_t, uint32_t, uint32_t, bool);
QuotaDebit fable2_ui_debit_quota(uint8_t*, uint32_t, uint64_t);
QuotaCredit fable2_ui_credit_quota(uint8_t*, uint32_t, uint64_t);
}

struct UiRecords {
  PPCContext& ctx;
  uint8_t* base;

  uint8_t* Field(uint32_t address, uint32_t offset = 0) const {
    const uint32_t effective = address + offset;
    return REX_RAW_ADDR(effective);
  }

  uint32_t Word(uint32_t address, uint32_t offset = 0) const {
    return fable2_ui_read_property(Field(address, offset), false);
  }

  void Write(uint32_t address, uint32_t offset, uint32_t value) const {
    fable2_ui_write_property(Field(address, offset), value, false);
  }

  void AppendLink(uint32_t offset, bool count) const {
    const auto result = fable2_ui_append_link(base, ctx.r3.u32, ctx.r4.u32, offset, count);
    ctx.r11.u64 = ctx.r4.u64 + offset;
    ctx.cr6.compare<uint32_t>(result.tested, 0, ctx.xer);
    if (count) {
      ctx.r9.u64 = result.owner;
    }
    if (count && result.owner_was_set) {
      ctx.r10.u64 = result.count;
    } else {
      ctx.r10.u64 = result.tested;
    }
    if (result.used_existing_tail) {
      ctx.r8.u64 = result.tail_after_link;
      ctx.r9.u64 = 0;
      ctx.r10.u64 = result.previous_tail;
    }
  }

  void Unlink(uint32_t offset) const {
    const auto result = fable2_ui_unlink_node(base, ctx.r3.u32, ctx.r4.u32, offset);
    ctx.r8.u64 = ctx.r4.u64 + offset;
    ctx.cr6.compare<uint32_t>(result.owner, ctx.r3.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = result.owner;
      return;
    }
    ctx.r11.u64 = result.previous;
    ctx.r10.u64 = result.next;
    ctx.r9.u64 = 0;
    ctx.cr6.compare<uint32_t>(result.next, 0, ctx.xer);
  }

  void RotateTree(uint32_t nil_flag, bool left) const {
    const auto result = fable2_ui_rotate_tree(base, ctx.r3.u32, ctx.r4.u32, nil_flag, left);
    ctx.r11.u64 = result.pivot;
    ctx.r10.u64 = result.parent;
    ctx.r9.u64 = result.previous_child;
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, result.previous_child, ctx.xer);
  }

  void CompareRecords(bool invert) const {
    const auto result = fable2_ui_compare_records(base, ctx.r3.u32, ctx.r4.u32);
    ctx.r7.u64 = result.right_byte;
    ctx.r8.u64 = ctx.r3.u64 + 12;
    ctx.r9.s64 = result.difference;
    ctx.r10.u64 = ctx.r4.u64 + result.matched;
    ctx.r11.u64 = ctx.r3.u64 + result.matched;
    ctx.cr0.compare<int32_t>(result.difference, 0, ctx.xer);
    ctx.cr6.compare<int32_t>(result.difference, 0, ctx.xer);
    bool equal = false;
    if (result.matched == 12) {
      ctx.r11.u64 = result.left_word;
      ctx.r10.u64 = result.right_word;
      ctx.r9.u64 = ctx.r10.u64 - ctx.r11.u64;
      ctx.r8.u64 = std::countl_zero(ctx.r9.u32);
      equal = result.left_word == result.right_word;
    }
    if (invert) {
      ctx.r11.u64 = equal;
      ctx.r10.u64 = std::countl_zero(ctx.r11.u32);
    }
    ctx.r3.u64 = equal != invert;
  }

  void StoreLayout() const {
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r10.u64 = 592;
    ctx.r9.u64 = 608;
    ctx.r8.u64 = 624;
    ctx.r3.u64 = 1;
    ctx.fpscr.disableFlushMode();
    fable2_ui_store_float(Field(ctx.r11.u32, 640), ctx.f1.f64);
    fable2_ui_store_vector(Vector(ctx.r11.u32 + 592), ctx.v1.u8);
    fable2_ui_store_vector(Vector(ctx.r11.u32 + 608), ctx.v2.u8);
    fable2_ui_store_vector(Vector(ctx.r11.u32 + 624), ctx.v3.u8);
  }

  void CopyFirstLayoutVector() const {
    ctx.r11.u64 = Word(ctx.r3.u32, 8);
    ctx.r10.u64 = 592;
    ctx.r3.u64 = 1;
    fable2_ui_copy_vector(Vector(ctx.r11.u32 + 592), Vector(ctx.r4.u32), ctx.v63.u8);
  }

  void CopyLayout() const {
    CopyFirstLayoutVector();
    ctx.r9.u64 = 608;
    ctx.r8.u64 = 624;
    fable2_ui_copy_vector(Vector(ctx.r11.u32 + 608), Vector(ctx.r5.u32), ctx.v62.u8);
    fable2_ui_copy_vector(Vector(ctx.r11.u32 + 624), Vector(ctx.r6.u32), ctx.v61.u8);
    ctx.fpscr.disableFlushMode();
    const uint32_t bits = Word(ctx.r11.u32, 640);
    ctx.f0.f64 = fable2_ui_expand_float(bits);
    Write(ctx.r7.u32, 0, bits);
  }

  uint8_t* Vector(uint32_t address) const {
    return Field(address & ~0xFu);
  }

  void SetFloat() const {
    ctx.fpscr.disableFlushMode();
    const auto flags = fable2_ui_write_flagged_properties(
        Field(ctx.r3.u32), 128, Field(ctx.r3.u32, 52), fable2_ui_float_bits(ctx.f1.f64),
        false, nullptr, 0, false);
    ctx.r11.u64 = flags.previous;
    ctx.r10.u64 = flags.current;
  }

  void SetBoundedFloat() const {
    ctx.r11.s64 = -2113929216;
    const auto flags = fable2_ui_update_flags(Field(ctx.r3.u32), 64, false);
    ctx.r10.u64 = flags.previous;
    ctx.r9.u64 = flags.current;
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_read_float(Field(ctx.r11.u32, 3084));
    bool use_bound = fable2_ui_bounded_float(ctx.f1.f64, ctx.f0.f64, true);
    if (!use_bound) {
      ctx.f0.f64 = fable2_ui_read_float(Field(ctx.r11.u32, 3080));
      use_bound = fable2_ui_bounded_float(ctx.f1.f64, ctx.f0.f64, false);
    }
    ctx.cr6.compare(ctx.f1.f64, ctx.f0.f64);
    fable2_ui_store_float(Field(ctx.r3.u32, 48), use_bound ? ctx.f0.f64 : ctx.f1.f64);
  }

  void InitializeFloatPair() const {
    ctx.r11.u64 = 0;
    ctx.fpscr.disableFlushMode();
    fable2_ui_store_float(Field(ctx.r3.u32, 4), ctx.f1.f64);
    fable2_ui_store_float(Field(ctx.r3.u32, 8), ctx.f2.f64);
    fable2_ui_write_property(Field(ctx.r3.u32, 165), ctx.r6.u8, true);
    Write(ctx.r3.u32, 12, 0);
  }

  void InitializeTable() const {
    fable2_ui_init_layout_table(base, ctx.r3.u32);
    ctx.r4.u64 = 32768;
    ctx.r5.u64 = 24576;
    ctx.r6.u64 = 262144;
    ctx.r7.u64 = 0;
    ctx.r8.u64 = 8;
    ctx.r9.u64 = 80;
    ctx.r10.u64 = 6;
    ctx.r11.u64 = 2;
  }

  void ReadFormatPair() const {
    const uint16_t flags = fable2_ui_read_half(Field(ctx.r4.u32, 28));
    const bool has_header = (flags & 1) != 0;
    ctx.cr6.compare<uint32_t>(has_header, 0, ctx.xer);
    ctx.r11.u64 = ctx.r4.u64 + fable2_ui_format_pair_offset(ctx.r5.u32, has_header);
    ctx.r10.u64 = Word(ctx.r11.u32);
    ctx.r9.u64 = ctx.r10.u32 >> 5;
    Write(ctx.r6.u32, 0, ctx.r9.u32);
    ctx.r8.u64 = fable2_ui_copy_property(Field(ctx.r11.u32, 4), Field(ctx.r7.u32));
  }

  void LookupCode() const {
    const int32_t index = ctx.r4.s32;
    if (!fable2_ui_lookup_code_valid(index)) {
      ctx.cr6.compare<int32_t>(index, index < 0 ? 0 : 145, ctx.xer);
      ctx.r3.u64 = 0;
      return;
    }
    const uint8_t alternate = ctx.r5.u8;
    ctx.r11.s64 = -2093875200;
    ctx.r10.u64 = fable2_ui_indexed_offset(index, 4);
    ctx.r9.s64 = ctx.r11.s64 + (alternate == 0 ? 5536 : 6120);
    ctx.cr6.compare<uint32_t>(alternate, 0, ctx.xer);
    ctx.r3.u64 = Word(ctx.r9.u32, ctx.r10.u32);
  }

  void ReadTable() const {
    ctx.r11.u64 = fable2_ui_indexed_offset(ctx.r3.u32 + 535953408u, 4);
    ctx.r3.u64 = Word(ctx.r11.u32);
  }

  void ChildOrDefault() const {
    ctx.r11.u64 = Word(ctx.r3.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = -2113339392;
      ctx.r3.s64 = ctx.r11.s64 + 63;
    } else {
      ctx.r3.u64 = Word(ctx.r11.u32);
    }
  }

  void EmptyChildRange(bool compare_limit) const {
    ctx.r11.u64 = Word(ctx.r3.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    ctx.r3.u64 = 1;
    if (ctx.cr6.eq) {
      return;
    }
    const uint32_t child = Word(ctx.r11.u32);
    if (compare_limit) {
      ctx.r11.u64 = child;
      ctx.r10.u64 = Word(child, 256);
      ctx.r9.u64 = Word(child, 268);
      ctx.r8.u64 = ctx.r10.u64 - ctx.r9.u64;
      ctx.r7.u64 = std::countl_zero(ctx.r8.u32);
      ctx.r3.u64 = ctx.r10.u32 == ctx.r9.u32;
    } else {
      ctx.r11.u64 = Word(child, 268);
      ctx.r10.u64 = std::countl_zero(ctx.r11.u32);
      ctx.r3.u64 = ctx.r11.u32 == 0;
    }
  }

  void FindRecord() const {
    ctx.r10.u64 = ctx.r3.u64;
    ctx.r3.s64 = -1;
    ctx.r11.u64 = 0;
    ctx.r9.u64 = Word(ctx.r10.u32, 12);
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    const auto result = fable2_ui_find_record(base, Word(ctx.r10.u32, 8), ctx.r9.u32, ctx.r4.u32);
    ctx.r11.u64 = result.index;
    ctx.r10.u64 = result.address;
    ctx.r8.u64 = result.tested;
    if (result.index < ctx.r9.u32) {
      ctx.r3.u64 = result.index;
      ctx.cr6.compare<uint32_t>(result.tested, ctx.r4.u32, ctx.xer);
    } else {
      ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r9.s32, ctx.xer);
    }
  }

  void FindLink() const {
    const auto result = fable2_ui_find_link(base, ctx.r3.u32, ctx.r4.u32, ctx.r5.u64);
    ctx.r3.u64 = result.node;
    ctx.r5.u64 = result.start;
    if (result.tested_key) {
      ctx.r11.u64 = result.tested;
    }
    if (result.node == 0) {
      ctx.cr6.compare<uint32_t>(0, 0, ctx.xer);
    } else {
      ctx.cr6.compare<uint32_t>(result.tested, ctx.r4.u32, ctx.xer);
    }
  }

  void ClearTwoBlocks() const {
    ctx.r9.s64 = -2092367872;
    auto* counter = Field(ctx.r9.u32, 28560);
    fable2_ui_clear_record_words(base, ctx.r3.u32, 16);
    ctx.r10.u64 = fable2_ui_change_counter(counter, 64).current;
    fable2_ui_clear_record_words(base, ctx.r3.u32 + 64, 16);
    ctx.r11.u64 = fable2_ui_change_counter(counter, 64).current;
  }

  void AppendEmpty() const {
    ctx.r10.u64 = ctx.r3.u64;
    ctx.r8.u64 = 0;
    ctx.r3.u64 = 1;
    ctx.r9.u64 = Word(ctx.r10.u32, 8);
    fable2_ui_append_record(base, ctx.r9.u32, 0, 0, false);
    const auto cursor = fable2_ui_change_counter(Field(ctx.r10.u32, 8), 8);
    ctx.r11.u64 = cursor.previous;
    ctx.r7.u64 = cursor.current;
  }

  void AppendPair() const {
    ctx.r10.u64 = ctx.r3.u64;
    ctx.r3.u64 = 1;
    ctx.r11.u64 = Word(ctx.r10.u32, 16);
    ctx.r9.u64 = Word(ctx.r10.u32, 8);
    ctx.r8.u64 = fable2_ui_copy_property(Field(ctx.r11.u32, 92), Field(ctx.r9.u32));
    ctx.r7.u64 = fable2_ui_copy_property(Field(ctx.r11.u32, 96), Field(ctx.r9.u32, 4));
    const auto cursor = fable2_ui_change_counter(Field(ctx.r10.u32, 8), 8);
    ctx.r11.u64 = cursor.previous;
    ctx.r6.u64 = cursor.current;
  }

  void AppendFloat() const {
    ctx.r10.u64 = ctx.r3.u64;
    ctx.r9.s64 = -2113273856;
    ctx.r7.u64 = 3;
    ctx.r3.u64 = 1;
    ctx.r8.u64 = Word(ctx.r10.u32, 8);
    ctx.fpscr.disableFlushMode();
    const uint32_t bits = Word(ctx.r9.u32, -27468);
    ctx.f0.f64 = fable2_ui_expand_float(bits);
    fable2_ui_append_record(base, ctx.r8.u32, bits, 3, true);
    const auto cursor = fable2_ui_change_counter(Field(ctx.r10.u32, 8), 8);
    ctx.r11.u64 = cursor.previous;
    ctx.r6.u64 = cursor.current;
  }

  void AppendOwner() const {
    ctx.r10.u64 = 8;
    const uint32_t cursor_address = Word(ctx.r3.u32, 8);
    fable2_ui_append_record(base, cursor_address, ctx.r3.u32, ctx.r10.u32, true);
    ctx.r9.u64 = Word(ctx.r3.u32, 16);
    const auto cursor = fable2_ui_change_counter(Field(ctx.r3.u32, 8), 8);
    ctx.r11.u64 = cursor.previous;
    ctx.r8.u64 = cursor.current;
    ctx.r7.u64 = Word(ctx.r9.u32, 100);
    ctx.r6.u64 = ctx.r3.u64 - ctx.r7.u64;
    ctx.r5.u64 = std::countl_zero(ctx.r6.u32);
    ctx.r4.u64 = ctx.r6.u32 == 0;
    ctx.r3.u64 = ctx.r4.u32 == 0;
  }

  void CompareText() const {
    ctx.r11.u64 = fable2_ui_read_half(Field(ctx.r3.u32, 4));
    ctx.r10.u64 = fable2_ui_read_half(Field(ctx.r4.u32, 4));
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = 0;
      return;
    }
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 1;
      return;
    }
    ctx.r10.u64 = Word(ctx.r4.u32);
    if (ctx.r10.u32 == 0) {
      ctx.r10.s64 = -2113929216 + 3224;
    }
    const auto result = fable2_ui_compare_text(base, Word(ctx.r3.u32), ctx.r10.u32);
    ctx.r10.u64 += result.right_advance;
    ctx.r9.s64 = result.difference;
    ctx.r8.u64 = result.right_byte;
    ctx.cr6.compare<int32_t>(result.stopped_at_null ? 0 : result.difference, 0, ctx.xer);
    ctx.r11.u64 = std::countl_zero(ctx.r9.u32);
    ctx.r3.u64 = result.difference == 0;
  }

  void FindTreeKey(uint32_t nil_flag) const {
    const auto search = fable2_ui_tree_bound(base, Word(ctx.r4.u32, 4), ctx.r5.u32, nil_flag, false);
    if (search.visited_nodes) {
      ctx.r8.u64 = search.nil_flag;
      ctx.r9.u64 = search.key;
    } else {
      ctx.r9.u64 = search.nil_flag;
    }
    ctx.r10.u64 = search.candidate;
    ctx.r11.u64 = Word(ctx.r4.u32, 4);
    REX_STORE_U32(ctx.r1.u32 - 12, ctx.r10.u32);
    REX_STORE_U32(ctx.r1.u32 - 16, ctx.r4.u32);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r9.u64 = Word(ctx.r5.u32);
      ctx.r8.u64 = Word(ctx.r10.u32, 12);
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r8.u32, ctx.xer);
      if (!ctx.cr6.lt) {
        ctx.r11.u64 = ctx.r1.u64 - 16;
        ctx.r10.u64 = Word(ctx.r11.u32);
        ctx.r9.u64 = Word(ctx.r11.u32, 4);
        Write(ctx.r3.u32, 0, ctx.r10.u32);
        Write(ctx.r3.u32, 4, ctx.r9.u32);
        return;
      }
    }
    REX_STORE_U32(ctx.r1.u32 - 4, ctx.r11.u32);
    ctx.r11.u64 = ctx.r1.u64 - 8;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r4.u32);
    ctx.r9.u64 = Word(ctx.r11.u32, 4);
    ctx.r10.u64 = Word(ctx.r11.u32);
    Write(ctx.r3.u32, 0, ctx.r10.u32);
    Write(ctx.r3.u32, 4, ctx.r9.u32);
  }

  void FindTreeRange(uint32_t nil_flag) const {
    auto search = fable2_ui_tree_bound(base, Word(ctx.r4.u32, 4), ctx.r5.u32, nil_flag, true);
    if (search.visited_nodes) {
      ctx.r8.u64 = search.nil_flag;
    }
    const uint32_t head = Word(ctx.r4.u32, 4);
    REX_STORE_U32(ctx.r1.u32 - 12, search.candidate);
    REX_STORE_U32(ctx.r1.u32 - 16, ctx.r4.u32);
    search = fable2_ui_tree_bound(base, head, ctx.r5.u32, nil_flag, false);
    if (search.visited_nodes) {
      ctx.r8.u64 = search.nil_flag;
      ctx.r9.u64 = search.key;
    } else {
      ctx.r9.u64 = search.nil_flag;
    }
    ctx.cr6.compare<uint32_t>(search.nil_flag, 0, ctx.xer);
    ctx.r11.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
    REX_STORE_U32(ctx.r1.u32 - 12, search.candidate);
    REX_STORE_U32(ctx.r1.u32 - 16, ctx.r4.u32);
    ctx.r10.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
    REX_STORE_U64(ctx.r3.u32, ctx.r10.u64);
    REX_STORE_U64(ctx.r3.u32 + 8, ctx.r11.u64);
  }

  void DebitQuota() const {
    ctx.r11.u64 = Word(static_cast<uint32_t>(-2093809664), 19756);
    const auto change = fable2_ui_debit_quota(base, ctx.r11.u32, ctx.r3.u64);
    ctx.cr6.compare<uint32_t>(change.remainder, change.second_capacity, ctx.xer);
    ctx.r3.u64 = change.grant;
    ctx.r7.u64 = change.used_before;
    ctx.r8.u64 = change.second_taken;
    ctx.r9.u64 = change.used_after;
    ctx.r10.u64 = change.second_capacity - change.second_taken;
  }

  void CreditQuota() const {
    ctx.r11.u64 = Word(static_cast<uint32_t>(-2093809664), 19756);
    const auto change = fable2_ui_credit_quota(base, ctx.r11.u32, ctx.r3.u64);
    ctx.cr6.compare<uint32_t>(change.available, change.accepted, ctx.xer);
    ctx.r10.u64 = change.accepted;
    ctx.r9.u64 = change.unused;
    ctx.r8.u64 = change.first_before;
    ctx.r7.u64 = change.used_before;
    ctx.r6.u64 = change.first_after;
    ctx.r5.u64 = change.used_before - change.accepted;
  }

  void ReleaseDescriptor(int32_t upper, int32_t offset, uint32_t continuation,
                         PPCFunc* release) const {
    // The original heap still owns these objects. Keep the guest frame and
    // continuation for calls crossing back into that allocator.
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    const uint32_t frame = ctx.r1.u32 - 96;
    REX_STORE_U32(frame, ctx.r1.u32);
    ctx.r1.u32 = frame;
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = upper;
    ctx.r9.s64 = static_cast<int64_t>(upper) + offset;
    ctx.r10.u64 = fable2_ui_release_descriptor(Field(ctx.r31.u32), ctx.r9.u32, ctx.r4.u32);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.lr = continuation;
      release(ctx, base);
      ctx.r3.u64 = ctx.r31.u64;
    }
    ctx.r1.u64 += 96;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void ReleaseAndMark() const {
    const auto counter = fable2_ui_change_counter(Field(ctx.r3.u32, 8), -1);
    ctx.xer.ca = counter.previous != 0;
    ctx.r11.u64 = counter.current;
    ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr0.eq) {
      ctx.r11.u64 = Word(ctx.r3.u32, 4);
      const auto flags = fable2_ui_update_flags(Field(ctx.r11.u32, 16), 2, false);
      ctx.r10.u64 = flags.previous;
      ctx.r9.u64 = flags.current;
    }
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)             \
  DECLARE_REX_FUNC(symbol);                                   \
  extern "C" REX_FUNC(symbol) {                              \
    if (fable2::functrace::enabled()) {                       \
      __imp__##symbol(ctx, base);                             \
      return;                                                \
    }                                                        \
    UiRecords{ctx, base}.operation(__VA_ARGS__);              \
  }
#include "RustUiRecords.inc"
#undef UI_ENTRY

#endif
