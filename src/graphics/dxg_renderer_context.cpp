#include "dxg_d3d9_backend.h"
#include "dxg_renderer_dispatch.h"
#include "gpu_vram_query.h"
#include "ogl_rts_program_profile.h"
#include "runtime/rts.h"

#include <windows.h>
#include <algorithm>
#include <initializer_list>
#include <cstring>
#include <intrin.h>

#pragma comment(lib, "advapi32.lib")

extern "C" __declspec(dllimport) void __cdecl _FatalError(const char*, ...);

namespace nr::graphics {

struct TextureConfig;
struct DeviceConfig;
extern volatile TextureConfig dxg_texture_config_100b5c14;
extern volatile DeviceConfig dxg_device_config_100b6138;
extern volatile std::uint32_t dxg_frame_timing_100b6348[];
extern DxgRenderer* volatile dxg_bound_renderer_100b5aac;
extern void* volatile dxg_scene_render_state_100aaf3c;
extern char dxg_adapter_default_name_100b5ab8[4];
extern const char* volatile dxg_startup_name_100b6340;
extern const char* volatile dxg_startup_name_100b6234;
extern volatile std::uint32_t dxg_warmup_quad_100b61b0[32];
extern const DxgRendererDispatch<1> dxg_context_table_10096f84;
extern const DxgRendererDispatch<4> dxg_mode_table_10096f88;
extern const DxgRendererDispatch<1> dxg_texture_record_table_10097010;

void __cdecl pure_call_10085c1c();
void fill_dxg_gamma_channels_1000cb35(float divisor, const void* bias, std::uint16_t (*ramp)[256]);
void fill_dxg_noise_bitmap_1000b522(std::uint8_t* pixels);
extern "C" std::uint32_t __fastcall dxg_get_loading_class_name_100010c0(const void*);
extern "C" std::uint32_t __fastcall dxg_get_loading_constructor_100010d0(const void*);
int __cdecl dxg_crt_sprintf_1008620b(char*, const char*, ...);
void* __cdecl dxg_crt_assign_float_10088425(std::int32_t is_double, void* destination, const char*);
std::int32_t __cdecl dxg_crt_classify_character_10089e4b(std::int32_t, std::int32_t);
extern volatile char dxg_crt_decimal_point_100b2080;
std::uint32_t __fastcall dxg_scene_resume_device_10008c10(void*);
std::uint32_t __fastcall dxg_scene_suspend_device_10008c60(void*);
void __fastcall update_dxg_frame_timing_10020bf0(volatile std::uint32_t*);
void __cdecl rotate_dxg_batch_caches_10053730();
extern "C" const char* __fastcall dxg_profile_key_name_10014b90(const void*);
extern "C" const char* __fastcall dxg_profile_comment_10008d00(const void*);
std::uint8_t __fastcall default_true_10005ef0(void*);
void __cdecl reset_dxg_device_resources_10029470();
std::int32_t __fastcall attach_dxg_context_depth_10008230(DxgRenderContext*);
void __fastcall suspend_dxg_reset_child_1000cdff(DxgRenderer*);
void __cdecl rebuild_dxg_device_resources_10029330(void* device);
void __fastcall resume_dxg_reset_child_1000cdda(DxgRenderer*);
void __fastcall reset_dxg_default_filters_10009d20(DxgRenderer*);
std::int32_t __fastcall create_dxg_context_device_10007d70(DxgRenderContext*, void*, void* mode);
std::int32_t __fastcall probe_dxg_context_texture_formats_10008680(DxgRenderContext*, void*, void* mode);
void __fastcall dxg_scene_apply_record_1003bd90(void*, void*, std::uint32_t stage, std::uint32_t coord);
void __fastcall enumerate_dxg_adapter_10014870(DxgRenderer*, void*, void* direct3d, std::int32_t ordinal);
std::int32_t __fastcall initialize_dxg_adapter_10014340(void* adapter);
void __cdecl erase_dxg_texture_name_10018f60(const char* name);
void __fastcall destroy_dxg_texture_record_10017870(void* record);
void __fastcall finish_dxg_texture_upload_10017970(void* record);
void __cdecl free_dxg_bitmap_10001f90(void* bitmap);
std::uint32_t __fastcall load_dxg_texture_record_10018840(void*, void*, const char*, PapyFile*,
                                                        std::uint8_t, std::uint8_t, std::uint8_t);
std::uint32_t __fastcall dxg_upload_scene_texture_1003c0b0(void*, void*, const void*, std::uint8_t);
std::uint32_t __cdecl reduce_dxg_texture_budget_1003d4c0();
void __fastcall retain_adapter(void* adjusted);
std::uint8_t __fastcall release_adapter(void* adjusted);
void* __fastcall delete_base_adapter(void* adjusted, void*, std::uint32_t flags);
extern const DxgRendererDispatch<2> adapterBaseTable;

void* volatile dxg_context_request_mode_100b5934;
DxgRenderContext* volatile dxg_context_request_receiver_100b5938;
volatile std::uint8_t dxg_context_request_done_100b593c;
volatile std::int32_t dxg_context_request_result_100b5940;
void* volatile dxg_context_device_observers_100b6be8;
void* dxg_context_swap_chains_100b58ec[8];
HWND dxg_context_swap_windows_100b590c[8];
std::int32_t dxg_context_swap_count_100b592c;
void* dxg_context_swap_chain_100b5930;
std::uint32_t dxg_bitmap_bytes_100b5864;
void* volatile dxg_device_buffers_100b6ac4[4];
volatile std::int32_t dxg_device_resource_refs_100b6ad4;
volatile std::uint32_t dxg_aux_vertex_shader_100b6aec;
volatile std::uint32_t dxg_main_vertex_shader_100b5894;
volatile std::uint32_t dxg_main_pixel_shader_100b5898;
std::uint32_t dxg_session_next_id_100b5be8;

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;
constexpr unsigned adapter = 0x9690;
constexpr unsigned current = 0x96a4;
constexpr unsigned whiteTexture = 0x96a8;
constexpr unsigned fontTexture = 0x96ac;
constexpr unsigned staticTexture = 0x96b0;
constexpr unsigned direct3d = 0x2e;
constexpr unsigned device = 0x32;
constexpr unsigned window = 0x1a;
constexpr unsigned scene = 0x53;
constexpr Byte debugFontPixels[0x4000]{
#include "dxg_debug_font_bytes.inc"
};
constexpr unsigned mode = 0x62;
static_assert(sizeof(void*) == 4);

template<class T>
T get(const void* object, unsigned offset = 0) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof(T));
    return value;
}

template<class T>
void put(void* object, unsigned offset, T value) {
    std::memcpy(static_cast<Byte*>(object) + offset, &value, sizeof(T));
}

Byte* bytes(void* object, unsigned offset) { return static_cast<Byte*>(object) + offset; }

template<class Result, class... Args>
Result method(void* object, unsigned offset, Args... args) {
    using Fn = Result (__thiscall*)(void*, Args...);
    return get<Fn>(get<const void*>(object), offset)(object, args...);
}

template<class Result, class... Args>
Result com(void* object, unsigned offset, Args... args) {
    using Fn = Result (WINAPI*)(void*, Args...);
    return get<Fn>(get<const void*>(object), offset)(object, args...);
}

void* context_device(DxgRenderContext* context) { return get<void*>(context, device); }
DxgRenderContext* active_context() { return get<DxgRenderContext*>(dxg_active_renderer_100b5aa0, current); }

void* active_device() {
    auto* context = active_context();
    return context ? context_device(context) : nullptr;
}

// 100296C0 and 10006590. Delete handles before clearing their cells.
void delete_vertex_shader(void* device, volatile Word& shader) {
    if (const Word handle = shader) {
        if (device) com<HRESULT>(device, 0x138, handle);
        shader = 0;
    }
}

void delete_main_shaders_10006590(void* device) {
    delete_vertex_shader(device, dxg_main_vertex_shader_100b5894);
    if (const Word handle = dxg_main_pixel_shader_100b5898) {
        if (device) com<HRESULT>(device, 0x168, handle);
        dxg_main_pixel_shader_100b5898 = 0;
    }
}

// 10008C90 returns success when there is no presentation object.
bool present_context(DxgRenderContext* context, const RECT* source = nullptr,
                     const RECT* destination = nullptr, HWND windowOverride = nullptr) {
    if (!context) return false;
    if (auto hwnd = get<HWND>(context, window); hwnd && IsIconic(hwnd)) return false;
    const bool fullscreen = get<Byte>(dxg_active_renderer_100b5aa0, 0x51) != 0;
    auto* target = fullscreen ? context_device(context) : dxg_context_swap_chain_100b5930;
    if (!target) return true;
    auto* dev = context_device(context);
    if (!dev || com<HRESULT>(dev, 0x0c) < 0) return false;
    return com<HRESULT>(target, fullscreen ? 0x3c : 0x0c,
                        source, destination, windowOverride, static_cast<const RGNDATA*>(nullptr)) == 0;
}

// 1000A030 resets the full viewport through the active renderer, then clears the receiver's device.
void clear_presented_frame(DxgRenderer* renderer, const Byte* color) {
    struct Viewport { Word x, y, width, height; float minDepth, maxDepth; };
    static_assert(sizeof(Viewport) == 0x18);
    const Viewport viewport{0, 0, get<Word>(renderer, 0x39), get<Word>(renderer, 0x3d), 0.0f, 1.0f};
    auto* owner = dxg_active_renderer_100b5aa0;
    auto* context = owner ? get<DxgRenderContext*>(owner, current) : nullptr;
    if (auto* dev = context ? context_device(context) : nullptr) {
        if (com<HRESULT>(dev, 0xa0, &viewport) == 0)
            put(owner, 0x9d76, viewport);
    }
    auto* targetContext = get<DxgRenderContext*>(renderer, current);
    auto* target = targetContext ? context_device(targetContext) : nullptr;
    if (!target) return;
    const Word rgb = 0xff000000u | (Word{color[2]} << 16) | (Word{color[1]} << 8) | color[0];
    com<HRESULT>(target, 0x90, 0u, static_cast<const void*>(nullptr), 1u, rgb, 1.0f, 0u);
}

// 10008880: change the target window, optionally selecting an additional swap chain.
Int __fastcall set_context_window(DxgRenderContext* context, void*, HWND replacement) {
    dxg_scene_suspend_device_10008c60(context);
    if (get<HWND>(context, window) != replacement) {
        if (replacement && !get<Byte>(dxg_active_renderer_100b5aa0, 0x51)) {
            void* chain = nullptr;
            for (Int i = 0; i < dxg_context_swap_count_100b592c; ++i) {
                if (dxg_context_swap_windows_100b590c[i] != replacement) continue;
                chain = dxg_context_swap_chains_100b58ec[i];
                break;
            }
            if (!chain) {
                Word parameters[13]{};
                parameters[2] = get<Word>(context, 0x56);
                parameters[5] = 3;
                put(parameters, 0x18, replacement);
                parameters[7] = 1;
                com<HRESULT>(context_device(context), 0x34, parameters, &chain);
                const Int index = dxg_context_swap_count_100b592c;
                dxg_context_swap_chains_100b58ec[index] = chain;
                dxg_context_swap_windows_100b590c[index] = replacement;
                dxg_context_swap_count_100b592c = index + 1;
            }
            void* backBuffer;
            void* depthStencil;
            dxg_context_swap_chain_100b5930 = chain;
            com<HRESULT>(chain, 0x10, 0u, 0u, &backBuffer);
            com<HRESULT>(context_device(context), 0x84, &depthStencil);
            com<HRESULT>(context_device(context), 0x7c, backBuffer, depthStencil);
            com<ULONG>(backBuffer, 0x08);
            com<ULONG>(depthStencil, 0x08);
        }
        put(context, window, replacement);
    }
    GetClientRect(get<HWND>(context, window), reinterpret_cast<RECT*>(bytes(context, 0x1e)));
    dxg_scene_resume_device_10008c10(context);
    return 1;
}


#define DXG_SLOT(name) reinterpret_cast<DxgRendererSlot>(name)

// 10008420 / 10008440 and the three message 0xD88 callbacks.
template<unsigned Field>
void __cdecl release_context_interface() {
    auto* context = dxg_context_request_receiver_100b5938;
    if (auto* object = get<void*>(context, Field)) com<ULONG>(object, 8);
    put(context, Field, static_cast<void*>(nullptr));
    dxg_context_request_result_100b5940 = 1;
    dxg_context_request_done_100b593c = 1;
}

