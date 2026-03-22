#pragma once

#include <cstddef>
#include <span>

#include "hexsight/core/Result.hpp"
#include "hexsight/model/BinaryReport.hpp"

namespace hs::elf {

class ElfParser {
  public:
    [[nodiscard]] core::Result<model::BinaryReport> parse(std::span<const std::byte> bytes) const;
};

}  // namespace hs::elf
