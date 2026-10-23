#include "session_result_native_startup.h"
#include "interface_startup.h"
#include "network/session_result_native_construction.h"
#include "network/session_results_table.h"
#include "network/recording_playback_reset.h"
namespace nr2003::core {
// Main 00414E30.
__declspec(naked) void __cdecl begin_default_results_00414e30() {
    __asm {
        jmp initialize_default_results_00414e40
    }
}

// Main 00414E40.
__declspec(naked) void __cdecl initialize_default_results_00414e40() {
    __asm {
        push	0200h
        push	030h
        push	offset startup_model_0076f620 + 028676h
        push	offset startup_model_0076f620 + 028376h
        push	offset startup_model_0076f620 + 010376h
        mov	ecx, offset startup_model_0076f620 + 010332h
        mov	byte ptr [startup_model_0076f620 + 01286h], 00h
        mov	dword ptr [startup_model_0076f620], offset network::session_result_base_table_006ecc20
        call network::RecordedGridView::initialize_005433c0
        mov	dword ptr [startup_model_0076f620], offset network::session_result_default_table_006ecbc0
        ret
    }
}

}
