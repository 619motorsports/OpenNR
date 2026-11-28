#include "game_server_track_reset_providers.h"

#include "x87_integer.h"
#include "x87_trig.h"

#if defined(NR2003_SERVER_TRACK_RESET)
#include "network/server_context_protocol.h"

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t __cdecl server_simulation_tick_00546350();
std::uint32_t __cdecl quantize_track_reset_position_0051690a(float);
std::int32_t __cdecl pack_track_reset_value_005be5d0(const void*, float);
std::uint32_t __fastcall track_reset_flags_0052dd20(void*);
#else
namespace nr2003::core {
#endif
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using nr2003::core::binding_load_float;
using nr2003::core::binding_multiply_float;
using nr2003::core::binding_store_float;
using nr2003::core::binding_subtract_float;
using nr2003::core::binding_truncate_integer;
using nr2003::core::track_reset_field;

#if defined(NR2003_SERVER_TRACK_RESET)
constexpr auto packet_count = set_packet_count_005c3180;
constexpr auto simulation_tick = server_simulation_tick_00546350;
constexpr auto quantize_position = quantize_track_reset_position_0051690a;
constexpr auto pack_value = pack_track_reset_value_005be5d0;

constexpr auto descriptor(Word address) {
    return server_zero_state_00760000 + (address - 0x00760000);
}
constexpr auto* height_descriptor = descriptor(0x00e0a6b0);
constexpr auto* first_angle_descriptor = descriptor(0x00e0a6cc);
constexpr auto* lateral_descriptor = descriptor(0x00e0a6fc);
constexpr auto* second_angle_descriptor = descriptor(0x00e0a714);
constexpr auto* state_descriptor = descriptor(0x00e0a730);
constexpr auto* blend_descriptor = descriptor(0x00e0a74c);
constexpr auto* header_descriptor = descriptor(0x00e0a774);

Word model_flags(void* model) { return track_reset_flags_0052dd20(model); }
#else
constexpr auto packet_count = network::set_packet_count_005c3670;
constexpr auto simulation_tick = server_simulation_tick_00546840;
constexpr auto quantize_position = quantize_track_reset_position_00516dfa;
constexpr auto pack_value = pack_track_reset_value_005beac0;

constexpr auto* height_descriptor = track_reset_descriptor_00e0b640;
constexpr auto* first_angle_descriptor = track_reset_descriptor_00e0b65c;
constexpr auto* lateral_descriptor = track_reset_descriptor_00e0b68c;
constexpr auto* second_angle_descriptor = track_reset_descriptor_00e0b6a4;
constexpr auto* state_descriptor = track_reset_descriptor_00e0b6c0;
constexpr auto* blend_descriptor = track_reset_descriptor_00e0b6dc;
constexpr auto* header_descriptor = track_reset_descriptor_00e0b704;

Word model_flags(void* model) { return static_cast<TrackResetModelPredicate*>(model)->flags_0052e210(); }
#endif

// These binary32 literals are identical in both images.
constexpr float speed_scale = 0x1.45ca48p+9f;
constexpr float first_blend_scale = 2.5f;
constexpr float second_blend_scale = 20.0f;

template<class T>
T insert_bits(T previous, Word bits, Word mask) {
    return static_cast<T>((previous & ~mask) | (bits & mask));
}

Word pack_bits(const void* codec, Word bits) {
    return static_cast<Word>(pack_value(codec, __builtin_bit_cast(float, bits)));
}

Word blended_channel(const void* model) {
    const auto second = binding_load_float(track_reset_field<float>(model, 0x19b6));
    const auto first = binding_load_float(track_reset_field<float>(model, 0x199e));
    const auto first_scaled = binding_multiply_float(first, first_blend_scale);
    const auto second_scaled = binding_multiply_float(second, second_blend_scale);
    long double sum;
    __asm__ volatile("faddp" : "=t"(sum) : "0"(second_scaled), "u"(first_scaled) : "st(1)");
    Word bits;
    binding_store_float(&bits, sum);
    return pack_bits(blend_descriptor, bits);
}
}

