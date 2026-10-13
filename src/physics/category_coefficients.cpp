#include "profile_dependencies.h"

namespace nr::physics {

static void copy_category_default(float* output, const float* input) {
    __asm {
        mov eax, input
        mov edx, output
        fld dword ptr [eax]
        fstp dword ptr [edx]
    }
}

// NR2003.exe 0x00529B90 through 0x00529C6F.
void __cdecl load_category_coefficients_00529b90() {
    for (unsigned section = 0; section < 5; ++section) {
        PhysicsFloatProfile profiles[2];
        for (unsigned parameter = 0; parameter < 2; ++parameter) {
            auto& record = coefficient_records_0074aa70[category_coefficient_indices_0074bc14[parameter]];
            float* output = &category_coefficients_00bd79e0[section][parameter];
            copy_category_default(output, &record.value);
            profiles[parameter].initialize_00402980(0x48, category_sections_0071e840[section],
                                                   record.key, record.description, output, 2, 2);
        }
        nr2003::core::load_profile_005cfd26(0x48, "papy_ai.ini");
        profiles[0].base.uninitialize_005cfcc0();
        profiles[1].base.uninitialize_005cfcc0();
        profiles[1].base.destroy_005cfcd2();
        profiles[0].base.destroy_005cfcd2();
    }
}

}
