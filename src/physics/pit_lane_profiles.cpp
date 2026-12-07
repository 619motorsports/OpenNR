#include "../platform/msvc_alias.h"
#include "profile_dependencies.h"
#include "pit_lane_strings.h"
#include "core/crt_startup.h"

namespace nr::physics {

using namespace nr2003::core;

static PhysicsFloatProfile* pit_profile(unsigned index) {
    return reinterpret_cast<PhysicsFloatProfile*>(pit_lane_profile_storage_00b6f560 + index * 0x2E);
}

namespace {
#pragma pack(push, 1)
struct PitProfileWord { volatile std::uint32_t value; };
struct PitProfileFloat { volatile float value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(PitProfileWord) == 4 && alignof(PitProfileWord) == 1), "");
NR_ASSERT_LAYOUT_32((sizeof(PitProfileFloat) == 4 && alignof(PitProfileFloat) == 1), "");
}

// Main 004FFE10, 255 bytes. Publish the guard before construction; reload after real calls.
void __cdecl initialize_pit_lane_profiles_004ffe10() {
    auto* const construction = static_cast<volatile std::uint8_t*>(&pit_lane_construction_00b6f468);
    const auto flags = *construction;
    if ((flags & 1u) == 0) {
        *construction = static_cast<std::uint8_t>(flags | 1u);
        auto profile = reinterpret_cast<std::uintptr_t>(pit_lane_profile_storage_00b6f560);
        for (std::uint32_t remaining = 30; remaining != 0; --remaining) {
            reinterpret_cast<PitProfileWord*>(profile + 8)->value = 0;
            reinterpret_cast<PitProfileWord*>(profile + 0xc)->value = 0;
            reinterpret_cast<PitProfileWord*>(profile + 0x10)->value = 0;
            *reinterpret_cast<volatile std::uint8_t*>(profile + 0x1c) = 0;
            *reinterpret_cast<volatile std::uint8_t*>(profile + 0x1d) = 0;
            reinterpret_cast<PitProfileWord*>(profile + 0x1e)->value = 0;
            reinterpret_cast<PitProfileWord*>(profile)->value =
                reinterpret_cast<std::uintptr_t>(float_profile_table_006ed6e8);
            profile += sizeof(PhysicsFloatProfile);
        }
        register_exit_006c4f40(destroy_pit_lane_profiles_004fff10);
    }
    auto* const initialized = static_cast<volatile std::uint8_t*>(&pit_lane_initialized_00b6fac8);
    if (*initialized == 0) {
        auto section = reinterpret_cast<std::uintptr_t>(pit_lane_sections_00b6f508);
        auto record = reinterpret_cast<std::uintptr_t>(&pit_lane_records_00b6f480[0].values[0]);
        auto profile = reinterpret_cast<std::uintptr_t>(pit_lane_profile_storage_00b6f560);
        for (std::uint32_t lane = 0; lane != 2; ++lane) {
            format_006c4f81(reinterpret_cast<char*>(section), pit_lane_format_00748ee8, lane);
            auto destination = record;
            auto parameter = reinterpret_cast<std::uintptr_t>(pit_lane_parameters_00748d80);
            for (std::uint32_t remaining = 15; remaining != 0; --remaining) {
                const auto description = reinterpret_cast<const PitProfileWord*>(parameter + 0xc)->value;
                const auto key = reinterpret_cast<const PitProfileWord*>(parameter + 8)->value;
                const auto bits = reinterpret_cast<const PitProfileWord*>(parameter + 0x10)->value;
                reinterpret_cast<PitProfileWord*>(destination)->value = bits;
                reinterpret_cast<SeriesProfileValue*>(profile)->initialize_005cfcc6(
                    0x45, reinterpret_cast<const char*>(section), reinterpret_cast<const char*>(key),
                    reinterpret_cast<const char*>(description), 2, 2);
                // Promotion preserves the native x87 load before destination publication.
                const volatile double value = *reinterpret_cast<const volatile float*>(destination);
                reinterpret_cast<PitProfileWord*>(profile + 0x22)->value = destination;
                reinterpret_cast<PitProfileFloat*>(profile + 0x26)->value = static_cast<float>(value);
                reinterpret_cast<PitProfileFloat*>(profile + 0x2a)->value = static_cast<float>(value);
                parameter += sizeof(CoefficientRecord);
                destination += sizeof(float);
                profile += sizeof(PhysicsFloatProfile);
            }
            record += sizeof(PitLaneRecord);
            section += sizeof(pit_lane_sections_00b6f508[0]);
        }
        *initialized = 1;
    }
    load_profile_005cfd26(0x45, pit_lane_filename_00748ef4);
}

// NR2003.exe 0x004FFF10 through 0x004FFF2B.
void __cdecl destroy_pit_lane_profiles_004fff10() {
    for (unsigned index = 30; index != 0; --index) {
        pit_profile(index - 1)->base.destroy_005cfcd2();
    }
}

}
