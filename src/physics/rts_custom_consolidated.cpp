#include "rts_ptr32_compat.h"
#include "rts_custom_region_startup.h"
#include "rts_native_crt_startup.h"
#include "rts_custom_memory.h"
#include "rts_memory_allocate_internal.h"
#include "rts_memory_raw_transport.h"
#include "rts_persistent_fields.h"

// === src/physics/rts_custom_region_startup.cpp ===
namespace nr::physics {

// RTS 1000AF00: 10 bytes.
void __cdecl rts_initializer_1000af00() {
    rts_construct_custom_regions_1000af10();
    rts_register_custom_regions_exit_1000af30();
}

// RTS 1000AF10: 28 bytes.
void __cdecl rts_construct_custom_regions_1000af10() {
    auto cursor = reinterpret_cast<std::uintptr_t>(rts_custom_regions_1003f010);
    for (std::uint32_t remaining = 256; remaining != 0; --remaining) {
        rts_custom_region_construct_1000b900(reinterpret_cast<RtsCustomRegion*>(cursor), nullptr);
        cursor += sizeof(RtsCustomRegion);
    }
}

// RTS 1000AF30: 12 bytes.
void __cdecl rts_register_custom_regions_exit_1000af30() {
    rts_register_exit_100167b9(rts_custom_regions_exit_1000af40);
}

// RTS 1000AF40: 21 bytes.
void __cdecl rts_custom_regions_exit_1000af40() {
    auto* guard = static_cast<volatile std::uint8_t*>(&rts_custom_region_exit_guard_1003f00e);
    const auto flags = *guard;
    if ((flags & 1u) == 0) *guard = static_cast<std::uint8_t>(flags | 1u);
}

// RTS 1000B900: 44 bytes; its sole caller discards volatile registers and flags.
RtsCustomRegion* __fastcall rts_custom_region_construct_1000b900(
    RtsCustomRegion* region, void*) {
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(region);
    auto flags = bytes[4];
    region->allocated_blocks = 0;
    flags &= 0xfc;
    region->first_free = nullptr;
    bytes[4] = flags;
    auto& packed = *reinterpret_cast<volatile std::uint32_t*>(bytes + 5);
    const auto high_bits = packed & 0xc0000000u;
    region->last_free = nullptr;
    packed = high_bits;
    *reinterpret_cast<volatile std::uint32_t*>(bytes + 13) = 0;
    region->begin = nullptr;
    region->end = nullptr;
    return region;
}
}

// === src/physics/rts_custom_memory_allocate.cpp ===
namespace nr::physics {

// rts.dll 0x1000cb00, 14 bytes. The second argument is unused.
void* __cdecl rts_custom_global_allocate_1000cb00(std::uint32_t bytes, std::uint32_t*) {
    return GlobalAlloc(0, bytes);
}

#pragma runtime_checks("", off)
namespace {
using Word = std::uint32_t;
volatile Word* relative(volatile Word* home, std::int32_t bytes) {
    return reinterpret_cast<volatile Word*>(reinterpret_cast<std::uintptr_t>(home) + bytes);
}
void** output_pointer(Word value) { return reinterpret_cast<void**>(value); }

std::int32_t __cdecl allocate_direct_from_home(volatile Word* home) {
    const auto heap = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111);
    const auto global = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110);
    if (heap != 0 && global == 0) {
        const auto bytes = home[1];
        const auto amount = bytes > 1 ? bytes : 1;
        *relative(home, -12) = 0;
        *relative(home, -16) = amount;
        const auto target = home[0];
        *relative(home, -20) = target;
        return rts_custom_allocate_1000b5e0(output_pointer(target), amount, 0) != 0;
    }
    if (global != 0) {
        const auto bytes = home[1];
        *relative(home, -12) = bytes;
        *relative(home, -16) = 0;
        auto* block = GlobalAlloc(0, bytes);
        auto** target = output_pointer(home[0]);
        *reinterpret_cast<void* volatile*>(target) = block;
        return block != nullptr;
    }
    const auto bytes = home[1];
    *relative(home, -12) = reinterpret_cast<std::uintptr_t>(home + 1);
    const auto aligned = (bytes + 15u) & 0xfffffffcu;
    *relative(home, -16) = aligned;
    auto* block = static_cast<volatile Word*>(rts_custom_global_allocate_1000cb00(
        aligned, const_cast<Word*>(home + 1)));
    if (block == nullptr) return 0;
    auto** target = output_pointer(home[0]);
    block[0] = 0xbeeff00d;
    const auto requested = home[1];
    block[2] = aligned;
    block[1] = requested;
    *reinterpret_cast<void* volatile*>(target) = const_cast<std::uint32_t*>(block) + 3;
    const auto allocated = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_global_bytes_1003ef7c);
    *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_global_bytes_1003ef7c) = allocated + aligned;
    return 1;
}
}

