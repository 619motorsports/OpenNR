#include "../platform/msvc_alias.h"
#include "ogl_depth_atlas.h"
#include "ogl_material_draw.h"
#include "ogl_perspective_view.h"

#include <cstddef>
#include <cstring>

namespace nr::graphics {

// Loader-zero storage; the CRT callbacks below write the initial rows.
alignas(4) std::uint8_t ogl_material_draw_view_1016fa80[0x40]{};
alignas(4) std::uint8_t ogl_material_draw_view_1016fac0[192 * 16]{};
alignas(4) std::uint8_t ogl_material_draw_view_101738e0[192 * 12]{};
alignas(4) std::uint8_t ogl_material_draw_view_101749e0[256 * 16]{};
alignas(4) std::uint8_t ogl_material_draw_view_101759e0[256 * 12]{};
alignas(4) std::uint8_t ogl_material_draw_view_101785e4[64 * 16]{};
alignas(4) std::uint8_t ogl_material_draw_view_101789e4[64 * 16]{};
alignas(4) std::uint8_t ogl_material_draw_view_10178de4[64 * 16]{};
alignas(4) std::uint8_t ogl_material_draw_view_101791e4[64 * 12]{};
alignas(4) std::uint8_t ogl_material_draw_view_101794e4[64 * 12]{};
alignas(4) std::uint8_t ogl_material_draw_view_101797e4[64 * 12]{};

// Draw scratch windows for the 192- and 256-row batches and the expanded strip.
alignas(4) std::uint8_t ogl_material_draw_view_101726d0[192 * 8]{};
alignas(4) std::uint8_t ogl_material_draw_view_10172cd0[192 * 16]{};
alignas(4) std::uint8_t ogl_material_draw_view_101741e0[256 * 8]{};
alignas(4) std::uint8_t ogl_material_draw_view_101765e0[256 * 16]{};
alignas(4) std::uint8_t ogl_material_draw_view_101775e0[256 * 8]{};
alignas(4) std::uint8_t ogl_material_draw_view_10177de0[512 * 4]{};
alignas(4) std::uint8_t ogl_material_draw_view_101785e0[4]{};
alignas(4) std::uint8_t ogl_material_draw_view_10179ae4[64 * 4]{};
alignas(4) std::uint8_t ogl_material_draw_view_10179be4[0x200]{};

using DrawWord = std::uint8_t[4];

// Draw and atlas defaults from the file-backed data section.
alignas(4) DrawWord ogl_material_draw_view_10071aa0{0xff, 0xff, 0xff, 0xff};
std::uint8_t ogl_material_draw_view_10072400[1]{1};
alignas(4) DrawWord ogl_material_draw_view_10072408{0x20};
alignas(4) DrawWord ogl_depth_atlas_view_1007240c{0, 0, 0x80, 0x3f};
alignas(4) DrawWord ogl_depth_atlas_view_10072410{0, 0, 0x80, 0x3f};
std::uint8_t ogl_material_draw_view_10072414[1]{1};
alignas(4) DrawWord ogl_material_draw_view_10072418{0xcd, 0xcc, 0xcc, 0xbe};
alignas(4) DrawWord ogl_material_draw_view_1007241c{0xcd, 0xcc, 0xcc, 0xbe};

// The atlas collector fills up to eight section pointers at 1016FA5C.
alignas(4) std::uint8_t ogl_depth_atlas_view_1016fa5c[8 * 4]{};
alignas(4) DrawWord ogl_depth_atlas_view_1016d974{};

// Draw setup accesses 23 separate DWORDs and one byte at 10179DE4..10179E40.
alignas(4) DrawWord ogl_material_draw_view_10179de4{};
alignas(4) DrawWord ogl_material_draw_view_10179de8{};
alignas(4) DrawWord ogl_material_draw_view_10179dec{};
alignas(4) DrawWord ogl_material_draw_view_10179df0{};
alignas(4) DrawWord ogl_material_draw_view_10179df4{};
alignas(4) DrawWord ogl_material_draw_view_10179df8{};
alignas(4) DrawWord ogl_material_draw_view_10179dfc{};
alignas(4) DrawWord ogl_material_draw_view_10179e00{};
alignas(4) DrawWord ogl_material_draw_view_10179e04{};
alignas(4) DrawWord ogl_material_draw_view_10179e08{};
alignas(4) DrawWord ogl_material_draw_view_10179e0c{};
alignas(4) DrawWord ogl_material_draw_view_10179e10{};
alignas(4) DrawWord ogl_material_draw_view_10179e14{};
alignas(4) DrawWord ogl_material_draw_view_10179e18{};
alignas(4) DrawWord ogl_material_draw_view_10179e1c{};
alignas(4) DrawWord ogl_material_draw_view_10179e20{};
alignas(4) DrawWord ogl_material_draw_view_10179e24{};
alignas(4) DrawWord ogl_material_draw_view_10179e28{};
alignas(4) DrawWord ogl_material_draw_view_10179e2c{};
alignas(4) DrawWord ogl_material_draw_view_10179e30{};
alignas(4) DrawWord ogl_material_draw_view_10179e34{};
alignas(4) DrawWord ogl_material_draw_view_10179e38{};
alignas(4) DrawWord ogl_material_draw_view_10179e3c{};
std::uint8_t ogl_material_draw_view_10179e40[1]{};

// The UV rows, weights and build scratch share this native address range.
alignas(8) std::uint8_t ogl_material_draw_view_10179e48[0x900]{};
alignas(4) DrawWord ogl_material_draw_view_1017a748{};
alignas(4) DrawWord ogl_material_draw_view_1017a74c{};
alignas(4) DrawWord ogl_material_draw_view_1017a750{};
alignas(4) DrawWord ogl_material_draw_view_1017a754{};
alignas(4) DrawWord ogl_depth_atlas_view_1017a758{};
alignas(4) DrawWord ogl_material_draw_view_1017a75c{};
alignas(4) DrawWord ogl_material_draw_view_1017a760{};
alignas(4) DrawWord ogl_material_draw_view_1017a764{};
alignas(4) DrawWord ogl_material_draw_view_1017a768{};
alignas(4) DrawWord ogl_material_draw_view_1017a76c{};
std::uint8_t ogl_depth_atlas_view_1017a770[1]{};
alignas(4) DrawWord ogl_depth_atlas_view_1017a918{};
alignas(4) DrawWord ogl_depth_atlas_view_1017a91c{};
std::uint8_t ogl_depth_atlas_view_1017a920[1]{};

namespace {

template <std::size_t Bytes>
void initialize_four_float_rows(std::uint8_t (&bank)[Bytes]) {
    constexpr std::uint32_t row[]{0, 0, 0, 0x3f800000};
    NR_ASSERT_LAYOUT_32((Bytes % sizeof(row) == 0), "");
    for (std::size_t offset = 0; offset < Bytes; offset += sizeof(row)) {
        std::memcpy(bank + offset, row, sizeof(row));
    }
}

}  // namespace

// 100373E0 -> 100373F0 initializes the material matrix at 1016FA80.
void __cdecl initialize_ogl_static_100373e0() {
    initialize_ogl_perspective_matrix_10058a70(ogl_material_draw_view_1016fa80);
}

// 10043190 jumps to the 192-row loop at 100431A0.
void __cdecl initialize_ogl_static_10043190() {
    initialize_four_float_rows(ogl_material_draw_view_1016fac0);
}

// 100431D0 jumps to the 192-row loop at 100431E0.
void __cdecl initialize_ogl_static_100431d0() {
    std::memset(ogl_material_draw_view_101738e0, 0, sizeof(ogl_material_draw_view_101738e0));
}

// 100452D0 jumps to 100452E0; the eight banks are written in this order.
void __cdecl initialize_ogl_static_100452d0() {
    initialize_four_float_rows(ogl_material_draw_view_101749e0);
    std::memset(ogl_material_draw_view_101759e0, 0, sizeof(ogl_material_draw_view_101759e0));
    initialize_four_float_rows(ogl_material_draw_view_101785e4);
    initialize_four_float_rows(ogl_material_draw_view_101789e4);
    initialize_four_float_rows(ogl_material_draw_view_10178de4);
    std::memset(ogl_material_draw_view_101791e4, 0, sizeof(ogl_material_draw_view_101791e4));
    std::memset(ogl_material_draw_view_101794e4, 0, sizeof(ogl_material_draw_view_101794e4));
    std::memset(ogl_material_draw_view_101797e4, 0, sizeof(ogl_material_draw_view_101797e4));
}

}  // namespace nr::graphics
