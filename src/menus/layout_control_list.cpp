#include "layout_control_list.h"

namespace nr2003::menus {
using pump_detail::field;

// Main 0060D160..0060D16C.
__declspec(noinline) std::uint32_t __fastcall set_control_list_parameter_0060d160(void* control, void*, std::uint32_t parameter) {
    const auto value = static_cast<volatile std::uint32_t&>(parameter);
    field<std::uint32_t>(control, 0x1C6) = value;
    return value;
}

// Main 0060D170..0060D241 replaces only AL in the computed return address.
__declspec(noinline) std::uint32_t __fastcall append_control_list_value_0060d170(void* control, void*, std::uint32_t value) {
    const auto count = field<std::int32_t>(control, 0x1CA);
    const auto capacity = field<std::int32_t>(control, 0x1CE);
    bool append = true;
    if (count >= capacity) {
        const auto growth = field<std::uint32_t>(control, 0x1D2);
        void* volatile output = nullptr;
        const auto next_capacity = static_cast<std::uint32_t>(capacity) + growth;
        if (!mem_allocate_005cfce4(const_cast<void**>(&output), next_capacity * 4u)) {
            append = false;
        } else {
            field<std::uint32_t>(control, 0x1CE) = next_capacity;
            for (std::int32_t index = 0; index < count; ++index) {
                const auto destination = reinterpret_cast<std::uintptr_t>(output) + static_cast<std::uint32_t>(index) * 4u;
                if (destination) {
                    const auto source = field<std::uintptr_t>(control, 0x1D6);
                    const auto copied = field<std::uint32_t>(reinterpret_cast<void*>(source), static_cast<std::uint32_t>(index) * 4u);
                    *reinterpret_cast<volatile std::uint32_t*>(destination) = copied;
                }
            }
            auto* old = field<void*>(control, 0x1D6);
            if (old) mem_free_005cfccc(old);
            field<void*>(control, 0x1D6) = output;
        }
    }
    const auto data = field<std::uintptr_t>(control, 0x1D6);
    const auto position = data + static_cast<std::uint32_t>(count) * 4u;
    if (append) {
        if (position) *reinterpret_cast<volatile std::uint32_t*>(position) = static_cast<volatile std::uint32_t&>(value);
        field<std::uint32_t>(control, 0x1CA) = static_cast<std::uint32_t>(count) + 1u;
    }
    const auto current_count = field<std::uint32_t>(control, 0x1CA);
    const auto current_data = field<std::uintptr_t>(control, 0x1D6);
    const auto end = current_data + current_count * 4u;
    return (position & 0xFFFFFF00u) | static_cast<std::uint32_t>(position != end);
}

// Main 0060D250..0060D2C6 copies successors forward, including overlapping storage.
__declspec(noinline) std::uint32_t __fastcall remove_control_list_value_0060d250(void* control, void*, std::uint32_t value) {
    const auto count = field<std::int32_t>(control, 0x1CA);
    std::uintptr_t selected = 0;
    bool found = false;
    if (count > 0) {
        const auto data = field<std::uintptr_t>(control, 0x1D6);
        const auto wanted = static_cast<volatile std::uint32_t&>(value);
        for (std::int32_t index = 0; index < count; ++index) {
            if (field<std::uint32_t>(reinterpret_cast<void*>(data), static_cast<std::uint32_t>(index) * 4u) == wanted) {
                selected = data + static_cast<std::uint32_t>(index) * 4u;
                found = true;
                break;
            }
        }
    }
    if (!found) {
        selected = field<std::uintptr_t>(control, 0x1D6) + static_cast<std::uint32_t>(count) * 4u;
    }
    const auto current_count = field<std::uint32_t>(control, 0x1CA);
    const auto data = field<std::uintptr_t>(control, 0x1D6);
    const auto end = data + current_count * 4u;
    std::uintptr_t result = data;
    if (selected != end) {
        const auto remaining = field<std::uint32_t>(control, 0x1CA);
        if (remaining) {
            const auto limit = data + remaining * 4u;
            result = selected + 4u;
            if (result != limit) {
                do {
                    const auto copied = *reinterpret_cast<const volatile std::uint32_t*>(result);
                    *reinterpret_cast<volatile std::uint32_t*>(result - 4u) = copied;
                    result += 4u;
                } while (result != limit);
            }
            field<std::uint32_t>(control, 0x1CA) = remaining - 1u;
        }
    }
    return result;
}
}