// Main 005A2980 / Server 005A2490. The packet pointer's incoming home becomes scratch.
#if defined(NR2003_SERVER_TRACK_RESET)
__declspec(noinline) void __cdecl build_track_reset_packet_005a2490(void* packet_arg, void* model_arg) {
#else
__declspec(noinline) void __cdecl build_track_reset_packet_005a2980(void* packet_arg, void* model_arg) {
#endif
    __asm__ volatile("" : : "m"(packet_arg), "m"(model_arg));
    auto* const incoming = static_cast<Byte*>(__builtin_frame_address(0)) + 8;
    auto* const packet = track_reset_field<Byte*>(incoming, 0);
    auto& header = track_reset_field<std::uint16_t>(packet, 0);
    auto& angles = track_reset_field<std::uint16_t>(packet, 2);
    auto& along = track_reset_field<Word>(packet, 4);
    auto& middle = track_reset_field<Word>(packet, 8);
    auto& last = track_reset_field<Word>(packet, 12);

    packet_count(packet, 0);
    const auto old_header = header;
    const auto tick = simulation_tick();
    const auto old_last = last;
    auto* const model = track_reset_field<void*>(incoming, 4);
    header = insert_bits(old_header, tick << 1, 0x07feu);

    const auto old_along = along;
    const auto index = track_reset_field<Word>(model, 0x5b2);
    along = insert_bits(old_along, index << 24, 0x7f000000u);

    const auto speed = binding_load_float(track_reset_field<float>(model, 0x18aa));
    const auto scaled_speed = binding_multiply_float(speed, speed_scale);
    const auto speed_code = static_cast<Word>(binding_truncate_integer(scaled_speed));
    last = insert_bits(old_last, speed_code, 0x00000fffu);

    auto code = pack_bits(first_angle_descriptor, track_reset_field<Word>(model, 0x18ca));
    angles = insert_bits(angles, code, 0x03ffu);
    code = pack_bits(second_angle_descriptor, track_reset_field<Word>(model, 0x18ce));
    middle = insert_bits(middle, code, 0x000003ffu);
    code = quantize_position(__builtin_bit_cast(float, static_cast<Word>(track_reset_field<Word>(model, 0x186a))));
    along = insert_bits(along, code, 0x00ffffffu);
    code = pack_bits(lateral_descriptor, track_reset_field<Word>(model, 0x1886));
    last = insert_bits(last, code << 12, 0x1ffff000u);

    auto& scratch = track_reset_field<Word>(incoming, 0);
    if (const auto* frame = track_reset_field<const void*>(model, 0x5ae)) {
        const auto height = binding_load_float(track_reset_field<float>(frame, 8));
        binding_store_float(incoming, binding_subtract_float(height, track_reset_field<float>(frame, 0x20)));
    } else {
        scratch = track_reset_field<Word>(model, 0x18b6);
    }
    code = pack_bits(height_descriptor, scratch);
    middle = insert_bits(middle, code << 21, 0x3fe00000u);

    code = blended_channel(model);
    const auto old_angles = angles;
    const auto old_middle = middle;
    angles = insert_bits(old_angles, code << 10, 0xfc00u);
    const auto extra = track_reset_field<Word>(model, 0x21ec);
    middle = insert_bits(old_middle, extra << 20, 0x00100000u);

    code = pack_bits(state_descriptor, track_reset_field<Word>(model, 0x1902));
    middle = insert_bits(middle, code << 10, 0x000ffc00u);
    const auto header_value = track_reset_field<Word>(model, 0x19c2);
    scratch = header_value;
    code = pack_bits(header_descriptor, header_value);
    header = insert_bits(header, code << 11, 0xf800u);

    const auto state = track_reset_field<std::int32_t>(model, 0x18fa) > 0
        ? 1u : track_reset_field<Word>(model, 0x18f6);
    last = insert_bits(last, state << 29, 0xe0000000u);
    const auto flags = model_flags(model);
    middle = insert_bits(middle, flags << 30, 0xc0000000u);
    const auto positive = track_reset_field<std::int32_t>(model, 0x1b2a) > 0;
    along = insert_bits(along, positive ? 0x80000000u : 0u, 0x80000000u);
}
}
