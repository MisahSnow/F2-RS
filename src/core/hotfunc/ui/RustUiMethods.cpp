#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <initializer_list>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiMethods.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(sub_82C050A0);

DECLARE_REX_FUNC(ProcessAndCallMethods_8223E958);
DECLARE_REX_FUNC(ProcessAndCheckMethod_8223E820);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);

namespace {

constexpr int64_t kWidgetState = -2093809664;
constexpr int64_t kMethodDescriptors = -2113863680;
constexpr int64_t kWidgetQueue = kWidgetState + 18968;
constexpr uint32_t kWidgetEnabled = static_cast<uint32_t>(kWidgetState + 18960);
constexpr uint32_t kWidgetQueueState = static_cast<uint32_t>(kWidgetState + 18956);

struct WidgetPosition { double x, y, z; };
struct WidgetCompletion { uint64_t event; bool wait; };

extern "C" {
void fable2_ui_write_widget_method_descriptor(uint8_t*, uint32_t, uint32_t);
void fable2_ui_write_widget_method_arguments(uint8_t*, uint32_t, const uint32_t*, uint32_t);
void fable2_ui_write_widget_number(uint8_t*, uint32_t, double, uint32_t, uint32_t, uint32_t);
WidgetPosition fable2_ui_write_widget_position(uint8_t*, uint32_t, uint32_t, const uint8_t*, uint32_t);
uint8_t fable2_ui_widget_method_enabled(uint8_t*, uint32_t);
uint32_t fable2_ui_begin_widget_queue(uint8_t*, uint32_t);
uint32_t fable2_ui_wait_widget_queue(uint8_t*, uint32_t);
uint32_t fable2_ui_transfer_widget_argument(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
WidgetCompletion fable2_ui_widget_completion(uint64_t, uint8_t);
}

struct MethodCall : fable2::ui::GuestFrame {
  void Reserve(PPCRegister& queue, uint32_t resume) const {
    ctx.r11.s64 = kWidgetState;
    ctx.r4.u64 = 1;
    queue.s64 = kWidgetQueue;
    ctx.r3.u64 = queue.u64;
    Call(ProcessAndCallMethods_8223E958, resume);
  }

  void Submit(const PPCRegister& queue, uint32_t resume) const {
    ctx.r3.u64 = queue.u64;
    Call(ProcessAndCheckMethod_8223E820, resume);
  }

  bool Enabled() const {
    ctx.r10.u64 = fable2_ui_widget_method_enabled(base, kWidgetEnabled);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    return !ctx.cr6.eq;
  }

  void Header(uint32_t record, int32_t descriptor, bool in_r11 = false) const {
    ctx.cr6.compare<uint32_t>(record, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      auto& table = in_r11 ? ctx.r10 : ctx.r11;
      auto& address = in_r11 ? ctx.r9 : ctx.r10;
      table.s64 = kMethodDescriptors;
      address.u64 = table.u64 + descriptor;
    }
    fable2_ui_write_widget_method_descriptor(base, record, static_cast<uint32_t>(kMethodDescriptors + descriptor));
  }

  void Words(uint32_t record, std::initializer_list<uint32_t> words) const {
    fable2_ui_write_widget_method_arguments(base, record, words.begin(), static_cast<uint32_t>(words.size()));
  }

  void EnqueueNumber(uint32_t number_offset, int32_t descriptor, uint32_t entry,
                     uint32_t reserve, uint32_t submit) const {
    const bool receiver_in_r4 = number_offset == 4;
    const uint32_t frame = receiver_in_r4 ? 112 : 128;
    const uint32_t fp_register = receiver_in_r4 ? 32 : 40;
    ctx.r12.u64 = ctx.lr;
    if (receiver_in_r4) {
      REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
      REX_STORE_U64(ctx.r1.u32 - 24, ctx.r30.u64);
      REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    } else {
      Call(__savegprlr_29, entry);
      ctx.r29.u64 = number_offset == 8 ? ctx.r5.u64 : ctx.r4.u64;
    }
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - fp_register, ctx.f31.u64);
    Frame(frame);
    ctx.f31.u64 = ctx.f1.u64;
    ctx.r30.u64 = receiver_in_r4 ? ctx.r4.u64 : ctx.r3.u64;
    Reserve(ctx.r31, reserve);
    Header(ctx.r3.u32, descriptor);
    ctx.fpscr.disableFlushMode();
    fable2_ui_write_widget_number(base, ctx.r3.u32, ctx.f31.f64, ctx.r30.u32, ctx.r29.u32, number_offset);
    Submit(ctx.r31, submit);
    ctx.r1.u64 += frame;
    if (receiver_in_r4) {
      ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
      ctx.lr = ctx.r12.u64;
    }
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - fp_register);
    if (receiver_in_r4) {
      ctx.r30.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
      ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
    } else {
      __restgprlr_29(ctx, base);
    }
  }

