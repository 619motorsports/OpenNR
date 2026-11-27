#include "short_model_reset.h"

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

// Main 00566AD0 leaves the row unchanged and removes the stack argument.
void __fastcall ignore_client_reset_00566ad0(void*, void*, std::uint32_t) {}

namespace {
using IgnoreLane = void (__fastcall*)(void*, void*, std::uint32_t);

// Main 0059FA60 and 0059FA70 leave the row unchanged.
void __fastcall ignore_client_lane_0059fa60(void*, void*, std::uint32_t) {}
void __fastcall ignore_server_lane_0059fa70(void*, void*, std::uint32_t) {}

// Main 0059FA80 forwards the lane to the race interface.
std::uint32_t __fastcall notify_server_lane_0059fa80(void*, void*, std::uint32_t lane) {
    auto* const race = nr::physics::race_interface_00538ae0();
    const auto* const table = *reinterpret_cast<void* const* const volatile*>(race);
    using Notify = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    return reinterpret_cast<Notify>(table[10])(race, lane);
}

const struct {
    IgnoreLane ignore;
    decltype(&notify_server_lane_0059fa80) notify;
} auxiliary_server_table_006f3dec{ignore_server_lane_0059fa70, notify_server_lane_0059fa80};

const IgnoreLane auxiliary_client_table_006f5e18[]{ignore_client_lane_0059fa60, ignore_client_reset_00566ad0};
} // namespace

// Main 004F5950 / 00562E60. The banks are inline rows, not arrays of pointers.
std::uint8_t* __cdecl publish_server_auxiliary_004f5950() {
    return publish_auxiliary_rows(main_zero_state_00761000 + (0x00b32e20 - 0x00761000), &auxiliary_server_table_006f3dec);
}

std::uint8_t* __cdecl publish_client_auxiliary_00562e60() {
    return publish_auxiliary_rows(server_selected_auxiliary_00c087a8, auxiliary_client_table_006f5e18);
}

// Main 004F5940 / 00562E50.
void __cdecl auxiliary_server_startup_004f5940() { publish_server_auxiliary_004f5950(); }
void __cdecl auxiliary_client_startup_00562e50() { publish_client_auxiliary_00562e60(); }
}
