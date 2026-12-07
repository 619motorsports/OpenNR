#pragma once
#include "../platform/msvc_alias.h"

#include "rendserv_gdi_surface.h"

namespace nr::graphics {

using StateDefaults = void (__cdecl*)(void*);
using ValueDefaults = std::int32_t (__cdecl*)(
    std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*,
    std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*);

struct ServiceRef {
    const void* const* volatile table;
    volatile std::int32_t count;
};

struct GdiMode {
    const void* const* volatile table;
    volatile std::uint32_t width, height, depth, slot;
};

#pragma pack(push, 1)
struct RendererService {
    const void* const* volatile table;
    ServiceRef refs;
    volatile std::uint32_t count;
    GdiMode** volatile modes;
    volatile char name[0x80];
    volatile bool ready;
};

struct RendservRenderer {
    const void* const* volatile table;
    StateDefaults volatile state_defaults;
    ValueDefaults volatile value_defaults;
    volatile std::uint32_t word_0c;
    volatile std::uint8_t flag_10, flag_11;
    volatile std::uint32_t width, height, depth, word_1e, word_22, word_26;
    std::byte untouched_2a[8];
    volatile std::uint8_t flag_32;
    std::byte untouched_33[2];
    volatile std::uint32_t word_35, word_39, word_3d, word_41, word_45;
    volatile std::uint32_t word_49, word_4d, word_51, word_55, word_59;
    volatile std::uint8_t flag_5d;
    struct Slot {
        volatile char name[0x80];
        volatile std::uint32_t word_80;
        struct Mode {
            volatile std::uint32_t width, height, depth;
        } first_mode;
        std::byte untouched_90[0x5f4];
    } slots[16];
    volatile std::uint32_t word_689e;
    RendererService* volatile service;
    volatile std::uint32_t word_68a6;
    volatile std::uint32_t word_68aa;
    volatile std::uint32_t word_68ae, word_68b2;
    void* volatile selection;
    volatile std::uint8_t flag_68ba;
    volatile std::uint8_t flag_68bb;

    RendservRenderer* initialize_10005e20();
    void destroy_10005f40();
};
#pragma pack(pop)

struct GdiSelection {
    const void* const* volatile table;
    HWND volatile window;
    RECT client;
    volatile std::uint32_t flags, display;
    GdiMode mode;
    RendservGdiSurface* volatile surface;
};

struct RendservFrameHistory {
    float frames_per_second = 0;
    float durations[120]{};
    volatile float seconds = 0;
    std::uint64_t cycles_per_frame = 0;
    std::uint64_t cycle_durations[120]{};
    std::uint64_t cycle_sum = 0;
    std::int32_t index = -1;
    std::uint32_t last_milliseconds = 0;
    std::uint64_t last_cycles = 0;
    bool full = false;

