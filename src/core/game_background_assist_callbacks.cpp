#include "game_background_assist_callbacks.h"

#include "game_server_track_updates.h"
#include "physics/model_wear.h"

static_assert(sizeof(void*) == 4);

#pragma runtime_checks("", off)
namespace nr2003::core {
namespace {
#pragma pack(push, 1)
struct ConfigurationFlags {
    std::uint32_t bits;
};
#pragma pack(pop)

bool assists_disabled() {
    const void* configuration = nullptr;
    if (in_server_005f8890()) {
        configuration = nr::physics::race_configuration_00544bf0();
    } else if (in_background_005f8870()) {
        configuration = background_configuration_0055a680();
    }
    return configuration && (reinterpret_cast<const volatile ConfigurationFlags*>(
        static_cast<const std::uint8_t*>(configuration) + 0x4c)->bits & 0x20000000u);
}
} // namespace

void __cdecl set_braking_assist_00550120(std::uint8_t value) {
    braking_assist_00bf6f04 = value;
}

void __cdecl set_traction_assist_00550170(std::uint8_t value) {
    traction_assist_00bf6f05 = value;
}

void __cdecl set_stability_assist_005501c0(std::uint8_t value) {
    stability_assist_00bf6f06 = value;
}

// 00550210 multiplies the Float32 argument by Float32 0x3C23D70A in x87
// and rounds only on the Float32 store to 00BF6F08.
__declspec(naked) void __cdecl set_steering_assist_00550210(float) {
    using menus::audio_percent_scale_006ea4a4;
    __asm {
        fld dword ptr [esp + 4]
        fmul dword ptr [audio_percent_scale_006ea4a4]
        fstp dword ptr [steering_assist_00bf6f08]
        ret
    }
}

// Native readers test AL at 00553331, 00552EE4, and 00561EBA/00561F7D.
std::uint8_t __cdecl get_braking_assist_00550130() {
    return assists_disabled() ? std::uint8_t{0} : braking_assist_00bf6f04;
}

std::uint8_t __cdecl get_traction_assist_00550180() {
    return assists_disabled() ? std::uint8_t{0} : traction_assist_00bf6f05;
}

std::uint8_t __cdecl get_stability_assist_005501d0() {
    return assists_disabled() ? std::uint8_t{0} : stability_assist_00bf6f06;
}

// 00552419 and 0055282C consume the returned ST(0) directly.
__declspec(naked) float __cdecl get_steering_assist_00550230() {
    using nr::physics::race_configuration_00544bf0;
    using nr::physics::track_zero_006ea454;
    __asm {
        call in_server_005f8890
        test al, al
        jz check_background
        call race_configuration_00544bf0
        jmp check_flags
    check_background:
        call in_background_005f8870
        test al, al
        jz read_applied
        call background_configuration_0055a680
    check_flags:
        test eax, eax
        jz read_applied
        test dword ptr [eax + 4ch], 20000000h
        jz read_applied
        fld dword ptr [track_zero_006ea454]
        ret
    read_applied:
        fld dword ptr [steering_assist_00bf6f08]
        ret
    }
}

// Main table rows 007525E0/E8/F0/F8 contain 00009201h and these adapters.
// The first three setters consume AL-equivalent byte values, not bools.
__declspec(naked) void __cdecl apply_braking_assist_005bb100(std::uint32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        movzx ecx, byte ptr [eax]
        mov dword ptr [esp + 4], ecx
        jmp set_braking_assist_00550120
    }
}

__declspec(naked) void __cdecl apply_traction_assist_005bb110(std::uint32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        movzx ecx, byte ptr [eax]
        mov dword ptr [esp + 4], ecx
        jmp set_traction_assist_00550170
    }
}

__declspec(naked) void __cdecl apply_stability_assist_005bb120(std::uint32_t) {
    __asm {
        mov eax, dword ptr [esp + 4]
        movzx ecx, byte ptr [eax]
        mov dword ptr [esp + 4], ecx
        jmp set_stability_assist_005501c0
    }
}

// Command 81 publishes a DWORD, but the adapter zero-extends only byte +0.
__declspec(naked) void __cdecl apply_steering_assist_005bb130(std::uint32_t) {
    __asm {
        mov ecx, dword ptr [esp + 4]
        xor eax, eax
        push ecx
        mov al, byte ptr [ecx]
        mov dword ptr [esp + 8], eax
        fild dword ptr [esp + 8]
        fstp dword ptr [esp]
        call set_steering_assist_00550210
        pop ecx
        ret
    }
}

} // namespace nr2003::core
#pragma runtime_checks("", restore)