void __cdecl create_device_request() {
    auto* requestedMode = dxg_context_request_mode_100b5934;
    auto* context = dxg_context_request_receiver_100b5938;
    dxg_context_request_result_100b5940 = create_dxg_context_device_10007d70(context, nullptr, requestedMode);
    dxg_context_request_done_100b593c = 1;
}

void publish_request(DxgRenderContext* context, void* requestedMode) {
    dxg_context_request_mode_100b5934 = requestedMode;
    dxg_context_request_receiver_100b5938 = context;
    dxg_context_request_done_100b593c = 0;
    dxg_context_request_result_100b5940 = 0;
}

Int dispatch_request(DxgRenderer* renderer, void (__cdecl* callback)()) {
    if (get<Byte>(renderer, 0x10)) {
        SendMessageA(get<HWND>(renderer, 0x45), 0x0d88, 0, reinterpret_cast<LPARAM>(callback));
    } else {
        callback();
    }
    return dxg_context_request_result_100b5940;
}

// 10008320. The active renderer's device can differ from the receiver's device.
Int __fastcall reset_context_worker_10008320(DxgRenderContext* context) {
    if (!context) return 0;
    auto* dev = context_device(context);
    if (!dev) return 0;
    if (static_cast<Word>(com<HRESULT>(dev, 0x0c)) != 0x88760869u)
        return 0;
    if (auto hwnd = get<HWND>(context, window); hwnd && IsIconic(hwnd))
        return 0;
    if (get<Byte>(context, scene))
        dxg_scene_suspend_device_10008c60(context);
    if (!clear_dxg_device_caches_10053660()) return 0;

    for (Int i = 0; i < dxg_context_swap_count_100b592c; ++i) {
        if (dxg_context_swap_chains_100b58ec[i]) {
            com<ULONG>(dxg_context_swap_chains_100b58ec[i], 0x08);
            dxg_context_swap_chains_100b58ec[i] = nullptr;
            dxg_context_swap_windows_100b590c[i] = nullptr;
        }
    }
    dxg_context_swap_count_100b592c = 0;
    dxg_context_swap_chain_100b5930 = nullptr;

    for (auto* observer = dxg_context_device_observers_100b6be8; observer;
         observer = get<void*>(observer, 4))
        method<void>(observer, 0);
    method<void>(dxg_active_renderer_100b5aa0, 0x180);
    if (auto* active = active_device())
        com<HRESULT>(active, 0x14, 0u);
    com<HRESULT>(dev, 0x7c, static_cast<void*>(nullptr), static_cast<void*>(nullptr));
    if (com<HRESULT>(dev, 0x38, bytes(context, 0x92)) < 0) return 0;

    Int result = get<Byte>(context, 0x52) ? attach_dxg_context_depth_10008230(context) : 1;
    for (auto* observer = dxg_context_device_observers_100b6be8; observer;
         observer = get<void*>(observer, 4))
        if (method<Int>(observer, 4) != 1) result = 0;
    if (dxg_scene_render_state_100aaf3c)
        method<void>(dxg_scene_render_state_100aaf3c, 4);
    reset_dxg_renderer_states_10009a30(dxg_active_renderer_100b5aa0);
    reset_dxg_default_filters_10009d20(dxg_active_renderer_100b5aa0);
    return result;
}

volatile Int dxg_context_reset_status_100b58e4;

void __cdecl reset_context_request_10008a50() {
    const Int result = reset_context_worker_10008320(dxg_context_request_receiver_100b5938);
    dxg_context_request_result_100b5940 = result;
    dxg_context_reset_status_100b58e4 = result;
    dxg_context_request_done_100b593c = 1;
}

Int __fastcall reset_context_bridge_100089c0(DxgRenderContext* context) {
    if (!context) return 0;
    auto* dev = context_device(context);
    if (!dev) return 0;
    if (static_cast<Word>(com<HRESULT>(dev, 0x0c)) != 0x88760869u) return 0;
    if (auto hwnd = get<HWND>(context, window); hwnd && IsIconic(hwnd)) return 0;

    auto* renderer = dxg_active_renderer_100b5aa0;
    dxg_context_request_mode_100b5934 = nullptr;
    dxg_context_request_receiver_100b5938 = context;
    dxg_context_request_done_100b593c = 0;
    const bool sendToWindow = *static_cast<volatile Byte*>(bytes(renderer, 0x10)) != 0;
    dxg_context_request_result_100b5940 = 0;
    dxg_context_reset_status_100b58e4 = 0;

    suspend_dxg_reset_child_1000cdff(renderer);
    reset_dxg_device_resources_10029470();
    if (sendToWindow) {
        renderer = dxg_active_renderer_100b5aa0;
        SendMessageA(get<HWND>(renderer, 0x45), 0x0d88, 0,
                     reinterpret_cast<LPARAM>(reset_context_request_10008a50));
    } else {
        reset_context_request_10008a50();
    }
    if (!dxg_context_reset_status_100b58e4) return 0;
    rebuild_dxg_device_resources_10029330(context_device(context));
    resume_dxg_reset_child_1000cdda(dxg_active_renderer_100b5aa0);
    return dxg_context_request_result_100b5940;
}

// 10008A70 and 10008B20.
void release_device(DxgRenderContext* context) {
    publish_request(context, nullptr);
    if (context_device(context)) {
        reset_dxg_device_resources_10029470();
        for (auto* observer = dxg_context_device_observers_100b6be8; observer;
             observer = get<void*>(observer, 4)) {
            method<void>(observer, 0);
        }
        com<HRESULT>(context_device(context), 0x14, 0u);
    }
    dispatch_request(dxg_active_renderer_100b5aa0, release_context_interface<device>);
}

void release_direct3d(DxgRenderContext* context) {
    auto* renderer = dxg_active_renderer_100b5aa0;
    // This variant publishes the receiver before clearing the mode.
    dxg_context_request_receiver_100b5938 = context;
    dxg_context_request_mode_100b5934 = nullptr;
    dxg_context_request_done_100b593c = 0;
    dxg_context_request_result_100b5940 = 0;
    dispatch_request(renderer, release_context_interface<direct3d>);
}

// 10008460: first try exact depth, then retry by dimensions alone.
Int ensure_device(DxgRenderContext* context) {
    GetClientRect(get<HWND>(context, window), reinterpret_cast<RECT*>(bytes(context, 0x1e)));
    if (context_device(context)) return 1;
    auto* modes = get<void*>(dxg_active_renderer_100b5aa0, adapter);
    if (!modes) return 0;
    for (bool exactDepth : {true, false}) {
        const Int count = method<Int>(modes, 8);
        for (Int i = 0; i < count; ++i) {
            auto* candidate = method<void*>(modes, 0x0c, i);
            const auto width = get<Word>(dxg_active_renderer_100b5aa0, 0x39);
            if (method<Word>(candidate, 0) != width) continue;
            const auto height = get<Word>(dxg_active_renderer_100b5aa0, 0x3d);
            if (method<Word>(candidate, 4) != height) continue;
            if (exactDepth) {
                const auto depth = get<Word>(dxg_active_renderer_100b5aa0, 0x41);
                if (method<Word>(candidate, 8) != depth) continue;
            }
            dxg_context_request_receiver_100b5938 = context;
            dxg_context_request_mode_100b5934 = candidate;
            auto* renderer = dxg_active_renderer_100b5aa0;
            dxg_context_request_done_100b593c = 0;
            dxg_context_request_result_100b5940 = 0;
            if (dispatch_request(renderer, create_device_request) == 1) return 1;
        }
    }
    return 0;
}

// 10007BE0. Preserve the first creation result even if the prior mode works.
Int change_context_mode(DxgRenderContext* context, void* replacement) {
    struct PreviousMode {
        const DxgRendererDispatch<4>* table;
        Word width, height, depth, format, ordinal;
    };
    PreviousMode prior{&dxg_mode_table_10096f88, get<Word>(context, 0x66), get<Word>(context, 0x6a),
                       get<Word>(context, 0x6e), get<Word>(context, 0x72), get<Word>(context, 0x76)};
    if (prior.ordinal != get<Word>(replacement, 0x14)) return 0;
    if (prior.width == get<Word>(replacement, 4) && prior.height == get<Word>(replacement, 8) &&
        prior.depth == get<Word>(replacement, 0x0c)) return 1;

    dxg_scene_suspend_device_10008c60(context);
    method<void>(dxg_active_renderer_100b5aa0, 0x180);
    com<HRESULT>(active_device(), 0x14, 0u);
    const auto create = [context](void* requested) {
        dxg_context_request_receiver_100b5938 = context;
        dxg_context_request_mode_100b5934 = requested;
        auto* renderer = dxg_active_renderer_100b5aa0;
        dxg_context_request_done_100b593c = 0;
        dxg_context_request_result_100b5940 = 0;
        return dispatch_request(renderer, create_device_request);
    };
    release_device(context);
    const auto result = create(replacement);
    if (result != 1) {
        release_device(context);
        create(&prior);
    }

    auto* d3d = context_device(context);
    if (!d3d) return result;
    const auto* config = reinterpret_cast<const volatile Byte*>(&dxg_texture_config_100b5c14);
    if (get<Byte>(dxg_active_renderer_100b5aa0, 0x52) && config[0x2b] &&
        com<HRESULT>(d3d, 0x90, 0u, static_cast<void*>(nullptr), 1u, 0u, 0.0f, 0u) >= 0)
        present_context(context);
    if (!clear_dxg_device_caches_10053660()) return 0;
    bool observersReady = true;
    for (auto* observer = dxg_context_device_observers_100b6be8; observer; observer = get<void*>(observer, 4))
        if (method<Int>(observer, 4) != 1) observersReady = false;
    if (!observersReady) return 0;
    dxg_scene_resume_device_10008c10(context);
    return result;
}

// Adapter tables at 100953C0, 10096F50, 100975C0 and 100975CC.
void* __fastcall delete_adapter(void* adjusted, void*, Word flags);
extern const DxgRendererDispatch<8> adapterTable;
extern const DxgRendererDispatch<3> adapterSecondaryTable;
extern const DxgRendererDispatch<3> adapterBaseSecondaryTable;


void __fastcall retain_adapter_primary(void* self) { retain_adapter(bytes(self, 4)); }
Byte __fastcall release_adapter_primary(void* self) { return release_adapter(bytes(self, 4)); }


void* __fastcall delete_adapter(void* secondary, void*, Word flags) {
    auto* self = static_cast<Byte*>(secondary) - 4;
    put(self, 0, &adapterTable);
    put(secondary, 0, &adapterSecondaryTable);
    for (Word i = 0; i < get<Word>(secondary, 8); ++i) {
        auto** modes = get<void**>(secondary, 0x0c);
        if (auto* item = modes[i]) {
            put(item, 0, &dxg_mode_table_10096f88);
            ::_memFree(item);
        }
        get<void**>(secondary, 0x0c)[i] = nullptr;
    }
    auto* modes = get<void*>(secondary, 0x0c);
    put(secondary, 8, Word{0});
    if (modes) ::_memFree(modes);
    put(secondary, 0x0c, static_cast<void*>(nullptr));
    put(secondary, 0, &adapterBaseSecondaryTable);
    if ((flags & 1) && self) ::_memFree(self);
    return self;
}

void* __fastcall adapter_mode_at(void* self, void*, Word index) {
    return index < get<Word>(self, 0x0c) ? get<void**>(self, 0x10)[index] : nullptr;
}
const char* __fastcall adapter_name(void* self) { return static_cast<const char*>(self) + 0x14; }
Byte __fastcall adapter_flag(void* self) { return get<Byte>(self, 0x94); }
const char* __fastcall adapter_kind(void*, void*, Word select) {
    return (select & 0xff) ? "D3D" : "DirectX D3D";
}

const DxgRendererDispatch<3> adapterBaseSecondaryTable{{DXG_SLOT(retain_adapter), DXG_SLOT(release_adapter),
    DXG_SLOT(delete_base_adapter)}};
const DxgRendererDispatch<3> adapterSecondaryTable{{DXG_SLOT(retain_adapter), DXG_SLOT(release_adapter),
    DXG_SLOT(delete_adapter)}};
const DxgRendererDispatch<8> adapterTable{{DXG_SLOT(retain_adapter_primary), DXG_SLOT(release_adapter_primary),
    DXG_SLOT(dxg_profile_key_name_10014b90), DXG_SLOT(adapter_mode_at), DXG_SLOT(adapter_name), DXG_SLOT(adapter_flag),
    DXG_SLOT(default_true_10005ef0), DXG_SLOT(adapter_kind)}};

