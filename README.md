# HexSight

HexSight is a portfolio-grade C++20 reverse engineering CLI focused on safe binary parsing and clean architecture. The current V1 targets ELF binaries on Linux and extracts structured metadata that is useful during static analysis without trying to compete with full disassemblers such as Ghidra or IDA.

The project is intentionally designed as a maintainable codebase rather than a one-off parser: strict boundary checks, modular responsibilities, readable data models, and a CLI surface that can evolve toward richer analysis workflows.

## Goals

- Build a serious, extensible binary analysis tool in modern C++
- Parse ELF files safely from an in-memory binary buffer
- Expose useful information through a readable CLI
- Prepare the codebase for future formats and deeper analysis features

## V1 Features

- ELF format validation
- ELF header parsing
- Program header parsing
- Section header parsing with section name resolution
- Symbol table parsing for `.symtab` and `.dynsym` when available
- Printable ASCII strings extraction with configurable minimum length
- Simple subcommand-based CLI
- Cohesive error handling for common failure cases
- Small unit test suite for core helpers and parser behavior

## Current Scope And Limits

- Linux ELF only
- No disassembly
- No relocation parsing yet
- No CFG generation
- No PE, Mach-O, or GUI support yet
- Text output only in V1

## Project Layout

```text
.
├── CMakeLists.txt
├── README.md
├── include
│   └── hexsight
│       ├── cli
│       │   ├── CommandLine.hpp
│       │   └── Printer.hpp
│       ├── core
│       │   ├── Analyzer.hpp
│       │   ├── BinaryReader.hpp
│       │   ├── Error.hpp
│       │   ├── FileLoader.hpp
│       │   └── Result.hpp
│       ├── elf
│       │   ├── ElfMappings.hpp
│       │   ├── ElfParser.hpp
│       │   └── ElfTypes.hpp
│       ├── model
│       │   └── BinaryReport.hpp
│       └── utils
│           └── StringsExtractor.hpp
├── src
│   ├── cli
│   │   ├── CommandLine.cpp
│   │   └── Printer.cpp
│   ├── core
│   │   ├── Analyzer.cpp
│   │   └── FileLoader.cpp
│   ├── elf
│   │   ├── ElfMappings.cpp
│   │   └── ElfParser.cpp
│   ├── utils
│   │   └── StringsExtractor.cpp
│   └── main.cpp
└── tests
    ├── BinaryReaderTests.cpp
    ├── ElfParserTests.cpp
    ├── StringsExtractorTests.cpp
    ├── TestFramework.hpp
    └── TestMain.cpp
```

## Module Responsibilities

- `core`: file loading, safe binary reads, result/error handling, high-level analyzer dispatch
- `elf`: ELF-specific constants, mappings, and parsing logic
- `model`: structured analysis results independent from CLI rendering
- `cli`: command parsing and text rendering
- `utils`: reusable helpers that are not ELF-specific, such as printable string extraction
- `tests`: lightweight unit tests without a heavyweight third-party dependency

## Build

Requirements:

- CMake 3.20+
- A C++20 compiler

Build commands:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Usage

```bash
./build/hexsight /bin/ls
./build/hexsight info /bin/ls
./build/hexsight sections /bin/ls
./build/hexsight segments /bin/ls
./build/hexsight symbols /bin/ls
./build/hexsight strings /bin/ls --min-length 6
```

## Why This Project Is Technically Interesting

- It demonstrates safe binary parsing with explicit bounds checks
- It keeps low-level parsing logic separate from presentation
- It uses neutral data models that can survive future format support
- It is structured to grow toward richer reverse engineering features without needing a rewrite

## Roadmap

### V1

- ELF header, sections, segments
- Symbols and printable strings
- Clean CLI and tests

### V2

- JSON output
- Section and symbol filtering
- Relocation and dynamic section parsing
- Richer symbol metadata

### V3

- PE support
- Disassembly integration
- CFG and graph export
- GUI or web-based visualization layer

## Design Notes

- The code avoids hard-wiring product branding into namespaces and core types, which keeps a future rename cheap.
- The parser favors explicit reads over raw struct casting to avoid undefined behavior and hidden layout assumptions.
- Error messages are intended to be useful both for users and for debugging malformed inputs.
