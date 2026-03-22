#pragma once

#include <cstddef>
#include <filesystem>
#include <span>
#include <string>

#include "hexsight/core/Result.hpp"
#include "hexsight/model/BinaryReport.hpp"

namespace hs::core {

class Analyzer {
  public:
    [[nodiscard]] Result<model::BinaryReport> analyze(std::span<const std::byte> bytes, std::string source_name) const;
    [[nodiscard]] Result<model::BinaryReport> analyze_file(const std::filesystem::path& path) const;
};

}  // namespace hs::core
