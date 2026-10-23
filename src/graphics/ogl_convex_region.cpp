#include "ogl_convex_region.h"

#pragma runtime_checks("", off)
namespace nr::graphics {
namespace {
template<class T> volatile T& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// rend_ogl.dll 100143D0..10014439. The allocator publishes the actual size word.
__declspec(naked) std::uint32_t __fastcall create_ogl_convex_region_100143d0(void*, void*, void**) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 14h
        mov [ebp - 10h], ecx
        push 8e0h
        push offset ogl_convex_source_10070ea8
        push offset ogl_convex_name_10070eec
        push 10000h
        push 0e0h
        call allocate_ogl_renderer_10001000
        add esp, 14h
        mov [ebp - 8], eax
        cmp dword ptr [ebp - 8], 0
        je failed
        mov ecx, [ebp - 8]
        call construct_ogl_convex_region_100159e0
        mov [ebp - 14h], eax
        jmp captured
    failed:
        mov dword ptr [ebp - 14h], 0
    captured:
        mov eax, [ebp - 14h]
        mov [ebp - 4], eax
        cmp dword ptr [ebp - 4], 0
        je complete_failed
        mov ecx, [ebp + 8]
        mov edx, [ebp - 4]
        mov [ecx], edx
        mov eax, 1
        jmp complete
    complete_failed:
        xor eax, eax
    complete:
        mov esp, ebp
        pop ebp
        ret 4
    }
}

// rend_ogl.dll 100159E0..10015A22. All other allocation bytes remain untouched.
void* __fastcall construct_ogl_convex_region_100159e0(void* object) {
    field<std::uint32_t>(object, 8) = 1;
    field<void*>(object, 4) = ogl_named_resource_table_100656d8;
    field<std::uint8_t>(object, 0xc) = 0xff;
    field<std::uint8_t>(object, 0xd) = 0xff;
    field<std::uint8_t>(object, 0xe) = 0xff;
    field<std::uint8_t>(object, 0xf) = 0xff;
    field<const void*>(object, 0) = ogl_convex_table_10065f24;
    field<std::uint32_t>(object, 0x10) = 0;
    field<std::uint32_t>(object, 0xd4) = 0;
    field<std::uint32_t>(object, 0xd8) = 0;
    field<std::uint32_t>(object, 0xdc) = 0;
    field<const void*>(object, 4) = ogl_convex_reference_table_10065f18;
    return object;
}

// rend_ogl.dll 10015A30..10015A39. Retain the captured full EAX return.
__declspec(naked) std::uint32_t __fastcall set_ogl_convex_flags_10015a30(void*, void*, std::uint32_t) {
    __asm {
        mov eax, [esp + 4]
        mov [ecx + 10h], eax
        ret 4
    }
}

// rend_ogl.dll 10015A40..10015A4B. The output can overwrite its original pointer word.
__declspec(naked) const std::uint32_t* __fastcall set_ogl_convex_color_10015a40(void*, void*, const std::uint32_t*) {
    __asm {
        mov eax, [esp + 4]
        mov edx, [eax]
        mov [ecx + 0ch], edx
        ret 4
    }
}

// rend_ogl.dll 10015A50..10015A77. Each later float is read after the prior store.
__declspec(naked) void __fastcall set_ogl_convex_bounds_10015a50(void*, void*, std::uint32_t, float, float, float, float) {
    __asm {
        mov eax, [esp + 4]
        fld dword ptr [esp + 8]
        shl eax, 5
        add eax, ecx
        fstp qword ptr [eax + 14h]
        fld dword ptr [esp + 0ch]
        fstp qword ptr [eax + 1ch]
        fld dword ptr [esp + 10h]
        fstp qword ptr [eax + 24h]
        fld dword ptr [esp + 14h]
        fstp qword ptr [eax + 2ch]
        ret 14h
    }
}

// rend_ogl.dll 10015A80..10015AA0. The first store precedes the third public read.
__declspec(naked) std::uint32_t __fastcall set_ogl_convex_descriptor_10015a80(void*, void*, std::uint32_t, std::uint32_t, volatile std::uint32_t) {
    __asm {
        mov eax, [esp + 4]
        mov edx, [esp + 8]
        mov [ecx + 0d4h], eax
        mov eax, [esp + 0ch]
        mov [ecx + 0d8h], edx
        mov [ecx + 0dch], eax
        ret 0ch
    }
}

// rend_ogl.dll 10015AB0..10015AE9. Keep late flags and the native free packet.
__declspec(naked) void* __fastcall delete_ogl_convex_region_10015ab0(void*, void*, std::uint32_t) {
    __asm {
        lea eax, [ecx - 4]
        push esi
        neg eax
        sbb eax, eax
        lea esi, [ecx - 4]
        and eax, ecx
        mov dword ptr [ecx], offset ogl_convex_reference_table_10065f18
        mov ecx, eax
        mov dword ptr [esi], offset ogl_convex_table_10065f24
        call destroy_ogl_named_base_10005f60
        test byte ptr [esp + 8], 1
        je complete
        test esi, esi
        je complete
        push esi
        call ogl_mem_free_10057d08
        add esp, 4
    complete:
        mov eax, esi
        pop esi
        ret 4
    }
}
}
