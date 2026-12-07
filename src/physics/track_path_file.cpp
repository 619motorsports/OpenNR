#include "../platform/ptr32.h"
#include "track_path_file.h"
#include <intrin.h>

__declspec(dllimport) success __cdecl _memAllocTemp(void**, unsigned long);
__declspec(dllimport) void __cdecl memFreeTemp(void*);

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t* volatile track_notify_rows_007483e0;
#else
namespace nr::physics {
#endif

namespace {
using Word = std::uint32_t;
using RowTable = void* const volatile*;

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto* row_count = server_zero_state_00760000 + (0x00b8eb10 - 0x00760000);
constexpr auto* base_loaded = server_zero_state_00760000 + (0x00b8eaec - 0x00760000);
constexpr auto* modes = track_path_options_0071d7f4;
constexpr auto derive = &TrackPathGeometry::derive_0050baf0;
RowTable path_rows() { return reinterpret_cast<RowTable>(track_notify_rows_007483e0); }
#else
constexpr auto* row_count = nr2003::core::track_frame_row_00b8faa0;
constexpr auto* base_loaded = track_path_loaded_00b8fa7c;
constexpr auto* modes = track_path_options_0071e7f4;
constexpr auto derive = &TrackPathGeometry::derive_0050bfe0;
RowTable path_rows() {
    return *reinterpret_cast<RowTable volatile*>(nr2003::core::track_notify_rows_00749378);
}
#endif

volatile Word& word(const void* p, Word offset = 0) {
    return *reinterpret_cast<volatile Word*>(nr::platform::ptr_to_u32(p) + offset);
}
} // namespace

// Main 0050C830 / Server 0050C340. Copy forward, even if two rows overlap.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl copy_track_path_rows_0050c340(void* output, const void* source) {
#else
void __cdecl copy_track_path_rows_0050c830(void* output, const void* source) {
#endif
    Word offset = 8;
    for (std::int32_t row = 0; row < static_cast<std::int32_t>(word(row_count)); ++row, offset += 28)
        for (Word column = 0; column != 28; column += 4)
            word(output, offset + column) = word(source, offset + column);
}

// Main 0050C870 / Server 0050C380.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl seed_track_path_rows_0050c380(void* output) {
#else
void __cdecl seed_track_path_rows_0050c870(void* output) {
#endif
    Word offset = 0;
    for (std::int32_t row = 0; row < static_cast<std::int32_t>(word(row_count)); ++row, offset += 28) {
        word(output, offset + 8) = 0x41200000;
        word(output, offset + 12) = 0;
        word(output, offset + 20) = 0;
    }
}

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto copy_rows = copy_track_path_rows_0050c340;
constexpr auto seed_rows = seed_track_path_rows_0050c380;
#else
constexpr auto copy_rows = copy_track_path_rows_0050c830;
constexpr auto seed_rows = seed_track_path_rows_0050c870;
#endif
}

#pragma runtime_checks("", off)
// Main 0050C630 / Server 0050C140. The temporary replaces the filename argument word.
#if defined(NR2003_SERVER_FOREGROUND)
void* __cdecl load_track_path_file_0050c140(const char*, std::int32_t) {
#else
void* __cdecl load_track_path_file_0050c630(const char*, std::int32_t) {
#endif
    auto* const home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    void* volatile output = nullptr;
    PapyFile* volatile file;
    volatile long version, rows;
    Word count = word(row_count);
    if (!_memAlloc(const_cast<void**>(&output), count * 28u + 64u)) return nullptr;
    if (!libfileOpenRead(const_cast<PapyFile**>(&file), reinterpret_cast<const char*>(home[0]))) {
        const Word mode = home[1];
        if (word(modes, mode * 4u) == 2) goto free_output;
        if (*static_cast<const volatile std::uint8_t*>(base_loaded)) {
            const auto* const table = path_rows();
            auto* const target = output;
            const void* const source = table[0];
            copy_rows(target, source);
        } else {
            seed_rows(output);
        }
        (static_cast<TrackPathGeometry*>(output)->*derive)(static_cast<std::int32_t>(mode));
        return output;
    }
    version = 0;
    if (!_fileReadInt32(file, const_cast<long*>(&version)) || version != 0x10003) goto close_file;
    rows = 0;
    if (!_fileReadInt32(file, const_cast<long*>(&rows))) goto close_file;
    count = word(row_count);
    if (static_cast<Word>(rows) != count) goto close_file;
    if (!_memAllocTemp(reinterpret_cast<void**>(const_cast<Word*>(home)), count * 24u)) goto close_file;
    count = word(row_count);
    {
        auto* const current = file;
        auto* const temporary = reinterpret_cast<void*>(home[0]);
        if (!_fileReadExact(current, temporary, count * 24u)) goto free_temporary;
    }
    count = word(row_count);
    for (Word row = 0, source = 0, destination = 8;
         static_cast<std::int32_t>(row) < static_cast<std::int32_t>(count);
         ++row, source += 24, destination += 28, count = word(row_count)) {
        word(output, destination) = word(reinterpret_cast<const void*>(home[0]), source);
        word(output, destination + 4) = word(reinterpret_cast<const void*>(home[0]), source + 4);
        word(output, destination + 12) = word(reinterpret_cast<const void*>(home[0]), source + 8);
    }
    {
        const Word mode = home[1];
        (static_cast<TrackPathGeometry*>(output)->*derive)(static_cast<std::int32_t>(mode));
    }
    memFreeTemp(reinterpret_cast<void*>(home[0]));
    fileClose(file);
    return output;

free_temporary:
    memFreeTemp(reinterpret_cast<void*>(home[0]));
close_file:
    fileClose(file);
free_output:
    _memFree(output);
    return nullptr;
}
#pragma runtime_checks("", restore)

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 0050C8B0.
void __cdecl delete_track_path_0050c8b0(void* path) {
    if (path) _memFree(path);
}
#endif
}
