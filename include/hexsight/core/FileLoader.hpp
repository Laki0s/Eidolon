#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <vector>

#include "hexsight/core/Result.hpp"

namespace hs::core {

class FileLoader {
  public:
    [[nodiscard]] Result<std::vector<std::byte>> load(const std::filesystem::path& path) const;
};

}  // namespace hs::core
