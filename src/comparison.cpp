#include "comparison.hpp"
#include "file_io.hpp"

#include <algorithm>
#include <array>
#include <bitset>

bool ComparisonResult::identical() const {
    return error.empty() && differingBytes == 0 && extraTrailingBytes == 0;
}

ComparisonResult compareFiles(const std::string& firstPath, const std::string& secondPath,
                              const DifferenceVisitor& showDifference) {
    ComparisonResult result;
    File first(nullptr, &std::fclose);
    File second(nullptr, &std::fclose);

    result.error = openInput(firstPath, first);
    if (!result.error.empty()) {
        return result;
    }
    result.error = openInput(secondPath, second);
    if (!result.error.empty()) {
        return result;
    }

    std::array<unsigned char, blockSize> firstBytes;
    std::array<unsigned char, blockSize> secondBytes;
    while (true) {
        const std::size_t firstCount =
            std::fread(firstBytes.data(), 1, firstBytes.size(), first.get());
        const std::size_t secondCount =
            std::fread(secondBytes.data(), 1, secondBytes.size(), second.get());
        if (std::ferror(first.get())) {
            result.error = "Could not read bytes from '" + firstPath + "'.";
            return result;
        }
        if (std::ferror(second.get())) {
            result.error = "Could not read bytes from '" + secondPath + "'.";
            return result;
        }
        if (firstCount == 0 && secondCount == 0) {
            break;
        }

        const std::size_t sharedCount = std::min(firstCount, secondCount);
        for (std::size_t index = 0; index < sharedCount; ++index) {
            if (firstBytes[index] != secondBytes[index]) {
                const auto mask =
                    static_cast<unsigned char>(firstBytes[index] ^ secondBytes[index]);
                const auto bits = static_cast<unsigned int>(std::bitset<8>(mask).count());
                ++result.differingBytes;
                result.changedBits += bits;
                if (showDifference) {
                    showDifference({result.firstSize + index, firstBytes[index],
                                    secondBytes[index], mask, bits});
                }
            }
        }
        result.firstSize += firstCount;
        result.secondSize += secondCount;
    }

    result.extraTrailingBytes = std::max(result.firstSize, result.secondSize)
                             - std::min(result.firstSize, result.secondSize);
    return result;
}
