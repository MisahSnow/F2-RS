#if defined(FABLE2_RUST_HOST) && !defined(REXGLUE_PROFILE_GUEST_FUNCTIONS)

#include "fable_2_pch.h"
#include "core/fable2_func_trace.h"
#include "RustUiGuestFrame.h"

#include <array>
#include <bit>
#include <cstddef>
#include <exception>
#include <memory>
#include <type_traits>

DECLARE_REX_FUNC(__savegprlr_25);
DECLARE_REX_FUNC(__restgprlr_25);
DECLARE_REX_FUNC(ProcessAndProcessAndProcess154_82BC6A18);
#define UI_ENTRY(address, symbol, operation, ...) DECLARE_REX_FUNC(symbol);
#define UI_CALLEE(symbol, role) DECLARE_REX_FUNC(symbol);
#include "RustUiPatterns.inc"
#include "RustUiPatternMatch.inc"
#undef UI_CALLEE
#undef UI_ENTRY

namespace {

// MatchRegisters in ui_pattern_match.rs. Registers outside this set stay in
// PPCContext and are carried through each callback by the guest ABI.
#define MATCH_REGISTERS(X) \
  X(r0) X(r3) X(r4) X(r5) X(r6) X(r7) X(r8) X(r9) X(r10) X(r11) X(r12) \
  X(r25) X(r26) X(r27) X(r28) X(r29) X(r30) X(r31) X(ctr)

using Condition = std::array<uint8_t, 4>;
struct MatchRegisters {
#define FIELD(name) uint64_t name;
  MATCH_REGISTERS(FIELD)
#undef FIELD
  Condition cr0, cr6;
  uint8_t carry, overflow;

  explicit MatchRegisters(const PPCContext& ctx) { Load(ctx); }

  void Load(const PPCContext& ctx) {
#define LOAD(name) name = ctx.name.u64;
    MATCH_REGISTERS(LOAD)
#undef LOAD
    cr0 = std::bit_cast<Condition>(ctx.cr0);
    cr6 = std::bit_cast<Condition>(ctx.cr6);
    carry = ctx.xer.ca;
    overflow = ctx.xer.so;
  }

  void Store(PPCContext& ctx) const {
#define STORE(name) ctx.name.u64 = name;
    MATCH_REGISTERS(STORE)
#undef STORE
    ctx.cr0 = std::bit_cast<PPCCRRegister>(cr0);
    ctx.cr6 = std::bit_cast<PPCCRRegister>(cr6);
    ctx.xer.ca = carry;
    ctx.xer.so = overflow;
  }
};
#undef MATCH_REGISTERS

// Ordered as the Rust Service enum.
constexpr PPCFunc* kServices[] = {
    GetGlobalValue_82CB7D90, sub_82BD2F20, sub_82BD2A58, sub_82BD2CE8,
    sub_82BD2B20, sub_82BD2E98, sub_82BD2DC0, sub_82BD2FF8,
    ProcessAndProcessAndProcess154_82BC6A18,
};

struct MatchBridge {
  fable2::ui::GuestFrame frame;
  // Lua can longjmp from a guest call. Construct the exception only if
  // C++ catches one, when that guest call has already unwound.
  alignas(std::exception_ptr) std::byte exception_storage[sizeof(std::exception_ptr)];
  std::exception_ptr* exception = nullptr;
};
static_assert(std::is_trivially_destructible_v<MatchBridge>);

extern "C" bool fable2_ui_run_pattern(uint8_t* base, MatchRegisters& registers, void* bridge,
                                      bool (*call)(void*, MatchRegisters&, uint32_t, uint32_t));

bool CallGuest(void* opaque, MatchRegisters& registers, uint32_t service, uint32_t resume) noexcept {
  auto& bridge = *static_cast<MatchBridge*>(opaque);
  registers.Store(bridge.frame.ctx);
  try {
    bridge.frame.Call(kServices[service], resume);
  } catch (...) {
    bridge.exception = new (bridge.exception_storage) std::exception_ptr(std::current_exception());
    return false;
  }
  registers.Load(bridge.frame.ctx);
  return true;
}

}  // namespace

extern "C" REX_FUNC(sub_82BD2FF8) {
  if (fable2::functrace::enabled()) {
    __imp__sub_82BD2FF8(ctx, base);
    return;
  }
  MatchBridge bridge{{ctx, base}};
  bridge.frame.Enter(__savegprlr_25, 0x82BD3000, 176);
  MatchRegisters registers(ctx);
  if (!fable2_ui_run_pattern(base, registers, &bridge, CallGuest)) {
    auto exception = std::move(*bridge.exception);
    std::destroy_at(bridge.exception);
    std::rethrow_exception(exception);
  }
  registers.Store(ctx);
  bridge.frame.Leave(__restgprlr_25, 176);
}

#endif
