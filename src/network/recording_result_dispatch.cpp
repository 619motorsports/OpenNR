#include "recording_result_state.h"
#include "recording_grid_internal.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
// NR2003.exe 005946B0, 178 bytes. The output remains captured across reset and both postprocessors.
void __cdecl build_recorded_results_005946b0(void*, RecordedGridView*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    using namespace grid_detail;
    auto* incoming = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* output = pointer(incoming[0]);
    reset_recorded_results_00593fc0(output);
    const auto kind = incoming[4];
    switch (kind) {
    case 1: case 2: case 4: {
        const auto high = incoming[6];
        const auto low = incoming[5];
        auto* grid = reinterpret_cast<RecordedGridView*>(incoming[1]);
        rank_recorded_best_00594150(output, grid, low, high, 0, 0);
        break;
    }
    case 3: case 5: case 6: {
        const auto minimum = incoming[9];
        const auto mode = incoming[8];
        const auto high = incoming[6];
        const auto low = incoming[5];
        auto* grid = reinterpret_cast<RecordedGridView*>(incoming[1]);
        rank_recorded_best_00594150(output, grid, low, high, mode, static_cast<std::int32_t>(minimum));
        break;
    }
    case 7: {
        const auto high = incoming[6];
        const auto low = incoming[5];
        auto* grid = reinterpret_cast<RecordedGridView*>(incoming[1]);
        rank_recorded_race_00594340(output, grid, low, high, 0);
        break;
    }
    }
    const auto session = incoming[2];
    const auto sequence = incoming[3];
    word(output, 0x1ea) = session;
    const auto update_states = static_cast<std::uint8_t>(incoming[7]);
    word(output, 0x1ee) = sequence;
    if (update_states != 0) refresh_recorded_result_states_00594fd0(output);
    classify_recorded_results_00594f90(output);
    auto& version = *reinterpret_cast<volatile std::uint16_t*>(add(output, 0x206));
    version = static_cast<std::uint16_t>(version + 1u);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
