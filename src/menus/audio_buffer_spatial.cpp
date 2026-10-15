#include "audio_buffer_layout.h"

#include <cstring>

namespace nr2003::menus {

std::uint8_t __fastcall set_audio_buffer_position_006c4080(void* storage, void*, const float* input) {
    auto* spatial = static_cast<volatile AudioBuffer*>(storage)->spatial;
    HRESULT result = 0;
    if (spatial) {
        float relative[3];
        if (current_listener_mode_004efd80() == 2) {
            // Keep the original x87 rounding and NaN behavior.
            __asm {
                mov eax, input
                fld dword ptr [eax]
                fsub dword ptr [listener_snapshot_00f9ddbc + 24h]
                fstp dword ptr [relative]
                fld dword ptr [eax + 4]
                fsub dword ptr [listener_snapshot_00f9ddbc + 28h]
                fstp dword ptr [relative + 4]
                fld dword ptr [eax + 8]
                fsub dword ptr [listener_snapshot_00f9ddbc + 2ch]
                fstp dword ptr [relative + 8]
            }
            transform_listener_vector_005f6dc0(relative, listener_snapshot_00f9ddbc.matrix, relative);
            input = relative;
        }
        auto* words = reinterpret_cast<const volatile std::uint32_t*>(input);
        const auto z_bits = words[0];
        float x;
        __asm {
            mov eax, input
            fld dword ptr [eax + 4]
        }
        const auto y_bits = words[2];
        auto** table = *reinterpret_cast<void** const volatile*>(spatial);
        __asm {
            fchs
            fstp x
        }
        float y, z;
        std::memcpy(&y, &y_bits, 4);
        std::memcpy(&z, &z_bits, 4);
        using SetPosition = HRESULT (__stdcall*)(IDirectSound3DBuffer*, float, float, float, DWORD);
        result = reinterpret_cast<SetPosition>(table[19])(spatial, x, y, z, 1);
    }
    return result >= 0;
}

std::uint8_t __fastcall set_audio_buffer_velocity_006c4120(void* storage, void*, const float* input) {
    auto* spatial = static_cast<volatile AudioBuffer*>(storage)->spatial;
    HRESULT result = 0;
    if (spatial) {
        float transformed[3];
        if (current_listener_mode_004efd80() == 2) {
            transform_listener_vector_005f6dc0(transformed, listener_snapshot_00f9ddbc.matrix, input);
            input = transformed;
        }
        auto* words = reinterpret_cast<const volatile std::uint32_t*>(input);
        const auto z_bits = words[0];
        float x;
        __asm {
            mov eax, input
            fld dword ptr [eax + 4]
        }
        const auto y_bits = words[2];
        auto** table = *reinterpret_cast<void** const volatile*>(spatial);
        __asm {
            fchs
            fstp x
        }
        float y, z;
        std::memcpy(&y, &y_bits, 4);
        std::memcpy(&z, &z_bits, 4);
        using SetVelocity = HRESULT (__stdcall*)(IDirectSound3DBuffer*, float, float, float, DWORD);
        result = reinterpret_cast<SetVelocity>(table[20])(spatial, x, y, z, 1);
    }
    return result >= 0;
}

std::uint8_t __fastcall set_audio_buffer_distance_006c4190(void* storage, void*, float distance) {
    auto* spatial = static_cast<volatile AudioBuffer*>(storage)->spatial;
    HRESULT result = 0;
    if (spatial) {
        auto** table = *reinterpret_cast<void** const volatile*>(spatial);
        using SetDistance = HRESULT (__stdcall*)(IDirectSound3DBuffer*, float, DWORD);
        result = reinterpret_cast<SetDistance>(table[17])(spatial, distance, 1);
    }
    return result >= 0;
}

void __fastcall disable_audio_buffer_spatial_006c41c0(void* storage) {
    auto* spatial = static_cast<volatile AudioBuffer*>(storage)->spatial;
    if (spatial) {
        auto** table = *reinterpret_cast<void** const volatile*>(spatial);
        using SetMode = HRESULT (__stdcall*)(IDirectSound3DBuffer*, DWORD, DWORD);
        reinterpret_cast<SetMode>(table[18])(spatial, 2, 1);
    }
}

void __fastcall enable_audio_buffer_spatial_006c41e0(void* storage) {
    auto* spatial = static_cast<volatile AudioBuffer*>(storage)->spatial;
    if (spatial) {
        auto** table = *reinterpret_cast<void** const volatile*>(spatial);
        using SetMode = HRESULT (__stdcall*)(IDirectSound3DBuffer*, DWORD, DWORD);
        reinterpret_cast<SetMode>(table[18])(spatial, 0, 1);
    }
}

}
