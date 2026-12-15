#include "../platform/ptr32.h"
#include "vehicle_state_startup.h"
#include "background_configuration_file.h"
#include "../physics/model_initialize.h"
#include "../physics/model_damage_totals.h"
#include "../physics/pit_lane_query.h"
#include "../physics/track_model_resources.h"
#include "../physics/model_wear.h"
#include "../physics/damage_condition_input.h"
#include "../network/session_protected_double.h"
#include "game_server_track_updates.h"
#include <cstring>
#include <intrin.h>

namespace nr2003::core {
char vehicle_state_name_0071e8c0[] = "InGarageSlow";
char vehicle_state_name_0071e8d0[] = "InGarageFast";
char vehicle_state_name_0071e8e0[] = "InPitStallWaitingSlow";
char vehicle_state_name_0071e8f8[] = "InPitStallWaitingFast";
char vehicle_state_name_0071e910[] = "InPitStallSlow";
char vehicle_state_name_0071e920[] = "InPitStallFast";
char vehicle_state_name_0071e930[] = "LeavingPitsSlow";
char vehicle_state_name_0071e940[] = "LeavingPitsCaution";
char vehicle_state_name_0071e954[] = "LeavingPitsFast";
char vehicle_state_name_0071e964[] = "EnteringPitsSlow";
char vehicle_state_name_0071e978[] = "EnteringPitsCaution";
char vehicle_state_name_0071e98c[] = "EnteringPitsFast";
char vehicle_state_name_0071e9a0[] = "PitInLapSlow";
char vehicle_state_name_0071e9b0[] = "PitInLapCaution";
char vehicle_state_name_0071e9c0[] = "PitInLapFast";
char vehicle_state_name_0071e9d0[] = "WarmingUp";
char vehicle_state_name_0071e9dc[] = "Practicing";
char vehicle_state_name_0071e9e8[] = "Qualifying";
char vehicle_state_name_0071e9f4[] = "BeingTowed";
char vehicle_state_name_0071ea00[] = "CallingTow";
char vehicle_state_name_0071ea0c[] = "LimpingToPits";
char vehicle_state_name_0071ea1c[] = "LimpingToPitsCaution";
char vehicle_state_name_0071ea34[] = "RecoveringSlow";
char vehicle_state_name_0071ea44[] = "RecoveringFast";
char vehicle_state_name_0071ea54[] = "PaceCarParked";
char vehicle_state_name_0071ea64[] = "PaceCarWaitingForLeader";
char vehicle_state_name_0071ea7c[] = "PaceCarLeavingPits";
char vehicle_state_name_0071ea90[] = "PaceCarCaution";
char vehicle_state_name_0071eaa0[] = "PaceCarPitInLap";
char vehicle_state_name_0071eab0[] = "PaceCarEnteringPits";
char vehicle_state_name_0071eac4[] = "PaceCarOnGrid";
char vehicle_state_name_0071ead4[] = "PaceCarLeavingGrid";
char vehicle_state_name_0071eae8[] = "OnGridEngOff";
char vehicle_state_name_0071eaf8[] = "OnGridEngOn";
char vehicle_state_name_0071eb04[] = "LeavingGrid";
char vehicle_state_name_0071eb10[] = "GatheringForStart";
char vehicle_state_name_0071eb24[] = "BunchedForStart";
char vehicle_state_name_0071eb34[] = "Starting";
char vehicle_state_name_0071eb40[] = "Caution";
char vehicle_state_name_0071eb48[] = "Cruising";
char vehicle_state_name_0071eb54[] = "Defending";
char vehicle_state_name_0071eb60[] = "Attacking";

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

// Main 00402F50, InGarageSlow.
__declspec(noinline) void __cdecl initialize_vehicle_state_00402f50() {
    vehicle_state_00760ea0.name = vehicle_state_name_0071e8c0;
    vehicle_state_00760ea0.identifier = 4;
    vehicle_state_00760ea0.methods = vehicle_state_methods_006e9870;
}
__declspec(noinline) void __cdecl start_vehicle_state_00402f40() {
    initialize_vehicle_state_00402f50();
}

// Main 00402F80, InGarageFast.
__declspec(noinline) void __cdecl initialize_vehicle_state_00402f80() {
    vehicle_state_00760e7c.name = vehicle_state_name_0071e8d0;
    vehicle_state_00760e7c.identifier = 5;
    vehicle_state_00760e7c.methods = vehicle_state_methods_006e98b8;
}
__declspec(noinline) void __cdecl start_vehicle_state_00402f70() {
    initialize_vehicle_state_00402f80();
}

// Main 00402FB0, InPitStallWaitingSlow.
__declspec(noinline) void __cdecl initialize_vehicle_state_00402fb0() {
    vehicle_state_00760f60.name = vehicle_state_name_0071e8e0;
    vehicle_state_00760f60.identifier = 6;
    vehicle_state_00760f60.methods = vehicle_state_methods_006e9900;
}
__declspec(noinline) void __cdecl start_vehicle_state_00402fa0() {
    initialize_vehicle_state_00402fb0();
}

// Main 00402FE0, InPitStallWaitingFast.
__declspec(noinline) void __cdecl initialize_vehicle_state_00402fe0() {
    vehicle_state_00760f08.name = vehicle_state_name_0071e8f8;
    vehicle_state_00760f08.identifier = 7;
    vehicle_state_00760f08.methods = vehicle_state_methods_006e9948;
}
__declspec(noinline) void __cdecl start_vehicle_state_00402fd0() {
    initialize_vehicle_state_00402fe0();
}

// Main 00403010, InPitStallSlow.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403010() {
    vehicle_state_00760ed8.name = vehicle_state_name_0071e910;
    vehicle_state_00760ed8.identifier = 8;
    vehicle_state_00760ed8.methods = vehicle_state_methods_006e9990;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403000() {
    initialize_vehicle_state_00403010();
}

// Main 00403040, InPitStallFast.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403040() {
    vehicle_state_00760ebc.name = vehicle_state_name_0071e920;
    vehicle_state_00760ebc.identifier = 9;
    vehicle_state_00760ebc.methods = vehicle_state_methods_006e99d8;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403030() {
    initialize_vehicle_state_00403040();
}

// Main 00403070, LeavingPitsSlow.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403070() {
    vehicle_state_00760efc.name = vehicle_state_name_0071e930;
    vehicle_state_00760efc.identifier = 10;
    vehicle_state_00760efc.methods = vehicle_state_methods_006e9a20;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403060() {
    initialize_vehicle_state_00403070();
}

// Main 004030A0, LeavingPitsCaution.
__declspec(noinline) void __cdecl initialize_vehicle_state_004030a0() {
    vehicle_state_00760d84.name = vehicle_state_name_0071e940;
    vehicle_state_00760d84.identifier = 11;
    vehicle_state_00760d84.methods = vehicle_state_methods_006e9a68;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403090() {
    initialize_vehicle_state_004030a0();
}

// Main 004030D0, LeavingPitsFast.
__declspec(noinline) void __cdecl initialize_vehicle_state_004030d0() {
    vehicle_state_00760f6c.name = vehicle_state_name_0071e954;
    vehicle_state_00760f6c.identifier = 12;
    vehicle_state_00760f6c.methods = vehicle_state_methods_006e9ab0;
}
__declspec(noinline) void __cdecl start_vehicle_state_004030c0() {
    initialize_vehicle_state_004030d0();
}

// Main 00403100, EnteringPitsSlow.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403100() {
    vehicle_state_00760f84.name = vehicle_state_name_0071e964;
    vehicle_state_00760f84.identifier = 13;
    vehicle_state_00760f84.methods = vehicle_state_methods_006e9af8;
}
__declspec(noinline) void __cdecl start_vehicle_state_004030f0() {
    initialize_vehicle_state_00403100();
}

// Main 00403130, EnteringPitsCaution.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403130() {
    vehicle_state_00760f54.name = vehicle_state_name_0071e978;
    vehicle_state_00760f54.identifier = 14;
    vehicle_state_00760f54.methods = vehicle_state_methods_006e9b40;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403120() {
    initialize_vehicle_state_00403130();
}

// Main 00403160, EnteringPitsFast.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403160() {
    vehicle_state_00760f90.name = vehicle_state_name_0071e98c;
    vehicle_state_00760f90.identifier = 15;
    vehicle_state_00760f90.methods = vehicle_state_methods_006e9b88;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403150() {
    initialize_vehicle_state_00403160();
}

// Main 00403190, PitInLapSlow.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403190() {
    vehicle_state_00760f48.name = vehicle_state_name_0071e9a0;
    vehicle_state_00760f48.identifier = 16;
    vehicle_state_00760f48.methods = vehicle_state_methods_006e9bd0;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403180() {
    initialize_vehicle_state_00403190();
}

// Main 004031C0, PitInLapCaution.
__declspec(noinline) void __cdecl initialize_vehicle_state_004031c0() {
    vehicle_state_00760d94.name = vehicle_state_name_0071e9b0;
    vehicle_state_00760d94.identifier = 17;
    vehicle_state_00760d94.methods = vehicle_state_methods_006e9c18;
}
__declspec(noinline) void __cdecl start_vehicle_state_004031b0() {
    initialize_vehicle_state_004031c0();
}

// Main 004031F0, PitInLapFast.
__declspec(noinline) void __cdecl initialize_vehicle_state_004031f0() {
    vehicle_state_00760f78.name = vehicle_state_name_0071e9c0;
    vehicle_state_00760f78.identifier = 18;
    vehicle_state_00760f78.methods = vehicle_state_methods_006e9c60;
}
__declspec(noinline) void __cdecl start_vehicle_state_004031e0() {
    initialize_vehicle_state_004031f0();
}

// Main 00403220, WarmingUp.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403220() {
    vehicle_state_00760dfc.name = vehicle_state_name_0071e9d0;
    vehicle_state_00760dfc.identifier = 19;
    vehicle_state_00760dfc.methods = vehicle_state_methods_006e9ca8;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403210() {
    initialize_vehicle_state_00403220();
}

// Main 00403250, Practicing.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403250() {
    vehicle_state_00760d2c.name = vehicle_state_name_0071e9dc;
    vehicle_state_00760d2c.identifier = 20;
    vehicle_state_00760d2c.methods = vehicle_state_methods_006e9cf0;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403240() {
    initialize_vehicle_state_00403250();
}

// Main 00403280, Qualifying.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403280() {
    vehicle_state_00760e08.name = vehicle_state_name_0071e9e8;
    vehicle_state_00760e08.identifier = 21;
    vehicle_state_00760e08.methods = vehicle_state_methods_006e9d38;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403270() {
    initialize_vehicle_state_00403280();
}

// Main 004032B0, BeingTowed.
__declspec(noinline) void __cdecl initialize_vehicle_state_004032b0() {
    vehicle_state_00760df0.name = vehicle_state_name_0071e9f4;
    vehicle_state_00760df0.identifier = 22;
    vehicle_state_00760df0.methods = vehicle_state_methods_006e9d80;
}
__declspec(noinline) void __cdecl start_vehicle_state_004032a0() {
    initialize_vehicle_state_004032b0();
}

// Main 004032E0, CallingTow.
__declspec(noinline) void __cdecl initialize_vehicle_state_004032e0() {
    vehicle_state_00760f3c.name = vehicle_state_name_0071ea00;
    vehicle_state_00760f3c.identifier = 23;
    vehicle_state_00760f3c.methods = vehicle_state_methods_006e9dc8;
}
__declspec(noinline) void __cdecl start_vehicle_state_004032d0() {
    initialize_vehicle_state_004032e0();
}

// Main 00403310, LimpingToPits.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403310() {
    vehicle_state_00760de4.name = vehicle_state_name_0071ea0c;
    vehicle_state_00760de4.identifier = 24;
    vehicle_state_00760de4.methods = vehicle_state_methods_006e9e10;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403300() {
    initialize_vehicle_state_00403310();
}

// Main 00403340, LimpingToPitsCaution.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403340() {
    vehicle_state_00760d78.name = vehicle_state_name_0071ea1c;
    vehicle_state_00760d78.identifier = 25;
    vehicle_state_00760d78.methods = vehicle_state_methods_006e9e58;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403330() {
    initialize_vehicle_state_00403340();
}

// Main 00403370, RecoveringSlow.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403370() {
    vehicle_state_00760e94.name = vehicle_state_name_0071ea34;
    vehicle_state_00760e94.identifier = 26;
    vehicle_state_00760e94.methods = vehicle_state_methods_006e9ea0;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403360() {
    initialize_vehicle_state_00403370();
}

// Main 004033A0, RecoveringFast.
__declspec(noinline) void __cdecl initialize_vehicle_state_004033a0() {
    vehicle_state_00760ecc.name = vehicle_state_name_0071ea44;
    vehicle_state_00760ecc.identifier = 27;
    vehicle_state_00760ecc.methods = vehicle_state_methods_006e9ee8;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403390() {
    initialize_vehicle_state_004033a0();
}

// Main 004033D0, PaceCarParked.
__declspec(noinline) void __cdecl initialize_vehicle_state_004033d0() {
    vehicle_state_00760e30.name = vehicle_state_name_0071ea54;
    vehicle_state_00760e30.identifier = 28;
    vehicle_state_00760e30.methods = vehicle_state_methods_006e9f30;
}
__declspec(noinline) void __cdecl start_vehicle_state_004033c0() {
    initialize_vehicle_state_004033d0();
}

// Main 00403400, PaceCarWaitingForLeader.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403400() {
    vehicle_state_00760da0.name = vehicle_state_name_0071ea64;
    vehicle_state_00760da0.identifier = 29;
    vehicle_state_00760da0.methods = vehicle_state_methods_006e9f78;
}
__declspec(noinline) void __cdecl start_vehicle_state_004033f0() {
    initialize_vehicle_state_00403400();
}

// Main 00403430, PaceCarLeavingPits.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403430() {
    vehicle_state_00760f14.name = vehicle_state_name_0071ea7c;
    vehicle_state_00760f14.identifier = 30;
    vehicle_state_00760f14.methods = vehicle_state_methods_006e9fc0;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403420() {
    initialize_vehicle_state_00403430();
}

// Main 00403460, PaceCarCaution.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403460() {
    vehicle_state_00760d48.name = vehicle_state_name_0071ea90;
    vehicle_state_00760d48.identifier = 31;
    vehicle_state_00760d48.methods = vehicle_state_methods_006ea008;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403450() {
    initialize_vehicle_state_00403460();
}

// Main 00403490, PaceCarPitInLap.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403490() {
    vehicle_state_00760e5c.name = vehicle_state_name_0071eaa0;
    vehicle_state_00760e5c.identifier = 32;
    vehicle_state_00760e5c.methods = vehicle_state_methods_006ea050;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403480() {
    initialize_vehicle_state_00403490();
}

// Main 004034C0, PaceCarEnteringPits.
__declspec(noinline) void __cdecl initialize_vehicle_state_004034c0() {
    vehicle_state_00760e3c.name = vehicle_state_name_0071eab0;
    vehicle_state_00760e3c.identifier = 33;
    vehicle_state_00760e3c.methods = vehicle_state_methods_006ea098;
}
__declspec(noinline) void __cdecl start_vehicle_state_004034b0() {
    initialize_vehicle_state_004034c0();
}

// Main 004034F0, PaceCarOnGrid.
__declspec(noinline) void __cdecl initialize_vehicle_state_004034f0() {
    vehicle_state_00760dcc.name = vehicle_state_name_0071eac4;
    vehicle_state_00760dcc.identifier = 34;
    vehicle_state_00760dcc.methods = vehicle_state_methods_006ea0e0;
}
__declspec(noinline) void __cdecl start_vehicle_state_004034e0() {
    initialize_vehicle_state_004034f0();
}

// Main 00403520, PaceCarLeavingGrid.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403520() {
    vehicle_state_00760dd8.name = vehicle_state_name_0071ead4;
    vehicle_state_00760dd8.identifier = 35;
    vehicle_state_00760dd8.methods = vehicle_state_methods_006ea128;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403510() {
    initialize_vehicle_state_00403520();
}

// Main 00403550, OnGridEngOff.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403550() {
    vehicle_state_00760e24.name = vehicle_state_name_0071eae8;
    vehicle_state_00760e24.identifier = 36;
    vehicle_state_00760e24.methods = vehicle_state_methods_006ea170;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403540() {
    initialize_vehicle_state_00403550();
}

// Main 00403580, OnGridEngOn.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403580() {
    vehicle_state_00760d6c.name = vehicle_state_name_0071eaf8;
    vehicle_state_00760d6c.identifier = 37;
    vehicle_state_00760d6c.methods = vehicle_state_methods_006ea1b8;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403570() {
    initialize_vehicle_state_00403580();
}

// Main 004035B0, LeavingGrid.
__declspec(noinline) void __cdecl initialize_vehicle_state_004035b0() {
    vehicle_state_00760e88.name = vehicle_state_name_0071eb04;
    vehicle_state_00760e88.identifier = 38;
    vehicle_state_00760e88.methods = vehicle_state_methods_006ea200;
}
__declspec(noinline) void __cdecl start_vehicle_state_004035a0() {
    initialize_vehicle_state_004035b0();
}

// Main 004035E0, GatheringForStart.
__declspec(noinline) void __cdecl initialize_vehicle_state_004035e0() {
    vehicle_state_00760e70.name = vehicle_state_name_0071eb10;
    vehicle_state_00760e70.identifier = 39;
    vehicle_state_00760e70.methods = vehicle_state_methods_006ea248;
}
__declspec(noinline) void __cdecl start_vehicle_state_004035d0() {
    initialize_vehicle_state_004035e0();
}

// Main 00403610, BunchedForStart.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403610() {
    vehicle_state_00760d38.name = vehicle_state_name_0071eb24;
    vehicle_state_00760d38.identifier = 40;
    vehicle_state_00760d38.methods = vehicle_state_methods_006ea290;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403600() {
    initialize_vehicle_state_00403610();
}

// Main 00403640, Starting.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403640() {
    vehicle_state_00760e18.name = vehicle_state_name_0071eb34;
    vehicle_state_00760e18.identifier = 41;
    vehicle_state_00760e18.methods = vehicle_state_methods_006ea2d8;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403630() {
    initialize_vehicle_state_00403640();
}

// Main 00403670, Caution.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403670() {
    vehicle_state_00760f9c.name = vehicle_state_name_0071eb40;
    vehicle_state_00760f9c.identifier = 42;
    vehicle_state_00760f9c.methods = vehicle_state_methods_006ea320;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403660() {
    initialize_vehicle_state_00403670();
}

// Main 004036A0, Cruising.
__declspec(noinline) void __cdecl initialize_vehicle_state_004036a0() {
    vehicle_state_00760e50.name = vehicle_state_name_0071eb48;
    vehicle_state_00760e50.identifier = 43;
    vehicle_state_00760e50.methods = vehicle_state_methods_006ea368;
}
__declspec(noinline) void __cdecl start_vehicle_state_00403690() {
    initialize_vehicle_state_004036a0();
}

// Main 004036D0, Defending.
__declspec(noinline) void __cdecl initialize_vehicle_state_004036d0() {
    vehicle_state_00760ee4.name = vehicle_state_name_0071eb54;
    vehicle_state_00760ee4.identifier = 44;
    vehicle_state_00760ee4.methods = vehicle_state_methods_006ea3b0;
}
__declspec(noinline) void __cdecl start_vehicle_state_004036c0() {
    initialize_vehicle_state_004036d0();
}

// Main 00403700, Attacking.
__declspec(noinline) void __cdecl initialize_vehicle_state_00403700() {
    vehicle_state_00760eb0.name = vehicle_state_name_0071eb60;
    vehicle_state_00760eb0.identifier = 45;
    vehicle_state_00760eb0.methods = vehicle_state_methods_006ea3f8;
}
__declspec(noinline) void __cdecl start_vehicle_state_004036f0() {
    initialize_vehicle_state_00403700();
}


// Main 005F5F90, 15 bytes. Return the complete input address.
__declspec(noinline) std::uint32_t __cdecl clear_model_aux_value_005f5f90(void* object) {
    const auto address = nr::platform::ptr_to_u32(object);
    *reinterpret_cast<volatile std::uint32_t*>(address + 0x1a0u) = 0;
    return address;
}

// Main 00521EE0, 166 bytes. The first setter can change the next model or index.
__declspec(noinline) std::uint32_t __thiscall VehicleAuxiliaryControl::set_enabled_00521ee0(std::uint8_t) {
    using Word = std::uint32_t;
    const auto self = nr::platform::ptr_to_u32(this);
    Word model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
    if (!model) return model;
    const auto enabled = *(static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4);
    Word index = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
    const auto setter = enabled ? nr::physics::set_model_aux_value_005f5f80 : clear_model_aux_value_005f5f90;
    setter(reinterpret_cast<void*>(nr::platform::ptr_to_u32(background_configuration_view_00c08874) + index * 812u));
    model = *reinterpret_cast<const volatile Word*>(self + 0x89u);
    index = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
    return setter(reinterpret_cast<void*>(nr::platform::ptr_to_u32(nr::physics::model_aux_records_00b32e20) + 0xccu + index * 812u));
}


// Main 00521EA0, 52 bytes. Read each mode again after its preceding operation.
__declspec(noinline) std::uint32_t __thiscall VehicleAuxiliaryControl::stop_00521ea0() {
    const auto self = nr::platform::ptr_to_u32(this);
    if (*reinterpret_cast<const volatile std::uint32_t*>(self + 0x93u) == 1)
        finish_mode_00522320();
    if (*reinterpret_cast<const volatile std::uint32_t*>(self + 0x8fu) != 0)
        reset_mode_00521fe0();
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x8eu) = 0;
    return set_enabled_00521ee0(1);
}

