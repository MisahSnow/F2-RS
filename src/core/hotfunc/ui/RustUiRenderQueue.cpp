#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"
#include "RustUiTextPosition.h"
#include "RustUiWidgetMethod.h"

#include <atomic>
#include <cstring>

#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiRenderQueue.inc"
#undef UI_ENTRY
#undef UI_CALLEE

DECLARE_REX_FUNC(__savegprlr_23);
DECLARE_REX_FUNC(__restgprlr_23);
DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(Allocate_OrDbgBreak_8221F388);
DECLARE_REX_FUNC(Free_Thunk_824FE010);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess1765_8223F888);
DECLARE_REX_FUNC(CheckSuccess_Thunk_82B49B48);
DECLARE_REX_FUNC(ProcessAndCreateEvent_82B49990);
DECLARE_REX_FUNC(ProcessEvent_Thunk_8223E950);
DECLARE_REX_FUNC(ProcessAndCallMethods_8223E958);
DECLARE_REX_FUNC(ProcessAndCheckMethod_8223E820);
DECLARE_REX_FUNC(AtomicIncrement3_821F7798);
DECLARE_REX_FUNC(DestructRefCounted_82214F08);
DECLARE_REX_FUNC(CopyAssign_RefCounted2_82265160);

namespace {

constexpr int64_t kTextState = -2093809664;
constexpr int64_t kQueue = kTextState + 19104;
constexpr int64_t kTypes = -2113863680;

struct WorkerPlan { int64_t formatter; uint32_t thread_config, worker_offset, format_resume, create_resume; };
struct QueueLayout { uint64_t entry_size; int64_t commands; uint64_t header_and_commands, allocation_size; };
struct RingInit { uint32_t capacity, zero, input, pending, cursor, count, tail, tail_cursor; };
struct QueueCursor { uint64_t cursor, limit_field, next; uint32_t limit; };
struct QueuePending { uint32_t expected, previous; uint64_t remaining; bool stored; };
struct QueueFront { uint32_t control, ring, used, stride; uint64_t record; uint32_t table, dispatch; };
struct DrawCommand {
  uint64_t first, second, third;
  uint32_t first_ref, flags, color, owner, style;
  double scale;
  fable2::ui::TextPosition position;
};
struct RenderArguments { uint32_t owner, style, color, flags; double scale; };
struct CommandPosition { double x, y, z; };
struct DefaultCommand { std::array<uint8_t, 16> position; double scale; };

extern "C" {
WorkerPlan fable2_ui_render_queue_worker(bool);
void fable2_ui_render_queue_reset(uint8_t*, uint32_t);
QueueLayout fable2_ui_render_queue_layout(uint8_t*, uint32_t, uint64_t, uint32_t);
uint8_t fable2_ui_render_queue_ready(uint8_t*, uint32_t);
void fable2_ui_render_queue_publish(uint8_t*, uint32_t, uint32_t);
uint8_t fable2_ui_render_queue_is_global_ready(uint8_t*);
void fable2_ui_render_queue_publish_global(uint8_t*);
void fable2_ui_render_queue_attach(uint8_t*, uint32_t, uint32_t);
RingInit fable2_ui_render_queue_ring_init(uint8_t*, uint32_t, uint32_t, uint64_t);
QueueCursor fable2_ui_render_queue_cursor(uint8_t*, uint32_t, uint64_t);
uint32_t fable2_ui_render_queue_advance(uint8_t*, uint32_t, uint32_t, uint32_t, uint32_t);
QueuePending fable2_ui_render_queue_release(uint8_t*, uint32_t, uint64_t);
QueueFront fable2_ui_render_queue_front(uint8_t*, uint32_t, bool);
uint32_t fable2_ui_render_queue_renderer(uint8_t*);
DrawCommand fable2_ui_render_queue_command(uint8_t*, uint32_t, uint32_t);
int64_t fable2_ui_render_queue_command_type(uint8_t*, uint32_t, bool);
CommandPosition fable2_ui_render_queue_write(uint8_t*, uint32_t, uint32_t, const uint8_t*, const RenderArguments*);
DefaultCommand fable2_ui_render_queue_default(uint8_t*, uint32_t);
uint32_t fable2_ui_text_record_argument(uint8_t*, uint32_t, uint32_t);
void fable2_ui_font_set_child(uint8_t*, uint32_t, uint32_t, uint32_t);
}

struct RenderQueueCall : fable2::ui::GuestFrame {
  uint32_t Field(uint32_t record, uint32_t offset) const {
    return fable2_ui_text_record_argument(base, record, offset);
  }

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

