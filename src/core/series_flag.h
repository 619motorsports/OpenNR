#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

#include "series_profiles.h"

namespace nr2003 {
namespace core {

struct SeriesRecord {
    char given_name[0x24];
    char directory[0x20];
    char category_name[0x20];
    std::int32_t category;
    std::uint32_t allowed_classes;
};

NR_ASSERT_LAYOUT_32((sizeof(SeriesRecord) == 0x6C), "Series record size");
NR_ASSERT_LAYOUT_32((offsetof(SeriesRecord, allowed_classes) == 0x68), "Class mask offset");
NR_ASSERT_LAYOUT_32((offsetof(SeriesRecord, directory) == 0x24), "Directory offset");
NR_ASSERT_LAYOUT_32((offsetof(SeriesRecord, category_name) == 0x44), "Category name offset");
NR_ASSERT_LAYOUT_32((offsetof(SeriesRecord, category) == 0x64), "Category offset");

struct SeriesState {
    std::int32_t selected;
    std::int32_t car_capacity;
    std::uint32_t car_entries_address;
    std::uint8_t unknown_00c5c2ec[4];
    SeriesNameProfile name_profile;
    std::uint8_t unknown_00c5c356[0xA];
    SeriesRecord records[16];
    std::int32_t count;
    std::uint32_t car_count_address;
    std::int32_t car_counts[4];
    std::int32_t class_counts[32];
    std::int32_t category_value;
    SeriesIntegerProfile class_profile;
    std::uint8_t unknown_00c5caea[0xA];
    std::uint8_t extra_cars;
    char missing_given_name;
    char missing_directory;
    char missing_category_name;
};

NR_ASSERT_LAYOUT_32((sizeof(SeriesState) == 0x818), "Series state span");
NR_ASSERT_LAYOUT_32((offsetof(SeriesState, records) == 0x80), "Series table offset");
NR_ASSERT_LAYOUT_32((offsetof(SeriesState, name_profile) == 0x10), "Name profile offset");
NR_ASSERT_LAYOUT_32((offsetof(SeriesState, class_profile) == 0x7DC), "Class profile offset");
NR_ASSERT_LAYOUT_32((offsetof(SeriesState, count) == 0x740), "Series count offset");
NR_ASSERT_LAYOUT_32((offsetof(SeriesState, class_counts) == 0x758), "Class counts offset");
NR_ASSERT_LAYOUT_32((offsetof(SeriesState, missing_given_name) == 0x815), "Missing name offset");

extern SeriesState series_state;

std::int32_t* car_classes_004279f0(std::int32_t* count);
bool known_car_class_00427a00(std::int32_t car_class);
const char* series_root_0056c020();
std::int32_t series_count_0056c030();
std::int32_t selected_series_0056c040();
char* series_given_name_0056c090(std::int32_t index);
char* series_directory_0056c0c0(std::int32_t index);
char* series_category_name_0056c0f0(std::int32_t index);
std::int32_t series_category_0056c120(std::int32_t index);
bool allows_class_0056c150(std::int32_t car_class, std::int32_t index);
std::int32_t first_nonzero_class_004233c0();

// State-explicit helpers are not additional recovered entry points.
bool allows_class_with_state(std::int32_t car_class, std::int32_t index,
                         std::int32_t selected, std::int32_t count,
                         const SeriesRecord* records);
std::int32_t first_nonzero_class_with_state(std::int32_t selected,
                                        std::int32_t count,
                                        const SeriesRecord* records);
void check_series_classes();

}

namespace server {
const char* __cdecl series_root_0056bb30();
char* __cdecl series_directory_0056bbd0(std::int32_t index);
}

}
