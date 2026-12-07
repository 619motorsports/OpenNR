#include "../platform/msvc_alias.h"
#include "runtime/rts_startup.h"
#include "dxg_scene_effect.h"

#include <cstdint>

namespace nr::graphics {
using Byte = std::uint8_t;
using Word = std::uint32_t;

std::int32_t __cdecl dxg_crt_atexit_10085ca3(void (__cdecl*)());
Byte __fastcall default_false_10005eb0(void*);
void __fastcall default_one_word_10027a10(void*, void*, Word);
void __fastcall transform_plane_forward_100545e0(Byte*, void*, const Byte*, const Byte*);
void __fastcall transform_plane_inverse_10054630(Byte*, void*, const Byte*, const Byte*);
extern const void* const scene_base_methods_1009abb0[5];

volatile Byte dxg_startup_guard_100e14b0;
volatile Byte dxg_startup_guard_100dc377;
volatile Byte dxg_startup_guard_100dc33b;
volatile Byte dxg_startup_guard_100dc316;
volatile Byte dxg_startup_guard_100dc1dd;
volatile Byte dxg_startup_guard_100dc170;
volatile Byte dxg_default_color_100b5970[4];
char dxg_unknown_name_100a9eb8[] = "?";
const char* volatile dxg_default_name_100a9ebc = dxg_unknown_name_100a9eb8;
const char* volatile dxg_startup_name_100b6340;
const char* volatile dxg_startup_name_100b6234;
volatile Word dxg_startup_value_100c5900;
volatile Word dxg_startup_value_100c5904;

alignas(4) Byte dxg_renderer_records_100bc33c[0x2100];
alignas(4) Byte dxg_renderer_records_100be43c[0x2bf4];
Word dxg_renderer_triplets_100c1030[64][3];
Word dxg_renderer_triplets_100c1330[64][3];
Word dxg_renderer_triplets_100c1630[64][3];
Word dxg_renderer_triplets_100c1930[64][3];
Word dxg_renderer_triplets_100c1c30[64][3];
Word dxg_renderer_triplets_100c1f30[64][3];

// 10027A00 is a single RET. Every guard still registers it on every call.
void __cdecl dxg_empty_exit_callback_10027a00() {}

using StartupMethods = const void* const*;
StartupMethods volatile dxg_startup_methods_100b6960;
StartupMethods volatile dxg_startup_methods_100b6988;
StartupMethods volatile dxg_startup_methods_100b6a30;
StartupMethods volatile dxg_startup_methods_100c5890;
volatile Word dxg_lod_transition_depth_100b69cc;
void* volatile dxg_startup_state_100b6a74;
void* volatile dxg_active_scene_100c5894;
volatile Byte dxg_startup_guard_100b6964;

#pragma pack(push, 1)
struct TextureConfig {
    StartupMethods methods;
    Word size, stages, stage_limit;
    Byte options[5];
    Word flags, defaults[4];
    Byte modes[5];
    Word limits[2];
    Byte extra[2];
};

struct DeviceConfig {
    StartupMethods methods;
    Word width, height, depth;
    float horizontal_center, vertical_center;
    Word flags, min_filter, mag_filter, mip_filter;
    float lod_bias;
    Word anisotropy;
    Byte untouched[12];
    Byte options[10];
    Word filter_mode;
    Byte extra[2];
    Word defaults[3];
    Byte reserved;
    Word setting;
    Byte tail[3];
    volatile Word* memory_limit;
    Word memory_limits[2];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(TextureConfig) == 0x38 && sizeof(DeviceConfig) == 0x6c), "");

alignas(4) volatile TextureConfig dxg_texture_config_100b5c14;
alignas(4) volatile DeviceConfig dxg_device_config_100b6138;

std::int32_t __cdecl dxg_configured_stage_limit_100b5c20() {
    return static_cast<std::int32_t>(dxg_texture_config_100b5c14.stage_limit);
}
volatile Word dxg_frame_timing_100b6348[0x5cc / sizeof(Word)];

using Pixel = DxgSurfacePixel;
using PixelPosition = DxgSurfacePosition;
using PixelBatch = DxgSurfaceBatch;
using SurfaceFormat = DxgSurfaceFormat;

const SurfaceFormat* volatile dxg_surface_565_100b7be4;
const SurfaceFormat* volatile dxg_surface_32_100b7be0;
const SurfaceFormat* volatile dxg_surface_1555_100b7bf8;
const SurfaceFormat* volatile dxg_surface_24_100b7be8;

