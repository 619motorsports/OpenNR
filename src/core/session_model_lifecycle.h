#pragma once
#include "../platform/msvc_alias.h"
#include <cstddef>
#include <cstdint>

namespace nr2003::core {
// Native record view through the resource word; successive records are 20Ah bytes apart.
#pragma pack(push, 1)
struct SessionModelRecord {
    std::uint8_t fields_00[0x18];
    void* volatile resource;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((offsetof(SessionModelRecord, resource) == 0x18), "");

extern volatile std::uint8_t session_model_primary_used_00d77588[32];
extern volatile std::uint32_t session_model_primary_marks_00d775a8[8];
extern volatile std::int32_t session_model_primary_free_00d775c8;
extern volatile std::uint8_t session_model_secondary_used_00d7cae0[32];
extern volatile std::uint32_t session_model_secondary_marks_00d7cb00[8];
extern volatile std::int32_t session_model_secondary_free_00d7cb20;
extern volatile std::uint8_t session_model_record_used_00d7b750[32];
extern volatile std::uint32_t session_model_record_marks_00d7b770[8];
extern volatile std::int32_t session_model_record_free_00d7b790;
extern std::uint8_t session_model_records_00d77610[];
extern std::uint8_t session_model_primary_descriptor_00d77368[];
extern std::uint8_t session_model_secondary_descriptor_00d775e8[];
extern volatile std::uint32_t session_model_count_00d7cb2c;

void __cdecl release_session_model_record_00584de0(SessionModelRecord*);
std::uint32_t __cdecl begin_session_model_service_005867a0();
void __cdecl end_session_model_service_005867b0();
void __cdecl stage_provider_005854a0();
}

namespace nr2003::server {
void __cdecl release_session_model_record_005848f0(core::SessionModelRecord*);
std::uint32_t __cdecl begin_session_model_service_005862b0();
void __cdecl end_session_model_service_005862c0();
void __cdecl stage_provider_00584fb0();
}
