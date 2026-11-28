#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include <new>

namespace sierra_detail {

struct IntegerStorage;
struct IntegerMethods {
    void (__cdecl* first)();
    void (__cdecl* second)();
    void* (__fastcall* dispose)(IntegerStorage*, void*, unsigned);
};

struct IntegerStorage {
    const IntegerMethods* methods;
    std::uint32_t inlineWords[4];
    std::uint32_t* words;
    std::uint16_t capacity, used;
    std::uint8_t negative;
};
static_assert(sizeof(IntegerStorage) == 0x20 && offsetof(IntegerStorage, words) == 0x14 &&
              offsetof(IntegerStorage, negative) == 0x1c);

inline void construct_integer(IntegerStorage& storage, const IntegerMethods& methods, std::int32_t value) {
    storage.methods = &methods;
    storage.words = storage.inlineWords;
    storage.capacity = 4;
    storage.used = value != 0;
    storage.negative = value < 0;
    const auto word = static_cast<std::uint32_t>(value);
    storage.inlineWords[0] = storage.negative ? 0u - word : word;
    for (unsigned i = 1; i < 4; ++i) storage.inlineWords[i] = 0;
}

template<auto Allocate, auto Free>
void replace_integer_words(IntegerStorage& target, unsigned capacity, const std::uint32_t* source, unsigned used) {
    auto* const previous = target.words;
    auto* const words = capacity <= 4 ? target.inlineWords :
        static_cast<std::uint32_t*>(Allocate(capacity * sizeof(std::uint32_t)));
    target.words = words;
    if (words != source) std::memset(words, 0, capacity * sizeof(*words));
    target.capacity = static_cast<std::uint16_t>(capacity);
    target.used = static_cast<std::uint16_t>(used);
    if (source && source != words) std::memcpy(words, source, used * sizeof(*words));
    if (previous != target.inlineWords) Free(previous);
}

template<auto Allocate, auto Free>
void import_integer_bytes(IntegerStorage& value, const char* bytes, std::uint32_t length) {
    value.negative = 0;
    const auto count = (length + 3u) / 4u;
    if (count > value.capacity) replace_integer_words<Allocate, Free>(value, count + 16, nullptr, 0);
    value.used = static_cast<std::uint16_t>(count);
    auto* words = value.words;
    if (!count) words[0] = 0;
    while (length) {
        std::uint32_t word = 0;
        for (unsigned shift = 0; shift != 32 && length; shift += 8)
            word |= static_cast<std::uint32_t>(static_cast<std::uint8_t>(bytes[--length])) << shift;
        *words++ = word;
    }
    while (value.used && !value.words[value.used - 1]) --value.used;
}

template<auto Free>
void destroy_integer(IntegerStorage& storage, const IntegerMethods& methods) {
    auto* const words = storage.words;
    storage.methods = &methods;
    if (words != storage.inlineWords) Free(words);
}

// SierraPt 10040FC0 / SierraUp 00484330.
inline std::int32_t integer_bit_length(const IntegerStorage& value) {
    if (!value.used) return 0;
    unsigned long highBit;
    const auto lowerBits = 32 * (value.used - 1);
    return _BitScanReverse(&highBit, value.words[value.used - 1])
        ? lowerBits + static_cast<std::int32_t>(highBit) + 1 : lowerBits;
}

template<auto Allocate, auto Free>
void copy_integer(IntegerStorage& target, const IntegerStorage& source) {
    if (&target == &source) return;
    replace_integer_words<Allocate, Free>(target, source.capacity, source.words, source.used);
    target.negative = source.negative;
}

// Only the startup specialization: caller-owned quotient, no remainder destination.
template<auto Allocate, auto Free, const IntegerMethods& Methods, auto ThrowDivisionByZero>
class StartupReduction {
    struct Temporary {
        IntegerStorage value;
        Temporary() { construct_integer(value, Methods, 0); }
        ~Temporary() { destroy_integer<Free>(value, Methods); }
    };

    struct HeapRemainder {
        IntegerStorage* value;
        HeapRemainder() : value(static_cast<IntegerStorage*>(Allocate(sizeof(IntegerStorage)))) {
            if (value) construct_integer(*::new (value) IntegerStorage, Methods, 0);
        }
        ~HeapRemainder() { if (value) value->methods->dispose(value, nullptr, 1); }
    };

    static void clear(IntegerStorage& value) {
        value.words[0] = 0;
        value.used = 0;
        value.negative = 0;
    }

    static void grow(IntegerStorage& value, unsigned count) {
        if (count > value.capacity)
            replace_integer_words<Allocate, Free>(value, count + 16, value.words, value.used);
    }

