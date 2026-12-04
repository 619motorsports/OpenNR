#include "crt_heap_resize.h"
#include "crt_memory.h"
#include "crt_small_heap.h"

// === src/core/crt_small_heap_resize.cpp ===
namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl resize_small_block_006d1b0a(CrtSmallHeader*, void*, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 0xc
        mov ecx, dword ptr [ebp + 0x8]
        mov eax, dword ptr [ebp + 0x10]
        push ebx
        push esi
        push edi
        mov edi, dword ptr [ebp + 0xc]
        mov edx, edi
        lea esi, [eax + 0x17]
        sub edx, dword ptr [ecx + 0xc]
        mov eax, dword ptr [ecx + 0x10]
        and esi, -0x10
        shr edx, 0xf
        mov ecx, edx
        imul ecx, ecx, 0x204
        lea ecx, [ecx + eax + 0x144]
        mov dword ptr [ebp - 0xc], ecx
        mov ecx, dword ptr [edi - 0x4]
        dec ecx
        cmp esi, ecx
        mov dword ptr [ebp + 0x10], ecx
        mov ebx, dword ptr [ecx + edi - 0x4]
        lea edi, [ecx + edi - 0x4]
        mov dword ptr [ebp - 0x4], ebx
        jle loc_6d1cb8
        test bl, 0x1
        jne loc_6d1cb1
        add ebx, ecx
        cmp esi, ebx
        jg loc_6d1cb1
        mov ecx, dword ptr [ebp - 0x4]
        sar ecx, 0x4
        dec ecx
        cmp ecx, 0x3f
        mov dword ptr [ebp - 0x8], ecx
        jbe short loc_6d1b81
        push 0x3f
        pop ecx
        mov dword ptr [ebp - 0x8], ecx
    loc_6d1b81:
        mov ebx, dword ptr [edi + 0x4]
        cmp ebx, dword ptr [edi + 0x8]
        jne short loc_6d1bd1
        cmp ecx, 0x20
        jae short loc_6d1bad
        mov ebx, 0x80000000
        shr ebx, cl
        mov ecx, dword ptr [ebp - 0x8]
        lea ecx, [ecx + eax + 0x4]
        not ebx
        and dword ptr [eax + 4*edx + 0x44], ebx
        dec byte ptr [ecx]
        jne short loc_6d1bd1
        mov ecx, dword ptr [ebp + 0x8]
        and dword ptr [ecx], ebx
        jmp short loc_6d1bd1
    loc_6d1bad:
        add ecx, -0x20
        mov ebx, 0x80000000
        shr ebx, cl
        mov ecx, dword ptr [ebp - 0x8]
        lea ecx, [ecx + eax + 0x4]
        not ebx
        and dword ptr [eax + 4*edx + 0xc4], ebx
        dec byte ptr [ecx]
        jne short loc_6d1bd1
        mov ecx, dword ptr [ebp + 0x8]
        and dword ptr [ecx + 0x4], ebx
    loc_6d1bd1:
        mov ecx, dword ptr [edi + 0x8]
        mov ebx, dword ptr [edi + 0x4]
        mov dword ptr [ecx + 0x4], ebx
        mov ecx, dword ptr [edi + 0x4]
        mov edi, dword ptr [edi + 0x8]
        mov dword ptr [ecx + 0x8], edi
        mov ecx, dword ptr [ebp + 0x10]
        sub ecx, esi
        add dword ptr [ebp - 0x4], ecx
        cmp dword ptr [ebp - 0x4], 0x0
        jle loc_6d1c9f
        mov edi, dword ptr [ebp - 0x4]
        mov ecx, dword ptr [ebp + 0xc]
        sar edi, 0x4
        dec edi
        lea ecx, [ecx + esi - 0x4]
        cmp edi, 0x3f
        jbe short loc_6d1c0b
        push 0x3f
        pop edi
    loc_6d1c0b:
        mov ebx, dword ptr [ebp - 0xc]
        lea ebx, [ebx + 8*edi]
        mov dword ptr [ebp + 0x10], ebx
        mov ebx, dword ptr [ebx + 0x4]
        mov dword ptr [ecx + 0x4], ebx
        mov ebx, dword ptr [ebp + 0x10]
        mov dword ptr [ecx + 0x8], ebx
        mov dword ptr [ebx + 0x4], ecx
        mov ebx, dword ptr [ecx + 0x4]
        mov dword ptr [ebx + 0x8], ecx
        mov ebx, dword ptr [ecx + 0x4]
        cmp ebx, dword ptr [ecx + 0x8]
        jne short loc_6d1c8d
        mov cl, byte ptr [edi + eax + 0x4]
        cmp edi, 0x20
        mov byte ptr [ebp + 0x13], cl
        inc cl
        mov byte ptr [edi + eax + 0x4], cl
        jae short loc_6d1c64
        cmp byte ptr [ebp + 0x13], 0x0
        jne short loc_6d1c57
        mov ebx, 0x80000000
        mov ecx, edi
        shr ebx, cl
        mov ecx, dword ptr [ebp + 0x8]
        or dword ptr [ecx], ebx
    loc_6d1c57:
        lea eax, [eax + 4*edx + 0x44]
        mov edx, 0x80000000
        mov ecx, edi
        jmp short loc_6d1c89
    loc_6d1c64:
        cmp byte ptr [ebp + 0x13], 0x0
        jne short loc_6d1c7a
        lea ecx, [edi - 0x20]
        mov ebx, 0x80000000
        shr ebx, cl
        mov ecx, dword ptr [ebp + 0x8]
        or dword ptr [ecx + 0x4], ebx
    loc_6d1c7a:
        lea eax, [eax + 4*edx + 0xc4]
        lea ecx, [edi - 0x20]
        mov edx, 0x80000000
    loc_6d1c89:
        shr edx, cl
        or dword ptr [eax], edx
    loc_6d1c8d:
        mov edx, dword ptr [ebp + 0xc]
        mov ecx, dword ptr [ebp - 0x4]
        lea eax, [edx + esi - 0x4]
        mov dword ptr [eax], ecx
        mov dword ptr [ecx + eax - 0x4], ecx
        jmp short loc_6d1ca2
    loc_6d1c9f:
        mov edx, dword ptr [ebp + 0xc]
    loc_6d1ca2:
        lea eax, [esi + 0x1]
        mov dword ptr [edx - 0x4], eax
        mov dword ptr [edx + esi - 0x8], eax
        jmp loc_6d1df8
    loc_6d1cb1:
        xor eax, eax
        jmp loc_6d1dfb
    loc_6d1cb8:
        jge loc_6d1df8
        mov ebx, dword ptr [ebp + 0xc]
        sub dword ptr [ebp + 0x10], esi
        lea ecx, [esi + 0x1]
        mov dword ptr [ebx - 0x4], ecx
        lea ebx, [ebx + esi - 0x4]
        mov esi, dword ptr [ebp + 0x10]
        mov dword ptr [ebp + 0xc], ebx
        sar esi, 0x4
        dec esi
        mov dword ptr [ebx - 0x4], ecx
        cmp esi, 0x3f
        jbe short loc_6d1ce3
        push 0x3f
        pop esi
    loc_6d1ce3:
        test byte ptr [ebp - 0x4], 0x1
        jne loc_6d1d72
        mov esi, dword ptr [ebp - 0x4]
        sar esi, 0x4
        dec esi
        cmp esi, 0x3f
        jbe short loc_6d1cfc
        push 0x3f
        pop esi
    loc_6d1cfc:
        mov ecx, dword ptr [edi + 0x4]
        cmp ecx, dword ptr [edi + 0x8]
        jne short loc_6d1d4b
        cmp esi, 0x20
        jae short loc_6d1d27
        mov ebx, 0x80000000
        mov ecx, esi
        shr ebx, cl
        lea esi, [esi + eax + 0x4]
        not ebx
        and dword ptr [eax + 4*edx + 0x44], ebx
        dec byte ptr [esi]
        jne short loc_6d1d48
        mov ecx, dword ptr [ebp + 0x8]
        and dword ptr [ecx], ebx
        jmp short loc_6d1d48
    loc_6d1d27:
        lea ecx, [esi - 0x20]
        mov ebx, 0x80000000
        shr ebx, cl
        lea ecx, [esi + eax + 0x4]
        not ebx
        and dword ptr [eax + 4*edx + 0xc4], ebx
        dec byte ptr [ecx]
        jne short loc_6d1d48
        mov ecx, dword ptr [ebp + 0x8]
        and dword ptr [ecx + 0x4], ebx
    loc_6d1d48:
        mov ebx, dword ptr [ebp + 0xc]
    loc_6d1d4b:
        mov ecx, dword ptr [edi + 0x8]
        mov esi, dword ptr [edi + 0x4]
        mov dword ptr [ecx + 0x4], esi
        mov ecx, dword ptr [edi + 0x4]
        mov esi, dword ptr [edi + 0x8]
        mov dword ptr [ecx + 0x8], esi
        mov esi, dword ptr [ebp + 0x10]
        add esi, dword ptr [ebp - 0x4]
        mov dword ptr [ebp + 0x10], esi
        sar esi, 0x4
        dec esi
        cmp esi, 0x3f
        jbe short loc_6d1d72
        push 0x3f
        pop esi
    loc_6d1d72:
        mov ecx, dword ptr [ebp - 0xc]
        mov edi, dword ptr [ecx + 8*esi + 0x4]
        lea ecx, [ecx + 8*esi]
        mov dword ptr [ebx + 0x4], edi
        mov dword ptr [ebx + 0x8], ecx
        mov dword ptr [ecx + 0x4], ebx
        mov ecx, dword ptr [ebx + 0x4]
        mov dword ptr [ecx + 0x8], ebx
        mov ecx, dword ptr [ebx + 0x4]
        cmp ecx, dword ptr [ebx + 0x8]
        jne short loc_6d1def
        mov cl, byte ptr [esi + eax + 0x4]
        cmp esi, 0x20
        mov byte ptr [ebp + 0xf], cl
        inc cl
        mov byte ptr [esi + eax + 0x4], cl
        jae short loc_6d1dc6
        cmp byte ptr [ebp + 0xf], 0x0
        jne short loc_6d1db9
        mov edi, 0x80000000
        mov ecx, esi
        shr edi, cl
        mov ecx, dword ptr [ebp + 0x8]
        or dword ptr [ecx], edi
    loc_6d1db9:
        lea eax, [eax + 4*edx + 0x44]
        mov edx, 0x80000000
        mov ecx, esi
        jmp short loc_6d1deb
    loc_6d1dc6:
        cmp byte ptr [ebp + 0xf], 0x0
        jne short loc_6d1ddc
        lea ecx, [esi - 0x20]
        mov edi, 0x80000000
        shr edi, cl
        mov ecx, dword ptr [ebp + 0x8]
        or dword ptr [ecx + 0x4], edi
    loc_6d1ddc:
        lea eax, [eax + 4*edx + 0xc4]
        lea ecx, [esi - 0x20]
        mov edx, 0x80000000
    loc_6d1deb:
        shr edx, cl
        or dword ptr [eax], edx
    loc_6d1def:
        mov eax, dword ptr [ebp + 0x10]
        mov dword ptr [ebx], eax
        mov dword ptr [eax + ebx - 0x4], eax
    loc_6d1df8:
        push 0x1
        pop eax
    loc_6d1dfb:
        pop edi
        pop esi
        pop ebx
        leave
        ret
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        test eax, eax
        je loc_6d1ed0
        mov ecx, dword ptr [crt_small_deferred_group_00faeb4c]
        push 0x4000
        shl ecx, 0xf
        add ecx, dword ptr [eax + 0xc]
        push 0x8000
        push ecx
        call dword ptr [VirtualFree]
        mov ecx, dword ptr [crt_small_deferred_group_00faeb4c]
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        mov edx, 0x80000000
        shr edx, cl
        or dword ptr [eax + 0x8], edx
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        mov ecx, dword ptr [crt_small_deferred_group_00faeb4c]
        mov eax, dword ptr [eax + 0x10]
        and dword ptr [eax + 4*ecx + 0xc4], 0x0
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        mov eax, dword ptr [eax + 0x10]
        dec byte ptr [eax + 0x43]
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        mov ecx, dword ptr [eax + 0x10]
        cmp byte ptr [ecx + 0x43], 0x0
        jne short loc_6d1e77
        and dword ptr [eax + 0x4], -0x2
        mov eax, dword ptr [crt_small_deferred_00faeb58]
    loc_6d1e77:
        cmp dword ptr [eax + 0x8], -0x1
        jne short loc_6d1ec9
        cmp dword ptr [crt_small_count_00faeb5c], 0x1
        jle short loc_6d1ec9
        push dword ptr [eax + 0x10]
        push 0x0
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapFree]
        mov eax, dword ptr [crt_small_count_00faeb5c]
        mov edx, dword ptr [crt_small_headers_00faeb60]
        lea eax, [eax + 4*eax]
        shl eax, 0x2
        mov ecx, eax
        mov eax, dword ptr [crt_small_deferred_00faeb58]
        sub ecx, eax
        lea ecx, [ecx + edx - 0x14]
        push ecx
        lea ecx, [eax + 0x14]
        push ecx
        push eax
        call crt_move_006c5390
        add esp, 0xc
        dec dword ptr [crt_small_count_00faeb5c]
    loc_6d1ec9:
        and dword ptr [crt_small_deferred_00faeb58], 0x0
    loc_6d1ed0:
        ret
    }
}

}

