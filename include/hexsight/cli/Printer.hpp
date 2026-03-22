#pragma once

#include <ostream>
#include <vector>

#include "hexsight/model/BinaryReport.hpp"

namespace hs::cli {

class Printer {
  public:
    void print_info(std::ostream& out, const model::BinaryReport& report) const;
    void print_sections(std::ostream& out, const std::vector<model::SectionInfo>& sections) const;
    void print_segments(std::ostream& out, const std::vector<model::SegmentInfo>& segments) const;
    void print_symbols(std::ostream& out, const std::vector<model::SymbolInfo>& symbols) const;
    void print_strings(std::ostream& out, const std::vector<model::StringInfo>& strings) const;
};

}  // namespace hs::cli
