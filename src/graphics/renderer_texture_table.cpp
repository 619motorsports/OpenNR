#include "renderer_texture_descriptor.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x006f88c8, bounded by 0x006f88e8.
#pragma section(".rdata$texture", read)
__declspec(allocate(".rdata$texture")) void* texture_descriptor_table_006f88c8[8] = {
    reinterpret_cast<void*>(&archive_texture_descriptor_005e29e0),
    reinterpret_cast<void*>(&texture_descriptor_name_005e4360),
    reinterpret_cast<void*>(&destroy_texture_descriptor_005e4370),
    reinterpret_cast<void*>(&describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(&query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(&copy_texture_graph_005dece0),
    reinterpret_cast<void*>(&load_texture_descriptor_005e2b30),
    reinterpret_cast<void*>(&set_texture_filename_005deae0),
};

}

