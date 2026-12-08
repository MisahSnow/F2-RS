#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiScriptFrame.h"

#include <array>
#include <bit>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#include "RustUiFields.inc"
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(sub_82BB5BD0);
DECLARE_REX_FUNC(sub_82BB67C0);
DECLARE_REX_FUNC(sub_82BBB108);
DECLARE_REX_FUNC(sub_82BBC658);
DECLARE_REX_FUNC(ProcessAndDispatchAndProcess12_82BB5C30);
DECLARE_REX_FUNC(sub_82BBB168);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1776_82BCBDC8);
DECLARE_REX_FUNC(ProcessLoopDispatch_8227B8B8);
DECLARE_REX_FUNC(sub_82BC68F0);
DECLARE_REX_FUNC(ProcessAndLookupIndexedPointer_82BC5D40);
DECLARE_REX_FUNC(ProcessAndDispatchValue_82BC5C88);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess154_82BC6A18);
DECLARE_REX_FUNC(ProcessAndGetPointerAndProcess_821885C0);
DECLARE_REX_FUNC(ProcessAndReadAndMask_82BB6880);
DECLARE_REX_FUNC(ProcessAndReadOrResolveValue_82BC6F00);

namespace {

using namespace fable2::ui;

struct Registers { uint32_t global_state, current, threshold; };
struct FieldSlot { uint64_t candidate, selected; uint32_t top, bottom, tag; };
struct FieldName { uint32_t object; uint64_t text; bool carry; };
struct NamedField {
  uint64_t text_cursor, label_cursor;
  int64_t difference;
  uint32_t label_byte, component;
  bool found;
};
struct MatrixField {
  uint32_t length;
  int32_t row, column;
  uint32_t offset;
  bool coordinates, found, carry;
};
struct FieldRead { double number; uint64_t next; uint32_t destination, byte_value; };
struct Value { uint32_t payload, tag; };
struct FieldFallback { uint64_t source; Value value; uint64_t next; };
struct Components { std::array<double, 3> value; };

extern "C" {
Registers fable2_ui_script_collector(uint8_t*, uint32_t);
FieldSlot fable2_ui_field_slot(uint8_t*, uint32_t, uint64_t);
FieldName fable2_ui_field_name(uint8_t*, uint32_t);
NamedField fable2_ui_named_field(uint8_t*, uint64_t, bool);
MatrixField fable2_ui_matrix_field(uint8_t*, uint32_t);
FieldRead fable2_ui_read_field(uint8_t*, uint32_t, uint32_t, uint32_t, bool, bool, uint32_t);
FieldFallback fable2_ui_push_field_key(uint8_t*, uint32_t, uint64_t);
double fable2_ui_field_fill(uint8_t*, uint32_t, uint32_t);
Components fable2_ui_vector_copy(uint8_t*, uint32_t, uint32_t);
void fable2_ui_vector_component(uint8_t*, uint32_t, uint32_t, double);
void fable2_ui_color_store_channel(uint8_t*, uint32_t, uint32_t, uint32_t);
}

constexpr int64_t kUserdataNames = -2112880640;
constexpr int64_t kDefaultNumberBase = -2113273856;
constexpr uint32_t kDefaultNumber = static_cast<uint32_t>(kDefaultNumberBase - 27468);

struct Userdata {
  PPCFunc* lookup;
  PPCFunc* create;
  bool color;
  bool matrix;
};
constexpr Userdata Vector{sub_82BB5BD0, ProcessAndDispatchAndProcess12_82BB5C30, false, false};
constexpr Userdata Rotation{sub_82BBB108, sub_82BBB168, false, false};
constexpr Userdata Color{sub_82BB67C0, nullptr, true, false};
constexpr Userdata Matrix{sub_82BBC658, nullptr, false, true};

struct FieldEntry {
  uint32_t frame, object, coerce, collect, type_error;
};
struct FallbackEntry {
  uint32_t table, lookup, error;
};

struct FieldCall : ScriptFrame {
  FieldSlot KeySlot(uint32_t state, uint64_t missing, bool matrix) const {
    const auto slot = fable2_ui_field_slot(base, state, missing);
    ctx.r10.u64 = slot.top;
    ctx.cr6.compare<uint32_t>(slot.candidate, slot.top, ctx.xer);
    if (matrix) {
      ctx.r4.u64 = slot.selected;
      ctx.r11.u64 = slot.bottom;
    } else {
      ctx.r11.u64 = slot.selected;
    }
    return slot;
  }