    // 10041E10 / 00485180 shift only the magnitude, including in-place shifts.
    static void shift_left(IntegerStorage& target, const IntegerStorage& source, unsigned bits) {
        const unsigned used = source.used;
        if (!used) {
            clear(target);
            return;
        }
        const auto whole = bits / 32;
        grow(target, whole + used);
        target.used = static_cast<std::uint16_t>(whole + used);
        auto* const words = target.words;
        if (words + whole != source.words) std::memmove(words + whole, source.words, used * sizeof(*words));
        if (whole) std::memset(words, 0, whole * sizeof(*words));
        const auto part = bits % 32;
        if (!part) return;
        std::uint32_t carry = 0;
        for (auto i = whole; i < target.used; ++i) {
            const auto word = words[i];
            words[i] = (word << part) | carry;
            carry = word >> (32 - part);
        }
        if (carry) {
            const auto count = target.used + 1u;
            grow(target, count);
            target.words[count - 1] = carry;
            target.used = static_cast<std::uint16_t>(count);
        }
    }

    static void shift_right_one(IntegerStorage& value) {
        if (!value.used) {
            clear(value);
            return;
        }
        std::uint32_t carry = 0;
        for (unsigned i = value.used; i;) {
            const auto word = value.words[--i];
            value.words[i] = (word >> 1) | carry;
            carry = word << 31;
        }
        if (!value.words[value.used - 1]) --value.used;
    }

    static int compare(const IntegerStorage& left, const IntegerStorage& right) {
        if (left.used != right.used) return left.used < right.used ? -1 : 1;
        for (unsigned i = left.used; i;) {
            const auto a = left.words[--i];
            const auto b = right.words[i];
            if (a != b) return a < b ? -1 : 1;
        }
        return 0;
    }

    static void subtract(IntegerStorage& left, const IntegerStorage& right, int order) {
        if (order == 0) {
            clear(left);
            return;
        }
        std::uint32_t borrow = 0;
        unsigned i = 0;
        for (; i < right.used; ++i) {
            const auto word = left.words[i];
            const auto subtrahend = right.words[i];
            const auto difference = word - borrow;
            left.words[i] = difference - subtrahend;
            borrow = (word < borrow) || (difference < subtrahend);
        }
        for (; borrow && i < left.used; ++i) borrow = left.words[i]-- == 0;
        while (left.used && !left.words[left.used - 1]) --left.used;
    }

    // 10042810 / 00485BD0 allocate the omitted remainder, then align the divisor.
    static void divide(IntegerStorage& quotient, const IntegerStorage& numerator,
                       const IntegerStorage& modulus, std::int32_t modulusBits) {
        if (!modulus.used) ThrowDivisionByZero(modulus);
        if (!modulus.negative && compare(numerator, modulus) < 0) {
            clear(quotient);
            return;
        }

        HeapRemainder remainder;
        Temporary divisor;
        copy_integer<Allocate, Free>(*remainder.value, numerator);
        clear(quotient);
        const auto shift = integer_bit_length(numerator) - modulusBits;
        shift_left(divisor.value, modulus, shift);
        for (auto bit = shift; bit >= 0; --bit) {
            if (quotient.used) shift_left(quotient, quotient, 1);
            const auto order = compare(*remainder.value, divisor.value);
            if (order >= 0) {
                quotient.words[0] |= 1;
                if (!quotient.used) quotient.used = 1;
                subtract(*remainder.value, divisor.value, order);
            }
            if (bit) shift_right_one(divisor.value);
        }
        quotient.negative = numerator.negative ^ modulus.negative;
    }

    // 10042C40 / 00486000 divide 2^(2 * bit length) by the modulus.
    static std::int32_t compute(IntegerStorage& quotient, const IntegerStorage& modulus) {
        Temporary numerator;
        numerator.value.words[0] = 1;
        numerator.value.used = 1;
        const auto bits = integer_bit_length(modulus);
        shift_left(numerator.value, numerator.value, 2 * bits);
        divide(quotient, numerator.value, modulus, bits);
        return bits + 1;
    }

public:
    static IntegerStorage* construct(const IntegerStorage& modulus, IntegerStorage& result,
                                     std::int32_t& reductionBits) {
        Temporary quotient;
        reductionBits = compute(quotient.value, modulus);
        construct_integer(result, Methods, 0);
        copy_integer<Allocate, Free>(result, quotient.value);
        return &result;
    }
};

template<auto& Storage, auto& Methods, volatile std::uint8_t& Guard, std::uint8_t Mask, auto Free>
void __cdecl finish_integer() {
    const auto flags = Guard;
    if (flags & Mask) return;
    Guard = flags | Mask;
    destroy_integer<Free>(Storage, Methods);
}

} // namespace sierra_detail
