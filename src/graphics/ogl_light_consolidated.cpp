#include "ogl_point_light.h"
#include "ogl_compiled_state.h"
#include "ogl_named_resource.h"
#include <intrin.h>
#include "ogl_light_registration.h"
#include "ogl_resource_reader_cache.h"
#include <cstring>

// === src/graphics/ogl_light_descriptor_factories.cpp ===
#pragma optimize("",off)
namespace nr::graphics {
namespace {
struct BoundsValues {double x,y,z;};
std::uint32_t rounded_word(const volatile double* input){
 const float narrowed=static_cast<float>(*input);
 std::uint32_t result;
 std::memcpy(&result,&narrowed,sizeof(result));
 return result;
}
void calculate_bounds(void* descriptor,bool subtract,BoundsValues& result){
 const double radius=ogl_frame_field<double>(descriptor,36);
 const double x=ogl_frame_field<double>(descriptor,44);
 const double y=ogl_frame_field<double>(descriptor,52);
 const double z=ogl_frame_field<double>(descriptor,60);
 if(subtract){
  result.x=x-radius;
  result.y=y-radius;
  result.z=z-radius;
 }else{
  result.x=x+radius;
  result.y=y+radius;
  result.z=z+radius;
 }
}
void extend_bounds(void* object,const BoundsValues& values){
 const double components[]={values.x,values.y,values.z};
 if(ogl_frame_field<std::uint8_t>(object,44)==0){
  ogl_frame_field<float>(object,32)=static_cast<float>(values.x);
  ogl_frame_field<float>(object,20)=static_cast<float>(values.x);
  ogl_frame_field<std::uint8_t>(object,44)=1;
  ogl_frame_field<float>(object,36)=static_cast<float>(values.y);
  ogl_frame_field<float>(object,24)=static_cast<float>(values.y);
  ogl_frame_field<float>(object,40)=static_cast<float>(values.z);
  ogl_frame_field<float>(object,28)=static_cast<float>(values.z);
  return;
 }
 for(unsigned i=0;i<3;++i){
  auto* maximum=&ogl_frame_field<float>(object,32+4*i);
  if(components[i]>static_cast<double>(*maximum))*maximum=static_cast<float>(components[i]);
  auto* minimum=&ogl_frame_field<float>(object,20+4*i);
  if(components[i]<static_cast<double>(*minimum))*minimum=static_cast<float>(components[i]);
 }
}
using SetWords=void (__thiscall*)(void*,std::uint32_t,std::uint32_t,std::uint32_t);
using SetVector=void (__thiscall*)(void*,const void*);
void set_descriptor_vectors(void* object,void* descriptor,unsigned first_double){
 auto* table=ogl_frame_field<void*>(object,0);
 const auto z=rounded_word(&ogl_frame_field<double>(descriptor,first_double+16));
 const auto y=rounded_word(&ogl_frame_field<double>(descriptor,first_double+8));
 const auto x=rounded_word(&ogl_frame_field<double>(descriptor,first_double));
 ogl_frame_field<SetWords>(table,8)(object,x,y,z);
 table=ogl_frame_field<void*>(object,0);
 ogl_frame_field<SetVector>(table,12)(object,reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(descriptor)+12u));
 table=ogl_frame_field<void*>(object,0);
 ogl_frame_field<SetVector>(table,16)(object,reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(descriptor)+24u));
}
}
// rend_ogl.dll 1000FC20..1000FCDD,190 bytes. Descriptor is read after allocation.
__declspec(noinline) void* __cdecl create_ogl_infinite_light_descriptor_1000fc20(void*,std::uint32_t,std::uint32_t){
 auto* homes=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
 void* allocation;
 if(!ogl_mem_allocate_10057d0e(&allocation,48)||!allocation)return nullptr;
 auto* descriptor=reinterpret_cast<void*>(homes[0]);
 ogl_frame_field<void*>(allocation,0)=ogl_named_resource_table_10065550;
 const auto z=rounded_word(&ogl_frame_field<double>(descriptor,52));
 ogl_frame_field<std::uint32_t>(allocation,8)=1;
 ogl_frame_field<void*>(allocation,4)=ogl_pool_table_100658bc;
 const auto y=rounded_word(&ogl_frame_field<double>(descriptor,44));
 ogl_frame_field<const void*>(allocation,0)=ogl_infinite_light_table_100658a8;
 ogl_frame_field<const void*>(allocation,4)=ogl_infinite_light_reference_table_100658a0;
 const auto x=rounded_word(&ogl_frame_field<double>(descriptor,36));
 ogl_frame_field<std::uint32_t>(allocation,36)=0x3f800000;
 ogl_frame_field<std::uint32_t>(allocation,40)=0;
 ogl_frame_field<std::uint32_t>(allocation,44)=0;
 ogl_frame_field<std::uint32_t>(allocation,20)=0;ogl_frame_field<std::uint32_t>(allocation,16)=0;ogl_frame_field<std::uint32_t>(allocation,12)=0;
 ogl_frame_field<std::uint32_t>(allocation,32)=0;ogl_frame_field<std::uint32_t>(allocation,28)=0;ogl_frame_field<std::uint32_t>(allocation,24)=0;
 auto* table=ogl_frame_field<void*>(allocation,0);
 ogl_frame_field<SetWords>(table,8)(allocation,x,y,z);
 table=ogl_frame_field<void*>(allocation,0);
 ogl_frame_field<SetVector>(table,12)(allocation,reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(descriptor)+12u));
 table=ogl_frame_field<void*>(allocation,0);
 ogl_frame_field<SetVector>(table,16)(allocation,reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(descriptor)+24u));
 auto* registry=ogl_frame_field<void*>(ogl_light_registry_1017a910,0);
 if(registry){
  table=ogl_frame_field<void*>(registry,0);
  using Register=void (__thiscall*)(void*,void*);
  ogl_frame_field<Register>(table,44)(registry,allocation);
 }
 return allocation;
}
// rend_ogl.dll 1000FDE0..1001004E,623 bytes. Growth failure retains and returns the constructed object.
__declspec(noinline) void* __cdecl create_ogl_point_light_descriptor_1000fde0(void*,std::uint32_t,std::uint32_t){
 auto* homes=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
 struct {void* allocation;void* end;} scratch;
 static_assert(offsetof(decltype(scratch),end)==4);
 if(!ogl_mem_allocate_10057d0e(&scratch.allocation,92)||!scratch.allocation)return nullptr;
 auto* object=construct_ogl_point_light_10010350(scratch.allocation);
 if(!object)return nullptr;
 auto* descriptor=reinterpret_cast<void*>(homes[0]);
 set_descriptor_vectors(object,descriptor,44);
 ogl_frame_field<float>(object,88)=static_cast<float>(ogl_frame_field<double>(descriptor,36));
 BoundsValues values;
 calculate_bounds(descriptor,false,values);
 ogl_frame_field<std::uint8_t>(object,44)=0;
 extend_bounds(object,values);
 calculate_bounds(descriptor,true,values);
 extend_bounds(object,values);
 auto* registry=ogl_frame_field<void*>(ogl_point_light_registry_1007a65c,0);
 ogl_frame_field<std::uint32_t>(object,16)=0;
 if(!registry)return nullptr;
 auto* table=ogl_frame_field<void*>(object,0);
 using Retain=void (__thiscall*)(void*);
 ogl_frame_field<Retain>(table,0)(object);
 registry=ogl_frame_field<void*>(ogl_point_light_registry_1007a65c,0);
 auto* array=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(registry)+32u);
 const auto count=ogl_frame_field<std::uint32_t>(array,0);
 const auto capacity=ogl_frame_field<std::uint32_t>(array,4);
 if(static_cast<std::int32_t>(count)>=static_cast<std::int32_t>(capacity)){
  const auto increment=ogl_frame_field<std::uint32_t>(array,8);
  scratch.allocation=nullptr;
  if(!ogl_mem_allocate_10057d0e(&scratch.allocation,(increment+capacity)*4u)){
   get_ogl_light_array_end_100103d0(array,nullptr,&scratch.end);return object;
  }
  const auto fresh_increment=ogl_frame_field<std::uint32_t>(array,8);
  const auto fresh_capacity=ogl_frame_field<std::uint32_t>(array,4);
  ogl_frame_field<std::uint32_t>(array,4)=fresh_capacity+fresh_increment;
  const auto copied_count=ogl_frame_field<std::uint32_t>(array,0);
  for(std::uint32_t i=0;static_cast<std::int32_t>(i)<static_cast<std::int32_t>(copied_count);++i){
   auto* target=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(scratch.allocation)+4u*i);
   if(target){
    auto* input=ogl_frame_field<void*>(array,12);
    ogl_frame_field<std::uint32_t>(target,0)=ogl_frame_field<std::uint32_t>(input,4u*i);
   }
  }
  auto* old=ogl_frame_field<void*>(array,12);
  ogl_empty_two_words_10005c80(reinterpret_cast<std::uint32_t>(old),copied_count);
  old=ogl_frame_field<void*>(array,12);
  if(old)ogl_mem_free_10057d08(old);
  ogl_frame_field<void*>(array,12)=scratch.allocation;
 }
 const auto inserted_count=ogl_frame_field<std::uint32_t>(array,0);
 auto* base=ogl_frame_field<void*>(array,12);
 auto* destination=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(base)+inserted_count*4u);
 if(destination)ogl_frame_field<void*>(destination,0)=object;
 ogl_frame_field<std::uint32_t>(array,0)=inserted_count+1u;
 return object;
}
// rend_ogl.dll10010120..10010141 and10010150..10010171,34 bytes each. Three native packet words remain supplied.
__declspec(noinline) void* __cdecl create_ogl_infinite_light_reference_10010120(void*,std::uint32_t,std::uint32_t){
 auto* homes=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
 const auto third=homes[2],second=homes[1],first=homes[0];
 auto* object=create_ogl_infinite_light_descriptor_1000fc20(reinterpret_cast<void*>(first),second,third);
 return object?reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object)+4u):nullptr;
}
__declspec(noinline) void* __cdecl create_ogl_point_light_reference_10010150(void*,std::uint32_t,std::uint32_t){
 auto* homes=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
 const auto third=homes[2],second=homes[1],first=homes[0];
 auto* object=create_ogl_point_light_descriptor_1000fde0(reinterpret_cast<void*>(first),second,third);
 return object?reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object)+4u):nullptr;
}
}
#pragma optimize("", on)

