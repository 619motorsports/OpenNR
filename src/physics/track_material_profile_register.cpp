#include "track_material_profile_lifetime.h"
#include "core/crt_startup.h"

namespace nr::physics {

// Main 0050F830..0050F83B, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_wear_profile_0050f830() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_wear_profile_0050f840);
}

// Main 0050F890..0050F89B, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_loss_profile_0050f890() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_loss_profile_0050f8a0);
}

// Main 0050F8F0..0050F8FB, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_exponent_profile_0050f8f0() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_exponent_profile_0050f900);
}

// Main 0050F950..0050F95B, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_heat_profile_0050f950() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_heat_profile_0050f960);
}

// Main 0050F9B0..0050F9BB, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_materials_profile_0050f9b0() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_materials_profile_0050f9c0);
}

// Main 0050FA20..0050FA2B, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_wear_override_profile_0050fa20() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_wear_override_profile_0050fa30);
}

// Main 0050FA80..0050FA8B, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_loss_override_profile_0050fa80() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_loss_override_profile_0050fa90);
}

// Main 0050FAE0..0050FAEB, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_exponent_override_profile_0050fae0() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_exponent_override_profile_0050faf0);
}

// Main 0050FB40..0050FB4B, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_heat_override_profile_0050fb40() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_heat_override_profile_0050fb50);
}

// Main 0050FBA0..0050FBAB, 12 bytes. Register the genuine destruction worker.
__declspec(noinline) void __cdecl register_track_material_overrides_profile_0050fba0() {
    (void)nr2003::core::register_exit_006c4f40(&destroy_track_material_overrides_profile_0050fbb0);
}

}
