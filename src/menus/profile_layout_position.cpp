#include "profile_layout.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 00609FB0..00609FDC.
__declspec(noinline) std::uint32_t __fastcall move_layout_resource_00609fb0(void* resource, void*, const std::uint32_t* point) {
    struct Capture { void* identity; void* table; std::uint32_t x, y, result; }; volatile Capture saved;
    field<std::uint32_t>(resource, 0x1A1) = field<std::uint32_t>(const_cast<std::uint32_t*>(point), 0);
    field<std::uint32_t>(resource, 0x1A5) = field<std::uint32_t>(const_cast<std::uint32_t*>(point), 4);
    saved.identity = field<void*>(resource, 0x12);
    if (saved.identity) {
        saved.table = field<void*>(saved.identity, 0);
        saved.y = field<std::uint32_t>(const_cast<std::uint32_t*>(point), 4);
        saved.x = field<std::uint32_t>(const_cast<std::uint32_t*>(point), 0);
        __asm {
            mov ecx, saved.identity
            mov edx, saved.table
            push saved.y
            push saved.x
            call dword ptr [edx+20h]
            mov saved.result, eax
        }
        return saved.result;
    }
    return reinterpret_cast<std::uint32_t>(point);
}

// NR2003.exe 0060D4D0..0060D66D.
__declspec(noinline) void __cdecl position_layout_0060d4d0(void* records, void*) {
    struct Capture { std::uint32_t cursor, base, current; }; volatile Capture saved;
    saved.base = reinterpret_cast<std::uint32_t>(records);
    auto scan = saved.base;
    do {
        if (!field<std::uint8_t>(reinterpret_cast<void*>(scan), 0x471)) break;
        scan += 0x471u;
    } while (scan);
    saved.cursor = saved.base;
    if (!field<std::uint8_t>(records, 0)) return;
    saved.current = saved.cursor;
    do {
        auto* record = reinterpret_cast<void*>(saved.current);
        if (field<std::int16_t>(record, 0x463) != -1) {
            std::uint32_t rectangle[4] = {};
            auto index = field<std::int16_t>(record, 0x461);
            std::uint32_t left = 0, top = 0, right = 0;
            if (index >= 0) {
                std::uint32_t base;
                __asm {
                    mov eax, dword ptr [ebp+8]
                    mov base, eax
                }
                auto* resource = field<void*>(reinterpret_cast<void*>(base + static_cast<std::uint32_t>(index) * 0x471u), 0x46D);
                if (resource) {
                    invoke<void>(resource, 0x64, rectangle);
                    right = field<std::uint32_t>(rectangle, 8);
                    top = field<std::uint32_t>(rectangle, 4);
                    left = field<std::uint32_t>(rectangle, 0);
                }
                saved.cursor = saved.current;
            } else {
                void* view;
                __asm {
                    mov eax, dword ptr [ebp+0Ch]
                    mov view, eax
                }
                auto* bounds = cached_view_rectangle_006137f0(view, nullptr);
                auto x = field<std::uint32_t>(bounds, 0);
                auto y = field<std::uint32_t>(bounds, 4);
                auto width = field<std::uint32_t>(bounds, 8);
                auto height = field<std::uint32_t>(bounds, 12);
                right = width - x + 1u - 1u;
                rectangle[3] = height - y + 1u - 1u;
                rectangle[0] = 0;
                rectangle[2] = right;
                rectangle[1] = 0;
            }
            auto anchor = static_cast<std::uint32_t>(static_cast<std::int32_t>(field<std::int16_t>(record, 0x463))) - 100u;
            std::uint32_t points[4][2];
            if (anchor <= 3u) {
                auto x = field<std::uint32_t>(record, 0x104);
                auto y = field<std::uint32_t>(record, 0x108);
                auto* point = points[anchor];
                point[0] = x + ((anchor & 1u) ? right : left);
                point[1] = y + ((anchor & 2u) ? field<std::uint32_t>(rectangle, 12) : top);
                auto* resource = field<void*>(record, 0x46D);
                move_layout_resource_00609fb0(resource, nullptr, point);
            }
        }
        auto next = field<std::uint8_t>(reinterpret_cast<void*>(saved.cursor), 0x471);
        if (!next) break;
        saved.cursor += 0x471u;
        if (!saved.cursor) break;
        saved.current = saved.cursor;
    } while (true);
}
}
