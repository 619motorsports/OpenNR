#include "ogl_resource_hierarchy.h"

namespace nr::graphics {

const std::uint8_t ogl_hierarchy_allocation_name_10072470[] = "BBoxTree";
const std::uint8_t ogl_hierarchy_source_path_10072494[] = R"(./h\world.h)";

namespace {
struct HierarchyScratch {
    std::uint32_t payload;
    std::int32_t count;
    std::uint32_t bounds;
    void* resource;
    void* root_output;
    void* payload_output;
    void* bounds_output;
};
static_assert(sizeof(HierarchyScratch) == 28);
static_assert(offsetof(HierarchyScratch, payload) == 0);
static_assert(offsetof(HierarchyScratch, count) == 4);
static_assert(offsetof(HierarchyScratch, bounds) == 8);
static_assert(offsetof(HierarchyScratch, resource) == 12);
static_assert(offsetof(HierarchyScratch, root_output) == 16);
static_assert(offsetof(HierarchyScratch, payload_output) == 20);
static_assert(offsetof(HierarchyScratch, bounds_output) == 24);
}

// rend_ogl.dll 10053680..10053987, including native partial-failure cleanup.
std::uint32_t __fastcall rebuild_ogl_resource_hierarchy_10053680(void* resource) {
    using namespace hierarchy_detail;
    volatile HierarchyScratch scratch;
    scratch.resource = resource;
    auto* old_root = field<void*>(resource, 0x2bfa6);
    if (old_root != nullptr) delete_child(old_root);
    const auto count = field<std::int32_t>(resource, 0x2bf5e);
    field<void*>(resource, 0x2bfa6) = nullptr;
    scratch.count = count;
    if (count <= 0) return 1;

    void* root = nullptr;
    const auto root_status = ogl_mem_allocate_10057d0e(const_cast<void**>(&scratch.root_output), 72);
    if (root_status != 0) {
        root = scratch.root_output;
        if (root != nullptr) {
            field<std::uint32_t>(root, 4) = 0;
            field<std::uint32_t>(root, 8) = 0;
            field<std::uint32_t>(root, 12) = 0;
            field<std::uint32_t>(root, 16) = 0;
            field<std::uint32_t>(root, 20) = 0;
            field<std::uint32_t>(root, 24) = 0;
            field<std::uint8_t>(root, 28) = 0;
            initialize_ogl_pool_state_10015920(static_cast<OglPoolInitialState*>(at(root, 32)));
            field<std::uint8_t>(root, 60) = 1;
            field<std::uint8_t>(root, 61) = 1;
            field<void**>(root, 0) = ogl_resource_hierarchy_table_100673b0;
            field<void*>(root, 64) = nullptr;
            field<void*>(root, 68) = nullptr;
        }
    }
    field<void*>(resource, 0x2bfa6) = root;
    if (root == nullptr) {
        auto* current = field<void*>(resource, 0x2bfa6);
        if (current != nullptr) delete_child(current);
        field<void*>(resource, 0x2bfa6) = nullptr;
        return 0;
    }

    const auto bytes = static_cast<std::uint32_t>(count) * 4;
    void* payload;
    void* bounds;
    // Both raw output reads and the saved pointer store occur with native packets pending.
    __asm {
        lea ebx, scratch
        mov esi, bytes
        lea edx, [ebx + 20]
        push esi
        push edx
        call ogl_mem_allocate_10057d0e
        mov edi, eax
        mov eax, dword ptr [ebx + 20]
        neg edi
        sbb edi, edi
        push esi
        and edi, eax
        lea eax, [ebx + 24]
        push eax
        mov dword ptr [ebx], edi
        call ogl_mem_allocate_10057d0e
        mov ecx, dword ptr [ebx + 24]
        mov esi, eax
        add esp, 10h
        neg esi
        sbb esi, esi
        and esi, ecx
        mov payload, edi
        mov bounds, esi
        mov dword ptr [ebx + 8], esi
    }
    if (payload == nullptr || bounds == nullptr) {
        if (payload != nullptr) ogl_mem_free_10057d08(payload);
        if (bounds != nullptr) ogl_mem_free_10057d08(bounds);
        auto* current = field<void*>(resource, 0x2bfa6);
        if (current != nullptr) delete_child(current);
        field<void*>(resource, 0x2bfa6) = nullptr;
        return 0;
    }

    auto remaining = scratch.count;
    auto* list = field<void*>(resource, 0x2bf5a);
    if (remaining > 0) {
        std::uint32_t offset = 0;
        do {
            auto* record = list;
            list = field<void*>(list, 4);
            auto* item = field<void*>(record, 8);
            field<void*>(payload, offset) = item;
            field<void*>(bounds, offset) = at(item, 68);
            offset += 4;
            --remaining;
        } while (remaining != 0);
        resource = scratch.resource;
    }
    const auto split = scratch.count >> 1;
    root = field<void*>(resource, 0x2bfa6);
    field<std::uint8_t>(root, 28) = 0;
    field<std::uint8_t>(root, 56) = 0;
    std::uint32_t result = 0;
    if (split > 1) {
        void* child;
        __asm {
            push 0fah
            push offset ogl_hierarchy_source_path_10072494
            push offset ogl_hierarchy_allocation_name_10072470
            push 10000h
            push 48h
            mov ecx, root
            mov byte ptr [ecx + 3ch], 0
            call allocate_ogl_renderer_10001000
            add esp, 14h
            mov child, eax
        }
        if (child != nullptr) child = construct_ogl_resource_hierarchy_10055f00(child);
        field<void*>(root, 64) = child;
        if (child == nullptr) goto finished;
        if (build_ogl_resource_hierarchy_10055f50(child, nullptr, split, payload, bounds) != 1) goto finished;
        merge_ogl_resource_bounds_100218b0(at(root, 4), nullptr, at(field<void*>(root, 64), 4));
        merge_ogl_resource_bounds_100218b0(at(root, 4), nullptr, at(field<void*>(root, 64), 32));
    } else {
        auto* source = field<void*>(bounds, 0);
        field<std::uint8_t>(root, 60) = 1;
        copy_leaf(at(root, 4), source);
        payload = reinterpret_cast<void*>(scratch.payload);
        bounds = reinterpret_cast<void*>(scratch.bounds);
        field<void*>(root, 64) = field<void*>(payload, 0);
    }
    if (scratch.count <= 1) {
        field<void*>(root, 68) = nullptr;
        field<std::uint8_t>(root, 61) = 1;
        result = 1;
        goto finished;
    }
    remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(scratch.count) - static_cast<std::uint32_t>(split));
    scratch.count = remaining;
    if (remaining > 1) {
        void* child;
        __asm {
            push 127h
            push offset ogl_hierarchy_source_path_10072494
            push offset ogl_hierarchy_allocation_name_10072470
            push 10000h
            push 48h
            mov ecx, root
            mov byte ptr [ecx + 3dh], 0
            call allocate_ogl_renderer_10001000
            add esp, 14h
            mov child, eax
        }
        if (child != nullptr) child = construct_ogl_resource_hierarchy_10055f00(child);
        field<void*>(root, 68) = child;
        if (child == nullptr) goto finished;
        auto* right_bounds = at(bounds, static_cast<std::uint32_t>(split) * 4);
        auto* right_payload = at(payload, static_cast<std::uint32_t>(split) * 4);
        if (build_ogl_resource_hierarchy_10055f50(child, nullptr, scratch.count, right_payload, right_bounds) != 1) goto finished;
        merge_ogl_resource_bounds_100218b0(at(root, 32), nullptr, at(field<void*>(root, 68), 4));
        merge_ogl_resource_bounds_100218b0(at(root, 32), nullptr, at(field<void*>(root, 68), 32));
    } else {
        auto* source = field<void*>(bounds, static_cast<std::uint32_t>(split) * 4);
        copy_leaf(at(root, 32), source);
        payload = reinterpret_cast<void*>(scratch.payload);
        bounds = reinterpret_cast<void*>(scratch.bounds);
        field<void*>(root, 68) = field<void*>(payload, static_cast<std::uint32_t>(split) * 4);
        field<std::uint8_t>(root, 61) = 1;
    }
    result = 1;

finished:
    __asm {
        push payload
        call ogl_mem_free_10057d08
        push bounds
        call ogl_mem_free_10057d08
        add esp, 8
    }
    if (result != 1) {
        resource = scratch.resource;
        auto* current = field<void*>(resource, 0x2bfa6);
        if (current != nullptr) delete_child(current);
        field<void*>(resource, 0x2bfa6) = nullptr;
    }
    return result;
}
}