// === src/core/crt_small_heap_initialize.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D12B9..006D1300. Capture the late threshold before both read-and-clear operations.
__declspec(noinline) std::int32_t __cdecl initialize_small_heap_006d12b9(volatile std::uint32_t threshold) {
    using Word = std::uint32_t;
    const auto handle = *static_cast<HANDLE const volatile*>(&crt_heap_handle_00faeb68);
    auto* const storage = static_cast<CrtSmallHeader*>(HeapAlloc(handle, 0, 0x140));
    *static_cast<CrtSmallHeader* volatile*>(&crt_small_headers_00faeb60) = storage;
    if (storage == nullptr) return 0;
    const Word wanted = threshold;
    auto* const deferred = reinterpret_cast<volatile Word*>(&crt_small_deferred_00faeb58);
    const auto previous_deferred = *deferred;
    (void)previous_deferred;
    *deferred = 0;
    auto* const count = static_cast<volatile Word*>(&crt_small_count_00faeb5c);
    const auto previous_count = *count;
    (void)previous_count;
    *count = 0;
    *static_cast<CrtSmallHeader* volatile*>(&crt_small_cursor_00faeb50) = storage;
    crt_small_heap_threshold_00faeb64 = wanted;
    *static_cast<volatile Word*>(&crt_small_capacity_00faeb48) = 16;
    return 1;
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)

