#include "background_snapshot_compare.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
namespace {
using U = std::uint32_t;
#pragma pack(push, 1)
template<class T> struct Cell { volatile T value; };
#pragma pack(pop)
template<class T = U> T load(const void* p, U offset = 0) {
    return reinterpret_cast<const Cell<T>*>(reinterpret_cast<U>(p) + offset)->value;
}
U low(U raw, U value) { return (raw & 0xffffff00u) | value; }

U options(const void* left, const void* right) {
    const auto first_left = load(left);
    U raw = load(right) ^ first_left;
    if (raw & 0xffffu) return low(raw, 0);
    const auto right_two = load<std::uint8_t>(right, 2);
    raw = low(raw, load<std::uint8_t>(left, 2));
    if (right_two != (raw & 255u)) return low(raw, 0);
    raw = low(raw, load<std::uint8_t>(left, 3));
    if ((raw & 255u) != load<std::uint8_t>(right, 3)) return low(raw, 0);
    const auto left_four = load(left, 4);
    const auto right_four = load(right, 4);
    const auto four_xor = left_four ^ right_four;
    if (four_xor & 0xfe00u) return low(raw, 0);
    raw = low(raw, load<std::uint8_t>(left, 6));
    raw = low(raw, (raw & 255u) ^ load<std::uint8_t>(right, 6));
    if ((raw & 255u) & 0x7fu) return low(raw, 0);
    if (four_xor & 0x3f800000u) return low(raw, 0);
    raw = load(left, 8);
    const auto right_eight = load(right, 8);
    const auto eight_xor = raw ^ right_eight;
    if (eight_xor & 0x7fu) return low(raw, 0);
    if (four_xor & 0x1fcu) return low(raw, 0);
    if (eight_xor & 0x800u) return low(raw, 0);
    if (four_xor & 1u) return low(raw, 0);
    if (eight_xor & 0x80000u) return low(raw, 0);
    if (eight_xor & 0x20000000u) return low(raw, 0);
    if (eight_xor & 0x100000u) return low(raw, 0);
    if (four_xor & 2u) return low(raw, 0);
    if (eight_xor & 0x200000u) return low(raw, 0);
    if (eight_xor & 0x200u) return low(raw, 0);
    if (eight_xor & 0x400u) return low(raw, 0);
    const auto left_ten = load<std::uint8_t>(left, 10);
    if ((left_ten ^ load<std::uint8_t>(right, 10)) & 1u) return low(raw, 0);
    if (eight_xor & 0x180u) return low(raw, 0);
    if (eight_xor & 0x60000u) return low(raw, 0);
    if (eight_xor & 0xc00000u) return low(raw, 0);
    if (eight_xor & 0xf000u) return low(raw, 0);
    raw ^= right_eight;
    if (raw & 0x2000000u) return low(raw, 0);
    raw = load(left, 16);
    if (raw != load(right, 16)) return low(raw, 0);
    const auto left_twenty = load(left, 20);
    raw = load(right, 20);
    return low(raw, left_twenty == raw ? 1u : 0u);
}

U string_compare(const void* first, const void* second) {
    U a = reinterpret_cast<U>(first), b = reinterpret_cast<U>(second);
    for (;;) {
        auto left = load<std::uint8_t>(reinterpret_cast<void*>(a));
        auto right = load<std::uint8_t>(reinterpret_cast<void*>(b));
        if (left != right) return left < right ? 0xffffffffu : 1u;
        if (!left) return 0;
        left = load<std::uint8_t>(reinterpret_cast<void*>(a), 1);
        right = load<std::uint8_t>(reinterpret_cast<void*>(b), 1);
        if (left != right) return left < right ? 0xffffffffu : 1u;
        a += 2;
        b += 2;
        if (!left) return 0;
    }
}

U __cdecl matches(void* left, const void* right, volatile U* frame) {
    U raw = string_compare(left, right);
    if (raw) return low(raw, 0);
    raw = string_compare(reinterpret_cast<void*>(reinterpret_cast<U>(left) + 0x20u),
                         reinterpret_cast<void*>(reinterpret_cast<U>(right) + 0x20u));
    if (raw) return low(raw, 0);
    const auto right_options = reinterpret_cast<U>(right) + 0x44u;
    frame[-1] = right_options;
    raw = options(reinterpret_cast<void*>(reinterpret_cast<U>(left) + 0x44u),
                  reinterpret_cast<void*>(frame[-1]));
    if (!(raw & 255u)) return low(raw, 0);
    raw = load(left, 0x67);
    if (raw != load(right, 0x67)) return low(raw, 0);
    if (static_cast<std::int32_t>(raw) <= 0) return low(raw, 1);
    U index = 0;
    U cursor = reinterpret_cast<U>(left) + 0x6bu;
    const U delta = reinterpret_cast<U>(right) - reinterpret_cast<U>(left);
    for (;;) {
        frame[-1] = delta + cursor;
        raw = different_weekend_pair_0056ea60(reinterpret_cast<void*>(cursor), nullptr,
                                             reinterpret_cast<void*>(frame[-1]));
        if (raw & 255u) return low(raw, 0);
        const auto receiver = frame[4];
        ++index;
        cursor += 8;
        if (static_cast<std::int32_t>(index) >=
            static_cast<std::int32_t>(load(reinterpret_cast<void*>(receiver), 0x67))) return low(raw, 1);
    }
}
}

