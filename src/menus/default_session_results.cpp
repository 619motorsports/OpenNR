#include "default_session_results.h"
#include "network/session_results_initialization.h"
#include "network/recording_grid_internal.h"
#include "core/session_result_ranks.h"
#include "core/interface_startup.h"
#include "core/game_server_model_prepare.h"
#include "core/game_server_receive.h"
#include "physics/model_damage_totals.h"
#include "physics/pit_lane_query.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using namespace network::grid_detail;
using network::recording_byte;
namespace default_session_detail {
void __cdecl initialize(void* object,void* cursor) {
    static_cast<network::SessionResults*>(object)->initialize_00539bc0();
    static_cast<core::StartupModelFields*>(object)->initialize_0053a460();
    network::session_initialize_detail::register_models(object,cursor,true);
}
}
// Main 0041AB20, 5 bytes. Preserve the original receiver and return address.
__declspec(naked) void __thiscall DefaultSessionResults::reset_0041ab20() {
    __asm jmp network::SessionResults::reset_00539af0
}
// Main 0041AB30, 91 bytes. The native model cursor is the return-adjacent S-4 word.
__declspec(naked) void __thiscall DefaultSessionResults::initialize_0041ab30() {
    __asm {
        push ecx
        push esi
        mov esi,ecx
        lea eax,[esp+4]
        push eax
        push esi
        call default_session_detail::initialize
        add esp,8
        pop esi
        pop ecx
        ret
    }
}
// Main 0041AB90, 217 bytes. Capture identity now; read the original mode word only at its native use.
std::uint32_t __thiscall DefaultSessionResults::allocate_0041ab90(std::uint32_t,std::uint32_t) {
    auto* public_words=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    const auto identity=public_words[0];
    const auto rank_offset=0x28e76u+identity*4u;
    if (recording_byte(address(this)+0x1286u)==0 ||
        reinterpret_cast<core::ServerModelStatus*>(this)->flag_00539850()==0 ||
        address(nr::physics::model_records_00acca30)+identity*0x2214u==word(&nr::physics::selected_model_00760b38)) {
        const auto mode=public_words[1];
        return reinterpret_cast<core::SessionResultRanks*>(this)->allocate_0053a490(identity,mode);
    }
    if (word(this,rank_offset)==0x7ffffffeu) {
        const auto rows=reinterpret_cast<core::ModelPrepareInterface*>(this)->rows_00539880();
        std::uint32_t rank=0;
        while (rank<48) {
            const auto key=recording_byte(address(rows)+9u+rank*10u);
            if (key==0xffu) break;
            if (key==identity) {
                word(this,rank_offset)=rank;
                word(this,0x28f36u+rank*4u)=identity;
                break;
            }
            ++rank;
        }
        if ((public_words[1]&0xffu)!=0 && word(this,rank_offset)==0x7ffffffeu &&
            static_cast<std::int32_t>(rank)<nr::physics::pit_lane_map_00bdbd98.total_entries_00536170()) {
            word(this,rank_offset)=rank;
            word(this,0x28f36u+rank*4u)=identity;
        }
    }
    return word(this,rank_offset);
}
}

