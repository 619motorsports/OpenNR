#include "game_main.h"
#include "application.h"
#include "profile_series.h"
#include "series_profiles.h"
#include "crt_strings.h"
#include "../physics/track_initialization.h"

namespace nr2003::core {

using nr::physics::track_constant_006ea4b0;

GameMainState game_main_state_00894ce4{};
GameConfiguration game_configuration_0072c310{-1, -1, 1, 0x280, 0x1E0, 0x10};
std::uint8_t task_flag_00f728fc{};

extern const char game_text_0072c4f8[5] = {109, 97, 105, 110, 0};
extern const char game_text_0072c500[9] = {99, 111, 114, 101, 46, 105, 110, 105, 0};
extern const char game_text_0072c50c[13] = {45, 102, 114, 101, 101, 122, 101, 97, 110, 105, 109, 115, 0};
extern const char game_text_0072c51c[8] = {97, 112, 112, 46, 105, 110, 105, 0};
extern const char game_text_0072c524[9] = {45, 110, 111, 105, 110, 116, 114, 111, 0};
extern const char game_text_0072c530[10] = {105, 110, 116, 114, 111, 46, 98, 105, 107, 0};
extern const char game_text_0072c53c[7] = {78, 82, 50, 48, 48, 51, 0};
extern const char game_text_0072c544[7] = {78, 82, 50, 48, 48, 51, 0};
extern const char game_text_0072c54c[13] = {114, 101, 110, 100, 115, 101, 114, 118, 46, 100, 108, 108, 0};
extern const char game_text_0072c55c[8] = {97, 112, 112, 46, 105, 110, 105, 0};
extern const char game_text_0072c564[9] = {99, 111, 114, 101, 46, 105, 110, 105, 0};
extern const char game_text_0072c570[13] = {99, 111, 110, 102, 105, 103, 46, 101, 120, 101, 32, 34, 0};
extern const char game_text_0072c57e[2] = {34, 0};
extern const char game_text_0072c580[11] = {99, 111, 110, 102, 105, 103, 46, 101, 120, 101, 0};
extern const char game_text_0072c58c[5] = {109, 97, 105, 110, 0};

// NR2003.exe 0043E5A0..0043E977.
__declspec(naked) std::uint32_t __cdecl game_main_0043e5a0(std::int32_t, char**) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x8]
        SUB ESP,0x10c
        MOV [game_main_state_00894ce4],EAX
        PUSH EBP
        MOV EBP,dword ptr [ESP + 0x114]
        MOV dword ptr [game_main_state_00894ce4 + 4],EBP
        CALL seconds_past_expiration_005cfdaa
        FCOMP double ptr [track_constant_006ea4b0]
        FNSTSW AX
        AND EAX,0x4100
        JNZ game_0043e5de
        MOV EAX,0xbeeff00d
        POP EBP
        ADD ESP,0x10c
        RET
    game_0043e5de:
        PUSH 0x7c00
        PUSH offset game_text_0072c4f8
        MOV dword ptr [ESP + 0x10],0x0
        CALL test_stack_usage_begin_005cfda4
        ADD ESP,0x8
        CALL task_begin_005f8000
    game_0043e5fd:
        CALL rdtsc_005cfcfc
        TEST EAX,EAX
        JZ game_0043e5fd
        PUSH 0x0
        PUSH EAX
        CALL seed_random_005f5650
        ADD ESP,0x8
        MOV byte ptr [ESP + 0x7],0x0
        CALL libfile_begin_005cfd9e
        TEST EAX,EAX
        JZ game_0043e94d
        PUSH EBX
        PUSH ESI
        PUSH EDI
        CALL file_home_directory_005cfd1a
        PUSH EAX
        CALL file_change_directory_005cfd14
        ADD ESP,0x4
        TEST EAX,EAX
        JZ game_0043e6aa
        PUSH offset game_text_0072c500
        PUSH 0x0
        CALL load_profile_005cfd26
        ADD ESP,0x8
        CALL mode_0056e2b0
        TEST AL,AL
        JZ game_0043e66b
        CALL value_005007f0
        TEST EAX,EAX
        JNZ game_0043e666
        PUSH 0x200
        CALL set_value_005007d0
        ADD ESP,0x4
    game_0043e666:
        MOV byte ptr [ESP + 0x13],0x1
    game_0043e66b:
        CMP EBP,0x1
        JLE game_0043e69b
        XOR EAX,EAX
        TEST EBP,EBP
        JLE game_0043e69b
        MOV EDX,dword ptr [game_main_state_00894ce4]
    game_0043e67c:
        MOV ESI,dword ptr [EDX + EAX*0x4]
        MOV EDI,offset game_text_0072c50c
        MOV ECX,0xd
        XOR EBX,EBX
        repe cmpsb
        JZ game_0043e696
        INC EAX
        CMP EAX,EBP
        JL game_0043e67c
        JMP game_0043e69b
    game_0043e696:
        MOV byte ptr [ESP + 0x13],0x1
    game_0043e69b:
        PUSH offset game_text_0072c51c
        PUSH 0xa
        CALL load_profile_005cfd26
        ADD ESP,0x8
    game_0043e6aa:
        MOV EAX,[game_configuration_0072c310]
        TEST EAX,EAX
        JL game_0043e8ac
        CALL desktop_depth_005d3390
        CMP dword ptr [game_configuration_0072c310 + 4],EAX
        JNZ game_0043e8ac
        XOR BL,BL
        CMP EBP,0x1
        JLE game_0043e6ea
        MOV ECX,dword ptr [game_main_state_00894ce4]
        MOV EDI,offset game_text_0072c524
        XOR EDX,EDX
        MOV ESI,dword ptr [ECX + 0x4]
        MOV ECX,0x9
        repe cmpsb
        JNZ game_0043e6ea
        MOV BL,0x1
    game_0043e6ea:
        CALL mode_0056e2b0
        TEST AL,AL
        JNZ game_0043e6fc
        CALL value_00443070
        TEST AL,AL
        JNZ game_0043e6fe
    game_0043e6fc:
        MOV BL,0x1
    game_0043e6fe:
        MOV EAX,[game_configuration_0072c310 + 16]
        MOV ECX,dword ptr [game_configuration_0072c310 + 12]
        PUSH EAX
        PUSH ECX
        MOV ECX,dword ptr [game_configuration_0072c310 + 8]
        MOV EDX,dword ptr [game_main_state_00894ce4 + 68]
        MOV EAX,[game_main_state_00894ce4 + 64]
        PUSH EDX
        TEST ECX,ECX
        SETNZ CL
        NEG BL
        SBB EBX,EBX
        PUSH EAX
        NOT EBX
        AND EBX,offset game_text_0072c530
        PUSH ECX
        PUSH EBX
        CALL product_name_005cfd98
        PUSH EAX
        CALL product_version_005cfd92
        PUSH EAX
        CALL confidentiality_message_005cfd8c
        PUSH EAX
        CALL begin_window_004e8450
        PUSH 0x1
        CALL begin_005d03f0
        ADD ESP,0x28
        CALL begin_00556d40
        TEST EAX,EAX
        JZ game_0043e871
        CALL begin_0057dd30
        TEST EAX,EAX
        JZ game_0043e86c
        CALL value_0055d540
        TEST AL,AL
        JZ game_0043e782
        PUSH offset game_text_0072c53c
        CALL begin_005c8730
        ADD ESP,0x4
    game_0043e782:
        CALL file_home_directory_005cfd1a
        PUSH EAX
        PUSH offset game_text_0072c544
        CALL begin_0061cd40
        CALL begin_0041c0e0
        CALL begin_00415220
        CALL begin_00581710
        CALL begin_004697f0
        MOV EDX,dword ptr [game_main_state_00894ce4 + 60]
        PUSH 0x65
        TEST EDX,EDX
        PUSH 0x67
        PUSH 0x66
        SETNZ DL
        PUSH EDX
        CALL begin_0060e2b0
        MOV AL,[game_main_state_00894ce4 + 72]
        MOV ECX,0x3f
        MOV byte ptr [ESP + 0x30],AL
        XOR EAX,EAX
        LEA EDI,[ESP + 0x31]
        PUSH 0x100
        rep stosd
        stosw
        LEA ECX,[ESP + 0x34]
        PUSH ECX
        stosb
        CALL renderer_filename_004415e0
        LEA EDX,[ESP + 0x38]
        PUSH EDX
        CALL bind_renderer_005d3180
        ADD ESP,0x24
        TEST EAX,EAX
        JZ game_0043e846
        LEA EAX,[ESP + 0x18]
        PUSH offset game_text_0072c54c
        PUSH EAX
        CALL compare_strings_006c6530
        ADD ESP,0x8
        MOV BL,0x1
        TEST EAX,EAX
        JZ game_0043e812
        MOV BL,byte ptr [ESP + 0x13]
    game_0043e812:
        CALL value_00443090
        TEST AL,AL
        JZ game_0043e81f
        TEST BL,BL
        JZ game_0043e826
    game_0043e81f:
        MOV byte ptr [task_flag_00f728fc],0x1
    game_0043e826:
        PUSH 0x0
        PUSH 0x24
        PUSH offset task_callback_00546f80
        PUSH offset task_callback_0055cef0
        PUSH offset task_callback_0057e070
        CALL task_start_005f8560
        ADD ESP,0x14
        CALL unbind_renderer_005d3440
    game_0043e846:
        CALL end_0060e3f0
        CALL end_004699b0
        CALL end_004152e0
        CALL end_0041c100
        CALL end_005c8770
        CALL end_0057dd40
        MOV dword ptr [ESP + 0x14],0x1
    game_0043e86c:
        CALL end_00556d90
    game_0043e871:
        CALL end_005d0410
        CALL file_home_directory_005cfd1a
        PUSH EAX
        CALL file_change_directory_005cfd14
        ADD ESP,0x4
        TEST EAX,EAX
        JZ game_0043e945
        PUSH offset game_text_0072c55c
        PUSH 0xa
        CALL save_profile_005cfd44
        PUSH offset game_text_0072c564
        PUSH 0x0
        CALL save_profile_005cfd44
        ADD ESP,0x10
        JMP game_0043e945
    game_0043e8ac:
        CMP dword ptr [game_main_state_00894ce4 + 4],0x1
        JL game_0043e945
        XOR EAX,EAX
    game_0043e8bb:
        MOV CL,byte ptr [game_text_0072c570 + EAX]
        MOV byte ptr [ESP + EAX*0x1 + 0x18],CL
        INC EAX
        TEST CL,CL
        JNZ game_0043e8bb
        MOV ECX,dword ptr [game_main_state_00894ce4]
        PUSH 0x5c
        MOV EDX,dword ptr [ECX]
        PUSH EDX
        CALL find_last_character_006c5b20
        ADD ESP,0x8
        OR ECX,0xffffffff
        TEST EAX,EAX
        LEA EDX,[ESP + 0x18]
        JZ game_0043e8ed
        LEA EDI,[EAX + 0x1]
        JMP game_0043e8f4
    game_0043e8ed:
        MOV EAX,[game_main_state_00894ce4]
        MOV EDI,dword ptr [EAX]
    game_0043e8f4:
        XOR EAX,EAX
        repne scasb
        NOT ECX
        SUB EDI,ECX
        PUSH EAX
        MOV ESI,EDI
        MOV EBX,ECX
        MOV EDI,EDX
        OR ECX,0xffffffff
        repne scasb
        MOV ECX,EBX
        DEC EDI
        SHR ECX,0x2
        rep movsd
        MOV ECX,EBX
        LEA EDX,[ESP + 0x1c]
        AND ECX,0x3
        PUSH EDX
        rep movsb
        LEA EDI,[ESP + 0x20]
        OR ECX,0xffffffff
        repne scasb
        MOV CX,word ptr [game_text_0072c57e]
        PUSH offset game_text_0072c580
        MOV word ptr [EDI - 0x1],CX
        CALL request_launch_005f5120
        ADD ESP,0xc
        MOV dword ptr [ESP + 0x14],0x1
    game_0043e945:
        CALL libfile_end_005cfd86
        POP EDI
        POP ESI
        POP EBX
    game_0043e94d:
        CALL task_end_005f84f0
        PUSH 0x7c00
        PUSH offset game_text_0072c58c
        CALL test_stack_usage_end_005cfd80
        MOV ECX,dword ptr [ESP + 0x10]
        ADD ESP,0x8
        XOR EAX,EAX
        CMP ECX,0x1
        SETNZ AL
        POP EBP
        ADD ESP,0x10c
        RET
    }
}

}
