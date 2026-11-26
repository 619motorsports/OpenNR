#include "x87_integer.h"

#include <cstddef>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
extern std::uint8_t auxiliary_parameter_entries_00c05150[];
#endif

namespace {
using Word = std::uint32_t;
using Converter = Word (__cdecl*)(Word);

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto* state = server_zero_state_00760000;
constexpr Word base = 0x00760000, entries_address = 0x00c041c0, ready_address = 0x00c05534;
constexpr Word scale_address = 0x00870aec;
#else
constexpr auto* state = main_zero_state_00761000;
constexpr Word base = 0x00761000, ready_address = 0x00c064c4;
constexpr Word scale_address = 0x00871a7c;
#endif

float live_scale() {
    return *reinterpret_cast<const volatile float*>(state + (scale_address - base));
}

#pragma pack(push, 1)
struct ParameterDescriptor {
    std::uint16_t kind;
    Word minimum, maximum, step, initial;
    Converter encode, decode;
    std::uint16_t reserved;
};
struct ParameterEntry {
    std::uint16_t kind;
    const ParameterDescriptor* descriptor;
};
#pragma pack(pop)
static_assert(sizeof(ParameterDescriptor) == 28 && offsetof(ParameterDescriptor, decode) == 0x16);
static_assert(sizeof(ParameterEntry) == 6 && offsetof(ParameterEntry, descriptor) == 2);

Word float_bits(long double value) { return __builtin_bit_cast(Word, static_cast<float>(value)); }
float as_float(Word word) { return __builtin_bit_cast(float, word); }
std::int32_t as_integer(Word word) { return __builtin_bit_cast(std::int32_t, word); }

Word biased_integer(long double value) {
    const volatile float single = static_cast<float>(value + 0.1f);
    volatile Word result;
    core::binding_store_rounded_integer(result, single);
    return result;
}

// Both images use the same conversion bodies at 00423DC0–0042420F.
constexpr float radians = 0x1.1df472p-6f, degrees = 0x1.ca5dc2p+5f;
constexpr float distance_scale = 0x1.a02752p-6f, inverse_distance_scale = 0x1.3af5c2p+5f;
constexpr float mass_scale = 0x1.d07c84p-2f, inverse_mass_scale = 0x1.1a3d70p+1f;
constexpr float spring_scale = 0x1.5ep+7f;

Word __cdecl preserve_float_00423dc0(Word word) { return word; }
Word __cdecl preserve_integer_00423dd0(Word word) { return word; }
Word __cdecl encode_percent_00423de0(Word word) { return float_bits(static_cast<long double>(as_integer(word)) * 0.01f); }
Word __cdecl decode_percent_00423e00(Word word) { return biased_integer(static_cast<long double>(as_float(word)) * 100.0f); }
Word __cdecl encode_integer_00423e30(Word word) { return float_bits(as_integer(word)); }
Word __cdecl decode_integer_00423e40(Word word) { return biased_integer(as_float(word)); }
Word __cdecl encode_angle_00423e60(Word word) { return float_bits(static_cast<long double>(as_float(word)) * radians); }
Word __cdecl decode_angle_00423e80(Word word) { return float_bits(static_cast<long double>(as_float(word)) * degrees); }
Word __cdecl convert_00423ea0(Word word) {
    return float_bits(static_cast<long double>(as_float(word)) * distance_scale * 0x1.461d58p-3f);
}
Word __cdecl convert_00423ec0(Word word) {
    return float_bits(static_cast<long double>(as_float(word)) * inverse_distance_scale * 0x1.91eb86p+2f);
}
Word __cdecl convert_00423ee0(Word word) {
    return float_bits(static_cast<long double>(as_integer(word)) * spring_scale * -0x1.41205cp-2f);
}
Word __cdecl convert_00423f00(Word word) {
    return biased_integer(static_cast<long double>(live_scale()) * as_float(word) * -0x1.9829ccp+1f);
}
Word __cdecl convert_00423f30(Word word) {
    return float_bits(static_cast<long double>(as_integer(word)) * spring_scale * -0x1.71eb86p-1f);
}
Word __cdecl convert_00423f50(Word word) {
    return biased_integer(static_cast<long double>(live_scale()) * as_float(word) * -0x1.625344p+0f);
}
Word __cdecl encode_distance_00423f80(Word word) { return float_bits(static_cast<long double>(as_float(word)) * distance_scale); }
Word __cdecl decode_distance_00423fa0(Word word) { return float_bits(static_cast<long double>(as_float(word)) * inverse_distance_scale); }
Word __cdecl convert_00423fc0(Word word) { return float_bits(static_cast<long double>(as_float(word)) * -0x1.259ebep-5f); }
Word __cdecl convert_00423fe0(Word word) { return float_bits(static_cast<long double>(as_float(word)) * -0x1.be6666p+4f); }
Word __cdecl encode_mass_00424000(Word word) { return float_bits(static_cast<long double>(as_integer(word)) * mass_scale); }
Word __cdecl decode_mass_00424020(Word word) { return biased_integer(static_cast<long double>(as_float(word)) * inverse_mass_scale); }
Word __cdecl convert_00424050(Word word) { return float_bits(static_cast<long double>(as_integer(word)) / 0x1.68db8cp-2f); }
Word __cdecl convert_00424070(Word word) { return biased_integer(static_cast<long double>(as_float(word)) * 0x1.68db8cp-2f); }
Word __cdecl convert_004240a0(Word word) { return float_bits(static_cast<long double>(as_float(word)) - 0x1.112666p+8f); }
Word __cdecl convert_00424160(Word word) {
    const auto value = as_float(word);
    if (!(value < 0.0f)) return 0;
    return float_bits((-static_cast<long double>(live_scale()) * value - 222.0f) * 0x1.1cf06ap-10f + 1.0f);
}
Word __cdecl convert_004241a0(Word word) {
    const long double value = (static_cast<long double>(as_float(word)) - 0x1.838p+12f)
        * 0x1.bb369ap+1f * live_scale() * -0x1.917216p-10f;
    return float_bits(__builtin_sqrtl(__builtin_sqrtl(value)));
}
Word __cdecl convert_004241d0(Word word) { return float_bits(as_integer(word - 45u)); }
Word __cdecl convert_004241f0(Word word) { return biased_integer(as_float(word)) + 45u; }

constexpr ParameterDescriptor integer_range(std::int32_t min, std::int32_t max, std::int32_t step,
    std::int32_t initial, Converter encode = preserve_integer_00423dd0, Converter decode = preserve_integer_00423dd0) {
    return {3, Word(min), Word(max), Word(step), Word(initial), encode, decode, 0};
}

constexpr ParameterDescriptor float_range(float min, float max, float step, float initial,
    Converter encode = preserve_float_00423dc0, Converter decode = preserve_float_00423dc0) {
    return {4, __builtin_bit_cast(Word, min), __builtin_bit_cast(Word, max), __builtin_bit_cast(Word, step),
        __builtin_bit_cast(Word, initial), encode, decode, 0};
}

// Main 006EDD2C–006EE330 and 00721FBC. Server addresses are 0x1000 lower.
constexpr ParameterDescriptor descriptors[]{
    float_range(0, 0, .25f, 0), float_range(0, 0, .25f, 0),
    float_range(0, 0, .25f, 0), float_range(0, 0, .25f, 0),
    integer_range(12, 32, 1, 18, encode_integer_00423e30, decode_integer_00423e40),
    float_range(8, 60, .5f, 36),
    float_range(0, 4, .25f, 0, convert_00423ea0, convert_00423ec0),
    float_range(-7, 7, .1f, -2, encode_angle_00423e60, decode_angle_00423e80),
    float_range(-7, 7, .1f, -2, encode_angle_00423e60, decode_angle_00423e80),
    float_range(-1.8f, 1.8f, 1.8f, 0, encode_angle_00423e60, decode_angle_00423e80),
    float_range(-2, 6, .25f, 2.5f, encode_angle_00423e60, decode_angle_00423e80),
    float_range(-2, 6, .25f, 2.5f, encode_angle_00423e60, decode_angle_00423e80),
    integer_range(450, 2500, 50, 1300, convert_00423ee0, convert_00423f00),
    integer_range(150, 650, 25, 325, convert_00423f30, convert_00423f50),
    float_range(1.25f, 1.25f, .25f, 1.25f, encode_distance_00423f80, decode_distance_00423fa0),
    float_range(-.2f, .2f, .025f, -.125f, convert_00423fc0, convert_00423fe0),
    float_range(.0625f, .0625f, .025f, .0625f, convert_00423fc0, convert_00423fe0),
    float_range(4.5f, 5.5f, .25f, 5, encode_distance_00423f80, decode_distance_00423fa0),
    float_range(5.5f, 6.5f, .25f, 6, encode_distance_00423f80, decode_distance_00423fa0),
    float_range(6, 7, .25f, 6, encode_distance_00423f80, decode_distance_00423fa0),
    float_range(8.5f, 14, .25f, 10, encode_distance_00423f80, decode_distance_00423fa0),
    integer_range(50, 90, 1, 74, encode_percent_00423de0, decode_percent_00423e00),
    integer_range(1, 9, 1, 4), integer_range(1, 9, 1, 4),
    integer_range(-50, 150, 5, 0, encode_mass_00424000, decode_mass_00424020), // 004240C0/E0
    integer_range(-200, 150, 5, 0, encode_mass_00424000, decode_mass_00424020), // 00424110/30
    integer_range(-150, 150, 5, 0, encode_mass_00424000, decode_mass_00424020),
    integer_range(0, 9, 1, 4), integer_range(0, 0, 1, 0), integer_range(0, 34, 1, 12),
    integer_range(8, 59, 1, 23), integer_range(15, 68, 1, 44), integer_range(22, 68, 1, 65),
    integer_range(22, 68, 1, 66), integer_range(22, 68, 1, 67), integer_range(100, 148, 1, 127),
    integer_range(0, 100, 5, 0, encode_percent_00423de0, decode_percent_00423e00),
    integer_range(45, 70, 1, 65, convert_004241d0, convert_004241f0),
    integer_range(0, 1, 1, 1), integer_range(0, 32767, 1, 0), integer_range(0, 1, 1, 0),
    integer_range(0, 19, 1, 4), integer_range(0, 31, 1, 0), integer_range(0, 1, 0, 0),
    float_range(0, 0, 0, 0, nullptr, decode_distance_00423fa0),
    float_range(0, 0, 0, 0, nullptr, convert_004240a0),
    integer_range(0, 0, 0, 0, nullptr, decode_mass_00424020),
    integer_range(0, 0, 0, 0, nullptr, preserve_integer_00423dd0),
    float_range(0, 0, 0, 0, nullptr, preserve_float_00423dc0),
    float_range(0, 0, 0, 0, nullptr, convert_00424160),
    float_range(0, 0, 0, 0, nullptr, convert_004241a0),
    integer_range(1, 22, 1, 1, convert_00424050, convert_00424070),
};
static_assert(sizeof descriptors / sizeof *descriptors == 52);

constexpr auto integer(unsigned descriptor) { return descriptor | 0x80u; }
// The row type can differ from its descriptor type. The last 55 rows have no descriptor.
constexpr std::uint8_t row_descriptors[]{
    6, 6, 6, 6, integer(23), integer(23), integer(24), integer(24), integer(44), integer(44), integer(44), integer(44), integer(23), integer(23), integer(24), integer(24),
    integer(44), integer(44), integer(44), integer(44), 13, 13, 14, 14, 1, 2, 3, 4, 15, 15, 15, 15,
    8, 9, 10, 10, 18, 45, 19, 20, 22, 16, 17, integer(42), integer(43), 21, 21, integer(41),
    5, 52, integer(39), integer(28), integer(29), integer(30), integer(31), integer(32), integer(33), integer(36), integer(40), 37, 37, 38, 25, 26,
    27, 7, 7, 11, 12, integer(34), integer(35), 49, 49, 49, 49, 46, 46, 46, 46, 46,
    46, 46, 46, 46, 46, 46, 46, 49, 49, 49, 49, 49, 49, 49, 47, 47,
    47, 47, 49, 50, 51, integer(48), 49, 49, 49, 49, 49, 49, 49, 49, 49, integer(48),
    integer(48), integer(48), integer(48), integer(48), integer(48), integer(48), integer(48), integer(48), integer(48), integer(48), integer(48), integer(48), integer(48), integer(48), integer(48), integer(48),
    integer(48),
};
constexpr unsigned entry_count = 184;
static_assert(sizeof row_descriptors == 129);

ParameterEntry* parameter_entries() {
#if defined(NR2003_SERVER_FOREGROUND)
    return reinterpret_cast<ParameterEntry*>(state + (entries_address - base));
#else
    return reinterpret_cast<ParameterEntry*>(auxiliary_parameter_entries_00c05150);
#endif
}

// 004233F0 fills the table once for all setup objects.
void initialize_parameter_entries_004233f0(ParameterEntry* entries) {
    for (unsigned i = 0; i != entry_count; ++i) {
        const auto row = i < sizeof row_descriptors ? row_descriptors[i] : i < 182 ? 0u : integer(0);
        const auto descriptor = row & 0x7fu;
        entries[i] = {static_cast<std::uint16_t>(row & 0x80u ? 3 : 4),
            descriptor ? descriptors + descriptor - 1 : nullptr};
    }
}

// Main 00557D20 / Server 00557830, followed by 00424490.
void reset_setup_words(void* setup, const ParameterEntry* entries) {
    auto* const words = static_cast<std::uint8_t*>(setup);
    const auto put = [words](unsigned index, Word value) { std::memcpy(words + index * 4, &value, sizeof value); };
    for (unsigned i = 0; i != entry_count; ++i) {
        const auto* const desc = entries[i].descriptor;
        put(i, desc && desc->encode ? desc->encode(desc->initial) : 0u);
    }
    const auto clearance = encode_distance_00423f80(__builtin_bit_cast(Word, 8.0f));
    for (unsigned i = 149; i != 153; ++i) put(i, clearance);
    const auto front = convert_00423ee0(2400);
    put(137, front);
    put(138, front);
    const auto rear = convert_00423f30(2400);
    put(139, rear);
    put(140, rear);
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
void* __fastcall construct_vehicle_setup_005577c0(void* setup) {
#else
void* __fastcall construct_vehicle_setup_00557cb0(void* setup) {
#endif
    auto* const bytes = static_cast<std::uint8_t*>(setup);
    std::memset(bytes + 0xef1, 0, 12);
    std::memset(bytes + 0x6f1, 0, 0x800);
    std::memset(bytes + 0x4f1, 0, 0x100);
    std::memset(bytes + 0x5f1, 0, 0x100);
    auto& ready = *static_cast<volatile std::uint8_t*>(state + (ready_address - base));
    auto* const entries = parameter_entries();
    if (!ready) {
        initialize_parameter_entries_004233f0(entries);
        ready = 1;
    }
    reset_setup_words(setup, entries);
    return setup;
}
#if defined(NR2003_SERVER_FOREGROUND)
// Server CRT slot 3027, 0071CF4C.
void __cdecl cpp_initializer_0059d4b0() {
    construct_vehicle_setup_005577c0(state + (0x00dabf89 - base));
    construct_vehicle_setup_005577c0(state + (0x00dace86 - base));
}
#else
// Main CRT slot 3027, 0071DF4C.
void __cdecl cpp_initializer_0059d9a0() {
    construct_vehicle_setup_00557cb0(state + (0x00dacf19 - base));
    construct_vehicle_setup_00557cb0(state + (0x00dade16 - base));
}
#endif

} // namespace nr2003::{core, server}
