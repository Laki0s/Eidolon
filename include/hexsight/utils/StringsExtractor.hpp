#pragma once

#include <cstddef>
#include <span>
#include <vector>

#include "hexsight/model/BinaryReport.hpp"

namespace hs::utils {

class StringsExtractor {
  public:
    [[nodiscard]] std::vector<model::StringInfo> extract(std::span<const std::byte> bytes, std::size_t minimum_length = 4) const;
};

}  // namespace hs::utils