// Main 004037A0, 50 bytes. Capture the vehicle before either model operation.
__declspec(noinline) std::uint32_t __thiscall VehicleStateCallbacks::advance_garage_slow_004037a0(void*) {
    using Word = std::uint32_t;
    const Word car = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    reinterpret_cast<VehicleAuxiliaryControl*>(car + 0x61fu)->start_auxiliary_00521bc0();
    reinterpret_cast<VehicleGarageModel*>(car)->refresh_0052f7d0();
    Word count = *reinterpret_cast<const volatile Word*>(car + 0x21ecu);
    *reinterpret_cast<volatile Word*>(car + 0x1a7eu) = 0;
    count += 1u;
    *reinterpret_cast<volatile Word*>(car + 0x21ecu) = count;
    return count;
}

// Main 004037E0, 17 bytes. Retain the complete vehicle word in EAX.
__declspec(noinline) std::uint32_t __thiscall VehicleStateCallbacks::finish_garage_slow_004037e0(void* vehicle) {
    const auto car = nr::platform::ptr_to_u32(vehicle);
    *reinterpret_cast<volatile std::uint32_t*>(car + 0x1b2eu) = 0;
    return car;
}

// Main 00403800, 100 bytes. Capture the controller table before changing the vehicle.
__declspec(noinline) std::uint32_t __thiscall VehicleStateCallbacks::begin_garage_fast_00403800(void*) {
    using Word = std::uint32_t;
    const Word car = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word stop = nr::platform::ptr_to_u32(vehicle_control_stop_00bd78f8);
    const Word table = *reinterpret_cast<const volatile Word*>(stop);
    const Word flags = *reinterpret_cast<const volatile Word*>(car + 0x139fu);
    *reinterpret_cast<volatile Word*>(car + 0x16bau) = 0;
    *reinterpret_cast<volatile Word*>(car + 0x139fu) = flags & ~0x200u;
    *reinterpret_cast<volatile Word*>(car + 0x1b91u) = stop;
    *reinterpret_cast<volatile Word*>(car + 0x13b7u) = stop;
    *reinterpret_cast<volatile Word*>(car + 0x13b3u) = stop;
    const Word entry = *reinterpret_cast<const volatile Word*>(table);
    using Begin = void (__thiscall*)(void*, void*);
    reinterpret_cast<Begin>(entry)(reinterpret_cast<void*>(stop), reinterpret_cast<void*>(car));
    *reinterpret_cast<volatile Word*>(car + 0x1b0au) = 1;
    const Word result = reinterpret_cast<VehicleAuxiliaryControl*>(car + 0x61fu)->stop_00521ea0();
    *reinterpret_cast<volatile std::uint8_t*>(car + 0x1b37u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(car + 0x1b32u) = 0;
    return result;
}

// Main 00403870, 50 bytes. The model operation can change the live counter.
__declspec(noinline) std::uint32_t __thiscall VehicleStateCallbacks::advance_garage_fast_00403870(void*) {
    using Word = std::uint32_t;
    const Word car = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    reinterpret_cast<VehicleAuxiliaryControl*>(car + 0x61fu)->start_auxiliary_00521bc0();
    reinterpret_cast<VehicleGarageModel*>(car)->refresh_0052f7d0();
    Word count = *reinterpret_cast<const volatile Word*>(car + 0x21ecu);
    *reinterpret_cast<volatile Word*>(car + 0x1a7eu) = 0;
    count += 1u;
    *reinterpret_cast<volatile Word*>(car + 0x21ecu) = count;
    return count;
}

// Main 004038B0, 17 bytes. Return the complete vehicle address.
__declspec(noinline) std::uint32_t __thiscall VehicleStateCallbacks::finish_garage_fast_004038b0(void* vehicle) {
    const auto car = nr::platform::ptr_to_u32(vehicle);
    *reinterpret_cast<volatile std::uint32_t*>(car + 0x1b2eu) = 0;
    return car;
}

// Main 0040ECE0, six bytes. The complete native getter returns 39.
__declspec(noinline) std::int32_t __cdecl auxiliary_flag_count_0040ece0() {
    return 39;
}

// Main 00540880, one byte. The genuine function is a single RET.
__declspec(noinline) void __thiscall VehicleAuxiliaryBackground::noop_00540880() {}

// Main 00441750, 23 bytes. Only the four indexed bytes belong to this view.
__declspec(noinline) std::uint8_t __cdecl auxiliary_first_flag_00441750(std::int32_t index) {
    if (index < 0 || index >= 4) return 0;
    return *static_cast<const volatile std::uint8_t*>(&auxiliary_first_flags_0072c818[index]);
}

// Main 00441770, 23 bytes.
__declspec(noinline) std::uint8_t __cdecl auxiliary_second_flag_00441770(std::int32_t index) {
    if (index < 0 || index >= 4) return 0;
    return *static_cast<const volatile std::uint8_t*>(&auxiliary_second_flags_0072c81c[index]);
}

// Main 0040EDC0, 37 bytes. Both original results are tested through AL.
__declspec(noinline) std::uint32_t __cdecl auxiliary_all_flags_0040edc0() {
    if (auxiliary_first_flag_00441750(0) == 0) return 0;
    return auxiliary_second_flag_00441770(0) != 0 ? 1u : 0u;
}

// Main 0040EE50, 44 bytes. The ninth group depends on the live session mode.
__declspec(noinline) std::uint8_t __thiscall VehicleAuxiliaryControl::group_enabled_0040ee50(std::uint32_t index) {
    if (index != 9) return 1;
#ifndef _WIN32
    const auto alternate = *(reinterpret_cast<const volatile std::uint8_t*>(this) + 0x8du);
#else
    const auto self = nr::platform::ptr_to_u32(this);
    const auto alternate = *reinterpret_cast<const volatile std::uint8_t*>(self + 0x8du);
#endif
    const auto mode = alternate ? network::selected_session_kind_00567280() : nr::physics::race_mode_005099b0();
    return mode == 7;
}

// Main 00535440, 26 bytes. Only AL is defined on every native path.
__declspec(noinline) std::uint8_t __cdecl auxiliary_model_kind_five_00535440(void* model) {
    using Word = std::uint32_t;
#ifndef _WIN32
    const auto* state = *reinterpret_cast<const std::uint8_t* const volatile*>(
        static_cast<const std::uint8_t*>(model) + 0x5aeu);
    return state && *reinterpret_cast<const volatile Word*>(state + 0x50u) == 5;
#else
    const Word state = *reinterpret_cast<const volatile Word*>(nr::platform::ptr_to_u32(model) + 0x5aeu);
    return state && *reinterpret_cast<const volatile Word*>(state + 0x50u) == 5;
#endif
}

// Main 00557D80, 20 bytes. The native result is an extended load of one FLOAT.
__declspec(noinline) float __thiscall VehicleAuxiliaryParameters::minimum_00557d80(std::uint32_t index_arg) {
    using Word = std::uint32_t;
#ifndef _WIN32
    Word token = 0;
    std::memcpy(&token, auxiliary_parameter_entries_00c05150 + 2u + 6u * index_arg, sizeof(token));
    const auto* descriptor = nr::platform::u32_to_ptr<const std::uint8_t>(token);
    float value = 0.0f;
    std::memcpy(&value, descriptor + 2u, sizeof(value));
    return value;
#else
    (void)index_arg;
    const Word index = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word descriptor = *reinterpret_cast<const volatile Word*>(
        nr::platform::ptr_to_u32(auxiliary_parameter_entries_00c05150) + 2u + 6u * index);
    return *reinterpret_cast<const volatile float*>(descriptor + 2u);
#endif
}

// Main 00557DC0, 20 bytes.
__declspec(noinline) float __thiscall VehicleAuxiliaryParameters::maximum_00557dc0(std::uint32_t index_arg) {
    using Word = std::uint32_t;
#ifndef _WIN32
    Word token = 0;
    std::memcpy(&token, auxiliary_parameter_entries_00c05150 + 2u + 6u * index_arg, sizeof(token));
    const auto* descriptor = nr::platform::u32_to_ptr<const std::uint8_t>(token);
    float value = 0.0f;
    std::memcpy(&value, descriptor + 6u, sizeof(value));
    return value;
#else
    (void)index_arg;
    const Word index = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word descriptor = *reinterpret_cast<const volatile Word*>(
        nr::platform::ptr_to_u32(auxiliary_parameter_entries_00c05150) + 2u + 6u * index);
    return *reinterpret_cast<const volatile float*>(descriptor + 6u);
#endif
}

// Main 00557DA0, 20 bytes.
__declspec(noinline) std::int32_t __thiscall VehicleAuxiliaryParameters::minimum_word_00557da0(std::uint32_t index_arg) {
    using Word = std::uint32_t;
#ifndef _WIN32
    Word token = 0;
    std::memcpy(&token, auxiliary_parameter_entries_00c05150 + 2u + 6u * index_arg, sizeof(token));
    const auto* descriptor = nr::platform::u32_to_ptr<const std::uint8_t>(token);
    std::int32_t value = 0;
    std::memcpy(&value, descriptor + 2u, sizeof(value));
    return value;
#else
    (void)index_arg;
    const Word index = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word descriptor = *reinterpret_cast<const volatile Word*>(
        nr::platform::ptr_to_u32(auxiliary_parameter_entries_00c05150) + 2u + 6u * index);
    return *reinterpret_cast<const volatile std::int32_t*>(descriptor + 2u);
#endif
}

// Main 00557DE0, 20 bytes.
__declspec(noinline) std::int32_t __thiscall VehicleAuxiliaryParameters::maximum_word_00557de0(std::uint32_t index_arg) {
    using Word = std::uint32_t;
#ifndef _WIN32
    Word token = 0;
    std::memcpy(&token, auxiliary_parameter_entries_00c05150 + 2u + 6u * index_arg, sizeof(token));
    const auto* descriptor = nr::platform::u32_to_ptr<const std::uint8_t>(token);
    std::int32_t value = 0;
    std::memcpy(&value, descriptor + 6u, sizeof(value));
    return value;
#else
    (void)index_arg;
    const Word index = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word descriptor = *reinterpret_cast<const volatile Word*>(
        nr::platform::ptr_to_u32(auxiliary_parameter_entries_00c05150) + 2u + 6u * index);
    return *reinterpret_cast<const volatile std::int32_t*>(descriptor + 6u);
#endif
}

// Main 00557E00, 20 bytes. The result is one native FLOAT load in ST0.
__declspec(noinline) float __thiscall VehicleAuxiliaryParameters::step_float_00557e00(std::uint32_t index_arg) {
    using Word = std::uint32_t;
#ifndef _WIN32
    Word token = 0;
    std::memcpy(&token, auxiliary_parameter_entries_00c05150 + 2u + 6u * index_arg, sizeof(token));
    const auto* descriptor = nr::platform::u32_to_ptr<const std::uint8_t>(token);
    float value = 0.0f;
    std::memcpy(&value, descriptor + 0xau, sizeof(value));
    return value;
#else
    (void)index_arg;
    const Word index = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word descriptor = *reinterpret_cast<const volatile Word*>(
        nr::platform::ptr_to_u32(auxiliary_parameter_entries_00c05150) + 2u + 6u * index);
    return *reinterpret_cast<const volatile float*>(descriptor + 0xau);
#endif
}

// Main 00557E20, 20 bytes.
__declspec(noinline) std::int32_t __thiscall VehicleAuxiliaryParameters::step_word_00557e20(std::uint32_t index_arg) {
    using Word = std::uint32_t;
#ifndef _WIN32
    Word token = 0;
    std::memcpy(&token, auxiliary_parameter_entries_00c05150 + 2u + 6u * index_arg, sizeof(token));
    const auto* descriptor = nr::platform::u32_to_ptr<const std::uint8_t>(token);
    std::int32_t value = 0;
    std::memcpy(&value, descriptor + 0xau, sizeof(value));
    return value;
#else
    (void)index_arg;
    const Word index = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word descriptor = *reinterpret_cast<const volatile Word*>(
        nr::platform::ptr_to_u32(auxiliary_parameter_entries_00c05150) + 2u + 6u * index);
    return *reinterpret_cast<const volatile std::int32_t*>(descriptor + 0xau);
#endif
}

// Main 00557EE0, 27 bytes. Capture the value before the descriptor pointer.
__declspec(noinline) std::uint32_t __thiscall VehicleAuxiliaryParameters::read_word_00557ee0(std::uint32_t index_arg) {
    using Word = std::uint32_t;
#ifndef _WIN32
    Word value = 0;
    std::memcpy(&value, reinterpret_cast<const std::uint8_t*>(this) + 4u * index_arg, sizeof(value));
    Word token = 0;
    std::memcpy(&token, auxiliary_parameter_entries_00c05150 + 2u + 6u * index_arg, sizeof(token));
    const auto* descriptor = nr::platform::u32_to_ptr<const std::uint8_t>(token);
    using Read = Word (__cdecl*)(Word);
    Read fn = nullptr;
    std::memcpy(&fn, descriptor + 0x12u + sizeof(void*), sizeof(fn));
    return fn(value);
#else
    (void)index_arg;
    const Word index = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word value = *reinterpret_cast<const volatile Word*>(nr::platform::ptr_to_u32(this) + 4u * index);
    const Word descriptor = *reinterpret_cast<const volatile Word*>(
        nr::platform::ptr_to_u32(auxiliary_parameter_entries_00c05150) + 2u + 6u * index);
    const Word entry = *reinterpret_cast<const volatile Word*>(descriptor + 0x16u);
    using Read = Word (__cdecl*)(Word);
    return reinterpret_cast<Read>(entry)(value);
#endif
}

// Main 00523590, 23 bytes.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::set_kind_00523590(std::uint32_t value_arg) {
    using Word = std::uint32_t;
#ifndef _WIN32
    auto* self = reinterpret_cast<std::uint8_t*>(this);
    if (*(self + 0xfcu)) {
        std::memcpy(self + 0xd6u, &value_arg, sizeof(value_arg));
    }
#else
    (void)value_arg;
    const Word self = nr::platform::ptr_to_u32(this);
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 0xfcu)) {
        const Word value = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
        *reinterpret_cast<volatile Word*>(self + 0xd6u) = value;
    }
