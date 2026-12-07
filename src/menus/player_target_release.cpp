#include "../platform/msvc_alias.h"
#include "player_target_reset.h"
#include "core/game_server_track_providers.h"
#include "core/background_state_release.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/crt_sort.h"
#include "core/series_profiles.h"
#include "runtime/rts.h"
#include <cstring>

extern "C" void __fastcall server_construct_profile_005cf812(
    nr2003::core::SeriesProfileValue*, void*, int, const char*, const char*, const char*, int, int);
#pragma comment(linker, "/alternatename:@server_construct_profile_005cf812@32=??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z")

namespace nr2003::core {
extern const void* const long_profile_table_006eec34[13];
extern const void* const double_profile_table_006eec68[13];
}

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
const char* __cdecl get_current_control_profile_path_00445ee0();
std::int32_t __cdecl enter_control_profile_directory_00445ef0();
std::int32_t __cdecl track_name_index_00594fe0(const char*);
std::int32_t __cdecl compare_strings_006c6040(const char*, const char*);
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
const void* startup_float_methods();
const void* startup_integer_methods();

namespace {
using core::server_packet_field;
using Byte = std::uint8_t;
using Word = std::uint32_t;

constexpr int records_profile_id = 0x1e;
constexpr char records_filename[] = "playrecs.ini"; // 00733384 -> 00733374
constexpr unsigned track_slots = 128;
constexpr unsigned row_slots_offset = 0x55;

Byte* target_cell(Word address) {
    return server_zero_state_00760000 + (address - 0x00760000u);
}

auto& track_target_map() {
    return *reinterpret_cast<std::int32_t (*)[track_slots]>(target_cell(0x008b0ec8));
}

std::int32_t track_count_00594fd0() {
    return server_packet_field<std::int32_t>(target_cell(0x00d944d0), 0);
}

// 00459060 has identical opcodes in both images; the mode -1 jump is image-specific.
std::int32_t target_row_count(Byte* bank) {
    const auto mode = server_packet_field<std::int32_t>(bank, 0);
    return mode == -2 ? 0 : mode == -1 ? track_count_00594fd0() : 1;
}

const char* track_name_00595030(std::int32_t index) {
    return reinterpret_cast<const char*>(target_cell(index >= 0 && index < track_count_00594fd0()
        ? 0x00d8b4c0 + index * 0x120u : 0x00d944d5));
}

const char* track_display_name_00595060(const char* name) {
    const auto index = track_name_index_00594fe0(name);
    return reinterpret_cast<const char*>(target_cell(index == -1
        ? 0x00d944d6 : 0x00d8b4e0 + index * 0x120u));
}

int __cdecl compare_target_tracks_005952f0(const void* left, const void* right) {
    const auto* lhs = track_display_name_00595060(track_name_00595030(*static_cast<const std::int32_t*>(left)));
    const auto* rhs = track_display_name_00595060(track_name_00595030(*static_cast<const std::int32_t*>(right)));
    return compare_strings_006c6040(lhs, rhs);
}

// 005952C0(arg=0) sorts the active prefix; 00595340 searches the entire map.
void sort_target_tracks() {
    auto& map = track_target_map();
    const auto count = track_count_00594fd0();
    for (std::int32_t index = 0; index < count; ++index) map[index] = index;
    crt_qsort_006c5abd(map, static_cast<std::size_t>(count), sizeof(map[0]), compare_target_tracks_005952f0);
}

std::int32_t find_target_track_00595340(std::int32_t index) {
    auto& map = track_target_map();
    for (unsigned slot = 0; slot < track_slots; ++slot) {
        if (map[slot] == index) return slot;
    }
    return -1;
}

// 004589F0 uses the bank's saved path, not the currently selected player's path.
void save_player_target_bank_004589f0(Byte* bank) {
    const auto* path = reinterpret_cast<const char*>(bank + 5);
    if (*path && static_cast<int>(::fileChDir(::fileGetHomeDir())) == 1 &&
        static_cast<int>(::fileChDir(path)) == 1 &&
        static_cast<int>(::ProfileManager::Save(records_profile_id, records_filename)) == 1)
        server_packet_field<Byte>(bank, 4) = 0;
}

// 00458990 records the selected path even when the file does not exist.
bool load_target_records_00458990(Byte* bank) {
    if (enter_control_profile_directory_00445ef0() != 1) return false;
    std::strcpy(reinterpret_cast<char*>(bank + 5), get_current_control_profile_path_00445ee0());
    return !::fileExists(records_filename) ||
        static_cast<int>(::ProfileManager::Load(records_profile_id, records_filename)) == 1;
}

void __fastcall release_player_target_rows_00458ae0(Byte*);
void __fastcall release_player_target_resources_00458f70(Byte*);
void release_player_targets_00458a70(Byte* bank) {
    release_player_target_resources_00458f70(bank);
    release_player_target_rows_00458ae0(bank);
}

// 00458A80 clears the whole row before 00458B20 seeds the 24 lap times.
bool allocate_target_rows_00458a80(Byte* bank) {
    for (std::int32_t index = 0; index < target_row_count(bank); ++index) {
        auto** slot = reinterpret_cast<void**>(bank + row_slots_offset + index * 4u);
        if (!static_cast<int>(::_memAlloc(slot, 0x858))) {
            release_player_target_rows_00458ae0(bank);
            return false;
        }
        std::memset(*slot, 0, 0x858);
    }
    for (std::int32_t index = 0; index < target_row_count(bank); ++index) {
        auto* row = server_packet_field<Byte*>(bank, row_slots_offset + index * 4u);
        for (unsigned component = 0; component < 24; ++component)
            server_packet_field<std::uint64_t>(row, 0x80 + component * 0x54) = 0xbff0000000000000ull;
    }
    return true;
}

#pragma pack(push, 1)
template<class Bits> struct TargetProfile {
    core::SeriesProfileValue base;
    Byte* destination;
    Bits default_bits;
    Bits parsed_bits;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(TargetProfile<Word>) == 0x2e), "");
