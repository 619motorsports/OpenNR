#include "recording_session_results.h"
#include "recording_grid_internal.h"
#include "core/game_server.h"
#include "core/game_server_model_prepare.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;
namespace session_result_detail {
std::uint32_t invoke(SessionResults* owner,std::uint32_t slot) {
    std::uint32_t result;
    __asm {mov ecx,owner
        mov eax,[ecx]
        add eax,slot
        call dword ptr [eax]
        mov result,eax}
    return result;
}
void build(SessionResults* owner) {
    // The ten-word result packet grows across actual no-argument virtual callbacks.
    __asm {
        mov ecx,owner
        mov eax,[ecx]
        call dword ptr [eax+44h]
        push eax
        mov ecx,owner
        mov eax,[ecx]
        call dword ptr [eax+54h]
        mov ecx,[eax+4ch]
        shr ecx,9
        and ecx,1
        push ecx
        push 1
        push 04110624dh
        push 0d1eb851fh
        mov ecx,owner
        mov eax,[ecx]
        call dword ptr [eax+3ch]
        push eax
        mov ecx,owner
        mov eax,[ecx]
        call dword ptr [eax+38h]
        push eax
        mov ecx,owner
        mov eax,[ecx]
        call dword ptr [eax+34h]
        push eax
        mov ecx,owner
        mov eax,[ecx]
        call dword ptr [eax+30h]
        push eax
        mov ecx,owner
        mov eax,[ecx]
        call dword ptr [eax+34h]
        push eax
        mov ecx,owner
        call SessionResults::row_00539860
        push eax
        call build_recorded_results_005946b0
        add esp,28h
    }
}
void merge(SessionResults* owner,void* output,volatile std::uint32_t* rows,bool quotas) {
    __asm push 0
    if(quotas){
        __asm {
            mov ecx,owner
            mov eax,[ecx]
            call dword ptr [eax+54h]
            mov eax,[eax+4ch]
            and eax,7fh
            push eax
            mov eax,rows
            push dword ptr [eax+0ch]
            mov ecx,owner
            mov eax,[ecx]
            call dword ptr [eax+54h]
            mov eax,[eax+48h]
            shr eax,23
            and eax,7fh
            push eax
            mov eax,rows
            push dword ptr [eax+8]
            mov ecx,owner
            mov eax,[ecx]
            call dword ptr [eax+54h]
            mov al,[eax+4ah]
            and eax,7fh
            push eax
            mov eax,rows
            push dword ptr [eax+4]
            mov ecx,owner
            mov eax,[ecx]
            call dword ptr [eax+54h]
            mov eax,[eax+48h]
            shr eax,9
            and eax,7fh
            push eax
            mov eax,rows
            push dword ptr [eax]
            mov ecx,owner
            mov eax,[ecx]
            call dword ptr [eax+54h]
            movzx ecx,byte ptr [eax+65h]
            push ecx
            push output
            call merge_recorded_quotas_00594950
            add esp,2ch
        }
    }else {
        __asm {
            mov eax,rows
            push dword ptr [eax+0ch]
            push dword ptr [eax+8]
            push dword ptr [eax+4]
            push dword ptr [eax]
            mov ecx,owner
            mov eax,[ecx]
            call dword ptr [eax+54h]
            movzx ecx,byte ptr [eax+65h]
            push ecx
            push output
            call merge_recorded_best_00594780
            add esp,1ch
        }
    }
}
void fill(SessionResults* owner,void* output) {
    // Preserve the callback's ECX high bytes when the native code changes only CL.
    __asm {
        mov ecx,owner
        mov eax,[ecx]
        call dword ptr [eax+54h]
        mov cl,[eax+4eh]
        and cl,1
        push ecx
        mov ecx,owner
        mov eax,[ecx]
        call dword ptr [eax+54h]
        movzx ecx,byte ptr [eax+65h]
        push ecx
        push output
        call fill_missing_recorded_rows_00594be0
        add esp,0ch
    }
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
