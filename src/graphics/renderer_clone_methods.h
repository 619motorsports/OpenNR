#pragma once

#include "renderer_clone.h"
#include "runtime/rts.h"

namespace nr2003::menus {

// This original table and formatter remain source dependencies.
extern void *persistent_object_table_006e97e4[3];
void *__fastcall delete_persistent_object_00401d60(void *, void *,
                                                   std::uint8_t);
std::int32_t __cdecl renderer_diagnostic_006c75a5(const char *, ...);

void __fastcall dispose_renderer_object_005d8c20(void *);
void __fastcall dispose_renderer_node_base_005de210(void *);
void __fastcall dispose_renderer_node_005de620(void *);
void __fastcall dispose_renderer_clone_005de940(void *);
void *__fastcall destroy_renderer_object_005e3b00(void *, void *,
                                                  std::uint32_t);
void *__fastcall destroy_renderer_node_base_005e41f0(void *, void *,
                                                     std::uint32_t);
void *__fastcall destroy_renderer_node_005e42b0(void *, void *, std::uint32_t);
void *__fastcall destroy_renderer_clone_005e4330(void *, void *, std::uint32_t);
const char *__fastcall renderer_object_name_005e3af0(void *);
const char *__fastcall renderer_node_base_name_005e41e0(void *);
const char *__fastcall renderer_node_name_005e42a0(void *);
const char *__fastcall renderer_clone_name_005e4320(void *);
void __fastcall renderer_node_base_visit_005e41d0(void *, void *, void *);
void __cdecl pure_call_006c4ac0();
std::uint32_t __fastcall archive_renderer_object_005e0300(void *, void *,
                                                          Archive *);
std::uint32_t __fastcall archive_renderer_node_base_005e25f0(void *, void *,
                                                             Archive *);
std::uint32_t __fastcall archive_renderer_node_005e27a0(void *, void *,
                                                        Archive *);
std::uint32_t __fastcall archive_renderer_clone_005e2960(void *, void *,
                                                         Archive *);
void *__fastcall begin_renderer_description_005d8b90(void *, void *, void *,
                                                     void *);
void __fastcall end_renderer_description_005d8be0(void *);
void __fastcall increase_renderer_indent_005ed8c0(void *);
void __fastcall decrease_renderer_indent_005ed8f0(void *);
void __fastcall describe_renderer_object_005d8cc0(void *, void *, void *);
std::uint32_t __fastcall query_renderer_object_005d8ce0(void *, void *, void *);
void __fastcall describe_renderer_node_005de790(void *, void *, void *);
void *__fastcall copy_renderer_node_graph_005de7d0(void *, void *, void *);
void __fastcall visit_renderer_node_005de650(void *, void *, void *);
void __fastcall describe_renderer_clone_005de9d0(void *, void *, void *);
std::uint32_t __fastcall query_renderer_clone_005dea20(void *, void *, void *);
void *__fastcall copy_renderer_clone_graph_005dea70(void *, void *, void *);
bool __fastcall copy_renderer_clone_links_005de970(void *, void *, void *,
                                                   void *);
bool __fastcall copy_renderer_node_data_005de720(void *, void *, void *,
                                                 void *);
bool __fastcall copy_renderer_object_data_005d8cf0(void *, void *, void *,
                                                   void *);
bool __fastcall copy_renderer_node_links_005de240(void *, void *, void *,
                                                  void *);
void *__cdecl allocate_renderer_coordinates_005de1e0(std::uint32_t);

} // namespace nr2003::menus

namespace nr2003::server {

// Server CRT stdout (0075BD20); not the Main formatter or host printf.
std::int32_t __cdecl renderer_diagnostic_006c70b5(const char *, ...);
std::uint64_t __cdecl renderer_diagnostic_registers_006c70b5(const char *, ...);
void *__fastcall begin_renderer_description_005d86a0(void *, void *, void *,
                                                     void *);
void __fastcall end_renderer_description_005d86f0(void *);
extern const void *const renderer_object_table_006f75f4[6];
void *__fastcall initialize_renderer_object_005d8710(void *);
void __fastcall dispose_renderer_object_005d8730(void *);
const char *__fastcall renderer_object_name_005e3600(void *);
void __fastcall describe_renderer_object_005d87d0(void *, void *, void *);
std::uint32_t __fastcall query_renderer_object_005d87f0(void *, void *, void *);
std::uint32_t __fastcall archive_renderer_object_005dfe10(void *, void *,
                                                          Archive *);
bool __fastcall copy_renderer_object_data_005d8800(void *, void *, void *,
                                                   void *);

} // namespace nr2003::server
