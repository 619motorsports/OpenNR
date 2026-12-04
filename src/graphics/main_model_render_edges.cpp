#include "main_model_render_quad_queue.h"
#include "core/x87_integer.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint8_t model_render_quad_enabled_00751320 = 1;
void __cdecl submit_model_render_quad_005b5310(void*, std::uint32_t, void*, std::uint32_t);
#define BUILD_EDGE build_model_render_edge_0054cf40
#define WRITE_EDGE write_model_render_edge_0054cf10
#define UPDATE_EDGE update_model_render_edge_0054d090
#define SUBMIT_QUAD submit_model_render_quad_005b5310
#define QUAD_ENABLED model_render_quad_enabled_00751320
#else
#include "core/game_server_phase_service.h"
#include "physics/track_coordinates.h"
namespace nr2003::network {
std::uint8_t preparation_state_007522b8[1] = {1};
#define BUILD_EDGE build_model_render_edge_0054d430
#define WRITE_EDGE write_model_render_edge_0054d400
#define UPDATE_EDGE update_model_render_edge_0054d580
#define SUBMIT_QUAD submit_model_render_quad_005b5800
#define QUAD_ENABLED preparation_state_007522b8
#endif

namespace {
using Word = std::uint32_t;
using Address = std::uintptr_t;
typedef Word UnalignedWord __attribute__((aligned(1), may_alias));
struct __attribute__((packed, may_alias)) PackedFloat { float value; };

__attribute__((always_inline)) inline volatile UnalignedWord& word(Address address) {
    return *reinterpret_cast<volatile UnalignedWord*>(address);
}

__attribute__((always_inline)) inline long double real(Address address) {
    return reinterpret_cast<const volatile PackedFloat*>(address)->value;
}

__attribute__((always_inline)) inline long double multiply(long double left, Address right) {
    return left * real(right);
}

__attribute__((always_inline)) inline long double difference_of_products(
    Address first, Address first_scale, Address second, Address second_scale) {
    const auto left = multiply(real(first), first_scale);
    return left - multiply(real(second), second_scale);
}

__attribute__((always_inline)) inline void store_real(Address address, long double value) {
    reinterpret_cast<volatile PackedFloat*>(address)->value = static_cast<float>(value);
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server .rdata 006F2FE8, 006E87D8, 006E944C and 006ED4D0.
constexpr float margin = __builtin_bit_cast(float, Word{0x38d1b717});
constexpr float one = 1.0f;
constexpr float half = 0.5f;
constexpr float color_scale = 255.0f;
#else
const auto& margin = core::server_phase_margin_006f3fe8;
const auto& one = nr::physics::track_one_006e97d8;
const auto& half = nr::physics::track_half_006ea44c;
const auto& color_scale = preparation_literal_006ee4d0;
#endif

__attribute__((always_inline)) inline bool reject_length(long double length) {
    return !(length > static_cast<long double>(margin));
}

__attribute__((always_inline)) inline long double square_root(long double value) {
    return __builtin_sqrtl(value);
}

__attribute__((always_inline)) inline long double constant(const void* p) {
    return reinterpret_cast<const PackedFloat*>(p)->value;
}
}

// Main 0054D430..0054D570 / Server 0054CF40..0054D080.
void __cdecl BUILD_EDGE(void* frame_ptr, Word width_bits, void* output_ptr, void* center_ptr, void* direction_ptr) {
    const auto direction = reinterpret_cast<Address>(direction_ptr);
    const auto dz = real(direction + 8);
    const auto dy = real(direction + 4);
    const auto dx = real(direction);
    const auto length = square_root((dx * dx + dy * dy) + dz * dz);
    if (reject_length(length)) return;

    const auto frame = reinterpret_cast<Address>(frame_ptr);
    const float inverse_length = static_cast<float>(constant(&one) / length);
    float side_vec[3];
    side_vec[2] = static_cast<float>(difference_of_products(frame + 0x24, direction + 4, frame + 0x28, direction));
    side_vec[0] = static_cast<float>(difference_of_products(frame + 0x28, direction + 8, frame + 0x2c, direction + 4));
    side_vec[1] = static_cast<float>(difference_of_products(frame + 0x2c, direction, frame + 0x24, direction + 8));

    const auto forward = multiply(real(frame + 0x58), direction);
    const auto forward_and_vertical = forward + multiply(real(frame + 0x70), direction + 8);
    const auto projection = forward_and_vertical + multiply(real(frame + 0x64), direction + 4);
    const float proj_scaled = static_cast<float>(projection * static_cast<long double>(inverse_length));
    const float abs_proj = __builtin_bit_cast(float, __builtin_bit_cast(Word, proj_scaled) & 0x7fffffffu);

    const float width_val = __builtin_bit_cast(float, width_bits);
    const auto width = ((static_cast<long double>(abs_proj) + constant(&one)) *
        static_cast<long double>(width_val)) * static_cast<long double>(inverse_length);
    const auto scale = width * constant(&half);
    side_vec[0] = static_cast<float>(static_cast<long double>(side_vec[0]) * scale);
    side_vec[1] = static_cast<float>(static_cast<long double>(side_vec[1]) * scale);
    side_vec[2] = static_cast<float>(static_cast<long double>(side_vec[2]) * scale);

    const auto output = reinterpret_cast<Address>(output_ptr);
    const auto center = reinterpret_cast<Address>(center_ptr);
    store_real(output, real(center) + static_cast<long double>(side_vec[0]));
    store_real(output + 4, real(center + 4) + static_cast<long double>(side_vec[1]));
    store_real(output + 8, real(center + 8) + static_cast<long double>(side_vec[2]));
    store_real(output + 12, real(center) - static_cast<long double>(side_vec[0]));
    store_real(output + 16, real(center + 4) - static_cast<long double>(side_vec[1]));
    store_real(output + 20, real(center + 8) - static_cast<long double>(side_vec[2]));
}

// Main 0054D400..0054D42B / Server 0054CF10..0054CF3B.
void __cdecl WRITE_EDGE(void* frame, Word width, void* output, void* strength_out, void* center, void* direction, Word strength) {
    BUILD_EDGE(frame, width, output, center, direction);
    store_real(reinterpret_cast<Address>(strength_out), static_cast<long double>(__builtin_bit_cast(float, strength)));
}

// Main 0054D580..0054D604 / Server 0054D090..0054D114.
void __cdecl UPDATE_EDGE(void* frame, Word width, void* node_ptr, void* prev_strength_ptr,
    void* center, void* direction, Word strength, Word flags) {
    const auto node = reinterpret_cast<Address>(node_ptr);
    const auto next = node + 0x18;
    BUILD_EDGE(frame, width, reinterpret_cast<void*>(next), center, direction);
    const auto prev_addr = reinterpret_cast<Address>(prev_strength_ptr);
    Word pair[2] = { word(prev_addr), strength };
    const auto frame_tag = word(reinterpret_cast<Address>(frame) + 0x3c);
    SUBMIT_QUAD(node_ptr, frame_tag, pair, flags);
    const auto x = word(next);
    const auto y = word(next + 4);
    word(node) = x;
    const auto z = word(next + 8);
    word(node + 4) = y;
    word(node + 8) = z;
    word(node + 12) = word(next + 12);
    word(node + 16) = word(next + 16);
    word(node + 20) = word(next + 20);
    word(prev_addr) = strength;
}

// Main 005B5800..005B58C6 / Server 005B5310..005B53D6.
void __cdecl SUBMIT_QUAD(void* node_ptr, Word, void* values_ptr, Word flags) {
    if (*reinterpret_cast<const volatile std::uint8_t*>(&QUAD_ENABLED) == 0) return;
    std::uint8_t storage[56]{};
    auto* packet = static_cast<volatile std::uint8_t*>(storage);
    const auto values = reinterpret_cast<Address>(values_ptr);
    const auto first = static_cast<std::uint8_t>(core::binding_truncate_integer(real(values) * constant(&color_scale)));
    const auto second = static_cast<std::uint8_t>(core::binding_truncate_integer(real(values + 4) * constant(&color_scale)));
    const auto node = reinterpret_cast<Address>(node_ptr);
    const auto packed = reinterpret_cast<Address>(storage);
    packet[12] = first;
    packet[25] = first;
    word(packed) = word(node);
    word(packed + 4) = word(node + 4);
    word(packed + 8) = word(node + 8);
    word(packed + 13) = word(node + 12);
    word(packed + 17) = word(node + 16);
    word(packed + 21) = word(node + 20);
    word(packed + 26) = word(node + 36);
    word(packed + 30) = word(node + 40);
    const auto fourth_x = word(node + 24);
    const auto third_z = word(node + 44);
    word(packed + 39) = fourth_x;
    word(packed + 34) = third_z;
    word(packed + 43) = word(node + 28);
    const auto fourth_z = word(node + 32);
    packet[38] = second;
    packet[51] = second;
    word(packed + 47) = fourth_z;
    packet[52] = static_cast<std::uint8_t>(flags);
#if defined(NR2003_SERVER_FOREGROUND)
    reinterpret_cast<ModelRenderQuadQueue*>(server_zero_state_00760000 + 0x7245f0)->append_005b4da0(storage);
#else
    reinterpret_cast<ModelRenderQuadQueue*>(preparation_state_00e85580)->append_005b5290(storage);
#endif
}
}

#undef QUAD_ENABLED
#undef SUBMIT_QUAD
#undef UPDATE_EDGE
#undef WRITE_EDGE
#undef BUILD_EDGE
