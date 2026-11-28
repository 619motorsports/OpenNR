#include "session_result_native_startup.h"
#include "interface_startup.h"
#include "network/session_result_native_construction.h"
#include "network/session_results_table.h"
#include "network/recording_playback_reset.h"
namespace nr2003::core {
// Main 00414E30.
void __cdecl begin_default_results_00414e30() {
    initialize_default_results_00414e40();
}

// Main 00414E40.
__declspec(noinline) void __cdecl initialize_default_results_00414e40() {
    auto* const model = startup_model_0076f620;
    auto& table = *reinterpret_cast<const void* volatile*>(model);
    model[0x1286] = 0;
    table = &network::session_result_base_table_006ecc20;
    auto* grid = reinterpret_cast<network::RecordedGridView*>(model + 0x10332);
    grid->initialize_005433c0(model + 0x10376, model + 0x28376, model + 0x28676, 48, 512);
    table = &network::session_result_default_table_006ecbc0;
}

}