#endif
}

// Main 00523660, 65 bytes. The integer clamp leaves the original argument unchanged.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::set_first_word_00523660(std::int32_t value_arg) {
    using Word = std::uint32_t;
#ifndef _WIN32
    auto* self = reinterpret_cast<std::uint8_t*>(this);
    if (*(self + 0xfdu) == 0) return;
    auto* parameters = reinterpret_cast<VehicleAuxiliaryParameters*>(network::protected_double_configuration_00c055c0);
    const auto lower = parameters->minimum_word_00557da0(0x40);
    auto value = value_arg;
    if (value < lower) value = lower;
    const auto upper = parameters->maximum_word_00557de0(0x40);
    if (value > upper) value = upper;
    std::memcpy(self + 0xeau, &value, sizeof(value));
#else
    (void)value_arg;
    const Word self = nr::platform::ptr_to_u32(this);
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 0xfdu) == 0) return;
    auto* parameters = reinterpret_cast<VehicleAuxiliaryParameters*>(network::protected_double_configuration_00c055c0);
    const auto lower = parameters->minimum_word_00557da0(0x40);
    auto value = *(static_cast<const volatile std::int32_t*>(_AddressOfReturnAddress()) + 1);
    if (value < lower) value = lower;
    const auto upper = parameters->maximum_word_00557de0(0x40);
    if (value > upper) value = upper;
    *reinterpret_cast<volatile std::int32_t*>(self + 0xeau) = value;
