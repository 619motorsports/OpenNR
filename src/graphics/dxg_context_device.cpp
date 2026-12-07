#include "../platform/msvc_alias.h"
#include "dxg_d3d9_backend.h"
#include "dxg_renderer_dispatch.h"

#include <windows.h>
#include <cstring>

namespace nr::graphics {

struct DeviceConfig;
extern volatile DeviceConfig dxg_device_config_100b6138;

// The stock image reserves a zero-filled byte. The creation path only reads it.
volatile std::uint8_t dxg_disable_lockable_backbuffer_100b58e8;

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

constexpr unsigned window = 0x1a;
constexpr unsigned client = 0x1e;
constexpr unsigned direct3d = 0x2e;
constexpr unsigned device = 0x32;
constexpr unsigned desktopMode = 0x36;
constexpr unsigned targetFormat = 0x56;
constexpr unsigned depthFormat = 0x5a;
constexpr unsigned currentMode = 0x62;
constexpr unsigned presentation = 0x92;
constexpr unsigned samples = presentation + 0x10;

// Direct3D 8 uses thirteen DWORDs. This is not the Direct3D 9 layout.
#pragma pack(push, 1)
struct PresentParameters {
    Word width, height, format, backBufferCount, multiSampleType, swapEffect;
    HWND deviceWindow;
    BOOL windowed, enableAutoDepthStencil;
    Word autoDepthStencilFormat, flags, refreshRate, presentationInterval;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(PresentParameters) == 0x34), "");
NR_ASSERT_LAYOUT_32((offsetof(PresentParameters, deviceWindow) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(PresentParameters, presentationInterval) == 0x30), "");

struct DisplayMode { Word width, height, refreshRate, format; };
NR_ASSERT_LAYOUT_32((sizeof(DisplayMode) == 0x10), "");

const Byte* bytes(const void* object) { return static_cast<const Byte*>(object); }
Byte* bytes(void* object) { return static_cast<Byte*>(object); }

template<class T>
T load(const void* object, unsigned offset = 0) {
    T value;
    std::memcpy(&value, bytes(object) + offset, sizeof(value));
    return value;
}

template<class T>
void store(void* object, unsigned offset, T value) {
    std::memcpy(bytes(object) + offset, &value, sizeof(value));
}

template<class T>
T* field(void* object, unsigned offset) { return reinterpret_cast<T*>(bytes(object) + offset); }

template<unsigned Slot>
Word mode_value(void* mode) {
    using Getter = Word (__thiscall*)(void*);
    return load<Getter>(load<const void*>(mode), Slot * sizeof(void*))(mode);
}

template<class Result, class... Args>
auto com_slot(void* object, unsigned offset) {
    using Method = Result (WINAPI*)(void*, Args...);
    return load<Method>(load<const void*>(object), offset);
}

template<class Result, class... Args>
Result com(void* object, unsigned offset, Args... args) {
    return com_slot<Result, Args...>(object, offset)(object, args...);
}

Word device_config(unsigned offset) {
    const auto* config = reinterpret_cast<const volatile Byte*>(&dxg_device_config_100b6138);
    return *reinterpret_cast<const volatile Word*>(config + offset);
}

void sync_device_config_mode(void* mode) {
    if (!mode) return;
    const Word width = mode_value<0>(mode);
    const Word height = mode_value<1>(mode);
    const Word depth = mode_value<2>(mode);
    auto* config = reinterpret_cast<volatile Byte*>(&dxg_device_config_100b6138);
    if (width != 0) store(const_cast<Byte*>(config), 4, width);
    if (height != 0) store(const_cast<Byte*>(config), 8, height);
    if (depth != 0) store(const_cast<Byte*>(config), 0x0c, depth);
}

const Byte* adapter_record(DxgRenderer* renderer, Word index) {
    return bytes(renderer) + 0x7c + index * 0x961u;
}

void save_mode(DxgRenderContext* context, const void* mode) {
    // Keep the context's own vtable. Copy only the five payload words.
    struct ModePayload { Word words[5]; };
    store(context, currentMode + 4, load<ModePayload>(mode, 4));
}

// 10007EB0: create the interface only if the context does not already own one.
bool create_direct3d(DxgRenderContext* context) {
    if (load<void*>(context, direct3d)) return false;
    auto* d3d = dxg_create_d3d9();
    store(context, direct3d, d3d);
    return d3d != nullptr;
}

