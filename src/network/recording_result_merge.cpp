#include "recording_session_results.h"
#include "recording_grid_internal.h"
#include "physics/model_damage_totals.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
namespace merge_detail {
struct Pair {std::uint32_t low, high;};
std::uint16_t compare(const void* left,const void* right,bool single) {
    std::uint16_t status;
    __asm {mov eax,left
        cmp single,0
        je load_double
        fld dword ptr [eax]
        jmp compare_value
    load_double:
        fld qword ptr [eax]
    compare_value:
        mov ecx,right
        fcomp qword ptr [ecx]
        fnstsw ax
        mov status,ax}
    return status;
}
bool less(std::uint16_t status) {return (status&0x0500u)==0x0100u;}
std::uint16_t sample_compare(const void* left,const void* right) {
    std::uint16_t status;
    __asm {mov eax,left
        mov ecx,right
        fld dword ptr [eax]
        fcom qword ptr [ecx]
        fnstsw ax
        mov status,ax}
    return status;
}
}
// NR2003.exe 00594780, 451 bytes. The pointer list occupies the caller's original variable argument words.
void __cdecl merge_recorded_best_00594780(void*, std::int32_t, ...) {
    using namespace grid_detail;using namespace merge_detail;
    auto* arguments=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    reset_recorded_results_00593fc0(pointer(arguments[0]));
    std::uint8_t states[48]{};Pair times[48];std::uint32_t columns[48];
    const Pair maximum{maximum_low,maximum_high};
    for(std::uint32_t i=0;i<48;++i){times[i]=maximum;columns[i]=0xffffffffu;}
    auto* list=arguments+2;
    auto source=list[0];
    while(source!=0){
        auto* state=pointer(source+8u);
        for(std::uint32_t row=0;row<48;++row){
            const auto identity=recording_byte(address(state)+1u);
            if(identity!=0xffu){
                auto* model=add(nr::physics::model_records_00acca30,static_cast<std::uint32_t>(identity)*0x2214u);
                if(recording_byte(address(model)+0x59au)==0 || recording_byte(address(state))==recording_byte(address(model)+0x122au)){
                    auto* sample=add(state,0xfffffff8u);
                    if(less(sample_compare(sample,&times[identity]))){
                        const auto packed=word(add(state,0xfffffffcu));
                        auto* output=&times[identity];
                        __asm {mov edx,output
                            fstp qword ptr [edx]}
                        columns[identity]=packed&0x3ffu;
                        states[identity]=recording_byte(address(state));
                    }else {__asm fstp st(0)}
                }
            }
            state=add(state,10);
        }
        source=list[1];++list;
    }
    std::int32_t last=-1,count=0;
    for(std::int32_t i=0;i<48;++i)if(less(merge_detail::compare(&times[i],&maximum,false))){last=i;++count;}
    const auto limit=static_cast<std::int32_t>(arguments[1]);if(limit<count)count=limit;if(count>48)count=48;if(count<1)return;
    auto output=arguments[0];
    do {
        std::int32_t selected=-1;Pair best=maximum;
        for(std::int32_t i=0;i<=last;++i)if(less(merge_detail::compare(&times[i],&best,false))){best=times[i];selected=i;}
        write_recorded_result_00594060(pointer(output),selected,states[selected],best.low,best.high,columns[selected],0,0,0);
        --count;times[selected]=maximum;output+=10u;
    }while(count!=0);
    mirror_recorded_result_00594100(pointer(arguments[0]));
}
// NR2003.exe 00594950, 500 bytes. Each source pointer is followed by its live quota word.
void __cdecl merge_recorded_quotas_00594950(void*,std::int32_t,...) {
    using namespace grid_detail;using namespace merge_detail;
    auto* arguments=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    reset_recorded_results_00593fc0(pointer(arguments[0]));
    std::uint8_t used[48]{};const Pair maximum{maximum_low,maximum_high};
    std::int32_t count=0;auto* list=arguments+2;auto source=list[0];
    while(source!=0){
        auto limit=static_cast<std::int32_t>(arguments[1]);
        const auto quota_end=static_cast<std::int32_t>(list[1]+static_cast<std::uint32_t>(count));
        if(quota_end<limit)limit=quota_end;if(limit>48)limit=48;
        if(count<limit){
            auto output=arguments[0]+static_cast<std::uint32_t>(count)*10u;
            auto remaining=count;
            do {
                std::int32_t selected=-1;std::uint32_t column=0xffffffffu;std::uint8_t state=0;Pair best=maximum;
                auto* packed=pointer(source+4u);
                for(std::uint32_t row=0;row<48;++row){
                    const auto identity=recording_byte(address(packed)+5u);
                    if(identity!=0xffu && used[identity]==0){
                        auto* sample=add(packed,0xfffffffcu);
                        if(less(sample_compare(sample,&best))){
                            const auto value=word(packed);const auto fresh_state=recording_byte(address(packed)+4u);
                            __asm {fstp qword ptr best}
                            selected=identity;column=value&0x3ffu;state=fresh_state;
                        }else {__asm fstp st(0)}
                    }
                    packed=add(packed,10);
                }
                if(selected==-1)break;
                write_recorded_result_00594060(pointer(output),selected,state,best.low,best.high,column,0,0,0);
                ++count;++remaining;output+=10u;used[selected]=1;
            }while(remaining<limit);
        }
        source=list[2];list+=2;
    }
    if(count!=0){
        Pair best=maximum;std::uint32_t selected=0xffffffffu,column=0xffffffffu;std::uint8_t state=0;
        auto* packed=pointer(arguments[0]+4u);
        for(std::int32_t i=0;i<count;++i){
            auto* sample=add(packed,0xfffffffcu);
            if(less(merge_detail::compare(sample,&best,true))){
                __asm {mov eax,sample
                    fld dword ptr [eax]}
                state=recording_byte(address(packed)+4u);selected=recording_byte(address(packed)+5u);
                __asm {fstp qword ptr best}
                column=word(packed)&0x3ffu;
            }
            packed=add(packed,10);
        }
        write_recorded_result_00594060(pointer(arguments[0]+0x1e0u),selected,state,best.low,best.high,column,0,0,0);
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
