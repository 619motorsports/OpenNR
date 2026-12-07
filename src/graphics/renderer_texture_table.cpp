#include "renderer_texture_descriptor.h"
#if defined(NR2003_SERVER_FOREGROUND)
#include "../physics/track_model_descriptor_startup.h"
#endif

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error The texture descriptor uses the Win32 MSVC ABI.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

const char* __fastcall texture_descriptor_name_005e3e70(void*) {
    return "TextureDescriptor"; // 007541B0
}

// Server 006F78C8.
#pragma section(".rdata$texture", read)
__declspec(allocate(".rdata$texture")) void* texture_descriptor_table_006f78c8[8] = {
    reinterpret_cast<void*>(&archive_texture_descriptor_005e24f0),
    reinterpret_cast<void*>(&texture_descriptor_name_005e3e70),
    reinterpret_cast<void*>(&destroy_texture_descriptor_005e3e80),
    reinterpret_cast<void*>(&describe_renderer_object_005d87d0),
    reinterpret_cast<void*>(&query_renderer_object_005d87f0),
    reinterpret_cast<void*>(&copy_texture_graph_005de7f0),
    reinterpret_cast<void*>(&load_texture_descriptor_005e2640),
    reinterpret_cast<void*>(&set_texture_filename_005de5f0),
};

// Server 005D8240 / 005D8250, CRT slot 3445.
void __cdecl cpp_initializer_005d8240() {
    auto* record = reinterpret_cast<nr::physics::ModelDescriptorRegistration*>(
        server_zero_state_00760000 + (0x00f6d384 - 0x00760000));
    record->name = "TextureDescriptor"; // 007538C0
    record->factory = create_texture_descriptor_005d8210;
    auto* head = nr2003::core::LoadingHeadAccess::getHead();
    record->next = *head;
    *head = reinterpret_cast<PersistentLoadingInfo*>(record);
}
}
#else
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
#endif

