#pragma once

#ifdef FABLE2_RUST_HOST

#include <span>
#include <string>
#include <string_view>

namespace fable2::graphics_settings {

enum class Option {
  GameplayLimit = 1, DisplayMode, Monitor, VSync, Aspect, Msaa, Fxaa, Filtering,
  MotionBlur, ShadowSoftness, Count,
};

struct Selection {
  int requested = -2;
  int active = -2;
  bool restart = false;
};

struct ConfigValue {
  std::string_view key;
  std::string_view toml;
};

void InitializeGameplayLimit();
Selection Read(Option option);
bool Save(Option option, int value);
bool WriteConfig(std::span<const ConfigValue> values, bool patches = false);
bool MotionBlurDisabled();
void RefreshDisplays();
std::string DisplayNamesLua();

}  // namespace fable2::graphics_settings

#endif
