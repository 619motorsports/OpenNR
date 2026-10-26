#include "rts_profile_heap_backends.h"
#include <intrin.h>

namespace nr::physics {

#pragma runtime_checks("", off)
#pragma optimize("", off)
// RTS 1001E0BD, 520 bytes. Keep each request snapshot and the native zero-count fill call.
void* __cdecl rts_profile_old_heap_allocate_1001e0bd(std::uint32_t) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    auto* current=reinterpret_cast<volatile U*>(&rts_profile_old_current_1002ef40);
    U region=*current;
    U requested=0;
    for (;;) {
        const U memory=*reinterpret_cast<volatile U*>(region+0x10u);
        if(memory!=0xffffffffu) {
            U slot=*reinterpret_cast<volatile U*>(region+8u);
            const U index=static_cast<U>(static_cast<std::int32_t>(slot-region-0x18u)>>3);
            U page=(index<<12)+memory;
            if(slot<region+0x2018u) {
                do {
                    const U available=*reinterpret_cast<volatile U*>(slot);
                    requested=home[0];
                    if(static_cast<std::int32_t>(available)>=static_cast<std::int32_t>(requested)&&
                        *reinterpret_cast<volatile U*>(slot+4u)>requested) {
                        void* const result=rts_profile_allocate_old_slot_1001e2c5(reinterpret_cast<void*>(page),available,requested);
                        if(result) {
                            *current=region;
                            *reinterpret_cast<volatile U*>(slot)-=requested;
                            *reinterpret_cast<volatile U*>(region+8u)=slot;
                            return result;
                        }
                        *reinterpret_cast<volatile U*>(slot+4u)=requested;
                    }
                    slot+=8u;
                    page+=0x1000u;
                } while(slot<region+0x2018u);
            } else {
                requested=home[0];
            }
            const U stop=*reinterpret_cast<volatile U*>(region+8u);
            page=*reinterpret_cast<volatile U*>(region+0x10u);
            slot=region+0x18u;
            while(slot<stop) {
                const U available=*reinterpret_cast<volatile U*>(slot);
                if(static_cast<std::int32_t>(available)>=static_cast<std::int32_t>(requested)&&
                    *reinterpret_cast<volatile U*>(slot+4u)>requested) {
                    void* const result=rts_profile_allocate_old_slot_1001e2c5(reinterpret_cast<void*>(page),available,requested);
                    if(result) {
                        *current=region;
                        *reinterpret_cast<volatile U*>(slot)-=requested;
                        *reinterpret_cast<volatile U*>(region+8u)=slot;
                        return result;
                    }
                    *reinterpret_cast<volatile U*>(slot+4u)=requested;
                }
                page+=0x1000u;
                slot+=8u;
            }
        } else {
            requested=home[0];
        }
        region=*reinterpret_cast<volatile U*>(region);
        if(region==*current)break;
    }
    const U sentinel=reinterpret_cast<U>(rts_profile_old_region_1002cf20);
    region=sentinel;
    for (;;) {
        if(*reinterpret_cast<volatile U*>(region+0x10u)!=0xffffffffu&&
            *reinterpret_cast<volatile U*>(region+0xcu)!=0)break;
        region=*reinterpret_cast<volatile U*>(region);
        if(region==sentinel) {
            const U added=reinterpret_cast<U>(rts_profile_initialize_old_region_1001ddc5());
            if(!added)return nullptr;
            const U memory=*reinterpret_cast<volatile U*>(added+0x10u);
            *reinterpret_cast<volatile std::uint8_t*>(memory+8u)=static_cast<std::uint8_t>(requested);
            const U next=memory+requested+8u;
            *current=added;
            *reinterpret_cast<volatile U*>(memory)=next;
            *reinterpret_cast<volatile U*>(memory+4u)=0xf0u-requested;
            *reinterpret_cast<volatile U*>(added+0x18u)-=requested&0xffu;
            return reinterpret_cast<void*>(memory+0x100u);
        }
    }
    const U first=*reinterpret_cast<volatile U*>(region+0xcu);
    U pages=0;
    const U index=static_cast<U>(static_cast<std::int32_t>(first-region-0x18u)>>3);
    const U memory=(index<<12)+*reinterpret_cast<volatile U*>(region+0x10u);
    U probe=first;
    while(*reinterpret_cast<volatile U*>(probe)==0xffffffffu) {
        if(static_cast<std::int32_t>(pages)>=0x10)break;
        probe+=8u;
        ++pages;
    }
    const U bytes=pages<<12;
    if(reinterpret_cast<U>(VirtualAlloc(reinterpret_cast<void*>(memory),bytes,0x1000u,4u))!=memory)return nullptr;
    rts_profile_fill_bytes_1001e930(reinterpret_cast<void*>(memory),static_cast<std::int32_t>(bytes),0);
    U slot=first;
    if(static_cast<std::int32_t>(pages)>0) {
        U page=memory;
        do {
            *reinterpret_cast<volatile std::uint8_t*>(page+0xf8u)|=0xffu;
            *reinterpret_cast<volatile U*>(page)=page+8u;
            *reinterpret_cast<volatile U*>(page+4u)=0xf0u;
            *reinterpret_cast<volatile U*>(slot)=0xf0u;
            *reinterpret_cast<volatile U*>(slot+4u)=0xf1u;
            page+=0x1000u;
            slot+=8u;
        } while(--pages);
    }
    *current=region;
    while(slot<region+0x2018u) {
        if(*reinterpret_cast<volatile U*>(slot)==0xffffffffu)break;
        slot+=8u;
    }
    *reinterpret_cast<volatile U*>(region+0xcu)=slot<region+0x2018u?slot:0;
    const U size=home[0];
    *reinterpret_cast<volatile std::uint8_t*>(memory+8u)=static_cast<std::uint8_t>(size);
    *reinterpret_cast<volatile U*>(region+8u)=first;
    *reinterpret_cast<volatile U*>(first)-=size;
    *reinterpret_cast<volatile U*>(memory+4u)-=size;
    *reinterpret_cast<volatile U*>(memory)=memory+size+8u;
    return reinterpret_cast<void*>(memory+0x100u);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
