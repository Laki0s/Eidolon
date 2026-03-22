#include <array>
#include <cstddef>

#include "TestFramework.hpp"
#include "hexsight/utils/StringsExtractor.hpp"

HS_TEST(StringsExtractorFindsPrintableAsciiRanges) {
    const std::array<std::byte, 17> bytes = {
        std::byte{'a'},
        std::byte{'b'},
        std::byte{0x00},
        std::byte{'H'},
        std::byte{'e'},
        std::byte{'l'},
        std::byte{'l'},
        std::byte{'o'},
        std::byte{'!'},
        std::byte{0x01},
        std::byte{'W'},
        std::byte{'o'},
        std::byte{'r'},
        std::byte{'l'},
        std::byte{'d'},
        std::byte{'?'},
        std::byte{'?'},
    };

    hs::utils::StringsExtractor extractor;
    const auto strings = extractor.extract(bytes, 4);

    HS_ASSERT_EQ(strings.size(), static_cast<std::size_t>(2));
    HS_ASSERT_EQ(strings[0].offset, 3U);
    HS_ASSERT_EQ(strings[0].value, std::string("Hello!"));
    HS_ASSERT_EQ(strings[1].offset, 10U);
    HS_ASSERT_EQ(strings[1].value, std::string("World??"));
}

HS_TEST(StringsExtractorAppliesMinimumLength) {
    const std::array<std::byte, 8> bytes = {
        std::byte{'a'},
        std::byte{'b'},
        std::byte{'c'},
        std::byte{0x00},
        std::byte{'d'},
        std::byte{'e'},
        std::byte{'f'},
        std::byte{'g'},
    };

    hs::utils::StringsExtractor extractor;
    const auto strings = extractor.extract(bytes, 4);

    HS_ASSERT_EQ(strings.size(), static_cast<std::size_t>(1));
    HS_ASSERT_EQ(strings[0].offset, 4U);
    HS_ASSERT_EQ(strings[0].value, std::string("defg"));
}
