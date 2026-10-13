#include "coefficient_loader.h"
#include "core/profile_series.h"
#include "core/series_flag.h"
#include "core/series_selection.h"

#include <cstring>

namespace nr::physics {

PhysicsFloatProfile general_profiles_00b91618[144];
PhysicsFloatProfile track_profiles_00b8fbf8[144];
std::uint8_t track_enabled_00b8fb20[144]{};
float track_overrides_00b93050[144]{};
char track_section_00b915d8[64]{};

static void snapshot_values(PhysicsFloatProfile* profile, float* output) {
    profile->destination = output;
    __asm {
        mov ecx, profile
        mov edx, output
        fld dword ptr [edx]
        fst dword ptr [ecx + 026h]
        fstp dword ptr [ecx + 02Ah]
    }
}

// NR2003.exe 0x0050EE70. The final call is the original tail dependency.
void __cdecl load_ai_coefficients_0050ee70(const char* track) {
    using namespace nr2003::core;
    const char prefix[] = "ai_track_";
    unsigned length = 0;
    do {
        track_section_00b915d8[length] = prefix[length];
    } while (prefix[length++] != 0);
    const char* category = series_category_name_0056c0f0(-1);
    const std::size_t category_length = std::strlen(category) + 1;
    std::memcpy(track_section_00b915d8 + length - 1, category, category_length);
    for (unsigned index = 0; index < 144; ++index) {
        auto& record = coefficient_records_0074aa70[index];
        auto& general = general_profiles_00b91618[index];
        general.base.initialize_005cfcc6(record.file_id, record.section, record.key,
                                       record.description, 2, 2);
        snapshot_values(&general, &record.value);
        if (compare_strings_006c6530("ai_track", record.section) == 0) {
            track_enabled_00b8fb20[index] = 1;
            const std::uint32_t sentinel = 0xCCEB79A3;
            std::memcpy(&track_overrides_00b93050[index], &sentinel, sizeof(sentinel));
            auto& local = track_profiles_00b8fbf8[index];
            local.base.initialize_005cfcc6(record.file_id, track_section_00b915d8,
                                         record.key, record.description, 2, 2);
            snapshot_values(&local, &track_overrides_00b93050[index]);
        } else {
            track_enabled_00b8fb20[index] = 0;
        }
    }
    file_change_directory_005cfd14(file_home_directory_005cfd1a());
    load_profile_005cfd26(0x42, "papy_ai.ini");
    load_category_coefficients_00529b90();
    file_change_directory_005cfd14("tracks");
    file_change_directory_005cfd14(track);
    load_profile_005cfd26(0x45, "track.ini");
    for (unsigned index = 0; index < 144; ++index) {
        if (track_enabled_00b8fb20[index] != 0) {
            std::uint32_t bits;
            std::memcpy(&bits, &track_overrides_00b93050[index], sizeof(bits));
            if (bits != 0xCCEB79A3) {
                std::memcpy(&coefficient_records_0074aa70[index].value, &bits, sizeof(bits));
            }
            track_profiles_00b8fbf8[index].base.uninitialize_005cfcc0();
        }
        general_profiles_00b91618[index].base.uninitialize_005cfcc0();
    }
    initialize_pit_lane_profiles_004ffe10();
}

}
