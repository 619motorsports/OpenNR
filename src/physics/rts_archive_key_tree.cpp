#include "rts_archive_key_tree.h"

namespace nr::physics {
namespace {
template<class T> T volatile& field(void* object, std::uint32_t offset = 0) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
void* add(void* pointer, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(pointer) + offset);
}
RtsArchiveKeyOpaque* key(void* pointer) { return reinterpret_cast<RtsArchiveKeyOpaque*>(pointer); }
void rotate_left(void* node) {
    auto* pivot = field<void*>(node, 12);
    const auto moved = field<void*>(pivot, 8);
    field<void*>(node, 12) = moved;
    auto* child = field<void*>(pivot, 8);
    if (child != nullptr) field<void*>(child, 4) = node;
    const auto old_parent = field<void*>(node, 4);
    field<void*>(pivot, 4) = old_parent;
    auto* parent = field<void*>(node, 4);
    if (node == field<void*>(parent, 8)) field<void*>(parent, 8) = pivot;
    else field<void*>(parent, 12) = pivot;
    field<void*>(pivot, 8) = node;
    field<void*>(node, 4) = pivot;
}
void rotate_right(void* node) {
    auto* pivot = field<void*>(node, 8);
    const auto moved = field<void*>(pivot, 12);
    field<void*>(node, 8) = moved;
    auto* child = field<void*>(pivot, 12);
    if (child != nullptr) field<void*>(child, 4) = node;
    const auto old_parent = field<void*>(node, 4);
    field<void*>(pivot, 4) = old_parent;
    auto* parent = field<void*>(node, 4);
    if (node == field<void*>(parent, 8)) field<void*>(parent, 8) = pivot;
    else field<void*>(parent, 12) = pivot;
    field<void*>(pivot, 12) = node;
    field<void*>(node, 4) = pivot;
}
}

// rts.dll 1000AC10, one byte. This is the complete registered native callback.
__declspec(naked) void __cdecl rts_archive_key_exit_1000ac10() { __asm _emit 0xc3 }

// rts.dll 1000ABE0, 41 bytes. No complete allocator or guard owner is inferred.
void* __cdecl rts_archive_key_allocator_1000abe0() {
    const auto guard = field<std::uint8_t>(rts_archive_key_guard_10058f67);
    if ((guard & 1u) == 0) {
        field<std::uint8_t>(rts_archive_key_guard_10058f67) = guard | 1u;
        rts_register_exit_100167b9(rts_archive_key_exit_1000ac10);
    }
    return rts_archive_key_allocator_10058f40;
}

// rts.dll 1000A580, 46 bytes.
void** RtsArchiveKeyOpaque::tree_begin_1000a580(void** output) {
    auto* node = field<void*>(this, 12);
    if (node == nullptr) node = add(this, 4);
    else while (field<void*>(node, 8) != nullptr) node = field<void*>(node, 8);
    auto** destination = *reinterpret_cast<void** volatile*>(&output);
    *reinterpret_cast<void* volatile*>(destination) = node;
    return destination;
}

// rts.dll 1000A5B0, 12 bytes.
void** RtsArchiveKeyOpaque::tree_end_1000a5b0(void** output) {
    auto** destination = *reinterpret_cast<void** volatile*>(&output);
    *reinterpret_cast<void* volatile*>(destination) = add(this, 4);
    return destination;
}

