#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_shutdown.h"
#include "protected_integer_lifecycle.h"
#include "protected_integer_pool.h"

namespace nr2003::core {
namespace {
using U=std::uint32_t;
template<class T=U> volatile T& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<U>(p)+offset);
}
void* next_key_after_delete(void* record,void* next_record) {
    auto* lock_address=static_cast<std::uint8_t*>(record)+12;
    network::destroy_protected_lock_005f5880(lock_address);
    return next_record?word<void*>(next_record,8):nullptr;
}
void* release_upper_float(void* record,void* next_record,U* key) {
    auto* pool=&network::protected_pool_00f6eafc;
    network::free_protected_cell_004f69a0(pool,nullptr,key);
    auto* encoded=word<U*>(record);
    network::free_protected_cell_004f69a0(pool,nullptr,encoded);
    auto* check=word<U*>(record,4);
    network::free_protected_cell_004f69a0(pool,nullptr,check);
    return next_key_after_delete(record,next_record);
}
void destroy_engine(std::uint8_t* object) {
    auto* integers=&integer_pool_00f6eaf0;
    auto* key=word<U*>(object,0x2c4);
    free_integer_cell_005a5cd0(integers,nullptr,key);
    auto* encoded=word<U*>(object,0x2bc);
    free_integer_cell_005a5cd0(integers,nullptr,encoded);
    auto* check=word<U*>(object,0x2c0);
    free_integer_cell_005a5cd0(integers,nullptr,check);
    key=static_cast<U*>(next_key_after_delete(object+0x2bc,object+0x28c));
    key=static_cast<U*>(release_upper_float(object+0x28c,object+0x260,key));
    key=static_cast<U*>(release_upper_float(object+0x260,object+0x234,key));
    key=static_cast<U*>(release_upper_float(object+0x234,object+0x208,key));
    key=static_cast<U*>(release_upper_float(object+0x208,object+0x1dc,key));
    key=static_cast<U*>(release_upper_float(object+0x1dc,object+0x1b0,key));
    key=static_cast<U*>(release_upper_float(object+0x1b0,object+0x184,key));
    release_upper_float(object+0x184,nullptr,key);
    destroy_session_float_record_0054f880(object+0x158);
    destroy_integer_record_005a5350(object+0x128);
    destroy_session_protected_fields_005a4eb0(object);
}
}

// Main 005A3410, 534 bytes, including the final jump to the six-record base cleanup.
void __cdecl destroy_alternate_session_engine_005a3410() {
    destroy_engine(alternate_session_engine_00e0b728);
}
// Main 005A3660, 534 bytes. The second callback has the same complete field sequence.
void __cdecl destroy_primary_session_engine_005a3660() {
    destroy_engine(server_session_engine_00e0ba38);
}

// Main 005A3400, 12 bytes. Preserve the entire exit-registration result.
std::int32_t __cdecl register_alternate_session_exit_005a3400() {
    return register_exit_006c4f40(destroy_alternate_session_engine_005a3410);
}
// Main 005A3650, 12 bytes.
std::int32_t __cdecl register_primary_session_exit_005a3650() {
    return register_exit_006c4f40(destroy_primary_session_engine_005a3660);
}
// Main 005A33E0, 10 bytes. Register only after the full constructor returns.
std::int32_t __cdecl start_alternate_session_engine_005a33e0() {
    initialize_alternate_session_engine_005a33f0();
    return register_alternate_session_exit_005a3400();
}
// Main 005A3630, 10 bytes.
std::int32_t __cdecl start_primary_session_engine_005a3630() {
    initialize_primary_session_engine_005a3640();
    return register_primary_session_exit_005a3650();
}
}
