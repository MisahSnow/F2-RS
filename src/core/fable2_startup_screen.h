#pragma once

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

#include <imgui.h>
#include <rex/logging.h>
#include <rex/memory/mapped_memory.h>
#include <rex/ui/imgui_dialog.h>
#include <rex/ui/immediate_drawer.h>

#include "fable2_fit_window_ui.h"
#include "fable2_ui_events.h"
#include "photo_mode_font.h"
#include "prompt_textures.h"

namespace fable2::startup {

struct Artwork {
  std::unique_ptr<rex::ui::ImmediateTexture> landscape;
  std::unique_ptr<rex::ui::ImmediateTexture> logo;
  std::unique_ptr<rex::ui::ImmediateTexture> framework;
  std::unique_ptr<rex::ui::ImmediateTexture> animation;
};

// Read the original loading art, title, and widget from the installed game data.
inline Artwork LoadArtwork(
    rex::ui::ImmediateDrawer& drawer, const std::filesystem::path& root) {
  using rex::memory::MappedMemory;
  constexpr auto read = MappedMemory::Mode::kRead;
  auto mips = MappedMemory::Open(root / "data/Globals/1024mip0_textures.bnk", read);
  auto descriptions = MappedMemory::Open(root / "data/art/gui/gui_texture_headers.bnk", read);
  auto gui_mips = MappedMemory::Open(root / "data/art/gui/gui_textures.bnk", read);
  gui::GuiTextureBank textures, headers, gui_textures;
  if (!mips || !descriptions || !textures.Parse(mips->data(), mips->size()) ||
      !headers.Parse(descriptions->data(), descriptions->size())) return {};

  const auto load = [&](const gui::GuiTextureBank& bank, const std::string& name,
                        int expected_width, int expected_height)
      -> std::unique_ptr<rex::ui::ImmediateTexture> {
    const auto entry = bank.entries().find(name);
    const auto format = gui::ReadHeader(headers, name);
    if (entry == bank.entries().end() || !format ||
        format->width != expected_width || format->height != expected_height) return {};
    const int width = format->width, height = format->height;
    std::vector<uint8_t> tiled;
    if (!gui::DecodeCompressedIconToTile(bank.Payload(entry->second), entry->second.length,
                                         width, height, tiled) ||
        tiled.size() != 4 + size_t(width) * height * 4) return {};
    std::vector<uint8_t> rgba(tiled.size() - 4);
    for (int y = 0; y < height; ++y) {
      for (int x = 0; x < width; ++x) {
        const auto* argb = tiled.data() + 4 + gui::XenosTiledOffset(x, y, width);
        auto* pixel = rgba.data() + (size_t(y) * width + x) * 4;
        pixel[0] = argb[1];
        pixel[1] = argb[2];
        pixel[2] = argb[3];
        pixel[3] = argb[0];
      }
    }
    return drawer.CreateTexture(width, height, rex::ui::ImmediateTextureFilter::kLinear,
                                false, rgba.data());
  };
  Artwork art;
  art.landscape = load(textures, "art\\gui\\loadingscreens\\loading_bowerlake.tex", 1024, 1024);
  art.logo = load(textures, "art\\gui\\frontend\\textures\\fe_f2logo.tex", 1024, 512);
  if (gui_mips && gui_textures.Parse(gui_mips->data(), gui_mips->size())) {
    art.framework = load(textures, "art\\gui\\loadingscreens\\loading_framework_v2.tex", 1024, 512);
    art.animation = load(gui_textures, "art\\gui\\loadingscreens\\loading_animation.tex", 512, 512);
  }
  return art;
}

enum class Stage { Loading, Shaders, Title };

class Screen final : public rex::ui::ImGuiDialog {
 public:
  Screen(rex::ui::ImGuiDrawer* drawer, Artwork art, std::function<void()> finished)
      : ImGuiDialog(drawer), art_(std::move(art)), finished_(std::move(finished)) {}

  void SetStage(Stage stage) { stage_ = stage; }

