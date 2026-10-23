#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_advance_internal.h"

namespace nr2003::core {
using namespace session_advance_detail;

// The twelve-byte native scratch and original public output homes belong to the outer entry.
static void __cdecl advance_engine_packet(void* object,volatile U* incoming,volatile U* packet) {
    U state;
    {
        void* lock_address=reinterpret_cast<std::uint8_t*>(object)+0x134;
        __asm {push lock_address
            call network::lock_protected_005f5890}
        auto* key=word<U*>(object,0x130);
        auto* encoded=word<U*>(object,0x128);
        __asm push lock_address
        const auto left=word(encoded),right=word(key);
        state=left^right;
        __asm {call network::unlock_protected_005f58a0
            add esp,8}
    }
    if (state==1) return;
    __asm {
        mov esi,object
        push dword ptr [esi + 2B8h]
        call random_integer_005f5670
        mov ebx,packet
        mov [ebx + 8],eax
    }
    U mode;
    {
        void* lock_address=reinterpret_cast<std::uint8_t*>(object)+0xbc;
        __asm {push lock_address
            call network::lock_protected_005f5890}
        auto* encoded=word<U*>(object,0xb0);
        auto* key=word<U*>(object,0xb8);
        __asm push lock_address
        const auto left=word(encoded),right=word(key);
        mode=left^right;
        __asm call network::unlock_protected_005f58a0
    }
    {
        void* lock_address=reinterpret_cast<std::uint8_t*>(object)+0xe8;
        __asm {push lock_address
            call network::lock_protected_005f5890}
        auto* key=word<U*>(object,0xe4);
        auto* encoded=word<U*>(object,0xdc);
        __asm push lock_address
        const auto left=word(encoded),right=word(key);
        packet[1]=left^right;
        __asm call network::unlock_protected_005f58a0
    }
    __asm {
        mov esi,object
        mov eax,[esi + 154h]
        mov edx,[esi + 2B8h]
        add eax,mode
        push edx
        mov ebx,packet
        mov [ebx],eax
        fild dword ptr [ebx]
        fadd dword ptr [ebx + 4]
        call ftol_006c5018
        push eax
        call seed_random_005f5650
    }
    const auto high=incoming[2],low=incoming[1],session=incoming[0];
    __asm add esp,1Ch
    update_session_direction_005a4690(object,nullptr,session,low,high);
    const auto track=incoming[3];
    update_session_level_005a4b10(object,nullptr,session,low,high,track);
    {
        void* lock_address=reinterpret_cast<std::uint8_t*>(object)+0xbc;
        __asm {push lock_address
            call network::lock_protected_005f5890}
        auto* key=word<U*>(object,0xb8);
        auto* encoded=word<U*>(object,0xb0);
        __asm push lock_address
        const auto left=word(encoded),right=word(key);
        mode=left^right;
        __asm {call network::unlock_protected_005f58a0
            add esp,8}
    }
    bool biased=false;
    if (static_cast<std::int32_t>(mode)<2) {
        void* lock_address=reinterpret_cast<std::uint8_t*>(object)+0x2c8;
        __asm {push lock_address
            call network::lock_protected_005f5890}
        auto* key=word<U*>(object,0x2c4);
        auto* encoded=word<U*>(object,0x2bc);
        __asm push lock_address
        const auto left=word(encoded),right=word(key);
        biased=(left^right)==0;
        __asm {call network::unlock_protected_005f58a0
            add esp,8}
    }
    __asm {mov esi,object
        fld dword ptr [esi + 108h]}
    if (biased) {__asm fadd dword ptr [session_engine_level_bias_006f6f84]}
    __asm fstp dword ptr [esi + 10Ch]
    void* first_lock=reinterpret_cast<std::uint8_t*>(object)+0xc;
    __asm {push first_lock
        call network::lock_protected_005f5890}
    auto* first_key=word<U*>(object,8);
    auto* first_encoded=word<U*>(object);
    __asm add esp,4
    network::xor_bytes_00425e80(object,nullptr,const_cast<U*>(incoming),first_encoded,first_key,4);
    __asm {push first_lock
        call network::unlock_protected_005f58a0}
    void* second_record=reinterpret_cast<std::uint8_t*>(object)+0x2c;
    void* second_lock=reinterpret_cast<std::uint8_t*>(second_record)+0xc;
    __asm {push second_lock
        call network::lock_protected_005f5890}
    auto* second_key=word<U*>(second_record,8);
    auto* second_encoded=word<U*>(second_record);
    __asm add esp,8
    network::xor_bytes_00425e80(second_record,nullptr,const_cast<U*>(incoming+3),second_encoded,second_key,4);
    __asm {
        push second_lock
        call network::unlock_protected_005f58a0
        mov ebx,incoming
        fld dword ptr [ebx + 0Ch]
        mov edx,[ebx]
        mov esi,object
        mov eax,[esi + 10Ch]
        fmul dword ptr [session_engine_response_input_006f6f7c]
        add esp,4
        push edx
        push ecx
        fstp dword ptr [esp]
        push eax
        call session_engine_response_005a3ba0
        mov ecx,[esi + 2B8h]
        mov ebx,packet
        mov edx,[ebx + 8]
        fstp dword ptr [esi + 124h]
        push ecx
        push edx
        call seed_random_005f5650
        add esp,14h
    }
}

// Main 005A4CC0, 491 bytes. Both byte-XOR calls write the actual original arguments.
__declspec(naked) void ServerStepEngine::advance_005a4cc0(U,double,void*) {
    __asm {
        sub esp,0Ch
        lea eax,[esp + 10h]
        mov edx,esp
        push edx
        push eax
        push ecx
        call advance_engine_packet
        add esp,0Ch
        add esp,0Ch
        ret 10h
    }
}
}
