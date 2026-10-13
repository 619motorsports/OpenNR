#include "profile_dependencies.h"
#include "core/crt_startup.h"

#include <cstring>
#include <new>

namespace nr::physics {

static PhysicsFloatProfile* pit_profile(unsigned index) {
    return reinterpret_cast<PhysicsFloatProfile*>(pit_lane_profile_storage_00b6f560 + index * 0x2E);
}

// NR2003.exe 0x004FFE10 through 0x004FFF0E.
void __cdecl initialize_pit_lane_profiles_004ffe10() {
    if ((pit_lane_construction_00b6f468 & 1) == 0) {
        pit_lane_construction_00b6f468 |= 1;
        for (unsigned index = 0; index < 30; ++index) {
            new (pit_profile(index)) PhysicsFloatProfile;
        }
        nr2003::core::register_exit_006c4f40(destroy_pit_lane_profiles_004fff10);
    }
    if (pit_lane_initialized_00b6fac8 == 0) {
        for (unsigned lane = 0; lane < 2; ++lane) {
            nr2003::core::format_006c4f81(pit_lane_sections_00b6f508[lane], "pit_lane_%d", lane);
            for (unsigned parameter = 0; parameter < 15; ++parameter) {
                const auto& record = pit_lane_parameters_00748d80[parameter];
                float* output = &pit_lane_records_00b6f480[lane].values[parameter];
                std::memcpy(output, &record.value, sizeof(record.value));
                pit_profile(lane * 15 + parameter)->initialize_00402980(
                    0x45, pit_lane_sections_00b6f508[lane], record.key, record.description, output, 2, 2);
            }
        }
        pit_lane_initialized_00b6fac8 = 1;
    }
    nr2003::core::load_profile_005cfd26(0x45, "track.ini");
}

// NR2003.exe 0x004FFF10 through 0x004FFF2B.
void __cdecl destroy_pit_lane_profiles_004fff10() {
    for (unsigned index = 30; index != 0; --index) {
        pit_profile(index - 1)->base.destroy_005cfcd2();
    }
}

}
