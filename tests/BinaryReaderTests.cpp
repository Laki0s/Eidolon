#include <array>
#include <cstddef>
#include <stdexcept>

#include "TestFramework.hpp"
#include "hexsight/core/BinaryReader.hpp"

HS_TEST(BinaryReaderReadsLittleAndBigEndianValues) {
    const std::array<std::byte, 4> bytes = {
        std::byte{0x01},
        std::byte{0x02},
        std::byte{0x03},
        std::byte{0x04},
    };

    const hs::core::BinaryReader reader(bytes);

    HS_ASSERT_EQ(reader.read_u16(0, hs::core::Endianness::Little), 0x0201U);
    HS_ASSERT_EQ(reader.read_u16(0, hs::core::Endianness::Big), 0x0102U);
    HS_ASSERT_EQ(reader.read_u32(0, hs::core::Endianness::Little), 0x04030201U);
    HS_ASSERT_EQ(reader.read_u32(0, hs::core::Endianness::Big), 0x01020304U);
}

HS_TEST(BinaryReaderRejectsOutOfRangeReads) {
    const std::array<std::byte, 2> bytes = {
        std::byte{0x01},
        std::byte{0x02},
    };

    const hs::core::BinaryReader reader(bytes);

    bool threw = false;
    try {
        (void)reader.read_u32(0, hs::core::Endianness::Little);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    HS_ASSERT(threw);
}
