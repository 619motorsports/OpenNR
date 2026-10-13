#pragma once

#include <cstdint>
#include <cstddef>

namespace nr2003 {
namespace core {

#pragma pack(push, 1)
struct SeriesProfileValue {
    void** table;
    std::uint8_t unknown_04[0x1E];

    void __thiscall initialize_005cfcc6(std::int32_t file_id, const char* section,
                                      const char* key, const char* description,
                                      std::int32_t argument_5, std::int32_t argument_6);
    void __thiscall uninitialize_005cfcc0();
};

struct SeriesNameProfile {
    SeriesProfileValue value;
    char* destination;
    char default_value[0x20];
    char current_value[0x20];
};

struct SeriesIntegerProfile {
    SeriesProfileValue value;
    std::uint32_t* destination;
    std::uint32_t default_value;
    std::uint32_t current_value;
};
#pragma pack(pop)

static_assert(sizeof(SeriesProfileValue) == 0x22, "Profile base span");
static_assert(sizeof(SeriesNameProfile) == 0x66, "Name profile span");
static_assert(sizeof(SeriesIntegerProfile) == 0x2E, "Integer profile span");
static_assert(offsetof(SeriesNameProfile, destination) == 0x22, "Name destination offset");
static_assert(offsetof(SeriesNameProfile, default_value) == 0x26, "Name default offset");
static_assert(offsetof(SeriesNameProfile, current_value) == 0x46, "Name current offset");
static_assert(offsetof(SeriesIntegerProfile, current_value) == 0x2A, "Integer current offset");

extern SeriesIntegerProfile category_profile_00c5c2ac;
extern void* name_profile_table_006ef59c[];
extern void* integer_profile_table_006ec710[];
extern char* category_names_0074ed80[4];
void __cdecl initialize_name_profile_0056bc30();
void __cdecl initialize_category_profile_0056bc90();
void __cdecl initialize_class_profile_0056bcf0();
void __cdecl load_series_0056bd60();
std::int32_t __cdecl load_profile_005cfd26(std::int32_t file_id, const char* filename);
std::int32_t __cdecl file_find_first_directory_005cfd3e(char* name, const char* pattern);
std::int32_t __cdecl file_find_next_directory_005cfd38(char* name);
std::int32_t __cdecl file_find_done_005cfd32();
bool __cdecl file_exists_005cfd74(const char* name);

}
}
