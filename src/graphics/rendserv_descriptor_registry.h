#pragma once
#include "../platform/msvc_alias.h"

#include "rendserv_control_services.h"

namespace nr::graphics {

using DescriptorFactory = RendservRefCounted* (__cdecl*)(void*);

struct RendservDescriptorRegistration {
    RendservDescriptorRegistration* next;
    const char* name;
    DescriptorFactory factory;
};

NR_ASSERT_LAYOUT_32((sizeof(RendservDescriptorRegistration) == 0xc &&
              offsetof(RendservDescriptorRegistration, name) == 4 &&
              offsetof(RendservDescriptorRegistration, factory) == 8), "");

extern "C" {
extern volatile std::int32_t rendserv_descriptor_depth_1003e4fc;
RendservDescriptorRegistration** __cdecl rendserv_descriptor_registry_head_10005250();
void __cdecl rendserv_register_descriptor(RendservDescriptorRegistration*, const char*, DescriptorFactory);
RendservRefCounted* __cdecl rendserv_compile_descriptor_10005130(void*);
void __cdecl rendserv_descriptor_cache_reset_100108a7();
void __cdecl rendserv_descriptor_cache_reset_10010a90();
}

} // namespace nr::graphics
