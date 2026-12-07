#ifndef FILE_INTEGRITY_CHECKER_FILE_IO_HPP
#define FILE_INTEGRITY_CHECKER_FILE_IO_HPP

#include <cstddef>
#include <cstdio>
#include <memory>
#include <string>

inline constexpr std::size_t blockSize = 4096;
using File = std::unique_ptr<std::FILE, decltype(&std::fclose)>;

std::string openInput(const std::string& path, File& input);

// Stages text next to its destination. Publishing fails if the destination exists.
class NewTextFile {
public:
    ~NewTextFile();

    std::string open(const std::string& path);
    void write(const std::string& text);
    std::string publish();

private:
    std::string destination;
    std::string temporary;
    File output{nullptr, &std::fclose};
    bool writeFailed = false;
};

#endif
