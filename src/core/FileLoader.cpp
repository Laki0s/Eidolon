#include "hexsight/core/FileLoader.hpp"

#include <fstream>
#include <limits>
#include <string>

#include "hexsight/core/Error.hpp"

namespace hs::core {

Result<std::vector<std::byte>> FileLoader::load(const std::filesystem::path& path) const {
    if (!std::filesystem::exists(path)) {
        return Result<std::vector<std::byte>>::failure(
            {ErrorCode::FileNotFound, "file not found: " + path.string()});
    }

    if (!std::filesystem::is_regular_file(path)) {
        return Result<std::vector<std::byte>>::failure(
            {ErrorCode::InvalidArgument, "path is not a regular file: " + path.string()});
    }

    const auto file_size = std::filesystem::file_size(path);
    if (file_size == 0) {
        return Result<std::vector<std::byte>>::failure(
            {ErrorCode::FileEmpty, "file is empty: " + path.string()});
    }

    if (file_size > static_cast<std::uintmax_t>(std::numeric_limits<std::size_t>::max())) {
        return Result<std::vector<std::byte>>::failure(
            {ErrorCode::IoError, "file is too large to load into memory: " + path.string()});
    }

    std::ifstream input(path, std::ios::binary);
    if (!input) {
        return Result<std::vector<std::byte>>::failure(
            {ErrorCode::IoError, "failed to open file: " + path.string()});
    }

    std::vector<std::byte> bytes(static_cast<std::size_t>(file_size));
    input.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));

    if (!input) {
        return Result<std::vector<std::byte>>::failure(
            {ErrorCode::IoError, "failed to read file: " + path.string()});
    }

    return Result<std::vector<std::byte>>::success(std::move(bytes));
}

}  // namespace hs::core
