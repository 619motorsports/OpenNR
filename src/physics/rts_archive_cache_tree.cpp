#include "rts_archive_file.h"

namespace nr::physics {
using archive_detail::field;
using archive_detail::add;
namespace {
void* lower_bound(void* cache, void* temporary) {
    auto* node = field<void*>(cache, 0x28);
    void* candidate = nullptr;
    if (node) {
        const auto key = field<std::uint32_t>(temporary);
        do {
            auto* entry = field<void*>(node, 0x10);
            if (field<std::uint32_t>(entry) < key) node = field<void*>(node, 12);
            else { candidate = node; node = field<void*>(node, 8); }
        } while (node);
        if (candidate && key >= field<std::uint32_t>(field<void*>(candidate, 0x10))) return candidate;
    }
    return add(cache, 0x20);
}
void rotate(void* node, std::uint32_t child_offset, std::uint32_t opposite_offset) {
    auto* child = field<void*>(node, child_offset);
    auto* inner = field<void*>(child, opposite_offset);
    field<void*>(node, child_offset) = inner;
    inner = field<void*>(child, opposite_offset);
    if (inner) field<void*>(inner, 4) = node;
    auto* parent = field<void*>(node, 4);
    field<void*>(child, 4) = parent;
    parent = field<void*>(node, 4);
    if (node == field<void*>(parent, 8)) field<void*>(parent, 8) = child;
    else field<void*>(parent, 12) = child;
    field<void*>(child, opposite_offset) = node;
    field<void*>(node, 4) = child;
}
}

// rts.dll 10003540, 260 bytes. Tree removal and LRU removal retain separate callback epochs.
void __thiscall RtsArchiveCacheOpaque::remove_10003540(void* key) {
    std::uint32_t temporary[6];
    auto* temp = reinterpret_cast<RtsArchiveCacheEntryOpaque*>(temporary);
    temp->construct_10003340(nullptr, key, 0);
    auto* node = lower_bound(this, temporary);
    if (node != add(this, 0x20)) {
        const auto count = field<std::uint32_t>(this, 0x1c);
        auto* entry = field<void*>(node, 0x10);
        if (count) {
            rts_profile_next_node_100024c0(node);
            field<std::uint32_t>(this, 0x1c) = field<std::uint32_t>(this, 0x1c) - 1;
            reinterpret_cast<RtsProfileOpaque*>(add(this, 0x20))->remove_node_10012af0(node);
            auto guard = field<std::uint8_t>(rts_archive_cache_guard_10058f95);
            field<void*>(node, 8) = nullptr;
            field<void*>(node, 12) = nullptr;
            field<void*>(node, 4) = nullptr;
            if (!(guard & 1)) {
                field<std::uint8_t>(rts_archive_cache_guard_10058f95) = guard | 1;
                rts_register_exit_100167b9(rts_archive_cache_exit_10004280);
                guard = field<std::uint8_t>(rts_archive_cache_guard_10058f95);
                if (!(guard & 1)) {
                    field<std::uint8_t>(rts_archive_cache_guard_10058f95) = guard | 1;
                    rts_register_exit_100167b9(rts_archive_cache_exit_10004280);
                }
            }
            rts_memory_free_1000c5b0(node);
        }
        auto* next = field<void*>(entry, 0x10);
        auto* previous = field<void*>(entry, 12);
        field<void*>(next, 12) = previous;
        field<void*>(previous, 0x10) = next;
        reinterpret_cast<RtsArchiveCacheEntryOpaque*>(entry)->destroy_10003480();
        rts_memory_free_1000c5b0(entry);
    }
    temp->destroy_10003480();
}

// rts.dll 10003760, 282 bytes. The live incoming key slot becomes the selected entry pointer.
__declspec(noinline) std::uint32_t __thiscall RtsArchiveCacheOpaque::activate_10003760(void*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    struct Scratch { void* allocated; std::uint32_t temporary[6]; } scratch;
    static_assert(sizeof(Scratch) == 28);
    static_assert(offsetof(Scratch, temporary) == 4);
    auto* key = reinterpret_cast<void*>(words[0]);
    auto* temp = reinterpret_cast<RtsArchiveCacheEntryOpaque*>(scratch.temporary);
    temp->construct_10003340(nullptr, key, 0);
    auto* node = lower_bound(this, scratch.temporary);
    std::uint32_t created = 0;
    void* entry;
    if (node == add(this, 0x20)) {
        const auto bytes = field<std::uint32_t>(key, 4);
        reserve_10003710(bytes);
        const auto allocated = rts_memory_allocate_1000c530(&scratch.allocated, 24);
        auto* storage = allocated ? *reinterpret_cast<void* volatile*>(&scratch.allocated) : nullptr;
        if (!allocated || !storage) {
            words[0] = 0;
            return temp->destroy_10003480() & 0xffffff00;
        }
        entry = reinterpret_cast<RtsArchiveCacheEntryOpaque*>(storage)->construct_10003340(this, key, bytes);
        words[0] = reinterpret_cast<std::uintptr_t>(entry);
        if (!entry) return temp->destroy_10003480() & 0xffffff00;
        reinterpret_cast<RtsArchiveCacheTreeOpaque*>(add(this, 0x1c))->insert_10003f70(
            &scratch.allocated, reinterpret_cast<void**>(const_cast<std::uint32_t*>(words)));
        entry = reinterpret_cast<void*>(words[0]);
        created = 1;
    } else {
        entry = field<void*>(node, 0x10);
        words[0] = reinterpret_cast<std::uintptr_t>(entry);
    }
    auto* next = field<void*>(entry, 0x10);
    if (next) {
        auto* previous = field<void*>(entry, 12);
        field<void*>(next, 12) = previous;
        entry = reinterpret_cast<void*>(words[0]);
    }
    auto* previous = field<void*>(entry, 12);
    if (previous) {
        auto* late_next = field<void*>(entry, 0x10);
        field<void*>(previous, 0x10) = late_next;
        entry = reinterpret_cast<void*>(words[0]);
    }
    auto* tail = field<void*>(this, 12);
    field<void*>(entry, 12) = tail;
    entry = reinterpret_cast<void*>(words[0]);
    field<void*>(entry, 0x10) = this;
    entry = reinterpret_cast<void*>(words[0]);
    field<void*>(tail, 0x10) = entry;
    entry = reinterpret_cast<void*>(words[0]);
    field<void*>(this, 12) = entry;
    const auto result = temp->destroy_10003480();
    return (result & 0xffffff00) | created;
}

// rts.dll 10003F70, 532 bytes. This tree compares pointer keys and uses DWORD colors.
// RTS 10003F70: 532 bytes. Retain public query/output words and node-allocation packet.
__declspec(naked) void** __thiscall RtsArchiveCacheTreeOpaque::insert_10003f70(void**, void**) {
    __asm {
        push ebx
        push ebp
        mov ebp, ecx
        call rts_archive_cache_allocator_10004250
        push offset rts_profile_node_name_1002b190
        push 1h
        push 14h
        lea ecx, [eax + 14h]
        call RtsProfileOpaque::allocate_node_100027c0
        mov ebx, eax
        test ebx, ebx
        je allocation_failed
        push esi
        push edi
        mov ecx, ebx
        call RtsProfileOpaque::construct_tree_100027f0
        mov eax, dword ptr [esp + 18h]
        mov ecx, ebx
        lea edi, [ebp + 4h]
        mov dl, 1h
        mov esi, dword ptr [eax]
        mov eax, dword ptr [ebp + 0ch]
        test eax, eax
        mov dword ptr [ebx + 10h], esi
        je branch_05f
        mov esi, dword ptr [esi]
    branch_046:
        mov edx, dword ptr [eax + 10h]
        mov edi, eax
        cmp esi, dword ptr [edx]
        jae branch_056
        mov eax, dword ptr [eax + 8h]
        mov dl, 1h
        jmp branch_05b
    branch_056:
        mov eax, dword ptr [eax + 0ch]
        xor dl, dl
    branch_05b:
        test eax, eax
        jne branch_046
    branch_05f:
        lea eax, [ebx + 4h]
        test dl, dl
        mov dword ptr [eax], edi
        je branch_06d
        mov dword ptr [edi + 8h], ebx
        jmp branch_070
    branch_06d:
        mov dword ptr [edi + 0ch], ebx
    branch_070:
        mov dword ptr [ebx], 1h
        mov edx, dword ptr [eax]
        lea edi, [ebp + 4h]
        cmp edx, edi
        je branch_1e9
    branch_083:
        mov edx, dword ptr [eax]
        cmp dword ptr [edx], 1h
        jne branch_1e9
        mov esi, dword ptr [edx + 4h]
        cmp edx, dword ptr [esi + 8h]
        jne branch_14d
        mov esi, dword ptr [esi + 0ch]
        test esi, esi
        je branch_0c7
        cmp dword ptr [esi], 1h
        jne branch_0c7
    branch_0a6:
        mov dword ptr [edx], 0h
        mov dword ptr [esi], 0h
        mov ecx, dword ptr [eax]
        mov edx, dword ptr [ecx + 4h]
        mov dword ptr [edx], 1h
        mov eax, dword ptr [eax]
        mov ecx, dword ptr [eax + 4h]
        jmp branch_1db
    branch_0c7:
        cmp ecx, dword ptr [edx + 0ch]
        jne branch_0fe
        mov ecx, edx
        mov edx, dword ptr [ecx + 0ch]
        mov eax, dword ptr [edx + 8h]
        mov dword ptr [ecx + 0ch], eax
        mov eax, dword ptr [edx + 8h]
        test eax, eax
        je branch_0e1
        mov dword ptr [eax + 4h], ecx
    branch_0e1:
        mov esi, dword ptr [ecx + 4h]
        lea eax, [ecx + 4h]
        mov dword ptr [edx + 4h], esi
        mov esi, dword ptr [eax]
        cmp ecx, dword ptr [esi + 8h]
        jne branch_0f6
        mov dword ptr [esi + 8h], edx
        jmp branch_0f9
    branch_0f6:
        mov dword ptr [esi + 0ch], edx
    branch_0f9:
        mov dword ptr [edx + 8h], ecx
        mov dword ptr [eax], edx
    branch_0fe:
        mov edx, dword ptr [eax]
        mov dword ptr [edx], 0h
        mov edx, dword ptr [eax]
        mov edx, dword ptr [edx + 4h]
        mov dword ptr [edx], 1h
        mov eax, dword ptr [eax]
        mov eax, dword ptr [eax + 4h]
        mov edx, dword ptr [eax + 8h]
        mov esi, dword ptr [edx + 0ch]
        mov dword ptr [eax + 8h], esi
        mov esi, dword ptr [edx + 0ch]
        test esi, esi
        je branch_129
        mov dword ptr [esi + 4h], eax
    branch_129:
        mov esi, dword ptr [eax + 4h]
        mov dword ptr [edx + 4h], esi
        mov esi, dword ptr [eax + 4h]
        cmp eax, dword ptr [esi + 8h]
        jne branch_142
        mov dword ptr [esi + 8h], edx
        mov dword ptr [edx + 0ch], eax
        jmp branch_1d8
    branch_142:
        mov dword ptr [esi + 0ch], edx
        mov dword ptr [edx + 0ch], eax
        jmp branch_1d8
    branch_14d:
        mov esi, dword ptr [esi + 8h]
        test esi, esi
        je branch_15d
        cmp dword ptr [esi], 1h
        je branch_0a6
    branch_15d:
        cmp ecx, dword ptr [edx + 8h]
        jne branch_194
        mov ecx, edx
        mov edx, dword ptr [ecx + 8h]
        mov eax, dword ptr [edx + 0ch]
        mov dword ptr [ecx + 8h], eax
        mov eax, dword ptr [edx + 0ch]
        test eax, eax
        je branch_177
        mov dword ptr [eax + 4h], ecx
    branch_177:
        mov esi, dword ptr [ecx + 4h]
        lea eax, [ecx + 4h]
        mov dword ptr [edx + 4h], esi
        mov esi, dword ptr [eax]
        cmp ecx, dword ptr [esi + 8h]
        jne branch_18c
        mov dword ptr [esi + 8h], edx
        jmp branch_18f
    branch_18c:
        mov dword ptr [esi + 0ch], edx
    branch_18f:
        mov dword ptr [edx + 0ch], ecx
        mov dword ptr [eax], edx
    branch_194:
        mov edx, dword ptr [eax]
        mov dword ptr [edx], 0h
        mov edx, dword ptr [eax]
        mov edx, dword ptr [edx + 4h]
        mov dword ptr [edx], 1h
        mov eax, dword ptr [eax]
        mov eax, dword ptr [eax + 4h]
        mov edx, dword ptr [eax + 0ch]
        mov esi, dword ptr [edx + 8h]
        mov dword ptr [eax + 0ch], esi
        mov esi, dword ptr [edx + 8h]
        test esi, esi
        je branch_1bf
        mov dword ptr [esi + 4h], eax
    branch_1bf:
        mov esi, dword ptr [eax + 4h]
        mov dword ptr [edx + 4h], esi
        mov esi, dword ptr [eax + 4h]
        cmp eax, dword ptr [esi + 8h]
        jne branch_1d2
        mov dword ptr [esi + 8h], edx
        jmp branch_1d5
    branch_1d2:
        mov dword ptr [esi + 0ch], edx
    branch_1d5:
        mov dword ptr [edx + 8h], eax
    branch_1d8:
        mov dword ptr [eax + 4h], edx
    branch_1db:
        mov edx, dword ptr [ecx + 4h]
        lea eax, [ecx + 4h]
        cmp edx, edi
        jne branch_083
    branch_1e9:
        mov eax, dword ptr [ebp]
        mov ecx, dword ptr [ebp + 0ch]
        inc eax
        pop edi
        mov dword ptr [ebp], eax
        mov eax, dword ptr [esp + 10h]
        pop esi
        pop ebp
        mov dword ptr [eax], ebx
        mov dword ptr [ecx], 0h
        pop ebx
        ret 8h
    allocation_failed:
        mov eax, dword ptr [esp + 0ch]
        add ebp, 4h
        mov dword ptr [eax], ebp
        pop ebp
        pop ebx
        ret 8h
    }
}
}
