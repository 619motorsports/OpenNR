#include "../platform/msvc_alias.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
extern "C" std::uint32_t server_car_records_00722550[21 * (0x1c8 / 4)];
extern "C" std::uint8_t server_recording_prime_0071e908[0x1d3c];
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
#else
extern "C" std::uint32_t main_car_records_00723550[21 * (0x1c8 / 4)];
extern "C" std::uint8_t main_recording_prime_0071f908[0x1d3c];
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
#endif

namespace {
using Word = std::uint32_t;
typedef Word RecordWord __attribute__((__may_alias__));
NR_ASSERT_LAYOUT_32((sizeof(void*) == sizeof(Word)), "");
constexpr std::size_t stride = 0x1c8;

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
constexpr auto& records = server_car_records_00722550;
constexpr auto& recording_prime = server_recording_prime_0071e908;
constexpr auto& zero_storage = server_zero_state_00760000;
constexpr std::size_t active_offset = 0x893628 - 0x760000;
constexpr std::size_t scale_offset = 0x882630 - 0x760000;
#else
constexpr auto& records = main_car_records_00723550;
constexpr auto& recording_prime = main_recording_prime_0071f908;
constexpr auto& zero_storage = main_zero_state_00761000;
constexpr std::size_t active_offset = 0x8945b8 - 0x761000;
constexpr std::size_t scale_offset = 0x8835c0 - 0x761000;
#endif
NR_ASSERT_LAYOUT_32((active_offset % sizeof(Word) == 0 && active_offset + stride <= sizeof(zero_storage)), "");
NR_ASSERT_LAYOUT_32((scale_offset % sizeof(Word) == 0 && scale_offset + sizeof(Word) <= sizeof(zero_storage)), "");

template<unsigned Row>
volatile RecordWord* calibration_record() {
    static_assert(Row >= 349 && Row <= 370);
    if constexpr (Row == 354) {
        return reinterpret_cast<volatile RecordWord*>(zero_storage + active_offset);
    } else {
        constexpr auto offset = (Row - 349 - (Row > 354)) * stride;
        NR_ASSERT_LAYOUT_32((offset + stride <= sizeof(records)), "");
        return records + offset / sizeof(Word);
    }
}

template<std::size_t Offset>
constexpr std::size_t slot() {
    NR_ASSERT_LAYOUT_32((Offset % sizeof(Word) == 0 && Offset >= 0x08 && Offset <= 0x1c0), "");
    return Offset / sizeof(Word);
}

constexpr long double f32(Word bits) {
    return static_cast<long double>(__builtin_bit_cast(float, bits));
}

inline Word to_bits(long double value) {
    return __builtin_bit_cast(Word, static_cast<float>(value));
}

struct RecordTuning {
    std::uint8_t indices[4]; // +04c/+050/+054/+058
    Word word_048, word_074, word_094, word_0a8, word_0ac, word_0b0;
    Word word_0d8, word_0dc, word_0e0;
};

constexpr RecordTuning tuning[] = {
    {{2, 3, 2, 3}, 0x3ef1eb85, 0x3ecccccd, 0x461c4000, 0x3ea8f5c3, 0xbe6147ae,
     0xbccaf4f1, 0x3d9d0369, 0xbd1374bc, 0x3d4ccccc}, // 349
    {{2, 3, 2, 3}, 0x3ef74bc7, 0x3ecccccd, 0x461c4000, 0x3ecfe9d9, 0xbe396399,
     0xbd6a9f7b, 0x3d9d0369, 0xbd1374bc, 0x3d851eb8}, // 350
    {{4, 5, 4, 5}, 0x3ef1eb85, 0x3f000000, 0x46a41000, 0x3f057c81, 0xbe85d229,
     0xbc96a055, 0x3daaaaaa, 0xbd343958, 0x3d6147ae}, // 351
    {{6, 7, 6, 7}, 0x3ef1f8a1, 0x3eb33333, 0x465ac000, 0x3f0a9b39, 0xbe900f99,
     0xbc96a055, 0x3dbf258c, 0xbd656042, 0x3d8f5c29}, // 352
    {{8, 8, 8, 8}, 0x3ef1f8a1, 0x3eb33333, 0x465ac000, 0x3f0a9b39, 0xbe900f99,
     0xbc96a055, 0x3dbf258c, 0xbd656042, 0x3d8f5c29}, // 353
    {{0, 0, 1, 1}, 0x3ef1f8a1, 0x3eb33333, 0x461c4000, 0x3f4a9b39, 0xbe8af0e1,
     0xbc96a055, 0x3dbf258c, 0xbd343958, 0x3d6147ae}, // 354
    {{2, 3, 2, 3}, 0x3ef0cb29, 0x3ecccccd, 0x461c4000, 0x3ea8f5c3, 0xbe6147ae,
     0xbccaf4f1, 0x3d9d0369, 0xbd1374bc, 0x3d4ccccc}, // 355
    {{2, 3, 2, 3}, 0x3ef6a162, 0x3ecccccd, 0x461c4000, 0x3ecfe9d9, 0xbe396399,
     0xbd6a9f7b, 0x3d9d0369, 0xbd1374bc, 0x3d75c28f}, // 356
    {{4, 5, 4, 5}, 0x3ef0d845, 0x3f000000, 0x46a41000, 0x3f057c81, 0xbe80b370,
     0xbc96a055, 0x3daaaaaa, 0xbd343958, 0x3d6147ae}, // 357
    {{6, 7, 6, 7}, 0x3ef0d845, 0x3eb33333, 0x465ac000, 0x3f0a9b39, 0xbe8af0e0,
     0xbc96a055, 0x3dbf258c, 0xbd656042, 0x3d8f5c29}, // 358
    {{8, 8, 8, 8}, 0x3ef0d845, 0x3eb33333, 0x465ac000, 0x3f0a9b39, 0xbe8af0e0,
     0xbc96a055, 0x3dbf258c, 0xbd656042, 0x3d8f5c29}, // 359
    {{0, 0, 1, 1}, 0x3ef0d845, 0x3eb33333, 0x461c4000, 0x3f4a9b39, 0xbe85d228,
     0xbc96a055, 0x3dbf258c, 0xbd343958, 0x3d6147ae}, // 360
    {{9, 10, 9, 10}, 0x3ef22d0e, 0x3ecccccd, 0x461c4000, 0x3f0f5c29, 0xbe23d70a,
     0xbd6978d5, 0x3d9d0369, 0xbd1374bc, 0x3d4ccccc}, // 361
    {{11, 12, 11, 12}, 0x3ef22d0e, 0x3f000000, 0x46a41000, 0x3f11eb85, 0xbe3851eb,
     0xbc23d70a, 0x3daaaaaa, 0xbd343958, 0x3d6147ae}, // 362
    {{13, 14, 13, 14}, 0x3ef23a2a, 0x3eb33333, 0x465ac000, 0x3f11eb85, 0xbe4ccccd,
     0xbc23d70a, 0x3dbf258c, 0xbd656042, 0x3d8f5c29}, // 363
    {{15, 15, 15, 15}, 0x3ef23a2a, 0x3eb33333, 0x465ac000, 0x3f11eb85, 0xbe4ccccd,
     0xbc23d70a, 0x3dbf258c, 0xbd656042, 0x3d8f5c29}, // 364
    {{0, 0, 1, 1}, 0x3ef23a2a, 0x3eb33333, 0x461c4000, 0x3f51eb85, 0xbe428f5c,
     0xbc23d70a, 0x3dbf258c, 0xbd343958, 0x3d6147ae}, // 365
    {{18, 19, 18, 19}, 0x3eef27bb, 0x3ecccccd, 0x465ac000, 0x3f02f1aa, 0xbe570a3d,
     0x3ca3d70a, 0x3d9d0369, 0xbd1374bc, 0x3d4ccccc}, // 366
    {{20, 21, 20, 21}, 0x3eef34d7, 0x3f000000, 0x467a0000, 0x3f0a3d71, 0xbe6b851e,
     0x3ca3d70a, 0x3daaaaaa, 0xbd343958, 0x3d6147ae}, // 367
    {{22, 23, 22, 23}, 0x3eef34d7, 0x3eb33333, 0x462be000, 0x3f0f5c29, 0xbe800000,
     0x3ca3d70a, 0x3dbf258c, 0xbd656042, 0x3d8f5c29}, // 368
    {{24, 24, 25, 25}, 0x3eef4f0e, 0x3eb33333, 0x462be000, 0x3f0f5c29, 0xbe800000,
     0x3ca3d70a, 0x3dbf258c, 0xbd656042, 0x3d8f5c29}, // 369
    {{16, 16, 17, 17}, 0x3eef4f0e, 0x3eb33333, 0x45fa0000, 0x3f4f5c29, 0xbe75c28f,
     0x3b83126f, 0x3dbf258c, 0xbd343958, 0x3d6147ae}, // 370
};
NR_ASSERT_LAYOUT_32((sizeof(tuning) / sizeof(*tuning) == 22), "");

constexpr std::uint16_t prime_full[] = {
    0x160, 0x200, 0x2a0, 0x340, 0x620, 0x6c0, 0x760, 0xa40, 0xae0, 0xb80,
    0xc38, 0xc98, 0xcf0, 0xda8, 0xe08, 0xec0, 0xf44, 0xfb0, 0x1020, 0, 0x58, 0xb0, 0x108,
};
constexpr std::uint16_t prime_short[] = {
    0x160, 0x200, 0x2a0, 0x340, 0x620, 0x6c0, 0x760, 0xa40, 0xae0, 0xb80,
    0xbd8, 0xc98, 0xcf0, 0xd48, 0xe08, 0xe60, 0xf20, 0xf68, 0xfd8, 0, 0x58, 0xb0, 0x108,
};
constexpr std::uint16_t prime_last[] = {
    0x11a8, 0x1d20, 0x1248, 0x12e8, 0x1d20, 0x15c8, 0x1668, 0x1d20, 0x1948, 0x19e8,
    0x1a40, 0x1aa0, 0x1af8, 0x1b50, 0x1bb0, 0x1c08, 0x1c68, 0x1c90, 0x1cd8,
    0x1048, 0x10a0, 0x10f8, 0x1150,
};
constexpr std::size_t prime_slots = (0x148 - 0x0ec) / sizeof(Word);

template<const std::uint16_t (&Targets)[prime_slots], std::size_t... I>
__forceinline void install_prime_pointers(volatile RecordWord* record, std::index_sequence<I...>) {
    NR_ASSERT_LAYOUT_32((((Targets[I] < sizeof(recording_prime)) && ...)), "");
    ((record[slot<0x0ec + sizeof(Word) * I>()] =
          reinterpret_cast<std::uintptr_t>(recording_prime + Targets[I])), ...);
}

constexpr Word intervals[] = {
    0, 0x461c4000, 0xc2e80000, 0x430d0000, // 0, 10000; -116, 141
    0, 0x461c4000, 0xc2e80000, 0x430d0000,
    0, 0x3f8a3d71, 0xc2200000, 0x435c0000, // 0, 1.08; -40, 220
    0x42700000, 0x42fe0000, 0xc2200000, 0x435c0000, // 60, 127; -40, 220
    0x42700000, 0x42fe0000, 0xc2200000, 0x435c0000,
    0x3f000000, 0x40d00000, 0xc2200000, 0x435c0000, // 0.5, 6.5; -40, 220
    0, 0x41d80000, 0xc2200000, 0x435c0000, // 0, 27; -40, 220
};
constexpr std::size_t interval_slots = (0x1b8 - 0x148) / sizeof(Word);
NR_ASSERT_LAYOUT_32((interval_slots == sizeof(intervals) / sizeof(*intervals)), "");

template<std::size_t... I>
__forceinline void install_intervals(volatile RecordWord* record, std::index_sequence<I...>) {
    ((record[slot<0x148 + sizeof(Word) * I>()] = intervals[I]), ...);
}

template<std::size_t Offset, std::size_t End, const Word (&Values)[13]>
__forceinline void store_coefficient_range(volatile RecordWord* record) {
    static_assert(Offset >= 0xb8 && End <= 0xec);
    if constexpr (Offset < End) {
        record[slot<Offset>()] = Values[(Offset - 0xb8) / sizeof(Word)];
        store_coefficient_range<Offset + sizeof(Word), End, Values>(record);
    }
}

#define STORE(offset, value) (record[slot<offset>()] = (value))

template<unsigned Row>
void initialize_calibration() {
    auto* const record = calibration_record<Row>();
    constexpr auto& t = tuning[Row - 349];
    constexpr bool last = Row >= 366;
    constexpr bool middle = Row >= 361 && Row <= 365;
    constexpr bool second = Row >= 355 && Row <= 360;
    constexpr bool repeat = Row == 353 || Row == 359 || Row == 364;
    constexpr bool split = Row == 354 || Row == 360 || Row == 365 || Row == 369 || Row == 370;
    constexpr bool early_derived = Row == 349 || Row == 350 || Row == 355 || Row == 356;
    constexpr bool derived = early_derived || Row == 361 || Row == 366;
    constexpr bool larger_068 = Row == 352 || Row == 353 || Row == 358 || Row == 359 ||
                                Row == 363 || Row == 364;
    constexpr Word rpm_factor = Row == 350 ? 0x41580000 : 0x41b00000;
    constexpr Word subtract_base = last ? 0x45228800 : second ? 0x454e4800 : 0x45548800;
    constexpr Word limit = last ? 0x452f0000 : second ? 0x455ac000 : 0x45610000;
    constexpr Word negative_factor = derived ? 0xbf028f5c : t.word_074 == 0x3f000000 ? 0xbee66666 :
                                     repeat || Row == 369 ? 0xbf6b851f :
                                     split ? 0xbf4ccccd : 0xbf3851ec;

    STORE(0x010, last ? 0x3e666666 : 0x3e99999a);
    STORE(0x014, last ? 0x3fa2f1aa : 0x3fc83127);
    STORE(0x018, last ? 0x3fb18937 : 0x3fdbc6a8);
    STORE(0x01c, 0);
    STORE(0x020, last ? 0x42480000 : 0x4286999a);
    STORE(0x028, 0x3dcccccd);
    STORE(0x02c, last ? 0xbfcccccd : 0xbff9999a);
    STORE(0x030, 0);
    STORE(0x034, 0xbd4ccccd);
    STORE(0x044, 0x40a00000);
    STORE(0x048, t.word_048);
    STORE(0x04c, t.indices[0]);
    STORE(0x050, t.indices[1]);
    STORE(0x054, t.indices[2]);
    STORE(0x058, t.indices[3]);
    STORE(0x070, 0x3ecccccd);
    STORE(0x074, t.word_074);
    STORE(0x084, 0);
    STORE(0x088, 0);
    STORE(0x08c, 0);
    STORE(0x094, t.word_094);
    STORE(0x098, 0x3f800000);
    STORE(0x09c, repeat ? 2u : (last ? 1u : 2u));
    STORE(0x0a8, t.word_0a8);
    STORE(0x0ac, t.word_0ac);
    STORE(0x0b0, t.word_0b0);

    STORE(0x008, to_bits((f32(subtract_base) - f32(0x40c851ec) * f32(rpm_factor)) * f32(0x3ee83e42)));
    STORE(0x00c, to_bits(f32(0x3ee83e42) * f32(limit)));
    STORE(0x024, to_bits((f32(0x3ee83e42) * f32(0x40c851ec)) * f32(rpm_factor)));

    const long double wheelbase =
        f32(0x3cd013a9) * f32(last ? 0x42c40000 : middle ? 0x42e00000 : second ? 0x42d20000 : 0x42dc0000);
    STORE(0x038, to_bits(wheelbase));

    const long double front_track =
        f32(0x3cd013a9) * f32(last ? 0x42800000 : middle ? 0x42728000 : derived ? 0x426e0000 : 0x42720000);
    STORE(0x03c, to_bits(front_track));
    if constexpr (middle || last) {
        STORE(0x040, to_bits(f32(0x3cd013a9) * f32(last ? 0x427c0000 : 0x42720000)));
    } else {
        STORE(0x040, to_bits(front_track));
    }

    const long double inv_div = f32(0x3f800000) / f32(0x421d7ae1);
    STORE(0x05c, to_bits(f32(last ? 0x41400000 : middle ? 0x41940000 : 0x41840000) * inv_div));
    const Word h60 = to_bits(f32(last ? 0x40d00000 : middle ? 0x41500000 : 0x41300000) * inv_div);
    STORE(0x060, h60);
    STORE(0x064, h60);
    STORE(0x068, to_bits(f32(larger_068 ? 0x40200000 : Row >= 369 ? 0x3e800000 : 0x3f400000) * inv_div));
    STORE(0x06c, to_bits(f32(last ? 0xc0000000 : 0u) * inv_div));
    STORE(0x078, to_bits(f32(0x3c8efa39) * f32(0x41000000)));
    const Word w7c = to_bits((f32(0x3c8efa39) * f32(0x421d7ae1)) * f32(negative_factor));
    STORE(0x07c, w7c);
    STORE(0x080, w7c);
    STORE(0x090, to_bits(inv_div * f32(0x40a00000)));
    STORE(0x0a0, to_bits(f32(last ? 0x41a00000 : middle ? 0x41c80000 : 0x41b00000) /
                         (f32(0x4051eb85) * f32(0x4051eb85))));
    STORE(0x0a4, to_bits(wheelbase));

    static constexpr Word coefficients[13] = {
        !last && derived ? 0x3d5d2f1b : 0x3cf5c28f,
        last ? (Row == 366 ? 0xbd4ccccd : 0xbd75c28f) : derived ? 0xbdc49ba6 : 0xbe428f5c,
        last ? 0x3ccccccd : derived ? 0x3cf5c28f : 0x3da3d70a,
        last ? 0xbac49ba6 : Row == 361 ? 0xbb1d4952 : middle ? 0xbb102de0 : 0xbaded289,
        last ? 0xbba3d70a : Row == 361 ? 0xbc343958 : 0xbc23d70a,
        last ? 0xbb449ba6 : Row == 361 ? 0xbba3d70a : 0xbb83126f,
        last ? 0x3f666666 : middle ? 0x3faccccd : 0x3f800000,
        last ? 0x3f666666 : middle ? 0x3f933333 : 0x3f800000,
        t.word_0d8, t.word_0dc, t.word_0e0,
        last ? 0x3dcccccd : 0x3e000000,
        last ? 0x3d99999a : (derived || repeat) ? 0x3dcccccd : 0x3d8a3d71,
    };
    if constexpr (derived) {
        STORE(0x0b4, to_bits(f32(0x42652ee1) * f32(0xbb449ba6)));
    } else {
        STORE(0x0b4, 0);
    }
    store_coefficient_range<0x0b8, 0x0ec, coefficients>(record);

    // Slot 342 writes the same live scale cell earlier in the CRT order.
    float live_scale = 0.0f;
    std::memcpy(&live_scale, zero_storage + scale_offset, sizeof(live_scale));
    STORE(0x1c0, to_bits(static_cast<long double>(live_scale) * f32(derived ? 0x3db2ca58 : 0x3e0d1b71)));

    if constexpr (last) install_prime_pointers<prime_last>(record, std::make_index_sequence<prime_slots>{});
    else if constexpr (derived) install_prime_pointers<prime_full>(record, std::make_index_sequence<prime_slots>{});
    else install_prime_pointers<prime_short>(record, std::make_index_sequence<prime_slots>{});
    install_intervals(record, std::make_index_sequence<interval_slots>{});
    STORE(0x1b8, Row == 361 ? 65u : 0xffffffffu);
    STORE(0x1bc, last ? 0x45610000 : repeat ? 0x459c4000 : 0x456d8000);
}
#undef STORE
} // namespace

