#include "audio_backend_three.h"

#include <cstring>

namespace nr2003::menus {

void __fastcall commit_backend_three_listener_004f46f0(AudioBackend*) {
    auto* listener = *static_cast<IDirectSound3DListener* volatile*>(&backend_three_listener_00acc9e0);
    if (listener) listener->CommitDeferredSettings();
}

void __fastcall update_backend_three_listener_004f4570(AudioBackend*, void*, void* handle) {
    auto& listener_source = *static_cast<IDirectSound3DListener* volatile*>(&backend_three_listener_00acc9e0);
    auto& primary_source = *static_cast<IDirectSoundBuffer* volatile*>(&backend_three_primary_00acc9dc);
    auto* object = *static_cast<void* volatile*>(handle);
    const float* pose = nullptr;
    if (object && listener_source) {
        pose = *reinterpret_cast<const float* const volatile*>(static_cast<std::uint8_t*>(object) + 8);
    }
    if (pose) {
        auto* input = reinterpret_cast<const volatile std::uint32_t*>(pose);
        const auto orientation_mode = current_listener_mode_004efd80();
        auto* listener = listener_source;
        auto** table = *reinterpret_cast<void** const volatile*>(listener);
        using Orientation = HRESULT (__stdcall*)(IDirectSound3DListener*, float, float, float, float, float, float, DWORD);
        if (orientation_mode == 2) {
            reinterpret_cast<Orientation>(table[13])(listener, 0, 0, 1, 0, 1, 0, 1);
            auto* target = reinterpret_cast<volatile std::uint32_t*>(&listener_snapshot_00f9ddbc);
            target[9] = input[0];
            target[10] = input[1];
            const auto position_z = input[2];
            for (std::uint32_t index = 0; index < 9; ++index) target[index] = input[22 + index];
            target[11] = position_z;
        } else {
            float front_x, top_x;
            const auto top_z_bits = input[24];
            __asm {
                mov eax, pose
                fld dword ptr [eax + 6ch]
            }
            const auto top_y_bits = input[30];
            const auto front_z_bits = input[22];
            __asm {
                fchs
                fstp top_x
                mov eax, pose
                fld dword ptr [eax + 64h]
            }
            const auto front_y_bits = input[28];
            __asm {
                fchs
                fstp front_x
            }
            float front_y, front_z, top_y, top_z;
            std::memcpy(&front_y, &front_y_bits, 4);
            std::memcpy(&front_z, &front_z_bits, 4);
            std::memcpy(&top_y, &top_y_bits, 4);
            std::memcpy(&top_z, &top_z_bits, 4);
            reinterpret_cast<Orientation>(table[13])(listener, front_x, front_y, front_z, top_x, top_y, top_z, 1);
        }
        const auto position_mode = current_listener_mode_004efd80();
        listener = listener_source;
        using Position = HRESULT (__stdcall*)(IDirectSound3DListener*, float, float, float, DWORD);
        if (position_mode == 2) {
            table = *reinterpret_cast<void** const volatile*>(listener);
            reinterpret_cast<Position>(table[14])(listener, 0, 0, 0, 1);
        } else {
            const auto position_z_bits = input[0];
            table = *reinterpret_cast<void** const volatile*>(listener);
            float position_x;
            __asm {
                mov eax, pose
                fld dword ptr [eax + 4]
            }
            const auto position_y_bits = input[2];
            __asm {
                fchs
                fstp position_x
            }
            float position_y, position_z;
            std::memcpy(&position_y, &position_y_bits, 4);
            std::memcpy(&position_z, &position_z_bits, 4);
            reinterpret_cast<Position>(table[14])(listener, position_x, position_y, position_z, 1);
        }
        const float* velocity = pose + 3;
        float transformed[3];
        if (current_listener_mode_004efd80() == 2) {
            transform_listener_vector_005f6dc0(transformed, listener_snapshot_00f9ddbc.matrix, velocity);
            velocity = transformed;
        }
        auto* velocity_input = reinterpret_cast<const volatile std::uint32_t*>(velocity);
        const auto velocity_z_bits = velocity_input[0];
        float velocity_x;
        __asm {
            mov eax, velocity
            fld dword ptr [eax + 4]
        }
        const auto velocity_y_bits = velocity_input[2];
        listener = listener_source;
        __asm {
            fchs
        }
        table = *reinterpret_cast<void** const volatile*>(listener);
        __asm {
            fstp velocity_x
        }
        float velocity_y, velocity_z;
        std::memcpy(&velocity_y, &velocity_y_bits, 4);
        std::memcpy(&velocity_z, &velocity_z_bits, 4);
        reinterpret_cast<Position>(table[16])(listener, velocity_x, velocity_y, velocity_z, 1);
    }
    auto* primary = primary_source;
    if (primary) {
        float saved_volume;
        std::uint16_t status;
        __asm {
            fld dword ptr [audio_volume_00748504]
            fst saved_volume
            fcomp dword ptr [backend_three_volume_applied_0074850c]
            fnstsw ax
            mov status, ax
        }
        const auto masked = status & 0x4400;
        if (masked == 0 || masked == 0x4400) {
            auto** table = *reinterpret_cast<void** const volatile*>(primary);
            const auto volume = convert_audio_volume_006c3b70(saved_volume);
            using SetVolume = HRESULT (__stdcall*)(IDirectSoundBuffer*, LONG);
            reinterpret_cast<SetVolume>(table[15])(primary_source, volume);
            std::memcpy(&backend_three_volume_applied_0074850c, &saved_volume, sizeof(saved_volume));
        }
    }
}

}
