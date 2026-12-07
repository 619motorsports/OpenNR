#include "../platform/msvc_alias.h"
#include <cstdint>

#pragma STDC FENV_ACCESS ON

namespace nr::graphics {
using DxgInitializer = void (__cdecl*)();

// 100A3000. Slots follow native order; the first slot is null.
#define DXG_STARTUP_ROWS(RATIO, NATIVE) \
    RATIO(10001840, 100b5860, 2) /* 1 */ \
    RATIO(10004150, 100b5870, 5) /* 2 */ \
    RATIO(10004180, 100b5874, 1) /* 3 */ \
    RATIO(100041b0, 100b5878, 3) /* 4 */ \
    RATIO(100041e0, 100b586c, 0) /* 5 */ \
    RATIO(10004210, 100b587c, 4) /* 6 */ \
    RATIO(100062f0, 100b5884, 5) /* 7 */ \
    RATIO(10006320, 100b5888, 1) /* 8 */ \
    RATIO(10006350, 100b588c, 3) /* 9 */ \
    RATIO(10006380, 100b5880, 0) /* 10 */ \
    RATIO(100063b0, 100b5890, 4) /* 11 */ \
    RATIO(10006e50, 100b58a8, 5) /* 12 */ \
    RATIO(10006e80, 100b58ac, 1) /* 13 */ \
    RATIO(10006eb0, 100b58b0, 3) /* 14 */ \
    RATIO(10006ee0, 100b58a4, 0) /* 15 */ \
    RATIO(10006f10, 100b58b4, 4) /* 16 */ \
    NATIVE(10006f40) /* 17 */ \
    NATIVE(10007410) /* 18 */ \
    RATIO(10007820, 100b58d4, 5) /* 19 */ \
    RATIO(10007850, 100b58d8, 1) /* 20 */ \
    RATIO(10007880, 100b58dc, 3) /* 21 */ \
    RATIO(100078b0, 100b58d0, 0) /* 22 */ \
    RATIO(100078e0, 100b58e0, 4) /* 23 */ \
    RATIO(10008d10, 100b5990, 5) /* 24 */ \
    RATIO(10008d40, 100b5a9c, 1) /* 25 */ \
    RATIO(10008d70, 100b5aa4, 3) /* 26 */ \
    RATIO(10008da0, 100b598c, 0) /* 27 */ \
    RATIO(10008dd0, 100b5aa8, 4) /* 28 */ \
    NATIVE(1000a210) /* 29 */ \
    RATIO(1000e0a0, 100b5ac0, 5) /* 30 */ \
    RATIO(1000e0d0, 100b5ac4, 1) /* 31 */ \
    RATIO(1000e100, 100b5ac8, 3) /* 32 */ \
    RATIO(1000e130, 100b5abc, 0) /* 33 */ \
    RATIO(1000e160, 100b5acc, 4) /* 34 */ \
    RATIO(10011610, 100b5adc, 5) /* 35 */ \
    RATIO(10011640, 100b5b60, 1) /* 36 */ \
    RATIO(10011670, 100b5b74, 3) /* 37 */ \
    RATIO(100116a0, 100b5ad8, 0) /* 38 */ \
    RATIO(100116d0, 100b5bd8, 4) /* 39 */ \
    RATIO(10014250, 100b5bf0, 5) /* 40 */ \
    RATIO(10014280, 100b5bf4, 1) /* 41 */ \
    RATIO(100142b0, 100b5bf8, 3) /* 42 */ \
    RATIO(100142e0, 100b5bec, 0) /* 43 */ \
    RATIO(10014310, 100b5bfc, 4) /* 44 */ \
    RATIO(10014bc0, 100b5c04, 5) /* 45 */ \
    RATIO(10014bf0, 100b5c08, 1) /* 46 */ \
    RATIO(10014c20, 100b5c0c, 3) /* 47 */ \
    RATIO(10014c50, 100b5c00, 0) /* 48 */ \
    RATIO(10014c80, 100b5c10, 4) /* 49 */ \
    NATIVE(10014cb0) /* 50 */ \
    RATIO(10016e20, 100b5c84, 5) /* 51 */ \
    RATIO(10016e50, 100b5c88, 1) /* 52 */ \
    RATIO(10016e80, 100b5c8c, 3) /* 53 */ \
    RATIO(10016eb0, 100b5c80, 0) /* 54 */ \
    RATIO(10016ee0, 100b5cb0, 4) /* 55 */ \
    NATIVE(10016f10) /* 56 */ \
    NATIVE(10016f60) /* 57 */ \
    NATIVE(10017790) /* 58 */ \
    NATIVE(10018cc0) /* 59 */ \
    RATIO(10019160, 100b5cd0, 5) /* 60 */ \
    RATIO(10019190, 100b5cd4, 1) /* 61 */ \
    RATIO(100191c0, 100b5cd8, 3) /* 62 */ \
    RATIO(100191f0, 100b5ccc, 0) /* 63 */ \
    RATIO(10019220, 100b5cdc, 4) /* 64 */ \
    RATIO(1001c960, 100b5cf4, 5) /* 65 */ \
    RATIO(1001c990, 100b5cf8, 1) /* 66 */ \
    RATIO(1001c9c0, 100b5cfc, 3) /* 67 */ \
    RATIO(1001c9f0, 100b5cf0, 0) /* 68 */ \
    RATIO(1001ca20, 100b5d00, 4) /* 69 */ \
    NATIVE(1001ca50) /* 70 */ \
    RATIO(1001d5d0, 100b61a8, 5) /* 71 */ \
    RATIO(1001d600, 100b6230, 1) /* 72 */ \
    RATIO(1001d630, 100b6338, 3) /* 73 */ \
    RATIO(1001d660, 100b61a4, 0) /* 74 */ \
    RATIO(1001d690, 100b633c, 4) /* 75 */ \
    NATIVE(1001d6c0) /* 76 */ \
    NATIVE(1001d700) /* 77 */ \
    NATIVE(1001ed00) /* 78 */ \
    NATIVE(1001ed20) /* 79 */ \
    RATIO(10020e70, 100b69d4, 5) /* 80 */ \
    RATIO(10020ea0, 100b6a28, 1) /* 81 */ \
    RATIO(10020ed0, 100b6a2c, 3) /* 82 */ \
    RATIO(10020f00, 100b69d0, 0) /* 83 */ \
    RATIO(10020f30, 100b6a88, 4) /* 84 */ \
    NATIVE(10020f60) /* 85 */ \
    NATIVE(10020fb0) /* 86 */ \
    NATIVE(10021000) /* 87 */ \
    NATIVE(10021050) /* 88 */ \
    NATIVE(100210a0) /* 89 */ \
    NATIVE(100210f0) /* 90 */ \
    NATIVE(10021140) /* 91 */ \
    NATIVE(10021190) /* 92 */ \
    NATIVE(100211e0) /* 93 */ \
    NATIVE(10021230) /* 94 */ \
    NATIVE(10021280) /* 95 */ \
    NATIVE(100212e0) /* 96 */ \
    NATIVE(10021340) /* 97 */ \
    NATIVE(100277d0) /* 98 */ \
    RATIO(100286d0, 100b6ab4, 5) /* 99 */ \
    RATIO(10028700, 100b6ab8, 1) /* 100 */ \
    RATIO(10028730, 100b6abc, 3) /* 101 */ \
    RATIO(10028760, 100b6ab0, 0) /* 102 */ \
    RATIO(10028790, 100b6ac0, 4) /* 103 */ \
    RATIO(10029530, 100b6adc, 5) /* 104 */ \
    RATIO(10029560, 100b6ae0, 1) /* 105 */ \
    RATIO(10029590, 100b6ae4, 3) /* 106 */ \
    RATIO(100295c0, 100b6ad8, 0) /* 107 */ \
    RATIO(100295f0, 100b6ae8, 4) /* 108 */ \
    RATIO(10029a70, 100b6b18, 5) /* 109 */ \
    RATIO(10029aa0, 100b6b70, 1) /* 110 */ \
    RATIO(10029ad0, 100b6b94, 3) /* 111 */ \
    RATIO(10029b00, 100b6b14, 0) /* 112 */ \
    RATIO(10029b30, 100b6ba8, 4) /* 113 */ \
    NATIVE(10029b60) /* 114 */ \
    NATIVE(10029bb0) /* 115 */ \
    NATIVE(10029c00) /* 116 */ \
    NATIVE(10029c50) /* 117 */ \
    NATIVE(10029ca0) /* 118 */ \
    NATIVE(10029cf0) /* 119 */ \
    NATIVE(10029d40) /* 120 */ \
    NATIVE(10029d90) /* 121 */ \
    NATIVE(10029de0) /* 122 */ \
    NATIVE(10029e30) /* 123 */ \
    NATIVE(10029e80) /* 124 */ \
    NATIVE(10032d10) /* 125 */ \
    RATIO(10033c50, 100b6bfc, 5) /* 126 */ \
    RATIO(10033c80, 100b6c00, 1) /* 127 */ \
    RATIO(10033cb0, 100b6c04, 3) /* 128 */ \
    RATIO(10033ce0, 100b6bf8, 0) /* 129 */ \
    RATIO(10033d10, 100b6c08, 4) /* 130 */ \
    RATIO(100347d0, 100b6c18, 5) /* 131 */ \
    RATIO(10034800, 100b6c1c, 1) /* 132 */ \
    RATIO(10034830, 100b6c20, 3) /* 133 */ \
    RATIO(10034860, 100b6c14, 0) /* 134 */ \
    RATIO(10034890, 100b6c24, 4) /* 135 */ \
    NATIVE(100348c0) /* 136 */ \
    NATIVE(10037c70) /* 137 */ \
    RATIO(100381a0, 100b6c44, 5) /* 138 */ \
    RATIO(100381d0, 100b6c48, 1) /* 139 */ \
    RATIO(10038200, 100b760c, 3) /* 140 */ \
    RATIO(10038230, 100b6c40, 0) /* 141 */ \
    RATIO(10038260, 100b7610, 4) /* 142 */ \
    NATIVE(10038290) /* 143 */ \
    RATIO(10038bb0, 100b7bc8, 5) /* 144 */ \
    RATIO(10038be0, 100b7bcc, 1) /* 145 */ \
    RATIO(10038c10, 100b7bd0, 3) /* 146 */ \
    RATIO(10038c40, 100b7bc4, 0) /* 147 */ \
    RATIO(10038c70, 100b7bd4, 4) /* 148 */ \
    RATIO(10039680, 100b7bdc, 5) /* 149 */ \
    RATIO(100396b0, 100b7bec, 1) /* 150 */ \
    RATIO(100396e0, 100b7bf0, 3) /* 151 */ \
    RATIO(10039710, 100b7bd8, 0) /* 152 */ \
    RATIO(10039740, 100b7bf4, 4) /* 153 */ \
    NATIVE(1003a030) /* 154 */ \
    NATIVE(1003a050) /* 155 */ \
    NATIVE(1003a070) /* 156 */ \
    NATIVE(1003a090) /* 157 */ \
    RATIO(1003ba40, 100b7c08, 5) /* 158 */ \
    RATIO(1003ba70, 100b7c0c, 1) /* 159 */ \
    RATIO(1003baa0, 100b7c20, 3) /* 160 */ \
    RATIO(1003bad0, 100b7c04, 0) /* 161 */ \
    RATIO(1003bb00, 100b7c24, 4) /* 162 */ \
    NATIVE(1003bb30) /* 163 */ \
    NATIVE(1003bb80) /* 164 */ \
    NATIVE(1003bc70) /* 165 */ \
    NATIVE(1003e800) /* 166 */ \
    RATIO(1003f7d0, 100b9c94, 5) /* 167 */ \
    RATIO(1003f800, 100b9ca8, 1) /* 168 */ \
    RATIO(1003f830, 100b9cbc, 3) /* 169 */ \
    RATIO(1003f860, 100b9c90, 0) /* 170 */ \
    RATIO(1003f890, 100b9ce0, 4) /* 171 */ \
    NATIVE(1003f8c0) /* 172 */ \
    NATIVE(1003f910) /* 173 */ \
    NATIVE(1003f960) /* 174 */ \
    NATIVE(1004a2f0) /* 175 */ \
    RATIO(1004aa90, 100ba0ec, 5) /* 176 */ \
    RATIO(1004aac0, 100ba318, 1) /* 177 */ \
    RATIO(1004aaf0, 100bc324, 3) /* 178 */ \
    RATIO(1004ab20, 100ba0e8, 0) /* 179 */ \
    RATIO(1004ab50, 100bc328, 4) /* 180 */ \
    NATIVE(1004ab80) /* 181 */ \
    NATIVE(1004c940) /* 182 */ \
    RATIO(10052da0, 100c3260, 5) /* 183 */ \
    RATIO(10052dd0, 100c4678, 1) /* 184 */ \
    RATIO(10052e00, 100c4e80, 3) /* 185 */ \
    RATIO(10052e30, 100c325c, 0) /* 186 */ \
    RATIO(10052e60, 100c4e9c, 4) /* 187 */ \
    RATIO(100538a0, 100c56c0, 5) /* 188 */ \
    RATIO(100538d0, 100c56c4, 1) /* 189 */ \
    RATIO(10053900, 100c56c8, 3) /* 190 */ \
    RATIO(10053930, 100c56bc, 0) /* 191 */ \
    RATIO(10053960, 100c56cc, 4) /* 192 */ \
    RATIO(10054820, 100c5768, 5) /* 193 */ \
    RATIO(10054850, 100c5878, 1) /* 194 */ \
    RATIO(10054880, 100c5888, 3) /* 195 */ \
    RATIO(100548b0, 100c5764, 0) /* 196 */ \
    RATIO(100548e0, 100c588c, 4) /* 197 */ \
    NATIVE(10054910) /* 198 */ \
    NATIVE(100549a0) /* 199 */ \
    NATIVE(1005d810) /* 200 */ \
    NATIVE(100604f0) /* 201 */

#define DEFINE_RATIO(entry, output, recipe) volatile float dxg_startup_ratio_##output;
#define DECLARE_NATIVE(entry) void __cdecl dxg_cpp_init_##entry();
DXG_STARTUP_ROWS(DEFINE_RATIO, DECLARE_NATIVE)
#undef DECLARE_NATIVE
#undef DEFINE_RATIO

namespace {
struct Ratio { float numerator; float denominator; };

constexpr float as_float(std::uint32_t bits) { return __builtin_bit_cast(float, bits); }
constexpr Ratio recipes[]{
    {as_float(0x3f800000), as_float(0x3eb46dc6)},
    {as_float(0x3f800000), as_float(0x3f400000)},
    {as_float(0x3f800000), as_float(0x400ccccd)},
    {as_float(0x3f800000), as_float(0x40c851ec)},
    {as_float(0x3f800000), as_float(0x432f0000)},
    {as_float(0x45a50000), as_float(0x4051eb85)},
};
NR_ASSERT_LAYOUT_32((sizeof(long double) > sizeof(double)), "");

// Keep the division and binary32 store under the current x87 control word.
template<unsigned Recipe>
void initialize_ratio(volatile float& value) {
    const auto& ratio = static_cast<const volatile Ratio&>(recipes[Recipe]);
    value = static_cast<float>(static_cast<long double>(ratio.numerator) / ratio.denominator);
}

#define DEFINE_RATIO(entry, output, recipe) \
    void __cdecl dxg_cpp_init_##entry() { initialize_ratio<recipe>(dxg_startup_ratio_##output); }
#define SKIP_NATIVE(entry)
DXG_STARTUP_ROWS(DEFINE_RATIO, SKIP_NATIVE)
#undef SKIP_NATIVE
#undef DEFINE_RATIO
}

#define RATIO_ENTRY(entry, output, recipe) dxg_cpp_init_##entry,
#define NATIVE_ENTRY(entry) dxg_cpp_init_##entry,
extern const DxgInitializer dxg_cpp_initializers_100a3000[]{
    nullptr,
    DXG_STARTUP_ROWS(RATIO_ENTRY, NATIVE_ENTRY)
};
#undef NATIVE_ENTRY
#undef RATIO_ENTRY
#undef DXG_STARTUP_ROWS

NR_ASSERT_LAYOUT_32((sizeof(dxg_cpp_initializers_100a3000) == 0x328), "");
}
