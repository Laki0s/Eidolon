#include "hexsight/elf/ElfMappings.hpp"

#include <string>

#include "hexsight/elf/ElfTypes.hpp"

namespace hs::elf {

std::string_view elf_class_name(std::uint8_t value) {
    switch (value) {
    case constants::kClass32:
        return "ELF32";
    case constants::kClass64:
        return "ELF64";
    default:
        return "Unknown";
    }
}

std::string_view elf_data_name(std::uint8_t value) {
    switch (value) {
    case constants::kDataLittleEndian:
        return "Little Endian";
    case constants::kDataBigEndian:
        return "Big Endian";
    default:
        return "Unknown";
    }
}

std::string_view elf_os_abi_name(std::uint8_t value) {
    switch (value) {
    case 0:
        return "System V";
    case 1:
        return "HP-UX";
    case 2:
        return "NetBSD";
    case 3:
        return "Linux";
    case 6:
        return "Solaris";
    case 7:
        return "AIX";
    case 8:
        return "IRIX";
    case 9:
        return "FreeBSD";
    case 12:
        return "OpenBSD";
    default:
        return "Unknown";
    }
}

std::string_view elf_file_type_name(std::uint16_t value) {
    switch (value) {
    case constants::kTypeNone:
        return "None";
    case constants::kTypeRelocatable:
        return "Relocatable";
    case constants::kTypeExecutable:
        return "Executable";
    case constants::kTypeSharedObject:
        return "Shared Object";
    case constants::kTypeCore:
        return "Core";
    default:
        return "Processor/OS Specific";
    }
}

std::string_view elf_machine_name(std::uint16_t value) {
    switch (value) {
    case constants::kMachineNone:
        return "No Machine";
    case constants::kMachineX86:
        return "Intel 80386";
    case constants::kMachineMips:
        return "MIPS";
    case constants::kMachineArm:
        return "ARM";
    case constants::kMachineX86_64:
        return "x86-64";
    case constants::kMachineAArch64:
        return "AArch64";
    case constants::kMachineRiscV:
        return "RISC-V";
    default:
        return "Unknown";
    }
}

std::string_view elf_section_type_name(std::uint32_t value) {
    switch (value) {
    case constants::kSectionTypeNull:
        return "NULL";
    case constants::kSectionTypeProgBits:
        return "PROGBITS";
    case constants::kSectionTypeSymTab:
        return "SYMTAB";
    case constants::kSectionTypeStrTab:
        return "STRTAB";
    case constants::kSectionTypeRela:
        return "RELA";
    case constants::kSectionTypeHash:
        return "HASH";
    case constants::kSectionTypeDynamic:
        return "DYNAMIC";
    case constants::kSectionTypeNote:
        return "NOTE";
    case constants::kSectionTypeNoBits:
        return "NOBITS";
    case constants::kSectionTypeRel:
        return "REL";
    case constants::kSectionTypeDynSym:
        return "DYNSYM";
    default:
        return "OTHER";
    }
}

std::string elf_section_flags_string(std::uint64_t flags) {
    std::string result;

    if ((flags & constants::kSectionFlagWrite) != 0U) {
        result.push_back('W');
    }
    if ((flags & constants::kSectionFlagAlloc) != 0U) {
        result.push_back('A');
    }
    if ((flags & constants::kSectionFlagExecInstr) != 0U) {
        result.push_back('X');
    }
    if ((flags & constants::kSectionFlagMerge) != 0U) {
        result.push_back('M');
    }
    if ((flags & constants::kSectionFlagStrings) != 0U) {
        result.push_back('S');
    }
    if ((flags & constants::kSectionFlagInfoLink) != 0U) {
        result.push_back('I');
    }
    if ((flags & constants::kSectionFlagLinkOrder) != 0U) {
        result.push_back('L');
    }
    if ((flags & constants::kSectionFlagOsNonConforming) != 0U) {
        result.push_back('O');
    }
    if ((flags & constants::kSectionFlagGroup) != 0U) {
        result.push_back('G');
    }
    if ((flags & constants::kSectionFlagTls) != 0U) {
        result.push_back('T');
    }

    if (result.empty()) {
        return "-";
    }

    return result;
}

std::string_view elf_segment_type_name(std::uint32_t value) {
    switch (value) {
    case constants::kSegmentTypeNull:
        return "NULL";
    case constants::kSegmentTypeLoad:
        return "LOAD";
    case constants::kSegmentTypeDynamic:
        return "DYNAMIC";
    case constants::kSegmentTypeInterp:
        return "INTERP";
    case constants::kSegmentTypeNote:
        return "NOTE";
    case constants::kSegmentTypeShLib:
        return "SHLIB";
    case constants::kSegmentTypePhdr:
        return "PHDR";
    case constants::kSegmentTypeTls:
        return "TLS";
    default:
        return "OTHER";
    }
}

std::string elf_segment_flags_string(std::uint32_t flags) {
    std::string result;

    if ((flags & constants::kSegmentFlagRead) != 0U) {
        result.push_back('R');
    }
    if ((flags & constants::kSegmentFlagWrite) != 0U) {
        result.push_back('W');
    }
    if ((flags & constants::kSegmentFlagExecute) != 0U) {
        result.push_back('X');
    }

    if (result.empty()) {
        return "-";
    }

    return result;
}

std::string_view elf_symbol_binding_name(std::uint8_t value) {
    switch (value) {
    case constants::kSymbolBindLocal:
        return "LOCAL";
    case constants::kSymbolBindGlobal:
        return "GLOBAL";
    case constants::kSymbolBindWeak:
        return "WEAK";
    default:
        return "OTHER";
    }
}

std::string_view elf_symbol_type_name(std::uint8_t value) {
    switch (value) {
    case constants::kSymbolTypeNoType:
        return "NOTYPE";
    case constants::kSymbolTypeObject:
        return "OBJECT";
    case constants::kSymbolTypeFunc:
        return "FUNC";
    case constants::kSymbolTypeSection:
        return "SECTION";
    case constants::kSymbolTypeFile:
        return "FILE";
    case constants::kSymbolTypeCommon:
        return "COMMON";
    case constants::kSymbolTypeTls:
        return "TLS";
    default:
        return "OTHER";
    }
}

std::string_view elf_symbol_visibility_name(std::uint8_t value) {
    switch (value) {
    case constants::kSymbolVisibilityDefault:
        return "DEFAULT";
    case constants::kSymbolVisibilityInternal:
        return "INTERNAL";
    case constants::kSymbolVisibilityHidden:
        return "HIDDEN";
    case constants::kSymbolVisibilityProtected:
        return "PROTECTED";
    default:
        return "OTHER";
    }
}

}  // namespace hs::elf
