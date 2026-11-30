#include "player_target_reset.h"
#include "core/profile_series.h"
#include "core/game_main.h"

#include <intrin.h>

namespace nr2003::core {

// NR2003.exe .data: one pointer at 00734384 to the writable seed at 00734374.
static char player_records_filename_seed_00734374[] = "playrecs.ini";
const char* volatile player_records_filename_00734384[1] = {player_records_filename_seed_00734374};

// NR2003.exe 004589F0..00458A4E.
std::uint32_t __fastcall save_player_target_bank_004589f0(std::uint8_t* bank) {
    const auto step = (__readeflags() & 0x400u) ? std::uintptr_t(-1) : std::uintptr_t(1);
    auto cursor = reinterpret_cast<std::uintptr_t>(bank) + 5u;
    std::uint32_t remaining = 0xFFFFFFFFu;
    do {
        const auto value = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
        cursor += step;
        --remaining;
        if (value == 0) break;
    } while (remaining);
    if (remaining == 0xFFFFFFFEu) return 0;
    if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) != 1) return 0;
    if (file_change_directory_005cfd14(reinterpret_cast<const char*>(bank + 5)) != 1) return 0;
    const auto result = save_profile_005cfd44(0x1E, player_records_filename_00734384[0]);
    if (result != 1) return 0;
    *reinterpret_cast<volatile std::uint8_t*>(bank + 4) = 0;
    return 1;
}
}
