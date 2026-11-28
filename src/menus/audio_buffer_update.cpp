#include "audio_buffer_layout.h"
#include "../physics/track_coordinates.h"

namespace nr2003::menus {

namespace detail {

void update_audio_buffer_voice(void* storage, const volatile float* channel_gain,
    const volatile std::uint8_t& spatial_fade) {
    using nr::physics::track_one_006e97d8;
    using nr::physics::track_zero_006ea454;
    using SetScalar = std::uint8_t (__fastcall*)(void*, void*, float);
    using SetVector = std::uint8_t (__fastcall*)(void*, void*, const float*);
    using SetMode = void (__fastcall*)(void*);
    auto* buffer = static_cast<volatile AudioBuffer*>(storage);
    auto* voice = static_cast<std::uint8_t*>(buffer->voice);
    if (voice && !*reinterpret_cast<volatile std::uint8_t*>(voice + 0x155)) {
        float rate, volume, pan;
        std::uint32_t mode;
        std::uint16_t status;
        // The extended volume stays on x87 through the fade and final comparison.
        __asm {
            mov ecx, voice
            mov eax, [ecx + 24h]
            mov edx, [ecx + 28h]
            fld dword ptr [ecx + 3ch]
            mov esi, channel_gain
            fmul dword ptr [esi + eax * 4]
            mov eax, buffer
            mov eax, [eax + 23h]
            mov dword ptr [rate], edx
            mov mode, eax
            mov dword ptr [pan], 0
            fmul dword ptr [ecx + 20h]
            cmp eax, 2
            je spatial_volume
            fstp st(0)
            fld dword ptr [ecx + 30h]
            fmul dword ptr [ecx + 2ch]
            cmp eax, 1
            fst volume
            fld dword ptr [ecx + 40h]
            fmul rate
            fstp rate
            jne base_volume_done
            mov edx, [ecx + 44h]
            mov dword ptr [pan], edx
            jmp base_volume_done
        spatial_volume:
            fmul dword ptr [ecx + 30h]
            fst volume
        base_volume_done:
        }
        if (spatial_fade && mode == 2) {
            if (buffer->flag_1c) buffer->blend = 0;
            __asm {
                mov eax, buffer
                fld dword ptr [eax + 18h]
                fcomp dword ptr [audio_fade_threshold_006f3e30]
                fnstsw ax
                mov status, ax
            }
            if ((status & 0x0500) == 0x0100) {
                __asm {
                    mov eax, buffer
                    mov ecx, voice
                    fld dword ptr [eax + 18h]
                    fld st(0)
                    fmul dword ptr [eax + 18h]
                    fmulp st(1), st(0)
                    fld dword ptr [ecx + 30h]
                    fmul dword ptr [ecx + 2ch]
                    fld dword ptr [track_one_006e97d8]
                    fsub st(0), st(2)
                    fmulp st(1), st(0)
                    fxch st(1)
                    fmul st(0), st(2)
                    faddp st(1), st(0)
                    fst volume
                    fstp st(1)
                    fld dword ptr [eax + 18h]
                    fadd dword ptr [audio_fade_step_006ea4cc]
                    fst dword ptr [eax + 18h]
                    fcomp dword ptr [track_one_006e97d8]
                    fnstsw ax
                    mov status, ax
                }
                if (!(status & 0x4100)) buffer->blend = 1;
            }
        }
        __asm {
            mov eax, buffer
            fcomp dword ptr [eax + 8]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4400) != 0x4000) {
            auto** table = buffer->table;
            if (reinterpret_cast<SetScalar>(table[8])(storage, nullptr, volume)) buffer->volume = volume;
        }
        __asm {
            fld rate
            mov eax, buffer
            fcomp dword ptr [eax + 0ch]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4400) != 0x4000) {
            auto** table = buffer->table;
            if (reinterpret_cast<SetScalar>(table[9])(storage, nullptr, rate)) {
                table = buffer->table;
                buffer->rate = rate;
                __asm {
                    mov eax, table
                    mov ecx, storage
                    call dword ptr [eax + 48h]
                    mov eax, buffer
                    fstp dword ptr [eax + 10h]
                }
            }
        }
        __asm {
            fld pan
            mov eax, buffer
            fcomp dword ptr [eax + 14h]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4400) != 0x4000 && buffer->mode == 1) {
            auto** table = buffer->table;
            if (reinterpret_cast<SetScalar>(table[10])(storage, nullptr, pan)) buffer->pan = pan;
        }
        voice = static_cast<std::uint8_t*>(buffer->voice);
        float gain;
        __asm {
            mov eax, voice
            fld dword ptr [eax + 157h]
            fst gain
            mov eax, buffer
            fcomp dword ptr [eax + 1fh]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4400) != 0x4000) {
            auto** table = buffer->table;
            if (reinterpret_cast<SetScalar>(table[14])(storage, nullptr, gain)) buffer->gain = gain;
        }
    } else if (!voice) {
        if (*reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(storage) + 0xc) != 0x3f800000) {
            auto** table = buffer->table;
            if (reinterpret_cast<SetScalar>(table[9])(storage, nullptr, 1)) {
                buffer->rate = 1;
                buffer->actual_rate = 1;
            }
        }
    }
    if (buffer->mode == 2) {
        voice = static_cast<std::uint8_t*>(buffer->voice);
        if (!voice) {
            auto** table = buffer->table;
            reinterpret_cast<SetMode>(table[15])(storage);
        } else if (!*reinterpret_cast<volatile std::uint8_t*>(voice + 0x155)) {
            auto* position = *reinterpret_cast<const float* const volatile*>(voice + 0x14e);
            if (!position && !*reinterpret_cast<volatile std::uint8_t*>(voice + 0x152)) {
                position = *reinterpret_cast<const float* const volatile*>(voice + 0x14);
            }
            if (position) {
                auto** table = buffer->table;
                reinterpret_cast<SetMode>(table[16])(storage);
                table = buffer->table;
                reinterpret_cast<SetVector>(table[11])(storage, nullptr, position);
                table = buffer->table;
                reinterpret_cast<SetVector>(table[12])(storage, nullptr, position + 3);
                voice = static_cast<std::uint8_t*>(buffer->voice);
                auto* source = *reinterpret_cast<std::uint8_t* const volatile*>(voice + 8);
                if (source) {
                    float distance;
                    __asm {
                        mov eax, source
                        fld dword ptr [eax + 0ch]
                    }
                    table = buffer->table;
                    __asm { fstp distance }
                    reinterpret_cast<SetScalar>(table[13])(storage, nullptr, distance);
                }
            } else {
                auto** table = buffer->table;
                reinterpret_cast<SetMode>(table[15])(storage);
            }
        }
    }
    auto** table = buffer->table;
    using Process = std::uint8_t (__fastcall*)(void*);
    if (reinterpret_cast<Process>(table[17])(storage) && buffer->looping) {
        std::uint16_t status;
        __asm {
            mov eax, buffer
            fld dword ptr [eax + 8]
            fcomp dword ptr [track_zero_006ea454]
            fnstsw ax
            mov status, ax
        }
        if ((status & 0x4400) != 0x4000) {
            table = buffer->table;
            if (reinterpret_cast<SetScalar>(table[8])(storage, nullptr, 0)) buffer->volume = 0;
        }
    }
}

} // namespace detail

void __fastcall update_audio_buffer_voice_006c46d0(void* storage) {
    detail::update_audio_buffer_voice(storage, audio_channel_gain_00a57330, audio_spatial_fade_00748428);
}

}