struct SessionResource {
    const DxgRendererDispatch<2>* methods;
    float state[9];
    Byte flags[4];
    const DxgRendererDispatch<3>* reference;
    Word references;
    Word reserved[2];
    Word id;
};
static_assert(sizeof(SessionResource) == 0x40 && offsetof(SessionResource, reference) == 0x2c);

void __fastcall retain_session_resource_10013c50(SessionResource* resource) {
    retain_adapter(&resource->reference);
}
Byte __fastcall release_session_resource_10013c60(SessionResource* resource) {
    return release_adapter(&resource->reference);
}

// The two reference slots keep their own native addresses.
void __fastcall retain_session_reference_10014230(Byte* reference) { retain_adapter(reference); }
Byte __fastcall release_session_reference_10014240(Byte* reference) { return release_adapter(reference); }
void* __fastcall delete_session_resource_10013c70(Byte* reference, void*, Word flags) {
    auto* resource = reference - 0x2c;
    put(reference, 0, &adapterBaseSecondaryTable);
    if ((flags & 1) && resource) ::_memFree(resource);
    return resource;
}

const DxgRendererDispatch<3> session_reference_10097564{{
    DXG_SLOT(retain_session_reference_10014230), DXG_SLOT(release_session_reference_10014240),
    DXG_SLOT(delete_session_resource_10013c70)}};
const DxgRendererDispatch<2> session_resource_10097570{{
    DXG_SLOT(retain_session_resource_10013c50), DXG_SLOT(release_session_resource_10013c60)}};

} // namespace

void __fastcall retain_adapter(void* adjusted) {
    put(adjusted, 4, get<Word>(adjusted, 4) + 1);
}

Byte __fastcall release_adapter(void* adjusted) {
    const Word refs = get<Word>(adjusted, 4) - 1;
    put(adjusted, 4, refs);
    if (static_cast<Int>(refs) > 0) return 0;
    method<void*>(adjusted, 8, 1u);
    return 1;
}
void* __fastcall delete_base_adapter(void* adjusted, void*, Word flags) {
    put(adjusted, 0, &adapterBaseSecondaryTable);
    if ((flags & 1) && adjusted) ::_memFree(adjusted);
    return adjusted;
}
const DxgRendererDispatch<2> adapterBaseTable{{pure_call_10085c1c, pure_call_10085c1c}};
// 100975EC / 100975F8. The basic adapter stores driver names, not mode records.
void __fastcall retain_basic_adapter_10006210(void* secondary) { retain_adapter(secondary); }
Byte __fastcall release_basic_adapter_10006220(void* secondary) { return release_adapter(secondary); }
void* __fastcall delete_basic_adapter_100061e0(void* secondary, void*, Word flags) {
    auto* object = bytes(secondary, 0) - 4;
    put(secondary, 0, &adapterBaseSecondaryTable);
    if ((flags & 1) && object) ::_memFree(object);
    return object;
}
void __fastcall retain_basic_adapter_primary_1005da00(void* object) { retain_adapter_primary(object); }
Byte __fastcall release_basic_adapter_primary_1005da10(void* object) { return release_adapter_primary(object); }

namespace {

const char* __fastcall get_basic_adapter_name_10014ba0(void* object, void*, Word index) {
    if (index >= get<Word>(object, 0x0c)) return nullptr;
    return reinterpret_cast<const char*>(bytes(object, 0x10 + 0x200 * index));
}
const DxgRendererDispatch<3> basicAdapterSecondaryTable{{DXG_SLOT(retain_basic_adapter_10006210),
    DXG_SLOT(release_basic_adapter_10006220), DXG_SLOT(delete_basic_adapter_100061e0)}};
const DxgRendererDispatch<4> basicAdapterTable{{DXG_SLOT(retain_basic_adapter_primary_1005da00),
    DXG_SLOT(release_basic_adapter_primary_1005da10), DXG_SLOT(dxg_profile_key_name_10014b90),
    DXG_SLOT(get_basic_adapter_name_10014ba0)}};

// 100149B0. Enumerating and populating a selected adapter are separate operations.
Int select_adapter(DxgRenderer* renderer) {
    put(renderer, 0x968c, Word{0});
    auto* api = dxg_create_d3d9();
    if (!api) return 0;
    const auto count = static_cast<Int>(com<UINT>(api, 0x10));
    for (Int i = 0; i < count; ++i) {
        enumerate_dxg_adapter_10014870(renderer, nullptr, api, i);
        if (get<Int>(renderer, 0x968c) > get<Int>(renderer, 0x4d)) break;
    }
    com<ULONG>(api, 8);
    const auto found = get<Int>(renderer, 0x968c);
    if (!found) return 0;
    auto selected = get<Int>(renderer, 0x4d);
    if (found < static_cast<Int>(static_cast<Word>(selected) + 1) || selected < 0) {
        selected = 0;
        put(renderer, 0x4d, selected);
    }
    const auto* entry = reinterpret_cast<const Byte*>(renderer) + 0x7c + 0x961 * selected;
    const Byte flag = (get<Word>(entry, 0x14) >> 19) & 1;
    void* object = nullptr;
    if (::_memAlloc(&object, 0x95) == 0) object = nullptr;
    if (object) {
        put(object, 0, &adapterBaseTable);
        put(object, 4, &adapterBaseSecondaryTable);
        put(object, 8, Word{1});
        put(object, 0x0c, Word{0});
        put(object, 0x10, Word{0});
        put(object, 0x94, Byte{0});
        put(object, 0, &adapterTable);
        put(object, 4, &adapterSecondaryTable);
        std::strcpy(reinterpret_cast<char*>(bytes(object, 0x14)), dxg_adapter_default_name_100b5ab8);
    }
    put(renderer, adapter, object);
    if (!object) return 0;
    std::strcpy(reinterpret_cast<char*>(bytes(object, 0x14)), reinterpret_cast<const char*>(entry + 0xdd));
    put(object, 0x93, Byte{0});
    put(object, 0x94, flag);
    return initialize_dxg_adapter_10014340(object);
}

// 10014D70. Capabilities are the Win32 D3DCAPS8 layout.
void configure_texture_caps() {
    auto* config = reinterpret_cast<volatile Byte*>(&dxg_texture_config_100b5c14);
    auto write = [config](unsigned offset, auto value) {
        const auto* representation = reinterpret_cast<const Byte*>(&value);
        for (unsigned i = 0; i < sizeof(value); ++i) config[offset + i] = representation[i];
    };
    write(4, 256u);
    write(8, 1u);
    write(0x0c, 1u);
    for (unsigned i = 0x10; i < 0x15; ++i) write(i, Byte{0});
    write(0x15, 0u);
    for (unsigned i = 0x19; i <= 0x25; i += 4) write(i, 1u);
    for (unsigned i = 0x29; i < 0x2e; ++i) write(i, Byte{0});
    write(0x2e, 0u);
    write(0x32, 0u);
    write(0x36, Byte{0});
    write(0x37, Byte{0});
    Word caps[0x35]{};
    if (com<HRESULT>(context_device(active_context()), 0x1c, caps) < 0) return;
    const Int stages = (std::max)(1, static_cast<Int>((std::min)(caps[0x94/4], caps[0x98/4])));
    write(8, static_cast<Word>(stages));
    write(0x0c, static_cast<Word>(stages));
    if (stages > 2) write(8, 2u);
    alignas(4) Byte identifier[0x42c];
    auto* renderer = dxg_active_renderer_100b5aa0;
    auto* api = get<void*>(active_context(), direct3d);
    if (com<HRESULT>(api, 0x14, get<Word>(renderer, 0x4d), 2u, static_cast<void*>(identifier)) >= 0) {
        const auto* description = reinterpret_cast<const char*>(identifier + 0x200);
        if (std::strstr(description, "VOODOO2") || std::strstr(description, "Voodoo2") ||
            std::strstr(description, "voodoo2")) write(8, 1u);
    }
    const Word filters = caps[0x40/4];
    write(0x1d, 1u + ((filters >> 25) & 1));
    write(0x21, 1u + ((filters >> 9) & 1));
    write(0x25, 1u + ((filters >> 17) & 1));
    write(0x2c, static_cast<Byte>((caps[0x0c/4] >> 17) & 1));
    const Int maxDimension = (std::max)(static_cast<Int>(caps[0x58/4]), static_cast<Int>(caps[0x5c/4]));
    if (maxDimension > 256) write(4, static_cast<Word>(maxDimension));
    write(0x19, caps[0x6c/4] > 1 ? caps[0x6c/4] : 0u);
    write(0x2d, static_cast<Byte>((caps[0x24/4] >> 16) & 1));
    const Word ops = caps[0x90/4];
    write(0x13, static_cast<Byte>((ops & 0x600000) != 0));
    write(0x14, static_cast<Byte>((ops >> 23) & 1));
    write(0x15, caps[0xcc/4] & 0xffff);
    write(0x12, static_cast<Byte>((caps[0x3c/4] >> 11) & 1));

    auto queryContext = [] { return method<void*>(dxg_active_renderer_100b5aa0, 0x24); };
    const auto format = method<Word>(bytes(queryContext(), mode), 0x0c);
    const auto ordinal = get<Word>(queryContext(), mode + 0x14);
    const auto* entry = reinterpret_cast<const Byte*>(dxg_active_renderer_100b5aa0) + 0x7c + 0x961u * ordinal;
    const auto index = get<Word>(entry);
    const auto type = get<Word>(entry, 4);
    api = get<void*>(queryContext(), direct3d);
    auto supports_bump = [&](Word candidate) {
        return com<HRESULT>(api, 0x28, index, type, format, 0u, 3u, candidate) >= 0;
    };
    if (supports_bump(0x3e) && (ops & 0x400000)) write(0x32, 3u);
    else if (supports_bump(0x3d) && (ops & 0x400000)) write(0x32, 2u);
    else if (supports_bump(0x3c) && (ops & 0x200000)) write(0x32, 1u);
    if (caps[0xc4/4] >= 0xfffe0100) {
        const auto first = get<Word>(queryContext(), 0x5a);
        write(0x36, static_cast<Byte>(first == 0x4b || get<Word>(queryContext(), 0x5a) == 0x4f));
    }
    write(0x2e, 6u);
    write(0x37, static_cast<Byte>((caps[0x0c/4] >> 29) & 1));
}

template<class T>
struct [[gnu::packed, gnu::may_alias]] ProfileCell { T value; };

template<class T>
volatile ProfileCell<T>& profile_field(volatile void* object, unsigned offset) {
    auto* cell = static_cast<volatile Byte*>(object) + offset;
    return *reinterpret_cast<volatile ProfileCell<T>*>(cell);
}

constexpr char analysisSection[] = "3D Accelerator Analysis";

// Both renderer DLLs use the same RTS ProgramProfile storage and import ABI.
class DxgAnalysisProfile {
public:
    DxgAnalysisProfile() { ogl_rts_program_profile_open(&profile, nullptr, "rend_dxg.ini"); }
    ~DxgAnalysisProfile() { ogl_rts_program_profile_destroy(&profile); }
    DxgAnalysisProfile(const DxgAnalysisProfile&) = delete;
    DxgAnalysisProfile& operator=(const DxgAnalysisProfile&) = delete;

    Int read_integer(const char* key, Int fallback) {
        Int value;
        return ogl_rts_program_profile_get_integer(&profile, nullptr, analysisSection, key,
                                                   &value, fallback) == 1 ? value : fallback;
    }

    void read_text(const char* key, char* text) {
        if (ogl_rts_program_profile_get_text(&profile, nullptr, analysisSection, key, text, "", 255) != 1)
            text[0] = '\0';
    }

    bool set(const char* key, const char* text) {
        return ogl_rts_program_profile_set_text(&profile, nullptr, analysisSection, key, text, 0) == 1;
    }

    bool set(const char* key, Int value) {
        return ogl_rts_program_profile_set_integer(&profile, nullptr, analysisSection, key, value, 0) == 1;
    }

    Word save() { return ogl_rts_program_profile_save(&profile, nullptr, nullptr); }

private:
    OglRtsProgramProfile profile;
};

struct ProfileAdapter {
    alignas(4) Byte identifier[0x42c];
    const char* driver = "?";
    const char* description = "?";
    char version[64];

