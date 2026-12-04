#pragma once
#include "ogl_texture_upload.h"

namespace nr::graphics {
extern const float ogl_texture_priority_step_100653d8;
extern const float ogl_texture_priority_limit_10066180;
extern char ogl_texture_eviction_path_10072348[66];
std::uint32_t __fastcall evict_ogl_texture_mip_10036130(void*);
}
