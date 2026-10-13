#include "series_profiles.h"

#include "car_resources.h"

#include <cstring>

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

void __thiscall SeriesNameProfile::set_value_004025c0(char* input, bool parsed) {
    char* output = destination;
    if (input != nullptr && output != nullptr) {
        while (*input != '\0' && is_space_006c4cd1(static_cast<std::int32_t>(*input)) != 0) {
            ++input;
        }
        std::strncpy(output, input, 0x20);
        output[0x1F] = '\0';
        std::int32_t index = static_cast<std::int32_t>(std::strlen(output)) - 1;
        while (index >= 0 && is_space_006c4cd1(static_cast<std::int32_t>(output[index])) != 0) {
            output[index--] = '\0';
        }
    }
    if (parsed) {
        std::strncpy(current_value, output, 0x20);
    }
}

void __thiscall SeriesNameProfile::restore_default_00402650() {
    std::strncpy(destination, default_value, 0x20);
}

bool __thiscall SeriesNameProfile::equals_default_00402670() {
    return std::strncmp(destination, default_value, 0x20) == 0;
}

const char* __thiscall SeriesNameProfile::value_string_00402690(char*, std::uint32_t) {
    return destination;
}

const char* __thiscall SeriesNameProfile::default_string_004026a0(char*, std::uint32_t) {
    return default_value;
}

const char* __thiscall SeriesNameProfile::parsed_string_004026b0(char*, std::uint32_t) {
    return current_value;
}

void __thiscall SeriesNameProfile::initialize_00402550(std::int32_t file_id, const char* section,
                                                     const char* key, const char* description,
                                                     char* output, std::int32_t argument_6,
                                                     std::int32_t argument_7) {
    value.initialize_005cfcc6(file_id, section, key, description, argument_6, argument_7);
    destination = output;
    std::strncpy(default_value, output, 0x20);
    std::strncpy(current_value, default_value, 0x20);
}

void __thiscall SeriesNameProfile::reset_default_004025a0() {
    std::strncpy(default_value, destination, 0x20);
}

SeriesIntegerProfile* __thiscall SeriesIntegerProfile::delete_00411220(std::uint8_t flags) {
    SeriesIntegerProfile* self = this;
    value.destroy_005cfcd2();
    if ((flags & 1) != 0 && self != nullptr) {
        memory_free_005cfccc(self);
    }
    return self;
}

void __thiscall SeriesIntegerProfile::set_value_00402710(char* input, bool parsed) {
    auto* output = destination;
    if (scan_006c4ac9(input, "%d", output) != 1) {
        *output = default_value;
    }
    if (parsed) {
        current_value = *output;
    }
}

void __thiscall SeriesIntegerProfile::restore_default_00402750() {
    *destination = default_value;
}

bool __thiscall SeriesIntegerProfile::equals_default_00402760() {
    return *destination == default_value;
}

const char* __thiscall SeriesIntegerProfile::value_string_00402780(char* buffer, std::uint32_t capacity) {
    if (capacity <= 0x13) {
        return nullptr;
    }
    format_006c4f81(buffer, "%d", *destination);
    return buffer;
}

const char* __thiscall SeriesIntegerProfile::default_string_004027b0(char* buffer, std::uint32_t capacity) {
    if (capacity <= 0x13) {
        return nullptr;
    }
    format_006c4f81(buffer, "%d", default_value);
    return buffer;
}

const char* __thiscall SeriesIntegerProfile::parsed_string_004027e0(char* buffer, std::uint32_t capacity) {
    if (capacity <= 0x13) {
        return nullptr;
    }
    format_006c4f81(buffer, "%d", current_value);
    return buffer;
}

void __thiscall SeriesIntegerProfile::initialize_004026c0(std::int32_t file_id, const char* section,
                                                        const char* key, const char* description,
                                                        std::uint32_t* output,
                                                        std::int32_t argument_6, std::int32_t argument_7) {
    value.initialize_005cfcc6(file_id, section, key, description, argument_6, argument_7);
    destination = output;
    default_value = *output;
    current_value = *output;
}

void __thiscall SeriesIntegerProfile::reset_default_00402700() {
    default_value = *destination;
}

}