    ProfileAdapter() {
        version[0] = '0';
        version[1] = '\0';
        auto* renderer = dxg_active_renderer_100b5aa0;
        auto* context = get<DxgRenderContext*>(renderer, current);
        auto* api = context ? get<void*>(context, direct3d) : nullptr;
        if (com<HRESULT>(api, 0x14, get<Word>(renderer, 0x4d), 2u, identifier) < 0) return;
        driver = reinterpret_cast<const char*>(identifier);
        description = reinterpret_cast<const char*>(identifier + 0x200);
        const auto high = get<Word>(identifier, 0x404);
        const auto low = get<Word>(identifier, 0x400);
        dxg_crt_sprintf_1008620b(version, "Product %d  Version %d.%d  Build %d",
                                static_cast<Int>(high >> 16), static_cast<Int>(high & 0xffff),
                                static_cast<Int>(low >> 16), static_cast<Int>(low & 0xffff));
    }
};

// 10086A1B uses the same decimal parser and binary64 packer as the DXG
// scanf assignment helper, but maps an invalid signed prefix to positive zero.
float parse_profile_float(const char* text) {
    while (dxg_crt_classify_character_10089e4b(static_cast<Byte>(*text), 8)) ++text;
    if (*text == '-') {
        const auto first = *++text;
        if ((first < '0' || first > '9') &&
            (first != dxg_crt_decimal_point_100b2080 ||
             !dxg_crt_classify_character_10089e4b(static_cast<Byte>(text[1]), 4))) return 0.0f;
        --text;
    }
    Word packed[2];
    dxg_crt_assign_float_10088425(1, packed, text);
    double parsed;
    std::memcpy(&parsed, packed, sizeof(parsed));
    return static_cast<float>(parsed);
}

bool read_profile_float(DxgAnalysisProfile& profile, const char* key, char* text, unsigned offset) {
    profile.read_text(key, text);
    if (!text[0]) return false;
    profile_field<float>(&dxg_device_config_100b6138, offset).value = parse_profile_float(text);
    return true;
}

bool read_profile_integer(DxgAnalysisProfile& profile, const char* key, unsigned offset) {
    const auto value = profile.read_integer(key, -1);
    if (value == -1) return false;
    profile_field<Int>(&dxg_device_config_100b6138, offset).value = value;
    return true;
}

// 1001DE30. A later failed lookup does not undo earlier option writes.
bool read_dxg_device_profile() {
    if (!::fileChDir(::fileGetHomeDir())) return false;
    const ProfileAdapter adapterInfo;
    DxgAnalysisProfile profile;
    auto* config = &dxg_device_config_100b6138;
    profile_field<Int>(config, 0x18).value = profile.read_integer("vSyncMode", 0);
    profile_field<Byte>(config, 0x5d).value = profile.read_integer("ShowFrameRate", 0) != 0;
    profile_field<Byte>(config, 0x5e).value = profile.read_integer("ShowStats", 0) != 0;
    profile_field<Byte>(config, 0x5f).value = profile.read_integer("ShowVerboseDebugInfo", 0) != 0;

    char text[256];
    profile.read_text("Vendor", text);
    if (std::strncmp(text, adapterInfo.description, 254) != 0 ||
        !read_profile_float(profile, "BestStampUOffset", text, 0x10) ||
        !read_profile_float(profile, "BestStampVOffset", text, 0x14) ||
        !read_profile_integer(profile, "MagFilter", 0x1c) ||
        !read_profile_integer(profile, "MinFilter", 0x20) ||
        !read_profile_integer(profile, "MipFilter", 0x24) ||
        !read_profile_float(profile, "MipMapLODBias", text, 0x28)) return false;

    const auto stencil = profile.read_integer("UseStencilBuffer", -1);
    if (stencil == -1) return false;
    profile_field<Byte>(config, 0x58).value = stencil != 0;
    read_profile_float(profile, "PolyRate", text, 0x59);
    return true;
}

// 1001E6D0. Write only the device-wide options, stopping at the first RTS failure.
Word write_dxg_device_profile() {
    if (!::fileChDir(::fileGetHomeDir())) return 0;
    const ProfileAdapter adapterInfo;
    DxgAnalysisProfile profile;
    auto* config = &dxg_device_config_100b6138;
    if (!profile.set("Vendor", adapterInfo.description) || !profile.set("Version", adapterInfo.version) ||
        !profile.set("Renderer", adapterInfo.driver) ||
        !profile.set("MagFilter", profile_field<Int>(config, 0x1c).value) ||
        !profile.set("MinFilter", profile_field<Int>(config, 0x20).value) ||
        !profile.set("MipFilter", profile_field<Int>(config, 0x24).value) ||
        !profile.set("UseStencilBuffer", Int{profile_field<Byte>(config, 0x58).value != 0})) return 0;

    char text[64];
    const auto set_float = [&](const char* key, unsigned offset) {
        dxg_crt_sprintf_1008620b(text, "%.2f", static_cast<double>(profile_field<float>(config, offset).value));
        return profile.set(key, text);
    };
    if (!set_float("BestStampUOffset", 0x10) || !set_float("BestStampVOffset", 0x14) ||
        !set_float("MipMapLODBias", 0x28) || !profile.set("vSyncMode", "0")) return 0;
    return profile.save();
}

// Query GPU dedicated VRAM in 64-bit via DXGI, falling back to D3D9 GetAvailableTextureMem()
// with a 4096 MiB fallback if the 32-bit counter wraps or saturates.
std::uint64_t query_dxg_vram_bytes() {
    Word vendorId = 0;
    Word deviceId = 0;
    Word adapterOrdinal = 0;
    if (auto* renderer = dxg_active_renderer_100b5aa0) {
        adapterOrdinal = get<Word>(renderer, 0x4d);
        if (auto* context = get<DxgRenderContext*>(renderer, current)) {
            if (auto* api = get<void*>(context, direct3d)) {
                alignas(4) Byte identifier[0x42c]{};
                if (com<HRESULT>(api, 0x14, adapterOrdinal, 2u, identifier) >= 0) {
                    vendorId = get<Word>(identifier, 0x408);
                    deviceId = get<Word>(identifier, 0x40c);
                }
            }
        }
    }
    if (const std::uint64_t dxgiVram = query_dxgi_dedicated_vram_bytes(vendorId, deviceId, adapterOrdinal); dxgiVram > 0) {
        return dxgiVram;
    }
    if (auto* target = active_device()) {
        const Word reported = com<Word>(target, 0x10);
        return resolve_d3d9_reported_vram_bytes(reported);
    }
    return kWrapFallbackVramBytes;
}

// Compute a real positive 32-bit TextureSetSize byte budget from 64-bit VRAM and active mode overhead.
Word query_dxg_available_texture_budget(volatile DeviceConfig* config = &dxg_device_config_100b6138) {
    const Word width = config ? profile_field<Word>(config, 4).value : 0u;
    const Word height = config ? profile_field<Word>(config, 8).value : 0u;
    const Word bpp = config ? profile_field<Word>(config, 0x0c).value : 0u;
    return compute_texture_set_size_bytes(query_dxg_vram_bytes(), width, height, bpp);
}

// 1001EA30..1001ECA8. The benchmark writes mode results, not the device defaults.
Word write_dxg_benchmark_profile(volatile DeviceConfig* config) {
    if (!::fileChDir(::fileGetHomeDir())) return 0;
    const ProfileAdapter adapterInfo;
    DxgAnalysisProfile profile;
    const Word rawTextureBudget = profile_field<Word>(config, 0x64).value;
    const Int textureSetSize = static_cast<Int>(
        rawTextureBudget >= kMinTextureBudgetBytes && rawTextureBudget <= kMaxTextureBudgetBytes
            ? rawTextureBudget
            : query_dxg_available_texture_budget(config));
    if (!profile.set("Vendor", adapterInfo.description) || !profile.set("Version", adapterInfo.version) ||
        !profile.set("Renderer", adapterInfo.driver) ||
        !profile.set("Width", profile_field<Int>(config, 4).value) ||
        !profile.set("Height", profile_field<Int>(config, 8).value) ||
        !profile.set("TestedFullScreen", Int{get<Byte>(dxg_active_renderer_100b5aa0, 0x52) != 0}) ||
        !profile.set("BitsPerPixel", profile_field<Int>(config, 0x0c).value) ||
        !profile.set("TextureSetSize", textureSetSize) ||
        !profile.set("AnisotropicLevel", profile_field<Int>(config, 0x2c).value)) return 0;
    char text[64];
    dxg_crt_sprintf_1008620b(text, "%.2f", static_cast<double>(profile_field<float>(config, 0x59).value));
    return profile.set("PolyRate", text) ? profile.save() : 0;
}

// 1001ECB0. A write failure does not change the initialization result.
Word set_dxg_profile_defaults() {
    auto* texture = &dxg_texture_config_100b5c14;
    auto* config = &dxg_device_config_100b6138;
    const auto mag = profile_field<Word>(texture, 0x1d).value;
    const auto min = profile_field<Word>(texture, 0x21).value;
    profile_field<Word>(config, 0x1c).value = mag;
    const auto mip = profile_field<Word>(texture, 0x25).value;
    profile_field<Word>(config, 0x20).value = min;
    profile_field<Word>(config, 0x24).value = mip;
    write_dxg_device_profile();
    return 1;
}

// 1001E2A0. Check the cached benchmark against the adapter and requested mode.
bool read_dxg_display_profile(void* requestedMode) {
    if (!::fileChDir(::fileGetHomeDir())) return false;
    const ProfileAdapter adapterInfo;
    DxgAnalysisProfile profile;
    char text[256];
    const auto matches = [&](const char* key, const char* expected) {
        profile.read_text(key, text);
        return std::strncmp(text, expected, 254) == 0;
    };
    if (!matches("Vendor", adapterInfo.description) || !matches("Version", adapterInfo.version)) return false;

    auto* config = &dxg_device_config_100b6138;
    if (!read_profile_integer(profile, "Width", 4)) return false;
    const auto width = method<Word>(requestedMode, 0);
    if (profile_field<Word>(config, 4).value != width || !read_profile_integer(profile, "Height", 8)) return false;
    const auto height = method<Word>(requestedMode, 4);
    if (profile_field<Word>(config, 8).value != height) return false;
    const auto fullscreen = profile.read_integer("TestedFullScreen", -1);
    if (fullscreen == -1 || static_cast<Byte>(fullscreen != 0) != get<Byte>(dxg_active_renderer_100b5aa0, 0x52) ||
        !read_profile_integer(profile, "BitsPerPixel", 0x0c)) return false;
    const auto depth = method<Word>(requestedMode, 8);
    if (profile_field<Word>(config, 0x0c).value != depth || !matches("Renderer", adapterInfo.driver)) return false;

    const auto textureSize = profile.read_integer("TextureSetSize", 0);
    if (textureSize == 0 || textureSize < -1) return false;
    profile_field<Word>(config, 0x64).value =
        textureSize == -1 ? query_dxg_available_texture_budget(config) : static_cast<Word>(textureSize);
    const auto anisotropy = profile.read_integer("AnisotropicLevel", -1);
    if (anisotropy == -1) return false;
    const auto maxAnisotropy = profile_field<Int>(&dxg_texture_config_100b5c14, 0x19).value;
    profile_field<Int>(config, 0x2c).value = (std::min)(anisotropy, maxAnisotropy);
    return read_profile_float(profile, "PolyRate", text, 0x59);
}

struct SavedTexturePriority {
    Word value;
    Byte mode;
};

SavedTexturePriority force_analysis_texture_priority() {
    const float priority = method<float>(dxg_active_renderer_100b5aa0, 0xf0);
    auto* renderer = dxg_active_renderer_100b5aa0;
    const Byte priorityMode = get<Byte>(renderer, 0x31) != 0;
    method<void>(renderer, 0xec, Word{0}, Byte{1});
    return {get<Word>(&priority), priorityMode};
}

void restore_analysis_texture_priority(SavedTexturePriority saved) {
    method<void>(dxg_active_renderer_100b5aa0, 0xec, saved.value, saved.mode);
}

void set_analysis_viewport(DxgRenderer* renderer, void* modeRecord) {
    using SetViewport = Int (__thiscall*)(DxgRenderer*, Word, Word, Word, Word);
    const auto setViewport = get<SetViewport>(get<const void*>(renderer), 0x0c);
    const auto height = method<Word>(modeRecord, 4);
    const auto width = method<Word>(modeRecord, 0);
    setViewport(renderer, 0, 0, width, height);
}

// 100073D0, 1000B6C0 and 1000E5B0.
void release_texture_ref(void* texture) {
    if (!texture) return;
    const auto refs = get<Word>(texture, 4) - 1;
    put(texture, 4, refs);
    if (static_cast<Int>(refs) <= 0) method<void*>(texture, 4, 1u);
}

void detach_texture(DxgRenderer* renderer, unsigned field) {
    if (auto* texture = get<void*>(renderer, field)) {
        release_texture_ref(texture);
        put(renderer, field, static_cast<void*>(nullptr));
    }
}

// 1000CB05. SetGammaRamp consumes all three 256-word channels synchronously.
void apply_gamma(DxgRenderer* renderer) {
    if (!method<Byte>(renderer, 0x15c)) return;
    std::uint16_t ramp[3][256];
    fill_dxg_gamma_channels_1000cb35(get<float>(renderer, 0x969c), bytes(renderer, 0x96a0), ramp);
    auto* context = active_context();
    com<void>(context ? context_device(context) : nullptr, 0x48, 0u, &ramp);
}

// 1000D9D0 / 10097010. The next DWORD is padding, not a method.
void* __fastcall delete_texture_record(void* record, void*, Word flags) {
    destroy_dxg_texture_record_10017870(record);
    if ((flags & 1) && record) ::_memFree(record);
    return record;
}

void* allocate(Word size) {
    void* result;
    return ::_memAlloc(&result, size) != 0 ? result : nullptr;
}

void initialize_texture_record(void* record) {
    put(record, 4, Word{1});
    for (unsigned offset = 8; offset <= 0x18; offset += 4) put(record, offset, Word{0});
    put(record, 0x24, Word{0x00010001});
    put(record, 0x28, Word{0});
    put(record, 0x30, Word{0});
    put(record, 0x34, Byte{0});
    put(record, 0x35, Word{0});
    put(record, 0x3d, Word{0});
    put(record, 0x41, Byte{0});
    put(record, 0, &dxg_texture_record_table_10097010);
}

// 10018650: register one initialized bitmap through the bound renderer.
bool upload_bitmap(void* record, const char* name, void* bitmap, bool special) {
    const auto size = std::strlen(name) + 1;
    auto* copy = allocate(static_cast<Word>(size));
    put(record, 8, copy);
    if (!copy) return false;
    std::memcpy(copy, name, size);
    put(record, 0x28, Word{1});
    put(record, 0x1c, get<Word>(bitmap, 4));
    put(record, 0x24, special ? Word{0} : Word{0x00010001});
    put(record, 0x20, get<Word>(bitmap, 8));
    put(record, 0x35, Word{0});
    put(record, 0x34, Byte{0});
    auto* list = allocate(4);
    put(record, 0x30, list);
    if (!list) return false;
    put(list, 0, bitmap);
    const auto result = method<Int>(dxg_bound_renderer_100b5aac, 0xf4, bytes(record, 0x18), record, 1u);
    auto* currentList = get<void*>(record, 0x30);
    put(record, 0x28, Word{0});
    put(currentList, 0, static_cast<void*>(nullptr));
    finish_dxg_texture_upload_10017970(record);
    return result == 1;
}

void release_texture_record(void* record) {
    const auto refs = get<Word>(record, 4) - 1;
    put(record, 4, refs);
    if (static_cast<Int>(refs) <= 0) method<void*>(record, 0, 1u);
}

// 100209F0..10020BA3. Unlike the texture tree warmup wrapper, this takes the
// benchmark's configuration and does not draw any cached texture records.
void prepare_dxg_benchmark_frame(volatile DeviceConfig* config) {
    reset_dxg_renderer_states_10009a30(dxg_active_renderer_100b5aa0);
    set_dxg_cull_mode_1000c278(dxg_active_renderer_100b5aa0, nullptr, 1);
    constexpr Word states[][2]{
        {7, 0}, {0x17, 8}, {0xe, 0}, {0x2f, 0}, {0x18, 1}, {0x19, 7}, {0x1d, 0},
        {0x1a, 1}, {0x1c, 0}, {0x28, 0}, {8, 3}, {9, 2}, {0xf, 0}, {0x1b, 0}
    };
    for (const auto& state : states)
        method<Int>(dxg_scene_render_state_100aaf3c, 8, state[0], state[1]);
    constexpr Word stageDefaults[]{2, 2, 0, 2, 2, 0};
    for (Word i = 0; i != 6; ++i)
        method<Int>(dxg_scene_render_state_100aaf3c, 0x0c, 0u, i + 1, stageDefaults[i]);
    for (Word i = 0; i != 4; ++i)
        method<Int>(dxg_scene_render_state_100aaf3c, 0x0c, 0u, i + 0x10,
                    profile_field<Word>(config, 0x1c + i * 4).value);
    method<Int>(dxg_scene_render_state_100aaf3c, 8, 0x89u, 0u);
}

alignas(4) Byte benchmarkAdapterId[0x42c]; // 100B5D08
char benchmarkDriverVersion[0x108]; // 100B6238
bool benchmarkAdapterKnown; // 100B6911
Word benchmarkSpinner; // 100B6934

void query_dxg_benchmark_adapter() {
    benchmarkDriverVersion[0] = '0';
    benchmarkDriverVersion[1] = '\0';
    auto* renderer = dxg_active_renderer_100b5aa0;
    auto* context = get<DxgRenderContext*>(renderer, current);
    auto* api = context ? get<void*>(context, direct3d) : nullptr;
    if (!api || benchmarkAdapterKnown ||
        com<HRESULT>(api, 0x14, get<Word>(renderer, 0x4d), 2u, benchmarkAdapterId) < 0) return;
    const auto high = get<Word>(benchmarkAdapterId, 0x404);
    const auto low = get<Word>(benchmarkAdapterId, 0x400);
    benchmarkAdapterKnown = true;
    dxg_startup_name_100b6234 = reinterpret_cast<const char*>(benchmarkAdapterId);
    dxg_startup_name_100b6340 = reinterpret_cast<const char*>(benchmarkAdapterId + 0x200);
    dxg_crt_sprintf_1008620b(benchmarkDriverVersion, "Product %d, Version %d.%d, Build %d",
                            static_cast<Int>(high >> 16), static_cast<Int>(high & 0xffff),
                            static_cast<Int>(low >> 16), static_cast<Int>(low & 0xffff));
}

// 10020740..100209E9. Present the progress frame before restoring draw state.
void draw_dxg_benchmark_progress(volatile DeviceConfig* config, const char* phase) {
    reset_dxg_renderer_states_10009a30(dxg_active_renderer_100b5aa0);
    constexpr Byte black[]{0, 0, 0, 0xff};
    clear_presented_frame(dxg_active_renderer_100b5aa0, black);
    benchmarkSpinner = (benchmarkSpinner + 1) & 3;

    char text[512];
    const auto line = [&](Int y, Word color) {
        method<void>(dxg_active_renderer_100b5aa0, 0x8c, 30, y,
                     reinterpret_cast<const Byte*>(text), color, 0u);
    };
    constexpr Word heading = 0xff9bffffu, detail = 0xff9b9bffu;
    dxg_crt_sprintf_1008620b(text, "Measuring your display adapter's DirectX Graphics capabilities.");
    line(80, heading);
    dxg_crt_sprintf_1008620b(text, "This may take a few minutes, please wait...");
    line(94, heading);
    dxg_crt_sprintf_1008620b(text, "(%c) Currently %s.", "|\\-/"[benchmarkSpinner], phase);
    line(130, heading);
    const Word kib = profile_field<Word>(config, 0x64).value >> 10;
    if (kib > 0x7d00)
        dxg_crt_sprintf_1008620b(text, "Detected %dMB of fast texture memory available.", static_cast<Int>(kib >> 10));
    else
        dxg_crt_sprintf_1008620b(text, "Detected %dKB of fast texture memory available.", static_cast<Int>(kib));
    line(144, heading);
    dxg_crt_sprintf_1008620b(text, "Driver Name: %s", dxg_startup_name_100b6340);
    line(194, detail);
    dxg_crt_sprintf_1008620b(text, "Driver Description: %s", dxg_startup_name_100b6234);
    line(208, detail);
    dxg_crt_sprintf_1008620b(text, "Driver Version: %s", benchmarkDriverVersion);
    line(222, detail);
    method<void>(dxg_active_renderer_100b5aa0, 0x48, Byte{0}, black);
    prepare_dxg_benchmark_frame(config);
}

// 10018740..1001883A. The upload borrows every bitmap and owns only its list.
bool upload_dxg_benchmark_mips(void* record, const char* name, Int levels, void* const* mipmaps) {
    const auto nameSize = std::strlen(name) + 1;
    auto* const nameCopy = allocate(static_cast<Word>(nameSize));
    put(record, 8, nameCopy);
    if (!nameCopy) return false;
    std::memcpy(nameCopy, name, nameSize);
    put(record, 0x28, levels);
    put(record, 0x35, 0u);
    put(record, 0x1c, get<Word>(mipmaps[0], 4));
    put(record, 0x20, get<Word>(mipmaps[0], 8));
    put(record, 0x24, 0x00010001u);
    put(record, 0x34, Byte{0});
    const auto listSize = static_cast<Word>(levels) * sizeof(void*);
    auto* const list = allocate(static_cast<Word>(listSize));
    put(record, 0x30, list);
    if (!list) return false;
    std::memcpy(list, mipmaps, listSize);
    const auto status = method<Int>(dxg_bound_renderer_100b5aac, 0xf4, bytes(record, 0x18), record, 1u);
    std::memset(get<void*>(record, 0x30), 0, listSize);
    put(record, 0x28, 0u);
    finish_dxg_texture_upload_10017970(record);
    return status == 1;
}

struct BenchmarkMipCache {
    Int width, height;
    Byte* pixels;
    Int levels;
    void** mipmaps;
    Int allocatedLevels;
};
BenchmarkMipCache benchmarkMips; // 100B691C..100B6934
Word benchmarkTextureSerial; // 100B6918
Word benchmarkTextureRefresh; // 100B6914

// 10020450..10020738. All mip descriptors borrow the same cached pixel block.
Word create_dxg_benchmark_texture(Int width, Int height, void** output) {
    auto& cache = benchmarkMips;
    const bool clear = width == 0 && height == 0;
    if (clear || width != cache.width || height != cache.height) {
        cache.width = cache.height = 0;
        if (cache.pixels) {
            ::_memFree(cache.pixels);
            cache.pixels = nullptr;
        }
        if (cache.mipmaps) {
            for (Int i = 0; i < cache.allocatedLevels; ++i) {
                put(cache.mipmaps[i], 0x10, static_cast<void*>(nullptr));
                free_dxg_bitmap_10001f90(cache.mipmaps[i]);
            }
            ::_memFree(cache.mipmaps);
            cache.mipmaps = nullptr;
        }
        if (clear) return 0;
    }

    *output = nullptr;
    char name[256];
    dxg_crt_sprintf_1008620b(name, "testTex%d.mip", static_cast<Int>(benchmarkTextureSerial++));
    cache.width = width;
    cache.height = height;
    if (!cache.pixels) {
        const auto imageSize = static_cast<Word>(width) * static_cast<Word>(height) * 4;
        cache.pixels = static_cast<Byte*>(allocate(imageSize));
        if (!cache.pixels) return 0;
        for (Int i = 0; i < static_cast<Int>(imageSize); ++i) cache.pixels[i] = static_cast<Byte>(i);
        cache.levels = 1;
        for (Int edge = (std::min)(width, height); edge > 1; edge >>= 1) ++cache.levels;
    }
    auto* const record = allocate(0x42);
    if (!record) return 0;
    initialize_texture_record(record);
    if (!cache.mipmaps) {
        cache.mipmaps = static_cast<void**>(allocate(static_cast<Word>(cache.levels) * 4));
        cache.allocatedLevels = 0;
        if (cache.mipmaps) {
            for (Int i = 0; i < cache.levels; ++i) {
                auto* bitmap = allocate(0x18);
                cache.mipmaps[i] = bitmap;
                if (!bitmap) break;
                put(bitmap, 0, 7u);
                put(bitmap, 4, width);
                put(bitmap, 8, height);
                put(bitmap, 0x0c, static_cast<Word>(width) * 4);
                put(bitmap, 0x10, cache.pixels);
                ++cache.allocatedLevels;
                width >>= 1;
                height >>= 1;
            }
        }
    }
    Word size = 0;
    if (cache.mipmaps && cache.allocatedLevels == cache.levels &&
        upload_dxg_benchmark_mips(record, name, cache.levels, cache.mipmaps)) {
        auto* texture = get<Byte*>(record, 0x18);
        auto* base = texture ? texture - 0x34 : nullptr;
        *output = base;
        method<void>(bytes(base, 8), 0);
        size = get<Word>(*output, 0x84);
    }
    release_texture_record(record);
    return size;
}

struct BenchmarkTextureBank {
    void** textures;
    Int capacity;
    Word allocated = 0;
    Int count = 0;
};

// 10020390..10020439. A lower target keeps the previously allocated textures.
Word grow_dxg_benchmark_bank(volatile DeviceConfig* config, BenchmarkTextureBank& bank, Word target) {
    draw_dxg_benchmark_progress(config, "creating textures");
    Word size = 1;
    while (bank.allocated < target) {
        if (bank.count >= bank.capacity) return 0;
        size = create_dxg_benchmark_texture(256, 256, bank.textures + bank.count);
        if (!bank.textures[bank.count] || size == 0) return 0;
        ++bank.count;
        bank.allocated += size;
        if (static_cast<Int>(benchmarkTextureRefresh++) > 8) {
            draw_dxg_benchmark_progress(config, "creating textures");
            benchmarkTextureRefresh = 0;
        }
    }
    return size;
}

void release_dxg_benchmark_bank(BenchmarkTextureBank& bank) {
    for (Int i = 0; i < bank.count; ++i) {
        if (auto* texture = bank.textures[i]) method<void>(bytes(texture, 8), 4);
        bank.textures[i] = nullptr;
    }
}

// 1001ECE0..1001ECFE. Recheck narrower intervals with more samples.
Word dxg_benchmark_attempts(Word span) {
    if (span < 0x96000) return 4;
    return span < 0x226000 ? 3u : 2u;
}

void seed_dxg_benchmark_quad() {
    auto& quad = dxg_warmup_quad_100b61b0;
    quad[2] = 0x3f000000;
    quad[3] = 0x3f800000;
    quad[4] = 0xffffffff;
    quad[5] = 0;
    for (unsigned offset = 8; offset < 32; offset += 8)
        for (unsigned i = 0; i < 8; ++i) quad[offset + i] = quad[i];
}

void shape_dxg_benchmark_quad(Word extent, Word low, Word high) {
    auto& quad = dxg_warmup_quad_100b61b0;
    quad[0] = 0;       quad[1] = 0;       quad[6] = low;   quad[7] = low;
    quad[8] = extent;  quad[9] = 0;       quad[14] = high; quad[15] = low;
    quad[16] = extent; quad[17] = extent; quad[22] = high; quad[23] = high;
    quad[24] = 0;      quad[25] = extent; quad[30] = low;  quad[31] = high;
}

void draw_dxg_benchmark_quad() {
    com<HRESULT>(active_device(), 0x120, 6u, 2u, dxg_warmup_quad_100b61b0, 32u);
}

// 1001FE10..100201CC. Ignore the warmup pass and keep the fastest measured pass.
Word time_dxg_benchmark_draw(volatile DeviceConfig* config, Int textureCount, void* const* textures,
                            Word iterations, Word threshold, Word attempts) {
    draw_dxg_benchmark_progress(config, "using textures");
    Word best = 0xffffffff;
    const Word passes = attempts + 1;
    for (Word pass = 0; pass != passes; ++pass) {
        const auto start = static_cast<Word>(__rdtsc() >> 6);
        Int index = 0;
        for (Word remaining = iterations; remaining; --remaining) {
            if (++index >= textureCount) index = 0;
            dxg_scene_apply_record_1003bd90(textures[index], nullptr, 0, 0);
            auto* renderer = dxg_active_renderer_100b5aa0;
            if (get<Word>(renderer, 0x35) != 0x1c4) {
                com<HRESULT>(context_device(get<DxgRenderContext*>(renderer, current)), 0x130, 0x1c4u);
                put(renderer, 0x35, 0x1c4u);
            }

            shape_dxg_benchmark_quad(0x40800000, 0, 0x3f800000);
            for (unsigned i = 0; i != 98; ++i) draw_dxg_benchmark_quad();
            shape_dxg_benchmark_quad(0x42800000, 0, 0x3f800000);
            draw_dxg_benchmark_quad();
            shape_dxg_benchmark_quad(0x43800000, 0x3f000000, 0x3f0ccccd);
            draw_dxg_benchmark_quad();
            const auto elapsed = static_cast<Word>(__rdtsc() >> 6) - start;
            if (elapsed > threshold && pass != 0) break;
        }
        com<HRESULT>(active_device(), 0x8c);
        const auto elapsed = static_cast<Word>(__rdtsc() >> 6) - start;
        if (pass != 0 && elapsed < best) best = elapsed;
        com<HRESULT>(active_device(), 0x88);
    }
    return best;
}

struct BenchmarkPoint {
    Word bytes = 0;
    Word time = 0;
    Int age = 0;
};

void publish_texture(DxgRenderer* renderer, unsigned field, void* record) {
    auto* inner = get<Byte*>(record, 0x18);
    auto* texture = inner ? inner - 0x34 : nullptr;
    const auto* table = get<const void*>(texture, 8);
    put(renderer, field, texture);
    get<void (__thiscall*)(void*)>(table)(texture + 8);
}

// 10009850 and 1000E450. On success the source bitmap is freed before publication.
Int create_fixed_texture(DxgRenderer* renderer, unsigned field) {
    const bool font = field == fontTexture;
    const auto side = font ? 128u : 1u;
    auto* bitmap = allocate(0x18);
    if (!bitmap) return 0;
    put(bitmap, 0, font ? 9u : 7u);
    put(bitmap, 4, side);
    put(bitmap, 8, side);
    put(bitmap, 0x0c, font ? 128u : 4u);
    auto* pixels = allocate(font ? 0x4000u : 4u);
    put(bitmap, 0x10, pixels);
    if (pixels) {
        if (font) std::memcpy(pixels, debugFontPixels, sizeof(debugFontPixels));
        else std::memset(pixels, 0xff, 4);
        if (auto* record = allocate(0x42)) {
            initialize_texture_record(record);
            if (upload_bitmap(record, font ? "_dbgfont.mip" : "_white.mip", bitmap, font)) {
                free_dxg_bitmap_10001f90(bitmap);
                publish_texture(renderer, field, record);
                release_texture_record(record);
                return 1;
            }
            release_texture_record(record);
        }
    }
    free_dxg_bitmap_10001f90(bitmap);
    return 0;
}

// 1000B4C3. The second allocation failing leaves the already allocated pixels alone.
void create_static_texture(DxgRenderer* renderer) {
    put(renderer, staticTexture, static_cast<void*>(nullptr));
    auto* pixels = static_cast<Byte*>(allocate(0x4000));
    if (!pixels) return;
    fill_dxg_noise_bitmap_1000b522(pixels);
    auto* bitmap = allocate(0x18);
    if (!bitmap) return;
    put(bitmap, 0, 8u);
    put(bitmap, 4, 128u);
    put(bitmap, 8, 128u);
    put(bitmap, 0x0c, 128u);
    put(bitmap, 0x10, pixels);
    if (auto* record = allocate(0x42)) {
        initialize_texture_record(record);
        if (upload_bitmap(record, "_static.mip", bitmap, true)) {
            free_dxg_bitmap_10001f90(bitmap);
            publish_texture(renderer, staticTexture, record);
            release_texture_record(record);
            return;
        }
        release_texture_record(record);
    }
    free_dxg_bitmap_10001f90(bitmap);
}

} // namespace

