#include "../platform/msvc_alias.h"
#include "main_image.h"
#include "core/crt_curve_math.h"
#include "core/game_server_phase_service.h"
#include "core/series_profiles.h"
#include "main_bitmap.h"
#include "menus/bff_input.h"
#include "menus/sound_curves.h"
#include "network/session_chat.h"
#include "physics/track_coordinates.h"
#include "pixels.h"
#include "renderer_texture_descriptor.h"
#include "runtime/rts.h"
#include "startup_image_decode.h"
#include "startup_window.h"

#include <cstring>

extern "C" __declspec(dllimport) unsigned long long __cdecl rdtsc();
extern "C" const float main_x87_literal_006ee4d0;

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}

namespace nr2003::menus {

using core::crt_ftol_double;
using core::crt_pow_double;
using core::format_006c4f81;
using core::main_zero_state_00761000;
using core::server_phase_margin_006f3fe8;
using graphics::construct_startup_color_00465b80;
using graphics::read_startup_argb4444_004e8d70;
using nr::graphics::PixelSurface;
using nr::physics::track_one_006e97d8;

std::int32_t __cdecl read_bitmap_surface_005d58e0(PapyFile *, void **);
std::int32_t __cdecl read_main_surface_005eb930(void **, PapyFile *);

// NR2003.exe 0x006f380c contains one deleting destructor entry.
void *image_table_006f380c[] = {
    reinterpret_cast<void *>(destroy_image_004e8de0)};

// NR2003.exe 0x005eba40. See docs/graphics.md.
void __cdecl release_main_surface_005eba40(void *value) {
  auto surface = static_cast<nr::graphics::PixelSurface *>(value);
  main_surface_bytes_00f6e884 -= surface->allocation_size;
  surface->allocation_size = 0;
  if (surface->pixels != nullptr)
    ::_memFree(surface->pixels);
  surface->pixels = nullptr;
  ::_memFree(surface);
}

// NR2003.exe 0x005d7be0. See docs/graphics.md.
void __fastcall clear_image_005d7be0(MainImage *image) {
  image->table = image_table_006f380c;
  if (image->frames != nullptr)
    ::_memFree(image->frames);
  image->frames = nullptr;
  if (image->surface != nullptr)
    release_main_surface_005eba40(image->surface);
  image->surface = nullptr;
  if (image->name != nullptr)
    ::_memFree(image->name);
  image->name = nullptr;
  image->frame_count = 0;
}

// NR2003.exe 0x004e8de0. The unused EDX argument retains the native destructor
// ABI.
MainImage *__fastcall destroy_image_004e8de0(MainImage *image, void *,
                                             std::uint32_t flags) {
  clear_image_005d7be0(image);
  if ((flags & 1) != 0 && image != nullptr)
    ::_memFree(image);
  return image;
}

static std::int32_t read_stp_surface(void **surface, ::PapyFile *file) {
  return read_main_surface_005eb930(surface,
                                    reinterpret_cast<PapyFile *>(file));
}

// Main 005D7B40.
std::int32_t MainImage::decode_stp_005d7b40(const char *path, PapyFile *file) {
  return graphics::detail::decode_stp<MainImage, read_stp_surface>(
      this, path, reinterpret_cast<::PapyFile *>(file));
}

// NR2003.exe 0x005d7da0. See docs/graphics.md.
std::int32_t MainImage::adopt_surface_005d7da0(void *pixels, std::int32_t count,
                                               void *descriptors) {
  if (surface != nullptr || frame_count > 0 || count < 1 || pixels == nullptr)
    return 0;
  surface = pixels;
  frame_count = count;
  void *allocation = nullptr;
  const auto allocated = ::_memAlloc(&allocation, 16);
  name = static_cast<int>(allocated) != 0 ? static_cast<char *>(allocation)
                                          : nullptr;
  if (name == nullptr)
    return 0;
  const auto previous = image_id_counter_00f5e878 & 0xffff;
  image_id_counter_00f5e878 =
      (image_id_counter_00f5e878 & 0xffff0000) | ((previous + 1) & 0xffff);
  const auto timestamp = static_cast<std::uint32_t>(::rdtsc());
  nr2003::core::format_006c4f81(name, "%08x_%u", timestamp, previous);
  frames = descriptors;
  return 1;
}

// NR2003.exe 0x005d3ad0. See docs/graphics.md.
std::int32_t __cdecl load_stp_005d3ad0(PapyFile *file, void **output) {
  *output = nullptr;
  void *allocation = nullptr;
  if (static_cast<int>(::_memAlloc(&allocation, 24)) != 0 &&
      allocation != nullptr) {
    auto image = static_cast<MainImage *>(allocation);
    *image = {image_table_006f380c, 1, nullptr, nullptr, nullptr, 0};
    const auto path = ::fileName(reinterpret_cast<::PapyFile *>(file));
    if (image->decode_stp_005d7b40(path, file) == 1) {
      *output = image;
      return 1;
    }
    --image->references;
    if (static_cast<std::int32_t>(image->references) < 1) {
      using Destroy = MainImage *(__thiscall *)(MainImage *, std::uint32_t);
      reinterpret_cast<Destroy>(image->table[0])(image, 1);
    }
  }
  return 0;
}

// NR2003.exe 0x005d5670. See docs/graphics.md.
std::int32_t __cdecl load_bitmap_005d5670(PapyFile *file, void **output) {
  *output = nullptr;
  void *surface = nullptr;
  if (read_bitmap_surface_005d58e0(file, &surface) != 1)
    return 0;
  void *allocation = nullptr;
  const auto image_allocated = ::_memAlloc(&allocation, 24);
  auto image = static_cast<int>(image_allocated) != 0
                   ? static_cast<MainImage *>(allocation)
                   : nullptr;
  if (image != nullptr)
    *image = {image_table_006f380c, 1, nullptr, nullptr, nullptr, 0};
  allocation = nullptr;
  const auto frames_allocated = ::_memAlloc(&allocation, 12);
  auto descriptor = static_cast<int>(frames_allocated) != 0
                        ? static_cast<std::uint16_t *>(allocation)
                        : nullptr;
  if (image != nullptr) {
    if (descriptor != nullptr) {
      const auto pixels = static_cast<nr::graphics::PixelSurface *>(surface);
      descriptor[0] = 0;
      descriptor[1] = 0;
      descriptor[2] = static_cast<std::uint16_t>(pixels->width);
      descriptor[3] = static_cast<std::uint16_t>(pixels->height);
      descriptor[4] = 0;
      descriptor[5] = 0;
      if (image->adopt_surface_005d7da0(surface, 1, descriptor) != 0) {
        *output = image;
        return 1;
      }
    }
    --image->references;
    if (static_cast<std::int32_t>(image->references) < 1) {
      using Destroy = MainImage *(__thiscall *)(MainImage *, std::uint32_t);
      reinterpret_cast<Destroy>(image->table[0])(image, 1);
    }
  }
  if (descriptor != nullptr)
    ::_memFree(descriptor);
  release_main_surface_005eba40(surface);
  return 0;
}

// NR2003.exe 0x005d3930. See docs/graphics.md.
bool __cdecl bind_bitmap_005d3930(void *value, void **output) {
  if (renderer_00f5e874 == nullptr)
    return false;
  using Bind = std::int32_t(__thiscall *)(void *, void **, void *);
  auto table = *static_cast<void ***>(renderer_00f5e874);
  const auto result = reinterpret_cast<Bind>(table[0x110 / 4])(
      renderer_00f5e874, output, value);
  auto image = static_cast<MainImage *>(value);
  --image->references;
  if (static_cast<std::int32_t>(image->references) < 1) {
    using Destroy = MainImage *(__thiscall *)(MainImage *, std::uint32_t);
    reinterpret_cast<Destroy>(image->table[0])(image, 1);
  }
  return result == 1;
}

namespace {

// Write a BGRA color (b=color[0], g=color[1], r=color[2], a=color[3]) to a
// PixelSurface in any of the seven uncompressed formats (3..9).
void write_surface_pixel(PixelSurface *surface, const std::uint8_t color[4],
                         std::int32_t x, std::int32_t y) {
  std::uint8_t copied[4];
  reinterpret_cast<BitmapColorView *>(copied)->copy_bitmap_color_00446e70(
      color);

  const std::uint8_t b = copied[0];
  const std::uint8_t g = copied[1];
  const std::uint8_t r = copied[2];
  const std::uint8_t a = copied[3];
  std::uint8_t *row =
      surface->pixels + static_cast<std::intptr_t>(surface->stride) * y;

  switch (surface->format) {
  case 3: { // RGB565
    const std::uint16_t packed = static_cast<std::uint16_t>(
        ((static_cast<std::uint32_t>(r) & 0xf8u) << 8) |
        ((static_cast<std::uint32_t>(g) & 0xfcu) << 3) |
        (static_cast<std::uint32_t>(b) >> 3));
    *reinterpret_cast<std::uint16_t *>(row + x * 2) = packed;
    break;
  }
  case 4: { // ARGB1555
    const std::uint16_t packed = static_cast<std::uint16_t>(
        ((static_cast<std::uint32_t>(a) & 0x80u) << 8) |
        ((static_cast<std::uint32_t>(r) & 0xf8u) << 7) |
        ((static_cast<std::uint32_t>(g) & 0xf8u) << 2) |
        (static_cast<std::uint32_t>(b) >> 3));
    *reinterpret_cast<std::uint16_t *>(row + x * 2) = packed;
    break;
  }
  case 5: { // ARGB4444
    const std::uint16_t packed = static_cast<std::uint16_t>(
        ((static_cast<std::uint32_t>(a) & 0xf0u) << 8) |
        ((static_cast<std::uint32_t>(r) & 0xf0u) << 4) |
        (static_cast<std::uint32_t>(g) & 0xf0u) |
        (static_cast<std::uint32_t>(b) >> 4));
    *reinterpret_cast<std::uint16_t *>(row + x * 2) = packed;
    break;
  }
  case 6: { // RGB24
    std::uint8_t *dst = row + x * 3;
    dst[0] = r;
    dst[1] = g;
    dst[2] = b;
    break;
  }
  case 7: { // BGRA32
    std::uint8_t *dst = row + x * 4;
    dst[0] = b;
    dst[1] = g;
    dst[2] = r;
    dst[3] = a;
    break;
  }
  case 8: // Luminance8 (red channel)
    row[x] = r;
    break;
  case 9: // Alpha8
    row[x] = a;
    break;
  default:
    break;
  }
}

std::uint16_t read_u16_le(const std::uint8_t *p) {
  std::uint16_t v = 0;
  std::memcpy(&v, p, sizeof(v));
  return v;
}

} // namespace

// STP dimensions and pixel readback. The packed readers also serve textures.

// Main 005D4980. STP's surface comes from the image's +C field. The second
// surface read follows the width store in case outputs alias either object.
void __cdecl read_stp_dimensions_005d4980(const void *image_ptr,
                                          std::int32_t *out_width,
                                          std::int32_t *out_height) {
  const auto *image = static_cast<const MainImage *>(image_ptr);
  const auto *surface_w = static_cast<const PixelSurface *>(image->surface);
  *out_width = surface_w->width;
  const auto *surface_h = static_cast<const PixelSurface *>(
      *reinterpret_cast<void *const volatile *>(&image->surface));
  *out_height = surface_h->height;
}

// Main 005D5390. ECX=surface, unused EDX, stack=(output,x,y).
std::uint8_t *__fastcall read_surface_rgb565_005d5390(
    const PixelSurface *surface, void *, std::uint8_t *output, std::int32_t x,
    std::int32_t y) {
  const std::uint8_t *row =
      surface->pixels + static_cast<std::intptr_t>(surface->stride) * y;
  const std::uint16_t packed =
      *reinterpret_cast<const std::uint16_t *>(row + x * 2);
  const std::uint8_t b5 = static_cast<std::uint8_t>(packed << 3);
  const std::uint8_t g6 = static_cast<std::uint8_t>((packed >> 3) & 0xfcu);
  const std::uint8_t r5 = static_cast<std::uint8_t>((packed >> 8) & 0xf8u);
  output[0] = static_cast<std::uint8_t>(b5 | (b5 >> 5));
  output[1] = static_cast<std::uint8_t>(g6 | (g6 >> 6));
  output[2] = static_cast<std::uint8_t>(r5 | (r5 >> 5));
  output[3] = 0xff;
  return output;
}

// Main 005D53F0. ECX=surface, unused EDX, stack=(output,x,y).
std::uint8_t *__fastcall read_surface_argb1555_005d53f0(
    const PixelSurface *surface, void *, std::uint8_t *output, std::int32_t x,
    std::int32_t y) {
  const std::uint8_t *row =
      surface->pixels + static_cast<std::intptr_t>(surface->stride) * y;
  const std::uint16_t packed =
      *reinterpret_cast<const std::uint16_t *>(row + x * 2);
  const std::uint8_t b5 = static_cast<std::uint8_t>(packed << 3);
  const std::uint8_t g5 = static_cast<std::uint8_t>((packed >> 2) & 0xf8u);
  const std::uint8_t r5 = static_cast<std::uint8_t>((packed >> 7) & 0xf8u);
  output[0] = static_cast<std::uint8_t>(b5 | (b5 >> 5));
  output[1] = static_cast<std::uint8_t>(g5 | (g5 >> 5));
  output[2] = static_cast<std::uint8_t>(r5 | (r5 >> 5));
  output[3] = (packed & 0x8000u) != 0 ? 0xff : 0x00;
  return output;
}

// Main 005D5490. ECX=surface, unused EDX, stack=(output,x,y).
std::uint8_t *__fastcall read_surface_alpha8_005d5490(
    const PixelSurface *surface, void *, std::uint8_t *output, std::int32_t x,
    std::int32_t y) {
  const std::uint8_t alpha =
      surface->pixels[static_cast<std::intptr_t>(surface->stride) * y + x];
  output[0] = 0xff;
  output[1] = 0xff;
  output[2] = 0xff;
  output[3] = alpha;
  return output;
}

// Main 005D49A0: packed BGRA output. Returns 0 only when image+0xC is null.
std::int32_t __cdecl read_stp_pixels_005d49a0(const void *image_ptr,
                                              std::uint8_t *output) {
  const auto *image = static_cast<const MainImage *>(image_ptr);
  const auto *surface = static_cast<const PixelSurface *>(image->surface);
  if (surface == nullptr)
    return 0;

  for (std::int32_t y = 0; y < surface->height; ++y) {
    for (std::int32_t x = 0; x < surface->width; ++x) {
      std::uint8_t color[4];
      switch (surface->format) {
      case 3:
        read_surface_rgb565_005d5390(surface, nullptr, color, x, y);
        break;
      case 4:
        read_surface_argb1555_005d53f0(surface, nullptr, color, x, y);
        break;
      case 5:
        read_startup_argb4444_004e8d70(surface, nullptr, color, x, y);
        break;
      case 6: {
        const std::uint8_t *p =
            surface->pixels +
            static_cast<std::intptr_t>(surface->stride) * y + x * 3;
        construct_startup_color_00465b80(color, nullptr, p[0], p[1], p[2],
                                         0xff);
        break;
      }
      case 7: {
        const std::uint8_t *p =
            surface->pixels +
            static_cast<std::intptr_t>(surface->stride) * y + x * 4;
        construct_startup_color_00465b80(color, nullptr, p[2], p[1], p[0],
                                         p[3]);
        break;
      }
      case 8: {
        const std::uint8_t lum =
            surface->pixels[static_cast<std::intptr_t>(surface->stride) * y +
                            x];
        construct_startup_color_00465b80(color, nullptr, lum, lum, lum, 0xff);
        break;
      }
      case 9:
        read_surface_alpha8_005d5490(surface, nullptr, color, x, y);
        break;
      case 10:
      case 11:
        color[0] = 0;
        color[1] = 0;
        color[2] = 0;
        color[3] = 0xff;
        break;
      default:
        construct_startup_color_00465b80(color, nullptr, 0, 0, 0, 0xff);
        break;
      }
      std::memcpy(output, color, 4);
      output += 4;
    }
  }
  return 1;
}

// Main block texture conversion.

// Main 005F3670: 8-byte DXT1/BC1 block decoder.
void __cdecl decode_surface_block_a_005f3670(
    const std::uint8_t *block, nr::graphics::PixelSurface *surface,
    std::int32_t base_x, std::int32_t base_y) {
  const std::uint16_t c0 = read_u16_le(block);
  const std::uint16_t c1 = read_u16_le(block + 2);
  std::uint32_t selectors =
      static_cast<std::uint32_t>(read_u16_le(block + 4)) |
      (static_cast<std::uint32_t>(read_u16_le(block + 6)) << 16);

  const std::uint8_t r0 = static_cast<std::uint8_t>((c0 >> 11) << 3);
  const std::uint8_t g0 = static_cast<std::uint8_t>((c0 >> 5) << 2);
  const std::uint8_t b0 = static_cast<std::uint8_t>(c0 << 3);
  const std::uint8_t r1 = static_cast<std::uint8_t>((c1 >> 11) << 3);
  const std::uint8_t g1 = static_cast<std::uint8_t>((c1 >> 5) << 2);
  const std::uint8_t b1 = static_cast<std::uint8_t>(c1 << 3);

  std::uint8_t palette[4][4];
  palette[0][0] = b0;
  palette[0][1] = g0;
  palette[0][2] = r0;
  palette[0][3] = 0xff;
  palette[1][0] = b1;
  palette[1][1] = g1;
  palette[1][2] = r1;
  palette[1][3] = 0xff;

  if (c0 > c1) {
    palette[2][0] = static_cast<std::uint8_t>((2u * b0 + b1) / 3u);
    palette[2][1] = static_cast<std::uint8_t>((2u * g0 + g1) / 3u);
    palette[2][2] = static_cast<std::uint8_t>((2u * r0 + r1) / 3u);
    palette[2][3] = 0xff;
    palette[3][0] = static_cast<std::uint8_t>((b0 + 2u * b1) / 3u);
    palette[3][1] = static_cast<std::uint8_t>((g0 + 2u * g1) / 3u);
    palette[3][2] = static_cast<std::uint8_t>((r0 + 2u * r1) / 3u);
    palette[3][3] = 0xff;
  } else {
    palette[2][0] = static_cast<std::uint8_t>((b0 + b1) >> 1);
    palette[2][1] = static_cast<std::uint8_t>((g0 + g1) >> 1);
    palette[2][2] = static_cast<std::uint8_t>((r0 + r1) >> 1);
    palette[2][3] = 0xff;
    palette[3][0] = 0;
    palette[3][1] = 0;
    palette[3][2] = 0;
    palette[3][3] = 0;
  }

  for (std::int32_t row = 0; row < 4; ++row) {
    const std::int32_t y = base_y + row;
    if (y >= surface->height) {
      selectors >>= 8;
      continue;
    }
    for (std::int32_t col = 0; col < 4; ++col) {
      const std::uint32_t index = selectors & 3u;
      selectors >>= 2;
      const std::int32_t x = base_x + col;
      if (x < surface->width) {
        write_surface_pixel(surface, palette[index], x, y);
      }
    }
  }
}

// Main 005F3B10: 16-byte DXT3/BC2 block decoder (explicit 4-bit alpha + 4-color
// block).
void __cdecl decode_surface_block_b_005f3b10(
    const std::uint8_t *block, nr::graphics::PixelSurface *surface,
    std::int32_t base_x, std::int32_t base_y) {
  const std::uint8_t *color_block = block + 8;
  const std::uint16_t c0 = read_u16_le(color_block);
  const std::uint16_t c1 = read_u16_le(color_block + 2);
  std::uint32_t selectors =
      static_cast<std::uint32_t>(read_u16_le(color_block + 4)) |
      (static_cast<std::uint32_t>(read_u16_le(color_block + 6)) << 16);

  const std::uint8_t r0 = static_cast<std::uint8_t>((c0 >> 11) << 3);
  const std::uint8_t g0 = static_cast<std::uint8_t>((c0 >> 5) << 2);
  const std::uint8_t b0 = static_cast<std::uint8_t>(c0 << 3);
  const std::uint8_t r1 = static_cast<std::uint8_t>((c1 >> 11) << 3);
  const std::uint8_t g1 = static_cast<std::uint8_t>((c1 >> 5) << 2);
  const std::uint8_t b1 = static_cast<std::uint8_t>(c1 << 3);

  std::uint8_t palette[4][4];
  palette[0][0] = b0;
  palette[0][1] = g0;
  palette[0][2] = r0;
  palette[0][3] = 0xff;
  palette[1][0] = b1;
  palette[1][1] = g1;
  palette[1][2] = r1;
  palette[1][3] = 0xff;
  palette[2][0] = static_cast<std::uint8_t>((2u * b0 + b1) / 3u);
  palette[2][1] = static_cast<std::uint8_t>((2u * g0 + g1) / 3u);
  palette[2][2] = static_cast<std::uint8_t>((2u * r0 + r1) / 3u);
  palette[2][3] = 0xff;
  palette[3][0] = static_cast<std::uint8_t>((b0 + 2u * b1) / 3u);
  palette[3][1] = static_cast<std::uint8_t>((g0 + 2u * g1) / 3u);
  palette[3][2] = static_cast<std::uint8_t>((r0 + 2u * r1) / 3u);
  palette[3][3] = 0xff;

  for (std::int32_t row = 0; row < 4; ++row) {
    std::uint16_t alpha_row = read_u16_le(block + row * 2);
    const std::int32_t y = base_y + row;
    if (y >= surface->height)
      break;
    for (std::int32_t col = 0; col < 4; ++col) {
      const std::uint8_t alpha = static_cast<std::uint8_t>(alpha_row << 4);
      alpha_row >>= 4;
      const std::uint32_t index = selectors & 3u;
      selectors >>= 2;
      const std::int32_t x = base_x + col;
      if (x < surface->width) {
        std::uint8_t color[4] = {palette[index][0], palette[index][1],
                                 palette[index][2], alpha};
        write_surface_pixel(surface, color, x, y);
      }
    }
  }
}

// Texture dimensions and readback.

// Main 005D4560. The mip texture owns dimensions at +1C/+20.
void __cdecl read_texture_dimensions_005d4560(const void *texture_ptr,
                                              std::int32_t *out_width,
                                              std::int32_t *out_height) {
  const auto *bytes = static_cast<const std::uint8_t *>(texture_ptr);
  *out_width = *reinterpret_cast<const std::int32_t *>(bytes + 0x1c);
  *out_height = *reinterpret_cast<const volatile std::int32_t *>(bytes + 0x20);
}

// Main 005D5460. ECX holds the surface. EDX is not an input.
std::uint8_t *__fastcall read_surface_luminance8_005d5460(
    const PixelSurface *surface, void *, std::uint8_t *output, std::int32_t x,
    std::int32_t y) {
  const std::uint8_t lum =
      surface->pixels[static_cast<std::intptr_t>(surface->stride) * y + x];
  output[0] = lum;
  output[1] = lum;
  output[2] = lum;
  output[3] = 0xff;
  return output;
}

// Main 005EAF20; private to the 005D4580 readback call. Format 0xA uses
// contiguous eight-byte blocks; the other route uses sixteen-byte blocks.
static PixelSurface *__fastcall convert_foreground_surface_005eaf20(
    const PixelSurface *source, void *, std::uint32_t target_format) {
  void *raw_dest = nullptr;
  if (create_main_surface_005eaa10(&raw_dest, target_format, source->width,
                                   source->height) == 0) {
    return static_cast<PixelSurface *>(raw_dest);
  }
  auto *dest = static_cast<PixelSurface *>(raw_dest);
  const std::uint8_t *block = source->pixels;
  if (source->format == 0xa) {
    for (std::int32_t y = 0; y < source->height; y += 4) {
      for (std::int32_t x = 0; x < source->width; x += 4) {
        decode_surface_block_a_005f3670(block, dest, x, y);
        block += 8;
      }
    }
  } else {
    for (std::int32_t y = 0; y < source->height; y += 4) {
      for (std::int32_t x = 0; x < source->width; x += 4) {
        decode_surface_block_b_005f3b10(block, dest, x, y);
        block += 16;
      }
    }
  }
  return dest;
}

// Main 005D4580 (not the STP entry).
std::int32_t __cdecl read_texture_pixels_005d4580(const void *texture_ptr,
                                                  std::uint8_t *output) {
  const auto *bytes = static_cast<const std::uint8_t *>(texture_ptr);
  auto *const *levels =
      *reinterpret_cast<PixelSurface *const *const *>(bytes + 0x30);
  if (levels == nullptr || levels[0] == nullptr)
    return 0;

  PixelSurface *surface = levels[0];
  if (surface->format == 0xa || surface->format == 0xb) {
    surface = convert_foreground_surface_005eaf20(surface, nullptr, 7);
  }

  for (std::int32_t y = 0; y < surface->height; ++y) {
    for (std::int32_t x = 0; x < surface->width; ++x) {
      std::uint8_t color[4];
      switch (surface->format) {
      case 3:
        read_surface_rgb565_005d5390(surface, nullptr, color, x, y);
        break;
      case 4:
        read_surface_argb1555_005d53f0(surface, nullptr, color, x, y);
        break;
      case 5:
        read_startup_argb4444_004e8d70(surface, nullptr, color, x, y);
        break;
      case 6: {
        const std::uint8_t *p =
            surface->pixels +
            static_cast<std::intptr_t>(surface->stride) * y + x * 3;
        construct_startup_color_00465b80(color, nullptr, p[0], p[1], p[2],
                                         0xff);
        break;
      }
      case 7: {
        const std::uint8_t *p =
            surface->pixels +
            static_cast<std::intptr_t>(surface->stride) * y + x * 4;
        construct_startup_color_00465b80(color, nullptr, p[2], p[1], p[0],
                                         p[3]);
        break;
      }
      case 8:
        read_surface_luminance8_005d5460(surface, nullptr, color, x, y);
        break;
      case 9:
        read_surface_alpha8_005d5490(surface, nullptr, color, x, y);
        break;
      default:
        construct_startup_color_00465b80(color, nullptr, 0, 0, 0, 0xff);
        break;
      }
      std::memcpy(output, color, 4);
      output += 4;
    }
  }

  auto *const *reloaded_levels =
      *reinterpret_cast<PixelSurface *const *const volatile *>(bytes + 0x30);
  PixelSurface *original =
      reloaded_levels != nullptr ? reloaded_levels[0] : nullptr;
  if (surface != original) {
    release_main_surface_005eba40(surface);
  }
  return 1;
}

// Pixel reads, rectangle sampling, and lower mip writes.

// Immutable binary32 operand 2.2f. The LUT (+80D480), inverse gamma (+80D880)
// and one-byte guard (+80D888) are views of the canonical Main zero arena.
static const float mip_gamma_power_006f8b10 = 0x1.19999ap+1f; // 0x400ccccc + 1

// Main 005EA640: ECX=source, stack=(out,x,y).
std::uint8_t *__fastcall read_surface_pixel_005ea640(
    const PixelSurface *surface, void *, std::uint8_t *output, std::int32_t x,
    std::int32_t y) {
  switch (surface->format) {
  case 3: {
    const std::uint16_t packed = *reinterpret_cast<const std::uint16_t *>(
        surface->pixels + static_cast<std::intptr_t>(surface->stride) * y +
        x * 2);
    const std::uint32_t b5 = static_cast<std::uint8_t>(packed << 3);
    const std::uint32_t g6 = static_cast<std::uint8_t>((packed >> 3) & 0xfcu);
    const std::uint32_t r5 = static_cast<std::uint8_t>((packed >> 8) & 0xf8u);
    construct_startup_color_00465b80(output, nullptr, r5 | (r5 >> 5),
                                     g6 | (g6 >> 6), b5 | (b5 >> 5), 0xff);
    return output;
  }
  case 4: {
    const std::uint16_t packed = *reinterpret_cast<const std::uint16_t *>(
        surface->pixels + static_cast<std::intptr_t>(surface->stride) * y +
        x * 2);
    const std::uint32_t b5 = static_cast<std::uint8_t>(packed << 3);
    const std::uint32_t g5 = static_cast<std::uint8_t>((packed >> 2) & 0xf8u);
    const std::uint32_t r5 = static_cast<std::uint8_t>((packed >> 7) & 0xf8u);
    const std::uint32_t a = (packed & 0x8000u) != 0 ? 0xffu : 0x00u;
    construct_startup_color_00465b80(output, nullptr, r5 | (r5 >> 5),
                                     g5 | (g5 >> 5), b5 | (b5 >> 5), a);
    return output;
  }
  case 5:
    read_startup_argb4444_004e8d70(surface, nullptr, output, x, y);
    return output;
  case 6: {
    const std::uint8_t *p =
        surface->pixels + static_cast<std::intptr_t>(surface->stride) * y +
        x * 3;
    output[0] = p[2];
    output[1] = p[1];
    output[2] = p[0];
    output[3] = 0xff;
    return output;
  }
  case 7: {
    const std::uint8_t *p =
        surface->pixels + static_cast<std::intptr_t>(surface->stride) * y +
        x * 4;
    output[0] = p[0];
    output[1] = p[1];
    output[2] = p[2];
    output[3] = p[3];
    return output;
  }
  case 8: {
    const std::uint8_t lum =
        surface->pixels[static_cast<std::intptr_t>(surface->stride) * y + x];
    output[0] = lum;
    output[1] = lum;
    output[2] = lum;
    output[3] = 0xff;
    return output;
  }
  case 9: {
    const std::uint8_t alpha =
        surface->pixels[static_cast<std::intptr_t>(surface->stride) * y + x];
    output[0] = 0xff;
    output[1] = 0xff;
    output[2] = 0xff;
    output[3] = alpha;
    return output;
  }
  case 10:
  case 11:
    output[0] = 0;
    output[1] = 0;
    output[2] = 0;
    output[3] = 0xff;
    return output;
  default:
    construct_startup_color_00465b80(output, nullptr, 0, 0, 0, 0xff);
    return output;
  }
}

// Main 005ED500: format-7 reader also used at 005F2C5F and 005F3008.
std::uint8_t *__fastcall read_surface_bgra_005ed500(
    const PixelSurface *surface, void *, std::uint8_t *output, std::int32_t x,
    std::int32_t y) {
  const std::uint8_t *p =
      surface->pixels + static_cast<std::intptr_t>(surface->stride) * y + x * 4;
  output[0] = p[0];
  output[1] = p[1];
  output[2] = p[2];
  output[3] = p[3];
  return output;
}

// Main 005EB320: gamma-aware alpha-weighted rectangle sampler for mip
// generation.
static std::uint8_t *__fastcall sample_mip_rectangle_005eb320(
    const PixelSurface *source, void *, std::uint8_t *output, std::int32_t x0,
    std::int32_t y0, std::int32_t x1, std::int32_t y1, std::uint32_t flags) {
  auto *gamma_lut = reinterpret_cast<float *>(main_zero_state_00761000 +
                                              0x80d480);
  const auto &inv_gamma =
      *reinterpret_cast<const float *>(main_zero_state_00761000 + 0x80d880);
  auto &gamma_initialized = main_zero_state_00761000[0x80d888];

  if (gamma_initialized == 0) {
    for (std::int32_t i = 0; i < 256; ++i) {
      gamma_lut[i] = static_cast<float>(crt_pow_double(
          static_cast<double>(i), static_cast<double>(mip_gamma_power_006f8b10)));
    }
    gamma_initialized = 1;
  }

  float sum_r = 0.0f;
  float sum_g = 0.0f;
  float sum_b = 0.0f;
  float sum_weight = 0.0f;
  std::uint32_t sum_alpha = 0;
  std::uint32_t sample_count = 0;

  for (std::int32_t y = y0; y < y1; ++y) {
    if (x0 >= x1)
      continue;
    sample_count += static_cast<std::uint32_t>(x1 - x0);
    for (std::int32_t x = x0; x < x1; ++x) {
      std::uint8_t color[4];
      switch (source->format) {
      case 3:
        read_surface_rgb565_005d5390(source, nullptr, color, x, y);
        break;
      case 4:
        read_surface_argb1555_005d53f0(source, nullptr, color, x, y);
        break;
      case 5:
        read_startup_argb4444_004e8d70(source, nullptr, color, x, y);
        break;
      case 6: {
        const std::uint8_t *p =
            source->pixels + static_cast<std::intptr_t>(source->stride) * y +
            x * 3;
        construct_startup_color_00465b80(color, nullptr, p[0], p[1], p[2],
                                         0xff);
        break;
      }
      case 7:
        read_surface_bgra_005ed500(source, nullptr, color, x, y);
        break;
      case 8: {
        const std::uint8_t lum =
            source->pixels[static_cast<std::intptr_t>(source->stride) * y + x];
        construct_startup_color_00465b80(color, nullptr, lum, lum, lum, 0xff);
        break;
      }
      case 9:
        read_surface_alpha8_005d5490(source, nullptr, color, x, y);
        break;
      default:
        construct_startup_color_00465b80(color, nullptr, 0, 0, 0, 0xff);
        break;
      }

      const std::uint32_t alpha = color[3];
      sum_alpha += alpha;
      const double weight =
          static_cast<double>(alpha) *
          static_cast<double>(bezier_curve_sample_step_006f3820);
      sum_r = static_cast<float>(weight * static_cast<double>(gamma_lut[color[2]]) +
                                 static_cast<double>(sum_r));
      sum_g = static_cast<float>(weight * static_cast<double>(gamma_lut[color[1]]) +
                                 static_cast<double>(sum_g));
      sum_b = static_cast<float>(weight * static_cast<double>(gamma_lut[color[0]]) +
                                 static_cast<double>(sum_b));
      sum_weight = static_cast<float>(weight + static_cast<double>(sum_weight));
    }
  }

  // An empty sample is opaque black; a nonempty below-cutoff sample is
  // transparent black.
  if (sample_count == 0) {
    output[0] = 0;
    output[1] = 0;
    output[2] = 0;
    output[3] = 0xff;
    return output;
  }

  if (sum_weight < *reinterpret_cast<const float *>(&server_phase_margin_006f3fe8)) {
    output[0] = 0;
    output[1] = 0;
    output[2] = 0;
    output[3] = 0;
    return output;
  }

  std::uint32_t avg_alpha =
      (sum_alpha + static_cast<std::uint32_t>(
                       static_cast<std::int32_t>(sample_count) / 2)) /
      sample_count;

  const double inv_weight_ext =
      static_cast<double>(track_one_006e97d8) / static_cast<double>(sum_weight);
  const float inv_weight_f = static_cast<float>(inv_weight_ext);

  float r_out = static_cast<float>(crt_pow_double(
      inv_weight_ext * static_cast<double>(sum_r), static_cast<double>(inv_gamma)));
  float g_out = static_cast<float>(crt_pow_double(
      static_cast<double>(inv_weight_f) * static_cast<double>(sum_g),
      static_cast<double>(inv_gamma)));
  double b_out = crt_pow_double(
      static_cast<double>(inv_weight_f) * static_cast<double>(sum_b),
      static_cast<double>(inv_gamma));

  if (r_out > main_x87_literal_006ee4d0)
    r_out = main_x87_literal_006ee4d0;
  if (g_out > main_x87_literal_006ee4d0)
    g_out = main_x87_literal_006ee4d0;
  if (b_out > static_cast<double>(main_x87_literal_006ee4d0))
    b_out = static_cast<double>(main_x87_literal_006ee4d0);

  if (static_cast<std::uint8_t>(flags) != 0) {
    avg_alpha = avg_alpha > 0x7fu ? 0xffu : 0x00u;
  }

  output[0] = static_cast<std::uint8_t>(crt_ftol_double(b_out));
  output[1] =
      static_cast<std::uint8_t>(crt_ftol_double(static_cast<double>(g_out)));
  output[2] =
      static_cast<std::uint8_t>(crt_ftol_double(static_cast<double>(r_out)));
  output[3] = static_cast<std::uint8_t>(avg_alpha);
  return output;
}

// Main 005EB6A0: generate a lower mip level from a source surface.
void __fastcall generate_mip_level_005eb6a0(PixelSurface *dest, void *,
                                            const PixelSurface *source,
                                            std::uint32_t flags) {
  const std::int32_t step_y = source->height / dest->height;
  const std::int32_t step_x = source->width / dest->width;

  for (std::int32_t y = 0, src_y = 0; y < dest->height; ++y, src_y += step_y) {
    for (std::int32_t x = 0, src_x = 0; x < dest->width; ++x, src_x += step_x) {
      std::uint8_t color[4];
      sample_mip_rectangle_005eb320(source, nullptr, color, src_x, src_y,
                                    src_x + step_x, src_y + step_y, flags);
      write_surface_pixel(dest, color, x, y);
    }
  }
}

// Texture construction and mip setup.

// Main 005D4E70: admits zero itself; returns 1 when fewer than 2 bits are set.
// It is not the Server deleting destructor at the same address.
std::uint8_t __cdecl is_zero_or_power_of_two_005d4e70(std::uint32_t value) {
  return (value & (value - 1u)) == 0 ? 1u : 0u;
}

// Main 005E9500: count trailing zero bits of a nonzero signed dimension.
std::int32_t __cdecl count_surface_dimension_shift_005e9500(
    std::int32_t value) {
  std::int32_t shift = 0;
  while ((value & 1) == 0) {
    value >>= 1;
    ++shift;
  }
  return shift;
}

// Main 005EB120: zero-fill surface pixel storage. Signed nonpositive sizes
// and null pixel storage return without writing. EDX has no input role.
void __fastcall clear_surface_pixels_005eb120(
    nr::graphics::PixelSurface *surface, void *) {
  if (surface->pixels == nullptr)
    return;
  const auto byte_count = static_cast<std::int32_t>(surface->allocation_size);
  if (byte_count <= 0)
    return;
  std::memset(surface->pixels, 0, static_cast<std::size_t>(byte_count));
}

// One owner for writable Main data at 007553BC..007553D3. The pointer is
// initialized by a relocation to the original text, never a fixed address.
struct UnsharedTextureNames {
  char text[0x10];
  const char *format;
  std::uint32_t serial;
};
NR_ASSERT_LAYOUT_32((offsetof(UnsharedTextureNames, format) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(UnsharedTextureNames, serial) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(UnsharedTextureNames) == 0x18), "");
static UnsharedTextureNames unshared_texture_names_007553bc = {
    "**no share %d**",
    unshared_texture_names_007553bc.text,
    1,
};

// Main 005E9AB0. The only observed caller is 005D4E07, which passes zero in
// filtered_levels. Keep this entry private because it does not handle filtered
// mips.
static std::int32_t __fastcall initialize_unfiltered_texture_005e9ab0(
    void *record_ptr, void *, PixelSurface *source, std::uint32_t wrap_u,
    std::uint32_t wrap_v, std::uint32_t alpha_threshold, std::uint32_t no_mips,
    std::uint32_t priority, std::uint32_t filtered_levels) {
  auto *record = static_cast<std::uint8_t *>(record_ptr);
  const std::int32_t w_shift =
      count_surface_dimension_shift_005e9500(source->width);
  const std::int32_t h_shift =
      count_surface_dimension_shift_005e9500(source->height);
  const std::int32_t max_shift = w_shift > h_shift ? w_shift : h_shift;
  const std::int32_t level_count =
      static_cast<std::uint8_t>(no_mips) != 0 ? 1 : (max_shift + 1);

  *reinterpret_cast<std::int32_t *>(record + 0x1c) = source->width;
  *reinterpret_cast<std::int32_t *>(record + 0x20) = source->height;
  *reinterpret_cast<std::uint16_t *>(record + 0x24) =
      static_cast<std::uint8_t>(wrap_u) != 0 ? 1 : 0;
  *reinterpret_cast<std::uint16_t *>(record + 0x26) =
      static_cast<std::uint8_t>(wrap_v) != 0 ? 1 : 0;
  *reinterpret_cast<std::int32_t *>(record + 0x28) = level_count;
  *reinterpret_cast<std::uint32_t *>(record + 0x2c) = alpha_threshold & 0xffu;

  // Both allocations occur before checking either resulting pointer.
  void *raw_levels = nullptr;
  const auto levels_ok =
      ::_memAlloc(&raw_levels, static_cast<unsigned long>(level_count * 4));
  auto **levels = static_cast<int>(levels_ok) != 0
                      ? static_cast<PixelSurface **>(raw_levels)
                      : nullptr;
  std::memcpy(record + 0x35, &priority, sizeof(priority));
  *reinterpret_cast<PixelSurface ***>(record + 0x30) = levels;

  void *raw_name = nullptr;
  const auto name_ok = ::_memAlloc(&raw_name, 0x20);
  auto *name =
      static_cast<int>(name_ok) != 0 ? static_cast<char *>(raw_name) : nullptr;
  *reinterpret_cast<char **>(record + 0x08) = name;

  if (levels == nullptr || name == nullptr)
    return 0;

  // Use the old serial; publish the increment before calling format.
  const std::uint32_t serial = unshared_texture_names_007553bc.serial;
  unshared_texture_names_007553bc.serial = serial + 1;
  format_006c4f81(name, unshared_texture_names_007553bc.format, serial);

  for (std::int32_t i = 0; i < level_count; ++i) {
    std::int32_t mip_w = source->width >> i;
    std::int32_t mip_h = source->height >> i;
    if (mip_w < 1)
      mip_w = 1;
    if (mip_h < 1)
      mip_h = 1;
    void *raw_level = nullptr;
    if (create_main_surface_005eaa10(&raw_level, source->format, mip_w,
                                     mip_h) != 1) {
      return 0;
    }
    levels[i] = static_cast<PixelSurface *>(raw_level);
  }

  clear_surface_pixels_005eb120(levels[0], nullptr);
  for (std::int32_t y = 0; y < source->height; ++y) {
    for (std::int32_t x = 0; x < source->width; ++x) {
      std::uint8_t color[4];
      read_surface_pixel_005ea640(source, nullptr, color, x, y);
      write_surface_pixel(levels[0], color, x, y);
    }
  }

  for (std::int32_t i = 1; i < level_count; ++i) {
    clear_surface_pixels_005eb120(levels[i], nullptr);
  }

  std::int32_t start = static_cast<std::int32_t>(filtered_levels);
  if (start > level_count - 1)
    start = level_count - 1;
  for (std::int32_t i = start + 1; i < level_count; ++i) {
    generate_mip_level_005eb6a0(levels[i], nullptr, source, alpha_threshold);
  }
  return 1;
}

// Main 005D4B50, cdecl. Copy input BGRA pixels before allocating the packed
// 42h-byte texture record.
std::int32_t __cdecl create_foreground_texture_005d4b50(
    void **output, std::int32_t width, std::int32_t height,
    std::int32_t src_pitch, const std::uint8_t *pixels, std::uint32_t priority,
    std::uint32_t wrap_u, std::uint32_t wrap_v, std::uint32_t alpha_threshold,
    std::uint32_t no_mips) {
  *output = nullptr;

  if (width <= 0 || width > 0x1000 ||
      is_zero_or_power_of_two_005d4e70(static_cast<std::uint32_t>(width)) == 0) {
    return 0;
  }
  if (height <= 0 || height > 0x1000 ||
      is_zero_or_power_of_two_005d4e70(static_cast<std::uint32_t>(height)) ==
          0) {
    return 0;
  }

  bool opaque = true;
  const std::uint8_t *alpha_row = pixels + 3;
  for (std::int32_t y = 0; y < height; ++y) {
    const std::uint8_t *p = alpha_row;
    for (std::int32_t x = 0; x < width; ++x) {
      if (*p < 0xff) {
        opaque = false;
        break;
      }
      p += 4;
    }
    alpha_row += src_pitch;
  }

  void *raw_surface = nullptr;
  const std::uint32_t format = opaque ? 6u : 7u;
  if (create_main_surface_005eaa10(&raw_surface, format, width, height) == 0) {
    return 0;
  }
  auto *temp_surface = static_cast<PixelSurface *>(raw_surface);

  const std::uint8_t *src_row = pixels;
  for (std::int32_t y = 0; y < height; ++y) {
    const std::uint8_t *p = src_row;
    for (std::int32_t x = 0; x < width; ++x) {
      write_surface_pixel(temp_surface, p, x, y);
      p += 4;
    }
    src_row += src_pitch;
  }

  void *raw_record = nullptr;
  std::uint8_t *record = nullptr;
  if (static_cast<int>(::_memAlloc(&raw_record, 0x42)) != 0 &&
      raw_record != nullptr) {
    record = static_cast<std::uint8_t *>(raw_record);
    *reinterpret_cast<void **>(record + 0x00) = texture_image_table_006f85d8;
    *reinterpret_cast<std::uint32_t *>(record + 0x04) = 1;
    *reinterpret_cast<std::uint32_t *>(record + 0x08) = 0;
    *reinterpret_cast<std::uint32_t *>(record + 0x0c) = 0;
    *reinterpret_cast<std::uint32_t *>(record + 0x10) = 0;
    *reinterpret_cast<std::uint32_t *>(record + 0x14) = 0;
    *reinterpret_cast<std::uint32_t *>(record + 0x18) = 0;
    *reinterpret_cast<std::uint16_t *>(record + 0x24) = 1;
    *reinterpret_cast<std::uint16_t *>(record + 0x26) = 1;
    *reinterpret_cast<std::uint32_t *>(record + 0x28) = 0;
    *reinterpret_cast<std::uint32_t *>(record + 0x30) = 0;
    record[0x34] = 0;
    const std::uint32_t zero = 0;
    std::memcpy(record + 0x35, &zero, sizeof(zero));
    std::memcpy(record + 0x3d, &zero, sizeof(zero));
    record[0x41] = 0;
  }

  const std::int32_t init_ok = initialize_unfiltered_texture_005e9ab0(
      record, nullptr, temp_surface, wrap_u, wrap_v, alpha_threshold, no_mips,
      priority, 0);

  // Release the source surface before testing the initialization result.
  release_main_surface_005eba40(temp_surface);

  if (init_ok == 1) {
    *output = record;
    return 1;
  }

  auto &refcount = *reinterpret_cast<std::int32_t *>(record + 0x04);
  --refcount;
  if (refcount <= 0) {
    using Destroy = void *(__thiscall *)(void *, std::uint32_t);
    auto **vtable = *reinterpret_cast<void ***>(record);
    reinterpret_cast<Destroy>(vtable[0])(record, 1);
  }
  return 0;
}

} // namespace nr2003::menus