// rend_dxg.dll 1003A0B0 returns the slot address, not the selected table.
const volatile void* __stdcall find_dxg_surface_format_1003a0b0(Word format) {
    switch (format) {
    case 3: return &dxg_surface_565_100b7be4;
    case 4: return &dxg_surface_1555_100b7bf8;
    case 6: return &dxg_surface_24_100b7be8;
    case 7: return &dxg_surface_32_100b7be0;
    default: return nullptr;
    }
}

namespace {
enum class SurfaceBits { rgb565, rgb1555, bgr24, bgra32 };

#pragma pack(push, 1)
template<class T> struct PackedWord { T value; };
#pragma pack(pop)

template<SurfaceBits Bits> constexpr unsigned pixel_bytes =
    Bits == SurfaceBits::bgr24 ? 3 : Bits == SurfaceBits::bgra32 ? 4 : 2;

template<SurfaceBits Bits, class T>
T* surface_pixel(T* surface, Word row, Word column, Word pitch) {
    return reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(surface) + row * pitch + column * pixel_bytes<Bits>);
}

void copy_bgr(const Byte* source, Byte* target) {
    target[2] = source[2];
    const Byte green = source[1], blue = source[0];
    target[1] = green;
    target[0] = blue;
}

template<SurfaceBits Bits>
void read_pixel(const Byte* source, Pixel& target) {
    if constexpr (Bits == SurfaceBits::bgr24) {
        copy_bgr(source, reinterpret_cast<Byte*>(&target));
    } else if constexpr (Bits == SurfaceBits::bgra32) {
        const auto value = reinterpret_cast<const PackedWord<Word>*>(source)->value;
        target.red = static_cast<Byte>(value >> 16);
        target.green = static_cast<Byte>(value >> 8);
        target.blue = static_cast<Byte>(value);
    } else {
        const Word value = reinterpret_cast<const PackedWord<std::uint16_t>*>(source)->value;
        if constexpr (Bits == SurfaceBits::rgb565) {
            target.red = static_cast<Byte>((value >> 8) & 0xf8);
            target.green = static_cast<Byte>((value >> 3) & 0xfc);
        } else {
            target.red = static_cast<Byte>((value >> 7) & 0xf8);
            target.green = static_cast<Byte>((value >> 2) & 0xf8);
        }
        target.blue = static_cast<Byte>(value << 3);
    }
}

template<SurfaceBits Bits>
std::uint16_t encode_16(const Pixel& source) {
    if constexpr (Bits == SurfaceBits::rgb565)
        return static_cast<std::uint16_t>((source.red & 0xf8) << 8 | (source.green & 0xfc) << 3 | source.blue >> 3);
    else
        return static_cast<std::uint16_t>(0x8000 | (source.red & 0xf8) << 7 | (source.green & 0xf8) << 2 | source.blue >> 3);
}

template<SurfaceBits Bits>
void write_pixel(Byte* target, const Pixel& source) {
    if constexpr (Bits == SurfaceBits::bgr24)
        copy_bgr(reinterpret_cast<const Byte*>(&source), target);
    else if constexpr (Bits == SurfaceBits::bgra32)
        reinterpret_cast<PackedWord<Word>*>(target)->value = reinterpret_cast<const PackedWord<Word>*>(&source)->value;
    else
        reinterpret_cast<PackedWord<std::uint16_t>*>(target)->value = encode_16<Bits>(source);
}

template<SurfaceBits Bits>
void __stdcall read_many(const Byte* surface, Word pitch, const PixelBatch* batch) {
    const auto count = batch->count;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto& at = batch->positions[i];
        read_pixel<Bits>(surface_pixel<Bits>(surface, at.row, at.column, pitch), batch->colors[i]);
    }
}

template<SurfaceBits Bits>
void __stdcall read_one(const Byte* surface, Word row, Word column, Word pitch, Pixel* target) {
    read_pixel<Bits>(surface_pixel<Bits>(surface, row, column, pitch), *target);
}

