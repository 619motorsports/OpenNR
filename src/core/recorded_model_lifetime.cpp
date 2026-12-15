#include "../platform/ptr32.h"
#include "recorded_model_startup.h"
#include "protected_integer_lifecycle_internal.h"
#include "background_double_pool_return.h"
#include "crt_startup.h"
#include "network/recording_playback_reset.h"
#include "network/session_protected_double.h"
#include "network/session_transition.h"
#include <intrin.h>

#pragma intrinsic(_InterlockedIncrement,_InterlockedDecrement)

namespace nr2003::core {
using integer_lifecycle_detail::word;
using U=std::uint32_t;

// Keep captured state outside public argument homes.
#pragma optimize("", off)

// Main 00401F80, 49 bytes. Capture public words before any destructor callback.
__declspec(noinline) void __stdcall destroy_object_array_00401f80(void* storage,U stride,U count,void* destructor) {
    volatile U remaining=count,step=stride;
#ifndef _WIN32
    auto* cursor=static_cast<std::uint8_t*>(storage)+static_cast<std::size_t>(step)*remaining;
    if (static_cast<std::int32_t>(remaining-1u)<0) return;
    using Destroy=void (__thiscall*)(void*);
    Destroy const callback=reinterpret_cast<Destroy>(destructor);
    do {
        cursor-=step;
        callback(cursor);
    } while (--remaining!=0);
#else
    volatile U cursor=nr::platform::ptr_to_u32(storage)+step*remaining;
    if (static_cast<std::int32_t>(remaining-1u)<0) return;
    using Destroy=void (__thiscall*)(void*);
    Destroy const callback=reinterpret_cast<Destroy>(destructor);
    do {
        cursor-=step;
        callback(reinterpret_cast<void*>(cursor));
    } while (--remaining!=0);
#endif
}

// Main 005AABD0, 28 bytes. Success means the increment changed minus one to zero.
std::uint32_t __cdecl try_recorded_pool_lock_005aabd0(void* input) {
    void* volatile address=input;
    return _InterlockedIncrement(static_cast<volatile long*>(address))==0;
}

// Main 005AABF0, eight bytes. Return the captured pointer even if its public word aliases the lock.
void* __cdecl release_recorded_pool_lock_005aabf0(void* input) {
    void* volatile address=input;
    _InterlockedDecrement(static_cast<volatile long*>(address));
    return address;
}

#pragma optimize("", on)

// Main 005AAC00 and 005AAC10 are distinct native one-byte RET0 entries.
__declspec(noinline) void __fastcall prepare_recorded_float_return_005aac00(void*) {}
__declspec(noinline) void __fastcall prepare_recorded_double_return_005aac10(void*) {}

// Main 005AA0D0, 548 bytes. Retain the inline second-field return and its fresh pool reads.
void __cdecl destroy_recorded_storage_005aa0d0() {
    using integer_lifecycle_detail::load_cell;
    for (U remaining=48;remaining!=0;--remaining) {
        auto* record=network::recording_models_00e0c238+(remaining-1u)*0x15b8u;
        network::release_session_object_holder_004ed160(reinterpret_cast<void**>(record+0x13af));
        auto* callback=reinterpret_cast<void*>(&network::release_session_object_holder_004ed160);
        destroy_object_array_00401f80(record+0x11bb,4,4,callback);
        destroy_object_array_00401f80(record+0x11a6,4,4,callback);
        destroy_object_array_00401f80(record+0x1186,4,4,callback);
        prepare_recorded_double_return_005aac10(&network::protected_double_pool_00f6f108);
        return_background_double_cell_0040c120(&network::protected_double_pool_00f6f108,nullptr,load_cell(record,0x520));
        return_background_double_cell_0040c120(&network::protected_double_pool_00f6f108,nullptr,load_cell(record,0x518));
        return_background_double_cell_0040c120(&network::protected_double_pool_00f6f108,nullptr,load_cell(record,0x51c));
        network::destroy_protected_lock_005f5880(record+0x524);

        auto* pool=&network::protected_pool_00f6eafc;
        prepare_recorded_float_return_005aac00(pool);
#ifndef _WIN32
        network::free_protected_cell_004f69a0(pool,nullptr,load_cell(record,0x4e8));
#else
        auto count=word<std::int32_t>(pool,4);
        auto* cell=word<U*>(record,0x4e8);
        U index=0,chosen=0,offset=0;
        std::int32_t minimum=0x600;
        while (static_cast<std::int32_t>(index)<count) {
            auto* address=reinterpret_cast<void*>(word<U>(pool,8)+offset);
            const bool locked=try_recorded_pool_lock_005aabd0(address)!=0;
            auto* buckets=reinterpret_cast<void*>(word<U>(pool,8));
            if (locked && word<std::int32_t>(buckets,offset+4)<minimum) {
                minimum=word<std::int32_t>(buckets,offset+4);
                chosen=index;
            }
            release_recorded_pool_lock_005aabf0(reinterpret_cast<void*>(nr::platform::ptr_to_u32(buckets)+offset));
            count=word<std::int32_t>(pool,4);
            ++index;
            offset+=12;
        }
        U buckets=word<U>(pool,8);
        offset=chosen*12u;
        while (try_recorded_pool_lock_005aabd0(reinterpret_cast<void*>(buckets+offset))==0) {
            buckets=word<U>(pool,8);
            release_recorded_pool_lock_005aabf0(reinterpret_cast<void*>(buckets+offset));
            buckets=word<U>(pool,8);
            chosen=static_cast<U>(static_cast<std::int32_t>(chosen+1u)%word<std::int32_t>(pool,4));
            offset=chosen*12u;
        }
        buckets=word<U>(pool,8);
        const U next=word<U>(reinterpret_cast<void*>(buckets),offset+8);
        word(cell)=next;
        word(reinterpret_cast<void*>(word<U>(pool,8)),offset+8)=nr::platform::ptr_to_u32(cell);
        buckets=word<U>(pool,8);
        const U free_count=word<U>(reinterpret_cast<void*>(buckets),offset+4)+1u;
        word(reinterpret_cast<void*>(buckets),offset+4)=free_count;
        buckets=word<U>(pool,8);
        release_recorded_pool_lock_005aabf0(reinterpret_cast<void*>(buckets+offset));
#endif
        network::free_protected_cell_004f69a0(pool,nullptr,load_cell(record,0x4e0));
        network::free_protected_cell_004f69a0(pool,nullptr,load_cell(record,0x4e4));
        network::destroy_protected_lock_005f5880(record+0x4ec);

        prepare_recorded_float_return_005aac00(pool);
        network::free_protected_cell_004f69a0(pool,nullptr,load_cell(record,0x4b8));
        network::free_protected_cell_004f69a0(pool,nullptr,load_cell(record,0x4b0));
        network::free_protected_cell_004f69a0(pool,nullptr,load_cell(record,0x4b4));
        network::destroy_protected_lock_005f5880(record+0x4bc);
    }
}

// Main 005AA0C0, 12 bytes. Register the actual reverse-array destructor.
std::int32_t __cdecl register_recorded_storage_exit_005aa0c0() {
    return register_exit_006c4f40(destroy_recorded_storage_005aa0d0);
}

// Main 005AA000, ten bytes. Preserve the exit registration result.
std::int32_t __cdecl initialize_recorded_storage_005aa000() {
    initialize_recorded_arrays_005aa010();
    return register_recorded_storage_exit_005aa0c0();
}
}
