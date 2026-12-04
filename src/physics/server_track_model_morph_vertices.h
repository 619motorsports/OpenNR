#pragma once
#include <cstdint>

class Archive;

namespace nr2003::server {
void *__fastcall construct_model_morph_vertices_005dac30(void *);
void __fastcall dispose_model_morph_vertices_005dacc0(void *);
std::uint32_t __fastcall copy_model_morph_vertices_005db620(void *, void *,
                                                            void *, void *);
void __fastcall describe_model_morph_vertices_005dc2a0(void *, void *, void *);
void *__fastcall build_model_morph_vertices_005db510(void *, void *, void *);
std::uint32_t __fastcall morph_vertices_count_005db5e0(void *);
void __fastcall morph_vertices_coordinates_005db5f0(void *, void *,
                                                    std::uint32_t, float *);
std::uint32_t __fastcall archive_model_morph_vertices_005e1240(void *, void *,
                                                               Archive *);
std::uint32_t __cdecl copy_morph_rows_005e43f0(void **, void *, std::uint32_t,
                                               std::uint32_t);
std::uint32_t __cdecl allocate_morph_array_00470c70(std::uint32_t,
                                                    std::uint32_t, const char *,
                                                    const char *,
                                                    std::uint32_t);
extern char morph_array_dimension_00754058[12];
extern char morph_row_dimension_00754064[12];
extern char morph_array_file_00754070[60];
} // namespace nr2003::server
