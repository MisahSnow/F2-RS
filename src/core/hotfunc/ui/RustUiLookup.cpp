#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"

#include <cmath>
#include <limits>

namespace {

struct StackSlot {
  uint64_t address;
  uint64_t position;
  uint32_t aligned_index;
  uint32_t anchor;
  uint32_t first_link;
  uint32_t second_link;
  uint32_t payload;
  int32_t comparison_value;
  uint32_t bound;
  uint32_t kind;
};

struct Upvalue {
  uint64_t name;
  uint64_t record;
  uint32_t closure;
  uint32_t table;
  uint32_t count;
  uint32_t value_offset;
  uint32_t names_offset;
  uint32_t name_entry;
  uint32_t closure_test;
  uint32_t kind;
};

struct LocalName {
  uint64_t name;
  uint64_t cursor;
  uint64_t remaining;
  uint32_t array;
  uint32_t count;
  uint32_t index;
  uint32_t bound;
  int32_t compared_left;
  int32_t compared_right;
  bool decremented;
  bool carry;
};

struct FixedFractionResult {
  uint32_t value;
  int64_t quotient;
  uint64_t remainder_mask;
};

struct HistogramBucket {
  uint32_t mantissa;
  uint64_t coordinate;
  uint32_t byte_offset;
  uint32_t before;
  uint64_t after;
};

extern "C" {
StackSlot fable2_ui_script_stack_slot(uint8_t*, uint64_t, uint64_t);
Upvalue fable2_ui_script_upvalue(uint8_t*, uint32_t, uint64_t, uint32_t);
LocalName fable2_ui_script_local_name(uint8_t*, uint32_t, uint64_t, int32_t);
FixedFractionResult fable2_ui_fixed_fraction(int64_t, int64_t);
HistogramBucket fable2_ui_numeric_bucket(uint8_t*, uint32_t, uint32_t, uint32_t);
double fable2_ui_expand_float(uint32_t);
}

struct UiLookup {
  PPCContext& ctx;
  uint8_t* base;

  void ScriptStackSlot() const {
    const uint64_t stack = ctx.r3.u64;
    const int32_t index = ctx.r4.s32;
    const auto slot = fable2_ui_script_stack_slot(base, stack, ctx.r4.u64);
    constexpr int64_t sentinel_base = -2113339392;
    constexpr uint64_t sentinel = static_cast<uint64_t>(sentinel_base + 1876);
    ctx.r3.u64 = slot.address;
    ctx.r11.u64 = stack;
    switch (slot.kind) {
      case 0:
        ctx.r8.u64 = slot.bound;
        ctx.r9.u64 = slot.anchor;
        ctx.r10.u64 = slot.aligned_index;
        ctx.r11.u64 = slot.address == sentinel ? sentinel_base : slot.position;
        ctx.cr6.compare<uint32_t>(static_cast<uint32_t>(slot.comparison_value), slot.bound, ctx.xer);
        break;
      case 1:
        ctx.r11.u64 = slot.anchor;
        ctx.r10.u64 = slot.aligned_index;
        ctx.cr6.compare<int32_t>(index, -10000, ctx.xer);
        break;
      case 2:
        ctx.r11.u64 = slot.anchor;
        ctx.cr6.compare<int32_t>(index, -10000, ctx.xer);
        break;
      case 3:
        ctx.r10.u64 = slot.anchor;
        ctx.r9.u64 = 5;
        ctx.r8.u64 = slot.first_link;
        ctx.r7.u64 = slot.second_link;
        ctx.r6.u64 = slot.payload;
        ctx.cr6.compare<int32_t>(index, -10001, ctx.xer);
        break;
      case 4:
        ctx.cr6.compare<int32_t>(index, -10002, ctx.xer);
        break;
      case 5:
        ctx.xer.ca = ctx.r4.u32 <= static_cast<uint32_t>(-10002);
        ctx.r8.u64 = slot.bound;
        ctx.r9.u64 = slot.first_link;
        ctx.r10.u64 = slot.second_link;
        ctx.r11.u64 = slot.address == sentinel ? sentinel_base : slot.position;
        ctx.cr6.compare<int32_t>(slot.comparison_value, slot.bound, ctx.xer);
        break;
    }
  }