// === src/graphics/ogl_light_registration.cpp ===
namespace nr::graphics {
// Native CRT entries 1000FB10 and 1000FB50 forward to the workers below.
void* __cdecl initialize_ogl_infinite_light_registration_1000fb10() {
    return register_ogl_infinite_light_descriptor_1000fb20();
}

void* __cdecl initialize_ogl_point_light_registration_1000fb50() {
    return register_ogl_point_light_descriptor_1000fb60();
}
// rend_ogl.dll1000FB20..1000FB47,40 bytes. Preserve publication before the next-link store.
__declspec(noinline) void* __cdecl register_ogl_infinite_light_descriptor_1000fb20(){
 ogl_infinite_light_registration_10079e24.name=ogl_infinite_light_descriptor_name_1006ecc8;
 ogl_infinite_light_registration_10079e24.create=create_ogl_infinite_light_reference_10010120;
 auto* registry=get_ogl_resource_reader_registry_10006090();
 auto* previous=ogl_frame_field<OglLightDescriptorRegistration*>(registry,0);
 ogl_frame_field<OglLightDescriptorRegistration*>(registry,0)=&ogl_infinite_light_registration_10079e24;
 ogl_infinite_light_registration_10079e24.next=previous;
 return registry;
}
// rend_ogl.dll1000FB60..1000FB87,40 bytes.
__declspec(noinline) void* __cdecl register_ogl_point_light_descriptor_1000fb60(){
 ogl_point_light_registration_10079e30.name=ogl_point_light_descriptor_name_1006ece0;
 ogl_point_light_registration_10079e30.create=create_ogl_point_light_reference_10010150;
 auto* registry=get_ogl_resource_reader_registry_10006090();
 auto* previous=ogl_frame_field<OglLightDescriptorRegistration*>(registry,0);
 ogl_frame_field<OglLightDescriptorRegistration*>(registry,0)=&ogl_point_light_registration_10079e30;
 ogl_point_light_registration_10079e30.next=previous;
 return registry;
}
}

// === src/graphics/ogl_light_registration_data.cpp ===
namespace nr::graphics {
// rend_ogl.dll10079E24..10079E2F and10079E30..10079E3B, two independent loader-zero records.
OglLightDescriptorRegistration ogl_infinite_light_registration_10079e24{};
OglLightDescriptorRegistration ogl_point_light_registration_10079e30{};
// rend_ogl.dll1006ECC8..1006ECDF and1006ECE0..1006ECF4; following alignment is excluded.
const char ogl_infinite_light_descriptor_name_1006ecc8[24]="InfiniteLightDescriptor";
const char ogl_point_light_descriptor_name_1006ece0[21]="PointLightDescriptor";
}
