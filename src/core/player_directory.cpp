#include "../platform/msvc_alias.h"
#include "player_directory.h"
#include "crt_memory.h"
#include "task_thread.h"
#if defined(NR2003_SERVER_FOREGROUND)
#include "runtime/rts.h"
#else
#include "background_configuration_file.h"
#include "game_session_lifecycle.h"
#include "game_main.h"
#include "profile_series.h"
#include "series_profiles.h"
#include "crt_locale.h"
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern "C" char server_player_save_paths_0072d1a0[0x14];
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const std::uint16_t* volatile crt_ctype_0075c2c0;
extern volatile std::int32_t crt_character_width_0075c4cc;
int __cdecl crt_classify_006cb68b(int, int);
using core::copy_n_006c4b00; // Server 006C4610.
using core::crt_move_006c5390; // Server 006C4EA0.
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
#endif
namespace {
#pragma pack(push, 1)
struct DirectoryWord { volatile std::uint32_t value; };
struct DirectoryPair { volatile std::uint16_t value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(DirectoryWord) == 4 && alignof(DirectoryWord) == 1), "");

// Main 0072E1DC / Server 0072D1DC.
#pragma pack(push, 1)
struct ProfileSeparator { std::uint16_t pair; char end; };
#pragma pack(pop)
volatile ProfileSeparator profile_separator{0x202c, 0};
NR_ASSERT_LAYOUT_32((sizeof(ProfileSeparator) == 3), "");

#if defined(NR2003_SERVER_FOREGROUND)
char* player_cell(unsigned address) {
    return reinterpret_cast<char*>(server_zero_state_00760000 + (address - 0x00760000));
}

template<unsigned Mask>
bool classify_player_character(int character) {
    if (crt_character_width_0075c4cc > 1) return crt_classify_006cb68b(character, Mask) != 0;
    const auto cell = reinterpret_cast<std::uintptr_t>(crt_ctype_0075c2c0) + 2u * character;
    if constexpr (Mask == 8) return (*reinterpret_cast<const volatile std::uint8_t*>(cell) & Mask) != 0;
    return (*reinterpret_cast<const volatile std::uint16_t*>(cell) & Mask) != 0;
}
#endif

std::uint32_t scanned_bytes(const char* text) {
    std::uint32_t remaining = 0xffffffff;
    while (remaining != 0) {
        --remaining;
        if (*reinterpret_cast<const volatile char*>(text++) == 0) break;
    }
    return ~remaining;
}

void append_name(char* output, const char* name) {
    auto count = scanned_bytes(name);
    auto* tail = output + scanned_bytes(output) - 1;
    for (auto words = count >> 2; words != 0; --words) {
        reinterpret_cast<DirectoryWord*>(tail)->value =
            reinterpret_cast<const DirectoryWord*>(name)->value;
        tail += 4;
        name += 4;
    }
    for (auto bytes = count & 3; bytes != 0; --bytes) {
        *reinterpret_cast<volatile char*>(tail++) = *reinterpret_cast<const volatile char*>(name++);
    }
}
}

#if !defined(NR2003_SERVER_FOREGROUND)
alignas(4) char player_root_0072e1a0[8] = "players";
alignas(4) char player_filename_0072e1a8[12] = "player.ini\0";

// NR2003.exe 00444FC0..00445059.
std::uint32_t __cdecl save_session_player_00444fc0() {
    const auto seed = static_cast<volatile char&>(player_directory_seed_00898783);
    char directory[0x405]{};
    directory[0] = seed;
    build_player_directory_00445080(directory, sizeof(directory));
    if (directory[0] == 0) return 0;
    if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) == 0) return 0;
    if (file_change_directory_005cfd14(player_root_0072e1a0) == 0) return 0;
    if (file_change_directory_005cfd14(directory) == 0) return 0;
    return save_profile_005cfd44(20, player_filename_0072e1a8) != 0;
}

// NR2003.exe 00445080..0044509C.
void __cdecl build_player_directory_00445080(char* output, std::uint32_t capacity) {
    format_player_directory_00445a80(output, capacity, player_first_name_00897f3c, player_last_name_00897f4c);
}
#else
void __cdecl trim_player_name_00425ee0(char*, std::uint32_t);
#endif