// 1003C4B0. Reopen the stored mip file and upload it into the retained resource.
std::uint32_t __fastcall refresh_dxg_texture_1003c4b0(void* texture) {
    auto* const record = allocate(0x42);
    if (!record) return 0;
    initialize_texture_record(record);

    ::filePushDir();
    if (::fileChDir(::fileGetHomeDir()) && ::fileChDir(get<const char*>(texture, 0x58))) {
        char path[256];
        auto* destination = path;
        auto* source = get<const char*>(texture, 0x54);
        char byte;
        do {
            byte = *source++;
            *destination++ = byte;
        } while (byte);
        if (auto* suffix = std::strrchr(path, '|')) *suffix = '\0';

        PapyFile* file;
        if (::libfileOpenRead(&file, path) == 1) {
            const auto position = get<Int>(texture, 0x5c);
            if (position > 0) ::fileSeekFromStart(file, position);
            if (load_dxg_texture_record_10018840(record, nullptr, get<const char*>(texture, 0x54),
                                                file, 1, 0, 1) == 1 &&
                dxg_upload_scene_texture_1003c0b0(texture, nullptr, record, 0) == 1) {
                release_texture_record(record);
                ::fileClose(file);
                if (!get<Byte>(dxg_active_renderer_100b5aa0, 0x31))
                    reduce_dxg_texture_budget_1003d4c0();
                ::filePopDir();
                return 1;
            }
            ::fileClose(file);
        }
    }
    ::filePopDir();
    release_texture_record(record);
    return 0;
}

