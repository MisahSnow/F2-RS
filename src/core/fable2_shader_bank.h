#pragma once

#include <filesystem>

namespace fable2 {

void PrepareShaderBank(const std::filesystem::path& game_root,
                       const std::filesystem::path& cache_root);

}  // namespace fable2
