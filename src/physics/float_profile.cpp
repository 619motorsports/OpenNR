#include "coefficient_loader.h"
#include "float_profile_format.h"
#include "core/car_resources.h"

#include <cstring>

namespace nr::physics {

using nr2003::core::SeriesProfileValue;
using nr2003::core::scan_006c4ac9;
using nr2003::core::format_006c4f81;

PhysicsFloatProfile::PhysicsFloatProfile() { construct_004ffac0(); }

void __thiscall PhysicsFloatProfile::construct_004ffac0() {
    auto* bytes = reinterpret_cast<std::uint8_t*>(this);
    std::memset(bytes + 8, 0, 12);
    bytes[0x1C] = 0;
    bytes[0x1D] = 0;
    std::memset(bytes + 0x1E, 0, 4);
    base.table = float_profile_table_006ed6e8;
}

PhysicsFloatProfile* __thiscall PhysicsFloatProfile::delete_00422ff0(std::uint8_t flags) {
    PhysicsFloatProfile* self = this;
    base.destroy_005cfcd2();
    if ((flags & 1) != 0 && self != nullptr) {
        nr2003::core::memory_free_005cfccc(self);
    }
    return self;
}

// Main 00402980, 59 bytes; retain published argument homes.
__declspec(naked) void __thiscall PhysicsFloatProfile::initialize_00402980(std::int32_t file_id, const char* section,
                                                        const char* key, const char* description,
                                                        float* output, std::int32_t first,
                                                        std::int32_t second){
    __asm {
        mov eax, dword ptr [esp + 0x1c]
        mov edx, dword ptr [esp + 0x10]
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esp + 0x1c]
        push eax
        mov eax, dword ptr [esp + 0x14]
        push ecx
        mov ecx, dword ptr [esp + 0x14]
        push edx
        mov edx, dword ptr [esp + 0x14]
        push eax
        push ecx
        push edx
        mov ecx, esi
        call SeriesProfileValue::initialize_005cfcc6
        mov eax, dword ptr [esp + 0x18]
        mov dword ptr [esi + 0x22], eax
        fld dword ptr [eax]
        fst dword ptr [esi + 0x26]
        fstp dword ptr [esi + 0x2a]
        pop esi
        ret 0x1c
    }
}

void __thiscall PhysicsFloatProfile::reset_default_004029c0() {
    std::memcpy(&default_value, destination, sizeof(default_value));
}

// Main 004029D0, 54 bytes; retain published argument homes.
__declspec(naked) void __thiscall PhysicsFloatProfile::set_value_004029d0(char* input, bool parsed){
    __asm {
        mov eax, dword ptr [esp + 0x4]
        push esi
        mov esi, ecx
        push edi
        mov edi, dword ptr [esi + 0x22]
        push edi
        push offset float_profile_format_0071e864
        push eax
        call scan_006c4ac9
        add esp, 0xc
        cmp eax, 0x1
        je float_004029f4
        mov ecx, dword ptr [esi + 0x26]
        mov dword ptr [edi], ecx
    float_004029f4:
        mov al, byte ptr [esp + 0x10]
        test al, al
        je float_00402a01
        mov edx, dword ptr [edi]
        mov dword ptr [esi + 0x2a], edx
    float_00402a01:
        pop edi
        pop esi
        ret 0x8
    }
}

void __thiscall PhysicsFloatProfile::restore_default_00402a10() {
    std::memcpy(destination, &default_value, sizeof(default_value));
}

bool __thiscall PhysicsFloatProfile::equals_default_00402a20() {
    bool result;
    __asm {
        mov ecx, this
        mov eax, [ecx + 022h]
        fld dword ptr [eax]
        fcomp dword ptr [ecx + 026h]
        fnstsw ax
        test ah, 044h
        setnp result
    }
    return result;
}

// Main 00402A40, 48 bytes; retain published argument homes.
__declspec(naked) const char* __thiscall PhysicsFloatProfile::value_string_00402a40(char* output, std::uint32_t capacity){
    __asm {
        cmp dword ptr [esp + 0x8], 0x14
        jb float_00402a6b
        mov eax, dword ptr [ecx + 0x22]
        push esi
        mov esi, dword ptr [esp + 0x8]
        sub esp, 0x8
        fld dword ptr [eax]
        fstp qword ptr [esp]
        push offset float_profile_format_0071e864
        push esi
        call format_006c4f81
        add esp, 0x10
        mov eax, esi
        pop esi
        ret 0x8
    float_00402a6b:
        xor eax, eax
        ret 0x8
    }
}

// Main 00402A70, 46 bytes; retain published argument homes.
__declspec(naked) const char* __thiscall PhysicsFloatProfile::default_string_00402a70(char* output, std::uint32_t capacity){
    __asm {
        cmp dword ptr [esp + 0x8], 0x14
        jb float_00402a99
        fld dword ptr [ecx + 0x26]
        push esi
        mov esi, dword ptr [esp + 0x8]
        sub esp, 0x8
        fstp qword ptr [esp]
        push offset float_profile_format_0071e864
        push esi
        call format_006c4f81
        add esp, 0x10
        mov eax, esi
        pop esi
        ret 0x8
    float_00402a99:
        xor eax, eax
        ret 0x8
    }
}

// Main 00402AA0, 46 bytes; retain published argument homes.
__declspec(naked) const char* __thiscall PhysicsFloatProfile::parsed_string_00402aa0(char* output, std::uint32_t capacity){
    __asm {
        cmp dword ptr [esp + 0x8], 0x14
        jb float_00402ac9
        fld dword ptr [ecx + 0x2a]
        push esi
        mov esi, dword ptr [esp + 0x8]
        sub esp, 0x8
        fstp qword ptr [esp]
        push offset float_profile_format_0071e864
        push esi
        call format_006c4f81
        add esp, 0x10
        mov eax, esi
        pop esi
        ret 0x8
    float_00402ac9:
        xor eax, eax
        ret 0x8
    }
}

}
