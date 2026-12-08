#pragma once

#include <cstdint>

namespace fable2::ui {

struct WidgetMethod {
  uint32_t object;
  uint32_t table;
  uint32_t method;
};

extern "C" WidgetMethod fable2_ui_text_widget_method(uint8_t* base, uint32_t object, uint32_t slot);

}  // namespace fable2::ui
