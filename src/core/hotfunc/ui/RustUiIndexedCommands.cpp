#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable2_rust_guest_memory.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#define UI_ENTRY(address, symbol, operation) DECLARE_REX_FUNC(symbol);
#include "RustUiIndexedCommands.inc"
#undef UI_ENTRY

DECLARE_REX_FUNC(__savegprlr_28);
DECLARE_REX_FUNC(__restgprlr_28);
DECLARE_REX_FUNC(__savegprlr_29);
DECLARE_REX_FUNC(__restgprlr_29);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess335_82BAA1D0);
DECLARE_REX_FUNC(GetSingleton_82BA8718);
DECLARE_REX_FUNC(ProcessIndexedRegion2_82BA8F18);
DECLARE_REX_FUNC(ProcessAndInitializeString_82BA8798);

namespace {

constexpr int64_t kClassPage = -2112880640;

enum class RouteKind : uint8_t {
  Masked, Root, Empty, Enabled, Payload, PayloadEnabled, Keep, Forward, Warn,
};
struct CommandRoute {
  uint32_t tag, compared;
  uint8_t route, receiver_slot, command_slot;
  RouteKind kind;
};
struct CommandMethod { uint32_t receiver, vtable, method; };
struct CommandArguments { uint32_t command, payload, extra; };
struct CommandAlias { uint32_t tag, expected, previous; };
struct CommandCopy { uint32_t fallback; uint8_t flags, updated; };

extern "C" {
CommandRoute fable2_ui_command_route(uint8_t*, uint32_t);
CommandMethod fable2_ui_command_method(uint8_t*, uint32_t, uint32_t, bool);
CommandArguments fable2_ui_command_arguments(uint8_t*, uint32_t);
uint32_t fable2_ui_command_warning_method(uint8_t*);
void fable2_ui_copy_indexed_command(uint8_t*, uint32_t, uint32_t);
uint8_t fable2_ui_indexed_command_type(uint8_t*, uint32_t, uint32_t);
void fable2_ui_set_indexed_command_value(uint8_t*, uint32_t, uint32_t, uint32_t);
uint8_t fable2_ui_mark_indexed_command(uint8_t*, uint32_t);
CommandAlias fable2_ui_indexed_command_alias(uint8_t*, uint32_t, uint32_t);
CommandCopy fable2_ui_copy_command_alias(uint8_t*, uint32_t, uint32_t, uint32_t);
uint32_t fable2_ui_indexed_command_name(uint8_t*, uint32_t);
uint8_t fable2_ui_indexed_command_flags(uint8_t*, uint32_t);
void fable2_ui_indexed_command_rename(uint8_t*, uint32_t, uint32_t);
}

struct CommandCall : fable2::ui::GuestFrame {
  void Dispatch(uint64_t method, uint32_t resume) const {
    ctx.ctr.u64 = method;
    ctx.lr = resume;
    REX_CALL_INDIRECT_FUNC(ctx.ctr.u32);
  }

