#include "../platform/ptr32.h"
#include "layout_file_list_animation.h"
#include "core/task_clock_math.h"
#include "physics/track_coordinates.h"
#include <intrin.h>
namespace nr2003::menus {
// Main 00606A30..00606C95. Advance file-list slide animation, update clip rectangle, and notify observer.
std::uint32_t __fastcall advance_file_list_visibility_00606a30(void* control, void*, std::uint32_t ticks) {
    using Word = std::uint32_t;
    auto* const base = static_cast<std::uint8_t*>(control);
    auto* const child = *reinterpret_cast<std::uint8_t* const volatile*>(base + 0x12u);
    if (!child || *reinterpret_cast<const volatile std::uint8_t*>(base + 0x1D4u) == 0u) return 0u;

    bool finished = false;
    if (*reinterpret_cast<const volatile std::uint8_t*>(base + 0x1D7u) != 0u) {
        *reinterpret_cast<volatile Word*>(base + 0x1C3u) = *reinterpret_cast<const volatile Word*>(child + 0x08u);
        *reinterpret_cast<volatile Word*>(base + 0x1C7u) = *reinterpret_cast<const volatile Word*>(child + 0x0Cu);
        *reinterpret_cast<volatile Word*>(base + 0x1CBu) = *reinterpret_cast<const volatile Word*>(child + 0x10u);
        *reinterpret_cast<volatile Word*>(base + 0x1CFu) = *reinterpret_cast<const volatile Word*>(child + 0x14u);
        *reinterpret_cast<volatile std::uint8_t*>(base + 0x1D7u) = 0u;
    }

    Word steps = ticks > 0x48u ? 0x48u : ticks;
    bool stepped = false;
    if (steps == 0u) return 0u;

    using ObserverNotify = void (__thiscall*)(void*, std::uint32_t);
    if (*reinterpret_cast<const volatile std::uint8_t*>(base + 0x1D6u) != 0u) {
        auto* const observer = *reinterpret_cast<void* const volatile*>(base + 0x1D8u);
        *reinterpret_cast<volatile std::uint8_t*>(base + 0x1D6u) = 0u;
        if (observer) {
            const Word direction = *reinterpret_cast<const volatile std::uint8_t*>(base + 0x1D5u);
            auto* const table = *reinterpret_cast<void* const volatile* const volatile*>(observer);
            reinterpret_cast<ObserverNotify>(table[0])(observer, direction);
        }
    }

    do {
        const auto active = *reinterpret_cast<const volatile std::uint8_t*>(base + 0x1D4u);
        --steps;
        if (active == 0u) break;
        stepped = true;
        if (*reinterpret_cast<const volatile std::uint8_t*>(base + 0x1D5u) == 0u) {
            float progress = *reinterpret_cast<const volatile float*>(base + 0x1BFu);
            if (progress < file_list_animation_low_006f9758) {
                const double factor = static_cast<double>(progress) / file_list_animation_low_006f9758;
                progress = static_cast<float>(
                    factor * (static_cast<double>(file_list_animation_bias_006f975c) - file_list_animation_step_006f9754) +
                    progress + file_list_animation_step_006f9754);
            } else if (progress < file_list_animation_high_006f9760) {
                progress = static_cast<float>(static_cast<double>(file_list_animation_bias_006f975c) + progress);
            } else {
                const double factor =
                    (static_cast<double>(nr::physics::track_one_006e97d8) - progress) /
                    (static_cast<double>(nr::physics::track_one_006e97d8) - file_list_animation_high_006f9760);
                progress = static_cast<float>(
                    factor * (static_cast<double>(file_list_animation_bias_006f975c) - file_list_animation_step_006f9754) +
                    progress + file_list_animation_step_006f9754);
            }
            *reinterpret_cast<volatile float*>(base + 0x1BFu) = progress;
            if (!(progress < nr::physics::track_one_006e97d8)) {
                *reinterpret_cast<volatile float*>(base + 0x1BFu) = 1.0f;
                *reinterpret_cast<volatile std::uint8_t*>(base + 0x1D4u) = 0u;
                finished = true;
            }
        } else {
            *reinterpret_cast<volatile Word*>(base + 0x1BFu) = 0u;
            *reinterpret_cast<volatile std::uint8_t*>(base + 0x1D4u) = 0u;
            finished = true;
        }
    } while (steps != 0u);

    using MoveChild = void (__thiscall*)(void*, std::int32_t, std::int32_t);
    if (finished) {
        auto* const observer = *reinterpret_cast<void* const volatile*>(base + 0x1D8u);
        if (observer) {
            const Word direction = *reinterpret_cast<const volatile std::uint8_t*>(base + 0x1D5u);
            auto* const table = *reinterpret_cast<void* const volatile* const volatile*>(observer);
            reinterpret_cast<ObserverNotify>(table[1])(observer, direction);
        }
        auto* const list_slot = *reinterpret_cast<void* const volatile*>(base + 0x1B7u);
        *reinterpret_cast<volatile std::uint8_t*>(child + 0x29u) = 0u;
        clip_row_list_children_00605d60(*static_cast<void* const volatile*>(list_slot), nullptr, nullptr);
        const auto saved_left = *reinterpret_cast<const volatile std::int32_t*>(base + 0x1C3u);
        const auto saved_top = *reinterpret_cast<const volatile std::int32_t*>(base + 0x1C7u);
        auto* const table = *reinterpret_cast<void* const volatile* const volatile*>(child);
        reinterpret_cast<MoveChild>(table[0x1Cu / 4u])(child, saved_left, saved_top);
        return 1u;
    }

    if (!stepped) return 0u;

    const auto saved_top = *reinterpret_cast<const volatile std::int32_t*>(base + 0x1C7u);
    const auto saved_bottom = *reinterpret_cast<const volatile std::int32_t*>(base + 0x1CFu);
    const std::int32_t height_delta = saved_bottom - saved_top;
    const double progress = static_cast<double>(*reinterpret_cast<const volatile float*>(base + 0x1BFu));
    const std::int32_t next_top = static_cast<std::int32_t>(
        (progress - nr::physics::track_one_006e97d8) * static_cast<double>(height_delta) +
        static_cast<double>(saved_top));
    if (next_top == *reinterpret_cast<const volatile std::int32_t*>(child + 0x0Cu)) return 0u;

    const auto saved_left = *reinterpret_cast<const volatile std::int32_t*>(base + 0x1C3u);
    auto* const table = *reinterpret_cast<void* const volatile* const volatile*>(child);
    reinterpret_cast<MoveChild>(table[0x1Cu / 4u])(child, saved_left, next_top);

    const auto saved_right = *reinterpret_cast<const volatile std::int32_t*>(base + 0x1CBu);
    const std::int32_t clip_bottom = height_delta + next_top;
    *reinterpret_cast<volatile std::uint8_t*>(child + 0x29u) = 1u;
    *reinterpret_cast<volatile std::int32_t*>(child + 0x19u) = saved_left;
    *reinterpret_cast<volatile std::int32_t*>(child + 0x1Du) = saved_top;
    *reinterpret_cast<volatile std::int32_t*>(child + 0x21u) = saved_right;
    *reinterpret_cast<volatile std::int32_t*>(child + 0x25u) = clip_bottom;

    const Word clip_rect[4] = {
        static_cast<Word>(saved_left),
        static_cast<Word>(saved_top),
        static_cast<Word>(saved_right),
        static_cast<Word>(clip_bottom),
    };
    auto* const list_slot = *reinterpret_cast<void* const volatile*>(base + 0x1B7u);
    clip_row_list_children_00605d60(*static_cast<void* const volatile*>(list_slot), nullptr, clip_rect);
    return 1u;
}
// Main 00605D60..00605DBD. Each rectangle word is read after the preceding child store.
__declspec(noinline) std::uint32_t __fastcall clip_row_list_children_00605d60(void* list, void*, const std::uint32_t*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(list);
    Word result = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
    Word cursor = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
    const Word end = cursor + result * 4u;
    if (cursor == end) return result;
    const Word rectangle = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    do {
        result = *reinterpret_cast<const volatile Word*>(cursor);
        if (rectangle) {
            *reinterpret_cast<volatile std::uint8_t*>(result + 0x29u) = 1;
            const Word left = *reinterpret_cast<const volatile Word*>(rectangle);
            *reinterpret_cast<volatile Word*>(result + 0x19u) = left;
            const Word top = *reinterpret_cast<const volatile Word*>(rectangle + 4u);
            *reinterpret_cast<volatile Word*>(result + 0x1Du) = top;
            const Word right = *reinterpret_cast<const volatile Word*>(rectangle + 8u);
            *reinterpret_cast<volatile Word*>(result + 0x21u) = right;
            const Word bottom = *reinterpret_cast<const volatile Word*>(rectangle + 0xCu);
            *reinterpret_cast<volatile Word*>(result + 0x25u) = bottom;
        } else {
            *reinterpret_cast<volatile std::uint8_t*>(result + 0x29u) = 0;
        }
        cursor += 4u;
    } while (cursor != end);
    return result;
}
}
