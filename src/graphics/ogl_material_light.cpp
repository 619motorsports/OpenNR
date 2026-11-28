#include "ogl_material_light.h"
#include <Windows.h>
#include <GL/gl.h>
namespace nr::graphics {

alignas(4) std::uint8_t ogl_stored_diffuse_1017a804[16];
alignas(4) std::uint8_t ogl_stored_ambient_1017a82c[16];
alignas(4) std::uint8_t ogl_saved_light_vector_1017a8b4[16];
alignas(4) std::uint8_t ogl_saved_light_vector_1017a8f8[16];
alignas(4) std::uint8_t ogl_saved_light_vector_1017a8a0[16];
alignas(4) std::uint8_t ogl_saved_light_vector_1017a88c[16];

namespace {
void initialize_light(std::uint8_t* channels) {
    for (unsigned offset = 0; offset < 12; offset += 4) ogl_module_store(channels, offset, 0.0f);
    ogl_module_store(channels, 12, 1.0f);
}
}

// rend_ogl.dll 1004C450 -> 1004C460.
void __cdecl initialize_ogl_static_1004c450() {
    initialize_light(ogl_stored_ambient_1017a82c);
}

// rend_ogl.dll 1004C490 -> 1004C4A0.
void __cdecl initialize_ogl_static_1004c490() {
    initialize_light(ogl_stored_diffuse_1017a804);
}

// rend_ogl.dll 1004C4D0, 1004C510, 1004C550, 1004C590.
void __cdecl initialize_ogl_static_1004c4d0() { initialize_light(ogl_saved_light_vector_1017a8b4); }
void __cdecl initialize_ogl_static_1004c510() { initialize_light(ogl_saved_light_vector_1017a8f8); }
void __cdecl initialize_ogl_static_1004c550() { initialize_light(ogl_saved_light_vector_1017a8a0); }
void __cdecl initialize_ogl_static_1004c590() { initialize_light(ogl_saved_light_vector_1017a88c); }

// rend_ogl.dll 1002A8E0..1002A9BD. Preserve sampled APIs and native public packets.
__declspec(naked) std::uint32_t __fastcall apply_ogl_material_lighting_1002a8e0(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call publish_ogl_fog_color_1004c610
        push eax
        push 0b66h
        call glFogfv
        mov eax, dword ptr [esi + 014h]
        push eax
        call glCallList
        mov eax, dword ptr [ogl_capabilities_10075d60 + 019h]
        cmp eax, 01h
        jle loc_1002a924
        mov eax, dword ptr [ogl_capabilities_10075d60 + 02bh]
        test eax, eax
        je loc_1002a924
        mov ecx, dword ptr [ogl_capabilities_10075d60 + 027h]
        mov dword ptr [ogl_capabilities_10075d60 + 0ch], 00h
        push ecx
        call eax
    loc_1002a924:
        mov eax, dword ptr [esi + 08h]
        test eax, eax
        jne loc_1002a95d
        mov esi, dword ptr [esi + 0ch]
        cmp esi, 01h
        jne loc_1002a93a
        push 01e01h
        jmp loc_1002a944
    loc_1002a93a:
        cmp esi, 02h
        jne loc_1002a954
        push 02100h
    loc_1002a944:
        push 02200h
        push 02300h
        call glTexEnvi
    loc_1002a954:
        call disable_ogl_lighting_1004c7d0
        pop esi
        ret 04h
    loc_1002a95d:
        mov cl, byte ptr [ogl_lighting_inputs_10072430]
        test cl, cl
        je loc_1002a97a
        cmp eax, 01h
        jne loc_1002a973
        call apply_ogl_ambient_lighting_1004c810
        jmp loc_1002a9a5
    loc_1002a973:
        call apply_ogl_stored_lighting_1004c900
        jmp loc_1002a9a5
    loc_1002a97a:
        call disable_ogl_lighting_1004c7d0
        mov esi, dword ptr [esi + 010h]
        cmp esi, 01h
        jne loc_1002a9a0
        push 01e01h
        push 02200h
        push 02300h
        call glTexEnvi
        pop esi
        ret 04h
    loc_1002a9a0:
        cmp esi, 02h
        jne loc_1002a9ba
    loc_1002a9a5:
        push 02100h
        push 02200h
        push 02300h
        call glTexEnvi
    loc_1002a9ba:
        pop esi
        ret 04h
    }
}
// rend_ogl.dll 1004C7D0..1004C802. Preserve sampled APIs and native public packets.
__declspec(naked) std::uint32_t __cdecl disable_ogl_lighting_1004c7d0() {
    __asm {
        mov al, byte ptr [ogl_lighting_inputs_10072430 + 03ch]
        test al, al
        je loc_1004c7ed
        mov eax, dword ptr [ogl_light_registry_1017a910 + 0ch]
        cmp eax, 01h
        je loc_1004c7ed
        cmp eax, 03h
        je loc_1004c7ed
        cmp eax, 04h
        jne loc_1004c802
    loc_1004c7ed:
        push 0b50h
        call glDisable
        mov dword ptr [ogl_light_registry_1017a910 + 0ch], 02h
    loc_1004c802:
        _emit 0C3h
    }
}
// rend_ogl.dll 1004C810..1004C8F2. Preserve sampled APIs and native public packets.
__declspec(naked) std::uint32_t __cdecl apply_ogl_ambient_lighting_1004c810() {
    __asm {
        mov al, byte ptr [ogl_lighting_inputs_10072430 + 011h]
        sub esp, 020h
        test al, al
        je loc_1004c8da
        mov al, byte ptr [ogl_lighting_inputs_10072430 + 03ch]
        test al, al
        je loc_1004c841
        mov eax, dword ptr [ogl_light_registry_1017a910 + 0ch]
        cmp eax, 01h
        je loc_1004c841
        cmp eax, 02h
        je loc_1004c841
        cmp eax, 04h
        jne loc_1004c8ef
    loc_1004c841:
        push esi
        push 0b50h
        call glEnable
        mov eax, dword ptr [ogl_lighting_inputs_10072430 + 04h]
        mov ecx, dword ptr [ogl_lighting_inputs_10072430 + 08h]
        mov edx, dword ptr [ogl_lighting_inputs_10072430 + 0ch]
        mov esi, glLightfv
        mov dword ptr [esp + 014h], eax
        lea eax, [esp + 014h]
        push eax
        push 01200h
        push 04000h
        mov dword ptr [esp + 024h], ecx
        mov dword ptr [esp + 028h], edx
        mov dword ptr [esp + 02ch], 03f800000h
        mov dword ptr [esp + 010h], 00h
        mov dword ptr [esp + 014h], 00h
        mov dword ptr [esp + 018h], 00h
        mov dword ptr [esp + 01ch], 00h
        call esi
        lea ecx, [esp + 04h]
        push ecx
        push 01201h
        push 04000h
        call esi
        lea edx, [esp + 04h]
        push edx
        push 01202h
        push 04000h
        call esi
        pop esi
        mov dword ptr [ogl_light_registry_1017a910 + 0ch], 03h
        add esp, 020h
        _emit 0C3h
    loc_1004c8da:
        push 0b50h
        call glDisable
        mov dword ptr [ogl_light_registry_1017a910 + 0ch], 03h
    loc_1004c8ef:
        add esp, 020h
        _emit 0C3h
    }
}
// rend_ogl.dll 1004C900..1004C98F. Preserve sampled APIs and native public packets.
__declspec(naked) std::uint32_t __cdecl apply_ogl_stored_lighting_1004c900() {
    __asm {
        mov al, byte ptr [ogl_lighting_inputs_10072430 + 03ch]
        test al, al
        je loc_1004c91d
        mov eax, dword ptr [ogl_light_registry_1017a910 + 0ch]
        cmp eax, 01h
        je loc_1004c91d
        cmp eax, 02h
        je loc_1004c91d
        cmp eax, 03h
        jne loc_1004c98f
    loc_1004c91d:
        mov al, byte ptr [ogl_light_registry_1017a910 + 010h]
        test al, al
        jne loc_1004c980
        push esi
        mov esi, glLightfv
        push offset ogl_stored_ambient_1017a82c
        push 01200h
        push 04000h
        call esi
        push offset ogl_stored_diffuse_1017a804
        push 01201h
        push 04000h
        call esi
        push offset ogl_stored_diffuse_1017a804
        push 01202h
        push 04000h
        call esi
        mov al, byte ptr [ogl_lighting_inputs_10072430 + 011h]
        pop esi
        test al, al
        je loc_1004c985
        push 0b50h
        call glEnable
        mov dword ptr [ogl_light_registry_1017a910 + 0ch], 04h
        _emit 0C3h
    loc_1004c980:
        call apply_ogl_ambient_lighting_1004c810
    loc_1004c985:
        mov dword ptr [ogl_light_registry_1017a910 + 0ch], 04h
    loc_1004c98f:
        _emit 0C3h
    }
}
}
