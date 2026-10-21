#include "player_directory.h"
#include "game_session_lifecycle.h"
#include "game_main.h"
#include "profile_series.h"
#include "task_thread.h"
#include "series_profiles.h"
#include "crt_memory.h"
#include "crt_locale.h"

namespace nr2003::core {
namespace {
#pragma pack(push, 1)
struct DirectoryWord { volatile std::uint32_t value; };
struct DirectoryPair { volatile std::uint16_t value; };
#pragma pack(pop)
static_assert(sizeof(DirectoryWord) == 4 && alignof(DirectoryWord) == 1);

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

// NR2003.exe 00445A80..00445C03.
void __cdecl format_player_directory_00445a80(char* output, std::uint32_t capacity,
                                             const char* first_input, const char* last_input) {
    if (capacity < 40) {
        if (output != nullptr) *reinterpret_cast<volatile char*>(output) = 0;
        return;
    }
    const auto first_seed = static_cast<volatile char&>(player_first_seed_0089878a);
    const auto last_seed = static_cast<volatile char&>(player_last_seed_0089878b);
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
    const auto separator = static_cast<volatile std::uint16_t&>(player_separator_0072e1dc);
    const auto end = static_cast<volatile char&>(player_separator_end_0072e1de);
    reinterpret_cast<DirectoryPair*>(tail)->value = separator;
    *reinterpret_cast<volatile char*>(tail + 2) = end;
    append_name(output, first);
    if (scanned_bytes(output) == 1) return;
    std::uint32_t index = 0;
    do {
        const auto character = *reinterpret_cast<const volatile signed char*>(output + index);
        if (is_alnum_006c4d21(character) == 0) *reinterpret_cast<volatile char*>(output + index) = '_';
        ++index;
    } while (index < scanned_bytes(output) - 1);
}

// NR2003.exe 00425EE0..00425F4F.
void __cdecl trim_player_name_00425ee0(char* output, std::uint32_t capacity) {
    *reinterpret_cast<volatile char*>(reinterpret_cast<std::uintptr_t>(output) + capacity - 1) = 0;
    auto character = *reinterpret_cast<const volatile signed char*>(output);
    while (character != 0 && is_space_006c4cd1(character) != 0) {
        crt_move_006c5390(output, output + 1, scanned_bytes(output + 1));
        character = *reinterpret_cast<const volatile signed char*>(output);
    }
    auto length = scanned_bytes(output) - 1;
    while (length != 0 && is_space_006c4cd1(
            *reinterpret_cast<const volatile signed char*>(output + length - 1)) != 0) {
        *reinterpret_cast<volatile char*>(output + --length) = 0;
    }
}

// NR2003.exe 006C4D21..006C4D4E.
std::uint32_t __cdecl is_alnum_006c4d21(std::int32_t character) {
    if (static_cast<volatile std::int32_t&>(multibyte_width_0075d45c) > 1)
        return classify_character_006cbb7b(character, 0x107);
    auto* table = static_cast<std::uint16_t* volatile&>(ctype_table_0075d250);
    return static_cast<volatile std::uint16_t&>(table[character]) & 0x107;
}
}
