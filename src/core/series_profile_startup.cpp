#include "series_profiles.h"
#include "crt_startup.h"

#include "series_flag.h"

#include <cstring>

namespace nr2003 {
namespace core {

SeriesIntegerProfile category_profile_00c5c2ac{};
extern std::uint8_t main_zero_state_00761000[0x84f000];
SeriesProfileValue* __fastcall construct_profile_005cfd02(
    SeriesProfileValue*, void*, std::int32_t, const char*, const char*, const char*,
    std::int32_t, std::int32_t);

std::uint32_t employ_roof_flaps_0071f904 = 1;

namespace {
SeriesIntegerProfile& roof_flap_profile() {
    return *reinterpret_cast<SeriesIntegerProfile*>(
        main_zero_state_00761000 + (0x00763678 - 0x00761000));
}

void __cdecl destroy_roof_flap_profile_004101b0() {
    roof_flap_profile().value.destroy_005cfcd2();
}

void construct_roof_flap_profile_00410150() {
    auto& profile = roof_flap_profile();
    construct_profile_005cfd02(&profile.value, nullptr, 0x14,
        "Aerodynamics", "employRoofFlaps", "are roof flaps effective?", 2, 2);
    const auto seed = static_cast<const volatile std::uint32_t&>(employ_roof_flaps_0071f904);
    auto& fields = static_cast<volatile SeriesIntegerProfile&>(profile);
    fields.destination = &employ_roof_flaps_0071f904;
    fields.default_value = seed;
    fields.current_value = seed;
    fields.value.table = integer_profile_table_006ec710;
}
}

void __cdecl cpp_initializer_00410140() {
    construct_roof_flap_profile_00410150();
    register_exit_006c4f40(destroy_roof_flap_profile_004101b0);
}

void __cdecl initialize_name_profile_0056bc30() {
    auto& value = series_state.name_profile.value;
    value.table = name_profile_table_006ef59c;
    std::memset(value.unknown_04 + 4, 0, 12);
    std::memset(value.unknown_04 + 0x18, 0, 6);
}

void __cdecl initialize_category_profile_0056bc90() {
    auto& value = category_profile_00c5c2ac.value;
    value.table = integer_profile_table_006ec710;
    std::memset(value.unknown_04 + 4, 0, 12);
    std::memset(value.unknown_04 + 0x18, 0, 6);
}

void __cdecl initialize_class_profile_0056bcf0() {
    auto& value = series_state.class_profile.value;
    value.table = integer_profile_table_006ec710;
    std::memset(value.unknown_04 + 4, 0, 12);
    std::memset(value.unknown_04 + 0x18, 0, 6);
}

}
}
