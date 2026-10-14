#include "menus/view_tables.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) void __fastcall dispose_view_resource_base_00615080(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esi + 0x3f]
        mov dword ptr [esi], offset view_resource_base_table_006fa4c0
        test ecx, ecx
        je table_006150a3
        push esi
        call registry_has_resource_00611050
        test al, al
        je table_006150a3
        mov ecx, dword ptr [esi + 0x3f]
        push esi
        call remove_registry_resource_00610f50
    table_006150a3:
        mov byte ptr [esi + 0x3e], 0x0
        pop esi
        ret
    }
}

__declspec(naked) void* __fastcall destroy_view_resource_00613950(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_view_resource_base_00615080
        test byte ptr [esp + 0x8], 0x1
        je table_0061396c
        test esi, esi
        je table_0061396c
        push esi
        call mem_free_005cfccc
        add esp, 0x4
    table_0061396c:
        mov eax, esi
        pop esi
        ret 0x4
    }
}

__declspec(naked) void* __fastcall destroy_view_resource_base_00616f30(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_view_resource_base_00615080
        test byte ptr [esp + 0x8], 0x1
        je table_00616f4c
        test esi, esi
        je table_00616f4c
        push esi
        call mem_free_005cfccc
        add esp, 0x4
    table_00616f4c:
        mov eax, esi
        pop esi
        ret 0x4
    }
}

__declspec(naked) void __fastcall invalidate_child_view_resource_00613930(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        call invalidate_view_resource_006150b0
        mov ecx, dword ptr [esi + 0x47]
        pop esi
        jmp invalidate_primary_registry_00611930
    }
}

__declspec(naked) void __fastcall set_view_resource_order_006151b0(void*, void*, std::int32_t) {
    __asm {
        push esi
        mov esi, ecx
        push edi
        mov edi, dword ptr [esp + 0xc]
        cmp edi, dword ptr [esi + 0x2e]
        je table_006151d2
        mov eax, dword ptr [esi]
        call dword ptr [eax + 0x8]
        mov ecx, dword ptr [esi + 0x3f]
        mov dword ptr [esi + 0x2e], edi
        test ecx, ecx
        je table_006151d2
        push esi
        call sort_registry_resources_006115e0
    table_006151d2:
        pop edi
        pop esi
        ret 0x4
    }
}

__declspec(naked) void __fastcall hide_view_resource_006151e0(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        mov al, byte ptr [esi + 0x18]
        test al, al
        je table_006151f3
        mov eax, dword ptr [esi]
        call dword ptr [eax + 0x8]
        mov byte ptr [esi + 0x18], 0x0
    table_006151f3:
        pop esi
        ret
    }
}

__declspec(naked) void __fastcall show_view_resource_00615200(void*, void*) {
    __asm {
        mov al, byte ptr [ecx + 0x18]
        test al, al
        jne table_00615210
        mov eax, dword ptr [ecx]
        mov byte ptr [ecx + 0x18], 0x1
        jmp dword ptr [eax + 0x8]
    table_00615210:
        ret
    }
}

__declspec(naked) void __fastcall move_view_resource_006150d0(void*, void*, std::int32_t, std::int32_t) {
    __asm {
        push ebx
        push esi
        push edi
        mov edi, dword ptr [esp + 0x10]
        mov esi, ecx
        mov ebx, dword ptr [esp + 0x14]
        mov eax, edi
        mov edx, dword ptr [esi + 0x36]
        mov ecx, dword ptr [esi + 0x8]
        sub eax, edx
        cmp eax, ecx
        jne table_006150f9
        mov edx, dword ptr [esi + 0x3a]
        mov eax, dword ptr [esi + 0xc]
        mov ecx, ebx
        sub ecx, edx
        cmp ecx, eax
        je table_00615137
    table_006150f9:
        mov edx, dword ptr [esi]
        mov ecx, esi
        call dword ptr [edx + 0x8]
        mov eax, dword ptr [esi + 0x36]
        mov edx, dword ptr [esi + 0x8]
        mov ecx, dword ptr [esi + 0x3a]
        sub edi, eax
        mov eax, dword ptr [esi + 0x10]
        sub ebx, ecx
        sub eax, edx
        mov edx, dword ptr [esi + 0xc]
        inc eax
        mov dword ptr [esi + 0x8], edi
        mov dword ptr [esi + 0xc], ebx
        lea eax, [eax + edi - 0x1]
        mov dword ptr [esi + 0x10], eax
        mov eax, dword ptr [esi + 0x14]
        sub eax, edx
        inc eax
        lea ecx, [eax + ebx - 0x1]
        mov dword ptr [esi + 0x14], ecx
        mov edx, dword ptr [esi]
        mov ecx, esi
        call dword ptr [edx + 0x8]
    table_00615137:
        pop edi
        pop esi
        pop ebx
        ret 0x8
    }
}

