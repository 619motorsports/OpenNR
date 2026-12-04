#pragma once
#include <cstdint>

namespace nr::physics {
extern void *const group_descriptor_table_006f863c[6];
extern char group_descriptor_name_00754ef0[16];
std::uint32_t __cdecl allocate_model_child_array_005d8d50(std::uint32_t);
void *__cdecl create_model_group_005d7e30();
void *__fastcall construct_model_group_005d8e00(void *);
std::uint8_t __fastcall copy_model_group_005d8e20(void *, void *, void *,
                                                  void *);
void __fastcall dispose_model_group_005d8ea0(void *);
void __fastcall describe_model_group_005d8f00(void *, void *, void *);
std::uint32_t __fastcall query_model_group_005d8f40(void *, void *, void *);
void *__fastcall clone_model_group_005d8f80(void *, void *, void *);
const char *__fastcall model_group_class_005e3bb0(void *);
void *__fastcall delete_model_group_005e3bc0(void *, void *, std::uint32_t);
} // namespace nr::physics

namespace nr2003::server {
std::uint32_t __cdecl allocate_model_child_array_005d8860(std::uint32_t);
}