    void advance(std::uint32_t milliseconds, std::uint64_t cycles);
};

struct RendservOptionsBlock {
    std::uint8_t options[28];
    std::uint8_t reserved_1c;
    volatile std::uint8_t show_frame_counters;
    std::uint8_t reserved_1e[2];
    std::uint32_t* lod;
    std::uint32_t automatic_lod, manual_lod;
};

struct RendservDevice {
    const void* const* volatile table;
    std::uint32_t width, height, depth;
    float x_scale, y_scale;
    std::byte untouched_18[0x10];
    RendservOptionsBlock options;
};

struct RendservDetailScale {
    float value, expanded, reduced;
};

extern "C" RendservRenderer* volatile rendserv_active_renderer_10042244;
extern RendservFrameHistory rendserv_frame_history_100423d8;
extern RendservDevice rendserv_device_10042370;
extern std::uint32_t rendserv_primary_options_mask_10042b9c, rendserv_secondary_options_mask_10042ba0;
extern RendservDetailScale rendserv_detail_scale_1003e4f0;
extern std::uint32_t rendserv_mode_word_100422b4;

extern "C" const void* const rendserv_service_base_10034370[2];
extern "C" const void* const rendserv_ref_base_10034430[3];
extern "C" void __fastcall rendserv_service_ref_retain_100050f0(ServiceRef*);
extern "C" bool __fastcall rendserv_service_ref_release_10005100(ServiceRef*);
extern "C" void* __fastcall delete_ref_100052d0(ServiceRef*, void*, std::uint32_t);
extern "C" void __fastcall add_service_ref_10004c60(void*);
extern "C" bool __fastcall release_service_ref_10004c70(void*);
extern "C" void __fastcall add_gdi_ref_10027d90(ServiceRef*);
extern "C" bool __fastcall release_gdi_ref_10027da0(ServiceRef*);
extern "C" void* __fastcall delete_driver_names_1000a310(ServiceRef*, void*, std::uint32_t);
extern "C" std::uint32_t __fastcall rendserv_create_point_light_1000c520(RendservRenderer*, void*, void**);
extern "C" std::uint32_t __fastcall rendserv_create_infinite_light_1000c3d0(RendservRenderer*, void*, void**);
extern "C" std::uint32_t __fastcall rendserv_create_object_10009c70(RendservRenderer*, void*, void**);
extern "C" void __fastcall rendserv_notify_active_100061c0(RendservRenderer*);
extern "C" void* __cdecl rendserv_find_cache_node_1001b660(void* tree, const char* key);
extern "C" void __cdecl rendserv_copy_cache_key_10029540(char* destination, const char* source);

extern "C" void __fastcall rendserv_set_options_1000fa40(RendservRenderer*, void*, const std::uint8_t*);
extern "C" std::uint8_t* __fastcall rendserv_get_options_1000fac0(RendservRenderer*, void*);
extern "C" void __fastcall rendserv_set_lod_limit_1000fad0(RendservRenderer*, void*, double);
extern "C" long double __fastcall rendserv_get_lod_limit_1000fb50(RendservRenderer*, void*);
extern "C" long double __fastcall rendserv_get_lod_limit_1000fbc0(RendservRenderer*, void*);
extern "C" void __fastcall rendserv_set_detail_scale_1000fc40(RendservRenderer*, void*, double);
extern "C" float __fastcall rendserv_get_detail_scale_1000fc80(RendservRenderer*, void*);

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(CRITICAL_SECTION) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(ServiceRef) == 8 && sizeof(GdiMode) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(RendererService) == 0x95 && offsetof(RendererService, refs) == 4 &&
              offsetof(RendererService, modes) == 0x10 && offsetof(RendererService, name) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(RendservRenderer::Slot) == 0x684 && offsetof(RendservRenderer::Slot, word_80) == 0x80), "");
NR_ASSERT_LAYOUT_32((sizeof(RendservRenderer) == 0x68bc && offsetof(RendservRenderer, slots) == 0x5e), "");
NR_ASSERT_LAYOUT_32((offsetof(RendservRenderer, word_0c) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(RendservRenderer, word_22) == 0x22 && offsetof(RendservRenderer, word_45) == 0x45), "");
NR_ASSERT_LAYOUT_32((offsetof(RendservRenderer, word_4d) == 0x4d && offsetof(RendservRenderer, word_51) == 0x51 &&
              offsetof(RendservRenderer, word_55) == 0x55 && offsetof(RendservRenderer, word_59) == 0x59 &&
              offsetof(RendservRenderer, flag_5d) == 0x5d), "");
NR_ASSERT_LAYOUT_32((offsetof(RendservRenderer, word_689e) == 0x689e && offsetof(RendservRenderer, service) == 0x68a2), "");
NR_ASSERT_LAYOUT_32((offsetof(RendservRenderer, selection) == 0x68b6 && offsetof(RendservRenderer, flag_68ba) == 0x68ba), "");
NR_ASSERT_LAYOUT_32((sizeof(GdiSelection) == 0x38 && offsetof(GdiSelection, mode) == 0x20 &&
              offsetof(GdiSelection, surface) == 0x34), "");
NR_ASSERT_LAYOUT_32((offsetof(RendservFrameHistory, seconds) == 0x1e4 &&
              offsetof(RendservFrameHistory, cycle_sum) == 0x5b0 &&
              offsetof(RendservFrameHistory, index) == 0x5b8 &&
              offsetof(RendservFrameHistory, full) == 0x5c8), "");
NR_ASSERT_LAYOUT_32((offsetof(RendservOptionsBlock, show_frame_counters) == 0x1d &&
              offsetof(RendservOptionsBlock, lod) == 0x20 &&
              offsetof(RendservOptionsBlock, automatic_lod) == 0x24 &&
              offsetof(RendservOptionsBlock, manual_lod) == 0x28), "");
NR_ASSERT_LAYOUT_32((offsetof(RendservDevice, options) == 0x28 && sizeof(RendservDevice) == 0x54), "");

} // namespace nr::graphics
