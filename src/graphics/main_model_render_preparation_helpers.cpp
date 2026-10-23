#include "main_model_render_preparation.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
// NR2003.exe 00563460..00563497. Earlier output stores can replace the actual model word.
__declspec(noinline) void __cdecl model_render_wheel_point_00563460(void*, void*, std::uint32_t) {
    volatile std::uint32_t* incoming;
    __asm {lea eax, [ebp + 8]
        mov incoming, eax}
    const auto index = incoming[2];
    auto* output = reinterpret_cast<volatile std::uint32_t*>(incoming[1]);
    auto* point = reinterpret_cast<volatile std::uint32_t*>(
        reinterpret_cast<std::uintptr_t>(model_render_points_00c533c8) + index * 12u);
    output[0] = point[0];
    output[1] = point[1];
    __asm {
        mov eax, point
        mov ecx, output
        mov edx, index
        fld dword ptr [eax + 8]
        mov eax, incoming
        mov eax, [eax]
        fst dword ptr [ecx + 8]
        fadd dword ptr [eax + edx * 4 + 1558h]
        fstp dword ptr [ecx + 8]
    }
}

// NR2003.exe 00583A20..00583A3E. The third public word is unused.
std::uint32_t __cdecl emit_model_render_sparks_00583a20(
    void* position, void* velocity, std::uint32_t, std::uint32_t strength) {
    const auto captured_strength = strength;
    auto* captured_velocity = velocity;
    auto* captured_position = position;
    return emit_model_render_particles_005835b0(captured_position, captured_velocity, 0x3E4CCCCD, captured_strength, 2);
}

// NR2003.exe 00583590..005835AE. The third public word is unused.
std::uint32_t __cdecl emit_model_render_dust_00583590(
    void* position, void* velocity, std::uint32_t, std::uint32_t strength) {
    const auto captured_strength = strength;
    auto* captured_velocity = velocity;
    auto* captured_position = position;
    return emit_model_render_particles_005835b0(captured_position, captured_velocity, 0x3E4CCCCD, captured_strength, 1);
}
}

namespace nr2003::core {
// NR2003.exe 0056ED60..0056EDB3. The row index uses modular 32-bit address arithmetic.
std::uint32_t __thiscall TrackInitialGeometry::bank_0056ed60(std::uint32_t index) {
    const auto direction = *reinterpret_cast<volatile std::int32_t*>(model_prepare_direction_00bddde0);
    if (direction < 0) {
        if (index <= 3u) index ^= 1u;
    } else if (direction == 0 && (index == 0 || index == 2)) {
        ++index;
    }
    return *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x4Cu + index * 4u);
}
}
#pragma optimize("", on)
