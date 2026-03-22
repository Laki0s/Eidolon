#pragma once

#include <filesystem>
#include <string>
#include <string_view>

#include "hexsight/core/Result.hpp"

namespace hs::cli {

struct CommandLineOptions {
    enum class Command {
        Info,
        Sections,
        Segments,
        Symbols,
        Strings
    };

    Command command = Command::Info;
    std::filesystem::path input_path;
    std::size_t minimum_string_length = 4;
    bool help_requested = false;
};

class CommandLine {
  public:
    [[nodiscard]] static core::Result<CommandLineOptions> parse(int argc, char** argv);
    [[nodiscard]] static std::string help_text(std::string_view executable_name);
};

}  // namespace hs::cli
