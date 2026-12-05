#pragma once

#include <array>
#include <functional>
#include <string>
#include <string_view>

namespace fable2::scene_resolution {

// ReX reads its draw scales when it creates the GPU backend. Restore the
// user's multiplier settings afterward so saving the F4 menu preserves them.
class StartupDrawScale {
 public:
  StartupDrawScale();
  ~StartupDrawScale();
  StartupDrawScale(const StartupDrawScale&) = delete;
  StartupDrawScale& operator=(const StartupDrawScale&) = delete;

 private:
  struct SavedFlag {
    std::function<bool(std::string_view)> set;
    std::string value;
  };
  std::array<SavedFlag, 4> saved_;
  void Restore();
};

}  // namespace fable2::scene_resolution