void resize_window(DxgRenderContext* context, Word width, Word height) {
    SetWindowPos(load<HWND>(context, window), HWND_NOTOPMOST, 0, 0,
                 static_cast<int>(width), static_cast<int>(height), 2);
}

// 10008580 reads DWORD 2 from the format records at 100A33E0 (stride 0x34).
struct TextureFormat { Word bits, d3d; };
constexpr TextureFormat textureFormats[]{
    {16, 23}, {16, 24}, {16, 30}, {16, 25}, {16, 26}, {32, 20}, {32, 22}, {32, 21},
    {8, 50}, {16, 51}, {8, 28}, {4, 0x31545844}, {8, 0x33545844},
    {16, 60}, {16, 61}, {32, 62}, {32, 62}, {32, 62}, {32, 61},
};
constexpr Int basicFormats[]{0, 1, 3, 2, 4, 5, 6, 7, -1};
constexpr Int alphaFormats[]{4, 7, 3, -1};
constexpr Int fullAlphaFormats[]{3, 4, 7, -1};
constexpr Int colorFormats[]{0, 1, 2, 3, 4, 5, 6, 7, -1};
constexpr Int softAlphaFormats[]{4, 7, -1};

// 100085A0: the driver can report format support but reject actual allocation.
bool test_texture(DxgRenderContext* context, Word format) {
    void* texture = nullptr;
    if (com<HRESULT>(load<void*>(context, device), 0x50, 64u, 64u, 1u, 0u, format, 1u, &texture) < 0)
        return false;
    com<ULONG>(texture, 0x08);
    return true;
}

// 100085F0: preference order breaks ties except when only one candidate has the requested depth.
void choose_texture(DxgRenderContext* context, unsigned offset, const Int* order, Int candidate,
                    bool preferRequestedDepth) {
    Int rank = 0;
    while (order[rank] != -1 && order[rank] != candidate) ++rank;
    if (order[rank] == -1) return;
    const auto old = load<Int>(context, offset);
    if (old != -1) {
        const auto newBits = textureFormats[candidate].bits;
        const auto oldBits = textureFormats[old].bits;
        if (preferRequestedDepth && oldBits != newBits) {
            const auto requested = device_config(0x0c);
            if (newBits == requested) {
                store(context, offset, candidate);
                return;
            }
            if (oldBits == requested) return;
        }
        Int oldRank = 0;
        while (order[oldRank] != old) ++oldRank;
        if (rank >= oldRank) return;
    }
    store(context, offset, candidate);
}

} // namespace

// 10008230: test the five depth formats, in stock order, against the real device.
Int __fastcall attach_dxg_context_depth_10008230(DxgRenderContext* context) {
    const auto* record = adapter_record(dxg_active_renderer_100b5aa0,
                                        load<Word>(context, currentMode + 0x14));
    const auto adapter = load<Word>(record);
    const auto deviceType = load<Word>(record, 4);
    constexpr Word candidates[]{75, 79, 71, 77, 80};
    for (Word format : candidates) {
        store(context, depthFormat, format);
        if (com<HRESULT>(load<void*>(context, direct3d), 0x28, adapter, deviceType,
                         load<Word>(context, targetFormat), 2u, 1u, format) < 0) continue;
        auto* d3dDevice = load<void*>(context, device);
        auto createDepth = com_slot<HRESULT, Word, Word, Word, Word, void**>(d3dDevice, 0x68);
        void* depth = nullptr;
        const auto multisampling = load<Word>(context, samples);
        auto* mode = bytes(context) + currentMode;
        const auto height = mode_value<1>(mode);
        const auto width = mode_value<0>(mode);
        if (createDepth(d3dDevice, width, height, format, multisampling, &depth) < 0) continue;
        const auto result = com<HRESULT>(load<void*>(context, device), 0x7c,
                                         static_cast<void*>(nullptr), depth);
        com<ULONG>(depth, 0x08);
        if (result >= 0) return 1;
    }
    store(context, depthFormat, 0u);
    return 0;
}

