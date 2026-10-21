#include "session_result_ranks.h"
#include "game_server_phases.h"
#include "game_server_track_providers.h"
#include "game_server_track_updates.h"
#include "network/recording_grid_internal.h"
#include "physics/model_damage_totals.h"
#include "physics/pit_lane_query.h"
#include <intrin.h>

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
