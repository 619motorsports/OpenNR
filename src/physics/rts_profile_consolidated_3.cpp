#include "rts_ptr32_compat.h"
#include "rts_startup_providers.h"
#include "rts_tree_lifecycle.h"
#include "rts_profile_heap_backends.h"
#include <intrin.h>

// === src/physics/rts_profile_restore_defaults.cpp ===
namespace nr::physics {
namespace {

template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

void* end_node(void* tree) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4);
}

void restore(void* value) {
    using Restore = void (__thiscall*)(void*);
#ifndef _WIN32
    std::uint32_t table_token = 0;
    std::memcpy(&table_token, value, sizeof(table_token));
    auto* table = nr::platform::u32_to_ptr<void*>(table_token);
    if (table == nullptr) return;
    reinterpret_cast<Restore>(table[4])(value);
#else
    auto* table = field<void*>(value, 0);
    reinterpret_cast<Restore>(field<void*>(table, 16))(value);
#endif
}

}

// rts.dll 10011FE0, 19 bytes. This distinct native entry receives its node in ECX.
void* __fastcall rts_profile_section_leftmost_10011fe0(void* node) {
    auto* child = field<void*>(node, 8);
    while (child != nullptr) {
        node = child;
        child = field<void*>(node, 8);
    }
    return node;
}

// rts.dll 10010EE0, 385 bytes. Virtual restore calls can change the subsequent native links.
void __cdecl rts_restore_profile_defaults_10010ee0(std::int32_t identifier) {
    if (*reinterpret_cast<volatile std::uint8_t*>(&rts_profiles_initialized_1004ce74) == 0) {
        auto* value = *reinterpret_cast<nr2003::core::SeriesProfileValue* volatile*>(
            rts_profile_deferred_head_10010340());
        if (value == nullptr) return;
        const auto wanted = *reinterpret_cast<volatile std::int32_t*>(&identifier);
        do {
            if (field<std::int32_t>(value, 4) == wanted) restore(value);
#ifndef _WIN32
            value = value->next_value_rts_10002f40();
#else
            value = field<nr2003::core::SeriesProfileValue*>(value, 30);
#endif
        } while (value != nullptr);
        return;
    }
    const auto wanted = *reinterpret_cast<volatile std::int32_t*>(&identifier);
    volatile std::uint32_t key[3];
    key[2] = 0;
    key[1] = static_cast<std::uint32_t>(wanted);
    key[0] = reinterpret_cast<std::uintptr_t>(rts_profile_file_table_10025420);
    auto* tree = rts_profile_file_tree_10010350();
    auto* node = field<void*>(tree, 12);
    void* candidate = nullptr;
    while (node != nullptr) {
        if (field<std::int32_t>(field<void*>(node, 16), 4) < wanted)
            node = field<void*>(node, 12);
        else {
            candidate = node;
            node = field<void*>(node, 8);
        }
    }
    auto** file_slot = reinterpret_cast<void**>(&identifier);
    if (candidate != nullptr && wanted >= field<std::int32_t>(field<void*>(candidate, 16), 4))
        *reinterpret_cast<void* volatile*>(file_slot) = candidate;
    else
        reinterpret_cast<RtsProfileOpaque*>(tree)->tree_end_100124c0(file_slot);
    tree = rts_profile_file_tree_10010350();
    auto* file = *reinterpret_cast<void* volatile*>(file_slot);
    if (file != end_node(tree)) {
        auto* sections = field<void*>(field<void*>(file, 16), 8);
        if (sections != nullptr) {
            auto* root = field<void*>(sections, 12);
            auto* section = root != nullptr ? rts_profile_leftmost_node_100024a0(root) : end_node(sections);
            if (section != end_node(sections)) {
                do {
                    auto* values = field<void*>(field<void*>(section, 16), 8);
                    if (values != nullptr) {
                        root = field<void*>(values, 12);
                        auto* value = root != nullptr ? rts_profile_leftmost_node_100024a0(root) : end_node(values);
                        const auto* end = end_node(values);
                        while (value != end) {
                            restore(field<void*>(field<void*>(value, 16), 0));
                            auto* right = field<void*>(value, 12);
                            if (right != nullptr) {
                                auto* left = field<void*>(right, 8);
                                while (left != nullptr) {
                                    right = left;
                                    left = field<void*>(right, 8);
                                }
                                value = right;
                            } else {
                                auto* parent = field<void*>(value, 4);
                                while (value == field<void*>(parent, 12)) {
                                    value = parent;
                                    parent = field<void*>(parent, 4);
                                }
                                value = parent;
                            }
                        }
                        auto* right = field<void*>(section, 12);
                        if (right != nullptr)
                            section = rts_profile_section_leftmost_10011fe0(right);
                        else {
                            auto* parent = field<void*>(section, 4);
                            while (section == field<void*>(parent, 12)) {
                                section = parent;
                                parent = field<void*>(parent, 4);
                            }
                            section = parent;
                        }
                        file = *reinterpret_cast<void* volatile*>(file_slot);
                    }
                } while (section != end_node(field<void*>(field<void*>(file, 16), 8)));
            }
        }
    }
    reinterpret_cast<RtsProfileOpaque*>(const_cast<std::uint32_t*>(key))->destroy_file_key_10010270();
}

}

