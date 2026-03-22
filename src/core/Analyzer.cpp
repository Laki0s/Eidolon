#include "hexsight/core/Analyzer.hpp"

#include <array>
#include <string>

#include "hexsight/core/Error.hpp"
#include "hexsight/core/FileLoader.hpp"
#include "hexsight/elf/ElfParser.hpp"
#include "hexsight/elf/ElfTypes.hpp"

namespace hs::core {

Result<model::BinaryReport> Analyzer::analyze(std::span<const std::byte> bytes, std::string source_name) const {
    if (bytes.size() < 4) {
        return Result<model::BinaryReport>::failure(
            {ErrorCode::InvalidFormat, "file is too small to identify a supported binary format"});
    }

    const std::array<std::byte, 4> elf_magic = {
        std::byte{elf::constants::kElfMagic0},
        std::byte{elf::constants::kElfMagic1},
        std::byte{elf::constants::kElfMagic2},
        std::byte{elf::constants::kElfMagic3},
    };

    if (std::equal(elf_magic.begin(), elf_magic.end(), bytes.begin())) {
        elf::ElfParser parser;
        auto result = parser.parse(bytes);
        if (result) {
            result.value().general.path = std::move(source_name);
        }
        return result;
    }

    return Result<model::BinaryReport>::failure(
        {ErrorCode::InvalidFormat, "unsupported binary format: expected an ELF file"});
}

Result<model::BinaryReport> Analyzer::analyze_file(const std::filesystem::path& path) const {
    FileLoader loader;
    auto file_result = loader.load(path);
    if (!file_result) {
        return Result<model::BinaryReport>::failure(file_result.error());
    }

    return analyze(file_result.value(), path.string());
}

}  // namespace hs::core
