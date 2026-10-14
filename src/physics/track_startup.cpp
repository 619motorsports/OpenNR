#include "track_startup.h"

namespace nr::physics {
using nr2003::core::set_failed_load_callback_005cff24;

// NR2003.exe 0x00573010, complete original body.
__declspec(naked) std::uint32_t __cdecl start_track_00573010(const char*, const void*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x8]
        PUSH EDI
        PUSH ESI
        CALL load_track_paths_0050c8d0
        ADD ESP,0x4
        TEST EAX,EAX
        JZ L005730d2
        CALL initialize_track_materials_00579cd0
        CALL load_track_graphics_profile_00573af0
        MOV EDI,dword ptr [ESP + 0x10]
        PUSH EDI
        CALL populate_track_surface_samples_005105c0
        PUSH offset track_failed_load_00572fd0
        MOV dword ptr [track_load_name_00c721d4],ESI
        CALL set_failed_load_callback_005cff24
        PUSH ESI
        CALL change_track_directory_00572760
        ADD ESP,0xc
        TEST EAX,EAX
        JZ L005730c3
        PUSH EDI
        CALL initialize_track_sections_00598820
        ADD ESP,0x4
        TEST EAX,EAX
        JZ L005730c3
        CALL initialize_track_environment_00593150
        TEST EAX,EAX
        JZ L005730b9
        CALL initialize_track_models_00525510
        CALL initialize_track_objects_00453080
        CALL initialize_track_camera_00567d10
        TEST EAX,EAX
        JZ L005730b4
        CALL initialize_track_view_0043e9b0
        TEST EAX,EAX
        JZ L005730af
        PUSH EDI
        PUSH ESI
        CALL load_track_scene_005730e0
        ADD ESP,0x8
        TEST EAX,EAX
        JZ L005730aa
        PUSH 0x0
        CALL set_failed_load_callback_005cff24
        ADD ESP,0x4
        MOV EAX,0x1
        POP EDI
        POP ESI
        RET
    L005730aa:
        CALL release_track_view_0043e9d0
    L005730af:
        CALL release_track_camera_00567e00
    L005730b4:
        CALL release_track_models_00525870
    L005730b9:
        PUSH 0x0
        CALL release_track_sections_00598560
        ADD ESP,0x4
    L005730c3:
        PUSH 0x0
        CALL set_failed_load_callback_005cff24
        ADD ESP,0x4
        CALL release_track_paths_0050d050
    L005730d2:
        POP EDI
        XOR EAX,EAX
        POP ESI
        RET
    }
}

}
