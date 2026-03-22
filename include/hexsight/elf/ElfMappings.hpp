#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace hs::elf {

[[nodiscard]] std::string_view elf_class_name(std::uint8_t value);
[[nodiscard]] std::string_view elf_data_name(std::uint8_t value);
[[nodiscard]] std::string_view elf_os_abi_name(std::uint8_t value);
[[nodiscard]] std::string_view elf_file_type_name(std::uint16_t value);
[[nodiscard]] std::string_view elf_machine_name(std::uint16_t value);
[[nodiscard]] std::string_view elf_section_type_name(std::uint32_t value);
[[nodiscard]] std::string elf_section_flags_string(std::uint64_t flags);
[[nodiscard]] std::string_view elf_segment_type_name(std::uint32_t value);
[[nodiscard]] std::string elf_segment_flags_string(std::uint32_t flags);
[[nodiscard]] std::string_view elf_symbol_binding_name(std::uint8_t value);
[[nodiscard]] std::string_view elf_symbol_type_name(std::uint8_t value);
[[nodiscard]] std::string_view elf_symbol_visibility_name(std::uint8_t value);

}  // namespace hs::elf