// rts.dll 0x1000c050, 167 bytes.
std::int32_t __cdecl rts_memory_allocate_direct_1000c050(void** target, std::uint32_t bytes) {
#ifndef _WIN32
    auto* block = GlobalAlloc(0, bytes > 0 ? bytes : 1u);
    *reinterpret_cast<void* volatile*>(target) = block;
    return block != nullptr ? 1 : 0;
#else
    const auto heap = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111);
    const auto global = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110);
    if (heap != 0 && global == 0) {
        const auto amount = bytes > 1 ? bytes : 1;
        return rts_custom_allocate_1000b5e0(target, amount, 0) != 0;
    }
    if (global != 0) {
        auto* block = GlobalAlloc(0, bytes);
        *reinterpret_cast<void* volatile*>(target) = block;
        return block != nullptr;
    }
    const auto aligned = (bytes + 15u) & 0xfffffffcu;
    auto* block = static_cast<volatile Word*>(rts_custom_global_allocate_1000cb00(aligned, &bytes));
    if (block == nullptr) return 0;
    block[0] = 0xbeeff00d;
    block[1] = bytes;
    block[2] = aligned;
    *reinterpret_cast<void* volatile*>(target) = const_cast<std::uint32_t*>(block) + 3;
    const auto allocated = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_global_bytes_1003ef7c);
    *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_global_bytes_1003ef7c) = allocated + aligned;
    return 1;
#endif
}

// rts.dll 0x1000c530, 107 instruction bytes in two ranges.
std::int32_t __cdecl rts_memory_allocate_from_home(volatile Word* home) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() != 0) {
        return allocate_direct_from_home(home);
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() == 0) return 0;
    const auto output = home[0];
    const auto bytes = home[1];
    Word operation[7] = {4, output, bytes, 0, 0, 0, 0};
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_memory_operation_1000c110,
        reinterpret_cast<void**>(const_cast<Word*>(home)), operation);
    return static_cast<std::int32_t>(home[0]);
}

// rts.dll 0x1000c530.
std::int32_t __cdecl rts_memory_allocate_1000c530(void** target, std::uint32_t bytes) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() != 0) {
        return rts_memory_allocate_direct_1000c050(target, bytes);
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() == 0) return 0;
    Word operation[7] = {4, nr::physics::rts_ptr_to_u32(target), bytes, 0, 0, 0, 0};
    void* result_slot = target;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_memory_operation_1000c110, &result_slot, operation);
    return static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(result_slot));
}
#pragma runtime_checks("", restore)
}
#pragma runtime_checks("", restore)

// === src/physics/rts_custom_memory_allocate_region.cpp ===
namespace nr::physics {

// rts.dll 0x1000b5e0, 291 bytes. Helper results retain all EAX bits.
std::uint32_t __cdecl rts_custom_allocate_1000b5e0(void** output, std::uint32_t bytes, std::uint32_t flags) {
    void* large = nullptr;
    if (bytes >= 0x2000000) {
        const auto result = rts_custom_allocate_large_1000b480(&large, bytes);
        if (result == 0) return result;
        auto* block = static_cast<volatile std::uint32_t*>(large);
        const auto allocated = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_allocated_bytes_10045124);
        const auto total = allocated + block[0];
        const auto peak = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_peak_bytes_10045128);
        *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_allocated_bytes_10045124) = total;
        *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_peak_bytes_10045128) = total > peak ? total : peak;
        auto** target = *reinterpret_cast<void** volatile*>(&output);
        if (target != nullptr) *reinterpret_cast<void* volatile*>(target) = const_cast<std::uint32_t*>(block) + 5;
        return result;
    }
    const auto threshold = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_large_threshold_1002b4a4);
    const auto current_flags = *reinterpret_cast<volatile std::uint32_t*>(&flags);
    const auto mode = static_cast<std::uint8_t>(bytes >= threshold);
    RtsCustomRegion* region = nullptr;
    RtsCustomBlock* block = nullptr;
    std::uint32_t result;
    if (mode == 0) block = rts_custom_find_free_1000b560(&region, bytes, current_flags);
    if (block != nullptr) {
        result = region->allocate_from_block_1000be80(block, bytes);
    } else {
        // Keep the default-size read inside its native branch.
        volatile std::uint32_t region_bytes = bytes;
        if (mode == 0) region_bytes = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_region_bytes_1002b49c);
        result = rts_custom_create_region_1000b2b0(&region, region_bytes, mode, current_flags);
        if (result == 1) result = region->allocate_first_block_1000be10(&block, bytes);
    }
    if (result != 0) {
        const auto allocated = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_allocated_bytes_10045124);
        const auto total = allocated + (block->tag & 0xfffffe) * 2;
        const auto peak = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_peak_bytes_10045128);
        *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_allocated_bytes_10045124) = total;
        *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_peak_bytes_10045128) = total > peak ? total : peak;
        auto** target = *reinterpret_cast<void** volatile*>(&output);
        if (target != nullptr) *reinterpret_cast<void* volatile*>(target) = reinterpret_cast<std::uint8_t*>(block) + 4;
    }
    return result;
}

}

