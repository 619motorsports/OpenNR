#include "recording_session_results.h"
#include "recording_grid_internal.h"
#include "session_chat.h"
#include "core/game_server_model_prepare.h"
#include "core/random.h"
#include "core/task_scheduler.h"
#include "physics/model_damage_totals.h"
#include "physics/pit_lane_query.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;
// NR2003.exe 005940D0, 36 bytes. Compare the identity byte against the full incoming word.
std::int32_t __cdecl find_recorded_row_005940d0(void* results,std::uint32_t identity) {
    auto at=address(results)+9u;
    for(std::int32_t row=0;row<48;++row,at+=10u)if(recording_byte(at)==identity)return row;
    return -1;
}
// NR2003.exe 00594B50, 133 bytes. The state provider precedes all row scans and argument reloads.
void __cdecl insert_missing_recorded_row_00594b50(void*,std::uint32_t) {
    auto* arguments=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    const auto server=core::in_server_005f8890();
    const auto identity=arguments[1];
    std::uint8_t* model=server?static_cast<std::uint8_t*>(add(nr::physics::get_model_record_004f5970(identity),0x1186u)):client_model_record_00574370(identity);
    const auto state=model==nullptr?0:word(model,0xa4);
    auto* output=pointer(arguments[0]);
    for(std::uint32_t row=0;row<48;++row){
        const auto existing=recording_byte(address(output)+9u);
        if(existing==0xffu){
            write_recorded_result_00594060(output,identity,state,0,0xc0000000u,0,0,0,0);return;
        }
        if(existing==static_cast<std::uint8_t>(identity) && recording_byte(address(output)+8u)==static_cast<std::uint8_t>(state))return;
        output=add(output,10);
    }
}
namespace fill_detail {
#pragma pack(push,1)
struct Candidate {std::uint32_t weight;std::uint8_t identity,state;};
#pragma pack(pop)
static_assert(sizeof(Candidate)==6);
std::int32_t uniform_weight(bool positive) {
    // Immutable native operands at 006F6CD8 (+99) and 006F6CD0 (-99).
    const std::uint32_t scale[2]{0,positive?0x4058c000u:0xc058c000u};std::int32_t result;
    __asm {push 0
        call core::random_uniform_005f56b0
        fmul qword ptr scale
        add esp,4
        call core::ftol_006c5018
        mov result,eax}
    return result;
}
std::int32_t sampled_weight(core::ModelPreparationWeights* model) {
    using nr::physics::track_one_006e97d8;using nr::physics::track_zero_006ea454;using nr::physics::track_three_halves_006ea494;
    std::uint32_t a,b,c,d;const std::uint32_t multiplier=0x3f99999au,scale=0xc3a00000u;
    __asm {push 0
        push 8
        mov ecx,model
        call core::ModelPreparationWeights::sample_004f6e10
        fsub dword ptr [track_one_006e97d8]
        fstp dword ptr a
        push 0
        push 10
        mov ecx,model
        call core::ModelPreparationWeights::sample_004f6e10
        fsub dword ptr [track_one_006e97d8]
        fstp dword ptr b
        push 0
        push 9
        mov ecx,model
        call core::ModelPreparationWeights::sample_004f6e10
        fsub dword ptr [track_one_006e97d8]
        fstp dword ptr c
        push 0
        push 3
        mov ecx,model
        call core::ModelPreparationWeights::sample_004f6e10
        fsub dword ptr [track_one_006e97d8]
        fstp dword ptr d}
    const auto mode=word(core::model_weight_selection_00bdbd00);
    const std::uint32_t indices[6]{5,6,6,6,7,4};
    if(mode<=5){
        const auto index=indices[mode];
        __asm {push 0
            push index
            mov ecx,model
            call core::ModelPreparationWeights::sample_004f6e10
            fsub dword ptr [track_one_006e97d8]}
    }else {__asm fld dword ptr [track_zero_006ea454]}
    std::int32_t result;
    __asm {fadd dword ptr d
        fmul dword ptr [track_three_halves_006ea494]
        fld dword ptr c
        fadd dword ptr b
        fmul dword ptr multiplier
        faddp st(1),st(0)
        fadd dword ptr a
        fmul dword ptr scale
        call core::ftol_006c5018
        mov result,eax}
    auto bonus=50u-static_cast<std::uint32_t>(result);
    if(static_cast<std::int32_t>(bonus)<0)bonus=0;
    else if(static_cast<std::int32_t>(bonus)>99)bonus=99;
    return static_cast<std::int32_t>(bonus);
}
}
// NR2003.exe 00594BE0, 778 bytes. Candidate order and all random/store boundaries follow the native path.
void __cdecl fill_missing_recorded_rows_00594be0(void*,std::int32_t,std::uint32_t) {
    auto* arguments=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    if(!core::in_server_005f8890())return;
    std::int32_t present=0;
    auto scan=arguments[0]+9u;
    for(std::uint32_t row=0;row<48;++row,scan+=10u)if(recording_byte(scan)!=0xffu)++present;
    fill_detail::Candidate candidates[48];std::int32_t count=0;
    for(std::uint32_t identity=0;identity<48;++identity){
        auto& entry=candidates[identity];entry.weight=0;entry.identity=entry.state=0;
        auto* detail=static_cast<std::uint8_t*>(add(nr::physics::get_model_record_004f5970(identity),0x1186));
        auto* model=nr::physics::get_model_record_004f5970(identity);
        auto* active=nr::physics::get_model_record_004f5970(identity);
        if(recording_byte(address(active)+0x59a)==0 && recording_byte(address(nr::physics::get_model_record_004f5970(identity))+0x1182)==0)continue;
        const auto priority=*reinterpret_cast<volatile std::int16_t*>(add(detail,0xa0));
        if(priority==0 || model==*reinterpret_cast<std::uint8_t* volatile*>(&nr::physics::selected_model_00760b38))continue;
        const auto previous=find_recorded_row_005940d0(pointer(arguments[0]),identity);
        if(previous!=-1){
            const auto results=arguments[0];
            const auto state=recording_byte(address(detail)+0xa4u);
            if(state==recording_byte(results+static_cast<std::uint32_t>(previous)*10u+8u))continue;
        }
        const auto sampled=recording_byte(address(detail)+0xacu);
        entry.identity=static_cast<std::uint8_t>(identity);entry.state=recording_byte(address(detail)+0xa4u);
        if(sampled!=0){
            entry.weight=static_cast<std::uint32_t>(static_cast<std::int32_t>(priority))+250u;
            entry.weight+=fill_detail::sampled_weight(reinterpret_cast<core::ModelPreparationWeights*>(add(model,0x16be)));
        }else {
            auto* current=nr::physics::get_model_record_004f5970(identity);
            if(recording_byte(address(current)+0x59a)==0 && recording_byte(address(nr::physics::get_model_record_004f5970(identity))+0x1182)!=0)
                entry.weight+=static_cast<std::uint32_t>(fill_detail::uniform_weight(true));
            else {
                const auto flag=static_cast<std::uint8_t>(arguments[2]);
                const auto random=fill_detail::uniform_weight(false);
                const auto base=flag?350u:static_cast<std::uint32_t>(*reinterpret_cast<volatile std::int16_t*>(add(detail,0xa0)));
                entry.weight=base-static_cast<std::uint32_t>(random);
            }
        }
        ++count;
    }
    const auto available=static_cast<std::int32_t>(arguments[1]-static_cast<std::uint32_t>(present));
    if(available<count)count=available;
    for(std::int32_t inserted=0;inserted<count;++inserted){
        std::int32_t selected=-1,weight=0;
        for(std::int32_t row=0;row<48;++row)if(static_cast<std::int32_t>(candidates[row].weight)>weight){weight=candidates[row].weight;selected=row;}
        if(selected==-1)return;
        insert_missing_recorded_row_00594b50(pointer(arguments[0]),candidates[selected].identity);
        candidates[selected].weight=0;candidates[selected].identity=candidates[selected].state=0;
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
