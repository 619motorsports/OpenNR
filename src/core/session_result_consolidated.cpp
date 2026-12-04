#include "session_result_native_startup.h"
#include "interface_startup.h"
#include "network/session_result_native_construction.h"
#include "network/session_results_table.h"
#include "network/recording_playback_reset.h"
#include "session_result_clock_view.h"
#include "game_server.h"
#include "game_server_receive.h"
#include "session_result_ranks.h"
#include "game_server_phases.h"
#include "game_server_track_providers.h"
#include "game_server_track_updates.h"
#include "network/recording_grid_internal.h"
#include "physics/model_damage_totals.h"
#include "physics/pit_lane_query.h"
#include <intrin.h>
#include "session_result_gate.h"
#include "game_server_model_prepare.h"
#include "game_server_status_packets.h"

// === src/core/session_result_native_startup.cpp ===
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

// === src/core/session_result_clock_view.cpp ===
// Main 005099E0. Exported as void __cdecl while returning float in x87 ST(0).
extern "C" float __cdecl session_seconds_005099e0_impl() {
    nr2003::core::game_server_phase_00544e60();
    const auto index = *reinterpret_cast<const std::uint32_t*>(nr2003::core::game_server_session_index_00bebde9);
    return *reinterpret_cast<const float*>(nr2003::core::game_server_session_00bebd38 + 0x6fu + index * 8u);
}

#if defined(_MSC_VER)
#pragma comment(linker, "/alternatename:?session_seconds_005099e0@core@nr2003@@YAXXZ=_session_seconds_005099e0_impl")
#endif

// === src/core/session_result_ranks.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
using namespace network::grid_detail;
// Main 00595640, 34 bytes.
std::uint32_t __cdecl configuration_track_capacity_00595640(void* name) {
    const auto index=configuration_track_index_005954d0(name);
    if (index==0xffffffffu) return 0;
    return word(configuration_track_rows_00d8c450,index*0x120u+0x108u);
}
// Main 0053A490, 186 bytes. The second public word is unused.
std::uint32_t __thiscall SessionResultRanks::allocate_0053a490(std::uint32_t,std::uint32_t) {
    const auto identity=*(static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1);
    const auto rank_offset=0x28e76u+identity*4u;
    if (word(this,rank_offset)==0x7ffffffeu) {
        const auto model=address(nr::physics::model_records_00acca30)+identity*0x2214u;
        if (model==word(&nr::physics::selected_model_00760b38)) {
            word(this,rank_offset)=0x7fffffffu;
            return 0x7fffffffu;
        }
        for (std::uint32_t rank=0;rank<100;++rank) {
            if (word(this,0x28f36u+rank*4u)==0x7f) {
                word(this,rank_offset)=rank;
                word(this,0x28f36u+rank*4u)=identity;
                break;
            }
        }
    }
    if (static_cast<std::int32_t>(game_server_phase_00544e60())>=2) {
        const auto rank=word(this,rank_offset);
        if (rank!=0x7ffffffeu && static_cast<std::int32_t>(rank)>=
            static_cast<std::int32_t>(configuration_track_capacity_00595640(game_server_session_00bebd38))) {
            word(this,0x28f36u+rank*4u)=0x7f;
            word(this,rank_offset)=0x7ffffffeu;
        }
    }
    return word(this,rank_offset);
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/session_result_gate.cpp ===
namespace nr2003::core {
// Main 0053A660 reads the pose before the second rank lookup.
std::uint32_t __thiscall SessionResultGate::pit_ready_0053a660(
    std::int32_t index) {
  auto *model = nr::physics::get_model_record_004f5970(index);
  if (!server_packet_field<void *>(model, 4))
    return 0;
  auto *preparation = reinterpret_cast<ModelPrepareInterface *>(this);
  if (preparation->rank_0053a580(index) < 0)
    return 0;

  model = nr::physics::get_model_record_004f5970(index);
  auto *pose = server_packet_field<void *>(model, 0x5ae);
  const auto rank = preparation->rank_0053a580(index);
  return static_cast<std::uint8_t>(
             nr::physics::pit_lane_map_00bdbd98.slow_entry_00536960(pose,
                                                                    rank)) != 0;
}

} // namespace nr2003::core
