#include "race_result_retirement.h"
#include "game_server.h"
#include "../physics/model_wear.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
namespace {
template<class T> volatile T& field(void* base,std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
}
// Main 004F8D90, 43 bytes. The other result-limit fields remain unchanged.
void __cdecl prepare_game_server_004f8d90() {
    field<std::uint8_t>(race_result_limits_00bebdf9,0)=0;
    field<std::uint32_t>(race_result_limits_00bebdf9,64)=0;
    for (std::uint32_t i=0;i<4;++i) {
        field<std::uint8_t>(race_result_limits_00bebdf9,68+i)=0xff;
        field<std::uint8_t>(race_result_limits_00bebdf9,72+i)=0xff;
    }
    field<std::uint8_t>(race_result_limits_00bebdf9,76)=0;
}

// Main 004F8F50, six bytes. The full manager extent remains unresolved.
void* __cdecl race_result_limits_004f8f50() { return race_result_limits_00bebdf9; }

// Main 005956A0, 62 bytes. Native callers consume the complete EAX class index.
std::uint32_t __cdecl configuration_track_class_005956a0(void* name) {
    const auto index=configuration_track_index_005954d0(name);
    if (index==UINT32_MAX) return 0;
    const auto kind=field<std::uint32_t>(configuration_track_rows_00d8c450,index*0x120u+0x104u);
    if (kind==5) return 0;
    if (kind==0) return 1;
    return kind==4 ? 3u : 2u;
}

// Main 004F94C0, 122 bytes. Only AL carries the predicate result.
std::uint8_t __cdecl race_profile_allowed_004f94c0(void* profile) {
    if (field<std::uint8_t>(profile,0xe4)==0 && field<std::uint8_t>(profile,0xe5)!=0
        && game_server_view_active_0061f420()) {
        const auto minimum=field<std::uint8_t>(race_result_limits_00bebdf9,0x4c);
        if (minimum!=0 && static_cast<std::uint16_t>(minimum)>field<std::uint16_t>(profile,0xc0)) return 0;
        const auto kind=configuration_track_class_005956a0(nr::physics::race_configuration_00544bf0());
        const auto lower=field<std::uint8_t>(race_result_limits_00bebdf9,0x44u+kind);
        if (lower!=0xff && lower>field<std::uint8_t>(profile,0xbcu+kind)) return 0;
        const auto upper=field<std::uint8_t>(race_result_limits_00bebdf9,0x48u+kind);
        if (upper!=0xff && upper<field<std::uint8_t>(profile,0xbcu+kind)) return 0;
    }
    return 1;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
