#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_initialize.h"
#include "protected_integer_lifecycle.h"
#include "protected_integer_pool.h"
#include "network/context_protocol.h"
#include "network/context_protected_values.h"
#include <intrin.h>

namespace nr2003::core {
namespace {
using U=std::uint32_t;
template<class T=U> volatile T& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<U>(p)+offset);
}
void initialize_integer(void* record) {
    initialize_integer_storage_005a5880();
    word<U*>(record,8)=allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0);
    word<U*>(record)=allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0);
    word<U*>(record,4)=allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0);
    auto* key=word<void*>(record,8);
    refill_integer_key_005a5bf0(key,4);
    key=word<void*>(record,8);
    auto* encoded=word<void*>(record);
    __asm {push 4
        push offset integer_mask_00f7211c}
    word(encoded)=word(key);
    encoded=word<void*>(record);
    auto* check=word<void*>(record,4);
    __asm {push encoded
        push check
        mov ecx,record
        call session_xor_bytes_005a5820}
    auto* lock_address=static_cast<std::uint8_t*>(record)+12;
    __asm {push 20h
        push lock_address
        call network::initialize_protected_lock_005f5870
        add esp,8}
}
void initialize_float(void* record) {
    network::initialize_protected_storage_004f67d0(record);
    word<U*>(record,8)=network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc);
    word<U*>(record)=network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc);
    word<U*>(record,4)=network::allocate_protected_cell_004f6900(&network::protected_pool_00f6eafc);
    auto* key=word<void*>(record,8);
    network::refill_key_004f68c0(record,nullptr,key,4);
    key=word<void*>(record,8);
    auto* encoded=word<void*>(record);
    __asm {push 4
        push offset network::protected_mask_00f72118}
    word(encoded)=word(key);
    encoded=word<void*>(record);
    auto* check=word<void*>(record,4);
    __asm {push encoded
        push check
        mov ecx,record
        call network::xor_bytes_00425e80}
    auto* lock_address=static_cast<std::uint8_t*>(record)+12;
    __asm {push 20h
        push lock_address
        call network::initialize_protected_lock_005f5870
        add esp,8}
}
}

// Main 005A38B0, 745 bytes. Every final setter receives the original public word.
__declspec(noinline) void* ServerSessionInitializer::construct_005a38b0(U) {
    auto* home=static_cast<volatile U*>(_AddressOfReturnAddress())+1;
    auto* object=reinterpret_cast<std::uint8_t*>(this);
    initialize_session_float_record_004f6320(object);
    initialize_session_float_record_004f6320(object+0x2c);
    initialize_session_float_record_004f6320(object+0x58);
    initialize_integer_record_005a5110(object+0x84);
    initialize_integer_record_005a5110(object+0xb0);
    initialize_session_float_record_004f6320(object+0xdc);
    initialize_integer(object+0x128);
    initialize_float(object+0x158);
    initialize_float(object+0x184);
    initialize_float(object+0x1b0);
    initialize_session_float_record_004f6320(object+0x1dc);
    initialize_session_float_record_004f6320(object+0x208);
    initialize_session_float_record_004f6320(object+0x234);
    initialize_session_float_record_004f6320(object+0x260);
    initialize_session_float_record_004f6320(object+0x28c);
    word(object,0x2b8)=*home;
    initialize_integer_record_005a5110(object+0x2bc);
    __asm {mov eax,home
        push eax}
    word(object,0x108)=0x41d55555;
    word(object,0x10c)=0x425aaaab;
    word(object,0x110)=0;
    word(object,0x114)=0;
    *home=0x3e99999a;
    __asm {mov ecx,object
        call network::store_protected_float_0051c3f0
        fstp st(0)
        mov eax,home
        push eax}
    *home=0x41ef5c29;
    __asm {mov ecx,object
        add ecx,2Ch
        call network::store_protected_float_0051c3f0
        fstp st(0)
        mov eax,home
        push eax}
    *home=0;
    __asm {mov ecx,object
        add ecx,58h
        call network::store_protected_float_0051c3f0}
    *home=1;
    __asm {mov eax,home
        push eax
        mov ecx,object
        add ecx,0B0h
        fstp st(0)
        call SessionEngineInteger::store_005a5620
        mov eax,home
        push eax}
    *home=0;
    __asm {mov ecx,object
        add ecx,84h
        call SessionEngineInteger::store_005a5620
        mov eax,home
        push eax}
    *home=0;
    __asm {mov ecx,object
        add ecx,2BCh
        call SessionEngineInteger::store_005a5620}
    return object;
}

// Main 005A33F0, 13 bytes.
__declspec(naked) void __cdecl initialize_alternate_session_engine_005a33f0() {
    __asm {push 1
        mov ecx,offset alternate_session_engine_00e0b728
        call ServerSessionInitializer::construct_005a38b0
        ret}
}
// Main 005A3640, 13 bytes.
__declspec(naked) void __cdecl initialize_primary_session_engine_005a3640() {
    __asm {push 0
        mov ecx,offset server_session_engine_00e0ba38
        call ServerSessionInitializer::construct_005a38b0
        ret}
}
}
