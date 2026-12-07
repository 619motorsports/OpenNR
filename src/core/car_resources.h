#pragma once
#include "../platform/msvc_alias.h"

#include "profile_series.h"

namespace nr2003 {
namespace core {

struct ReferenceResource {
    void** table;
    std::int32_t references;
};

#pragma pack(push, 1)
struct CarEntry {
    std::uint8_t flag;
    ProfileCar* car;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(CarEntry) == 5), "Car entry size");
NR_ASSERT_LAYOUT_32((offsetof(CarEntry, car) == 1), "Car pointer offset");
NR_ASSERT_LAYOUT_32((offsetof(ReferenceResource, references) == 4), "Resource count offset");

void __cdecl memory_free_005cfccc(void* memory);
bool __cdecl release_resource_005d3e60(ReferenceResource* resource);
bool __cdecl release_resource_005d3e90(ReferenceResource* resource);
std::int32_t __cdecl file_open_read_005cfd0e(PapyFile** file, const char* name);
std::int32_t __cdecl file_close_005cfd08(PapyFile* file);
extern std::uint32_t metadata_value_00b6e9c8;
extern std::uint32_t metadata_class_00b6f450;
extern char metadata_text_00b6e9fc[8];

}
}
