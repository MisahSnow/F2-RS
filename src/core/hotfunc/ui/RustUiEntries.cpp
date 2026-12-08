#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"

#include <array>
#include <bit>
#include <cstddef>

namespace {

struct FieldChange {
  uint32_t previous;
  uint64_t current;
};

struct RecordIndex {
  int32_t value;
  bool rounded_down;
};

extern "C" {
uint32_t fable2_ui_read_property(const uint8_t*, bool);
void fable2_ui_write_property(uint8_t*, uint32_t, bool);
uint64_t fable2_ui_subobject_address(uint64_t, uint32_t);
uint32_t fable2_ui_indexed_offset(uint32_t, uint32_t);
uint64_t fable2_ui_position_difference(uint64_t, uint64_t);
RecordIndex fable2_ui_record_index(int32_t);
FieldChange fable2_ui_update_flags(uint8_t*, uint64_t, bool);
FieldChange fable2_ui_write_flagged_properties(uint8_t*, uint32_t, uint8_t*, uint32_t, bool,
                                               uint8_t*, uint32_t, bool);
FieldChange fable2_ui_change_counter(uint8_t*, int32_t);
bool fable2_ui_counter_is_nonnegative(int32_t);
FieldChange fable2_ui_bump_byte(uint8_t*, bool);
uint32_t fable2_ui_clear_if_equal(uint8_t*, uint32_t);
uint32_t fable2_ui_fill_empty(uint8_t*, uint32_t);
bool fable2_ui_index_in_range(uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_copy_property(const uint8_t*, uint8_t*);
void fable2_ui_init_properties(uint8_t* const*, const uint32_t*, size_t);
uint64_t fable2_ui_guarded_counter(uint8_t*, uint32_t, uint32_t, int32_t);
}

// Resolve guest addresses and restore the register side effects of each ABI.
// Property reads, writes, flag changes and counters use host pointers in Rust.
struct UiAdapter {
  PPCContext& ctx;
  uint8_t* base;

  uint8_t* Field(uint32_t address, uint32_t offset = 0) const {
    const uint32_t effective = address + offset;
    return REX_RAW_ADDR(effective);
  }

  uint32_t Word(uint32_t address, uint32_t offset) const {
    return fable2_ui_read_property(Field(address, offset), false);
  }

  void StoreWord(uint32_t address, uint32_t offset, uint32_t value) const {
    fable2_ui_write_property(Field(address, offset), value, false);
  }

  void Read(int bits, uint32_t address, uint32_t offset) const {
    ctx.r3.u64 = fable2_ui_read_property(Field(address, offset), bits == 8);
  }

  void Write(int bits, uint32_t address, uint32_t offset, uint32_t value) const {
    fable2_ui_write_property(Field(address, offset), value, bits == 8);
  }

  void Subobject(uint32_t offset) const {
    ctx.r3.u64 = fable2_ui_subobject_address(ctx.r3.u64, offset);
  }

  void GlobalAddress(int32_t upper, int32_t offset) const {
    ctx.r11.s64 = upper;
    ctx.r3.u64 = fable2_ui_subobject_address(ctx.r11.u64, static_cast<uint32_t>(offset));
  }

  void GlobalSwitch(int32_t upper, uint8_t value, uint32_t offset) const {
    ctx.r10.s64 = upper;
    ctx.r11.u64 = value;
    ctx.r3.u64 = 1;
    Write(8, ctx.r10.u32, offset, value);
  }

  void DefaultPointer(uint32_t address, uint32_t offset) const {
    ctx.r3.u64 = Word(address, offset);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      GlobalAddress(-2113929216, 3224);
    }
  }

  void BindDescriptor(int32_t upper, int32_t offset) const {
    ctx.r11.s64 = upper;
    ctx.r10.s64 = static_cast<int64_t>(upper) + offset;
    StoreWord(ctx.r3.u32, 0, ctx.r10.u32);
  }

  void ClearOutput(uint32_t status, uint32_t address) const {
    ctx.r11.u64 = 0;
    ctx.r3.u64 = status;
    StoreWord(address, 0, 0);
  }

  void SetByte(uint8_t value, uint32_t offset) const {
    ctx.r11.u64 = value;
    Write(8, ctx.r3.u32, offset, value);
  }

  void SetByteFlag(uint32_t offset, uint8_t mask) const {
    ctx.r11.u64 = fable2_ui_update_flags(Field(ctx.r3.u32, offset), mask, true).current;
  }

  void SetFlags(uint32_t offset, uint64_t mask) const {
    const auto flags = fable2_ui_update_flags(Field(ctx.r3.u32, offset), mask, false);
    ctx.r11.u64 = flags.previous;
    ctx.r10.u64 = flags.current;
  }

  void FlaggedValue(uint32_t offset, uint32_t mask, int bits) const {
    FlaggedProperties(offset, mask, bits == 8, nullptr, false);
  }

  void FlaggedPair(uint32_t first, uint32_t second, uint32_t mask) const {
    FlaggedProperties(first, mask, false, Field(ctx.r3.u32, second), false);
  }

  void FlaggedSwitch(uint32_t offset, uint32_t mask) const {
    ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
    FlaggedProperties(offset, mask, false, nullptr, true);
    if (ctx.cr6.eq) {
      // The guest mask clears only the low word of the duplicated old value.
      ctx.r10.u64 |= ctx.r11.u64 << 32;
    }
  }

  void FlaggedProperties(uint32_t offset, uint32_t mask, bool byte, uint8_t* second,
                         bool clear_when_zero) const {
    const auto flags = fable2_ui_write_flagged_properties(
        Field(ctx.r3.u32), mask, Field(ctx.r3.u32, offset), ctx.r4.u32, byte,
        second, ctx.r5.u32, clear_when_zero);
    ctx.r11.u64 = flags.previous;
    ctx.r10.u64 = flags.current;
  }

  void ObjectCounter(uint32_t offset, int32_t delta) const {
    ctx.r10.u64 = ctx.r3.u64;
    ctx.r3.u64 = 1;
    const auto change = fable2_ui_change_counter(Field(ctx.r10.u32, offset), delta);
    ctx.r11.u64 = change.previous;
    ctx.r9.u64 = change.current;
  }

  void GlobalCounter(int32_t upper, uint32_t offset, int32_t delta) const {
    ctx.r10.s64 = upper;
    ctx.r11.u64 = fable2_ui_change_counter(Field(ctx.r10.u32, offset), delta).current;
  }

  void FieldCounter(uint32_t offset, int32_t delta) const {
    ctx.r11.u64 = fable2_ui_change_counter(Field(ctx.r3.u32, offset), delta).current;
  }

  void GuardedCounter(int32_t delta) const {
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r3.u64 = 1;
    const uint32_t observed = Word(ctx.r11.u32, 12);
    ctx.r9.u64 = Word(ctx.r11.u32, 4);
    ctx.cr6.compare<uint32_t>(observed, ctx.r9.u32, ctx.xer);
    ctx.r10.u64 = fable2_ui_guarded_counter(Field(ctx.r11.u32, 8), observed, ctx.r9.u32, delta);
  }

  void ClearMatching(uint32_t offset) const {
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r3.u64 = 1;
    const uint32_t previous = fable2_ui_clear_if_equal(Field(ctx.r11.u32, offset), ctx.r4.u32);
    ctx.cr6.compare<uint32_t>(previous, ctx.r4.u32, ctx.xer);
    ctx.r10.u64 = ctx.cr6.eq ? 0 : previous;
  }

  void CounterIsNonnegative(uint32_t offset) const {
    ctx.r11.u64 = Word(ctx.r3.u32, offset);
    ctx.r10.u64 = std::countl_zero(ctx.r11.u32);
    ctx.r9.u64 = std::countl_zero(ctx.r10.u32);
    ctx.r8.u64 = ctx.r9.u32 >> 5;
    ctx.r3.u64 = fable2_ui_counter_is_nonnegative(ctx.r11.s32);
  }

  void BumpByte(uint32_t offset) const {
    const uint32_t reset_input = ctx.r5.u8;
    ctx.r11.u64 = ctx.r4.u64 + ctx.r3.u64;
    const auto change = fable2_ui_bump_byte(Field(ctx.r11.u32, offset), reset_input == 0);
    if (reset_input == 0) {
      ctx.cr6.compare<uint32_t>(reset_input, 0, ctx.xer);
    } else {
      ctx.cr6.compare<uint32_t>(change.previous, 255, ctx.xer);
    }
    ctx.r10.u64 = change.current;
  }

  void IndexedAddress(uint32_t offset) const {
    ctx.r11.u64 = Word(ctx.r3.u32, offset);
    ctx.r10.u64 = fable2_ui_indexed_offset(ctx.r4.u32, 8);
    ctx.r3.u64 = fable2_ui_subobject_address(ctx.r11.u64, ctx.r10.u32);
  }

  void PairIndexedAddress(uint32_t offset) const {
    ctx.r10.u64 = Word(ctx.r3.u32, offset);
    ctx.r11.u64 = fable2_ui_indexed_offset(ctx.r4.u32 + ctx.r5.u32, 32);
    ctx.r3.u64 = fable2_ui_subobject_address(ctx.r10.u64, ctx.r11.u32);
  }

  void IndexFromAddress(uint32_t offset) const {
    ctx.r11.u64 = Word(ctx.r3.u32, offset);
    ctx.r10.u64 = fable2_ui_position_difference(ctx.r4.u64, ctx.r11.u64);
    const auto index = fable2_ui_record_index(ctx.r10.s32);
    ctx.xer.ca = index.rounded_down;
    ctx.r3.s64 = index.value;
  }

  void ContainsIndex(uint32_t start_offset, uint32_t length_offset) const {
    const uint32_t start = Word(ctx.r3.u32, start_offset);
    const uint32_t index = ctx.r4.u32;
    ctx.cr6.compare<uint32_t>(index, start, ctx.xer);
    uint32_t length = 0;
    if (!ctx.cr6.lt) {
      length = Word(ctx.r3.u32, length_offset);
      ctx.r10.u64 = length;
      ctx.cr6.compare<uint32_t>(start + length, index, ctx.xer);
    }
    ctx.r11.u64 = fable2_ui_index_in_range(index, start, length);
    ctx.r3.u64 = ctx.r11.u64;
  }

  void Difference(uint32_t end, uint32_t start) const {
    ctx.r11.u64 = Word(end, 4);
    ctx.r10.u64 = Word(start, 4);
    ctx.r3.u64 = fable2_ui_position_difference(ctx.r11.u64, ctx.r10.u64);
  }

  void WritePair(uint32_t first, uint32_t second) const {
    InitFields(std::array{first, second}, std::array{ctx.r4.u32, ctx.r5.u32});
  }

  void ReadPair(uint32_t first, uint32_t second) const {
    ctx.r11.u64 = fable2_ui_copy_property(Field(ctx.r3.u32, first), Field(ctx.r4.u32));
    ctx.r10.u64 = fable2_ui_copy_property(Field(ctx.r3.u32, second), Field(ctx.r5.u32));
  }

  void ReadIndexedPair(uint32_t offset) const {
    const uint32_t table = Word(ctx.r3.u32, offset);
    const uint32_t displacement = fable2_ui_indexed_offset(ctx.r4.u32, 8);
    ctx.r11.u64 = fable2_ui_subobject_address(table, displacement);
    ctx.r10.u64 = fable2_ui_copy_property(Field(ctx.r11.u32), Field(ctx.r5.u32));
    ctx.r9.u64 = fable2_ui_copy_property(Field(ctx.r11.u32, 4), Field(ctx.r6.u32));
  }

  void WriteStatus(uint32_t offset, uint32_t status) const {
    StoreWord(ctx.r3.u32, offset, ctx.r4.u32);
    ctx.r3.u64 = status;
  }

  void ReadChild(int bits, uint32_t address, uint32_t link, uint32_t offset) const {
    ctx.r11.u64 = Word(address, link);
    Read(bits, ctx.r11.u32, offset);
  }

  void OptionalChild(uint32_t link, uint32_t offset) const {
    ctx.r11.u64 = Word(ctx.r3.u32, link);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    ctx.r3.u64 = ctx.cr6.eq ? 0 : Word(ctx.r11.u32, offset);
  }

  void WriteChild(uint32_t link, uint32_t offset) const {
    ctx.r11.u64 = Word(ctx.r3.u32, link);
    StoreWord(ctx.r11.u32, offset, ctx.r4.u32);
  }

  void SetChild(uint32_t offset, bool only_if_empty) const {
    ctx.r11.u64 = Word(ctx.r3.u32, 12);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      return;
    }
    auto* field = Field(ctx.r11.u32, offset);
    if (only_if_empty) {
      ctx.r10.u64 = fable2_ui_fill_empty(field, ctx.r4.u32);
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    } else {
      fable2_ui_write_property(field, ctx.r4.u32, false);
    }
  }

