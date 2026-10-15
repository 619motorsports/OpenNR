#include "game_server_track_input.h"

__declspec(dllimport) char* __cdecl getToken(const char*, char*, char**);

namespace nr2003::core {
// NR2003.exe 005CFF54, 6 bytes. Retain the actual rts.dll import.
__declspec(naked) char* __cdecl session_input_token_005cff54(const char*, char*, char**) {
    __asm jmp getToken
}
}
