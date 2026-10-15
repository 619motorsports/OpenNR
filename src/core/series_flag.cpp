#include "series_flag.h"

namespace nr2003 {
namespace core {

SeriesState series_state{};

static std::int32_t car_classes[5] = {0, 1, 2, 3, 4};

std::int32_t* car_classes_004279f0(std::int32_t* count) {
    *count = 5;
    return car_classes;
}

bool known_car_class_00427a00(std::int32_t car_class) {
    for (std::int32_t value : car_classes) {
        if (value == car_class) {
            return true;
        }
    }
    return false;
}

const char* series_root_0056c020() {
    return "series";
}

std::int32_t series_count_0056c030() {
    return series_state.count;
}

std::int32_t selected_series_0056c040() {
    return series_state.selected;
}

char* series_given_name_0056c090(std::int32_t index) {
    if (index < 0) {
        index = series_state.selected;
    }
    return index < series_state.count ? series_state.records[index].given_name :
                                       &series_state.missing_given_name;
}

char* series_directory_0056c0c0(std::int32_t index) {
    if (index < 0) {
        index = series_state.selected;
    }
    return index < series_state.count ? series_state.records[index].directory :
                                       &series_state.missing_directory;
}

char* series_category_name_0056c0f0(std::int32_t index) {
    if (index < 0) {
        index = series_state.selected;
    }
    return index < series_state.count ? series_state.records[index].category_name :
                                       &series_state.missing_category_name;
}

std::int32_t series_category_0056c120(std::int32_t index) {
    if (index < 0) {
        index = series_state.selected;
    }
    return index < series_state.count ? series_state.records[index].category : 0;
}

bool allows_class_0056c150(std::int32_t car_class, std::int32_t index) {
    return allows_class_with_state(car_class, index, series_state.selected,
                               series_state.count, series_state.records);
}

std::int32_t first_nonzero_class_004233c0() {
    for (std::int32_t car_class = 1; car_class < 5; ++car_class) {
        if (allows_class_0056c150(car_class, -1)) {
            return car_class;
        }
    }
    return -1;
}

bool allows_class_with_state(std::int32_t car_class, std::int32_t index,
                         std::int32_t selected, std::int32_t count,
                         const SeriesRecord* records) {
    if (index < 0) {
        index = selected;
    }
    if (index >= count || car_class < 0 || car_class >= 5) {
        return false;
    }
    return (records[index].allowed_classes & (std::uint32_t{1} << car_class)) != 0;
}

std::int32_t first_nonzero_class_with_state(std::int32_t selected,
                                        std::int32_t count,
                                        const SeriesRecord* records) {
    for (std::int32_t car_class = 1; car_class < 5; ++car_class) {
        if (allows_class_with_state(car_class, -1, selected, count, records)) {
            return car_class;
        }
    }
    return -1;
}

}
}