// 10011700. The two words before the ID are not initialized.
Int __fastcall create_dxg_session_resource_10011700(DxgRenderer*, void*, void** result) {
    auto* resource = static_cast<SessionResource*>(allocate(sizeof(SessionResource)));
    if (resource) {
        constexpr float defaults[]{0, 0, 0, 1, 0, 0, 0, 1, 0};
        std::memcpy(resource->state, defaults, sizeof defaults);
        put(resource, 0x28, Word{0x010000ff});
        resource->references = 1;
        resource->methods = &session_resource_10097570;
        resource->reference = &session_reference_10097564;
    }
    *result = resource;
    if (!resource) return 0;
    const auto id = dxg_session_next_id_100b5be8;
    resource->id = id;
    dxg_session_next_id_100b5be8 = id + 1;
    return 1;
}

// 10001F90. The three fixed texture builders leave offset 0x14 uninitialized.
void __cdecl free_dxg_bitmap_10001f90(void* bitmap) {
    const auto chargedBytes = get<Word>(bitmap, 0x14);
    put(bitmap, 0x14, Word{0});
    dxg_bitmap_bytes_100b5864 -= chargedBytes;
    if (auto* pixels = get<void*>(bitmap, 0x10)) ::_memFree(pixels);
    put(bitmap, 0x10, static_cast<void*>(nullptr));
    ::_memFree(bitmap);
}

const DxgRendererDispatch<1> dxg_context_table_10096f84{{DXG_SLOT(set_context_window)}};
const DxgRendererDispatch<4> dxg_mode_table_10096f88{{DXG_SLOT(dxg_get_loading_class_name_100010c0),
    DXG_SLOT(dxg_get_loading_constructor_100010d0), DXG_SLOT(dxg_profile_key_name_10014b90),
    DXG_SLOT(dxg_profile_comment_10008d00)}};
const DxgRendererDispatch<1> dxg_texture_record_table_10097010{{DXG_SLOT(delete_texture_record)}};

#undef DXG_SLOT

Byte __fastcall reset_dxg_context_device_10009d30(DxgRenderer* renderer) {
    auto* context = *reinterpret_cast<DxgRenderContext* const volatile*>(bytes(renderer, current));
    if (!context) return 0;
    auto& resetting = *static_cast<volatile Byte*>(bytes(renderer, 0x30));
    if (resetting) return 0;
    resetting = 1;
    const bool succeeded = reset_context_bridge_100089c0(context) == 1;
    resetting = 0;
    return succeeded;
}

DxgRenderContext* __fastcall create_dxg_render_context_10009620(DxgRenderer* renderer, void*, HWND target,
                                                                Word kind, Byte flags, Byte interval) {
    void* storage = renderer;
    auto* context = ::_memAlloc(&storage, 0xca) != 0 ? static_cast<DxgRenderContext*>(storage) : nullptr;
    if (context) {
        // 10007B40 does not clear the entire allocation.
        put(context, 0x1a, target);
        put(context, 0x4a, kind);
        put(context, 0x18, Byte{0});
        put(context, 0x4e, Word{interval});
        put(context, 0x19, Byte{0});
        put(context, 0x2e, Word{0});
        put(context, 0x32, Word{0});
        put(context, 0x46, Word{0});
        put(context, 0x52, flags);
        put(context, 0x53, Byte{0});
        put(context, 0x56, Word{0x17});
        put(context, 0x5a, Word{0x50});
        for (unsigned offset = 0x66; offset <= 0x76; offset += 4) put(context, offset, Word{0});
        put(context, 0x62, &dxg_mode_table_10096f88);
        put(context, 0x8e, Word{0x20});
        put(context, 0, &dxg_context_table_10096f84);
    }
    if (!get<HWND>(renderer, 0x45)) put(renderer, 0x45, target);
    return context;
}

DxgRenderContext* __fastcall create_default_dxg_render_context_10009600(DxgRenderer* renderer, void*, HWND target) {
    return method<DxgRenderContext*>(renderer, 0, target, 3u, Byte{1}, Byte{0});
}

