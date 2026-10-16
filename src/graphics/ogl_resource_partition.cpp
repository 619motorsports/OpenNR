#include "ogl_resource_partition.h"

namespace nr::graphics {
namespace {
using namespace hierarchy_detail;

struct PartitionScratch {
    std::uint8_t unused[3];
    std::uint8_t axis;
    void* node;
    void* bounds;
    void* payload;
    std::int32_t left;
    std::int32_t index;
    std::uint32_t pivot;
    std::int32_t score;
    void* first_output;
    void* second_output;
};
static_assert(sizeof(PartitionScratch) == 40);
static_assert(offsetof(PartitionScratch, axis) == 3 && offsetof(PartitionScratch, node) == 4);
static_assert(offsetof(PartitionScratch, bounds) == 8 && offsetof(PartitionScratch, payload) == 12);
static_assert(offsetof(PartitionScratch, left) == 16 && offsetof(PartitionScratch, index) == 20);
static_assert(offsetof(PartitionScratch, pivot) == 24 && offsetof(PartitionScratch, score) == 28);
static_assert(offsetof(PartitionScratch, first_output) == 32 && offsetof(PartitionScratch, second_output) == 36);

std::uint32_t coordinate(void* array, std::uint32_t index, bool first) {
    auto* record = field<void*>(array, index * 4);
    return field<std::uint32_t>(record, first ? 0 : 4);
}

std::uint32_t compare_coordinates(std::uint32_t left, std::uint32_t right) {
    std::uint32_t status;
    __asm {
        fld dword ptr right
        fld dword ptr left
        fcomp st(1)
        fnstsw ax
        fstp st(0)
        mov status, eax
    }
    return status;
}

bool ordered_le(std::uint32_t status) {
    return (((status >> 8) ^ (status >> 14)) & 1) != 0;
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
void* __fastcall delete_ogl_resource_partition_10056dd0(void* node, void*, std::uint32_t) {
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
    std::uint32_t flag;
    __asm {
        movzx eax, byte ptr [ebp + 8]
        mov flag, eax
    }
    field<std::uint8_t>(node, 61) = 1;
    field<void*>(node, 68) = nullptr;
    if (flag & 1) ogl_mem_free_10057d08(node);
    return node;
}

// rend_ogl.dll 10057310..1005745B. The fifth public word becomes the first-pass countdown.
std::uint32_t __stdcall partition_ogl_resource_pairs_10057310(std::int32_t, void*, void*, void*, void*, std::uint32_t) {
    using namespace hierarchy_detail;
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    const auto count = static_cast<std::int32_t>(incoming[0]);
    std::int32_t best = -1;
    std::uint32_t pivot = 0;
    std::uint32_t left = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto candidate = coordinate(reinterpret_cast<void*>(incoming[2]), i, (incoming[5] & 255) != 0);
        std::int32_t rank = 0;
        for (std::int32_t j = 0; j < count; ++j) {
            const auto value = coordinate(reinterpret_cast<void*>(incoming[2]), j, (incoming[5] & 255) != 0);
            if (ordered_le(compare_coordinates(value, candidate))) ++rank;
        }
        const auto score = distance(count >> 1, rank);
        if (score < best || best == -1) { best = score; pivot = candidate; }
    }
    auto* output_bounds = reinterpret_cast<void*>(incoming[4]);
    if (count > 0) {
        auto* source = reinterpret_cast<void*>(incoming[2]);
        const auto payload_delta = incoming[1] - incoming[2];
        const auto output_delta = incoming[3] - reinterpret_cast<std::uintptr_t>(output_bounds);
        auto* output = output_bounds;
        incoming[4] = count;
        do {
            auto* record = field<void*>(source, 0);
            const auto value = field<std::uint32_t>(record, (incoming[5] & 255) ? 0 : 4);
            if (ordered_le(compare_coordinates(value, pivot))) {
                const auto payload = field<std::uint32_t>(source, payload_delta);
                field<void*>(output, 0) = record;
                field<std::uint32_t>(output, output_delta) = payload;
                ++left;
                output = at(output, 4);
            }
            const auto remaining = incoming[4];
            source = at(source, 4);
            incoming[4] = remaining - 1u;
        } while (incoming[4] != 0);
        auto* source_second = reinterpret_cast<void*>(incoming[2]);
        const auto second_payload_delta = incoming[1] - incoming[2];
        const auto second_output_delta = incoming[3] - reinterpret_cast<std::uintptr_t>(output_bounds);
        auto* output_second = at(output_bounds, left * 4);
        auto remaining = static_cast<std::int32_t>(incoming[0]);
        while (remaining > 0) {
            auto* record = field<void*>(source_second, 0);
            const auto value = field<std::uint32_t>(record, (incoming[5] & 255) ? 0 : 4);
            if ((compare_coordinates(value, pivot) & 0x4100) == 0) {
                const auto payload = field<std::uint32_t>(source_second, second_payload_delta);
                field<void*>(output_second, 0) = record;
                field<std::uint32_t>(output_second, second_output_delta) = payload;
                output_second = at(output_second, 4);
            }
            source_second = at(source_second, 4);
            --remaining;
        }
    }
    return left;
}

// rend_ogl.dll 10055AB0..10055EF6. Both child outputs reuse actual public words.
std::uint32_t __fastcall build_ogl_resource_partition_10055ab0(void* node, void*, std::int32_t, void*, void*, std::uint32_t) {
    using namespace hierarchy_detail;
    volatile std::uint32_t* incoming;
    __asm {
        lea eax, [ebp + 8]
        mov incoming, eax
    }
    const auto initial_count = incoming[0];
    volatile PartitionScratch scratch;
    scratch.node = node;
    field<std::uint8_t>(node, 28) = 0;
    field<std::uint8_t>(node, 56) = 0;
    const auto bytes = initial_count * 4u;
    void* payload;
    void* bounds;
    __asm {
        lea ebx, scratch
        mov esi, bytes
        lea eax, [ebx + 32]
        push esi
        push eax
        call ogl_mem_allocate_10057d0e
        mov ecx, dword ptr [ebx + 32]
        mov edi, eax
        neg edi
        sbb edi, edi
        push esi
        and edi, ecx
        lea ecx, [ebx + 36]
        push ecx
        mov dword ptr [ebx + 12], edi
        call ogl_mem_allocate_10057d0e
        mov edx, dword ptr [ebx + 36]
        mov esi, eax
        add esp, 10h
        neg esi
        sbb esi, esi
        and esi, edx
        mov payload, edi
        mov bounds, esi
        mov dword ptr [ebx + 8], esi
    }
    if (payload == nullptr || bounds == nullptr) {
        if (payload != nullptr) ogl_mem_free_10057d08(payload);
        if (bounds != nullptr) ogl_mem_free_10057d08(bounds);
        return 0;
    }
    const auto axis = incoming[3] & 1;
    scratch.pivot = 0;
    auto* source_bounds = reinterpret_cast<void*>(incoming[2]);
    scratch.axis = static_cast<std::uint8_t>(axis);
    scratch.score = -1;
    scratch.left = 0;
    scratch.index = 0;
    if (static_cast<std::int32_t>(incoming[0]) > 0) {
        incoming[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(incoming[0]) >> 1);
        do {
            const auto candidate = coordinate(source_bounds, scratch.index, scratch.axis != 0);
            std::int32_t rank = 0;
            std::int32_t j = 0;
            do {
                const auto value = coordinate(source_bounds, j, scratch.axis != 0);
                if (ordered_le(compare_coordinates(value, candidate))) ++rank;
                ++j;
            } while (j < static_cast<std::int32_t>(incoming[0]));
            const auto score = distance(static_cast<std::int32_t>(incoming[2]), rank);
            if (score < scratch.score || scratch.score == -1) { scratch.pivot = candidate; scratch.score = score; }
            scratch.index = static_cast<std::int32_t>(static_cast<std::uint32_t>(scratch.index) + 1u);
        } while (scratch.index < static_cast<std::int32_t>(incoming[0]));
    }
    if (static_cast<std::int32_t>(incoming[0]) > 0) {
        const auto payload_delta = incoming[1] - reinterpret_cast<std::uintptr_t>(source_bounds);
        const auto output_delta = reinterpret_cast<std::uintptr_t>(payload) - reinterpret_cast<std::uintptr_t>(bounds);
        auto* source = source_bounds;
        auto* output = bounds;
        incoming[2] = incoming[0];
        do {
            auto* record = field<void*>(source, 0);
            const auto value = field<std::uint32_t>(record, scratch.axis ? 0 : 4);
            if (ordered_le(compare_coordinates(value, scratch.pivot))) {
                const auto word = field<std::uint32_t>(source, payload_delta);
                field<void*>(output, 0) = record;
                field<std::uint32_t>(output, output_delta) = word;
                scratch.left = static_cast<std::int32_t>(static_cast<std::uint32_t>(scratch.left) + 1u);
                output = at(output, 4);
            }
            const auto remaining = incoming[2];
            source = at(source, 4);
            incoming[2] = remaining - 1u;
        } while (incoming[2] != 0);
    }
    auto* current_node = scratch.node;
    bounds = scratch.bounds;
    if (static_cast<std::int32_t>(incoming[0]) > 0) {
        const auto payload_delta = incoming[1] - reinterpret_cast<std::uintptr_t>(source_bounds);
        const auto output_delta = reinterpret_cast<std::uintptr_t>(scratch.payload) - reinterpret_cast<std::uintptr_t>(bounds);
        auto* source = source_bounds;
        auto* output = at(bounds, static_cast<std::uint32_t>(scratch.left) * 4);
        auto remaining = incoming[0];
        do {
            auto* record = field<void*>(source, 0);
            const auto value = field<std::uint32_t>(record, scratch.axis ? 0 : 4);
            if ((compare_coordinates(value, scratch.pivot) & 0x4100) == 0) {
                const auto word = field<std::uint32_t>(source, payload_delta);
                field<void*>(output, 0) = record;
                field<std::uint32_t>(output, output_delta) = word;
                output = at(output, 4);
            }
            source = at(source, 4);
            --remaining;
        } while (remaining != 0);
    }
    auto split = scratch.left;
    auto total = static_cast<std::int32_t>(incoming[0]);
    if (split == total && total > 1) split = total >> 1;
    incoming[1] = split;
    if (split == 0 || split <= 1) {
        if (split == 0) incoming[1] = 1;
        auto* source = field<void*>(bounds, 0);
        current_node = scratch.node;
        total = static_cast<std::int32_t>(incoming[0]);
        field<std::uint8_t>(current_node, 60) = 1;
        copy_leaf(at(current_node, 4), source);
        field<void*>(current_node, 64) = field<void*>(scratch.payload, 0);
    } else {
        success status;
        __asm {
            mov edx, incoming
            add edx, 8
            push 48h
            push edx
            mov ecx, current_node
            mov byte ptr [ecx + 3ch], 0
            call ogl_mem_allocate_10057d0e
            add esp, 8
            mov status, eax
        }
        void* child = nullptr;
        if (status != 0) {
            child = reinterpret_cast<void*>(incoming[2]);
            if (child != nullptr) initialize_child(child);
        }
        current_node = scratch.node;
        bounds = scratch.bounds;
        total = static_cast<std::int32_t>(incoming[0]);
        field<void*>(current_node, 64) = child;
        if (child == nullptr) return 0;
        if (build_ogl_resource_partition_10055ab0(child, nullptr, split, scratch.payload, bounds, incoming[3] + 1u) != 1) {
            ogl_mem_free_10057d08(scratch.payload); ogl_mem_free_10057d08(bounds); return 0;
        }
        merge_ogl_resource_bounds_100218b0(at(current_node, 4), nullptr, at(field<void*>(current_node, 64), 4));
        merge_ogl_resource_bounds_100218b0(at(current_node, 4), nullptr, at(field<void*>(current_node, 64), 32));
    }
    if (total <= 1) {
        field<void*>(current_node, 68) = nullptr;
    } else {
        const auto remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(total) - static_cast<std::uint32_t>(incoming[1]));
        if (remaining > 1) {
            success status;
            __asm {
                mov edx, incoming
                push 48h
                push edx
                mov ecx, current_node
                mov byte ptr [ecx + 3dh], 0
                call ogl_mem_allocate_10057d0e
                add esp, 8
                mov status, eax
            }
            void* child = nullptr;
            if (status != 0) { child = reinterpret_cast<void*>(incoming[0]); if (child != nullptr) initialize_child(child); }
            current_node = scratch.node;
            bounds = scratch.bounds;
            field<void*>(current_node, 68) = child;
            if (child == nullptr) return 0;
            const auto offset = incoming[1] * 4u;
            if (build_ogl_resource_partition_10055ab0(child, nullptr, remaining, at(scratch.payload, offset), at(bounds, offset), incoming[3] + 1u) != 1) {
                ogl_mem_free_10057d08(scratch.payload); ogl_mem_free_10057d08(bounds); return 0;
            }
            merge_ogl_resource_bounds_100218b0(at(current_node, 32), nullptr, at(field<void*>(current_node, 68), 4));
            merge_ogl_resource_bounds_100218b0(at(current_node, 32), nullptr, at(field<void*>(current_node, 68), 32));
            ogl_mem_free_10057d08(scratch.payload); ogl_mem_free_10057d08(bounds); return 1;
        }
        const auto offset = incoming[1] * 4u;
        auto* source = field<void*>(bounds, offset);
        copy_leaf(at(current_node, 32), source);
        field<void*>(current_node, 68) = field<void*>(scratch.payload, offset);
    }
    field<std::uint8_t>(current_node, 61) = 1;
    ogl_mem_free_10057d08(scratch.payload);
    ogl_mem_free_10057d08(bounds);
    return 1;
}
}
