#include "game_server_session_engine.h"
#include "random.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 005A4670, 22 bytes. Keep the native extended return and late parameter reads.
__declspec(naked) void __cdecl session_normal_value_005a4670(std::uint32_t,std::uint32_t,std::uint32_t) {
    __asm {
        mov eax,[esp+0ch]
        push eax
        call random_normal_005f56e0
        fmul dword ptr [esp+0ch]
        add esp,4
        fadd dword ptr [esp+4]
        ret
    }
}

// Main 005A5820, 88 bytes. Capture all four words before any aliased output write.
__declspec(noinline) void* __fastcall session_xor_bytes_005a5820(void*,void*,void*,const void*,const void*,std::uint32_t) {
    auto* homes=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    volatile auto right=homes[2];
    volatile auto left=homes[1];
    volatile auto remaining=homes[3];
    volatile auto output=homes[0];
    if (static_cast<std::int32_t>(remaining)>=4) {
        auto words=remaining>>2;
        remaining=remaining-words*4u;
        do {
            const auto a=*reinterpret_cast<volatile std::uint32_t*>(left);
            const auto b=*reinterpret_cast<volatile std::uint32_t*>(right);
            left=left+4u;
            *reinterpret_cast<volatile std::uint32_t*>(output)=a^b;
            output=output+4u;
            right=right+4u;
        } while (--words);
    }
    while (remaining) {
        const auto a=*reinterpret_cast<volatile std::uint8_t*>(left);
        const auto b=*reinterpret_cast<volatile std::uint8_t*>(right);
        *reinterpret_cast<volatile std::uint8_t*>(output)=a^b;
        output=output+1u;
        right=right+1u;
        left=left+1u;
        remaining=remaining-1u;
    }
    return reinterpret_cast<void*>(output);
}
}