#endif
}

// Main 00523760, 65 bytes.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::set_second_word_00523760(std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(this);
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 0xfdu) == 0) return;
    auto* parameters = reinterpret_cast<VehicleAuxiliaryParameters*>(network::protected_double_configuration_00c055c0);
    const auto lower = parameters->minimum_word_00557da0(0x3b);
    auto value = *(static_cast<const volatile std::int32_t*>(_AddressOfReturnAddress()) + 1);
    if (value < lower) value = lower;
    const auto upper = parameters->maximum_word_00557de0(0x3b);
    if (value > upper) value = upper;
    *reinterpret_cast<volatile std::int32_t*>(self + 0xf2u) = value;
}

// Main 005237D0, 219 bytes. Packet fields stay live across the selected child calls.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::apply_command_005237d0(const void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(this);
    const auto alternate = *reinterpret_cast<const volatile std::uint8_t*>(self + 0x8du);
    const Word configuration = nr::platform::ptr_to_u32(alternate
        ? static_cast<void*>(background_configuration_0055a680()) : nr::physics::race_configuration_00544bf0());
    const auto blocked = *reinterpret_cast<const volatile std::uint8_t*>(configuration + 0x64u);
    const Word packet = *(static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    if (blocked & 1u) {
        const auto command = *reinterpret_cast<const volatile std::int32_t*>(packet);
        if (command >= 2 && command <= 5) return;
    }
    const Word command = *reinterpret_cast<const volatile Word*>(packet);
    switch (command) {
    case 0: {
        const Word first = *reinterpret_cast<const volatile Word*>(packet + 4u);
        set_first_005234b0(first != 0, 0);
        const Word second = *reinterpret_cast<const volatile Word*>(packet + 8u);
        set_second_00523520(second != 0, 0);
        return;
    }
    case 1: {
        const Word value = *reinterpret_cast<const volatile Word*>(packet + 4u);
        set_kind_00523590(value);
        return;
    }
    case 2: {
        const Word bits = *reinterpret_cast<const volatile Word*>(packet + 8u);
        const Word index = *reinterpret_cast<const volatile Word*>(packet + 4u);
        float value;
        std::memcpy(&value, &bits, sizeof(value));
        set_slot_005235b0(index, value);
        return;
    }
    case 3: {
        const auto value = *reinterpret_cast<const volatile std::int32_t*>(packet + 4u);
        set_first_word_00523660(value);
        return;
    }
    case 4: {
        const Word bits = *reinterpret_cast<const volatile Word*>(packet + 4u);
        float value;
        std::memcpy(&value, &bits, sizeof(value));
        set_float_005236b0(value);
        return;
    }
    case 5: {
        const auto value = *reinterpret_cast<const volatile std::int32_t*>(packet + 4u);
        set_second_word_00523760(value);
        return;
    }
    case 6: {
        const Word value = *reinterpret_cast<const volatile Word*>(packet + 4u);
        activate_005237b0(value != 0);
        return;
    }
    default:return;
    }
}

