#include "../platform/msvc_alias.h"
#include "dxg_d3d9_backend.h"
#include "dxg_renderer_dispatch.h"
#include "runtime/rts_startup.h"

#include <windows.h>
#include <cstring>

#pragma STDC FENV_ACCESS ON

NR_ASSERT_X87_80();

namespace nr::graphics {

extern const DxgRendererDispatch<4> dxg_mode_table_10096f88;

namespace {

using Int = std::int32_t;
using Word = std::uint32_t;

// The current SDK does not ship d3d8.h. These are the Win32 Direct3D 8
// buffer layouts and the IDirect3D8 slots that this path calls.
struct DeviceCaps8 {
    DWORD beforeDevCaps[7];
    DWORD devCaps;
    DWORD beforeTextureCaps[7];
    DWORD textureCaps;
    DWORD beforeTextureLimits[6];
    DWORD maxTextureWidth;
    DWORD maxTextureHeight;
    DWORD remaining[29];
};

#pragma pack(push, 4)
struct AdapterIdentifier8 {
    char driver[512];
    char description[512];
    LARGE_INTEGER driverVersion;
    DWORD vendorId;
    DWORD deviceId;
    DWORD subSysId;
    DWORD revision;
    GUID deviceIdentifier;
    DWORD whqlLevel;
};
#pragma pack(pop)

struct DisplayMode8 {
    UINT width;
    UINT height;
    UINT refreshRate;
    DWORD format;
};

struct Direct3D8;
using UnusedComSlot = void (STDMETHODCALLTYPE*)();
enum class DeviceType : DWORD { hardware = 1 };
struct Direct3D8Table {
    UnusedComSlot queryInterface;
    UnusedComSlot addRef;
    ULONG (STDMETHODCALLTYPE* release)(Direct3D8*);
    UnusedComSlot registerSoftwareDevice;
    UnusedComSlot getAdapterCount;
    HRESULT (STDMETHODCALLTYPE* getAdapterIdentifier)(Direct3D8*, UINT, DWORD, AdapterIdentifier8*);
    UINT (STDMETHODCALLTYPE* getAdapterModeCount)(Direct3D8*, UINT);
    HRESULT (STDMETHODCALLTYPE* enumAdapterModes)(Direct3D8*, UINT, UINT, DisplayMode8*);
    UnusedComSlot beforeGetDeviceCaps[5];
    HRESULT (STDMETHODCALLTYPE* getDeviceCaps)(Direct3D8*, UINT, DeviceType, DeviceCaps8*);
};
struct Direct3D8 { const Direct3D8Table* table; };

NR_ASSERT_LAYOUT_32((sizeof(DeviceCaps8) == 0xd4 && offsetof(DeviceCaps8, devCaps) == 0x1c), "");
NR_ASSERT_LAYOUT_32((offsetof(DeviceCaps8, textureCaps) == 0x3c), "");
NR_ASSERT_LAYOUT_32((offsetof(DeviceCaps8, maxTextureWidth) == 0x58 && offsetof(DeviceCaps8, maxTextureHeight) == 0x5c), "");
NR_ASSERT_LAYOUT_32((sizeof(AdapterIdentifier8) == 0x42c && offsetof(AdapterIdentifier8, description) == 0x200), "");
NR_ASSERT_LAYOUT_32((sizeof(DisplayMode8) == 0x10 && offsetof(DisplayMode8, format) == 0xc), "");
NR_ASSERT_LAYOUT_32((offsetof(Direct3D8Table, release) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(Direct3D8Table, getAdapterIdentifier) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(Direct3D8Table, getAdapterModeCount) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(Direct3D8Table, enumAdapterModes) == 0x1c), "");
NR_ASSERT_LAYOUT_32((offsetof(Direct3D8Table, getDeviceCaps) == 0x34), "");

constexpr DWORD drawPrimTLVertex = 0x400;
constexpr DWORD hardwareRasterization = 0x80000;
constexpr DWORD hardwareTransformAndLight = 0x10000;
constexpr DWORD perspectiveTextures = 1;
constexpr DWORD noWhqlLevel = 2;
constexpr Int adapterCapacity = 16;
constexpr Int modeCapacity = 128;

#pragma pack(push, 1)
struct ModeEntry {
    Word width;
    Word height;
    Word depth;
    Word format;
};

struct AdapterEntry {
    Int ordinal;
    DeviceType deviceType;
    DeviceCaps8 caps;
    std::uint8_t hasHardwareTransformAndLight;
    char name[128];
    Int modeCount;
    ModeEntry modes[modeCapacity];
};
#pragma pack(pop)

struct ModeRoot {
    const DxgRendererDispatch<4>* table;
    ModeEntry mode;
    Int adapterIndex;
};

struct AdapterModes {
    const DxgRendererDispatch<8>* primary;
    const DxgRendererDispatch<3>* secondary;
    Int refs;
    Int count;
    ModeRoot** modes;
};

NR_ASSERT_LAYOUT_32((sizeof(AdapterEntry) == 0x961 && offsetof(AdapterEntry, caps) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(AdapterEntry, hasHardwareTransformAndLight) == 0xdc && offsetof(AdapterEntry, name) == 0xdd), "");
NR_ASSERT_LAYOUT_32((offsetof(AdapterEntry, modeCount) == 0x15d && offsetof(AdapterEntry, modes) == 0x161), "");
NR_ASSERT_LAYOUT_32((sizeof(ModeEntry) == 0x10 && sizeof(ModeRoot) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(ModeRoot, mode) == 0x04 && offsetof(ModeRoot, adapterIndex) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(AdapterModes, count) == 0x0c && offsetof(AdapterModes, modes) == 0x10), "");

constexpr unsigned selectedAdapterOffset = 0x4d;
constexpr unsigned adapterRecordsOffset = 0x7c;
constexpr unsigned adapterCountOffset = 0x968c;
NR_ASSERT_LAYOUT_32((adapterRecordsOffset + adapterCapacity * sizeof(AdapterEntry) == adapterCountOffset), "");

std::uint8_t* renderer_bytes(DxgRenderer* renderer) {
    return reinterpret_cast<std::uint8_t*>(renderer);
}

Int renderer_int(DxgRenderer* renderer, unsigned offset) {
    Int value;
    std::memcpy(&value, renderer_bytes(renderer) + offset, sizeof(value));
    return value;
}

AdapterEntry& adapter_entry(DxgRenderer* renderer, Int index) {
    return *reinterpret_cast<AdapterEntry*>(renderer_bytes(renderer) + adapterRecordsOffset + index * sizeof(AdapterEntry));
}

template<class T>
T* allocate(unsigned long size) {
    void* storage;
    return ::_memAlloc(&storage, size) != 0 ? static_cast<T*>(storage) : nullptr;
}

// 10014660. The return is a full 32-bit success value, not a depth.
Int __cdecl read_mode_depth_10014660(const DisplayMode8* mode, Word* depth) {
    switch (mode->format) {
        case 20: *depth = 24; return 1; // R8G8B8
        case 21:                      // A8R8G8B8
        case 22: *depth = 32; return 1; // X8R8G8B8
        case 23:                      // R5G6B5
        case 24:                      // X1R5G5B5
        case 25: *depth = 16; return 1; // A1R5G5B5
        default: *depth = 0; return 0;
    }
}

bool passes_aspect_filter(Word width, Int height) {
    const auto ratio = static_cast<long double>(width) / height;
    // Both range checks in the original require a larger lower bound than
    // upper bound. The final comparison accepts only ratios above 1.24f.
    return ratio > 1.24f;
}

void insert_mode(AdapterEntry& adapter, const ModeEntry& mode) {
    const Int count = adapter.modeCount;
    auto* const modes = adapter.modes;
    for (Int i = 0; i < count; ++i) {
        const auto& existing = modes[i];
        if (existing.depth == mode.depth && existing.width == mode.width && existing.height == mode.height) return;
    }
    if (count >= modeCapacity) return;

    Int i = 0;
    for (; i < count; ++i) {
        const auto& existing = modes[i];
        if (mode.depth != existing.depth) {
            if (mode.depth > existing.depth) continue;
        } else if (mode.width != existing.width) {
            if (static_cast<Int>(mode.width) > static_cast<Int>(existing.width)) continue;
        } else {
            if (static_cast<Int>(mode.height) > static_cast<Int>(existing.height)) continue;
            if (mode.height == existing.height) return;
        }
        break;
    }
    if (i < count) std::memmove(modes + i + 1, modes + i, (count - i) * sizeof(ModeEntry));
    modes[i] = mode;
    adapter.modeCount = count + 1;
}

} // namespace

// 10014870. The retrieved API pointer is borrowed. The renderer argument is
// unused: the native routine appends to the current renderer instead.
void __fastcall enumerate_dxg_adapter_10014870(DxgRenderer*, void*, void* direct3d, Int ordinal) {
    auto* api = static_cast<Direct3D8*>(direct3d);
    const auto index = static_cast<UINT>(ordinal);
    DeviceCaps8 caps;
    if (FAILED(api->table->getDeviceCaps(api, index, DeviceType::hardware, &caps))) return;
    if (!(caps.devCaps & drawPrimTLVertex) || !(caps.devCaps & hardwareRasterization) ||
        !(caps.textureCaps & perspectiveTextures)) return;
    if ((caps.maxTextureWidth && caps.maxTextureWidth < 256) ||
        (caps.maxTextureHeight && caps.maxTextureHeight < 256)) return;

    AdapterIdentifier8 identifier;
    if (FAILED(api->table->getAdapterIdentifier(api, index, noWhqlLevel, &identifier))) return;
    auto* renderer = dxg_active_renderer_100b5aa0;
    const Int count = renderer_int(renderer, adapterCountOffset);
    if (count >= adapterCapacity) return;

    auto& entry = adapter_entry(renderer, count);
    entry.ordinal = ordinal;
    entry.deviceType = DeviceType::hardware;
    std::memcpy(&entry.caps, &caps, sizeof(caps));
    entry.hasHardwareTransformAndLight = (caps.devCaps & hardwareTransformAndLight) != 0;

    // The original stages 118 bytes of Description, terminates the staging
    // buffer, then copies and zero-pads the 128-byte destination.
    unsigned length = 0;
    while (length < 118 && identifier.description[length]) ++length;
    std::memcpy(entry.name, identifier.description, length);
    std::memset(entry.name + length, 0, sizeof(entry.name) - length);
    const Int nextCount = count + 1;
    std::memcpy(renderer_bytes(dxg_active_renderer_100b5aa0) + adapterCountOffset, &nextCount, sizeof(nextCount));
}

// 10014340. Mode enumeration uses the selected record index as the D3D
// ordinal, even when rejected adapters make it differ from entry.ordinal.
Int __fastcall initialize_dxg_adapter_10014340(void* object) {
    auto* adapter = static_cast<AdapterModes*>(object);
    auto* renderer = dxg_active_renderer_100b5aa0;
    const Int selected = renderer_int(renderer, selectedAdapterOffset);
    auto& entry = adapter_entry(renderer, selected);
    const auto ordinal = static_cast<UINT>(selected);
    auto* api = static_cast<Direct3D8*>(dxg_create_d3d9());
    if (!api) return 0;

    entry.modeCount = 0;
    adapter->count = 0;
    const auto count = static_cast<Int>(api->table->getAdapterModeCount(api, ordinal));
    for (Int i = 0; i < count; ++i) {
        DisplayMode8 mode;
        if (FAILED(api->table->enumAdapterModes(api, ordinal, static_cast<UINT>(i), &mode))) continue;
        Word depth;
        read_mode_depth_10014660(&mode, &depth);
        if (mode.width < 512 || mode.height < 384 || depth < 16 ||
            !passes_aspect_filter(mode.width, static_cast<Int>(mode.height))) continue;
        insert_mode(entry, {mode.width, mode.height, depth, mode.format});
    }
    api->table->release(api);

    const Int retained = entry.modeCount;
    if (retained <= 1) return 0;
    adapter->count = 0;
    adapter->modes = allocate<ModeRoot*>(retained * sizeof(ModeRoot*));
    if (!adapter->modes) return 0;

    for (Int i = 0; i < retained; ++i) {
        auto* mode = allocate<ModeRoot>(sizeof(ModeRoot));
        // The abstract table at 100975A4 never escapes construction.
        if (mode) mode->table = &dxg_mode_table_10096f88;
        adapter->modes[i] = mode;
        if (!mode) return 0; // The adapter destructor owns the published prefix and array.
        mode->mode = entry.modes[i];
        mode->adapterIndex = selected;
        ++adapter->count;
    }
    adapter->count = retained;
    return 1;
}

} // namespace nr::graphics