  void ScriptUpvalue() const {
    const int32_t index = ctx.r4.s32;
    const auto value = fable2_ui_script_upvalue(base, ctx.r3.u32, ctx.r4.u64, ctx.r5.u32);
    ctx.r3.u64 = value.name;
    ctx.r11.u64 = value.closure;
    switch (value.kind) {
      case 0:
        ctx.r11.u64 = value.closure_test;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 6, ctx.xer);
        break;
      case 1:
        ctx.r10.u64 = value.closure_test;
        ctx.cr6.compare<int32_t>(index, 1, ctx.xer);
        break;
      case 2:
        ctx.r10.u64 = value.count;
        ctx.cr6.compare<int32_t>(index, value.count, ctx.xer);
        break;
      case 3:
        ctx.r11.u64 = value.record - 12;
        ctx.r10.u64 = value.value_offset;
        ctx.r9.s64 = -2113929216;
        ctx.r8.u64 = value.record;
        ctx.cr6.compare<int32_t>(index, value.count, ctx.xer);
        break;
      case 4:
        ctx.r10.u64 = value.table;
        ctx.cr6.compare<int32_t>(index, 1, ctx.xer);
        break;
      case 5:
        ctx.r10.u64 = value.table;
        ctx.r9.u64 = value.count;
        ctx.cr6.compare<int32_t>(index, value.count, ctx.xer);
        break;
      case 6:
        ctx.r10.u64 = value.table;
        ctx.r9.u64 = value.value_offset;
        ctx.r8.u64 = ctx.r4.u64 + 4;
        ctx.r7.u64 = value.names_offset;
        ctx.r6.u64 = ctx.r10.u64 + ctx.r9.u64;
        ctx.r4.u64 = value.name_entry;
        ctx.r11.u64 = value.record;
        ctx.cr6.compare<int32_t>(index, value.count, ctx.xer);
        break;
    }
  }

  void ScriptLocalName() const {
    const auto local = fable2_ui_script_local_name(base, ctx.r3.u32, ctx.r4.u64, ctx.r5.s32);
    ctx.r3.u64 = local.name;
    ctx.r9.u64 = local.count;
    ctx.r10.u64 = local.index;
    if (ctx.r9.s32 > 0) {
      ctx.r8.u64 = local.array;
      ctx.r7.u64 = local.bound;
      ctx.r11.u64 = local.cursor;
    }
    if (local.decremented) {
      ctx.r4.u64 = local.remaining;
      ctx.xer.ca = local.carry;
      ctx.cr0.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
    }
    ctx.cr6.compare<int32_t>(local.compared_left, local.compared_right, ctx.xer);
  }

  void FixedFraction() const {
    const int64_t value = ctx.r3.s64;
    const int64_t total = ctx.r4.s64;
    const auto fraction = fable2_ui_fixed_fraction(value, total);
    ctx.r3.u64 = fraction.value;
    if (value < 0) {
      ctx.cr6.compare<int64_t>(value, 0, ctx.xer);
    } else if (total == 0) {
      ctx.cr6.compare<int64_t>(total, 0, ctx.xer);
    } else {
      ctx.cr6.compare<int64_t>(value, total, ctx.xer);
      if (ctx.cr6.lt) {
        ctx.r10.s64 = fraction.quotient;
        ctx.r11.u64 = fraction.remainder_mask;
        if (ctx.r11.s64 == -1) {
          ppc_trap(ctx, base, 0);
        }
      }
    }
  }

  void NumericBucket() const {
    ctx.r11.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = 0;
      return;
    }
    ctx.fpscr.disableFlushMode();
    ctx.f0.f64 = fable2_ui_expand_float(REX_LOAD_U32(ctx.r3.u32));
    ctx.f13.s64 = std::isnan(ctx.f0.f64) ? int64_t{0x80000000U}
                 : (ctx.f0.f64 >= double(std::numeric_limits<int32_t>::max()))
                     ? std::numeric_limits<int32_t>::max()
                     : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.f13.u64);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 - 12);
    ctx.r10.s64 = ctx.r11.s32;
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r10.u64);
    ctx.f12.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
    ctx.f11.f64 = static_cast<double>(ctx.f12.s64);
    ctx.f10.f64 = static_cast<float>(ctx.f11.f64);
    ctx.cr6.compare(ctx.f10.f64, ctx.f0.f64);
    ctx.r3.u64 = 0;
    if (!ctx.cr6.eq) {
      return;
    }
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (!ctx.cr6.gt) {
      return;
    }
    ctx.r10.u64 = 67108864;
    ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r10.s32, ctx.xer);
    if (ctx.cr6.gt) {
      return;
    }
    ctx.r9.s64 = -2113339392;
    ctx.r8.u64 = ctx.r9.u64 + 1888;
    const auto bucket = fable2_ui_numeric_bucket(base, ctx.r4.u32, ctx.r11.u32, ctx.r8.u32);
    ctx.cr6.compare<uint32_t>(bucket.mantissa, 256, ctx.xer);
    ctx.r3.u64 = 1;
    ctx.r7.u64 = bucket.coordinate;
    ctx.r11.u64 = bucket.byte_offset;
    ctx.r10.u64 = bucket.before;
    ctx.r6.u64 = bucket.after;
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)                     \
  DECLARE_REX_FUNC(symbol);                                      \
  extern "C" REX_FUNC(symbol) {                                 \
    if (fable2::functrace::enabled()) {                          \
      __imp__##symbol(ctx, base);                                \
      return;                                                   \
    }                                                           \
    UiLookup{ctx, base}.operation();                            \
  }
#include "RustUiLookup.inc"
#undef UI_ENTRY

#endif
