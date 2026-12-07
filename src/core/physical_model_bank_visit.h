#pragma once
#include "../platform/msvc_alias.h"
#include <cstdint>

namespace nr2003::core {
using PhysicalModelVisitor=void* (__cdecl*)(void*);
std::uint32_t __fastcall solve_physical_contact_links_00578da0(void*,void*);
std::uint32_t __fastcall apply_physical_contact_links_00578de0(void*,void*);
std::uint32_t __fastcall visit_other_model_payloads_00578e20(void*,void*,PhysicalModelVisitor);
std::uint32_t __fastcall update_session_contact_payload_005778a0(void*,void*);
std::uint32_t __fastcall apply_contact_link_00578110(void*,void*);
std::uint32_t __fastcall update_contact_link_frame_00577fa0(void*,void*);
std::uint32_t __fastcall solve_contact_link_00578050(void*,void*);
std::uint32_t __cdecl compose_contact_frames_005f6c90(float*,const float*,const float*);
std::uint32_t __fastcall validate_session_contact_payload_00577a20(void*,void*);
std::uint32_t __fastcall query_contact_link_00578390(void*,void*);
struct PhysicalContactIterator { std::uint32_t link,owner; };
NR_ASSERT_LAYOUT_32((sizeof(PhysicalContactIterator)==8), "");
std::uint32_t __fastcall link_active_contact_model_005799a0(void*,void*,std::uint32_t*);
std::uint32_t __fastcall contact_iterator_link_005799c0(void*,void*);
PhysicalContactIterator* __fastcall first_contact_links_005799d0(void*,void*,PhysicalContactIterator*);
PhysicalContactIterator* __fastcall first_contact_links_end_005799f0(void*,void*,PhysicalContactIterator*);
PhysicalContactIterator* __fastcall second_contact_links_00579a10(void*,void*,PhysicalContactIterator*);
PhysicalContactIterator* __fastcall second_contact_links_end_00579a30(void*,void*,PhysicalContactIterator*);
std::uint32_t __fastcall queue_contact_model_00579a50(void*,void*,void*);
std::uint32_t __fastcall append_contact_model_00579a70(void*,void*,std::uint32_t*);
std::uint32_t __fastcall append_contact_link_00579a90(void*,void*,std::uint32_t*);
std::uint32_t __fastcall traverse_physical_contacts_00578140(
    void*,void*,PhysicalContactIterator,PhysicalContactIterator,std::uint32_t);
std::uint32_t __fastcall expand_physical_contacts_00578f80(void*,void*,std::uint32_t*,std::uint32_t*);
std::uint32_t __fastcall prepare_physical_contacts_00578a60(void*,void*);
}
