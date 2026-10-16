#include "ogl_named_resource_split.h"

namespace nr::graphics {
namespace {

void initialize_region(void* output, const void* input) {
    std::int32_t temporary;
    __asm {
        mov ecx, output
        mov esi, input
        movsx edx, word ptr [esi + 8]
        mov temporary, edx
        fild temporary
        fstp dword ptr [ecx]
        movsx edx, word ptr [esi + 10]
        mov temporary, edx
        fild temporary
        fstp dword ptr [ecx + 4]
        movsx edx, word ptr [esi]
        mov temporary, edx
        fild temporary
        fstp dword ptr [ecx + 8]
        movsx edx, word ptr [esi + 2]
        mov temporary, edx
        fild temporary
        fstp dword ptr [ecx + 12]
        movsx edx, word ptr [esi + 4]
        mov dword ptr [ecx + 16], edx
        movsx edx, word ptr [esi + 6]
        mov dword ptr [ecx + 20], edx
    }
}

void copy_texture_words(void* output, const void* input, std::uint32_t bytes) {
    __asm {
        mov edi, output
        mov esi, input
        mov edx, bytes
        mov ecx, edx
        shr ecx, 2
        rep movsd
        mov ecx, edx
        and ecx, 3
        rep movsb
    }
}

}

// rend_ogl.dll 10030760, 1066 bytes. Keep native partial allocations and the bounded split worklist.
std::uint32_t __fastcall populate_ogl_split_resource_10030760(void* object, void*, void* input) {
    auto* initial = *reinterpret_cast<void* volatile*>(&input);
    const auto count = ogl_frame_field<std::uint32_t>(initial, 20);
    auto* surface = ogl_frame_field<void*>(initial, 12);
    const auto alpha = ogl_frame_field<std::uint8_t>(object, 0x110);
    const auto kind = ogl_frame_field<std::int32_t>(surface, 0);
    void* final_memory = object;
    ogl_frame_field<std::uint32_t>(object, 0x10c) = count;
    std::uint32_t internal;
    std::uint32_t external;
    if (map_ogl_named_resource_format_1002efe0(kind, alpha, &internal, &external) != 1) return 0;
    std::uint32_t allocation_word;
    void* regions = nullptr;
    if (ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&allocation_word), count * 28u + 4u) != 0) {
        const auto memory = *reinterpret_cast<volatile std::uint32_t*>(&allocation_word);
        if (memory != 0) {
            ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(memory), 0) = count;
            regions = reinterpret_cast<void*>(memory + 4u);
            if (static_cast<std::int32_t>(count - 1u) >= 0) {
                auto* current = static_cast<std::uint8_t*>(regions);
                for (std::uint32_t remaining = count; remaining != 0; --remaining, current += 28) {
                    ogl_frame_field<std::uint32_t>(current, 0) = 0;
                    ogl_frame_field<std::uint32_t>(current, 4) = 0;
                    ogl_frame_field<std::uint32_t>(current, 8) = 0;
                    ogl_frame_field<std::uint32_t>(current, 12) = 0;
                    ogl_frame_field<std::uint32_t>(current, 24) = 0;
                }
            }
        }
    }
    ogl_frame_field<void*>(object, 0x111) = regions;
    const auto allocated = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&allocation_word), 256);
    const auto scratch = *reinterpret_cast<volatile std::uint32_t*>(&allocation_word);
    regions = ogl_frame_field<void*>(object, 0x111);
    const auto textures = (0u - static_cast<std::uint32_t>(allocated != 0)) & scratch;
    ogl_frame_field<std::uint32_t>(object, 0x119) = textures;
    if (regions == nullptr || textures == 0) return 0;
    const auto first_count = ogl_frame_field<std::int32_t>(object, 0x10c);
    *reinterpret_cast<volatile std::uint32_t*>(&allocation_word) = 0;
    if (first_count > 0) {
        std::uint32_t region_offset = 0;
        std::uint32_t record_offset = 0;
        for (;;) {
            void* current_input;
            // The native input pointer reload follows both outer allocation callbacks.
            __asm {
                mov eax, dword ptr [ebp + 8]
                mov current_input, eax
            }
            auto* records = ogl_frame_field<std::uint8_t*>(current_input, 8);
            auto* record = records + record_offset;
            initialize_region(static_cast<std::uint8_t*>(regions) + region_offset, record);
            void* node_memory;
            void* node = nullptr;
            if (ogl_mem_allocate_10057d0e(&node_memory, 40) != 0) {
                node = *reinterpret_cast<void* volatile*>(&node_memory);
                if (node != nullptr) {
                    for (std::uint32_t offset = 0; offset != 40; offset += 4) ogl_frame_field<std::uint32_t>(node, offset) = 0;
                }
            }
            regions = ogl_frame_field<void*>(object, 0x111);
            ogl_frame_field<void*>(regions, region_offset + 24u) = node;
            if (node == nullptr) return 0;
            ogl_frame_field<std::int32_t>(node, 0) = ogl_frame_field<std::int16_t>(record, 0);
            region_offset += 28u;
            ogl_frame_field<std::int32_t>(node, 4) = ogl_frame_field<std::int16_t>(record, 2);
            ogl_frame_field<std::int32_t>(node, 8) = ogl_frame_field<std::int16_t>(record, 4);
            ogl_frame_field<std::int32_t>(node, 12) = ogl_frame_field<std::int16_t>(record, 6);
            ogl_frame_field<std::uint32_t>(node, 36) = 0;
            const auto next = *reinterpret_cast<volatile std::uint32_t*>(&allocation_word) + 1u;
            record_offset += 12u;
            const auto limit = ogl_frame_field<std::int32_t>(object, 0x10c);
            *reinterpret_cast<volatile std::uint32_t*>(&allocation_word) = next;
            if (static_cast<std::int32_t>(next) >= limit) break;
        }
    }
    struct Worklist { void* table; std::uint32_t rectangles[256]; volatile std::uint32_t pending; } work;
    static_assert(sizeof(Worklist) == 1032);
    static_assert(offsetof(Worklist, rectangles) == 4 && offsetof(Worklist, pending) == 1028);
    auto* rectangles = work.rectangles;
    ogl_frame_field<std::uint32_t>(rectangles, 0) = 0;
    *reinterpret_cast<void* volatile*>(&work.table) = ogl_named_resource_table_10066e50;
    const auto width = ogl_frame_field<std::uint32_t>(surface, 4);
    const auto height = ogl_frame_field<std::uint32_t>(surface, 8);
    ogl_frame_field<std::uint32_t>(rectangles, 4) = 0;
    ogl_frame_field<std::uint32_t>(rectangles, 8) = width;
    ogl_frame_field<std::uint32_t>(rectangles, 12) = height;
    work.pending = 1;
    do {
        const auto index = work.pending - 1u;
        const auto target = *reinterpret_cast<volatile std::uint32_t*>(&internal);
        work.pending = index;
        auto* rectangle = reinterpret_cast<std::uint8_t*>(rectangles) + (index << 4);
        const auto source = *reinterpret_cast<volatile std::uint32_t*>(&external);
        if (build_ogl_region_texture_10030b90(object, nullptr, surface, rectangle, static_cast<GLint>(target), source) != 1) {
            const auto columns = ogl_frame_field<std::int32_t>(rectangle, 8);
            if (columns < 2 && ogl_frame_field<std::int32_t>(rectangle, 12) < 2) return 0;
            const auto rows = ogl_frame_field<std::int32_t>(rectangle, 12);
            std::uint32_t x, y, first_width, first_height, second_x, second_y, second_width, second_height;
            if (rows > columns) {
                const auto exponent = lookup_ogl_named_resource_exponent_10010410(rows);
                const auto origin = ogl_frame_field<std::uint32_t>(rectangle, 4);
                const auto split = 1u << ((static_cast<std::uint32_t>(exponent) - 1u) & 31u);
                if (split_ogl_named_regions_y_10030eb0(object, nullptr, static_cast<std::int32_t>(origin + split)) != 1) return 0;
                y = ogl_frame_field<std::uint32_t>(rectangle, 4);
                x = ogl_frame_field<std::uint32_t>(rectangle, 0);
                first_width = ogl_frame_field<std::uint32_t>(rectangle, 8);
                const auto remainder = ogl_frame_field<std::uint32_t>(rectangle, 12);
                first_height = split;
                second_x = x; second_y = y + split; second_width = first_width; second_height = remainder - split;
            } else {
                const auto exponent = lookup_ogl_named_resource_exponent_10010410(columns);
                const auto origin = ogl_frame_field<std::uint32_t>(rectangle, 0);
                const auto split = 1u << ((static_cast<std::uint32_t>(exponent) - 1u) & 31u);
                if (split_ogl_named_regions_x_10030da0(object, nullptr, static_cast<std::int32_t>(origin + split)) != 1) return 0;
                x = ogl_frame_field<std::uint32_t>(rectangle, 0);
                y = ogl_frame_field<std::uint32_t>(rectangle, 4);
                first_height = ogl_frame_field<std::uint32_t>(rectangle, 12);
                const auto remainder = ogl_frame_field<std::uint32_t>(rectangle, 8);
                first_width = split;
                second_x = x + split; second_y = y; second_width = remainder - split; second_height = first_height;
            }
            auto position = work.pending;
            if (static_cast<std::int32_t>(position) >= 64) return 0;
            auto* first = reinterpret_cast<std::uint8_t*>(rectangles) + (position << 4);
            ogl_frame_field<std::uint32_t>(first, 0) = x;
            ogl_frame_field<std::uint32_t>(first, 4) = y;
            ogl_frame_field<std::uint32_t>(first, 8) = first_width;
            ogl_frame_field<std::uint32_t>(first, 12) = first_height;
            position = work.pending + 1u;
            work.pending = position;
            if (static_cast<std::int32_t>(position) >= 64) return 0;
            auto* second = reinterpret_cast<std::uint8_t*>(rectangles) + (position << 4);
            ogl_frame_field<std::uint32_t>(second, 0) = second_x;
            ogl_frame_field<std::uint32_t>(second, 4) = second_y;
            ogl_frame_field<std::uint32_t>(second, 8) = second_width;
            ogl_frame_field<std::uint32_t>(second, 12) = second_height;
            work.pending = work.pending + 1u;
        }
    } while (work.pending != 0);
    const auto bytes = ogl_frame_field<std::uint32_t>(object, 0x115) << 2;
    if (ogl_mem_allocate_10057d0e(&final_memory, bytes) == 0) return 0;
    auto* replacement = *reinterpret_cast<void* volatile*>(&final_memory);
    if (replacement == nullptr) return 0;
    const auto copy_bytes = ogl_frame_field<std::uint32_t>(object, 0x115) << 2;
    auto* previous = ogl_frame_field<void*>(object, 0x119);
    copy_texture_words(replacement, previous, copy_bytes);
    if (previous != nullptr) ogl_mem_free_10057d08(previous);
    ogl_frame_field<void*>(object, 0x119) = replacement;
    return ready_ogl_named_regions_10030d60(object);
}

}