// 10008680: check all formats and require all five texture roles to have a winner.
Int __fastcall probe_dxg_context_texture_formats_10008680(DxgRenderContext* context, void*, void* mode) {
    sync_device_config_mode(mode);
    const auto index = load<Word>(mode, 0x14);
    for (unsigned offset = 4; offset <= 0x14; offset += 4) store(context, offset, Int{-1});
    store(context, 0x18, Byte{0});
    store(context, 0x19, Byte{0});
    const auto* record = adapter_record(dxg_active_renderer_100b5aa0, index);
    const auto adapter = load<Word>(record);
    const auto deviceType = load<Word>(record, 4);
    for (Int i = 0; i < static_cast<Int>(sizeof(textureFormats) / sizeof(textureFormats[0])); ++i) {
        const auto format = textureFormats[i].d3d;
        if (com<HRESULT>(load<void*>(context, direct3d), 0x28, adapter, deviceType,
                         load<Word>(context, targetFormat), 0u, 3u, format) < 0) continue;
        if (!test_texture(context, format)) continue;
        choose_texture(context, 4, basicFormats, i, true);
        choose_texture(context, 8, alphaFormats, i, true);
        choose_texture(context, 0x0c, fullAlphaFormats, i, true);
        choose_texture(context, 0x10, colorFormats, i, false);
        choose_texture(context, 0x14, softAlphaFormats, i, false);
        if (i == 11) store(context, 0x18, Byte{1});
        if (i == 12) store(context, 0x19, Byte{1});
    }
    for (unsigned offset = 4; offset <= 0x14; offset += 4) {
        if (load<Int>(context, offset) == -1) return 0;
    }
    return 1;
}

namespace {

// 10007EE0: negotiate the display and create the device before probing textures.
bool create_device(DxgRenderContext* context, void* mode) {
    const auto index = load<Word>(mode, 0x14);
    auto* renderer = dxg_active_renderer_100b5aa0;
    const auto* record = adapter_record(renderer, index);
    const bool fullscreenDevice = load<Byte>(renderer, 0x51) != 0;
    const bool borderlessFullscreen = load<Byte>(renderer, 0x52) != 0;
    // Always use D3D9 windowed presentation: borderless fullscreen uses WS_POPUP over rcMonitor
    // with Windowed = TRUE so Alt-Tab never triggers an exclusive mode switch or D3DERR_DEVICELOST.
    const BOOL windowed = TRUE;
    if (!fullscreenDevice) store(context, 0x4a, 1u);

    const auto adapter = load<Word>(record);
    const auto deviceType = load<Word>(record, 4);
    com<HRESULT>(load<void*>(context, direct3d), 0x20, adapter, bytes(context) + desktopMode);

    store(context, targetFormat, 23u);
    store(context, depthFormat, 80u);
    const auto desktopFmt = load<Word>(context, desktopMode + 0x0c);
    if (fullscreenDevice) {
        const auto modeFmt = mode_value<3>(mode);
        if (com<HRESULT>(load<void*>(context, direct3d), 0x24, adapter, deviceType,
                         desktopFmt, modeFmt, windowed) >= 0) {
            store(context, targetFormat, modeFmt);
        } else {
            store(context, targetFormat, desktopFmt);
        }
    } else {
        store(context, targetFormat, desktopFmt);
        store(mode, 0x0c, desktopFmt == 20 ? 24u : desktopFmt == 22 ? 32u : 16u);
        store(mode, 4, load<Word>(context, desktopMode));
        store(mode, 8, load<Word>(context, desktopMode + 4));
        store(mode, 0x10, desktopFmt);
        store(mode, 0x14, index);
    }

    const auto format = load<Word>(context, targetFormat);
    if (com<HRESULT>(load<void*>(context, direct3d), 0x24, adapter, deviceType,
                     desktopFmt, format, windowed) < 0) return false;

    auto* params = field<PresentParameters>(context, presentation);
    *params = {};
    params->width = mode_value<0>(mode);
    params->height = mode_value<1>(mode);
    params->format = load<Word>(context, targetFormat);
    params->backBufferCount = load<Word>(context, 0x4a) - 1;
    params->multiSampleType = 0;
    params->swapEffect = fullscreenDevice ? 1u : 3u; // D3DSWAPEFFECT_DISCARD for borderless fullscreen
    params->deviceWindow = load<HWND>(context, window);
    params->windowed = windowed;
    if (fullscreenDevice) {
        params->enableAutoDepthStencil = FALSE;
        params->autoDepthStencilFormat = 0;
        params->flags = dxg_disable_lockable_backbuffer_100b58e8 == 0;
        params->refreshRate = 0;
        params->presentationInterval =
            borderlessFullscreen ? (device_config(0x18) == 0 ? 0x80000000u : 1u) : 0u;
    }

    const bool hardware = load<Byte>(record, 0xdc) != 0;
    const Word vertexProcessing = hardware ? 0x40u : 0x20u;
    store(context, 0x8e, vertexProcessing);
    const auto behavior = vertexProcessing | 4u | (hardware ? load<std::uint16_t>(record, 0x26) & 0x10u : 0u);
    const auto create = [&] {
        return com<HRESULT>(load<void*>(context, direct3d), 0x3c, adapter, deviceType,
                            load<HWND>(context, window), behavior, params,
                            bytes(context) + device);
    };
    // Both attempts use the same flags and output cells. The driver can update them.
    if (create() < 0 && create() < 0) return false;
    if (!load<void*>(context, device)) return false;

    DisplayMode ignored;
    com<HRESULT>(load<void*>(context, direct3d), 0x20, adapter, &ignored);
    store(context, 0x4e, 0u);
    store(context, 0x46, params->backBufferCount + 1);
    if (mode_value<2>(mode) == 16) {
        store(context, 0x5e, mode_value<3>(mode) == 23 ? 3u : 4u);
    } else if (mode_value<2>(mode) == 24) {
        store(context, 0x5e, 6u);
    } else if (mode_value<2>(mode) == 32) {
        store(context, 0x5e, 7u);
    }
    save_mode(context, mode);
    return !load<Byte>(context, 0x52) || attach_dxg_context_depth_10008230(context) == 1;
}

} // namespace

