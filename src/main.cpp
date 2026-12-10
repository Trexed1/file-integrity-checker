#include "file_io.hpp"
#include "fingerprint.hpp"
#include "report_format.hpp"

#include <iostream>
#include <string>

namespace {

int reportError(const std::string& message) {
    std::cerr << message << '\n';
    return 1;
}

int runComparison(const std::string& first, const std::string& second,
                  const char* reportPath = nullptr) {
    NewTextFile report;
    if (reportPath) {
        const std::string error = report.open(reportPath);
        if (!error.empty()) {
            return reportError(error);
        }
    }
    const ComparisonReport comparison = describeComparison(first, second);
    if (!comparison.result.error.empty()) {
        return reportError(comparison.result.error);
    }
    std::cout << comparison.text;
    report.write(comparison.text);
    const std::string error = report.publish();
    return error.empty() ? 0 : reportError(error);
}

int runHash(const std::string& path, const char* fingerprintPath = nullptr) {
    const FingerprintResult result = hashFile(path);
    if (!result.error.empty()) {
        return reportError(result.error);
    }
    if (fingerprintPath) {
        NewTextFile file;
        std::string error = file.open(fingerprintPath);
        if (error.empty()) {
            file.write(result.digest + '\n');
            error = file.publish();
        }
        if (!error.empty()) {
            return reportError(error);
        }
    }
    std::cout << result.digest << '\n';
    return 0;
}

int runVerification(const std::string& path, const std::string& fingerprintPath) {
    const FingerprintResult expected = readFingerprint(fingerprintPath);
    if (!expected.error.empty()) {
        return reportError(expected.error);
    }
    const FingerprintResult actual = hashFile(path);
    if (!actual.error.empty()) {
        return reportError(actual.error);
    }
    const bool matches = expected.digest == actual.digest;
    std::cout << "Expected SHA-256: " << expected.digest << '\n'
              << "Actual SHA-256:   " << actual.digest << '\n'
              << "Fingerprint: " << (matches ? "match" : "mismatch") << '\n';
    return matches ? 0 : 3;
}

void showUsage(std::ostream& out, const char* program) {
    out << "Usage:\n"
        << "  " << program << " compare <first-file> <second-file> [--report <new-file>]\n"
        << "  " << program << " hash <file> [--save <new-fingerprint>]\n"
        << "  " << program << " verify <file> <fingerprint>\n"
        << "  " << program << " <first-file> <second-file>\n";
}

} // namespace

int main(int argc, char* argv[]) {
    const std::string command = argc > 1 ? argv[1] : "";
    if (command == "compare") {
        if (argc == 4) {
            return runComparison(argv[2], argv[3]);
        }
        if (argc == 6 && std::string(argv[4]) == "--report") {
            return runComparison(argv[2], argv[3], argv[5]);
        }
    } else if (command == "hash") {
        if (argc == 3) {
            return runHash(argv[2]);
        }
        if (argc == 5 && std::string(argv[3]) == "--save") {
            return runHash(argv[2], argv[4]);
        }
    } else if (command == "verify") {
        if (argc == 4) {
            return runVerification(argv[2], argv[3]);
        }
    } else if (command == "--help" && argc == 2) {
        showUsage(std::cout, argv[0]);
        return 0;
    } else if (argc == 3) {
        return runComparison(argv[1], argv[2]);
    }
    showUsage(std::cerr, argv[0]);
    return 2;
}
