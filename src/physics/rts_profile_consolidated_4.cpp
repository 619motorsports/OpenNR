#include "rts_ptr32_compat.h"
#include "rts_profile_heap_backends.h"
#include <intrin.h>

// === src/physics/rts_profile_allocate_old_slot.cpp ===
namespace nr::physics {

// RTS 1001E2C5..1001E3E8, 292 bytes. Keep both original argument homes live during the scans.
__declspec(noinline) void* __cdecl rts_profile_allocate_old_slot_1001e2c5(void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word page = homes[0];
    const Word requested = homes[2];
    const Word cached_free = *reinterpret_cast<const volatile Word*>(page + 4u);
    const Word original = *reinterpret_cast<const volatile Word*>(page);
    const Word end = page + 0xF8u;
    homes[0] = end;
    if (cached_free >= requested) {
        const Word next = original + requested;
        *reinterpret_cast<volatile std::uint8_t*>(original) = static_cast<std::uint8_t>(requested);
        if (next < end) {
            auto* cursor_field = reinterpret_cast<volatile Word*>(page);
            *cursor_field = *cursor_field + requested;
            auto* free_field = reinterpret_cast<volatile Word*>(page + 4u);
            *free_field = *free_field - requested;
        } else {
            auto* free_field = reinterpret_cast<volatile Word*>(page + 4u);
            const Word previous = *free_field;
            *free_field = previous & 0u;
            *reinterpret_cast<volatile Word*>(page) = page + 8u;
        }
        return reinterpret_cast<void*>((original + 8u) * 16u - page * 15u);
    }
    Word cursor = original;
    const Word tail = cached_free + original;
    if (*reinterpret_cast<const volatile std::uint8_t*>(tail) != 0) cursor = tail;
    if (cursor + requested < end) {
        do {
            const auto marker = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
            if (marker == 0) {
                Word scan = cursor + 1u;
                Word length = 1;
                while (*reinterpret_cast<const volatile std::uint8_t*>(scan) == 0) {
                    ++scan;
                    ++length;
                }
                if (length >= requested) {
                    const Word next = cursor + requested;
                    if (next < homes[0]) {
                        *reinterpret_cast<volatile Word*>(page) = next;
                        *reinterpret_cast<volatile Word*>(page + 4u) = length - requested;
                    } else {
                        auto* free_field = reinterpret_cast<volatile Word*>(page + 4u);
                        const Word previous = *free_field;
                        *free_field = previous & 0u;
                        *reinterpret_cast<volatile Word*>(page) = page + 8u;
                    }
                    *reinterpret_cast<volatile std::uint8_t*>(cursor) = static_cast<std::uint8_t>(requested);
                    return reinterpret_cast<void*>((cursor + 8u) * 16u - page * 15u);
                }
                if (cursor == original) {
                    *reinterpret_cast<volatile Word*>(page + 4u) = length;
                } else {
                    homes[1] = homes[1] - length;
                    if (homes[1] < requested) return nullptr;
                }
                cursor = scan;
            } else {
                cursor += marker;
            }
        } while (cursor + requested < homes[0]);
    }
    Word wrapped = page + 8u;
    while (wrapped < original) {
        if (wrapped + requested >= homes[0]) return nullptr;
        const auto marker = *reinterpret_cast<const volatile std::uint8_t*>(wrapped);
        if (marker == 0) {
            Word scan = wrapped + 1u;
            Word length = 1;
            while (*reinterpret_cast<const volatile std::uint8_t*>(scan) == 0) {
                ++scan;
                ++length;
            }
            if (length >= requested) {
                const Word next = wrapped + requested;
                if (next < homes[0]) {
                    *reinterpret_cast<volatile Word*>(page) = next;
                    *reinterpret_cast<volatile Word*>(page + 4u) = length - requested;
                } else {
                    auto* free_field = reinterpret_cast<volatile Word*>(page + 4u);
                    const Word previous = *free_field;
                    *free_field = previous & 0u;
                    *reinterpret_cast<volatile Word*>(page) = page + 8u;
                }
                *reinterpret_cast<volatile std::uint8_t*>(wrapped) = static_cast<std::uint8_t>(requested);
                return reinterpret_cast<void*>((wrapped + 8u) * 16u - page * 15u);
            }
            homes[1] = homes[1] - length;
            if (homes[1] < requested) return nullptr;
            wrapped = scan;
        } else {
            wrapped += marker;
        }
    }
    return nullptr;
}

}

