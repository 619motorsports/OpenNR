#include "audio_buffer_layout.h"

#include <cstring>

namespace nr2003::menus {

namespace {

template<unsigned Slot>
std::uint8_t set_spatial_vector(AudioBuffer* buffer, const float* input,
    const volatile std::int32_t& mode, const volatile ListenerSnapshot& snapshot) {
    auto* spatial = static_cast<volatile AudioBuffer*>(buffer)->spatial;
    if (!spatial) return 1;

    float transformed[3];
    if (mode == 2) {
        if constexpr (Slot == 19) {
            const auto* origin = snapshot.position;
            // Round each difference to binary32 before the transform.
            __asm {
                mov eax, input
                mov edx, origin
                fld dword ptr [eax]
                fsub dword ptr [edx]
                fstp dword ptr [transformed]
                fld dword ptr [eax + 4]
                fsub dword ptr [edx + 4]
                fstp dword ptr [transformed + 4]
                fld dword ptr [eax + 8]
                fsub dword ptr [edx + 8]
                fstp dword ptr [transformed + 8]
            }
            input = transformed;
        }
        transform_listener_vector_005f6dc0(transformed, const_cast<const float*>(snapshot.matrix), input);
        input = transformed;
    }

    auto* words = reinterpret_cast<const volatile std::uint32_t*>(input);
    const auto zBits = words[0];
    float x;
    __asm {
        mov eax, input
        fld dword ptr [eax + 4]
    }
    const auto yBits = words[2];
    auto** table = *reinterpret_cast<void** const volatile*>(spatial);
    __asm {
        fchs
        fstp x
    }
    float y, z;
    std::memcpy(&y, &yBits, sizeof y);
    std::memcpy(&z, &zBits, sizeof z);
    using SetVector = HRESULT (__stdcall*)(IDirectSound3DBuffer*, float, float, float, DWORD);
    return reinterpret_cast<SetVector>(table[Slot])(spatial, x, y, z, 1) >= 0;
}

}

std::uint8_t detail::set_audio_buffer_position(AudioBuffer* buffer, const float* input,
    const volatile std::int32_t& mode, const volatile ListenerSnapshot& snapshot) {
    return set_spatial_vector<19>(buffer, input, mode, snapshot);
}

std::uint8_t detail::set_audio_buffer_velocity(AudioBuffer* buffer, const float* input,
    const volatile std::int32_t& mode, const volatile ListenerSnapshot& snapshot) {
    return set_spatial_vector<20>(buffer, input, mode, snapshot);
}

std::uint8_t __fastcall set_audio_buffer_position_006c4080(void* storage, void*, const float* input) {
    return detail::set_audio_buffer_position(static_cast<AudioBuffer*>(storage), input,
        listener_mode_00748430, listener_snapshot_00f9ddbc);
}

std::uint8_t __fastcall set_audio_buffer_velocity_006c4120(void* storage, void*, const float* input) {
    return detail::set_audio_buffer_velocity(static_cast<AudioBuffer*>(storage), input,
        listener_mode_00748430, listener_snapshot_00f9ddbc);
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

namespace nr2003::server {

// 006C3CA0, 006C3CD0 and 006C3CF0 use the same COM slots and arguments as Main.
std::uint8_t __fastcall set_audio_buffer_distance_006c3ca0(menus::AudioBuffer* buffer, void*, float distance) {
    return menus::set_audio_buffer_distance_006c4190(buffer, nullptr, distance);
}

void __fastcall disable_audio_buffer_spatial_006c3cd0(menus::AudioBuffer* buffer) {
    menus::disable_audio_buffer_spatial_006c41c0(buffer);
}

void __fastcall enable_audio_buffer_spatial_006c3cf0(menus::AudioBuffer* buffer) {
    menus::enable_audio_buffer_spatial_006c41e0(buffer);
}

}