// === src/physics/rts_custom_region_create.cpp ===
namespace nr::physics {
namespace {

template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

}

// rts.dll 1000B2B0, 318 bytes. Only the native producer fields receive stores.
std::uint32_t __cdecl rts_custom_create_region_1000b2b0(RtsCustomRegion** output,
    std::uint32_t bytes, std::uint8_t mode, std::uint32_t flags) {
    std::uint32_t index = 0;
    for (; index != 256; ++index) {
        if (rts_custom_regions_1003f010[index].begin == nullptr) break;
    }
    if (index == 256) return 0;
    auto* region = rts_custom_regions_1003f010 + index;
    auto allocation = bytes + 8u;
    const auto remainder = allocation & 0xfffu;
    if (remainder != 0) allocation += 0x1000u - remainder;
    RtsCustomBlock* block;
    for (;;) {
        block = static_cast<RtsCustomBlock*>(rts_custom_global_allocate_1000cb00(allocation, &bytes));
        if (block != nullptr) break;
        if (*reinterpret_cast<volatile std::uint8_t*>(&mode) != 0) return 0;
        allocation -= 0x1000u;
        if (allocation <= 0x1000u) return 0;
    }
    block->next = nullptr;
    region->end = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(block) + allocation);
    const auto metadata = field<std::uint32_t>(region, 5);
    block->previous = nullptr;
    const auto next_metadata = ((metadata ^ allocation) & 0x3fffffffu) ^ metadata;
    allocation -= 8;
    region->begin = block;
    const auto tag = block->tag & 0xfffffffeu;
    field<std::uint32_t>(region, 5) = next_metadata;
    const auto next_tag = (((allocation >> 1) ^ tag) & 0xfffffeu) ^ tag;
    block->tag = tag;
    region->first_free = block;
    region->last_free = block;
    block->tag = next_tag;
    field<std::uint8_t>(block, 3) = static_cast<std::uint8_t>(index);
    const auto footer_tag = block->tag;
    field<std::uint32_t>(region, 13) = 0;
    field<RtsCustomBlock*>(block, (((footer_tag >> 1) & 0x7fffff) + 1) * 4) = block;
    const auto size_tag = block->tag;
    const auto size_class = rts_custom_size_class_1000b3f0((size_tag & 0xfffffe) * 2);
    std::int32_t slot = 0;
    if (size_class >= 0) {
        do {
            auto* first = region->first_free;
            field<RtsCustomBlock*>(region, 0x19 + slot * 4) = first;
            ++slot;
        } while (slot != size_class + 1);
    }
    while (slot < 16) field<RtsCustomBlock*>(region, 0x19 + slot++ * 4) = nullptr;
    const auto current_flags = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    const auto previous_flags = region->flags;
    const auto current_mode = *reinterpret_cast<volatile std::uint8_t*>(&mode);
    const auto flag_word = ((static_cast<std::uint8_t>(current_flags * 2) ^ previous_flags) & 2) ^ previous_flags;
    const auto next_flags = static_cast<std::uint8_t>(((flag_word ^ current_mode) & 1) ^ flag_word);
    auto** target = *reinterpret_cast<RtsCustomRegion** volatile*>(&output);
    region->flags = next_flags;
    if (target != nullptr) *reinterpret_cast<RtsCustomRegion* volatile*>(target) = region;
    return 1;
}

}

