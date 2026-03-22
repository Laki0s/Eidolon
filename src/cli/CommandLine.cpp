#include "hexsight/cli/CommandLine.hpp"

#include <charconv>
#include <string>
#include <string_view>

#include "hexsight/core/Error.hpp"

namespace hs::cli {

namespace {

bool is_command(std::string_view argument) {
    return argument == "info" || argument == "sections" || argument == "segments" ||
           argument == "symbols" || argument == "strings";
}

CommandLineOptions::Command parse_command(std::string_view argument) {
    if (argument == "sections") {
        return CommandLineOptions::Command::Sections;
    }
    if (argument == "segments") {
        return CommandLineOptions::Command::Segments;
    }
    if (argument == "symbols") {
        return CommandLineOptions::Command::Symbols;
    }
    if (argument == "strings") {
        return CommandLineOptions::Command::Strings;
    }

    return CommandLineOptions::Command::Info;
}

core::Result<std::size_t> parse_size_argument(std::string_view value) {
    std::size_t parsed = 0;
    const auto* first = value.data();
    const auto* last = value.data() + value.size();
    const auto result = std::from_chars(first, last, parsed);

    if (result.ec != std::errc{} || result.ptr != last || parsed == 0) {
        return core::Result<std::size_t>::failure(
            {core::ErrorCode::InvalidArgument, "invalid numeric value for --min-length: " + std::string(value)});
    }

    return core::Result<std::size_t>::success(parsed);
}

}  // namespace

core::Result<CommandLineOptions> CommandLine::parse(int argc, char** argv) {
    CommandLineOptions options;

    if (argc <= 1) {
        options.help_requested = true;
        return core::Result<CommandLineOptions>::success(options);
    }

    int index = 1;

    if (std::string_view(argv[index]) == "-h" || std::string_view(argv[index]) == "--help") {
        options.help_requested = true;
        return core::Result<CommandLineOptions>::success(options);
    }

    if (is_command(argv[index])) {
        options.command = parse_command(argv[index]);
        ++index;
    }

    while (index < argc) {
        const std::string_view current = argv[index];

        if (current == "-h" || current == "--help") {
            options.help_requested = true;
            return core::Result<CommandLineOptions>::success(options);
        }

        if (current == "--min-length") {
            if (options.command != CommandLineOptions::Command::Strings) {
                return core::Result<CommandLineOptions>::failure(
                    {core::ErrorCode::InvalidArgument, "--min-length is only valid with the strings command"});
            }

            if (index + 1 >= argc) {
                return core::Result<CommandLineOptions>::failure(
                    {core::ErrorCode::InvalidArgument, "missing value after --min-length"});
            }

            auto length_result = parse_size_argument(argv[index + 1]);
            if (!length_result) {
                return core::Result<CommandLineOptions>::failure(length_result.error());
            }

            options.minimum_string_length = length_result.value();
            index += 2;
            continue;
        }

        if (current.rfind("--", 0) == 0) {
            return core::Result<CommandLineOptions>::failure(
                {core::ErrorCode::InvalidArgument, "unknown option: " + std::string(current)});
        }

        if (!options.input_path.empty()) {
            return core::Result<CommandLineOptions>::failure(
                {core::ErrorCode::InvalidArgument, "unexpected extra argument: " + std::string(current)});
        }

        options.input_path = current;
        ++index;
    }

    if (options.help_requested) {
        return core::Result<CommandLineOptions>::success(options);
    }

    if (options.input_path.empty()) {
        return core::Result<CommandLineOptions>::failure(
            {core::ErrorCode::InvalidArgument, "missing input binary path"});
    }

    return core::Result<CommandLineOptions>::success(options);
}

std::string CommandLine::help_text(std::string_view executable_name) {
    std::string usage;
    usage += "HexSight\n";
    usage += "Usage:\n";
    usage += "  " + std::string(executable_name) + " <binary>\n";
    usage += "  " + std::string(executable_name) + " info <binary>\n";
    usage += "  " + std::string(executable_name) + " sections <binary>\n";
    usage += "  " + std::string(executable_name) + " segments <binary>\n";
    usage += "  " + std::string(executable_name) + " symbols <binary>\n";
    usage += "  " + std::string(executable_name) + " strings <binary> [--min-length N]\n";
    usage += "\n";
    usage += "Options:\n";
    usage += "  -h, --help         Show this help message\n";
    usage += "  --min-length N     Minimum printable ASCII string length for the strings command\n";
    return usage;
}

}  // namespace hs::cli
