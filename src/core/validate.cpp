#if defined(_WIN32)
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <windows.h>
#else
#include <glob.h>
#endif

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

constexpr char signatureMarker[] = "#@#Signature:";
constexpr std::ptrdiff_t markerLength = sizeof(signatureMarker) - 1;

constexpr auto MakeCrcTable() {
    std::array<std::uint32_t, 256> table{};
    for (std::uint32_t i = 0; i < table.size(); ++i) {
        auto crc = i;
        for (int bit = 0; bit < 8; ++bit) {
            crc = (crc >> 1) ^ ((crc & 1) ? 0xEDB88320u : 0u);
        }
        table[i] = crc;
    }
    return table;
}

constexpr auto crcTable = MakeCrcTable();

// validate.exe 00401000 excludes a match at the last possible start.
const char* FindSignature(const char* start, const char* end) {
    if (end - start <= markerLength) {
        return nullptr;
    }
    const char* const limit = end - markerLength;
    for (; start != limit; ++start) {
        if (*start == signatureMarker[0] && std::memcmp(start, signatureMarker, markerLength) == 0) {
            return start;
        }
    }
    return nullptr;
}

// validate.exe 004012B0 returns zero for an empty prefix, regardless of the seed.
std::uint32_t ComputeChecksum(const char* start, const char* end, std::uint32_t seed) {
    if (start == end) {
        return 0;
    }
    for (; start != end; ++start) {
        seed = (seed >> 8) ^ crcTable[(seed & 0xff) ^ static_cast<unsigned char>(*start)];
    }
    return seed;
}

// validate.exe 004010E0
void ValidateFile(const char* name) {
    std::FILE* file = std::fopen(name, "rb");
    if (file == nullptr) {
        std::fprintf(stderr, "<%s> Could not open.\n", name);
        return;
    }

    const long length = (std::fseek(file, 0, SEEK_END) == 0) ? std::ftell(file) : -1L;
    char* data = nullptr;
    bool readOk = false;
    if (length > 0 && std::fseek(file, 0, SEEK_SET) == 0) {
        data = static_cast<char*>(std::malloc(static_cast<std::size_t>(length) + 1));
        if (data != nullptr) {
            readOk = std::fread(data, 1, static_cast<std::size_t>(length), file) ==
                     static_cast<std::size_t>(length);
        }
    }
    const bool closeOk = std::fclose(file) == 0;
    if (!readOk || !closeOk) {
        std::free(data);
        std::fprintf(stderr, "<%s> Could not read.\n", name);
        return;
    }

    char* const end = data + length;
    *end = '\0';
    const char* const signature = FindSignature(data, end);
    if (signature == nullptr || FindSignature(signature + 1, end) != nullptr) {
        std::fprintf(stderr, "<%s> Invalid.  Found 0 or more than 1 signature line..\n", name);
        std::free(data);
        return;
    }

    unsigned int seed;
    unsigned int firstChecksum;
    unsigned int secondChecksum;
    if (std::sscanf(signature + markerLength + 1, "%x %x %x", &seed, &firstChecksum, &secondChecksum) != 3) {
        std::fprintf(stderr, "<%s> Invalid.  Signature not formatted properly.\n", name);
    } else if (ComputeChecksum(data, signature, 0xFFFFFFFFu) != firstChecksum ||
               ComputeChecksum(data, signature, seed) != secondChecksum) {
        std::fprintf(stderr, "<%s> Invalid.  File has been modified.\n", name);
    } else {
        std::fprintf(stderr, "<%s> valid.\n", name);
    }
    std::free(data);
}

} // namespace

// validate.exe 00401050
int main(int argc, char** argv) {
    if (argc <= 1) {
        std::fputs("Supply the file name (or wildcard) of the file(s) to validate.\n", stderr);
    }
    for (int i = 1; i < argc; ++i) {
#if defined(_WIN32)
        WIN32_FIND_DATAA match;
        const HANDLE search = FindFirstFileA(argv[i], &match);
        if (search == INVALID_HANDLE_VALUE) {
            continue;
        }
        do {
            ValidateFile(match.cFileName);
        } while (FindNextFileA(search, &match));
        FindClose(search);
#else
        glob_t matches{};
        const int rc = glob(argv[i], 0, nullptr, &matches);
        if (rc == 0) {
            for (std::size_t j = 0; j < matches.gl_pathc; ++j) {
                ValidateFile(matches.gl_pathv[j]);
            }
            globfree(&matches);
        } else if (rc == GLOB_NOMATCH) {
            const bool hasWildcard = std::strpbrk(argv[i], "*?[") != nullptr;
            if (!hasWildcard) {
                ValidateFile(argv[i]);
            }
        }
#endif
    }
    return 0;
}
