#include "ogl_light_registration.h"
#include "ogl_resource_reader_cache.h"
namespace nr::graphics {
// rend_ogl.dll1000FB10..1000FB14 and1000FB50..1000FB54,5 bytes each; native CRT entry transport.
__declspec(naked) void* __cdecl initialize_ogl_infinite_light_registration_1000fb10(){
 __asm jmp register_ogl_infinite_light_descriptor_1000fb20
}
__declspec(naked) void* __cdecl initialize_ogl_point_light_registration_1000fb50(){
 __asm jmp register_ogl_point_light_descriptor_1000fb60
}
// rend_ogl.dll1000FB20..1000FB47,40 bytes. Preserve publication before the next-link store.
void* __cdecl register_ogl_infinite_light_descriptor_1000fb20(){
 ogl_infinite_light_registration_10079e24.name=ogl_infinite_light_descriptor_name_1006ecc8;
 ogl_infinite_light_registration_10079e24.create=create_ogl_infinite_light_reference_10010120;
 auto* registry=get_ogl_resource_reader_registry_10006090();
 auto* previous=ogl_frame_field<OglLightDescriptorRegistration*>(registry,0);
 ogl_frame_field<OglLightDescriptorRegistration*>(registry,0)=&ogl_infinite_light_registration_10079e24;
 ogl_infinite_light_registration_10079e24.next=previous;
 return registry;
}
// rend_ogl.dll1000FB60..1000FB87,40 bytes.
void* __cdecl register_ogl_point_light_descriptor_1000fb60(){
 ogl_point_light_registration_10079e30.name=ogl_point_light_descriptor_name_1006ece0;
 ogl_point_light_registration_10079e30.create=create_ogl_point_light_reference_10010150;
 auto* registry=get_ogl_resource_reader_registry_10006090();
 auto* previous=ogl_frame_field<OglLightDescriptorRegistration*>(registry,0);
 ogl_frame_field<OglLightDescriptorRegistration*>(registry,0)=&ogl_point_light_registration_10079e30;
 ogl_point_light_registration_10079e30.next=previous;
 return registry;
}
}
