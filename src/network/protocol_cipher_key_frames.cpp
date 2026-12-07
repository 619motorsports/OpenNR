#include "../platform/ptr32.h"
#include "network/protocol_cipher_key.h"
#include <intrin.h>
#include "core/native_protocol_key_string.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
#include "protocol_cipher_key_seed.h"
using namespace nr2003::network;
using namespace nr2003::core;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::network {
// Main 0069EE00, 763 bytes. Keep per-byte key-home reads and raw success bits.
__declspec(noinline) std::uint32_t __fastcall lower_protocol_0069ee00(void* object,void*,std::uint32_t,std::uint32_t) {
 using U=std::uint32_t;
 const U self=nr::platform::ptr_to_u32(object);
 auto* home=static_cast<const volatile U*>(_AddressOfReturnAddress())+1;
 U pair[2]={0,0};
 const U initial_length=home[1];
 if(static_cast<std::int32_t>(initial_length)<5 || static_cast<std::int32_t>(initial_length)>56) {
  *reinterpret_cast<volatile std::uint8_t*>(self+0x10b0u)=0;
  return 0;
 }
 U source=nr::platform::ptr_to_u32(protocol_blowfish_seed_006fd050.round_keys);
 U destination=self+0x1000u;
 for(U i=0;i<18u;++i) {
  const U word=*reinterpret_cast<const volatile DWORD*>(source);
  *reinterpret_cast<volatile U*>(destination)=word;
  source+=4u;
  destination+=4u;
 }
 source=nr::platform::ptr_to_u32(protocol_blowfish_seed_006fd050.boxes[0]);
 for(U box=0;box<4u;++box) {
  destination=self+box*0x400u;
  for(U i=0;i<256u;++i) {
   const U word=*reinterpret_cast<const volatile DWORD*>(source);
   *reinterpret_cast<volatile U*>(destination)=word;
   source+=4u;
   destination+=4u;
  }
 }
 std::int32_t key_index=0;
 U assembled=0;
 U key=self+0x1000u;
 for(U i=0;i<18u;++i) {
  for(U byte=0;byte<4u;++byte) {
   const U length=home[1];
   const auto remainder=key_index%static_cast<std::int32_t>(length);
   const U input=home[0];
   assembled<<=8u;
   const auto bits=*reinterpret_cast<const volatile std::uint8_t*>(input+static_cast<U>(remainder));
   assembled|=bits;
   key_index=remainder+1;
  }
  const U previous=*reinterpret_cast<const volatile U*>(key);
  *reinterpret_cast<volatile U*>(key)=previous^assembled;
  key+=4u;
 }
 const U keys=self+0x1000u;
 encrypt_protocol_key_block_0069f100(object,nullptr,nr::platform::ptr_to_u32(pair),0,keys,0);
 for(U i=0;i<16u;i+=2u) encrypt_protocol_key_block_0069f100(object,nullptr,keys,i,keys,i+2u);
 U first=*reinterpret_cast<const volatile U*>(keys);
 U second=*reinterpret_cast<const volatile U*>(keys+4u);
 U third=*reinterpret_cast<const volatile U*>(keys+8u);
 *reinterpret_cast<volatile U*>(self+0x1068u)=first;
 for(U i=3u;i<18u;++i) {
  const U next=*reinterpret_cast<const volatile U*>(keys+4u*i);
  *reinterpret_cast<volatile U*>(self+0x1068u+4u*(i-2u))=second;
  second=third;
  third=next;
 }
 *reinterpret_cast<volatile U*>(self+0x10a8u)=second;
 *reinterpret_cast<volatile U*>(self+0x10acu)=third;
 encrypt_protocol_key_block_0069f100(object,nullptr,keys,16,self,0);
 for(U box=0;box<4u;++box) {
  const U table=self+box*0x400u;
  for(U i=0;i<254u;i+=2u) encrypt_protocol_key_block_0069f100(object,nullptr,table,i,table,i+2u);
  if(box<3u) encrypt_protocol_key_block_0069f100(object,nullptr,table,254,self+(box+1u)*0x400u,0);
 }
 const U length=home[1];
 *reinterpret_cast<volatile std::uint8_t*>(self+0x10b0u)=1;
 const U text=self+0x1058u;
 if(length>0xfffffffdu) throw_native_string_length_006d9d10();
 U data=*reinterpret_cast<const volatile U*>(text+4u);
 *reinterpret_cast<volatile U*>(text+8u)=0;
 if(data!=0) {
  const auto references=*reinterpret_cast<const volatile std::uint8_t*>(data-1u);
  if(references!=0) {
   if(length==0) {
    *reinterpret_cast<volatile std::uint8_t*>(data-1u)=references-1u;
    *reinterpret_cast<volatile U*>(text+4u)=0;
    *reinterpret_cast<volatile U*>(text+8u)=0;
    *reinterpret_cast<volatile U*>(text+12u)=0;
    return (data&0xffffff00u)|1u;
   }
   grow_protocol_key_string_00631160(reinterpret_cast<void*>(text),nullptr,length);
  } else if(length!=0) {
   const U capacity=*reinterpret_cast<const volatile U*>(text+12u);
   if(capacity>31u || capacity<length) {
    reset_protocol_key_string_0062e5b0(reinterpret_cast<void*>(text),nullptr,1);
    grow_protocol_key_string_00631160(reinterpret_cast<void*>(text),nullptr,length);
   }
  }
 } else if(length!=0) {
  const U capacity=*reinterpret_cast<const volatile U*>(text+12u);
  if(capacity>31u || capacity<length) {
   reset_protocol_key_string_0062e5b0(reinterpret_cast<void*>(text),nullptr,1);
   grow_protocol_key_string_00631160(reinterpret_cast<void*>(text),nullptr,length);
  }
 }
 if(length==0) {
  U result=data;
  if(data!=0) {
   const auto references=*reinterpret_cast<const volatile std::uint8_t*>(data-1u);
   --data;
   if(references!=0) {
    *reinterpret_cast<volatile std::uint8_t*>(data)=references-1u;
    result=data;
   } else {
    // The pinned x86 helper exposes EAX despite its shared void declaration.
    using RawFree=U (__cdecl*)(void*);
    result=reinterpret_cast<RawFree>(&delete_no_track_object_00401cf0)(reinterpret_cast<void*>(data));
   }
  }
  *reinterpret_cast<volatile U*>(text+4u)=0;
  *reinterpret_cast<volatile U*>(text+8u)=0;
  *reinterpret_cast<volatile U*>(text+12u)=0;
  return (result&0xffffff00u)|1u;
 }
 source=home[0];
 destination=*reinterpret_cast<const volatile U*>(text+4u);
 for(U i=0;i<length;++i) {
  const auto byte=*reinterpret_cast<const volatile std::uint8_t*>(source);
  *reinterpret_cast<volatile std::uint8_t*>(destination)=byte;
  ++source;
  ++destination;
 }
 data=*reinterpret_cast<const volatile U*>(text+4u);
 *reinterpret_cast<volatile U*>(text+8u)=length;
 *reinterpret_cast<volatile std::uint8_t*>(data+length)=0;
 return (data&0xffffff00u)|1u;
}
// Main 0069F100, 223 bytes. Keep both original homes as round scratch words.
__declspec(noinline) std::uint32_t __fastcall encrypt_protocol_key_block_0069f100(
 void* object,void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t) {
 using U=std::uint32_t;
 const U self=nr::platform::ptr_to_u32(object);
 auto* home=static_cast<volatile U*>(_AddressOfReturnAddress())+1;
 const U input=home[0];
 const U first_key=*reinterpret_cast<const volatile U*>(self+0x1000u);
 const U input_index=home[1];
 U left=*reinterpret_cast<const volatile U*>(input+4u*input_index);
 U right=*reinterpret_cast<const volatile U*>(input+4u*input_index+4u);
 left^=first_key;
 home[0]=right;
 home[1]=left;
 U key=self+0x1000u;
 for(U round=0;round<16u;round+=2u) {
  const auto high=*reinterpret_cast<const volatile std::uint8_t*>(nr::platform::ptr_to_u32(home)+7u);
  const auto next=*reinterpret_cast<const volatile std::uint8_t*>(nr::platform::ptr_to_u32(home)+6u);
  const U first=*reinterpret_cast<const volatile U*>(self+4u*high);
  const U second=*reinterpret_cast<const volatile U*>(self+0x400u+4u*next);
  const U third=*reinterpret_cast<const volatile U*>(self+0x800u+4u*((left>>8u)&255u));
  const U fourth=*reinterpret_cast<const volatile U*>(self+0xc00u+4u*(left&255u));
  const U round_key=*reinterpret_cast<const volatile U*>(key+4u);
  const U previous_right=home[0];
  right=(((second+first)^third)+fourth)^previous_right^round_key;
  home[0]=right;
  const auto next_right=*reinterpret_cast<const volatile std::uint8_t*>(nr::platform::ptr_to_u32(home)+2u);
  const auto high_right=*reinterpret_cast<const volatile std::uint8_t*>(nr::platform::ptr_to_u32(home)+3u);
  const U second_right=*reinterpret_cast<const volatile U*>(self+0x400u+4u*next_right);
  const U first_right=*reinterpret_cast<const volatile U*>(self+4u*high_right);
  right=home[0];
  const U third_right=*reinterpret_cast<const volatile U*>(self+0x800u+4u*((right>>8u)&255u));
  const U fourth_right=*reinterpret_cast<const volatile U*>(self+0xc00u+4u*(right&255u));
  const U next_key=*reinterpret_cast<const volatile U*>(key+8u);
  left=(((second_right+first_right)^third_right)+fourth_right)^left^next_key;
  home[1]=left;
  key+=8u;
 }
 const U last_key=*reinterpret_cast<const volatile U*>(self+0x1044u);
 const U output=home[2];
 const U final_right=last_key^right;
 const U output_index=home[3];
 *reinterpret_cast<volatile U*>(output+4u*output_index)=final_right;
 *reinterpret_cast<volatile U*>(output+4u*output_index+4u)=left;
 return left;
}
}
#pragma runtime_checks("", restore)
