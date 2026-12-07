#include "../platform/msvc_alias.h"
#include "track_fields.h"
#include "core/x87_trig.h"

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

namespace nr::physics {
namespace {
using nr2003::core::binding_copy_float;
using nr2003::core::binding_load_double;
using nr2003::core::binding_load_float;
using nr2003::core::binding_multiply_float;
using nr2003::core::binding_store_float;
using nr2003::core::binding_subtract_float;
using nr2003::core::binding_subtract_from_float;
using nr2003::core::binding_tan;

using Word = std::uint32_t;
using Address = std::uintptr_t;
typedef Word PackedWord __attribute__((aligned(1), may_alias));

__forceinline volatile PackedWord& word(Address base, Word offset = 0) {
    return *reinterpret_cast<volatile PackedWord*>(base + offset);
}

__forceinline const volatile float& floating(Address base, Word offset = 0) {
#ifdef _WIN32
    struct [[gnu::packed, gnu::may_alias]] Field { float value; };
#else
    struct [[gnu::may_alias]] Field { float value; };
#endif
    return reinterpret_cast<const volatile Field*>(base + offset)->value;
}

__forceinline long double load_double(Address base, Word offset) {
    return binding_load_double(reinterpret_cast<const volatile void*>(base + offset));
}

__forceinline void store_float(Address base, Word offset, long double value) {
    binding_store_float(reinterpret_cast<void*>(base + offset), value);
}

__forceinline void copy_float(Address home, long double value) {
    binding_copy_float(reinterpret_cast<void*>(home), value);
}

struct Slopes {
    long double first;
    long double last;
};

template<bool ScaleAfterWeighting = false>
__forceinline Slopes read_slopes(Address band, Address segment, Word type, Address first_home) {
    const auto first = binding_tan(binding_load_float(floating(band, 0x1d)));
    store_float(first_home, 0, binding_tan(binding_load_float(floating(band, 0x2d))));
    if (type == 1) {
        const auto first_scaled = binding_multiply_float(first, floating(segment, 8));
        return {first_scaled, binding_multiply_float(binding_load_float(floating(first_home)), floating(segment, 8))};
    }

    const auto first_distance = binding_subtract_float(binding_load_float(floating(segment, 0x44)), floating(band, 0xc));
    long double first_scaled;
    if constexpr (ScaleAfterWeighting)
        first_scaled = binding_multiply_float(first * first_distance, floating(segment, 0x50));
    else
        first_scaled = first * binding_multiply_float(first_distance, floating(segment, 0x50));

    const auto last_distance = binding_subtract_float(binding_load_float(floating(segment, 0x44)), floating(band, 0x10));
    long double last_scaled;
    if constexpr (ScaleAfterWeighting) {
        const auto weighted = binding_multiply_float(last_distance, floating(first_home));
        last_scaled = binding_multiply_float(weighted, floating(segment, 0x50));
    } else {
        const auto scaled = binding_multiply_float(last_distance, floating(segment, 0x50));
        last_scaled = binding_multiply_float(scaled, floating(first_home));
    }
    return {first_scaled, last_scaled};
}

__forceinline void clear_field(Address destination) {
    for (Word offset = 0x98; offset != 0xb0; offset += 4)
        word(destination, offset) = 0;
}

__forceinline void write_polynomial(Address output, Address first_home, Address last_home,
                                    long double origin, long double cubic, Slopes slopes) {
    copy_float(first_home, cubic);
    store_float(output, 0, cubic);

    const auto& three = floating(reinterpret_cast<Address>(&track_field_three_006ea62c));
    const auto delta = binding_subtract_from_float(origin, floating(last_home));
    const auto three_delta = binding_multiply_float(delta, three);
    const auto quadratic = three_delta - ((slopes.first + slopes.first) + slopes.last);
    copy_float(last_home, quadratic);
    store_float(output, 4, quadratic);
    store_float(output, 8, slopes.first);
    store_float(output, 12, origin);

    store_float(output, 16, binding_multiply_float(binding_load_float(floating(first_home)), three));
    const auto rounded_quadratic = binding_load_float(floating(last_home));
    store_float(output, 20, rounded_quadratic + rounded_quadratic);
}
}

// Main 005113BA / Server 00510ECA. Only the two pointer homes are present at the native call.
__declspec(noinline) void __cdecl build_track_field_005113ba(const void*, void*, float) {
    const Address homes = reinterpret_cast<Address>(__builtin_frame_address(0)) + 8;
    const Address input = word(homes);
    const Address table = word(input, 0x4e);
    const Address segment = word(homes, 4);
    const Address band = word(table);
    const Word type = word(segment);

    const auto origin = load_double(band, 0x15);
    store_float(homes, 4, load_double(band, 0x25));
    const auto slopes = read_slopes(band, segment, type, homes);
    const auto difference = binding_subtract_float(origin, floating(homes, 4));
    word(segment, 0x68) = 0xe753c21cu;
    word(segment, 0x6c) = 0;
    const auto doubled_difference = difference + difference;
    word(segment, 0x78) = ~Word{0};
    word(segment, 0x7c) = ~Word{0};
    const auto cubic = doubled_difference + (slopes.last + slopes.first);
    clear_field(segment);
    write_polynomial(segment + 0x80, homes, homes + 4, origin, cubic, slopes);
}

// Main 005114AA / Server 00510FBA. The source count and destination index are independent.
__declspec(noinline) void __cdecl build_track_field_005114aa(const void*, void*) {
    const Address homes = reinterpret_cast<Address>(__builtin_frame_address(0)) + 8;
    const Address input = word(homes);
    const Word count = word(input, 0x42);
    const Address table = word(input, 0x4e);
    const Address band = word(table, count * 4u - 4u);
    const Address segment = word(homes, 4);
    const auto origin = load_double(band, 0x15);
    const auto end = load_double(band, 0x25);
    const Address destination = segment + word(segment, 0x54) * 72u;
    const Word type = word(segment);
    store_float(homes, 4, end);
    const auto slopes = read_slopes(band, segment, type, homes);

    const auto limit = binding_load_float(floating(reinterpret_cast<Address>(&track_field_limit_006f4648)));
    word(destination, 0xb0) = 0x6753c21cu;
    word(destination, 0xb4) = 0;
    word(destination, 0xb8) = 0x3f800000u;
    word(destination, 0xbc) = 0;
    store_float(destination, 0x70, binding_subtract_float(limit, floating(destination, 0x68)));
    const auto zero = binding_load_float(floating(destination, 0xb4));
    store_float(destination, 0x74, binding_subtract_float(zero, floating(destination, 0x6c)));
    const auto difference = binding_subtract_float(origin, floating(homes, 4));
    word(destination, 0xc0) = ~Word{0};
    word(destination, 0xc4) = ~Word{0};
    const auto cubic = (difference + difference) + (slopes.last + slopes.first);
    write_polynomial(destination + 0xc8, homes, homes + 4, origin, cubic, slopes);
    clear_field(destination);
}

// Main 005115EA / Server 005110FA. The index home is reused; the segment home is not.
__declspec(noinline) void __cdecl build_track_field_005115ea(const void*, void*, std::int32_t) {
    const Address homes = reinterpret_cast<Address>(__builtin_frame_address(0)) + 8;
    const Address input = word(homes);
    const Address segment = word(homes, 4);
    const Address table = word(input, 0x4e);
    const Word index = word(homes, 8);
    const Word type = word(segment);
    const Address band = word(table, index * 4u - 4u);
    const auto origin = load_double(band, 0x15);
    const auto end = load_double(band, 0x25);
    const Address destination = segment + index * 72u;
    store_float(homes, 8, end);
    const auto slopes = read_slopes<true>(band, segment, type, homes);

    word(destination, 0x68) = word(band, 0xc);
    const auto limit = binding_load_float(floating(band, 0x10));
    store_float(destination, 0x6c, binding_subtract_float(limit, floating(band, 0xc)));
    const auto x = binding_load_float(floating(destination, 0x68));
    store_float(destination, 0x28, binding_subtract_float(x, floating(destination, 0x20)));
    const auto y = binding_load_float(floating(destination, 0x6c));
    store_float(destination, 0x2c, binding_subtract_float(y, floating(destination, 0x24)));

    const auto difference = binding_subtract_float(origin, floating(homes, 8));
    word(destination, 0x78) = ~Word{0};
    word(destination, 0x7c) = ~Word{0};
    const auto cubic = (difference + difference) + (slopes.last + slopes.first);
    write_polynomial(destination + 0x80, homes, homes + 8, origin, cubic, slopes);

    const auto rounded_cubic = binding_load_float(floating(homes));
    store_float(destination, 0x50, binding_subtract_float(rounded_cubic, floating(destination, 0x38)));
    for (Word offset = 4; offset != 24; offset += 4) {
        const auto current = binding_load_float(floating(destination, 0x80 + offset));
        store_float(destination, 0x50 + offset,
                    binding_subtract_float(current, floating(destination, 0x38 + offset)));
    }
}

}