Int __fastcall get_dxg_display_adapter_1000bbb5(DxgRenderer* renderer, void*, void** result) {
    if (!get<void*>(renderer, adapter) && select_adapter(dxg_active_renderer_100b5aa0) != 1) return 0;
    auto* object = get<void*>(renderer, adapter);
    if (!object) return 0;
    method<void>(object, 0);
    *result = get<void*>(renderer, adapter);
    return get<void*>(renderer, adapter) != nullptr;
}

Int __fastcall create_dxg_basic_adapter_10014760(DxgRenderer*, void*, void** result) {
    auto* object = allocate(0x2010);
    if (object) {
        put(object, 0, &adapterBaseTable);
        put(object, 8, Word{1});
        put(object, 4, &adapterBaseSecondaryTable);
        put(object, 0x0c, Word{0});
        put(object, 0, &basicAdapterTable);
        put(object, 4, &basicAdapterSecondaryTable);
    }
    *result = nullptr;
    if (!object) return 0;
    auto* api = dxg_create_d3d9();
    if (!api) {
        method<void*>(bytes(object, 4), 8, 1u);
        return 0;
    }
    const auto adapters = static_cast<Int>(com<UINT>(api, 0x10));
    Int count = 0;
    alignas(4) Byte identifier[0x42c];
    for (; count < adapters; ++count) {
        if (com<HRESULT>(api, 0x14, static_cast<UINT>(count), 2u, static_cast<void*>(identifier)) < 0) break;
        std::strcpy(reinterpret_cast<char*>(bytes(object, 0x10 + count * 0x200)),
                    reinterpret_cast<const char*>(identifier + 0x200));
    }
    put(object, 0x0c, count);
    com<ULONG>(api, 8);
    *result = object;
    return 1;
}

DxgRenderContext* __fastcall transition_dxg_display_1000bb00(DxgRenderer* renderer, void*, void* modeRecord) {
    auto* context = get<DxgRenderContext*>(renderer, current);
    if (!context || change_context_mode(context, modeRecord) != 1) return nullptr;
    const auto height = method<Word>(modeRecord, 4);
    const auto width = method<Word>(modeRecord, 0);
    method<Int>(renderer, 0x0c, 0u, 0u, width, height);
    reset_dxg_renderer_states_10009a30(renderer);
    return get<DxgRenderContext*>(renderer, current);
}

// 1001ED40..1001FDEC. Search for the texture working set that preserves draw rate.
Word __fastcall benchmark_dxg_display_1001ed40(volatile DeviceConfig* config, void*, void* requestedMode) {
    profile_field<Int>(config, 4).value = method<Int>(requestedMode, 0);
    profile_field<Int>(config, 8).value = method<Int>(requestedMode, 4);
    const auto depth = method<Word>(requestedMode, 8);
    seed_dxg_benchmark_quad();
    profile_field<Word>(config, 0x0c).value = depth;
    RegFlushKey(HKEY_CLASSES_ROOT);
    RegFlushKey(HKEY_CURRENT_USER);
    RegFlushKey(HKEY_LOCAL_MACHINE);
    RegFlushKey(HKEY_USERS);

    auto& anisotropy = profile_field<Word>(config, 0x2c);
    anisotropy.value = profile_field<Word>(&dxg_texture_config_100b5c14, 0x19).value;
    if (anisotropy.value > 2 && profile_field<Int>(config, 4).value >= 1600) anisotropy.value = 2;
    if (anisotropy.value > 4 && profile_field<Int>(config, 4).value >= 1280) anisotropy.value = 4;
    if (anisotropy.value > 8 && profile_field<Int>(config, 4).value >= 1024) anisotropy.value = 8;
    if (anisotropy.value > 16 && profile_field<Int>(config, 4).value >= 800) anisotropy.value = 16;
    if (anisotropy.value > 32) anisotropy.value = 32;

    constexpr Word mib = 0x100000;
    Word available = 256 * mib;
    Word initialTarget = 8 * mib;
    void* sampleTextures[0x1000];
    void* reserveTextures[0x400];
    BenchmarkTextureBank samples{sampleTextures, 0x1000}, reserve{reserveTextures, 0x400};
    const auto grow = [&](Word target) { return grow_dxg_benchmark_bank(config, samples, target); };
    const auto abort = []() -> Word {
        // The early native exits reset renderer state but do not visit bank cleanup.
        reset_dxg_renderer_states_10009a30(dxg_active_renderer_100b5aa0);
        return 0;
    };
    prepare_dxg_benchmark_frame(config);
    if (!grow_dxg_benchmark_bank(config, reserve, 2 * mib)) return abort();
    {
        const std::uint64_t vramBytes = query_dxg_vram_bytes();
        constexpr std::uint64_t maxSafeBudget = 1024ull * mib;
        const std::uint64_t clamped = (std::min)((std::max)(vramBytes, 4ull * mib), maxSafeBudget);
        available = static_cast<Word>(clamped);
        initialTarget = static_cast<Word>((std::min)(clamped >> 1, 64ull * mib));
    }
    query_dxg_benchmark_adapter();
    const Word textureSize = grow(mib);
    if (!textureSize) return abort();

    const Word batches = available / textureSize + 1;
    const Word iterations = (std::max)(0x400u, batches + static_cast<Word>(static_cast<Int>(batches) >> 2));
    const auto measure = [&](Word target, Word attempts) {
        return time_dxg_benchmark_draw(config, static_cast<Int>(target / textureSize + 1),
                                      samples.textures, iterations, 0xffffffff, attempts);
    };
    auto& budget = profile_field<Word>(config, 0x64);
    budget.value = 0;
    draw_dxg_benchmark_progress(config, "measuring texture set size");
    prepare_dxg_benchmark_frame(config);
    Sleep(2000);

    BenchmarkPoint lower, selected, upper;
    float lowerSlope = 0, upperSlope = 0;
    Word baseline = 0, timeLimit = 0;
    for (;;) {
        ++lower.age;
        ++selected.age;
        ++upper.age;
        const auto isStale = [lowerSlope](const BenchmarkPoint& point) {
            return point.bytes && (point.age > 4 || (point.age > 2 && lowerSlope < -0.0002f));
        };
        const bool refreshLower = isStale(lower);
        const bool refreshSelected = isStale(selected);
        const bool refreshUpper = upper.bytes && upper.age > 4;
        const auto refresh = [&](BenchmarkPoint& point, Word span) {
            const auto time = point.bytes > available ? 2 * timeLimit
                                                       : measure(point.bytes, dxg_benchmark_attempts(span));
            if (!time) return false;
            point.time = time;
            point.age = 0;
            return true;
        };
        if (refreshLower && !refresh(lower, selected.bytes - lower.bytes)) break;
        if (refreshSelected && !refresh(selected, (std::min)(selected.bytes - lower.bytes,
                                                             upper.bytes - selected.bytes))) break;
        if (refreshUpper && !refresh(upper, upper.bytes - selected.bytes)) break;
        if (refreshLower || refreshSelected)
            lowerSlope = dxg_benchmark_slope(selected.time, lower.time, selected.bytes - lower.bytes, baseline);
        if (refreshSelected || refreshUpper)
            upperSlope = dxg_benchmark_slope(upper.time, selected.time, upper.bytes - selected.bytes, baseline);

        bool steppedDown = false;
        if (lower.bytes && selected.bytes && (selected.time > timeLimit || lowerSlope > dxg_benchmark_slope_limit)) {
            upper = selected;
            selected = lower;
            budget.value = selected.bytes;
            steppedDown = true;
        } else if (selected.bytes && upper.bytes && upper.time <= timeLimit && upperSlope <= dxg_benchmark_slope_limit) {
            lower = selected;
            selected = upper;
            lowerSlope = upperSlope;
            upper.bytes = upper.time = 0;
            upperSlope = 0;
            budget.value = selected.bytes;
        }

        const bool hasLower = lower.bytes && !steppedDown;
        if (!hasLower && !upper.bytes) {
            if (!grow(initialTarget)) break;
            measure(initialTarget, 3);
            if (!grow(mib)) break;
            baseline = measure(mib, 3);
            if (!baseline) return abort();
            float roundedBase;
            timeLimit = dxg_benchmark_time_limit(baseline, roundedBase);
            lower = {mib, baseline, 0};
            budget.value = mib;
            if (!grow(initialTarget)) break;
            const auto time = initialTarget > available ? 4 * timeLimit : measure(initialTarget, 3);
            if (!time) break;
            selected = {initialTarget, time, 0};
            budget.value = initialTarget;
            lowerSlope = dxg_initial_benchmark_slope(time, initialTarget - mib, roundedBase);
            if (time > timeLimit || lowerSlope > dxg_benchmark_slope_limit) {
                upper = selected;
                upperSlope = lowerSlope;
                selected = lower;
                lowerSlope = 0;
                budget.value = mib;
            }
            continue;
        }

        const auto clampStep = [&](Word step) {
            return (std::min)((std::min)((std::max)(step, selected.bytes >> 8), selected.bytes >> 2), 16 * mib);
        };
        const auto probe = [&](Word target, Word step) {
            if (samples.allocated < target && !grow(target)) return 0u;
            return target > available ? 4 * timeLimit : measure(target, dxg_benchmark_attempts(step));
        };
        if (!upper.bytes) {
            const auto step = clampStep(((selected.bytes - lower.bytes) * 16) / 10);
            const auto target = selected.bytes + step;
            const auto time = probe(target, step);
            if (!time) break;
            upper = {target, time, 0};
            upperSlope = dxg_benchmark_slope(time, selected.time, target - selected.bytes, baseline);
            if (time <= timeLimit && upperSlope <= dxg_benchmark_slope_limit) {
                lower = selected;
                selected = upper;
                lowerSlope = upperSlope;
                upper.bytes = upper.time = 0;
                upperSlope = 0;
                budget.value = target;
            }
            continue;
        }

        if (!hasLower) {
            auto step = upper.bytes - selected.bytes;
            if (step < selected.bytes) step *= 2;
            else if (step > (selected.bytes >> 1)) step >>= 1;
            step = (std::max)(clampStep(step), textureSize);
            const auto target = selected.bytes - step;
            const auto time = probe(target, step);
            if (!time) break;
            lower = {target, time, 0};
            lowerSlope = dxg_benchmark_slope(selected.time, time, selected.bytes - target, baseline);
            if (time > timeLimit || lowerSlope > dxg_benchmark_slope_limit) {
                upper = selected;
                selected = lower;
                upperSlope = lowerSlope;
                lower.bytes = lower.time = 0;
                lowerSlope = 0;
                budget.value = target;
            }
            continue;
        }

        const Word left = selected.bytes - lower.bytes, right = upper.bytes - selected.bytes;
        const bool descend = static_cast<Int>(left) > static_cast<Int>(right);
        auto step = (descend ? left : right) >> 1;
        if (step <= textureSize || step <= (selected.bytes >> 8)) {
            budget.value = selected.bytes;
            break;
        }
        step = (std::min)((std::min)(step, selected.bytes >> 2), 16 * mib);
        const auto target = descend ? selected.bytes - step : selected.bytes + step;
        const auto time = probe(target, step);
        if (!time) break;
        const BenchmarkPoint candidate{target, time, 0};
        if (target < selected.bytes) {
            const auto slopes = dxg_refine_benchmark_slopes(lower.time, time, selected.time,
                                                           target - lower.bytes, selected.bytes - target, baseline);
            if (selected.time <= timeLimit && !(slopes.after > dxg_benchmark_slope_limit)) {
                lower = candidate;
                lowerSlope = slopes.after;
            } else if (time <= timeLimit && slopes.beforeOrder != DxgSlopeOrder::AboveLimit) {
                upper = selected;
                selected = candidate;
                lowerSlope = slopes.before;
                upperSlope = slopes.after;
                budget.value = target;
            } else {
                selected = lower;
                upper = candidate;
                upperSlope = slopes.before;
                lower.bytes = lower.time = 0;
                lowerSlope = 0;
                budget.value = selected.bytes;
                continue;
            }
        } else {
            const auto slopes = dxg_refine_benchmark_slopes(selected.time, time, upper.time,
                                                           target - selected.bytes, upper.bytes - target, baseline);
            if (time > timeLimit || slopes.beforeOrder != DxgSlopeOrder::AtMostLimit) {
                upper = candidate;
                upperSlope = slopes.before;
            } else if (upper.time > timeLimit || !(slopes.after <= dxg_benchmark_slope_limit)) {
                lower = selected;
                selected = candidate;
                lowerSlope = slopes.before;
                upperSlope = slopes.after;
                budget.value = target;
            } else {
                lower = candidate;
                selected = upper;
                lowerSlope = slopes.after;
                upper.bytes = upper.time = 0;
                upperSlope = 0;
                budget.value = selected.bytes;
            }
        }
        if (lowerSlope < 0.0f && lowerSlope < -0.0003f) {
            budget.value = selected.bytes;
            break;
        }
    }

    draw_dxg_benchmark_progress(config, "measuring texture set size");
    if (!budget.value) budget.value = selected.bytes;
    auto* renderer = dxg_active_renderer_100b5aa0;
    if (get<Word>(get<DxgRenderContext*>(renderer, current), 0x8e) == 64) {
        budget.value = budget.value > 4 * mib ? budget.value - 4 * mib : 0u;
    }
    const auto reduced = budget.value > 0x80000u ? budget.value - 0x80000u : 0u;
    budget.value = reduced;
    if (reduced < 4 * mib) budget.value = 4 * mib;
    if (budget.value > 0x7f000000u) budget.value = 0x7f000000u;
    if (budget.value) profile_field<float>(config, 0x59).value = dxg_benchmark_rate(iterations, selected.time);
    else profile_field<float>(config, 0x59).value = 0;
    reset_dxg_renderer_states_10009a30(renderer);
    release_dxg_benchmark_bank(samples);
    release_dxg_benchmark_bank(reserve);
    create_dxg_benchmark_texture(0, 0, nullptr);
    if (!budget.value) return 0;
    budget.value = query_dxg_available_texture_budget(config);
    write_dxg_benchmark_profile(config);
    Sleep(1000);
    return 1;
}

