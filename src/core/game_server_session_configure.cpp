#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_configure.h"
#include "protected_integer_lifecycle.h"
#include "protected_integer_pool.h"
#include "game_main.h"
#include "random.h"
#include "task_clock_math.h"
#include "network/context_protected_values.h"

namespace nr2003::core {
namespace {
using U=std::uint32_t;
template<class T=U> volatile T& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<U>(p)+offset);
}
void write_integer(void* record,void* check,volatile U* scratch,const volatile U* input) {
    session_xor_bytes_005a5820(record,nullptr,const_cast<U*>(scratch),check,&integer_mask_00f7211c,4);
    auto* encoded=word<void*>(record);
    const auto decoded=*scratch;
    const auto actual=word(encoded);
    if (decoded!=actual) {
        U fault;
        do {
            fault=static_cast<U>(rdtsc_005cfcfc());
            network::protected_fault_00f7212c=fault;
        } while (fault==0);
    }
    if ((static_cast<U>(rdtsc_005cfcfc())&0x3fu)==0) {
        auto* key=word<void*>(record,8);
        refill_integer_key_005a5bf0(key,4);
    }
    auto* key=word<void*>(record,8);
    encoded=word<void*>(record);
    session_xor_bytes_005a5820(record,nullptr,encoded,const_cast<const U*>(input),key,4);
    encoded=word<void*>(record);
    check=word<void*>(record,4);
    session_xor_bytes_005a5820(record,nullptr,check,&integer_mask_00f7211c,encoded,4);
    if ((static_cast<U>(rdtsc_005cfcfc())&0x3ffu)==0) {
        auto* old=word<void*>(record,8);
        word<void*>(record,8)=relocate_integer_cell_005a5970(record,nullptr,old);
    }
    if ((static_cast<U>(rdtsc_005cfcfc())&0x1ffu)==0) {
        auto* old=word<void*>(record);
        word<void*>(record)=relocate_integer_cell_005a5970(record,nullptr,old);
    }
    if ((static_cast<U>(rdtsc_005cfcfc())&0x7ffu)==0) {
        auto* old=word<void*>(record,4);
        word<void*>(record,4)=relocate_integer_cell_005a5970(record,nullptr,old);
    }
}
void __cdecl configure_packet(void* object,volatile U* incoming,volatile U* packet) {
    auto* profile=reinterpret_cast<void*>(*incoming);
    packet[1]=word(profile,0x54);
    auto* record=reinterpret_cast<std::uint8_t*>(object)+0x128;
    void* lock_address=static_cast<std::uint8_t*>(record)+12;
    __asm {push lock_address
        call network::lock_protected_005f5890}
    auto* check=word<void*>(record,4);
    __asm add esp,4
    write_integer(record,check,packet,packet+1);
    __asm {push lock_address
        call network::unlock_protected_005f58a0}
    packet[0]=(word(profile,0x48)>>1)&1;
    auto* variant=reinterpret_cast<std::uint8_t*>(object)+0x2bc;
    lock_address=variant+12;
    __asm {push lock_address
        call network::lock_protected_005f5890}
    check=word<void*>(variant,4);
    __asm add esp,8
    write_integer(variant,check,packet+1,packet);
    __asm {push lock_address
        call network::unlock_protected_005f58a0}
    packet[0]=word(profile,0x58);
    record=reinterpret_cast<std::uint8_t*>(object)+0xb0;
    lock_address=static_cast<std::uint8_t*>(record)+12;
    __asm {push lock_address
        call network::lock_protected_005f5890}
    check=word<void*>(record,4);
    __asm add esp,8
    write_integer(record,check,packet+1,packet);
    __asm {push lock_address
        call network::unlock_protected_005f58a0
        push lock_address
        call network::lock_protected_005f5890}
    auto* key=word<void*>(record,8);
    auto* encoded=word<void*>(record);
    __asm add esp,8
    session_xor_bytes_005a5820(record,nullptr,const_cast<U*>(packet+1),encoded,key,4);
    __asm {push lock_address
        call network::unlock_protected_005f58a0}
    const auto mode=packet[1];
    __asm add esp,4
    auto* destination=reinterpret_cast<std::uint8_t*>(object)+0xdc;
    const auto* value=session_engine_values_006f6f64+mode*4u;
    __asm {push value
        mov ecx,destination
        call network::store_protected_float_0051c3f0
        fstp st(0)}
    profile=reinterpret_cast<void*>(*incoming);
    *incoming=word<std::uint8_t>(profile,0x5c);
    __asm {
        mov ebx,incoming
        mov esi,object
        fild dword ptr [ebx]
        mov eax,lock_address
        push eax
        fsub dword ptr [session_configuration_level_origin_006efe7c]
        fmul dword ptr [session_configuration_level_scale_006f53b8]
        fstp dword ptr [esi+108h]
        call network::lock_protected_005f5890
    }
    key=word<void*>(record,8);
    encoded=word<void*>(record);
    __asm add esp,4
    session_xor_bytes_005a5820(record,nullptr,const_cast<U*>(incoming),encoded,key,4);
    __asm {push lock_address
        call network::unlock_protected_005f58a0}
    const auto current_mode=*incoming;
    __asm add esp,4
    const bool biased=static_cast<std::int32_t>(current_mode)<2 && load_integer_record_005a57f0(variant)==0;
    __asm {mov esi,object
        fld dword ptr [esi+108h]}
    if (biased) {__asm fadd dword ptr [session_engine_level_bias_006f6f84]}
    __asm fstp dword ptr [esi+10Ch]
    const auto heading=word(profile,0x4c);
    packet[2]=0;
    packet[1]=(heading>>26)&7;
    destination=reinterpret_cast<std::uint8_t*>(object)+0x260;
    __asm {mov ebx,packet
        mov eax,incoming
        fild qword ptr [ebx+4]
        push eax
        mov ecx,destination
        fmul dword ptr [session_configuration_heading_scale_006f6f80]
        fstp dword ptr [eax]
        call network::store_protected_float_0051c3f0
        fstp st(0)}
    *incoming=word<std::uint8_t>(profile,0x5d);
    __asm {mov ebx,incoming
        mov esi,object
        mov ecx,destination
        fild dword ptr [ebx]
        fmul qword ptr [session_configuration_speed_scale_006ef7b0]
        fstp dword ptr [esi+114h]
        call load_session_float_0054fb50
        fst dword ptr [esi+110h]
        fld dword ptr [session_engine_track_value_00bdbcf8]
        fsub st(0),st(1)
        mov edx,[esi+2B8h]
        push edx
        fcos
        fmul dword ptr [esi+114h]
        fchs
        fstp dword ptr [esi+118h]
        fld dword ptr [session_engine_track_value_00bdbcf8]
        fsub st(0),st(1)
        fsin
        fmul dword ptr [esi+114h]
        fchs
        fstp dword ptr [esi+11Ch]}
    word(object,0x154)=word(profile,0x40);
    __asm fstp st(0)
    const auto selected=load_integer_record_005a57f0(record);
    const auto sequence=word(profile,0x40);
    packet[2]=0;
    packet[1]=selected+sequence;
    destination=reinterpret_cast<std::uint8_t*>(object)+0xdc;
    __asm {mov ebx,packet
        mov eax,incoming
        mov ecx,destination
        fild qword ptr [ebx+4]
        fstp dword ptr [eax]
        call load_session_float_0054fb50
        mov ebx,incoming
        mov esi,object
        fadd dword ptr [ebx]
        fadd dword ptr [esi+110h]
        fadd dword ptr [esi+10Ch]
        fadd dword ptr [esi+108h]
        fadd dword ptr [esi+114h]
        call ftol_006c5018
        push eax
        call seed_random_005f5650
        mov esi,object
        push dword ptr [esi+2B8h]
        call random_uniform_005f56b0
        fmul qword ptr [session_configuration_random_scale_006ed050]
        add esp,0Ch
        call ftol_006c5018
        mov ebx,incoming
        mov [ebx],eax
        push ebx
        mov ecx,object
        add ecx,84h
        call SessionEngineInteger::store_005a5620
        mov ecx,object
        call load_session_float_0054fb50
        push ecx
        mov ecx,object
        add ecx,2Ch
        fstp dword ptr [esp]
        call load_session_float_0054fb50
        fmul dword ptr [session_engine_response_input_006f6f7c]
        push ecx
        fstp dword ptr [esp]
        mov esi,object
        push dword ptr [esi+10Ch]
        call session_engine_response_005a3ba0
        mov esi,object
        fstp dword ptr [esi+124h]
        add esp,0Ch}
}
}

// Main 005A3C00, 1,275 bytes. Retain the twelve-byte scratch and actual public word.
__declspec(naked) void ServerSessionConfiguration::apply_005a3c00(const void*) {
    __asm {
        sub esp,0Ch
        lea eax,[esp+10h]
        mov edx,esp
        push edx
        push eax
        push ecx
        call configure_packet
        add esp,0Ch
        add esp,0Ch
        ret 4
    }
}
}
