#include "player_target_reset.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr2003::core {

// NR2003.exe 0045AB30..0045AB39.
void __cdecl reset_player_targets_0045ab30() {
    reset_player_target_bank_00458970(track_target_bank_008b1c00);
}

// NR2003.exe 00458A70..00458A7F.
void __fastcall release_player_targets_00458a70(std::uint8_t* bank) {
    release_player_target_resources_00458f70(bank);
    release_player_target_rows_00458ae0(bank);
}
}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