NR_ASSERT_LAYOUT_32((sizeof(TargetProfile<std::uint64_t>) == 0x36), "");

template<class Bits>
void* make_target_profile(Byte* destination, const char* section, const char* key,
                          unsigned description, const void* table) {
    void* allocation;
    if (!static_cast<int>(::_memAlloc(&allocation, sizeof(TargetProfile<Bits>))) || !allocation)
        return nullptr;
    auto* profile = static_cast<TargetProfile<Bits>*>(allocation);
    server_construct_profile_005cf812(&profile->base, nullptr, records_profile_id, section, key,
        reinterpret_cast<const char*>(target_cell(description)), 2, 0);
    const Bits seed = server_packet_field<Bits>(destination, 0);
    profile->destination = destination;
    profile->default_bits = seed;
    profile->parsed_bits = seed;
    profile->base.table = static_cast<void**>(const_cast<void*>(table));
    return profile;
}

// 004593E0..004595FB construct keys from the Server 00733394..0073344C string-pointer span.
void write_lap_key(Byte* key, unsigned group, unsigned vehicle_class, unsigned kind,
                   const char* suffix) {
    constexpr const char* groups[] = {"_Arc", "_Sim"};
    constexpr const char* classes[] = {"_CUP", "_GNS", "_CTS", "_PTA"};
    constexpr const char* kinds[] = {"_All", "_Qual", "_Race"};
    auto* output = reinterpret_cast<char*>(key);
    const char* pieces[] = {"BestLap", groups[group], classes[vehicle_class], kinds[kind]};
    for (const auto* piece : pieces)
        while (*piece) *output++ = *piece++;
    std::strcpy(output, suffix);
}

template<class Bits>
bool bind_target_profile(Byte* record, const char* track, unsigned value_offset, unsigned key_offset,
                         unsigned description, const void* table) {
    auto* profile = make_target_profile<Bits>(record + value_offset, track,
        reinterpret_cast<const char*>(record + key_offset), description, table);
    server_packet_field<void*>(record, 0) = profile;
    return profile != nullptr;
}