// rts.dll 1000A5C0, 236 bytes. Retain the native lower-bound search and its final signed comparison.
void** RtsArchiveKeyOpaque::tree_find_1000a5c0(void** output, void* input) {
    auto* node = field<void*>(this, 12);
    void* candidate = nullptr;
    void* query = nullptr;
    if (node != nullptr) {
        query = *reinterpret_cast<void* volatile*>(&input);
        do {
            if ((rts_archive_key_less_1000adf0(add(node, 16), query) & 255u) != 0) node = field<void*>(node, 12);
            else { candidate = node; node = field<void*>(node, 8); }
        } while (node != nullptr);
    }
    bool before = false;
    if (candidate != nullptr) {
        auto* candidate_key = add(candidate, 16);
        auto* buffer = field<void*>(query, 4);
        if (buffer != nullptr) {
            const auto query_size = field<std::uint32_t>(query);
            auto* text = add(buffer, 8);
            field<std::uint8_t>(text, query_size) = 0;
            if (text != nullptr) {
                if (key(candidate_key)->text_1000ab60() != nullptr) {
                    const auto candidate_size = field<std::uint32_t>(candidate_key);
                    auto remaining = static_cast<std::int32_t>(query_size) < static_cast<std::int32_t>(candidate_size) ? query_size : candidate_size;
                    auto* left = key(query)->text_1000ab60();
                    auto* right = key(candidate_key)->text_1000ab60();
                    while (remaining != 0) {
                        const auto a = field<std::uint8_t>(left);
                        const auto b = field<std::uint8_t>(right);
                        if (a != b) break;
                        left = static_cast<char*>(add(left, 1));
                        right = static_cast<char*>(add(right, 1));
                        --remaining;
                    }
                    const auto a = field<std::int8_t>(left);
                    const auto b = field<std::int8_t>(right);
                    before = a != b ? a < b : field<std::int32_t>(query) < field<std::int32_t>(candidate_key);
                }
            } else before = key(candidate_key)->text_1000ab60() != nullptr;
        } else before = key(candidate_key)->text_1000ab60() != nullptr;
    }
    auto** destination = *reinterpret_cast<void** volatile*>(&output);
    *reinterpret_cast<void* volatile*>(destination) = candidate != nullptr && !before ? candidate : add(this, 4);
    return destination;
}

