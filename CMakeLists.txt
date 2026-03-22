cmake_minimum_required(VERSION 3.20)

project(HexSight VERSION 0.1.0 LANGUAGES CXX)

option(HEXSIGHT_BUILD_TESTS "Build the HexSight test suite" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

function(hexsight_enable_warnings target_name)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(${target_name} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wsign-conversion
        )
    elseif(MSVC)
        target_compile_options(${target_name} PRIVATE /W4 /permissive-)
    endif()
endfunction()

add_library(hexsight_lib
    src/cli/CommandLine.cpp
    src/cli/Printer.cpp
    src/core/Analyzer.cpp
    src/core/FileLoader.cpp
    src/elf/ElfMappings.cpp
    src/elf/ElfParser.cpp
    src/utils/StringsExtractor.cpp
)

target_include_directories(hexsight_lib PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_features(hexsight_lib PUBLIC cxx_std_20)

hexsight_enable_warnings(hexsight_lib)

add_executable(hexsight src/main.cpp)
target_link_libraries(hexsight PRIVATE hexsight_lib)

hexsight_enable_warnings(hexsight)

if(HEXSIGHT_BUILD_TESTS)
    enable_testing()

    add_executable(hexsight_tests
        tests/TestMain.cpp
        tests/BinaryReaderTests.cpp
        tests/ElfParserTests.cpp
        tests/StringsExtractorTests.cpp
    )

    target_link_libraries(hexsight_tests PRIVATE hexsight_lib)
    target_include_directories(hexsight_tests PRIVATE ${PROJECT_SOURCE_DIR}/tests)

    hexsight_enable_warnings(hexsight_tests)

    add_test(NAME hexsight_tests COMMAND hexsight_tests)
endif()
