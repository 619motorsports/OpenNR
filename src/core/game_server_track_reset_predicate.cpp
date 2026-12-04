#include "game_server_track_reset_providers.h"

#include "x87_trig.h"

namespace {
using namespace nr2003::core;

std::uint32_t reset_flags(void* model) {
    constexpr float half = 0.5f, lap_limit = 18.0f;
    const auto progress = binding_load_float(track_reset_field<float>(model, 0x1b40));
    const auto flag = binding_compare_float(progress, half) == X87Order::greater ? 1u : 0u;
    if (track_reset_field<std::int32_t>(model, 0x1b22) > 0) return 3;
    const auto laps = static_cast<long double>(track_reset_field<std::int32_t>(model, 0x1b0e));
    return binding_compare_float(laps, lap_limit) == X87Order::greater ? 3u : flag;
}
}

#if defined(NR2003_SERVER_TRACK_RESET)
namespace nr2003::server {
// Server 0052DD20.
std::uint32_t __fastcall track_reset_flags_0052dd20(void* model) { return reset_flags(model); }
}
#else
namespace nr2003::core {
// Main 0052E210.
std::uint32_t __thiscall TrackResetModelPredicate::flags_0052e210() { return reset_flags(this); }
}
#endif
