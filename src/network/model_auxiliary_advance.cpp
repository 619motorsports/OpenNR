#include "model_auxiliary_math.h"
#include "communication.h"
#include "discovery_configuration.h"
#include "core/game_server_session_step.h"
#include "core/game_server_frame_decode.h"
#include "core/game_server_track_initialize.h"
#include "physics/track_coordinates.h"
#include "core/game_background.h"
#include "core/task_scheduler.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network::auxiliary_detail {
using nr::physics::track_half_006ea44c;
using nr::physics::track_three_halves_006ea494;
using nr2003::core::forward_track_position_005f5a30;
using nr2003::core::write_track_quaternion_005f5a60;
using nr2003::core::set_track_velocity_005f5ac0;
using Byte = std::uint8_t;
volatile std::uint32_t& word(void* base, unsigned offset) {
    return *reinterpret_cast<volatile std::uint32_t*>(static_cast<Byte*>(base) + offset);
}
volatile std::uint8_t& byte(void* base, unsigned offset) {
    return *reinterpret_cast<volatile std::uint8_t*>(static_cast<Byte*>(base) + offset);
}
void copy_frame_words(void* destination, const void* source) {
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    auto* input = static_cast<const volatile std::uint32_t*>(source);
    for (unsigned i = 0; i < 38; ++i) output[i] = input[i];
}
void add_vector(void* output, const void* left, const void* right) {
    __asm {
        mov eax, output
        mov ebx, left
        mov ecx, right
        fld dword ptr [ebx]
        fadd dword ptr [ecx]
        fld dword ptr [ebx + 4]
        fadd dword ptr [ecx + 4]
        fld dword ptr [ebx + 8]
        fadd dword ptr [ecx + 8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]
    }
}
void scale_vector(void* output, const void* vector, const volatile std::uint32_t* factor) {
    __asm {
        mov eax, output
        mov ecx, vector
        mov edx, factor
        fld dword ptr [edx]
        fmul dword ptr [ecx]
        fstp dword ptr [eax]
        fld dword ptr [edx]
        fmul dword ptr [ecx + 4]
        fstp dword ptr [eax + 4]
        fld dword ptr [edx]
        fmul dword ptr [ecx + 8]
        fstp dword ptr [eax + 8]
    }
}
void orientation(void* output, Byte* quaternion, Byte* angular,
    const volatile std::uint32_t* elapsed, float* vector, float* derivative, float* integrated) {
    __asm {
        mov eax, elapsed
        mov ecx, angular
        mov edx, vector
        fld dword ptr [eax]
        fmul dword ptr [track_half_006ea44c]
        fld st(0)
        fmul dword ptr [ecx]
        fstp dword ptr [edx]
        fld st(0)
        fmul dword ptr [ecx + 4]
        fstp dword ptr [edx + 4]
        fmul dword ptr [ecx + 8]
        fstp dword ptr [edx + 8]
    }
    auxiliary_quaternion_delta_005f7150(derivative, quaternion, vector);
    __asm {
        mov eax, integrated
        mov ecx, derivative
        mov edx, quaternion
        fld dword ptr [ecx]
        fadd dword ptr [edx]
        fstp dword ptr [eax]
        fld dword ptr [ecx + 4]
        fadd dword ptr [edx + 4]
        fstp dword ptr [eax + 4]
        fld dword ptr [ecx + 8]
        fadd dword ptr [edx + 8]
        fstp dword ptr [eax + 8]
        fld dword ptr [ecx + 0ch]
        fadd dword ptr [edx + 0ch]
        fstp dword ptr [eax + 0ch]
    }
    normalize_auxiliary_quaternion_005f6ff0(integrated);
    write_track_quaternion_005f5a60(output, integrated);
}
void correct_height(Byte* auxiliary, Byte* frame, float* first, float* second,
    volatile std::uint32_t* incoming, bool final_frame) {
    __asm {
        mov eax, frame
        mov ecx, auxiliary
        mov edx, second
        mov ebx, incoming
        fld dword ptr [eax + 8]
        fsub dword ptr [eax + 020h]
        cmp final_frame, 0
        jne final_homes
        mov [ebx], edx
        jmp homes_ready
    final_homes:
        mov [ebx + 4], edx
        mov [ebx], eax
    homes_ready:
        fmul dword ptr [eax + 02ch]
        fsubr dword ptr [ecx + 0c0h]
        fld st(0)
        fmul dword ptr [eax + 024h]
        fstp dword ptr [edx]
        fld st(0)
        fmul dword ptr [eax + 028h]
        fstp dword ptr [edx + 4]
        fmul dword ptr [eax + 02ch]
        fstp dword ptr [edx + 8]
    }
    add_vector(first, frame, second);
    forward_track_position_005f5a30(frame, first);
}
}