  void Invoke(uint32_t target, uint32_t resume) const {
    ctx.ctr.u64 = target;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void StartWorkers() const {
    Enter(__savegprlr_29, 0x82C03AC8, 512);
    ctx.r31.u64 = ctx.r3.u64;
    Call(sub_8221F168, 0x82C03AD4);
    ctx.r30.u64 = ctx.r3.u64;
    WorkerPlan plans[] = {fable2_ui_render_queue_worker(false), fable2_ui_render_queue_worker(true)};
    for (const auto& plan : plans) {
      Call(ProcessAndProcessAndProcess1109_82CA3B80, plan.format_resume - 40);
      ctx.r29.u64 = ctx.r3.u64;
      Call(GetGlobalField_8221EE38, plan.format_resume - 32);
      if (plan.worker_offset) ctx.r11.s64 = kTypes;
      else ctx.r10.s64 = kTypes;
      ctx.r7.u64 = ctx.r3.u64;
      ctx.r6.u64 = ctx.r30.u64;
      ctx.r5.u64 = ctx.r31.u64;
      ctx.r4.s64 = plan.formatter;
      ctx.r3.u64 = ctx.r1.u64 + plan.thread_config;
      ctx.r8.u64 = ctx.r29.u64;
      Call(ProcessAndProcessAndProcess1765_8223F888, plan.format_resume);
    }
    for (const auto& plan : plans) {
      ctx.r6.u64 = 0;
      ctx.r5.u64 = 0;
      ctx.r4.u64 = ctx.r1.u64 + plan.thread_config;
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(sub_82B499F0, plan.create_resume);
      ctx.r4.u64 = ctx.r3.u64;
      ctx.r3.u64 = ctx.r31.u64 + plan.worker_offset;
      Call(sub_82B49AE0, plan.create_resume + 12);
      ctx.r3.u64 = ctx.r1.u64 + 80;
      Call(CheckSuccess_Thunk_82B49B48, plan.create_resume + 20);
    }
    ctx.r3.u64 = 1;
    Leave(__restgprlr_29, 512);
  }

  void Construct() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64 + 28;
    fable2_ui_render_queue_reset(base, ctx.r31.u32);
    Call(InitializeCriticalSection_82B38560, 0x82C03BCC);
    ctx.r3.u64 = ctx.r31.u64 + 56;
    Call(InitializeCriticalSection_82B38560, 0x82C03BD4);
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void StartRing() const {
    Enter(__savegprlr_29, 0x82C03C88, 128);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r29.u64 = ctx.r5.u64;
    ctx.r30.u64 = ctx.r31.u64 + 4;
    ctx.r5.u64 = 0;
    ctx.r3.u64 = ctx.r30.u64;
    fable2_ui_font_set_child(base, ctx.r31.u32, 0, ctx.r4.u32);
    ctx.r4.u64 = 1;
    Call(ProcessAndCreateEvent_82B49990, 0x82C03CAC);
    ctx.r3.u64 = ctx.r30.u64 + 132;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 1;
    Call(ProcessAndCreateEvent_82B49990, 0x82C03CBC);

    const auto ring = fable2_ui_render_queue_ring_init(base, ctx.r31.u32, ctx.r1.u32, ctx.r29.u64);
    ctx.r7.u64 = ring.input;
    ctx.r3.u64 = ctx.r30.u64;
    ctx.r9.u64 = ring.zero;
    ctx.r8.u64 = ring.capacity;
    ctx.r6.u64 = ring.pending;
    ctx.r5.u64 = ring.cursor;
    ctx.r4.u64 = ring.count;
    ctx.r11.u64 = ring.tail;
    ctx.r10.u64 = ring.tail_cursor;
    Call(sub_82C03AC0, 0x82C03D04);
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_29, 128);
  }