  void ResolveCommand() const {
    Enter(__savegprlr_29, 0x82BA9990, 144);
    ctx.r31.u64 = ctx.r4.u64;
    ctx.r29.u64 = ctx.r3.u64;
    ResolveAlias(0, 0x82BA99CC, 0x82BA99E4, 0x82BA9A48);
    ResolveAlias(1, 0x82BA9A7C, 0x82BA9A94, 0x82BA9AF8);
    ctx.r11.u64 = fable2_ui_indexed_command_flags(base, ctx.r31.u32);
    ctx.r10.u64 = ctx.r11.u32 & 0x40;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      ctx.r3.u64 = ctx.r29.u64 + 492;
      const auto target = fable2_ui_command_method(base, ctx.r3.u32, 88, false);
      ctx.r11.u64 = target.vtable;
      ctx.r4.u64 = fable2_ui_indexed_command_name(base, ctx.r31.u32);
      ctx.r10.u64 = target.method;
      Dispatch(ctx.r10.u64, 0x82BA9B20);
      ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        fable2_ui_indexed_command_rename(base, ctx.r31.u32, ctx.r3.u32);
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r3.u64 = ctx.r29.u64;
        Call(ProcessAndProcessAndProcess1810_82BA9E18, 0x82BA9B38);
      }
    }
    Leave(__restgprlr_29, 144);
  }

  void ResolveAlias(uint32_t index, uint32_t get, uint32_t alias_call, uint32_t store) const {
    const auto alias = fable2_ui_indexed_command_alias(base, ctx.r31.u32, index);
    ctx.r10.u64 = alias.tag;
    ctx.r11.u64 = alias.expected;
    ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r11.u32, ctx.xer);
    if (!ctx.cr6.eq) return;

    ctx.r30.u64 = alias.previous;
    ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
    if (!ctx.cr6.eq) {
      const auto first = fable2_ui_command_method(base, ctx.r29.u32, 32, false);
      ctx.r11.u64 = first.vtable;
      if (index == 1) ctx.r3.u64 = ctx.r29.u64;
      ctx.r10.u64 = first.method;
      Dispatch(ctx.r10.u64, get);
      const auto second = fable2_ui_command_method(base, ctx.r3.u32, 96, false);
      ctx.r9.u64 = second.vtable;
      ctx.r4.u64 = fable2_ui_indexed_command_name(base, ctx.r31.u32);
      ctx.r5.u64 = ctx.r30.u64;
      ctx.r8.u64 = second.method;
      Dispatch(ctx.r8.u64, alias_call);
      ctx.r7.u64 = ctx.r3.u8;
      ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
      if (!ctx.cr6.eq) {
        ctx.r11.u64 = fable2_ui_indexed_command_name(base, ctx.r31.u32);
        fable2_ui_set_indexed_command_value(base, ctx.r31.u32, 1 - index, ctx.r11.u32);
        return;
      }
    }

    ctx.r4.u64 = ctx.r1.u64 + 80;
    const auto copy = fable2_ui_copy_command_alias(base, ctx.r31.u32, ctx.r4.u32, index);
    ctx.ctr.u64 = 0;
    ctx.r10.u64 = copy.flags;
    ctx.r9.u64 = copy.updated;
    ctx.r3.u64 = ctx.r29.u64;
    ctx.r11.u64 = copy.fallback;
    Call(ProcessAndProcessAndProcess1810_82BA9E18, store);
  }

  void DispatchCommand() const {
    EnterInline(112, true);
    ctx.r31.u64 = ctx.r4.u64;
    const auto route = fable2_ui_command_route(base, ctx.r31.u32);
    ctx.r11.u64 = route.tag;
    ctx.r10.u64 = route.compared;
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
    switch (route.kind) {
      case RouteKind::Warn:
        ctx.r11.s64 = -2093940736;
        ctx.r10.s64 = kClassPage;
        ctx.r3.u64 = 2;
        ctx.r4.s64 = kClassPage - 15276;
        ctx.r9.u64 = fable2_ui_command_warning_method(base);
        Dispatch(ctx.r9.u64, 0x82BA9DFC);
        break;
      case RouteKind::Forward: {
        const auto target = fable2_ui_command_method(base, ctx.r3.u32, route.command_slot, true);
        ctx.r3.u64 = target.receiver;
        ctx.r4.u64 = ctx.r31.u64;
        ctx.r11.u64 = target.vtable;
        ctx.r10.u64 = target.method;
        Dispatch(ctx.r10.u64, 0x82BA9DFC);
        break;
      }
      case RouteKind::Root: {
        const auto target = fable2_ui_command_method(base, ctx.r3.u32, route.command_slot, false);
        const auto args = fable2_ui_command_arguments(base, ctx.r31.u32);
        ctx.r11.u64 = target.vtable;
        ctx.r4.u64 = args.payload;
        ctx.r5.u64 = args.command;
        ctx.r6.u64 = ctx.r7.u64 = ctx.r8.u64 = ctx.r9.u64 = 0;
        ctx.r10.u64 = target.method;
        Dispatch(ctx.r10.u64, 0x82BA9BD8);
        break;
      }
      default:
        DispatchNested(route);
        break;
    }
    LeaveInline(112, true);
  }

  void DispatchNested(const CommandRoute& route) const {
    struct Resume { uint32_t receiver, command; };
    constexpr Resume resumes[]{
        {0x82BA9B80, 0x82BA9B9C}, {0, 0}, {0x82BA9BFC, 0x82BA9C14},
        {0x82BA9C38, 0x82BA9C50}, {0x82BA9C74, 0x82BA9C8C},
        {0x82BA9CB0, 0x82BA9CCC}, {0x82BA9CF0, 0x82BA9D08},
        {0x82BA9D2C, 0x82BA9D44}, {0x82BA9D68, 0x82BA9D80},
        {0x82BA9DA4, 0x82BA9DFC},
    };
    const auto first = fable2_ui_command_method(base, ctx.r3.u32, route.receiver_slot, false);
    ctx.r11.u64 = first.vtable;
    ctx.r10.u64 = first.method;
    if (route.kind == RouteKind::Masked) {
      ctx.r30.u64 = REX_LOAD_U32(ctx.r31.u32 + 8);
    }
    Dispatch(ctx.r10.u64, resumes[route.route].receiver);
    const auto second = fable2_ui_command_method(base, ctx.r3.u32, route.command_slot, false);
    const auto args = fable2_ui_command_arguments(base, ctx.r31.u32);
    ctx.r9.u64 = second.vtable;
    ctx.r4.u64 = args.command;
    switch (route.kind) {
      case RouteKind::Masked:
        ctx.r5.u64 = ctx.r30.u32 & 0x07ffffff;
        ctx.r6.u64 = args.extra;
        break;
      case RouteKind::Empty: ctx.r5.u64 = 0; break;
      case RouteKind::Enabled: ctx.r5.u64 = 1; break;
      case RouteKind::PayloadEnabled: ctx.r6.u64 = 1; [[fallthrough]];
      case RouteKind::Payload: ctx.r5.u64 = args.payload; break;
      default: break;
    }
    ctx.r8.u64 = second.method;
    Dispatch(ctx.r8.u64, resumes[route.route].command);
  }

  void StoreCommand() const {
    Enter(__savegprlr_28, 0x82BA9E20, 128);
    ctx.r3.u64 += 324;
    ctx.r31.u64 = ctx.r4.u64;
    Call(ProcessAndProcessAndProcess335_82BAA1D0, 0x82BA9E30);
    ctx.r28.u64 = ctx.r3.u64;
    fable2_ui_copy_indexed_command(base, ctx.r31.u32, ctx.r28.u32);
    ctx.ctr.u64 = 0;
    ctx.r9.u64 = fable2_ui_indexed_command_type(base, ctx.r31.u32, 0);
    ctx.r10.s64 = ctx.r11.s64 = kClassPage;
    ctx.cr6.compare<uint32_t>(ctx.r9.u32, 5, ctx.xer);
    ctx.r30.s64 = kClassPage - 15140;
    ctx.r29.s64 = kClassPage - 15248;
    if (ctx.cr6.eq) StoreStringValue(0, 343, 0x82BA9E78, 0x82BA9E8C, 0x82BA9E9C);
    ctx.r11.u64 = fable2_ui_indexed_command_type(base, ctx.r31.u32, 1);
    ctx.cr6.compare<uint32_t>(ctx.r11.u32, 5, ctx.xer);
    if (ctx.cr6.eq) StoreStringValue(1, 346, 0x82BA9EB8, 0x82BA9ECC, 0x82BA9EDC);
    ctx.r11.u64 = fable2_ui_mark_indexed_command(base, ctx.r28.u32);
    ctx.r10.u64 = ctx.r11.u64 | 128;
    Leave(__restgprlr_28, 128);
  }

  void StoreStringValue(uint32_t index, uint32_t line, uint32_t get, uint32_t allocate,
                        uint32_t initialize) const {
    Call(GetSingleton_82BA8718, get);
    ctx.r4.u64 = 8;
    ctx.r5.u64 = ctx.r30.u64;
    ctx.r6.u64 = ctx.r29.u64;
    ctx.r7.u64 = line;
    Call(ProcessIndexedRegion2_82BA8F18, allocate);
    ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
    if (ctx.cr6.eq) {
      ctx.r3.u64 = 0;
    } else {
      ctx.r4.u64 = REX_LOAD_U32(ctx.r31.u32 + 8 + 4 * index);
      Call(ProcessAndInitializeString_82BA8798, initialize);
    }
    fable2_ui_set_indexed_command_value(base, ctx.r28.u32, index, ctx.r3.u32);
  }
};

}  // namespace

#define UI_ENTRY(address, symbol, operation)   \
  extern "C" REX_FUNC(symbol) {                 \
    if (fable2::functrace::enabled()) {          \
      __imp__##symbol(ctx, base);               \
      return;                                  \
    }                                          \
    CommandCall{{ctx, base}}.operation();       \
  }
#include "RustUiIndexedCommands.inc"
#undef UI_ENTRY

#endif
