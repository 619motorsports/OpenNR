#pragma once

#include <cstdint>

namespace nr2003::core {
extern std::uint8_t track_target_bank_008b1c00[];
extern const char* volatile player_records_filename_00734384[];
void __cdecl reset_player_targets_0045ab30();
void __fastcall reset_player_target_bank_00458970(std::uint8_t*);
void __fastcall release_player_targets_00458a70(std::uint8_t*);
void __fastcall release_player_target_resources_00458f70(std::uint8_t*);
void __fastcall release_player_target_rows_00458ae0(std::uint8_t*);
std::uint32_t __fastcall save_player_target_bank_004589f0(std::uint8_t*);
std::int32_t __fastcall player_target_class_count_00459600(std::uint8_t*);
std::uint8_t __fastcall player_target_class_valid_00459630(std::uint8_t*, void*, std::int32_t);
}

namespace nr2003::server {
void __cdecl reset_profile_targets_0045ab30();
}
