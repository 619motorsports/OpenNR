#pragma once

#include <cstdint>

class PapyFile;
class PersistentObject;

namespace nr::physics {

extern std::uint8_t track_model_groups_00761080[];
extern void* volatile track_model_shared_00bd786c;

std::int32_t __cdecl track_model_group_count_0040ecf0();
extern const char* volatile track_model_group_names_0071f8d0[];
extern const char* volatile track_model_action_names_0074bab8[];
extern char track_model_directory_0074baec[];
extern char track_model_time_key_0074baf4[];
extern char track_model_paint_key_0074bb00[];
extern char track_model_time_key_0074bb0c[];
extern char track_model_paint_key_0074bb18[];

std::uint32_t __cdecl initialize_track_model_group_00525bd0(std::uint8_t*, const char*);
std::uint32_t __cdecl load_track_model_resource_005d3eb0(const char*, void* volatile*, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl read_model_persistent_005d3720(PapyFile*, PersistentObject* volatile*);
std::uint32_t __cdecl load_model_persistent_005d36d0(const char*, PersistentObject* volatile*);
std::uint32_t __cdecl create_model_resource_005d38c0(PersistentObject*, void* volatile*, std::uint32_t, std::uint32_t);

}