// 00458BF0: register scalars, then lap-time/date pairs in increasing group/class/kind order.
// On a resource allocation failure stock keeps the partial row bank for the later reset.
bool register_target_profiles_00458bf0(Byte* bank) {
    auto& map = track_target_map();
    for (std::int32_t row_index = 0; row_index < target_row_count(bank); ++row_index) {
        const auto mode = server_packet_field<std::int32_t>(bank, 0);
        const auto* track = track_name_00595030(map[mode == -1 ? row_index : mode]);
        auto* row = server_packet_field<Byte*>(bank, row_slots_offset + row_index * 4u);
        std::memcpy(row + 0x08, "TrackLen", sizeof("TrackLen"));
        if (!bind_target_profile<Word>(row, track, 4, 8, 0x008b11a4, startup_float_methods()))
            return false;
        std::memcpy(row + 0x30, "AutoAIStrength", sizeof("AutoAIStrength"));
        if (!bind_target_profile<Word>(row + 0x28, track, 4, 8, 0x008b11a5, startup_float_methods()))
            return false;
        std::memcpy(row + 0x58, "NResults", sizeof("NResults"));
        if (!bind_target_profile<Word>(row + 0x50, track, 4, 8, 0x008b11a6, startup_integer_methods()))
            return false;
        auto* pair = row + 0x78;
        for (unsigned group = 0; group < 2; ++group) {
            for (unsigned vehicle_class = 0; vehicle_class < 4; ++vehicle_class) {
                for (unsigned kind = 0; kind < 3; ++kind, pair += 0x54) {
                    write_lap_key(pair + 0x14, group, vehicle_class, kind, "_Laptime");
                    if (!bind_target_profile<std::uint64_t>(
                            pair, track, 8, 0x14, 0x008b11a7, core::double_profile_table_006eec68))
                        return false;
                    write_lap_key(pair + 0x34, group, vehicle_class, kind, "_Date");
                    if (!bind_target_profile<Word>(
                            pair + 4, track, 0xc, 0x30, 0x008b11a8, core::long_profile_table_006eec34))
                        return false;
                }
            }
        }
    }
    return true;
}

void target_exit_guard(Byte mask) {
    auto& guard = server_packet_field<Byte>(target_cell(0x008b0b58), 0);
    const auto old = guard;
    if (!(old & mask)) guard = old | mask;
}

void __cdecl target_bank_exit_00458890() { target_exit_guard(1); }
void __cdecl target_map_exit_004588f0() { target_exit_guard(2); }
} // namespace

void __cdecl cpp_initializer_00458840() {
    auto* bank = target_cell(0x008b0c70);
    server_packet_field<Byte>(bank, 4) = 0;
    server_packet_field<Byte>(bank, 5) = 0;
    server_packet_field<std::int32_t>(bank, 0) = -2;
    std::memset(bank + row_slots_offset, 0, track_slots * sizeof(void*));
    register_exit_006c4a50(target_bank_exit_00458890);
}

void __cdecl cpp_initializer_004588b0() {
    for (auto& index : track_target_map()) index = -1;
    register_exit_006c4a50(target_map_exit_004588f0);
}

// Server 00458910, reached through the 0045AB20 profile thunk.
std::int32_t __fastcall load_track_target_bank_00458910(Byte* bank, void*, const char* name) {
    sort_target_tracks();
    server_packet_field<std::int32_t>(bank, 0) = name
        ? find_target_track_00595340(track_name_index_00594fe0(name)) : -1;
    if (!allocate_target_rows_00458a80(bank) || !register_target_profiles_00458bf0(bank) ||
        !load_target_records_00458990(bank))
        return 0;
    server_packet_field<Byte>(bank, 4) = 0;
    return 1;
}

// Server 00458970 and Main 00458970 have identical opcodes, but their callees use different state/imports.
void __fastcall reset_track_target_bank_00458970(Byte* bank) {
    if (server_packet_field<Byte>(bank, 4)) save_player_target_bank_004589f0(bank);
    release_player_targets_00458a70(bank);
    server_packet_field<Byte>(bank, 5) = 0;
}

// Server 0045AB30 passes the 008B0C70 bank in ECX.
__declspec(noinline) void __cdecl reset_profile_targets_0045ab30() {
    reset_track_target_bank_00458970(target_cell(0x008b0c70));
}
#else
#include "core/crt_startup.h"

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

namespace {
constexpr unsigned track_slots = 128;
constexpr unsigned row_slots_offset = 0x55;

#pragma pack(push, 1)
struct TargetDword {
    std::int32_t value;
};
#pragma pack(pop)

void store_target_dword(std::uint8_t* base, unsigned offset, std::int32_t value) {
    reinterpret_cast<volatile TargetDword*>(base + offset)->value = value;
}

void target_exit_guard(std::uint8_t mask) {
    auto& guard = static_cast<volatile std::uint8_t&>(
        main_zero_state_00761000[0x008b1ae8 - 0x00761000]);
    const auto old = guard;
    if (!(old & mask)) guard = old | mask;
}

void __cdecl target_bank_exit_00458890() { target_exit_guard(1); }
void __cdecl target_map_exit_004588f0() { target_exit_guard(2); }

std::int32_t target_row_count(std::uint8_t* bank) {
    return reinterpret_cast<TrackTargetBank*>(bank)->count_00459060();
}
}

