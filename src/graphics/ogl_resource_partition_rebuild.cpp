#include "ogl_resource_partition_rebuild.h"

namespace nr::graphics {

const std::uint8_t ogl_partition_bounds_name_1007247c[] = "tmpBBOX";
const std::uint8_t ogl_partition_payload_name_10072484[] = "tmpBboxLeafs";

namespace {
using namespace hierarchy_detail;

struct Extended {
    std::uint8_t bytes[10];
};
static_assert(sizeof(Extended) == 10);

struct VectorPointers {
    void* output;
    const void* input;
    const void* matrix;
};

// Keep intermediate results at x87 precision until the native DWORD store.
__declspec(noinline) void component(Extended* output, const void* m0, const void* v0,
    const void* m1, const void* v1, const void* m2, const void* v2) {
    __asm {
        mov eax, m0
        fld dword ptr [eax]
        mov eax, v0
        fmul dword ptr [eax]
        mov eax, m1
        fld dword ptr [eax]
        mov eax, v1
        fmul dword ptr [eax]
        faddp st(1), st(0)
        mov eax, m2
        fld dword ptr [eax]
        mov eax, v2
        fmul dword ptr [eax]
        faddp st(1), st(0)
        mov eax, output
        fstp tbyte ptr [eax]
    }
}

__declspec(noinline) void store_component(void* output, const Extended* value) {
    __asm {
        mov eax, value
        fld tbyte ptr [eax]
        mov eax, output
        fstp dword ptr [eax]
    }
}

__declspec(noinline) void translate(void* output, const void* value, const void* translation) {
    __asm {
        mov ecx, value
        mov edx, translation
        fld dword ptr [ecx]
        fadd dword ptr [edx]
        fld dword ptr [ecx + 4]
        fadd dword ptr [edx + 4]
        fld dword ptr [ecx + 8]
        fadd dword ptr [edx + 8]
        fxch st(2)
        mov eax, output
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        fstp dword ptr [eax + 8]
    }
}

__declspec(noinline) std::uint32_t compare_bound(std::uint32_t value, const void* destination) {
    std::uint32_t status;
    __asm {
        fld dword ptr value
        mov ecx, destination
        fcomp dword ptr [ecx]
        fnstsw ax
        mov status, eax
    }
    return status;
}

struct RebuildScratch {
    void* work;
    void* receiver;
    std::uint32_t accepted;
    std::uint32_t count;
    void* bounds;
    void* records;
    void* payload;
    void* raw_root;
    void* raw_records;
    void* raw_bounds;
    void* next;
};
static_assert(sizeof(RebuildScratch) == 44);
static_assert(offsetof(RebuildScratch, receiver) == 4 && offsetof(RebuildScratch, accepted) == 8);
static_assert(offsetof(RebuildScratch, count) == 12 && offsetof(RebuildScratch, bounds) == 16);
static_assert(offsetof(RebuildScratch, records) == 20 && offsetof(RebuildScratch, payload) == 24);
static_assert(offsetof(RebuildScratch, raw_root) == 28 && offsetof(RebuildScratch, raw_records) == 32);
static_assert(offsetof(RebuildScratch, raw_bounds) == 36 && offsetof(RebuildScratch, next) == 40);

void clear_root(void* resource) {
    auto* root = field<void*>(resource, 0x2bfb2);
    if (root != nullptr) delete_child(root);
    field<void*>(resource, 0x2bfb2) = nullptr;
}

// The second argument receives a late read after the first free callback.
void free_sorted(void* first, volatile RebuildScratch& scratch) {
    __asm {
        push first
        call ogl_mem_free_10057d08
        mov ecx, scratch
        push dword ptr [ecx]
        call ogl_mem_free_10057d08
        add esp, 8
    }
}

void free_initial(volatile RebuildScratch& scratch) {
    __asm {
        mov ebx, scratch
        push dword ptr [ebx + 24]
        call ogl_mem_free_10057d08
        push dword ptr [ebx + 16]
        call ogl_mem_free_10057d08
        push dword ptr [ebx + 20]
        call ogl_mem_free_10057d08
        add esp, 12
    }
}
}

// rend_ogl.dll 1001E490..1001E493: a full DWORD, not a bool.
std::uint32_t __fastcall read_ogl_resource_filter_1001e490(const void* resource) {
    return hierarchy_detail::field<std::uint32_t>(const_cast<void*>(resource), 0x38);
}

// rend_ogl.dll 10058100..1005819F. EAX retains the captured input pointer.
const void* __cdecl transform_ogl_vector_10058100(void* output, const void* matrix, const void* input) {
    using namespace hierarchy_detail;
    volatile VectorPointers captured;
    volatile VectorPointers* saved;
    __asm {
        lea eax, captured
        mov saved, eax
    }
    saved->output = output;
    saved->input = input;
    saved->matrix = matrix;
    auto* destination = saved->output;
    const auto* source = saved->input;
    auto* m = const_cast<void*>(saved->matrix);
    auto* v = const_cast<void*>(source);
    Extended x, y, z;
    if (destination == source) {
        component(&y, at(m, 16), at(v, 4), at(m, 12), v, at(m, 20), at(v, 8));
        component(&z, at(m, 28), at(v, 4), at(m, 24), v, at(m, 32), at(v, 8));
        component(&x, at(m, 4), at(v, 4), at(m, 8), at(v, 8), m, v);
        store_component(destination, &x);
        store_component(at(destination, 4), &y);
        store_component(at(destination, 8), &z);
    } else {
        component(&x, at(m, 4), at(v, 4), at(m, 8), at(v, 8), m, v);
        store_component(destination, &x);
        component(&y, at(m, 16), at(v, 4), at(m, 12), v, at(m, 20), at(v, 8));
        store_component(at(destination, 4), &y);
        component(&z, at(m, 28), at(v, 4), at(m, 24), v, at(m, 32), at(v, 8));
        store_component(at(destination, 8), &z);
    }
    return source;
}

// rend_ogl.dll 10021980..10021B55. Snapshot corners before the active-byte clear.
void __fastcall transform_ogl_resource_bounds_10021980(void* destination, void*, const void* state) {
    using namespace hierarchy_detail;
    if (field<std::uint8_t>(destination, 24) == 0) return;
    volatile std::uint32_t corners[8][3];
    const auto a = field<std::uint32_t>(destination, 0);
    const auto b = field<std::uint32_t>(destination, 4);
    const auto c = field<std::uint32_t>(destination, 12);
    const auto d = field<std::uint32_t>(destination, 0);
    const auto e = field<std::uint32_t>(destination, 8);
    const auto f = field<std::uint32_t>(destination, 12);
    const auto g = field<std::uint32_t>(destination, 0);
    const auto h = field<std::uint32_t>(destination, 16);
    auto* transform = const_cast<void*>(state);
    const auto i = field<std::uint32_t>(destination, 4);
    const auto j = field<std::uint32_t>(destination, 16);
    auto* matrix = at(transform, 0x60);
    auto* translation = at(transform, 0x44);
    const auto k = field<std::uint32_t>(destination, 20);
    corners[0][0]=a; corners[0][1]=b; corners[0][2]=e;
    corners[1][0]=c; corners[1][1]=b; corners[1][2]=e;
    corners[2][0]=c; corners[2][1]=h; corners[2][2]=e;
    corners[3][0]=d; corners[3][1]=h; corners[3][2]=e;
    corners[4][0]=d; corners[4][1]=i; corners[4][2]=k;
    corners[5][0]=f; corners[5][1]=i; corners[5][2]=k;
    corners[6][0]=f; corners[6][1]=j; corners[6][2]=k;
    corners[7][0]=g; corners[7][1]=j; corners[7][2]=k;
    field<std::uint8_t>(destination, 24) = 0;
    for (std::uint32_t corner = 0; corner != 8; ++corner) {
        std::uint32_t vector[3], sum[3];
        transform_ogl_vector_10058100(vector, matrix, const_cast<std::uint32_t*>(corners[corner]));
        translate(sum, vector, translation);
        if (field<std::uint8_t>(destination, 24) == 0) {
            field<std::uint32_t>(destination, 12) = sum[0];
            field<std::uint32_t>(destination, 0) = sum[0];
            field<std::uint32_t>(destination, 16) = sum[1];
            field<std::uint32_t>(destination, 4) = sum[1];
            field<std::uint32_t>(destination, 20) = sum[2];
            field<std::uint8_t>(destination, 24) = 1;
            field<std::uint32_t>(destination, 8) = sum[2];
        } else {
            for (std::uint32_t axis = 0; axis != 3; ++axis) {
                if ((compare_bound(sum[axis], at(destination, 12 + axis * 4)) & 0x4100) == 0)
                    field<std::uint32_t>(destination, 12 + axis * 4) = sum[axis];
                if ((compare_bound(sum[axis], at(destination, axis * 4)) & 0x500) == 0x100)
                    field<std::uint32_t>(destination, axis * 4) = sum[axis];
            }
        }
    }
}

// rend_ogl.dll 100531E0..10053670. Scratch offsets correspond to native B+10..B+38.
std::uint32_t __fastcall rebuild_ogl_resource_partition_100531e0(void* resource) {
    using namespace hierarchy_detail;
    volatile RebuildScratch scratch;
    scratch.receiver = resource;
    auto* old_root = field<void*>(resource, 0x2bfb2);
    if (old_root != nullptr) delete_child(old_root);
    const auto initial_count = field<std::uint32_t>(resource, 0x2bf6e);
    field<void*>(resource, 0x2bfb2) = nullptr;
    scratch.count = initial_count;
    if (static_cast<std::int32_t>(initial_count) <= 0) return 1;
    success status;
    __asm {
        lea ebx, scratch
        lea ecx, [ebx + 28]
        push 48h
        push ecx
        call ogl_mem_allocate_10057d0e
        add esp, 8
        mov status, eax
    }
    void* root = nullptr;
    if (status != 0) {
        root = scratch.raw_root;
        if (root != nullptr) {
            initialize_ogl_pool_state_10015920(static_cast<OglPoolInitialState*>(at(root, 4)));
            initialize_ogl_pool_state_10015920(static_cast<OglPoolInitialState*>(at(root, 32)));
            field<std::uint8_t>(root, 60) = 1;
            field<std::uint8_t>(root, 61) = 1;
            field<void**>(root, 0) = ogl_resource_partition_table_100673ac;
            field<void*>(root, 64) = nullptr;
            field<void*>(root, 68) = nullptr;
        }
    }
    field<void*>(resource, 0x2bfb2) = root;
    if (root == nullptr) { clear_root(resource); return 0; }
    const auto pointer_bytes = initial_count * 4u;
    const auto record_bytes = initial_count * 28u;
    void* payload;
    success record_status;
    __asm {
        lea ebx, scratch
        push pointer_bytes
        push ebx
        call ogl_mem_allocate_10057d0e
        mov edi, eax
        mov eax, dword ptr [ebx]
        neg edi
        sbb edi, edi
        lea ecx, [ebx + 32]
        and edi, eax
        mov dword ptr [ebx + 24], edi
        push record_bytes
        push ecx
        call ogl_mem_allocate_10057d0e
        add esp, 16
        mov payload, edi
        mov record_status, eax
    }
    void* records = nullptr;
    if (record_status != 0) {
        records = scratch.raw_records;
        scratch.records = records;
        if (records != nullptr) {
            auto* current = records;
            auto remaining = initial_count;
            do {
                initialize_ogl_pool_state_10015920(static_cast<OglPoolInitialState*>(current));
                current = at(current, 28);
            } while (--remaining != 0);
            records = scratch.records;
        }
    }
    scratch.records = records;
    void* bounds;
    __asm {
        lea ebx, scratch
        lea edx, [ebx + 36]
        push pointer_bytes
        push edx
        call ogl_mem_allocate_10057d0e
        mov ecx, dword ptr [ebx + 36]
        mov edi, eax
        add esp, 8
        neg edi
        sbb edi, edi
        and edi, ecx
        mov bounds, edi
        mov dword ptr [ebx + 16], edi
    }
    if (payload == nullptr || bounds == nullptr || records == nullptr) {
        if (payload != nullptr) ogl_mem_free_10057d08(payload);
        if (bounds != nullptr) ogl_mem_free_10057d08(bounds);
        if (records != nullptr) ogl_mem_free_10057d08(records);
        clear_root(scratch.receiver);
        return 0;
    }
    auto* link = field<void*>(scratch.receiver, 0x2bf6a);
    auto* record = records;
    auto* output = bounds;
    std::uint32_t total = 0;
    scratch.accepted = 0;
    if (static_cast<std::int32_t>(scratch.count) > 0) {
        const auto delta = reinterpret_cast<std::uintptr_t>(payload) - reinterpret_cast<std::uintptr_t>(bounds);
        do {
            auto* item = field<void*>(link, 8);
            scratch.next = field<void*>(link, 4);
            if (read_ogl_resource_filter_1001e490(item) == 0) {
                field<std::uint8_t>(record, 24) = 0;
                auto* state = field<void*>(item, 0x30);
                auto* source = at(field<void*>(state, 0x40), 0x10);
                merge_ogl_resource_bounds_100218b0(record, nullptr, source);
                state = field<void*>(item, 0x30);
                transform_ogl_resource_bounds_10021980(record, nullptr, state);
                const auto accepted = scratch.accepted;
                field<void*>(output, 0) = record;
                field<void*>(output, delta) = item;
                record = at(record, 28);
                scratch.accepted = accepted + 1u;
                output = at(output, 4);
            }
            const auto count = scratch.count;
            scratch.count = count - 1u;
            if (scratch.count != 0) link = scratch.next;
        } while (scratch.count != 0);
        total = scratch.accepted;
    }
    root = field<void*>(scratch.receiver, 0x2bfb2);
    const auto sorted_bytes = total * 4u;
    void* sorted_payload;
    void* sorted_bounds;
    __asm {
        push 58h
        push offset ogl_hierarchy_source_path_10072494
        push offset ogl_partition_payload_name_10072484
        push 10000h
        push sorted_bytes
        mov ecx, root
        mov byte ptr [ecx + 1ch], 0
        mov byte ptr [ecx + 38h], 0
        call allocate_ogl_renderer_10001000
        mov ebx, eax
        push 5ah
        push offset ogl_hierarchy_source_path_10072494
        push offset ogl_partition_bounds_name_1007247c
        push 10000h
        push sorted_bytes
        call allocate_ogl_renderer_10001000
        add esp, 28h
        mov sorted_payload, ebx
        mov sorted_bounds, eax
    }
    scratch.work = sorted_bounds;
    std::uint32_t result = 0;
    if (sorted_payload == nullptr || sorted_bounds == nullptr) {
        if (sorted_payload != nullptr) ogl_mem_free_10057d08(sorted_payload);
        if (sorted_bounds != nullptr) ogl_mem_free_10057d08(sorted_bounds);
    } else {
        auto split = partition_ogl_resource_pairs_10057310(total, scratch.payload, scratch.bounds, sorted_payload, sorted_bounds, 0);
        if (split == total && static_cast<std::int32_t>(total) > 1) split = total >> 1;
        scratch.count = split;
        bool failed = false;
        bool leaked_sorted = false;
        if (split == 0 || static_cast<std::int32_t>(split) <= 1) {
            if (split == 0) scratch.count = 1;
            auto* leaf_payload = field<void*>(sorted_payload, 0);
            auto* source = field<void*>(scratch.work, 0);
            field<std::uint8_t>(root, 60) = 1;
            copy_leaf(at(root, 4), source);
            total = scratch.accepted;
            field<void*>(root, 64) = leaf_payload;
        } else {
            void* allocation;
            __asm {
                push 81h
                push offset ogl_hierarchy_source_path_10072494
                push offset ogl_hierarchy_allocation_name_10072470
                push 10000h
                push 48h
                mov ecx, root
                mov byte ptr [ecx + 3ch], 0
                call allocate_ogl_renderer_10001000
                add esp, 14h
                mov allocation, eax
            }
            auto* child = allocation == nullptr ? nullptr : construct_ogl_resource_partition_10055a60(allocation);
            field<void*>(root, 64) = child;
            if (child == nullptr) { failed = true; leaked_sorted = true; }
            else if (build_ogl_resource_partition_10055ab0(child, nullptr, split, sorted_payload, scratch.work, 1) != 1) failed = true;
            else {
                merge_ogl_resource_bounds_100218b0(at(root, 4), nullptr, at(field<void*>(root, 64), 4));
                merge_ogl_resource_bounds_100218b0(at(root, 4), nullptr, at(field<void*>(root, 64), 32));
            }
        }
        if (!failed) {
            if (static_cast<std::int32_t>(total) <= 1) {
                field<void*>(root, 68) = nullptr;
                field<std::uint8_t>(root, 61) = 1;
            } else {
                const auto remaining = total - scratch.count;
                if (static_cast<std::int32_t>(remaining) > 1) {
                    void* allocation;
                    __asm {
                        push 0b5h
                        push offset ogl_hierarchy_source_path_10072494
                        push offset ogl_hierarchy_allocation_name_10072470
                        push 10000h
                        push 48h
                        mov ecx, root
                        mov byte ptr [ecx + 3dh], 0
                        call allocate_ogl_renderer_10001000
                        add esp, 14h
                        mov allocation, eax
                    }
                    auto* child = allocation == nullptr ? nullptr : construct_ogl_resource_partition_10055a60(allocation);
                    field<void*>(root, 68) = child;
                    if (child == nullptr) { failed = true; leaked_sorted = true; }
                    else {
                        const auto offset = scratch.count * 4u;
                        if (build_ogl_resource_partition_10055ab0(child, nullptr, remaining,
                            at(sorted_payload, offset), at(scratch.work, offset), 1) != 1) failed = true;
                        else {
                            merge_ogl_resource_bounds_100218b0(at(root, 32), nullptr, at(field<void*>(root, 68), 4));
                            merge_ogl_resource_bounds_100218b0(at(root, 32), nullptr, at(field<void*>(root, 68), 32));
                        }
                    }
                } else {
                    const auto offset = scratch.count * 4u;
                    auto* source = field<void*>(scratch.work, offset);
                    auto* leaf_payload = field<void*>(sorted_payload, offset);
                    copy_leaf(at(root, 32), source);
                    field<void*>(root, 68) = leaf_payload;
                    field<std::uint8_t>(root, 61) = 1;
                }
            }
        }
        if (!leaked_sorted) free_sorted(sorted_payload, scratch);
        result = failed ? 0u : 1u;
    }
    free_initial(scratch);
    if (result != 1) clear_root(scratch.receiver);
    return result;
}
}
