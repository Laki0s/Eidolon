#pragma once

#include <cstddef>
#include <cstdint>

namespace hs::elf::constants {

constexpr std::size_t kIdentificationSize = 16;

constexpr std::uint8_t kElfMagic0 = 0x7F;
constexpr std::uint8_t kElfMagic1 = 'E';
constexpr std::uint8_t kElfMagic2 = 'L';
constexpr std::uint8_t kElfMagic3 = 'F';

constexpr std::uint8_t kClass32 = 1;
constexpr std::uint8_t kClass64 = 2;

constexpr std::uint8_t kDataLittleEndian = 1;
constexpr std::uint8_t kDataBigEndian = 2;

constexpr std::uint8_t kCurrentVersion = 1;

constexpr std::uint16_t kTypeNone = 0;
constexpr std::uint16_t kTypeRelocatable = 1;
constexpr std::uint16_t kTypeExecutable = 2;
constexpr std::uint16_t kTypeSharedObject = 3;
constexpr std::uint16_t kTypeCore = 4;

constexpr std::uint16_t kMachineNone = 0;
constexpr std::uint16_t kMachineX86 = 3;
constexpr std::uint16_t kMachineMips = 8;
constexpr std::uint16_t kMachineArm = 40;
constexpr std::uint16_t kMachineX86_64 = 62;
constexpr std::uint16_t kMachineAArch64 = 183;
constexpr std::uint16_t kMachineRiscV = 243;

constexpr std::uint32_t kSectionTypeNull = 0;
constexpr std::uint32_t kSectionTypeProgBits = 1;
constexpr std::uint32_t kSectionTypeSymTab = 2;
constexpr std::uint32_t kSectionTypeStrTab = 3;
constexpr std::uint32_t kSectionTypeRela = 4;
constexpr std::uint32_t kSectionTypeHash = 5;
constexpr std::uint32_t kSectionTypeDynamic = 6;
constexpr std::uint32_t kSectionTypeNote = 7;
constexpr std::uint32_t kSectionTypeNoBits = 8;
constexpr std::uint32_t kSectionTypeRel = 9;
constexpr std::uint32_t kSectionTypeDynSym = 11;

constexpr std::uint64_t kSectionFlagWrite = 0x1;
constexpr std::uint64_t kSectionFlagAlloc = 0x2;
constexpr std::uint64_t kSectionFlagExecInstr = 0x4;
constexpr std::uint64_t kSectionFlagMerge = 0x10;
constexpr std::uint64_t kSectionFlagStrings = 0x20;
constexpr std::uint64_t kSectionFlagInfoLink = 0x40;
constexpr std::uint64_t kSectionFlagLinkOrder = 0x80;
constexpr std::uint64_t kSectionFlagOsNonConforming = 0x100;
constexpr std::uint64_t kSectionFlagGroup = 0x200;
constexpr std::uint64_t kSectionFlagTls = 0x400;

constexpr std::uint32_t kSegmentTypeNull = 0;
constexpr std::uint32_t kSegmentTypeLoad = 1;
constexpr std::uint32_t kSegmentTypeDynamic = 2;
constexpr std::uint32_t kSegmentTypeInterp = 3;
constexpr std::uint32_t kSegmentTypeNote = 4;
constexpr std::uint32_t kSegmentTypeShLib = 5;
constexpr std::uint32_t kSegmentTypePhdr = 6;
constexpr std::uint32_t kSegmentTypeTls = 7;

constexpr std::uint32_t kSegmentFlagExecute = 0x1;
constexpr std::uint32_t kSegmentFlagWrite = 0x2;
constexpr std::uint32_t kSegmentFlagRead = 0x4;

constexpr std::uint8_t kSymbolBindLocal = 0;
constexpr std::uint8_t kSymbolBindGlobal = 1;
constexpr std::uint8_t kSymbolBindWeak = 2;

constexpr std::uint8_t kSymbolTypeNoType = 0;
constexpr std::uint8_t kSymbolTypeObject = 1;
constexpr std::uint8_t kSymbolTypeFunc = 2;
constexpr std::uint8_t kSymbolTypeSection = 3;
constexpr std::uint8_t kSymbolTypeFile = 4;
constexpr std::uint8_t kSymbolTypeCommon = 5;
constexpr std::uint8_t kSymbolTypeTls = 6;

constexpr std::uint8_t kSymbolVisibilityDefault = 0;
constexpr std::uint8_t kSymbolVisibilityInternal = 1;
constexpr std::uint8_t kSymbolVisibilityHidden = 2;
constexpr std::uint8_t kSymbolVisibilityProtected = 3;

constexpr std::uint16_t kSectionIndexUndef = 0;
constexpr std::uint16_t kExtendedSectionIndex = 0xFFFF;
constexpr std::uint16_t kExtendedProgramHeaderCount = 0xFFFF;

}  // namespace hs::elf::constants
