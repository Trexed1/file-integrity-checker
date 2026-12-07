#ifndef FILE_INTEGRITY_CHECKER_COMPARISON_HPP
#define FILE_INTEGRITY_CHECKER_COMPARISON_HPP

#include <cstdint>
#include <functional>
#include <string>

struct ByteDifference {
    std::uintmax_t offset;
    unsigned char first;
    unsigned char second;
    unsigned char xorMask;
    unsigned int changedBits;
};

using DifferenceVisitor = std::function<void(const ByteDifference&)>;

struct ComparisonResult {
    std::uintmax_t firstSize = 0;
    std::uintmax_t secondSize = 0;
    std::uintmax_t differingBytes = 0;
    std::uintmax_t extraTrailingBytes = 0;
    std::uintmax_t changedBits = 0;
    // The counts are valid when error is empty.
    std::string error;

    bool identical() const;
};

ComparisonResult compareFiles(const std::string& firstPath, const std::string& secondPath,
                              const DifferenceVisitor& showDifference = {});

#endif
