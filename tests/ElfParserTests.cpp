#include <cstddef>
#include <cstdint>
#include <vector>

#include "TestFramework.hpp"
#include "hexsight/elf/ElfParser.hpp"

namespace {

void write_u16_le(std::vector<std::byte>& bytes, std::size_t offset, std::uint16_t value) {
    bytes[offset] = static_cast<std::byte>(value & 0xFFU);
    bytes[offset + 1] = static_cast<std::byte>((value >> 8U) & 0xFFU);
}

void write_u32_le(std::vector<std::byte>& bytes, std::size_t offset, std::uint32_t value) {
    for (std::size_t index = 0; index < 4; ++index) {
        bytes[offset + index] = static_cast<std::byte>((value >> (index * 8U)) & 0xFFU);
    }
}

void write_u64_le(std::vector<std::byte>& bytes, std::size_t offset, std::uint64_t value) {
    for (std::size_t index = 0; index < 8; ++index) {
        bytes[offset + index] = static_cast<std::byte>((value >> (index * 8U)) & 0xFFU);
    }
}

void write_bytes(std::vector<std::byte>& bytes, std::size_t offset, const std::vector<std::byte>& data) {
    for (std::size_t index = 0; index < data.size(); ++index) {
        bytes[offset + index] = data[index];
    }
}

std::vector<std::byte> make_minimal_elf64() {
    constexpr std::size_t file_size = 0x240;
    constexpr std::size_t program_header_offset = 0x40;
    constexpr std::size_t text_offset = 0x80;
    constexpr std::size_t shstrtab_offset = 0x90;
    constexpr std::size_t strtab_offset = 0xB8;
    constexpr std::size_t symtab_offset = 0xC0;
    constexpr std::size_t section_headers_offset = 0x100;

    std::vector<std::byte> bytes(file_size, std::byte{0x00});

    bytes[0] = std::byte{0x7F};
    bytes[1] = std::byte{'E'};
    bytes[2] = std::byte{'L'};
    bytes[3] = std::byte{'F'};
    bytes[4] = std::byte{0x02};
    bytes[5] = std::byte{0x01};
    bytes[6] = std::byte{0x01};
    bytes[7] = std::byte{0x00};

    write_u16_le(bytes, 16, 0x0002);
    write_u16_le(bytes, 18, 0x003E);
    write_u32_le(bytes, 20, 0x00000001);
    write_u64_le(bytes, 24, 0x0000000000401000ULL);
    write_u64_le(bytes, 32, program_header_offset);
    write_u64_le(bytes, 40, section_headers_offset);
    write_u16_le(bytes, 52, 64);
    write_u16_le(bytes, 54, 56);
    write_u16_le(bytes, 56, 1);
    write_u16_le(bytes, 58, 64);
    write_u16_le(bytes, 60, 5);
    write_u16_le(bytes, 62, 2);

    write_u32_le(bytes, program_header_offset + 0, 1);
    write_u32_le(bytes, program_header_offset + 4, 5);
    write_u64_le(bytes, program_header_offset + 8, text_offset);
    write_u64_le(bytes, program_header_offset + 16, 0x0000000000401000ULL);
    write_u64_le(bytes, program_header_offset + 24, 0);
    write_u64_le(bytes, program_header_offset + 32, 4);
    write_u64_le(bytes, program_header_offset + 40, 4);
    write_u64_le(bytes, program_header_offset + 48, 0x1000);

    write_bytes(bytes, text_offset, {std::byte{0x55}, std::byte{0x48}, std::byte{0x89}, std::byte{0xE5}});

    write_bytes(
        bytes,
        shstrtab_offset,
        {
            std::byte{0x00},
            std::byte{'.'}, std::byte{'t'}, std::byte{'e'}, std::byte{'x'}, std::byte{'t'}, std::byte{0x00},
            std::byte{'.'}, std::byte{'s'}, std::byte{'h'}, std::byte{'s'}, std::byte{'t'}, std::byte{'r'}, std::byte{'t'}, std::byte{'a'}, std::byte{'b'}, std::byte{0x00},
            std::byte{'.'}, std::byte{'s'}, std::byte{'t'}, std::byte{'r'}, std::byte{'t'}, std::byte{'a'}, std::byte{'b'}, std::byte{0x00},
            std::byte{'.'}, std::byte{'s'}, std::byte{'y'}, std::byte{'m'}, std::byte{'t'}, std::byte{'a'}, std::byte{'b'}, std::byte{0x00},
        });

    write_bytes(
        bytes,
        strtab_offset,
        {
            std::byte{0x00},
            std::byte{'m'},
            std::byte{'a'},
            std::byte{'i'},
            std::byte{'n'},
            std::byte{0x00},
        });

    write_u32_le(bytes, symtab_offset + 24, 1);
    bytes[symtab_offset + 28] = std::byte{0x12};
    bytes[symtab_offset + 29] = std::byte{0x00};
    write_u16_le(bytes, symtab_offset + 30, 1);
    write_u64_le(bytes, symtab_offset + 32, 0x0000000000401000ULL);
    write_u64_le(bytes, symtab_offset + 40, 4);

    const auto write_section_header = [&bytes](std::size_t offset,
                                               std::uint32_t name,
                                               std::uint32_t type,
                                               std::uint64_t flags,
                                               std::uint64_t address,
                                               std::uint64_t file_offset,
                                               std::uint64_t size,
                                               std::uint32_t link,
                                               std::uint32_t info,
                                               std::uint64_t align,
                                               std::uint64_t entry_size) {
        write_u32_le(bytes, offset + 0, name);
        write_u32_le(bytes, offset + 4, type);
        write_u64_le(bytes, offset + 8, flags);
        write_u64_le(bytes, offset + 16, address);
        write_u64_le(bytes, offset + 24, file_offset);
        write_u64_le(bytes, offset + 32, size);
        write_u32_le(bytes, offset + 40, link);
        write_u32_le(bytes, offset + 44, info);
        write_u64_le(bytes, offset + 48, align);
        write_u64_le(bytes, offset + 56, entry_size);
    };

    write_section_header(section_headers_offset + 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    write_section_header(section_headers_offset + 0x40, 1, 1, 0x6, 0x0000000000401000ULL, text_offset, 4, 0, 0, 16, 0);
    write_section_header(section_headers_offset + 0x80, 7, 3, 0, 0, shstrtab_offset, 33, 0, 0, 1, 0);
    write_section_header(section_headers_offset + 0xC0, 17, 3, 0, 0, strtab_offset, 6, 0, 0, 1, 0);
    write_section_header(section_headers_offset + 0x100, 25, 2, 0, 0, symtab_offset, 48, 3, 1, 8, 24);

    return bytes;
}

}  // namespace

HS_TEST(ElfParserRejectsInvalidMagic) {
    std::vector<std::byte> bytes(16, std::byte{0x00});
    bytes[0] = std::byte{'N'};
    bytes[1] = std::byte{'O'};
    bytes[2] = std::byte{'P'};
    bytes[3] = std::byte{'E'};

    hs::elf::ElfParser parser;
    const auto result = parser.parse(bytes);

    HS_ASSERT(!result);
    HS_ASSERT_EQ(result.error().message, std::string("invalid ELF magic"));
}

HS_TEST(ElfParserParsesMinimalElf64Image) {
    const auto bytes = make_minimal_elf64();

    hs::elf::ElfParser parser;
    const auto result = parser.parse(bytes);

    HS_ASSERT(result.has_value());
    const auto& report = result.value();

    HS_ASSERT_EQ(report.general.format, std::string("ELF"));
    HS_ASSERT_EQ(report.general.file_class, std::string("ELF64"));
    HS_ASSERT_EQ(report.general.machine, std::string("x86-64"));
    HS_ASSERT_EQ(report.general.section_count, static_cast<std::size_t>(5));
    HS_ASSERT_EQ(report.general.segment_count, static_cast<std::size_t>(1));
    HS_ASSERT_EQ(report.general.symbol_count, static_cast<std::size_t>(1));
    HS_ASSERT_EQ(report.sections[1].name, std::string(".text"));
    HS_ASSERT_EQ(report.sections[4].name, std::string(".symtab"));
    HS_ASSERT_EQ(report.symbols[0].name, std::string("main"));
    HS_ASSERT_EQ(report.symbols[0].type, std::string("FUNC"));
    HS_ASSERT_EQ(report.symbols[0].binding, std::string("GLOBAL"));
}
