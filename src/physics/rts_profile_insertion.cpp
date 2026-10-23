#include "rts_tree_lifecycle.h"

namespace nr::physics {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}

void* parent_slot(void* node) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(node) + 4);
}

// Both native insertion bodies contain this same fixup, with the rotations inlined.
void balance(void* tree, void* inserted) {
    auto* working = inserted;
    auto* slot = parent_slot(inserted);
    auto* end = parent_slot(tree);
    auto* parent = field<void*>(slot, 0);
    while (parent != end) {
        parent = field<void*>(slot, 0);
        if (field<std::uint32_t>(parent, 0) != 1)
            break;
        auto* grandparent = field<void*>(parent, 4);
        if (parent == field<void*>(grandparent, 8)) {
            auto* uncle = field<void*>(grandparent, 12);
            if (uncle != nullptr && field<std::uint32_t>(uncle, 0) == 1) {
                field<std::uint32_t>(parent, 0) = 0;
                field<std::uint32_t>(uncle, 0) = 0;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                field<std::uint32_t>(grandparent, 0) = 1;
                parent = field<void*>(slot, 0);
                working = field<void*>(parent, 4);
            } else {
                if (working == field<void*>(parent, 12)) {
                    working = parent;
                    reinterpret_cast<RtsProfileOpaque*>(working)->rotate_left_10011f20();
                    slot = parent_slot(working);
                }
                parent = field<void*>(slot, 0);
                field<std::uint32_t>(parent, 0) = 0;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                field<std::uint32_t>(grandparent, 0) = 1;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                reinterpret_cast<RtsProfileOpaque*>(grandparent)->rotate_right_10011f60();
            }
        } else {
            auto* uncle = field<void*>(grandparent, 8);
            if (uncle != nullptr && field<std::uint32_t>(uncle, 0) == 1) {
                field<std::uint32_t>(parent, 0) = 0;
                field<std::uint32_t>(uncle, 0) = 0;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                field<std::uint32_t>(grandparent, 0) = 1;
                parent = field<void*>(slot, 0);
                working = field<void*>(parent, 4);
            } else {
                if (working == field<void*>(parent, 8)) {
                    working = parent;
                    reinterpret_cast<RtsProfileOpaque*>(working)->rotate_right_10011f60();
                    slot = parent_slot(working);
                }
                parent = field<void*>(slot, 0);
                field<std::uint32_t>(parent, 0) = 0;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                field<std::uint32_t>(grandparent, 0) = 1;
                parent = field<void*>(slot, 0);
                grandparent = field<void*>(parent, 4);
                reinterpret_cast<RtsProfileOpaque*>(grandparent)->rotate_left_10011f20();
            }
        }
        parent = field<void*>(working, 4);
        slot = parent_slot(working);
    }
    auto* root = field<void*>(tree, 12);
    field<std::uint32_t>(root, 0) = 0;
    const auto count = field<std::uint32_t>(tree, 0);
    field<std::uint32_t>(tree, 0) = count + 1;
}
}