// === src/core/crt_small_heap_find.cpp ===
namespace nr2003::core {

void* __cdecl crt_small_heap_find_006d1301(void* allocation) {
    const auto count = crt_small_count_00faeb5c;
    auto position = reinterpret_cast<std::uintptr_t>(crt_small_headers_00faeb60);
    const auto end = position + count * 20U;
    while (position < end) {
        auto* header = reinterpret_cast<CrtSmallHeader*>(position);
        if (reinterpret_cast<std::uintptr_t>(allocation) -
            reinterpret_cast<std::uintptr_t>(header->reservation) < 0x100000U) return header;
        position += 20;
    }
    return nullptr;
}

}

// === src/core/crt_small_heap_region.cpp ===
namespace nr2003::core {

const CrtSmallHeapState main_small_heap{
    crt_heap_handle_00faeb68, crt_small_capacity_00faeb48, crt_small_deferred_group_00faeb4c,
    crt_small_cursor_00faeb50, crt_small_deferred_00faeb58, crt_small_count_00faeb5c, crt_small_headers_00faeb60
};

// Main 006D195E, Server 006D146E.
CrtSmallHeader* create_small_region(const CrtSmallHeapState& state) {
    if (state.count == state.capacity) {
        auto* expanded = static_cast<CrtSmallHeader*>(HeapReAlloc(state.heap, 0,
            state.headers, (state.capacity * 5U + 0x50U) * 4U));
        if (!expanded) return nullptr;
        state.capacity += 16;
        state.headers = expanded;
    }
    auto* header = state.headers + state.count;
    header->region = static_cast<CrtSmallRegion*>(HeapAlloc(state.heap, HEAP_ZERO_MEMORY, 0x41C4));
    if (header->region) {
        header->reservation = static_cast<std::uint8_t*>(VirtualAlloc(nullptr, 0x100000, MEM_RESERVE, PAGE_READWRITE));
        if (header->reservation) {
            header->available_groups = 0xFFFFFFFF;
            header->first_bins = 0;
            header->second_bins = 0;
            ++state.count;
            header->region->active_group = -1;
            return header;
        }
        HeapFree(state.heap, 0, header->region);
    }
    return nullptr;
}

CrtSmallHeader* __cdecl create_small_region_006d195e() { return create_small_region(main_small_heap); }

}

