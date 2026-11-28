#pragma once

#include <cstdint>

namespace sierra_pt {

enum class PatchFileResult { match, wrongSize, wrongChecksum };

std::uint32_t patchFileSize_100141f0(const char* path) noexcept;
std::uint32_t patchFileChecksum_10007300(const char* path, std::uint32_t seed) noexcept;
std::uint32_t updaterFileChecksum_00483df0(const char* path, const volatile std::uint8_t& cancelled,
    std::uint32_t seed) noexcept;
PatchFileResult checkPatchFile(const char* path, std::uint32_t expectedSize,
    std::uint32_t expectedChecksum) noexcept;

} // namespace sierra_pt
