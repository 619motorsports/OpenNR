#include "../platform/ptr32.h"
#include "layout_text_control_internal.h"

#include "layout_bitmap_observer.h"
#include "layout_control_state.h"
#include "layout_multiline_events.h"
#include "view_tables.h"
#include "core/game_server_view_selection.h"
#include "view_manager_pump.h"

namespace nr2003::menus {
using nr2003::core::game_view_decimal_006c5ee8;
using pump_detail::field;

// Main [006000E0,006000EC), [006000F0,006000FC): keep the current child +08 tail.
__declspec(noinline) void __fastcall enable_layout_text_control_sprite_cursor_006000e0(void* sprite, void*) {
    field<std::uint8_t>(sprite, 0x89) = 1;
    reinterpret_cast<void(__thiscall*)(void*)>(field<void**>(sprite, 0)[2])(sprite);
}

__declspec(noinline) void __fastcall disable_layout_text_control_sprite_cursor_006000f0(void* sprite, void*) {
    field<std::uint8_t>(sprite, 0x89) = 0;
    reinterpret_cast<void(__thiscall*)(void*)>(field<void**>(sprite, 0)[2])(sprite);
}

// Outer +1C/+20 return flag bytes; +74 and +78 return different buffer pointers.
__declspec(noinline) std::uint8_t __fastcall layout_text_control_flag_ce_00602ad0(void* control, void*) {
    return field<std::uint8_t>(control, 0x1CE);
}

__declspec(noinline) std::uint8_t __fastcall layout_text_control_flag_cf_00602ae0(void* control, void*) {
    return field<std::uint8_t>(control, 0x1CF);
}

__declspec(noinline) char* __fastcall layout_text_control_text_00602af0(void* control, void*) {
    return field<char*>(control, 0x1BA);
}

__declspec(noinline) char* __fastcall layout_text_control_edit_text_00602b00(void* control, void*) {
    return field<char*>(control, 0x1BE);
}

// Shared +30/+34/+38 route through the receiver's current table, not selector 4's leaves.
__declspec(noinline) void __fastcall forward_layout_text_control_00602b10(void* control, void*, const char* text) {
    reinterpret_cast<void(__thiscall*)(void*, const char*)>(field<void**>(control, 0)[0x80 / 4])(control, text);
}

__declspec(noinline) char* __fastcall read_layout_text_control_00602b20(void* control, void*, char** out) {
    auto* text = reinterpret_cast<char*(__thiscall*)(void*)>(field<void**>(control, 0)[0x74 / 4])(control);
    *out = text;
    return text;
}

__declspec(noinline) std::int32_t __fastcall read_layout_text_control_number_00602b30(void* control, void*, std::int32_t* out) {
    auto* text = reinterpret_cast<char*(__thiscall*)(void*)>(field<void**>(control, 0)[0x74 / 4])(control);
    const auto value = game_view_decimal_006c5ee8(text);
    *out = value;
    return value;
}

__declspec(noinline) std::uint32_t __fastcall bind_layout_text_control_00602b50(void* control, void*, std::uint32_t view) {
    bind_layout_event_view_00609d10(control, nullptr, view);
    return register_layout_allocation_00609e60(control, nullptr);
}

// Main [00602BE0,00602C2A): test the found address or storage+count, not membership.
__declspec(noinline) std::uint8_t __fastcall layout_text_control_key_address_present_00602be0(void* control, void*, std::uint32_t key_word) {
    const auto key = static_cast<std::uint8_t>(key_word);
    const auto count = field<std::int32_t>(control, 0x291);
    auto* storage = field<std::uint8_t*>(control, 0x29D);
    for (std::int32_t i = 0; i < count; ++i) {
        if (storage[i] == key) return (storage + i) != nullptr ? 1u : 0u;
    }
    return (storage + count) != nullptr ? 1u : 0u;
}

// Main [00602C30,00602D01): append only when the lookup address is zero.
__declspec(noinline) std::uint32_t __fastcall seed_layout_text_control_key_00602c30(void* control, void*, std::uint32_t key_word) {
    const auto key = static_cast<std::uint8_t>(key_word);
    const auto count = field<std::int32_t>(control, 0x291);
    auto* storage = field<std::uint8_t*>(control, 0x29D);
    std::uint8_t* addr = nullptr;
    bool found = false;
    for (std::int32_t i = 0; i < count; ++i) {
        if (storage[i] == key) {
            addr = storage + i;
            found = true;
            break;
        }
    }
    if (!found) addr = storage + count;
    if (addr != nullptr) return nr::platform::ptr_to_u32(addr);

    auto cur_count = field<std::int32_t>(control, 0x291);
    const auto capacity = field<std::int32_t>(control, 0x295);
    if (cur_count >= capacity) {
        const auto new_cap = capacity + field<std::int32_t>(control, 0x299);
        void* new_buf = nullptr;
        if (!mem_allocate_005cfce4(&new_buf, static_cast<std::uint32_t>(new_cap))) return 0;
        field<std::int32_t>(control, 0x295) = new_cap;
        auto* dst = static_cast<std::uint8_t*>(new_buf);
        auto* src = field<std::uint8_t*>(control, 0x29D);
        for (std::int32_t i = 0; i < cur_count; ++i) {
            if (dst + i) dst[i] = src[i];
        }
        if (src) mem_free_005cfccc(src);
        field<std::uint8_t*>(control, 0x29D) = dst;
    }
    auto* buf = field<std::uint8_t*>(control, 0x29D);
    if (buf + cur_count) buf[cur_count] = key;
    field<std::int32_t>(control, 0x291) = cur_count + 1;
    return nr::platform::ptr_to_u32(buf + cur_count);
}

// Byte list descriptor: signed count/capacity/growth at +0/+4/+8, storage at +C.
// Main [00602D70,00602DAC): p1 is the out-home and EAX echoes it; p2 points to one key byte.
__declspec(noinline) std::uint8_t** __fastcall find_layout_text_control_key_00602d70(
    void* vec, void*, std::uint8_t** out, const std::uint8_t* key_ptr) {
    const auto count = field<std::int32_t>(vec, 0);
    auto* storage = field<std::uint8_t*>(vec, 0x0C);
    if (count > 0) {
        const auto key = *key_ptr;
        for (std::int32_t i = 0; i < count; ++i) {
            if (storage[i] == key) {
                *out = storage + i;
                return out;
            }
        }
    }
    *out = storage + count;
    return out;
}

// Main [00602DB0,00602E50): failure reports the old end through p1 without changing the descriptor.
__declspec(noinline) std::uint8_t** __fastcall append_layout_text_control_key_00602db0(
    void* vec, void*, std::uint8_t** out, const std::uint8_t* key_ptr) {
    const auto count = field<std::int32_t>(vec, 0);
    const auto capacity = field<std::int32_t>(vec, 4);
    if (count >= capacity) {
        const auto new_cap = capacity + field<std::int32_t>(vec, 8);
        void* new_buf = nullptr;
        if (!mem_allocate_005cfce4(&new_buf, static_cast<std::uint32_t>(new_cap))) {
            *out = field<std::uint8_t*>(vec, 0x0C) + count;
            return out;
        }
        field<std::int32_t>(vec, 4) = new_cap;
        auto* dst = static_cast<std::uint8_t*>(new_buf);
        auto* src = field<std::uint8_t*>(vec, 0x0C);
        for (std::int32_t i = 0; i < count; ++i) {
            if (dst + i) dst[i] = src[i];
        }
        if (src) mem_free_005cfccc(src);
        field<std::uint8_t*>(vec, 0x0C) = dst;
    }
    auto* buf = field<std::uint8_t*>(vec, 0x0C);
    if (buf + count) buf[count] = *key_ptr;
    field<std::int32_t>(vec, 0) = count + 1;
    *out = buf + count;
    return out;
}

// Main [00601970,00601BF0).
__declspec(noinline) void __fastcall configure_layout_text_control_00601970(void* control, void*) {
    apply_control_child_configuration_00609d40(control, nullptr);
    if (auto* child = *field<void**>(control, 0x27D)) {
        const auto color = field<std::uint32_t>(control, 0x281);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(field<void**>(child, 0)[0x78 / 4])(child, color);
    }

    // Space uses the second descriptor; all subsequent lookup calls use the first.
    std::uint8_t* found = nullptr;
    auto* second_vec = static_cast<std::uint8_t*>(control) + 0x2A1;
    const std::uint8_t space = 0x20;
    if (*find_layout_text_control_key_00602d70(second_vec, nullptr, &found, &space) == nullptr) {
        append_layout_text_control_key_00602db0(second_vec, nullptr, &found, &space);
    }

    auto* first_vec = static_cast<std::uint8_t*>(control) + 0x291;
    static constexpr std::uint8_t direct_keys[] = {0x21, 0x40, 0x23};
    for (const auto key : direct_keys) {
        if (*find_layout_text_control_key_00602d70(first_vec, nullptr, &found, &key) == nullptr) {
            append_layout_text_control_key_00602db0(first_vec, nullptr, &found, &key);
        }
    }

    static constexpr std::uint8_t present_keys[] = {
        0x24, 0x25, 0x5E, 0x26, 0x2A, 0x28, 0x29, 0x2E, 0x3A, 0x3B
    };
    for (const auto key : present_keys) {
        if (!layout_text_control_key_address_present_00602be0(control, nullptr, key)) {
            append_layout_text_control_key_00602db0(first_vec, nullptr, &found, &key);
        }
    }

    seed_layout_text_control_key_00602c30(control, nullptr, 0x3F);
}
} // namespace nr2003::menus