  void Advance() const {
    EnterBare();
    const auto cursor = fable2_ui_render_queue_cursor(base, ctx.r3.u32, ctx.r4.u64);
    ctx.r10.u64 = cursor.cursor;
    ctx.r11.u64 = cursor.limit_field;
    ctx.r9.u64 = cursor.next;
    ctx.r8.u64 = cursor.limit;
    ctx.cr6.compare<int32_t>(ctx.r9.s32, ctx.r8.s32, ctx.xer);
    if (ctx.cr6.gt) ppc_trap(ctx, base, 22);
    const uint32_t limit = fable2_ui_render_queue_advance(base, ctx.r10.u32, ctx.r11.u32,
                                                        ctx.r9.u32, ctx.r1.u32 + 80);
    ctx.cr6.compare<int32_t>(ctx.r9.s32, static_cast<int32_t>(limit), ctx.xer);
    ctx.r11.u64 = Field(ctx.r3.u32, 0);
    ctx.r10.u64 = 0 - ctx.r4.u64;
    ctx.r6.u64 = ctx.r11.u64 + 268;
    do {
      std::atomic_thread_fence(std::memory_order_seq_cst);
      ctx.r7.u64 = REX_CHECK_GLOBAL_LOCK();
      std::atomic_thread_fence(std::memory_order_seq_cst);
      ctx.msr = (ctx.r13.u32 & 0x8020) | (ctx.msr & ~0x8020);
      REX_ENTER_GLOBAL_LOCK();
      const auto result = fable2_ui_render_queue_release(base, ctx.r6.u32, ctx.r10.u64);
      ctx.reserved.u32 = result.expected;
      ctx.r9.u64 = result.previous;
      ctx.r8.u64 = result.remaining;
      ctx.cr0.lt = false;
      ctx.cr0.gt = false;
      ctx.cr0.eq = result.stored;
      ctx.cr0.so = ctx.xer.so;
      std::atomic_thread_fence(std::memory_order_seq_cst);
      ctx.msr = (ctx.r7.u32 & 0x8020) | (ctx.msr & ~0x8020);
      REX_LEAVE_GLOBAL_LOCK();
    } while (!ctx.cr0.eq);
    ctx.r3.u64 += 136;
    Call(ProcessEvent_Thunk_8223E950, 0x82C03DA0);
    LeaveBare();
  }

