#include "profile_capacity_defaults.h"
#include "core/crt_startup.h"
#include "core/background_state_release.h"

namespace nr::physics {
// Main 004552C0: 6 bytes.
std::uint8_t* __cdecl capacity_session_state_004552c0() {
    return nr2003::core::session_profile_state_008b0b78;
}

// Main 004CD650: 76 bytes. The two branches capture the pointer at different times.
void __fastcall reset_capacity_default_004cd650(RtsProfileDefaultSet*, void*) {
    const auto value = *reinterpret_cast<volatile std::int32_t*>(
        capacity_session_state_004552c0() + 0x18);
    const auto count = value / 100 + 4;
    std::int32_t* destination;
    if (count > 42) {
        destination = *reinterpret_cast<std::int32_t* volatile*>(capacity_profile_destination_008d39ea);
        capacity_default_limit_00743934 = 42;
    } else {
        capacity_default_limit_00743934 = count;
        destination = *reinterpret_cast<std::int32_t* volatile*>(capacity_profile_destination_008d39ea);
    }
    const auto current = *reinterpret_cast<volatile std::int32_t*>(destination);
    *reinterpret_cast<volatile std::int32_t*>(capacity_profile_parsed_008d39ee) = current;
}

// Main 004CCC50: 10 bytes.
__declspec(naked) void __cdecl initialize_capacity_default_004ccc50() {
    __asm {
        call construct_capacity_default_004ccc60
        jmp register_capacity_default_exit_004ccc80
    }
}

// Main 004CCC60: 21 bytes.
__declspec(naked) void __cdecl construct_capacity_default_004ccc60() {
    __asm {
        mov ecx, offset capacity_default_set_008d35fc
        call construct_default_set_005cfde0
        mov dword ptr [capacity_default_set_008d35fc], offset capacity_default_table_006f244c
        ret
    }
}

// Main 004CCC80: 12 bytes.
__declspec(naked) void __cdecl register_capacity_default_exit_004ccc80() {
    __asm {
        push offset destroy_capacity_default_004ccc90
        call nr2003::core::register_exit_006c4f40
        pop ecx
        ret
    }
}

// Main 004CCC90: 10 bytes.
__declspec(naked) void __cdecl destroy_capacity_default_004ccc90() {
    __asm {
        mov ecx, offset capacity_default_set_008d35fc
        jmp destroy_default_set_005cfde6
    }
}

// Main 004CD6A0: 34 bytes. The free call retains its original argument word.
__declspec(naked) RtsProfileDefaultSet* __fastcall delete_capacity_default_004cd6a0(RtsProfileDefaultSet*, void*, std::uint8_t) {
    __asm {
        push esi
        mov esi, ecx
        call destroy_default_set_005cfde6
        test byte ptr [esp + 8], 1
        jz finished
        test esi, esi
        jz finished
        push esi
        call nr2003::core::memory_free_005cfccc
        add esp, 4
    finished:
        mov eax, esi
        pop esi
        ret 4
    }
}

// Main 005CFDE0 and 005CFDE6: 6 bytes each.
__declspec(naked) RtsProfileDefaultSet* __fastcall construct_default_set_005cfde0(RtsProfileDefaultSet*, void*) {
    __asm jmp dword ptr [default_set_constructor_import_006e963c]
}
__declspec(naked) void __fastcall destroy_default_set_005cfde6(RtsProfileDefaultSet*, void*) {
    __asm jmp dword ptr [default_set_destructor_import_006e9638]
}
}