  void EnqueuePosition(int32_t descriptor, uint32_t reserve, uint32_t submit) const {
    ctx.r12.u64 = ctx.lr;
    REX_STORE_U32(ctx.r1.u32 - 8, ctx.r12.u32);
    REX_STORE_U64(ctx.r1.u32 - 24, ctx.r30.u64);
    REX_STORE_U64(ctx.r1.u32 - 16, ctx.r31.u64);
    ctx.r12.s64 = -48;
    const uint32_t spill = (ctx.r1.u32 + ctx.r12.u32) & ~15u;
    const auto reverse = simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(VectorMaskL));
    const auto saved = simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(ctx.v127.u8));
    simde_mm_store_si128(reinterpret_cast<simde__m128i*>(REX_RAW_ADDR(spill)), simde_mm_shuffle_epi8(saved, reverse));
    Frame(160);
    ctx.v127 = ctx.v1;
    ctx.r30.u64 = ctx.r3.u64;
    Reserve(ctx.r31, reserve);
    ctx.r11.u64 = ctx.r3.u64;
    Header(ctx.r11.u32, descriptor, true);
    ctx.r9.u64 = ctx.r1.u64 + 96;
    ctx.r8.u64 = ctx.r9.u64;
    ctx.r10.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.fpscr.disableFlushMode();
    const auto position = fable2_ui_write_widget_position(base, ctx.r11.u32, ctx.r30.u32, ctx.v127.u8, ctx.r1.u32);
    ctx.f13.f64 = position.x;
    ctx.f12.f64 = position.y;
    ctx.f0.f64 = position.z;
    Submit(ctx.r31, submit);
    ctx.r1.u64 += 160;
    ctx.r12.u64 = REX_LOAD_U32(ctx.r1.u32 - 8);
    ctx.lr = ctx.r12.u64;
    ctx.r0.s64 = -48;
    const uint32_t restore = (ctx.r1.u32 + ctx.r0.u32) & ~15u;
    const auto vector = simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(REX_RAW_ADDR(restore)));
    simde_mm_store_si128(reinterpret_cast<simde__m128i*>(ctx.v127.u8), simde_mm_shuffle_epi8(vector, reverse));
    ctx.r30.u64 = REX_LOAD_U64(ctx.r1.u32 - 24);
    ctx.r31.u64 = REX_LOAD_U64(ctx.r1.u32 - 16);
  }

  void EnqueueReceiver(int32_t descriptor, uint32_t reserve, uint32_t submit) const {
    EnterInline(112, true);
    ctx.r11.s64 = kWidgetState;
    ctx.r30.u64 = ctx.r3.u64;
    if (Enabled()) {
      Reserve(ctx.r31, reserve);
      Header(ctx.r3.u32, descriptor);
      Words(ctx.r3.u32, {ctx.r30.u32});
      Submit(ctx.r31, submit);
    }
    LeaveInline(112, true);
  }

  void EnqueueWords(int32_t descriptor, uint32_t entry, uint32_t reserve, uint32_t submit) const {
    Enter(__savegprlr_28, entry, 128);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    Reserve(ctx.r31, reserve);
    ctx.r11.u64 = ctx.r3.u64;
    Header(ctx.r11.u32, descriptor, true);
    Words(ctx.r11.u32, {ctx.r30.u32, ctx.r29.u32, ctx.r28.u32});
    Submit(ctx.r31, submit);
    Leave(__restgprlr_28, 128);
  }

  void InitializeQueue() const {
    EnterInline(112, true);
    ctx.r30.s64 = kWidgetState;
    ctx.r11.u64 = fable2_ui_begin_widget_queue(base, kWidgetQueueState);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r10.u64 = 1;
      Reserve(ctx.r31, 0x82BFEB78);
      Header(ctx.r3.u32, -24104);
      Submit(ctx.r31, 0x82BFEB94);
      ctx.r11.u64 = fable2_ui_wait_widget_queue(base, kWidgetQueueState);
      ctx.cr6.compare<int32_t>(ctx.r11.s32, 2, ctx.xer);
      Call(sub_82C050A0, 0x82BFEBA4);
    }
    LeaveInline(112, true);
  }

  void EnqueueReference(bool has_receiver, int32_t descriptor, uint32_t entry, uint32_t reserve,
                        uint32_t init, uint32_t copy, uint32_t submit) const {
    const uint32_t frame = has_receiver ? 128 : 112;
    const uint32_t offset = has_receiver ? 8 : 4;
    Enter(has_receiver ? __savegprlr_28 : __savegprlr_29, entry, frame);
    ctx.r29.u64 = ctx.r3.u64;
    if (has_receiver) {
      ctx.r28.u64 = ctx.r4.u64;
    }
    Reserve(ctx.r30, reserve);
    ctx.r31.u64 = ctx.r3.u64;
    Header(ctx.r31.u32, descriptor);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64 + offset;
      Call(AtomicIncrement3_821F7798, init);
    }
    if (has_receiver) {
      Words(ctx.r31.u32, {ctx.r29.u32});
    }
    ctx.r4.u64 = has_receiver ? ctx.r28.u64 : ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64 + offset;
    Call(Construct16Byte_82275368, copy);
    Submit(ctx.r30, submit);
    Leave(has_receiver ? __restgprlr_28 : __restgprlr_29, frame);
  }

  void EnqueueText() const {
    Enter(__savegprlr_29, 0x82BFE7C8, 128);
    ctx.r29.u64 = ctx.r3.u64;
    Reserve(ctx.r30, 0x82BFE7E4);
    ctx.r31.u64 = ctx.r3.u64;
    Header(ctx.r31.u32, -24164);
    ctx.r5.s64 = -1;
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ConstructRefCounted_8222CF18, 0x82BFE80C);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndProcessAndProcess2119_8228A4C0, 0x82BFE814);
    Words(ctx.r31.u32, {ctx.r3.u32});
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(DestructRefCounted_82214F08, 0x82BFE820);
    Submit(ctx.r30, 0x82BFE828);
    Leave(__restgprlr_29, 128);
  }

  void CreateEvent(uint32_t resume) const {
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndCreateEvent_82B49990, resume);
  }

  void WaitAndCloseEvent(bool wait, uint32_t wait_resume, uint32_t close_resume) const {
    if (wait) {
      ctx.r5.u64 = 0;
      ctx.r4.s64 = -1;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(ProcessAndWaitMapStatus_82B49B50, wait_resume);
    }
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(CheckSuccess_Thunk_82B49B48, close_resume);
  }

  void EnqueueGatedEvent(bool transfer, int32_t descriptor, uint32_t entry, uint32_t create,
                         uint32_t reserve, uint32_t submit, uint32_t wait, uint32_t close) const {
    if (transfer) {
      Enter(__savegprlr_29, entry, 256);
      ctx.r29.u64 = ctx.r3.u64;
      ctx.r30.u64 = ctx.r4.u64;
    } else {
      EnterInline(240, true);
      ctx.r30.u64 = ctx.r3.u64;
    }
    ctx.r11.s64 = kWidgetState;
    if (Enabled()) {
      CreateEvent(create);
      Reserve(ctx.r31, reserve);
      ctx.r11.u64 = ctx.r3.u64;
      Header(ctx.r11.u32, descriptor, true);
      if (transfer) {
        ctx.r10.u64 = 0;
        ctx.r8.u64 = ctx.r1.u64 + 80;
        ctx.r9.u64 = fable2_ui_transfer_widget_argument(base, ctx.r11.u32, ctx.r29.u32, ctx.r30.u32, ctx.r8.u32);
      } else {
        ctx.r10.u64 = ctx.r1.u64 + 80;
        Words(ctx.r11.u32, {ctx.r30.u32, ctx.r10.u32});
      }
      Submit(ctx.r31, submit);
      WaitAndCloseEvent(true, wait, close);
    }
    if (transfer) {
      Leave(__restgprlr_29, 256);
    } else {
      LeaveInline(240, true);
    }
  }

  void EnqueueOptionalEvent() const {
    Enter(__savegprlr_29, 0x82BFE388, 256);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r31.u64 = ctx.r4.u64;
    CreateEvent(0x82BFE3A4);
    Reserve(ctx.r29, 0x82BFE3B8);
    Header(ctx.r3.u32, -24272);
    ctx.r31.u64 = ctx.r31.u8;
    const auto completion = fable2_ui_widget_completion(ctx.r1.u64, ctx.r31.u8);
    ctx.r11.u64 = completion.event;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    Words(ctx.r3.u32, {ctx.r30.u32, ctx.r11.u32});
    Submit(ctx.r29, 0x82BFE3F0);
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    WaitAndCloseEvent(completion.wait, 0x82BFE408, 0x82BFE410);
    Leave(__restgprlr_29, 256);
  }

  void EnqueueReferenceEvent() const {
    Enter(__savegprlr_26, 0x82BFE268, 272);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r4.u64;
    ctx.r28.u64 = ctx.r5.u64;
    ctx.r27.u64 = ctx.r6.u64;
    CreateEvent(0x82BFE28C);
    Reserve(ctx.r26, 0x82BFE2A0);
    ctx.r31.u64 = ctx.r3.u64;
    Header(ctx.r31.u32, -24284);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r31.u64 + 12;
      Call(AtomicIncrement3_821F7798, 0x82BFE2C0);
    }
    Words(ctx.r31.u32, {ctx.r30.u32, ctx.r28.u32});
    ctx.r4.u64 = ctx.r29.u64;
    ctx.r3.u64 = ctx.r31.u64 + 12;
    Call(Construct16Byte_82275368, 0x82BFE2D4);
    ctx.r30.u64 = ctx.r27.u8;
    const auto completion = fable2_ui_widget_completion(ctx.r1.u64, ctx.r30.u8);
    ctx.r11.u64 = completion.event;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    Words(ctx.r31.u32 + 12, {ctx.r11.u32});
    Submit(ctx.r26, 0x82BFE2F4);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    WaitAndCloseEvent(completion.wait, 0x82BFE30C, 0x82BFE314);
    Leave(__restgprlr_26, 272);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)      \
  extern "C" REX_FUNC(symbol) {                       \
    if (fable2::functrace::enabled()) {                \
      __imp__##symbol(ctx, base);                      \
      return;                                         \
    }                                                 \
    MethodCall{{ctx, base}}.operation(__VA_ARGS__);    \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiMethods.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