// === src/physics/rts_custom_block_allocate.cpp ===
namespace nr::physics {
namespace {

RtsCustomBlock* volatile& bucket(RtsCustomRegion* region, std::int32_t index) {
    return *reinterpret_cast<RtsCustomBlock* volatile*>(reinterpret_cast<std::uintptr_t>(region) + 0x19 + index * 4);
}

}

// rts.dll 1000B560, 114 bytes. The flags comparison consumes one byte only.
RtsCustomBlock* __cdecl rts_custom_find_free_1000b560(RtsCustomRegion** output,
    std::uint32_t bytes, std::uint32_t flags) {
    const auto size_class = rts_custom_size_class_1000b3f0(bytes);
    const auto current_flags = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    for (auto& region : rts_custom_regions_1003f010) {
        if (region.begin == nullptr) continue;
        const auto region_flags = region.flags;
        if ((region_flags & 1) != 0 || ((region_flags >> 1) & 1) != current_flags) continue;
        auto* block = bucket(&region, size_class);
        while (block != nullptr) {
            const auto tag = block->tag;
            if ((tag & 0xfffffe) * 2 >= bytes) {
                auto** target = *reinterpret_cast<RtsCustomRegion** volatile*>(&output);
                if (target != nullptr) *reinterpret_cast<RtsCustomRegion* volatile*>(target) = &region;
                return block;
            }
            block = block->next;
        }
    }
    return nullptr;
}

// rts.dll 1000BE10, 100 bytes. The native class helper preserves the aligned request in EDX.
std::uint32_t __thiscall RtsCustomRegion::allocate_first_block_1000be10(RtsCustomBlock** output,
    std::uint32_t bytes) {
    const auto aligned = ((bytes < 8 ? 8u : bytes) + 3u) & 0xfffffffcu;
    const auto size_class = rts_custom_size_class_1000b3f0(aligned);
    auto* block = bucket(this, size_class);
    while (block != nullptr) {
        const auto tag = block->tag;
        if ((tag & 0xfffffe) * 2 >= aligned) {
            allocate_from_block_1000be80(block, aligned);
            auto** target = *reinterpret_cast<RtsCustomBlock** volatile*>(&output);
            *reinterpret_cast<RtsCustomBlock* volatile*>(target) = block;
            return 1;
        }
        block = block->next;
    }
    return 0;
}

// rts.dll 1000BE80, 61 bytes.
std::uint32_t __thiscall RtsCustomRegion::allocate_from_block_1000be80(RtsCustomBlock* block,
    std::uint32_t bytes) {
    split_block_1000b930(block, bytes);
    block->next = nullptr;
    block->previous = nullptr;
    const auto tag = block->tag | 1;
    block->tag = tag;
    auto* footer = reinterpret_cast<RtsCustomBlock* volatile*>(reinterpret_cast<std::uintptr_t>(block) +
        (((tag >> 1) & 0x7fffff) + 1) * 4);
    *footer = block;
    const auto count = allocated_blocks;
    allocated_blocks = count + 1;
    return 1;
}

}

// === src/physics/rts_custom_memory_large_allocate.cpp ===
namespace nr::physics {

// rts.dll 1000B480, 116 bytes.
std::uint32_t __cdecl rts_custom_allocate_large_1000b480(void** output, std::uint32_t bytes) {
    auto allocation = bytes + 20u;
    const auto remainder = allocation & 0xfffu;
    if (remainder != 0) allocation += 0x1000u - remainder;
    auto* block = static_cast<volatile std::uint32_t*>(rts_custom_global_allocate_1000cb00(allocation, &bytes));
    if (block == nullptr) {
        auto** target = *reinterpret_cast<void** volatile*>(&output);
        *reinterpret_cast<void* volatile*>(target) = nullptr;
        return 0;
    }
    auto* head = *reinterpret_cast<std::uint32_t* volatile*>(&rts_custom_large_head_1004511c);
    block[0] = allocation;
    const auto requested = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    block[4] = 0x0abcdef0;
    block[1] = requested;
    block[3] = 0;
    block[2] = nr::physics::rts_ptr_to_u32(head);
    if (head != nullptr) reinterpret_cast<volatile std::uint32_t*>(head)[3] = nr::physics::rts_ptr_to_u32(block);
    auto** target = *reinterpret_cast<void** volatile*>(&output);
    *reinterpret_cast<std::uint32_t* volatile*>(&rts_custom_large_head_1004511c) = const_cast<std::uint32_t*>(block);
    *reinterpret_cast<void* volatile*>(target) = const_cast<std::uint32_t*>(block);
    return 1;
}

}

