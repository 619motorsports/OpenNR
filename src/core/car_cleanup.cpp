#include "car_resources.h"

#include "series_flag.h"
#include "series_selection.h"

#include <algorithm>

namespace nr2003 {
namespace core {

void __cdecl clear_cars_0056c870() {
    series_state.extra_cars = 0;
    for (std::int32_t index = 0;
         index < *reinterpret_cast<std::int32_t*>(series_state.car_count_address); ++index) {
        auto* entries = reinterpret_cast<CarEntry*>(series_state.car_entries_address);
        ProfileCar* car = entries[index].car;
        if (car != nullptr) {
            car->clear_004fe420(0x3F);
            memory_free_005cfccc(car);
        }
    }
    if (series_state.car_entries_address != 0) {
        memory_free_005cfccc(reinterpret_cast<void*>(series_state.car_entries_address));
    }
    series_state.car_counts[0] = 0;
    series_state.car_counts[1] = 0;
    series_state.car_entries_address = 0;
    series_state.car_counts[2] = 0;
    series_state.car_capacity = 0;
    std::fill_n(series_state.class_counts, 32, 0);
    series_state.car_counts[3] = 0;
}

}
}
