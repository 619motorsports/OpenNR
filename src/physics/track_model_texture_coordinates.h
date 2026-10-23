#pragma once
#include "track_model_descriptor_startup.h"
#include "graphics/renderer_vertices.h"

namespace nr::physics {
extern void* const texture_coordinates_table_006f8740[6];
extern void* const texture_coordinate_channels_table_006f8758[1];
extern char texture_coordinates_class_00754fbc[24];
extern char texture_coordinates_registration_name_00754720[24];
extern ModelDescriptorRegistration texture_coordinates_registration_00f6e374;
void* __cdecl create_model_texture_coordinates_005d8150();
void** __cdecl start_texture_coordinates_registration_005d8180();
void** __cdecl initialize_texture_coordinates_registration_005d8190();
void* __fastcall construct_model_texture_coordinates_005db030(void*);
void __fastcall dispose_model_texture_coordinates_005db060(void*);
std::uint32_t __fastcall copy_model_texture_coordinates_005db090(void*, void*, void*, void*);
void* __fastcall clone_model_texture_coordinates_005db0d0(void*, void*, void*);
std::uint32_t __fastcall archive_model_texture_coordinates_005e0ed0(void*, void*, Archive*);
const char* __fastcall model_texture_coordinates_class_005e3e50(void*);
void* __fastcall delete_model_texture_coordinates_005e3e60(void*, void*, std::uint32_t);
void* __fastcall delete_texture_coordinate_channels_005e4a40(void*, void*, std::uint32_t);
}
