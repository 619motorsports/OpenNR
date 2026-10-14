#include "startup_audio.h"

namespace nr2003::core {

using namespace nr2003::menus;
using nr2003::graphics::startup_home_005cfd1a;
using nr2003::graphics::startup_chdir_005cfd14;

__declspec(naked) std::int32_t __cdecl begin_00556d40() {
    __asm {
        CALL startup_home_005cfd1a
        PUSH EAX
        CALL startup_chdir_005cfd14
        ADD ESP, 4
        TEST EAX, EAX
        JZ failed
        CALL initialize_sound_flags_00557400
        CALL mode_0056e2b0
        TEST AL, AL
        JNZ done
        PUSH 0
        CALL begin_audio_device_004ee810
        ADD ESP, 4
        TEST AL, AL
        JZ done
        CALL load_sound_banks_00556a50
        TEST EAX, EAX
        JZ failed
        CALL begin_sound_dispatch_00453070
    done:
        MOV EAX, 1
        RET
    failed:
        XOR EAX, EAX
        RET
    }
}

__declspec(naked) void __cdecl end_00556d90() {
    __asm {
        CALL end_sound_dispatch_00453090
        CALL release_sound_banks_00556bb0
        JMP end_audio_device_004ee920
    }
}

__declspec(naked) std::int32_t __cdecl begin_0057dd30() {
    __asm {
        MOV EAX, 1
        RET
    }
}

__declspec(naked) void __cdecl end_0057dd40() {
    __asm _emit 0xc3
}

}