// rts.dll 1000A6B0, 572 bytes. Allocation failure returns the real sentinel without changing the tree.
// RTS 1000A6B0: 572 bytes. Retain public query/output words and node-allocation packet.
__declspec(naked) void** __thiscall RtsArchiveKeyOpaque::tree_insert_1000a6b0(void**, void*) {
    __asm {
        sub esp, 8h
        push ebx
        mov ebx, ecx
        push ebp
        mov dword ptr [esp + 0ch], ebx
        call rts_archive_key_allocator_1000abe0
        push offset rts_profile_node_name_1002b190
        push 1h
        push 26h
        lea ecx, [eax + 26h]
        call RtsProfileOpaque::allocate_node_100027c0
        mov ebp, eax
        test ebp, ebp
        mov dword ptr [esp + 8h], ebp
        je allocation_failed
        push esi
        push edi
        mov ecx, ebp
        call RtsProfileOpaque::construct_tree_100027f0
        mov eax, dword ptr [esp + 20h]
        lea ecx, [ebp + 10h]
        push eax
        call RtsArchiveKeyOpaque::copy_record_1000a9a0
        mov edi, dword ptr [ebx + 0ch]
        add ebx, 4h
        test edi, edi
        mov esi, ebp
        mov cl, 1h
        je branch_07e
    branch_053:
        mov edx, dword ptr [esp + 20h]
        lea ecx, [edi + 10h]
        push ecx
        push edx
        mov ebx, edi
        call rts_archive_key_less_1000adf0
        add esp, 8h
        test al, al
        je branch_071
        mov edi, dword ptr [edi + 8h]
        mov cl, 1h
        jmp branch_076
    branch_071:
        mov edi, dword ptr [edi + 0ch]
        xor cl, cl
    branch_076:
        test edi, edi
        jne branch_053
        mov ebp, dword ptr [esp + 10h]
    branch_07e:
        lea eax, [ebp + 4h]
        test cl, cl
        mov dword ptr [eax], ebx
        je branch_08c
        mov dword ptr [ebx + 8h], ebp
        jmp branch_08f
    branch_08c:
        mov dword ptr [ebx + 0ch], ebp
    branch_08f:
        mov ebx, dword ptr [esp + 14h]
        mov dword ptr [ebp], 1h
        mov ecx, dword ptr [eax]
        lea edi, [ebx + 4h]
        cmp ecx, edi
        je branch_20d
    branch_0a7:
        mov ecx, dword ptr [eax]
        cmp dword ptr [ecx], 1h
        jne branch_20d
        mov edx, dword ptr [ecx + 4h]
        cmp ecx, dword ptr [edx + 8h]
        jne branch_171
        mov edx, dword ptr [edx + 0ch]
        test edx, edx
        je branch_0eb
        cmp dword ptr [edx], 1h
        jne branch_0eb
    branch_0ca:
        mov dword ptr [ecx], 0h
        mov dword ptr [edx], 0h
        mov ecx, dword ptr [eax]
        mov edx, dword ptr [ecx + 4h]
        mov dword ptr [edx], 1h
        mov eax, dword ptr [eax]
        mov esi, dword ptr [eax + 4h]
        jmp branch_1ff
    branch_0eb:
        cmp esi, dword ptr [ecx + 0ch]
        jne branch_122
        mov esi, ecx
        mov ecx, dword ptr [esi + 0ch]
        mov edx, dword ptr [ecx + 8h]
        mov dword ptr [esi + 0ch], edx
        mov eax, dword ptr [ecx + 8h]
        test eax, eax
        je branch_105
        mov dword ptr [eax + 4h], esi
    branch_105:
        mov edx, dword ptr [esi + 4h]
        lea eax, [esi + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax]
        cmp esi, dword ptr [edx + 8h]
        jne branch_11a
        mov dword ptr [edx + 8h], ecx
        jmp branch_11d
    branch_11a:
        mov dword ptr [edx + 0ch], ecx
    branch_11d:
        mov dword ptr [ecx + 8h], esi
        mov dword ptr [eax], ecx
    branch_122:
        mov ecx, dword ptr [eax]
        mov dword ptr [ecx], 0h
        mov edx, dword ptr [eax]
        mov ecx, dword ptr [edx + 4h]
        mov dword ptr [ecx], 1h
        mov edx, dword ptr [eax]
        mov eax, dword ptr [edx + 4h]
        mov ecx, dword ptr [eax + 8h]
        mov edx, dword ptr [ecx + 0ch]
        mov dword ptr [eax + 8h], edx
        mov edx, dword ptr [ecx + 0ch]
        test edx, edx
        je branch_14d
        mov dword ptr [edx + 4h], eax
    branch_14d:
        mov edx, dword ptr [eax + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax + 4h]
        cmp eax, dword ptr [edx + 8h]
        jne branch_166
        mov dword ptr [edx + 8h], ecx
        mov dword ptr [ecx + 0ch], eax
        jmp branch_1fc
    branch_166:
        mov dword ptr [edx + 0ch], ecx
        mov dword ptr [ecx + 0ch], eax
        jmp branch_1fc
    branch_171:
        mov edx, dword ptr [edx + 8h]
        test edx, edx
        je branch_181
        cmp dword ptr [edx], 1h
        je branch_0ca
    branch_181:
        cmp esi, dword ptr [ecx + 8h]
        jne branch_1b8
        mov esi, ecx
        mov ecx, dword ptr [esi + 8h]
        mov edx, dword ptr [ecx + 0ch]
        mov dword ptr [esi + 8h], edx
        mov eax, dword ptr [ecx + 0ch]
        test eax, eax
        je branch_19b
        mov dword ptr [eax + 4h], esi
    branch_19b:
        mov edx, dword ptr [esi + 4h]
        lea eax, [esi + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax]
        cmp esi, dword ptr [edx + 8h]
        jne branch_1b0
        mov dword ptr [edx + 8h], ecx
        jmp branch_1b3
    branch_1b0:
        mov dword ptr [edx + 0ch], ecx
    branch_1b3:
        mov dword ptr [ecx + 0ch], esi
        mov dword ptr [eax], ecx
    branch_1b8:
        mov ecx, dword ptr [eax]
        mov dword ptr [ecx], 0h
        mov edx, dword ptr [eax]
        mov ecx, dword ptr [edx + 4h]
        mov dword ptr [ecx], 1h
        mov edx, dword ptr [eax]
        mov eax, dword ptr [edx + 4h]
        mov ecx, dword ptr [eax + 0ch]
        mov edx, dword ptr [ecx + 8h]
        mov dword ptr [eax + 0ch], edx
        mov edx, dword ptr [ecx + 8h]
        test edx, edx
        je branch_1e3
        mov dword ptr [edx + 4h], eax
    branch_1e3:
        mov edx, dword ptr [eax + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax + 4h]
        cmp eax, dword ptr [edx + 8h]
        jne branch_1f6
        mov dword ptr [edx + 8h], ecx
        jmp branch_1f9
    branch_1f6:
        mov dword ptr [edx + 0ch], ecx
    branch_1f9:
        mov dword ptr [ecx + 8h], eax
    branch_1fc:
        mov dword ptr [eax + 4h], ecx
    branch_1ff:
        mov ecx, dword ptr [esi + 4h]
        lea eax, [esi + 4h]
        cmp ecx, edi
        jne branch_0a7
    branch_20d:
        mov eax, dword ptr [ebx + 0ch]
        pop edi
        pop esi
        mov dword ptr [eax], 0h
        mov eax, dword ptr [ebx]
        inc eax
        mov dword ptr [ebx], eax
        mov eax, dword ptr [esp + 14h]
        mov dword ptr [eax], ebp
        pop ebp
        pop ebx
        add esp, 8h
        ret 8h
    allocation_failed:
        mov eax, dword ptr [esp + 14h]
        add ebx, 4h
        pop ebp
        mov dword ptr [eax], ebx
        pop ebx
        add esp, 8h
        ret 8h
    }
}