template<SurfaceBits Bits>
void __stdcall fill_many(Byte* surface, Word pitch, const PixelBatch* batch, const Pixel* source) {
    const auto count = batch->count;
    if (count <= 0) return;
    const auto* positions = batch->positions;
    if constexpr (Bits == SurfaceBits::rgb565 || Bits == SurfaceBits::rgb1555) {
        const auto value = encode_16<Bits>(*source);
        for (std::int32_t i = 0; i < count; ++i) {
            const auto& at = positions[i];
            reinterpret_cast<PackedWord<std::uint16_t>*>(surface_pixel<Bits>(surface, at.row, at.column, pitch))->value = value;
        }
    } else if constexpr (Bits == SurfaceBits::bgra32) {
        const auto value = reinterpret_cast<const PackedWord<Word>*>(source)->value;
        for (std::int32_t i = 0; i < count; ++i) {
            const auto& at = positions[i];
            reinterpret_cast<PackedWord<Word>*>(surface_pixel<Bits>(surface, at.row, at.column, pitch))->value = value;
        }
    } else {
        const Byte blue = source->blue, green = source->green, red = source->red;
        for (std::int32_t i = 0; i < count; ++i) {
            const auto& at = positions[i];
            auto* const target = surface_pixel<Bits>(surface, at.row, at.column, pitch);
            target[1] = green;
            target[0] = blue;
            target[2] = red;
        }
    }
}

template<SurfaceBits Bits>
void __stdcall write_many(Byte* surface, Word pitch, const PixelBatch* batch) {
    const auto count = batch->count;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto& at = batch->positions[i];
        write_pixel<Bits>(surface_pixel<Bits>(surface, at.row, at.column, pitch), batch->colors[i]);
    }
}

template<SurfaceBits Bits>
void __stdcall write_one(Byte* surface, Word row, Word column, Word pitch, const Pixel* source) {
    write_pixel<Bits>(surface_pixel<Bits>(surface, row, column, pitch), *source);
}

template<SurfaceBits Bits> constexpr SurfaceFormat surface_format{
    read_many<Bits>, read_one<Bits>, fill_many<Bits>, write_many<Bits>, write_one<Bits>,
};
}

namespace {
void* __fastcall delete_base_100279e0(StartupMethods volatile*, void*, Word);
void* __fastcall delete_scene_base_1005d840(StartupMethods volatile*, void*, Word);
void* __fastcall delete_scene_peer_1005d860(StartupMethods volatile*, void*, Word);
void* __fastcall delete_texture_config_10015100(StartupMethods volatile*, void*, Word);
void* __fastcall delete_device_config_10020e50(StartupMethods volatile*, void*, Word);
Byte __fastcall default_true_10027a20(void*, void*, Word) { return 1; }

const void* const startup_base_100979d4[1]{reinterpret_cast<const void*>(delete_base_100279e0)};
const void* const startup_methods_100979d8[5]{
    reinterpret_cast<const void*>(dxg_empty_exit_callback_10027a00),
    reinterpret_cast<const void*>(default_false_10005eb0),
    reinterpret_cast<const void*>(default_one_word_10027a10),
    reinterpret_cast<const void*>(default_true_10027a20),
    reinterpret_cast<const void*>(default_true_10027a20),
};
const void* const texture_config_methods_1009761c[1]{reinterpret_cast<const void*>(delete_texture_config_10015100)};
const void* const device_config_methods_1009797c[1]{reinterpret_cast<const void*>(delete_device_config_10020e50)};

void __cdecl restore_texture_config_10014d60() { dxg_texture_config_100b5c14.methods = texture_config_methods_1009761c; }
void __cdecl restore_device_config_1001d6f0() { dxg_device_config_100b6138.methods = device_config_methods_1009797c; }

void* delete_startup_base(StartupMethods volatile* object, Word flags, StartupMethods methods) {
    *object = methods;
    if (flags & 1u) ::_memFree(const_cast<StartupMethods*>(object));
    return const_cast<StartupMethods*>(object);
}

void* __fastcall delete_base_100279e0(StartupMethods volatile* object, void*, Word flags) {
    return delete_startup_base(object, flags, startup_base_100979d4);
}

void* __fastcall delete_scene_base_1005d840(StartupMethods volatile* object, void*, Word flags) {
    return delete_startup_base(object, flags, scene_base_methods_1009abb0);
}

void* __fastcall delete_scene_peer_1005d860(StartupMethods volatile* object, void*, Word flags) {
    return delete_startup_base(object, flags, scene_base_methods_1009abb0 + 1);
}

void* __fastcall delete_texture_config_10015100(StartupMethods volatile* object, void*, Word flags) {
    return delete_startup_base(object, flags, texture_config_methods_1009761c);
}

void* __fastcall delete_device_config_10020e50(StartupMethods volatile* object, void*, Word flags) {
    return delete_startup_base(object, flags, device_config_methods_1009797c);
}

template<StartupMethods volatile& Methods, Byte Mask>
void __cdecl restore_startup_base() {
    const auto guard = dxg_startup_guard_100b6964;
    if (guard & Mask) return;
    Methods = startup_base_100979d4;
    dxg_startup_guard_100b6964 = static_cast<Byte>(guard | Mask);
}

void __cdecl restore_scene_base_100549e0() {
    dxg_startup_methods_100c5890 = scene_base_methods_1009abb0;
}

void initialize_guard(volatile Byte& guard) {
    const auto old = guard;
    if (!(old & 1u)) guard = static_cast<Byte>(old | 1u);
    dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
}

void clear_triplets(Word (*records)[3]) {
    for (unsigned i = 0; i < 64; ++i)
        for (auto& field : records[i]) field = 0;
}

void clear_record_prefix(Byte* records, unsigned count) {
    for (unsigned i = 0; i < count; ++i) {
        auto* words = reinterpret_cast<Word*>(records + 0x2c * i);
        words[0] = words[1] = words[2] = 0;
    }
}
}

