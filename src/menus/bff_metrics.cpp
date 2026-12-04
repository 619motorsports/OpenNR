#include "bff_metrics.h"
#include <intrin.h>

namespace nr2003::menus {

namespace {

inline std::int32_t ceil_quarter_advance(double value) {
    const auto scaled = static_cast<std::int32_t>(value * 4.0);
    std::int32_t result = scaled / 4;
    if ((scaled & 3) != 0) ++result;
    return result;
}

inline void* bff_bitmap(BffResource* resource) {
    return *reinterpret_cast<void**>(reinterpret_cast<std::uint8_t*>(resource) + 0x30);
}

} // namespace

// NR2003.exe 005FA480..005FA4B8.
std::int32_t __fastcall glyph_advance_005fa480(BffResource* resource, void*, std::uint32_t character) {
    BffGlyph glyph{};
    copy_bff_glyph_005fa1a0(resource, nullptr, &glyph, character);
    return ceil_quarter_advance(static_cast<double>(glyph.metric_06) + static_cast<double>(glyph.metric_02));
}

// NR2003.exe 005FA4C0..005FA4CF.
std::int32_t __fastcall byte_advance_005fa4c0(BffResource* object, void*, std::int8_t character) {
    return glyph_advance_005fa480(object, nullptr, static_cast<std::uint16_t>(static_cast<std::int16_t>(character)));
}

// NR2003.exe 005FA4D0..005FA618.
std::int32_t __fastcall text_width_005fa4d0(BffResource* resource, void*,
    const std::uint16_t* text, std::int32_t limit, std::uint32_t bitmap_extent) {
    float width = 0.0f;
    std::int32_t count = 0;
    const std::uint16_t* prev = nullptr;
    const std::uint16_t* cursor = text;

    while (cursor != nullptr && *cursor != 0) {
        if (limit != 0 && count >= limit) break;
        const std::uint16_t ch = *cursor;
        BffGlyph current_glyph{};
        copy_bff_glyph_005fa1a0(resource, nullptr, &current_glyph, ch);

        double width_acc = width;
        if (prev != nullptr) {
            const std::uint16_t prev_ch = *prev;
            BffGlyph prev_check{};
            copy_bff_glyph_005fa1a0(resource, nullptr, &prev_check, prev_ch);
            if (prev_check.pair_count != 0) {
                BffGlyph prev_glyph{};
                copy_bff_glyph_005fa1a0(resource, nullptr, &prev_glyph, prev_ch);
                const std::uint32_t pair_count = prev_glyph.pair_count;
                if (pair_count > 0) {
                    const auto* pair = static_cast<const std::uint8_t*>(prev_glyph.pairs);
                    for (std::uint32_t i = 0; i < pair_count; ++i) {
                        if (*reinterpret_cast<const std::uint16_t*>(pair) == ch) {
                            width_acc += *reinterpret_cast<const float*>(pair + 2);
                        }
                        pair += 6;
                    }
                    width = static_cast<float>(width_acc);
                }
            }
        }
        if (cursor != text) {
            width_acc += current_glyph.metric_02;
            width = static_cast<float>(width_acc);
        }

        void* bitmap = bff_bitmap(resource);
        if (static_cast<std::uint8_t>(bitmap_extent) != 0 && bitmap != nullptr && cursor[1] == 0) {
            using ExtentFn = std::uint32_t(__thiscall*)(void*, std::uint32_t);
            auto* vtable = *reinterpret_cast<const std::uintptr_t* const*>(bitmap);
            const std::uint32_t glyph_index = bff_glyph_index_005fa180(resource, nullptr, ch);
            const std::uint32_t extent = reinterpret_cast<ExtentFn>(vtable[3])(bff_bitmap(resource), glyph_index);
            width = static_cast<float>(
                static_cast<double>(static_cast<std::int64_t>(static_cast<std::uint64_t>(extent))) +
                static_cast<double>(width));
        } else {
            width = static_cast<float>(static_cast<double>(current_glyph.metric_06) + width_acc);
        }

        prev = cursor;
        ++cursor;
        ++count;
    }

    return ceil_quarter_advance(static_cast<double>(width));
}

// NR2003.exe 005FA620..005FA75A.
std::int32_t __fastcall text_position_005fa620(BffResource* resource, void*,
    const std::uint16_t* text, std::int32_t position) {
    if (position <= 0 || text == nullptr) return 0;

    float pen_x = 0.0f;
    std::int32_t index = 0;
    const std::uint16_t* prev = nullptr;
    const std::uint16_t* cursor = text;
    const double target = static_cast<double>(position);

    while (cursor != nullptr && *cursor != 0) {
        const std::uint16_t ch = *cursor;
        BffGlyph current_glyph{};
        copy_bff_glyph_005fa1a0(resource, nullptr, &current_glyph, ch);

        double pen_x_acc = pen_x;
        if (prev != nullptr) {
            const std::uint16_t prev_ch = *prev;
            BffGlyph prev_check{};
            copy_bff_glyph_005fa1a0(resource, nullptr, &prev_check, prev_ch);
            if (prev_check.pair_count != 0) {
                BffGlyph prev_glyph{};
                copy_bff_glyph_005fa1a0(resource, nullptr, &prev_glyph, prev_ch);
                const std::uint32_t pair_count = prev_glyph.pair_count;
                if (pair_count > 0) {
                    const auto* pair = static_cast<const std::uint8_t*>(prev_glyph.pairs);
                    for (std::uint32_t i = 0; i < pair_count; ++i) {
                        if (*reinterpret_cast<const std::uint16_t*>(pair) == ch) {
                            pen_x_acc += *reinterpret_cast<const float*>(pair + 2);
                        }
                        pair += 6;
                    }
                }
            }
        }

        if (pen_x_acc <= target) {
            const double glyph_end = static_cast<double>(current_glyph.metric_06) +
                static_cast<double>(current_glyph.metric_02) + pen_x_acc;
            if (target < glyph_end) {
                const double dist_left = target - pen_x_acc;
                const double dist_right = glyph_end - target;
                return (dist_right < dist_left) ? (index + 1) : index;
            }
        }

        if (cursor != text) {
            pen_x_acc += current_glyph.metric_02;
        }
        pen_x = static_cast<float>(static_cast<double>(current_glyph.metric_06) + pen_x_acc);
        prev = cursor;
        ++cursor;
        ++index;
    }

    return index;
}

// Main 005FAA60..005FAA85 captures both public homes before the first output store.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) void __cdecl widen_font_bytes_005faa60(std::uint16_t*, const std::uint8_t*) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word input = homes[1];
    Word output = homes[0];
    auto value = *reinterpret_cast<const volatile std::uint8_t*>(input);
    if (value != 0) {
        do {
            *reinterpret_cast<volatile std::uint16_t*>(output) = value;
            value = *reinterpret_cast<const volatile std::uint8_t*>(input + 1u);
            output += 2u;
            ++input;
        } while (value != 0);
    }
    *reinterpret_cast<volatile std::uint16_t*>(output) = 0;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

std::int32_t __fastcall byte_text_position_005fa760(BffResource* object, void*, const char* text, std::int32_t position) {
    std::uint16_t wide[4096];
    if (text == nullptr) return 0;
    widen_font_bytes_005faa60(wide, reinterpret_cast<const std::uint8_t*>(text));
    return text_position_005fa620(object, nullptr, wide, position);
}

std::int32_t __fastcall byte_text_width_005fa7b0(BffResource* object, void*, const char* text,
    std::int32_t limit, std::uint32_t bitmap_extent) {
    std::uint16_t wide[4096];
    if (text == nullptr) return 0;
    widen_font_bytes_005faa60(wide, reinterpret_cast<const std::uint8_t*>(text));
    return text_width_005fa4d0(object, nullptr, wide, limit, bitmap_extent);
}

} // namespace nr2003::menus
