#include "protected_integer_pool.h"
#include "game_main.h"
#include "network/context_protocol.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
namespace {
using U=std::uint32_t;
template<class T=U> volatile T& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<U>(p)+offset);
}
void __fastcall store_integer_body(void* object,std::uint8_t* frame) {
    auto* input=reinterpret_cast<volatile U*>(frame+0x1c);
    auto* check=reinterpret_cast<void*>(word<U>(object,4));
    const U mask=*static_cast<volatile U*>(&integer_mask_00f7211c);
    auto* actual=reinterpret_cast<void*>(word<U>(object));
    const U decoded=word(check)^mask;
    word(frame,0x10)=decoded;
    if (word<U>(frame,0x10)!=word<U>(actual)) {
        do {network::protected_fault_00f7212c=static_cast<U>(rdtsc_005cfcfc());}
        while (*static_cast<volatile U*>(&network::protected_fault_00f7212c)==0);
    }
    if ((static_cast<U>(rdtsc_005cfcfc())&0x3f)==0) {
        auto* key=reinterpret_cast<void*>(word<U>(object,8));
        word(key)=static_cast<U>(rdtsc_005cfcfc());
    }
    auto* key=reinterpret_cast<void*>(word<U>(object,8));
    actual=reinterpret_cast<void*>(word<U>(object));
    U value=word(key);
    auto* source=reinterpret_cast<void*>(*input);
    value^=word<U>(source);
    word(actual)=value;
    actual=reinterpret_cast<void*>(word<U>(object));
    const U current_mask=*static_cast<volatile U*>(&integer_mask_00f7211c);
    check=reinterpret_cast<void*>(word<U>(object,4));
    value=word(actual)^current_mask;
    word(check)=value;
    if ((static_cast<U>(rdtsc_005cfcfc())&0x3ff)==0) {
        const auto ready=*static_cast<volatile std::uint8_t*>(&integer_pool_ready_00f72129);
        auto* old=reinterpret_cast<U*>(word<U>(object,8));
        if (!ready) {
            initialize_integer_pool_005a5db0(&integer_pool_00f6eaf0,nullptr,integer_pool_storage_00f6eb08,0x600,5);
            integer_pool_ready_00f72129=1;
            refill_integer_key_005a5bf0(&integer_mask_00f7211c,4);
        }
        const U saved=word(old);
        auto* replacement=allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0);
        free_integer_cell_005a5cd0(&integer_pool_00f6eaf0,nullptr,old);
        word(replacement)=saved;word<U*>(object,8)=replacement;
    }
    if ((static_cast<U>(rdtsc_005cfcfc())&0x1ff)==0) {
        const auto ready=*static_cast<volatile std::uint8_t*>(&integer_pool_ready_00f72129);
        auto* old=reinterpret_cast<U*>(word<U>(object));
        if (!ready) {
            initialize_integer_pool_005a5db0(&integer_pool_00f6eaf0,nullptr,integer_pool_storage_00f6eb08,0x600,5);
            integer_pool_ready_00f72129=1;
            refill_integer_key_005a5bf0(&integer_mask_00f7211c,4);
        }
        const U saved=word(old);
        auto* replacement=allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0);
        free_integer_cell_005a5cd0(&integer_pool_00f6eaf0,nullptr,old);
        word(replacement)=saved;word<U*>(object)=replacement;
    }
    if ((static_cast<U>(rdtsc_005cfcfc())&0x7ff)==0) {
        const auto ready=*static_cast<volatile std::uint8_t*>(&integer_pool_ready_00f72129);
        auto* old=reinterpret_cast<U*>(word<U>(object,4));
        if (!ready) {
            initialize_integer_pool_005a5db0(&integer_pool_00f6eaf0,nullptr,integer_pool_storage_00f6eb08,0x600,5);
            integer_pool_ready_00f72129=1;
            integer_mask_00f7211c=static_cast<U>(rdtsc_005cfcfc());
        }
        const U saved=word(old);
        auto* replacement=allocate_integer_cell_005a5c30(&integer_pool_00f6eaf0);
        free_integer_cell_005a5cd0(&integer_pool_00f6eaf0,nullptr,old);
        word(replacement)=saved;word<U*>(object,4)=replacement;
    }
}
}

// Main 005A5620, 453 bytes. Keep the scratch, lock packet, and late public pointer reads.
__declspec(naked) U __thiscall SessionEngineInteger::store_005a5620(const U*) {
    __asm {
        sub esp,8
        push ebx
        push ebp
        push esi
        mov esi,ecx
        push edi
        lea eax,[esi+0ch]
        push eax
        mov dword ptr [esp+18h],eax
        call network::lock_protected_005f5890
        add esp,4
        mov ecx,esi
        mov edx,esp
        call store_integer_body
        mov eax,[esp+14h]
        push eax
        call network::unlock_protected_005f58a0
        mov ecx,[esp+20h]
        add esp,4
        mov eax,[ecx]
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp,8
        ret 4
    }
}
}
