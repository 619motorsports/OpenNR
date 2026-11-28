#include "sierrapt_patch_file.h"

#include <Windows.h>
#include <array>

namespace sierra_pt {
namespace {

// 10007270: high-bit-first CRC table, without reflection.
constexpr auto makeChecksumTable() {
    std::array<std::uint32_t, 256> table{};
    for (std::uint32_t index = 0; index < table.size(); ++index) {
        auto bits = index << 24;
        for (unsigned bit = 0; bit < 8; ++bit) {
            const auto polynomial = (bits & 0x80000000u) ? 0x04c11db7u : 0u;
            bits = (bits << 1) ^ polynomial;
        }
        table[index] = bits;
    }
    return table;
}
constexpr auto checksumTable = makeChecksumTable();

// 100072C0
std::uint32_t updateChecksum(std::uint32_t crc, const std::uint8_t* bytes, DWORD size) noexcept {
    for (DWORD index = 0; index < size; ++index)
        crc = (crc << 8) ^ checksumTable[(crc >> 24) ^ bytes[index]];
    return crc;
}

template<bool CheckCancellation>
std::uint32_t readFileChecksum(const char* path, const volatile std::uint8_t* cancelled,
    std::uint32_t seed) noexcept {
    if (!path) return 0;
    const auto file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
        FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (file == INVALID_HANDLE_VALUE) return 0;
    const auto size = GetFileSize(file, nullptr);
    std::uint8_t buffer[0x8000];
    DWORD consumed = 0;
    DWORD count = 0;
    auto crc = seed;
    while ((!CheckCancellation || !*cancelled) &&
        ReadFile(file, buffer, sizeof(buffer), &count, nullptr) && count != 0) {
        consumed += count;
        crc = updateChecksum(crc, buffer, count);
    }
    CloseHandle(file);
    return consumed == size && (!CheckCancellation || !*cancelled) ? crc : 0;
}

} // namespace

// SierraPt.dll 100141F0
std::uint32_t patchFileSize_100141f0(const char* path) noexcept {
    if (!path || !*path) return 0;
    const auto file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
        FILE_FLAG_OVERLAPPED | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (file == INVALID_HANDLE_VALUE) return 0;
    const auto size = GetFileSize(file, nullptr);
    CloseHandle(file);
    return size;
}

// SierraPt.dll 10007300; CRC table and step at 10007270 and 100072C0.
std::uint32_t patchFileChecksum_10007300(const char* path, std::uint32_t seed) noexcept {
    return readFileChecksum<false>(path, nullptr, seed);
}

// SierraUp.exe 00483DF0; CRC table and step at 00483D60 and 00483DB0.
std::uint32_t updaterFileChecksum_00483df0(const char* path, const volatile std::uint8_t& cancelled,
    std::uint32_t seed) noexcept {
    return readFileChecksum<true>(path, &cancelled, seed);
}

// Size is checked first; the caller treats a zero expected checksum as unspecified.
PatchFileResult checkPatchFile(const char* path, std::uint32_t expectedSize,
    std::uint32_t expectedChecksum) noexcept {
    const auto size = patchFileSize_100141f0(path);
    const auto checksum = patchFileChecksum_10007300(path, 0xffffffffu);
    if (size != expectedSize) return PatchFileResult::wrongSize;
    if (expectedChecksum && checksum != expectedChecksum) return PatchFileResult::wrongChecksum;
    return PatchFileResult::match;
}

} // namespace sierra_pt