// Main and Server 00445A80.
void __cdecl format_player_directory_00445a80(char* output, std::uint32_t capacity,
                                             const char* first_input, const char* last_input) {
    if (capacity < 40) {
        if (output != nullptr) *reinterpret_cast<volatile char*>(output) = 0;
        return;
    }
#if defined(NR2003_SERVER_FOREGROUND)
    const auto first_seed = *static_cast<volatile char*>(player_cell(0x008977fa));
    const auto last_seed = *static_cast<volatile char*>(player_cell(0x008977fb));
#else
    const auto first_seed = static_cast<volatile char&>(player_first_seed_0089878a);
    const auto last_seed = static_cast<volatile char&>(player_last_seed_0089878b);
#endif
    char names[36]{};
    auto* first = names;
    auto* last = names + 16;
    first[0] = first_seed;
    last[0] = last_seed;
    if (first_input != nullptr && scanned_bytes(first_input) != 1) {
        copy_n_006c4b00(first, first_input, 16);
        first[15] = 0;
        trim_player_name_00425ee0(first, 16);
    }
    if (last_input != nullptr && scanned_bytes(last_input) != 1) {
        copy_n_006c4b00(last, last_input, 20);
        last[19] = 0;
        trim_player_name_00425ee0(last, 20);
    }
    *reinterpret_cast<volatile char*>(output) = 0;
    append_name(output, last);
    auto* tail = output + scanned_bytes(output) - 1;
    const auto separator = profile_separator.pair;
    const auto end = profile_separator.end;
    reinterpret_cast<DirectoryPair*>(tail)->value = separator;
    *reinterpret_cast<volatile char*>(tail + 2) = end;
    append_name(output, first);
    if (scanned_bytes(output) == 1) return;
    std::uint32_t index = 0;
    do {
        const auto character = *reinterpret_cast<const volatile signed char*>(output + index);
#if defined(NR2003_SERVER_FOREGROUND)
        const bool alnum = classify_player_character<0x107>(character);
#else
        const bool alnum = is_alnum_006c4d21(character) != 0;
#endif
        if (!alnum) *reinterpret_cast<volatile char*>(output + index) = '_';
        ++index;
    } while (index < scanned_bytes(output) - 1);
}

// Main and Server 00425EE0.
void __cdecl trim_player_name_00425ee0(char* output, std::uint32_t capacity) {
#if defined(NR2003_SERVER_FOREGROUND)
    const auto is_space = classify_player_character<8>;
#else
    const auto is_space = is_space_006c4cd1;
#endif
    *reinterpret_cast<volatile char*>(reinterpret_cast<std::uintptr_t>(output) + capacity - 1) = 0;
    auto character = *reinterpret_cast<const volatile signed char*>(output);
    while (character != 0 && is_space(character)) {
        crt_move_006c5390(output, output + 1, scanned_bytes(output + 1));
        character = *reinterpret_cast<const volatile signed char*>(output);
    }
    auto length = scanned_bytes(output) - 1;
    while (length != 0 && is_space(*reinterpret_cast<const volatile signed char*>(output + length - 1))) {
        *reinterpret_cast<volatile char*>(output + --length) = 0;
    }
}

#if !defined(NR2003_SERVER_FOREGROUND)
// NR2003.exe 006C4D21..006C4D4E.
std::uint32_t __cdecl is_alnum_006c4d21(std::int32_t character) {
    if (static_cast<volatile std::int32_t&>(multibyte_width_0075d45c) > 1)
        return classify_character_006cbb7b(character, 0x107);
    auto* table = static_cast<std::uint16_t* volatile&>(ctype_table_0075d250);
    return static_cast<volatile std::uint16_t&>(table[character]) & 0x107;
}
#endif

// Main and Server 00445E50. A null input clears just the first byte.
char* __cdecl query_player_profile_name_00445e50(void* profile_name) {
#if defined(NR2003_SERVER_FOREGROUND)
    auto* const output = player_cell(0x00896fe0);
#else
    auto* const output = reinterpret_cast<char*>(main_zero_state_00761000 + (0x00897f70 - 0x00761000));
#endif
    auto* const first_byte = static_cast<volatile char*>(output);
    if (!profile_name) {
        *first_byte = 0;
        return nullptr;
    }
    const auto* const first = static_cast<const char*>(profile_name);
    format_player_directory_00445a80(output, 0x405, first, first + 0x10);
    return *first_byte ? output : nullptr;
}

// 00445ED0 and 00411960 keep the profile name in the current image.
char* __cdecl player_profile_name_00445ed0() {
#if defined(NR2003_SERVER_FOREGROUND)
    return query_player_profile_name_00445e50(player_cell(0x00896fac));
#else
    return query_player_profile_name_00445e50(player_first_name_00897f3c);
#endif
}

char* __cdecl player_profile_name_jump_00411960() {
    return player_profile_name_00445ed0();
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 00445080..0044509C: cdecl (output, capacity).
__declspec(noinline) void __cdecl build_player_directory_00445080(char* output, std::uint32_t capacity) {
    format_player_directory_00445a80(output, capacity, player_cell(0x00896fac), player_cell(0x00896fbc));
}

// Server 00444FC0..00445059: no-arg cdecl, called at 0043EAA0; returns 0 or 1.
std::uint32_t __cdecl save_session_player_00444fc0() {
    const auto seed = *static_cast<volatile char*>(player_cell(0x008977f3));
    char directory[0x405]{seed};
    build_player_directory_00445080(directory, sizeof(directory));
    if (directory[0] == 0) return 0;
    if (::fileChDir(::fileGetHomeDir()) == 0) return 0;
    if (::fileChDir(server_player_save_paths_0072d1a0) == 0) return 0;
    if (::fileChDir(directory) == 0) return 0;
    return ::ProfileManager::Save(20, server_player_save_paths_0072d1a0 + 8) != 0;
}

// Server 00574D20.
char* __cdecl local_replay_player_name_00574d20() {
    return player_profile_name_jump_00411960();
}
#endif
}
