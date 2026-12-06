#include "comparison.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdio>
#include <filesystem>
#include <memory>
#include <system_error>

namespace {

constexpr std::size_t blockSize = 4096;
using InputFile = std::unique_ptr<std::FILE, decltype(&std::fclose)>;

std::string openInput(const std::string& path, InputFile& input) {
    namespace fs = std::filesystem;
    std::error_code error;
    const fs::file_status status = fs::status(path, error);

    if (status.type() == fs::file_type::not_found) {
        return "File '" + path + "' does not exist.";
    }
    if (error) {
        return "Could not inspect '" + path + "' (" + error.message() + ").";
    }
    if (fs::is_directory(status)) {
        return "Path '" + path + "' is a directory. Choose a regular file.";
    }
    if (!fs::is_regular_file(status)) {
        return "Path '" + path + "' is not a regular file.";
    }

    input.reset(std::fopen(path.c_str(), "rb"));
    if (!input) {
        return "Could not open '" + path + "' for reading.";
    }
    return {};
}

} // namespace

bool ComparisonResult::identical() const {
    return error.empty() && differingBytes == 0 && extraTrailingBytes == 0;
}

ComparisonResult compareFiles(const std::string& firstPath, const std::string& secondPath) {
    ComparisonResult result;
    InputFile first(nullptr, &std::fclose);
    InputFile second(nullptr, &std::fclose);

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
        const std::size_t firstCount = std::fread(firstBytes.data(), 1, firstBytes.size(), first.get());
        const std::size_t secondCount = std::fread(secondBytes.data(), 1, secondBytes.size(), second.get());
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

        result.firstSize += firstCount;
        result.secondSize += secondCount;
        const std::size_t sharedCount = std::min(firstCount, secondCount);
        for (std::size_t index = 0; index < sharedCount; ++index) {
            if (firstBytes[index] != secondBytes[index]) {
                ++result.differingBytes;
            }
        }
    }

    result.extraTrailingBytes = std::max(result.firstSize, result.secondSize)
                             - std::min(result.firstSize, result.secondSize);
    return result;
}
