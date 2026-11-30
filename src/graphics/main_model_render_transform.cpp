#include "main_model_render_transform.h"
#include "main_model_render_preparation.h"
#include "core/game_server_track_initialize.h"
#include "core/game_server_track_notify_gates.h"
#include "core/game_server_track_response.h"
#include "core/session_model_geometry.h"
#include "core/x87_integer.h"
#include "core/x87_trig.h"
#include "menus/audio_backend_dispatch.h"
#include "menus/audio_buffer_layout.h"
#include "menus/audio_tick.h"
#include <cstddef>

#pragma STDC FENV_ACCESS ON

#if defined(NR2003_SERVER_MODEL_RENDER_TRANSFORM)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
long double __cdecl track_position_wrap_00516b1a(std::uint32_t);
void __cdecl write_track_position_005f53e0(void*, const void*);
#else
namespace nr2003::network {
namespace render_transform_abi {
long double __cdecl wrap(std::uint32_t) __asm__("?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");
}
#endif

namespace {
using Word = std::uint32_t;
using core::binding_load_float;
using core::binding_store_float;

template<class T>
volatile T& field(const void* object, unsigned offset = 0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

void* address(const void* object, unsigned offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

#if defined(NR2003_SERVER_MODEL_RENDER_TRANSFORM)
constexpr auto* server_cell(Word address) { return server_zero_state_00760000 + (address - 0x760000u); }
constexpr auto* sample_scale = server_cell(0x00c1105c);
constexpr auto* limits_low = server_cell(0x00c52418);
constexpr auto* limits_high = server_cell(0x00c52428);
constexpr auto* corners = server_cell(0x00c52438);
constexpr auto wrap = track_position_wrap_00516b1a;
constexpr auto convert = write_track_position_005f53e0;
void* notification_rows() { return server_cell(0x00b8e290); } // 007483E0 points here.
#else
constexpr auto* sample_scale = model_render_scale_00c11fec;
constexpr auto* limits_low = model_render_minimum_00c533a8;
constexpr auto* limits_high = model_render_maximum_00c533b8;
constexpr auto* corners = model_render_points_00c533c8;
constexpr auto wrap = render_transform_abi::wrap;
constexpr auto convert = core::write_track_position_005f58d0;
void* notification_rows() { return field<void*>(core::track_notify_rows_00749378); }
#endif

long double add(long double value, const volatile float& operand) {
    __asm__ volatile("fadds %1" : "+t"(value) : "m"(operand));
    return value;
}

long double subtract(long double value, const volatile float& operand) {
    __asm__ volatile("fsubs %1" : "+t"(value) : "m"(operand));
    return value;
}

unsigned compare(long double value, const volatile float& operand) {
    unsigned short status;
    __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(value), "m"(operand) : "st");
    return status;
}

bool less(unsigned status) { return (status & 0x500u) == 0x100u; }
bool greater(unsigned status) { return (status & 0x4100u) == 0; }

long double limit(long double value, unsigned offset) {
    auto& low = field<float>(limits_low, offset);
    auto& high = field<float>(limits_high, offset);
    if (less(compare(value, low))) return binding_load_float(low);
    if (greater(compare(value, high))) return binding_load_float(high);
    return value;
}

struct Scratch {
    float delta[3];
    Word row;
    float sample;
    float point[3];
    float direction[3];
    std::uint8_t converted[0x58];
};
static_assert(offsetof(Scratch, converted) == 0x2c && sizeof(Scratch) == 0x84);
}

// Main 00564BE0 / Server 005646F0 clamp four projected wheel heights.
__declspec(noinline) void __cdecl
#if defined(NR2003_SERVER_MODEL_RENDER_TRANSFORM)
transform_model_render_frame_005646f0(
#else
transform_model_render_frame_00564be0(
#endif
    void* output, void* frame_arg) {
    void* const frame = frame_arg;
    void* const volatile& output_slot = output;
    void* const volatile& frame_slot = frame_arg;
    Scratch scratch;
    const auto wrapped = wrap(field<Word>(frame, 0x3c));
    binding_store_float(&scratch.sample, binding_load_float(field<float>(sample_scale)) * wrapped);
    core::binding_store_rounded_integer(scratch.row, binding_load_float(scratch.sample));
    const Word row_offset = scratch.row * 28;
    const auto* rows = notification_rows();
    auto& lateral = field<float>(frame, 0x40);
    const auto edge = [&](unsigned offset) -> long double {
        return binding_load_float(field<float>(field<void*>(rows, offset), row_offset + 0x14));
    };
    const auto* matrix = static_cast<const float*>(address(frame, 0x58));

    // The two vector helpers match byte for byte in both images.
    if (less(compare(edge(4), lateral)) && greater(compare(edge(8), lateral))) {
        binding_store_float(scratch.delta, subtract(binding_load_float(field<float>(frame, 0x18)), field<float>(frame)));
        binding_store_float(scratch.delta + 1, subtract(binding_load_float(field<float>(frame, 0x1c)), field<float>(frame, 4)));
        binding_store_float(scratch.delta + 2, subtract(binding_load_float(field<float>(frame, 0x30)), field<float>(frame, 8)));
        menus::transform_listener_vector_005f6dc0(scratch.delta, matrix, scratch.delta);
        menus::transform_listener_vector_005f6dc0(scratch.direction, matrix,
            static_cast<const float*>(address(frame, 0x24)));
        void* const target = output_slot;
        for (unsigned i = 0; i != 4; ++i) {
            const auto* point = corners + i * 12;
            const auto x = subtract(binding_load_float(scratch.delta[0]), field<float>(point));
            const auto y = subtract(binding_load_float(scratch.delta[1]), field<float>(point, 4));
            const auto z = subtract(binding_load_float(scratch.delta[2]), field<float>(point, 8));
            const auto pitch = binding_load_float(scratch.direction[1]) * y;
            const auto height = binding_load_float(scratch.direction[2]) * z;
            const auto roll = binding_load_float(scratch.direction[0]) * x;
            binding_store_float(address(target, i * 4), limit(pitch + height + roll, i * 4));
        }
        return;
    }

    for (unsigned i = 0; i != 4; ++i) {
        menus::transform_audio_voice_vector_005f6d20(scratch.point, matrix,
            reinterpret_cast<const float*>(corners + i * 12));
        const auto* translation = frame_slot;
        const auto x = add(binding_load_float(scratch.point[0]), field<float>(translation));
        const auto y = add(binding_load_float(scratch.point[1]), field<float>(translation, 4));
        const auto z = add(binding_load_float(scratch.point[2]), field<float>(translation, 8));
        binding_store_float(scratch.point, x);
        binding_store_float(scratch.point + 1, y);
        binding_store_float(scratch.point + 2, z);
        field<Word>(scratch.converted, 0x54) = field<Word>(frame, 0x54);
        convert(scratch.converted, scratch.point);
        const auto height = subtract(binding_load_float(field<float>(scratch.converted, 0x30)), scratch.point[2]);
        binding_store_float(address(output_slot, i * 4), limit(height, i * 4));
    }
}

namespace {
#if defined(NR2003_SERVER_MODEL_RENDER_TRANSFORM)
constexpr auto* limit_scale = &model_render_scale_006f4d00;
constexpr auto* limit_extent = &model_render_extent_006ed584;
constexpr auto* limit_baseline = &session_response_baseline_006ed5e0;
#else
constexpr auto* limit_scale = model_render_constant_006f5d00;
constexpr auto* limit_extent = preparation_literal_006ee584;
constexpr auto* limit_baseline = core::track_response_baseline_006ee5e0;
#endif

template<bool Upper>
__attribute__((always_inline)) inline void initialize_render_limits() {
    using Dword = std::uint8_t[4];
    auto* const lanes = reinterpret_cast<volatile Dword*>(Upper ? limits_high : limits_low);
    // Subtract the two products in x87 precision; each lane narrows directly from ST0.
    __asm__ volatile(
        "flds %[scale]\n\t"
        "fmuls %[extent]\n\t"
        "flds %[scale]\n\t"
        "fmuls %[baseline]\n\t"
        ".intel_syntax noprefix\n\t"
        "fsubp st(1), st(0)\n\t"
        ".att_syntax prefix\n\t"
        ".if %c[upper]\n\t"
        "fadds %[margin]\n\t"
        ".else\n\t"
        "fsubs %[margin]\n\t"
        ".endif\n\t"
        "fsts %[lane0]\n\t"
        "fsts %[lane1]\n\t"
        "fsts %[lane2]\n\t"
        "fstps %[lane3]"
        : [lane0] "=m"(lanes[0]), [lane1] "=m"(lanes[1]),
          [lane2] "=m"(lanes[2]), [lane3] "=m"(lanes[3])
        : [scale] "m"(*reinterpret_cast<const Dword*>(limit_scale)),
          [extent] "m"(*reinterpret_cast<const Dword*>(limit_extent)),
          [baseline] "m"(*reinterpret_cast<const Dword*>(limit_baseline)),
          [margin] "m"(menus::audio_fade_step_006ea4cc), [upper] "i"(Upper)
        : "st", "st(1)");
}
}
}

#if defined(NR2003_SERVER_MODEL_RENDER_TRANSFORM)
namespace nr2003::server {
void __cdecl cpp_initializer_00562420() { initialize_render_limits<false>(); }
void __cdecl cpp_initializer_00562470() { initialize_render_limits<true>(); }
}
#else
namespace nr2003::core {
void __cdecl cpp_initializer_00562910() { network::initialize_render_limits<false>(); }
void __cdecl cpp_initializer_00562960() { network::initialize_render_limits<true>(); }
}
#endif
