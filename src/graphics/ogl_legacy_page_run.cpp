#include "ogl_legacy_blocks.h"

namespace nr::graphics {
// rend_ogl.dll 100613A5, 292 bytes. All scans use the actual page prefix.
void* __cdecl allocate_ogl_legacy_page_100613a5(void* page, std::uint32_t available, std::uint32_t requested) {
    const auto base = reinterpret_cast<std::uintptr_t>(page);
    const auto cached = ogl_heap_field<std::uint32_t>(page, 4);
    const auto original = ogl_heap_field<std::uintptr_t>(page, 0);
    const auto limit = base + 0xf8;
    const auto payload = [base](std::uintptr_t marker) -> void* {
        return reinterpret_cast<void*>(((marker + 8) << 4) - base * 15);
    };
    if (cached >= requested) {
        ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(original), 0) = static_cast<std::uint8_t>(requested);
        if (original + requested < limit) {
            ogl_heap_field<std::uintptr_t>(page, 0) += requested;
            ogl_heap_field<std::uint32_t>(page, 4) -= requested;
        } else {
            ogl_heap_field<std::uint32_t>(page, 4) &= 0;
            ogl_heap_field<std::uintptr_t>(page, 0) = base + 8;
        }
        return payload(original);
    }
    auto scan = original;
    if (ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(original + cached), 0)) scan = original + cached;
    while (scan + requested < limit) {
        const auto tag = ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(scan), 0);
        if (tag) { scan += tag; continue; }
        std::uint32_t run = 1;
        auto next = scan + 1;
        while (!ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(next), 0)) { ++next; ++run; }
        if (run >= requested) {
            if (scan + requested < limit) {
                ogl_heap_field<std::uintptr_t>(page, 0) = scan + requested;
                ogl_heap_field<std::uint32_t>(page, 4) = run - requested;
            } else {
                ogl_heap_field<std::uint32_t>(page, 4) &= 0;
                ogl_heap_field<std::uintptr_t>(page, 0) = base + 8;
            }
            ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(scan), 0) = static_cast<std::uint8_t>(requested);
            return payload(scan);
        }
        if (scan == original) ogl_heap_field<std::uint32_t>(page, 4) = run;
        else { available -= run; if (available < requested) return nullptr; }
        scan = next;
    }
    scan = base + 8;
    for (;;) {
        if (scan >= original || scan + requested >= limit) return nullptr;
        const auto tag = ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(scan), 0);
        if (tag) { scan += tag; continue; }
        std::uint32_t run = 1;
        auto next = scan + 1;
        while (!ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(next), 0)) { ++next; ++run; }
        if (run >= requested) {
            if (scan + requested < limit) {
                ogl_heap_field<std::uintptr_t>(page, 0) = scan + requested;
                ogl_heap_field<std::uint32_t>(page, 4) = run - requested;
            } else {
                ogl_heap_field<std::uint32_t>(page, 4) &= 0;
                ogl_heap_field<std::uintptr_t>(page, 0) = base + 8;
            }
            ogl_heap_field<std::uint8_t>(reinterpret_cast<void*>(scan), 0) = static_cast<std::uint8_t>(requested);
            return payload(scan);
        }
        available -= run;
        if (available < requested) return nullptr;
        scan = next;
    }
}
}
