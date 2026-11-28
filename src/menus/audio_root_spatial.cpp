#include "audio_root.h"
#include "audio_buffer_layout.h"
#include "../core/crt_curve_math.h"
#include "../core/platform_input.h"
#include "../physics/track_coordinates.h"

#include <cstring>

namespace nr2003::server {
extern unsigned char server_zero_state_00760000[0x84f000];
float __cdecl spatial_direction_gain_004f3185(const volatile float*, float);
}

namespace nr2003::menus {

namespace {

template<bool Server>
void update_audio_root_spatial_voice(AudioRoot* root, void** input, const float* gains) {
    using nr::physics::track_one_006e97d8;
    using nr::physics::track_zero_006ea454;
    using nr2003::core::input_span_threshold_006e9824;
    using nr2003::core::crt_x87_pow_006c5c40;
    auto* voice = static_cast<std::uint8_t*>(*static_cast<void* const volatile*>(input));
    auto* listener = static_cast<volatile AudioRoot*>(root)->listener;
    auto* base_volume = voice + 0x20;
    auto* position = *reinterpret_cast<const float* const volatile*>(voice + 0x14e);
    if (!position && !*reinterpret_cast<volatile std::uint8_t*>(voice + 0x152)) {
        position = *reinterpret_cast<const float* const volatile*>(voice + 0x14);
    }
    auto* velocity_pose = *reinterpret_cast<const float* const volatile*>(voice + 0x14e);
    if (!velocity_pose && !*reinterpret_cast<volatile std::uint8_t*>(voice + 0x152)) {
        velocity_pose = *reinterpret_cast<const float* const volatile*>(voice + 0x14);
    }
    float maximum_distance;
    if (*reinterpret_cast<void* const volatile*>(voice + 8)) {
        auto* source = *reinterpret_cast<void* const volatile*>(voice + 8);
        __asm {
            mov eax, source
            fld dword ptr [eax + 0ch]
        }
    } else {
        __asm {
            fld dword ptr [track_zero_006ea454]
        }
    }
    __asm { fstp maximum_distance }
    float distance, delta_y, normalized[3], transformed[3];
    float direction_gain = 1;
    // Keep the extended deltas and original normalization order.
    __asm {
        mov ecx, position
        mov eax, listener
        fld dword ptr [ecx]
        fsub dword ptr [eax]
        fld dword ptr [ecx + 4]
        fsub dword ptr [eax + 4]
        fstp delta_y
        fld dword ptr [ecx + 8]
        fsub dword ptr [eax + 8]
        fld st(0)
        fmul st(0), st(1)
        fld delta_y
        fmul delta_y
        faddp st(1), st(0)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fsqrt
        fst distance
        fcomp qword ptr [audio_volume_threshold_006f3c68]
        fnstsw ax
        and eax, 4100h
        jnz zero_direction
        fld dword ptr [track_one_006e97d8]
        fdiv distance
        fxch st(2)
        fmul st(0), st(2)
        fstp dword ptr [normalized]
        fld delta_y
        fmul st(0), st(2)
        fstp dword ptr [normalized + 4]
        fmul st(0), st(1)
        fstp dword ptr [normalized + 8]
        jmp direction_done
    zero_direction:
        fstp st(0)
        mov dword ptr [normalized], 0
        mov dword ptr [normalized + 4], 0
        mov dword ptr [normalized + 8], 0
    direction_done:
        fstp st(0)
    }
    transform_listener_vector_005f6dc0(transformed, listener + 22, normalized);
    std::uint16_t status;
    __asm {
        mov eax, root
        fld dword ptr [eax + 10h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        mov status, ax
    }
    if (!(status & 0x4100)) {
        __asm {
            fld distance
            fcomp dword ptr [audio_percent_scale_006ea4a4]
            fnstsw ax
            mov status, ax
        }
        if (!(status & 0x4100)) {
            std::uint32_t absolute_bits;
            std::memcpy(&absolute_bits, transformed, 4);
            absolute_bits &= 0x7fffffff;
            float absolute;
            std::memcpy(&absolute, &absolute_bits, 4);
            __asm {
                fld absolute
                fcomp dword ptr [audio_percent_scale_006ea4a4]
                fnstsw ax
                mov status, ax
            }
            if (!(status & 0x4100)) {
                if constexpr (Server) {
                    direction_gain = server::spatial_direction_gain_004f3185(
                        reinterpret_cast<const volatile float*>(reinterpret_cast<const std::uint8_t*>(root) + 0x10),
                        absolute);
                } else {
                    __asm {
                        fld absolute
                        mov eax, root
                        fld dword ptr [eax + 10h]
                        fmul dword ptr [audio_direction_power_006f1624]
                        call crt_x87_pow_006c5c40
                        fmul qword ptr [audio_direction_scale_006f3c60]
                        fadd qword ptr [audio_direction_floor_006f3c58]
                        fstp direction_gain
                    }
                }
            } else {
                const std::uint32_t floor = 0x3ba3d70a;
                std::memcpy(&direction_gain, &floor, 4);
            }
        }
    }
    __asm {
        fld distance
        fcomp maximum_distance
        fnstsw ax
        mov status, ax
    }
    bool attenuate = (status & 0x0500) != 0x0100;
    if (attenuate) {
        __asm {
            fld distance
            fcomp dword ptr [track_one_006e97d8]
            fnstsw ax
            mov status, ax
        }
        attenuate = !(status & 0x4100);
    }
    if (attenuate) {
        __asm {
            fld maximum_distance
            fdiv distance
            fld st(0)
            fmulp st(1), st(0)
        }
    } else {
        __asm { fld dword ptr [track_one_006e97d8] }
    }
    voice = static_cast<std::uint8_t*>(*static_cast<void* const volatile*>(input));
    // Keep the live attenuation while the voice handle reloads.
    __asm {
        mov ecx, voice
        cmp byte ptr [ecx + 153h], 0
        je spatial_unity_gain
        fld direction_gain
        mov eax, root
        fmul dword ptr [eax + 0ch]
        jmp spatial_store_gain
    spatial_unity_gain:
        fld dword ptr [track_one_006e97d8]
    spatial_store_gain:
        fstp dword ptr [ecx + 3ch]
        mov edx, [ecx + 24h]
        mov eax, base_volume
        mov esi, gains
        fld dword ptr [esi + edx * 4]
        fmul dword ptr [ecx + 3ch]
        fmul st(0), st(1)
        fmul dword ptr [eax]
        fstp dword ptr [ecx + 2ch]
        fstp st(0)
        mov esi, listener
        mov edi, velocity_pose
        fld dword ptr [normalized + 8]
        fmul dword ptr [esi + 14h]
        fld dword ptr [normalized + 4]
        fmul dword ptr [esi + 10h]
        faddp st(1), st(0)
        fld dword ptr [normalized]
        fmul dword ptr [esi + 0ch]
        faddp st(1), st(0)
        fadd dword ptr [audio_sound_speed_006f3c50]
        fld dword ptr [normalized + 8]
        fmul dword ptr [edi + 14h]
        fld dword ptr [normalized + 4]
        fmul dword ptr [edi + 10h]
        faddp st(1), st(0)
        fld dword ptr [normalized]
        fmul dword ptr [edi + 0ch]
        faddp st(1), st(0)
        fadd dword ptr [audio_sound_speed_006f3c50]
        fdivp st(1), st(0)
        fstp dword ptr [ecx + 40h]
        fld distance
        fcomp dword ptr [input_span_threshold_006e9824]
        fnstsw ax
        mov status, ax
    }
    bool set_pan = !(status & 0x4100);
    if (set_pan) {
        __asm {
            fld dword ptr [transformed + 4]
            fld dword ptr [transformed]
            fabs
            fpatan
            fmul qword ptr [audio_pan_scale_006f3c48]
            fcom dword ptr [track_zero_006ea454]
            fnstsw ax
            mov status, ax
        }
        set_pan = (status & 0x4400) != 0x4000;
        if (!set_pan) __asm { fstp st(0) }
    }
    if (set_pan) {
        __asm {
            fdiv distance
            fld distance
            fsub dword ptr [input_span_threshold_006e9824]
            fmulp st(1), st(0)
            mov ecx, voice
            fstp dword ptr [ecx + 44h]
        }
    } else {
        *reinterpret_cast<volatile std::uint32_t*>(voice + 0x44) = 0;
    }
}
}

#if !defined(NR2003_SERVER_AUDIO)
void __fastcall update_audio_root_spatial_voice_004f3530(AudioRoot* root, void*, void** input) {
    update_audio_root_spatial_voice<false>(root, input, audio_channel_gain_00a57330);
}
#endif

}

#if defined(NR2003_SERVER_AUDIO)
namespace nr2003::server {

// Server 004F3040..004F32C1 uses private gains and the Server power routine.
void __fastcall update_audio_root_spatial_voice_004f3040(menus::AudioRoot* root, void*, void** input) {
    menus::update_audio_root_spatial_voice<true>(root, input,
        reinterpret_cast<const float*>(server_zero_state_00760000 + (0x00a563a0 - 0x00760000)));
}

}
#endif
