#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr::graphics {

char ogl_node_label_1006a434[5] = "Node";

// rend_ogl.dll 10036DF0..10037027, 568 bytes. Keep each parent and child reload in native order.
__declspec(noinline) void* __fastcall insert_ogl_texture_cache_10036df0(
    void* tree, void*, void* volatile output_home, const void* volatile record_home) {
    using Node = volatile OglTextureNode;
    auto* base = static_cast<std::uint8_t*>(tree);
    auto* allocator = static_cast<std::uint8_t*>(get_ogl_cache_allocator_10037200());
    auto* inserted = static_cast<Node*>(allocate_ogl_texture_node_100063e0(
        allocator + 0x1C, nullptr, 0x1C, 1, ogl_node_label_1006a434));
    auto* sentinel = reinterpret_cast<OglTextureNode*>(base + 4);
    if (!inserted) {
        auto* output = output_home;
        *reinterpret_cast<OglTextureNode* volatile*>(output) = sentinel;
        return output;
    }
    initialize_ogl_texture_node_10006410(const_cast<OglTextureNode*>(inserted));
    copy_ogl_texture_node_record_100371d0(
        const_cast<OglTextureRecord*>(&inserted->record), nullptr, record_home);

    auto* root_field = reinterpret_cast<OglTextureNode* volatile*>(base + 0xC);
    Node* cursor = *root_field;
    Node* parent = sentinel;
    bool left = true;
    while (cursor) {
        parent = cursor;
        left = static_cast<std::uint8_t>(less_ogl_texture_key_10036a80(
            const_cast<void*>(record_home), nullptr, const_cast<OglTextureKey*>(&cursor->record.key))) != 0;
        cursor = left ? cursor->left : cursor->right;
    }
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
    auto* output = output_home;
    *reinterpret_cast<OglTextureNode* volatile*>(output) = const_cast<OglTextureNode*>(inserted);
    return output;
}

// rend_ogl.dll 100371D0..100371FA, 43 bytes. Retain the source pointer for the late payload read.
__declspec(noinline) void* __fastcall copy_ogl_texture_node_record_100371d0(void* destination, void*, const void* source) {
    auto* input = static_cast<const volatile OglTextureRecord*>(source);
    const auto text = input->key.text;
    auto* record = static_cast<volatile OglTextureRecord*>(destination);
    record->key.text = nullptr;
    record->key.table = ogl_texture_key_table_10066ee4;
    set_ogl_texture_key_10036a00(destination, nullptr, text);
    record->texture = input->texture;
    return destination;
}

// rend_ogl.dll 100063E0..1000640A, 43 bytes. Metadata does not reach the allocator.
__declspec(noinline) void* __fastcall allocate_ogl_texture_node_100063e0(
    void*, void*, std::uint32_t size, std::uint32_t, const char*) {
    void* volatile allocated = nullptr;
    const auto status = ogl_mem_allocate_10057d0e(const_cast<void**>(&allocated), size);
    return status != 0 ? allocated : nullptr;
}

// rend_ogl.dll 10006410..1000641F, 16 bytes. The record payload remains untouched.
__declspec(noinline) void* __fastcall initialize_ogl_texture_node_10006410(void* object) {
    auto* node = static_cast<volatile OglTextureNode*>(object);
    node->color = 0;
    node->parent = nullptr;
    node->left = nullptr;
    node->right = nullptr;
    return object;
}

}
