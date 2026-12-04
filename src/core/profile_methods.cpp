#include "series_profiles.h"

#include "car_resources.h"

namespace nr2003::core {

void __thiscall SeriesProfileValue::set_found_in_file_00401170(bool found) {
    unknown_04[0x18] = static_cast<std::uint8_t>(found);
}

void __thiscall SeriesProfileValue::set_found_on_command_line_00401180(bool found) {
    unknown_04[0x19] = static_cast<std::uint8_t>(found);
}

SeriesNameProfile* __thiscall SeriesNameProfile::delete_00446110(std::uint8_t flags) {
    SeriesNameProfile* self = this;
    value.destroy_005cfcd2();
    if ((flags & 1) != 0 && self != nullptr) {
        memory_free_005cfccc(self);
    }
    return self;
}

SeriesIntegerProfile* __thiscall SeriesIntegerProfile::delete_00411220(std::uint8_t flags) {
    SeriesIntegerProfile* self = this;
    value.destroy_005cfcd2();
    if ((flags & 1) != 0 && self != nullptr) {
        memory_free_005cfccc(self);
    }
    return self;
}

}
