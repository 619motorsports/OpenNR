#include "ogl_material_factory.h"
#include <intrin.h>
namespace nr::graphics {
// rend_ogl.dll 1002E460..1002E4BC. Reload original homes after each comparison.
#pragma runtime_checks("", off)
#pragma optimize("", off)
void** __fastcall find_ogl_material_cache_1002e460(void* tree, void*, void**, const void*) {
    using Word = std::uint32_t;
    const auto* const homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto base = reinterpret_cast<Word>(tree);
    auto node = *reinterpret_cast<const volatile Word*>(base + 12u);
    Word candidate = 0;
    while (node != 0) {
        const auto key = homes[1];
        const auto compared = less_ogl_materials_10028c70(reinterpret_cast<const void*>(node + 16u),
            nullptr, reinterpret_cast<const void*>(key));
        if (static_cast<std::uint8_t>(compared) != 0) {
            node = *reinterpret_cast<const volatile Word*>(node + 12u);
        } else {
            candidate = node;
            node = *reinterpret_cast<const volatile Word*>(node + 8u);
        }
    }
    Word selected = base + 4u;
    if (candidate != 0) {
        const auto key = homes[1];
        const auto compared = less_ogl_materials_10028c70(reinterpret_cast<const void*>(key),
            nullptr, reinterpret_cast<const void*>(candidate + 16u));
        if (static_cast<std::uint8_t>(compared) == 0)
            selected = candidate;
    }
    auto* const output = reinterpret_cast<Word*>(homes[0]);
    *reinterpret_cast<volatile Word*>(output) = selected;
    return reinterpret_cast<void**>(output);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// rend_ogl.dll 1002E4C0..1002E703.
__declspec(noinline) void** __fastcall insert_ogl_material_cache_1002e4c0(void* tree, void*, void**, const void*) {
    using Node = volatile OglTextureNode;
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* base = static_cast<std::uint8_t*>(tree);
    auto* allocator = static_cast<std::uint8_t*>(get_ogl_material_allocator_1002e7a0());
    auto* inserted = static_cast<Node*>(allocate_ogl_texture_node_100063e0(
        allocator + 0x18, nullptr, 0x18, 1, ogl_node_label_1006a434));
    auto* sentinel = reinterpret_cast<OglTextureNode*>(base + 4);
    if (!inserted) {
        auto* output = reinterpret_cast<void*>(homes[0]);
        *reinterpret_cast<OglTextureNode* volatile*>(output) = sentinel;
        return reinterpret_cast<void**>(output);
    }
    initialize_ogl_texture_node_10006410(const_cast<OglTextureNode*>(inserted));
    const auto key_address = homes[1];
    auto* root_field = reinterpret_cast<OglTextureNode* volatile*>(base + 0xc);
    Node* cursor = *root_field;
    const bool had_root = cursor != nullptr;
    const auto* key = reinterpret_cast<const volatile Word*>(key_address);
    const auto first = key[0];
    const auto second = key[1];
    auto* copied_key = reinterpret_cast<volatile Word*>(reinterpret_cast<Word>(inserted) + 0x10);
    copied_key[0] = first;
    copied_key[1] = second;
    Node* parent = sentinel;
    bool left = true;
    while (cursor) {
        parent = cursor;
        const_cast<volatile Word*>(homes)[1] = reinterpret_cast<Word>(cursor);
        left = static_cast<std::uint8_t>(less_ogl_materials_10028c70(
            reinterpret_cast<const void*>(key_address), nullptr,
            const_cast<OglTextureKey*>(&cursor->record.key))) != 0;
        cursor = left ? cursor->left : cursor->right;
    }
    if (had_root) parent = reinterpret_cast<Node*>(homes[1]);
    inserted->parent = const_cast<OglTextureNode*>(parent);
    if (left) parent->left = const_cast<OglTextureNode*>(inserted);
    else parent->right = const_cast<OglTextureNode*>(inserted);
    inserted->color = 1;

    auto* parent_link = &inserted->parent;
    Node* active = inserted;
    parent = *parent_link;
    if (parent != sentinel) {
        for (;;) {
            parent = *parent_link;
            if (parent->color != 1) break;
            Node* grandparent = parent->parent;
            const bool parent_is_left = parent == grandparent->left;
            Node* uncle = parent_is_left ? grandparent->right : grandparent->left;
            if (uncle && uncle->color == 1) {
                parent->color = 0;
                uncle->color = 0;
                parent = *parent_link;
                grandparent = parent->parent;
                grandparent->color = 1;
                parent = *parent_link;
                active = parent->parent;
            } else if (parent_is_left) {
                if (active == parent->right) {
                    active = parent;
                    Node* child = active->right;
                    Node* next = child->left;
                    active->right = const_cast<OglTextureNode*>(next);
                    next = child->left;
                    if (next) next->parent = const_cast<OglTextureNode*>(active);
                    grandparent = active->parent;
                    parent_link = &active->parent;
                    child->parent = const_cast<OglTextureNode*>(grandparent);
                    grandparent = *parent_link;
                    if (active == grandparent->left) grandparent->left = const_cast<OglTextureNode*>(child);
                    else grandparent->right = const_cast<OglTextureNode*>(child);
                    child->left = const_cast<OglTextureNode*>(active);
                    *parent_link = const_cast<OglTextureNode*>(child);
                }
                parent = *parent_link;
                parent->color = 0;
                parent = *parent_link;
                grandparent = parent->parent;
                grandparent->color = 1;
                parent = *parent_link;
                Node* rotated = parent->parent;
                Node* child = rotated->left;
                Node* next = child->right;
                rotated->left = const_cast<OglTextureNode*>(next);
                next = child->right;
                if (next) next->parent = const_cast<OglTextureNode*>(rotated);
                grandparent = rotated->parent;
                child->parent = const_cast<OglTextureNode*>(grandparent);
                grandparent = rotated->parent;
                if (rotated == grandparent->left) grandparent->left = const_cast<OglTextureNode*>(child);
                else grandparent->right = const_cast<OglTextureNode*>(child);
                child->right = const_cast<OglTextureNode*>(rotated);
                rotated->parent = const_cast<OglTextureNode*>(child);
            } else {
                if (active == parent->left) {
                    active = parent;
                    Node* child = active->left;
                    Node* next = child->right;
                    active->left = const_cast<OglTextureNode*>(next);
                    next = child->right;
                    if (next) next->parent = const_cast<OglTextureNode*>(active);
                    grandparent = active->parent;
                    parent_link = &active->parent;
                    child->parent = const_cast<OglTextureNode*>(grandparent);
                    grandparent = *parent_link;
                    if (active == grandparent->left) grandparent->left = const_cast<OglTextureNode*>(child);
                    else grandparent->right = const_cast<OglTextureNode*>(child);
                    child->right = const_cast<OglTextureNode*>(active);
                    *parent_link = const_cast<OglTextureNode*>(child);
                }
                parent = *parent_link;
                parent->color = 0;
                parent = *parent_link;
                grandparent = parent->parent;
                grandparent->color = 1;
                parent = *parent_link;
                Node* rotated = parent->parent;
                Node* child = rotated->right;
                Node* next = child->left;
                rotated->right = const_cast<OglTextureNode*>(next);
                next = child->left;
                if (next) next->parent = const_cast<OglTextureNode*>(rotated);
                grandparent = rotated->parent;
                child->parent = const_cast<OglTextureNode*>(grandparent);
                grandparent = rotated->parent;
                if (rotated == grandparent->left) grandparent->left = const_cast<OglTextureNode*>(child);
                else grandparent->right = const_cast<OglTextureNode*>(child);
                child->left = const_cast<OglTextureNode*>(rotated);
                rotated->parent = const_cast<OglTextureNode*>(child);
            }
            parent = active->parent;
            parent_link = &active->parent;
            if (parent == sentinel) break;
        }
    }
    Node* root = *root_field;
    root->color = 0;
    auto* count = reinterpret_cast<volatile std::uint32_t*>(base);
    const auto next_count = *count + 1u;
    *count = next_count;
    auto* output = reinterpret_cast<void*>(homes[0]);
    *reinterpret_cast<OglTextureNode* volatile*>(output) = const_cast<OglTextureNode*>(inserted);
    return reinterpret_cast<void**>(output);
}
#pragma runtime_checks("", restore)
// rend_ogl.dll 10028B70..10028C6D; retain the original published frame.
__declspec(naked) std::uint32_t __fastcall equal_ogl_materials_10028b70(const void*, void*, const void*) {
    __asm {
    loc_10028b70:
        mov eax, dword ptr [esp + 04h]
    loc_10028b74:
        push ebx
    loc_10028b75:
        mov ebx, dword ptr [ecx]
    loc_10028b77:
        push esi
    loc_10028b78:
        mov edx, dword ptr [eax]
    loc_10028b7a:
        push edi
    loc_10028b7b:
        mov ecx, dword ptr [ebx + 020h]
    loc_10028b7e:
        xor ecx, dword ptr [edx + 020h]
    loc_10028b81:
        test ecx, 0ffffffdfh
    loc_10028b87:
        jne loc_10028c66
    loc_10028b8d:
        mov eax, dword ptr [ebx + 0e8h]
    loc_10028b93:
        mov ecx, dword ptr [edx + 0e8h]
    loc_10028b99:
        cmp eax, ecx
    loc_10028b9b:
        jne loc_10028c66
    loc_10028ba1:
        fld dword ptr [ebx + 0e0h]
    loc_10028ba7:
        fcomp dword ptr [edx + 0e0h]
    loc_10028bad:
        fnstsw ax
    loc_10028baf:
        test ah, 044h
    loc_10028bb2:
        jp loc_10028c66
    loc_10028bb8:
        fld dword ptr [ebx + 0e4h]
    loc_10028bbe:
        fcomp dword ptr [edx + 0e4h]
    loc_10028bc4:
        fnstsw ax
    loc_10028bc6:
        test ah, 044h
    loc_10028bc9:
        jp loc_10028c66
    loc_10028bcf:
        mov ecx, dword ptr [ebx + 0ech]
    loc_10028bd5:
        mov eax, dword ptr [edx + 0ech]
    loc_10028bdb:
        cmp ecx, eax
    loc_10028bdd:
        jne loc_10028c66
    loc_10028be3:
        mov ecx, 04h
    loc_10028be8:
        lea edi, [edx + 0b0h]
    loc_10028bee:
        lea esi, [ebx + 0b0h]
    loc_10028bf4:
        xor eax, eax
    loc_10028bf6:
        repe cmpsd
    loc_10028bf8:
        jne loc_10028c66
    loc_10028bfa:
        mov ecx, 04h
    loc_10028bff:
        lea edi, [edx + 0c0h]
    loc_10028c05:
        lea esi, [ebx + 0c0h]
    loc_10028c0b:
        xor eax, eax
    loc_10028c0d:
        repe cmpsd
    loc_10028c0f:
        jne loc_10028c66
    loc_10028c11:
        mov ecx, 04h
    loc_10028c16:
        lea edi, [edx + 0d0h]
    loc_10028c1c:
        lea esi, [ebx + 0d0h]
    loc_10028c22:
        xor eax, eax
    loc_10028c24:
        repe cmpsd
    loc_10028c26:
        jne loc_10028c66
    loc_10028c28:
        mov ecx, dword ptr [ebx + 0f0h]
    loc_10028c2e:
        mov eax, dword ptr [edx + 0f0h]
    loc_10028c34:
        cmp ecx, eax
    loc_10028c36:
        jne loc_10028c66
    loc_10028c38:
        fld dword ptr [ebx + 0f4h]
    loc_10028c3e:
        fcomp dword ptr [edx + 0f4h]
    loc_10028c44:
        fnstsw ax
    loc_10028c46:
        test ah, 044h
    loc_10028c49:
        jp loc_10028c66
    loc_10028c4b:
        fld dword ptr [ebx + 0f8h]
    loc_10028c51:
        fcomp dword ptr [edx + 0f8h]
    loc_10028c57:
        fnstsw ax
    loc_10028c59:
        test ah, 044h
    loc_10028c5c:
        jp loc_10028c66
    loc_10028c5e:
        pop edi
    loc_10028c5f:
        pop esi
    loc_10028c60:
        mov al, 01h
    loc_10028c62:
        pop ebx
    loc_10028c63:
        ret 04h
    loc_10028c66:
        pop edi
    loc_10028c67:
        pop esi
    loc_10028c68:
        xor al, al
    loc_10028c6a:
        pop ebx
    loc_10028c6b:
        ret 04h
    }
}
// rend_ogl.dll 10028C70..10028E67; retain the original published frame.
__declspec(naked) std::uint32_t __fastcall less_ogl_materials_10028c70(const void*, void*, const void*) {
    __asm {
    loc_10028c70:
        mov eax, dword ptr [esp + 04h]
    loc_10028c74:
        push ebx
    loc_10028c75:
        mov ebx, dword ptr [ecx]
    loc_10028c77:
        push esi
    loc_10028c78:
        mov edx, dword ptr [eax]
    loc_10028c7a:
        push edi
    loc_10028c7b:
        mov eax, dword ptr [ebx + 020h]
    loc_10028c7e:
        mov ecx, dword ptr [edx + 020h]
    loc_10028c81:
        cmp eax, ecx
    loc_10028c83:
        jge loc_10028c8d
    loc_10028c85:
        pop edi
    loc_10028c86:
        pop esi
    loc_10028c87:
        mov al, 01h
    loc_10028c89:
        pop ebx
    loc_10028c8a:
        ret 04h
    loc_10028c8d:
        jle loc_10028c97
    loc_10028c8f:
        pop edi
    loc_10028c90:
        pop esi
    loc_10028c91:
        xor al, al
    loc_10028c93:
        pop ebx
    loc_10028c94:
        ret 04h
    loc_10028c97:
        fld dword ptr [ebx + 0e0h]
    loc_10028c9d:
        fcomp dword ptr [edx + 0e0h]
    loc_10028ca3:
        fnstsw ax
    loc_10028ca5:
        test ah, 05h
    loc_10028ca8:
        jp loc_10028cb2
    loc_10028caa:
        pop edi
    loc_10028cab:
        pop esi
    loc_10028cac:
        mov al, 01h
    loc_10028cae:
        pop ebx
    loc_10028caf:
        ret 04h
    loc_10028cb2:
        fld dword ptr [ebx + 0e0h]
    loc_10028cb8:
        fcomp dword ptr [edx + 0e0h]
    loc_10028cbe:
        fnstsw ax
    loc_10028cc0:
        and eax, 04100h
    loc_10028cc5:
        jne loc_10028ccf
    loc_10028cc7:
        pop edi
    loc_10028cc8:
        pop esi
    loc_10028cc9:
        xor al, al
    loc_10028ccb:
        pop ebx
    loc_10028ccc:
        ret 04h
    loc_10028ccf:
        fld dword ptr [ebx + 0e4h]
    loc_10028cd5:
        fcomp dword ptr [edx + 0e4h]
    loc_10028cdb:
        fnstsw ax
    loc_10028cdd:
        test ah, 05h
    loc_10028ce0:
        jp loc_10028cea
    loc_10028ce2:
        pop edi
    loc_10028ce3:
        pop esi
    loc_10028ce4:
        mov al, 01h
    loc_10028ce6:
        pop ebx
    loc_10028ce7:
        ret 04h
    loc_10028cea:
        fld dword ptr [ebx + 0e4h]
    loc_10028cf0:
        fcomp dword ptr [edx + 0e4h]
    loc_10028cf6:
        fnstsw ax
    loc_10028cf8:
        and eax, 04100h
    loc_10028cfd:
        jne loc_10028d07
    loc_10028cff:
        pop edi
    loc_10028d00:
        pop esi
    loc_10028d01:
        xor al, al
    loc_10028d03:
        pop ebx
    loc_10028d04:
        ret 04h
    loc_10028d07:
        mov eax, dword ptr [ebx + 0ech]
    loc_10028d0d:
        mov ecx, dword ptr [edx + 0ech]
    loc_10028d13:
        cmp eax, ecx
    loc_10028d15:
        jge loc_10028d1f
    loc_10028d17:
        pop edi
    loc_10028d18:
        pop esi
    loc_10028d19:
        mov al, 01h
    loc_10028d1b:
        pop ebx
    loc_10028d1c:
        ret 04h
    loc_10028d1f:
        jle loc_10028d29
    loc_10028d21:
        pop edi
    loc_10028d22:
        pop esi
    loc_10028d23:
        xor al, al
    loc_10028d25:
        pop ebx
    loc_10028d26:
        ret 04h
    loc_10028d29:
        mov eax, dword ptr [ebx + 0e8h]
    loc_10028d2f:
        mov ecx, dword ptr [edx + 0e8h]
    loc_10028d35:
        cmp eax, ecx
    loc_10028d37:
        jge loc_10028d41
    loc_10028d39:
        pop edi
    loc_10028d3a:
        pop esi
    loc_10028d3b:
        mov al, 01h
    loc_10028d3d:
        pop ebx
    loc_10028d3e:
        ret 04h
    loc_10028d41:
        jle loc_10028d4b
    loc_10028d43:
        pop edi
    loc_10028d44:
        pop esi
    loc_10028d45:
        xor al, al
    loc_10028d47:
        pop ebx
    loc_10028d48:
        ret 04h
    loc_10028d4b:
        mov eax, dword ptr [ebx + 0f0h]
    loc_10028d51:
        mov ecx, dword ptr [edx + 0f0h]
    loc_10028d57:
        cmp eax, ecx
    loc_10028d59:
        jge loc_10028d63
    loc_10028d5b:
        pop edi
    loc_10028d5c:
        pop esi
    loc_10028d5d:
        mov al, 01h
    loc_10028d5f:
        pop ebx
    loc_10028d60:
        ret 04h
    loc_10028d63:
        jle loc_10028d6d
    loc_10028d65:
        pop edi
    loc_10028d66:
        pop esi
    loc_10028d67:
        xor al, al
    loc_10028d69:
        pop ebx
    loc_10028d6a:
        ret 04h
    loc_10028d6d:
        fld dword ptr [ebx + 0f4h]
    loc_10028d73:
        fcomp dword ptr [edx + 0f4h]
    loc_10028d79:
        fnstsw ax
    loc_10028d7b:
        test ah, 05h
    loc_10028d7e:
        jp loc_10028d88
    loc_10028d80:
        pop edi
    loc_10028d81:
        pop esi
    loc_10028d82:
        mov al, 01h
    loc_10028d84:
        pop ebx
    loc_10028d85:
        ret 04h
    loc_10028d88:
        fld dword ptr [ebx + 0f4h]
    loc_10028d8e:
        fcomp dword ptr [edx + 0f4h]
    loc_10028d94:
        fnstsw ax
    loc_10028d96:
        and eax, 04100h
    loc_10028d9b:
        jne loc_10028da5
    loc_10028d9d:
        pop edi
    loc_10028d9e:
        pop esi
    loc_10028d9f:
        xor al, al
    loc_10028da1:
        pop ebx
    loc_10028da2:
        ret 04h
    loc_10028da5:
        fld dword ptr [ebx + 0f8h]
    loc_10028dab:
        fcomp dword ptr [edx + 0f8h]
    loc_10028db1:
        fnstsw ax
    loc_10028db3:
        test ah, 05h
    loc_10028db6:
        jp loc_10028dc0
    loc_10028db8:
        pop edi
    loc_10028db9:
        pop esi
    loc_10028dba:
        mov al, 01h
    loc_10028dbc:
        pop ebx
    loc_10028dbd:
        ret 04h
    loc_10028dc0:
        fld dword ptr [ebx + 0f8h]
    loc_10028dc6:
        fcomp dword ptr [edx + 0f8h]
    loc_10028dcc:
        fnstsw ax
    loc_10028dce:
        and eax, 04100h
    loc_10028dd3:
        jne loc_10028ddd
    loc_10028dd5:
        pop edi
    loc_10028dd6:
        pop esi
    loc_10028dd7:
        xor al, al
    loc_10028dd9:
        pop ebx
    loc_10028dda:
        ret 04h
    loc_10028ddd:
        mov ecx, 010h
    loc_10028de2:
        lea edi, [edx + 0b0h]
    loc_10028de8:
        lea esi, [ebx + 0b0h]
    loc_10028dee:
        xor eax, eax
    loc_10028df0:
        repe cmpsb
    loc_10028df2:
        je loc_10028df9
    loc_10028df4:
        sbb eax, eax
    loc_10028df6:
        sbb eax, -01h
    loc_10028df9:
        test eax, eax
    loc_10028dfb:
        jge loc_10028e05
    loc_10028dfd:
        pop edi
    loc_10028dfe:
        pop esi
    loc_10028dff:
        mov al, 01h
    loc_10028e01:
        pop ebx
    loc_10028e02:
        ret 04h
    loc_10028e05:
        jle loc_10028e0f
    loc_10028e07:
        pop edi
    loc_10028e08:
        pop esi
    loc_10028e09:
        xor al, al
    loc_10028e0b:
        pop ebx
    loc_10028e0c:
        ret 04h
    loc_10028e0f:
        mov ecx, 010h
    loc_10028e14:
        lea edi, [edx + 0c0h]
    loc_10028e1a:
        lea esi, [ebx + 0c0h]
    loc_10028e20:
        xor eax, eax
    loc_10028e22:
        repe cmpsb
    loc_10028e24:
        je loc_10028e2b
    loc_10028e26:
        sbb eax, eax
    loc_10028e28:
        sbb eax, -01h
    loc_10028e2b:
        test eax, eax
    loc_10028e2d:
        jge loc_10028e37
    loc_10028e2f:
        pop edi
    loc_10028e30:
        pop esi
    loc_10028e31:
        mov al, 01h
    loc_10028e33:
        pop ebx
    loc_10028e34:
        ret 04h
    loc_10028e37:
        jle loc_10028e41
    loc_10028e39:
        pop edi
    loc_10028e3a:
        pop esi
    loc_10028e3b:
        xor al, al
    loc_10028e3d:
        pop ebx
    loc_10028e3e:
        ret 04h
    loc_10028e41:
        mov ecx, 010h
    loc_10028e46:
        lea edi, [edx + 0d0h]
    loc_10028e4c:
        lea esi, [ebx + 0d0h]
    loc_10028e52:
        xor eax, eax
    loc_10028e54:
        repe cmpsb
    loc_10028e56:
        je loc_10028e5d
    loc_10028e58:
        sbb eax, eax
    loc_10028e5a:
        sbb eax, -01h
    loc_10028e5d:
        test eax, eax
    loc_10028e5f:
        pop edi
    loc_10028e60:
        pop esi
    loc_10028e61:
        setl al
    loc_10028e64:
        pop ebx
    loc_10028e65:
        ret 04h
    }
}
}