// RTS 1000A8F0, complete native frame and outgoing argument homes.
#pragma runtime_checks("", off)
__declspec(naked) void RtsArchiveKeyOpaque::clear_subtree_1000a8f0(void* input) {
    __asm {
    native_1000a8f0:
        push	ebx
    native_1000a8f1:
        push	esi
    native_1000a8f2:
        mov	esi, dword ptr [esp + 0ch]
    native_1000a8f6:
        push	edi
    native_1000a8f7:
        xor	edi, edi
    native_1000a8f9:
        mov	ebx, ecx
    native_1000a8fb:
        cmp	esi, edi
    native_1000a8fd:
        je	native_1000a992
    native_1000a903:
        mov	eax, dword ptr [esi + 8h]
    native_1000a906:
        cmp	eax, edi
    native_1000a908:
        je	native_1000a910
    native_1000a90a:
        push	eax
    native_1000a90b:
        call	native_1000a8f0
    native_1000a910:
        mov	eax, dword ptr [esi + 0ch]
    native_1000a913:
        mov	dword ptr [esi + 8h], edi
    native_1000a916:
        cmp	eax, edi
    native_1000a918:
        je	native_1000a922
    native_1000a91a:
        push	eax
    native_1000a91b:
        mov	ecx, ebx
    native_1000a91d:
        call	native_1000a8f0
    native_1000a922:
        mov	al, byte ptr [rts_archive_key_guard_10058f67]
    native_1000a927:
        mov	dword ptr [esi + 0ch], edi
    native_1000a92a:
        test	al, 1h
    native_1000a92c:
        jne	native_1000a946
    native_1000a92e:
        mov	dl, al
    native_1000a930:
        push	rts_archive_key_exit_1000ac10
    native_1000a935:
        or	dl, 1h
    native_1000a938:
        mov	byte ptr [rts_archive_key_guard_10058f67], dl
    native_1000a93e:
        call	rts_register_exit_100167b9
    native_1000a943:
        add	esp, 4h
    native_1000a946:
        mov	dword ptr [esi + 10h], edi
    native_1000a949:
        mov	eax, dword ptr [esi + 14h]
    native_1000a94c:
        cmp	eax, edi
    native_1000a94e:
        je	native_1000a960
    native_1000a950:
        mov	ecx, dword ptr [eax]
    native_1000a952:
        dec	ecx
    native_1000a953:
        mov	dword ptr [eax], ecx
    native_1000a955:
        jne	native_1000a960
    native_1000a957:
        push	eax
    native_1000a958:
        call	rts_memory_free_1000c5b0
    native_1000a95d:
        add	esp, 4h
    native_1000a960:
        mov	al, byte ptr [rts_archive_key_guard_10058f67]
    native_1000a965:
        mov	dword ptr [esi + 14h], edi
    native_1000a968:
        test	al, 1h
    native_1000a96a:
        jne	native_1000a984
    native_1000a96c:
        mov	dl, al
    native_1000a96e:
        push	rts_archive_key_exit_1000ac10
    native_1000a973:
        or	dl, 1h
    native_1000a976:
        mov	byte ptr [rts_archive_key_guard_10058f67], dl
    native_1000a97c:
        call	rts_register_exit_100167b9
    native_1000a981:
        add	esp, 4h
    native_1000a984:
        push	esi
    native_1000a985:
        call	rts_memory_free_1000c5b0
    native_1000a98a:
        mov	eax, dword ptr [ebx]
    native_1000a98c:
        add	esp, 4h
    native_1000a98f:
        dec	eax
    native_1000a990:
        mov	dword ptr [ebx], eax
    native_1000a992:
        pop	edi
    native_1000a993:
        pop	esi
    native_1000a994:
        pop	ebx
    native_1000a995:
        ret	4h
    }
}
#pragma runtime_checks("", restore)

}
