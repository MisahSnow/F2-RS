#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiScriptFrame.h"

#include <array>
#include <bit>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiUserdata.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(ProcessAndProcessAndProcess158_82BCCB88);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(ProcessLoopDispatch_8227B8B8);
DECLARE_REX_FUNC(sub_82BC9860);
DECLARE_REX_FUNC(ProcessAndLookupIndexedPointer_82BC5D40);
DECLARE_REX_FUNC(sub_82BC58D0);
DECLARE_REX_FUNC(sub_82BC68F0);
DECLARE_REX_FUNC(sub_82BC67F0);
DECLARE_REX_FUNC(ProcessAndDispatchByType_82BC5FF0);
DECLARE_REX_FUNC(ProcessAndReadOrResolveValue_82BC6F00);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess154_82BC6A18);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess342_82BC5C08);

namespace {

using namespace fable2::ui;

constexpr int64_t kTypeNames = -2112880640;
constexpr int64_t kColorRangeError = kTypeNames - 9760;
enum class UserdataKind : uint8_t { Vector, Color, Rotation, Matrix, Handle };
struct UserdataType { int64_t name, argument_error; uint32_t byte_count; bool initialize_word; };
struct UserdataRequest { uint32_t frame, base_frame, environment; uint64_t bytes; bool too_large; };
struct UserdataAllocator { uint32_t global, callback, opaque; };
struct UserdataCommit {
  uint64_t data, next;
  uint32_t first_global, latest_global, first_head, latest_head, previous_object, slot;
};
struct Collector { uint32_t global_state, current, threshold; };
struct ColorChannel { uint32_t value; bool out_of_range; };
struct ColorComparison { uint32_t left, right; bool equal; };
struct ColorComponents { std::array<uint32_t, 4> value; };

extern "C" {
UserdataType fable2_ui_userdata_type(UserdataKind);
UserdataRequest fable2_ui_userdata_request(uint8_t*, uint32_t, uint64_t);
UserdataAllocator fable2_ui_userdata_allocator(uint8_t*, uint32_t);
UserdataCommit fable2_ui_userdata_commit(uint8_t*, uint32_t, uint32_t, uint64_t, uint64_t, uint32_t);
void fable2_ui_userdata_initialize_word(uint8_t*, uint32_t);
uint64_t fable2_ui_userdata_accept(uint8_t*, uint32_t, bool);
Collector fable2_ui_script_collector(uint8_t*, uint32_t);
ColorChannel fable2_ui_color_channel(int32_t);
void fable2_ui_color_store_channel(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_color_copy(uint8_t*, uint32_t, uint32_t);
void fable2_ui_color_white(uint8_t*, uint32_t);
ColorComparison fable2_ui_color_compare(uint8_t*, uint32_t, uint32_t);
ColorComponents fable2_ui_color_components(uint8_t*, uint32_t);
uint32_t fable2_ui_vector_push_scalar(uint8_t*, uint32_t, uint32_t, uint32_t);
}

struct UserdataCall : ScriptFrame {
  void Create() const {
    Enter(__savegprlr_27, 0x82BC6560, 144);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r28.u64 = ctx.r4.u64;
    const auto collector = fable2_ui_script_collector(base, ctx.r31.u32);
    ctx.r11.u64 = collector.global_state;
    ctx.r10.u64 = collector.current;
    ctx.r9.u64 = collector.threshold;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r9.u32, ctx.xer);
    if (!ctx.cr6.lt) Call(ProcessLoopDispatch_8227B8B8, 0x82BC6584);

    const auto request = fable2_ui_userdata_request(base, ctx.r31.u32, ctx.r28.u64);
    ctx.r27.u64 = request.environment;
    ctx.r10.u64 = request.frame == request.base_frame ? request.base_frame
                                                      : REX_LOAD_U32(REX_LOAD_U32(request.frame + 4));
    ctx.r11.s64 = -27;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, ctx.r11.u32, ctx.xer);
    if (request.too_large) {
      ctx.r11.s64 = -2112946176;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r4.s64 = ctx.r11.s64 + 11760;
      Call(sub_82BC9860, 0x82BC65C4);
    }

    const auto allocator = fable2_ui_userdata_allocator(base, ctx.r31.u32);
    ctx.r30.u64 = allocator.global;
    ctx.r29.u64 = request.bytes;
    ctx.r5.u64 = 0;
    ctx.r6.u64 = ctx.r29.u64;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = allocator.opaque;
    ctx.r11.u64 = allocator.callback;
    ctx.ctr.u64 = ctx.r11.u64;
    ctx.lr = 0x82BC65E8;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(ctx.r29.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r4.u64 = 4;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndProcessAndProcess158_82BCCB88, 0x82BC6608);
      }
    }
    const auto object = fable2_ui_userdata_commit(
        base, ctx.r31.u32, ctx.r30.u32, ctx.r11.u64, ctx.r28.u64, ctx.r27.u32);
    ctx.r3.u64 = object.data;
    ctx.r4.u64 = object.slot;
    ctx.r5.u64 = object.latest_head;
    ctx.r6.u64 = object.latest_global;
    ctx.r7.u64 = object.previous_object;
    ctx.r8.u64 = object.first_head;
    ctx.r9.u64 = 7;
    ctx.r10.u64 = object.first_global;
    ctx.r11.u64 = object.next;
    Leave(__restgprlr_27, 144);
  }

  void CheckType() const {
    Enter(__savegprlr_28, 0x82BC6CF0, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r5.u64;
    Call(GetTypedField_822AF338, 0x82BC6D04);
    ctx.r28.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64;
      Call(ProcessAndLookupIndexedPointer_82BC5D40, 0x82BC6D18);
      ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r5.u64 = ctx.r29.u64;
        ctx.r4.s64 = -10000;
        ctx.r3.u64 = ctx.r31.u64;
        Call(ProcessAndHashString2_821E1408, 0x82BC6D30);
        ctx.r5.s64 = -2;
        ctx.r4.s64 = -1;
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BC58D0, 0x82BC6D40);
        ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
        if (!ctx.cr6.eq) {
          ctx.r11.u64 = fable2_ui_userdata_accept(base, ctx.r31.u32, true);
          ctx.r3.u64 = ctx.r28.u64;
          Leave(__restgprlr_28, 128);
          return;
        }
      }
    }
    ctx.r5.u64 = ctx.r29.u64;
    ctx.r4.u64 = ctx.r30.u64;
    ctx.r3.u64 = ctx.r31.u64;
    Call(sub_82BC68F0, 0x82BC6D70);
    ctx.r3.u64 = 0;
    Leave(__restgprlr_28, 128);
  }

  void ReadTyped(UserdataKind kind, uint32_t validate, uint32_t error) const {
    const auto type = fable2_ui_userdata_type(kind);
    EnterInline(112, true);
    ctx.r11.s64 = kTypeNames;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r5.s64 = type.name;
    Call(sub_82BC6CE8, validate);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kTypeNames;
      ctx.r4.u64 = 1;
      ctx.r5.s64 = type.argument_error;
      ctx.r3.u64 = ctx.r30.u64;
      Call(sub_82BC67F0, error);
    }
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, true);
  }

  void CreateTyped(UserdataKind kind, uint32_t make, uint32_t resolve, uint32_t bind) const {
    const auto type = fable2_ui_userdata_type(kind);
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r4.u64 = type.byte_count;
    Call(ProcessAndDispatchAndProcess_82BC6558, make);
    ctx.r30.u64 = ctx.r3.u64;
    if (type.initialize_word) {
      ctx.r11.u64 = 0;
      ctx.r10.s64 = kTypeNames;
      fable2_ui_userdata_initialize_word(base, ctx.r30.u32);
    } else {
      ctx.r11.s64 = kTypeNames;
    }
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r5.s64 = type.name;
    ctx.r4.s64 = -10000;
    Call(ProcessAndHashString2_821E1408, resolve);
    ctx.r4.s64 = -2;
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndDispatchByType_82BC5FF0, bind);
    ctx.r3.u64 = ctx.r30.u64;
    LeaveInline(112, true);
  }

  void ReadColorChannel() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    Call(ProcessAndReadOrResolveValue_82BC6F00, 0x82BB689C);
    ctx.r31.u64 = ctx.r3.u64;
    const auto channel = fable2_ui_color_channel(ctx.r31.s32);
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 255, ctx.xer);
    if (channel.out_of_range) {
      ctx.r11.s64 = kTypeNames;
      ctx.r4.u64 = 1;
      ctx.r5.s64 = kColorRangeError;
      ctx.r3.u64 = ctx.r30.u64;
      Call(sub_82BC67F0, 0x82BB68BC);
    }
    ctx.r3.u64 = channel.value;
    LeaveInline(112, true);
  }

  void CopyColor() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    Argument(ctx.r31.u64, 1, sub_82BB67C0, 0x82BB6528);
    ctx.r30.u64 = ctx.r3.u64;
    Argument(ctx.r31.u64, 2, sub_82BB67C0, 0x82BB6538);
    fable2_ui_color_copy(base, ctx.r30.u32, ctx.r3.u32);
    ReturnSelf(ctx.r31.u32);
    LeaveInline(112, true);
  }

  void AssignColor() const {
    Enter(__savegprlr_28, 0x82BB6598, 128);
    ctx.r31.u64 = ctx.r3.u64;
    Argument(ctx.r31.u64, 1, sub_82BB67C0, 0x82BB65A8);
    ctx.r30.u64 = ctx.r3.u64;
    constexpr std::array<uint32_t, 4> get_number{0x82BB65B8, 0x82BB65EC, 0x82BB6618, 0x82BB6644};
    constexpr std::array<uint32_t, 4> range_error{0x82BB65DC, 0x82BB6608, 0x82BB6634, 0x82BB6660};
    for (uint32_t lane = 0; lane < 4; ++lane) {
      Argument(ctx.r31.u64, lane + 2, ProcessAndReadOrResolveValue_82BC6F00, get_number[lane]);
      ctx.r29.u64 = ctx.r3.u64;
      const auto channel = fable2_ui_color_channel(ctx.r29.s32);
      if (lane == 0) {
        ctx.r11.s64 = kTypeNames;
        ctx.r28.s64 = kColorRangeError;
      }
      ctx.cr6.compare<int32_t>(ctx.r29.s32, 255, ctx.xer);
      if (channel.out_of_range) {
        ctx.r5.u64 = ctx.r28.u64;
        ctx.r4.u64 = 1;
        ctx.r3.u64 = ctx.r31.u64;
        Call(sub_82BC67F0, range_error[lane]);
      }
      fable2_ui_color_store_channel(base, ctx.r30.u32, lane, channel.value);
    }
    ReturnSelf(ctx.r31.u32);
    Leave(__restgprlr_28, 128);
  }

  void CompareColor() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    Argument(ctx.r31.u64, 1, sub_82BB67C0, 0x82BB66C8);
    ctx.r30.u64 = ctx.r3.u64;
    Argument(ctx.r31.u64, 2, sub_82BB67C0, 0x82BB66D8);
    const auto match = fable2_ui_color_compare(base, ctx.r30.u32, ctx.r3.u32);
    ctx.cr6.compare<uint32_t>(match.left, match.right, ctx.xer);
    ctx.r9.u64 = 1;
    ctx.r8.u64 = std::countl_zero(static_cast<uint32_t>(match.equal));
    ctx.r7.u64 = !match.equal;
    ctx.r6.u64 = match.equal;
    ctx.r10.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    ctx.r11.u64 = fable2_ui_vector_push_scalar(base, ctx.r31.u32, ctx.r6.u32, ctx.r9.u32);
    ctx.r5.u64 = ctx.r11.u64 + 8;
    ctx.r3.u64 = 1;
    LeaveInline(112, true);
  }

  void FormatColor() const {
    EnterInline(144, false);
    ctx.r31.u64 = ctx.r3.u64;
    Argument(ctx.r31.u64, 1, sub_82BB67C0, 0x82BB6784);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r10.s64 = kTypeNames;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.r4.s64 = kTypeNames - 9648;
    const auto color = fable2_ui_color_components(base, ctx.r11.u32).value;
    ctx.r5.u64 = color[0];
    ctx.r6.u64 = color[1];
    ctx.r7.u64 = color[2];
    ctx.r8.u64 = color[3];
    Call(ProcessAndProcessAndProcess342_82BC5C08, 0x82BB67A8);
    ctx.r3.u64 = 1;
    LeaveInline(144, false);
  }

  void ConstructColor() const {
    Enter(__savegprlr_27, 0x82BB5EB8, 144);
    ctx.r31.u64 = ctx.r3.u64;
    const auto stack = fable2_ui_script_argument_stack(base, ctx.r31.u32);
    ctx.r11.u64 = stack.top;
    ctx.r10.u64 = stack.bottom;
    ctx.r9.u64 = stack.delta;
    ctx.r27.s64 = stack.count;
    ctx.xer.ca = stack.carry;
    Call(ProcessAndHashAndProcess6_82BB6820, 0x82BB5ED4);
    ctx.r29.u64 = ctx.r3.u64;
    const auto input = fable2_ui_script_constructor_args(base, ctx.r31.u32, static_cast<uint32_t>(kMissing));
    ctx.r8.u64 = input.top;
    ctx.cr6.compare<uint32_t>(input.bottom, input.top, ctx.xer);
    if (ctx.cr6.lt) {
      ctx.r10.s64 = kScriptConstants;
      ctx.r9.s64 = kMissing;
    }
    ctx.r11.u64 = static_cast<uint64_t>(input.first_type - 5);
    ctx.r10.u64 = std::countl_zero(ctx.r11.u32);
    ctx.r30.u64 = input.expects_copy;
    ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r30.s32, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r11.u64 = 255;
      fable2_ui_color_white(base, ctx.r29.u32);
    } else {
      ctx.r4.u64 = ctx.r30.u64 + 1;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r4.s32, ctx.xer);
      if (ctx.cr6.eq) {
        Call(sub_82BB67C0, 0x82BB5F4C);
        ctx.r11.u64 = ctx.r3.u64;
        ctx.r10.u64 = fable2_ui_color_copy(base, ctx.r29.u32, ctx.r11.u32);
      } else {
        ctx.r28.u64 = ctx.r30.u64 + 4;
        ctx.cr6.compare<int32_t>(ctx.r27.s32, ctx.r28.s32, ctx.xer);
        if (ctx.cr6.eq) {
          for (uint32_t lane = 0; lane < 4; ++lane) {
            Argument(ctx.r31.u64, ctx.r30.u32 + lane + 1, ProcessAndReadAndMask_82BB6880, 0x82BB5F74 + 16 * lane);
            fable2_ui_color_store_channel(base, ctx.r29.u32, lane, ctx.r3.u32);
          }
        } else {
          ctx.r11.s64 = kTypeNames;
          ctx.r4.s64 = kTypeNames - 10060;
          Call(ProcessAndProcessAndProcess154_82BC6A18, 0x82BB5FC0);
        }
      }
    }
    ctx.r3.u64 = 1;
    Leave(__restgprlr_27, 144);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)    \
  extern "C" REX_FUNC(symbol) {                       \
    if (fable2::functrace::enabled()) {               \
      __imp__##symbol(ctx, base);                     \
      return;                                        \
    }                                                \
    UserdataCall{{{ctx, base}}}.operation(__VA_ARGS__); \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiUserdata.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
