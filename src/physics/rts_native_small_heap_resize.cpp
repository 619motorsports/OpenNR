#include "rts_ptr32_compat.h"
#include "rts_native_heap_resize.h"
#include <intrin.h>

namespace nr::physics {

#pragma runtime_checks("", off)
#pragma optimize("", off)
// RTS 1001D6AD, 758 bytes. Native argument words also hold fragment and counter work values.
std::int32_t __cdecl rts_resize_small_block_1001d6ad(void*, void*, std::uint32_t) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U captured_header=home[0];
    const U requested=home[2];
    const U block=home[1];
    const U rounded=(requested+0x17u)&0xfffffff0u;
    const U memory=*reinterpret_cast<volatile U*>(captured_header+0xcu);
    const U heap=*reinterpret_cast<volatile U*>(captured_header+0x10u);
    const U group=(block-memory)>>15;
    const U bins=heap+group*0x204u+0x144u;
    const U old_size=*reinterpret_cast<volatile U*>(block-4u)-1u;
    home[2]=old_size;
    const U next=block+old_size-4u;
    const U next_size=*reinterpret_cast<volatile U*>(next);
    if(static_cast<std::int32_t>(rounded)>static_cast<std::int32_t>(old_size)) {
        if(next_size&1u)return 0;
        if(static_cast<std::int32_t>(rounded)>static_cast<std::int32_t>(next_size+old_size))return 0;
        U bin=static_cast<U>(static_cast<std::int32_t>(next_size)>>4)-1u;
        if(bin>0x3fu)bin=0x3fu;
        const U previous=*reinterpret_cast<volatile U*>(next+4u);
        if(previous==*reinterpret_cast<volatile U*>(next+8u)) {
            const U mask=~(0x80000000u>>(bin&31u));
            *reinterpret_cast<volatile U*>(heap+group*4u+(bin<32u?0x44u:0xc4u))&=mask;
            auto* counter=reinterpret_cast<volatile std::uint8_t*>(heap+bin+4u);
            const auto after=static_cast<std::uint8_t>(*counter-1u);
            *counter=after;
            if(after==0) {
                const U header=home[0];
                *reinterpret_cast<volatile U*>(header+(bin<32u?0u:4u))&=mask;
            }
        }
        U following=*reinterpret_cast<volatile U*>(next+8u);
        U preceding=*reinterpret_cast<volatile U*>(next+4u);
        *reinterpret_cast<volatile U*>(following+4u)=preceding;
        preceding=*reinterpret_cast<volatile U*>(next+4u);
        following=*reinterpret_cast<volatile U*>(next+8u);
        *reinterpret_cast<volatile U*>(preceding+8u)=following;
        const U remaining=next_size+home[2]-rounded;
        U allocation_pointer;
        if(static_cast<std::int32_t>(remaining)>0) {
            bin=static_cast<U>(static_cast<std::int32_t>(remaining)>>4)-1u;
            const U pointer=home[1];
            const U fragment=pointer+rounded-4u;
            if(bin>0x3fu)bin=0x3fu;
            home[2]=bins+bin*8u;
            const U first=*reinterpret_cast<volatile U*>(bins+bin*8u+4u);
            *reinterpret_cast<volatile U*>(fragment+4u)=first;
            const U list=home[2];
            *reinterpret_cast<volatile U*>(fragment+8u)=list;
            *reinterpret_cast<volatile U*>(list+4u)=fragment;
            U first_again=*reinterpret_cast<volatile U*>(fragment+4u);
            *reinterpret_cast<volatile U*>(first_again+8u)=fragment;
            first_again=*reinterpret_cast<volatile U*>(fragment+4u);
            if(first_again==*reinterpret_cast<volatile U*>(fragment+8u)) {
            const auto before=*reinterpret_cast<volatile std::uint8_t*>(heap+bin+4u);
            *reinterpret_cast<volatile std::uint8_t*>(nr::physics::rts_ptr_to_u32(home)+11u)=before;
            *reinterpret_cast<volatile std::uint8_t*>(heap+bin+4u)=static_cast<std::uint8_t>(before+1u);
            const U bit=0x80000000u>>(bin&31u);
            if(*reinterpret_cast<volatile std::uint8_t*>(nr::physics::rts_ptr_to_u32(home)+11u)==0) {
                const U header=home[0];
                *reinterpret_cast<volatile U*>(header+(bin<32u?0u:4u))|=bit;
            }
            *reinterpret_cast<volatile U*>(heap+group*4u+(bin<32u?0x44u:0xc4u))|=bit;
            }
            allocation_pointer=home[1];
            const U free_block=allocation_pointer+rounded-4u;
            *reinterpret_cast<volatile U*>(free_block)=remaining;
            *reinterpret_cast<volatile U*>(free_block+remaining-4u)=remaining;
        } else {
            allocation_pointer=home[1];
        }
        *reinterpret_cast<volatile U*>(allocation_pointer-4u)=rounded+1u;
        *reinterpret_cast<volatile U*>(allocation_pointer+rounded-8u)=rounded+1u;
        return 1;
    }
    if(rounded==old_size)return 1;
    const U pointer=home[1];
    home[2]-=rounded;
    *reinterpret_cast<volatile U*>(pointer-4u)=rounded+1u;
    U fragment=pointer+rounded-4u;
    U remaining=home[2];
    home[1]=fragment;
    *reinterpret_cast<volatile U*>(fragment-4u)=rounded+1u;
    U bin=static_cast<U>(static_cast<std::int32_t>(remaining)>>4)-1u;
    if(bin>0x3fu)bin=0x3fu;
    if((next_size&1u)==0) {
        bin=static_cast<U>(static_cast<std::int32_t>(next_size)>>4)-1u;
        if(bin>0x3fu)bin=0x3fu;
        const U previous=*reinterpret_cast<volatile U*>(next+4u);
        if(previous==*reinterpret_cast<volatile U*>(next+8u)) {
            const U mask=~(0x80000000u>>(bin&31u));
            *reinterpret_cast<volatile U*>(heap+group*4u+(bin<32u?0x44u:0xc4u))&=mask;
            auto* counter=reinterpret_cast<volatile std::uint8_t*>(heap+bin+4u);
            const auto after=static_cast<std::uint8_t>(*counter-1u);
            *counter=after;
            if(after==0) {
                const U header=home[0];
                *reinterpret_cast<volatile U*>(header+(bin<32u?0u:4u))&=mask;
            }
            fragment=home[1];
        }
        U following=*reinterpret_cast<volatile U*>(next+8u);
        U preceding=*reinterpret_cast<volatile U*>(next+4u);
        *reinterpret_cast<volatile U*>(following+4u)=preceding;
        preceding=*reinterpret_cast<volatile U*>(next+4u);
        following=*reinterpret_cast<volatile U*>(next+8u);
        *reinterpret_cast<volatile U*>(preceding+8u)=following;
        remaining=home[2]+next_size;
        home[2]=remaining;
        bin=static_cast<U>(static_cast<std::int32_t>(remaining)>>4)-1u;
        if(bin>0x3fu)bin=0x3fu;
    }
    const U list=bins+bin*8u;
    const U first=*reinterpret_cast<volatile U*>(list+4u);
    *reinterpret_cast<volatile U*>(fragment+4u)=first;
    *reinterpret_cast<volatile U*>(fragment+8u)=list;
    *reinterpret_cast<volatile U*>(list+4u)=fragment;
    U first_again=*reinterpret_cast<volatile U*>(fragment+4u);
    *reinterpret_cast<volatile U*>(first_again+8u)=fragment;
    first_again=*reinterpret_cast<volatile U*>(fragment+4u);
    if(first_again==*reinterpret_cast<volatile U*>(fragment+8u)) {
            const auto before=*reinterpret_cast<volatile std::uint8_t*>(heap+bin+4u);
            *reinterpret_cast<volatile std::uint8_t*>(nr::physics::rts_ptr_to_u32(home)+7u)=before;
            *reinterpret_cast<volatile std::uint8_t*>(heap+bin+4u)=static_cast<std::uint8_t>(before+1u);
            const U bit=0x80000000u>>(bin&31u);
            if(*reinterpret_cast<volatile std::uint8_t*>(nr::physics::rts_ptr_to_u32(home)+7u)==0) {
                const U header=home[0];
                *reinterpret_cast<volatile U*>(header+(bin<32u?0u:4u))|=bit;
            }
            *reinterpret_cast<volatile U*>(heap+group*4u+(bin<32u?0x44u:0xc4u))|=bit;
    }
    const U size=home[2];
    *reinterpret_cast<volatile U*>(fragment)=size;
    *reinterpret_cast<volatile U*>(fragment+size-4u)=size;
    return 1;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
