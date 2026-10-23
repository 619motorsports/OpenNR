#include "track_path_file.h"

namespace nr::physics {
using namespace nr2003::core;
using nr2003::menus::mem_allocate_005cfce4;

// Main 0050C630..0050C82E; temp allocation publishes the original filename word.
__declspec(naked) void* __cdecl load_track_path_file_0050c630(const char*, std::int32_t) {
    __asm {
        sub esp, 0x10
        mov eax, dword ptr [track_frame_row_00b8faa0]
        push esi
        lea edx, [esp + 0x4]
        mov dword ptr [esp + 0x4], 0x0
        lea ecx, [8*eax]
        sub ecx, eax
        lea eax, [4*ecx + 0x40]
        push eax
        push edx
        call mem_allocate_005cfce4
        add esp, 0x8
        test eax, eax
        je path_0050c7c8
        mov eax, dword ptr [esp + 0x18]
        lea ecx, [esp + 0x8]
        push eax
        push ecx
        call file_open_read_005cfd0e
        add esp, 0x8
        test eax, eax
        je path_0050c7cf
        mov eax, dword ptr [esp + 0x8]
        lea edx, [esp + 0xc]
        push edx
        push eax
        mov dword ptr [esp + 0x14], 0x0
        call file_read_int32_005cfd5c
        add esp, 0x8
        test eax, eax
        je path_0050c7ae
        cmp dword ptr [esp + 0xc], 0x10003
        jne path_0050c7ae
        mov edx, dword ptr [esp + 0x8]
        lea ecx, [esp + 0x10]
        push ecx
        push edx
        mov dword ptr [esp + 0x18], 0x0
        call file_read_int32_005cfd5c
        add esp, 0x8
        test eax, eax
        je path_0050c7ae
        mov eax, dword ptr [track_frame_row_00b8faa0]
        mov ecx, dword ptr [esp + 0x10]
        cmp ecx, eax
        jne path_0050c7ae
        lea eax, [eax + 2*eax]
        lea ecx, [esp + 0x18]
        shl eax, 0x3
        push eax
        push ecx
        call memory_allocate_temp_005cfeee
        add esp, 0x8
        test eax, eax
        je path_0050c7ae
        mov eax, dword ptr [track_frame_row_00b8faa0]
        mov ecx, dword ptr [esp + 0x8]
        lea edx, [eax + 2*eax]
        mov eax, dword ptr [esp + 0x18]
        shl edx, 0x3
        push edx
        push eax
        push ecx
        call file_read_exact_005cfdb6
        add esp, 0xc
        test eax, eax
        je path_0050c7a1
        mov eax, dword ptr [track_frame_row_00b8faa0]
        xor edx, edx
        test eax, eax
        jle path_0050c773
        xor ecx, ecx
        xor eax, eax
        push edi
    path_0050c732:
        mov esi, dword ptr [esp + 0x1c]
        mov edi, dword ptr [esp + 0x8]
        inc edx
        add ecx, 0x1c
        mov esi, dword ptr [eax + esi]
        add eax, 0x18
        mov dword ptr [ecx + edi - 0x14], esi
        mov esi, dword ptr [esp + 0x1c]
        mov edi, dword ptr [esp + 0x8]
        mov esi, dword ptr [eax + esi - 0x14]
        mov dword ptr [ecx + edi - 0x10], esi
        mov esi, dword ptr [esp + 0x1c]
        mov edi, dword ptr [esp + 0x8]
        mov esi, dword ptr [eax + esi - 0x10]
        mov dword ptr [ecx + edi - 0x8], esi
        mov esi, dword ptr [track_frame_row_00b8faa0]
        cmp edx, esi
        jl path_0050c732
        pop edi
    path_0050c773:
        mov edx, dword ptr [esp + 0x1c]
        mov ecx, dword ptr [esp + 0x4]
        push edx
        call TrackPathGeometry::derive_0050bfe0
        mov eax, dword ptr [esp + 0x18]
        push eax
        call memory_free_temp_005cfee8
        mov ecx, dword ptr [esp + 0xc]
        push ecx
        call file_close_005cfd08
        mov eax, dword ptr [esp + 0xc]
        add esp, 0x8
        pop esi
        add esp, 0x10
        ret
    path_0050c7a1:
        mov edx, dword ptr [esp + 0x18]
        push edx
        call memory_free_temp_005cfee8
        add esp, 0x4
    path_0050c7ae:
        mov eax, dword ptr [esp + 0x8]
        push eax
        call file_close_005cfd08
        add esp, 0x4
    path_0050c7bb:
        mov edx, dword ptr [esp + 0x4]
        push edx
        call memory_free_005cfccc
        add esp, 0x4
    path_0050c7c8:
        xor eax, eax
        pop esi
        add esp, 0x10
        ret
    path_0050c7cf:
        mov esi, dword ptr [esp + 0x1c]
        cmp dword ptr [4*esi + track_path_options_0071e7f4], 0x2
        je path_0050c7bb
        mov al, byte ptr [track_path_loaded_00b8fa7c]
        test al, al
        je path_0050c80f
        mov ecx, dword ptr [track_notify_rows_00749378]
        mov eax, dword ptr [esp + 0x4]
        mov edx, dword ptr [ecx]
        push edx
        push eax
        call copy_track_path_rows_0050c830
        mov ecx, dword ptr [esp + 0xc]
        add esp, 0x8
        push esi
        call TrackPathGeometry::derive_0050bfe0
        mov eax, dword ptr [esp + 0x4]
        pop esi
        add esp, 0x10
        ret
    path_0050c80f:
        mov ecx, dword ptr [esp + 0x4]
        push ecx
        call seed_track_path_rows_0050c870
        mov ecx, dword ptr [esp + 0x8]
        add esp, 0x4
        push esi
        call TrackPathGeometry::derive_0050bfe0
        mov eax, dword ptr [esp + 0x4]
        pop esi
        add esp, 0x10
        ret
    }
}
// Main 0050C830..0050C868; copy seven words forward, including overlapping rows.
void __cdecl copy_track_path_rows_0050c830(void* output, const void* source) {
    auto* dst = static_cast<volatile std::uint32_t*>(output) + 2;
    auto* src = static_cast<const volatile std::uint32_t*>(source) + 2;
    auto& count = *reinterpret_cast<volatile std::int32_t*>(track_frame_row_00b8faa0);
    for (std::int32_t row = 0; row < count; ++row) {
        for (unsigned word = 0; word < 7; ++word) dst[word] = src[word];
        dst += 7;
        src += 7;
    }
}

// Main 0050C870..0050C8A7.
void __cdecl seed_track_path_rows_0050c870(void* output) {
    auto* dst = static_cast<volatile std::uint32_t*>(output);
    auto& count = *reinterpret_cast<volatile std::int32_t*>(track_frame_row_00b8faa0);
    for (std::int32_t row = 0; row < count; ++row) {
        dst[2] = 0x41200000;
        dst[3] = 0;
        dst[5] = 0;
        dst += 7;
    }
}

// Main 0050C8B0..0050C8C1.
__declspec(naked) void __cdecl delete_track_path_0050c8b0(void*) {
    __asm {
        mov eax, [esp+4]
        test eax, eax
        jz done
        mov [esp+4], eax
        jmp memory_free_005cfccc
    done:
        ret
    }
}
}
