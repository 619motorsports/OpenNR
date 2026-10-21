#include "ogl_point_light.h"
#include "ogl_compiled_state.h"
#include "ogl_named_resource.h"
#include <intrin.h>
#pragma optimize("",off)
namespace nr::graphics {
namespace {
struct Extended {std::uint8_t bytes[10];};
struct BoundsValues {Extended x,y,z;};
std::uint32_t rounded_word(const volatile double* input){
 std::uint32_t result;
 __asm {mov eax,input
  fld qword ptr [eax]
  fstp result}
 return result;
}
void store_float(volatile float* target,const Extended& value){
 const auto* source=&value;
 __asm {mov eax,source
  mov edx,target
  fld tbyte ptr [eax]
  fstp dword ptr [edx]}
}
std::uint16_t compare_float(const Extended& value,const volatile float* target){
 const auto* source=&value;std::uint16_t status;
 __asm {mov eax,source
  mov edx,target
  fld tbyte ptr [eax]
  fcomp dword ptr [edx]
  fnstsw status}
 return status;
}
void calculate_bounds(void* descriptor,bool subtract,BoundsValues& result){
 auto* radius=static_cast<std::uint8_t*>(descriptor)+36;
 auto* x=static_cast<std::uint8_t*>(descriptor)+44;
 auto* y=static_cast<std::uint8_t*>(descriptor)+52;
 auto* z=static_cast<std::uint8_t*>(descriptor)+60;
 auto* output=&result;
 if(subtract){
  __asm {mov eax,z
   mov edx,radius
   fld qword ptr [eax]
   fsub qword ptr [edx]
   mov eax,y
   fld qword ptr [eax]
   fsub qword ptr [edx]
   mov eax,x
   fld qword ptr [eax]
   fsub qword ptr [edx]
   mov eax,output
   fstp tbyte ptr [eax]
   fstp tbyte ptr [eax+10]
   fstp tbyte ptr [eax+20]}
 }else{
  __asm {mov eax,z
   mov edx,radius
   fld qword ptr [eax]
   fadd qword ptr [edx]
   mov eax,y
   fld qword ptr [eax]
   fadd qword ptr [edx]
   mov eax,x
   fld qword ptr [eax]
   fadd qword ptr [edx]
   mov eax,output
   fstp tbyte ptr [eax]
   fstp tbyte ptr [eax+10]
   fstp tbyte ptr [eax+20]}
 }
}
void extend_bounds(void* object,const BoundsValues& values){
 const Extended* components[]={&values.x,&values.y,&values.z};
 if(ogl_frame_field<std::uint8_t>(object,44)==0){
  store_float(&ogl_frame_field<float>(object,32),values.x);
  store_float(&ogl_frame_field<float>(object,20),values.x);
  ogl_frame_field<std::uint8_t>(object,44)=1;
  store_float(&ogl_frame_field<float>(object,36),values.y);
  store_float(&ogl_frame_field<float>(object,24),values.y);
  store_float(&ogl_frame_field<float>(object,40),values.z);
  store_float(&ogl_frame_field<float>(object,28),values.z);
  return;
 }
 for(unsigned i=0;i<3;++i){
  auto* maximum=&ogl_frame_field<float>(object,32+4*i);
  if((compare_float(*components[i],maximum)&0x4100)==0)store_float(maximum,*components[i]);
  auto* minimum=&ogl_frame_field<float>(object,20+4*i);
  const auto status=compare_float(*components[i],minimum);
  // Native JP after TEST AH,5 stores only the strictly less, ordered result.
  if(((status>>8)&5)==1||((status>>8)&5)==4)store_float(minimum,*components[i]);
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
 auto* radius=&ogl_frame_field<double>(descriptor,36);auto* stored_radius=&ogl_frame_field<float>(object,88);
 __asm {mov eax,radius
  mov edx,stored_radius
  fld qword ptr [eax]
  fstp dword ptr [edx]}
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
  ogl_empty_two_words_10005c80(array,nullptr,reinterpret_cast<std::uint32_t>(old),copied_count);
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