// === src/physics/rts_custom_memory_backends.cpp ===
namespace nr::physics {

// rts.dll 1000C270, 26 bytes. This operation releases memory despite its earlier query name.
void __cdecl rts_memory_query_direct_1000c270(void* memory) {
#ifndef _WIN32
    GlobalFree(memory);
#else
    const auto global = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110);
    if (global != 0) GlobalFree(memory);
    else rts_custom_free_small_1000b710(memory);
#endif
}

// rts.dll 1000C290, 96 bytes. A failed global allocation still stores its null output.
std::int32_t __cdecl rts_memory_resize_direct_1000c290(void** output, std::uint32_t bytes) {
    auto** target = *reinterpret_cast<void** volatile*>(&output);
    const auto requested = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
#ifndef _WIN32
    auto* block = GlobalAlloc(0, requested > 1 ? requested : 1u);
    *reinterpret_cast<void* volatile*>(target) = block;
    return block != nullptr ? 1 : 0;
#else
    const auto heap = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111);
    if (heap == 0) {
        const auto global = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110);
        if (global == 0) return 0;
        auto* block = GlobalAlloc(0, requested);
        *reinterpret_cast<void* volatile*>(target) = block;
        if (block != nullptr) return 1;
    }
    return rts_custom_allocate_1000b5e0(target, requested > 1 ? requested : 1u, 1) != 0;
#endif
}

// rts.dll 1000C2F0, five-byte native tail to the canonical release provider.
void __cdecl rts_memory_release_direct_1000c2f0(void* memory) {
    rts_memory_free_direct_1000c200(memory);
}

// rts.dll 1000C300, 13 bytes. The native argument self-store precedes the visitor tail.
void __cdecl rts_memory_set_mode_direct_1000c300(std::uint32_t argument) {
    auto* slot = reinterpret_cast<volatile std::uint32_t*>(&argument);
    const auto value = *slot;
    *slot = value;
    rts_custom_visit_regions_1000b890();
}

// rts.dll 1000C310, 21 bytes. The final two caller arguments are unused.
std::int32_t __cdecl rts_memory_allocate_extended_direct_1000c310(void** output,
    std::uint32_t bytes, std::uint32_t, std::uint32_t) {
    const auto requested = *reinterpret_cast<volatile std::uint32_t*>(&bytes);
    auto** target = *reinterpret_cast<void** volatile*>(&output);
    rts_memory_allocate_direct_1000c050(target, requested);
    return 0;
}

}

// === src/physics/rts_custom_memory_visit.cpp ===
namespace nr::physics {

// rts.dll 1000B890, 33 bytes.
void __cdecl rts_custom_visit_regions_1000b890() {
    for (auto& region : rts_custom_regions_1003f010) {
        if (region.begin != nullptr) region.visit_memory_1000bec0();
    }
}

// rts.dll 1000BEC0, one byte. The complete native body is RET.
void __thiscall RtsCustomRegion::visit_memory_1000bec0() {
}

}

// === src/physics/rts_custom_memory_defaults.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr::physics {

// rts.dll 0x10014650/0x10014660/0x10014670: three actual three-byte callbacks.
__declspec(noinline) std::uint8_t __cdecl rts_memory_default_unavailable_10014650() { return 0; }
__declspec(noinline) std::uint8_t __cdecl rts_memory_default_dispatch_enabled_10014660() { return 0; }
__declspec(noinline) std::uint8_t __cdecl rts_memory_default_direct_enabled_10014670() { return 1; }

