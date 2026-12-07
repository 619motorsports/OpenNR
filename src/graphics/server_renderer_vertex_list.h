#pragma once
#include <cstdint>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__))
#error Server VertexList providers require Win32 MSVC.
#endif

class Archive;
namespace nr2003::server {
void *__fastcall initialize_vertex_list_005d9b10(void *);
void __fastcall dispose_vertex_list_005d9b80(void *);
std::uint32_t __fastcall archive_vertex_list_005e06f0(void *, void *,
                                                      Archive *);
void *__cdecl allocate_vertex_channel_005d9b20(std::uint32_t);
void *__cdecl allocate_vertex_indices_005ddcf0(std::uint32_t);
void __fastcall dispose_region_morph_record_005e3a20(void *);
} // namespace nr2003::server
