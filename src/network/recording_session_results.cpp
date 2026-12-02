#include "recording_session_results.h"
#include "recording_grid_internal.h"
#include "core/game_server.h"
#include "core/game_server_model_prepare.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;
namespace session_result_detail {
std::uint32_t invoke(SessionResults* owner, std::uint32_t slot) {
    using Method = std::uint32_t(__thiscall*)(SessionResults*);
    auto* vtable = pointer(word(owner));
    return reinterpret_cast<Method>(word(vtable, slot))(owner);
}
void build(SessionResults* owner) {
    const auto arg9 = invoke(owner, 0x44);
    const auto config = invoke(owner, 0x54);
    const auto arg8 = (word(pointer(config), 0x4c) >> 9) & 1u;
    const auto arg4 = invoke(owner, 0x3c);
    const auto arg3 = invoke(owner, 0x38);
    const auto arg2 = invoke(owner, 0x34);
    auto* const grid = reinterpret_cast<RecordedGridView*>(invoke(owner, 0x30));
    const auto row_index = invoke(owner, 0x34);
    auto* const row = owner->row_00539860(row_index);
    build_recorded_results_005946b0(row, grid, arg2, arg3, arg4, maximum_low, maximum_high, 1u, arg8, arg9);
}
void merge(SessionResults* owner, void* output, volatile std::uint32_t* rows, bool quotas) {
    if (quotas) {
        const auto quota3 = word(pointer(invoke(owner, 0x54)), 0x4c) & 0x7fu;
        const auto row3 = rows[3];
        const auto quota2 = (word(pointer(invoke(owner, 0x54)), 0x48) >> 23) & 0x7fu;
        const auto row2 = rows[2];
        const auto quota1 = static_cast<std::uint32_t>(recording_byte(invoke(owner, 0x54) + 0x4au)) & 0x7fu;
        const auto row1 = rows[1];
        const auto quota0 = (word(pointer(invoke(owner, 0x54)), 0x48) >> 9) & 0x7fu;
        const auto row0 = rows[0];
        const auto limit = static_cast<std::int32_t>(recording_byte(invoke(owner, 0x54) + 0x65u));
        merge_recorded_quotas_00594950(output, limit, row0, quota0, row1, quota1, row2, quota2, row3, quota3, 0u);
    } else {
        const auto row3 = rows[3];
        const auto row2 = rows[2];
        const auto row1 = rows[1];
        const auto row0 = rows[0];
        const auto limit = static_cast<std::int32_t>(recording_byte(invoke(owner, 0x54) + 0x65u));
        merge_recorded_best_00594780(output, limit, row0, row1, row2, row3, 0u);
    }
}
void fill(SessionResults* owner, void* output) {
    const auto flag = static_cast<std::uint32_t>(recording_byte(invoke(owner, 0x54) + 0x4eu) & 1u);
    const auto limit = static_cast<std::int32_t>(recording_byte(invoke(owner, 0x54) + 0x65u));
    fill_missing_recorded_rows_00594be0(output, limit, flag);
}
}
// NR2003.exe 00539860, 18 bytes. This view claims no complete session-object allocation.
void* __thiscall SessionResults::row_00539860(std::uint32_t index) {
    return add(this,index*0x208u+0x2cu);
}
// NR2003.exe 005398F0, 506 bytes. Reload the table for each virtual callback and retain pending argument packets.
void __thiscall SessionResults::refresh_005398f0() {
    using namespace session_result_detail;
    auto* original=this;
    const auto session=invoke(original,0x34);
    if(reinterpret_cast<core::ServerModelStatus*>(original)->session_flag_00539840(session)==0)build(original);
    if(reinterpret_cast<core::ServerModelStatus*>(original)->flag_00539850()!=0)return;
    if(invoke(original,0x3c)!=6 && invoke(original,0x3c)!=5)return;
    auto* output=reinterpret_cast<core::ModelPrepareInterface*>(original)->rows_00539880();
    reset_recorded_results_00593fc0(output);
    volatile std::uint32_t rows[8]{};auto* next=rows;
    std::uint32_t index=0;auto source=address(original)+0x2cu;
    auto count=invoke(original,0x50);
    if(static_cast<std::int32_t>(count)>0){
        do {
            auto config=invoke(original,0x54);
            if(*reinterpret_cast<volatile std::int16_t*>(pointer(config+index*8u+0x6bu))==6 ||
                (config=invoke(original,0x54),*reinterpret_cast<volatile std::int16_t*>(pointer(config+index*8u+0x6bu))==5))
                *next++=source;
            ++index;source+=0x208u;count=invoke(original,0x50);
        }while(static_cast<std::int32_t>(index)<static_cast<std::int32_t>(count));
    }
    const auto configuration=invoke(original,0x54);
    const auto options=word(pointer(configuration),0x4c);
    merge(original,output,rows,(options&0x400u)!=0);
    word(output,0x1ea)=8;
    const auto sequence=invoke(original,0x38);
    word(output,0x1ee)=sequence;
    fill(original,output);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
