#include "game_server_model_activation.h"
#include "task_thread.h"
#include "series_flag.h"
#include <intrin.h>

namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void copy_profile_prefix(void* output,void* source) {
    // Both three-word copy packets survive through the second copy call.
    __asm {
        mov ebx,output
        push 43h
        mov edi,ebx
        mov ecx,39h
        xor eax,eax
        rep stosd
        stosw
        mov esi,source
        mov edi,ebx
        mov ecx,9
        rep movsd
        mov esi,source
        lea eax,[esi+24h]
        lea ecx,[ebx+24h]
        push eax
        push ecx
        call copy_n_006c4b00
        mov esi,source
        mov edx,[esi+68h]
        mov eax,[esi+6ch]
        mov [ebx+68h],edx
        lea ecx,[esi+70h]
        lea edx,[ebx+70h]
        push 1fh
        push ecx
        push edx
        mov [ebx+6ch],eax
        call copy_n_006c4b00
        add esp,18h
    }
}
void finish_profile(void* output,void* source) {
    const auto word9c=field(source,0x9c),word90=field(source,0x90),word94=field(source,0x94);
    field(output,0xb0)=word9c;
    const auto word98=field(source,0x98);
    field(output,0xb4)=word90;
    const auto shorta2=field<std::uint16_t>(source,0xa2);
    field(output,0xb8)=word94;
    const auto shorta0=field<std::uint16_t>(source,0xa0);
    field(output,0xbc)=word98;
    const auto byteac=field<std::uint8_t>(source,0xac);
    field<std::uint16_t>(output,0xc0)=shorta2;
    const auto bytead=field<std::uint8_t>(source,0xad);
    field<std::uint16_t>(output,0xc2)=shorta0;
    field<std::uint8_t>(output,0xe4)=byteac;
    field<std::uint8_t>(output,0xe5)=bytead;
}
}

// Main 00411A50..00411B25, 214 bytes. Capture both real public pointers before any output store.
__declspec(noinline) void __cdecl build_server_model_profile_00411a50(void*,void*) {
    auto* homes=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* output=reinterpret_cast<void*>(homes[0]);
    auto* source=reinterpret_cast<void*>(homes[1]);
    copy_profile_prefix(output,source);
    // Keep the series-copy count pending through its getter and all three words through the scalar tail.
    __asm {
        push 1fh
        push -1
        call series_directory_0056c0c0
        add esp,4
        push eax
        mov ecx,output
        add ecx,90h
        push ecx
        call copy_n_006c4b00
        push source
        push output
        call finish_profile
        add esp,14h
    }
}
}
