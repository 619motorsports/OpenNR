#include "../platform/msvc_alias.h"
#include "ogl_resource_partition_rebuild.h"

namespace nr::graphics {

const std::uint8_t ogl_partition_bounds_name_1007247c[] = "tmpBBOX";
const std::uint8_t ogl_partition_payload_name_10072484[] = "tmpBboxLeafs";

namespace {
using namespace hierarchy_detail;

double component_dot(const void* m0, const void* v0,
    const void* m1, const void* v1, const void* m2, const void* v2) {
    return (static_cast<double>(field<float>(const_cast<void*>(m0), 0)) * field<float>(const_cast<void*>(v0), 0) +
            static_cast<double>(field<float>(const_cast<void*>(m1), 0)) * field<float>(const_cast<void*>(v1), 0)) +
           static_cast<double>(field<float>(const_cast<void*>(m2), 0)) * field<float>(const_cast<void*>(v2), 0);
}

void translate(float* output, const float* value, const void* translation) {
    const float x = value[0] + field<float>(const_cast<void*>(translation), 0);
    const float y = value[1] + field<float>(const_cast<void*>(translation), 4);
    const float z = value[2] + field<float>(const_cast<void*>(translation), 8);
    output[0] = x;
    output[1] = y;
    output[2] = z;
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
NR_ASSERT_LAYOUT_32((sizeof(RebuildScratch) == 44), "");
NR_ASSERT_LAYOUT_32((offsetof(RebuildScratch, receiver) == 4 && offsetof(RebuildScratch, accepted) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(RebuildScratch, count) == 12 && offsetof(RebuildScratch, bounds) == 16), "");
NR_ASSERT_LAYOUT_32((offsetof(RebuildScratch, records) == 20 && offsetof(RebuildScratch, payload) == 24), "");
NR_ASSERT_LAYOUT_32((offsetof(RebuildScratch, raw_root) == 28 && offsetof(RebuildScratch, raw_records) == 32), "");
NR_ASSERT_LAYOUT_32((offsetof(RebuildScratch, raw_bounds) == 36 && offsetof(RebuildScratch, next) == 40), "");

void clear_root(void* resource) {
    auto* root = field<void*>(resource, 0x2bfb2);
    if (root != nullptr) delete_child(root);
    field<void*>(resource, 0x2bfb2) = nullptr;
}

void free_sorted(void* first, volatile RebuildScratch& scratch) {
    ogl_mem_free_10057d08(first);
    ogl_mem_free_10057d08(scratch.work);
}

void free_initial(volatile RebuildScratch& scratch) {
    ogl_mem_free_10057d08(scratch.payload);
    ogl_mem_free_10057d08(scratch.bounds);
    ogl_mem_free_10057d08(scratch.records);
}
}

// rend_ogl.dll 1001E490..1001E493: a full DWORD, not a bool.
std::uint32_t __fastcall read_ogl_resource_filter_1001e490(const void* resource) {
    return hierarchy_detail::field<std::uint32_t>(const_cast<void*>(resource), 0x38);
}

// rend_ogl.dll 10058100..1005819F. EAX retains the captured input pointer.
const void* __cdecl transform_ogl_vector_10058100(void* output, const void* matrix, const void* input) {
    using namespace hierarchy_detail;
    auto* m = const_cast<void*>(matrix);
    auto* v = const_cast<void*>(input);
    const double y = component_dot(at(m, 16), at(v, 4), at(m, 12), v, at(m, 20), at(v, 8));
    const double z = component_dot(at(m, 28), at(v, 4), at(m, 24), v, at(m, 32), at(v, 8));
    const double x = component_dot(at(m, 4), at(v, 4), at(m, 8), at(v, 8), m, v);
    field<float>(output, 0) = static_cast<float>(x);
    field<float>(output, 4) = static_cast<float>(y);
    field<float>(output, 8) = static_cast<float>(z);
    return input;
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
        float vector[3], sum[3];
        transform_ogl_vector_10058100(vector, matrix, const_cast<std::uint32_t*>(corners[corner]));
        translate(sum, vector, translation);
        if (field<std::uint8_t>(destination, 24) == 0) {
            field<float>(destination, 12) = sum[0];
            field<float>(destination, 0) = sum[0];
            field<float>(destination, 16) = sum[1];
            field<float>(destination, 4) = sum[1];
            field<float>(destination, 20) = sum[2];
            field<std::uint8_t>(destination, 24) = 1;
            field<float>(destination, 8) = sum[2];
        } else {
            for (std::uint32_t axis = 0; axis != 3; ++axis) {
                if (sum[axis] > field<float>(destination, 12 + axis * 4))
                    field<float>(destination, 12 + axis * 4) = sum[axis];
                if (sum[axis] < field<float>(destination, axis * 4))
                    field<float>(destination, axis * 4) = sum[axis];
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
    void* raw_root = nullptr;
    const auto status = ogl_mem_allocate_10057d0e(&raw_root, 0x48);
    void* root = nullptr;
    if (status != 0) {
        root = raw_root;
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
    void* raw_payload = nullptr;
    void* payload = ogl_mem_allocate_10057d0e(&raw_payload, pointer_bytes) ? raw_payload : nullptr;
    scratch.payload = payload;
    void* raw_records = nullptr;
    const auto record_status = ogl_mem_allocate_10057d0e(&raw_records, record_bytes);
    void* records = nullptr;
    if (record_status != 0) {
        records = raw_records;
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
    void* raw_bounds = nullptr;
    void* bounds = ogl_mem_allocate_10057d0e(&raw_bounds, pointer_bytes) ? raw_bounds : nullptr;
    scratch.bounds = bounds;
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
    field<std::uint8_t>(root, 0x1c) = 0;
    field<std::uint8_t>(root, 0x38) = 0;
    void* sorted_payload = allocate_ogl_renderer_10001000(sorted_bytes, 0x10000,
        reinterpret_cast<const char*>(ogl_partition_payload_name_10072484),
        reinterpret_cast<const char*>(ogl_hierarchy_source_path_10072494), 0x58);
    void* sorted_bounds = allocate_ogl_renderer_10001000(sorted_bytes, 0x10000,
        reinterpret_cast<const char*>(ogl_partition_bounds_name_1007247c),
        reinterpret_cast<const char*>(ogl_hierarchy_source_path_10072494), 0x5a);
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
            field<std::uint8_t>(root, 0x3c) = 0;
            void* allocation = allocate_ogl_renderer_10001000(0x48, 0x10000,
                reinterpret_cast<const char*>(ogl_hierarchy_allocation_name_10072470),
                reinterpret_cast<const char*>(ogl_hierarchy_source_path_10072494), 0x81);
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
                    field<std::uint8_t>(root, 0x3d) = 0;
                    void* allocation = allocate_ogl_renderer_10001000(0x48, 0x10000,
                        reinterpret_cast<const char*>(ogl_hierarchy_allocation_name_10072470),
                        reinterpret_cast<const char*>(ogl_hierarchy_source_path_10072494), 0xb5);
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
