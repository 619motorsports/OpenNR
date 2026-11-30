#include "game_server_track_reset_providers.h"

#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON

#if defined(NR2003_SERVER_TRACK_RESET)
namespace nr2003::server {
struct StartupModel;
StartupModel* __cdecl model_interface_005385c0();
}
#endif

namespace {
using namespace nr2003::core;

// Main and Server have the same five binary32 thresholds.
constexpr float minimum_speed = 0x1.47ae14p-7f;
constexpr float ratio_floor = 0x1.b33334p-1f;
constexpr float ratio_ceiling = 0x1.2b851ep+0f;
constexpr float height_limit = 0x1.2462c2p-1f;
constexpr float alignment_limit = 0x1.ff3b64p-1f;

long double load(const void* object, unsigned offset) {
    return binding_load_float(track_reset_field<float>(object, offset));
}

bool reset_ratio_valid(void* model) {
    if (track_reset_field<std::int32_t>(model, 0x18F6) < 2) return false;
    if (binding_compare_float(load(model, 0x1906), minimum_speed) != X87Order::greater) return false;
    const auto speed = load(model, 0x1902);
    const auto ratio = binding_divide_float(speed, track_reset_field<float>(model, 0x1906));
    return binding_compare_float(ratio, ratio_floor) == X87Order::greater &&
           binding_compare_float(ratio, ratio_ceiling) == X87Order::less;
}

bool reset_frame_aligned(void* frame) {
    const auto vertical = binding_multiply_float(load(frame, 0x78), track_reset_field<float>(frame, 0x2C));
    const auto lateral = binding_multiply_float(load(frame, 0x6C), track_reset_field<float>(frame, 0x28));
    const auto sum = vertical + lateral;
    const auto along = binding_multiply_float(load(frame, 0x60), track_reset_field<float>(frame, 0x24));
    return binding_compare_float(sum + along, alignment_limit) == X87Order::greater;
}

std::uint32_t reset_frame_height_mode(void* frame) {
    const auto height = binding_subtract_float(load(frame, 8), track_reset_field<float>(frame, 0x20));
    const auto projected = binding_multiply_float(height, track_reset_field<float>(frame, 0x2C));
    return binding_compare_float(projected, height_limit) == X87Order::less ? 1u : 2u;
}

std::uint32_t reset_frame_mode(void* frame) {
    if (!reset_frame_aligned(frame)) return 2;
    return reset_frame_height_mode(frame);
}

template<auto GetInterface>
std::uint32_t reset_mode(void* model) {
    auto* frame = track_reset_field<void*>(model, 0x5AE);
    if (!track_reset_field<std::uint8_t>(GetInterface(), 0x10327) || !reset_ratio_valid(model))
        return 2;
    return reset_frame_mode(frame);
}
}

#if defined(NR2003_SERVER_TRACK_RESET)
namespace nr2003::server {
// Server 005A1A90, 005A1AF0, 005A1A10, 005A1A50.
std::uint32_t __cdecl track_reset_mode_005a1a90(void* model) {
    return reset_mode<model_interface_005385c0>(model);
}

// Server 005A1A50 returns the alignment predicate in all of EAX.
__declspec(noinline) std::uint32_t __cdecl track_reset_frame_aligned_005a1a50(void* frame) {
    // Keep the native x87 sequence free of compiler-inserted waits.
    unsigned short status;
    __asm__ volatile(
        "flds %[vertical]\n\t"
        "fmuls %[axis_z]\n\t"
        "flds %[lateral]\n\t"
        "fmuls %[axis_y]\n\t"
        "faddp\n\t"
        "flds %[along]\n\t"
        "fmuls %[axis_x]\n\t"
        "faddp\n\t"
        "fcomps %[limit]\n\t"
        "fnstsw %%ax"
        : "=a"(status)
        : [vertical] "m"(track_reset_field<float>(frame, 0x78)),
          [axis_z] "m"(track_reset_field<float>(frame, 0x2C)),
          [lateral] "m"(track_reset_field<float>(frame, 0x6C)),
          [axis_y] "m"(track_reset_field<float>(frame, 0x28)),
          [along] "m"(track_reset_field<float>(frame, 0x60)),
          [axis_x] "m"(track_reset_field<float>(frame, 0x24)),
          [limit] "m"(alignment_limit)
        : "st", "st(1)");
    return (status & 0x4100u) == 0;
}

__declspec(noinline) std::uint32_t __cdecl track_reset_frame_mode_005a1a10(void* frame) {
    // The native caller branches on AL before reading the height fields.
    if (static_cast<std::uint8_t>(track_reset_frame_aligned_005a1a50(frame)) == 0) return 2;
    return reset_frame_height_mode(frame);
}
}
#else
namespace nr2003::core {
// Main 005A1F80.
std::uint32_t __cdecl track_reset_mode_005a1f80(void* model) {
    return reset_mode<nr::physics::model_interface_00538ab0>(model);
}

// Main 005A1FD0 always sets AL to one.
std::uint8_t __cdecl track_reset_supported_005a1fd0(void*) { return 1; }
std::uint8_t __cdecl track_reset_ratio_valid_005a1fe0(void* model) { return reset_ratio_valid(model); }
std::uint32_t __cdecl track_reset_frame_mode_005a1f00(void* frame) { return reset_frame_mode(frame); }
std::uint32_t __cdecl track_reset_frame_aligned_005a1f40(void* frame) { return reset_frame_aligned(frame); }
} // namespace nr2003::core
#endif
