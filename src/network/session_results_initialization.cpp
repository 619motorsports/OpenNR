#include "session_results_initialization.h"
#include "recording_grid_internal.h"
#include "communication.h"
#include "core/session_result_ranks.h"
#include "core/interface_startup.h"
#include "core/game_server_model_prepare.h"
#include "core/game_server_receive.h"
#include "core/game_server_phases.h"
#include "core/game_server_session_transition.h"
#include "physics/model_wear.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;
namespace session_initialize_detail {
void clear_words(void* object,std::uint32_t offset,std::uint32_t count) {
    for (std::uint32_t i=0;i<count;++i) word(object,offset+i*4u)=0;
}
std::uint32_t query(void* object,std::uint32_t slot) {
    using Query=std::uint32_t (__thiscall*)(void*);
    const auto table=word(object);
    return reinterpret_cast<Query>(word(pointer(table),slot))(object);
}
void __cdecl reset_results(void* object,void* cursor) {
    for (std::uint32_t i=0;i<9;++i) {
        reset_recorded_results_00593fc0(add(object,0x2cu+i*0x208u));
        recording_byte(address(object)+0x1274u+i)=0;
    }
    recording_byte(address(object)+0x10327u)=0;
    word(cursor)=0;
    auto* iterator=reinterpret_cast<std::uint8_t**>(cursor);
    if (next_state_context_005c2db0(iterator)) {
        do {
            if (context_mode_005c2d20(static_cast<std::uint8_t*>(pointer(word(cursor))))!=1) {
                recording_byte(address(object)+0x10327u)=1;
                recording_byte(address(object)+0x1286u)=1;
                return;
            }
        } while (next_state_context_005c2db0(iterator));
    }
    recording_byte(address(object)+0x1286u)=1;
}
void __cdecl register_models(void* object,void* cursor,bool default_mode) {
    word(cursor)=0;
    while (nr::physics::next_enabled_model_004f5f70(reinterpret_cast<void**>(cursor))) {
        auto* model=pointer(word(cursor));
        const auto table=word(object);
        const auto mode=default_mode ? (address(model)&0xffffff00u)|
            ((recording_byte(address(model)+0x1234u)>>1)&1u) : 0u;
        const auto identity=word(model,0x5b2u);
        using Allocate=std::uint32_t (__thiscall*)(void*,std::uint32_t,std::uint32_t);
        reinterpret_cast<Allocate>(word(pointer(table),0x58u))(object,identity,mode);
    }
}
void __cdecl reset(void* object,void* cursor) {
    static_cast<SessionResults*>(object)->reset_results_00539730();
    reinterpret_cast<RecordedGridView*>(add(object,0x10332u))->clear_00543410();
    clear_words(object,0x29276u,108);
    clear_words(object,0x29426u,12);
    static_cast<core::StartupModelFields*>(object)->initialize_0053a460();
    register_models(object,cursor,false);
}
// Retain the raw first-query pointer above AL while the second query sees its pending word.
__declspec(naked) void __cdecl fill_rows(void*,void*) {
    __asm {
        push esi
        push edi
        mov esi,[esp+0ch]
        mov edi,[esp+10h]
        mov edx,[esi]
        mov ecx,esi
        call dword ptr [edx+54h]
        mov al,[eax+4eh]
        mov edx,[esi]
        and al,1
        mov ecx,esi
        push eax
        call dword ptr [edx+54h]
        xor ecx,ecx
        mov cl,[eax+65h]
        push ecx
        push edi
        call fill_missing_recorded_rows_00594be0
        add esp,0ch
        pop edi
        pop esi
        ret
    }
}
void __cdecl initialize(void* object,void* scratch) {
    static_cast<SessionResults*>(object)->reset_clocks_005397e0();
    auto index=core::game_server_session_index_00509990();
    if (static_cast<std::int32_t>(index)<=static_cast<std::int32_t>(word(core::server_interface_session_0074c6f4))) {
        word(scratch)=address(object)+0x29276u+index*48u;
        auto row=address(object)+0x2cu+index*0x208u;
        do {
            recording_byte(address(object)+0x1274u+index)=0;
            reset_recorded_results_00593fc0(pointer(row));
            clear_words(pointer(word(scratch)),0,12);
            const auto next=word(scratch)+48u;
            const auto end=word(core::server_interface_session_0074c6f4);
            ++index;row+=0x208u;
            word(scratch)=next;
            if (static_cast<std::int32_t>(index)>static_cast<std::int32_t>(end)) break;
        } while (true);
    }
    index=0;
    if (static_cast<std::int32_t>(core::game_server_session_index_00509990())>0) {
        auto current=address(object)+0x29276u;
        word(scratch)=current;
        auto row=address(object)+0x21au;
        do {
            if (recording_byte(address(object)+0x1274u+index)==0) {
                recording_byte(address(object)+0x1274u+index)=1;
                reset_recorded_results_00593fc0(pointer(row-0x1eeu));
                word(pointer(row-4u))=index;
                if (index==core::game_server_session_index_00509990())
                    word(pointer(row))=core::game_server_session_mode_005099a0();
                else word(pointer(row))=0;
                clear_words(pointer(current),0,12);
            }
            current=word(scratch)+48u;
            ++index;row+=0x208u;
            word(scratch)=current;
        } while (static_cast<std::int32_t>(index)<static_cast<std::int32_t>(core::game_server_session_index_00509990()));
    }
    const auto session=query(object,0x34u);
    if (static_cast<std::int32_t>(session)>first_race_session_00539b80()) {
        if (reinterpret_cast<core::ServerModelStatus*>(object)->flag_00539850()!=0) {
            reinterpret_cast<RecordedGridView*>(add(object,0x10332u))->clear_00543410();
            clear_words(object,0x29426u,12);
            return;
        }
        auto* output=reinterpret_cast<core::ModelPrepareInterface*>(object)->rows_00539880();
        reset_recorded_results_00593fc0(output);
        word(output,0x1eau)=8;
        word(output,0x1eeu)=query(object,0x38u);
        fill_rows(object,output);
        recording_byte(address(object)+0x127cu)=1;
    } else recording_byte(address(object)+0x127cu)=0;
    clear_words(object,0x293f6u,12);
    reinterpret_cast<RecordedGridView*>(add(object,0x10332u))->clear_00543410();
    clear_words(object,0x29426u,12);
}
}
// Main 00539730, 151 bytes. Keep the return-adjacent cursor at the native entry.
__declspec(naked) void __thiscall SessionResults::reset_results_00539730() {
    __asm {
        push ecx
        push ebx
        push ebp
        mov ebp,ecx
        push esi
        push edi
        lea eax,[esp+10h]
        push eax
        push ebp
        call session_initialize_detail::reset_results
        add esp,8
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret
    }
}
// Main 005397E0, 67 bytes.
void __thiscall SessionResults::reset_clocks_005397e0() {
    word(this,0x1c)=0;word(this,0x20)=0;
    word(this,0x0c)=0;word(this,0x10)=0;
    word(this,0x24)=0;word(this,0x28)=0;word(this,4)=0;
    word(this,8)=0x40000000u;
    word(this,0x14)=0;word(this,0x18)=0x40000000u;
    recording_byte(address(this)+0x127du)=0;
    word(this,0x127eu)=word(core::model_weight_selection_00bdbd00);
    word(this,0x1282u)=word(core::model_prepare_direction_00bddde0);
}
// Main 00539AF0, 122 bytes. The model iterator owns the original S-4 word.
__declspec(naked) void __thiscall SessionResults::reset_00539af0() {
    __asm {
        push ecx
        push esi
        push edi
        mov esi,ecx
        lea eax,[esp+8]
        push eax
        push esi
        call session_initialize_detail::reset
        add esp,8
        pop edi
        pop esi
        pop ecx
        ret
    }
}
// Main 00539BC0, 408 bytes. Preserve the original mutable scratch word.
__declspec(naked) void __thiscall SessionResults::initialize_00539bc0() {
    __asm {
        push ecx
        push ebx
        push ebp
        push esi
        push edi
        mov esi,ecx
        lea eax,[esp+10h]
        push eax
        push esi
        call session_initialize_detail::initialize
        add esp,8
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret
    }
}
// Main 00539B80, 60 bytes. Counts are signed; session kinds are 16-bit values at stride eight.
std::int32_t __cdecl first_race_session_00539b80() {
    std::uint32_t index=0;
    if (static_cast<std::int32_t>(core::game_server_session_count_005099d0())>0) {
        do {
            const auto kind=*reinterpret_cast<volatile std::uint16_t*>(address(core::game_server_session_00bebd38)+0x6bu+index*8u);
            if (kind==5 || kind==6) break;
            ++index;
        } while (static_cast<std::int32_t>(index)<static_cast<std::int32_t>(core::game_server_session_count_005099d0()));
    }
    return static_cast<std::int32_t>(index)<static_cast<std::int32_t>(core::game_server_session_count_005099d0()) ? static_cast<std::int32_t>(index) : -1;
}
}
