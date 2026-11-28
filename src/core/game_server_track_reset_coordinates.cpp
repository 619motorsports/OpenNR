#include "game_server_track_initialize.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384 && sizeof(void*) == 4);

#if defined(NR2003_SERVER_TRACK_RESET)
namespace nr2003::server {
void* __cdecl build_track_reset_axes_005f57f0(void*, void*, const void*);
long double __cdecl track_position_wrap_00516b1a(std::uint32_t);
extern const std::uint8_t track_child_update_speed_bias_006eee48[];
#else
namespace nr2003::core {
// Other Main callers still use the original void symbol and read ST0 directly.
long double __cdecl wrap_reset_position(std::uint32_t)
    __asm__("?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");
#endif

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using nr2003::core::binding_add_float;
using nr2003::core::binding_atan;
using nr2003::core::binding_load_float;
using nr2003::core::binding_multiply_float;
using nr2003::core::binding_store_float;

#if defined(NR2003_SERVER_TRACK_RESET)
constexpr auto build_axes = build_track_reset_axes_005f57f0;
constexpr auto wrap_reset_position = track_position_wrap_00516b1a;
constexpr auto* speed_scale = track_child_update_speed_bias_006eee48;
#else
constexpr auto build_axes = build_track_reset_axes_005f5ce0;
constexpr auto* speed_scale = track_child_update_speed_bias_006efe48;
#endif

#pragma pack(push, 1)
template<class T> struct __attribute__((may_alias)) PackedField { T value; };
#pragma pack(pop)

template<class T>
__forceinline const volatile T& field(const void* base, unsigned offset = 0) {
    return reinterpret_cast<const volatile PackedField<T>*>(static_cast<const Byte*>(base) + offset)->value;
}

__forceinline void store_word(void* base, unsigned offset, Word word) {
    reinterpret_cast<volatile PackedField<Word>*>(static_cast<Byte*>(base) + offset)->value = word;
}

__forceinline long double product(const void* left, unsigned i, const void* right, unsigned j) {
    return binding_multiply_float(binding_load_float(field<float>(left, i)), field<float>(right, j));
}

__forceinline long double scale_speed(long double value) {
    return binding_multiply_float(value, field<float>(speed_scale));
}
}

// Main 005F74A0 / Server 005F6FB0.
__declspec(noinline) void* __cdecl
#if defined(NR2003_SERVER_TRACK_RESET)
write_track_reset_angle_005f6fb0
#else
write_track_reset_angle_005f74a0
#endif
(void* output_arg, const void* basis_arg) {
    // Keep the physical stack words live for callers in this translation unit.
    __asm__ volatile("" : : "m"(output_arg), "m"(basis_arg));
    auto* const homes = static_cast<const Byte*>(__builtin_frame_address(0)) + 8;
    const auto* const basis = field<const void*>(homes, 4);
    const auto y = binding_load_float(field<float>(basis, 0x0c));
    const auto x = binding_load_float(field<float>(basis));
    const auto angle = binding_atan(y, x);
    auto* const output = field<void*>(homes);
    binding_store_float(output, angle);
    return output;
}

// Main 0051E1C0 / Server 0051DCD0.
__declspec(noinline) void* __cdecl
#if defined(NR2003_SERVER_TRACK_RESET)
write_track_reset_coordinates_0051dcd0
#else
write_track_reset_coordinates_0051e1c0
#endif
(void* frame_arg, Word height_arg, void* distance_arg, void* lateral_arg,
 void* height_out_arg, void* angle_arg, void* along_speed_arg, void* across_speed_arg,
 void* normal_speed_arg, void* final_speed_arg, void* axis_arg, void* across_arg) {
    __asm__ volatile("" : : "m"(frame_arg), "m"(height_arg), "m"(distance_arg), "m"(lateral_arg),
                     "m"(height_out_arg), "m"(angle_arg), "m"(along_speed_arg), "m"(across_speed_arg),
                     "m"(normal_speed_arg), "m"(final_speed_arg), "m"(axis_arg), "m"(across_arg));
    // Read each output at its native stack slot and time.
    auto* const homes = static_cast<const Byte*>(__builtin_frame_address(0)) + 8;
    const auto out = [homes](unsigned index) { return field<void*>(homes, index * sizeof(Word)); };
    auto* const across = out(11);
    const auto* const frame = static_cast<const Byte*>(out(0));
    auto* const axis = out(10);
    const auto* const normal = frame + 0x24;

    store_word(axis, 0, field<Word>(frame, 0x34));
    store_word(axis, 4, field<Word>(frame, 0x38));
    build_axes(axis, across, normal);

    const auto wrapped = wrap_reset_position(field<Word>(frame, 0x3c));
    auto* const distance_out = out(2);
    auto* const lateral_out = out(3);
    binding_store_float(distance_out, wrapped);
    const auto lateral = field<Word>(frame, 0x40);
    auto* const along_speed_out = out(6);
    store_word(lateral_out, 0, lateral);

    auto* const across_speed_out = out(7);
    const auto along_z = product(frame, 0x14, axis, 8);
    const auto along_y = product(frame, 0x10, axis, 4);
    auto* const height_out = out(4);
    const auto along_zy = along_z + along_y;
    const auto along_x = product(frame, 0x0c, axis, 0);
    binding_store_float(along_speed_out, scale_speed(along_zy + along_x));

    const auto across_z = product(frame, 0x14, across, 8);
    const auto across_y = product(frame, 0x10, across, 4);
    auto* const normal_speed_out = out(8);
    const auto across_zy = across_z + across_y;
    const auto across_x = product(across, 0, frame, 0x0c);
    binding_store_float(across_speed_out, scale_speed(across_zy + across_x));

    const auto height = binding_load_float(field<float>(homes, 4));
    const auto raised_height = binding_add_float(height, field<float>(frame, 0x30));
    const auto height_delta = nr2003::core::binding_subtract_from_float(raised_height, field<float>(frame, 8));
    binding_store_float(height_out, binding_multiply_float(height_delta, field<float>(normal, 8)));

    const auto normal_z = product(frame, 0x14, normal, 8);
    const auto normal_y = product(frame, 0x10, normal, 4);
    auto* const angle_out = out(5);
    const auto normal_zy = normal_z + normal_y;
    const auto normal_x = product(frame, 0x0c, normal, 0);
    binding_store_float(normal_speed_out, scale_speed(normal_zy + normal_x));
#if defined(NR2003_SERVER_TRACK_RESET)
    write_track_reset_angle_005f6fb0(angle_out, frame + 0x58);
#else
    write_track_reset_angle_005f74a0(angle_out, frame + 0x58);
#endif

    const auto final_speed = scale_speed(binding_load_float(field<float>(frame, 0x94)));
    auto* const final_speed_out = out(9);
    binding_store_float(final_speed_out, final_speed);
    return final_speed_out;
}
}
