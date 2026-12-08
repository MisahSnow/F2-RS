#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"

#define UI_HOOK(address, symbol, replacement) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiMenu.inc"
#undef UI_CALLEE
#undef UI_HOOK

DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);

namespace {

struct MenuButton {
  uint32_t matched;
  uint32_t kind;
};

struct MenuClock {
  double ticks;
  double elapsed;
  double seconds;
  double rounded;
};

struct EnqueueResult {
  uint64_t count;
  uint32_t previous;
};

struct TimedInput {
  double timestamp;
  uint32_t kind;
  bool due;
};

struct HeldInput {
  uint32_t node;
  uint32_t field;
  uint32_t controller;
  uint32_t current_sentinel;
  uint32_t trap_count;
  bool examined;
  bool read_controller;
};

struct AppliedInput {
  uint32_t controller;
  uint32_t features;
  double position;
  double transition;
};

extern "C" {
MenuButton fable2_menu_button(uint16_t, uint64_t);
MenuClock fable2_menu_clock(int64_t, double, double);
void fable2_menu_event_template(uint8_t*, uint32_t, uint32_t);
void fable2_menu_stamp_payload(uint8_t*, uint32_t, uint8_t, uint32_t, uint32_t);
void fable2_menu_stamp_dispatch(uint8_t*, uint32_t, uint64_t);
void fable2_menu_init_node(uint8_t*, uint32_t, uint32_t, uint32_t);
EnqueueResult fable2_menu_enqueue_node(uint8_t*, uint32_t, uint32_t, uint32_t);
TimedInput fable2_menu_pending_input(uint8_t*, uint32_t, double);
HeldInput fable2_menu_find_held_input(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
AppliedInput fable2_menu_apply_press(uint8_t*, uint32_t, uint32_t);
double fable2_ui_expand_float(uint32_t);
uint32_t fable2_ui_float_bits(double);
}

struct MenuCalls {
  PPCContext& ctx;
  uint8_t* base;

  void Call(PPCFunc* guest, uint32_t resume) const {
    ctx.lr = resume;
    guest(ctx, base);
  }

  void Frame(uint32_t bytes) const {
    const uint32_t frame = ctx.r1.u32 - bytes;
    REX_STORE_U32(frame, ctx.r1.u32);
    ctx.r1.u32 = frame;
  }

  uint32_t Word(uint32_t address, uint32_t offset = 0) const {
    return REX_LOAD_U32(address + offset);
  }

  void CopyPayload(uint64_t destination, uint64_t source, uint32_t resume) const {
    ctx.r3.u64 = destination;
    ctx.r4.u64 = source;
    ctx.r5.u64 = 56;
    Call(MemCpy_SdkRuntime_82CA2C60, resume);
  }

  void QueueEvent() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_26, 0x82BE3F38);
    Frame(208);
    REX_STORE_U64(ctx.r1.u32 + 232, ctx.r4.u64);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r28.u64 = Word(ctx.r1.u32, 236);
    ctx.r26.u64 = ctx.r5.u64;
    ctx.r27.u64 = Word(ctx.r28.u32, 4);
    ctx.r3.u64 = 64;
    Call(Allocate_OrDbgBreak_8221F388, 0x82BE3F58);

    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r31.u64 + 4;
    fable2_menu_init_node(base, ctx.r31.u32, ctx.r28.u32, ctx.r27.u32);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    ctx.xer.ca = ctx.r31.u32 > UINT32_MAX - 8;
    ctx.r3.u64 = ctx.r31.u64 + 8;
    ctx.cr0.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
    if (!ctx.cr0.eq) {
      CopyPayload(ctx.r3.u64, ctx.r26.u64, 0x82BE3F8C);
    }

    ctx.r11.u64 = 76677120;
    ctx.r10.u64 = Word(ctx.r29.u32, 8);
    ctx.r9.u64 = ctx.r11.u64 | 18724;
    ctx.r8.u64 = ctx.r9.u64 - ctx.r10.u64;
    ctx.cr6.compare<uint32_t>(ctx.r8.u32, 1, ctx.xer);
    if (ctx.cr6.lt) {
      ReportQueueLimit();
    }
    const auto result = fable2_menu_enqueue_node(base, ctx.r29.u32, ctx.r28.u32, ctx.r31.u32);
    ctx.r11.u64 = result.count;
    ctx.r10.u64 = result.previous;
    ctx.r1.u64 += 208;
    __restgprlr_26(ctx, base);
  }

