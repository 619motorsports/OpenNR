#pragma once

#include <cstdint>

class Archive;

namespace nr2003::server {

void *__fastcall initialize_renderer_node_base_005ddcd0(void *);
void __fastcall dispose_renderer_node_base_005ddd20(void *);
bool __fastcall copy_renderer_node_links_005ddd50(void *, void *, void *,
                                                  void *);
std::uint32_t __fastcall archive_renderer_node_base_005e2100(void *, void *,
                                                             Archive *);
void __fastcall visit_renderer_node_base_005e3ce0(void *, void *, void *);

} // namespace nr2003::server
