#include "fable2_graphics_settings.h"

#ifdef FABLE2_RUST_HOST

#include "fable2_config.h"

#include <SDL3/SDL.h>
#include <rex/cvar.h>
#include <rex/logging.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <charconv>
#include <cctype>
#include <iomanip>
#include <mutex>
#include <optional>
#include <sstream>
#include <vector>

namespace fable2::graphics_settings {
namespace {

constexpr std::string_view kFrameLimit = "frame_limit";
constexpr std::string_view kGuestVblankPacing = "guest_vblank_pacing";
constexpr std::string_view kShadowFlag = "pixel_shader_constant_overrides";
constexpr uint64_t kSunShadowShader = 0x0F99810F072BF0FC;
constexpr std::array<std::string_view, 3> kShadowOps = {"c77.x*0.75", "", "c77.x*1.35"};
constexpr std::array<std::string_view, 3> kVulkanPresentOptions = {
    "vulkan_allow_present_mode_immediate", "vulkan_allow_present_mode_mailbox",
    "vulkan_allow_present_mode_fifo_relaxed"};

std::mutex settings_mutex;
std::array<std::optional<int>, size_t(Option::Count)> pending;
std::atomic<int> motion_blur_override{-1};
std::mutex display_mutex;
std::vector<std::string> display_names;

int IntegerFlag(std::string_view key) {
  const auto text = rex::cvar::GetFlagByName(key);
  int result = -2;
  const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), result);
  return error == std::errc{} && end == text.data() + text.size() ? result : -2;
}

std::vector<std::string_view> Split(std::string_view text, char separator) {
  std::vector<std::string_view> segments;
  while (!text.empty()) {
    const auto end = text.find(separator);
    segments.push_back(text.substr(0, end));
    if (end == text.npos) break;
    text.remove_prefix(end + 1);
  }
  return segments;
}

void Append(std::string& text, std::string_view part, char separator) {
  if (part.empty()) return;
  if (!text.empty()) text += separator;
  text += part;
}

// Replace only the near-shadow radius operation. Leave the fine-grain
// adjustment, other shader overrides and any other c77 components in place.
std::string ShadowSpec(std::string spec, int choice) {
  std::erase_if(spec, [](unsigned char c) { return std::isspace(c); });
  std::string result;
  bool seen = false;
  for (const auto entry : Split(spec, ';')) {
    const auto colon = entry.find(':');
    const auto hash = entry.substr(0, colon);
    uint64_t id = 0;
    const auto [end, error] = std::from_chars(hash.data(), hash.data() + hash.size(), id, 16);
    if (colon == entry.npos || error != std::errc{} || end != hash.data() + hash.size() ||
        id != kSunShadowShader) {
      Append(result, entry, ';');
      continue;
    }
    std::string ops;
    for (const auto op : Split(entry.substr(colon + 1), ',')) {
      const auto factor = op.find_first_of("*=");
      if (op.size() > 4 && (op[0] == 'c' || op[0] == 'C') && op.substr(1, 3) == "77." &&
          factor != op.npos) {
        std::string channels(op.substr(4, factor - 4));
        std::erase(channels, 'x');
        if (!channels.empty()) Append(ops, "c77." + channels + std::string(op.substr(factor)), ',');
      } else {
        Append(ops, op, ',');
      }
    }
    if (!seen) Append(ops, kShadowOps[choice], ',');
    if (!ops.empty()) Append(result, std::string(hash) + ":" + ops, ';');
    seen = true;
  }
  if (!seen && !kShadowOps[choice].empty()) {
    Append(result, "0F99810F072BF0FC:" + std::string(kShadowOps[choice]), ';');
  }
  return result;
}

int ActiveShadow() {
  auto value = rex::cvar::GetFlagByName(kShadowFlag);
  std::erase_if(value, [](unsigned char c) { return std::isspace(c); });
  for (int choice : {1, 0, 2}) {
    if (ShadowSpec(value, choice) == value) return choice;
  }
  return -2;
}

int Active(Option option) {
  switch (option) {
    case Option::GameplayLimit: return IntegerFlag(kFrameLimit);
    case Option::DisplayMode: return rex::cvar::Query<bool>("fullscreen");
    case Option::Monitor: return IntegerFlag("monitor");
    case Option::VSync: return rex::cvar::Query<bool>("vsync");
    case Option::Aspect: return rex::cvar::Query<bool>("fit_game_to_window");
    case Option::Msaa: return !rex::cvar::Query<bool>("disable_msaa");
    case Option::Fxaa: return rex::cvar::GetFlagByName("swap_post_effect") != "none";
    case Option::Filtering: return IntegerFlag("anisotropic_override");
    case Option::MotionBlur: return !MotionBlurDisabled();
    case Option::ShadowSoftness: return ActiveShadow();
    case Option::Count: return -2;
  }
  return -2;
}

bool One(std::string_view key, std::string_view value, bool live, bool patches = false,
         bool quote = false) {
  if (live && !rex::cvar::GetFlagInfo(key)) return false;
  const std::string toml = quote ? "'" + std::string(value) + "'" : std::string(value);
  const std::array settings{ConfigValue{key, toml}};
  if (!WriteConfig(settings, patches)) return false;
  return !live || rex::cvar::SetFlagByName(key, value);
}

std::string_view GuestVblankPacingFor(int frame_limit) {
  // The game waits for two guest vblanks per frame. Keep the original guest
  // timing at 30 FPS and let the software limiter pace every other choice.
  return frame_limit == 30 ? "true" : "false";
}

