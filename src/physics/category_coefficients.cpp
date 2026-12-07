#include "../platform/msvc_alias.h"
#include "profile_dependencies.h"
#include "core/season_profile_fields.h"

#pragma STDC FENV_ACCESS ON

namespace nr::physics {
namespace {
using nr2003::core::SeriesProfileValue;

#pragma pack(push, 1)
struct StackProfile {
    SeriesProfileValue base;
    float* volatile destination;
    volatile float default_value;
    volatile float current_value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(StackProfile) == sizeof(PhysicsFloatProfile)), "");

__forceinline long double read_coefficient(const volatile float& cell) {
    return static_cast<long double>(cell);
}
}

// Main 00529B90. Each category publishes two profiles for one file load.
void __cdecl load_category_coefficients_00529b90() {
    constexpr std::int32_t file_id = 0x48;
    constexpr std::int32_t save_when_set = 2;
    StackProfile profiles[2];
    for (std::size_t section = 0; section != 5; ++section) {
        for (auto& profile : profiles)
            nr2003::core::initialize_profile_fields(profile.base, float_profile_table_006ed6e8);

        for (std::size_t i = 0; i != 2; ++i) {
            auto& profile = profiles[i];
            const auto index = static_cast<volatile std::int32_t&>(category_coefficient_indices_0074bc14[i]);
            const auto& record = static_cast<const volatile CoefficientRecord&>(coefficient_records_0074aa70[index]);
            const auto* description = record.description;
            const auto* key = record.key;
            const long double value = read_coefficient(record.value);
            const auto* name = static_cast<const char* volatile&>(category_sections_0071e840[section]);
            auto& output = static_cast<volatile float&>(category_coefficients_00bd79e0[section][i]);
            output = static_cast<float>(value);
            profile.base.initialize_005cfcc6(file_id, name, key, description, save_when_set, save_when_set);

            const long double effective = read_coefficient(output);
            profile.destination = const_cast<float*>(&output);
            profile.default_value = static_cast<float>(effective);
            profile.current_value = static_cast<float>(effective);
        }
        nr2003::core::load_profile_005cfd26(file_id, category_profile_filename_0074bcc8);
        for (auto& profile : profiles) profile.base.uninitialize_005cfcc0();
        for (auto i = 2u; i != 0; --i) profiles[i - 1].base.destroy_005cfcd2();
    }
}
}