Int __fastcall create_dxg_context_device_10007d70(DxgRenderContext* context, void*, void* mode) {
    if (!load<void*>(context, direct3d) && !create_direct3d(context)) return 0;

    if (load<Byte>(dxg_active_renderer_100b5aa0, 0x52)) {
        dxg_configure_borderless_fullscreen_window(load<HWND>(context, window), nullptr);
        const auto width = mode_value<0>(mode);
        store(context, client + 8, width + load<Word>(context, client));
        const auto height = mode_value<1>(mode);
        store(context, client + 12, height + load<Word>(context, client + 4));
    } else {
        const auto height = mode_value<1>(mode);
        const auto width = mode_value<0>(mode);
        resize_window(context, width, height);
        RECT rect;
        GetClientRect(load<HWND>(context, window), &rect);
        const auto widthForCorrection = mode_value<0>(mode);
        const auto correctedWidth = widthForCorrection + static_cast<Word>(rect.left) - static_cast<Word>(rect.right);
        const auto heightForCorrection = mode_value<1>(mode);
        const auto correctedHeight = heightForCorrection + static_cast<Word>(rect.top) - static_cast<Word>(rect.bottom);
        const auto secondHeight = correctedHeight + mode_value<1>(mode);
        const auto secondWidth = correctedWidth + mode_value<0>(mode);
        resize_window(context, secondWidth, secondHeight);
        GetClientRect(load<HWND>(context, window), field<RECT>(context, client));
    }

    if (!create_device(context, mode)) return 0;
    save_mode(context, mode);
    return probe_dxg_context_texture_formats_10008680(context, nullptr, mode) == 1;
}

Word __cdecl dxg_d3d_texture_format_10008580(Word format) {
    return textureFormats[format].d3d;
}

// 10007A90. Unknown D3D8 formats account for two bits per pixel.
Word __cdecl dxg_d3d_format_bits_10007a90(Word format) {
    switch (format) {
    case 20: return 24;
    case 21: case 22: case 62: return 32;
    case 23: case 24: case 25: case 26: case 29: case 30:
    case 40: case 51: case 60: case 61: return 16;
    case 27: case 28: case 41: case 50: case 52: case 0x33545844: return 8;
    case 0x31545844: return 4;
    default: return 2;
    }
}

// 1003C740. The device supplies eight DWORDs; the byte count wraps at 32 bits.
Word __cdecl dxg_texture_level_bytes_1003c740(void* texture, Int level) {
    struct SurfaceDescription {
        Word format, type, usage, pool, size, samples, width, height;
    } description{};
    if (com<HRESULT>(texture, 0x38, level, &description) < 0) return 0;
    return (description.width * description.height * dxg_d3d_format_bits_10007a90(description.format)) >> 3;
}

} // namespace nr::graphics