namespace nr2003::core {

// Main 00429080, cdecl (dst, x_step, y_step, src, width, height, src_pitch).
// Steps and src_pitch are in pixels.
void __cdecl blend_foreground_glyph_00429080(
    std::uint8_t *dst, std::int32_t x_step, std::int32_t y_step,
    const std::uint8_t *src, std::int32_t width, std::int32_t height,
    std::int32_t src_pitch) {
  if (height <= 0)
    return;

  const std::int32_t dst_row_delta = (y_step - x_step * width) * 4;
  const std::int32_t src_row_stride = src_pitch * 4;

  for (std::int32_t row = 0; row < height; ++row) {
    const std::uint8_t *src_px = src;
    for (std::int32_t col = 0; col < width; ++col) {
      const std::uint8_t sb = src_px[0];
      const std::uint8_t sg = src_px[1];
      const std::uint8_t sr = src_px[2];
      const std::uint8_t sa = src_px[3];
      if (sa == 0xff) {
        dst[0] = sb;
        dst[1] = sg;
        dst[2] = sr;
        dst[3] = sa;
      } else if (sa != 0) {
        const std::uint32_t inv_a = 0xffu - sa;
        const std::uint8_t out_b = static_cast<std::uint8_t>(
            ((static_cast<std::uint32_t>(dst[0]) * inv_a) >> 8) +
            ((static_cast<std::uint32_t>(sb) * sa) >> 8));
        const std::uint8_t out_g = static_cast<std::uint8_t>(
            ((static_cast<std::uint32_t>(dst[1]) * inv_a) >> 8) +
            ((static_cast<std::uint32_t>(sg) * sa) >> 8));
        const std::uint8_t out_r = static_cast<std::uint8_t>(
            ((static_cast<std::uint32_t>(dst[2]) * inv_a) >> 8) +
            ((static_cast<std::uint32_t>(sr) * sa) >> 8));
        // Alpha is an eight-bit wrapping sum, not saturation.
        const std::uint8_t out_a = static_cast<std::uint8_t>(dst[3] + sa);
        dst[0] = out_b;
        dst[1] = out_g;
        dst[2] = out_r;
        dst[3] = out_a;
      }
      src_px += 4;
      dst += x_step * 4;
    }
    dst += dst_row_delta;
    src += src_row_stride;
  }
}

using network::client_timestamp_format_0072352c;
using network::client_timestamp_format_00723534;
using network::client_timestamp_format_0072353c;
using network::client_timestamp_format_00723544;

// Main 00428E20, cdecl (dst, dst_stride, unused_dst_height, atlas_image,
// x, y, rotation_degrees, encoded_number). No texture or mip owner.
void __cdecl compose_foreground_stp_glyphs_00428e20(
    std::uint8_t *dst, std::int32_t dst_stride, std::int32_t,
    const void *atlas_image, std::int32_t x, std::int32_t y,
    std::int32_t rotation_degrees, std::int32_t encoded_number) {
  const char *formats[4] = {
      client_timestamp_format_00723544,
      client_timestamp_format_0072353c,
      client_timestamp_format_00723534,
      client_timestamp_format_0072352c,
  };

  const std::int32_t style = encoded_number / 1000;
  const std::int32_t number = encoded_number - style * 1000;

  char text[16] = {};
  if (style >= 0 && style <= 3 && number >= 0 && number <= 999) {
    format_006c4f81(text, formats[style], number);
  }

  const char *digits_start = text;
  while (*digits_start != '\0' &&
         (*digits_start < '0' || *digits_start > '9')) {
    ++digits_start;
  }
  std::int32_t digit_count = 0;
  while (digits_start[digit_count] >= '0' &&
         digits_start[digit_count] <= '9') {
    ++digit_count;
  }

  std::int32_t atlas_w = 0;
  std::int32_t atlas_h = 0;
  menus::read_stp_dimensions_005d4980(atlas_image, &atlas_w, &atlas_h);

  const std::int32_t glyph_w = atlas_w / 10;
  void *raw_pixels = nullptr;
  const auto alloc_ok = ::_memAlloc(
      &raw_pixels, static_cast<unsigned long>(atlas_w * atlas_h * 4));
  auto *pixels = static_cast<int>(alloc_ok) != 0
                     ? static_cast<std::uint8_t *>(raw_pixels)
                     : nullptr;

  if (menus::read_stp_pixels_005d49a0(atlas_image, pixels) == 1) {
    std::uint8_t *origin = dst + (dst_stride * y + x) * 4;
    std::int32_t x_step = 0;
    std::int32_t y_step = 0;
    bool valid_rotation = true;

    switch (rotation_degrees) {
    case 0:
      x_step = 1;
      y_step = dst_stride;
      break;
    case 90:
      x_step = dst_stride;
      y_step = -1;
      origin += (atlas_h - 1) * 4;
      break;
    case 180:
      x_step = -1;
      y_step = -dst_stride;
      origin += ((atlas_h - 1) * dst_stride + glyph_w * 3 - 1) * 4;
      break;
    case 270:
      x_step = -dst_stride;
      y_step = 1;
      origin += ((glyph_w * 3 - 1) * dst_stride) * 4;
      break;
    default:
      valid_rotation = false;
      break;
    }

    if (valid_rotation) {
      const std::int32_t pad = ((3 - digit_count) * glyph_w) / 2;
      std::uint8_t *cursor = origin + pad * x_step * 4;
      const std::int32_t glyph_advance = x_step * glyph_w * 4;

      for (std::int32_t i = 0; i < digit_count; ++i) {
        const std::int32_t digit = digits_start[i] - '0';
        blend_foreground_glyph_00429080(cursor, x_step, y_step,
                                        pixels + digit * glyph_w * 4, glyph_w,
                                        atlas_h, atlas_w);
        cursor += glyph_advance;
      }
    }
  }

  if (pixels != nullptr) {
    ::_memFree(pixels);
  }
}

} // namespace nr2003::core
