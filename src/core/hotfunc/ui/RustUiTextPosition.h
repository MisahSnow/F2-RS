#pragma once

#include <array>
#include <cstdint>

namespace fable2::ui {

struct TextPosition {
  std::array<uint8_t, 16> value, first, second, third, fourth;
  double default_component;
};

extern "C" TextPosition fable2_ui_text_position(uint8_t* base, uint32_t position, uint32_t stack);

}  // namespace fable2::ui