 private:
  void OnDraw(ImGuiIO& io) override {
    if (!finished_) return;
    if (uievents::LastFired("CAN_PRESS_A") > 0) {
      REXSYS_INFO("[startup-screen] Title accepts input");
      auto done = std::exchange(finished_, {});
      done();
      return;
    }

    // The SDK's presenter still owns full-screen movies, when enabled.
    const auto last_video = fitwindow::ui::detail::g_bink_last_ms.load(std::memory_order_relaxed);
    if (last_video && uievents::NowMs() - last_video < 300) return;
    const auto [width, height] = io.DisplaySize;
    if (width <= 0 || height <= 0) return;
    const bool original_widget = art_.framework && art_.animation;
    if (!shown_) {
      shown_ = true;
      shown_at_ = ImGui::GetTime();
      REXSYS_INFO("[startup-screen] Showing loading screen (artwork: {})", bool(art_.landscape));
      if (original_widget) REXSYS_INFO("[startup-screen] Showing original loading widget");
    }

    auto* draw = ImGui::GetForegroundDrawList();
    draw->AddRectFilled(ImVec2(0, 0), io.DisplaySize, IM_COL32(13, 16, 19, 255));
    const float fit = std::min(width / 1280.0f, height / 720.0f);
    const float left = (width - 1280.0f * fit) * 0.5f;
    const float top = (height - 720.0f * fit) * 0.5f;
    const auto at = [&](float x, float y) { return ImVec2(left + x * fit, top + y * fit); };
    if (art_.landscape) {
      constexpr float art_aspect = 1280.0f / 720.0f;
      const float window_aspect = width / height;
      const float crop_x = (1.0f - std::min(1.0f, window_aspect / art_aspect)) * 0.5f;
      // Keep the skyline in view when a wide display crops the foreground.
      const float image_bottom = (720.0f / 1024.0f) * std::min(1.0f, art_aspect / window_aspect);
      draw->AddImage(reinterpret_cast<ImTextureID>(art_.landscape.get()), ImVec2(0, 0),
                     io.DisplaySize, ImVec2(crop_x, 0), ImVec2(1.0f - crop_x, image_bottom));
      draw->AddRectFilledMultiColor(ImVec2(0, height * (410.0f / 720.0f)), io.DisplaySize,
                                   IM_COL32(12, 14, 17, 0), IM_COL32(12, 14, 17, 0),
                                   IM_COL32(12, 14, 17, 250), IM_COL32(12, 14, 17, 250));
    }
    const float logo_top = original_widget ? 388.0f : 476.0f;
    if (art_.logo) {
      // The atlas stores two treatments. The top half is the bronze title.
      draw->AddImage(reinterpret_cast<ImTextureID>(art_.logo.get()), at(428, logo_top),
                     at(852, logo_top + 106), ImVec2(0, 0), ImVec2(1, 0.5f));
    } else {
      CenterText(draw, "Fable II", 42 * fit, at(640, logo_top + 76), IM_COL32(244, 219, 168, 255));
    }

    const char* status = stage_ == Stage::Shaders ? "Preparing shaders"
                       : stage_ == Stage::Title ? "Opening the title screen"
                                                : "Loading game data";
    if (original_widget) {
      // Original 1280×720 rectangles and atlas coordinates from the guest's
      // loading widget (8235ABA0 and 8235C900). The game advances 25 frames at 15 Hz.
      const auto framework = reinterpret_cast<ImTextureID>(art_.framework.get());
      const auto uv = [](float x, float y) { return ImVec2(x / 1024.0f, y / 512.0f); };
      draw->AddImage(framework, at(64, 502), at(640, 662), uv(0, 10), uv(576, 170));
      draw->AddImage(framework, at(640, 502), at(1216, 662), uv(1, 168), uv(577, 328));
      draw->AddImage(framework, at(223, 510), at(367, 654), uv(632, 56), uv(776, 200));

      const int frame = int((ImGui::GetTime() - shown_at_) * 15.0) % 25;
      const float step = 100.0f / 512.0f;
      const float u = float(frame % 5) * step;
      const float v = float(frame / 5) * step;
      draw->AddImage(reinterpret_cast<ImTextureID>(art_.animation.get()), at(245, 532),
                     at(345, 632), ImVec2(u, v), ImVec2(u + step, v + step));
      constexpr float design_size = 24.0f;
      constexpr ImU32 ink = IM_COL32(45, 36, 27, 255);
      const auto center = at(697, 582);
      const float size = design_size * fit;
      if (gamefont::AnyReady()) {
        const float text_width = gamefont::Measure(status, size, design_size);
        gamefont::Draw(draw, ImVec2(center.x - text_width * 0.5f, center.y - size * 0.5f),
                       size, design_size, ink, status);
      } else {
        CenterText(draw, status, size, center, ink);
      }
      return;
    }
    CenterText(draw, status, 20 * fit, at(640, 634), IM_COL32(245, 234, 216, 255));
    const ImVec2 start = at(556, 662), end = at(724, 664);
    draw->AddRectFilled(start, end, IM_COL32(190, 154, 98, 95));
    // An indeterminate indicator reflects work without inventing a percentage.
    const float pulse = float((1.0 + std::sin(ImGui::GetTime() * 3.0)) * 0.5);
    const float x = 556 + pulse * 124;
    draw->AddRectFilled(at(x, 661), at(x + 44, 665), IM_COL32(246, 215, 151, 255));
  }

  static void CenterText(ImDrawList* draw, const char* text, float size,
                         ImVec2 center, ImU32 color) {
    auto* font = ImGui::GetFont();
    const auto bounds = font->CalcTextSizeA(size, 10000.0f, 0.0f, text);
    draw->AddText(font, size, ImVec2(center.x - bounds.x * 0.5f,
                                   center.y - bounds.y * 0.5f), color, text);
  }

  Artwork art_;
  std::function<void()> finished_;
  Stage stage_ = Stage::Loading;
  double shown_at_ = 0.0;
  bool shown_ = false;
};

}  // namespace fable2::startup
