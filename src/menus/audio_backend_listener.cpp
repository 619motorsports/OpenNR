#include "audio_backend_dispatch.h"

namespace nr2003::menus {

void __fastcall commit_backend_two_listener_004f3f90(AudioBackend*) {
    if (backend_two_listener_00acc9b0) backend_two_listener_00acc9b0->CommitDeferredSettings();
}

void __fastcall update_backend_two_listener_004f3e10(AudioBackend*, void*, void* handle) {
    update_backend_listener(handle, backend_two_listener_00acc9b0, backend_two_primary_00acc9ac,
        listener_mode_00748430, listener_snapshot_00f9ddbc, audio_volume_00748504, audio_volume_applied_00748508);
}

// The Main and Server leaves have the same instructions apart from relocated operands.
void update_backend_listener(void* handle, IDirectSound3DListener* volatile& listener_source,
    IDirectSoundBuffer* volatile& primary_source, const volatile std::int32_t& mode,
    volatile ListenerSnapshot& snapshot, const volatile float& volume, volatile float& applied) {
    // The native COM calls push raw float words. Only the negated axes pass through x87.
    using Word = std::uint32_t;
    using Orientation = HRESULT (__stdcall*)(IDirectSound3DListener*, Word, Word, Word, Word, Word, Word, DWORD);
    using Vector = HRESULT (__stdcall*)(IDirectSound3DListener*, Word, Word, Word, DWORD);
    auto* object = *static_cast<void* volatile*>(handle);
    const float* pose = nullptr;
    if (object && listener_source) {
        pose = *reinterpret_cast<const float* const volatile*>(static_cast<std::uint8_t*>(object) + 8);
    }
    if (pose) {
        auto* input = reinterpret_cast<const volatile Word*>(pose);
        const auto orientation_mode = mode;
        auto* listener = listener_source;
        void* const volatile* table = *reinterpret_cast<void** const volatile*>(listener);
        if (orientation_mode == 2) {
            constexpr Word one = 0x3f800000;
            reinterpret_cast<Orientation>(table[13])(listener, 0, 0, one, 0, one, 0, 1);
            auto* target = reinterpret_cast<volatile Word*>(&snapshot);
            target[9] = input[0];
            target[10] = input[1];
            const auto position_z = input[2];
            for (std::uint32_t index = 0; index < 9; ++index) target[index] = input[22 + index];
            target[11] = position_z;
        } else {
            Word front_x, top_x;
            const auto top_z_bits = input[24];
            __asm {
                mov eax, pose
                fld dword ptr [eax + 6ch]
            }
            const auto top_y_bits = input[30];
            const auto front_z_bits = input[22];
            __asm {
                fchs
                fstp dword ptr [top_x]
                mov eax, pose
                fld dword ptr [eax + 64h]
            }
            const auto front_y_bits = input[28];
            __asm {
                fchs
                fstp dword ptr [front_x]
            }
            reinterpret_cast<Orientation>(table[13])(listener,
                front_x, front_y_bits, front_z_bits, top_x, top_y_bits, top_z_bits, 1);
        }
        const auto position_mode = mode;
        listener = listener_source;
        if (position_mode == 2) {
            table = *reinterpret_cast<void** const volatile*>(listener);
            reinterpret_cast<Vector>(table[14])(listener, 0, 0, 0, 1);
        } else {
            const auto position_z_bits = input[0];
            table = *reinterpret_cast<void** const volatile*>(listener);
            Word position_x;
            __asm {
                mov eax, pose
                fld dword ptr [eax + 4]
            }
            const auto position_y_bits = input[2];
            __asm {
                fchs
                fstp dword ptr [position_x]
            }
            reinterpret_cast<Vector>(table[14])(listener, position_x, position_y_bits, position_z_bits, 1);
        }
        const float* velocity = pose + 3;
        float transformed[3];
        if (mode == 2) {
            transform_listener_vector_005f6dc0(transformed, const_cast<const float*>(snapshot.matrix), velocity);
            velocity = transformed;
        }
        auto* velocity_input = reinterpret_cast<const volatile Word*>(velocity);
        const auto velocity_z_bits = velocity_input[0];
        Word velocity_x;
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
            fstp dword ptr [velocity_x]
        }
        reinterpret_cast<Vector>(table[16])(listener, velocity_x, velocity_y_bits, velocity_z_bits, 1);
    }
    auto* primary = primary_source;
    if (primary) {
        Word saved_volume;
        std::uint16_t status;
        auto* requested_value = &volume;
        auto* applied_value = &applied;
        __asm {
            mov ecx, requested_value
            mov edx, applied_value
            fld dword ptr [ecx]
            fst dword ptr [saved_volume]
            fcomp dword ptr [edx]
            fnstsw ax
            mov status, ax
        }
        const auto masked = status & 0x4400;
        if (masked == 0 || masked == 0x4400) {
            void* const volatile* primary_table = *reinterpret_cast<void** const volatile*>(primary);
            const auto converted = convert_audio_volume_bits(saved_volume);
            using SetVolume = HRESULT (__stdcall*)(IDirectSoundBuffer*, LONG);
            auto* receiver = primary_source;
            reinterpret_cast<SetVolume>(primary_table[15])(receiver, converted);
            *reinterpret_cast<volatile Word*>(applied_value) = saved_volume;
        }
    }
}

}
