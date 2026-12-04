#include "core/x87_trig.h"
#include "track_startup.h"

namespace nr::physics::detail {
// Main 005374C0 and Server 00536FD0 round the season before applying it.
void apply_track_weather(float (&weather)[7], const char (*text)[64], const std::uint8_t* date,
                         int (__cdecl* scan)(const char*, float&)) {
    using namespace nr2003::core;
    constexpr float day_fraction = 0x1.08421p-5f;
    constexpr float month_fraction = 0x1.555556p-4f;
    constexpr float turn = 0x1.921fap+2f;
    constexpr float freezing = 32.0f;
    constexpr float fahrenheit_scale = 0x1.1c71c8p-1f;
    constexpr double wind_scale = 0x1.c9ba5e353f7cfp-2;
    constexpr float direction_scale = 0x1.1df472p-6f;

    const auto day = static_cast<std::int64_t>(static_cast<std::uint32_t>(date[0x47] - 1));
    const auto month = static_cast<std::int32_t>(date[0x46]) - 1;
    const auto within_month = binding_multiply_float(static_cast<long double>(day), day_fraction);
    const auto year_fraction = binding_multiply_float(within_month + month, month_fraction);
    float season;
    binding_store_float(&season, -binding_cos(binding_multiply_float(year_fraction, turn)));

    for (unsigned i = 0; i != 3; ++i) {
        if (!text[i][0]) continue;
        scan(text[i], weather[i]);
        auto value = binding_load_float(weather[i]);
        if (i == 0) value = binding_subtract_float(value, freezing);
        binding_store_float(&weather[i], binding_multiply_float(value, fahrenheit_scale));
    }
    const auto seasonal_change = binding_multiply_float(binding_load_float(weather[2]), season);
    binding_store_float(&weather[0], binding_add_float(seasonal_change, weather[0]));

    for (unsigned i = 3; i != 5; ++i) {
        if (!text[i][0]) continue;
        scan(text[i], weather[i]);
        binding_store_float(&weather[i], binding_load_float(weather[i]) * wind_scale);
    }
    if (text[5][0]) {
        scan(text[5], weather[5]);
        binding_store_float(&weather[5], binding_multiply_float(binding_load_float(weather[5]), direction_scale));
    }
    if (text[6][0]) scan(text[6], weather[6]);
}

bool starting_grid_x_valid(const volatile float& x) {
    using namespace nr2003::core;
    constexpr double missing = -500.0;
    return binding_compare_double(binding_load_float(x), &missing) == X87Order::greater;
}

// Main 00538000 / Server 00537B10. Narrow only after both offsets.
void set_default_grid_x(float& out, const volatile float& length, std::int32_t pair) {
    using namespace nr2003::core;
    const auto start = binding_load_float(length) - 4.0L;
    binding_store_float(&out, start - static_cast<long double>(pair) * 9.0L);
}

// Main 00537CF0 / Server 00537800.
void set_default_pit_x(float& out, const volatile float& length, std::int32_t stall) {
    using namespace nr2003::core;
    const auto end = binding_load_float(length);
    binding_store_float(&out, end - static_cast<long double>(stall) * 6.0L);
}

void set_pit_board_bounds(float* bounds, const volatile float& length) {
    using namespace nr2003::core;
    binding_store_float(bounds, binding_load_float(length) * 0.75L);
    binding_store_float(bounds + 1, binding_load_float(length) * 0.25L);
}
}