void __cdecl cpp_initializer_00458840() {
    auto* bank = track_target_bank_008b1c00;
    server_packet_field<std::uint8_t>(bank, 4) = 0;
    server_packet_field<std::uint8_t>(bank, 5) = 0;
    store_target_dword(bank, 0, -2);
    for (unsigned slot = 0; slot < track_slots; ++slot)
        store_target_dword(bank, row_slots_offset + slot * sizeof(std::int32_t), 0);
    register_exit_006c4f40(target_bank_exit_00458890);
}

void __cdecl cpp_initializer_004588b0() {
    for (unsigned slot = 0; slot < track_slots; ++slot)
        store_target_dword(track_target_map_008b1e58, slot * sizeof(std::int32_t), -1);
    register_exit_006c4f40(target_map_exit_004588f0);
}

// NR2003.exe 00458970..0045898B.
void __fastcall reset_player_target_bank_00458970(std::uint8_t* bank) {
    if (server_packet_field<std::uint8_t>(bank, 4)) save_player_target_bank_004589f0(bank);
    release_player_targets_00458a70(bank);
    server_packet_field<std::uint8_t>(bank, 5) = 0;
}
#endif

// NR2003.exe 00459630..00459646. Known callers consume only AL.
__declspec(noinline) std::uint8_t __fastcall player_target_class_valid_00459630(
    std::uint8_t*, void*, std::int32_t index) {
    return index >= 0 && index < 4;
}

// NR2003.exe 00459600..00459621.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) std::int32_t __fastcall player_target_class_count_00459600(std::uint8_t*) {
    // The native predicate accepts all four fixed indices and reads no state.
    return 4;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

#if defined(NR2003_SERVER_FOREGROUND)
namespace {
#endif

// NR2003.exe 00458AE0..00458B10.
void __fastcall release_player_target_rows_00458ae0(std::uint8_t* bank) {
    auto remaining = static_cast<std::uint32_t>(target_row_count(bank));
    const auto last = remaining - 1u;
    if (static_cast<std::int32_t>(last) < 0) return;
    auto* slot = reinterpret_cast<std::uint8_t* volatile*>(bank + 0x55u + last * 4u);
    do {
        auto* row = *slot;
        if (row) {
#if defined(NR2003_SERVER_FOREGROUND)
            ::_memFree(row); // Server 005CF7DC
#else
            memory_free_005cfccc(row);
#endif
            *slot = nullptr;
        }
        --slot;
    } while (--remaining);
}

// NR2003.exe 00458F70..00459059.
void __fastcall release_player_target_resources_00458f70(std::uint8_t* bank) {
    auto remaining = static_cast<std::uint32_t>(target_row_count(bank));
    const auto last = remaining - 1u;
    if (static_cast<std::int32_t>(last) < 0) return;
    auto* slot = reinterpret_cast<std::uint8_t* volatile*>(bank + 0x55u + last * 4u);
    auto release = [](std::uint8_t* row, std::uint32_t offset) {
        auto* resource = server_packet_field<std::uint8_t*>(row, offset);
        if (resource) {
            auto** table = server_packet_field<void**>(resource, 0);
            reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[0])(resource, 1);
        }
        server_packet_field<std::uint8_t*>(row, offset) = nullptr;
    };
    do {
        if (*slot) {
            std::uint32_t group = 4;
            do {
                auto classes = static_cast<std::uint32_t>(player_target_class_count_00459600(bank));
                const auto last_class = classes - 1u;
                if (static_cast<std::int32_t>(last_class) >= 0) {
                    auto* pair = *slot + 0x120u + (group + last_class) * 0xFCu;
                    do {
                        for (std::uint32_t component = 0; component < 3; ++component) {
                            release(pair, 4);
                            release(pair, 0);
                            pair -= 0x54;
                        }
                    } while (--classes);
                }
                group -= 4u;
            } while (static_cast<std::int32_t>(group) >= 0);
            auto* row = *slot;
            release(row, 0x50);
            release(row, 0x28);
            release(row, 0);
        }
        --slot;
    } while (--remaining);
}
#if defined(NR2003_SERVER_FOREGROUND)
} // namespace
#endif
}