// === src/physics/rts_profile_commit_small_group.cpp ===
namespace nr::physics {

// RTS 1001D5B2..1001D6AC, 251 bytes. Keep the late header-home read after the BYTE snapshot.
#pragma runtime_checks("", off)
#pragma optimize("", off)
__declspec(noinline) std::int32_t __cdecl rts_profile_commit_small_group_1001d5b2(void*) {
    using Word = std::uint32_t;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word initial_header = home[0];
    const Word heap = *reinterpret_cast<const volatile Word*>(initial_header + 16u);
    Word bitmap = *reinterpret_cast<const volatile Word*>(initial_header + 8u);
    Word group = 0;
    while (static_cast<std::int32_t>(bitmap) >= 0) {
        bitmap <<= 1;
        ++group;
    }
    const Word bins = heap + group * 516u + 324u;
    Word head = bins;
    Word remaining = 63;
    do {
        *reinterpret_cast<volatile Word*>(head + 8u) = head;
        *reinterpret_cast<volatile Word*>(head + 4u) = head;
        head += 8u;
        --remaining;
    } while (remaining != 0);
    const Word memory = *reinterpret_cast<const volatile Word*>(initial_header + 12u);
    const Word base = (group << 15u) + memory;
    if (VirtualAlloc(reinterpret_cast<void*>(base), 0x8000u, 0x1000u, 4) == nullptr) return -1;
    const Word last = base + 0x7000u;
    if (base <= last) {
        Word current = base + 16u;
        do {
            *reinterpret_cast<volatile Word*>(current - 8u) |= 0xffffffffu;
            *reinterpret_cast<volatile Word*>(current + 0xfecu) |= 0xffffffffu;
            *reinterpret_cast<volatile Word*>(current - 4u) = 0xff0u;
            *reinterpret_cast<volatile Word*>(current) = current + 0xffcu;
            *reinterpret_cast<volatile Word*>(current + 4u) = current - 0x1004u;
            *reinterpret_cast<volatile Word*>(current + 0xfe8u) = 0xff0u;
            current += 0x1000u;
        } while (current - 16u <= last);
    }
    const Word final_head = bins + 0x1f8u;
    const Word first_block = base + 12u;
    *reinterpret_cast<volatile Word*>(final_head + 4u) = first_block;
    *reinterpret_cast<volatile Word*>(first_block + 8u) = final_head;
    const Word last_block = last + 12u;
    *reinterpret_cast<volatile Word*>(final_head + 8u) = last_block;
    *reinterpret_cast<volatile Word*>(last_block + 4u) = final_head;
    *reinterpret_cast<volatile Word*>(heap + group * 4u + 68u) &= 0u;
    *reinterpret_cast<volatile Word*>(heap + group * 4u + 196u) = 1u;
    const auto previous = *reinterpret_cast<const volatile std::uint8_t*>(heap + 67u);
    const Word header = home[0];
    *reinterpret_cast<volatile std::uint8_t*>(heap + 67u) = static_cast<std::uint8_t>(previous + 1u);
    if (previous == 0) *reinterpret_cast<volatile Word*>(header + 4u) |= 1u;
    *reinterpret_cast<volatile Word*>(header + 8u) &= ~(0x80000000u >> (group & 31u));
    return static_cast<std::int32_t>(group);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/rts_profile_old_heap_allocate.cpp ===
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
    const U sentinel=nr::physics::rts_ptr_to_u32(rts_profile_old_region_1002cf20);
    region=sentinel;
    for (;;) {
        if(*reinterpret_cast<volatile U*>(region+0x10u)!=0xffffffffu&&
            *reinterpret_cast<volatile U*>(region+0xcu)!=0)break;
        region=*reinterpret_cast<volatile U*>(region);
        if(region==sentinel) {
            const U added=nr::physics::rts_ptr_to_u32(rts_profile_initialize_old_region_1001ddc5());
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
    if(nr::physics::rts_ptr_to_u32(VirtualAlloc(reinterpret_cast<void*>(memory),bytes,0x1000u,4u))!=memory)return nullptr;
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
#pragma runtime_checks("", restore)
#pragma optimize("", on)
