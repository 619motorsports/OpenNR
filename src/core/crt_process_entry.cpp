#include "crt_process_startup.h"
#include "crt_heap_startup.h"
#include "crt_descriptor_startup.h"
#include "application.h"
#include "network/crt_thread.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_process_entry_006c6600() {
    __asm {
            PUSH EBP
            MOV EBP,ESP
            PUSH -0x1
            PUSH offset crt_process_scope_006ffa78
            PUSH offset crt_seh_handler_006ca5d0
            MOV EAX,FS:[0x0]
            PUSH EAX
            MOV dword ptr FS:[0x0],ESP
            SUB ESP,0x58
            PUSH EBX
            PUSH ESI
            PUSH EDI
            MOV dword ptr [EBP + -0x18],ESP
            CALL dword ptr [GetVersion]
            XOR EDX,EDX
            MOV DL,AH
            MOV dword ptr [crt_os_minor_00f9f20c],EDX
            MOV ECX,EAX
            AND ECX,0xff
            MOV dword ptr [crt_os_major_00f9f208],ECX
            SHL ECX,0x8
            ADD ECX,EDX
            MOV dword ptr [crt_os_version_00f9f204],ECX
            SHR EAX,0x10
            MOV [crt_os_build_00f9f200],EAX
            PUSH 0x1
            CALL crt_initialize_heap_006d0f25
            POP ECX
            TEST EAX,EAX
            JNZ loc_006c666b
            PUSH 0x1c
            CALL crt_fatal_exit_006c672d
            POP ECX
        loc_006c666b:
            CALL initialize_thread_tls_006cfa74
            TEST EAX,EAX
            JNZ loc_006c667c
            PUSH 0x10
            CALL crt_fatal_exit_006c672d
            POP ECX
        loc_006c667c:
            XOR ESI,ESI
            MOV dword ptr [EBP + -0x4],ESI
            CALL initialize_crt_descriptors_006d0ba0
            CALL dword ptr [GetCommandLineA]
            MOV [crt_command_line_00fafcb4],EAX
            CALL crt_get_environment_006d0a6e
            MOV [crt_environment_block_00f9f1f0],EAX
            CALL crt_initialize_arguments_006d0821
            CALL crt_initialize_environment_006d0768
            CALL crt_run_initializers_006c7a92
            MOV dword ptr [EBP + -0x30],ESI
            LEA EAX,[EBP + -0x5c]
            PUSH EAX
            CALL dword ptr [GetStartupInfoA]
            CALL crt_argument_tail_006d0710
            MOV dword ptr [EBP + -0x64],EAX
            TEST byte ptr [EBP + -0x30],0x1
            JZ loc_006c66cb
            MOVZX EAX,word ptr [EBP + -0x2c]
            JMP loc_006c66ce
        loc_006c66cb:
            PUSH 0xa
            POP EAX
        loc_006c66ce:
            PUSH EAX
            PUSH dword ptr [EBP + -0x64]
            PUSH ESI
            PUSH ESI
            CALL dword ptr [GetModuleHandleA]
            PUSH EAX
            CALL win_main_005f5180
            MOV dword ptr [EBP + -0x60],EAX
            PUSH EAX
            CALL crt_normal_exit_006c7abf
            MOV EAX,dword ptr [EBP + -0x14]
            MOV ECX,dword ptr [EAX]
            MOV ECX,dword ptr [ECX]
            MOV dword ptr [EBP + -0x68],ECX
            PUSH EAX
            PUSH ECX
            CALL crt_exception_filter_006d0598
            POP ECX
            POP ECX
            RET
        loc_006c66fd:
            mov esp, dword ptr [ebp - 0x18]
            push dword ptr [ebp - 0x68]
            call crt_immediate_exit_006c7ad0
    }
}

}
