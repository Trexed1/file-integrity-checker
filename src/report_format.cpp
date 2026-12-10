#include "report_format.hpp"

#include <algorithm>
#include <bitset>
#include <iomanip>
#include <sstream>

namespace {

std::string hexByte(unsigned char value) {
    std::ostringstream text;
    text << "0x" << std::uppercase << std::hex << std::setfill('0') << std::setw(2)
         << static_cast<unsigned int>(value);
    return text.str();
}

std::string asciiByte(unsigned char value) {
    if (value < 32 || value > 126) {
        return "[nonprintable]";
    }
    std::string text = "'";
    if (value == '\'' || value == '\\') {
        text += '\\';
    }
    text += static_cast<char>(value);
    return text + "'";
}

std::string formatByte(unsigned char value) {
    return hexByte(value) + " " + std::bitset<8>(value).to_string()
         + " " + asciiByte(value);
}

// plural(1, "byte") is "1 byte" and plural(3, "byte") is "3 bytes".
std::string plural(std::uintmax_t count, const std::string& word) {
    return std::to_string(count) + " " + word + (count == 1 ? "" : "s");
}

} // namespace

ComparisonReport describeComparison(const std::string& firstPath, const std::string& secondPath) {
    ComparisonReport report;
    std::ostringstream text;
    std::uintmax_t displayedRows = 0;
    const auto showDifference = [&](const ByteDifference& difference) {
        if (!report.firstChangedOffset) {
            report.firstChangedOffset = difference.offset;
        }
        if (displayedRows >= maxDifferenceRows) {
            return;
        }
        text << "Offset " << difference.offset << ": " << formatByte(difference.first)
             << " -> " << formatByte(difference.second)
             << " | XOR " << hexByte(difference.xorMask)
             << " | Changed bits " << difference.changedBits << '\n';
        ++displayedRows;
    };
    report.result = compareFiles(firstPath, secondPath, showDifference);
    const ComparisonResult& result = report.result;
    if (!result.error.empty()) {
        return report;
    }

    text << "First file (" << firstPath << "): " << result.firstSize << " bytes\n"
         << "Second file (" << secondPath << "): " << result.secondSize << " bytes\n"
         << "Contents: " << (result.identical() ? "identical" : "different") << '\n'
         << "Differing bytes in shared range: " << result.differingBytes << '\n'
         << "Extra trailing bytes: " << result.extraTrailingBytes << '\n'
         << "Changed bits in shared range: " << result.changedBits << '\n';
    if (result.extraTrailingBytes != 0) {
        text << "Trailing bytes start at offset: "
             << std::min(result.firstSize, result.secondSize) << '\n';
    }
    if (result.differingBytes > displayedRows) {
        text << "Additional difference rows omitted: "
             << result.differingBytes - displayedRows << '\n';
    }
    report.text = text.str();
    return report;
}

std::string oneLineSummary(const ComparisonReport& report) {
    const ComparisonResult& result = report.result;
    if (result.identical()) {
        return "Identical: every byte matches.";
    }
    std::string text = "Different: ";
    if (result.differingBytes > 0) {
        text += plural(result.differingBytes, "changed byte") + ", "
              + plural(result.changedBits, "flipped bit");
        if (report.firstChangedOffset) {
            text += ", first at offset " + std::to_string(*report.firstChangedOffset);
        }
        if (result.extraTrailingBytes > 0) {
            text += ", and ";
        }
    }
    if (result.extraTrailingBytes > 0) {
        text += plural(result.extraTrailingBytes, "extra trailing byte") + " from offset "
              + std::to_string(std::min(result.firstSize, result.secondSize));
    }
    return text + ".";
}
