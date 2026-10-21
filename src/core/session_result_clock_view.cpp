#include "session_result_clock_view.h"
#include "game_server.h"
#include "game_server_receive.h"
namespace nr2003::core {
// Main 005099E0.
__declspec(naked) void __cdecl session_seconds_005099e0() {
    __asm {
        call game_server_phase_00544e60
        mov	eax, dword ptr [game_server_session_index_00bebde9]
        fld	dword ptr [8*eax + game_server_session_00bebd38 + 06fh]
        ret
    }
}

}
