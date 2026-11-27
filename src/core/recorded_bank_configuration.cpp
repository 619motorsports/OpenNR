#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "recorded_model_activation.h"
#include "protected_integer_lifecycle_internal.h"
#include "game_main.h"
#include "game_server_session_advance.h"
#include "game_server_track_initialize.h"
#include "game_server_track_controller.h"
#include "crt_curve_math.h"
#include "platform_input.h"
#include "model_row_condition.h"
#include "network/context_protocol.h"
#include "network/session_protected_double.h"
#include "network/record_controller_phase.h"
#include "network/discovery_configuration.h"
#include "physics/track_coordinates.h"
#include "physics/track_initialization.h"
#include "physics/track_edges.h"
#include "physics/track_surface_population.h"
#include "menus/sound_curves.h"
#include <initializer_list>

namespace nr2003::core {
// Main 0074FD74 is a file-backed writable cell.
std::uint32_t recorded_bank_step_0074fd74 = 0x3b638e39;

// Use the existing views for operands shared with other functions.
extern const std::uint8_t recorded_bank_constant_006ecfe8[];
using network::preparation_literal_006f0e78;
using integer_lifecycle_detail::word;
using U=std::uint32_t;
using nr::physics::track_one_006e97d8;
using nr::physics::track_constant_006e9808;
using nr::physics::track_edge_constant_006ea668;
using nr::physics::surface_eighth_006f4614;
using network::discovery_minimum_interval_006e9804;
using menus::exponential_curve_negative_one_006ea4a8;

namespace {
// Main x87 operands, stored at the width used by each instruction.
const std::uint32_t recorded_bank_constant_006ee580 = 0x41b00000;
const std::uint64_t recorded_bank_constant_006ef6d0 = 0x3fd0000000000000;
const std::uint32_t recorded_bank_constant_006f58a0 = 0x42652ee1;
const std::uint32_t recorded_bank_constant_006f58e0 = 0x3983126f;
const std::uint32_t recorded_bank_constant_006f58e8 = 0x41fb3333;

void write_bank_field(void* field,volatile U* scratch,const volatile U* input,bool inline_check,bool inline_refill) {
    network::lock_protected_005f5890(reinterpret_cast<std::uint8_t*>(field)+12);
    if(inline_check) {
        auto* checked=word<U*>(field,4);
        const U mask=*static_cast<volatile U*>(&network::protected_mask_00f72118);
        *scratch=word<U>(checked)^mask;
    } else network::xor_bytes_00425e80(field,nullptr,const_cast<U*>(scratch),word<U*>(field,4),&network::protected_mask_00f72118,4);
    const U decoded=*scratch;
    if(decoded!=word<U>(word<U*>(field))) {
        U sample;
        do {
            sample=static_cast<U>(rdtsc_005cfcfc());
            network::protected_fault_00f7212c=sample;
        } while(sample==0);
    }
    if((static_cast<U>(rdtsc_005cfcfc())&0x3fu)==0) {
        auto* key=word<U*>(field,8);
        if(inline_refill)word(key)=static_cast<U>(rdtsc_005cfcfc());
        else network::refill_key_004f68c0(field,nullptr,key,4);
    }
    auto* key=word<U*>(field,8);
    auto* encoded=word<U*>(field);
    network::xor_bytes_00425e80(field,nullptr,encoded,const_cast<const U*>(input),key,4);
    encoded=word<U*>(field);
    auto* checked=word<U*>(field,4);
    network::xor_bytes_00425e80(field,nullptr,checked,&network::protected_mask_00f72118,encoded,4);
    const U offsets[]={8,0,4},masks[]={0x3ff,0x1ff,0x7ff};
    for(U index=0;index<3;++index)if((static_cast<U>(rdtsc_005cfcfc())&masks[index])==0) {
        auto* previous=word<void*>(field,offsets[index]);
        auto* next=network::relocate_protected_0051c5d0(field,nullptr,previous);
        word<void*>(field,offsets[index])=next;
    }
    network::unlock_protected_005f58a0(reinterpret_cast<std::uint8_t*>(field)+12);
}
}

// Main 0054C1C0, 2,281 bytes. Keep actual public scratch homes and unrounded x87 operations.
void __fastcall configure_recorded_bank_0054c1c0(void* object,void*,U,U) {
    volatile U* homes;
    __asm {
        lea eax,[ebp+8]
        mov homes,eax
    }
    auto* record=static_cast<std::uint8_t*>(object);
    word(record,0x6c)=homes[0];
    const U bank=homes[1];
    auto* table=word<std::uint8_t**>(track_initial_banks_00734368);
    word<void*>(record,0x70)=table[bank];
    table=word<std::uint8_t**>(track_initial_banks_00734368);
    auto* source=table[bank]+0x24;
    for(U index=0;index<27;++index)word(record,index*4)=word<U>(source,index*4);
    homes[1]=0;
    // The second word of the live Main environment record is at 00E0B834.
    if(static_cast<std::uint16_t>(network::selected_double_mode_0055a690())==7 && network::record_controller_stage_0055a730()<4) {
        __asm {
            fld dword ptr [model_row_view_00e0b830 + 4]
            fadd dword ptr [recorded_bank_constant_006ee580]
        }
    } else {
        __asm {
            fld dword ptr [model_row_view_00e0b830 + 4]
            fadd dword ptr [track_initial_power_scale_006ea68c]
        }
    }
    __asm {
        fadd dword ptr [session_engine_response_bias_006ee350]
        mov eax,homes
        fstp dword ptr [eax+4]
    }
    const U zero=0;
    write_bank_field(record+0x74,homes,&zero,true,true);
    write_bank_field(record+0xa0,homes,&zero,true,false);
    word(record,0xcc)=0x3f800000;
    word(record,0xd0)=0x3f800000;
    write_bank_field(record+0x160,homes,homes+1,true,false);
    write_bank_field(record+0x18c,homes,homes+1,false,true);
    write_bank_field(record+0x1b8,homes,homes+1,false,false);
    write_bank_field(record+0x1e4,homes,homes+1,false,false);
    network::store_protected_float_0051c3f0(record+0x210,nullptr,reinterpret_cast<const float*>(const_cast<U*>(homes+1)));
    network::store_protected_float_0051c3f0(record+0x23c,nullptr,reinterpret_cast<const float*>(const_cast<U*>(homes+1)));
    word<std::uint8_t>(record,0xa38)=0;
    homes[0]=0x43938000;
    network::store_protected_float_0051c3f0(record+0x26c,nullptr,reinterpret_cast<const float*>(const_cast<U*>(homes)));
    word(record,0x2f4)=0xc1fb3333;
    word(record,0x2f8)=0x40a00000;
    word(record,0x2fc)=0x139;
    homes[0]=0;
    for(U index=0;index<0x13b;++index) {
        auto* output=record+0x300+index*4;
        __asm {
            mov edx,homes
            fild dword ptr [edx]
            fmul dword ptr [input_span_threshold_006e9824]
            fsub dword ptr [recorded_bank_constant_006f58e8]
            fabs
            fmul qword ptr [track_edge_constant_006ea668]
            mov eax,record
            fld dword ptr [eax+20h]
            call crt_x87_pow_006c5c40
            fadd dword ptr [track_one_006e97d8]
            mov edx,homes
            inc dword ptr [edx]
            fdivr dword ptr [track_one_006e97d8]
            mov ecx,output
            fstp dword ptr [ecx]
        }
    }
    word(record,0x300)=word<U>(record,0x304);
    word(record,0x7e4)=word<U>(record,0x7e8);
    word(record,0x7ec)=0;
    word(record,0x7f0)=0x3e800000;
    word(record,0x7f4)=0x1b;
    homes[0]=0;
    for(U index=0;index<0x1d;++index) {
        auto* output=record+0x7f8+index*4;
        __asm {
            mov edx,homes
            fild dword ptr [edx]
            inc dword ptr [edx]
            fmul dword ptr [discovery_minimum_interval_006e9804]
            fadd dword ptr [track_one_006e97d8]
            fldlg2
            fxch st(1)
            fyl2x
            mov eax,record
            fmul dword ptr [eax+28h]
            fadd dword ptr [track_one_006e97d8]
            mov ecx,output
            fstp dword ptr [ecx]
        }
    }
    word(record,0x864)=word<U>(record,0x868);
    word(record,0x86c)=0;
    word(record,0x870)=0x3e800000;
    word(record,0x874)=0x1b;
    homes[0]=0;
    for(U index=0;index<0x1d;++index) {
        auto* output=record+0x878+index*4;
        __asm {
            mov edx,homes
            fild dword ptr [edx]
            inc dword ptr [edx]
            fmul dword ptr [discovery_minimum_interval_006e9804]
            fld dword ptr [exponential_curve_negative_one_006ea4a8]
            mov eax,record
            fdiv dword ptr [eax+24h]
            fmulp st(1),st(0)
            fldl2e
            fmulp st(1),st(0)
            fld st(0)
            frndint
            fxch st(1)
            fsub st(0),st(1)
            f2xm1
            fld1
            faddp st(1),st(0)
            fscale
            fstp st(1)
            mov ecx,output
            fstp dword ptr [ecx]
        }
    }
    word(record,0x8e4)=word<U>(record,0x8e8);
    word(record,0x8ec)=0;
    word(record,0x8f0)=0x41000000;
    word(record,0x8f4)=0x1b;
    homes[0]=0;
    for(U index=0;index<0x1d;++index) {
        auto* output=record+0x8f8+index*4;
        __asm {
            mov edx,homes
            fild dword ptr [edx]
            inc dword ptr [edx]
            fmul dword ptr [surface_eighth_006f4614]
            fsubr dword ptr [track_one_006e97d8]
            fldl2e
            fmulp st(1),st(0)
            fld st(0)
            frndint
            fxch st(1)
            fsub st(0),st(1)
            f2xm1
            fld1
            faddp st(1),st(0)
            fscale
            fstp st(1)
            fld dword ptr [recorded_bank_constant_006f58a0]
            mov eax,record
            fmul dword ptr [eax+38h]
            fmul dword ptr [model_row_view_006f58e4]
            fmulp st(1),st(0)
            mov ecx,output
            fstp dword ptr [ecx]
        }
    }
    word(record,0x964)=word<U>(record,0x968);
    word(record,0x96c)=0;
    word(record,0x970)=0x3a83126f;
    word(record,0x974)=0x1b;
    double base;
    __asm {
        fld qword ptr [recorded_bank_constant_006ecfe8]
        mov eax,record
        fld dword ptr [eax+30h]
        call crt_x87_pow_006c5c40
        fstp qword ptr base
        fld qword ptr [recorded_bank_constant_006ecfe8]
        mov eax,record
        fld dword ptr [eax+30h]
        fsub qword ptr [track_constant_006e9808]
        call crt_x87_pow_006c5c40
        mov eax,record
        fmul dword ptr [eax+30h]
        fld qword ptr [recorded_bank_constant_006ecfe8]
        fmul st(0),st(1)
        mov edx,homes
        mov dword ptr [edx],3
        fsubr qword ptr base
        fstp dword ptr [eax+978h]
        fld qword ptr [track_edge_constant_006ea668]
        fmul st(0),st(1)
        fsubr qword ptr base
        fstp dword ptr [eax+97ch]
        fmul qword ptr [recorded_bank_constant_006ef6d0]
        fsubr qword ptr base
        fstp dword ptr [eax+980h]
    }
    for(U index=3;index<0x1d;++index) {
        auto* output=record+0x978+index*4;
        __asm {
            mov edx,homes
            fild dword ptr [edx]
            fmul dword ptr [preparation_literal_006f0e78]
            fmul dword ptr [recorded_bank_constant_006f58e0]
            mov eax,record
            fld dword ptr [eax+30h]
            call crt_x87_pow_006c5c40
            mov ecx,output
            fstp dword ptr [ecx]
            mov edx,homes
            inc dword ptr [edx]
        }
    }
    word(record,0x9e4)=word<U>(record,0x9e8);
    __asm {
        fld dword ptr [recorded_bank_step_0074fd74]
        mov eax,record
        fdiv dword ptr [eax+2ch]
        mov edx,homes
        fstp dword ptr [edx]
    }
    network::store_protected_float_0051c3f0(record+0xdc,nullptr,reinterpret_cast<const float*>(const_cast<U*>(homes)));
    __asm {
        fld dword ptr [track_one_006e97d8]
        mov eax,record
        fdiv dword ptr [eax+3ch]
        mov edx,homes
        fstp dword ptr [edx]
    }
    network::store_protected_float_0051c3f0(record+0x108,nullptr,reinterpret_cast<const float*>(const_cast<U*>(homes)));
}
}
