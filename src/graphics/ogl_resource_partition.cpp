#include "ogl_resource_partition.h"
#include <cstring>

namespace nr::graphics {
namespace {
using namespace hierarchy_detail;

float coordinate_float(std::uint32_t bits) {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

std::uint32_t coordinate(void* array, std::uint32_t index, bool first) {
    auto* record = field<void*>(array, index * 4);
    return field<std::uint32_t>(record, first ? 0 : 4);
}

bool coordinate_le(std::uint32_t left, std::uint32_t right) {
    return coordinate_float(left) <= coordinate_float(right);
}

bool coordinate_gt(std::uint32_t left, std::uint32_t right) {
    return coordinate_float(left) > coordinate_float(right);
}

std::int32_t distance(std::int32_t half, std::int32_t count) {
    const auto delta = static_cast<std::uint32_t>(half) - static_cast<std::uint32_t>(count);
    return static_cast<std::int32_t>((delta & 0x80000000) ? 0u - delta : delta);
}

void initialize_child(void* child) {
    field<std::uint32_t>(child, 4) = 0;
    field<std::uint32_t>(child, 8) = 0;
    field<std::uint32_t>(child, 12) = 0;
    field<std::uint32_t>(child, 16) = 0;
    field<std::uint32_t>(child, 20) = 0;
    field<std::uint32_t>(child, 24) = 0;
    field<std::uint8_t>(child, 28) = 0;
    initialize_ogl_pool_state_10015920(static_cast<OglPoolInitialState*>(at(child, 32)));
    field<std::uint8_t>(child, 60) = 1;
    field<std::uint8_t>(child, 61) = 1;
    field<void**>(child, 0) = ogl_resource_partition_table_100673ac;
    field<void*>(child, 64) = nullptr;
    field<void*>(child, 68) = nullptr;
}
}

// rend_ogl.dll 10055A60..10055AA2. The gaps remain untouched.
void* __fastcall construct_ogl_resource_partition_10055a60(void* node) {
    using namespace hierarchy_detail;
    for (std::uint32_t offset = 4; offset != 28; offset += 4) field<std::uint32_t>(node, offset) = 0;
    field<std::uint8_t>(node, 28) = 0;
    for (std::uint32_t offset = 32; offset != 56; offset += 4) field<std::uint32_t>(node, offset) = 0;
    field<std::uint8_t>(node, 56) = 0;
    field<std::uint8_t>(node, 60) = 1;
    field<std::uint8_t>(node, 61) = 1;
    field<void**>(node, 0) = ogl_resource_partition_table_100673ac;
    field<void*>(node, 64) = nullptr;
    field<void*>(node, 68) = nullptr;
    return node;
}

// rend_ogl.dll 10056DD0..10056E2D. Child callbacks precede the public flag read.
void* __fastcall delete_ogl_resource_partition_10056dd0(void* node, void*, std::uint32_t flag) {
    using namespace hierarchy_detail;
    const auto left_leaf = field<std::uint8_t>(node, 60);
    field<void**>(node, 0) = ogl_resource_partition_table_100673ac;
    if (left_leaf == 0) {
        auto* left = field<void*>(node, 64);
        if (left != nullptr) delete_child(left);
    }
    const auto right_leaf = field<std::uint8_t>(node, 61);
    field<std::uint8_t>(node, 60) = 1;
    field<void*>(node, 64) = nullptr;
    if (right_leaf == 0) {
        auto* right = field<void*>(node, 68);
        if (right != nullptr) delete_child(right);
    }
    field<std::uint8_t>(node, 61) = 1;
    field<void*>(node, 68) = nullptr;
    if ((flag & 1u) != 0) ogl_mem_free_10057d08(node);
    return node;
}

// rend_ogl.dll 10057310..1005745B.
std::uint32_t __stdcall partition_ogl_resource_pairs_10057310(std::int32_t count, void* input_payload,
    void* input_bounds, void* output_payload, void* output_bounds, std::uint32_t axis_flag) {
    using namespace hierarchy_detail;
    const bool first_axis = (axis_flag & 0xffu) != 0;
    std::int32_t best = -1;
    std::uint32_t pivot = 0;
    std::uint32_t left = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto candidate = coordinate(input_bounds, static_cast<std::uint32_t>(i), first_axis);
        std::int32_t rank = 0;
        for (std::int32_t j = 0; j < count; ++j) {
            const auto value = coordinate(input_bounds, static_cast<std::uint32_t>(j), first_axis);
            if (coordinate_le(value, candidate)) ++rank;
        }
        const auto score = distance(count >> 1, rank);
        if (score < best || best == -1) { best = score; pivot = candidate; }
    }
    if (count > 0) {
        const auto payload_delta = reinterpret_cast<std::uintptr_t>(input_payload) - reinterpret_cast<std::uintptr_t>(input_bounds);
        const auto output_delta = reinterpret_cast<std::uintptr_t>(output_payload) - reinterpret_cast<std::uintptr_t>(output_bounds);
        auto* source = input_bounds;
        auto* output = output_bounds;
        for (std::int32_t remaining = count; remaining > 0; --remaining) {
            auto* record = field<void*>(source, 0);
            const auto value = field<std::uint32_t>(record, first_axis ? 0 : 4);
            if (coordinate_le(value, pivot)) {
                const auto payload = field<std::uint32_t>(source, payload_delta);
                field<void*>(output, 0) = record;
                field<std::uint32_t>(output, output_delta) = payload;
                ++left;
                output = at(output, 4);
            }
            source = at(source, 4);
        }
        auto* source_second = input_bounds;
        auto* output_second = at(output_bounds, left * 4);
        for (std::int32_t remaining = count; remaining > 0; --remaining) {
            auto* record = field<void*>(source_second, 0);
            const auto value = field<std::uint32_t>(record, first_axis ? 0 : 4);
            if (coordinate_gt(value, pivot)) {
                const auto payload = field<std::uint32_t>(source_second, payload_delta);
                field<void*>(output_second, 0) = record;
                field<std::uint32_t>(output_second, output_delta) = payload;
                output_second = at(output_second, 4);
            }
            source_second = at(source_second, 4);
        }
    }
    return left;
}

// rend_ogl.dll 10055AB0..10055EF6.
std::uint32_t __fastcall build_ogl_resource_partition_10055ab0(void* node, void*, std::int32_t count,
    void* input_payload, void* input_bounds, std::uint32_t depth) {
    using namespace hierarchy_detail;
    field<std::uint8_t>(node, 28) = 0;
    field<std::uint8_t>(node, 56) = 0;
    const auto bytes = static_cast<std::uint32_t>(count) * 4u;
    void* raw_payload = nullptr;
    void* payload = ogl_mem_allocate_10057d0e(&raw_payload, bytes) ? raw_payload : nullptr;
    void* raw_bounds = nullptr;
    void* bounds = ogl_mem_allocate_10057d0e(&raw_bounds, bytes) ? raw_bounds : nullptr;
    if (payload == nullptr || bounds == nullptr) {
        if (payload != nullptr) ogl_mem_free_10057d08(payload);
        if (bounds != nullptr) ogl_mem_free_10057d08(bounds);
        return 0;
    }
    const bool first_axis = (depth & 1u) != 0;
    std::uint32_t pivot = 0;
    std::int32_t best_score = -1;
    std::int32_t left = 0;
    if (count > 0) {
        const auto half = count >> 1;
        for (std::int32_t i = 0; i < count; ++i) {
            const auto candidate = coordinate(input_bounds, static_cast<std::uint32_t>(i), first_axis);
            std::int32_t rank = 0;
            for (std::int32_t j = 0; j < count; ++j) {
                const auto value = coordinate(input_bounds, static_cast<std::uint32_t>(j), first_axis);
                if (coordinate_le(value, candidate)) ++rank;
            }
            const auto score = distance(half, rank);
            if (score < best_score || best_score == -1) { pivot = candidate; best_score = score; }
        }
        const auto payload_delta = reinterpret_cast<std::uintptr_t>(input_payload) - reinterpret_cast<std::uintptr_t>(input_bounds);
        const auto output_delta = reinterpret_cast<std::uintptr_t>(payload) - reinterpret_cast<std::uintptr_t>(bounds);
        auto* source = input_bounds;
        auto* output = bounds;
        for (std::int32_t remaining = count; remaining > 0; --remaining) {
            auto* record = field<void*>(source, 0);
            const auto value = field<std::uint32_t>(record, first_axis ? 0 : 4);
            if (coordinate_le(value, pivot)) {
                const auto word = field<std::uint32_t>(source, payload_delta);
                field<void*>(output, 0) = record;
                field<std::uint32_t>(output, output_delta) = word;
                ++left;
                output = at(output, 4);
            }
            source = at(source, 4);
        }
        source = input_bounds;
        output = at(bounds, static_cast<std::uint32_t>(left) * 4u);
        for (std::int32_t remaining = count; remaining > 0; --remaining) {
            auto* record = field<void*>(source, 0);
            const auto value = field<std::uint32_t>(record, first_axis ? 0 : 4);
            if (coordinate_gt(value, pivot)) {
                const auto word = field<std::uint32_t>(source, payload_delta);
                field<void*>(output, 0) = record;
                field<std::uint32_t>(output, output_delta) = word;
                output = at(output, 4);
            }
            source = at(source, 4);
        }
    }
    auto split = left;
    if (split == count && count > 1) split = count >> 1;
    std::int32_t right_start = split;
    if (split == 0 || split <= 1) {
        if (split == 0) right_start = 1;
        auto* source = field<void*>(bounds, 0);
        field<std::uint8_t>(node, 60) = 1;
        copy_leaf(at(node, 4), source);
        field<void*>(node, 64) = field<void*>(payload, 0);
    } else {
        field<std::uint8_t>(node, 60) = 0;
        void* allocated = nullptr;
        void* child = nullptr;
        if (ogl_mem_allocate_10057d0e(&allocated, 0x48) != 0 && allocated != nullptr) {
            child = allocated;
            initialize_child(child);
        }
        field<void*>(node, 64) = child;
        if (child == nullptr) return 0;
        if (build_ogl_resource_partition_10055ab0(child, nullptr, split, payload, bounds, depth + 1u) != 1) {
            ogl_mem_free_10057d08(payload); ogl_mem_free_10057d08(bounds); return 0;
        }
        merge_ogl_resource_bounds_100218b0(at(node, 4), nullptr, at(field<void*>(node, 64), 4));
        merge_ogl_resource_bounds_100218b0(at(node, 4), nullptr, at(field<void*>(node, 64), 32));
    }
    if (count <= 1) {
        field<void*>(node, 68) = nullptr;
    } else {
        const auto remaining = count - right_start;
        if (remaining > 1) {
            field<std::uint8_t>(node, 61) = 0;
            void* allocated = nullptr;
            void* child = nullptr;
            if (ogl_mem_allocate_10057d0e(&allocated, 0x48) != 0 && allocated != nullptr) {
                child = allocated;
                initialize_child(child);
            }
            field<void*>(node, 68) = child;
            if (child == nullptr) return 0;
            const auto offset = static_cast<std::uint32_t>(right_start) * 4u;
            if (build_ogl_resource_partition_10055ab0(child, nullptr, remaining, at(payload, offset), at(bounds, offset), depth + 1u) != 1) {
                ogl_mem_free_10057d08(payload); ogl_mem_free_10057d08(bounds); return 0;
            }
            merge_ogl_resource_bounds_100218b0(at(node, 32), nullptr, at(field<void*>(node, 68), 4));
            merge_ogl_resource_bounds_100218b0(at(node, 32), nullptr, at(field<void*>(node, 68), 32));
            ogl_mem_free_10057d08(payload); ogl_mem_free_10057d08(bounds); return 1;
        }
        const auto offset = static_cast<std::uint32_t>(right_start) * 4u;
        auto* source = field<void*>(bounds, offset);
        copy_leaf(at(node, 32), source);
        field<void*>(node, 68) = field<void*>(payload, offset);
    }
    field<std::uint8_t>(node, 61) = 1;
    ogl_mem_free_10057d08(payload);
    ogl_mem_free_10057d08(bounds);
    return 1;
}
}