// 0056E6B0. Copy forward in native dwords, then one byte.
void __cdecl copy_weekend_configuration_0056e6b0(void* destination, const void* source) {
    __movsd(static_cast<unsigned long*>(destination), static_cast<const unsigned long*>(source), 43);
    static_cast<volatile std::uint8_t*>(destination)[172] = static_cast<const volatile std::uint8_t*>(source)[172];
}

U __fastcall compare_weekend_options_0056e8e0(void* left, void*, const void* right) {
    return options(left, right);
}

// FNSTSW replaces AX, and the native parity test treats unordered as different.
U __fastcall different_weekend_pair_0056ea60(const void* left, void*, const void* right) {
    const U right_address = reinterpret_cast<U>(right);
    const auto* left_words = reinterpret_cast<const volatile std::uint16_t*>(left);
    const auto* right_words = reinterpret_cast<const volatile std::uint16_t*>(right);

    const std::uint16_t left_first = left_words[0];
    const std::uint16_t right_first = right_words[0];
    if (left_first != right_first) return (right_address & 0xffffff00u) | 1u;

    const std::uint16_t left_second = left_words[1];
    const std::uint16_t right_second = right_words[1];
    if (left_second != right_second) return (right_address & 0xffffff00u) | 1u;

    const auto* left_value =
        reinterpret_cast<const volatile float*>(left_words + 2);
    const auto* right_value =
        reinterpret_cast<const volatile float*>(right_words + 2);
    const float left_float = *left_value;
    const float right_float = *right_value;
    std::uint16_t status;
    __asm {
        fld dword ptr [left_float]
        fcomp dword ptr [right_float]
        fnstsw ax
        mov status, ax
    }

    U result = (right_address & 0xffff0000u) | (status & 0xff00u);
    if ((status & 0x4400u) != 0x4000u) result |= 1u;
    return result;
}

// The receiver home S-4 and pending leaf argument S-24 remain on the native frame.
__declspec(naked) bool __thiscall BackgroundTrackCompareView::matches_0056e810(const void*) {
    __asm {
        push ecx
        push ebx
        mov ebx, [esp+0ch]
        push ebp
        mov ebp, ecx
        push esi
        push edi
        mov [esp+10h], ebp
        mov edi, esp
        sub esp, 4
        push edi
        push ebx
        push ebp
        call matches
        mov esp, edi
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
