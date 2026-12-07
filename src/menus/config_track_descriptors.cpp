#include "../platform/msvc_alias.h"
#include <cstddef>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>
#include "../runtime/rts.h"
#include "config_section_data.h"

namespace nr2003::menus::config {
void* __fastcall construct_clone_base_0040bb90(void*);
void __fastcall destroy_clone_base_0040bbb0(void*);
std::uint32_t __fastcall transfer_clone_base_00413290(void*, void*, ::Archive*);
void __fastcall write_config_descriptor_0040bc50(void*, void*, void*);
void* __fastcall dispatch_descriptor_cleanup_0040bc70(void*, void*, void*);
bool __fastcall copy_clone_base_0040bc80(void*, void*, void*, void*);
const char* __fastcall name_clone_base_0040aba0(void*);
void __cdecl pure_call_004249fe();
std::uint32_t __cdecl is_config_nan_004250db(double);
std::uint32_t __cdecl load_tso_from_file_00404520(::PapyFile*, void* output);
bool __fastcall segment_angle_in_range_00407b1d(const void*);
bool __fastcall segment_chord_aligned_00407bb9(const void*);

// The unused EDX argument leaves native thiscall arguments on the stack.
struct TrackDescriptorTable {
    std::uint32_t (__fastcall* transfer)(void*, void*, ::Archive*);
    const char* (__fastcall* name)(void*);
    void* (__fastcall* delete_object)(void*, void*, std::uint32_t);
    void (__fastcall* describe)(void*, void*, void*);
    void* (__fastcall* visit)(void*, void*, void*);
    ::PersistentObject* (__fastcall* clone)(void*, void*, void*);
};
using SectionQuery = void* (__fastcall*)(void*);
struct SectionDescriptorTable {
    TrackDescriptorTable common;
    SectionQuery section[3];
};
NR_ASSERT_LAYOUT_32((sizeof(TrackDescriptorTable) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(SectionDescriptorTable) == 0x24), "");

extern const TrackDescriptorTable track_descriptor_vtable_0042f300;
extern const TrackDescriptorTable segment_descriptor_vtable_0042f318;
extern const SectionDescriptorTable x_section_descriptor_vtable_0042f348;
extern const SectionDescriptorTable f_section_descriptor_vtable_0042f3a8;
extern const SectionDescriptorTable w_section_descriptor_vtable_0042f3cc;
extern const TrackDescriptorTable tso_descriptor_vtable_0042f3f8;
extern const TrackDescriptorTable tso_reference_descriptor_vtable_0042f410;
extern const TrackDescriptorTable track_groove_descriptor_vtable_0042f428;
extern const TrackDescriptorTable track_race_line_descriptor_vtable_0042f440;
extern const TrackDescriptorTable track_detail_descriptor_vtable_0042f458;

namespace {
#pragma pack(push, 1)
template<class T> struct PackedField {
    T value;
    __forceinline operator T() const volatile { return value; }
    __forceinline void operator=(T replacement) volatile { value = replacement; }
};
#pragma pack(pop)

template<class T> __forceinline volatile PackedField<T>& field(void* object, std::size_t offset) {
    auto* address = static_cast<std::uint8_t*>(object) + offset;
    return *reinterpret_cast<volatile PackedField<T>*>(address);
}

template<std::size_t First, std::size_t... Index>
__forceinline void clear_words(void* object, std::index_sequence<Index...>) {
    ((field<std::uint32_t>(object, First + 4 * Index) = 0), ...);
}
}

__declspec(noinline) void* __fastcall construct_TrackDescriptor_00406c30(void* object) {
    construct_clone_base_0040bb90(object);
    clear_words<0x0c>(object, std::make_index_sequence<8>{});
    field<std::uint8_t>(object, 0x30) = 0;
    field<std::uint32_t>(object, 0x31) = 0;
    field<std::uint32_t>(object, 0x39) = 0;
    field<std::uint32_t>(object, 0x41) = 0;
    field<std::uint32_t>(object, 0x49) = 0;
    field<std::uint32_t>(object, 0x4d) = 0;
    // High words of three unaligned binary64 values of 1.0.
    field<std::uint32_t>(object, 0x35) = 0x3ff00000u;
    field<std::uint32_t>(object, 0x3d) = 0x3ff00000u;
    field<std::uint32_t>(object, 0x45) = 0x3ff00000u;
    field<const TrackDescriptorTable*>(object, 0) = &track_descriptor_vtable_0042f300;
    return object;
}

__declspec(noinline) void* __fastcall construct_SegmentDescriptor_00407640(void* object) {
    construct_clone_base_0040bb90(object);
    field<std::uint32_t>(object, 0x0c) = 0xffffffffu;
    clear_words<0x10>(object, std::make_index_sequence<12>{});
    field<std::uint8_t>(object, 0x40) = 0;
    field<std::uint8_t>(object, 0x41) = 0;
    clear_words<0x42>(object, std::make_index_sequence<10>{});
    field<const TrackDescriptorTable*>(object, 0) = &segment_descriptor_vtable_0042f318;
    return object;
}

__declspec(noinline) void* __fastcall construct_X_SectionDescriptor_00408010(void* object) {
    construct_clone_base_0040bb90(object);
    field<std::uint8_t>(object, 0x14) = 0;
    field<const TrackDescriptorTable*>(object, 0) = &x_section_descriptor_vtable_0042f348.common;
    return object;
}

__declspec(noinline) void* __fastcall construct_F_SectionDescriptor_004085d0(void* object) {
    construct_clone_base_0040bb90(object);
    field<const TrackDescriptorTable*>(object, 0) = &f_section_descriptor_vtable_0042f3a8.common;
    field<std::uint8_t>(object, 0x14) = 0;
    clear_words<0x15>(object, std::make_index_sequence<4>{});
    field<std::uint32_t>(object, 0x25) = 0x01010101u;
    field<std::uint16_t>(object, 0x29) = 0x0101u;
    return object;
}

__declspec(noinline) void* __fastcall construct_W_SectionDescriptor_00408bd0(void* object) {
    construct_clone_base_0040bb90(object);
    field<const TrackDescriptorTable*>(object, 0) = &w_section_descriptor_vtable_0042f3cc.common;
    field<std::uint8_t>(object, 0x14) = 0;
    clear_words<0x49>(object, std::make_index_sequence<6>{});
    field<std::uint32_t>(object, 0x45) = 0xffffffffu;
    return object;
}

__declspec(noinline) void* __fastcall construct_TSODescriptor_004097d0(void* object) {
    construct_clone_base_0040bb90(object);
    field<const TrackDescriptorTable*>(object, 0) = &tso_descriptor_vtable_0042f3f8;
    clear_words<0x0c>(object, std::make_index_sequence<2>{});
    field<std::uint8_t>(object, 0x14) = 0;
    field<std::uint32_t>(object, 0x15) = 0;
    return object;
}

__declspec(noinline) void* __fastcall construct_TSOReferenceDescriptor_00409ad0(void* object) {
    construct_clone_base_0040bb90(object);
    field<const TrackDescriptorTable*>(object, 0) = &tso_reference_descriptor_vtable_0042f410;
    clear_words<0x0c>(object, std::make_index_sequence<13>{});
    clear_words<0x44>(object, std::make_index_sequence<4>{});
    return object;
}

__declspec(noinline) void* __fastcall construct_TrackDetailDescriptor_0040a7d0(void* object) {
    construct_clone_base_0040bb90(object);
    field<const TrackDescriptorTable*>(object, 0) = &track_detail_descriptor_vtable_0042f458;
    clear_words<0x0c>(object, std::make_index_sequence<13>{});
    return object;
}

__declspec(noinline) void* __fastcall construct_TrackGrooveDescriptor_0040a0d0(void* object) {
    construct_clone_base_0040bb90(object);
    field<const TrackDescriptorTable*>(object, 0) = &track_groove_descriptor_vtable_0042f428;
    clear_words<0x0c>(object, std::make_index_sequence<9>{});
    return object;
}

__declspec(noinline) void* __fastcall construct_TrackRaceLineDescriptor_0040a4e0(void* object) {
    construct_clone_base_0040bb90(object);
    field<const TrackDescriptorTable*>(object, 0) = &track_race_line_descriptor_vtable_0042f440;
    clear_words<0x0c>(object, std::make_index_sequence<10>{});
    return object;
}

std::uint32_t __fastcall transfer_track_descriptor_00407020(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_segment_descriptor_004078a0(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_x_section_descriptor_004080d0(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_f_section_descriptor_004087b0(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_w_section_descriptor_00409090(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_tso_descriptor_00409930(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_tso_reference_descriptor_00409db0(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_track_groove_descriptor_0040a380(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_track_race_line_descriptor_0040a690(void*, void*, ::Archive*);
std::uint32_t __fastcall transfer_track_detail_descriptor_0040a990(void*, void*, ::Archive*);

bool __fastcall copy_track_descriptor_00406e20(void*, void*, void*, void*);
bool __fastcall copy_segment_descriptor_00407d60(void*, void*, void*, void*);
bool __fastcall copy_x_section_descriptor_00408040(void*, void*, void*, void*);
bool __fastcall copy_f_section_descriptor_00408630(void*, void*, void*, void*);
bool __fastcall copy_w_section_descriptor_00408ca0(void*, void*, void*, void*);
bool __fastcall copy_tso_descriptor_00409850(void*, void*, void*, void*);
bool __fastcall copy_tso_reference_descriptor_00409b80(void*, void*, void*, void*);
bool __fastcall copy_track_groove_descriptor_0040a190(void*, void*, void*, void*);
bool __fastcall copy_track_race_line_descriptor_0040a570(void*, void*, void*, void*);
bool __fastcall copy_track_detail_descriptor_0040a870(void*, void*, void*, void*);

namespace {
template<class T> __forceinline T read(void* object, std::size_t offset) {
    return field<T>(object, offset);
}

// The virtual name accessors use a separate string from each registration node.
char track_name_00432578[] = "TrackDescriptor";
char segment_name_00432588[] = "SegmentDescriptor";
char x_section_name_0043259c[] = "X_SectionDescriptor";
char f_section_name_004325c0[] = "F_SectionDescriptor";
char w_section_name_004325d4[] = "W_SectionDescriptor";
char tso_name_004325e8[] = "TSODescriptor";
char tso_reference_name_004325f8[] = "TSOReferenceDescriptor";
char track_groove_name_00432610[] = "TrackGrooveDescriptor";
char track_race_line_name_00432628[] = "TrackRaceLineDescriptor";
char track_detail_name_00432640[] = "TrackDetailDescriptor";

const char* __fastcall track_name_0040aae0(void*) { return track_name_00432578; }
const char* __fastcall segment_name_0040ab20(void*) { return segment_name_00432588; }
const char* __fastcall x_section_name_0040ab60(void*) { return x_section_name_0043259c; }
const char* __fastcall f_section_name_0040abe0(void*) { return f_section_name_004325c0; }
const char* __fastcall w_section_name_0040ac20(void*) { return w_section_name_004325d4; }
const char* __fastcall tso_name_0040ac80(void*) { return tso_name_004325e8; }
const char* __fastcall tso_reference_name_0040acc0(void*) { return tso_reference_name_004325f8; }
const char* __fastcall track_groove_name_0040ad00(void*) { return track_groove_name_00432610; }
const char* __fastcall track_race_line_name_0040ad40(void*) { return track_race_line_name_00432628; }
const char* __fastcall track_detail_name_0040ad80(void*) { return track_detail_name_00432640; }

void* __fastcall return_null_section_0040ac30(void*) { return nullptr; }
void* __fastcall return_this_section_0040ac40(void* object) { return object; }

// This base exposes four pure virtuals after the five inherited slots.
struct NodeDescriptorTable {
    decltype(TrackDescriptorTable::transfer) transfer;
    decltype(TrackDescriptorTable::name) name;
    decltype(TrackDescriptorTable::delete_object) delete_object;
    decltype(TrackDescriptorTable::describe) describe;
    decltype(TrackDescriptorTable::visit) visit;
    void (__cdecl* abstract_methods[4])();
};
NR_ASSERT_LAYOUT_32((sizeof(NodeDescriptorTable) == 0x24), "");
extern const NodeDescriptorTable node_descriptor_vtable_0042f36c;

__forceinline void destroy_node_base(void* object) {
    field<const NodeDescriptorTable*>(object, 0) = &node_descriptor_vtable_0042f36c;
    destroy_clone_base_0040bbb0(object);
}

void* __fastcall delete_node_descriptor_0040abb0(void* object, void*, std::uint32_t flags) {
    destroy_node_base(object);
    if ((flags & 1u) != 0) ::_memFree(object);
    return object;
}

__forceinline void free_if_present(void* allocation) {
    if (allocation != nullptr) ::_memFree(allocation);
}

__forceinline void free_and_clear(void* object, std::size_t offset, void* allocation) {
    if (allocation != nullptr) {
        ::_memFree(allocation);
        field<void*>(object, offset) = nullptr;
    }
}

__forceinline void release_and_clear(void* object, std::size_t offset) {
    if (auto* child = read<::PersistentObject*>(object, offset)) {
        ::PersistentObject::release(child);
        field<::PersistentObject*>(object, offset) = nullptr;
    }
}

__forceinline void release_list(void* object, std::size_t list, std::size_t count, bool has_list) {
    if (has_list) {
        for (std::int32_t i = 0; i < read<std::int32_t>(object, count); ++i) {
            ::PersistentObject::release(read<::PersistentObject**>(object, list)[i]);
        }
    }
    free_if_present(read<void*>(object, list));
    field<void*>(object, list) = nullptr;
    field<std::int32_t>(object, count) = 0;
}

void destroy_track_descriptor_00406d10(void* object) {
    const bool has_segments = read<void*>(object, 0x0c) != nullptr;
    field<const TrackDescriptorTable*>(object, 0) = &track_descriptor_vtable_0042f300;
    release_list(object, 0x0c, 0x10, has_segments);
    release_list(object, 0x18, 0x14, read<void*>(object, 0x18) != nullptr);
    release_list(object, 0x20, 0x1c, read<void*>(object, 0x20) != nullptr);
    release_and_clear(object, 0x24);
    release_and_clear(object, 0x28);
    free_if_present(read<void*>(object, 0x4d));
    field<void*>(object, 0x4d) = nullptr;
    field<std::uint32_t>(object, 0x49) = 0;
    destroy_clone_base_0040bbb0(object);
}

void destroy_segment_descriptor_004077a0(void* object) {
    const bool has_sections = read<void*>(object, 0x4e) != nullptr;
    field<const TrackDescriptorTable*>(object, 0) = &segment_descriptor_vtable_0042f318;
    release_list(object, 0x4e, 0x42, has_sections);
    release_list(object, 0x52, 0x46, read<void*>(object, 0x52) != nullptr);
    release_list(object, 0x56, 0x4a, read<void*>(object, 0x56) != nullptr);
    free_if_present(read<void*>(object, 0x62));
    field<void*>(object, 0x62) = nullptr;
    field<std::uint32_t>(object, 0x5a) = 0;
    free_if_present(read<void*>(object, 0x66));
    field<void*>(object, 0x66) = nullptr;
    field<std::uint32_t>(object, 0x5e) = 0;
    destroy_clone_base_0040bbb0(object);
}

void destroy_x_section_descriptor_00408030(void* object) {
    destroy_node_base(object);
}

void destroy_f_section_descriptor_00408600(void* object) {
    auto* first = read<::PersistentObject*>(object, 0x1d);
    field<const TrackDescriptorTable*>(object, 0) = &f_section_descriptor_vtable_0042f3a8.common;
    ::PersistentObject::release(first);
    ::PersistentObject::release(read<::PersistentObject*>(object, 0x21));
    destroy_node_base(object);
}

void destroy_w_section_descriptor_00408c00(void* object) {
    auto count = read<std::int32_t>(object, 0x59);
    field<const TrackDescriptorTable*>(object, 0) = &w_section_descriptor_vtable_0042f3cc.common;
    for (std::int32_t row = 0; row < count; ++row) {
        const auto offset = static_cast<std::size_t>(row) * 0x53a;
        for (std::size_t slot = 0; slot < 0x14; slot += 4) {
            auto* entries = read<void*>(object, 0x5d);
            ::PersistentObject::release(read<::PersistentObject*>(entries, offset + slot));
            entries = read<void*>(object, 0x5d);
            ::PersistentObject::release(read<::PersistentObject*>(entries, offset + 0x14 + slot));
        }
        count = read<std::int32_t>(object, 0x59);
    }
    free_if_present(read<void*>(object, 0x5d));
    auto* other = read<void*>(object, 0x4d);
    field<void*>(object, 0x5d) = nullptr;
    free_and_clear(object, 0x4d, other);
    destroy_node_base(object);
}

void destroy_tso_descriptor_004097f0(void* object) {
    auto* first = read<void*>(object, 0x0c);
    field<const TrackDescriptorTable*>(object, 0) = &tso_descriptor_vtable_0042f3f8;
    free_if_present(first);
    free_if_present(read<void*>(object, 0x10));
    ::PersistentObject::release(read<::PersistentObject*>(object, 0x15));
    field<void*>(object, 0x0c) = nullptr;
    field<void*>(object, 0x10) = nullptr;
    field<::PersistentObject*>(object, 0x15) = nullptr;
    destroy_clone_base_0040bbb0(object);
}

void destroy_tso_reference_descriptor_00409b20(void* object) {
    auto* child = read<::PersistentObject*>(object, 0x50);
    field<const TrackDescriptorTable*>(object, 0) = &tso_reference_descriptor_vtable_0042f410;
    ::PersistentObject::release(child);
    auto* allocation = read<void*>(object, 0x44);
    field<::PersistentObject*>(object, 0x50) = nullptr;
    free_and_clear(object, 0x44, allocation);
    free_and_clear(object, 0x3c, read<void*>(object, 0x3c));
    free_and_clear(object, 0x4c, read<void*>(object, 0x4c));
    destroy_clone_base_0040bbb0(object);
}

void destroy_track_groove_descriptor_0040a100(void* object) {
    auto* child = read<::PersistentObject*>(object, 0x10);
    field<const TrackDescriptorTable*>(object, 0) = &track_groove_descriptor_vtable_0042f428;
    if (child != nullptr) ::PersistentObject::release(child);
    free_and_clear(object, 0x1c, read<void*>(object, 0x1c));
    free_and_clear(object, 0x20, read<void*>(object, 0x20));
    free_and_clear(object, 0x24, read<void*>(object, 0x24));
    free_and_clear(object, 0x28, read<void*>(object, 0x28));
    free_and_clear(object, 0x2c, read<void*>(object, 0x2c));
    destroy_clone_base_0040bbb0(object);
}

void destroy_track_race_line_descriptor_0040a520(void* object) {
    auto* child = read<::PersistentObject*>(object, 0x10);
    field<const TrackDescriptorTable*>(object, 0) = &track_race_line_descriptor_vtable_0042f440;
    if (child != nullptr) ::PersistentObject::release(child);
    free_and_clear(object, 0x1c, read<void*>(object, 0x1c));
    free_and_clear(object, 0x20, read<void*>(object, 0x20));
    destroy_clone_base_0040bbb0(object);
}

void destroy_track_detail_descriptor_0040a810(void* object) {
    auto* child = read<::PersistentObject*>(object, 0x0c);
    field<const TrackDescriptorTable*>(object, 0) = &track_detail_descriptor_vtable_0042f458;
    if (child != nullptr) {
        ::PersistentObject::release(child);
        field<::PersistentObject*>(object, 0x0c) = nullptr;
    }
    free_if_present(read<void*>(object, 0x38));
    free_if_present(read<void*>(object, 0x3c));
    field<void*>(object, 0x38) = nullptr;
    field<void*>(object, 0x3c) = nullptr;
    destroy_clone_base_0040bbb0(object);
}

template<void (*Destroy)(void*)>
__forceinline void* delete_descriptor(void* object, std::uint32_t flags) {
    Destroy(object);
    if ((flags & 1u) != 0 && object != nullptr) ::_memFree(object);
    return object;
}

void* __fastcall delete_track_descriptor_0040aaf0(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_track_descriptor_00406d10>(object, flags);
}
void* __fastcall delete_segment_descriptor_0040ab30(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_segment_descriptor_004077a0>(object, flags);
}
void* __fastcall delete_x_section_descriptor_0040ab70(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_x_section_descriptor_00408030>(object, flags);
}
void* __fastcall delete_f_section_descriptor_0040abf0(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_f_section_descriptor_00408600>(object, flags);
}
void* __fastcall delete_w_section_descriptor_0040ac50(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_w_section_descriptor_00408c00>(object, flags);
}
void* __fastcall delete_tso_descriptor_0040ac90(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_tso_descriptor_004097f0>(object, flags);
}
void* __fastcall delete_tso_reference_descriptor_0040acd0(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_tso_reference_descriptor_00409b20>(object, flags);
}
void* __fastcall delete_track_groove_descriptor_0040ad10(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_track_groove_descriptor_0040a100>(object, flags);
}
void* __fastcall delete_track_race_line_descriptor_0040ad50(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_track_race_line_descriptor_0040a520>(object, flags);
}
void* __fastcall delete_track_detail_descriptor_0040ad90(void* object, void*, std::uint32_t flags) {
    return delete_descriptor<destroy_track_detail_descriptor_0040a810>(object, flags);
}

using Factory = ::PersistentObject* (__cdecl*)();
using Copy = bool (__fastcall*)(void*, void*, void*, void*);
using LookupClone = ::PersistentObject* (__fastcall*)(void*, void*, void*);
using FinishClone = void (__fastcall*)(void*, void*, void*);

template<Factory Create, Copy CopyInto>
__forceinline ::PersistentObject* clone_descriptor(void* object, void* context) {
    auto* table = read<void*>(context, 0);
    if (auto* existing = read<LookupClone>(table, 0x0c)(context, nullptr, object)) return existing;
    auto* clone = Create();
    if (clone == nullptr) return nullptr;
    if (!CopyInto(object, nullptr, clone, context)) {
        ::PersistentObject::release(clone);
        return nullptr;
    }
    table = read<void*>(context, 0);
    read<FinishClone>(table, 8)(context, nullptr, object);
    return clone;
}
}

::PersistentObject* __cdecl create_TrackDescriptor_004067b0();
::PersistentObject* __cdecl create_SegmentDescriptor_00406820();
::PersistentObject* __cdecl create_X_SectionDescriptor_00406890();
::PersistentObject* __cdecl create_F_SectionDescriptor_00406900();
::PersistentObject* __cdecl create_W_SectionDescriptor_00406980();
::PersistentObject* __cdecl create_TSODescriptor_004069f0();
::PersistentObject* __cdecl create_TSOReferenceDescriptor_00406a60();
::PersistentObject* __cdecl create_TrackGrooveDescriptor_00406b40();
::PersistentObject* __cdecl create_TrackRaceLineDescriptor_00406bb0();
::PersistentObject* __cdecl create_TrackDetailDescriptor_00406ad0();

namespace {
::PersistentObject* __fastcall clone_track_descriptor_004075f0(void* object, void*, void* context) {
    return clone_descriptor<create_TrackDescriptor_004067b0, copy_track_descriptor_00406e20>(object, context);
}
::PersistentObject* __fastcall clone_segment_descriptor_00407f90(void* object, void*, void* context) {
    return clone_descriptor<create_SegmentDescriptor_00406820, copy_segment_descriptor_00407d60>(object, context);
}
::PersistentObject* __fastcall clone_x_section_descriptor_00408580(void* object, void*, void* context) {
    return clone_descriptor<create_X_SectionDescriptor_00406890, copy_x_section_descriptor_00408040>(object, context);
}
::PersistentObject* __fastcall clone_f_section_descriptor_00408b80(void* object, void*, void* context) {
    return clone_descriptor<create_F_SectionDescriptor_00406900, copy_f_section_descriptor_00408630>(object, context);
}
::PersistentObject* __fastcall clone_w_section_descriptor_00409780(void* object, void*, void* context) {
    return clone_descriptor<create_W_SectionDescriptor_00406980, copy_w_section_descriptor_00408ca0>(object, context);
}
::PersistentObject* __fastcall clone_tso_descriptor_00409a80(void* object, void*, void* context) {
    return clone_descriptor<create_TSODescriptor_004069f0, copy_tso_descriptor_00409850>(object, context);
}
::PersistentObject* __fastcall clone_tso_reference_descriptor_0040a080(void* object, void*, void* context) {
    return clone_descriptor<create_TSOReferenceDescriptor_00406a60, copy_tso_reference_descriptor_00409b80>(object, context);
}
::PersistentObject* __fastcall clone_track_groove_descriptor_0040a490(void* object, void*, void* context) {
    return clone_descriptor<create_TrackGrooveDescriptor_00406b40, copy_track_groove_descriptor_0040a190>(object, context);
}
::PersistentObject* __fastcall clone_track_race_line_descriptor_0040a780(void* object, void*, void* context) {
    return clone_descriptor<create_TrackRaceLineDescriptor_00406bb0, copy_track_race_line_descriptor_0040a570>(object, context);
}
::PersistentObject* __fastcall clone_track_detail_descriptor_0040aa90(void* object, void*, void* context) {
    return clone_descriptor<create_TrackDetailDescriptor_00406ad0, copy_track_detail_descriptor_0040a870>(object, context);
}

const NodeDescriptorTable node_descriptor_vtable_0042f36c = {
    transfer_clone_base_00413290, name_clone_base_0040aba0, delete_node_descriptor_0040abb0,
    write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70,
    {pure_call_004249fe, pure_call_004249fe, pure_call_004249fe, pure_call_004249fe}
};
}

const TrackDescriptorTable track_descriptor_vtable_0042f300 = {
    transfer_track_descriptor_00407020, track_name_0040aae0, delete_track_descriptor_0040aaf0,
    write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70, clone_track_descriptor_004075f0
};
const TrackDescriptorTable segment_descriptor_vtable_0042f318 = {
    transfer_segment_descriptor_004078a0, segment_name_0040ab20, delete_segment_descriptor_0040ab30,
    write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70, clone_segment_descriptor_00407f90
};
const SectionDescriptorTable x_section_descriptor_vtable_0042f348 = {
    {transfer_x_section_descriptor_004080d0, x_section_name_0040ab60, delete_x_section_descriptor_0040ab70,
     write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70, clone_x_section_descriptor_00408580},
    {return_this_section_0040ac40, return_null_section_0040ac30, return_null_section_0040ac30}
};
const SectionDescriptorTable f_section_descriptor_vtable_0042f3a8 = {
    {transfer_f_section_descriptor_004087b0, f_section_name_0040abe0, delete_f_section_descriptor_0040abf0,
     write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70, clone_f_section_descriptor_00408b80},
    {return_null_section_0040ac30, return_this_section_0040ac40, return_null_section_0040ac30}
};
const SectionDescriptorTable w_section_descriptor_vtable_0042f3cc = {
    {transfer_w_section_descriptor_00409090, w_section_name_0040ac20, delete_w_section_descriptor_0040ac50,
     write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70, clone_w_section_descriptor_00409780},
    {return_null_section_0040ac30, return_null_section_0040ac30, return_this_section_0040ac40}
};
const TrackDescriptorTable tso_descriptor_vtable_0042f3f8 = {
    transfer_tso_descriptor_00409930, tso_name_0040ac80, delete_tso_descriptor_0040ac90,
    write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70, clone_tso_descriptor_00409a80
};
const TrackDescriptorTable tso_reference_descriptor_vtable_0042f410 = {
    transfer_tso_reference_descriptor_00409db0, tso_reference_name_0040acc0, delete_tso_reference_descriptor_0040acd0,
    write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70, clone_tso_reference_descriptor_0040a080
};
const TrackDescriptorTable track_groove_descriptor_vtable_0042f428 = {
    transfer_track_groove_descriptor_0040a380, track_groove_name_0040ad00, delete_track_groove_descriptor_0040ad10,
    write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70, clone_track_groove_descriptor_0040a490
};
const TrackDescriptorTable track_race_line_descriptor_vtable_0042f440 = {
    transfer_track_race_line_descriptor_0040a690, track_race_line_name_0040ad40, delete_track_race_line_descriptor_0040ad50,
    write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70, clone_track_race_line_descriptor_0040a780
};
const TrackDescriptorTable track_detail_descriptor_vtable_0042f458 = {
    transfer_track_detail_descriptor_0040a990, track_detail_name_0040ad80, delete_track_detail_descriptor_0040ad90,
    write_config_descriptor_0040bc50, dispatch_descriptor_cleanup_0040bc70, clone_track_detail_descriptor_0040aa90
};

namespace {
template<class T, std::size_t Offset>
__forceinline void copy_field(void* source, void* destination) {
    field<T>(destination, Offset) = read<T>(source, Offset);
}

template<std::size_t... Offset>
__forceinline void copy_fields(void* source, void* destination) {
    (copy_field<std::uint32_t, Offset>(source, destination), ...);
}

bool __fastcall copy_node_base_00407fe0(void* source, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(source, nullptr, destination, context)) return false;
    copy_fields<0x0c, 0x10>(source, destination);
    return true;
}

__forceinline void* address(void* object, std::size_t offset) {
    return static_cast<std::uint8_t*>(object) + offset;
}

__forceinline ::PersistentObject* invoke_child_clone(::PersistentObject* child, void* context) {
    const auto* table = read<const TrackDescriptorTable*>(child, 0);
    return table->clone(child, nullptr, context);
}

__forceinline bool clone_child(::PersistentObject* child, void* destination, std::size_t offset, void* context) {
    auto* clone = invoke_child_clone(child, context);
    field<::PersistentObject*>(destination, offset) = clone;
    return clone != nullptr;
}

__forceinline void* allocate_clone_buffer(std::uint32_t size) {
    void* buffer;
    return static_cast<int>(::_memAlloc(&buffer, size)) != 0 ? buffer : nullptr;
}

__forceinline bool copy_clone_list(
    void* source, void* destination, std::size_t list, std::size_t count, void* context) {
    auto* storage = allocate_clone_buffer(read<std::uint32_t>(source, count) * 4);
    field<void*>(destination, list) = storage;
    if (storage == nullptr) return false;
    for (std::int32_t i = 0; i < read<std::int32_t>(source, count); ++i) {
        auto* clone = invoke_child_clone(read<::PersistentObject**>(source, list)[i], context);
        read<::PersistentObject**>(destination, list)[i] = clone;
        if (read<::PersistentObject**>(destination, list)[i] == nullptr) return false;
    }
    return true;
}

template<std::size_t Stride>
__forceinline bool copy_clone_records(void* source, void* destination, std::size_t list, std::size_t count) {
    auto* storage = allocate_clone_buffer(read<std::uint32_t>(source, count) * Stride);
    field<void*>(destination, list) = storage;
    if (storage == nullptr) return false;
    std::size_t offset = 0;
    for (std::int32_t i = 0; i < read<std::int32_t>(source, count); ++i, offset += Stride) {
        std::memcpy(address(read<void*>(destination, list), offset),
                    address(read<void*>(source, list), offset), Stride);
    }
    return true;
}

__forceinline void copy_c_string(char* output, const char* input) {
    char byte;
    do {
        byte = *input++;
        *output++ = byte;
    } while (byte != '\0');
}

__forceinline void copy_fixed_tso_name(void* output, const void* input) {
    auto* out = static_cast<char*>(output);
    auto* in = static_cast<const char*>(input);
    for (std::size_t i = 0; i != 0x20; ++i) {
        const char byte = *in;
        out[i] = byte;
        if (byte != '\0') {
            ++in;
        } else {
            for (++i; i != 0x20; ++i) out[i] = '\0';
            break;
        }
    }
}

__declspec(noinline) void __fastcall allocate_tso_reference_rows_00409d40(void* object) {
    const auto count = read<std::int32_t>(object, 0x48);
    field<void*>(object, 0x44) = count > 0 ? allocate_clone_buffer(static_cast<std::uint32_t>(count) * 0x28) : nullptr;
}

__declspec(noinline) void __fastcall allocate_tso_reference_record_00409d80(void* object) {
    field<void*>(object, 0x3c) = allocate_clone_buffer(0x2c);
}

__forceinline bool copy_clone_string(void* source, void* destination, std::size_t offset, const char* text) {
    auto* copy = static_cast<char*>(allocate_clone_buffer(static_cast<std::uint32_t>(std::strlen(text) + 1)));
    field<char*>(destination, offset) = copy;
    if (copy == nullptr) return false;
    copy_c_string(copy, read<const char*>(source, offset));
    return true;
}

template<bool Counted>
__forceinline bool copy_clone_buffer(void* source, void* destination, std::size_t offset) {
    const auto size = Counted ? read<std::uint32_t>(source, 0x0c) << 3 : 0x20u;
    auto* buffer = allocate_clone_buffer(size);
    field<void*>(destination, offset) = buffer;
    if (buffer == nullptr) return false;
    const auto copy_size = Counted ? read<std::uint32_t>(source, 0x0c) << 3 : 0x20u;
    auto* bytes = read<const void*>(source, offset);
    if (copy_size != 0) std::memcpy(buffer, bytes, copy_size);
    return true;
}

__forceinline bool transfer_bytes(::Archive* archive, void* object, std::size_t offset, std::uint32_t size) {
    return static_cast<int>(archive->transferBytes(address(object, offset), size)) != 0;
}

__forceinline bool transfer_child(::Archive* archive, void* object, std::size_t offset) {
    auto* child = read<::PersistentObject*>(object, offset);
    if (static_cast<int>(archive->transferPersistentObject(&child)) == 0) return false;
    field<::PersistentObject*>(object, offset) = child;
    return true;
}

__forceinline bool transfer_buffer(::Archive* archive, void* object, std::size_t offset, std::uint32_t size) {
    return static_cast<int>(archive->transferPointer(static_cast<void**>(address(object, offset)), size)) != 0;
}

__forceinline bool transfer_unversioned_header(void* object, ::Archive* archive) {
    if (transfer_clone_base_00413290(object, nullptr, archive) != 1) return false;
    std::int32_t version = 0;
    return static_cast<int>(archive->transferBytes(&version, 4)) != 0 &&
           (read<std::int32_t>(archive, 5) != 0 || version == 0);
}
}

__declspec(noinline) bool __fastcall copy_track_descriptor_00406e20(
    void* source, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(source, nullptr, destination, context)) return false;
    copy_fields<0x10, 0x14, 0x1c, 0x49>(source, destination);
    copy_field<std::uint8_t, 0x30>(source, destination);
    copy_fields<0x31, 0x35, 0x39, 0x3d, 0x41, 0x45, 0x2c>(source, destination);

    bool ok = true;
    if (read<void*>(source, 0x0c) != nullptr) ok = copy_clone_list(source, destination, 0x0c, 0x10, context);
    if (read<void*>(source, 0x18) != nullptr && ok) ok = copy_clone_list(source, destination, 0x18, 0x14, context);
    if (read<void*>(source, 0x20) != nullptr && ok) ok = copy_clone_list(source, destination, 0x20, 0x1c, context);
    auto* child = read<::PersistentObject*>(source, 0x24);
    if (child != nullptr && ok) ok = clone_child(child, destination, 0x24, context);
    child = read<::PersistentObject*>(source, 0x28);
    if (child != nullptr && ok) ok = clone_child(child, destination, 0x28, context);
    if (read<void*>(source, 0x4d) != nullptr && !copy_clone_records<0x30>(source, destination, 0x4d, 0x49))
        return false;
    return ok;
}

__declspec(noinline) bool __fastcall copy_segment_descriptor_00407d60(
    void* source, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(source, nullptr, destination, context)) return false;
    copy_fields<0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c>(source, destination);
    copy_field<std::uint8_t, 0x40>(source, destination);
    copy_field<std::uint8_t, 0x41>(source, destination);
    copy_fields<0x42, 0x46, 0x4a, 0x5a, 0x5e>(source, destination);

    bool ok = true;
    if (read<void*>(source, 0x4e) != nullptr && !copy_clone_list(source, destination, 0x4e, 0x42, context))
        ok = false;
    if (read<void*>(source, 0x52) != nullptr && !copy_clone_list(source, destination, 0x52, 0x46, context))
        ok = false;
    if (read<void*>(source, 0x56) != nullptr && !copy_clone_list(source, destination, 0x56, 0x4a, context))
        ok = false;
    if (read<void*>(source, 0x62) != nullptr && !copy_clone_records<0x0c>(source, destination, 0x62, 0x5a))
        ok = false;
    if (read<void*>(source, 0x66) != nullptr && !copy_clone_records<0x10>(source, destination, 0x66, 0x5e))
        return false;
    return ok;
}

__declspec(noinline) bool __fastcall copy_x_section_descriptor_00408040(
    void* source, void*, void* destination, void* context) {
    if (!copy_node_base_00407fe0(source, nullptr, destination, context)) return false;
    copy_fields<0x15, 0x19, 0x1d, 0x21, 0x25, 0x29, 0x2d, 0x31>(source, destination);
    copy_field<std::uint8_t, 0x14>(source, destination);
    copy_fields<0x35, 0x39>(source, destination);
    copy_field<std::uint16_t, 0x3d>(source, destination);
    copy_field<std::uint8_t, 0x3f>(source, destination);
    copy_fields<0x40, 0x44>(source, destination);
    copy_field<std::uint16_t, 0x48>(source, destination);
    copy_field<std::uint8_t, 0x4a>(source, destination);
    return true;
}

__declspec(noinline) bool __fastcall copy_f_section_descriptor_00408630(
    void* source, void*, void* destination, void* context) {
    if (!copy_node_base_00407fe0(source, nullptr, destination, context)) return false;
    copy_fields<0x15, 0x19>(source, destination);
    copy_field<std::uint8_t, 0x14>(source, destination);
    copy_field<std::uint32_t, 0x25>(source, destination);
    copy_field<std::uint16_t, 0x29>(source, destination);
    copy_fields<0x2b, 0x2f, 0x33>(source, destination);
    std::memcpy(address(destination, 0x37), address(source, 0x37), 0x60);
    std::memcpy(address(destination, 0x97), address(source, 0x97), 0x90);
    bool ok = true;
    auto* child = read<::PersistentObject*>(source, 0x1d);
    if (child != nullptr) ok = clone_child(child, destination, 0x1d, context);
    child = read<::PersistentObject*>(source, 0x21);
    if (child != nullptr && ok) ok = clone_child(child, destination, 0x21, context);
    return ok;
}

__declspec(noinline) bool __fastcall copy_w_section_descriptor_00408ca0(
    void* source, void*, void* destination, void* context) {
    if (!copy_node_base_00407fe0(source, nullptr, destination, context)) return false;
    copy_fields<0x15, 0x19, 0x1d, 0x21, 0x25, 0x29, 0x2d, 0x31, 0x35, 0x39, 0x3d, 0x41, 0x45>(source, destination);
    const auto mode = read<std::int32_t>(source, 0x49);
    field<std::int32_t>(destination, 0x49) = mode;
    if (mode == 1 && read<void*>(source, 0x4d) != nullptr) {
        if (read<void*>(destination, 0x4d) == nullptr) field<void*>(destination, 0x4d) = allocate_clone_buffer(0x28);
        std::memcpy(read<void*>(destination, 0x4d), read<void*>(source, 0x4d), 0x28);
    } else {
        free_and_clear(destination, 0x4d, read<void*>(destination, 0x4d));
    }
    copy_fields<0x51, 0x55>(source, destination);
    copy_field<std::uint8_t, 0x14>(source, destination);
    copy_field<std::int32_t, 0x59>(source, destination);
    free_if_present(read<void*>(destination, 0x5d));
    field<void*>(destination, 0x5d) = nullptr;

    const auto count = read<std::int32_t>(source, 0x59);
    if (count <= 0) return true;
    auto* rows = allocate_clone_buffer(static_cast<std::uint32_t>(count) * 0x53a);
    if (rows != nullptr) {
        std::size_t row_offset = 0;
        for (std::int32_t row = 0; row != count; ++row, row_offset += 0x53a) {
            for (std::size_t slot = 0; slot != 5; ++slot) {
                field<::PersistentObject*>(rows, row_offset + 4 * slot) = nullptr;
                field<::PersistentObject*>(rows, row_offset + 0x14 + 4 * slot) = nullptr;
                field<std::uint32_t>(rows, row_offset + 0x30 + 6 * slot) = 0x01010101u;
                field<std::uint16_t>(rows, row_offset + 0x34 + 6 * slot) = 0x0101u;
            }
        }
    }
    field<void*>(destination, 0x5d) = rows;
    if (rows == nullptr) return false;

    bool ok = true;
    std::size_t row_offset = 0;
    for (std::int32_t row = 0; row < read<std::int32_t>(source, 0x59); ++row, row_offset += 0x53a) {
        const auto copy_row_part = [&](std::size_t offset, std::size_t size) {
            std::memcpy(address(read<void*>(destination, 0x5d), row_offset + offset),
                        address(read<void*>(source, 0x5d), row_offset + offset), size);
        };
        copy_row_part(0x30, 0x1e);
        copy_row_part(0x4e, 0x3c);
        copy_row_part(0x8a, 0x1e0);
        copy_row_part(0x26a, 0x2d0);
        const auto copy_row_child = [&](std::size_t offset) {
            auto* child = read<::PersistentObject*>(read<void*>(source, 0x5d), row_offset + offset);
            if (child == nullptr) return true;
            auto* clone = invoke_child_clone(child, context);
            field<::PersistentObject*>(read<void*>(destination, 0x5d), row_offset + offset) = clone;
            return read<::PersistentObject*>(read<void*>(destination, 0x5d), row_offset + offset) != nullptr;
        };
        for (std::size_t slot = 0; slot != 0x14; slot += 4) {
            if (!copy_row_child(slot) || !copy_row_child(slot + 0x14)) {
                ok = false;
                break;
            }
        }
    }
    return ok;
}

__declspec(noinline) bool __fastcall copy_tso_descriptor_00409850(
    void* source, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(source, nullptr, destination, context)) return false;
    copy_field<std::uint8_t, 0x14>(source, destination);
    bool ok = true;
    auto* text = read<const char*>(source, 0x0c);
    if (text != nullptr) ok = copy_clone_string(source, destination, 0x0c, text);
    text = read<const char*>(source, 0x10);
    if (text != nullptr && ok) ok = copy_clone_string(source, destination, 0x10, text);
    auto* child = read<::PersistentObject*>(source, 0x15);
    if (child != nullptr && ok) ok = clone_child(child, destination, 0x15, context);
    return ok;
}

__declspec(noinline) bool __fastcall copy_tso_reference_descriptor_00409b80(
    void* source, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(source, nullptr, destination, context)) return false;
    copy_fields<0x40, 0x0c, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38>(
        source, destination);

    if (read<void*>(source, 0x3c) == nullptr) {
        field<void*>(destination, 0x3c) = nullptr;
    } else {
        auto* record = allocate_clone_buffer(0x2c);
        field<void*>(destination, 0x3c) = record;
        if (record != nullptr) {
            copy_fixed_tso_name(record, read<void*>(source, 0x3c));
            for (std::size_t offset = 0x20; offset != 0x2c; offset += 4) {
                const auto value = read<std::uint32_t>(read<void*>(source, 0x3c), offset);
                field<std::uint32_t>(read<void*>(destination, 0x3c), offset) = value;
            }
        }
    }

    copy_field<std::int32_t, 0x48>(source, destination);
    if (read<std::int32_t>(source, 0x48) != 0 && read<void*>(source, 0x44) != nullptr) {
        allocate_tso_reference_rows_00409d40(destination);
        if (read<void*>(destination, 0x44) != nullptr) {
            std::size_t row_offset = 0;
            for (std::int32_t row = 0; row < read<std::int32_t>(source, 0x48); ++row, row_offset += 0x28) {
                copy_fixed_tso_name(address(read<void*>(destination, 0x44), row_offset),
                                    address(read<void*>(source, 0x44), row_offset));
                for (std::size_t offset = 0x20; offset != 0x28; offset += 4) {
                    const auto value = read<std::uint32_t>(read<void*>(source, 0x44), row_offset + offset);
                    field<std::uint32_t>(read<void*>(destination, 0x44), row_offset + offset) = value;
                }
            }
        }
    }

    if (auto* text = read<const char*>(source, 0x4c)) {
        auto* copy = static_cast<char*>(allocate_clone_buffer(static_cast<std::uint32_t>(std::strlen(text) + 1)));
        field<char*>(destination, 0x4c) = copy;
        // The native path copies unconditionally after storing the allocation result.
        copy_c_string(copy, read<const char*>(source, 0x4c));
    } else {
        field<char*>(destination, 0x4c) = nullptr;
    }
    auto* child = read<::PersistentObject*>(source, 0x50);
    return child == nullptr || clone_child(child, destination, 0x50, context);
}

__declspec(noinline) bool __fastcall copy_track_groove_descriptor_0040a190(
    void* source, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(source, nullptr, destination, context)) return false;
    copy_fields<0x0c, 0x14, 0x18>(source, destination);
    bool ok = true;
    for (std::size_t offset = 0x1c; offset <= 0x2c; offset += 4) {
        if (read<void*>(source, offset) != nullptr && !copy_clone_buffer<true>(source, destination, offset))
            ok = false;
    }
    auto* child = read<::PersistentObject*>(source, 0x10);
    if (child != nullptr && ok) ok = clone_child(child, destination, 0x10, context);
    return ok;
}

__declspec(noinline) bool __fastcall copy_track_race_line_descriptor_0040a570(
    void* source, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(source, nullptr, destination, context)) return false;
    copy_fields<0x0c, 0x14, 0x18, 0x24, 0x28, 0x2c, 0x30>(source, destination);
    bool ok = true;
    if (read<void*>(source, 0x1c) != nullptr && !copy_clone_buffer<true>(source, destination, 0x1c))
        ok = false;
    if (read<void*>(source, 0x20) != nullptr && !copy_clone_buffer<true>(source, destination, 0x20))
        ok = false;
    auto* child = read<::PersistentObject*>(source, 0x10);
    if (child != nullptr && ok) ok = clone_child(child, destination, 0x10, context);
    return ok;
}

__declspec(noinline) bool __fastcall copy_track_detail_descriptor_0040a870(
    void* source, void*, void* destination, void* context) {
    if (!copy_clone_base_0040bc80(source, nullptr, destination, context)) return false;
    copy_fields<0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34>(source, destination);
    bool ok = true;
    if (read<void*>(source, 0x38) != nullptr) ok = copy_clone_buffer<false>(source, destination, 0x38);
    if (read<void*>(source, 0x3c) != nullptr && ok) ok = copy_clone_buffer<false>(source, destination, 0x3c);
    auto* child = read<::PersistentObject*>(source, 0x0c);
    if (child != nullptr && ok) ok = clone_child(child, destination, 0x0c, context);
    return ok;
}

__declspec(noinline) std::uint32_t __cdecl load_tso_from_path_004044d0(const char* path, void* output) {
    ::PapyFile* file;
    if (static_cast<int>(::libfileOpenRead(&file, path)) == 0) {
        field<::PersistentObject*>(output, 0) = nullptr;
        return 0;
    }
    const auto result = load_tso_from_file_00404520(file, output);
    ::fileClose(file);
    return result;
}

namespace {
bool transfer_section_float(::Archive* archive, void* object, std::size_t offset,
                            std::int32_t version, std::int32_t float_version, double& old_value,
                            const volatile double& limit) {
    if (read<std::int32_t>(archive, 5) == 0 && version < float_version) {
        if (archive->transferBytes(&old_value, 8) == 0)
            return false;
        field<float>(object, offset) = static_cast<float>(old_value);
    } else if (!transfer_bytes(archive, object, offset, 4)) {
        return false;
    }
    if (is_config_nan_004250db(read<float>(object, offset)) != 0)
        return false;
    return !(std::fabs(static_cast<double>(read<float>(object, offset))) > limit);
}

bool transfer_x_section_height(::Archive* archive, void* object, std::size_t offset) {
    if (!transfer_bytes(archive, object, offset, 8) ||
        is_config_nan_004250db(read<double>(object, offset)) != 0)
        return false;
    return !(read<double>(object, offset) > section_height_limit_0042f398);
}

bool section_geometry_has_lanes(void* geometry) {
    return geometry != nullptr &&
           (read<std::uint32_t>(geometry, 0x0c) != 0 || read<std::uint32_t>(geometry, 0x10) != 0 ||
            read<std::uint32_t>(geometry, 0x14) != 0 || read<std::uint32_t>(geometry, 0x18) != 0 ||
            read<std::uint32_t>(geometry, 0x20) != 0);
}
}

// Config 004080D0. Read legacy doubles, then validate the stored cross section.
__declspec(noinline) std::uint32_t __fastcall transfer_x_section_descriptor_004080d0(
    void* object, void*, ::Archive* archive) {
    if (transfer_clone_base_00413290(object, nullptr, archive) != 1)
        return 0;
    std::int32_t version = 3;
    if (archive->transferBytes(&version, 4) == 0 ||
        (read<std::int32_t>(archive, 5) == 0 && version > 3))
        return 0;

    double old_value;
    if (!transfer_section_float(archive, object, 0x0c, version, 3, old_value, section_offset_limit_0042f3a0) ||
        !transfer_x_section_height(archive, object, 0x15) ||
        !transfer_section_float(archive, object, 0x1d, version, 3, old_value, x_section_camber_limit_0042f390) ||
        !transfer_section_float(archive, object, 0x10, version, 3, old_value, section_offset_limit_0042f3a0) ||
        !transfer_x_section_height(archive, object, 0x25) ||
        !transfer_section_float(archive, object, 0x2d, version, 3, old_value, x_section_camber_limit_0042f390))
        return 0;

    if (read<std::int32_t>(archive, 5) == 0 && version < 2)
        field<std::uint8_t>(object, 0x14) = 0;
    else if (!transfer_bytes(archive, object, 0x14, 1))
        return 0;

    if (read<std::int32_t>(archive, 5) == 0) {
        for (const std::size_t offset : {0x35u, 0x40u}) {
            field<std::uint8_t>(object, offset) = 0;
            field<std::uint32_t>(object, offset + 3) = 0;
            field<std::uint32_t>(object, offset + 7) = 0;
            field<std::uint8_t>(object, offset + 1) = 0;
            field<std::uint8_t>(object, offset + 2) = 0;
        }
    }
    if (version > 2) {
        for (const std::size_t offset : {0x35u, 0x40u}) {
            if (!transfer_bytes(archive, object, offset, 1))
                return 0;
            if (read<std::uint8_t>(object, offset) != 0 &&
                (!transfer_bytes(archive, object, offset + 3, 4) ||
                 !transfer_bytes(archive, object, offset + 7, 4)))
                return 0;
            if (read<std::uint8_t>(object, offset) == 2 &&
                (!transfer_bytes(archive, object, offset + 1, 1) ||
                 !transfer_bytes(archive, object, offset + 2, 1)))
                return 0;
        }
    }
    return 1;
}

// Config 00413EF0..0041417C. Allocate only missing scaled vertex lanes.
__declspec(noinline) std::uint32_t __fastcall copy_scaled_vertex_coordinates_00413ef0(
    void* vertices, void*, std::uint32_t scale_word) {
    for (std::size_t lane = 0; lane != 16; lane += 4)
        if (read<void*>(vertices, 0x40 + lane) != nullptr)
            return 0;
    for (std::size_t lane = 0; lane != 16; lane += 4) {
        if (read<void*>(vertices, 0x10 + lane) == nullptr)
            continue;
        const auto allocated_bytes = read<std::uint32_t>(vertices, 0x70) << 3;
        auto* copy = allocate_clone_buffer(allocated_bytes);
        field<void*>(vertices, 0x40 + lane) = copy;
        if (copy == nullptr)
            continue;
        float scale;
        std::memcpy(&scale, &scale_word, sizeof scale);
        if (scale > vertex_copy_lower_0042f830 && scale < vertex_copy_upper_0042f828) {
            const auto bytes = read<std::uint32_t>(vertices, 0x70) << 3;
            auto* source = read<const void*>(vertices, 0x10 + lane);
            if (bytes != 0)
                std::memcpy(copy, source, bytes);
        } else {
            for (std::uint32_t i = 0; i < read<std::uint32_t>(vertices, 0x70); ++i) {
                const auto* source = read<const volatile double*>(vertices, 0x10 + lane);
                auto* destination = read<volatile double*>(vertices, 0x40 + lane);
                destination[i] = scale * source[i];
            }
        }
    }
    return 1;
}

// Config 00408700. A present, enabled lane carries two fields and three coordinates.
__declspec(noinline) std::uint32_t __fastcall transfer_f_section_lane_00408700(
    void* object, void*, ::Archive* archive, std::uint32_t lane, std::uint32_t present) {
    if (present == 0)
        return 1;
    if (!transfer_bytes(archive, object, 0x25 + lane, 1))
        return 0;
    if (read<std::uint8_t>(object, 0x25 + lane) != 0)
        return 1;
    for (std::size_t index = 0; index != 2; ++index) {
        if (!transfer_bytes(archive, object, 0x2b + 2 * lane + index, 1) ||
            !transfer_bytes(archive, object, 0x37 + 16 * lane + 8 * index, 8))
            return 0;
    }
    for (std::size_t index = 0; index != 3; ++index)
        if (!transfer_bytes(archive, object, 0x97 + 24 * lane + 8 * index, 8))
            return 0;
    return 1;
}

// Config 004087B0. The geometry transfer may install a vertex-copy hook.
__declspec(noinline) std::uint32_t __fastcall transfer_f_section_descriptor_004087b0(
    void* object, void*, ::Archive* archive) {
    if (transfer_clone_base_00413290(object, nullptr, archive) != 1)
        return 0;
    std::int32_t version = 5;
    if (archive->transferBytes(&version, 4) == 0 ||
        (read<std::int32_t>(archive, 5) == 0 && version > 5))
        return 0;
    double old_value;
    if (!transfer_section_float(archive, object, 0x0c, version, 5, old_value, section_offset_limit_0042f3a0) ||
        !transfer_section_float(archive, object, 0x10, version, 5, old_value, section_offset_limit_0042f3a0))
        return 0;
    if (read<std::int32_t>(archive, 5) == 0 && version < 3)
        field<std::uint8_t>(object, 0x14) = 0;
    else if (!transfer_bytes(archive, object, 0x14, 1))
        return 0;
    if (read<std::int32_t>(archive, 5) == 0 && version < 4)
        field<std::uint32_t>(object, 0x19) = 1;
    else if (!transfer_bytes(archive, object, 0x19, 4))
        return 0;
    if (!transfer_bytes(archive, object, 0x15, 4))
        return 0;

    appearance_load_hook_00446870 = geometry_loaded_callback_00436d08;
    const auto geometry_result = archive->transferPersistentObject(
        static_cast<::PersistentObject**>(address(object, 0x1d)));
    appearance_load_hook_00446870 = nullptr;
    if (geometry_result == 0)
        return 0;
    auto* geometry = read<void*>(object, 0x1d);
    if (!section_geometry_has_lanes(geometry))
        return 1;
    if (archive->transferPersistentObject(static_cast<::PersistentObject**>(address(object, 0x21))) == 0)
        return 0;
    if (read<std::int32_t>(archive, 5) == 0) {
        geometry = read<void*>(object, 0x1d);
        if (read<std::uint32_t>(geometry, 0x18) != 0) {
            auto* vertices = read<void*>(object, 0x21);
            if (read<void*>(vertices, 0x40) == nullptr)
                copy_scaled_vertex_coordinates_00413ef0(vertices, nullptr, read<std::uint32_t>(geometry, 0x90));
        }
    }
    if (read<std::uint32_t>(read<void*>(object, 0x21), 0x70) != 4)
        return 0;
    if (version == 1)
        return read<std::int32_t>(archive, 5) == 0;

    const auto transfer_lane = [&](std::uint32_t lane, std::size_t member) {
        return transfer_f_section_lane_00408700(
            object, nullptr, archive, lane, read<std::uint32_t>(read<void*>(object, 0x1d), member)) != 0;
    };
    if (!transfer_lane(0, 0x0c) || !transfer_lane(1, 0x10))
        return 0;
    geometry = read<void*>(object, 0x1d);
    if (read<std::uint8_t>(geometry, 0x9c) == 0) {
        if (!transfer_f_section_lane_00408700(object, nullptr, archive, 2, read<std::uint32_t>(geometry, 0x18)))
            return 0;
    } else {
        const auto mode = read<std::uint8_t>(object, 0x25);
        field<std::uint8_t>(object, 0x27) = mode;
        if (mode == 0) {
            field<std::uint16_t>(object, 0x2f) = read<std::uint16_t>(object, 0x2b);
            for (std::size_t offset = 0; offset != 16; offset += 4)
                field<std::uint32_t>(object, 0x57 + offset) = read<std::uint32_t>(object, 0x37 + offset);
            std::memcpy(address(object, 0xc7), address(object, 0x97), 24);
        }
    }
    return transfer_lane(3, 0x14) && transfer_lane(4, 0x1c) && transfer_lane(5, 0x20);
}

// Config 00408F50. Reload the row store after each archive callback.
__declspec(noinline) std::uint32_t __fastcall transfer_w_section_lane_00408f50(
    void* object, void*, ::Archive* archive, std::uint32_t row,
    std::uint32_t column, std::uint32_t lane, std::uint32_t present) {
    if (present == 0)
        return 1;
    const auto row_offset = row * 0x53au;
    const auto slot = 6u * column + lane;
    const auto store = [&] { return read<void*>(object, 0x5d); };
    if (!transfer_bytes(archive, store(), row_offset + 0x30 + slot, 1))
        return 0;
    if (read<std::uint8_t>(store(), row_offset + 0x30 + slot) != 0)
        return 1;
    for (std::size_t word = 0; word != 2; ++word) {
        if (!transfer_bytes(archive, store(), row_offset + 0x4e + 2 * slot + word, 1) ||
            !transfer_bytes(archive, store(), row_offset + 0x8a + 16 * slot + 8 * word, 8) ||
            !transfer_bytes(archive, store(), row_offset + 0x26a + 24 * slot + 8 * word, 8))
            return 0;
    }
    return 1;
}

// Config 00409090. Transfer row-major geometry and its per-lane fields.
__declspec(noinline) std::uint32_t __fastcall transfer_w_section_descriptor_00409090(
    void* object, void*, ::Archive* archive) {
    if (transfer_clone_base_00413290(object, nullptr, archive) != 1)
        return 0;
    std::int32_t version = 7;
    if (archive->transferBytes(&version, 4) == 0 ||
        (read<std::int32_t>(archive, 5) == 0 && version > 7))
        return 0;
    double old_value;
    if (!transfer_section_float(archive, object, 0x0c, version, 6, old_value, section_offset_limit_0042f3a0) ||
        !transfer_section_float(archive, object, 0x10, version, 6, old_value, section_offset_limit_0042f3a0))
        return 0;
    if (read<std::int32_t>(archive, 5) == 0 && version < 3)
        field<std::uint8_t>(object, 0x14) = 0;
    else if (!transfer_bytes(archive, object, 0x14, 1))
        return 0;
    if (read<std::int32_t>(archive, 5) == 0 && version < 4)
        field<std::uint32_t>(object, 0x55) = 1;
    else if (!transfer_bytes(archive, object, 0x55, 4))
        return 0;
    for (std::size_t offset = 0x15; offset != 0x25; offset += 8)
        if (!transfer_bytes(archive, object, offset, 8) ||
            read<double>(object, offset) > w_section_height_limit_0042f3f0)
            return 0;
    for (std::size_t offset = 0x25; offset != 0x45; offset += 8)
        if (!transfer_bytes(archive, object, offset, 8))
            return 0;
    if (!transfer_bytes(archive, object, 0x45, 4))
        return 0;
    if (read<std::int32_t>(archive, 5) == 0 && version < 7)
        field<std::uint32_t>(object, 0x49) = 0;
    else if (!transfer_bytes(archive, object, 0x49, 4))
        return 0;
    if (read<std::uint32_t>(object, 0x49) == 1) {
        if (read<std::int32_t>(archive, 5) == 0)
            field<void*>(object, 0x4d) = allocate_clone_buffer(0x28);
        auto* block = read<void*>(object, 0x4d);
        if (block != nullptr && archive->transferBytes(block, 0x28) == 0)
            return 0;
    }
    if (read<std::int32_t>(object, 0x45) == -1 || !transfer_bytes(archive, object, 0x51, 4))
        return 0;
    if (read<std::int32_t>(archive, 5) == 0 && version < 5)
        field<std::uint32_t>(object, 0x59) = 1;
    else if (!transfer_bytes(archive, object, 0x59, 4))
        return 0;
    if (read<std::int32_t>(archive, 5) == 0) {
        const auto count = read<std::uint32_t>(object, 0x59);
        auto* rows = static_cast<std::uint8_t*>(allocate_clone_buffer(count * 0x53au));
        if (rows != nullptr && static_cast<std::int32_t>(count - 1) >= 0) {
            for (std::uint32_t index = 0; index < count; ++index) {
                auto* row = rows + index * 0x53au;
                for (std::size_t column = 0; column != 5; ++column) {
                    field<std::uint32_t>(row, 4 * column) = 0;
                    field<std::uint32_t>(row, 0x14 + 4 * column) = 0;
                    field<std::uint32_t>(row, 0x30 + 6 * column) = 0x01010101;
                    field<std::uint16_t>(row, 0x34 + 6 * column) = 0x0101;
                }
            }
        }
        field<void*>(object, 0x5d) = rows;
        if (rows == nullptr)
            return 0;
    }
    for (std::int32_t index = 0; index < read<std::int32_t>(object, 0x59); ++index) {
        auto* row = address(read<void*>(object, 0x5d), static_cast<std::uint32_t>(index) * 0x53au);
        if (read<std::int32_t>(archive, 5) == 0 && version < 5) {
            field<std::uint32_t>(row, 0x28) = 0;
            field<std::uint32_t>(row, 0x2c) = 0;
        } else if (!transfer_bytes(archive, row, 0x28, 8)) {
            return 0;
        }
        for (std::uint32_t column = 0; column != 5; ++column) {
            const auto geometry_offset = 4u * column;
            const auto vertex_offset = 0x14u + geometry_offset;
            appearance_load_hook_00446870 = geometry_loaded_callback_00436d08;
            const auto transferred = archive->transferPersistentObject(
                static_cast<::PersistentObject**>(address(row, geometry_offset)));
            appearance_load_hook_00446870 = nullptr;
            if (transferred == 0)
                return 0;
            auto* geometry = read<void*>(row, geometry_offset);
            if (!section_geometry_has_lanes(geometry))
                continue;
            if (archive->transferPersistentObject(static_cast<::PersistentObject**>(address(row, vertex_offset))) == 0)
                return 0;
            if (read<std::int32_t>(archive, 5) == 0) {
                geometry = read<void*>(row, geometry_offset);
                if (read<std::uint32_t>(geometry, 0x18) != 0) {
                    auto* vertices = read<void*>(row, vertex_offset);
                    if (read<void*>(vertices, 0x40) == nullptr)
                        copy_scaled_vertex_coordinates_00413ef0(vertices, nullptr, read<std::uint32_t>(geometry, 0x90));
                }
            }
            if (read<std::uint32_t>(read<void*>(row, vertex_offset), 0x70) != 4)
                return 0;
            if (version <= 1)
                continue;
            const auto transfer_lane = [&](std::uint32_t lane, std::size_t member) {
                const auto present = read<std::uint32_t>(read<void*>(row, geometry_offset), member);
                return transfer_w_section_lane_00408f50(object, nullptr, archive, index, column, lane, present) != 0;
            };
            if (!transfer_lane(0, 0x0c) || !transfer_lane(1, 0x10))
                return 0;
            if (read<std::uint8_t>(read<void*>(row, geometry_offset), 0x9c) == 0) {
                if (!transfer_lane(2, 0x18))
                    return 0;
            } else {
                const auto slot = 6u * column;
                field<std::uint8_t>(row, 0x32 + slot) = read<std::uint8_t>(row, 0x30 + slot);
                if (read<std::uint8_t>(row, 0x30 + slot) == 0) {
                    field<std::uint16_t>(row, 0x52 + 2 * slot) = read<std::uint16_t>(row, 0x4e + 2 * slot);
                    for (std::size_t word = 0; word != 16; word += 4)
                        field<std::uint32_t>(row, 0xaa + 16 * slot + word) =
                            read<std::uint32_t>(row, 0x8a + 16 * slot + word);
                    std::memcpy(address(row, 0x29a + 24 * slot), address(row, 0x26a + 24 * slot), 24);
                }
            }
            if (!transfer_lane(3, 0x14) || !transfer_lane(4, 0x1c) || !transfer_lane(5, 0x20))
                return 0;
        }
    }
    return 1;
}

namespace {
bool transfer_descriptor_list(::Archive* archive, void* object, std::size_t count_offset,
                              std::size_t pointer_offset, bool allow_null, ::PersistentObject*& child) {
    const auto count = read<std::int32_t>(object, count_offset);
    if (count <= 0)
        return true;
    auto** list = static_cast<void**>(address(object, pointer_offset));
    if (archive->transferPointerButNotData(list, static_cast<std::uint32_t>(count) * 4) == 0)
        return false;
    if (read<void*>(object, pointer_offset) == nullptr)
        return allow_null;
    for (std::int32_t index = 0; index < read<std::int32_t>(object, count_offset); ++index) {
        const auto offset = static_cast<std::uint32_t>(index) * 4;
        child = read<::PersistentObject*>(read<void*>(object, pointer_offset), offset);
        if (archive->transferPersistentObject(&child) == 0)
            return false;
        field<::PersistentObject*>(read<void*>(object, pointer_offset), offset) = child;
    }
    return true;
}

bool transfer_descriptor_records(::Archive* archive, void* object, std::size_t count_offset,
                                 std::size_t pointer_offset, std::uint32_t stride) {
    if (!transfer_bytes(archive, object, count_offset, 4))
        return false;
    const auto count = read<std::int32_t>(object, count_offset);
    if (count <= 0)
        return true;
    if (archive->transferPointerButNotData(static_cast<void**>(address(object, pointer_offset)),
                                           static_cast<std::uint32_t>(count) * stride) == 0)
        return false;
    auto* records = read<void*>(object, pointer_offset);
    return records != nullptr &&
           archive->transferBytes(records, read<std::uint32_t>(object, count_offset) * stride) != 0;
}

}

// Config 004078A0. Version 1 omits both trailing record arrays.
__declspec(noinline) std::uint32_t __fastcall transfer_segment_descriptor_004078a0(
    void* object, void*, ::Archive* archive) {
    if (transfer_clone_base_00413290(object, nullptr, archive) != 1)
        return 0;
    std::int32_t version = 2;
    if (archive->transferBytes(&version, 4) == 0 ||
        (read<std::int32_t>(archive, 5) == 0 && (version < 1 || version > 2)))
        return 0;

    ::PersistentObject* child;
    for (std::size_t lane = 0; lane != 12; lane += 4) {
        if (!transfer_bytes(archive, object, 0x42 + lane, 4) ||
            !transfer_descriptor_list(archive, object, 0x42 + lane, 0x4e + lane, false, child))
            return 0;
    }
    if (!transfer_bytes(archive, object, 0x0c, 4) || read<std::int32_t>(object, 0x0c) == -1 ||
        !transfer_bytes(archive, object, 0x10, 8) ||
        !transfer_bytes(archive, object, 0x18, 8) ||
        !transfer_bytes(archive, object, 0x20, 8) ||
        !segment_angle_in_range_00407b1d(address(object, 0x20)) ||
        !transfer_bytes(archive, object, 0x28, 8) ||
        !transfer_bytes(archive, object, 0x30, 8) ||
        !transfer_bytes(archive, object, 0x38, 8) ||
        !transfer_bytes(archive, object, 0x40, 1) ||
        !transfer_bytes(archive, object, 0x41, 1))
        return 0;

    if ((read<std::int32_t>(object, 0x0c) == 0 && !segment_chord_aligned_00407bb9(object)) ||
        !segment_angle_in_range_00407b1d(address(object, 0x38)))
        return 0;

    if (read<std::int32_t>(archive, 5) == 0 && version < 2) {
        field<std::int32_t>(object, 0x5a) = 0;
        field<void*>(object, 0x62) = nullptr;
    } else if (!transfer_descriptor_records(archive, object, 0x5a, 0x62, 12)) {
        return 0;
    }
    if (read<std::int32_t>(archive, 5) == 0 && version < 2) {
        field<std::int32_t>(object, 0x5e) = 0;
        field<void*>(object, 0x66) = nullptr;
        return 1;
    }
    return transfer_descriptor_records(archive, object, 0x5e, 0x66, 16);
}

// Config 00407020. Old archives carry retired fields that must still be read.
__declspec(noinline) std::uint32_t __fastcall transfer_track_descriptor_00407020(
    void* object, void*, ::Archive* archive) {
    if (transfer_clone_base_00413290(object, nullptr, archive) != 1)
        return 0;
    std::int32_t version = 8;
    if (archive->transferBytes(&version, 4) == 0 ||
        (read<std::int32_t>(archive, 5) == 0 && version > 8) ||
        !transfer_bytes(archive, object, 0x10, 4))
        return 0;
    if (read<std::int32_t>(archive, 5) == 0) {
        field<std::uint32_t>(object, 0x3d) = 0x3fc99999;
        field<std::uint32_t>(object, 0x45) = 0x3fc99999;
        field<std::uint32_t>(object, 0x35) = 0x3fc99999;
        field<std::uint32_t>(object, 0x31) = 0xa0000000;
        field<std::uint32_t>(object, 0x39) = 0xa0000000;
        field<std::uint8_t>(object, 0x30) = 0;
        field<std::uint32_t>(object, 0x41) = 0xa0000000;
        field<std::uint32_t>(object, 0x2c) = 0;
        if (version >= 3) {
            if (!transfer_bytes(archive, object, 0x30, 1))
                return 0;
            if (version >= 8) {
                if (!transfer_bytes(archive, object, 0x31, 8) ||
                    !transfer_bytes(archive, object, 0x39, 8) ||
                    !transfer_bytes(archive, object, 0x41, 8) ||
                    !transfer_bytes(archive, object, 0x2c, 4))
                    return 0;
            } else {
                std::uint64_t retired;
                const auto discard = [&](unsigned count) {
                    for (unsigned index = 0; index != count; ++index)
                        if (archive->transferBytes(&retired, 8) == 0)
                            return false;
                    return true;
                };
                if (!discard(5) || (version >= 5 && !discard(8)) || (version >= 6 && !discard(8)))
                    return 0;
            }
        }
    } else if (!transfer_bytes(archive, object, 0x30, 1) ||
               !transfer_bytes(archive, object, 0x31, 8) ||
               !transfer_bytes(archive, object, 0x39, 8) ||
               !transfer_bytes(archive, object, 0x41, 8) ||
               !transfer_bytes(archive, object, 0x2c, 4)) {
        return 0;
    }
    if (read<std::int32_t>(archive, 5) == 0 && version < 7) {
        field<std::uint32_t>(object, 0x49) = 0;
        field<void*>(object, 0x4d) = nullptr;
    } else if (!transfer_descriptor_records(archive, object, 0x49, 0x4d, 0x30)) {
        return 0;
    }
    ::PersistentObject* child;
    if (version == 2 || version > 3) {
        child = read<::PersistentObject*>(object, 0x24);
        if (archive->transferPersistentObject(&child) == 0)
            return 0;
        field<::PersistentObject*>(object, 0x24) = child;
    }
    if ((version == 2 || version > 3) &&
        (!transfer_bytes(archive, object, 0x1c, 4) ||
         !transfer_descriptor_list(archive, object, 0x1c, 0x20, true, child)))
        return 0;
    return transfer_bytes(archive, object, 0x14, 4) &&
           transfer_descriptor_list(archive, object, 0x14, 0x18, false, child) &&
           read<std::int32_t>(object, 0x10) > 0 &&
           transfer_descriptor_list(archive, object, 0x10, 0x0c, false, child);
}

__declspec(noinline) std::uint32_t __fastcall transfer_tso_descriptor_00409930(
    void* object, void*, ::Archive* archive) {
    if (transfer_clone_base_00413290(object, nullptr, archive) != 1) return 0;
    std::int32_t version = 3;
    if (static_cast<int>(archive->transferBytes(&version, 4)) == 0 ||
        static_cast<int>(archive->transferString(static_cast<char**>(address(object, 0x0c)))) == 0)
        return 0;

    if (read<std::int32_t>(archive, 5) == 0 && version < 2)
        field<char*>(object, 0x10) = nullptr;
    else if (static_cast<int>(archive->transferString(static_cast<char**>(address(object, 0x10)))) == 0)
        return 0;

    if (read<std::int32_t>(archive, 5) == 0 && version < 3)
        field<std::uint8_t>(object, 0x14) = 0;
    else if (!transfer_bytes(archive, object, 0x14, 1))
        return 0;

    if (read<std::int32_t>(archive, 5) != 0) return 1;
    eFailedLoadReturnFlags (__cdecl* retry)(int) = nullptr;
    ::fileGetFailedLoadCallback(&retry);
    auto* output = address(object, 0x15);
    if (read<std::uint8_t>(object, 0x14) == 0 || retry == nullptr)
        return load_tso_from_path_004044d0(read<const char*>(object, 0x0c), output) == 1;

    ::filePushDir();
    for (std::uint32_t attempt = 0;; ++attempt) {
        const auto action = static_cast<int>(retry(static_cast<int>(attempt)));
        if (action == 2 && load_tso_from_path_004044d0(read<const char*>(object, 0x0c), output) == 1) {
            ::filePopDir();
            return 1;
        }
        if (action == 0) {
            ::filePopDir();
            return 0;
        }
    }
}

__declspec(noinline) std::uint32_t __fastcall transfer_tso_reference_descriptor_00409db0(
    void* object, void*, ::Archive* archive) {
    if (transfer_clone_base_00413290(object, nullptr, archive) != 1) return 0;
    std::int32_t version = 6;
    if (static_cast<int>(archive->transferBytes(&version, 4)) == 0) return 0;
    for (std::size_t offset = 0x0c; offset != 0x3c; offset += 8) {
        if (!transfer_bytes(archive, object, offset, 8)) return 0;
    }
    if (static_cast<int>(archive->transferPersistentObject(
            static_cast<::PersistentObject**>(address(object, 0x50)))) == 0)
        return 0;

    bool transfer_rows = true;
    const bool loading = read<std::int32_t>(archive, 5) == 0;
    if (loading && version == 1) {
        field<std::uint32_t>(object, 0x40) = 0;
        field<void*>(object, 0x3c) = nullptr;
        field<std::int32_t>(object, 0x48) = 0;
        field<void*>(object, 0x44) = nullptr;
    } else {
        if (loading && (version == 2 || version == 3)) {
            field<std::uint32_t>(object, 0x40) = 0;
            if (version == 2) {
                field<std::int32_t>(object, 0x48) = 0;
                field<void*>(object, 0x44) = nullptr;
                transfer_rows = false;
            }
        } else if (!transfer_bytes(archive, object, 0x40, 4)) {
            return 0;
        }

        auto absent = static_cast<std::uint8_t>(reinterpret_cast<std::uintptr_t>(archive));
        if (read<std::int32_t>(archive, 5) != 0) absent = read<void*>(object, 0x3c) == nullptr;
        if (static_cast<int>(archive->transferBytes(&absent, 1)) == 0) return 0;
        if (read<std::int32_t>(archive, 5) == 0) {
            if (absent == 0) allocate_tso_reference_record_00409d80(object);
            else field<void*>(object, 0x3c) = nullptr;
        }

        if (version < 5 && read<std::int32_t>(archive, 5) == 0 && read<void*>(object, 0x3c) == nullptr) {
            char ignored_name[0x20];
            std::uint32_t ignored_first;
            std::uint32_t ignored_second;
            if (static_cast<int>(archive->transferBytes(ignored_name, sizeof ignored_name)) == 0 ||
                static_cast<int>(archive->transferBytes(&ignored_first, 4)) == 0 ||
                static_cast<int>(archive->transferBytes(&ignored_second, 4)) == 0 ||
                static_cast<int>(archive->transferBytes(&ignored_first, 4)) == 0)
                return 0;
        } else if (auto* record = read<void*>(object, 0x3c)) {
            if (static_cast<int>(archive->transferBytes(record, 0x20)) == 0 ||
                !transfer_bytes(archive, read<void*>(object, 0x3c), 0x20, 4) ||
                !transfer_bytes(archive, read<void*>(object, 0x3c), 0x24, 4) ||
                !transfer_bytes(archive, read<void*>(object, 0x3c), 0x28, 4))
                return 0;
        }

        if (transfer_rows) {
            if (!transfer_bytes(archive, object, 0x48, 4)) return 0;
            if (read<std::int32_t>(archive, 5) == 0) allocate_tso_reference_rows_00409d40(object);
            if (auto* rows = read<void*>(object, 0x44)) {
                if (static_cast<int>(archive->transferBytes(rows, read<std::uint32_t>(object, 0x48) * 0x28)) == 0)
                    return 0;
            }
        }
    }

    if (read<std::int32_t>(archive, 5) == 0 && version < 6) {
        field<char*>(object, 0x4c) = nullptr;
        return 1;
    }
    return static_cast<int>(archive->transferString(static_cast<char**>(address(object, 0x4c)))) != 0;
}

__declspec(noinline) std::uint32_t __fastcall transfer_track_groove_descriptor_0040a380(
    void* object, void*, ::Archive* archive) {
    if (!transfer_unversioned_header(object, archive) ||
        !transfer_bytes(archive, object, 0x0c, 4) ||
        !transfer_child(archive, object, 0x10) ||
        !transfer_bytes(archive, object, 0x14, 8))
        return 0;
    for (std::size_t offset = 0x1c; offset <= 0x2c; offset += 4) {
        if (!transfer_buffer(archive, object, offset, read<std::uint32_t>(object, 0x0c) << 3)) return 0;
    }
    return 1;
}

__declspec(noinline) std::uint32_t __fastcall transfer_track_race_line_descriptor_0040a690(
    void* object, void*, ::Archive* archive) {
    return transfer_unversioned_header(object, archive) &&
           transfer_bytes(archive, object, 0x0c, 4) &&
           transfer_child(archive, object, 0x10) &&
           transfer_bytes(archive, object, 0x14, 8) &&
           transfer_bytes(archive, object, 0x24, 8) &&
           transfer_bytes(archive, object, 0x2c, 8) &&
           transfer_buffer(archive, object, 0x1c, read<std::uint32_t>(object, 0x0c) << 3) &&
           transfer_buffer(archive, object, 0x20, read<std::uint32_t>(object, 0x0c) << 3);
}

__declspec(noinline) std::uint32_t __fastcall transfer_track_detail_descriptor_0040a990(
    void* object, void*, ::Archive* archive) {
    return transfer_unversioned_header(object, archive) &&
           transfer_child(archive, object, 0x0c) &&
           transfer_bytes(archive, object, 0x10, 8) &&
           transfer_bytes(archive, object, 0x18, 8) &&
           transfer_bytes(archive, object, 0x28, 8) &&
           transfer_bytes(archive, object, 0x20, 8) &&
           transfer_bytes(archive, object, 0x30, 8) &&
           transfer_buffer(archive, object, 0x38, 0x20) &&
           transfer_buffer(archive, object, 0x3c, 0x20);
}
}