// rts.dll 0x10014680, one-byte RET. The original default dispatcher does nothing.
__declspec(noinline) void __cdecl rts_memory_default_dispatch_10014680(RtsMemoryOperation, void**, std::uint32_t*) {}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/physics/rts_custom_memory_free.cpp ===
namespace nr::physics {
using raw_memory_detail::State;
using raw_memory_detail::Word;

// rts.dll 1000CB10, 12 bytes.
void __cdecl rts_custom_global_free_1000cb10(void* memory, Word) {
    GlobalFree(memory);
}

// rts.dll 1000B500, 85 bytes.
void __cdecl rts_custom_free_large_1000b500(Word* block) {
    const auto enabled = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111);
    if (enabled == 0) return;
    auto* words = reinterpret_cast<volatile Word*>(block);
    const auto allocated = *reinterpret_cast<volatile Word*>(&rts_custom_allocated_bytes_10045124);
    const auto bytes = words[0];
    const auto head = *reinterpret_cast<Word* volatile*>(&rts_custom_large_head_1004511c);
    *reinterpret_cast<volatile Word*>(&rts_custom_allocated_bytes_10045124) = allocated - bytes;
    if (head == block) rts_custom_large_head_1004511c = reinterpret_cast<Word*>(words[2]);
    auto* next = reinterpret_cast<volatile Word*>(words[2]);
    if (next != nullptr) next[3] = words[3];
    const auto previous = words[3];
    if (previous != 0) reinterpret_cast<volatile Word*>(previous)[2] = nr::physics::rts_ptr_to_u32(next);
    const auto flags = words[1];
    rts_custom_global_free_1000cb10(block, flags);
}

// rts.dll 1000B410, 32 bytes.
void __cdecl rts_custom_release_region_1000b410(RtsCustomRegion* region) {
    const auto flags = region->allocation_flags;
    auto* begin = region->begin;
    rts_custom_global_free_1000cb10(begin, flags);
    region->allocation_flags = 0;
    region->begin = nullptr;
    region->end = nullptr;
}

// rts.dll 1000B860..1000B882.
RtsCustomRegion* __cdecl rts_custom_find_region_1000b860(RtsCustomBlock* block) {
    const auto addr = nr::physics::rts_ptr_to_u32(block);
    const auto index = reinterpret_cast<const volatile std::uint8_t*>(block)[3];
    auto* region = rts_custom_regions_1003f010 + index;
    if (addr < nr::physics::rts_ptr_to_u32(region->begin) || addr >= nr::physics::rts_ptr_to_u32(region->end)) {
        return nullptr;
    }
    return region;
}

// rts.dll 1000B710, 133 bytes.
void __cdecl rts_custom_free_small_1000b710(void* memory) {
    const auto enabled = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_heap_enabled_10045111);
    if (enabled == 0) return;
    const auto address = nr::physics::rts_ptr_to_u32(memory) - 4u;
    if (address == 0) return;
    auto* block = reinterpret_cast<RtsCustomBlock*>(address);
    auto* region = rts_custom_find_region_1000b860(block);
    if (region == nullptr) return;
    const auto tag = block->tag;
    const auto allocated = *reinterpret_cast<volatile Word*>(&rts_custom_allocated_bytes_10045124);
    *reinterpret_cast<volatile Word*>(&rts_custom_allocated_bytes_10045124) = allocated - (tag & 0xfffffeu) * 2u;
    region->release_block_1000bd50(block);
    if (region->allocated_blocks != 0) return;
    if ((region->flags & 1) == 0) {
        Word empty = 0;
        auto cursor = nr::physics::rts_ptr_to_u32(rts_custom_regions_1003f010) + 9u;
        for (Word remaining = 256; remaining != 0; --remaining, cursor += sizeof(RtsCustomRegion)) {
            auto* fields = reinterpret_cast<volatile Word*>(cursor);
            const auto begin = *reinterpret_cast<volatile Word*>(cursor + 0x50);
            if (begin != 0 && *fields == 0) ++empty;
        }
        if (empty <= *reinterpret_cast<volatile Word*>(&rts_custom_empty_region_limit_1002b4a0)) return;
    }
    rts_custom_release_region_1000b410(region);
}

// rts.dll 1000C200.
void __cdecl rts_memory_free_direct_1000c200(void* memory) {
    if (memory == nullptr) return;
#ifndef _WIN32
    rts_custom_global_free_1000cb10(memory, 0);
    return;
#else
    const auto global = *reinterpret_cast<volatile std::uint8_t*>(&rts_custom_global_mode_10045110);
    if (global != 0) {
        rts_custom_global_free_1000cb10(memory, 0);
        return;
    }
    auto* words = static_cast<volatile Word*>(memory);
    auto* header = words - 3;
    if (words[-3] == 0xbeeff00d) {
        const auto bytes = words[-1];
        const auto flags = words[-2];
        const auto allocated = *reinterpret_cast<volatile Word*>(&rts_custom_global_bytes_1003ef7c);
        *reinterpret_cast<volatile Word*>(&rts_custom_global_bytes_1003ef7c) = allocated - bytes;
        rts_custom_global_free_1000cb10(const_cast<Word*>(header), flags);
        return;
    }
    if (words[-1] == 0x0abcdef0) {
        rts_custom_free_large_1000b500(const_cast<Word*>(words - 5));
        return;
    }
    rts_custom_free_small_1000b710(memory);
#endif
}