namespace nr2003::core {
// NR2003.exe 005A0B60, 2,180 bytes. The incoming tick and step words become native scratch outputs.
void __thiscall ServerStepAuxiliary::advance_005a0b60(std::uint32_t, std::uint32_t) {
    using namespace network;
    using namespace network::auxiliary_detail;
    auto* auxiliary = reinterpret_cast<Byte*>(this);
    volatile std::uint32_t* incoming;
    __asm { lea eax, [ebp + 8]
        mov incoming, eax }
    float first[3], second[3], derivative[4], integrated[4];
    if ((byte(auxiliary, 0x324) & 1u) == 0) {
        word(auxiliary, 0x268) = 0;
        return;
    }
    const auto distance = difference10_005ceb90(incoming[0], word(auxiliary, 0x314));
    const auto initial_flags = word(auxiliary, 0x324);
    if ((initial_flags & 0x20u) != 0) {
        const auto selected = selected_server_model_0055ab00();
        if (word(auxiliary, 0x270) == static_cast<std::uint32_t>(selected)) {
            if ((byte(auxiliary, 0x324) & 0x10u) == 0) {
                copy_auxiliary_frame_005f6070(auxiliary + 0xcc, auxiliary + 4);
                word(auxiliary, 0x324) = word(auxiliary, 0x324) | 0x10u;
            } else copy_frame_words(auxiliary + 0xcc, auxiliary + 0x164);
            if (distance == 0) {
                word(auxiliary, 0x278) = 0x3f800000u;
                copy_frame_words(auxiliary + 0x164, auxiliary + 4);
                word(auxiliary, 0x268) = 0;
                return;
            }
            if (distance >= -36 && distance <= 36) {
                __asm {
                    mov eax, incoming
                    lea ecx, first
                    fild distance
                    fmul dword ptr [eax + 4]
                    mov [eax + 4], ecx
                    fstp dword ptr [eax]
                }
                scale_vector(first, auxiliary + 0x9c, incoming);
                add_vector(first, auxiliary + 4, first);
                forward_track_position_005f5a30(auxiliary + 0x164, first);
                orientation(auxiliary + 0x164, auxiliary + 0x80, auxiliary + 0xa8,
                    incoming, first, derivative, integrated);
                set_track_velocity_005f5ac0(reinterpret_cast<std::uintptr_t>(auxiliary + 0x164), auxiliary + 0x9c, auxiliary + 0xa8);
                word(auxiliary, 0x278) = 0x3f800000u;
                word(auxiliary, 0x268) = 0;
                return;
            }
        } else if (in_server_005f8890() && nr::physics::get_model_record_004f5970(word(auxiliary, 0x270))[0x59b] != 0 && distance == 0) {
            const auto flags = word(auxiliary, 0x324);
            if ((flags & 8u) != 0) {
                if ((flags & 0x10u) == 0) {
                    copy_auxiliary_frame_005f6070(auxiliary + 0xcc, auxiliary + 0x164);
                    word(auxiliary, 0x324) = word(auxiliary, 0x324) | 0x10u;
                } else if (word(auxiliary, 0x268) == 0)
                    copy_auxiliary_frame_005f6070(auxiliary + 0xcc, auxiliary + 0x164);
            }
            const auto copied_flags = word(auxiliary, 0x324);
            copy_frame_words(auxiliary + 0x164, auxiliary + 4);
            word(auxiliary, 0x324) = copied_flags | 8u;
            word(auxiliary, 0x278) = 0x3f800000u;
            word(auxiliary, 0x268) = 0;
            return;
        }
        nr::physics::initialize_model_aux_0059fa90(auxiliary);
        word(auxiliary, 0x278) = 0x3f800000u;
        word(auxiliary, 0x268) = 0;
        return;
    }
    if (distance < -36 || distance > 36) {
        nr::physics::initialize_model_aux_0059fa90(auxiliary);
        word(auxiliary, 0x268) = 0;
        return;
    }
    if ((initial_flags & 4u) != 0) {
        if ((initial_flags & 8u) != 0) {
            const auto separation = difference10_005ceb90(word(auxiliary, 0x314), word(auxiliary, 0x318));
            const auto limit = word(auxiliary, 0x320);
            if (separation > static_cast<std::int32_t>(limit)) word(auxiliary, 0x31c) = 0;
            else word(auxiliary, 0x31c) = word(auxiliary, 0x31c) + 1u;
            if ((byte(auxiliary, 0x324) & 0x10u) == 0) {
                copy_auxiliary_frame_005f6070(auxiliary + 0xcc, auxiliary + 0x27c);
                word(auxiliary, 0x324) = word(auxiliary, 0x324) | 0x10u;
            } else {
                const auto age = word(auxiliary, 0x31c);
                if (age == 0 || static_cast<std::int32_t>(age) > static_cast<std::int32_t>(limit + static_cast<std::uint32_t>(distance))) {
                    copy_auxiliary_frame_005f6070(auxiliary + 0xcc, auxiliary + 0x27c);
                    using Callback = void (__thiscall*)(void*, std::uint32_t);
                    const auto index = word(auxiliary, 0x270);
                    const auto table = word(auxiliary, 0);
                    const auto method = word(reinterpret_cast<void*>(table), 0);
                    reinterpret_cast<Callback>(method)(auxiliary, index);
                } else if (word(auxiliary, 0x268) == 0)
                    copy_auxiliary_frame_005f6070(auxiliary + 0xcc, auxiliary + 0x164);
            }
        }
        if (distance == 0) copy_frame_words(auxiliary + 0x27c, auxiliary + 4);
        else {
            __asm {
                mov eax, incoming
                mov ecx, auxiliary
                lea edx, second
                fild distance
                fld dword ptr [track_half_006ea44c]
                fmul st(0), st(1)
                fadd dword ptr [ecx + 0c4h]
                fmul dword ptr [eax + 4]
                fxch st(1)
                fmul dword ptr [eax + 4]
                fstp dword ptr [eax]
                fld st(0)
                fmul dword ptr [ecx + 0b4h]
                fstp dword ptr [edx]
                fld st(0)
                fmul dword ptr [ecx + 0b8h]
                fstp dword ptr [edx + 4]
                fmul dword ptr [ecx + 0bch]
                fstp dword ptr [edx + 8]
            }
            add_vector(first, auxiliary + 0x9c, second);
            scale_vector(first, first, incoming);
            add_vector(first, auxiliary + 4, first);
            forward_track_position_005f5a30(auxiliary + 0x27c, first);
            orientation(auxiliary + 0x27c, auxiliary + 0x80, auxiliary + 0xa8,
                incoming, first, derivative, integrated);
        }
        set_track_velocity_005f5ac0(reinterpret_cast<std::uintptr_t>(auxiliary + 0x27c), auxiliary + 0x9c, auxiliary + 0xa8);
        correct_height(auxiliary, auxiliary + 0x27c, first, second, incoming, false);
        const auto age = word(auxiliary, 0x31c);
        if (age == 0 || static_cast<std::int32_t>(age) > static_cast<std::int32_t>(word(auxiliary, 0x320) + static_cast<std::uint32_t>(distance)))
            copy_frame_words(auxiliary + 0x164, auxiliary + 0x27c);
        else {
            scale_vector(first, auxiliary + 0xd8, incoming + 1);
            add_vector(first, auxiliary + 0xcc, first);
            forward_track_position_005f5a30(auxiliary + 0x164, first);
            orientation(auxiliary + 0x164, auxiliary + 0x148, auxiliary + 0x158,
                incoming + 1, first, derivative, integrated);
            set_track_velocity_005f5ac0(reinterpret_cast<std::uintptr_t>(auxiliary + 0x164), auxiliary + 0xd8, auxiliary + 0x158);
            correct_height(auxiliary, auxiliary + 0x164, first, second, incoming, true);
        }
        word(auxiliary, 0x324) = word(auxiliary, 0x324) | 8u;
    }
    if (distance <= 1) {
        __asm {
            mov eax, auxiliary
            fld dword ptr [track_half_006ea44c]
            mov dword ptr [eax + 0268h], 0
            fstp dword ptr [eax + 0278h]
        }
        return;
    }
    std::uint32_t temporary, estimate;
    __asm {
        mov eax, auxiliary
        fild distance
        mov dword ptr [eax + 0268h], 0
        fmul dword ptr [discovery_minimum_interval_006e9804]
        fstp temporary
        mov ecx, 0be7ffffdh
        mov edx, temporary
        fld temporary
        fmul dword ptr [track_half_006ea44c]
        sub ecx, edx
        shr ecx, 1
        mov estimate, ecx
        fld estimate
        fmul estimate
        fmul st(0), st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul estimate
        fld st(0)
        fmul st(0), st(1)
        fmulp st(2), st(0)
        fxch st(1)
        fsubr dword ptr [track_three_halves_006ea494]
        fmul st(0), st(1)
        fxch st(1)
        fstp st(0)
        fstp dword ptr [eax + 0278h]
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
