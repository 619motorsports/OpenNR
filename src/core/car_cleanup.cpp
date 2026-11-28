#include "car_resources.h"

#include "series_flag.h"
#include "series_selection.h"

#include <algorithm>

#if defined(NR2003_SERVER_FOREGROUND)
#include "../runtime/rts_startup.h"
#endif

namespace nr2003 {
namespace {

// Main 0056C870..0056C902 and Server 0056C380..0056C412 differ only in addresses.
template<auto Clear, class Free>
void clear_cars(core::SeriesState& state, Free free_memory) {
    auto& live = static_cast<volatile core::SeriesState&>(state);
    const auto count = [&] {
        return reinterpret_cast<const volatile std::int32_t*>(live.car_count_address);
    };
    auto* current_count = count();
    live.extra_cars = 0;
    for (std::int32_t index = 0; index < *current_count; ++index) {
        const auto* entries = reinterpret_cast<const core::CarEntry*>(live.car_entries_address);
        if (auto* car = entries[index].car) {
            (car->*Clear)(0x3F);
            free_memory(car);
        }
        current_count = count();
    }
    if (const auto entries = live.car_entries_address) {
        free_memory(reinterpret_cast<void*>(entries));
    }
    state.car_counts[0] = 0;
    state.car_counts[1] = 0;
    state.car_entries_address = 0;
    state.car_counts[2] = 0;
    state.car_capacity = 0;
    std::fill_n(state.class_counts, 32, 0);
    state.car_counts[3] = 0;
}

} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace server {

extern std::uint8_t server_zero_state_00760000[0x84f000];

constexpr std::uint32_t series_state_address = 0x00c5b350;
static_assert(series_state_address + offsetof(core::SeriesState, car_count_address) == 0x00c5ba94);
static_assert(series_state_address + offsetof(core::SeriesState, car_entries_address) == 0x00c5b358);
static_assert(series_state_address + offsetof(core::SeriesState, extra_cars) == 0x00c5bb64);

void __cdecl clear_cars_0056c380() {
    auto& state = *reinterpret_cast<core::SeriesState*>(
        server_zero_state_00760000 + (series_state_address - 0x00760000));
    clear_cars<&core::ProfileCar::clear_004fdf30>(
        state, [](void* memory) { ::_memFree(memory); }); // Server 005CF7DC, RTS import.
}

} // namespace server
#else
namespace core {

void __cdecl clear_cars_0056c870() {
    clear_cars<&ProfileCar::clear_004fe420>(
        series_state, [](void* memory) { memory_free_005cfccc(memory); });
}

} // namespace core
#endif
} // namespace nr2003