__declspec(naked) void __fastcall resize_view_resource_00615140(void*, void*, std::int32_t, std::int32_t) {
    __asm {
        push ebx
        push esi
        mov esi, ecx
        push edi
        mov ebx, dword ptr [esp + 0x14]
        mov eax, dword ptr [esi + 0x10]
        mov edi, dword ptr [esi + 0x8]
        sub eax, edi
        mov edi, dword ptr [esp + 0x10]
        inc eax
        cmp eax, edi
        jne table_00615167
        mov ecx, dword ptr [esi + 0x14]
        mov eax, dword ptr [esi + 0xc]
        sub ecx, eax
        inc ecx
        cmp ecx, ebx
        je table_0061519b
    table_00615167:
        mov edx, dword ptr [esi]
        mov ecx, esi
        call dword ptr [edx + 0x8]
        test edi, edi
        jle table_00615177
        lea eax, [edi - 0x1]
        jmp table_00615179
    table_00615177:
        xor eax, eax
    table_00615179:
        mov ecx, dword ptr [esi + 0x8]
        add ecx, eax
        test ebx, ebx
        mov dword ptr [esi + 0x10], ecx
        jle table_0061518a
        lea eax, [ebx - 0x1]
        jmp table_0061518c
    table_0061518a:
        xor eax, eax
    table_0061518c:
        mov edx, dword ptr [esi + 0xc]
        mov ecx, esi
        add edx, eax
        mov eax, dword ptr [esi]
        mov dword ptr [esi + 0x14], edx
        call dword ptr [eax + 0x8]
    table_0061519b:
        pop edi
        pop esi
        pop ebx
        ret 0x8
    }
}

__declspec(naked) void __fastcall attach_view_resource_registry_00615220(void*, void*, ViewRegistry*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov dword ptr [ecx + 0x3f], eax
        ret 0x4
    }
}

__declspec(naked) void __fastcall draw_child_view_resource_00613880(void*, void*, std::int32_t, std::int32_t) {
    __asm {
        mov ecx, dword ptr [ecx + 0x47]
        test ecx, ecx
        je table_0061388c
        call draw_view_registry_006112a0
    table_0061388c:
        ret 0x8
    }
}

__declspec(naked) void __fastcall move_child_view_resource_00613890(void*, void*, std::int32_t, std::int32_t) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 0x8]
        push esi
        push edi
        mov edi, dword ptr [esp + 0x14]
        mov esi, ecx
        push edi
        push ebx
        mov ecx, dword ptr [esi + 0x47]
        call move_view_registry_00611760
        push edi
        push ebx
        mov ecx, esi
        call move_view_resource_006150d0
        pop edi
        pop esi
        pop ebx
        ret 0x8
    }
}

__declspec(naked) void __fastcall resize_child_view_resource_006138d0(void*, void*, std::int32_t, std::int32_t) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 0x8]
        push esi
        push edi
        mov edi, dword ptr [esp + 0x14]
        mov esi, ecx
        push edi
        push ebx
        call resize_view_resource_00615140
        mov ecx, dword ptr [esi + 0x47]
        push edi
        push ebx
        call resize_view_registry_00611820
        pop edi
        pop esi
        pop ebx
        ret 0x8
    }
}

}