  void ReportQueueLimit() const {
    ctx.r11.s64 = -2113273856;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r11.u64 + 11140;
    Call(SetString_822F2020, 0x82BE3FB4);
    ctx.r4.u64 = ctx.r1.u64 + 80;
    ctx.r3.u64 = ctx.r1.u64 + 112;
    Call(sub_826C3EF0, 0x82BE3FC0);
    ctx.r10.s64 = -2113273856;
    ctx.r3.u64 = ctx.r1.u64 + 112;
    ctx.r27.u64 = ctx.r10.u64 + 5696;
    REX_STORE_U32(ctx.r1.u32 + 112, ctx.r27.u32);
    Call(sub_822F1F00, 0x82BE3FD4);
    REX_STORE_U32(ctx.r1.u32 + 112, ctx.r27.u32);
    ctx.r3.u64 = ctx.r1.u64 + 112;
    Call(sub_826C3FA8, 0x82BE3FE0);
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndFreeAndProcess9_82171810, 0x82BE3FE8);
  }

  void DispatchPress() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_27, 0x82188F28);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 64, ctx.f30.u64);
    REX_STORE_U64(ctx.r1.u32 - 56, ctx.f31.u64);
    Frame(304);
    ctx.r11.s64 = -2113273856;
    ctx.r10.u64 = REX_LOAD_U16(ctx.r4.u32);
    const auto button = fable2_menu_button(ctx.r10.u16, ctx.r5.u64);
    ctx.r9.u64 = ctx.r1.u64 + 96;
    ctx.f30.f64 = ctx.f1.f64;
    ctx.r30.u64 = ctx.r11.u64 - 27456;
    ctx.r31.u64 = 0;
    ctx.r8.u64 = button.matched;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r6.u64;
    const uint32_t default_value = Word(ctx.r30.u32, -12);
    ctx.f31.f64 = fable2_ui_expand_float(default_value);
    ctx.r27.u64 = ctx.r7.u64;
    const uint32_t rounded_default = fable2_ui_float_bits(ctx.f31.f64);
    fable2_menu_event_template(base, ctx.r9.u32, rounded_default);
    ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r1.u64 + 80;

    const bool pressed = button.kind == 13;
    Call(GetTimebase_8221EB58, pressed ? 0x82188F98 : 0x82188FD8);
    ctx.fpscr.disableFlushMode();
    const uint64_t time_bits = REX_LOAD_U64(ctx.r1.u32 + 80);
    const uint32_t pressure = pressed ? Word(ctx.r30.u32) : rounded_default;
    REX_STORE_U32(ctx.r1.u32 + 108, pressure);
    ctx.r11.s64 = -2092367872;
    ctx.r10.s64 = -2092367872;
    ctx.r9.u64 = button.kind;
    ctx.f0.u64 = REX_LOAD_U64(ctx.r11.u32 + 28352);
    ctx.f13.u64 = REX_LOAD_U64(ctx.r10.u32 + 28360);
    const auto clock = fable2_menu_clock(static_cast<int64_t>(time_bits), ctx.f0.f64, ctx.f13.f64);
    if (pressed) {
      ctx.f12.f64 = clock.ticks;
      ctx.f11.f64 = clock.elapsed;
      ctx.f10.f64 = clock.seconds;
      ctx.f9.f64 = clock.rounded;
    } else {
      ctx.f12.u64 = time_bits;
      ctx.f11.f64 = clock.ticks;
      ctx.f10.f64 = clock.elapsed;
      ctx.f9.f64 = clock.seconds;
      ctx.f8.f64 = clock.rounded;
    }
    const uint32_t seconds = fable2_ui_float_bits(clock.rounded);
    REX_STORE_U32(ctx.r1.u32 + 148, seconds);
    REX_STORE_U32(ctx.r1.u32 + 144, seconds);
    ctx.r11.u64 = Word(ctx.r28.u32, 4);
    ctx.r8.u64 = 1;
    fable2_menu_stamp_payload(base, ctx.r1.u32 + 96, ctx.r29.u8, ctx.r11.u32, ctx.r9.u32);
    CopyPayload(ctx.r1.u64 + 160, ctx.r1.u64 + 96, 0x82189034);
    ctx.fpscr.disableFlushMode();
    fable2_menu_stamp_dispatch(base, ctx.r1.u32 + 160, ctx.f30.u64);
    ctx.r4.u64 = ctx.r1.u64 + 160;
    ctx.r3.u64 = ctx.r27.u64;
    Call(ProcessAndProcessAndProcess1934_829FA5E8, 0x82189048);
    ctx.r1.u64 += 304;
    ctx.fpscr.disableFlushMode();
    ctx.f30.u64 = REX_LOAD_U64(ctx.r1.u32 - 64);
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 56);
    __restgprlr_27(ctx, base);
  }

  void ConsumePress() const {
    fable2_menu_event_template(base, ctx.r1.u32 + 112, fable2_ui_float_bits(ctx.f31.f64));
    ctx.r11.u64 = ctx.r1.u64 + 112;
    ctx.r31.u64 = ctx.r28.u64 + 8;
    ctx.r5.u64 = ctx.r1.u64 + 112;
    ctx.r10.u64 = Word(ctx.r28.u32, 12);
    ctx.r3.u64 = ctx.r31.u64;
    REX_STORE_U32(ctx.r1.u32 + 92, ctx.r10.u32);
    REX_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
    ctx.r4.u64 = REX_LOAD_U64(ctx.r1.u32 + 88);
    Call(FrontMenu_InputEvent, 0x82185D38);

    ctx.r10.u64 = Word(ctx.r28.u32, 12);
    ctx.r9.s64 = ctx.r10.s32;
    ctx.r11.u64 = Word(ctx.r9.u32, 4);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.eq) {
      ppc_trap(ctx, base, 22);
      ppc_trap(ctx, base, 22);
    }
    ctx.fpscr.disableFlushMode();
    const auto applied = fable2_menu_apply_press(base, ctx.r11.u32, ctx.r30.u32);
    ctx.r10.u64 = applied.controller;
    ctx.f0.f64 = applied.transition;
    ctx.f12.f64 = applied.transition;
    ctx.f13.f64 = applied.position;
    ctx.r8.u64 = applied.features;
  }

  void ConsumeRelease() const {
    ctx.r4.u64 = ctx.r28.u64 + 8;
    ctx.r9.u64 = Word(ctx.r28.u32, 12);
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r4.u32);
    ctx.r11.u64 = Word(ctx.r9.u32);
    REX_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
    const auto held = fable2_menu_find_held_input(
        base, ctx.r4.u32, ctx.r9.u32, ctx.r30.u32, ctx.r11.u32);
    ctx.r11.u64 = held.node;
    if (held.examined) {
      ctx.r10.u64 = held.current_sentinel;
      ctx.r8.u64 = held.field;
      if (held.read_controller) {
        ctx.r7.u64 = held.controller;
      }
    }
    for (uint32_t i = 0; i < held.trap_count; ++i) {
      ppc_trap(ctx, base, 22);
    }
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    REX_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
    if (!ctx.cr6.eq) {
      ctx.cr6.compare<uint32_t>(held.field, held.controller, ctx.xer);
      ctx.r3.u64 = ctx.r1.u64 + 96;
      ctx.r5.u64 = REX_LOAD_U64(ctx.r1.u32 + 80);
      Call(ProcessAndProcessAndProcess1642_82A666A8, 0x82185E18);
    }
  }

  void PollEvents() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_25, 0x82185C98);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 80, ctx.f30.u64);
    REX_STORE_U64(ctx.r1.u32 - 72, ctx.f31.u64);
    Frame(272);
    ctx.r25.u64 = ctx.r4.u64;
    ctx.f30.f64 = ctx.f1.f64;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r29.u64 = 0;
    ctx.r30.u64 = Word(ctx.r25.u32, 4);
    ctx.r11.u64 = Word(ctx.r25.u32, 8);
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = -2113273856;
      ctx.r26.u64 = 14;
      ctx.r27.u64 = 1;
      ctx.f31.f64 = fable2_ui_expand_float(Word(ctx.r11.u32, -27468));
    }
    while (!ctx.cr6.eq) {
      ctx.fpscr.disableFlushMode();
      const auto event = fable2_menu_pending_input(base, ctx.r30.u32, ctx.f30.f64);
      ctx.f0.f64 = event.timestamp;
      ctx.cr6.compare(ctx.f0.f64, ctx.f30.f64);
      if (event.due) {
        ctx.r11.u64 = event.kind;
        ctx.cr6.compare<int32_t>(ctx.r11.s32, 13, ctx.xer);
        if (ctx.cr6.eq) {
          ConsumePress();
        } else {
          ctx.cr6.compare<int32_t>(ctx.r11.s32, 15, ctx.xer);
          if (ctx.cr6.eq) {
            ConsumeRelease();
          }
        }
      }
      ctx.r11.u64 = Word(ctx.r25.u32, 8);
      ctx.r30.u64 += 72;
      ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r11.u32, ctx.xer);
    }

    ctx.r11.u64 = Word(ctx.r28.u32, 12);
    ctx.r30.u64 = ctx.r28.u64 + 8;
    ctx.r31.u64 = Word(ctx.r11.u32);
    for (;;) {
      ctx.r11.u64 = Word(ctx.r30.u32, 4);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.eq) {
        break;
      }
      ctx.r11.u64 = Word(ctx.r30.u32, 4);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.eq) {
        ppc_trap(ctx, base, 22);
      }
      CopyPayload(ctx.r1.u64 + 112, ctx.r31.u64 + 8, 0x82185E74);
      ctx.fpscr.disableFlushMode();
      fable2_menu_stamp_dispatch(base, ctx.r1.u32 + 112, ctx.f30.u64);
      ctx.r4.u64 = ctx.r1.u64 + 112;
      ctx.r3.u64 = ctx.r25.u64;
      Call(ProcessAndProcessAndProcess1934_829FA5E8, 0x82185E88);
      ctx.r11.u64 = Word(ctx.r30.u32, 4);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.eq) {
        ppc_trap(ctx, base, 22);
      }
      ctx.r31.u64 = Word(ctx.r31.u32);
    }
    ctx.r1.u64 += 272;
    ctx.fpscr.disableFlushMode();
    ctx.f30.u64 = REX_LOAD_U64(ctx.r1.u32 - 80);
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 72);
    __restgprlr_25(ctx, base);
  }
};

}  // namespace

extern "C" REX_FUNC(fable2_rust_queue_menu_event) {
  if (fable2::functrace::enabled()) {
    __imp__FrontMenu_InputEvent(ctx, base);
    return;
  }
  MenuCalls{ctx, base}.QueueEvent();
}

extern "C" REX_FUNC(fable2_rust_dispatch_menu_press) {
  if (fable2::functrace::enabled()) {
    __imp__FrontMenu_PressBitDispatch(ctx, base);
    return;
  }
  MenuCalls{ctx, base}.DispatchPress();
}

extern "C" REX_FUNC(fable2_rust_poll_menu_events) {
  if (fable2::functrace::enabled()) {
    __imp__FrontMenu_PollEventQueue(ctx, base);
    return;
  }
  MenuCalls{ctx, base}.PollEvents();
}

#endif
