#pragma once
#include <cstdint>

class Archive;
namespace nr2003::server {
void *__fastcall initialize_vertex_channels_005d9b90(void *);
void __fastcall dispose_vertex_channels_005d9bf0(void *);
bool __fastcall copy_vertex_channels_005d9dd0(void *, void *, void *, void *,
                                              std::uint32_t);
std::uint32_t __fastcall
archive_vertex_channels_005e0750(void *, void *, Archive *, std::uint32_t);
void *__fastcall destroy_vertex_channels_005e38f0(void *, void *,
                                                  std::uint32_t);
} // namespace nr2003::server