// Main 00520130, 56 bytes. The owner store can overlap the last argument slot.
__declspec(noinline) void __thiscall VehicleAuxiliarySwitches::initialize_00520130(void*, std::uint8_t, void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(this);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress());
    const Word owner = home[1];
    const auto mode = *reinterpret_cast<const volatile std::uint8_t*>(home + 2);
    *reinterpret_cast<volatile Word*>(self) = owner;
    const Word context = home[3];
    *reinterpret_cast<volatile std::uint8_t*>(self + 4u) = mode;
    *reinterpret_cast<volatile Word*>(self + 5u) = context;
    *reinterpret_cast<volatile std::uint8_t*>(self + 9u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(self + 10u) = 0;
    *reinterpret_cast<volatile Word*>(self + 11u) = 0;
    for (Word offset = 0; offset < 108u; offset += 4u) {
        *reinterpret_cast<volatile Word*>(self + 15u + offset) = 0;
        *reinterpret_cast<volatile Word*>(self + 123u + offset) = 0;
        *reinterpret_cast<volatile Word*>(self + 231u + offset) = 0;
    }
}

// Main 0054B4C0, 42 bytes. Capture flags before reading the original argument slot.
__declspec(noinline) void __thiscall VehicleAuxiliaryDamage::reset_recording_0054b4c0(std::uint8_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(this);
    const Word flags = *reinterpret_cast<const volatile Word*>(self + 12u);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress());
    const auto enabled = *reinterpret_cast<const volatile std::uint8_t*>(home + 1);
    *reinterpret_cast<volatile Word*>(self + 100u) = 0;
    *reinterpret_cast<volatile Word*>(self + 12u) = flags ^ (((enabled != 0 ? 0x2000000u : 0u) ^ flags) & 0x2000000u);
}

