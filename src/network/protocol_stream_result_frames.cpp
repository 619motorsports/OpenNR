#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "protocol_stream.h"
#include "core/game_server_view_selection.h"
#include "core/native_protocol_strings.h"
#include "menus/audio_object_allocate.h"
#include "menus/audio_backend_two.h"
#include <cstddef>
#include <windows.h>
#include <intrin.h>
#undef InterlockedIncrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
using namespace nr2003::core;
using namespace nr2003::menus;
#pragma runtime_checks("", off)
namespace nr2003::network {
namespace {
// Main 0062BF70. Capture the low flag byte before restoring the RefCount table.
__declspec(noinline) std::uint32_t __fastcall delete_ref_count_0062bf70(
    void* object, void*, std::uint32_t) {
    const auto* flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    const bool release = (*flag & 1u) != 0;
    *static_cast<volatile std::uint32_t*>(object) = nr::platform::ptr_to_u32(protocol_stream_view_006fc674);
    if (release) delete_no_track_object_00401cf0(object);
    return nr::platform::ptr_to_u32(object);
}
}

namespace protocol_stream_detail {
struct TypeDescriptor {
    const void* type_info_table;
    void* cached_name;
};

template<std::size_t NameBytes> struct EncodedTypeDescriptor {
    TypeDescriptor header;
    char encoded_name[NameBytes];
};

struct Displacement {
    std::int32_t member;
    std::int32_t virtual_base_pointer;
    std::int32_t virtual_base_offset;
};

struct BaseClass {
    TypeDescriptor* type;
    std::uint32_t contained_bases;
    Displacement displacement;
    std::uint32_t attributes;
};

struct Hierarchy {
    std::uint32_t signature;
    std::uint32_t attributes;
    std::uint32_t base_count;
    const BaseClass* const* bases;
};

struct Locator {
    std::uint32_t signature;
    std::uint32_t offset;
    std::uint32_t constructor_displacement;
    TypeDescriptor* type;
    const Hierarchy* hierarchy;
};

NR_ASSERT_LAYOUT_32((sizeof(EncodedTypeDescriptor<24>) == 0x20 &&
              sizeof(EncodedTypeDescriptor<32>) == 0x28 &&
              offsetof(TypeDescriptor, cached_name) == 4 &&
              offsetof(EncodedTypeDescriptor<24>, encoded_name) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(BaseClass) == 0x18 && offsetof(BaseClass, displacement) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(Hierarchy) == 0x10 && offsetof(Hierarchy, bases) == 0xc), "");
NR_ASSERT_LAYOUT_32((sizeof(Locator) == 0x14 && offsetof(Locator, hierarchy) == 0x10), "");
NR_ASSERT_LAYOUT_32((sizeof(Table) == 8 && offsetof(Table, slots) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(BufferTables) == 16 && offsetof(BufferTables, offset_byte_buffer) == 8), "");

namespace {
// The shared type_info destructor at 006C821A can free the cached name.
EncodedTypeDescriptor<24> ref_count_type_00756ea4{
    {game_view_type_info_table_006ffaf0, nullptr}, ".?AVRefCount@WONAPI@@"};
EncodedTypeDescriptor<24> byte_buffer_type_0075797c{
    {game_view_type_info_table_006ffaf0, nullptr}, ".?AVByteBuffer@WONAPI@@"};
EncodedTypeDescriptor<32> offset_byte_buffer_type_0075799c{
    {game_view_type_info_table_006ffaf0, nullptr}, ".?AVOffsetByteBuffer@WONAPI@@"};

constexpr Displacement primary_base{0, -1, 0};
constexpr BaseClass ref_count_base_00700bbc{&ref_count_type_00756ea4.header, 0, primary_base, 0};
constexpr BaseClass byte_buffer_base_00701b30{&byte_buffer_type_0075797c.header, 1, primary_base, 0};
constexpr BaseClass offset_byte_buffer_base_00701b78{
    &offset_byte_buffer_type_0075799c.header, 2, primary_base, 0};

constexpr const BaseClass* ref_count_bases_00700b90[]{&ref_count_base_00700bbc, nullptr};
constexpr const BaseClass* byte_buffer_bases_00701b48[]{
    &byte_buffer_base_00701b30, &ref_count_base_00700bbc, nullptr};
constexpr const BaseClass* offset_byte_buffer_bases_00701b90[]{
    &offset_byte_buffer_base_00701b78, &byte_buffer_base_00701b30, &ref_count_base_00700bbc, nullptr};

constexpr Hierarchy ref_count_hierarchy_00700b98{0, 0, 1, ref_count_bases_00700b90};
constexpr Hierarchy byte_buffer_hierarchy_00701b54{0, 0, 2, byte_buffer_bases_00701b48};
constexpr Hierarchy offset_byte_buffer_hierarchy_00701ba0{0, 0, 3, offset_byte_buffer_bases_00701b90};

constexpr Locator ref_count_locator_00700ba8{
    0, 0, 0, &ref_count_type_00756ea4.header, &ref_count_hierarchy_00700b98};
constexpr Locator byte_buffer_locator_00701b64{
    0, 0, 0, &byte_buffer_type_0075797c.header, &byte_buffer_hierarchy_00701b54};
constexpr Locator offset_byte_buffer_locator_00701bb0{
    0, 0, 0, &offset_byte_buffer_type_0075799c.header, &offset_byte_buffer_hierarchy_00701ba0};
}

// Main 006FC670 and 006FCB54. The VC6 cast helper reads the locator at slot -1.
const Table ref_count_table_006fc670{&ref_count_locator_00700ba8, {delete_ref_count_0062bf70}};
const BufferTables buffer_tables_006fcb54{
    {&byte_buffer_locator_00701b64, {delete_protocol_result_0064de40}},
    {&offset_byte_buffer_locator_00701bb0, {delete_owned_protocol_result_0064dfd0}}};
}

// Main 0064DEF0, 144 bytes. Keep native publication order and unwind table reset.
__declspec(noinline) std::uint32_t __fastcall construct_protocol_result_0064def0(void* object,void*,std::uint32_t,std::uint32_t,std::uint32_t) {
 using U=std::uint32_t;
 const U self=nr::platform::ptr_to_u32(object);
 auto* home=static_cast<const volatile U*>(_AddressOfReturnAddress())+1;
 *reinterpret_cast<volatile U*>(self+4u)=0;
 const auto borrowed=*reinterpret_cast<const volatile std::uint8_t*>(home+2);
 struct TableReset {
  U receiver;
  bool active;
  ~TableReset() noexcept {
   if(active) *reinterpret_cast<volatile U*>(receiver)=nr::platform::ptr_to_u32(protocol_stream_view_006fc674);
  }
 } reset{self,true};
 *reinterpret_cast<volatile U*>(self)=nr::platform::ptr_to_u32(protocol_stream_view_006fcb58);
 if(borrowed!=0) {
  const U data=home[0];
  const U count=home[1];
  *reinterpret_cast<volatile U*>(self+8u)=data;
  *reinterpret_cast<volatile U*>(self+12u)=count;
 } else {
  const U count=home[1];
  {
   U destination=nr::platform::ptr_to_u32(allocate_no_track_object_00401d10(count));
   *reinterpret_cast<volatile U*>(self+8u)=destination;
   *reinterpret_cast<volatile U*>(self+12u)=count;
   if(count!=0) {
    U source=home[0];
    U words=count>>2;
    while(words!=0) {
     const U word=*reinterpret_cast<const volatile U*>(source);
     *reinterpret_cast<volatile U*>(destination)=word;
     source+=4u;
     destination+=4u;
     --words;
    }
    U bytes=count&3u;
    while(bytes!=0) {
     const auto byte=*reinterpret_cast<const volatile std::uint8_t*>(source);
     *reinterpret_cast<volatile std::uint8_t*>(destination)=byte;
     ++source;
     ++destination;
     --bytes;
    }
   }
  }
 }
 reset.active=false;
 return self;
}
// Main 0064DF80, 29 bytes. Preserve the genuine helper's full EAX result.
__declspec(noinline) std::uint32_t __fastcall destroy_protocol_result_0064df80(void* object,void*) {
 using U=std::uint32_t;
 const U self=nr::platform::ptr_to_u32(object);
 const U allocation=*reinterpret_cast<const volatile U*>(self+8u);
 *reinterpret_cast<volatile U*>(self)=nr::platform::ptr_to_u32(protocol_stream_view_006fcb58);
 // The pinned x86 helper exposes EAX despite its shared void declaration.
 using RawFree=U (__cdecl*)(void*);
 const U result=reinterpret_cast<RawFree>(&delete_no_track_object_00401cf0)(reinterpret_cast<void*>(allocation));
 *reinterpret_cast<volatile U*>(self)=nr::platform::ptr_to_u32(protocol_stream_view_006fc674);
 return result;
}
// Main 0064DFA0, 46 bytes. Capture all public inputs before base construction.
__declspec(noinline) std::uint32_t __fastcall construct_owned_protocol_result_0064dfa0(void* object,void*,std::uint32_t,std::uint32_t,std::uint32_t) {
 using U=std::uint32_t;
 auto* home=static_cast<const volatile U*>(_AddressOfReturnAddress())+1;
 const U count=home[2];
 const U allocation=home[0];
 const U offset=home[1];
 const U data=allocation+offset;
 construct_protocol_result_0064def0(object,reinterpret_cast<void*>(data),data,count,1);
 const U self=nr::platform::ptr_to_u32(object);
 *reinterpret_cast<volatile U*>(self+16u)=allocation;
 *reinterpret_cast<volatile U*>(self)=nr::platform::ptr_to_u32(protocol_stream_view_006fcb60);
 return self;
}
// Main 0064DFF0, 36 bytes. Clear data only after releasing the captured allocation.
__declspec(noinline) std::uint32_t __fastcall destroy_owned_protocol_result_0064dff0(void* object,void* secondary) {
 using U=std::uint32_t;
 const U self=nr::platform::ptr_to_u32(object);
 const U allocation=*reinterpret_cast<const volatile U*>(self+16u);
 *reinterpret_cast<volatile U*>(self)=nr::platform::ptr_to_u32(protocol_stream_view_006fcb60);
 delete_no_track_object_00401cf0(reinterpret_cast<void*>(allocation));
 *reinterpret_cast<volatile U*>(self+8u)=0;
 return destroy_protocol_result_0064df80(object,secondary);
}
// Main 0064DFD0, 30 bytes. Read the actual flag BYTE after destruction.
__declspec(noinline) std::uint32_t __fastcall delete_owned_protocol_result_0064dfd0(void* object,void* secondary,std::uint32_t) {
 using U=std::uint32_t;
 auto* flag=static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
 destroy_owned_protocol_result_0064dff0(object,secondary);
 if((*flag&1u)!=0) delete_no_track_object_00401cf0(object);
 return nr::platform::ptr_to_u32(object);
}
// Main 0064DE40, 30 bytes. Keep callback changes to the public flag home live.
__declspec(noinline) std::uint32_t __fastcall delete_protocol_result_0064de40(void* object,void* secondary,std::uint32_t) {
 using U=std::uint32_t;
 auto* flag=static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress())+4;
 destroy_protocol_result_0064df80(object,secondary);
 if((*flag&1u)!=0) delete_no_track_object_00401cf0(object);
 return nr::platform::ptr_to_u32(object);
}
}
#pragma runtime_checks("", restore)
