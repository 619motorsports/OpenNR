#include "../platform/msvc_alias.h"
#include "rendserv_renderer_state.h"
#include "../runtime/rts_startup.h"

#include <cstring>

namespace nr::graphics {
using ExitCallback = void (__cdecl*)();
extern "C" ExitCallback __cdecl rendserv_append_exit_10029169(ExitCallback);

namespace {

constexpr std::uint32_t lod_base = 1000000;
constexpr std::uint32_t lod_top = 1500000;

extern const void* const device_table_10034b6c[];

RendservDevice* __fastcall delete_device_10010050(RendservDevice* device, void*, std::uint32_t flags) {
    device->table = device_table_10034b6c;
    if (flags & 1u) ::_memFree(device);
    return device;
}

const void* const device_table_10034b6c[]{reinterpret_cast<const void*>(delete_device_10010050)};

void __cdecl reset_device_table_1000fa10() {
    rendserv_device_10042370.table = device_table_10034b6c;
}

} // namespace

RendservDevice rendserv_device_10042370;
std::uint32_t rendserv_primary_options_mask_10042b9c, rendserv_secondary_options_mask_10042ba0;
RendservDetailScale rendserv_detail_scale_1003e4f0{1.0f, 1.0f, 1.0f};

// 1000FCB0 sets the device and its embedded options.
extern "C" void __cdecl rendserv_device_init_1000f9e0() {
    auto& device = rendserv_device_10042370;
    device.x_scale = 0.5f;
    device.y_scale = 0.5f;
    device.width = 640;
    device.height = 480;
    device.depth = 16;
    auto& opts = device.options;
    constexpr std::uint8_t defaults[]{
        1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 0, 0, 0, 1, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0,
    };
    NR_ASSERT_LAYOUT_32((sizeof defaults == sizeof opts.options), "");
    std::memcpy(opts.options, defaults, sizeof defaults);
    opts.reserved_1c = 0;
    opts.show_frame_counters = 0;
    opts.reserved_1e[0] = 0;
    opts.reserved_1e[1] = 0;
    opts.lod = &opts.automatic_lod;
    opts.automatic_lod = lod_base;
    opts.manual_lod = lod_base;
    device.table = device_table_10034b6c;
    rendserv_append_exit_10029169(reset_device_table_1000fa10);
}

extern "C" void __fastcall rendserv_set_options_1000fa40(RendservRenderer* renderer, void*,
                                                         const std::uint8_t* options) {
    auto& values = rendserv_device_10042370.options.options;
    std::memmove(values, options, sizeof values);
    rendserv_primary_options_mask_10042b9c = (values[1] == 0 ? 8u : 0u) | (values[4] == 0 ? 4u : 0u);
    rendserv_secondary_options_mask_10042ba0 = values[4] == 0 || values[5] == 0 ? 4u : 0u;
    renderer->flag_68ba = values[7];
}

extern "C" std::uint8_t* __fastcall rendserv_get_options_1000fac0(RendservRenderer*, void*) {
    return rendserv_device_10042370.options.options;
}

extern "C" void __fastcall rendserv_set_lod_limit_1000fad0(RendservRenderer*, void*, double value) {
    auto& state = rendserv_device_10042370.options;
    if (value == -1.0) {
        state.lod = &state.automatic_lod;
    } else if (value >= 0.0 && value <= 1.0) {
        state.manual_lod = static_cast<std::uint32_t>((1.0L - value) * lod_base + value * lod_top);
        state.lod = &state.manual_lod;
    }
}

namespace {

long double lod_limit() {
    const std::uint32_t biased = *rendserv_device_10042370.options.lod - lod_base;
    const long double value = static_cast<long double>(biased) * 0.000002;
    if (value > 1.0L) return 1.0L;
    return value;
}

} // namespace

extern "C" long double __fastcall rendserv_get_lod_limit_1000fb50(RendservRenderer*, void*) {
    return lod_limit();
}

extern "C" long double __fastcall rendserv_get_lod_limit_1000fbc0(RendservRenderer*, void*) {
    return lod_limit();
}

extern "C" void __fastcall rendserv_set_detail_scale_1000fc40(RendservRenderer*, void*, double value) {
    rendserv_detail_scale_1003e4f0.value = static_cast<float>(value);
    rendserv_detail_scale_1003e4f0.expanded = static_cast<float>(value * 3.0 + 1.0f);
    rendserv_detail_scale_1003e4f0.reduced = static_cast<float>(value * 0.75 + 0.25f);
}

extern "C" float __fastcall rendserv_get_detail_scale_1000fc80(RendservRenderer*, void*) {
    return rendserv_detail_scale_1003e4f0.value;
}

} // namespace nr::graphics
