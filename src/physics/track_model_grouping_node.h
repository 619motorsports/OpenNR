#pragma once
#include <cstdint>

class Archive;
namespace nr::physics {
extern void *const grouping_node_table_006f8624[6];
extern char grouping_node_name_00754ed8[23];
void *__fastcall construct_grouping_node_005d8da0(void *);
void __fastcall dispose_grouping_node_005d8dc0(void *);
bool __fastcall copy_grouping_node_data_005d8dd0(void *, void *, void *,
                                                 void *);
const char *__fastcall grouping_node_class_005e3b70(void *);
void *__fastcall delete_grouping_node_005e3b80(void *, void *, std::uint32_t);
} // namespace nr::physics

namespace nr2003::server {
void *__fastcall initialize_child_node_005d8890(void *);
void __fastcall dispose_child_node_005d88a0(void *);
std::uint32_t __fastcall archive_child_node_005dfe70(void *, void *, Archive *);
void *__fastcall construct_grouping_node_005d88b0(void *);
void __fastcall dispose_grouping_node_005d88d0(void *);
bool __fastcall copy_grouping_node_data_005d88e0(void *, void *, void *,
                                                 void *);
std::uint32_t __fastcall archive_model_transform_005dfed0(void *, void *,
                                                          Archive *);
} // namespace nr2003::server