// === src/core/crt_small_heap_group.cpp ===
namespace nr2003::core {

std::int32_t __cdecl commit_small_group_006d1a0f(CrtSmallHeader* header) {
    auto* region = header->region;
    std::uint32_t index = 0;
    for (auto mask = header->available_groups; (mask & 0x80000000U) == 0; mask <<= 1) ++index;
    auto& group = region->groups[index];
    const auto group_address = reinterpret_cast<std::uintptr_t>(&group);
    for (unsigned bin = 0; bin < 63; ++bin) {
        auto* anchor = reinterpret_cast<void*>(group_address + bin * 8U);
        group.bins[bin].previous = anchor;
        group.bins[bin].next = anchor;
    }
    const auto base = reinterpret_cast<std::uintptr_t>(header->reservation) + index * 0x8000U;
    if (!VirtualAlloc(reinterpret_cast<void*>(base), 0x8000, MEM_COMMIT, PAGE_READWRITE)) return -1;
    for (unsigned page = 0; base <= base + 0x7000U && page < 8; ++page) {
        auto* words = reinterpret_cast<std::uint32_t*>(base + page * 0x1000U);
        words[2] = 0xFFFFFFFF;
        words[0x3FF] = 0xFFFFFFFF;
        words[3] = 0xFF0;
        words[4] = reinterpret_cast<std::uintptr_t>(words) + 0x100C;
        words[5] = reinterpret_cast<std::uintptr_t>(words) - 0xFF4;
        words[0x3FE] = 0xFF0;
    }
    group.bins[63].next = reinterpret_cast<void*>(base + 12);
    *reinterpret_cast<std::uint32_t*>(base + 20) = group_address + 0x1F8;
    group.bins[63].previous = reinterpret_cast<void*>(base + 0x700C);
    *reinterpret_cast<std::uint32_t*>(base + 0x7010) = group_address + 0x1F8;
    region->first_masks[index] = 0;
    region->second_masks[index] = 1;
    const auto previous_count = region->bin_group_counts[63];
    region->bin_group_counts[63] = static_cast<std::uint8_t>(previous_count + 1);
    if (previous_count == 0) header->second_bins |= 1;
    header->available_groups &= ~(0x80000000U >> (index & 31));
    return static_cast<std::int32_t>(index);
}

}

