#pragma once
#include "background_state_update.h"

namespace nr2003::core {
extern void* const svcar_descriptor_table_006f766c[3];
extern char svcar_descriptor_name_00752fb4[16];
// Byte view of the ten-slot readonly owner in embedded_car_table.asm.
extern std::uint8_t svcar_embedded_table_006f3dc4[];
void* __fastcall construct_svcar_descriptor_005befe0(void*);
std::uint32_t __fastcall archive_svcar_descriptor_005bf290(void*,void*,void*);
const char* __fastcall svcar_descriptor_class_005c1320(void*);
void* __fastcall delete_svcar_descriptor_005c1330(void*,void*,std::uint32_t);
std::uint32_t __fastcall publish_svcar_descriptor_0059bd70(void*,void*,void*);
std::uint32_t* __fastcall insert_background_car_tree_0059cf40(void*,void*,std::uint32_t*,const std::uint32_t*);
}
