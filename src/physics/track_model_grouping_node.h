#pragma once
#include <cstdint>

namespace nr::physics {
extern void* const grouping_node_table_006f8624[6];
extern char grouping_node_name_00754ed8[23];
void* __fastcall construct_grouping_node_005d8da0(void*);
void __fastcall dispose_grouping_node_005d8dc0(void*);
bool __fastcall copy_grouping_node_data_005d8dd0(void*, void*, void*, void*);
const char* __fastcall grouping_node_class_005e3b70(void*);
void* __fastcall delete_grouping_node_005e3b80(void*, void*, std::uint32_t);
}
