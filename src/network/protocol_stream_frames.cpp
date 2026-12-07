#include "../platform/ptr32.h"
#include "protocol_stream.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
#include <windows.h>
#include <intrin.h>
#undef InterlockedIncrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
using namespace nr2003::core;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
extern "C" {
// Main 006FCBD8: single-slot vtable for ProtocolStream.
extern void *const protocol_stream_view_006fcbd8[1]{
    reinterpret_cast<void *>(&nr2003::network::delete_protocol_stream_00658c40)};
}

namespace nr2003::network {
// Main 00658BD0, 34 bytes. Delete before clearing the stream fields.
__declspec(noinline) std::uint32_t __fastcall reset_protocol_stream_00658bd0(void* object,void*) {
 const auto base=reinterpret_cast<std::uintptr_t>(object);
 const auto allocation=*reinterpret_cast<const volatile std::uint32_t*>(base+0x14);
 delete_no_track_object_00401cf0(reinterpret_cast<void*>(allocation));
 *reinterpret_cast<volatile std::uint32_t*>(base+0x14)=0;
 *reinterpret_cast<volatile std::uint32_t*>(base+0x10)=0;
 *reinterpret_cast<volatile std::uint32_t*>(base+0x0c)=0;
 *reinterpret_cast<volatile std::uint32_t*>(base+0x08)=0;
 *reinterpret_cast<volatile std::uint8_t*>(base+0x18)=0;
 return 0;
}
// Main 00658C00, 13 bytes. Clear ownership before the shared reset.
__declspec(noinline) std::uint32_t __fastcall detach_protocol_stream_00658c00(void* object,void* secondary) {
 const auto self=reinterpret_cast<std::uintptr_t>(object);
 *reinterpret_cast<volatile std::uint32_t*>(self+0x14u)=0;
 *reinterpret_cast<volatile std::uint32_t*>(self+0x10u)=0;
 return reset_protocol_stream_00658bd0(object,secondary);
}
// Main 00658C10, 44 bytes. Read the first BYTE after both pointer clears.
__declspec(noinline) std::uint32_t __fastcall lower_protocol_00658c10(void* object,void*,std::uint32_t,std::uint32_t) {
 using U=std::uint32_t;
 const auto* home=static_cast<const volatile U*>(_AddressOfReturnAddress())+1;
 const auto include=*reinterpret_cast<const volatile std::uint8_t*>(home+1);
 const U self=nr::platform::ptr_to_u32(object);
 *reinterpret_cast<volatile U*>(self+0x14u)=0;
 *reinterpret_cast<volatile U*>(self+0x10u)=0;
 const auto width=*reinterpret_cast<const volatile std::uint8_t*>(home);
 *reinterpret_cast<volatile std::uint8_t*>(self+5u)=include;
 *reinterpret_cast<volatile U*>(self)=nr::platform::ptr_to_u32(protocol_stream_view_006fcbd8);
 *reinterpret_cast<volatile std::uint8_t*>(self+4u)=width;
 reset_protocol_stream_00658bd0(object,nullptr);
 return self;
}
// Main 00658C60, 17 bytes. Capture allocation before publishing the base table.
__declspec(noinline) std::uint32_t __fastcall lower_protocol_00658c60(void* object,void*) {
 using U=std::uint32_t;
 const U self=nr::platform::ptr_to_u32(object);
 const U allocation=*reinterpret_cast<const volatile U*>(self+0x14u);
 *reinterpret_cast<volatile U*>(self)=nr::platform::ptr_to_u32(protocol_stream_view_006fcbd8);
 // The pinned x86 helper exposes EAX despite its shared void declaration.
 using RawFree=U (__cdecl*)(void*);
 return reinterpret_cast<RawFree>(&delete_no_track_object_00401cf0)(reinterpret_cast<void*>(allocation));
}
// Main 00658CA0, 48 bytes; keep published argument and allocation homes.
std::uint32_t __fastcall ensure_protocol_stream_00658ca0(void* object,void*,std::uint32_t delta) {
 using U=std::uint32_t;
 const U self=nr::platform::ptr_to_u32(object);
 const U needed=*reinterpret_cast<const volatile U*>(self+0x0cu)+delta;
 U capacity=*reinterpret_cast<const volatile U*>(self+0x08u);
 if(needed<=capacity) return capacity;
 if(static_cast<std::int32_t>(capacity)<0x20) capacity=0x20u;
 while(static_cast<std::int32_t>(capacity)<static_cast<std::int32_t>(needed)) capacity+=capacity;
 return grow_protocol_stream_00658d10(object,nullptr,capacity);
}
// Main 00658D10, 91 bytes. Reload the public requested size after deletion.
__declspec(noinline) std::uint32_t __fastcall grow_protocol_stream_00658d10(void* object,void*,std::uint32_t) {
 using U=std::uint32_t;
 auto* home=static_cast<const volatile U*>(_AddressOfReturnAddress())+1;
 const U requested=home[0];
 const U self=nr::platform::ptr_to_u32(object);
 const U capacity=*reinterpret_cast<const volatile U*>(self+8u);
 if(capacity>=requested) return requested;
 const U allocation=nr::platform::ptr_to_u32(allocate_no_track_object_00401d10(requested+6u));
 const U count=*reinterpret_cast<const volatile U*>(self+12u);
 U source=*reinterpret_cast<const volatile U*>(self+16u);
 const U data=allocation+6u;
 U destination=data;
 U words=count>>2;
 while(words!=0) {
  const U value=*reinterpret_cast<const volatile U*>(source);
  *reinterpret_cast<volatile U*>(destination)=value;
  source+=4u;
  destination+=4u;
  --words;
 }
 U bytes=count&3u;
 while(bytes!=0) {
  const auto value=*reinterpret_cast<const volatile std::uint8_t*>(source);
  *reinterpret_cast<volatile std::uint8_t*>(destination)=value;
  ++source;
  ++destination;
  --bytes;
 }
 const U previous=*reinterpret_cast<const volatile U*>(self+20u);
 delete_no_track_object_00401cf0(reinterpret_cast<void*>(previous));
 const U published=home[0];
 *reinterpret_cast<volatile U*>(self+20u)=allocation;
 *reinterpret_cast<volatile U*>(self+16u)=data;
 *reinterpret_cast<volatile U*>(self+8u)=published;
 return published;
}
// Main 00658DB0, 59 bytes. Capture count before growth and source after it.
__declspec(noinline) std::uint32_t __fastcall lower_protocol_00658db0(void* object,void* secondary,std::uint32_t,std::uint32_t) {
 using U=std::uint32_t;
 auto* home=static_cast<const volatile U*>(_AddressOfReturnAddress())+1;
 const U count=home[1];
 const U self=nr::platform::ptr_to_u32(object);
 ensure_protocol_stream_00658ca0(object,secondary,count);
 U destination=*reinterpret_cast<const volatile U*>(self+16u);
 const U offset=*reinterpret_cast<const volatile U*>(self+12u);
 U source=home[0];
 destination+=offset;
 U words=count>>2;
 while(words!=0) {
  const U value=*reinterpret_cast<const volatile U*>(source);
  *reinterpret_cast<volatile U*>(destination)=value;
  source+=4u;
  destination+=4u;
  --words;
 }
 U bytes=count&3u;
 while(bytes!=0) {
  const auto value=*reinterpret_cast<const volatile std::uint8_t*>(source);
  *reinterpret_cast<volatile std::uint8_t*>(destination)=value;
  ++source;
  ++destination;
  --bytes;
 }
 const U previous=*reinterpret_cast<const volatile U*>(self+12u);
 const U length=previous+count;
 *reinterpret_cast<volatile U*>(self+12u)=length;
 return length;
}
// Main 00658E40, 15 bytes. Append from the actual incoming value home.
__declspec(noinline) std::uint32_t __fastcall write_protocol_stream_byte_00658e40(void* object,void* secondary,std::uint32_t) {
 auto* home=static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
 return lower_protocol_00658db0(object,secondary,nr::platform::ptr_to_u32(home),1);
}
// Main 00658E70, 15 bytes. The source remains live through capacity growth.
__declspec(noinline) std::uint32_t __fastcall lower_protocol_00658e70(void* object,void* secondary,std::uint32_t) {
 auto* home=static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
 return lower_protocol_00658db0(object,secondary,nr::platform::ptr_to_u32(home),2);
}
// Main 00658E80, 15 bytes. Append all four bytes from the public home.
__declspec(noinline) std::uint32_t __fastcall lower_protocol_00658e80(void* object,void* secondary,std::uint32_t) {
 auto* home=static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
 return lower_protocol_00658db0(object,secondary,nr::platform::ptr_to_u32(home),4);
}
// Main 00658EA0, 59 bytes. Unsupported widths retain the low-byte-minus-four result.
__declspec(noinline) std::uint32_t __fastcall write_protocol_stream_length_00658ea0(void* object,void* secondary,std::uint32_t,std::uint32_t) {
 using U=std::uint32_t;
 auto* home=static_cast<const volatile U*>(_AddressOfReturnAddress())+1;
 const volatile U selector=home[1];
 const U width=selector&0xffu;
 switch(width) {
 case 1: {
  const U value=home[0];
  return write_protocol_stream_byte_00658e40(object,secondary,value);
 }
 case 2: {
  const U value=home[0];
  return lower_protocol_00658e70(object,reinterpret_cast<void*>(value),value);
 }
 case 4: {
  const U value=home[0];
  return lower_protocol_00658e80(object,secondary,value);
 }
 default:
  return width-4u;
 }
}
// Main 00658EE0, 53 bytes. Reload string fields after publishing its length.
__declspec(noinline) std::uint32_t __fastcall lower_protocol_00658ee0(void* object,void* secondary,std::uint32_t,std::uint32_t) {
 using U=std::uint32_t;
 auto* home=static_cast<const volatile U*>(_AddressOfReturnAddress())+1;
 const U width=home[1];
 const U string=home[0];
 const U first_length=*reinterpret_cast<const volatile U*>(string+8u);
 write_protocol_stream_length_00658ea0(object,secondary,first_length,width);
 const U length=*reinterpret_cast<const volatile U*>(string+8u);
 U data=*reinterpret_cast<const volatile U*>(string+4u);
 if(data==0) data=nr::platform::ptr_to_u32(protocol_native_view_006fc5f8);
 return lower_protocol_00658db0(object,secondary,data,length);
}
// Main 00659070, 303 bytes. Prefix stores precede the ownership mode read.
__declspec(noinline) std::uint32_t __fastcall lower_protocol_00659070(void* object,void* secondary,std::uint32_t,std::uint32_t) {
 using U=std::uint32_t;
 auto* home=static_cast<volatile U*>(_AddressOfReturnAddress())+1;
 const U self=nr::platform::ptr_to_u32(object);
 U encoded=*reinterpret_cast<const volatile U*>(self+12u);
 const auto width=*reinterpret_cast<const volatile std::uint8_t*>(self+4u);
 U data=*reinterpret_cast<const volatile U*>(self+16u);
 U length=encoded;
 switch(width) {
 case 1:
  if(*reinterpret_cast<const volatile std::uint8_t*>(self+5u)!=0) ++encoded;
  --data;
  ++length;
  *reinterpret_cast<volatile std::uint8_t*>(data)=static_cast<std::uint8_t>(encoded);
  break;
 case 2:
  if(encoded<0xffffu) {
   if(*reinterpret_cast<const volatile std::uint8_t*>(self+5u)!=0) encoded+=2u;
   data-=2u;
   length+=2u;
   *reinterpret_cast<volatile std::uint16_t*>(data)=static_cast<std::uint16_t>(encoded);
  } else {
   data-=6u;
   length+=6u;
   *reinterpret_cast<volatile std::uint16_t*>(data)=0xffffu;
   if(*reinterpret_cast<const volatile std::uint8_t*>(self+5u)!=0) encoded+=4u;
   *reinterpret_cast<volatile U*>(data+2u)=encoded;
  }
  break;
 case 4:
  if(*reinterpret_cast<const volatile std::uint8_t*>(self+5u)!=0) encoded+=4u;
  data-=4u;
  length+=4u;
  *reinterpret_cast<volatile U*>(data)=encoded;
  break;
 default:
  break;
 }
 const bool owned=*reinterpret_cast<const volatile std::uint8_t*>(home+1)!=0;
 U original=0;
 if(owned) {
  original=*reinterpret_cast<const volatile U*>(self+20u);
  detach_protocol_stream_00658c00(object,secondary);
 }
 const U allocation=nr::platform::ptr_to_u32(allocate_no_track_object_00401d10(owned?20u:16u));
 home[1]=allocation;
 struct AllocationReset {
  volatile U* home;
  bool active;
  ~AllocationReset() noexcept(false) {
   if(active) delete_no_track_object_00401cf0(reinterpret_cast<void*>(home[1]));
  }
 } reset{home,true};
 U result=0;
 if(allocation!=0) {
  result=owned
   ?construct_owned_protocol_result_0064dfa0(reinterpret_cast<void*>(allocation),nullptr,original,data-original,length)
   :construct_protocol_result_0064def0(reinterpret_cast<void*>(allocation),nullptr,data,length,0);
  if(result!=0) InterlockedIncrement(reinterpret_cast<volatile LONG*>(result+4u));
 }
 const U output=home[0];
 *reinterpret_cast<volatile U*>(output)=result;
 reset.active=false;
 return output;
}
// Main 00658C40, 30 bytes. Read the original flag BYTE after destruction.
__declspec(noinline) std::uint32_t __fastcall delete_protocol_stream_00658c40(void* object,void* secondary,std::uint32_t) {
 const auto* flag=static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
 lower_protocol_00658c60(object,secondary);
 if((*flag&1u)!=0) delete_no_track_object_00401cf0(object);
 return nr::platform::ptr_to_u32(object);
}
}
#pragma runtime_checks("", restore)