  void Name(uint64_t state, PPCRegister& text, uint64_t missing,
            bool matrix, const FieldEntry& entry) const {
    auto slot = KeySlot(static_cast<uint32_t>(state), missing, matrix);
    auto& type = matrix ? ctx.r11 : ctx.r10;
    type.u64 = slot.tag;
    ctx.cr6.compare<int32_t>(type.s32, 4, ctx.xer);
    bool string = ctx.cr6.eq;
    if (!string) {
      ctx.r4.u64 = slot.selected;
      ctx.r3.u64 = state;
      Call(ProcessAndProcessAndProcess1776_82BCBDC8, entry.coerce);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      string = !ctx.cr6.eq;
      if (string) {
        const auto collector = fable2_ui_script_collector(base, static_cast<uint32_t>(state));
        ctx.r11.u64 = collector.global_state;
        ctx.r10.u64 = collector.current;
        ctx.r9.u64 = collector.threshold;
        ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
        if (!ctx.cr6.lt) {
          ctx.r3.u64 = state;
          Call(ProcessLoopDispatch_8227B8B8, entry.collect);
        }
        slot = KeySlot(static_cast<uint32_t>(state), missing, matrix);
      }
    }
    if (string) {
      const auto name = fable2_ui_field_name(base, static_cast<uint32_t>(slot.selected));
      ctx.r11.u64 = name.object;
      ctx.xer.ca = name.carry;
      text.u64 = name.text;
      ctx.cr0.compare<int32_t>(text.s32, 0, ctx.xer);
      if (!ctx.cr0.eq) return;
    } else {
      text.u64 = 0;
    }

    ctx.r11.s64 = kScriptConstants;
    ctx.r4.u64 = 2;
    ctx.r10.s64 = kScriptConstants + 1744;
    ctx.r3.u64 = state;
    ctx.r5.u64 = REX_LOAD_U32(ctx.r10.u32 + 16);
    Call(sub_82BC68F0, entry.type_error);
  }

  NamedField Named(uint64_t text, bool color) const {
    const auto field = fable2_ui_named_field(base, text, color);
    ctx.r11.u64 = field.text_cursor;
    ctx.r10.u64 = field.label_cursor;
    ctx.r9.s64 = field.difference;
    ctx.r8.u64 = field.label_byte;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
    return field;
  }

  MatrixField Coordinates(uint32_t text, bool writing) const {
    const auto field = fable2_ui_matrix_field(base, text);
    (writing ? ctx.r6 : ctx.r7).u64 = field.length;
    ctx.r10.s64 = field.row;
    ctx.r9.s64 = field.column;
    ctx.r8.u64 = !field.found;
    ctx.r11.u64 = ctx.r8.u64;
    if (field.coordinates) {
      ctx.xer.ca = field.carry;
      ctx.cr0.compare<int32_t>(field.row, 0, ctx.xer);
    }
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    return field;
  }

  void LookupFallback(uint64_t state, uint64_t missing, FallbackEntry resume) const {
    Argument(state, 1, ProcessAndLookupIndexedPointer_82BC5D40, resume.table);
    const auto slot = fable2_ui_field_slot(base, static_cast<uint32_t>(state), missing);
    ctx.cr6.compare<uint32_t>(slot.candidate, slot.top, ctx.xer);
    const auto key = fable2_ui_push_field_key(base, static_cast<uint32_t>(state), missing);
    ctx.r10.u64 = key.source;
    ctx.r9.u64 = key.value.payload;
    ctx.r8.u64 = key.value.tag;
    ctx.r11.u64 = static_cast<uint32_t>(key.next - 8);
    ctx.r7.u64 = key.next;
    ctx.r4.s64 = -2;
    ctx.r3.u64 = state;
    Call(ProcessAndDispatchValue_82BC5C88, resume.lookup);
    ctx.r11.u64 = uint64_t{REX_LOAD_U32(static_cast<uint32_t>(state) + 8)} - 8;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, missing, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
      if (ctx.cr6.eq) BadProperty(state, resume.error);
    }
  }