// 1001D990. The fallback publishes capability defaults under forced texture priority.
Word __fastcall initialize_dxg_profile_1001d990(DxgRenderer*) {
    if (read_dxg_device_profile()) return 1;
    const auto saved = force_analysis_texture_priority();
    const auto result = set_dxg_profile_defaults();
    restore_analysis_texture_priority(saved);
    return result;
}

// 1001DA00. Work on the requested mode, then return to the caller's previous mode.
Word __fastcall analyze_dxg_display_1001da00(DxgRenderer* renderer, void*, void* previousMode,
                                             void* nextMode, Byte force) {
    if (!force && read_dxg_display_profile(nextMode) &&
        probe_dxg_context_texture_formats_10008680(get<DxgRenderContext*>(renderer, current),
                                                  nullptr, nextMode) != 0) return 1;

    const bool changeMode = previousMode != nextMode;
    if (changeMode) {
        auto& depth = profile_field<Word>(&dxg_device_config_100b6138, 0x0c);
        depth.value = method<Word>(nextMode, 8);
        if (!method<DxgRenderContext*>(renderer, 0x40, nextMode)) {
            depth.value = method<Word>(previousMode, 8);
            method<DxgRenderContext*>(renderer, 0x40, previousMode);
            set_analysis_viewport(renderer, previousMode);
            return 0;
        }
        set_analysis_viewport(renderer, nextMode);
    }

    const auto saved = force_analysis_texture_priority();
    const auto result = benchmark_dxg_display_1001ed40(&dxg_device_config_100b6138, nullptr, nextMode);
    restore_analysis_texture_priority(saved);
    if (changeMode) {
        if (!method<DxgRenderContext*>(renderer, 0x40, previousMode)) return 0;
        set_analysis_viewport(renderer, previousMode);
    }
    return result;
}

// 10009D50. Batch rotation still runs when an existing context's Present fails.
void __fastcall present_dxg_frame_10009d50(DxgRenderer* renderer, void*, Byte clear, const Byte* color) {
    update_dxg_frame_timing_10020bf0(dxg_frame_timing_100b6348);
    auto* context = get<DxgRenderContext*>(renderer, current);
    if (!context) return;
    auto* dev = context_device(context);
    if (!dev) return;

    if (auto hwnd = get<HWND>(context, window); hwnd && IsIconic(hwnd)) {
        if (get<Byte>(context, scene)) dxg_scene_suspend_device_10008c60(context);
        Sleep(10);
        return;
    }
    const auto coop = static_cast<Word>(com<HRESULT>(dev, 0x0c));
    if (coop == 0x88760868u) {
        if (get<Byte>(context, scene)) dxg_scene_suspend_device_10008c60(context);
        Sleep(10);
        return;
    }
    if (coop == 0x88760869u) {
        if (get<Byte>(context, scene)) dxg_scene_suspend_device_10008c60(context);
        if (!method<Byte>(renderer, 0x214)) {
            Sleep(10);
            return;
        }
        dxg_scene_resume_device_10008c10(context);
        return;
    }
    if (static_cast<HRESULT>(coop) < 0) return;

    const auto* config = reinterpret_cast<const volatile Byte*>(&dxg_device_config_100b6138);
    if (config[0x5d]) {
        char text[32];
        // 10003A10 builds the same opaque red BGRA value for both lines.
        constexpr Word red = 0xffff0000u;
        const Word fpsBits = dxg_frame_timing_100b6348[0];
        float fps;
        std::memcpy(&fps, &fpsBits, sizeof(fps));
        dxg_crt_sprintf_1008620b(text, "fps: %.1f", fps);
        method<void>(dxg_active_renderer_100b5aa0, 0x8c, 5, 5, reinterpret_cast<const Byte*>(text), red, 0u);
        dxg_crt_sprintf_1008620b(text, "lod: %.2f", get<float>(dxg_active_renderer_100b5aa0, 0x9694));
        method<void>(dxg_active_renderer_100b5aa0, 0x8c, 5, 15, reinterpret_cast<const Byte*>(text), red, 0u);
    }

    dxg_scene_suspend_device_10008c60(get<DxgRenderContext*>(renderer, current));
    if (present_context(get<DxgRenderContext*>(renderer, current))) {
        if (clear) clear_presented_frame(renderer, color);
        dxg_scene_resume_device_10008c10(get<DxgRenderContext*>(renderer, current));
    }
    rotate_dxg_batch_caches_10053730();
}

void __fastcall restore_dxg_gamma_1000cc6b(DxgRenderer* renderer) {
    if (method<Byte>(renderer, 0x15c)) com<void>(active_device(), 0x48, 0u, bytes(renderer, 0x96b4));
}

void __fastcall set_dxg_gamma_1000dbd0(DxgRenderer* renderer, void*, Word value) {
    put(renderer, 0x969c, value);
    apply_gamma(renderer);
}

void __fastcall set_dxg_brightness_1000dc00(DxgRenderer* renderer, void*, Word value) {
    put(renderer, 0x96a0, value);
    apply_gamma(renderer);
}

void __fastcall minimize_dxg_window_10009f30(DxgRenderer* renderer, void*, Byte restore) {
    if (!restore) {
        if (auto* context = get<DxgRenderContext*>(renderer, current)) {
            if (get<Byte>(context, scene))
                dxg_scene_suspend_device_10008c60(context);
            method<void>(renderer, 0x180);
            if (auto* dev = context_device(context))
                com<HRESULT>(dev, 0x14, 0u);
        } else {
            method<void>(renderer, 0x180);
        }
        return;
    }

    // Borderless fullscreen stays in D3D9 windowed mode so Alt-Tab needs no 1500ms mode-switch stall.
    for (Int attempt = 0; attempt < 9; ++attempt) {
        if (auto* context = get<DxgRenderContext*>(renderer, current)) {
            if (get<Byte>(context, scene)) break;
            auto* dev = context_device(context);
            if (!dev) break;
            auto hwnd = get<HWND>(context, window);
            if (!hwnd || !IsIconic(hwnd)) {
                const auto coop = com<HRESULT>(dev, 0x0c);
                if (coop >= 0 || (static_cast<Word>(coop) == 0x88760869u && method<Byte>(renderer, 0x214))) {
                    if (dxg_scene_resume_device_10008c10(get<DxgRenderContext*>(renderer, current)) == 1) {
                        method<void>(renderer, 0x108);
                        break;
                    }
                }
            }
        }
        Sleep(500);
    }
    auto* context = get<DxgRenderContext*>(renderer, current);
    auto* dev = context ? context_device(context) : nullptr;
    if (dev && com<HRESULT>(dev, 0x0c) < 0) {
        auto hwnd = get<HWND>(context, window);
        if (!hwnd || !IsIconic(hwnd)) {
            ::_FatalError("Unable to reset the D3D device after switching back, Error = DEVICE_LOST.  You must restart the game.");
        }
    }
}

// 10017870. Remove the name before releasing the renderer and bitmap list.
void __fastcall destroy_dxg_texture_record_10017870(void* record) {
    put(record, 0, &dxg_texture_record_table_10097010);
    if (const auto* name = get<const char*>(record, 8)) {
        erase_dxg_texture_name_10018f60(name);
        if (auto* storage = get<void*>(record, 8)) ::_memFree(storage);
    }
    if (auto* storage = get<void*>(record, 0x10)) ::_memFree(storage);
    if (auto* storage = get<void*>(record, 0x14)) ::_memFree(storage);
    if (auto* texture = get<void*>(record, 0x18)) method<void>(texture, 4);
    put(record, 0x18, static_cast<void*>(nullptr));
    finish_dxg_texture_upload_10017970(record);
}

// 10029470. The last reference owns the shaders and four buffer references.
void __cdecl reset_dxg_device_resources_10029470() {
    const auto refs = dxg_device_resource_refs_100b6ad4;
    if (refs <= 0) return;
    if (refs == 1) {
        delete_vertex_shader(active_device(), dxg_aux_vertex_shader_100b6aec);
        delete_main_shaders_10006590(active_device());
        auto* buffer = dxg_device_buffers_100b6ac4[0];
        for (unsigned i = 0; i < 4; ++i) {
            if (buffer) com<ULONG>(buffer, 8);
            auto* next = i < 3 ? dxg_device_buffers_100b6ac4[i + 1] : nullptr;
            dxg_device_buffers_100b6ac4[i] = nullptr;
            buffer = next;
        }
    }
    --dxg_device_resource_refs_100b6ad4;
}

// 10017970: free the owned bitmap list in reverse order.
void __fastcall finish_dxg_texture_upload_10017970(void* record) {
    auto remaining = get<Word>(record, 0x28) - 1;
    while (static_cast<Int>(remaining) >= 0) {
        if (auto* bitmap = get<void**>(record, 0x30)[remaining]) free_dxg_bitmap_10001f90(bitmap);
        --remaining;
    }
    auto* list = get<void*>(record, 0x30);
    put(record, 0x28, Word{0});
    if (list) ::_memFree(list);
    put(record, 0x30, static_cast<void*>(nullptr));
}

std::int32_t __fastcall set_dxg_renderer_context_100096a0(DxgRenderer* renderer, void*,
                                                         DxgRenderContext* next) {
    auto* prior = get<DxgRenderContext*>(renderer, current);
    if (!prior && !next) {
        put(renderer, 0x52, Byte{0});
        return 1;
    }
    if (!get<void*>(renderer, adapter)) {
        if (select_adapter(dxg_active_renderer_100b5aa0) != 1) return 0;
    } else if (prior && context_device(prior)) {
        method<void>(renderer, 0x180);
        if (auto* context = get<DxgRenderContext*>(renderer, current)) dxg_scene_suspend_device_10008c60(context);
        detach_texture(renderer, whiteTexture);
        detach_texture(renderer, staticTexture);
        detach_texture(renderer, fontTexture);
    }
    if (!next) {
        if (get<DxgRenderContext*>(renderer, current)) method<void>(renderer, 0x44);
        put(renderer, current, static_cast<DxgRenderContext*>(nullptr));
        return 1;
    }
    const Int result = ensure_device(next);
    if (result != 1) return result;
    put(renderer, current, next);
    configure_texture_caps();
    apply_gamma(renderer);
    if (!get<void*>(renderer, whiteTexture) && create_fixed_texture(renderer, whiteTexture) != 1) return 0;
    if (!get<void*>(renderer, staticTexture)) create_static_texture(renderer);
    if (!get<void*>(renderer, fontTexture)) create_fixed_texture(renderer, fontTexture);
    dxg_scene_resume_device_10008c10(get<DxgRenderContext*>(renderer, current));
    return result;
}

void __fastcall destroy_dxg_render_context_10007bb0(DxgRenderContext* context) {
    put(context, 0, &dxg_context_table_10096f84);
    release_device(context);
    release_direct3d(context);
    put(context, window, static_cast<HWND>(nullptr));
    put(context, mode, &dxg_mode_table_10096f88);
}

} // namespace nr::graphics
