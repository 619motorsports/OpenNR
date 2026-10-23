#include "rts_file_pool_startup.h"
#include "rts_runtime_file_lifecycle.h"
#include "../physics/rts_profile.h"

#pragma runtime_checks("", off)
namespace nr2003::network {
// rts.dll 10007920, 12 bytes. The clear call retains the captured receiver.
__declspec(naked) void* __fastcall rts_file_pool_construct_10007920(void*) {
    __asm {
        push esi
        mov esi, ecx
        call RtsOpenFilePool::clear_10007a00
        mov eax, esi
        pop esi
        ret
    }
}
// rts.dll 10007930, one byte. Destruction does not modify the registry.
__declspec(naked) void __fastcall rts_file_pool_destroy_10007930(void*) {
    __asm { _emit 0c3h }
}
// rts.dll 10005260, 10 bytes. This is the actual global constructor tail call.
__declspec(naked) void* __cdecl rts_construct_file_pool_10005260() {
    __asm {
        mov ecx, offset rts_file_pool_1003bd80
        jmp rts_file_pool_construct_10007920
    }
}
// rts.dll 10005270, 12 bytes. Use the actual RTS exit-registration provider.
__declspec(naked) std::int32_t __cdecl rts_register_file_pool_exit_10005270() {
    __asm {
        push offset rts_destroy_file_pool_10005280
        call nr::physics::rts_register_exit_100167b9
        pop ecx
        ret
    }
}
// rts.dll 10005280, 10 bytes. The destructor receives the same canonical owner.
__declspec(naked) void __cdecl rts_destroy_file_pool_10005280() {
    __asm {
        mov ecx, offset rts_file_pool_1003bd80
        jmp rts_file_pool_destroy_10007930
    }
}
}
namespace nr::physics {
// rts.dll 10005250, 10 bytes. This existing CRT-table symbol names the same native entry.
__declspec(naked) void __cdecl rts_initializer_10005250() {
    __asm {
        call nr2003::network::rts_construct_file_pool_10005260
        jmp nr2003::network::rts_register_file_pool_exit_10005270
    }
}
}
#pragma runtime_checks("", restore)
