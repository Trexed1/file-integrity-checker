#include "file_io.hpp"

#include <cstdlib>
#include <filesystem>
#include <system_error>
#include <unistd.h>

namespace fs = std::filesystem;

std::string openInput(const std::string& path, File& input) {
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

NewTextFile::~NewTextFile() {
    output.reset();
    if (!temporary.empty()) {
        std::error_code ignored;
        fs::remove(temporary, ignored);
    }
}

std::string NewTextFile::open(const std::string& path) {
    destination = path;
    std::string pattern = path + ".tmp.XXXXXX";
    const int descriptor = mkstemp(pattern.data());
    if (descriptor == -1) {
        return "Could not create a temporary file for '" + path + "'.";
    }
    temporary = pattern;
    output.reset(fdopen(descriptor, "w"));
    if (!output) {
        close(descriptor);
        return "Could not open a temporary file for '" + path + "'.";
    }
    return {};
}

void NewTextFile::write(const std::string& text) {
    if (output && !writeFailed) {
        const auto written = std::fwrite(text.data(), 1, text.size(), output.get());
        writeFailed = written != text.size();
    }
}

std::string NewTextFile::publish() {
    if (!output) {
        return {};
    }
    const int closeResult = std::fclose(output.release());
    if (writeFailed || closeResult != 0) {
        return "Could not finish writing '" + destination + "'.";
    }

    std::error_code error;
    fs::create_hard_link(temporary, destination, error);
    if (error) {
        return "Could not save new file '" + destination + "' (" + error.message() + ").";
    }
    return {};
}
