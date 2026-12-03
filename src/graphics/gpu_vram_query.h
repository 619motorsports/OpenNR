#pragma once

#include <windows.h>
#include <dxgi1_4.h>
#include <cstdint>

namespace nr::graphics {

inline constexpr std::uint64_t kVramMiB = 0x100000ull;
inline constexpr std::uint64_t kMinTextureBudgetBytes = 4ull * kVramMiB;      // 4 MiB (> 4000 KiB for config.exe)
inline constexpr std::uint64_t kMaxTextureBudgetBytes = 0x7F000000ull;        // 2032 MiB: safely positive in signed 32-bit int32_t
inline constexpr std::uint64_t kWrapFallbackVramBytes = 4096ull * kVramMiB;   // 4096 MiB fallback on 32-bit VRAM wrap

// Query dedicated GPU VRAM in 64-bit via dynamically loaded dxgi.dll.
// Matches vendorId/deviceId when non-zero, falling back to adapter 0.
// Prefers IDXGIAdapter3::QueryVideoMemoryInfo (true 64-bit UINT64 even on 32-bit WoW64),
// falling back to DXGI_ADAPTER_DESC::DedicatedVideoMemory.
// Returns 0 if DXGI is unavailable or reports 0.
inline std::uint64_t query_dxgi_dedicated_vram_bytes(std::uint32_t vendorId, std::uint32_t deviceId) {
    HMODULE dxgi = ::LoadLibraryA("dxgi.dll");
    if (!dxgi) return 0;

    using CreateDXGIFactoryFn = HRESULT (WINAPI*)(REFIID, void**);
    auto* createFactory = reinterpret_cast<CreateDXGIFactoryFn>(
        ::GetProcAddress(dxgi, "CreateDXGIFactory"));
    if (!createFactory) {
        ::FreeLibrary(dxgi);
        return 0;
    }

    // IID_IDXGIFactory {7b7166ec-21c7-44ae-b21a-c9ae321ae369}
    static constexpr GUID kIID_IDXGIFactory = {
        0x7b7166ec, 0x21c7, 0x44ae, {0xb2, 0x1a, 0xc9, 0xae, 0x32, 0x1a, 0xe3, 0x69}};
    // IID_IDXGIAdapter3 {645967a4-1392-4310-a798-8053ce3e93fd}
    static constexpr GUID kIID_IDXGIAdapter3 = {
        0x645967a4, 0x1392, 0x4310, {0xa7, 0x98, 0x80, 0x53, 0xce, 0x3e, 0x93, 0xfd}};

    IDXGIFactory* factory = nullptr;
    if (FAILED(createFactory(kIID_IDXGIFactory, reinterpret_cast<void**>(&factory))) || !factory) {
        ::FreeLibrary(dxgi);
        return 0;
    }

    auto queryAdapterVram = [&](IDXGIAdapter* adapter, const DXGI_ADAPTER_DESC& desc) -> std::uint64_t {
        IDXGIAdapter3* adapter3 = nullptr;
        if (SUCCEEDED(adapter->QueryInterface(kIID_IDXGIAdapter3, reinterpret_cast<void**>(&adapter3))) && adapter3) {
            DXGI_QUERY_VIDEO_MEMORY_INFO memInfo{};
            const HRESULT hr = adapter3->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &memInfo);
            adapter3->Release();
            if (SUCCEEDED(hr) && memInfo.Budget > 0) {
                return memInfo.Budget;
            }
        }
        // In 32-bit processes, SIZE_T DedicatedVideoMemory can saturate near 4 GiB.
        const std::uint64_t dedicated = static_cast<std::uint64_t>(desc.DedicatedVideoMemory);
        if (dedicated >= 0xFF000000ull) return kWrapFallbackVramBytes;
        return dedicated;
    };

    std::uint64_t matchedVram = 0;
    std::uint64_t adapter0Vram = 0;
    const bool matchIds = (vendorId != 0 && deviceId != 0);

    for (UINT i = 0; ; ++i) {
        IDXGIAdapter* adapter = nullptr;
        if (factory->EnumAdapters(i, &adapter) == DXGI_ERROR_NOT_FOUND || !adapter) break;

        DXGI_ADAPTER_DESC desc{};
        if (SUCCEEDED(adapter->GetDesc(&desc))) {
            if (i == 0) {
                adapter0Vram = queryAdapterVram(adapter, desc);
            }
            if (matchIds && desc.VendorId == vendorId && desc.DeviceId == deviceId) {
                matchedVram = queryAdapterVram(adapter, desc);
                adapter->Release();
                break;
            }
        }
        adapter->Release();
        if (!matchIds) break;
    }

    factory->Release();
    ::FreeLibrary(dxgi);
    return matchedVram != 0 ? matchedVram : adapter0Vram;
}

// Resolve a 32-bit D3D9 GetAvailableTextureMem() result, falling back to 4096 MiB
// when the 32-bit byte counter wraps near 0 (< 4 MiB) or saturates (>= 0xFF000000).
inline std::uint64_t resolve_d3d9_reported_vram_bytes(std::uint32_t reported) {
    if (reported < kMinTextureBudgetBytes || reported >= 0xFF000000u) {
        return kWrapFallbackVramBytes;
    }
    return static_cast<std::uint64_t>(reported);
}

// Compute a real positive TextureSetSize in bytes from 64-bit VRAM, subtracting
// triple-buffered color + depth/stencil framebuffer overhead and driver headroom.
// Clamped to [4 MiB, 0x7F000000] (2032 MiB) so signed 32-bit ProgramProfile::SetOption/GetOption
// in rend_dxg.ini / rend_ogl.ini roundtrips identically without ever overflowing to negative.
inline std::uint32_t compute_texture_set_size_bytes(std::uint64_t vramBytes,
                                                    std::uint32_t width,
                                                    std::uint32_t height,
                                                    std::uint32_t bitsPerPixel) {
    const std::uint64_t w = width > 0 ? width : 1024ull;
    const std::uint64_t h = height > 0 ? height : 768ull;
    const std::uint64_t colorBpp = bitsPerPixel >= 24 ? 4ull : (bitsPerPixel >= 16 ? 2ull : 4ull);
    const std::uint64_t framebufferOverhead = w * h * (3ull * colorBpp + 4ull);
    const std::uint64_t totalOverhead = framebufferOverhead + 8ull * kVramMiB;

    std::uint64_t usable = vramBytes > totalOverhead ? (vramBytes - totalOverhead) : kMinTextureBudgetBytes;
    if (usable < kMinTextureBudgetBytes) usable = kMinTextureBudgetBytes;
    if (usable > kMaxTextureBudgetBytes) usable = kMaxTextureBudgetBytes;
    usable &= ~(kVramMiB - 1ull);
    if (usable < kMinTextureBudgetBytes) usable = kMinTextureBudgetBytes;
    return static_cast<std::uint32_t>(usable);
}

} // namespace nr::graphics
