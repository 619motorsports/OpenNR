#pragma once
#include "../platform/msvc_alias.h"
#include "rts_loading_registry.h"
#include <cstddef>

namespace nr::physics {
struct ModelDescriptorRegistration {
    void* volatile next;
    const char* volatile name;
    RtsPersistentFactory volatile factory;
};
NR_ASSERT_LAYOUT_32((sizeof(ModelDescriptorRegistration) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelDescriptorRegistration, name) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelDescriptorRegistration, factory) == 8), "");
extern ModelDescriptorRegistration group_registration_00f6e320;
extern ModelDescriptorRegistration lod_registration_00f5e8d4;
extern char group_registration_name_00754688[16];
extern char lod_registration_name_00754698[20];
void** __cdecl main_loading_info_head_005cfcea();
void** __cdecl initialize_group_registration_005d7e70();
void** __cdecl start_group_registration_005d7e60();
void** __cdecl initialize_lod_registration_005d7ee0();
void** __cdecl start_lod_registration_005d7ed0();
}
