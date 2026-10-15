#include "ogl_named_resource_regions.h"

namespace nr::graphics {

// rend_ogl.dll 10030D60, 64 bytes. The count and region-array pointer remain captured throughout the scan.
std::uint32_t __fastcall ready_ogl_named_regions_10030d60(void* object) {
    const auto count = ogl_frame_field<std::int32_t>(object, 0x10c);
    if (count <= 0) return 1;
    auto cursor = reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(object, 0x111)) + 24u;
    std::uint32_t index = 0;
    do {
        auto* region = ogl_frame_field<void*>(reinterpret_cast<void*>(cursor), 0);
        while (region != nullptr) {
            if (ogl_frame_field<std::uint32_t>(region, 0x20) == 0) return 0;
            region = ogl_frame_field<void*>(region, 0x24);
        }
        ++index;
        cursor += 28u;
    } while (static_cast<std::int32_t>(index) < count);
    return 1;
}

// rend_ogl.dll 10030DA0, 263 bytes. The allocation output reuses the incoming split-coordinate word.
std::uint32_t __fastcall split_ogl_named_regions_x_10030da0(void* object, void*, std::int32_t cut) {
    if (ogl_frame_field<std::int32_t>(object, 0x10c) <= 0) return 1;
    const auto boundary = *reinterpret_cast<volatile std::int32_t*>(&cut);
    std::uint32_t index = 0;
    std::uint32_t offset = 0;
    std::int32_t live_count;
    do {
        auto* regions = ogl_frame_field<void*>(object, 0x111);
        auto* region = ogl_frame_field<void*>(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(regions) + offset + 24u), 0);
        while (region != nullptr) {
            if (ogl_frame_field<std::uint32_t>(region, 0x20) == 0) {
                const auto x = ogl_frame_field<std::uint32_t>(region, 0);
                if (static_cast<std::int32_t>(x) < boundary) {
                    const auto width = ogl_frame_field<std::uint32_t>(region, 8);
                    if (static_cast<std::int32_t>(x + width) > boundary) {
                        if (ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&cut), 40) == 0) return 0;
                        auto* created = reinterpret_cast<void*>(*reinterpret_cast<volatile std::uint32_t*>(&cut));
                        if (created == nullptr) return 0;
                        const auto y = ogl_frame_field<std::uint32_t>(region, 4);
                        const auto old_x = ogl_frame_field<std::uint32_t>(region, 0);
                        for (std::uint32_t field = 0; field != 40; field += 4)
                            ogl_frame_field<std::uint32_t>(created, field) = 0;
                        ogl_frame_field<std::uint32_t>(created, 4) = y;
                        const auto old_width = ogl_frame_field<std::uint32_t>(region, 8);
                        const auto right_width = old_x - static_cast<std::uint32_t>(boundary) + old_width;
                        const auto height = ogl_frame_field<std::uint32_t>(region, 12);
                        ogl_frame_field<std::uint32_t>(created, 0) = static_cast<std::uint32_t>(boundary);
                        ogl_frame_field<std::uint32_t>(created, 8) = right_width;
                        ogl_frame_field<std::uint32_t>(region, 8) = old_width - right_width;
                        auto* next = ogl_frame_field<void*>(region, 0x24);
                        ogl_frame_field<void*>(created, 0x24) = next;
                        ogl_frame_field<void*>(region, 0x24) = created;
                        ogl_frame_field<std::uint32_t>(created, 12) = height;
                        region = created;
                    }
                }
            }
            region = ogl_frame_field<void*>(region, 0x24);
        }
        live_count = ogl_frame_field<std::int32_t>(object, 0x10c);
        ++index;
        offset += 28u;
    } while (static_cast<std::int32_t>(index) < live_count);
    return 1;
}

// rend_ogl.dll 10030EB0, 258 bytes. The native y split links the old node before the new node.
std::uint32_t __fastcall split_ogl_named_regions_y_10030eb0(void* object, void*, std::int32_t cut) {
    if (ogl_frame_field<std::int32_t>(object, 0x10c) <= 0) return 1;
    const auto boundary = *reinterpret_cast<volatile std::int32_t*>(&cut);
    std::uint32_t index = 0;
    std::uint32_t offset = 0;
    std::int32_t live_count;
    do {
        auto* regions = ogl_frame_field<void*>(object, 0x111);
        auto* region = ogl_frame_field<void*>(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(regions) + offset + 24u), 0);
        while (region != nullptr) {
            if (ogl_frame_field<std::uint32_t>(region, 0x20) == 0) {
                const auto y = ogl_frame_field<std::uint32_t>(region, 4);
                if (static_cast<std::int32_t>(y) < boundary) {
                    const auto height = ogl_frame_field<std::uint32_t>(region, 12);
                    if (static_cast<std::int32_t>(y + height) > boundary) {
                        if (ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&cut), 40) == 0) return 0;
                        auto* created = reinterpret_cast<void*>(*reinterpret_cast<volatile std::uint32_t*>(&cut));
                        if (created == nullptr) return 0;
                        const auto width = ogl_frame_field<std::uint32_t>(region, 8);
                        const auto x = ogl_frame_field<std::uint32_t>(region, 0);
                        for (std::uint32_t field = 0; field != 40; field += 4)
                            ogl_frame_field<std::uint32_t>(created, field) = 0;
                        ogl_frame_field<std::uint32_t>(created, 8) = width;
                        const auto old_y = ogl_frame_field<std::uint32_t>(region, 4);
                        ogl_frame_field<std::uint32_t>(created, 0) = x;
                        const auto old_height = ogl_frame_field<std::uint32_t>(region, 12);
                        ogl_frame_field<std::uint32_t>(created, 4) = static_cast<std::uint32_t>(boundary);
                        const auto bottom_height = old_y - static_cast<std::uint32_t>(boundary) + old_height;
                        ogl_frame_field<std::uint32_t>(created, 12) = bottom_height;
                        ogl_frame_field<std::uint32_t>(region, 12) = old_height - bottom_height;
                        auto* next = ogl_frame_field<void*>(region, 0x24);
                        ogl_frame_field<void*>(region, 0x24) = created;
                        ogl_frame_field<void*>(created, 0x24) = next;
                        region = created;
                    }
                }
            }
            region = ogl_frame_field<void*>(region, 0x24);
        }
        live_count = ogl_frame_field<std::int32_t>(object, 0x10c);
        ++index;
        offset += 28u;
    } while (static_cast<std::int32_t>(index) < live_count);
    return 1;
}

}