const void* const scene_base_methods_1009abb0[5]{
    reinterpret_cast<const void*>(delete_scene_base_1005d840),
    reinterpret_cast<const void*>(delete_scene_peer_1005d860),
    reinterpret_cast<const void*>(transform_plane_forward_100545e0),
    reinterpret_cast<const void*>(transform_plane_forward_100545e0),
    reinterpret_cast<const void*>(transform_plane_inverse_10054630),
};

void __cdecl dxg_cpp_init_10007410() { initialize_guard(dxg_startup_guard_100e14b0); }
void __cdecl dxg_cpp_init_10018cc0() { initialize_guard(dxg_startup_guard_100dc377); }
void __cdecl dxg_cpp_init_100277d0() { initialize_guard(dxg_startup_guard_100dc33b); }
void __cdecl dxg_cpp_init_10032d10() { initialize_guard(dxg_startup_guard_100dc316); }
void __cdecl dxg_cpp_init_10037c70() { initialize_guard(dxg_startup_guard_100dc377); }
void __cdecl dxg_cpp_init_1003e800() { initialize_guard(dxg_startup_guard_100dc1dd); }
void __cdecl dxg_cpp_init_1004a2f0() { initialize_guard(dxg_startup_guard_100dc170); }
void __cdecl dxg_cpp_init_1005d810() { initialize_guard(dxg_startup_guard_100dc33b); }

void __cdecl dxg_cpp_init_10021280() {
    dxg_lod_transition_depth_100b69cc = 0;
    dxg_startup_methods_100b6988 = startup_base_100979d4;
    dxg_crt_atexit_10085ca3(restore_startup_base<dxg_startup_methods_100b6988, 1>);
}

void __cdecl dxg_cpp_init_100212e0() {
    dxg_startup_state_100b6a74 = nullptr;
    dxg_startup_methods_100b6a30 = startup_base_100979d4;
    dxg_crt_atexit_10085ca3(restore_startup_base<dxg_startup_methods_100b6a30, 2>);
}

void __cdecl dxg_cpp_init_10021340() { dxg_startup_methods_100b6960 = startup_methods_100979d8; }

void __cdecl dxg_cpp_init_100549a0() {
    dxg_active_scene_100c5894 = nullptr;
    dxg_startup_methods_100c5890 = scene_base_methods_1009abb0;
    dxg_crt_atexit_10085ca3(restore_scene_base_100549e0);
}

// 10014CC0 / 10014D50.
void __cdecl dxg_cpp_init_10014cb0() {
    auto& config = dxg_texture_config_100b5c14;
    restore_texture_config_10014d60();
    config.size = 256;
    config.stages = config.stage_limit = 1;
    for (auto& flag : config.options) flag = 0;
    config.flags = 0;
    for (auto& value : config.defaults) value = 1;
    for (auto& mode : config.modes) mode = 0;
    config.limits[0] = config.limits[1] = 0;
    config.extra[0] = config.extra[1] = 0;
    dxg_crt_atexit_10085ca3(restore_texture_config_10014d60);
}

