#include "comparison.hpp"

#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <first-file> <second-file>\n";
        return 2;
    }

    const ComparisonResult result = compareFiles(argv[1], argv[2]);
    if (!result.error.empty()) {
        std::cerr << result.error << '\n';
        return 1;
    }

    std::cout << "First file (" << argv[1] << "): " << result.firstSize << " bytes\n"
              << "Second file (" << argv[2] << "): " << result.secondSize << " bytes\n"
              << "Contents: " << (result.identical() ? "identical" : "different") << '\n'
              << "Differing bytes in shared range: " << result.differingBytes << '\n'
              << "Extra trailing bytes: " << result.extraTrailingBytes << '\n';
    return 0;
}