// Main 005202F0, 63 bytes. The model stays captured only for the first mode read.
__declspec(noinline) void __thiscall VehicleAuxiliarySwitches::stop_005202f0() {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(this);
    const Word model = *reinterpret_cast<const volatile Word*>(self);
    *reinterpret_cast<volatile std::uint8_t*>(self + 9u) = 0;
    if (*reinterpret_cast<const volatile std::uint8_t*>(model + 0x59bu) != 0) publish_values_005210f0();
    if (active_00520f40() != 0) return;
    using Query = void* (__thiscall*)(void*);
    using Finish = void (__thiscall*)(void*);
    Word owner = *reinterpret_cast<const volatile Word*>(self);
    Word table = *reinterpret_cast<const volatile Word*>(owner);
    const Word query = *reinterpret_cast<const volatile Word*>(table + 8u);
    auto* record = reinterpret_cast<Query>(query)(reinterpret_cast<void*>(owner));
    reinterpret_cast<VehicleAuxiliaryDamage*>(record)->reset_recording_0054b4c0(0);
    owner = *reinterpret_cast<const volatile Word*>(self);
    table = *reinterpret_cast<const volatile Word*>(owner);
    const Word finish = *reinterpret_cast<const volatile Word*>(table + 12u);
    reinterpret_cast<Finish>(finish)(reinterpret_cast<void*>(owner));
}