#define CALIBRATION_ROW(row, entry) \
    void __cdecl cpp_initializer_##entry() { initialize_calibration<row>(); }
CALIBRATION_ROW(349, 0042c1c0)
CALIBRATION_ROW(350, 0042c6a0)
CALIBRATION_ROW(351, 0042cb80)
CALIBRATION_ROW(352, 0042d060)
CALIBRATION_ROW(353, 0042d540)
CALIBRATION_ROW(354, 0042da10)
CALIBRATION_ROW(355, 0042dee0)
CALIBRATION_ROW(356, 0042e3c0)
CALIBRATION_ROW(357, 0042e8a0)
CALIBRATION_ROW(358, 0042ed80)
CALIBRATION_ROW(359, 0042f260)
CALIBRATION_ROW(360, 0042f730)
CALIBRATION_ROW(361, 0042fc00)
CALIBRATION_ROW(362, 004300f0)
CALIBRATION_ROW(363, 004305d0)
CALIBRATION_ROW(364, 00430ab0)
CALIBRATION_ROW(365, 00430f90)
CALIBRATION_ROW(366, 00431470)
CALIBRATION_ROW(367, 00431950)
CALIBRATION_ROW(368, 00431e30)
CALIBRATION_ROW(369, 00432310)
CALIBRATION_ROW(370, 004327f0)
#undef CALIBRATION_ROW
} // namespace nr2003::core or nr2003::server
