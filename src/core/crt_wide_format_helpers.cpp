#include "crt_wide_format_engine.h"
#include "crt_wide_output_native.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 006CF792..006CF7B1. Only AX determines failure.
void __cdecl crt_output_wide_character_006cf792(std::uint32_t volatile character, CrtStream* volatile stream, std::int32_t* volatile count) {
    const auto result = crt_put_wide_006d73a1(character, stream);
    auto* current = reinterpret_cast<volatile std::int32_t*>(count);
    if (result == 0xffff) *current |= -1;
    else *current = static_cast<std::int32_t>(std::uint32_t(*current) + 1u);
}
// Main 006CF7B2..006CF7E2.
void __cdecl crt_output_wide_repeated_006cf7b2(std::uint32_t volatile character, std::int32_t repetitions, CrtStream* volatile stream, std::int32_t* count) {
    if (repetitions <= 0) return;
    auto left = repetitions;
    auto* const current = reinterpret_cast<volatile std::int32_t*>(count);
    do {
        crt_output_wide_character_006cf792(character, stream, const_cast<std::int32_t*>(current));
        if (*current == -1) break;
        left = static_cast<std::int32_t>(std::uint32_t(left) - 1u);
    } while (left > 0);
}
// Main 006CF7E3..006CF81B.
void __cdecl crt_output_wide_span_006cf7e3(const std::uint16_t* text, std::int32_t length, CrtStream* volatile stream, std::int32_t* count) {
    if (length <= 0) return;
    auto* next = text;
    auto left = length;
    auto* const current = reinterpret_cast<volatile std::int32_t*>(count);
    do {
        const auto character = (std::uint32_t(left) & 0xffff0000u) | *reinterpret_cast<const volatile std::uint16_t*>(next);
        ++next;
        crt_output_wide_character_006cf792(character, stream, const_cast<std::int32_t*>(current));
        if (*current == -1) break;
        left = static_cast<std::int32_t>(std::uint32_t(left) - 1u);
    } while (left > 0);
}
// Main 006CF81C..006CF828. Advance before reading the argument.
std::uint32_t __cdecl crt_wide_format_argument32_006cf81c(const void** cursor) {
    auto* home = reinterpret_cast<const void* volatile*>(cursor);
    *home = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(*home) + 4u);
    return *reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(*home) - 4u);
}
// Main 006CF829..006CF838.
std::uint64_t __cdecl crt_wide_format_argument64_006cf829(const void** cursor) {
    auto* home = reinterpret_cast<const void* volatile*>(cursor);
    *home = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(*home) + 8u);
    const auto* words = reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(*home) - 8u);
    const auto low = words[0];
    const auto high = words[1];
    return (std::uint64_t(high) << 32) | low;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