// Main 00520E50, 38 bytes. Only AL is a result; each child keeps its real index packet.
__declspec(noinline) std::uint8_t __thiscall VehicleAuxiliarySwitches::any_active_00520e50() {
    if (*reinterpret_cast<const volatile std::uint32_t*>(this) == 0) return 0;
    for (std::uint32_t index = 0; index < 27; ++index) {
        if (active_slot_00520df0(index) != 0) return 1;
    }
    return 0;
}

// Main 00520F40, 49 bytes. The fallback reads the owner again after the indexed walk.
__declspec(noinline) std::uint8_t __thiscall VehicleAuxiliarySwitches::active_00520f40() {
    const auto self = nr::platform::ptr_to_u32(this);
    if (*reinterpret_cast<const volatile std::uint32_t*>(self) != 0) {
        for (std::uint32_t index = 0; index < 27u; ++index) {
            if (active_history_slot_00520e80(index) != 0) return 1;
        }
    }
    return relative_activity_00520f80() != 0;
}

// Main 0071F1D8 and 0071F248: separate 27-float tables read by 00521000.
float auxiliary_refresh_factors_0071f1d8[] = {
    0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f, 0.75f,
    0.75f, 1.0f, 0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};

float auxiliary_refresh_limits_0071f248[] = {
    0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.75f,
    0.5f, 1.0f, 0.25f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};

