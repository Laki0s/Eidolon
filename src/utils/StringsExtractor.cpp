#include "hexsight/utils/StringsExtractor.hpp"

#include <algorithm>
#include <cstddef>

namespace hs::utils {

namespace {

bool is_printable_ascii(std::byte value) {
    const auto as_int = std::to_integer<unsigned int>(value);
    return as_int >= 32U && as_int <= 126U;
}

}  // namespace

std::vector<model::StringInfo> StringsExtractor::extract(std::span<const std::byte> bytes, std::size_t minimum_length) const {
    const auto effective_minimum = std::max<std::size_t>(minimum_length, 1);

    std::vector<model::StringInfo> strings;
    std::size_t current_start = 0;
    std::size_t current_length = 0;

    auto flush_current = [&strings, &bytes, effective_minimum, &current_start, &current_length]() {
        if (current_length < effective_minimum) {
            current_length = 0;
            return;
        }

        std::string value;
        value.reserve(current_length);

        for (std::size_t index = 0; index < current_length; ++index) {
            value.push_back(static_cast<char>(std::to_integer<unsigned char>(bytes[current_start + index])));
        }

        strings.push_back({static_cast<std::uint64_t>(current_start), std::move(value)});
        current_length = 0;
    };

    for (std::size_t index = 0; index < bytes.size(); ++index) {
        if (is_printable_ascii(bytes[index])) {
            if (current_length == 0) {
                current_start = index;
            }
            ++current_length;
            continue;
        }

        flush_current();
    }

    flush_current();
    return strings;
}

}  // namespace hs::utils