  void Allocate() const {
    Enter(__savegprlr_29, 0x82C03DB8, 112);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.u64 = fable2_ui_render_queue_ready(base, ctx.r31.u32);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = 0;
      Leave(__restgprlr_29, 112);
      return;
    }
    const auto layout = fable2_ui_render_queue_layout(base, ctx.r31.u32, ctx.r4.u64, ctx.r5.u32);
    ctx.r30.u64 = layout.entry_size;
    ctx.r11.s64 = layout.commands;
    ctx.r29.u64 = layout.header_and_commands;
    ctx.r3.u64 = layout.allocation_size;
    Call(Allocate_OrDbgBreak_8221F388, 0x82C03DF4);
    ctx.r11.u64 = ctx.r3.u64;
    ctx.r3.u64 = 268;
    fable2_ui_render_queue_attach(base, ctx.r31.u32, ctx.r11.u32);
    Call(Allocate_OrDbgBreak_8221F388, 0x82C03E08);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r11.u64 = Field(ctx.r31.u32, 0);
      ctx.r5.u64 = ctx.r29.u64;
      ctx.r4.u64 = ctx.r11.u64 + ctx.r30.u64;
      Call(sub_82C03C80, 0x82C03E20);
    } else {
      ctx.r3.u64 = 0;
    }
    ctx.r11.u64 = 1;
    fable2_ui_render_queue_publish(base, ctx.r31.u32, ctx.r3.u32);
    ctx.r3.u64 = 1;
    Leave(__restgprlr_29, 112);
  }

  void Consume() const {
    EnterInline(112, true);
    ctx.r30.u64 = ctx.r3.u64;
    const auto front = fable2_ui_render_queue_front(base, ctx.r30.u32, true);
    ctx.r11.u64 = front.control;
    ctx.r9.u64 = front.stride;
    ctx.r10.u64 = front.ring;
    ctx.r8.u64 = front.used;
    ctx.cr6.compare<uint32_t>(front.used, front.stride, ctx.xer);
    if (!ctx.cr6.lt) {
      ctx.r31.u64 = front.record;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r11.u64 = front.table;
      ctx.r10.u64 = front.dispatch;
      Invoke(front.dispatch, 0x82C03E94);

      const auto release = fable2::ui::fable2_ui_text_widget_method(base, ctx.r31.u32, 0);
      ctx.r9.u64 = release.table;
      ctx.r4.u64 = 0;
      ctx.r3.u64 = ctx.r31.u64;
      ctx.r8.u64 = release.method;
      Invoke(release.method, 0x82C03EAC);
      ctx.r4.u64 = Field(ctx.r30.u32, 20);
      ctx.r3.u64 = Field(ctx.r30.u32, 4);
      Call(ProcessAndProcessAndProcess966_82C03D10, 0x82C03EB8);
    }
    LeaveInline(112, true);
  }

  void Drain() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    while (true) {
      const auto front = fable2_ui_render_queue_front(base, ctx.r31.u32, false);
      ctx.r3.u64 = front.control;
      ctx.r4.u64 = front.stride;
      ctx.r11.u64 = front.used;
      ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r4.s32, ctx.xer);
      if (!ctx.cr6.gt) break;
      Call(ProcessAndProcessAndProcess966_82C03D10, 0x82C03F00);
    }
    LeaveInline(96, false);
  }

  void InitializeGlobal() const {
    EnterInline(96, false);
    ctx.r31.s64 = kTextState;
    ctx.r11.u64 = fable2_ui_render_queue_is_global_ready(base);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    bool success = false;
    if (ctx.cr6.eq) {
      ctx.r11.s64 = kTextState;
      ctx.r5.u64 = 2048;
      ctx.r3.s64 = kQueue;
      ctx.r4.u64 = 48;
      Call(sub_82C03DB0, 0x82C03F7C);
      ctx.r10.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
      success = !ctx.cr6.eq;
      if (success) {
        ctx.r11.u64 = 1;
        fable2_ui_render_queue_publish_global(base);
      }
    }
    ctx.r3.u64 = success;
    LeaveInline(96, false);
  }

  void Draw() const {
    Enter(__savegprlr_28, 0x82C03FC0, 160);
    ctx.r6.s64 = kTextState;
    ctx.r11.u64 = fable2_ui_render_queue_renderer(base);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.fpscr.disableFlushMode();
      const auto command = fable2_ui_render_queue_command(base, ctx.r3.u32, ctx.r1.u32);
      ctx.cr6.compare<uint32_t>(command.first_ref, 0, ctx.xer);
      ctx.r11.u64 = ctx.r3.u64 + 16;
      ctx.r10.u64 = command.third;
      ctx.r9.u64 = command.second;
      ctx.r8.u64 = command.first;
      ctx.r7.u64 = command.style;
      ctx.r31.u64 = 4;
      ctx.f1.f64 = command.scale;
      ctx.r30.s64 = -2113929216;
      ctx.r5.u64 = command.color;
      ctx.r29.u64 = 8;
      ctx.r4.u64 = command.flags;
      ctx.r28.u64 = ctx.r1.u64 + 112;
      ctx.r3.u64 = command.owner;
      std::memcpy(ctx.v1.u8, command.position.value.data(), 16);
      std::memcpy(ctx.v63.u8, command.position.first.data(), 16);
      std::memcpy(ctx.v62.u8, command.position.second.data(), 16);
      std::memcpy(ctx.v61.u8, command.position.third.data(), 16);
      std::memcpy(ctx.v60.u8, command.position.fourth.data(), 16);
      ctx.f0.f64 = command.position.default_component;
      ctx.r6.u64 = fable2_ui_render_queue_renderer(base);
      Invoke(ctx.r6.u32, 0x82C04070);
    }
    Leave(__restgprlr_28, 160);
  }

  void ConstructCommand() const {
    EnterInline(96, false);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r11.s64 = kTypes;
    ctx.r10.s64 = fable2_ui_render_queue_command_type(base, ctx.r31.u32, true);
    for (uint32_t offset = 4; offset <= 12; offset += 4) {
      ctx.r3.u64 = ctx.r31.u64 + offset;
      Call(AtomicIncrement3_821F7798, 0x82C040A0 + (offset - 4) * 2);
    }
    ctx.r3.u64 = ctx.r31.u64;
    LeaveInline(96, false);
  }

  void DestroyCommand() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r30.u64 = ctx.r4.u64;
    for (uint32_t offset = 12; offset != 0; offset -= 4) {
      ctx.r3.u64 = ctx.r31.u64 + offset;
      Call(DestructRefCounted_82214F08, 0x82C040EC + (12 - offset) * 2);
    }
    ctx.r11.s64 = kTypes;
    ctx.r10.u64 = ctx.r30.u32 & 1;
    ctx.r9.s64 = fable2_ui_render_queue_command_type(base, ctx.r31.u32, false);
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    ctx.r3.u64 = ctx.r31.u64;
    if (!ctx.cr6.eq) {
      Call(Free_Thunk_824FE010, 0x82C0411C);
      ctx.r3.u64 = ctx.r31.u64;
    }
    LeaveInline(112, true);
  }

  void EnterSubmit() const {
    ctx.r12.u64 = ctx.lr;
    Call(__savegprlr_23, 0x82C04140);
    ctx.fpscr.disableFlushMode();
    REX_STORE_U64(ctx.r1.u32 - 88, ctx.f31.u64);
    ctx.r12.s64 = -112;
    const uint32_t spill = (ctx.r1.u32 + ctx.r12.u32) & ~15u;
    const auto reverse = simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(VectorMaskL));
    const auto saved = simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(ctx.v127.u8));
    simde_mm_store_si128(reinterpret_cast<simde__m128i*>(REX_RAW_ADDR(spill)), simde_mm_shuffle_epi8(saved, reverse));
    Frame(224);
    ctx.v127 = ctx.v1;
  }

  void LeaveSubmit() const {
    ctx.r1.u64 += 224;
    ctx.r0.s64 = -112;
    const uint32_t spill = (ctx.r1.u32 + ctx.r0.u32) & ~15u;
    const auto reverse = simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(VectorMaskL));
    const auto saved = simde_mm_load_si128(reinterpret_cast<const simde__m128i*>(REX_RAW_ADDR(spill)));
    simde_mm_store_si128(reinterpret_cast<simde__m128i*>(ctx.v127.u8), simde_mm_shuffle_epi8(saved, reverse));
    ctx.fpscr.disableFlushMode();
    ctx.f31.u64 = REX_LOAD_U64(ctx.r1.u32 - 88);
    __restgprlr_23(ctx, base);
  }

  void Submit() const {
    EnterSubmit();
    ctx.r29.u64 = ctx.r3.u64;
    ctx.f31.f64 = ctx.f1.f64;
    ctx.r28.u64 = ctx.r4.u64;
    ctx.r27.u64 = ctx.r5.u64;
    ctx.r26.u64 = ctx.r7.u64;
    ctx.r11.u64 = fable2_ui_render_queue_renderer(base);
    ctx.r25.u64 = ctx.r8.u64;
    ctx.r24.u64 = ctx.r9.u64;
    ctx.r23.u64 = ctx.r10.u64;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
    bool submitted = false;
    if (!ctx.cr6.eq) {
      ctx.r11.s64 = kTextState;
      ctx.r4.u64 = 0;
      ctx.r30.s64 = kQueue;
      ctx.r3.u64 = ctx.r30.u64;
      Call(ProcessAndCallMethods_8223E958, 0x82C041B0);
      ctx.r31.u64 = ctx.r3.u64;
      ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
      submitted = !ctx.cr6.eq;
      if (submitted) {
        Call(sub_82C04078, 0x82C041C0);
        const uint64_t strings[] = {ctx.r25.u64, ctx.r24.u64, ctx.r23.u64};
        for (uint32_t i = 0; i < 3; ++i) {
          ctx.r4.u64 = strings[i];
          ctx.r3.u64 = ctx.r31.u64 + 4 + i * 4;
          Call(CopyAssign_RefCounted2_82265160, 0x82C041CC + i * 12);
        }
        ctx.r10.u64 = ctx.r1.u64 + 96;
        ctx.r9.u64 = ctx.r1.u64 + 96;
        ctx.r11.u64 = ctx.r1.u64 + 80;
        ctx.r3.u64 = ctx.r30.u64;
        ctx.fpscr.disableFlushMode();
        const RenderArguments arguments{ctx.r29.u32, ctx.r26.u32, ctx.r27.u32, ctx.r28.u32, ctx.f31.f64};
        const auto position = fable2_ui_render_queue_write(base, ctx.r31.u32, ctx.r1.u32,
                                                           ctx.v127.u8, &arguments);
        ctx.f13.f64 = position.x;
        ctx.f12.f64 = position.y;
        ctx.f0.f64 = position.z;
        Call(ProcessAndCheckMethod_8223E820, 0x82C04230);
      }
    }
    ctx.r3.u64 = submitted;
    LeaveSubmit();
  }

  void SubmitDefault() const {
    Enter(__savegprlr_29, 0x82C04288, 176);
    ctx.r31.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 120;
    Call(AtomicIncrement3_821F7798, 0x82C04298);
    ctx.r30.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 116;
    Call(AtomicIncrement3_821F7798, 0x82C042A4);
    ctx.r29.u64 = ctx.r3.u64;
    ctx.r3.u64 = ctx.r1.u64 + 112;
    Call(AtomicIncrement3_821F7798, 0x82C042B0);
    ctx.r11.s64 = -2113929216;
    ctx.r8.u64 = ctx.r3.u64;
    ctx.r7.u64 = 0;
    ctx.r5.u64 = 0;
    ctx.r4.u64 = 0;
    ctx.r3.u64 = ctx.r31.u64;
    ctx.fpscr.disableFlushMode();
    const auto command = fable2_ui_render_queue_default(base, ctx.r1.u32);
    std::memcpy(ctx.v1.u8, command.position.data(), 16);
    ctx.f1.f64 = command.scale;
    ctx.r9.u64 = ctx.r29.u64;
    ctx.r10.u64 = ctx.r30.u64;
    Call(ProcessAndProcessAndProcess1344_82C04138, 0x82C042E0);
    ctx.r31.u64 = ctx.r3.u64;
    for (uint32_t offset = 0; offset < 12; offset += 4) {
      ctx.r3.u64 = ctx.r1.u64 + 112 + offset;
      Call(DestructRefCounted_82214F08, 0x82C042EC + offset * 2);
    }
    ctx.r3.u64 = ctx.r31.u64;
    Leave(__restgprlr_29, 176);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation, ...)            \
  extern "C" REX_FUNC(symbol) {                               \
    if (fable2::functrace::enabled()) {                        \
      __imp__##symbol(ctx, base);                              \
      return;                                                \
    }                                                        \
    RenderQueueCall{{ctx, base}}.operation(__VA_ARGS__);      \
  }
#define UI_CALLEE(symbol, role)
#include "RustUiRenderQueue.inc"
#undef UI_CALLEE
#undef UI_ENTRY

#endif
