#include "hexsight/cli/Printer.hpp"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace hs::cli {

namespace {

using Row = std::vector<std::string>;

std::string hex_value(std::uint64_t value) {
    std::ostringstream stream;
    stream << "0x" << std::hex << std::uppercase << value;
    return stream.str();
}

void print_key_value(std::ostream& out, std::string_view key, const std::string& value) {
    out << "  " << std::left << std::setw(12) << key << value << '\n';
}

void print_table(std::ostream& out, std::string_view title, const Row& headers, const std::vector<Row>& rows) {
    out << '\n' << title << '\n';

    if (rows.empty()) {
        out << "  <none>\n";
        return;
    }

    std::vector<std::size_t> widths(headers.size(), 0);
    for (std::size_t column = 0; column < headers.size(); ++column) {
        widths[column] = headers[column].size();
    }

    for (const auto& row : rows) {
        for (std::size_t column = 0; column < row.size() && column < widths.size(); ++column) {
            widths[column] = std::max(widths[column], row[column].size());
        }
    }

    out << "  ";
    for (std::size_t column = 0; column < headers.size(); ++column) {
        out << std::left << std::setw(static_cast<int>(widths[column] + 2U)) << headers[column];
    }
    out << '\n';

    out << "  ";
    for (const auto width : widths) {
        out << std::string(width, '-') << "  ";
    }
    out << '\n';

    for (const auto& row : rows) {
        out << "  ";
        for (std::size_t column = 0; column < headers.size(); ++column) {
            const auto& value = column < row.size() ? row[column] : std::string{};
            out << std::left << std::setw(static_cast<int>(widths[column] + 2U)) << value;
        }
        out << '\n';
    }
}

}  // namespace

void Printer::print_info(std::ostream& out, const model::BinaryReport& report) const {
    out << "General Information\n";
    print_key_value(out, "Path", report.general.path);
    print_key_value(out, "Format", report.general.format);
    print_key_value(out, "Class", report.general.file_class);
    print_key_value(out, "Endian", report.general.endianness);
    print_key_value(out, "OS ABI", report.general.os_abi);
    print_key_value(out, "Type", report.general.file_type);
    print_key_value(out, "Machine", report.general.machine);
    print_key_value(out, "Entry", hex_value(report.general.entry_point));
    print_key_value(out, "Sections", std::to_string(report.general.section_count));
    print_key_value(out, "Segments", std::to_string(report.general.segment_count));
    print_key_value(out, "Symbols", std::to_string(report.general.symbol_count));

    print_sections(out, report.sections);
    print_segments(out, report.segments);
    print_symbols(out, report.symbols);
}

void Printer::print_sections(std::ostream& out, const std::vector<model::SectionInfo>& sections) const {
    std::vector<Row> rows;
    rows.reserve(sections.size());

    for (const auto& section : sections) {
        rows.push_back({
            std::to_string(section.index),
            section.name.empty() ? "<null>" : section.name,
            section.type,
            hex_value(section.address),
            hex_value(section.offset),
            hex_value(section.size),
            section.flags,
        });
    }

    print_table(out, "Sections", {"#", "Name", "Type", "Address", "Offset", "Size", "Flags"}, rows);
}

void Printer::print_segments(std::ostream& out, const std::vector<model::SegmentInfo>& segments) const {
    std::vector<Row> rows;
    rows.reserve(segments.size());

    for (const auto& segment : segments) {
        rows.push_back({
            std::to_string(segment.index),
            segment.type,
            hex_value(segment.offset),
            hex_value(segment.virtual_address),
            hex_value(segment.file_size),
            hex_value(segment.memory_size),
            segment.flags,
        });
    }

    print_table(out, "Segments", {"#", "Type", "Offset", "VAddr", "FileSz", "MemSz", "Flags"}, rows);
}

void Printer::print_symbols(std::ostream& out, const std::vector<model::SymbolInfo>& symbols) const {
    std::vector<Row> rows;
    rows.reserve(symbols.size());

    for (const auto& symbol : symbols) {
        rows.push_back({
            symbol.name.empty() ? "<anonymous>" : symbol.name,
            symbol.table_name,
            hex_value(symbol.value),
            std::to_string(symbol.size),
            symbol.binding,
            symbol.type,
            symbol.visibility,
            std::to_string(symbol.section_index),
        });
    }

    print_table(out, "Symbols", {"Name", "Table", "Value", "Size", "Bind", "Type", "Vis", "Shndx"}, rows);
}

void Printer::print_strings(std::ostream& out, const std::vector<model::StringInfo>& strings) const {
    std::vector<Row> rows;
    rows.reserve(strings.size());

    for (const auto& item : strings) {
        rows.push_back({hex_value(item.offset), item.value});
    }

    print_table(out, "Strings", {"Offset", "Value"}, rows);
}

}  // namespace hs::cli
