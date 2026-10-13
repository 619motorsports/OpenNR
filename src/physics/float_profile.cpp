#include "coefficient_loader.h"
#include "core/car_resources.h"

#include <cstring>

namespace nr::physics {

static void store_profile_values(PhysicsFloatProfile* profile, const float* input) {
    __asm {
        mov ecx, profile
        mov edx, input
        fld dword ptr [edx]
        fst dword ptr [ecx + 026h]
        fstp dword ptr [ecx + 02Ah]
    }
}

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

void __thiscall PhysicsFloatProfile::initialize_00402980(std::int32_t file_id, const char* section,
                                                        const char* key, const char* description,
                                                        float* output, std::int32_t first,
                                                        std::int32_t second) {
    base.initialize_005cfcc6(file_id, section, key, description, first, second);
    destination = output;
    store_profile_values(this, output);
}

void __thiscall PhysicsFloatProfile::reset_default_004029c0() {
    std::memcpy(&default_value, destination, sizeof(default_value));
}

void __thiscall PhysicsFloatProfile::set_value_004029d0(char* input, bool parsed) {
    float* output = destination;
    if (nr2003::core::scan_006c4ac9(input, "%f", output) != 1) {
        std::memcpy(output, &default_value, sizeof(default_value));
    }
    if (parsed) {
        std::memcpy(&current_value, output, sizeof(current_value));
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

const char* __thiscall PhysicsFloatProfile::value_string_00402a40(char* output, std::uint32_t capacity) {
    if (capacity < 20) { return nullptr; }
    double value;
    float* input = destination;
    __asm {
        mov eax, input
        fld dword ptr [eax]
        fstp qword ptr value
    }
    nr2003::core::format_006c4f81(output, "%f", value);
    return output;
}

const char* __thiscall PhysicsFloatProfile::default_string_00402a70(char* output, std::uint32_t capacity) {
    if (capacity < 20) { return nullptr; }
    double value;
    const float* input = &default_value;
    __asm {
        mov eax, input
        fld dword ptr [eax]
        fstp qword ptr value
    }
    nr2003::core::format_006c4f81(output, "%f", value);
    return output;
}

const char* __thiscall PhysicsFloatProfile::parsed_string_00402aa0(char* output, std::uint32_t capacity) {
    if (capacity < 20) { return nullptr; }
    double value;
    const float* input = &current_value;
    __asm {
        mov eax, input
        fld dword ptr [eax]
        fstp qword ptr value
    }
    nr2003::core::format_006c4f81(output, "%f", value);
    return output;
}

}