// === src/physics/rts_profile_small_heap_free.cpp ===
namespace nr::physics {

#pragma runtime_checks("", off)
#pragma optimize("", off)
// RTS 1001CECF, 809 bytes. Public pointer homes remain live through coalescing and compaction.
void __cdecl rts_profile_small_heap_free_1001cecf(void*, void*) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    const U captured_header=home[0];
    const U block=home[1];
    const U heap=*reinterpret_cast<volatile U*>(captured_header+0x10u);
    const U memory=*reinterpret_cast<volatile U*>(captured_header+0xcu);
    const U group=(block-memory)>>15;
    const U bins=heap+group*0x204u+0x144u;
    U free_block=block-4u;
    U size=*reinterpret_cast<volatile U*>(free_block)-1u;
    if(size&1u)return;
    U next=free_block+size;
    const U next_size=*reinterpret_cast<volatile U*>(next);
    const U previous_size=*reinterpret_cast<volatile U*>(free_block-4u);
    home[1]=next;
    if((next_size&1u)==0) {
        U old_bin=static_cast<U>(static_cast<std::int32_t>(next_size)>>4)-1u;
        if(old_bin>0x3fu)old_bin=0x3fu;
        const U previous=*reinterpret_cast<volatile U*>(next+4u);
        if(previous==*reinterpret_cast<volatile U*>(next+8u)) {
            const U mask=~(0x80000000u>>(old_bin&31u));
            *reinterpret_cast<volatile U*>(heap+group*4u+(old_bin<32u?0x44u:0xc4u))&=mask;
            auto* counter=reinterpret_cast<volatile std::uint8_t*>(heap+old_bin+4u);
            const auto after=static_cast<std::uint8_t>(*counter-1u);
            *counter=after;
            if(after==0) {
                const U header=home[0];
                *reinterpret_cast<volatile U*>(header+(old_bin<32u?0u:4u))&=mask;
            }
            next=home[1];
        }
        U following=*reinterpret_cast<volatile U*>(next+8u);
        U preceding=*reinterpret_cast<volatile U*>(next+4u);
        size+=next_size;
        *reinterpret_cast<volatile U*>(following+4u)=preceding;
        next=home[1];
        preceding=*reinterpret_cast<volatile U*>(next+4u);
        following=*reinterpret_cast<volatile U*>(next+8u);
        *reinterpret_cast<volatile U*>(preceding+8u)=following;
    }
    U bin=static_cast<U>(static_cast<std::int32_t>(size)>>4)-1u;
    if(bin>0x3fu)bin=0x3fu;
    const U previous_flag=previous_size&1u;
    U previous_bin;
    if(previous_flag==0) {
        free_block-=previous_size;
        previous_bin=static_cast<U>(static_cast<std::int32_t>(previous_size)>>4)-1u;
        home[1]=free_block;
        if(previous_bin>0x3fu)previous_bin=0x3fu;
        size+=previous_size;
        bin=static_cast<U>(static_cast<std::int32_t>(size)>>4)-1u;
        if(bin>0x3fu)bin=0x3fu;
        if(previous_bin!=bin) {
            const U old_bin=previous_bin;
            U node=home[1];
            const U previous=*reinterpret_cast<volatile U*>(node+4u);
            if(previous==*reinterpret_cast<volatile U*>(node+8u)) {
            const U mask=~(0x80000000u>>(old_bin&31u));
            *reinterpret_cast<volatile U*>(heap+group*4u+(old_bin<32u?0x44u:0xc4u))&=mask;
            auto* counter=reinterpret_cast<volatile std::uint8_t*>(heap+old_bin+4u);
            const auto after=static_cast<std::uint8_t>(*counter-1u);
            *counter=after;
            if(after==0) {
                const U header=home[0];
                *reinterpret_cast<volatile U*>(header+(old_bin<32u?0u:4u))&=mask;
            }
            }
            node=home[1];
            U following=*reinterpret_cast<volatile U*>(node+8u);
            U preceding=*reinterpret_cast<volatile U*>(node+4u);
            *reinterpret_cast<volatile U*>(following+4u)=preceding;
            node=home[1];
            preceding=*reinterpret_cast<volatile U*>(node+4u);
            following=*reinterpret_cast<volatile U*>(node+8u);
            *reinterpret_cast<volatile U*>(preceding+8u)=following;
        }
        free_block=home[1];
    } else {
        previous_bin=home[0];
    }
    if(previous_flag!=0||previous_bin!=bin) {
        const U list=bins+bin*8u;
        const U first=*reinterpret_cast<volatile U*>(list+4u);
        *reinterpret_cast<volatile U*>(free_block+4u)=first;
        *reinterpret_cast<volatile U*>(free_block+8u)=list;
        *reinterpret_cast<volatile U*>(list+4u)=free_block;
        U first_again=*reinterpret_cast<volatile U*>(free_block+4u);
        *reinterpret_cast<volatile U*>(first_again+8u)=free_block;
        first_again=*reinterpret_cast<volatile U*>(free_block+4u);
        if(first_again==*reinterpret_cast<volatile U*>(free_block+8u)) {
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
    }
    *reinterpret_cast<volatile U*>(free_block)=size;
    *reinterpret_cast<volatile U*>(free_block+size-4u)=size;
    auto* live=reinterpret_cast<volatile U*>(bins);
    const U after=*live-1u;
    *live=after;
    if(after!=0)return;
    auto* unused_home=reinterpret_cast<volatile U*>(&rts_profile_small_heap_unused_10059238);
    auto* group_home=reinterpret_cast<volatile U*>(&rts_profile_small_heap_group_1005922c);
    auto* count_home=reinterpret_cast<volatile U*>(&rts_profile_small_heap_count_1005923c);
    auto* entries_home=reinterpret_cast<volatile U*>(&rts_profile_small_heap_entries_10059240);
    U unused=*unused_home;
    if(unused!=0) {
        U old_group=*group_home;
        const auto release=VirtualFree;
        const U address=(old_group<<15)+*reinterpret_cast<volatile U*>(unused+0xcu);
        release(reinterpret_cast<void*>(address),0x8000u,0x4000u);
        old_group=*group_home;
        unused=*unused_home;
        *reinterpret_cast<volatile U*>(unused+8u)|=0x80000000u>>(old_group&31u);
        unused=*unused_home;
        old_group=*group_home;
        U old_heap=*reinterpret_cast<volatile U*>(unused+0x10u);
        *reinterpret_cast<volatile U*>(old_heap+old_group*4u+0xc4u)&=0u;
        unused=*unused_home;
        old_heap=*reinterpret_cast<volatile U*>(unused+0x10u);
        auto* counter=reinterpret_cast<volatile std::uint8_t*>(old_heap+0x43u);
        *counter=static_cast<std::uint8_t>(*counter-1u);
        unused=*unused_home;
        old_heap=*reinterpret_cast<volatile U*>(unused+0x10u);
        if(*reinterpret_cast<volatile std::uint8_t*>(old_heap+0x43u)==0) {
            *reinterpret_cast<volatile U*>(unused+4u)&=0xfffffffeu;
            unused=*unused_home;
        }
        if(*reinterpret_cast<volatile U*>(unused+8u)==0xffffffffu) {
            const U reserved=*reinterpret_cast<volatile U*>(unused+0xcu);
            release(reinterpret_cast<void*>(reserved),0,0x8000u);
            unused=*unused_home;
            const U old_memory=*reinterpret_cast<volatile U*>(unused+0x10u);
            const HANDLE owner=*reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
            HeapFree(owner,0,reinterpret_cast<void*>(old_memory));
            const U count=*count_home;
            const U entries=*entries_home;
            unused=*unused_home;
            const U bytes=count*20u-unused+entries-20u;
            rts_profile_move_bytes_1001f3a0(reinterpret_cast<void*>(unused),reinterpret_cast<const void*>(unused+20u),bytes);
            const U original_header=home[0];
            *count_home-=1u;
            if(original_header>*unused_home)home[0]-=20u;
            const U current_entries=*entries_home;
            *reinterpret_cast<volatile U*>(&rts_profile_small_heap_cursor_10059230)=current_entries;
        }
    }
    const U current_header=home[0];
    *group_home=group;
    *unused_home=current_header;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)
