#include "ogl_basic_adapter.h"
#include "ogl_display_adapter.h"
#include "ogl_named_resource_destroy.h"
#include "../physics/rts_memory_allocate_internal.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::graphics {
namespace {
using Word = std::uint32_t;
template<class T> volatile T& adapter_field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
std::uint32_t create_in_home(volatile Word* home) {
    auto** output = reinterpret_cast<void**>(home[0]);
    home[-3] = 12;
    home[-4] = reinterpret_cast<Word>(home);
    *reinterpret_cast<void* volatile*>(output) = nullptr;
    if (nr::physics::rts_memory_allocate_from_home(home - 4) == 0) return 0;
    auto* object = reinterpret_cast<void*>(home[0]);
    if (object == nullptr) return 0;
    adapter_field<void*>(object, 0) = ogl_named_resource_table_10065550;
    adapter_field<Word>(object, 8) = 1;
    adapter_field<void*>(object, 4) = ogl_named_resource_table_100656d8;
    adapter_field<const void*>(object, 0) = ogl_basic_adapter_table_10065788;
    adapter_field<const void*>(object, 4) = ogl_basic_adapter_reference_table_1006577c;
    *reinterpret_cast<void* volatile*>(output) = object;
    return 1;
}
}
// rend_ogl.dll 10009D50..10009DA7. Keep the allocator packet above private helpers.
__declspec(naked) std::uint32_t __fastcall create_ogl_basic_adapter_10009d50(void*, void*, void**) {
    __asm {
        push esi
        lea eax, [esp + 8]
        sub esp, 34h
        push eax
        call create_in_home
        add esp, 38h
        pop esi
        ret 4
    }
}

// rend_ogl.dll 1000A7B0..1000A7B5.
std::uint32_t __fastcall has_ogl_basic_adapter_1000a7b0(void*) { return 1; }

// rend_ogl.dll 1000A7C0..1000A7D1. The complete DWORD selects index zero only.
const char* __fastcall get_ogl_basic_adapter_label_1000a7c0(void*, void*, std::uint32_t index) {
    return index == 0 ? ogl_display_label_1006e58c : nullptr;
}

// rend_ogl.dll 1000A7E0..1000A80E. Keep the free provider's public and register packet.
__declspec(naked) void* __fastcall delete_ogl_basic_adapter_1000a7e0(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        lea ecx, [esi - 4]
        neg ecx
        sbb ecx, ecx
        and ecx, esi
        call destroy_ogl_named_base_10005f60
        test byte ptr [esp + 8], 1
        lea eax, [esi - 4]
        jz complete
        test eax, eax
        jz freed
        push eax
        call ogl_mem_free_10057d08
        add esp, 4
    freed:
        lea eax, [esi - 4]
    complete:
        pop esi
        ret 4
    }
}
}
