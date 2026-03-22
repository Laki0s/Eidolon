#include <cstdlib>
#include <iostream>
#include <utility>

#include "hexsight/cli/CommandLine.hpp"
#include "hexsight/cli/Printer.hpp"
#include "hexsight/core/Analyzer.hpp"
#include "hexsight/core/FileLoader.hpp"
#include "hexsight/utils/StringsExtractor.hpp"

int main(int argc, char** argv) {
    const auto options_result = hs::cli::CommandLine::parse(argc, argv);
    if (!options_result) {
        std::cerr << "error: " << options_result.error().message << "\n\n";
        std::cerr << hs::cli::CommandLine::help_text(argc > 0 ? argv[0] : "hexsight") << '\n';
        return EXIT_FAILURE;
    }

    const auto& options = options_result.value();
    if (options.help_requested) {
        std::cout << hs::cli::CommandLine::help_text(argc > 0 ? argv[0] : "hexsight") << '\n';
        return EXIT_SUCCESS;
    }

    hs::core::FileLoader loader;
    auto bytes_result = loader.load(options.input_path);
    if (!bytes_result) {
        std::cerr << "error: " << bytes_result.error().message << '\n';
        return EXIT_FAILURE;
    }

    auto bytes = std::move(bytes_result.value());

    hs::core::Analyzer analyzer;
    auto report_result = analyzer.analyze(bytes, options.input_path.string());
    if (!report_result) {
        std::cerr << "error: " << report_result.error().message << '\n';
        return EXIT_FAILURE;
    }

    auto report = std::move(report_result.value());
    hs::cli::Printer printer;

    switch (options.command) {
    case hs::cli::CommandLineOptions::Command::Info:
        printer.print_info(std::cout, report);
        break;
    case hs::cli::CommandLineOptions::Command::Sections:
        printer.print_sections(std::cout, report.sections);
        break;
    case hs::cli::CommandLineOptions::Command::Segments:
        printer.print_segments(std::cout, report.segments);
        break;
    case hs::cli::CommandLineOptions::Command::Symbols:
        printer.print_symbols(std::cout, report.symbols);
        break;
    case hs::cli::CommandLineOptions::Command::Strings: {
        hs::utils::StringsExtractor extractor;
        const auto strings = extractor.extract(bytes, options.minimum_string_length);
        printer.print_strings(std::cout, strings);
        break;
    }
    }

    return EXIT_SUCCESS;
}
