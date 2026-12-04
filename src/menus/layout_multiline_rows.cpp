#include "layout_multiline.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FCCA0..005FCCBF.
std::uint32_t __fastcall normalize_multiline_scroll_005fcca0(void* sprite, void*) {
    using InvalidateFn = std::uint32_t (__fastcall*)(void*, void*);

    const std::uint32_t visible = field<std::uint32_t>(sprite, 0x6B);
    const std::uint32_t count = field<std::uint32_t>(sprite, 0x67);
    if (static_cast<std::int32_t>(count) > static_cast<std::int32_t>(visible)) {
        const std::uint32_t first = field<std::uint32_t>(sprite, 0x63) - visible;
        field<std::uint32_t>(sprite, 0x5F) = static_cast<std::int32_t>(first) < 0 ? 0u : first;
    } else {
        field<std::uint32_t>(sprite, 0x5F) = 0;
    }

    auto* const vtable = *static_cast<void* const* const*>(sprite);
    return reinterpret_cast<InvalidateFn>(vtable[0x08 / 4])(sprite, nullptr);
}

// NR2003.exe 005FCCC0..005FCCC3.
std::uint32_t __fastcall multiline_row_count_005fccc0(void* sprite, void*) {
    return field<std::uint32_t>(sprite, 0x67);
}

// NR2003.exe 005FCCD0..005FCCD3.
std::uint32_t __fastcall multiline_scroll_row_005fccd0(void* sprite, void*) {
    return field<std::uint32_t>(sprite, 0x5F);
}

// NR2003.exe 005FCEE0..005FCF56.
std::uint32_t __fastcall clear_multiline_rows_005fcee0(void* sprite, void*) {
    std::uint32_t count = field<std::uint32_t>(sprite, 0x47);
    field<std::uint32_t>(sprite, 0x5B) = 0;
    field<std::uint32_t>(sprite, 0x57) = 0;
    field<std::uint32_t>(sprite, 0x67) = 0;
    field<std::uint32_t>(sprite, 0x63) = 0;
    field<std::uint32_t>(sprite, 0x5F) = 0;

    while (static_cast<std::int32_t>(count) > 0) {
        auto** const rows = field<void**>(sprite, 0x53);
        void* const node = rows[0];
        if (node != nullptr) {
            void* const text = field<void*>(node, 0);
            if (text != nullptr) {
                mem_free_005cfccc(text);
            }
            mem_free_005cfccc(node);
        }

        count = field<std::uint32_t>(sprite, 0x47);
        if (count != 0) {
            for (std::uint32_t i = 1; i < count; ++i) {
                rows[i - 1] = rows[i];
            }
            field<std::uint32_t>(sprite, 0x47) = count - 1u;
        }
        count = field<std::uint32_t>(sprite, 0x47);
    }

    return normalize_multiline_scroll_005fcca0(sprite, nullptr);
}
}