// === src/core/crt_small_heap_free.cpp ===
namespace nr2003::core {

namespace {

constexpr std::uint32_t group_shift = 15;
constexpr std::uint32_t group_size = 1U << group_shift;

std::uintptr_t address(const void* pointer) {
    return reinterpret_cast<std::uintptr_t>(pointer);
}

std::uint32_t volatile& boundary_tag(std::uintptr_t block) {
    return *reinterpret_cast<std::uint32_t volatile*>(block);
}

void* volatile& next_link(void* node) {
    return *reinterpret_cast<void* volatile*>(address(node) + 4U);
}

void* volatile& previous_link(void* node) {
    return *reinterpret_cast<void* volatile*>(address(node) + 8U);
}

std::uint32_t bin_index(std::uint32_t size) {
    const auto index = (size >> 4) - 1U;
    return index < 63U ? index : 63U;
}

std::uint32_t index_bit(std::uint32_t index) {
    return 0x80000000U >> (index & 31U);
}

std::uint32_t& group_bin_mask(CrtSmallRegion& region, std::uint32_t group, std::uint32_t bin) {
    return bin < 32U ? region.first_masks[group] : region.second_masks[group];
}

std::uint32_t& region_bin_mask(CrtSmallHeader& header, std::uint32_t bin) {
    return bin < 32U ? header.first_bins : header.second_bins;
}

void unlink_block(CrtSmallHeader& header, CrtSmallRegion& region, std::uint32_t group,
    std::uint32_t bin, void* block) {
    auto* const first = next_link(block);
    if (first == previous_link(block)) {
        const auto clear_bit = ~index_bit(bin);
        group_bin_mask(region, group, bin) &= clear_bit;
        if (--region.bin_group_counts[bin] == 0) {
            region_bin_mask(header, bin) &= clear_bit;
        }
    }

    auto* const previous = previous_link(block);
    auto* const next = next_link(block);
    next_link(previous) = next;
    // The first store can overlap the block's own link cells.
    auto* const new_next = next_link(block);
    auto* const new_previous = previous_link(block);
    previous_link(new_next) = new_previous;
}

} // namespace

// Stock Main 006D132C..006D1655 and Server 006D0E3C..006D1165.
void free_small_block(const CrtSmallHeapState& state, CrtSmallHeader* header, void* pointer) {
    auto& region = *header->region;
    const auto group_index = (address(pointer) - address(header->reservation)) >> group_shift;
    auto& group = region.groups[group_index];
    auto block = address(pointer) - 4U;
    auto size = boundary_tag(block) - 1U;
    if ((size & 1U) != 0) return;

    const auto next = block + size;
    const auto next_tag = boundary_tag(next);
    const auto previous_tag = boundary_tag(block - 4U);
    if ((next_tag & 1U) == 0) {
        unlink_block(*header, region, group_index, bin_index(next_tag), reinterpret_cast<void*>(next));
        size += next_tag;
    }

    const bool merge_previous = (previous_tag & 1U) == 0;
    if (merge_previous) {
        block -= previous_tag;
        size += previous_tag;
    }

    const auto bin = bin_index(size);
    bool insert = true;
    if (merge_previous) {
        // A block in the same bin keeps its position in the list.
        const auto previous_bin = bin_index(previous_tag);
        insert = previous_bin != bin;
        if (insert) {
            unlink_block(*header, region, group_index, previous_bin, reinterpret_cast<void*>(block));
        }
    }

    if (insert) {
        auto* const node = reinterpret_cast<void*>(block);
        // Sentinel addresses use the same offsets as free blocks, without a size tag.
        auto* const anchor = reinterpret_cast<void*>(address(&group.bins[bin]) - 4U);
        next_link(node) = next_link(anchor);
        previous_link(node) = anchor;
        next_link(anchor) = node;
        previous_link(next_link(node)) = node;
        auto* const first = next_link(node);
        if (first == previous_link(node)) {
            auto& count = region.bin_group_counts[bin];
            const auto old_count = count;
            count = static_cast<std::uint8_t>(old_count + 1U);
            const auto bit = index_bit(bin);
            if (old_count == 0) region_bin_mask(*header, bin) |= bit;
            group_bin_mask(region, group_index, bin) |= bit;
        }
    }

    boundary_tag(block) = size;
    boundary_tag(block + size - 4U) = size;
    if (--group.allocation_count != 0) return;

    if (auto* deferred = state.deferred) {
        const auto old_group = state.deferred_group;
        auto* const base = reinterpret_cast<void*>(address(deferred->reservation) + old_group * group_size);
        VirtualFree(base, group_size, MEM_DECOMMIT);

        const auto bit = index_bit(state.deferred_group);
        state.deferred->available_groups |= bit;
        deferred = state.deferred;
        const auto decommitted_group = state.deferred_group;
        deferred->region->second_masks[decommitted_group] = 0;
        --state.deferred->region->bin_group_counts[63];
        deferred = state.deferred;
        if (deferred->region->bin_group_counts[63] == 0) {
            deferred->second_bins &= ~1U;
            deferred = state.deferred;
        }

        if (deferred->available_groups == 0xFFFFFFFFU) {
            VirtualFree(deferred->reservation, 0, MEM_RELEASE);
            auto* const removed_region = state.deferred->region;
            HeapFree(state.heap, 0, removed_region);

            const auto count = state.count;
            const auto headers = address(state.headers);
            auto* const removed = state.deferred;
            const auto removed_address = address(removed);
            constexpr auto header_size = sizeof(CrtSmallHeader);
            const auto bytes = headers + (count - 1U) * header_size - removed_address;
            crt_move_006c5390(removed, reinterpret_cast<const void*>(removed_address + header_size), bytes);
            --state.count;
            if (address(header) > address(state.deferred)) {
                header = reinterpret_cast<CrtSmallHeader*>(address(header) - header_size);
            }
            state.cursor = state.headers;
        }
    }
    state.deferred_group = group_index;
    state.deferred = header;
}

void __cdecl crt_small_heap_free_006d132c(void* header, void* pointer) {
    free_small_block(main_small_heap, static_cast<CrtSmallHeader*>(header), pointer);
}

}