  void AdvanceLink(uint32_t link, uint32_t next) const {
    ctx.r11.u64 = Word(ctx.r3.u32, link);
    ctx.r10.u64 = fable2_ui_copy_property(Field(ctx.r11.u32, next), Field(ctx.r3.u32, link));
  }

  template <size_t N>
  void InitFields(const std::array<uint32_t, N>& offsets,
                  const std::array<uint32_t, N>& values, size_t count = N) const {
    std::array<uint8_t*, N> fields;
    for (size_t i = 0; i < count; ++i) {
      fields[i] = Field(ctx.r3.u32, offsets[i]);
    }
    fable2_ui_init_properties(fields.data(), values.data(), count);
  }

  void ClearWords(uint32_t count) const {
    ctx.r11.u64 = 0;
    InitFields(std::array{0u, 4u, 8u, 12u}, std::array{0u, 0u, 0u, 0u}, count);
  }

  void InitNode() const {
    ctx.r11.u64 = 0;
    ctx.r10.s64 = -1;
    ctx.r9.u64 = 1;
    InitFields(std::array{0u, 4u, 8u, 12u, 16u, 20u},
               std::array{0u, 0u, 0u, UINT32_MAX, 1u, 0u});
  }

  void InitCounter(int32_t descriptor_offset, bool copy_limit) const {
    ctx.r11.s64 = -2113863680;
    ctx.r10.u64 = 0;
    ctx.r9.s64 = ctx.r11.s64 + descriptor_offset;
    if (copy_limit) {
      InitFields(std::array{4u, 12u, 8u, 0u}, std::array{ctx.r4.u32, ctx.r4.u32, 0u, ctx.r9.u32});
    } else {
      InitFields(std::array{4u, 8u, 0u}, std::array{ctx.r4.u32, 0u, ctx.r9.u32});
    }
  }

  void InitDescriptor(int32_t upper, int32_t offset, uint32_t trailing_words) const {
    ctx.r10.s64 = upper;
    ctx.r11.u64 = 0;
    ctx.r9.s64 = ctx.r10.s64 + offset;
    InitFields(std::array{4u, 0u, 8u, 12u, 16u, 20u},
               std::array{0u, ctx.r9.u32, 0u, 0u, 0u, 0u}, 1 + trailing_words);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)                   \
  DECLARE_REX_FUNC(symbol);                                         \
  extern "C" REX_FUNC(symbol) {                                    \
    if (fable2::functrace::enabled()) {                             \
      __imp__##symbol(ctx, base);                                   \
      return;                                                      \
    }                                                              \
    UiAdapter{ctx, base}.operation(__VA_ARGS__);                    \
  }
#include "RustUiEntries.inc"
#undef UI_ENTRY

#endif
