#pragma once

#include <cstdint>

struct PPCContext;

namespace fable2::gameplay_input {

bool Enabled(uint8_t* base, uint32_t game);
void Service(PPCContext& ctx, uint8_t* base, bool poll_devices);
void SetSampleWeight(float world_ticks);

}  // namespace fable2::gameplay_input