  void BadProperty(uint64_t state, uint32_t resume) const {
    ctx.r11.s64 = kUserdataNames;
    ctx.r3.u64 = state;
    ctx.r4.s64 = kUserdataNames - 10092;
    Call(ProcessAndProcessAndProcess154_82BC6A18, resume);
  }

  void GetField(const Userdata& type, FieldEntry entry, FallbackEntry fallback) const {
    Enter(__savegprlr_28, entry.frame, 144);
    ctx.r31.u64 = ctx.r3.u64;
    Argument(ctx.r31.u64, 1, type.lookup, entry.object);
    (type.color ? ctx.r29 : ctx.r28).u64 = ctx.r3.u64;
    auto& missing = type.color ? ctx.r28 : ctx.r29;
    missing.s64 = kMissing;
    Name(ctx.r31.u64, ctx.r30, missing.u64, type.matrix, entry);
    bool found;
    uint32_t offset;
    if (type.matrix) {
      const auto field = Coordinates(ctx.r30.u32, false);
      found = field.found;
      offset = field.offset;
    } else {
      const auto field = Named(ctx.r30.u64, type.color);
      found = field.found;
      offset = field.component * (type.color ? 1 : 4);
    }

    if (!found) {
      LookupFallback(ctx.r31.u64, missing.u64, fallback);
    } else {
      ctx.fpscr.disableFlushMode();
      const auto value = fable2_ui_read_field(
          base, ctx.r31.u32, (type.color ? ctx.r29 : ctx.r28).u32, offset,
          type.color, type.color || type.matrix, ctx.r1.u32 + 96);
      ctx.r11.u64 = static_cast<uint32_t>(value.next - 8);
      if (type.color) {
        ctx.r8.u64 = value.byte_value;
        ctx.r9.u64 = value.destination;
        ctx.r10.u64 = 3;
        ctx.r7.u64 = value.next;
        ctx.f0.u64 = value.byte_value;
        ctx.f13.f64 = value.number;
        ctx.f12.f64 = value.number;
      } else if (type.matrix) {
        ctx.r10.u64 = value.destination;
        ctx.r8.u64 = 3;
        ctx.r7.u64 = offset / 4;
        ctx.r6.u64 = offset;
        ctx.r5.u64 = value.next;
        ctx.f0.f64 = value.number;
      } else {
        ctx.r9.u64 = value.next;
        ctx.r10.u64 = 3;
        ctx.f0.f64 = value.number;
      }
    }
    ctx.r3.u64 = 1;
    Leave(__restgprlr_28, 144);
  }

  void SetField(const Userdata& type, FieldEntry entry, uint32_t number, uint32_t error) const {
    const uint32_t frame = type.matrix ? 144 : 128;
    Enter(__savegprlr_29, entry.frame, frame);
    ctx.r30.u64 = ctx.r3.u64;
    Argument(ctx.r30.u64, 1, type.lookup, entry.object);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r31.s64 = kMissing;
    Name(ctx.r30.u64, ctx.r31, ctx.r31.u64, type.matrix, entry);
    if (type.matrix) {
      Argument(ctx.r30.u64, 3, ProcessAndReadOrResolveValue_82BC6F00, number);
      ctx.r7.u64 = ctx.r3.u32 & 0xff;
      const auto field = Coordinates(ctx.r31.u32, true);
      if (field.found) {
        ctx.r11.u64 = static_cast<uint32_t>(field.row) * 4;
        REX_STORE_U64(ctx.r1.u32 + 96, ctx.r7.u64);
        ctx.fpscr.disableFlushMode();
        ctx.f0.u64 = ctx.r7.u64;
        ctx.f13.f64 = static_cast<double>(ctx.r7.u64);
        ctx.r6.u64 = field.offset / 4;
        ctx.r5.u64 = field.offset;
        ctx.f12.f64 = ctx.f13.f64;
        fable2_ui_vector_component(base, ctx.r29.u32, field.offset / 4, ctx.f12.f64);
      } else {
        BadProperty(ctx.r30.u64, error);
      }
    } else {
      if (!type.color) Argument(ctx.r30.u64, 3, ProcessAndGetPointerAndProcess_821885C0, number);
      const auto field = Named(ctx.r31.u64, type.color);
      if (!field.found) {
        BadProperty(ctx.r30.u64, error);
      } else if (type.color) {
        constexpr std::array<uint32_t, 4> resume{0x82BB63E0, 0x82BB6434, 0x82BB6488, 0x82BB64DC};
        Argument(ctx.r30.u64, 3, ProcessAndReadAndMask_82BB6880, resume[field.component]);
        fable2_ui_color_store_channel(base, ctx.r29.u32, field.component, ctx.r3.u32);
      } else {
        ctx.fpscr.disableFlushMode();
        fable2_ui_vector_component(base, ctx.r29.u32, field.component, ctx.f1.f64);
      }
    }
    ctx.r3.u64 = 0;
    Leave(__restgprlr_29, frame);
  }