// rts.dll 10012010, 573 bytes. Duplicate names still follow the right branch.
// RTS 10012010: 573 bytes. Retain public query/output words and node-allocation packet.
__declspec(naked) void** __thiscall RtsProfileOpaque::insert_value_10012010(void**, void**) {
    __asm {
        sub esp, 8h
        push ebx
        mov ebx, ecx
        push ebp
        mov dword ptr [esp + 0ch], ebx
        call rts_profile_section_pool_100126a0
        push offset rts_profile_node_name_1002b190
        push 1h
        push 14h
        lea ecx, [eax + 14h]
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
        mov edi, dword ptr [ebx + 0ch]
        add ebx, 4h
        mov esi, ebp
        mov eax, dword ptr [eax]
        mov cl, 1h
        test edi, edi
        mov dword ptr [ebp + 10h], eax
        je branch_07c
        mov ebp, dword ptr [eax + 4h]
    branch_052:
        mov ecx, dword ptr [edi + 10h]
        mov ebx, edi
        mov edx, dword ptr [ecx + 4h]
        push edx
        push ebp
        call rts_compare_profile_names_100180e0
        add esp, 8h
        test eax, eax
        jge branch_06f
        mov edi, dword ptr [edi + 8h]
        mov cl, 1h
        jmp branch_074
    branch_06f:
        mov edi, dword ptr [edi + 0ch]
        xor cl, cl
    branch_074:
        test edi, edi
        jne branch_052
        mov ebp, dword ptr [esp + 10h]
    branch_07c:
        lea eax, [ebp + 4h]
        test cl, cl
        mov dword ptr [eax], ebx
        je branch_08a
        mov dword ptr [ebx + 8h], ebp
        jmp branch_08d
    branch_08a:
        mov dword ptr [ebx + 0ch], ebp
    branch_08d:
        mov edi, dword ptr [esp + 14h]
        mov dword ptr [ebp], 1h
        mov edx, dword ptr [eax]
        lea ecx, [edi + 4h]
        cmp edx, ecx
        je branch_20e
    branch_0a5:
        mov ecx, dword ptr [eax]
        cmp dword ptr [ecx], 1h
        jne branch_20e
        mov edx, dword ptr [ecx + 4h]
        cmp ecx, dword ptr [edx + 8h]
        jne branch_16f
        mov edx, dword ptr [edx + 0ch]
        test edx, edx
        je branch_0e9
        cmp dword ptr [edx], 1h
        jne branch_0e9
    branch_0c8:
        mov dword ptr [ecx], 0h
        mov dword ptr [edx], 0h
        mov ecx, dword ptr [eax]
        mov edx, dword ptr [ecx + 4h]
        mov dword ptr [edx], 1h
        mov eax, dword ptr [eax]
        mov esi, dword ptr [eax + 4h]
        jmp branch_1fd
    branch_0e9:
        cmp esi, dword ptr [ecx + 0ch]
        jne branch_120
        mov esi, ecx
        mov ecx, dword ptr [esi + 0ch]
        mov edx, dword ptr [ecx + 8h]
        mov dword ptr [esi + 0ch], edx
        mov eax, dword ptr [ecx + 8h]
        test eax, eax
        je branch_103
        mov dword ptr [eax + 4h], esi
    branch_103:
        mov edx, dword ptr [esi + 4h]
        lea eax, [esi + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax]
        cmp esi, dword ptr [edx + 8h]
        jne branch_118
        mov dword ptr [edx + 8h], ecx
        jmp branch_11b
    branch_118:
        mov dword ptr [edx + 0ch], ecx
    branch_11b:
        mov dword ptr [ecx + 8h], esi
        mov dword ptr [eax], ecx
    branch_120:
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
        je branch_14b
        mov dword ptr [edx + 4h], eax
    branch_14b:
        mov edx, dword ptr [eax + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax + 4h]
        cmp eax, dword ptr [edx + 8h]
        jne branch_164
        mov dword ptr [edx + 8h], ecx
        mov dword ptr [ecx + 0ch], eax
        jmp branch_1fa
    branch_164:
        mov dword ptr [edx + 0ch], ecx
        mov dword ptr [ecx + 0ch], eax
        jmp branch_1fa
    branch_16f:
        mov edx, dword ptr [edx + 8h]
        test edx, edx
        je branch_17f
        cmp dword ptr [edx], 1h
        je branch_0c8
    branch_17f:
        cmp esi, dword ptr [ecx + 8h]
        jne branch_1b6
        mov esi, ecx
        mov ecx, dword ptr [esi + 8h]
        mov edx, dword ptr [ecx + 0ch]
        mov dword ptr [esi + 8h], edx
        mov eax, dword ptr [ecx + 0ch]
        test eax, eax
        je branch_199
        mov dword ptr [eax + 4h], esi
    branch_199:
        mov edx, dword ptr [esi + 4h]
        lea eax, [esi + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax]
        cmp esi, dword ptr [edx + 8h]
        jne branch_1ae
        mov dword ptr [edx + 8h], ecx
        jmp branch_1b1
    branch_1ae:
        mov dword ptr [edx + 0ch], ecx
    branch_1b1:
        mov dword ptr [ecx + 0ch], esi
        mov dword ptr [eax], ecx
    branch_1b6:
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
        je branch_1e1
        mov dword ptr [edx + 4h], eax
    branch_1e1:
        mov edx, dword ptr [eax + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax + 4h]
        cmp eax, dword ptr [edx + 8h]
        jne branch_1f4
        mov dword ptr [edx + 8h], ecx
        jmp branch_1f7
    branch_1f4:
        mov dword ptr [edx + 0ch], ecx
    branch_1f7:
        mov dword ptr [ecx + 8h], eax
    branch_1fa:
        mov dword ptr [eax + 4h], ecx
    branch_1fd:
        mov edx, dword ptr [esi + 4h]
        lea eax, [esi + 4h]
        lea ecx, [edi + 4h]
        cmp edx, ecx
        jne branch_0a5
    branch_20e:
        mov eax, dword ptr [edi + 0ch]
        mov dword ptr [eax], 0h
        mov eax, dword ptr [edi]
        inc eax
        mov dword ptr [edi], eax
        mov eax, dword ptr [esp + 1ch]
        pop edi
        pop esi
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

// rts.dll 10012260, 593 bytes. Nullable names retain the native repeated name read.
// RTS 10012260: 593 bytes. Retain public query/output words and node-allocation packet.
__declspec(naked) void** __thiscall RtsProfileOpaque::insert_section_10012260(void**, void**) {
    __asm {
        sub esp, 8h
        push ebx
        mov ebx, ecx
        push ebp
        mov dword ptr [esp + 0ch], ebx
        call rts_profile_file_pool_100126d0
        push offset rts_profile_node_name_1002b190
        push 1h
        push 14h
        lea ecx, [eax + 14h]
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
        mov edi, dword ptr [ebx + 0ch]
        add ebx, 4h
        mov esi, ebp
        mov eax, dword ptr [eax]
        mov cl, 1h
        test edi, edi
        mov dword ptr [ebp + 10h], eax
        je branch_090
        mov ebp, dword ptr [eax + 4h]
    branch_052:
        mov eax, dword ptr [edi + 10h]
        mov ebx, edi
        test ebp, ebp
        jne branch_062
        mov ecx, dword ptr [eax + 4h]
        test ecx, ecx
        jne branch_07c
    branch_062:
        mov eax, dword ptr [eax + 4h]
        test eax, eax
        je branch_083
        push eax
        push ebp
        call rts_compare_profile_names_100180e0
        add esp, 8h
        test eax, eax
        setl al
        test al, al
        je branch_083
    branch_07c:
        mov edi, dword ptr [edi + 8h]
        mov cl, 1h
        jmp branch_088
    branch_083:
        mov edi, dword ptr [edi + 0ch]
        xor cl, cl
    branch_088:
        test edi, edi
        jne branch_052
        mov ebp, dword ptr [esp + 10h]
    branch_090:
        lea eax, [ebp + 4h]
        test cl, cl
        mov dword ptr [eax], ebx
        je branch_09e
        mov dword ptr [ebx + 8h], ebp
        jmp branch_0a1
    branch_09e:
        mov dword ptr [ebx + 0ch], ebp
    branch_0a1:
        mov edi, dword ptr [esp + 14h]
        mov dword ptr [ebp], 1h
        mov edx, dword ptr [eax]
        lea ecx, [edi + 4h]
        cmp edx, ecx
        je branch_222
    branch_0b9:
        mov ecx, dword ptr [eax]
        cmp dword ptr [ecx], 1h
        jne branch_222
        mov edx, dword ptr [ecx + 4h]
        cmp ecx, dword ptr [edx + 8h]
        jne branch_183
        mov edx, dword ptr [edx + 0ch]
        test edx, edx
        je branch_0fd
        cmp dword ptr [edx], 1h
        jne branch_0fd
    branch_0dc:
        mov dword ptr [ecx], 0h
        mov dword ptr [edx], 0h
        mov ecx, dword ptr [eax]
        mov edx, dword ptr [ecx + 4h]
        mov dword ptr [edx], 1h
        mov eax, dword ptr [eax]
        mov esi, dword ptr [eax + 4h]
        jmp branch_211
    branch_0fd:
        cmp esi, dword ptr [ecx + 0ch]
        jne branch_134
        mov esi, ecx
        mov ecx, dword ptr [esi + 0ch]
        mov edx, dword ptr [ecx + 8h]
        mov dword ptr [esi + 0ch], edx
        mov eax, dword ptr [ecx + 8h]
        test eax, eax
        je branch_117
        mov dword ptr [eax + 4h], esi
    branch_117:
        mov edx, dword ptr [esi + 4h]
        lea eax, [esi + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax]
        cmp esi, dword ptr [edx + 8h]
        jne branch_12c
        mov dword ptr [edx + 8h], ecx
        jmp branch_12f
    branch_12c:
        mov dword ptr [edx + 0ch], ecx
    branch_12f:
        mov dword ptr [ecx + 8h], esi
        mov dword ptr [eax], ecx
    branch_134:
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
        je branch_15f
        mov dword ptr [edx + 4h], eax
    branch_15f:
        mov edx, dword ptr [eax + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax + 4h]
        cmp eax, dword ptr [edx + 8h]
        jne branch_178
        mov dword ptr [edx + 8h], ecx
        mov dword ptr [ecx + 0ch], eax
        jmp branch_20e
    branch_178:
        mov dword ptr [edx + 0ch], ecx
        mov dword ptr [ecx + 0ch], eax
        jmp branch_20e
    branch_183:
        mov edx, dword ptr [edx + 8h]
        test edx, edx
        je branch_193
        cmp dword ptr [edx], 1h
        je branch_0dc
    branch_193:
        cmp esi, dword ptr [ecx + 8h]
        jne branch_1ca
        mov esi, ecx
        mov ecx, dword ptr [esi + 8h]
        mov edx, dword ptr [ecx + 0ch]
        mov dword ptr [esi + 8h], edx
        mov eax, dword ptr [ecx + 0ch]
        test eax, eax
        je branch_1ad
        mov dword ptr [eax + 4h], esi
    branch_1ad:
        mov edx, dword ptr [esi + 4h]
        lea eax, [esi + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax]
        cmp esi, dword ptr [edx + 8h]
        jne branch_1c2
        mov dword ptr [edx + 8h], ecx
        jmp branch_1c5
    branch_1c2:
        mov dword ptr [edx + 0ch], ecx
    branch_1c5:
        mov dword ptr [ecx + 0ch], esi
        mov dword ptr [eax], ecx
    branch_1ca:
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
        je branch_1f5
        mov dword ptr [edx + 4h], eax
    branch_1f5:
        mov edx, dword ptr [eax + 4h]
        mov dword ptr [ecx + 4h], edx
        mov edx, dword ptr [eax + 4h]
        cmp eax, dword ptr [edx + 8h]
        jne branch_208
        mov dword ptr [edx + 8h], ecx
        jmp branch_20b
    branch_208:
        mov dword ptr [edx + 0ch], ecx
    branch_20b:
        mov dword ptr [ecx + 8h], eax
    branch_20e:
        mov dword ptr [eax + 4h], ecx
    branch_211:
        mov edx, dword ptr [esi + 4h]
        lea eax, [esi + 4h]
        lea ecx, [edi + 4h]
        cmp edx, ecx
        jne branch_0b9
    branch_222:
        mov eax, dword ptr [edi + 0ch]
        mov dword ptr [eax], 0h
        mov eax, dword ptr [edi]
        inc eax
        mov dword ptr [edi], eax
        mov eax, dword ptr [esp + 1ch]
        pop edi
        pop esi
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

}
