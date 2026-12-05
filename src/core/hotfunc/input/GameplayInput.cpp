#include "fable_2_pch.h"
#include "core/fable2_game_state.h"
#include "input/gameplay_input.h"

#include <bit>
#include <cstring>
#include <string_view>
#include <rex/cvar.h>

REXCVAR_DEFINE_BOOL(gameplay_input_60hz, true, "Input",
                    "Sample and dispatch gameplay controls at 60 Hz on the game thread.");

extern "C" void ProcessAndProcessAndProcess1295_822B3900(PPCContext&, uint8_t*);
extern "C" void ProcessAndProcessAndProcess1292_821CCB20(PPCContext&, uint8_t*);
extern "C" void ProcessAndProcessAndProcess1314_829FA2E0(PPCContext&, uint8_t*);
extern "C" void __imp__sub_8244FAB0(PPCContext&, uint8_t*);
extern "C" void __imp__ProcessAndDispatchTypedValue_822286D0(PPCContext&, uint8_t*);

namespace {
thread_local float world_step_weight = 1.0f;
thread_local bool relative_zoom_action = false;

// Same two virtual dispatches as the device poll at guest PC 0x82277064.
uint32_t pad_manager(uint8_t* base) {
  const uint32_t holder = REX_LOAD_U32(0x8349E6ECu);
  if (!holder || REX_LOAD_U32(REX_LOAD_U32(holder) + 20) != 0x822C1BC8u) return 0;
  const uint32_t manager = REX_LOAD_U32(holder + 36);
  if (!manager || REX_LOAD_U32(REX_LOAD_U32(manager) + 8) != 0x822B3AA8u) return 0;
  return manager;
}
}  // namespace

namespace fable2::gameplay_input {

bool Enabled(uint8_t* base, uint32_t game) {
  if (!REXCVAR_GET(gameplay_input_60hz)) return false;
  const uint32_t state = gamestate::Top(base, game);
  constexpr uint32_t kWorldStateVtable = 0x8200249Cu;
  return state && REX_LOAD_U32(state) == kWorldStateVtable;
}
void SetSampleWeight(float world_ticks) { world_step_weight = world_ticks; }

void Service(PPCContext& ctx, uint8_t* base, bool poll_devices) {
  // A state transition can occur between a scheduled frame and its halfway poll.
  const uint32_t game = ctx.r31.u32;
  if (!Enabled(base, game)) return;
  const uint32_t manager = pad_manager(base);
  if (!manager) return;
  PPCContext input = ctx;
  input.r1.u32 -= 128;
  REX_STORE_U32(input.r1.u32, ctx.r1.u32);
  if (poll_devices) {
    input.r3.u64 = manager;
    ProcessAndProcessAndProcess1295_822B3900(input, base);
  }

  const uint32_t listeners = REX_LOAD_U32(game + 124);
  const uint32_t players = REX_LOAD_U32(game + 156);
  if (REX_LOAD_U8(game + 256) || !listeners || !players) return;

  // A menu opened from a supplemental tick queues its Lua calls while its
  // shared row parameters are overwritten. Let the normal game update handle
  // that input batch in order, including a quick press and release.
  const uint32_t first = REX_LOAD_U32(manager + 40);
  const uint32_t end = REX_LOAD_U32(manager + 44);
  if (first == end) return;
  // Guest 0x82188F20 builds a gamepad button event. Its caller maps the
  // Start and Back bits to button IDs 5 and 6. The queue stride is 72 bytes.
  constexpr uint32_t kEventSize = 72;
  constexpr uint32_t kGamepad = 1;
  constexpr uint8_t kStart = 5, kBack = 6;
  for (uint32_t event = first; event < end; event += kEventSize) {
    const uint8_t button = REX_LOAD_U8(event + 8);
    if ((button == kStart || button == kBack) && REX_LOAD_U32(event + 36) == kGamepad) return;
  }

  // The input portion of ProcessGameStateUpdate. The consumer resolves the
  // active bindings and delivers edges and axes in order. It can change state.
  input.r3.u64 = listeners;
  input.r4.u64 = players;
  input.r6.u64 = 1;
  input.f1.f64 = 1.0;
  ProcessAndProcessAndProcess1292_821CCB20(input, base);
  if (pad_manager(base) == manager) {
    input.r3.u64 = manager;
    ProcessAndProcessAndProcess1314_829FA2E0(input, base);
  }
}
}  // namespace fable2::gameplay_input

// The original game calls CameraMode.ProcessGameAction(self, action, x, y).
// Only relative vertical look adds HeightAdjustSpeed once per action. Scale
// the value the script reads so its deadzone, clamps and sensitivity stay
// in game units. Absolute height and horizontal rotation use different math.
extern "C" void sub_8244FAB0(PPCContext& ctx, uint8_t* base) {
  const bool previous = relative_zoom_action;
  relative_zoom_action = world_step_weight != 1.0f && ctx.lr == 0x8244E988u &&
                         REX_LOAD_U32(ctx.r5.u32) == 4u;
  __imp__sub_8244FAB0(ctx, base);
  relative_zoom_action = previous;
}

extern "C" void ProcessAndDispatchTypedValue_822286D0(PPCContext& ctx, uint8_t* base) {
  constexpr std::string_view field = "HeightAdjustSpeed";
  // Lua 5.1 GETTABLE opcode. The output is a VM register relative to L->base.
  if (relative_zoom_action && ctx.lr == 0x822DE2B8u && REX_LOAD_U32(ctx.r5.u32 + 4) == 4u) {
    const uint32_t key = REX_LOAD_U32(ctx.r5.u32);
    if (REX_LOAD_U32(key + 12) == field.size() &&
        std::memcmp(REX_RAW_ADDR(key + 16), field.data(), field.size()) == 0) {
      const uint32_t state = ctx.r3.u32;
      const uint32_t offset = ctx.r6.u32 - REX_LOAD_U32(state + 12);
      __imp__ProcessAndDispatchTypedValue_822286D0(ctx, base);
      const uint32_t result = REX_LOAD_U32(state + 12) + offset;
      if (REX_LOAD_U32(result + 4) == 3u) {
        const float value = std::bit_cast<float>(REX_LOAD_U32(result));
        REX_STORE_U32(result, std::bit_cast<uint32_t>(value * world_step_weight));
      }
      return;
    }
  }
  __imp__ProcessAndDispatchTypedValue_822286D0(ctx, base);
}

void fable2_hook_weight_movement_input(PPCRegister& x, PPCRegister& y) {
  x.f64 *= world_step_weight;
  y.f64 *= world_step_weight;
}