// 1001DB50 / 1001D6E0.
void __cdecl dxg_cpp_init_1001d6c0() {
    auto& config = dxg_device_config_100b6138;
    config.horizontal_center = config.vertical_center = 0.5f;
    config.width = 640;
    config.height = 480;
    config.depth = 16;
    config.flags = 0;
    config.min_filter = config.mag_filter = 1;
    config.mip_filter = 0;
    config.lod_bias = -0.5f;
    config.anisotropy = 1;
    // Default traversal filters (+0x30..+0x38) to bilinear (2, 2, 1) until
    // apply_dxg_draw_settings_1001d720 overrides them.
    {
        constexpr Word default_filters[3]{2, 2, 1};
        const auto* src = reinterpret_cast<const Byte*>(default_filters);
        for (unsigned i = 0; i < sizeof(default_filters); ++i) config.untouched[i] = src[i];
    }
    for (unsigned i = 0; i < 10; ++i) config.options[i] = i != 6;
    config.filter_mode = 0;
    config.extra[0] = config.extra[1] = 1;
    config.defaults[0] = 1;
    config.defaults[1] = 0;
    config.defaults[2] = 1;
    config.tail[2] = 1;
    config.reserved = 0;
    config.setting = 0;
    config.tail[0] = config.tail[1] = 0;
    config.memory_limit = config.memory_limits;
    // Default to 128 MiB when no rend_dxg.ini TextureSetSize is present so
    // reduce_dxg_texture_budget_1003d4c0 does not crush track/sky mips into 4 MiB.
    config.memory_limits[0] = config.memory_limits[1] = 0x08000000;
    restore_device_config_1001d6f0();
    dxg_crt_atexit_10085ca3(restore_device_config_1001d6f0);
}

// 10020BB0 leaves the sample timestamps and tail padding untouched.
void __cdecl dxg_cpp_init_1001d700() {
    auto& timing = dxg_frame_timing_100b6348;
    timing[0] = 0;
    timing[0x1e4 / 4] = 0;
    timing[0x5b8 / 4] = 0xffffffffu;
    timing[0x5bc / 4] = 0;
    reinterpret_cast<volatile Byte*>(timing)[0x5c8] = 0;
    for (unsigned i = 1; i <= 0x78; ++i) timing[i] = 0;
}

// 1003A040, 1003A060, 1003A080, and 1003A0A0 publish five-method tables.
void __cdecl dxg_cpp_init_1003a030() { dxg_surface_565_100b7be4 = &surface_format<SurfaceBits::rgb565>; }
void __cdecl dxg_cpp_init_1003a050() { dxg_surface_32_100b7be0 = &surface_format<SurfaceBits::bgra32>; }
void __cdecl dxg_cpp_init_1003a070() { dxg_surface_1555_100b7bf8 = &surface_format<SurfaceBits::rgb1555>; }
void __cdecl dxg_cpp_init_1003a090() { dxg_surface_24_100b7be8 = &surface_format<SurfaceBits::bgr24>; }

// 1000A220, 1001ED10, 1001ED30, and 10060500.
void __cdecl dxg_cpp_init_1000a210() {
    for (auto& channel : dxg_default_color_100b5970) channel = 0xff;
}
void __cdecl dxg_cpp_init_1001ed00() { dxg_startup_name_100b6340 = dxg_default_name_100a9ebc; }
void __cdecl dxg_cpp_init_1001ed20() { dxg_startup_name_100b6234 = dxg_default_name_100a9ebc; }
void __cdecl dxg_cpp_init_100604f0() { dxg_startup_value_100c5900 = dxg_startup_value_100c5904; }

// 1004AB90 and 1004C950 clear the first three words of each renderer record.
void __cdecl dxg_cpp_init_1004ab80() { clear_record_prefix(dxg_renderer_records_100bc33c, 192); }
void __cdecl dxg_cpp_init_1004c940() {
    clear_record_prefix(dxg_renderer_records_100be43c, 256);
    clear_triplets(dxg_renderer_triplets_100c1030);
    clear_triplets(dxg_renderer_triplets_100c1330);
    clear_triplets(dxg_renderer_triplets_100c1630);
    clear_triplets(dxg_renderer_triplets_100c1930);
    clear_triplets(dxg_renderer_triplets_100c1c30);
    clear_triplets(dxg_renderer_triplets_100c1f30);
}
}