bool SaveGameplayLimit(int frame_limit) {
  if (!rex::cvar::GetFlagInfo(kFrameLimit) || !rex::cvar::GetFlagInfo(kGuestVblankPacing)) {
    return false;
  }
  const std::string limit = std::to_string(frame_limit);
  const auto pacing = GuestVblankPacingFor(frame_limit);
  const std::array settings{ConfigValue{kFrameLimit, limit}, ConfigValue{kGuestVblankPacing, pacing}};
  return WriteConfig(settings) && rex::cvar::SetFlagByName(kFrameLimit, limit) &&
      rex::cvar::SetFlagByName(kGuestVblankPacing, pacing);
}

bool VsyncMatches(int value) {
  return Active(Option::VSync) == value &&
      std::all_of(kVulkanPresentOptions.begin(), kVulkanPresentOptions.end(),
                  [value](auto key) { return rex::cvar::Query<bool>(key) != bool(value); });
}

}  // namespace

void InitializeGameplayLimit() {
  const int limit = IntegerFlag(kFrameLimit);
  if (limit < 0 || rex::cvar::GetFlagSource(kGuestVblankPacing) != rex::cvar::Source::kDefault) {
    return;
  }
  const auto pacing = GuestVblankPacingFor(limit);
  if (rex::cvar::SetFlagByName(kGuestVblankPacing, pacing)) {
    REXSYS_INFO("[graphics options] gameplay frame limit = {}, guest vblank pacing = {}",
                limit, pacing);
  }
}

bool MotionBlurDisabled() {
  const int value = motion_blur_override.load(std::memory_order_relaxed);
  return value < 0 ? config::Get().disable_motion_blur : value != 0;
}

void RefreshDisplays() {
  int count = 0;
  SDL_DisplayID* displays = SDL_GetDisplays(&count);
  std::vector<std::string> names;
  for (int i = 0; displays && i < std::min(count, 16); ++i) {
    const char* name = SDL_GetDisplayName(displays[i]);
    std::string label = name ? name : "";
    for (char& c : label) if (uint8_t(c) < 32 || uint8_t(c) >= 127) c = ' ';
    label.resize(std::min<size_t>(label.size(), 24));
    names.push_back(std::move(label));
  }
  SDL_free(displays);
  std::lock_guard lock(display_mutex);
  display_names = std::move(names);
}

std::string DisplayNamesLua() {
  std::lock_guard lock(display_mutex);
  std::ostringstream script;
  script << "local f2DisplayNames = {";
  for (const auto& name : display_names) script << std::quoted(name) << ',';
  script << "}\n";
  return script.str();
}

Selection Read(Option option) {
  std::lock_guard lock(settings_mutex);
  const int active = Active(option);
  const auto& saved = pending[size_t(option)];
  return {saved.value_or(active), active, saved.has_value()};
}

bool Save(Option option, int value) {
  const std::string_view enabled = value ? "true" : "false";
  std::lock_guard lock(settings_mutex);
  bool restart = false;
  bool saved = false;
  switch (option) {
    case Option::GameplayLimit:
      if (value == 0 || value == 30 || value == 60 || value == 80 || value == 120) {
        saved = SaveGameplayLimit(value);
      }
      break;
    case Option::DisplayMode:
      if (value == 0 || value == 1) saved = One("fullscreen", enabled, true);
      break;
    case Option::Monitor: {
      bool available;
      {
        std::lock_guard lock(display_mutex);
        available = value >= 0 && size_t(value) <= display_names.size();
      }
      if (available) saved = One("monitor", std::to_string(value), true);
      break;
    }
    case Option::VSync: {
      if (value != 0 && value != 1) break;
      const std::string_view allow = value ? "false" : "true";
      const std::array settings{ConfigValue{"vsync", enabled},
          ConfigValue{kVulkanPresentOptions[0], allow}, ConfigValue{kVulkanPresentOptions[1], allow},
          ConfigValue{kVulkanPresentOptions[2], allow}};
      restart = !VsyncMatches(value);
      saved = WriteConfig(settings);
      break;
    }
    case Option::Aspect:
      restart = value != Active(option);
      if (value == 0 || value == 1) saved = One("fit_game_to_window", enabled, false);
      break;
    case Option::Msaa:
      restart = value != Active(option);
      if (value == 0 || value == 1) {
        saved = One("disable_msaa", value ? "false" : "true", false, true);
      }
      break;
    case Option::Fxaa:
      restart = rex::cvar::GetFlagByName("swap_post_effect") != (value ? "fxaa" : "none");
      if (value == 0 || value == 1) {
        saved = One("swap_post_effect", value ? "fxaa" : "none", false, false, true);
      }
      break;
    case Option::Filtering:
      if (value == -1 || (value >= 3 && value <= 5)) {
        saved = One("anisotropic_override", std::to_string(value), true);
      }
      break;
    case Option::MotionBlur:
      if (value == 0 || value == 1) {
        saved = One("disable_motion_blur", value ? "false" : "true", false, true);
        if (saved) motion_blur_override.store(!value, std::memory_order_relaxed);
      }
      break;
    case Option::ShadowSoftness:
      if (value >= 0 && size_t(value) < kShadowOps.size()) {
        const auto spec = ShadowSpec(rex::cvar::GetFlagByName(kShadowFlag), value);
        saved = spec.find_first_of("'\r\n") == spec.npos && One(kShadowFlag, spec, true, false, true);
      }
      break;
    case Option::Count:
      break;
  }
  if (saved) {
    pending[size_t(option)] = restart ? std::optional(value) : std::nullopt;
    REXSYS_INFO("[graphics options] saved setting {} = {}{}", int(option), value,
                restart ? " (restart pending)" : "");
  }
  return saved;
}

}  // namespace fable2::graphics_settings

#endif