// rts.dll 1000C5B0.
void __cdecl rts_memory_free_1000c5b0(void* memory) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() != 0) {
        rts_memory_free_direct_1000c200(memory);
        return;
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() == 0) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        const auto missing = *reinterpret_cast<volatile Word*>(&rts_custom_missing_provider_1004512c);
        if (missing == 0) *reinterpret_cast<volatile Word*>(&rts_custom_missing_provider_1004512c) = 1;
        return;
    }
    Word operation[7] = {5u, nr::physics::rts_ptr_to_u32(memory), 0u, 0u, 0u, 0u, 0u};
    void* result_slot = memory;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_memory_operation_1000c110, &result_slot, operation);
}

// Compatibility entry for callers passing a register/home packet.
void __cdecl rts_memory_free_from_home(State*, volatile Word* home) {
    rts_memory_free_1000c5b0(reinterpret_cast<void*>(home[0]));
}

// rts.dll 1000C110..1000C1CA, 187 bytes. Complete memory-operation dispatcher.
void __cdecl rts_memory_operation_1000c110(std::int32_t* output, std::uint32_t* operation) {
    using persistent_detail::word;
    auto* const captured = reinterpret_cast<std::uint32_t*>(
        static_cast<std::uintptr_t>(word(&operation)));
    const auto command = word(captured);
    std::uint32_t result = 0;
    switch (command) {
    case 0: {
        const auto enabled = word(captured, 4) != 0;
        const auto argument = (reinterpret_cast<std::uintptr_t>(captured) & 0xffffff00u) |
            static_cast<std::uint32_t>(enabled);
        rts_memory_set_mode_direct_1000c300(argument);
        break;
    }
    case 1:
        result = static_cast<std::uint32_t>(rts_memory_initialize_direct_1000bf10(0));
        break;
    case 2:
        rts_memory_shutdown_direct_1000bf40();
        break;
    case 3:
        result = static_cast<std::uint32_t>(rts_memory_trim_direct_1000bf70(15));
        break;
    case 4: {
        const auto bytes = word(captured, 8);
        auto** target = reinterpret_cast<void**>(static_cast<std::uintptr_t>(word(captured, 4)));
        result = static_cast<std::uint32_t>(rts_memory_allocate_direct_1000c050(target, bytes));
        break;
    }
    case 5: {
        auto* memory = reinterpret_cast<void*>(static_cast<std::uintptr_t>(word(captured, 4)));
        rts_memory_free_direct_1000c200(memory);
        break;
    }
    case 6: {
        const auto bytes = word(captured, 8);
        auto** target = reinterpret_cast<void**>(static_cast<std::uintptr_t>(word(captured, 4)));
        result = static_cast<std::uint32_t>(rts_memory_resize_direct_1000c290(target, bytes));
        break;
    }
    case 7: {
        auto* memory = reinterpret_cast<void*>(static_cast<std::uintptr_t>(word(captured, 4)));
        rts_memory_query_direct_1000c270(memory);
        break;
    }
    case 8: {
        const auto fourth = word(captured, 16);
        const auto third = word(captured, 12);
        const auto bytes = word(captured, 8);
        auto** target = reinterpret_cast<void**>(static_cast<std::uintptr_t>(word(captured, 4)));
        result = static_cast<std::uint32_t>(
            rts_memory_allocate_extended_direct_1000c310(target, bytes, third, fourth));
        break;
    }
    case 9: {
        auto* memory = reinterpret_cast<void*>(static_cast<std::uintptr_t>(word(captured, 4)));
        rts_memory_release_direct_1000c2f0(memory);
        break;
    }
    default:
        break;
    }
    auto* target = reinterpret_cast<std::int32_t*>(static_cast<std::uintptr_t>(word(&output)));
    if (target != nullptr) {
        word(target) = result;
    }
}

} // namespace nr::physics