  void ConstructTuple(const Userdata& type, uint32_t frame, uint32_t allocate,
                      uint32_t read, uint32_t number, uint32_t error) const {
    Enter(__savegprlr_27, frame, 144);
    ctx.r31.u64 = ctx.r3.u64;
    const auto stack = fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = stack.top;
    ctx.r10.u64 = stack.bottom;
    ctx.r9.u64 = stack.delta;
    ctx.xer.ca = stack.carry;
    ctx.r27.s64 = stack.count;
    Call(type.create, allocate);
    ctx.r30.u64 = ctx.r3.u64;
    const auto input = fable2_ui_script_constructor_args(base, ctx.r31.u32, static_cast<uint32_t>(kMissing));
    ctx.r8.u64 = input.top;
    ctx.cr6.compare<uint32_t>(input.bottom, input.top, ctx.xer);
    if (ctx.cr6.lt) ctx.r9.s64 = kMissing;
    ctx.r11.s64 = input.first_type - 5;
    ctx.r10.u64 = std::countl_zero(ctx.r11.u32);
    ctx.r29.u64 = input.expects_copy;
    ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r29.s32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kDefaultNumberBase;
      ctx.fpscr.disableFlushMode();
      ctx.f0.f64 = fable2_ui_field_fill(base, ctx.r30.u32, kDefaultNumber);
    } else {
      ctx.r4.u64 = ctx.r29.u64 + 1;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r4.s32, ctx.xer);
      if (ctx.cr6.eq) {
        Call(type.lookup, read);
        ctx.r11.u64 = ctx.r3.u64;
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.fpscr.disableFlushMode();
          const auto result = fable2_ui_vector_copy(base, ctx.r30.u32, ctx.r11.u32).value;
          ctx.f0.f64 = result[0];
          ctx.f13.f64 = result[1];
          ctx.f12.f64 = result[2];
        }
      } else {
        ctx.r28.u64 = ctx.r29.u64 + 3;
        ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r28.s32, ctx.xer);
        if (ctx.cr6.eq) {
          for (uint32_t lane = 0; lane < 3; ++lane) {
            Argument(ctx.r31.u64, ctx.r29.u32 + lane + 1,
                     ProcessAndGetPointerAndProcess_821885C0, number + 16 * lane);
            ctx.fpscr.disableFlushMode();
            fable2_ui_vector_component(base, ctx.r30.u32, lane, ctx.f1.f64);
          }
        } else {
          ctx.r11.s64 = kUserdataNames;
          ctx.r4.s64 = kUserdataNames - 10060;
          Call(ProcessAndProcessAndProcess154_82BC6A18, error);
        }
      }
    }
    ctx.r3.u64 = 1;
    Leave(__restgprlr_27, 144);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)     \
  extern "C" REX_FUNC(symbol) {                        \
    if (fable2::functrace::enabled()) {                \
      __imp__##symbol(ctx, base);                      \
      return;                                         \
    }                                                 \
    FieldCall{{{ctx, base}}}.operation(__VA_ARGS__);   \
  }
#include "RustUiFields.inc"
#undef UI_ENTRY

#endif
