#include "model_auxiliary_math.h"
#include "communication.h"
#include "core/game_server_session_step.h"
#include "core/game_server_frame_decode.h"
#include "core/game_server_track_initialize.h"
#include "core/game_background.h"
#include "core/task_scheduler.h"

#if !defined(NR2003_EXTENDED_X87)
#error The auxiliary advance path requires the extended x87 rule.
#endif
#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

#if defined(NR2003_SERVER_AUXILIARY)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
bool __cdecl in_server_005f83a0();
void* __fastcall reset_model_aux_0059f5a0(void*);
void __cdecl write_track_position_005f53e0(void*, const void*);
}
#endif

namespace nr2003::network::auxiliary_detail {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using namespace auxiliary_fp;
using core::write_track_quaternion_005f5a60;
using core::set_track_velocity_005f5ac0;

Word address(const void* base) { return reinterpret_cast<std::uintptr_t>(base); }
volatile Word& word(void* base, unsigned offset) { return field<Word>(base, offset)->value; }
volatile Byte& byte(void* base, unsigned offset) { return field<Byte>(base, offset)->value; }

#if defined(NR2003_SERVER_AUXILIARY)
constexpr Byte* server_cell(Word original) {
    return server::server_zero_state_00760000 + (original - 0x00760000);
}
Word selected_model() { return word(server_cell(0x00c05996), 0); } // 0055A610
bool in_physics_thread() { return server::in_server_005f83a0(); }
bool model_updated(Word index) { return byte(server_cell(0x00acbaa0 + index * 0x2214u), 0x59b) != 0; } // 004F5480
void reset_auxiliary(Byte* frame) { server::reset_model_aux_0059f5a0(frame); }
void forward_position(Byte* frame, const float* vector) { server::write_track_position_005f53e0(frame, vector); }
#else
Word selected_model() { return static_cast<Word>(core::selected_server_model_0055ab00()); }
bool in_physics_thread() { return core::in_server_005f8890(); }
bool model_updated(Word index) { return byte(nr::physics::get_model_record_004f5970(index), 0x59b) != 0; }
void reset_auxiliary(Byte* frame) { nr::physics::initialize_model_aux_0059fa90(frame); }
void forward_position(Byte* frame, const float* vector) { core::forward_track_position_005f5a30(frame, vector); }
#endif

void copy_frame_words(void* destination, const void* source) {
    auto* output = static_cast<volatile std::uint32_t*>(destination);
    auto* input = static_cast<const volatile std::uint32_t*>(source);
    for (unsigned i = 0; i < 38; ++i) output[i] = input[i];
}
void add_vector(float* output, const void* left, const void* right) {
    const auto x = add_float(read_float(left), right);
    const auto y = add_float(read_float(left, 4), right, 4);
    const auto z = add_float(read_float(left, 8), right, 8);
    store_float(output, 0, x);
    store_float(output, 4, y);
    store_float(output, 8, z);
}

void scale_vector(float* output, const void* vector, const volatile Word& factor) {
    for (unsigned offset = 0; offset != 12; offset += 4) {
        store_float(output, offset, multiply_float(read_float(&factor), vector, offset));
    }
}

void orientation(Byte* output, Byte* quaternion, Byte* angular, const volatile Word& elapsed,
    float* vector, float* derivative, float* integrated) {
    const auto half_step = read_float(&elapsed) * 0.5L;
    for (unsigned offset = 0; offset != 12; offset += 4) {
        store_float(vector, offset, multiply_float(half_step, angular, offset));
    }
    auxiliary_quaternion_delta_005f7150(derivative, quaternion, vector);
    for (unsigned offset = 0; offset != 16; offset += 4) {
        store_float(integrated, offset, add_float(read_float(derivative, offset), quaternion, offset));
    }
    normalize_auxiliary_quaternion_005f6ff0(integrated);
    write_track_quaternion_005f5a60(output, integrated);
}

void correct_height(Byte* auxiliary, Byte* frame, float* first, float* second,
    volatile Word& tick, volatile Word& step, bool final_frame) {
    const auto height = subtract_float(read_float(frame, 8), frame, 0x20);
    if (final_frame) {
        step = address(second);
        tick = address(frame);
    } else {
        tick = address(second);
    }
    const auto excess = subtract_from_float(multiply_float(height, frame, 0x2c), auxiliary, 0xc0);
    for (unsigned offset = 0; offset != 12; offset += 4) {
        store_float(second, offset, multiply_float(excess, frame, 0x24 + offset));
    }
    add_vector(first, frame, second);
    forward_position(frame, first);
}

// Main 005A0B60 / Server 005A0670 reuse the tick and step slots for scratch.
void advance(Byte* auxiliary, volatile Word& tick, volatile Word& step) {
    float first[3], second[3], derivative[4], integrated[4];
    if ((byte(auxiliary, 0x324) & 1u) == 0) {
        word(auxiliary, 0x268) = 0;
        return;
    }
    const auto distance = difference10_005ceb90(tick, word(auxiliary, 0x314));
    const auto initial_flags = word(auxiliary, 0x324);
    if ((initial_flags & 0x20u) != 0) {
        const auto selected = selected_model();
        if (word(auxiliary, 0x270) == selected) {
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
                const auto elapsed = multiply_float(distance, &step);
                step = address(first);
                store_float(&tick, 0, elapsed);
                scale_vector(first, auxiliary + 0x9c, tick);
                add_vector(first, auxiliary + 4, first);
                forward_position(auxiliary + 0x164, first);
                orientation(auxiliary + 0x164, auxiliary + 0x80, auxiliary + 0xa8,
                    tick, first, derivative, integrated);
                set_track_velocity_005f5ac0(reinterpret_cast<std::uintptr_t>(auxiliary + 0x164), auxiliary + 0x9c, auxiliary + 0xa8);
                word(auxiliary, 0x278) = 0x3f800000u;
                word(auxiliary, 0x268) = 0;
                return;
            }
        } else if (in_physics_thread() && model_updated(word(auxiliary, 0x270)) && distance == 0) {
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
        reset_auxiliary(auxiliary);
        word(auxiliary, 0x278) = 0x3f800000u;
        word(auxiliary, 0x268) = 0;
        return;
    }
    if (distance < -36 || distance > 36) {
        reset_auxiliary(auxiliary);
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
            const auto ticks = static_cast<long double>(distance);
            const auto acceleration = multiply_float(add_float(0.5L * ticks, auxiliary, 0xc4), &step);
            store_float(&tick, 0, multiply_float(ticks, &step));
            for (unsigned offset = 0; offset != 12; offset += 4) {
                store_float(second, offset, multiply_float(acceleration, auxiliary, 0xb4 + offset));
            }
            add_vector(first, auxiliary + 0x9c, second);
            scale_vector(first, first, tick);
            add_vector(first, auxiliary + 4, first);
            forward_position(auxiliary + 0x27c, first);
            orientation(auxiliary + 0x27c, auxiliary + 0x80, auxiliary + 0xa8,
                tick, first, derivative, integrated);
        }
        set_track_velocity_005f5ac0(reinterpret_cast<std::uintptr_t>(auxiliary + 0x27c), auxiliary + 0x9c, auxiliary + 0xa8);
        correct_height(auxiliary, auxiliary + 0x27c, first, second, tick, step, false);
        const auto age = word(auxiliary, 0x31c);
        if (age == 0 || static_cast<std::int32_t>(age) > static_cast<std::int32_t>(word(auxiliary, 0x320) + static_cast<std::uint32_t>(distance)))
            copy_frame_words(auxiliary + 0x164, auxiliary + 0x27c);
        else {
            scale_vector(first, auxiliary + 0xd8, step);
            add_vector(first, auxiliary + 0xcc, first);
            forward_position(auxiliary + 0x164, first);
            orientation(auxiliary + 0x164, auxiliary + 0x148, auxiliary + 0x158,
                step, first, derivative, integrated);
            set_track_velocity_005f5ac0(reinterpret_cast<std::uintptr_t>(auxiliary + 0x164), auxiliary + 0xd8, auxiliary + 0x158);
            correct_height(auxiliary, auxiliary + 0x164, first, second, tick, step, true);
        }
        word(auxiliary, 0x324) = word(auxiliary, 0x324) | 8u;
    }
    if (distance <= 1) {
        word(auxiliary, 0x268) = 0;
        word(auxiliary, 0x278) = 0x3f000000u;
        return;
    }
    word(auxiliary, 0x268) = 0;
    const volatile float scaled = static_cast<float>(static_cast<long double>(distance) * 4.0L);
    const auto bits = field<Word>(&scaled)->value;
    const auto half = static_cast<long double>(scaled) * 0.5L;
    const auto seed_bits = (0xbe7ffffdu - bits) >> 1;
    const auto seed = static_cast<long double>(__builtin_bit_cast(float, seed_bits));
    const auto first_pass = (1.5L - (seed * seed) * half) * seed;
    const auto second_pass = (1.5L - (first_pass * first_pass) * half) * first_pass;
    store_float(auxiliary, 0x278, second_pass);
}
}
}

#if defined(NR2003_SERVER_AUXILIARY)
namespace nr2003::server {
__declspec(noinline) void __fastcall advance_replay_auxiliary_005a0670(
    void* object, void*, std::uint32_t tick, std::uint32_t step) {
    network::auxiliary_detail::advance(static_cast<std::uint8_t*>(object), tick, step);
}
}
#else
namespace nr2003::core {
__declspec(noinline) void __thiscall ServerStepAuxiliary::advance_005a0b60(std::uint32_t tick, std::uint32_t step) {
    network::auxiliary_detail::advance(reinterpret_cast<std::uint8_t*>(this), tick, step);
}
}
#endif
