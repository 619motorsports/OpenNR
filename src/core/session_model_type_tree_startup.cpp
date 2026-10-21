#include "session_model_type_tree.h"
#include "crt_startup.h"

namespace nr2003::core {
// Main 00547D40, 69 bytes. The fixed buffer contains 192 cells, each 24 bytes.
SessionModelTypeNode* __cdecl initialize_session_model_type_pool_00547d40() {
    auto* metadata=reinterpret_cast<volatile std::uint32_t*>(session_model_type_pool_storage_00bef728);
    auto cursor=reinterpret_cast<std::uintptr_t>(session_model_type_pool_storage_00bef728)+16u;
    auto stride=24u;
    metadata[1]=cursor;metadata[2]=0x1200;metadata[3]=stride;
    const auto end=reinterpret_cast<std::uintptr_t>(session_model_type_pool_storage_00bef728)+0x1210u;
    do {
        *reinterpret_cast<volatile std::uint32_t*>(cursor)=cursor+stride;
        stride=metadata[3];
        cursor+=stride;
    } while (cursor<end);
    *reinterpret_cast<volatile std::uint32_t*>(cursor-stride)=0;
    const auto first=metadata[1];
    metadata[0]=first;
    return reinterpret_cast<SessionModelTypeNode*>(first);
}

// Main 00547D30, ten bytes; 00547D90, twelve bytes; 00547DA0, one byte.
__declspec(naked) std::int32_t __cdecl start_session_model_type_pool_00547d30() {
    __asm {
        call initialize_session_model_type_pool_00547d40
        jmp register_session_model_type_pool_exit_00547d90
    }
}
__declspec(naked) std::int32_t __cdecl register_session_model_type_pool_exit_00547d90() {
    __asm {
        push offset finish_session_model_type_pool_00547da0
        call register_exit_006c4f40
        pop ecx
        ret
    }
}
__declspec(naked) void __cdecl finish_session_model_type_pool_00547da0() {
    __asm _emit 0xc3
}

// Main 00547DB0, five bytes; 00547DC0, eleven bytes. Binding changes no registers or flags.
__declspec(naked) void __cdecl start_session_model_type_pool_binding_00547db0() {
    __asm jmp bind_session_model_type_pool_00547dc0
}
__declspec(naked) void __cdecl bind_session_model_type_pool_00547dc0() {
    __asm {
        mov dword ptr [session_model_type_pool_00bf39d4],offset session_model_type_pool_storage_00bef728
        ret
    }
}
}