float auxiliary_activity_thresholds_0071f2b8[27] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 0.0f, 0.7f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};

// Main 005210F0, 80 bytes. Reload the owner after each external operation.
__declspec(noinline) void __thiscall VehicleAuxiliarySwitches::publish_values_005210f0() {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(this);
    Word owner = *reinterpret_cast<const volatile Word*>(self);
    if (*reinterpret_cast<const volatile std::uint8_t*>(owner + 0x59bu) == 0) return;
    using Query = void* (__thiscall*)(void*);
    using Finish = void (__thiscall*)(void*);
    Word table = *reinterpret_cast<const volatile Word*>(owner);
    const Word query = *reinterpret_cast<const volatile Word*>(table + 8u);
    void* const damage = reinterpret_cast<Query>(query)(reinterpret_cast<void*>(owner));
    for (Word index = 0; index < 27u; ++index) {
        const Word bits = *reinterpret_cast<const volatile Word*>(self + 15u + 4u * index);
        float value;
        std::memcpy(&value, &bits, sizeof(value));
        apply_slot_00520af0(index, value, damage);
    }
    owner = *reinterpret_cast<const volatile Word*>(self);
    table = *reinterpret_cast<const volatile Word*>(owner);
    const Word snapshot_query = *reinterpret_cast<const volatile Word*>(table + 4u);
    const void* const snapshot = reinterpret_cast<Query>(snapshot_query)(reinterpret_cast<void*>(owner));
    owner = *reinterpret_cast<const volatile Word*>(self);
    nr::physics::apply_damage_conditions_0052e270(reinterpret_cast<void*>(owner), nullptr,
                                                nr::platform::ptr_to_u32(snapshot), damage);
    owner = *reinterpret_cast<const volatile Word*>(self);
    table = *reinterpret_cast<const volatile Word*>(owner);
    const Word finish = *reinterpret_cast<const volatile Word*>(table + 12u);
    reinterpret_cast<Finish>(finish)(reinterpret_cast<void*>(owner));
}

// Main 0051A7D0, 38 bytes. Read the flag word before the actual incoming mode byte.
__declspec(noinline) void __thiscall VehicleAuxiliaryModelModes::first_0051a7d0(std::uint8_t) {
    const auto self = nr::platform::ptr_to_u32(this);
    auto* flags = reinterpret_cast<volatile std::uint32_t*>(self + 0x548u);
    const auto previous = *flags;
    const auto* home = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    *flags = (previous & ~2u) | static_cast<std::uint32_t>(*home == 1) * 2u;
}

// Main 0051A800, 48 bytes. Publish the fixed quarter word after the mode flags.
__declspec(noinline) void __thiscall VehicleAuxiliaryModelModes::second_0051a800(std::uint8_t) {
    const auto self = nr::platform::ptr_to_u32(this);
    auto* flags = reinterpret_cast<volatile std::uint32_t*>(self + 0x548u);
    const auto previous = *flags;
    const auto* home = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    *flags = (previous & ~0x20u) | static_cast<std::uint32_t>(*home != 0) * 0x20u;
    *reinterpret_cast<volatile std::uint32_t*>(self + 0x550u) = 0x3e800000u;
}

// Main 00520010, 24 bytes. Keep the descending clear stores before the final word copy.
__declspec(noinline) void __thiscall VehicleAuxiliaryGroup::clear_00520010() {
    const auto self = nr::platform::ptr_to_u32(this);
    *reinterpret_cast<volatile std::uint32_t*>(self + 0x6au) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(self + 0x66u) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(self + 0x62u) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(self + 0x2du) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(self + 0x21u) = 0;
    const auto value = *reinterpret_cast<const volatile std::uint32_t*>(self + 0x19u);
    *reinterpret_cast<volatile std::uint32_t*>(self + 0x15u) = value;
}

// Main 005503D0, 20 bytes. Capture both incoming FLOAT words before either publication.
__declspec(noinline) void __cdecl set_auxiliary_positions_005503d0(float, float) {
    const auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto first = homes[0];
    const auto second = homes[1];
    *reinterpret_cast<volatile std::uint32_t*>(auxiliary_position_first_00c085a0) = first;
    *reinterpret_cast<volatile std::uint32_t*>(auxiliary_position_second_00c081e8) = second;
}

// Main 00521950, 54 bytes. Keep the selected index across the pit-map query.
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::refresh_binding_00521950() {
    const auto self = nr::platform::ptr_to_u32(this);
    const auto model = *reinterpret_cast<const volatile std::uint32_t*>(self + 0x89u);
    const auto number = *reinterpret_cast<const volatile std::int32_t*>(model + 0x5b2u);
    const auto record = nr::platform::ptr_to_u32(nr::physics::get_model_record_004f5970(number));
    const auto index = *reinterpret_cast<const volatile std::int32_t*>(record + 0x1397u);
    const auto* position = nr::physics::pit_lane_map_00bdbd98.entry_00536280(index);
    bind_position_005218c0(static_cast<std::uint32_t>(index), position);
}

}
