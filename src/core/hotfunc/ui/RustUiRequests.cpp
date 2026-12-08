#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiWidgetMethod.h"

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiRequests.inc"
#undef UI_CALLEE
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_26);
DECLARE_REX_FUNC(__restgprlr_26);
DECLARE_REX_FUNC(__savegprlr_27);
DECLARE_REX_FUNC(__restgprlr_27);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(GetTimebase_8221EB58);
DECLARE_REX_FUNC(ProcessAndTimebaseAndProcess4_82CC0620);
DECLARE_REX_FUNC(GetCurrentTimeMillis_821882B0);
DECLARE_REX_FUNC(CriticalSection_EnterOrTry_82200688);
DECLARE_REX_FUNC(ProcessAndLeaveCritical_821C3628);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1042_82BFCB58);

namespace {

constexpr int64_t kState = -2093809664;

enum class TimerAction : uint32_t { Start, Stop, Reset };

struct TimerPlan {
  uint8_t running;
  bool read_clock;
};

struct TimerRead {
  uint64_t ticks;
  uint64_t frequency;
  uint64_t previous;
  uint64_t multiplied;
  uint64_t clock;
  uint64_t result;
};

struct PollResult {
  uint64_t clock;
  uint32_t interval, compare_left, compare_right;
  bool ready;
};
struct Channel { uint64_t lock_offset, index_sum; uint32_t list_offset; };
struct RemovedLinks { uint32_t previous, next, successor, predecessor; };

extern "C" {
uint32_t fable2_ui_initialize_timer(uint8_t*, uint32_t);
uint64_t fable2_ui_set_timer_frequency(uint8_t*, uint32_t, uint32_t);
TimerPlan fable2_ui_plan_timer(uint8_t*, uint32_t, TimerAction);
TimerRead fable2_ui_commit_timer(uint8_t*, uint32_t, uint32_t, TimerAction);
uint32_t fable2_ui_request_interval(uint8_t*, uint32_t);
PollResult fable2_ui_request_poll(uint8_t*, uint32_t, uint64_t);
void fable2_ui_request_reset_clock(uint8_t*, uint32_t, uint32_t);
uint8_t fable2_ui_request_started(uint8_t*);
uint8_t fable2_ui_request_stopping(uint8_t*);
uint64_t fable2_ui_request_prepare_workers(uint8_t*, uint32_t);
uint64_t fable2_ui_request_initialize_worker(uint8_t*, uint64_t, uint32_t);
void fable2_ui_request_publish_workers(uint8_t*);
Channel fable2_ui_request_channel(uint64_t);
uint64_t fable2_ui_request_table(bool);
RemovedLinks fable2_ui_request_unlink(uint8_t*, uint32_t);
uint32_t fable2_ui_request_decrement(uint8_t*, uint32_t);
uint64_t fable2_ui_request_scan(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_request_prepare_node(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_request_commit_node(uint8_t*, uint32_t, uint32_t);
uint32_t fable2_ui_request_read_clock(uint8_t*, uint32_t, bool);
}

struct RequestCall : fable2::ui::GuestFrame {
  void InitializeTimer() const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r10.s64 = -2113929216;
    ctx.r11.u64 = 0;
    ctx.r9.s64 = static_cast<int32_t>(fable2_ui_initialize_timer(base, ctx.r31.u32));
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndTimebaseAndProcess4_82CC0620, 0x82BBB200);
    ctx.r8.u64 = fable2_ui_set_timer_frequency(base, ctx.r31.u32, ctx.r1.u32 + 80);
    ctx.r3.u64 = ctx.r31.u64;
    Call(ProcessAndTimebaseAndProcess3_82BBB228, 0x82BBB210);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(112, false);
  }

  void StartTimer() const { UpdateTimer(TimerAction::Start, 0x82BBB250); }
  void StopTimer() const { UpdateTimer(TimerAction::Stop, 0x82BBB2D0); }
  void ResetTimer() const { UpdateTimer(TimerAction::Reset, 0x82BBB358); }

  void UpdateTimer(TimerAction action, uint32_t resume) const {
    EnterInline(112, false);
    ctx.r31.u64 = ctx.r3.u64;
    const auto plan = fable2_ui_plan_timer(base, ctx.r31.u32, action);
    ctx.r11.u64 = plan.running;
    ctx.cr6.compare<uint32_t>(plan.running, 0, ctx.xer);
    if (!plan.read_clock) {
      ctx.r11.u64 = action == TimerAction::Start;
      LeaveInline(112, false);
      return;
    }

    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(GetTimebase_8221EB58, resume);
    const auto timer = fable2_ui_commit_timer(base, ctx.r31.u32, ctx.r1.u32 + 80, action);
    ctx.r11.u64 = 983040;
    if (action == TimerAction::Reset) {
      ctx.r9.u64 = timer.ticks;
      ctx.r10.u64 = 1'000'000;
      ctx.r8.u64 = timer.frequency;
      ctx.r7.u64 = timer.multiplied;
      ctx.r6.u64 = timer.clock;
    } else {
      ctx.r8.u64 = timer.ticks;
      ctx.r10.u64 = action == TimerAction::Start;
      ctx.r9.u64 = 1'000'000;
      ctx.r7.u64 = timer.frequency;
      ctx.r6.u64 = timer.multiplied;
      if (action == TimerAction::Start) {
        ctx.r5.u64 = timer.clock;
      } else {
        ctx.r5.u64 = timer.previous;
        ctx.r4.u64 = timer.clock;
        ctx.r3.u64 = timer.result;
      }
    }
    LeaveInline(112, false);
  }

  void Poll() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = fable2_ui_request_interval(base, ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    bool ready = true;
    if (ctx.r11.u32 != 0) {
      Call(GetCurrentTimeMillis_821882B0, 0x82C08034);
      const auto poll = fable2_ui_request_poll(base, ctx.r31.u32, ctx.r3.u64);
      ctx.r10.u64 = poll.interval;
      ctx.r11.u64 = poll.clock;
      ctx.cr6.compare<uint32_t>(poll.compare_left, poll.compare_right, ctx.xer);
      ready = poll.ready;
    }
    ctx.r3.u64 = ready;
    LeaveInline(96, false);
  }

  void StartWorkers() const {
    Enter(__savegprlr_27, 0x82C080C8, 128);
    ctx.r27.s64 = kState;
    ctx.r28.u64 = ctx.r3.u64;
    ctx.r11.u64 = fable2_ui_request_started(base);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = 0;
      Leave(__restgprlr_27, 128);
      return;
    }
    ctx.r10.s64 = kState;
    ctx.r9.u64 = fable2_ui_request_prepare_workers(base, ctx.r4.u32);
    ctx.r11.u64 = 0;
    ctx.r31.u64 = ctx.r9.u64;
    ctx.r29.u64 = 0;
    ctx.r30.u64 = 5;
    do {
      const auto next = fable2_ui_request_initialize_worker(base, ctx.r31.u64, ctx.r29.u32);
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82B386B8, 0x82C0811C);
      ctx.r4.u64 = ctx.r28.u64;
      ctx.r3.u64 = ctx.r31.u64;
      Call(sub_82B38590, 0x82C08128);
      ctx.xer.ca = ctx.r30.u32 > 0;
      --ctx.r30.u64;
      ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
      ++ctx.r29.u64;
      ctx.r31.u64 = next;
    } while (!ctx.cr0.eq);
    ctx.r11.u64 = 1;
    ctx.r3.u64 = 1;
    fable2_ui_request_publish_workers(base);
    Leave(__restgprlr_27, 128);
  }

  void RemoveCursor() const {
    EnterInline(112, true);
    REX_STORE_U64(ctx.r1.u32 + 144, ctx.r5.u64);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 144);
    ctx.r31.u64 = ctx.r4.u64;
    REX_STORE_U64(ctx.r1.u32 + 80, ctx.r5.u64);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32 + 4);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 148);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
    ctx.r10.u64 = REX_LOAD_U32(ctx.r11.u32);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
    ctx.r9.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r9.u32, ctx.xer);
    REX_STORE_U32(ctx.r1.u32 + 148, ctx.r10.u32);
    if (ctx.r11.u32 != ctx.r9.u32) {
      ctx.r3.u64 = ctx.r11.u64;
      const auto links = fable2_ui_request_unlink(base, ctx.r11.u32);
      ctx.r10.u64 = links.previous;
      ctx.r9.u64 = links.next;
      ctx.r8.u64 = links.successor;
      ctx.r7.u64 = links.predecessor;
      Call(Free_Thunk_824FE010, 0x82C08220);
      ctx.r6.u64 = REX_LOAD_U64(ctx.r1.u32 + 144);
      ctx.r11.u64 = fable2_ui_request_decrement(base, ctx.r31.u32);
      ctx.r5.u64 = ctx.r11.u64 - 1;
      REX_STORE_U64(ctx.r30.u32, ctx.r6.u64);
    } else {
      ctx.r11.u64 = REX_LOAD_U64(ctx.r1.u32 + 144);
      REX_STORE_U64(ctx.r30.u32, ctx.r11.u64);
    }
    ctx.r3.u64 = ctx.r30.u64;
    LeaveInline(112, true);
  }

  void RemoveValue() const {
    Enter(__savegprlr_29, 0x82C08268, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r4.u32);
    ctx.r9.u64 = ctx.r31.u64;
    REX_STORE_U32(ctx.r1.u32 + 80, ctx.r9.u32);
    ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 4);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32);
    REX_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
    for (;;) {
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) ctx.cr6.compare<uint32_t>(ctx.r9.u32, ctx.r31.u32, ctx.xer);
      if (!ctx.r9.u32 || ctx.r9.u32 != ctx.r31.u32) ppc_trap(ctx, base, 22);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r30.u32, ctx.xer);
      if (ctx.cr6.eq) break;
      ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
      if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
      ctx.r10.u64 = REX_LOAD_U32(ctx.r9.u32 + 4);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
      if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
      const uint64_t match = fable2_ui_request_scan(base, ctx.r11.u32, ctx.r29.u32);
      ctx.r8.u64 = match >> 32;
      ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r29.u32, ctx.xer);
      if (static_cast<uint32_t>(match)) {
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r5.u64 = REX_LOAD_U64(ctx.r1.u32 + 80);
        ctx.r3.u64 = ctx.r1.u64 + 88;
        Call(ProcessAndProcessAndProcess1698_82C081A0, 0x82C082DC);
        ctx.r11.u64 = REX_LOAD_U64(ctx.r3.u32);
        REX_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r1.u32 + 84);
        ctx.r9.u64 = REX_LOAD_U32(ctx.r1.u32 + 80);
      } else {
        ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
        if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
        ctx.r11.u64 = REX_LOAD_U32(ctx.r11.u32);
        REX_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
      }
    }
    Leave(__restgprlr_29, 128);
  }

  void RunWorker() const {
    Enter(__savegprlr_28, 0x82C08318, 128);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
    ctx.cr6.compare<int32_t>(ctx.r11.s32, 5, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r3.s64 = -1;
      Leave(__restgprlr_28, 128);
      return;
    }
    Call(GetCurrentTimeMillis_821882B0, 0x82C0833C);
    fable2_ui_request_reset_clock(base, ctx.r29.u32, ctx.r3.u32);
    ctx.r9.s64 = kState;
    const auto locked = fable2_ui_request_channel(REX_LOAD_U32(ctx.r29.u32 + 20));
    ctx.r5.u64 = 1;
    ctx.r11.u64 = fable2_ui_request_table(true);
    ctx.r10.u64 = locked.lock_offset;
    ctx.r3.u64 = ctx.r1.u64 + 80;
    ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
    Call(CriticalSection_EnterOrTry_82200688, 0x82C08364);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r29.u32 + 20);
    ctx.r28.s64 = kState;
    ctx.r9.u64 = static_cast<uint32_t>(ctx.r11.u32 * 2);
    const auto ready = fable2_ui_request_channel(ctx.r11.u64);
    ctx.r7.u64 = ready.index_sum;
    ctx.r8.u64 = fable2_ui_request_table(false);
    ctx.r6.u64 = fable2_ui_request_stopping(base);
    ctx.r11.u64 = ready.list_offset;
    ctx.r30.u64 = ctx.r11.u64 + ctx.r8.u64;
    ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
    while (ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r29.u64;
      Call(CheckTimeoutCondition_82C08010, 0x82C08398);
      ctx.r11.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) DispatchRequests();
      ctx.r4.u64 = 1;
      ctx.r3.u64 = 1;
      Call(ByteValueCheck_82CBC678, 0x82C08410);
      ctx.r11.u64 = fable2_ui_request_stopping(base);
      ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    }
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndLeaveCritical_821C3628, 0x82C08424);
    ctx.r3.u64 = 0;
    Leave(__restgprlr_28, 128);
  }

  void DispatchRequests() const {
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(AcquireCriticalSection_82B3DF70, 0x82C083AC);
    ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
    ctx.r31.u64 = REX_LOAD_U32(ctx.r11.u32);
    for (;;) {
      ctx.r11.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r11.u32, ctx.xer);
      if (ctx.cr6.eq) break;
      ctx.r3.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
      const auto method = fable2::ui::fable2_ui_text_widget_method(base, ctx.r3.u32, 0);
      ctx.r11.u64 = method.table;
      ctx.r10.u64 = method.method;
      ctx.ctr.u64 = ctx.r10.u64;
      ctx.lr = 0x82C083E4;
      REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
      ctx.r9.u64 = REX_LOAD_U32(ctx.r30.u32 + 4);
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, ctx.r9.u32, ctx.xer);
      if (ctx.cr6.eq) ppc_trap(ctx, base, 22);
      ctx.r31.u64 = REX_LOAD_U32(ctx.r31.u32);
    }
    ctx.r3.u64 = ctx.r1.u64 + 80;
    Call(ProcessAndLeaveCritical_821C3628, 0x82C08404);
  }

  void ChangeRequest(bool insert) const {
    EnterInline(128, true);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r30.u64 = ctx.r3.u64;
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 5, ctx.xer);
    if (ctx.cr6.lt) {
      const auto channel = fable2_ui_request_channel(ctx.r31.u64);
      const uint32_t lock = insert ? 96 : 88;
      ctx.r11.u64 = fable2_ui_request_table(true);
      ctx.r10.u64 = channel.lock_offset;
      ctx.r5.u64 = 0;
      ctx.r4.u64 = ctx.r10.u64 + ctx.r11.u64;
      ctx.r3.u64 = ctx.r1.u64 + lock;
      Call(CriticalSection_EnterOrTry_82200688, insert ? 0x82C08570 : 0x82C08470);
      REX_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
      ctx.r9.u64 = channel.index_sum;
      ctx.r10.u64 = fable2_ui_request_table(false);
      ctx.r11.u64 = channel.list_offset;
      ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
      if (insert) {
        ctx.r5.u64 = ctx.r1.u64 + 80;
        REX_STORE_U32(ctx.r1.u32 + 88, ctx.r3.u32);
        ctx.r8.u64 = REX_LOAD_U32(ctx.r3.u32 + 4);
        REX_STORE_U32(ctx.r1.u32 + 92, ctx.r8.u32);
        ctx.r4.u64 = REX_LOAD_U64(ctx.r1.u32 + 88);
        Call(sub_82C084B8, 0x82C085A4);
      } else {
        ctx.r4.u64 = ctx.r1.u64 + 80;
        Call(sub_82C08260, 0x82C08494);
      }
      ctx.r3.u64 = ctx.r1.u64 + lock;
      Call(ProcessAndLeaveCritical_821C3628, insert ? 0x82C085AC : 0x82C0849C);
    }
    LeaveInline(128, true);
  }

  void InsertNode() const {
    Enter(__savegprlr_26, 0x82C084C0, 144);
    REX_STORE_U64(ctx.r1.u32 + 168, ctx.r4.u64);
    ctx.r27.u64 = ctx.r3.u64;
    ctx.r29.u64 = REX_LOAD_U32(ctx.r1.u32 + 172);
    ctx.r3.u64 = 12;
    ctx.r26.u64 = ctx.r5.u64;
    ctx.r28.u64 = REX_LOAD_U32(ctx.r29.u32 + 4);
    Call(Allocate_OrDbgBreak_8221F388, 0x82C084E0);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
    ctx.r30.u64 = ctx.r31.u64 + 4;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    ctx.xer.ca = ctx.r31.u32 > UINT32_MAX - 8;
    ctx.r11.u64 = ctx.r31.u64 + 8;
    ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
    const uint32_t value = fable2_ui_request_prepare_node(base, ctx.r31.u32, ctx.r29.u32,
                                                        ctx.r28.u32, ctx.r26.u32);
    if (!ctx.cr0.eq) ctx.r10.u64 = value;
    ctx.r4.u64 = 1;
    ctx.r3.u64 = ctx.r27.u64;
    Call(ProcessAndProcessAndProcess1732_82C492E8, 0x82C0851C);
    ctx.r11.u64 = fable2_ui_request_commit_node(base, ctx.r31.u32, ctx.r29.u32);
    Leave(__restgprlr_26, 144);
  }

  void AddRequest() const { ChangeRequest(true); }
  void RemoveRequest() const { ChangeRequest(false); }

  void ReadClock() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    Call(ProcessAndProcessAndProcess1042_82BFCB58, 0x82C085E0);
    ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
    ctx.r3.u64 = fable2_ui_request_read_clock(base, ctx.r3.u32, !ctx.cr6.eq);
    LeaveInline(96, false);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)    \
  extern "C" REX_FUNC(symbol) {                  \
    if (fable2::functrace::enabled()) {           \
      __imp__##symbol(ctx, base);                 \
      return;                                   \
    }                                            \
    RequestCall{{ctx, base}}.operation();         \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiRequests.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
