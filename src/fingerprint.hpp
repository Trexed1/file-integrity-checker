#ifndef FILE_INTEGRITY_CHECKER_FINGERPRINT_HPP
#define FILE_INTEGRITY_CHECKER_FINGERPRINT_HPP

#include <string>

struct FingerprintResult {
    std::string digest;
    std::string error;
};

FingerprintResult hashFile(const std::string& path);
FingerprintResult readFingerprint(const std::string& path);

#endif
