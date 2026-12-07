#pragma once
#include "../platform/msvc_alias.h"

#include <cstdint>

class PapyFile;
class PersistentObject;

namespace nr::physics {

extern std::uint8_t track_model_groups_00761080[];
extern void *volatile track_model_shared_00bd786c;

std::int32_t __cdecl track_model_group_count_0040ecf0();
extern const char *volatile track_model_group_names_0071f8d0[];
extern const char *volatile track_model_action_names_0074bab8[];
extern char track_model_directory_0074baec[];
extern char track_model_time_key_0074baf4[];
extern char track_model_paint_key_0074bb00[];
extern char track_model_time_key_0074bb0c[];
extern char track_model_paint_key_0074bb18[];

std::uint32_t __cdecl initialize_track_model_group_00525bd0(std::uint8_t *,
                                                            const char *);
std::uint32_t __cdecl load_track_model_resource_005d3eb0(const char *,
                                                         void *volatile *,
                                                         std::uint32_t,
                                                         std::uint32_t);
std::uint32_t __cdecl
read_model_persistent_005d3720(PapyFile *, PersistentObject *volatile *);
std::uint32_t __cdecl
load_model_persistent_005d36d0(const char *, PersistentObject *volatile *);
std::uint32_t __cdecl create_model_resource_005d38c0(PersistentObject *,
                                                     void *volatile *,
                                                     std::uint32_t,
                                                     std::uint32_t);
void *__cdecl create_track_groove_descriptor_005e4de0();

} // namespace nr::physics

namespace nr2003::server {
std::uint32_t __cdecl load_track_archive_005d31e0(const char *,
                                                  PersistentObject **);
std::uint32_t __cdecl read_track_archive_005d3230(PapyFile *,
                                                  PersistentObject *volatile *);
std::uint32_t __cdecl create_model_resource_005d33d0(PersistentObject *,
                                                     void *volatile *,
                                                     std::uint32_t,
                                                     std::uint32_t);
std::uint32_t __cdecl load_track_model_resource_005d39c0(const char *,
                                                         void *volatile *,
                                                         std::uint32_t,
                                                         std::uint32_t);
void *__cdecl create_track_groove_descriptor_005e48f0();

struct ClassModelRequest {
  std::uint32_t context;
  std::int32_t slot;
  std::int32_t car_class;
};
NR_ASSERT_LAYOUT_32((sizeof(ClassModelRequest) == 12), "");

std::uint32_t __cdecl build_class_model_filename_00428680(ClassModelRequest *,
                                                          char *, std::int32_t);
std::uint32_t __cdecl build_class_model_ui_filename_00428710(ClassModelRequest *,
                                                             char *,
                                                             std::int32_t);
std::uint32_t __cdecl load_selected_series_model_004287a0(void *volatile *,
                                                          const char *);

std::uint32_t __cdecl initialize_pace_car_model_00429370(std::uint8_t *,
                                                         ClassModelRequest *);
std::uint32_t __cdecl initialize_race_car_model_00429a80(std::uint8_t *,
                                                         ClassModelRequest *);
std::uint32_t __cdecl initialize_class_resources_0042ae00();
void __cdecl initialize_session_track_models_0042ad40(void *, void *);
} // namespace nr2003::server

namespace nr2003::core {
struct ClassModelRequest {
  std::uint32_t context;
  std::int32_t slot;
  std::int32_t car_class;
};
NR_ASSERT_LAYOUT_32((sizeof(ClassModelRequest) == 12), "");

std::uint32_t __cdecl build_class_model_filename_00428680(ClassModelRequest *,
                                                          char *, std::int32_t);
std::uint32_t __cdecl build_class_model_ui_filename_00428710(ClassModelRequest *,
                                                             char *,
                                                             std::int32_t);
std::uint32_t __cdecl load_selected_series_model_004287a0(void *volatile *,
                                                          const char *);

std::uint32_t __cdecl initialize_pace_car_model_00429370(std::uint8_t *,
                                                         ClassModelRequest *);
std::uint32_t __cdecl initialize_race_car_model_00429a80(std::uint8_t *,
                                                         ClassModelRequest *);
std::uint32_t __cdecl initialize_class_resources_0042ae00();
void __cdecl initialize_session_track_models_0042ad40(void *, void *);
} // namespace nr2003::core
