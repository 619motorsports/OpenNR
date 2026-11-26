#include "renderer_texture_image_lifetime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// NR2003.exe 005EA8B0..005EA8BB.
__declspec(noinline) void* __fastcall texture_image_cache_end_005ea8b0(void* tree, void*, void* output) {
    *static_cast<ResourceNodeBase**>(output) = &static_cast<ResourceTree*>(tree)->sentinel;
    return output;
}

}

