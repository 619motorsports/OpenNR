#include "crt_stream_state.h"

namespace nr2003::core {

// NR2003.exe 0x006D2F4A through 0x006D2FA5.
__declspec(naked) std::int32_t __cdecl crt_flush_buffer_006d2f4a(CrtStream *) {
  __asm {
        push ebx
        push esi
        mov esi, [esp + 0Ch]
        xor ebx, ebx
        push edi
        mov eax, [esi + 0Ch]
        mov ecx, eax
        and ecx, 3
        cmp cl, 2
        jne flush_reset
        test ax, 108h
        je flush_reset
        mov eax, [esi + 8]
        mov edi, [esi]
        sub edi, eax
        test edi, edi
        jle flush_reset
        push edi
        push eax
        push dword ptr [esi + 10h]
        call crt_write_descriptor_006d3dac
        add esp, 0Ch
        cmp eax, edi
        jne flush_error
        mov eax, [esi + 0Ch]
        test al, 80h
        je flush_reset
        and al, 0FDh
        mov [esi + 0Ch], eax
        jmp flush_reset
    flush_error:
        or dword ptr [esi + 0Ch], 20h
        or ebx, -1
    flush_reset:
        mov eax, [esi + 8]
        and dword ptr [esi + 4], 0
        mov [esi], eax
        pop edi
        mov eax, ebx
        pop esi
        pop ebx
        ret
  }
}

} // namespace nr2003::core
