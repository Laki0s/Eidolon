#include "hexsight/elf/ElfParser.hpp"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "hexsight/core/BinaryReader.hpp"
#include "hexsight/core/Error.hpp"
#include "hexsight/elf/ElfMappings.hpp"
#include "hexsight/elf/ElfTypes.hpp"

namespace hs::elf {

namespace {

class ParseException final : public std::runtime_error {
  public:
    explicit ParseException(core::Error error)
        : std::runtime_error(error.message), error_(std::move(error)) {}

    [[nodiscard]] const core::Error& error() const {
        return error_;
    }

  private:
    core::Error error_;
};

[[noreturn]] void fail(core::ErrorCode code, const std::string& message) {
    throw ParseException({code, message});
}

struct Layout {
    bool is_64_bit = true;
    core::Endianness endianness = core::Endianness::Little;
    std::size_t elf_header_size = 0;
    std::size_t section_header_size = 0;
    std::size_t program_header_size = 0;
};

struct Header {
    std::uint8_t elf_class = 0;
    std::uint8_t data_encoding = 0;
    std::uint8_t ident_version = 0;
    std::uint8_t os_abi = 0;
    std::uint16_t file_type = 0;
    std::uint16_t machine = 0;
    std::uint32_t version = 0;
    std::uint64_t entry_point = 0;
    std::uint64_t program_headers_offset = 0;
    std::uint64_t section_headers_offset = 0;
    std::uint16_t header_size = 0;
    std::uint16_t program_header_entry_size = 0;
    std::uint16_t program_header_count = 0;
    std::uint16_t section_header_entry_size = 0;
    std::uint16_t section_header_count = 0;
    std::uint16_t section_name_table_index = 0;
};

struct SectionRecord {
    std::uint32_t name_offset = 0;
    std::uint32_t type = 0;
    std::uint64_t flags = 0;
    std::uint64_t address = 0;
    std::uint64_t offset = 0;
    std::uint64_t size = 0;
    std::uint32_t link = 0;
    std::uint32_t info = 0;
    std::uint64_t align = 0;
    std::uint64_t entry_size = 0;
    std::string name;
};

struct ProgramRecord {
    std::uint32_t type = 0;
    std::uint32_t flags = 0;
    std::uint64_t offset = 0;
    std::uint64_t virtual_address = 0;
    std::uint64_t physical_address = 0;
    std::uint64_t file_size = 0;
    std::uint64_t memory_size = 0;
    std::uint64_t align = 0;
};

std::size_t to_size(std::uint64_t value, const std::string& context) {
    if (value > static_cast<std::uint64_t>(std::numeric_limits<std::size_t>::max())) {
        fail(core::ErrorCode::OutOfRange, context + " does not fit in the host address space");
    }

    return static_cast<std::size_t>(value);
}

std::size_t checked_add(std::size_t left, std::size_t right, const std::string& context) {
    if (right > (std::numeric_limits<std::size_t>::max() - left)) {
        fail(core::ErrorCode::OutOfRange, context + " overflows");
    }

    return left + right;
}

std::size_t checked_multiply(std::size_t left, std::size_t right, const std::string& context) {
    if (left != 0 && right > (std::numeric_limits<std::size_t>::max() / left)) {
        fail(core::ErrorCode::OutOfRange, context + " overflows");
    }

    return left * right;
}

void ensure_range(const core::BinaryReader& reader, std::uint64_t offset, std::uint64_t size, const std::string& context) {
    const auto offset_value = to_size(offset, context + " offset");
    const auto size_value = to_size(size, context + " size");

    if (!reader.contains(offset_value, size_value)) {
        fail(core::ErrorCode::OutOfRange, context + " is out of range");
    }
}

void ensure_table_range(
    const core::BinaryReader& reader,
    std::uint64_t offset,
    std::uint64_t entry_size,
    std::uint64_t count,
    const std::string& context) {
    if (count == 0) {
        return;
    }

    if (entry_size == 0) {
        fail(core::ErrorCode::InconsistentHeaders, context + " has zero-sized entries");
    }

    const auto entry_size_value = to_size(entry_size, context + " entry size");
    const auto count_value = to_size(count, context + " count");
    const auto total_size = checked_multiply(entry_size_value, count_value, context);
    ensure_range(reader, offset, static_cast<std::uint64_t>(total_size), context);
}

Layout parse_layout(const core::BinaryReader& reader) {
    if (reader.size() < 4) {
        fail(core::ErrorCode::InvalidFormat, "file is too small to contain an ELF magic");
    }

    if (reader.read_u8(0) != constants::kElfMagic0 || reader.read_u8(1) != constants::kElfMagic1 ||
        reader.read_u8(2) != constants::kElfMagic2 || reader.read_u8(3) != constants::kElfMagic3) {
        fail(core::ErrorCode::InvalidFormat, "invalid ELF magic");
    }

    if (reader.size() < constants::kIdentificationSize) {
        fail(core::ErrorCode::InvalidFormat, "file is too small to contain an ELF identification header");
    }

    const auto elf_class = reader.read_u8(4);
    const auto data_encoding = reader.read_u8(5);
    const auto ident_version = reader.read_u8(6);

    if (ident_version != constants::kCurrentVersion) {
        fail(core::ErrorCode::UnsupportedFormat, "unsupported ELF identification version");
    }

    Layout layout;

    if (elf_class == constants::kClass32) {
        layout.is_64_bit = false;
        layout.elf_header_size = 52;
        layout.program_header_size = 32;
        layout.section_header_size = 40;
    } else if (elf_class == constants::kClass64) {
        layout.is_64_bit = true;
        layout.elf_header_size = 64;
        layout.program_header_size = 56;
        layout.section_header_size = 64;
    } else {
        fail(core::ErrorCode::UnsupportedFormat, "unsupported ELF class");
    }

    if (data_encoding == constants::kDataLittleEndian) {
        layout.endianness = core::Endianness::Little;
    } else if (data_encoding == constants::kDataBigEndian) {
        layout.endianness = core::Endianness::Big;
    } else {
        fail(core::ErrorCode::UnsupportedFormat, "unsupported ELF endianness");
    }

    return layout;
}

Header parse_header(const core::BinaryReader& reader, const Layout& layout) {
    ensure_range(reader, 0, static_cast<std::uint64_t>(layout.elf_header_size), "ELF header");

    Header header;
    header.elf_class = reader.read_u8(4);
    header.data_encoding = reader.read_u8(5);
    header.ident_version = reader.read_u8(6);
    header.os_abi = reader.read_u8(7);

    const auto endian = layout.endianness;

    header.file_type = reader.read_u16(16, endian);
    header.machine = reader.read_u16(18, endian);
    header.version = reader.read_u32(20, endian);

    if (layout.is_64_bit) {
        header.entry_point = reader.read_u64(24, endian);
        header.program_headers_offset = reader.read_u64(32, endian);
        header.section_headers_offset = reader.read_u64(40, endian);
        header.header_size = reader.read_u16(52, endian);
        header.program_header_entry_size = reader.read_u16(54, endian);
        header.program_header_count = reader.read_u16(56, endian);
        header.section_header_entry_size = reader.read_u16(58, endian);
        header.section_header_count = reader.read_u16(60, endian);
        header.section_name_table_index = reader.read_u16(62, endian);
    } else {
        header.entry_point = reader.read_u32(24, endian);
        header.program_headers_offset = reader.read_u32(28, endian);
        header.section_headers_offset = reader.read_u32(32, endian);
        header.header_size = reader.read_u16(40, endian);
        header.program_header_entry_size = reader.read_u16(42, endian);
        header.program_header_count = reader.read_u16(44, endian);
        header.section_header_entry_size = reader.read_u16(46, endian);
        header.section_header_count = reader.read_u16(48, endian);
        header.section_name_table_index = reader.read_u16(50, endian);
    }

    if (header.version != constants::kCurrentVersion) {
        fail(core::ErrorCode::UnsupportedFormat, "unsupported ELF header version");
    }

    if (header.header_size < layout.elf_header_size) {
        fail(core::ErrorCode::InconsistentHeaders, "ELF header size is smaller than the expected format size");
    }

    if (header.program_header_count == constants::kExtendedProgramHeaderCount) {
        fail(core::ErrorCode::UnsupportedFormat, "extended ELF program header numbering is not supported yet");
    }

    if (header.section_name_table_index == constants::kExtendedSectionIndex) {
        fail(core::ErrorCode::UnsupportedFormat, "extended ELF section name indexing is not supported yet");
    }

    if (header.program_header_count > 0) {
        if (header.program_headers_offset == 0) {
            fail(core::ErrorCode::InconsistentHeaders, "program headers are present but e_phoff is zero");
        }
        if (header.program_header_entry_size < layout.program_header_size) {
            fail(core::ErrorCode::InconsistentHeaders, "program header entry size is smaller than expected");
        }
    }

    if (header.section_header_count > 0) {
        if (header.section_headers_offset == 0) {
            fail(core::ErrorCode::InconsistentHeaders, "section headers are present but e_shoff is zero");
        }
        if (header.section_header_entry_size < layout.section_header_size) {
            fail(core::ErrorCode::InconsistentHeaders, "section header entry size is smaller than expected");
        }
    }

    if (header.section_header_count == 0 && header.section_name_table_index != 0) {
        fail(core::ErrorCode::InconsistentHeaders, "section name string table index is invalid when no section table exists");
    }

    if (header.section_name_table_index != 0 && header.section_name_table_index >= header.section_header_count) {
        fail(core::ErrorCode::InconsistentHeaders, "section name string table index is out of range");
    }

    return header;
}

std::vector<SectionRecord> parse_section_records(
    const core::BinaryReader& reader,
    const Layout& layout,
    const Header& header) {
    std::vector<SectionRecord> sections;
    sections.reserve(header.section_header_count);

    ensure_table_range(
        reader,
        header.section_headers_offset,
        header.section_header_entry_size,
        header.section_header_count,
        "section header table");

    const auto endian = layout.endianness;
    const auto base_offset = to_size(header.section_headers_offset, "section header table offset");
    const auto entry_size = static_cast<std::size_t>(header.section_header_entry_size);

    for (std::size_t index = 0; index < header.section_header_count; ++index) {
        const auto entry_offset = checked_add(
            base_offset,
            checked_multiply(entry_size, index, "section header table entry offset"),
            "section header entry");

        SectionRecord section;

        section.name_offset = reader.read_u32(entry_offset, endian);
        section.type = reader.read_u32(entry_offset + 4, endian);

        if (layout.is_64_bit) {
            section.flags = reader.read_u64(entry_offset + 8, endian);
            section.address = reader.read_u64(entry_offset + 16, endian);
            section.offset = reader.read_u64(entry_offset + 24, endian);
            section.size = reader.read_u64(entry_offset + 32, endian);
            section.link = reader.read_u32(entry_offset + 40, endian);
            section.info = reader.read_u32(entry_offset + 44, endian);
            section.align = reader.read_u64(entry_offset + 48, endian);
            section.entry_size = reader.read_u64(entry_offset + 56, endian);
        } else {
            section.flags = reader.read_u32(entry_offset + 8, endian);
            section.address = reader.read_u32(entry_offset + 12, endian);
            section.offset = reader.read_u32(entry_offset + 16, endian);
            section.size = reader.read_u32(entry_offset + 20, endian);
            section.link = reader.read_u32(entry_offset + 24, endian);
            section.info = reader.read_u32(entry_offset + 28, endian);
            section.align = reader.read_u32(entry_offset + 32, endian);
            section.entry_size = reader.read_u32(entry_offset + 36, endian);
        }

        if (section.type != constants::kSectionTypeNoBits && section.size > 0) {
            std::ostringstream context;
            context << "section header " << index;
            ensure_range(reader, section.offset, section.size, context.str());
        }

        sections.push_back(std::move(section));
    }

    return sections;
}

std::string read_string_from_table(
    const core::BinaryReader& reader,
    const SectionRecord& string_table,
    std::uint32_t string_offset,
    const std::string& context) {
    if (string_offset >= string_table.size) {
        fail(core::ErrorCode::OutOfRange, context + " offset is outside of its string table");
    }

    const auto table_offset = to_size(string_table.offset, context + " table offset");
    const auto local_offset = static_cast<std::size_t>(string_offset);
    const auto absolute_offset = checked_add(table_offset, local_offset, context);
    const auto max_length = to_size(string_table.size - string_offset, context + " remaining size");

    try {
        return reader.read_c_string(absolute_offset, max_length);
    } catch (const std::out_of_range&) {
        fail(core::ErrorCode::OutOfRange, context + " is outside of the file bounds");
    } catch (const std::runtime_error&) {
        fail(core::ErrorCode::InconsistentHeaders, context + " is not null-terminated inside the string table");
    }
}

void resolve_section_names(
    const core::BinaryReader& reader,
    const Header& header,
    std::vector<SectionRecord>& sections) {
    if (sections.empty()) {
        return;
    }

    const auto string_table_index = static_cast<std::size_t>(header.section_name_table_index);
    const auto& name_table = sections[string_table_index];

    if (name_table.type != constants::kSectionTypeStrTab) {
        fail(core::ErrorCode::InconsistentHeaders, "section name string table does not reference a STRTAB section");
    }

    for (std::size_t index = 0; index < sections.size(); ++index) {
        std::ostringstream context;
        context << "section name for header " << index;
        sections[index].name = read_string_from_table(reader, name_table, sections[index].name_offset, context.str());
    }
}

std::vector<ProgramRecord> parse_program_records(
    const core::BinaryReader& reader,
    const Layout& layout,
    const Header& header) {
    std::vector<ProgramRecord> programs;
    programs.reserve(header.program_header_count);

    ensure_table_range(
        reader,
        header.program_headers_offset,
        header.program_header_entry_size,
        header.program_header_count,
        "program header table");

    const auto endian = layout.endianness;
    const auto base_offset = to_size(header.program_headers_offset, "program header table offset");
    const auto entry_size = static_cast<std::size_t>(header.program_header_entry_size);

    for (std::size_t index = 0; index < header.program_header_count; ++index) {
        const auto entry_offset = checked_add(
            base_offset,
            checked_multiply(entry_size, index, "program header table entry offset"),
            "program header entry");

        ProgramRecord program;

        if (layout.is_64_bit) {
            program.type = reader.read_u32(entry_offset, endian);
            program.flags = reader.read_u32(entry_offset + 4, endian);
            program.offset = reader.read_u64(entry_offset + 8, endian);
            program.virtual_address = reader.read_u64(entry_offset + 16, endian);
            program.physical_address = reader.read_u64(entry_offset + 24, endian);
            program.file_size = reader.read_u64(entry_offset + 32, endian);
            program.memory_size = reader.read_u64(entry_offset + 40, endian);
            program.align = reader.read_u64(entry_offset + 48, endian);
        } else {
            program.type = reader.read_u32(entry_offset, endian);
            program.offset = reader.read_u32(entry_offset + 4, endian);
            program.virtual_address = reader.read_u32(entry_offset + 8, endian);
            program.physical_address = reader.read_u32(entry_offset + 12, endian);
            program.file_size = reader.read_u32(entry_offset + 16, endian);
            program.memory_size = reader.read_u32(entry_offset + 20, endian);
            program.flags = reader.read_u32(entry_offset + 24, endian);
            program.align = reader.read_u32(entry_offset + 28, endian);
        }

        if (program.file_size > 0) {
            std::ostringstream context;
            context << "program header " << index;
            ensure_range(reader, program.offset, program.file_size, context.str());
        }

        programs.push_back(std::move(program));
    }

    return programs;
}

bool is_symbol_table(std::uint32_t section_type) {
    return section_type == constants::kSectionTypeSymTab || section_type == constants::kSectionTypeDynSym;
}

bool is_null_symbol(
    const std::string& name,
    std::uint8_t info,
    std::uint8_t other,
    std::uint16_t section_index,
    std::uint64_t value,
    std::uint64_t size) {
    return name.empty() && info == 0 && other == 0 && section_index == 0 && value == 0 && size == 0;
}

std::vector<model::SymbolInfo> parse_symbols(
    const core::BinaryReader& reader,
    const Layout& layout,
    const std::vector<SectionRecord>& sections) {
    std::vector<model::SymbolInfo> symbols;
    const auto endian = layout.endianness;
    const auto expected_entry_size = layout.is_64_bit ? 24U : 16U;

    for (const auto& section : sections) {
        if (!is_symbol_table(section.type) || section.size == 0) {
            continue;
        }

        if (section.entry_size < expected_entry_size || section.entry_size == 0) {
            fail(core::ErrorCode::InconsistentHeaders, "symbol table entry size is smaller than expected");
        }

        if (section.size % section.entry_size != 0) {
            fail(core::ErrorCode::InconsistentHeaders, "symbol table size is not aligned to its entry size");
        }

        if (section.link >= sections.size()) {
            fail(core::ErrorCode::InconsistentHeaders, "symbol table string table index is out of range");
        }

        const auto& string_table = sections[section.link];
        if (string_table.type != constants::kSectionTypeStrTab) {
            fail(core::ErrorCode::InconsistentHeaders, "symbol table does not link to a STRTAB section");
        }

        const auto table_offset = to_size(section.offset, "symbol table offset");
        const auto entry_size = to_size(section.entry_size, "symbol entry size");
        const auto symbol_count = to_size(section.size / section.entry_size, "symbol count");

        for (std::size_t index = 0; index < symbol_count; ++index) {
            const auto entry_offset = checked_add(
                table_offset,
                checked_multiply(entry_size, index, "symbol entry offset"),
                "symbol entry");

            std::uint32_t name_offset = 0;
            std::uint8_t info = 0;
            std::uint8_t other = 0;
            std::uint16_t section_index = 0;
            std::uint64_t value = 0;
            std::uint64_t size = 0;

            if (layout.is_64_bit) {
                name_offset = reader.read_u32(entry_offset, endian);
                info = reader.read_u8(entry_offset + 4);
                other = reader.read_u8(entry_offset + 5);
                section_index = reader.read_u16(entry_offset + 6, endian);
                value = reader.read_u64(entry_offset + 8, endian);
                size = reader.read_u64(entry_offset + 16, endian);
            } else {
                name_offset = reader.read_u32(entry_offset, endian);
                value = reader.read_u32(entry_offset + 4, endian);
                size = reader.read_u32(entry_offset + 8, endian);
                info = reader.read_u8(entry_offset + 12);
                other = reader.read_u8(entry_offset + 13);
                section_index = reader.read_u16(entry_offset + 14, endian);
            }

            std::ostringstream context;
            context << "symbol name in " << (section.name.empty() ? "<unnamed table>" : section.name) << " entry " << index;
            const auto name = read_string_from_table(reader, string_table, name_offset, context.str());

            if (is_null_symbol(name, info, other, section_index, value, size)) {
                continue;
            }

            const auto binding = static_cast<std::uint8_t>(info >> 4U);
            const auto type = static_cast<std::uint8_t>(info & 0x0FU);
            const auto visibility = static_cast<std::uint8_t>(other & 0x03U);

            symbols.push_back({
                section.name,
                name,
                std::string(elf_symbol_binding_name(binding)),
                std::string(elf_symbol_type_name(type)),
                std::string(elf_symbol_visibility_name(visibility)),
                section_index,
                value,
                size,
            });
        }
    }

    return symbols;
}

std::vector<model::SectionInfo> build_section_models(const std::vector<SectionRecord>& sections) {
    std::vector<model::SectionInfo> models;
    models.reserve(sections.size());

    for (std::size_t index = 0; index < sections.size(); ++index) {
        const auto& section = sections[index];
        models.push_back({
            index,
            section.name,
            std::string(elf_section_type_name(section.type)),
            section.address,
            section.offset,
            section.size,
            elf_section_flags_string(section.flags),
        });
    }

    return models;
}

std::vector<model::SegmentInfo> build_segment_models(const std::vector<ProgramRecord>& programs) {
    std::vector<model::SegmentInfo> models;
    models.reserve(programs.size());

    for (std::size_t index = 0; index < programs.size(); ++index) {
        const auto& program = programs[index];
        models.push_back({
            index,
            std::string(elf_segment_type_name(program.type)),
            program.offset,
            program.virtual_address,
            program.file_size,
            program.memory_size,
            elf_segment_flags_string(program.flags),
        });
    }

    return models;
}

}  // namespace

core::Result<model::BinaryReport> ElfParser::parse(std::span<const std::byte> bytes) const {
    try {
        const core::BinaryReader reader(bytes);
        const auto layout = parse_layout(reader);
        const auto header = parse_header(reader, layout);

        auto sections = parse_section_records(reader, layout, header);
        resolve_section_names(reader, header, sections);
        auto programs = parse_program_records(reader, layout, header);
        auto symbols = parse_symbols(reader, layout, sections);

        model::BinaryReport report;
        report.format = model::BinaryFormat::Elf;
        report.general.format = "ELF";
        report.general.file_class = std::string(elf_class_name(header.elf_class));
        report.general.endianness = std::string(elf_data_name(header.data_encoding));
        report.general.os_abi = std::string(elf_os_abi_name(header.os_abi));
        report.general.file_type = std::string(elf_file_type_name(header.file_type));
        report.general.machine = std::string(elf_machine_name(header.machine));
        report.general.entry_point = header.entry_point;
        report.general.section_count = sections.size();
        report.general.segment_count = programs.size();
        report.general.symbol_count = symbols.size();
        report.sections = build_section_models(sections);
        report.segments = build_segment_models(programs);
        report.symbols = std::move(symbols);
        return core::Result<model::BinaryReport>::success(std::move(report));
    } catch (const ParseException& exception) {
        return core::Result<model::BinaryReport>::failure(exception.error());
    } catch (const std::out_of_range&) {
        return core::Result<model::BinaryReport>::failure(
            {core::ErrorCode::OutOfRange, "ELF parsing attempted to read past the end of the file"});
    } catch (const std::exception& exception) {
        return core::Result<model::BinaryReport>::failure(
            {core::ErrorCode::InvalidFormat, exception.what()});
    }
}

}  // namespace hs::elf
