#include "wave_factory.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) void* __cdecl create_wave_004ed370(PapyFile*, float, std::int32_t, std::int32_t) {
    __asm {
        sub esp, 010h
        mov eax, dword ptr [esp + 020h]
        mov edx, dword ptr [esp + 014h]
        push ebx
        push esi
        push edi
        lea ecx, [esp + 014h]
        push eax
        xor ebx, ebx
        push ecx
        push edx
        xor edi, edi
        mov dword ptr [esp + 020h], ebx
        call read_wave_file_004edc80
        add esp, 0ch
        test al, al
        je wave_4ed64f
        lea eax, [esp + 020h]
        lea ecx, [esp + 0ch]
        push eax
        lea edx, [esp + 014h]
        push ecx
        lea eax, [esp + 020h]
        push edx
        lea ecx, [esp + 038h]
        push eax
        lea edx, [esp + 024h]
        push ecx
        push edx
        mov dword ptr [esp + 044h], ebx
        mov dword ptr [esp + 030h], ebx
        mov dword ptr [esp + 028h], ebx
        mov dword ptr [esp + 024h], ebx
        mov dword ptr [esp + 038h], ebx
        call decode_wave_input_004edda0
        add esp, 018h
        test al, al
        je wave_4ed588
        cmp word ptr [esp + 018h], 01h
        jne wave_4ed633
        mov eax, dword ptr [esp + 010h]
        // CMP AX, 1 uses the original accumulator encoding.
        _emit 066h
        _emit 03dh
        _emit 001h
        _emit 000h
        jne wave_4ed52f
        mov eax, dword ptr [esp + 0ch]
        cmp eax, 05622h
        ja wave_4ed633
        je wave_4ed4aa
        cmp eax, 01588h
        je wave_4ed465
        cmp eax, 02b11h
        jne wave_4ed633
        cmp word ptr [esp + 020h], 08h
        jne wave_4ed633
        push 02eh
        call allocate_wave_voice_004f2190
        mov esi, eax
        add esp, 04h
        cmp esi, ebx
        je wave_4ed528
        mov eax, dword ptr [esp + 028h]
        lea edx, [esp + 02ch]
        push eax
        push ecx
        mov ecx, esp
        push edx
        call copy_wave_buffer_004ee120
        mov eax, dword ptr [esp + 02ch]
        mov ecx, esi
        push eax
        call initialize_wave_voice_004f20b0
        mov edi, eax
        jmp wave_4ed633
    wave_4ed465:
        cmp word ptr [esp + 020h], 08h
        jne wave_4ed633
        push 02eh
        call allocate_wave_voice_004f1da0
        mov esi, eax
        add esp, 04h
        cmp esi, ebx
        je wave_4ed528
        mov ecx, dword ptr [esp + 028h]
        lea edx, [esp + 02ch]
        push ecx
        push ecx
        mov ecx, esp
        push edx
        call copy_wave_buffer_004ee120
        mov eax, dword ptr [esp + 02ch]
        mov ecx, esi
        push eax
        call initialize_wave_voice_004f1cc0
        mov edi, eax
        jmp wave_4ed633
    wave_4ed4aa:
        mov eax, dword ptr [esp + 020h]
        // CMP AX, 8 uses the original accumulator encoding.
        _emit 066h
        _emit 03dh
        _emit 008h
        _emit 000h
        jne wave_4ed4e9
        push 02eh
        call allocate_wave_voice_004f1a60
        mov esi, eax
        add esp, 04h
        cmp esi, ebx
        je wave_4ed528
        mov ecx, dword ptr [esp + 028h]
        lea edx, [esp + 02ch]
        push ecx
        push ecx
        mov ecx, esp
        push edx
        call copy_wave_buffer_004ee120
        mov eax, dword ptr [esp + 02ch]
        mov ecx, esi
        push eax
        call initialize_wave_voice_004f1980
        mov edi, eax
        jmp wave_4ed633
    wave_4ed4e9:
        // CMP AX, 16 uses the original accumulator encoding.
        _emit 066h
        _emit 03dh
        _emit 010h
        _emit 000h
        jne wave_4ed633
        push 02eh
        call allocate_wave_voice_004f1710
        mov esi, eax
        add esp, 04h
        cmp esi, ebx
        je wave_4ed528
        mov ecx, dword ptr [esp + 028h]
        lea edx, [esp + 02ch]
        push ecx
        push ecx
        mov ecx, esp
        push edx
        call copy_wave_buffer_004ee120
        mov eax, dword ptr [esp + 02ch]
        mov ecx, esi
        push eax
        call initialize_wave_voice_004f1600
        mov edi, eax
        jmp wave_4ed633
    wave_4ed528:
        xor edi, edi
        jmp wave_4ed633
    wave_4ed52f:
        // CMP AX, 2 uses the original accumulator encoding.
        _emit 066h
        _emit 03dh
        _emit 002h
        _emit 000h
        jne wave_4ed633
        cmp dword ptr [esp + 0ch], 05622h
        jne wave_4ed633
        cmp word ptr [esp + 020h], 010h
        jne wave_4ed633
        push 02eh
        call allocate_wave_voice_004f1370
        mov esi, eax
        add esp, 04h
        cmp esi, ebx
        je wave_4ed528
        mov ecx, dword ptr [esp + 028h]
        lea edx, [esp + 02ch]
        push ecx
        push ecx
        mov ecx, esp
        push edx
        call copy_wave_buffer_004ee120
        mov eax, dword ptr [esp + 02ch]
        mov ecx, esi
        push eax
        call initialize_wave_voice_004f1260
        mov edi, eax
        jmp wave_4ed633
    wave_4ed588:
        push 02edh
        call allocate_compressed_state_004f0d80
        add esp, 04h
        cmp eax, ebx
        je wave_4ed633
        mov ecx, eax
        call initialize_compressed_state_004f0d60
        mov esi, eax
        cmp esi, ebx
        je wave_4ed633
        lea ecx, [esp + 0ch]
        lea edx, [esp + 010h]
        push ecx
        push edx
        lea eax, [esp + 01ch]
        push esi
        push eax
        call read_compressed_wave_004edd70
        add esp, 010h
        test al, al
        je wave_4ed606
        cmp word ptr [esp + 010h], 01h
        jne wave_4ed606
        cmp dword ptr [esp + 0ch], 05622h
        jne wave_4ed606
        push 02eh
        call allocate_wave_voice_004f10e0
        add esp, 04h
        cmp eax, ebx
        je wave_4ed674
        mov ecx, dword ptr [esp + 028h]
        mov edx, dword ptr [esp + 024h]
        push esi
        push ecx
        push edx
        mov ecx, eax
        call initialize_compressed_voice_004f0fa0
        mov edi, eax
        cmp edi, ebx
        jne wave_4ed633
    wave_4ed606:
        mov ecx, esi
        call close_compressed_wave_004f0ef0
        mov eax, dword ptr [esi]
        cmp eax, ebx
        je wave_4ed623
        mov ecx, dword ptr [eax]
        dec ecx
        mov dword ptr [eax], ecx
        jne wave_4ed623
        push eax
        call mem_free_005cfccc
        add esp, 04h
    wave_4ed623:
        push 02edh
        push esi
        mov dword ptr [esi], ebx
        call free_compressed_state_004f0da0
        add esp, 08h
    wave_4ed633:
        mov eax, dword ptr [esp + 02ch]
        cmp eax, ebx
        je wave_4ed64f
        mov edx, dword ptr [eax]
        dec edx
        mov dword ptr [eax], edx
        mov ecx, dword ptr [eax]
        cmp ecx, ebx
        jne wave_4ed64f
        push eax
        call mem_free_005cfccc
        add esp, 04h
    wave_4ed64f:
        mov eax, dword ptr [esp + 014h]
        cmp eax, ebx
        je wave_4ed66b
        mov edx, dword ptr [eax]
        dec edx
        mov dword ptr [eax], edx
        mov ecx, dword ptr [eax]
        cmp ecx, ebx
        jne wave_4ed66b
        push eax
        call mem_free_005cfccc
        add esp, 04h
    wave_4ed66b:
        mov eax, edi
        pop edi
        pop esi
        pop ebx
        add esp, 010h
        ret
    wave_4ed674:
        xor edi, edi
        jmp wave_4ed606
    }
}

__declspec(naked) bool __cdecl read_compressed_wave_004edd70(const WaveBuffer*, CompressedWaveState*,
    std::uint16_t*, std::uint32_t*) {
    __asm {
        mov eax, dword ptr [esp + 010h]
        mov ecx, dword ptr [esp + 0ch]
        mov edx, dword ptr [esp + 04h]
        push eax
        push ecx
        push ecx
        mov ecx, esp
        push edx
        call copy_wave_buffer_004ee190
        mov ecx, dword ptr [esp + 014h]
        call decode_compressed_wave_004f0dc0
        test al, al
        sete al
        ret
    }
}

}

