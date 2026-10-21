#include "ogl_point_light.h"
#include "ogl_compiled_state.h"
#include "ogl_named_resource.h"
#include <intrin.h>
#pragma optimize("",off)
namespace nr::graphics {
// rend_ogl.dll 1000FCE0..1000FDA5,198 bytes. Publication precedes the final construction stores.
__declspec(noinline) std::uint32_t __fastcall create_ogl_point_light_1000fce0(void* renderer,void*,void**) {
 auto* home=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
 void* allocation=renderer;
 if(!ogl_mem_allocate_10057d0e(&allocation,92)||!allocation){
  *reinterpret_cast<void* volatile*>(*home)=nullptr;return 0;
 }
 ogl_frame_field<void*>(allocation,0)=ogl_named_resource_table_10065550;
 ogl_frame_field<std::uint32_t>(allocation,8)=1;
 ogl_frame_field<const void*>(allocation,12)=ogl_pool_table_1006597c;
 for(unsigned offset=16;offset<=40;offset+=4)ogl_frame_field<std::uint32_t>(allocation,offset)=0;
 ogl_frame_field<std::uint8_t>(allocation,44)=0;
 ogl_frame_field<const void*>(allocation,4)=ogl_light_reference_base_table_10065938;
 ogl_frame_field<const void*>(allocation,12)=ogl_light_archive_base_table_1006592c;
 ogl_frame_field<std::uint32_t>(allocation,68)=0x3f800000;
 ogl_frame_field<std::uint32_t>(allocation,64)=0x3f800000;
 ogl_frame_field<std::uint32_t>(allocation,60)=0x3f800000;
 auto* output=reinterpret_cast<void* volatile*>(*home);
 ogl_frame_field<std::uint32_t>(allocation,72)=0;
 ogl_frame_field<std::uint32_t>(allocation,76)=0;
 *output=allocation;
 ogl_frame_field<std::uint32_t>(allocation,80)=0;
 ogl_frame_field<std::uint32_t>(allocation,84)=0;
 ogl_frame_field<std::uint32_t>(allocation,88)=0x40800000;
 ogl_frame_field<const void*>(allocation,0)=ogl_point_light_table_10065914;
 ogl_frame_field<const void*>(allocation,4)=ogl_point_light_reference_table_100658d0;
 ogl_frame_field<const void*>(allocation,12)=ogl_point_light_archive_table_100658c4;
 ogl_frame_field<std::uint32_t>(allocation,56)=0;
 ogl_frame_field<std::uint32_t>(allocation,52)=0;
 ogl_frame_field<std::uint32_t>(allocation,48)=0;
 return 1;
}
// rend_ogl.dll 1000FDB0..1000FDD3,36 bytes. Receiver is the secondary interface at allocation+4.
void __fastcall destroy_ogl_point_light_1000fdb0(void* reference){
 ogl_frame_field<const void*>(reference,static_cast<std::size_t>(-4))=ogl_point_light_table_10065914;
 const auto allocation=reinterpret_cast<std::uintptr_t>(reference)-4u;
 ogl_frame_field<const void*>(reference,0)=ogl_point_light_reference_table_100658d0;
 ogl_frame_field<const void*>(reference,8)=ogl_point_light_archive_table_100658c4;
 ogl_frame_field<void*>(allocation?reference:nullptr,0)=ogl_pool_table_100658bc;
}
// rend_ogl.dll 10010290..100102A7,24 bytes. The third public word is read after the first store.
__declspec(noinline) void __fastcall set_ogl_point_light_position_10010290(void* object,void*,std::uint32_t,std::uint32_t,std::uint32_t){
 auto* words=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
 const auto x=words[0],y=words[1];ogl_frame_field<std::uint32_t>(object,72)=x;
 const auto z=words[2];ogl_frame_field<std::uint32_t>(object,76)=y;ogl_frame_field<std::uint32_t>(object,80)=z;
}
// rend_ogl.dll 100102B0..100102C9,26 bytes. Forward copies retain partial overlap.
void __fastcall set_ogl_point_light_first_vector_100102b0(void* object,void*,const void* input){
 auto* source=const_cast<void*>(input);
 ogl_frame_field<std::uint32_t>(object,48)=ogl_frame_field<std::uint32_t>(source,0);
 ogl_frame_field<std::uint32_t>(object,52)=ogl_frame_field<std::uint32_t>(source,4);
 ogl_frame_field<std::uint32_t>(object,56)=ogl_frame_field<std::uint32_t>(source,8);
}
// rend_ogl.dll 100102D0..100102E9,26 bytes.
void __fastcall set_ogl_point_light_second_vector_100102d0(void* object,void*,const void* input){
 auto* source=const_cast<void*>(input);
 ogl_frame_field<std::uint32_t>(object,60)=ogl_frame_field<std::uint32_t>(source,0);
 ogl_frame_field<std::uint32_t>(object,64)=ogl_frame_field<std::uint32_t>(source,4);
 ogl_frame_field<std::uint32_t>(object,68)=ogl_frame_field<std::uint32_t>(source,8);
}
// rend_ogl.dll 100102F0..10010307,24 bytes. Read the final pair before either final store.
void* __fastcall get_ogl_point_light_position_100102f0(void* object,void*,void* output){
 ogl_frame_field<std::uint32_t>(output,0)=ogl_frame_field<std::uint32_t>(object,72);
 const auto y=ogl_frame_field<std::uint32_t>(object,76),z=ogl_frame_field<std::uint32_t>(object,80);
 ogl_frame_field<std::uint32_t>(output,4)=y;ogl_frame_field<std::uint32_t>(output,8)=z;return output;
}
// rend_ogl.dll 10010310..10010315,6 bytes.
const char* __fastcall get_ogl_point_light_name_10010310(void*){return ogl_point_light_name_1006ed08;}
// rend_ogl.dll 10010320..10010345,38 bytes. The public flag byte follows destruction.
__declspec(noinline) void* __fastcall delete_ogl_point_light_10010320(void* reference,void*,std::uint32_t){
 auto* flag=reinterpret_cast<volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
 destroy_ogl_point_light_1000fdb0(reference);
 const auto allocation=reinterpret_cast<std::uintptr_t>(reference)-4u;
 if((*flag&1u)&&allocation)ogl_mem_free_10057d08(reinterpret_cast<void*>(allocation));
 return reinterpret_cast<void*>(allocation);
}
// rend_ogl.dll 10010350..100103C6,119 bytes. This constructor leaves bytes45..47 unchanged.
void* __fastcall construct_ogl_point_light_10010350(void* object){
 ogl_frame_field<std::uint32_t>(object,8)=1;
 ogl_frame_field<const void*>(object,12)=ogl_pool_table_1006597c;
 for(unsigned offset=16;offset<=40;offset+=4)ogl_frame_field<std::uint32_t>(object,offset)=0;
 ogl_frame_field<std::uint8_t>(object,44)=0;
 ogl_frame_field<const void*>(object,4)=ogl_light_reference_base_table_10065938;
 ogl_frame_field<const void*>(object,12)=ogl_light_archive_base_table_1006592c;
 for(unsigned offset=72;offset<=84;offset+=4)ogl_frame_field<std::uint32_t>(object,offset)=0;
 ogl_frame_field<std::uint32_t>(object,56)=0;ogl_frame_field<std::uint32_t>(object,52)=0;ogl_frame_field<std::uint32_t>(object,48)=0;
 ogl_frame_field<std::uint32_t>(object,88)=0x40800000;
 ogl_frame_field<const void*>(object,0)=ogl_point_light_table_10065914;
 ogl_frame_field<const void*>(object,4)=ogl_point_light_reference_table_100658d0;
 ogl_frame_field<const void*>(object,12)=ogl_point_light_archive_table_100658c4;
 ogl_frame_field<std::uint32_t>(object,68)=0x3f800000;ogl_frame_field<std::uint32_t>(object,64)=0x3f800000;ogl_frame_field<std::uint32_t>(object,60)=0x3f800000;
 return object;
}
// rend_ogl.dll 100103F0..100103F7 and10010400..10010407,8 bytes each.
void __fastcall retain_ogl_point_light_archive_100103f0(void* object){retain_ogl_light_10010260(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object)-12u));}
bool __fastcall release_ogl_point_light_archive_10010400(void* object){return release_ogl_light_10010270(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object)-12u));}
// rend_ogl.dll 10016C00..10016C09,10 bytes.
void* __fastcall get_ogl_light_reference_10016c00(void* reference){return reinterpret_cast<std::uintptr_t>(reference)==4u?nullptr:reference;}
// rend_ogl.dll 100103D0..100103E0,17 bytes. Return EAX retains the output pointer.
void* __fastcall get_ogl_light_array_end_100103d0(void* array,void*,void** output){
 const auto count=ogl_frame_field<std::uint32_t>(array,0);
 const auto base=ogl_frame_field<std::uint32_t>(array,12);
 *reinterpret_cast<void* volatile*>(output)=reinterpret_cast<void*>(base+count*4u);return output;
}
}
