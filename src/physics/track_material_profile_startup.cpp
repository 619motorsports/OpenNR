#include "track_material_profile_lifetime.h"
#include "core/crt_startup.h"

namespace nr::physics {

// Main 0050F7F0..0050F7F9, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_wear_profile_0050f7f0() {
    initialize_track_wear_profile_0050f800();
    register_track_wear_profile_0050f830();
}

// Main 0050F850..0050F859, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_loss_profile_0050f850() {
    initialize_track_loss_profile_0050f860();
    register_track_loss_profile_0050f890();
}

// Main 0050F8B0..0050F8B9, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_exponent_profile_0050f8b0() {
    initialize_track_exponent_profile_0050f8c0();
    register_track_exponent_profile_0050f8f0();
}

// Main 0050F910..0050F919, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_heat_profile_0050f910() {
    initialize_track_heat_profile_0050f920();
    register_track_heat_profile_0050f950();
}

// Main 0050F970..0050F979, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_materials_profile_0050f970() {
    initialize_track_material_profiles_0050f980();
    register_track_materials_profile_0050f9b0();
}

// Main 0050F9E0..0050F9E9, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_wear_override_profile_0050f9e0() {
    initialize_track_wear_override_profile_0050f9f0();
    register_track_wear_override_profile_0050fa20();
}

// Main 0050FA40..0050FA49, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_loss_override_profile_0050fa40() {
    initialize_track_loss_override_profile_0050fa50();
    register_track_loss_override_profile_0050fa80();
}

// Main 0050FAA0..0050FAA9, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_exponent_override_profile_0050faa0() {
    initialize_track_exponent_override_profile_0050fab0();
    register_track_exponent_override_profile_0050fae0();
}

// Main 0050FB00..0050FB09, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_heat_override_profile_0050fb00() {
    initialize_track_heat_override_profile_0050fb10();
    register_track_heat_override_profile_0050fb40();
}

// Main 0050FB60..0050FB69, 10 bytes. Initialize before exit registration.
__declspec(noinline) void __cdecl startup_track_material_overrides_profile_0050fb60() {
    initialize_track_material_override_profiles_0050fb70();
    register_track_material_overrides_profile_0050fba0();
}

}
