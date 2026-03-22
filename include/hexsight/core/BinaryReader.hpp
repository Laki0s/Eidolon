#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace hs::core {

enum class Endianness {
    Little,
    Big
};

class BinaryReader {
  public:
    explicit BinaryReader(std::span<const std::byte> bytes) : bytes_(bytes) {}

    [[nodiscard]] std::size_t size() const {
        return bytes_.size();
    }

    [[nodiscard]] bool contains(std::size_t offset, std::size_t length) const {
        return offset <= bytes_.size() && length <= (bytes_.size() - offset);
    }

    [[nodiscard]] std::span<const std::byte> subspan(std::size_t offset, std::size_t length) const {
        if (!contains(offset, length)) {
            throw std::out_of_range("binary view slice is out of range");
        }

        return bytes_.subspan(offset, length);
    }

    [[nodiscard]] std::uint8_t read_u8(std::size_t offset) const {
        if (!contains(offset, sizeof(std::uint8_t))) {
            throw std::out_of_range("u8 read is out of range");
        }

        return std::to_integer<std::uint8_t>(bytes_[offset]);
    }

    template <typename Integer>
    [[nodiscard]] Integer read_integer(std::size_t offset, Endianness endianness) const {
        static_assert(std::is_integral_v<Integer>, "BinaryReader only supports integral reads");

        if (!contains(offset, sizeof(Integer))) {
            throw std::out_of_range("integral read is out of range");
        }

        using Unsigned = std::make_unsigned_t<Integer>;
        Unsigned value = 0;

        if (endianness == Endianness::Little) {
            for (std::size_t index = 0; index < sizeof(Integer); ++index) {
                const auto byte_value = static_cast<Unsigned>(std::to_integer<std::uint8_t>(bytes_[offset + index]));
                value |= static_cast<Unsigned>(byte_value << (index * 8U));
            }
        } else {
            for (std::size_t index = 0; index < sizeof(Integer); ++index) {
                const auto byte_value = static_cast<Unsigned>(std::to_integer<std::uint8_t>(bytes_[offset + index]));
                value = static_cast<Unsigned>((value << 8U) | byte_value);
            }
        }

        return static_cast<Integer>(value);
    }

    [[nodiscard]] std::uint16_t read_u16(std::size_t offset, Endianness endianness) const {
        return read_integer<std::uint16_t>(offset, endianness);
    }

    [[nodiscard]] std::uint32_t read_u32(std::size_t offset, Endianness endianness) const {
        return read_integer<std::uint32_t>(offset, endianness);
    }

    [[nodiscard]] std::uint64_t read_u64(std::size_t offset, Endianness endianness) const {
        return read_integer<std::uint64_t>(offset, endianness);
    }

    [[nodiscard]] std::string read_c_string(std::size_t offset, std::size_t max_length) const {
        if (!contains(offset, max_length)) {
            throw std::out_of_range("string read is out of range");
        }

        std::string value;
        value.reserve(max_length);

        for (std::size_t index = 0; index < max_length; ++index) {
            const auto current = static_cast<char>(std::to_integer<unsigned char>(bytes_[offset + index]));
            if (current == '\0') {
                return value;
            }

            value.push_back(current);
        }

        throw std::runtime_error("unterminated string in bounded range");
    }

  private:
    std::span<const std::byte> bytes_;
};

}  // namespace hs::core
