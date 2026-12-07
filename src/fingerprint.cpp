#include "fingerprint.hpp"
#include "file_io.hpp"

#include <array>
#include <openssl/evp.h>

FingerprintResult hashFile(const std::string& path) {
    File input(nullptr, &std::fclose);
    const std::string error = openInput(path, input);
    if (!error.empty()) {
        return {{}, error};
    }

    std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)>
        context(EVP_MD_CTX_new(), &EVP_MD_CTX_free);
    if (!context || EVP_DigestInit_ex(context.get(), EVP_sha256(), nullptr) != 1) {
        return {{}, "Could not initialize SHA-256."};
    }

    std::array<unsigned char, blockSize> bytes;
    std::size_t count;
    while ((count = std::fread(bytes.data(), 1, bytes.size(), input.get())) != 0) {
        if (EVP_DigestUpdate(context.get(), bytes.data(), count) != 1) {
            return {{}, "Could not update SHA-256."};
        }
    }
    if (std::ferror(input.get())) {
        return {{}, "Could not read bytes from '" + path + "'."};
    }

    std::array<unsigned char, EVP_MAX_MD_SIZE> digest;
    unsigned int size = 0;
    if (EVP_DigestFinal_ex(context.get(), digest.data(), &size) != 1 || size != 32) {
        return {{}, "Could not finish SHA-256."};
    }
    const char hex[] = "0123456789abcdef";
    FingerprintResult result;
    for (unsigned int index = 0; index < size; ++index) {
        result.digest += hex[digest[index] >> 4];
        result.digest += hex[digest[index] & 0x0F];
    }
    return result;
}

FingerprintResult readFingerprint(const std::string& path) {
    File input(nullptr, &std::fclose);
    const std::string error = openInput(path, input);
    if (!error.empty()) {
        return {{}, error};
    }

    // Allow 64 hex digits and an optional LF or CRLF line ending.
    std::array<char, 67> bytes;
    const std::size_t count = std::fread(bytes.data(), 1, bytes.size(), input.get());
    if (std::ferror(input.get())) {
        return {{}, "Could not read fingerprint '" + path + "'."};
    }
    FingerprintResult result{std::string(bytes.data(), count), {}};
    if (!result.digest.empty() && result.digest.back() == '\n') {
        result.digest.pop_back();
        if (!result.digest.empty() && result.digest.back() == '\r') {
            result.digest.pop_back();
        }
    }
    const bool hexOnly =
        result.digest.find_first_not_of("0123456789abcdefABCDEF") == std::string::npos;
    if (result.digest.size() != 64 || !hexOnly) {
        return {{}, "Fingerprint '" + path
                    + "' must contain exactly 64 hexadecimal digits."};
    }
    for (char& digit : result.digest) {
        if (digit >= 'A' && digit <= 'F') {
            digit = static_cast<char>(digit - 'A' + 'a');
        }
    }
    return result;
}
