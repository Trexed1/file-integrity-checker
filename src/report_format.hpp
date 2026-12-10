#ifndef FILE_INTEGRITY_CHECKER_REPORT_FORMAT_HPP
#define FILE_INTEGRITY_CHECKER_REPORT_FORMAT_HPP

#include "comparison.hpp"

#include <cstdint>
#include <optional>
#include <string>

// The terminal and the desktop window both show this text, so they always agree.
inline constexpr std::uintmax_t maxDifferenceRows = 20;

struct ComparisonReport {
    ComparisonResult result;
    // Detail rows for up to maxDifferenceRows changed bytes, then the summary.
    // Empty when result.error is set.
    std::string text;
    // Zero-based offset of the first changed byte in the shared range, if any.
    std::optional<std::uintmax_t> firstChangedOffset;
};

// Compares the two files and formats the result. Does no terminal or window I/O.
ComparisonReport describeComparison(const std::string& firstPath, const std::string& secondPath);

// One sentence for a successful comparison, such as
// "Different: 1 changed byte, 1 flipped bit, first at offset 5."
std::string oneLineSummary(const ComparisonReport& report);

#endif
