#include "menus/view_tables.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) bool __fastcall view_object_ready_005fc770(void*, void*) {
    __asm {
        mov al, 0x1
        ret
    }
}

__declspec(naked) void __fastcall view_object_idle_005fc780(void*, void*) {
    __asm {
        // Preserve the one-byte RET instead of MSVC's RET 0.
        _emit 0xc3
    }
}

__declspec(naked) std::uint32_t __fastcall view_object_code_006136a0(void*, void*, std::uint32_t) {
    __asm {
        mov eax, 0xf00e
        ret 0x4
    }
}

__declspec(naked) std::int32_t __fastcall view_resource_order_005fc7d0(void*, void*) {
    __asm {
        mov eax, dword ptr [ecx + 0x2e]
        ret
    }
}

__declspec(naked) void __fastcall view_resource_notify_005fc7e0(void*, void*) {
    __asm {
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 0x1c]
    }
}

__declspec(naked) std::uint8_t __fastcall view_resource_live_005fc7f0(void*, void*) {
    __asm {
        mov al, byte ptr [ecx + 0x3e]
        ret
    }
}

__declspec(naked) bool __fastcall view_resource_ready_005fc800(void*, void*) {
    __asm {
        mov al, 0x1
        ret
    }
}

__declspec(naked) void __fastcall view_resource_entry_12_005fc810(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        ret 0x24
    }
}

__declspec(naked) void __fastcall view_resource_entry_11_005fc820(void*, void*) {
    __asm {
        _emit 0xc3
    }
}

__declspec(naked) bool __fastcall view_resource_entry_13_005fc830(void*, void*, std::uint32_t) {
    __asm {
        xor al, al
        ret 0x4
    }
}

__declspec(naked) void __fastcall view_resource_entry_15_005fc840(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        ret 0x44
    }
}

__declspec(naked) void __fastcall view_resource_entry_14_005fc850(void*, void*) {
    __asm {
        _emit 0xc3
    }
}

__declspec(naked) bool __fastcall view_resource_entry_16_005fc860(void*, void*, std::uint32_t) {
    __asm {
        xor al, al
        ret 0x4
    }
}

__declspec(naked) bool __fastcall view_resource_entry_17_005fc870(void*, void*) {
    __asm {
        xor al, al
        ret
    }
}

__declspec(naked) bool __fastcall view_resource_entry_18_005fc880(void*, void*) {
    __asm {
        xor al, al
        ret
    }
}

__declspec(naked) void __fastcall view_resource_entry_19_005fc890(void*, void*, std::uint32_t) {
    __asm {
        ret 0x4
    }
}

__declspec(naked) void __fastcall view_resource_entry_20_005fc8a0(void*, void*, std::uint32_t) {
    __asm {
        ret 0x4
    }
}

__declspec(naked) std::uint32_t __fastcall view_resource_contains_005fc8b0(void*, void*, std::int32_t, std::int32_t) {
    __asm {
        mov al, byte ptr [ecx + 0x18]
        push esi
        test al, al
        je table_005fc8e1
        mov edx, dword ptr [esp + 0x8]
        mov eax, dword ptr [ecx + 0x8]
        cmp eax, edx
        jg table_005fc8e1
        mov eax, dword ptr [esp + 0xc]
        mov esi, dword ptr [ecx + 0xc]
        cmp esi, eax
        jg table_005fc8e1
        cmp dword ptr [ecx + 0x10], edx
        jl table_005fc8e1
        cmp dword ptr [ecx + 0x14], eax
        jl table_005fc8e1
        mov eax, 0x1
        pop esi
        ret 0x8
    table_005fc8e1:
        xor eax, eax
        pop esi
        ret 0x8
    }
}

__declspec(naked) bool __fastcall view_resource_entry_24_005fc8f0(void*, void*) {
    __asm {
        xor al, al
        ret
    }
}

__declspec(naked) bool __fastcall view_resource_entry_25_005fc900(void*, void*) {
    __asm {
        xor al, al
        ret
    }
}

}
