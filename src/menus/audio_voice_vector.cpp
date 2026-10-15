#include "audio_tick.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_initialization.h"
#include "../network/socket_service.h"
#include "../core/task_scheduler.h"
#include "../core/game_main.h"

namespace nr2003::menus {

using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_constant_006e9808;
using nr::physics::track_constant_006ea4b0;
using nr2003::network::task_rate_005f7c50;
using nr2003::core::task_cpu_rate_005f7fb0;
using nr2003::core::rdtsc_005cfcfc;

// Preserve native x87 precision, register results, and callback reload boundaries.
__declspec(naked) void __cdecl transform_audio_voice_vector_005f6d20(float*, const float*, const float*) {
    __asm {
        MOV EDX,dword ptr [ESP + 04h]
        MOV EAX,dword ptr [ESP + 0ch]
        MOV ECX,dword ptr [ESP + 08h]
        CMP EDX,EAX
        JNZ L005f6d79
        FLD dword ptr [ECX + 010h]
        FMUL dword ptr [EAX + 04h]
        FLD dword ptr [ECX + 0ch]
        FMUL dword ptr [EAX]
        FADDP st(1),st(0)
        FLD dword ptr [ECX + 014h]
        FMUL dword ptr [EAX + 08h]
        FADDP st(1),st(0)
        FLD dword ptr [ECX + 01ch]
        FMUL dword ptr [EAX + 04h]
        FLD dword ptr [ECX + 018h]
        FMUL dword ptr [EAX]
        FADDP st(1),st(0)
        FLD dword ptr [ECX + 020h]
        FMUL dword ptr [EAX + 08h]
        FADDP st(1),st(0)
        FLD dword ptr [ECX + 04h]
        FMUL dword ptr [EAX + 04h]
        FLD dword ptr [ECX + 08h]
        FMUL dword ptr [EAX + 08h]
        FADDP st(1),st(0)
        FLD dword ptr [ECX]
        FMUL dword ptr [EAX]
        FADDP st(1),st(0)
        FSTP dword ptr [EDX]
        FXCH
        FSTP dword ptr [EDX + 04h]
        FSTP dword ptr [EDX + 08h]
        RET
    L005f6d79:
        FLD dword ptr [ECX + 04h]
        FMUL dword ptr [EAX + 04h]
        FLD dword ptr [ECX + 08h]
        FMUL dword ptr [EAX + 08h]
        FADDP st(1),st(0)
        FLD dword ptr [ECX]
        FMUL dword ptr [EAX]
        FADDP st(1),st(0)
        FSTP dword ptr [EDX]
        FLD dword ptr [ECX + 010h]
        FMUL dword ptr [EAX + 04h]
        FLD dword ptr [ECX + 0ch]
        FMUL dword ptr [EAX]
        FADDP st(1),st(0)
        FLD dword ptr [ECX + 014h]
        FMUL dword ptr [EAX + 08h]
        FADDP st(1),st(0)
        FSTP dword ptr [EDX + 04h]
        FLD dword ptr [ECX + 01ch]
        FMUL dword ptr [EAX + 04h]
        FLD dword ptr [ECX + 018h]
        FMUL dword ptr [EAX]
        FADDP st(1),st(0)
        FLD dword ptr [ECX + 020h]
        FMUL dword ptr [EAX + 08h]
        FADDP st(1),st(0)
        FSTP dword ptr [EDX + 08h]
        RET
    }
}

}
