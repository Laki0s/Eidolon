#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace hs::model {

enum class BinaryFormat {
    Elf,
    Unknown
};

struct GeneralInfo {
    std::string path;
    std::string format;
    std::string file_class;
    std::string endianness;
    std::string os_abi;
    std::string file_type;
    std::string machine;
    std::uint64_t entry_point = 0;
    std::size_t section_count = 0;
    std::size_t segment_count = 0;
    std::size_t symbol_count = 0;
};

struct SectionInfo {
    std::size_t index = 0;
    std::string name;
    std::string type;
    std::uint64_t address = 0;
    std::uint64_t offset = 0;
    std::uint64_t size = 0;
    std::string flags;
};

struct SegmentInfo {
    std::size_t index = 0;
    std::string type;
    std::uint64_t offset = 0;
    std::uint64_t virtual_address = 0;
    std::uint64_t file_size = 0;
    std::uint64_t memory_size = 0;
    std::string flags;
};

struct SymbolInfo {
    std::string table_name;
    std::string name;
    std::string binding;
    std::string type;
    std::string visibility;
    std::uint16_t section_index = 0;
    std::uint64_t value = 0;
    std::uint64_t size = 0;
};

struct StringInfo {
    std::uint64_t offset = 0;
    std::string value;
};

struct BinaryReport {
    BinaryFormat format = BinaryFormat::Unknown;
    GeneralInfo general;
    std::vector<SectionInfo> sections;
    std::vector<SegmentInfo> segments;
    std::vector<SymbolInfo> symbols;
};

}  // namespace hs::model
