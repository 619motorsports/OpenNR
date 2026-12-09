#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "../platform/msvc_alias.h"

#include "dxg_dx12_backend.h"
#include "modern_gfx_options.h"
#include "smaa_luts.h"
#include "shaders/compiled_shaders.h"
#include "video_driver_info.h"

#include <d3d12.h>
#include <dxgi1_6.h>
#include <d3d9types.h>
#include <d3d9caps.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace nr::graphics {

namespace {

using Word = std::uint32_t;
using shaders::CompiledShaderBlob;
using shaders::ShaderId;
using shaders::get_compiled_shader;

constexpr HRESULT kD3DOk = S_OK;
constexpr HRESULT kD3DErrInvalidCall = MAKE_HRESULT(1, 0x876, 2156);
constexpr HRESULT kD3DErrNotAvailable = MAKE_HRESULT(1, 0x876, 2154);
constexpr HRESULT kD3DErrOutOfVideoMemory = MAKE_HRESULT(1, 0x876, 380);

constexpr DWORD kD3DClearTarget = 0x00000001u;
constexpr DWORD kD3DClearZBuffer = 0x00000002u;
constexpr DWORD kD3DClearStencil = 0x00000004u;

constexpr UINT kFrameCount = 3u;
constexpr UINT kMaxRtvDescriptors = 128u;
constexpr UINT kMaxDsvDescriptors = 64u;
constexpr UINT kMaxCpuSrvDescriptors = 16384u;
constexpr UINT kGpuSrvSliceDescriptors = 131072u;
constexpr UINT kMaxGpuSrvDescriptors = kGpuSrvSliceDescriptors * kFrameCount;
constexpr UINT kMaxCpuSamplerDescriptors = 512u;
constexpr UINT kMaxGpuSamplerDescriptors = 2048u; // D3D12 Tier 1 max: 512 persistent 4-sampler tables shared across frames
constexpr UINT kSrvTableHashSize = 4096u;
constexpr UINT kSampTableHashSize = 1024u;
constexpr UINT64 kUploadSliceBytes = 64ull * 1024ull * 1024ull; // 64 MB per frame in flight
constexpr UINT64 kUploadRingBytes = kUploadSliceBytes * kFrameCount;
constexpr UINT kDefaultAttrInputSlot = 15u;

// Lightweight exception-free dynamic array so rend_dx12.dll needs no MSVCP140.dll dependency.
template <class T>
class PodVec {
public:
    PodVec() = default;
    ~PodVec() { std::free(data_); }
    PodVec(const PodVec&) = delete;
    PodVec& operator=(const PodVec&) = delete;

    void clear() { size_ = 0; }
    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    T* data() { return data_; }
    const T* data() const { return data_; }
    T& operator[](std::size_t i) { return data_[i]; }
    const T& operator[](std::size_t i) const { return data_[i]; }
    T* begin() { return data_; }
    T* end() { return data_ + size_; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + size_; }

    void resize(std::size_t n) {
        if (n > cap_) {
            std::size_t nextCap = cap_ ? cap_ : 16;
            while (nextCap < n) nextCap *= 2;
            auto* next = static_cast<T*>(std::realloc(data_, nextCap * sizeof(T)));
            if (!next) return;
            data_ = next;
            cap_ = nextCap;
        }
        if (n > size_) {
            std::memset(data_ + size_, 0, (n - size_) * sizeof(T));
        }
        size_ = n;
    }

    void push_back(const T& v) {
        if (size_ == cap_) {
            const std::size_t nextCap = cap_ ? cap_ * 2 : 16;
            auto* next = static_cast<T*>(std::realloc(data_, nextCap * sizeof(T)));
            if (!next) return;
            data_ = next;
            cap_ = nextCap;
        }
        data_[size_++] = v;
    }

private:
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t cap_ = 0;
};

template <class T>
void safe_release(T*& ptr) {
    if (ptr) {
        ptr->Release();
        ptr = nullptr;
    }
}

constexpr UINT64 align_up_u64(UINT64 value, UINT64 alignment) {
    return (value + alignment - 1ull) & ~(alignment - 1ull);
}

constexpr UINT align_up_u32(UINT value, UINT alignment) {
    return (value + alignment - 1u) & ~(alignment - 1u);
}

std::uint64_t fnv1a_hash(const void* data, std::size_t bytes, std::uint64_t seed = 14695981039346656037ull) {
    const auto* p = static_cast<const std::uint8_t*>(data);
    std::uint64_t h = seed;
    for (std::size_t i = 0; i < bytes; ++i) {
        h ^= static_cast<std::uint64_t>(p[i]);
        h *= 1099511628211ull;
    }
    return h;
}

// D3D8 interface GUIDs that rend_dxg's D3DX8 helpers query via GetContainer/QueryInterface.
constexpr GUID kIID_IDirect3DTexture8 = {
    0xe4cdd575, 0x2866, 0x4f01, {0xb1, 0x2e, 0x7e, 0xec, 0xe1, 0xec, 0x93, 0x58}};
constexpr GUID kIID_IDirect3DSurface8 = {
    0xb96eebca, 0xb326, 0x4ea5, {0x88, 0x2f, 0x2f, 0xf5, 0xba, 0xe0, 0x21, 0xdd}};
constexpr GUID kIID_IDirect3DVertexBuffer8 = {
    0x8aeeeac7, 0x05f9, 0x44d4, {0xb5, 0x91, 0x00, 0x0b, 0x0d, 0xf1, 0xcb, 0x95}};
constexpr GUID kIID_IDirect3DIndexBuffer8 = {
    0x0e689c9a, 0x053d, 0x44a0, {0x9d, 0x92, 0xdb, 0x0e, 0x3d, 0x75, 0x0f, 0x86}};

#pragma pack(push, 4)
struct D3D8AdapterIdentifier {
    char Driver[512];
    char Description[512];
    LARGE_INTEGER DriverVersion;
    DWORD VendorId;
    DWORD DeviceId;
    DWORD SubSysId;
    DWORD Revision;
    GUID DeviceIdentifier;
    DWORD WHQLLevel;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(D3D8AdapterIdentifier) == 0x42c), "");

struct D3D8PresentParameters {
    UINT BackBufferWidth;
    UINT BackBufferHeight;
    D3DFORMAT BackBufferFormat;
    UINT BackBufferCount;
    D3DMULTISAMPLE_TYPE MultiSampleType;
    DWORD SwapEffect;
    HWND hDeviceWindow;
    BOOL Windowed;
    BOOL EnableAutoDepthStencil;
    D3DFORMAT AutoDepthStencilFormat;
    DWORD Flags;
    UINT FullScreen_RefreshRateInHz;
    UINT FullScreen_PresentationInterval;
};
NR_ASSERT_LAYOUT_32((sizeof(D3D8PresentParameters) == 0x34), "");

struct D3D8SurfaceDesc {
    D3DFORMAT Format;
    D3DRESOURCETYPE Type;
    DWORD Usage;
    D3DPOOL Pool;
    UINT Size;
    D3DMULTISAMPLE_TYPE MultiSampleType;
    UINT Width;
    UINT Height;
};
NR_ASSERT_LAYOUT_32((sizeof(D3D8SurfaceDesc) == 0x20), "");

struct D3D8Caps {
    D3DDEVTYPE DeviceType;
    UINT AdapterOrdinal;
    DWORD Caps;
    DWORD Caps2;
    DWORD Caps3;
    DWORD PresentationIntervals;
    DWORD CursorCaps;
    DWORD DevCaps;
    DWORD PrimitiveMiscCaps;
    DWORD RasterCaps;
    DWORD ZCmpCaps;
    DWORD SrcBlendCaps;
    DWORD DestBlendCaps;
    DWORD AlphaCmpCaps;
    DWORD ShadeCaps;
    DWORD TextureCaps;
    DWORD TextureFilterCaps;
    DWORD CubeTextureFilterCaps;
    DWORD VolumeTextureFilterCaps;
    DWORD TextureAddressCaps;
    DWORD VolumeTextureAddressCaps;
    DWORD LineCaps;
    DWORD MaxTextureWidth;
    DWORD MaxTextureHeight;
    DWORD MaxVolumeExtent;
    DWORD MaxTextureRepeat;
    DWORD MaxTextureAspectRatio;
    DWORD MaxAnisotropy;
    float MaxVertexW;
    float GuardBandLeft;
    float GuardBandTop;
    float GuardBandRight;
    float GuardBandBottom;
    float ExtentsAdjust;
    DWORD StencilCaps;
    DWORD FVFCaps;
    DWORD TextureOpCaps;
    DWORD MaxTextureBlendStages;
    DWORD MaxSimultaneousTextures;
    DWORD VertexProcessingCaps;
    DWORD MaxActiveLights;
    DWORD MaxUserClipPlanes;
    DWORD MaxVertexBlendMatrices;
    DWORD MaxVertexBlendMatrixIndex;
    float MaxPointSize;
    DWORD MaxPrimitiveCount;
    DWORD MaxVertexIndex;
    DWORD MaxStreams;
    DWORD MaxStreamStride;
    DWORD VertexShaderVersion;
    DWORD MaxVertexShaderConst;
    DWORD PixelShaderVersion;
    float MaxPixelShaderValue;
};
NR_ASSERT_LAYOUT_32((sizeof(D3D8Caps) == 0xd4), "");

// ---------------------------------------------------------------------------
// Constant buffer layouts matching src/graphics/shaders/common.hlsli (b0..b3)
// ---------------------------------------------------------------------------
struct alignas(16) FrameCBData {
    float gMatWorld[16];
    float gMatWorldView[16];
    float gMatViewProject[16];
    float gMatWorldViewProject[16];
    float gEyePosition[4];
    float gFogParams[4];
    float gFogColor[4];
    float gViewportParams[4];
};
NR_ASSERT_LAYOUT_32((sizeof(FrameCBData) == 320), "");

struct alignas(16) LightMaterialCBData {
    float gLightDir[4];
    float gLightAmbient[4];
    float gLightDiffuse[4];
    float gMaterialDiffuse[4];
    float gMaterialEmissive[4];
    std::uint32_t gStageConfig[4];
    float gTextureFactor[4];
};
NR_ASSERT_LAYOUT_32((sizeof(LightMaterialCBData) == 112), "");

struct alignas(16) EffectCBData {
    float gEnvRotate[16];
    float gEnvParams[4];
    float gBumpEnvMat[4];
    float gBumpLumParams[4];
    float gShadowColor[4];
};
NR_ASSERT_LAYOUT_32((sizeof(EffectCBData) == 128), "");

struct alignas(16) DynLightCBData {
    float gMatLightmapOrientationT[16];
    float gLightmapPos[4];
    float gDynFadeParams[4];
    float gDynScaleParams[4];
};
NR_ASSERT_LAYOUT_32((sizeof(DynLightCBData) == 112), "");

struct alignas(16) XeGTAOCBData {
    float gProjParams[4];      // x = 1/P00, y = 1/P11, z = P22, w = P32
    float gViewportParams[4];  // x = width, y = height, z = 1/width, w = 1/height
    float gAoParams[4];        // x = worldRadius, y = power, z = falloffRange, w = projScale
    float gQualityParams[4];   // x = sliceCount, y = stepsPerSlice, z = thinOccluderComp, w = frameIndex
    float gDenoiseParams[4];   // x = blurBeta, y = depthSensitivity, z = aoStrength, w = maxFadeDist
};
NR_ASSERT_LAYOUT_32((sizeof(XeGTAOCBData) == 80), "");

struct alignas(16) RtReflectCBData {
    float gMatViewProject[16];
    float gEyePosition[4];
    float gLightDir[4];
    float gSkyZenithColor[4];
    float gSkyHorizonColor[4];
    float gGroundColor[4];
    float gPrefilterParams[4];
    float gBlurDir[4];
};
NR_ASSERT_LAYOUT_32((sizeof(RtReflectCBData) == 176), "");

struct alignas(16) SmaaCBData {
    float gRtMetrics[4];       // (1/W, 1/H, W, H)
    float gSubsampleIndices[4];// T2x frame 0: (1,1,1,0), frame 1: (2,2,2,0)
    float gReprojParams[4];    // x = weightScale (30), y = maxBlend (0.5 or 0.0), z = clampGamma (1.25), w = 0
    float gCurrToPrevClip[16]; // row_major inv(currViewProj) * prevViewProj
};
NR_ASSERT_LAYOUT_32((sizeof(SmaaCBData) == 112), "");

constexpr UINT kRtReflectSize = 256u;

DXGI_FORMAT depth_dsv_to_typeless(DXGI_FORMAT dsvFmt) {
    switch (dsvFmt) {
    case DXGI_FORMAT_D24_UNORM_S8_UINT: return DXGI_FORMAT_R24G8_TYPELESS;
    case DXGI_FORMAT_D16_UNORM:         return DXGI_FORMAT_R16_TYPELESS;
    case DXGI_FORMAT_D32_FLOAT:         return DXGI_FORMAT_R32_TYPELESS;
    default:                            return dsvFmt;
    }
}

DXGI_FORMAT depth_dsv_to_srv(DXGI_FORMAT dsvFmt) {
    switch (dsvFmt) {
    case DXGI_FORMAT_D24_UNORM_S8_UINT: return DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
    case DXGI_FORMAT_D16_UNORM:         return DXGI_FORMAT_R16_UNORM;
    case DXGI_FORMAT_D32_FLOAT:         return DXGI_FORMAT_R32_FLOAT;
    default:                            return DXGI_FORMAT_UNKNOWN;
    }
}

// ---------------------------------------------------------------------------
// Matrix & format helpers
// ---------------------------------------------------------------------------
void mat_identity(float out[16]) {
    std::memset(out, 0, 16 * sizeof(float));
    out[0] = 1.0f;
    out[5] = 1.0f;
    out[10] = 1.0f;
    out[15] = 1.0f;
}

void mat_mul(const float a[16], const float b[16], float out[16]) {
    float tmp[16];
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            tmp[r * 4 + c] =
                a[r * 4 + 0] * b[0 * 4 + c] +
                a[r * 4 + 1] * b[1 * 4 + c] +
                a[r * 4 + 2] * b[2 * 4 + c] +
                a[r * 4 + 3] * b[3 * 4 + c];
        }
    }
    std::memcpy(out, tmp, sizeof(tmp));
}

void mat_transpose(const float in[16], float out[16]) {
    float tmp[16];
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            tmp[r * 4 + c] = in[c * 4 + r];
        }
    }
    std::memcpy(out, tmp, sizeof(tmp));
}

bool mat_inverse(const float in[16], float out[16]) {
    double a[4][8]{};
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            a[r][c] = static_cast<double>(in[r * 4 + c]);
            a[r][c + 4] = (r == c) ? 1.0 : 0.0;
        }
    }
    for (int col = 0; col < 4; ++col) {
        int pivot = col;
        double maxVal = std::fabs(a[col][col]);
        for (int r = col + 1; r < 4; ++r) {
            const double v = std::fabs(a[r][col]);
            if (v > maxVal) {
                maxVal = v;
                pivot = r;
            }
        }
        if (maxVal < 1e-12) {
            return false;
        }
        if (pivot != col) {
            for (int c = 0; c < 8; ++c) {
                std::swap(a[col][c], a[pivot][c]);
            }
        }
        const double invDiag = 1.0 / a[col][col];
        for (int c = 0; c < 8; ++c) {
            a[col][c] *= invDiag;
        }
        for (int r = 0; r < 4; ++r) {
            if (r == col) continue;
            const double factor = a[r][col];
            if (factor != 0.0) {
                for (int c = 0; c < 8; ++c) {
                    a[r][c] -= factor * a[col][c];
                }
            }
        }
    }
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            out[r * 4 + c] = static_cast<float>(a[r][c + 4]);
        }
    }
    return true;
}

void apply_clip_jitter(float m[16], float jx, float jy) {
    for (int r = 0; r < 4; ++r) {
        const float w = m[r * 4 + 3];
        m[r * 4 + 0] += w * jx;
        m[r * 4 + 1] += w * jy;
    }
}

void color_u32_to_float4(DWORD argb, float out[4]) {
    out[0] = static_cast<float>((argb >> 16) & 0xFFu) / 255.0f;
    out[1] = static_cast<float>((argb >> 8) & 0xFFu) / 255.0f;
    out[2] = static_cast<float>(argb & 0xFFu) / 255.0f;
    out[3] = static_cast<float>((argb >> 24) & 0xFFu) / 255.0f;
}

float dword_as_float(DWORD bits) {
    float f = 0.0f;
    std::memcpy(&f, &bits, sizeof(f));
    return f;
}

bool is_compressed_d3dfmt(D3DFORMAT fmt) {
    return fmt == D3DFMT_DXT1 || fmt == D3DFMT_DXT2 || fmt == D3DFMT_DXT3 ||
           fmt == D3DFMT_DXT4 || fmt == D3DFMT_DXT5;
}

bool is_depth_d3dfmt(D3DFORMAT fmt) {
    switch (fmt) {
    case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D32:
    case D3DFMT_D15S1:
    case D3DFMT_D24S8:
    case D3DFMT_D24X8:
    case D3DFMT_D24X4S4:
    case D3DFMT_D16:
        return true;
    default:
        return false;
    }
}

DXGI_FORMAT d3dfmt_to_dxgi(D3DFORMAT fmt, bool* outNeedsExpand = nullptr) {
    if (outNeedsExpand) *outNeedsExpand = false;
    switch (fmt) {
    case D3DFMT_A8R8G8B8:
    case D3DFMT_X8R8G8B8:
        return DXGI_FORMAT_B8G8R8A8_UNORM;
    case D3DFMT_R8G8B8:
        if (outNeedsExpand) *outNeedsExpand = true;
        return DXGI_FORMAT_B8G8R8A8_UNORM;
    case D3DFMT_R5G6B5:
        return DXGI_FORMAT_B5G6R5_UNORM;
    case D3DFMT_A1R5G5B5:
    case D3DFMT_X1R5G5B5:
        return DXGI_FORMAT_B5G5R5A1_UNORM;
    case D3DFMT_A4R4G4B4:
    case D3DFMT_X4R4G4B4:
        if (outNeedsExpand) *outNeedsExpand = true;
        return DXGI_FORMAT_B8G8R8A8_UNORM;
    case D3DFMT_A8:
        return DXGI_FORMAT_A8_UNORM;
    case D3DFMT_L8:
        return DXGI_FORMAT_R8_UNORM;
    case D3DFMT_A8L8:
        return DXGI_FORMAT_R8G8_UNORM;
    case D3DFMT_DXT1:
        return DXGI_FORMAT_BC1_UNORM;
    case D3DFMT_DXT2:
    case D3DFMT_DXT3:
        return DXGI_FORMAT_BC2_UNORM;
    case D3DFMT_DXT4:
    case D3DFMT_DXT5:
        return DXGI_FORMAT_BC3_UNORM;
    case D3DFMT_V8U8:
        return DXGI_FORMAT_R8G8_SNORM;
    case D3DFMT_Q8W8V8U8:
    case D3DFMT_X8L8V8U8:
        return DXGI_FORMAT_R8G8B8A8_SNORM;
    case D3DFMT_L6V5U5:
        if (outNeedsExpand) *outNeedsExpand = true;
        return DXGI_FORMAT_R8G8B8A8_SNORM;
    case D3DFMT_D24S8:
    case D3DFMT_D24X8:
    case D3DFMT_D24X4S4:
    case D3DFMT_D15S1:
        return DXGI_FORMAT_D24_UNORM_S8_UINT;
    case D3DFMT_D16:
    case D3DFMT_D16_LOCKABLE:
        return DXGI_FORMAT_D16_UNORM;
    case D3DFMT_D32:
        return DXGI_FORMAT_D32_FLOAT;
    default:
        return DXGI_FORMAT_B8G8R8A8_UNORM;
    }
}

UINT d3dfmt_srv_component_mapping(D3DFORMAT fmt) {
    switch (fmt) {
    case D3DFMT_X8R8G8B8:
    case D3DFMT_X1R5G5B5:
    case D3DFMT_X4R4G4B4:
    case D3DFMT_R8G8B8:
        return D3D12_ENCODE_SHADER_4_COMPONENT_MAPPING(0, 1, 2, D3D12_SHADER_COMPONENT_MAPPING_FORCE_VALUE_1);
    case D3DFMT_L8:
        return D3D12_ENCODE_SHADER_4_COMPONENT_MAPPING(0, 0, 0, D3D12_SHADER_COMPONENT_MAPPING_FORCE_VALUE_1);
    case D3DFMT_A8L8:
        return D3D12_ENCODE_SHADER_4_COMPONENT_MAPPING(0, 0, 0, 1);
    default:
        return D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
    }
}

UINT d3dfmt_bpp(D3DFORMAT fmt) {
    switch (fmt) {
    case D3DFMT_R8G8B8:
        return 3u;
    case D3DFMT_R5G6B5:
    case D3DFMT_X1R5G5B5:
    case D3DFMT_A1R5G5B5:
    case D3DFMT_A4R4G4B4:
    case D3DFMT_X4R4G4B4:
    case D3DFMT_A8L8:
    case D3DFMT_V8U8:
    case D3DFMT_L6V5U5:
    case D3DFMT_D16:
    case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D15S1:
        return 2u;
    case D3DFMT_A8:
    case D3DFMT_L8:
    case D3DFMT_P8:
    case D3DFMT_R3G3B2:
        return 1u;
    default:
        return 4u;
    }
}

UINT d3dfmt_cpu_row_pitch(D3DFORMAT fmt, UINT width) {
    if (fmt == D3DFMT_DXT1) {
        return (std::max)(1u, (width + 3u) / 4u) * 8u;
    }
    if (is_compressed_d3dfmt(fmt)) {
        return (std::max)(1u, (width + 3u) / 4u) * 16u;
    }
    const UINT bpp = d3dfmt_bpp(fmt);
    return align_up_u32((std::max)(1u, width) * bpp, 4u);
}

UINT d3dfmt_cpu_row_count(D3DFORMAT fmt, UINT height) {
    if (is_compressed_d3dfmt(fmt)) {
        return (std::max)(1u, (height + 3u) / 4u);
    }
    return (std::max)(1u, height);
}

UINT compute_mip_count(UINT width, UINT height, UINT requestedLevels) {
    UINT maxDim = (std::max)(width, height);
    UINT full = 1u;
    while (maxDim > 1u) {
        maxDim >>= 1u;
        ++full;
    }
    if (requestedLevels == 0u || requestedLevels > full) {
        return full;
    }
    return requestedLevels;
}

D3D12_BLEND map_d3d_blend(DWORD b, bool isAlpha) {
    switch (b) {
    case D3DBLEND_ZERO:         return D3D12_BLEND_ZERO;
    case D3DBLEND_ONE:          return D3D12_BLEND_ONE;
    case D3DBLEND_SRCCOLOR:     return isAlpha ? D3D12_BLEND_SRC_ALPHA : D3D12_BLEND_SRC_COLOR;
    case D3DBLEND_INVSRCCOLOR:  return isAlpha ? D3D12_BLEND_INV_SRC_ALPHA : D3D12_BLEND_INV_SRC_COLOR;
    case D3DBLEND_SRCALPHA:     return D3D12_BLEND_SRC_ALPHA;
    case D3DBLEND_INVSRCALPHA:  return D3D12_BLEND_INV_SRC_ALPHA;
    case D3DBLEND_DESTALPHA:    return D3D12_BLEND_DEST_ALPHA;
    case D3DBLEND_INVDESTALPHA: return D3D12_BLEND_INV_DEST_ALPHA;
    case D3DBLEND_DESTCOLOR:    return isAlpha ? D3D12_BLEND_DEST_ALPHA : D3D12_BLEND_DEST_COLOR;
    case D3DBLEND_INVDESTCOLOR: return isAlpha ? D3D12_BLEND_INV_DEST_ALPHA : D3D12_BLEND_INV_DEST_COLOR;
    case D3DBLEND_SRCALPHASAT:  return D3D12_BLEND_SRC_ALPHA_SAT;
    default:                    return D3D12_BLEND_ONE;
    }
}

D3D12_BLEND_OP map_d3d_blend_op(DWORD op) {
    switch (op) {
    case D3DBLENDOP_ADD:         return D3D12_BLEND_OP_ADD;
    case D3DBLENDOP_SUBTRACT:    return D3D12_BLEND_OP_SUBTRACT;
    case D3DBLENDOP_REVSUBTRACT: return D3D12_BLEND_OP_REV_SUBTRACT;
    case D3DBLENDOP_MIN:         return D3D12_BLEND_OP_MIN;
    case D3DBLENDOP_MAX:         return D3D12_BLEND_OP_MAX;
    default:                     return D3D12_BLEND_OP_ADD;
    }
}

D3D12_COMPARISON_FUNC map_d3d_cmp(DWORD cmp) {
    switch (cmp) {
    case D3DCMP_NEVER:        return D3D12_COMPARISON_FUNC_NEVER;
    case D3DCMP_LESS:         return D3D12_COMPARISON_FUNC_LESS;
    case D3DCMP_EQUAL:        return D3D12_COMPARISON_FUNC_EQUAL;
    case D3DCMP_LESSEQUAL:    return D3D12_COMPARISON_FUNC_LESS_EQUAL;
    case D3DCMP_GREATER:      return D3D12_COMPARISON_FUNC_GREATER;
    case D3DCMP_NOTEQUAL:     return D3D12_COMPARISON_FUNC_NOT_EQUAL;
    case D3DCMP_GREATEREQUAL: return D3D12_COMPARISON_FUNC_GREATER_EQUAL;
    case D3DCMP_ALWAYS:       return D3D12_COMPARISON_FUNC_ALWAYS;
    default:                  return D3D12_COMPARISON_FUNC_LESS_EQUAL;
    }
}

D3D12_STENCIL_OP map_d3d_stencil_op(DWORD op) {
    switch (op) {
    case D3DSTENCILOP_KEEP:    return D3D12_STENCIL_OP_KEEP;
    case D3DSTENCILOP_ZERO:    return D3D12_STENCIL_OP_ZERO;
    case D3DSTENCILOP_REPLACE: return D3D12_STENCIL_OP_REPLACE;
    case D3DSTENCILOP_INCRSAT: return D3D12_STENCIL_OP_INCR_SAT;
    case D3DSTENCILOP_DECRSAT: return D3D12_STENCIL_OP_DECR_SAT;
    case D3DSTENCILOP_INVERT:  return D3D12_STENCIL_OP_INVERT;
    case D3DSTENCILOP_INCR:    return D3D12_STENCIL_OP_INCR;
    case D3DSTENCILOP_DECR:    return D3D12_STENCIL_OP_DECR;
    default:                   return D3D12_STENCIL_OP_KEEP;
    }
}

D3D12_TEXTURE_ADDRESS_MODE map_d3d_address(DWORD addr) {
    switch (addr) {
    case D3DTADDRESS_WRAP:       return D3D12_TEXTURE_ADDRESS_MODE_WRAP;
    case D3DTADDRESS_MIRROR:     return D3D12_TEXTURE_ADDRESS_MODE_MIRROR;
    case D3DTADDRESS_CLAMP:      return D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
    case D3DTADDRESS_BORDER:     return D3D12_TEXTURE_ADDRESS_MODE_BORDER;
    case D3DTADDRESS_MIRRORONCE: return D3D12_TEXTURE_ADDRESS_MODE_MIRROR_ONCE;
    default:                     return D3D12_TEXTURE_ADDRESS_MODE_WRAP;
    }
}

std::uint32_t map_d3d_stage_op(DWORD d3dOp) {
    switch (d3dOp) {
    case D3DTOP_DISABLE:           return 0u; // FFP_OP_DISABLE
    case D3DTOP_SELECTARG1:        return 1u; // FFP_OP_SELECTARG1
    case D3DTOP_SELECTARG2:        return 2u; // FFP_OP_SELECTARG2
    case D3DTOP_MODULATE:          return 3u; // FFP_OP_MODULATE
    case D3DTOP_MODULATE2X:        return 4u; // FFP_OP_MODULATE2X
    case D3DTOP_ADD:               return 5u; // FFP_OP_ADD
    case D3DTOP_BLENDDIFFUSEALPHA: return 6u; // FFP_OP_BLENDDIFFUSEALPHA
    case D3DTOP_BLENDTEXTUREALPHA: return 7u; // FFP_OP_BLENDTEXTUREALPHA
    default:                       return 3u; // default MODULATE
    }
}

void populate_dx12_d3d8_caps(UINT adapterOrdinal, D3D8Caps& dst) {
    std::memset(&dst, 0, sizeof(dst));
    dst.DeviceType = D3DDEVTYPE_HAL;
    dst.AdapterOrdinal = adapterOrdinal;
    dst.Caps = D3DCAPS_READ_SCANLINE;
    dst.Caps2 = D3DCAPS2_FULLSCREENGAMMA | D3DCAPS2_DYNAMICTEXTURES;
    dst.Caps3 = D3DCAPS3_ALPHA_FULLSCREEN_FLIP_OR_DISCARD;
    dst.PresentationIntervals = D3DPRESENT_INTERVAL_IMMEDIATE | D3DPRESENT_INTERVAL_ONE;
    dst.CursorCaps = D3DCURSORCAPS_COLOR;
    dst.DevCaps = D3DDEVCAPS_EXECUTESYSTEMMEMORY | D3DDEVCAPS_EXECUTEVIDEOMEMORY |
                  D3DDEVCAPS_TLVERTEXSYSTEMMEMORY | D3DDEVCAPS_TLVERTEXVIDEOMEMORY |
                  D3DDEVCAPS_TEXTUREVIDEOMEMORY | D3DDEVCAPS_DRAWPRIMTLVERTEX |
                  D3DDEVCAPS_CANRENDERAFTERFLIP | D3DDEVCAPS_DRAWPRIMITIVES2 |
                  D3DDEVCAPS_DRAWPRIMITIVES2EX | D3DDEVCAPS_HWTRANSFORMANDLIGHT |
                  D3DDEVCAPS_HWRASTERIZATION | D3DDEVCAPS_PUREDEVICE;
    dst.PrimitiveMiscCaps = D3DPMISCCAPS_MASKZ | D3DPMISCCAPS_CULLNONE |
                            D3DPMISCCAPS_CULLCW | D3DPMISCCAPS_CULLCCW |
                            D3DPMISCCAPS_COLORWRITEENABLE | D3DPMISCCAPS_BLENDOP |
                            D3DPMISCCAPS_TSSARGTEMP;
    dst.RasterCaps = D3DPRASTERCAPS_DITHER | D3DPRASTERCAPS_ZTEST |
                     D3DPRASTERCAPS_FOGVERTEX | D3DPRASTERCAPS_FOGTABLE |
                     D3DPRASTERCAPS_MIPMAPLODBIAS | 0x00004000u /* D3DPRASTERCAPS_ZBIAS */ |
                     D3DPRASTERCAPS_DEPTHBIAS |
                     D3DPRASTERCAPS_ANISOTROPY | D3DPRASTERCAPS_WFOG |
                     D3DPRASTERCAPS_ZFOG | D3DPRASTERCAPS_FOGRANGE |
                     D3DPRASTERCAPS_COLORPERSPECTIVE;
    dst.ZCmpCaps = 0xFFu;
    dst.SrcBlendCaps = 0x1FFFu;
    dst.DestBlendCaps = 0x1FFFu;
    dst.AlphaCmpCaps = 0xFFu;
    dst.ShadeCaps = D3DPSHADECAPS_COLORGOURAUDRGB | D3DPSHADECAPS_SPECULARGOURAUDRGB |
                    D3DPSHADECAPS_ALPHAGOURAUDBLEND | D3DPSHADECAPS_FOGGOURAUD;
    dst.TextureCaps = D3DPTEXTURECAPS_PERSPECTIVE | D3DPTEXTURECAPS_ALPHA |
                      D3DPTEXTURECAPS_MIPMAP | D3DPTEXTURECAPS_PROJECTED |
                      D3DPTEXTURECAPS_CUBEMAP;
    dst.TextureFilterCaps = D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MINFLINEAR |
                            D3DPTFILTERCAPS_MINFANISOTROPIC | D3DPTFILTERCAPS_MIPFPOINT |
                            D3DPTFILTERCAPS_MIPFLINEAR | D3DPTFILTERCAPS_MAGFPOINT |
                            D3DPTFILTERCAPS_MAGFLINEAR | D3DPTFILTERCAPS_MAGFANISOTROPIC;
    dst.CubeTextureFilterCaps = dst.TextureFilterCaps;
    dst.VolumeTextureFilterCaps = dst.TextureFilterCaps;
    dst.TextureAddressCaps = D3DPTADDRESSCAPS_WRAP | D3DPTADDRESSCAPS_MIRROR |
                             D3DPTADDRESSCAPS_CLAMP | D3DPTADDRESSCAPS_BORDER |
                             D3DPTADDRESSCAPS_INDEPENDENTUV;
    dst.VolumeTextureAddressCaps = dst.TextureAddressCaps;
    dst.LineCaps = D3DLINECAPS_TEXTURE | D3DLINECAPS_ZTEST | D3DLINECAPS_BLEND |
                   D3DLINECAPS_ALPHACMP | D3DLINECAPS_FOG;
    dst.MaxTextureWidth = 16384u;
    dst.MaxTextureHeight = 16384u;
    dst.MaxVolumeExtent = 2048u;
    dst.MaxTextureRepeat = 8192u;
    dst.MaxTextureAspectRatio = 16384u;
    dst.MaxAnisotropy = 16u;
    dst.MaxVertexW = 1e10f;
    dst.GuardBandLeft = -8192.0f;
    dst.GuardBandTop = -8192.0f;
    dst.GuardBandRight = 8192.0f;
    dst.GuardBandBottom = 8192.0f;
    dst.ExtentsAdjust = 0.0f;
    dst.StencilCaps = D3DSTENCILCAPS_KEEP | D3DSTENCILCAPS_ZERO | D3DSTENCILCAPS_REPLACE |
                      D3DSTENCILCAPS_INCRSAT | D3DSTENCILCAPS_DECRSAT | D3DSTENCILCAPS_INVERT |
                      D3DSTENCILCAPS_INCR | D3DSTENCILCAPS_DECR;
    dst.FVFCaps = 8u | D3DFVFCAPS_DONOTSTRIPELEMENTS;
    dst.TextureOpCaps = D3DTEXOPCAPS_DISABLE | D3DTEXOPCAPS_SELECTARG1 | D3DTEXOPCAPS_SELECTARG2 |
                        D3DTEXOPCAPS_MODULATE | D3DTEXOPCAPS_MODULATE2X | D3DTEXOPCAPS_MODULATE4X |
                        D3DTEXOPCAPS_ADD | D3DTEXOPCAPS_ADDSIGNED | D3DTEXOPCAPS_ADDSIGNED2X |
                        D3DTEXOPCAPS_SUBTRACT | D3DTEXOPCAPS_ADDSMOOTH |
                        D3DTEXOPCAPS_BLENDDIFFUSEALPHA | D3DTEXOPCAPS_BLENDTEXTUREALPHA |
                        D3DTEXOPCAPS_BLENDFACTORALPHA | D3DTEXOPCAPS_BLENDCURRENTALPHA |
                        D3DTEXOPCAPS_BUMPENVMAP | D3DTEXOPCAPS_BUMPENVMAPLUMINANCE |
                        D3DTEXOPCAPS_MODULATEALPHA_ADDCOLOR |
                        D3DTEXOPCAPS_DOTPRODUCT3 | D3DTEXOPCAPS_LERP | D3DTEXOPCAPS_MULTIPLYADD;
    dst.MaxTextureBlendStages = 8u;
    dst.MaxSimultaneousTextures = 4u;
    dst.VertexProcessingCaps = D3DVTXPCAPS_TEXGEN | D3DVTXPCAPS_MATERIALSOURCE7 |
                               D3DVTXPCAPS_DIRECTIONALLIGHTS | D3DVTXPCAPS_POSITIONALLIGHTS |
                               D3DVTXPCAPS_LOCALVIEWER;
    dst.MaxActiveLights = 8u;
    dst.MaxUserClipPlanes = 6u;
    dst.MaxVertexBlendMatrices = 4u;
    dst.MaxVertexBlendMatrixIndex = 0u;
    dst.MaxPointSize = 64.0f;
    dst.MaxPrimitiveCount = 0x00FFFFFFu;
    dst.MaxVertexIndex = 0x00FFFFFFu;
    dst.MaxStreams = 16u;
    dst.MaxStreamStride = 256u;
    dst.VertexShaderVersion = 0xFFFE0101u; // vs.1.1
    dst.MaxVertexShaderConst = 96u;
    dst.PixelShaderVersion = 0xFFFF0104u;  // ps.1.4
    dst.MaxPixelShaderValue = 8.0f;
}

// ---------------------------------------------------------------------------
// D3D8 Vertex Declaration & Shader Classification
// ---------------------------------------------------------------------------
struct DeclAttr {
    UINT stream;
    UINT offset;
    DXGI_FORMAT format;
    Word reg;
    DWORD dataType;
};

struct ParsedVertexShader {
    bool valid = false;
    ShaderId defaultVsId = ShaderId::FfpWorldVS;
    ShaderId defaultPsId = ShaderId::FfpWorldPS;
    bool isFx1Candidate = false;
    PodVec<DeclAttr> attrs;
};

bool parse_d3d8_decl(const DWORD* pDecl, PodVec<DeclAttr>& outAttrs) {
    outAttrs.clear();
    if (!pDecl) return false;
    UINT stream = 0u;
    UINT offset = 0u;
    const DWORD* cur = pDecl;
    while (*cur != 0xFFFFFFFFu) {
        const DWORD token = *cur++;
        const DWORD tokenType = (token >> 29) & 0x7u;
        if (tokenType == 1u) {
            stream = token & 0xFu;
            offset = 0u;
        } else if (tokenType == 2u) {
            if (token & 0x10000000u) {
                const UINT skipCount = (token >> 16) & 0xFu;
                offset += skipCount * 4u;
            } else {
                const Word reg = token & 0x1Fu;
                const DWORD dataType = (token >> 16) & 0xFu;
                DXGI_FORMAT fmt = DXGI_FORMAT_R32G32B32_FLOAT;
                UINT sz = 12u;
                switch (dataType) {
                case 0: fmt = DXGI_FORMAT_R32_FLOAT; sz = 4u; break;
                case 1: fmt = DXGI_FORMAT_R32G32_FLOAT; sz = 8u; break;
                case 2: fmt = DXGI_FORMAT_R32G32B32_FLOAT; sz = 12u; break;
                case 3: fmt = DXGI_FORMAT_R32G32B32A32_FLOAT; sz = 16u; break;
                case 4: fmt = DXGI_FORMAT_B8G8R8A8_UNORM; sz = 4u; break;
                case 5: fmt = DXGI_FORMAT_R8G8B8A8_UINT; sz = 4u; break;
                case 6: fmt = DXGI_FORMAT_R16G16_SINT; sz = 4u; break;
                case 7: fmt = DXGI_FORMAT_R16G16B16A16_SINT; sz = 8u; break;
                default: return false;
                }
                outAttrs.push_back({stream, offset, fmt, reg, dataType});
                offset += sz;
            }
        } else if (tokenType == 4u) {
            const Word count = (token >> 25) & 0xFu;
            cur += count * 4u;
        } else if (tokenType != 0u) {
            break;
        }
    }
    return true;
}

void classify_d3d8_vs(const DWORD* pFunction, ParsedVertexShader& out) {
    std::uint32_t regMask = 0u;
    bool v6IsFloat1 = false;
    for (const auto& a : out.attrs) {
        if (a.reg < 32u) {
            regMask |= (1u << a.reg);
            if (a.reg == 6u && a.dataType == 0u) {
                v6IsFloat1 = true;
            }
        }
    }

    // Count instructions & inspect output writes in vs.1.0/1.1 token stream.
    UINT instrCount = 0u;
    bool writesTexcoord = false;
    bool readsConst64 = false;
    if (pFunction) {
        const DWORD* cur = pFunction + 1;
        while (*cur != 0x0000FFFFu) {
            const DWORD op = *cur++;
            const DWORD opcode = op & 0xFFFFu;
            if (opcode == D3DSIO_COMMENT) {
                const DWORD words = (op >> 16) & 0x7FFFu;
                cur += words;
                continue;
            }
            ++instrCount;
            bool firstParam = true;
            while ((*cur & 0x80000000u) != 0u && *cur != 0x0000FFFFu) {
                const DWORD param = *cur++;
                const DWORD rtype = (param & D3DSP_REGTYPE_MASK) >> D3DSP_REGTYPE_SHIFT;
                const DWORD rnum = param & D3DSP_REGNUM_MASK;
                if (firstParam) {
                    if (rtype == D3DSPR_TEXCRDOUT) writesTexcoord = true;
                    firstParam = false;
                } else {
                    if (rtype == D3DSPR_CONST && rnum == 64u) readsConst64 = true;
                }
            }
        }
    }

    // Match against the 9 recovered NR2003 shader families:
    if ((regMask & (1u << 8u)) && (regMask & (1u << 9u)) && (regMask & (1u << 10u)) && (regMask & (1u << 3u))) {
        out.defaultVsId = ShaderId::CarMegaVS;
        out.defaultPsId = ShaderId::CarMegaPS;
    } else if ((regMask & (1u << 4u)) && (regMask & (1u << 12u))) {
        out.defaultVsId = ShaderId::Fx3WithShinyVS;
        out.defaultPsId = ShaderId::Fx3ShinyPS;
    } else if ((regMask & (1u << 4u)) && (regMask & (1u << 10u))) {
        out.defaultVsId = ShaderId::Fx3NoShinyVS;
        out.defaultPsId = ShaderId::Fx3ShinyPS;
    } else if ((regMask & (1u << 6u)) && (regMask & (1u << 7u)) && (regMask & (1u << 9u))) {
        if (v6IsFloat1) {
            out.defaultVsId = ShaderId::Fx1BumpEnvLumVS;
            out.defaultPsId = ShaderId::Fx1BumpEnvLumPS;
            out.isFx1Candidate = true;
        } else {
            out.defaultVsId = ShaderId::Fx0EnvMapShinyVS;
            out.defaultPsId = ShaderId::Fx0EnvMapShinyPS;
            out.isFx1Candidate = true;
        }
    } else if (!writesTexcoord && instrCount > 0u && instrCount <= 16u) {
        out.defaultVsId = ShaderId::ShadowVolumeVS;
        out.defaultPsId = ShaderId::ShadowVolumePS;
    } else if (readsConst64) {
        out.defaultVsId = ShaderId::Fx0EnvMapOnlyVS;
        out.defaultPsId = ShaderId::Fx0EnvMapOnlyPS;
    } else if (writesTexcoord) {
        out.defaultVsId = ShaderId::Fx2DynLightVS;
        out.defaultPsId = ShaderId::Fx2DynLightPS;
    } else {
        out.defaultVsId = ShaderId::FfpWorldVS;
        out.defaultPsId = ShaderId::FfpWorldPS;
    }
    out.valid = true;
}

// ---------------------------------------------------------------------------
// Forward declarations of COM wrapper classes
// ---------------------------------------------------------------------------
class DX12ApiWrapper;
class DX12DeviceWrapper;
class DX12SwapChainWrapper;
class DX12TextureWrapper;
class DX12SurfaceWrapper;
class DX12VertexBufferWrapper;
class DX12IndexBufferWrapper;

// ---------------------------------------------------------------------------
// Descriptor slot free-list allocator
// ---------------------------------------------------------------------------
class DescriptorSlotAllocator {
public:
    void init(UINT capacity, UINT reservedStart = 0u) {
        capacity_ = capacity;
        next_ = reservedStart;
        freeList_.clear();
    }

    UINT alloc() {
        if (!freeList_.empty()) {
            const UINT slot = freeList_[freeList_.size() - 1];
            freeList_.resize(freeList_.size() - 1);
            return slot;
        }
        if (next_ < capacity_) {
            return next_++;
        }
        return 0xFFFFFFFFu;
    }

    void free(UINT slot) {
        if (slot < capacity_) {
            freeList_.push_back(slot);
        }
    }

private:
    UINT capacity_ = 0u;
    UINT next_ = 0u;
    PodVec<UINT> freeList_;
};

// ---------------------------------------------------------------------------
// Pipeline State Object cache key
// ---------------------------------------------------------------------------
struct PsoKey {
    ShaderId vsId;
    ShaderId psId;
    std::uint64_t layoutHash;
    DXGI_FORMAT rtvFormat;
    DXGI_FORMAT dsvFormat;
    D3D12_PRIMITIVE_TOPOLOGY_TYPE topoType;
    std::uint8_t blendEnable;
    std::uint8_t srcBlend;
    std::uint8_t dstBlend;
    std::uint8_t blendOp;
    std::uint8_t colorWriteMask;
    std::uint8_t cullMode;
    std::uint8_t fillMode;
    std::uint8_t depthEnable;
    std::uint8_t depthWrite;
    std::uint8_t depthFunc;
    std::uint8_t stencilEnable;
    std::uint8_t stencilReadMask;
    std::uint8_t stencilWriteMask;
    std::uint8_t stencilFail;
    std::uint8_t stencilZFail;
    std::uint8_t stencilPass;
    std::uint8_t stencilFunc;
    std::int32_t depthBias;

    bool operator==(const PsoKey& o) const {
        return std::memcmp(this, &o, sizeof(PsoKey)) == 0;
    }
};

struct PsoCacheEntry {
    std::uint64_t hash;
    PsoKey key;
    ID3D12PipelineState* pso;
};

struct SamplerKey {
    std::uint8_t addrU;
    std::uint8_t addrV;
    std::uint8_t addrW;
    std::uint8_t minFilter;
    std::uint8_t magFilter;
    std::uint8_t mipFilter;
    std::uint8_t maxAniso;
    std::uint8_t pad;
    DWORD borderColor;
    DWORD mipLodBiasBits;

    bool operator==(const SamplerKey& o) const {
        return std::memcmp(this, &o, sizeof(SamplerKey)) == 0;
    }
};

struct SamplerCacheEntry {
    SamplerKey key;
    UINT cpuSlot;
};

// ---------------------------------------------------------------------------
// Software State Block (D3D8 DWORD token)
// ---------------------------------------------------------------------------
struct StateBlockEntry {
    bool alive = false;
    bool hasRs[210]{};
    DWORD rs[210]{};
    bool hasTss[8][32]{};
    DWORD tss[8][32]{};
    bool hasVs = false;
    DWORD vsHandle = 0u;
    bool hasPs = false;
    DWORD psHandle = 0u;
    bool hasWorld = false;
    bool hasView = false;
    bool hasProj = false;
    bool hasViewport = false;
    float world[16]{};
    float view[16]{};
    float proj[16]{};
    D3DVIEWPORT9 viewport{};
};

// ---------------------------------------------------------------------------
// IDirect3DSurface8 -> DX12 surface wrapper
// ---------------------------------------------------------------------------
class DX12SurfaceWrapper {
public:
    enum class Kind : std::uint8_t {
        SwapChainBackBuffer,
        RenderTarget,
        DepthStencil,
        TextureMip,
        OffscreenImage
    };

    DX12SurfaceWrapper(DX12DeviceWrapper* dev, Kind kind, UINT width, UINT height,
                       D3DFORMAT fmt, DWORD usage, D3DPOOL pool)
        : device_(dev),
          kind_(kind),
          width_(width),
          height_(height),
          format_(fmt),
          usage_(usage),
          pool_(pool),
          refs_(1) {
        dxgiFormat_ = d3dfmt_to_dxgi(fmt, &needsExpand_);
        rowPitch_ = d3dfmt_cpu_row_pitch(fmt, width);
    }

    ~DX12SurfaceWrapper();

    Kind kind() const { return kind_; }
    UINT width() const { return width_; }
    UINT height() const { return height_; }
    D3DFORMAT d3d_format() const { return format_; }
    DXGI_FORMAT dxgi_format() const { return dxgiFormat_; }
    DWORD usage() const { return usage_; }
    D3DPOOL pool() const { return pool_; }
    bool needs_expand() const { return needsExpand_; }

    ID3D12Resource* resource() const { return resource_; }
    void set_resource(ID3D12Resource* res, bool takeOwnership, D3D12_RESOURCE_STATES initialState) {
        if (ownsResource_ && resource_) {
            resource_->Release();
        }
        resource_ = res;
        ownsResource_ = takeOwnership;
        state_ = initialState;
        if (res && !takeOwnership) {
            res->AddRef();
            ownsResource_ = true;
        }
    }

    D3D12_RESOURCE_STATES state() const { return state_; }
    void set_state(D3D12_RESOURCE_STATES s) { state_ = s; }

    UINT rtv_slot() const { return rtvSlot_; }
    void set_rtv_slot(UINT slot) { rtvSlot_ = slot; }
    UINT dsv_slot() const { return dsvSlot_; }
    void set_dsv_slot(UINT slot) { dsvSlot_ = slot; }

    void set_texture_parent(DX12TextureWrapper* tex, UINT mipLevel) {
        parentTexture_ = tex;
        mipLevel_ = mipLevel;
    }
    DX12TextureWrapper* parent_texture() const { return parentTexture_; }
    UINT mip_level() const { return mipLevel_; }

    std::uint8_t* ensure_cpu_data() {
        const std::size_t bytes = static_cast<std::size_t>(rowPitch_) * d3dfmt_cpu_row_count(format_, height_);
        if (cpuData_.size() < bytes) {
            cpuData_.resize(bytes);
        }
        return cpuData_.data();
    }
    const std::uint8_t* cpu_data() const { return cpuData_.data(); }
    std::size_t cpu_data_size() const { return cpuData_.size(); }
    UINT row_pitch() const { return rowPitch_; }
    bool cpu_dirty() const { return cpuDirty_; }
    void set_cpu_dirty(bool d) { cpuDirty_ = d; }

    // IUnknown + IDirect3DSurface8 vtable (exact D3D8 layout)
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) {
        if (!ppvObj) return E_POINTER;
        if (IsEqualGUID(riid, IID_IUnknown) || IsEqualGUID(riid, kIID_IDirect3DSurface8)) {
            *ppvObj = this;
            AddRef();
            return S_OK;
        }
        *ppvObj = nullptr;
        return E_NOINTERFACE;
    }
    virtual ULONG STDMETHODCALLTYPE AddRef() { return ++refs_; }
    virtual ULONG STDMETHODCALLTYPE Release() {
        const ULONG r = --refs_;
        if (r == 0) delete this;
        return r;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDevice(void** ppDevice);
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, const void*, DWORD, DWORD) { return kD3DOk; }
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, void*, DWORD*) { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) { return kD3DOk; }
    virtual HRESULT STDMETHODCALLTYPE GetContainer(REFIID riid, void** ppContainer);
    virtual HRESULT STDMETHODCALLTYPE GetDesc(D3D8SurfaceDesc* pDesc) {
        if (!pDesc) return kD3DErrInvalidCall;
        pDesc->Format = format_;
        pDesc->Type = D3DRTYPE_SURFACE;
        pDesc->Usage = usage_;
        pDesc->Pool = pool_;
        pDesc->Size = static_cast<UINT>(static_cast<std::size_t>(rowPitch_) * d3dfmt_cpu_row_count(format_, height_));
        pDesc->MultiSampleType = D3DMULTISAMPLE_NONE;
        pDesc->Width = width_;
        pDesc->Height = height_;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE LockRect(D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) {
        if (!pLockedRect) return kD3DErrInvalidCall;
        std::uint8_t* base = ensure_cpu_data();
        if (!base) return E_OUTOFMEMORY;
        std::size_t byteOffset = 0;
        if (pRect) {
            if (is_compressed_d3dfmt(format_)) {
                const UINT blockBytes = (format_ == D3DFMT_DXT1) ? 8u : 16u;
                byteOffset = static_cast<std::size_t>(pRect->top / 4) * rowPitch_ +
                             static_cast<std::size_t>(pRect->left / 4) * blockBytes;
            } else {
                const UINT bpp = d3dfmt_bpp(format_);
                byteOffset = static_cast<std::size_t>(pRect->top) * rowPitch_ +
                             static_cast<std::size_t>(pRect->left) * bpp;
            }
        }
        pLockedRect->Pitch = static_cast<INT>(rowPitch_);
        pLockedRect->pBits = base + byteOffset;
        lockedReadOnly_ = (Flags & D3DLOCK_READONLY) != 0;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE UnlockRect();

private:
    DX12DeviceWrapper* device_;
    Kind kind_;
    UINT width_;
    UINT height_;
    D3DFORMAT format_;
    DXGI_FORMAT dxgiFormat_;
    bool needsExpand_ = false;
    DWORD usage_;
    D3DPOOL pool_;
    ULONG refs_;

    ID3D12Resource* resource_ = nullptr;
    bool ownsResource_ = false;
    D3D12_RESOURCE_STATES state_ = D3D12_RESOURCE_STATE_COMMON;
    UINT rtvSlot_ = 0xFFFFFFFFu;
    UINT dsvSlot_ = 0xFFFFFFFFu;

    DX12TextureWrapper* parentTexture_ = nullptr;
    UINT mipLevel_ = 0u;

    PodVec<std::uint8_t> cpuData_;
    UINT rowPitch_ = 0u;
    bool cpuDirty_ = false;
    bool lockedReadOnly_ = false;
};

// ---------------------------------------------------------------------------
// IDirect3DTexture8 -> DX12 Texture2D + per-mip surface wrappers + SRV
// ---------------------------------------------------------------------------
class DX12TextureWrapper {
public:
    DX12TextureWrapper(DX12DeviceWrapper* dev, UINT width, UINT height, UINT levels,
                       DWORD usage, D3DFORMAT fmt, D3DPOOL pool,
                       ID3D12Resource* res, UINT srvCpuSlot)
        : device_(dev),
          width_(width),
          height_(height),
          levels_(levels),
          usage_(usage),
          format_(fmt),
          pool_(pool),
          resource_(res),
          srvCpuSlot_(srvCpuSlot),
          refs_(1) {
        dxgiFormat_ = d3dfmt_to_dxgi(fmt, &needsExpand_);
        for (UINT i = 0; i < levels_; ++i) {
            const UINT mw = (std::max)(1u, width_ >> i);
            const UINT mh = (std::max)(1u, height_ >> i);
            auto* surf = new DX12SurfaceWrapper(dev, DX12SurfaceWrapper::Kind::TextureMip,
                                                mw, mh, fmt, usage, pool);
            surf->set_texture_parent(this, i);
            if (resource_) {
                surf->set_resource(resource_, false, D3D12_RESOURCE_STATE_COMMON);
            }
            mips_.push_back(surf);
        }
    }

    ~DX12TextureWrapper();

    ID3D12Resource* resource() const { return resource_; }
    UINT srv_cpu_slot() const { return srvCpuSlot_; }
    D3D12_RESOURCE_STATES state() const { return state_; }
    void set_state(D3D12_RESOURCE_STATES s) { state_ = s; }
    UINT width() const { return width_; }
    UINT height() const { return height_; }
    UINT level_count() const { return levels_; }
    D3DFORMAT d3d_format() const { return format_; }
    DXGI_FORMAT dxgi_format() const { return dxgiFormat_; }
    bool needs_expand() const { return needsExpand_; }
    DX12SurfaceWrapper* mip_surface(UINT level) const {
        return level < mips_.size() ? mips_[level] : nullptr;
    }
    void mark_dirty() { anyDirty_ = true; }
    bool is_dirty() const { return anyDirty_; }
    void clear_dirty() { anyDirty_ = false; }

    // IUnknown + IDirect3DTexture8 vtable (exact D3D8 layout)
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) {
        if (!ppvObj) return E_POINTER;
        if (IsEqualGUID(riid, IID_IUnknown) || IsEqualGUID(riid, kIID_IDirect3DTexture8)) {
            *ppvObj = this;
            AddRef();
            return S_OK;
        }
        *ppvObj = nullptr;
        return E_NOINTERFACE;
    }
    virtual ULONG STDMETHODCALLTYPE AddRef() { return ++refs_; }
    virtual ULONG STDMETHODCALLTYPE Release() {
        const ULONG r = --refs_;
        if (r == 0) delete this;
        return r;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDevice(void** ppDevice);
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, const void*, DWORD, DWORD) { return kD3DOk; }
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, void*, DWORD*) { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) { return kD3DOk; }
    virtual DWORD STDMETHODCALLTYPE SetPriority(DWORD p) { const DWORD old = priority_; priority_ = p; return old; }
    virtual DWORD STDMETHODCALLTYPE GetPriority() { return priority_; }
    virtual void STDMETHODCALLTYPE PreLoad() {}
    virtual D3DRESOURCETYPE STDMETHODCALLTYPE GetType() { return D3DRTYPE_TEXTURE; }
    virtual DWORD STDMETHODCALLTYPE SetLOD(DWORD l) { const DWORD old = lod_; lod_ = l; return old; }
    virtual DWORD STDMETHODCALLTYPE GetLOD() { return lod_; }
    virtual DWORD STDMETHODCALLTYPE GetLevelCount() { return levels_; }
    virtual HRESULT STDMETHODCALLTYPE GetLevelDesc(UINT Level, D3D8SurfaceDesc* pDesc) {
        if (!pDesc || Level >= mips_.size()) return kD3DErrInvalidCall;
        return mips_[Level]->GetDesc(pDesc);
    }
    virtual HRESULT STDMETHODCALLTYPE GetSurfaceLevel(UINT Level, void** ppSurfaceLevel) {
        if (!ppSurfaceLevel || Level >= mips_.size()) return kD3DErrInvalidCall;
        mips_[Level]->AddRef();
        *ppSurfaceLevel = mips_[Level];
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE LockRect(UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) {
        if (Level >= mips_.size()) return kD3DErrInvalidCall;
        return mips_[Level]->LockRect(pLockedRect, pRect, Flags);
    }
    virtual HRESULT STDMETHODCALLTYPE UnlockRect(UINT Level) {
        if (Level >= mips_.size()) return kD3DErrInvalidCall;
        const HRESULT hr = mips_[Level]->UnlockRect();
        if (SUCCEEDED(hr)) {
            anyDirty_ = true;
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE AddDirtyRect(const RECT*) {
        anyDirty_ = true;
        return kD3DOk;
    }

private:
    DX12DeviceWrapper* device_;
    UINT width_;
    UINT height_;
    UINT levels_;
    DWORD usage_;
    D3DFORMAT format_;
    DXGI_FORMAT dxgiFormat_;
    bool needsExpand_ = false;
    D3DPOOL pool_;
    ID3D12Resource* resource_;
    UINT srvCpuSlot_;
    D3D12_RESOURCE_STATES state_ = D3D12_RESOURCE_STATE_COMMON;
    DWORD priority_ = 0u;
    DWORD lod_ = 0u;
    ULONG refs_;
    bool anyDirty_ = false;
    PodVec<DX12SurfaceWrapper*> mips_;
};

// ---------------------------------------------------------------------------
// IDirect3DVertexBuffer8 -> DX12 upload-backed vertex buffer
// ---------------------------------------------------------------------------
class DX12VertexBufferWrapper {
public:
    DX12VertexBufferWrapper(DX12DeviceWrapper* dev, UINT length, DWORD usage, DWORD fvf,
                            D3DPOOL pool, ID3D12Resource* res, void* mappedPtr)
        : device_(dev),
          length_(length),
          usage_(usage),
          fvf_(fvf),
          pool_(pool),
          dynamic_((usage & D3DUSAGE_DYNAMIC) != 0u),
          resource_(res),
          mapped_(static_cast<std::uint8_t*>(mappedPtr)),
          refs_(1) {
        if (dynamic_) {
            cpuShadow_.resize(length_);
        }
    }

    ~DX12VertexBufferWrapper();

    ID3D12Resource* resource() const { return resource_; }
    D3D12_GPU_VIRTUAL_ADDRESS gpu_address() const {
        return resource_ ? resource_->GetGPUVirtualAddress() : 0ull;
    }
    UINT length() const { return length_; }
    DWORD fvf() const { return fvf_; }
    bool is_dynamic() const { return dynamic_; }
    bool needs_dyn_snapshot() const { return dynamic_ || cpuShadowActive_; }
    bool has_cpu_shadow() const { return dynamic_ || cpuShadowActive_; }
    const std::uint8_t* cpu_ptr() const {
        return (dynamic_ || cpuShadowActive_) ? cpuShadow_.data() : mapped_;
    }
    void mark_drawn(UINT64 frameId) { lastDrawFrame_ = frameId; }
    UINT64 version() const { return version_; }
    bool try_reuse_snapshot(UINT64 frameId, UINT64 byteOff, UINT64 bytes, D3D12_GPU_VIRTUAL_ADDRESS& outAddr) const {
        if (snapFrame_ == frameId && snapVersion_ == version_ && snapBytes_ > 0ull &&
            byteOff >= snapByteOff_ && (byteOff + bytes) <= (snapByteOff_ + snapBytes_)) {
            outAddr = snapGpuAddr_ + (byteOff - snapByteOff_);
            return true;
        }
        return false;
    }
    void record_snapshot(UINT64 frameId, UINT64 byteOff, UINT64 bytes, D3D12_GPU_VIRTUAL_ADDRESS gpuAddr) {
        snapFrame_ = frameId;
        snapVersion_ = version_;
        snapByteOff_ = byteOff;
        snapBytes_ = bytes;
        snapGpuAddr_ = gpuAddr;
    }

    // IUnknown + IDirect3DVertexBuffer8 vtable (exact D3D8 layout)
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) {
        if (!ppvObj) return E_POINTER;
        if (IsEqualGUID(riid, IID_IUnknown) || IsEqualGUID(riid, kIID_IDirect3DVertexBuffer8)) {
            *ppvObj = this;
            AddRef();
            return S_OK;
        }
        *ppvObj = nullptr;
        return E_NOINTERFACE;
    }
    virtual ULONG STDMETHODCALLTYPE AddRef() { return ++refs_; }
    virtual ULONG STDMETHODCALLTYPE Release() {
        const ULONG r = --refs_;
        if (r == 0) delete this;
        return r;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDevice(void** ppDevice);
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, const void*, DWORD, DWORD) { return kD3DOk; }
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, void*, DWORD*) { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) { return kD3DOk; }
    virtual DWORD STDMETHODCALLTYPE SetPriority(DWORD p) { const DWORD old = priority_; priority_ = p; return old; }
    virtual DWORD STDMETHODCALLTYPE GetPriority() { return priority_; }
    virtual void STDMETHODCALLTYPE PreLoad() {}
    virtual D3DRESOURCETYPE STDMETHODCALLTYPE GetType() { return D3DRTYPE_VERTEXBUFFER; }
    virtual HRESULT STDMETHODCALLTYPE Lock(UINT OffsetToLock, UINT SizeToLock, BYTE** ppbData, DWORD Flags);
    virtual HRESULT STDMETHODCALLTYPE Unlock() { return kD3DOk; }
    virtual HRESULT STDMETHODCALLTYPE GetDesc(D3DVERTEXBUFFER_DESC* pDesc) {
        if (!pDesc) return kD3DErrInvalidCall;
        pDesc->Format = D3DFMT_VERTEXDATA;
        pDesc->Type = D3DRTYPE_VERTEXBUFFER;
        pDesc->Usage = usage_;
        pDesc->Pool = pool_;
        pDesc->Size = length_;
        pDesc->FVF = fvf_;
        return kD3DOk;
    }

private:
    DX12DeviceWrapper* device_;
    UINT length_;
    DWORD usage_;
    DWORD fvf_;
    D3DPOOL pool_;
    bool dynamic_;
    bool cpuShadowActive_ = false;
    UINT64 lastDrawFrame_ = 0ull;
    UINT64 version_ = 1ull;
    UINT64 snapFrame_ = 0ull;
    UINT64 snapVersion_ = 0ull;
    UINT64 snapByteOff_ = 0ull;
    UINT64 snapBytes_ = 0ull;
    D3D12_GPU_VIRTUAL_ADDRESS snapGpuAddr_ = 0ull;
    ID3D12Resource* resource_;
    std::uint8_t* mapped_;
    PodVec<std::uint8_t> cpuShadow_;
    DWORD priority_ = 0u;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3DIndexBuffer8 -> DX12 upload-backed index buffer
// ---------------------------------------------------------------------------
class DX12IndexBufferWrapper {
public:
    DX12IndexBufferWrapper(DX12DeviceWrapper* dev, UINT length, DWORD usage, D3DFORMAT fmt,
                           D3DPOOL pool, ID3D12Resource* res, void* mappedPtr)
        : device_(dev),
          length_(length),
          usage_(usage),
          format_(fmt),
          pool_(pool),
          dynamic_((usage & D3DUSAGE_DYNAMIC) != 0u),
          resource_(res),
          mapped_(static_cast<std::uint8_t*>(mappedPtr)),
          refs_(1) {
        if (dynamic_) {
            cpuShadow_.resize(length_);
        }
    }

    ~DX12IndexBufferWrapper();

    ID3D12Resource* resource() const { return resource_; }
    D3D12_GPU_VIRTUAL_ADDRESS gpu_address() const {
        return resource_ ? resource_->GetGPUVirtualAddress() : 0ull;
    }
    UINT length() const { return length_; }
    DXGI_FORMAT dxgi_index_format() const {
        return (format_ == D3DFMT_INDEX32) ? DXGI_FORMAT_R32_UINT : DXGI_FORMAT_R16_UINT;
    }
    bool is_dynamic() const { return dynamic_; }
    bool needs_dyn_snapshot() const { return dynamic_ || cpuShadowActive_; }
    bool has_cpu_shadow() const { return dynamic_ || cpuShadowActive_; }
    const std::uint8_t* cpu_ptr() const {
        return (dynamic_ || cpuShadowActive_) ? cpuShadow_.data() : mapped_;
    }
    void mark_drawn(UINT64 frameId) { lastDrawFrame_ = frameId; }
    UINT64 version() const { return version_; }
    bool try_reuse_snapshot(UINT64 frameId, UINT64 byteOff, UINT64 bytes, D3D12_GPU_VIRTUAL_ADDRESS& outAddr) const {
        if (snapFrame_ == frameId && snapVersion_ == version_ && snapBytes_ > 0ull &&
            byteOff >= snapByteOff_ && (byteOff + bytes) <= (snapByteOff_ + snapBytes_)) {
            outAddr = snapGpuAddr_ + (byteOff - snapByteOff_);
            return true;
        }
        return false;
    }
    void record_snapshot(UINT64 frameId, UINT64 byteOff, UINT64 bytes, D3D12_GPU_VIRTUAL_ADDRESS gpuAddr) {
        snapFrame_ = frameId;
        snapVersion_ = version_;
        snapByteOff_ = byteOff;
        snapBytes_ = bytes;
        snapGpuAddr_ = gpuAddr;
    }

    // IUnknown + IDirect3DIndexBuffer8 vtable (exact D3D8 layout)
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) {
        if (!ppvObj) return E_POINTER;
        if (IsEqualGUID(riid, IID_IUnknown) || IsEqualGUID(riid, kIID_IDirect3DIndexBuffer8)) {
            *ppvObj = this;
            AddRef();
            return S_OK;
        }
        *ppvObj = nullptr;
        return E_NOINTERFACE;
    }
    virtual ULONG STDMETHODCALLTYPE AddRef() { return ++refs_; }
    virtual ULONG STDMETHODCALLTYPE Release() {
        const ULONG r = --refs_;
        if (r == 0) delete this;
        return r;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDevice(void** ppDevice);
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, const void*, DWORD, DWORD) { return kD3DOk; }
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, void*, DWORD*) { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) { return kD3DOk; }
    virtual DWORD STDMETHODCALLTYPE SetPriority(DWORD p) { const DWORD old = priority_; priority_ = p; return old; }
    virtual DWORD STDMETHODCALLTYPE GetPriority() { return priority_; }
    virtual void STDMETHODCALLTYPE PreLoad() {}
    virtual D3DRESOURCETYPE STDMETHODCALLTYPE GetType() { return D3DRTYPE_INDEXBUFFER; }
    virtual HRESULT STDMETHODCALLTYPE Lock(UINT OffsetToLock, UINT SizeToLock, BYTE** ppbData, DWORD Flags);
    virtual HRESULT STDMETHODCALLTYPE Unlock() { return kD3DOk; }
    virtual HRESULT STDMETHODCALLTYPE GetDesc(D3DINDEXBUFFER_DESC* pDesc) {
        if (!pDesc) return kD3DErrInvalidCall;
        pDesc->Format = format_;
        pDesc->Type = D3DRTYPE_INDEXBUFFER;
        pDesc->Usage = usage_;
        pDesc->Pool = pool_;
        pDesc->Size = length_;
        return kD3DOk;
    }

private:
    DX12DeviceWrapper* device_;
    UINT length_;
    DWORD usage_;
    D3DFORMAT format_;
    D3DPOOL pool_;
    bool dynamic_;
    bool cpuShadowActive_ = false;
    UINT64 lastDrawFrame_ = 0ull;
    UINT64 version_ = 1ull;
    UINT64 snapFrame_ = 0ull;
    UINT64 snapVersion_ = 0ull;
    UINT64 snapByteOff_ = 0ull;
    UINT64 snapBytes_ = 0ull;
    D3D12_GPU_VIRTUAL_ADDRESS snapGpuAddr_ = 0ull;
    ID3D12Resource* resource_;
    std::uint8_t* mapped_;
    PodVec<std::uint8_t> cpuShadow_;
    DWORD priority_ = 0u;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3DSwapChain8 -> DX12 additional swapchain proxy (delegates to device)
// ---------------------------------------------------------------------------
class DX12SwapChainWrapper {
public:
    explicit DX12SwapChainWrapper(DX12DeviceWrapper* dev)
        : device_(dev), refs_(1) {}

    ~DX12SwapChainWrapper() = default;

    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) {
        if (!ppvObj) return E_POINTER;
        if (IsEqualGUID(riid, IID_IUnknown)) {
            *ppvObj = this;
            AddRef();
            return S_OK;
        }
        *ppvObj = nullptr;
        return E_NOINTERFACE;
    }
    virtual ULONG STDMETHODCALLTYPE AddRef() { return ++refs_; }
    virtual ULONG STDMETHODCALLTYPE Release() {
        const ULONG r = --refs_;
        if (r == 0) delete this;
        return r;
    }
    virtual HRESULT STDMETHODCALLTYPE Present(const RECT* pSourceRect, const RECT* pDestRect,
                                              HWND hDestWindowOverride, const RGNDATA* pDirtyRegion);
    virtual HRESULT STDMETHODCALLTYPE GetBackBuffer(UINT BackBuffer, D3DBACKBUFFER_TYPE Type, void** ppBackBuffer);

private:
    DX12DeviceWrapper* device_;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3DDevice8 -> Native Direct3D 12 Device, Command Queue, SwapChain,
// Descriptor Heaps, Upload Ring, PSO Cache & SM 6.0 DXIL Shaders
// ---------------------------------------------------------------------------
class DX12DeviceWrapper {
public:
    DX12DeviceWrapper(DX12ApiWrapper* api, UINT adapterOrdinal, D3DDEVTYPE devType,
                      HWND focusWindow, DWORD behaviorFlags, UINT64 dedicatedVram)
        : api_(api),
          adapterOrdinal_(adapterOrdinal),
          deviceType_(devType),
          focusWindow_(focusWindow),
          behaviorFlags_(behaviorFlags),
          dedicatedVram_(dedicatedVram),
          refs_(1),
          startTickMs_(GetTickCount64()) {
        init_default_state();
    }

    ~DX12DeviceWrapper();

    HRESULT initialize(IDXGIFactory4* factory, IDXGIAdapter1* adapter,
                       const D3D8PresentParameters& pp);

    ID3D12Device* d3d12_device() const { return device_; }
    bool is_recording() const { return cmdListOpen_; }
    UINT64 frame_counter() const { return frameCounter_; }
    void defer_release_resource(ID3D12Resource* res) {
        if (!res) return;
        deferredRelease_[frameIndex_].push_back(res);
    }
    void free_rtv_slot(UINT slot) { rtvAlloc_.free(slot); }
    void free_dsv_slot(UINT slot) { dsvAlloc_.free(slot); }
    void free_cpu_srv_slot(UINT slot) {
        if (slot != 0u && slot != 0xFFFFFFFFu) cpuSrvAlloc_.free(slot);
    }

    // -----------------------------------------------------------------------
    // IDirect3DDevice8 vtable: 0x00..0x08 IUnknown
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) {
        if (!ppvObj) return E_POINTER;
        if (IsEqualGUID(riid, IID_IUnknown)) {
            *ppvObj = this;
            AddRef();
            return S_OK;
        }
        *ppvObj = nullptr;
        return E_NOINTERFACE;
    }
    virtual ULONG STDMETHODCALLTYPE AddRef() { return ++refs_; }
    virtual ULONG STDMETHODCALLTYPE Release() {
        const ULONG r = --refs_;
        if (r == 0) delete this;
        return r;
    }

    // -----------------------------------------------------------------------
    // 0x0C..0x18 Cooperative level, VRAM, D3D parent
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE TestCooperativeLevel() {
        return device_ ? kD3DOk : E_FAIL;
    }
    virtual UINT STDMETHODCALLTYPE GetAvailableTextureMem() {
        // Exact 64-bit VRAM from DXGI_ADAPTER_DESC1, clamped to D3D8 UINT max.
        if (dedicatedVram_ > 0xFFFFFFFFull) {
            return 0xFFF00000u;
        }
        return dedicatedVram_ ? static_cast<UINT>(dedicatedVram_) : (512u * 1024u * 1024u);
    }
    virtual HRESULT STDMETHODCALLTYPE ResourceManagerDiscardBytes(DWORD) {
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDirect3D(void** ppD3D8);

    // -----------------------------------------------------------------------
    // 0x1C..0x30 Caps, display mode, creation params, cursor
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE GetDeviceCaps(D3D8Caps* pCaps) {
        if (!pCaps) return kD3DErrInvalidCall;
        populate_dx12_d3d8_caps(adapterOrdinal_, *pCaps);
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDisplayMode(D3DDISPLAYMODE* pMode) {
        if (!pMode) return kD3DErrInvalidCall;
        pMode->Width = backBufferWidth_;
        pMode->Height = backBufferHeight_;
        pMode->RefreshRate = 60u;
        pMode->Format = D3DFMT_X8R8G8B8;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS* pParameters) {
        if (!pParameters) return kD3DErrInvalidCall;
        pParameters->AdapterOrdinal = adapterOrdinal_;
        pParameters->DeviceType = deviceType_;
        pParameters->hFocusWindow = focusWindow_;
        pParameters->BehaviorFlags = behaviorFlags_;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE SetCursorProperties(UINT, UINT, void*) { return kD3DOk; }
    virtual void STDMETHODCALLTYPE SetCursorPosition(int, int, DWORD) {}
    virtual BOOL STDMETHODCALLTYPE ShowCursor(BOOL bShow) {
        const BOOL prev = cursorVisible_;
        cursorVisible_ = bShow;
        return prev;
    }

    // -----------------------------------------------------------------------
    // 0x34..0x4C SwapChain, Reset, Present, BackBuffer, Gamma
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE CreateAdditionalSwapChain(D3D8PresentParameters*, void** ppSwapChain) {
        if (!ppSwapChain) return kD3DErrInvalidCall;
        *ppSwapChain = new DX12SwapChainWrapper(this);
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE Reset(D3D8PresentParameters* pPP8) {
        if (!pPP8 || !swapChain_) return kD3DErrInvalidCall;
        flush_gpu();
        release_swapchain_targets();
        modernOpts_ = nr::graphics::get_cached_modern_gfx_options(true);

        const UINT w = (std::max)(1u, pPP8->BackBufferWidth);
        const UINT h = (std::max)(1u, pPP8->BackBufferHeight);
        if (!pPP8->Windowed && (pPP8->hDeviceWindow || focusWindow_)) {
            dxg_configure_borderless_fullscreen_window(
                pPP8->hDeviceWindow ? pPP8->hDeviceWindow : focusWindow_, nullptr);
        }

        const UINT flags = allowTearing_ ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0u;
        HRESULT hr = swapChain_->ResizeBuffers(kFrameCount, w, h, DXGI_FORMAT_B8G8R8A8_UNORM, flags);
        if (FAILED(hr)) return hr;

        backBufferWidth_ = w;
        backBufferHeight_ = h;
        presentParams_ = *pPP8;
        frameIndex_ = swapChain_->GetCurrentBackBufferIndex();

        hr = create_swapchain_targets(pPP8->EnableAutoDepthStencil != FALSE, pPP8->AutoDepthStencilFormat);
        if (SUCCEEDED(hr)) {
            viewport_.X = 0u;
            viewport_.Y = 0u;
            viewport_.Width = backBufferWidth_;
            viewport_.Height = backBufferHeight_;
            viewport_.MinZ = 0.0f;
            viewport_.MaxZ = 1.0f;
            mark_all_dirty();
        }
        return hr;
    }

    virtual HRESULT STDMETHODCALLTYPE Present(const RECT*, const RECT*, HWND, const RGNDATA*) {
        if (!swapChain_) return kD3DErrInvalidCall;
        if (!cmdListOpen_) {
            ensure_recording();
        }
        if (cmdListOpen_) {
            DX12SurfaceWrapper* bb = backBuffers_[frameIndex_];
            const bool needPostFx =
                ((modernOpts_.enableXeGTAO || modernOpts_.enableRealtimeReflections) &&
                 rendered3dThisFrame_ && !postFxDoneThisFrame_) ||
                (modernOpts_.enableSmaaT2x && any3dRenderedThisFrame_ && !smaaDoneThisFrame_);
            if (needPostFx && bb && bb->resource()) {
                run_modern_post_fx(bb, false);
            }
            if (bb && bb->resource()) {
                transition_resource(bb->resource(), bb->state(), D3D12_RESOURCE_STATE_PRESENT);
                bb->set_state(D3D12_RESOURCE_STATE_PRESENT);
            }
            cmdList_->Close();
            cmdListOpen_ = false;
            ID3D12CommandList* lists[] = {cmdList_};
            cmdQueue_->ExecuteCommandLists(1, lists);
        }

        // In D3D8, D3DPRESENT_INTERVAL_DEFAULT (0) in windowed mode (D3DSWAPEFFECT_COPY = 3)
        // means no VSync; only INTERVAL_ONE..FOUR or D3DSWAPEFFECT_COPY_VSYNC (4) requests VSync.
        const UINT interval = presentParams_.FullScreen_PresentationInterval;
        const bool vsync =
            (interval == D3DPRESENT_INTERVAL_ONE) ||
            (interval == D3DPRESENT_INTERVAL_TWO) ||
            (interval == D3DPRESENT_INTERVAL_THREE) ||
            (interval == D3DPRESENT_INTERVAL_FOUR) ||
            (presentParams_.SwapEffect == 4u /* D3DSWAPEFFECT_COPY_VSYNC */);
        const UINT syncInterval = vsync ? 1u : 0u;
        const UINT presentFlags = (!vsync && allowTearing_) ? DXGI_PRESENT_ALLOW_TEARING : 0u;
        const HRESULT hr = swapChain_->Present(syncInterval, presentFlags);

        const UINT64 fenceVal = ++nextFenceValue_;
        cmdQueue_->Signal(fence_, fenceVal);
        frameFenceValues_[frameIndex_] = fenceVal;
        ++frameCounter_;
        frameIndex_ = swapChain_->GetCurrentBackBufferIndex();
        if (modernOpts_.enableSmaaT2x) {
            if (smaaDoneThisFrame_) {
                smaaFrameIdx_ ^= 1u;
                frameCbDirty_ = true;
            } else {
                smaaHistoryValid_ = false;
            }
        }
        rendered3dThisFrame_ = false;
        any3dRenderedThisFrame_ = false;
        postFxDoneThisFrame_ = false;
        rtReflectDoneThisFrame_ = false;
        smaaDoneThisFrame_ = false;
        depthCopiedThisFrame_ = false;
        return hr;
    }

    virtual HRESULT STDMETHODCALLTYPE GetBackBuffer(UINT BackBuffer, D3DBACKBUFFER_TYPE, void** ppBackBuffer) {
        if (!ppBackBuffer) return kD3DErrInvalidCall;
        *ppBackBuffer = nullptr;
        const UINT idx = (BackBuffer == 0u) ? frameIndex_ : (BackBuffer % kFrameCount);
        if (!backBuffers_[idx]) return kD3DErrInvalidCall;
        backBuffers_[idx]->AddRef();
        *ppBackBuffer = backBuffers_[idx];
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetRasterStatus(D3DRASTER_STATUS* pRasterStatus) {
        if (!pRasterStatus) return kD3DErrInvalidCall;
        pRasterStatus->InVBlank = FALSE;
        pRasterStatus->ScanLine = 0u;
        return kD3DOk;
    }
    virtual void STDMETHODCALLTYPE SetGammaRamp(DWORD, const D3DGAMMARAMP* pRamp) {
        if (pRamp) gammaRamp_ = *pRamp;
    }
    virtual void STDMETHODCALLTYPE GetGammaRamp(D3DGAMMARAMP* pRamp) {
        if (pRamp) *pRamp = gammaRamp_;
    }

    // -----------------------------------------------------------------------
    // 0x50..0x78 Resource creation & surface transfers
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage,
                                                    D3DFORMAT Format, D3DPOOL Pool, void** ppTexture) {
        if (!ppTexture || !device_ || Width == 0u || Height == 0u) return kD3DErrInvalidCall;
        *ppTexture = nullptr;

        const UINT mipCount = compute_mip_count(Width, Height, Levels);
        const DXGI_FORMAT dxgiFmt = d3dfmt_to_dxgi(Format);

        D3D12_RESOURCE_DESC desc{};
        desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
        desc.Width = Width;
        desc.Height = Height;
        desc.DepthOrArraySize = 1u;
        desc.MipLevels = static_cast<UINT16>(mipCount);
        desc.Format = dxgiFmt;
        desc.SampleDesc.Count = 1u;
        desc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
        desc.Flags = (Usage & D3DUSAGE_RENDERTARGET) ? D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET
                                                    : D3D12_RESOURCE_FLAG_NONE;

        D3D12_HEAP_PROPERTIES heapProps{};
        heapProps.Type = D3D12_HEAP_TYPE_DEFAULT;

        D3D12_CLEAR_VALUE clearVal{};
        clearVal.Format = dxgiFmt;
        const D3D12_CLEAR_VALUE* pClear = (Usage & D3DUSAGE_RENDERTARGET) ? &clearVal : nullptr;

        ID3D12Resource* res = nullptr;
        HRESULT hr = device_->CreateCommittedResource(
            &heapProps, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON,
            pClear, IID_PPV_ARGS(&res));
        if (FAILED(hr) || !res) return hr;

        const UINT srvSlot = cpuSrvAlloc_.alloc();
        if (srvSlot == 0xFFFFFFFFu) {
            res->Release();
            return kD3DErrOutOfVideoMemory;
        }

        D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{};
        srvDesc.Format = dxgiFmt;
        srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
        srvDesc.Shader4ComponentMapping = d3dfmt_srv_component_mapping(Format);
        srvDesc.Texture2D.MipLevels = mipCount;
        device_->CreateShaderResourceView(res, &srvDesc, cpu_srv_handle(srvSlot));

        auto* tex = new DX12TextureWrapper(this, Width, Height, mipCount, Usage, Format, Pool, res, srvSlot);
        if (Usage & D3DUSAGE_RENDERTARGET) {
            const UINT rtvSlot = rtvAlloc_.alloc();
            if (rtvSlot != 0xFFFFFFFFu && tex->mip_surface(0)) {
                device_->CreateRenderTargetView(res, nullptr, rtv_handle(rtvSlot));
                tex->mip_surface(0)->set_rtv_slot(rtvSlot);
            }
        }
        *ppTexture = tex;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE CreateVolumeTexture(UINT, UINT, UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, void**) {
        return E_NOTIMPL;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateCubeTexture(UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, void**) {
        return E_NOTIMPL;
    }

    virtual HRESULT STDMETHODCALLTYPE CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, void** ppVB) {
        if (!ppVB || !device_ || Length == 0u) return kD3DErrInvalidCall;
        *ppVB = nullptr;
        ID3D12Resource* res = nullptr;
        void* mapped = nullptr;
        if ((Usage & D3DUSAGE_DYNAMIC) == 0u) {
            HRESULT hr = create_upload_buffer(Length, &res, &mapped);
            if (FAILED(hr)) return hr;
        }
        *ppVB = new DX12VertexBufferWrapper(this, Length, Usage, FVF, Pool, res, mapped);
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, void** ppIB) {
        if (!ppIB || !device_ || Length == 0u) return kD3DErrInvalidCall;
        *ppIB = nullptr;
        ID3D12Resource* res = nullptr;
        void* mapped = nullptr;
        if ((Usage & D3DUSAGE_DYNAMIC) == 0u) {
            HRESULT hr = create_upload_buffer(Length, &res, &mapped);
            if (FAILED(hr)) return hr;
        }
        *ppIB = new DX12IndexBufferWrapper(this, Length, Usage, Format, Pool, res, mapped);
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format,
                                                         D3DMULTISAMPLE_TYPE, BOOL, void** ppSurface) {
        if (!ppSurface || !device_ || Width == 0u || Height == 0u) return kD3DErrInvalidCall;
        *ppSurface = nullptr;
        const DXGI_FORMAT dxgiFmt = d3dfmt_to_dxgi(Format);

        D3D12_RESOURCE_DESC desc{};
        desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
        desc.Width = Width;
        desc.Height = Height;
        desc.DepthOrArraySize = 1u;
        desc.MipLevels = 1u;
        desc.Format = dxgiFmt;
        desc.SampleDesc.Count = 1u;
        desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

        D3D12_HEAP_PROPERTIES heapProps{};
        heapProps.Type = D3D12_HEAP_TYPE_DEFAULT;
        D3D12_CLEAR_VALUE clearVal{};
        clearVal.Format = dxgiFmt;

        ID3D12Resource* res = nullptr;
        HRESULT hr = device_->CreateCommittedResource(
            &heapProps, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_RENDER_TARGET,
            &clearVal, IID_PPV_ARGS(&res));
        if (FAILED(hr) || !res) return hr;

        const UINT rtvSlot = rtvAlloc_.alloc();
        if (rtvSlot == 0xFFFFFFFFu) {
            res->Release();
            return kD3DErrOutOfVideoMemory;
        }
        device_->CreateRenderTargetView(res, nullptr, rtv_handle(rtvSlot));

        auto* surf = new DX12SurfaceWrapper(this, DX12SurfaceWrapper::Kind::RenderTarget,
                                            Width, Height, Format, D3DUSAGE_RENDERTARGET, D3DPOOL_DEFAULT);
        surf->set_resource(res, true, D3D12_RESOURCE_STATE_RENDER_TARGET);
        surf->set_rtv_slot(rtvSlot);
        *ppSurface = surf;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format,
                                                                D3DMULTISAMPLE_TYPE, void** ppSurface) {
        if (!ppSurface || !device_ || Width == 0u || Height == 0u) return kD3DErrInvalidCall;
        *ppSurface = nullptr;
        const DXGI_FORMAT dxgiFmt = d3dfmt_to_dxgi(Format);

        D3D12_RESOURCE_DESC desc{};
        desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
        desc.Width = Width;
        desc.Height = Height;
        desc.DepthOrArraySize = 1u;
        desc.MipLevels = 1u;
        desc.Format = dxgiFmt;
        desc.SampleDesc.Count = 1u;
        desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

        D3D12_HEAP_PROPERTIES heapProps{};
        heapProps.Type = D3D12_HEAP_TYPE_DEFAULT;
        D3D12_CLEAR_VALUE clearVal{};
        clearVal.Format = dxgiFmt;
        clearVal.DepthStencil.Depth = 1.0f;
        clearVal.DepthStencil.Stencil = 0u;

        ID3D12Resource* res = nullptr;
        HRESULT hr = device_->CreateCommittedResource(
            &heapProps, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_DEPTH_WRITE,
            &clearVal, IID_PPV_ARGS(&res));
        if (FAILED(hr) || !res) return hr;

        const UINT dsvSlot = dsvAlloc_.alloc();
        if (dsvSlot == 0xFFFFFFFFu) {
            res->Release();
            return kD3DErrOutOfVideoMemory;
        }
        device_->CreateDepthStencilView(res, nullptr, dsv_handle(dsvSlot));

        auto* surf = new DX12SurfaceWrapper(this, DX12SurfaceWrapper::Kind::DepthStencil,
                                            Width, Height, Format, D3DUSAGE_DEPTHSTENCIL, D3DPOOL_DEFAULT);
        surf->set_resource(res, true, D3D12_RESOURCE_STATE_DEPTH_WRITE);
        surf->set_dsv_slot(dsvSlot);
        *ppSurface = surf;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE CreateImageSurface(UINT Width, UINT Height, D3DFORMAT Format, void** ppSurface) {
        if (!ppSurface || Width == 0u || Height == 0u) return kD3DErrInvalidCall;
        auto* surf = new DX12SurfaceWrapper(this, DX12SurfaceWrapper::Kind::OffscreenImage,
                                            Width, Height, Format, 0u, D3DPOOL_SYSTEMMEM);
        surf->ensure_cpu_data();
        *ppSurface = surf;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE CopyRects(void* pSourceSurface, const RECT* pSourceRectsArray, UINT cRects,
                                                void* pDestinationSurface, const POINT* pDestPointsArray) {
        auto* src = static_cast<DX12SurfaceWrapper*>(pSourceSurface);
        auto* dst = static_cast<DX12SurfaceWrapper*>(pDestinationSurface);
        if (!src || !dst) return kD3DErrInvalidCall;

        const UINT count = (cRects == 0u || !pSourceRectsArray) ? 1u : cRects;

        // GPU-to-GPU copy (handles **dynlight %d** dynamic shadow atlas RT -> Texture updates!)
        if (src->resource() && dst->resource() && src->dxgi_format() == dst->dxgi_format() && !src->cpu_dirty()) {
            if (src->resource() == dst->resource() && src->mip_level() == dst->mip_level()) {
                dst->set_cpu_dirty(false);
                return kD3DOk;
            }
            ensure_recording();
            D3D12_RESOURCE_STATES srcOld = src->parent_texture() ? src->parent_texture()->state() : src->state();
            D3D12_RESOURCE_STATES dstOld = dst->parent_texture() ? dst->parent_texture()->state() : dst->state();
            if (src->resource() != dst->resource()) {
                transition_resource(src->resource(), srcOld, D3D12_RESOURCE_STATE_COPY_SOURCE);
                transition_resource(dst->resource(), dstOld, D3D12_RESOURCE_STATE_COPY_DEST);
            }
            for (UINT i = 0; i < count; ++i) {
                RECT sr = (cRects == 0u || !pSourceRectsArray)
                              ? RECT{0, 0, static_cast<LONG>(src->width()), static_cast<LONG>(src->height())}
                              : pSourceRectsArray[i];
                POINT dp = pDestPointsArray ? pDestPointsArray[i] : POINT{0, 0};

                const LONG sx0 = (std::max)(0L, (std::min)(sr.left, static_cast<LONG>(src->width())));
                const LONG sy0 = (std::max)(0L, (std::min)(sr.top, static_cast<LONG>(src->height())));
                const LONG sx1 = (std::max)(sx0, (std::min)(sr.right, static_cast<LONG>(src->width())));
                const LONG sy1 = (std::max)(sy0, (std::min)(sr.bottom, static_cast<LONG>(src->height())));
                const LONG dx0 = (std::max)(0L, dp.x);
                const LONG dy0 = (std::max)(0L, dp.y);
                if (dx0 >= static_cast<LONG>(dst->width()) || dy0 >= static_cast<LONG>(dst->height())) continue;
                const LONG copyW = (std::min)(sx1 - sx0, static_cast<LONG>(dst->width()) - dx0);
                const LONG copyH = (std::min)(sy1 - sy0, static_cast<LONG>(dst->height()) - dy0);
                if (copyW <= 0 || copyH <= 0) continue;

                D3D12_TEXTURE_COPY_LOCATION srcLoc{};
                srcLoc.pResource = src->resource();
                srcLoc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
                srcLoc.SubresourceIndex = src->mip_level();

                D3D12_TEXTURE_COPY_LOCATION dstLoc{};
                dstLoc.pResource = dst->resource();
                dstLoc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
                dstLoc.SubresourceIndex = dst->mip_level();

                D3D12_BOX box{};
                box.left = static_cast<UINT>(sx0);
                box.top = static_cast<UINT>(sy0);
                box.front = 0u;
                box.right = static_cast<UINT>(sx0 + copyW);
                box.bottom = static_cast<UINT>(sy0 + copyH);
                box.back = 1u;
                cmdList_->CopyTextureRegion(&dstLoc, static_cast<UINT>(dx0), static_cast<UINT>(dy0), 0u, &srcLoc, &box);
            }
            if (src->resource() != dst->resource()) {
                D3D12_RESOURCE_STATES srcRestore = src->parent_texture()
                                                       ? D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE
                                                       : srcOld;
                D3D12_RESOURCE_STATES dstRestore = dst->parent_texture()
                                                       ? D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE
                                                       : dstOld;
                transition_resource(src->resource(), D3D12_RESOURCE_STATE_COPY_SOURCE, srcRestore);
                transition_resource(dst->resource(), D3D12_RESOURCE_STATE_COPY_DEST, dstRestore);
                if (src->parent_texture()) src->parent_texture()->set_state(srcRestore);
                else src->set_state(srcRestore);
                if (dst->parent_texture()) dst->parent_texture()->set_state(dstRestore);
                else dst->set_state(dstRestore);
            }
            dst->set_cpu_dirty(false);
            if (dst->parent_texture()) {
                bool anyOtherDirty = false;
                const UINT mips = dst->parent_texture()->level_count();
                for (UINT m = 0u; m < mips; ++m) {
                    DX12SurfaceWrapper* ms = dst->parent_texture()->mip_surface(m);
                    if (ms && ms->cpu_dirty()) {
                        anyOtherDirty = true;
                        break;
                    }
                }
                if (!anyOtherDirty) {
                    dst->parent_texture()->clear_dirty();
                }
            }
            return kD3DOk;
        }

        // CPU staging copy (offscreen image -> texture mip, or CPU-to-CPU surface copy).
        const std::uint8_t* srcBits = src->ensure_cpu_data();
        std::uint8_t* dstBits = dst->ensure_cpu_data();
        if (!srcBits || !dstBits) return E_OUTOFMEMORY;

        for (UINT i = 0; i < count; ++i) {
            RECT sr = (cRects == 0u || !pSourceRectsArray)
                          ? RECT{0, 0, static_cast<LONG>(src->width()), static_cast<LONG>(src->height())}
                          : pSourceRectsArray[i];
            POINT dp = pDestPointsArray ? pDestPointsArray[i] : POINT{0, 0};
            const LONG w = sr.right - sr.left;
            const LONG h = sr.bottom - sr.top;
            if (w <= 0 || h <= 0) continue;

            if (is_compressed_d3dfmt(src->d3d_format())) {
                const UINT blockBytes = (src->d3d_format() == D3DFMT_DXT1) ? 8u : 16u;
                const LONG rows = (std::max)(1L, (h + 3) / 4);
                const std::size_t rowBytes = static_cast<std::size_t>((std::max)(1L, (w + 3) / 4)) * blockBytes;
                if (sr.left == 0 && dp.x == 0 && rowBytes == src->row_pitch() && src->row_pitch() == dst->row_pitch()) {
                    const std::size_t sOff = static_cast<std::size_t>(sr.top / 4) * src->row_pitch();
                    const std::size_t dOff = static_cast<std::size_t>(dp.y / 4) * dst->row_pitch();
                    std::memcpy(dstBits + dOff, srcBits + sOff, static_cast<std::size_t>(rows) * rowBytes);
                } else {
                    for (LONG r = 0; r < rows; ++r) {
                        const std::size_t sOff = static_cast<std::size_t>(sr.top / 4 + r) * src->row_pitch() +
                                                 static_cast<std::size_t>(sr.left / 4) * blockBytes;
                        const std::size_t dOff = static_cast<std::size_t>(dp.y / 4 + r) * dst->row_pitch() +
                                                 static_cast<std::size_t>(dp.x / 4) * blockBytes;
                        std::memcpy(dstBits + dOff, srcBits + sOff, rowBytes);
                    }
                }
            } else {
                const UINT bpp = d3dfmt_bpp(src->d3d_format());
                const std::size_t rowBytes = static_cast<std::size_t>(w) * bpp;
                if (sr.left == 0 && dp.x == 0 && rowBytes == src->row_pitch() && src->row_pitch() == dst->row_pitch()) {
                    const std::size_t sOff = static_cast<std::size_t>(sr.top) * src->row_pitch();
                    const std::size_t dOff = static_cast<std::size_t>(dp.y) * dst->row_pitch();
                    std::memcpy(dstBits + dOff, srcBits + sOff, static_cast<std::size_t>(h) * rowBytes);
                } else {
                    for (LONG y = 0; y < h; ++y) {
                        const std::size_t sOff = static_cast<std::size_t>(sr.top + y) * src->row_pitch() +
                                                 static_cast<std::size_t>(sr.left) * bpp;
                        const std::size_t dOff = static_cast<std::size_t>(dp.y + y) * dst->row_pitch() +
                                                 static_cast<std::size_t>(dp.x) * bpp;
                        std::memcpy(dstBits + dOff, srcBits + sOff, rowBytes);
                    }
                }
            }
        }
        dst->set_cpu_dirty(true);
        if (dst->parent_texture()) {
            dst->parent_texture()->mark_dirty();
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE UpdateTexture(void* pSourceTexture, void* pDestinationTexture) {
        auto* src = static_cast<DX12TextureWrapper*>(pSourceTexture);
        auto* dst = static_cast<DX12TextureWrapper*>(pDestinationTexture);
        if (!src || !dst) return kD3DErrInvalidCall;
        const UINT levels = (std::min)(src->level_count(), dst->level_count());
        for (UINT i = 0; i < levels; ++i) {
            CopyRects(src->mip_surface(i), nullptr, 0u, dst->mip_surface(i), nullptr);
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetFrontBuffer(void*) {
        return kD3DOk;
    }

    // -----------------------------------------------------------------------
    // 0x7C..0xA4 Render targets, scene, clear, transforms, viewport
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE SetRenderTarget(void* pRenderTarget, void* pNewZStencil) {
        bool rtChanged = false;
        if (pRenderTarget) {
            auto* rt = static_cast<DX12SurfaceWrapper*>(pRenderTarget);
            if (rt->kind() == DX12SurfaceWrapper::Kind::SwapChainBackBuffer) {
                if (currentRt_) {
                    currentRt_->Release();
                    currentRt_ = nullptr;
                    rtChanged = true;
                }
            } else if (currentRt_ != rt) {
                rt->AddRef();
                if (currentRt_) currentRt_->Release();
                currentRt_ = rt;
                rtChanged = true;
            }
        }
        bool dsChanged = false;
        auto* ds = static_cast<DX12SurfaceWrapper*>(pNewZStencil);
        if (currentDs_ != ds) {
            if (ds) ds->AddRef();
            if (currentDs_) currentDs_->Release();
            currentDs_ = ds;
            dsChanged = true;
        }
        depthIs16Bit_ = (currentDs_ != nullptr &&
                         (currentDs_->d3d_format() == D3DFMT_D16 ||
                          currentDs_->d3d_format() == D3DFMT_D16_LOCKABLE));
        if (pRenderTarget) {
            DX12SurfaceWrapper* target = active_rt();
            if (target) {
                viewport_.X = 0u;
                viewport_.Y = 0u;
                viewport_.Width = target->width();
                viewport_.Height = target->height();
                viewport_.MinZ = 0.0f;
                viewport_.MaxZ = 1.0f;
                viewportDirty_ = true;
                frameCbDirty_ = true;
            }
        }
        if (rtChanged || dsChanged) {
            psoDirty_ = true;
            if (rtChanged) {
                texDirty_ = true;
                viewportDirty_ = true;
                frameCbDirty_ = true;
            }
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetRenderTarget(void** ppRenderTarget) {
        if (!ppRenderTarget) return kD3DErrInvalidCall;
        DX12SurfaceWrapper* rt = active_rt();
        if (!rt) {
            *ppRenderTarget = nullptr;
            return kD3DErrInvalidCall;
        }
        rt->AddRef();
        *ppRenderTarget = rt;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetDepthStencilSurface(void** ppZStencilSurface) {
        if (!ppZStencilSurface) return kD3DErrInvalidCall;
        if (!currentDs_) {
            *ppZStencilSurface = nullptr;
            return kD3DErrNotAvailable;
        }
        currentDs_->AddRef();
        *ppZStencilSurface = currentDs_;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE BeginScene() {
        ensure_recording();
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE EndScene() {
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE Clear(DWORD Count, const D3DRECT* pRects, DWORD Flags,
                                            D3DCOLOR Color, float Z, DWORD Stencil) {
        ensure_recording();
        if (!cmdListOpen_) return E_FAIL;

        DX12SurfaceWrapper* rt = active_rt();

        // Cockpit Z-clear wipes 3D world depth before cockpit rendering (draw_primary_final).
        // Run XeGTAO (and once-per-frame RT Reflections) on the 3D world BEFORE clearing Z,
        // then reset frame flags so the cockpit gets its own XeGTAO pass before 2D HUD.
        if ((modernOpts_.enableXeGTAO || modernOpts_.enableRealtimeReflections) &&
            (Flags & kD3DClearZBuffer) != 0u &&
            currentRt_ == nullptr && rendered3dThisFrame_ && !postFxDoneThisFrame_ &&
            Count == 0u &&
            (viewport_.Width == 0u || viewport_.Width >= backBufferWidth_ / 2u) &&
            (viewport_.Height == 0u || viewport_.Height >= backBufferHeight_ / 2u) &&
            rt && rt->resource()) {
            run_modern_post_fx(rt, true);
            rendered3dThisFrame_ = false;
            postFxDoneThisFrame_ = false;
            depthCopiedThisFrame_ = false;
        }

        D3D12_RECT stackRects[16];
        PodVec<D3D12_RECT> heapRects;
        UINT numRects = 0u;
        bool hasRectConstraint = false;
        auto push_rect = [&](const D3D12_RECT& r) {
            if (numRects < 16u && heapRects.empty()) {
                stackRects[numRects++] = r;
            } else {
                if (heapRects.empty()) {
                    for (UINT i = 0; i < numRects; ++i) heapRects.push_back(stackRects[i]);
                }
                heapRects.push_back(r);
                numRects = static_cast<UINT>(heapRects.size());
            }
        };
        if (Count > 0u && pRects) {
            hasRectConstraint = true;
            for (DWORD i = 0; i < Count; ++i) {
                D3D12_RECT r{pRects[i].x1, pRects[i].y1, pRects[i].x2, pRects[i].y2};
                if (rt) {
                    r.left = (std::max)(0L, r.left);
                    r.top = (std::max)(0L, r.top);
                    r.right = (std::min)(static_cast<LONG>(rt->width()), r.right);
                    r.bottom = (std::min)(static_cast<LONG>(rt->height()), r.bottom);
                }
                if (r.right > r.left && r.bottom > r.top) {
                    push_rect(r);
                }
            }
        } else if (rt && (viewport_.X != 0u || viewport_.Y != 0u ||
                          (viewport_.Width > 0u && viewport_.Width < rt->width()) ||
                          (viewport_.Height > 0u && viewport_.Height < rt->height()))) {
            hasRectConstraint = true;
            const UINT effW = viewport_.Width > 0u ? viewport_.Width : rt->width();
            const UINT effH = viewport_.Height > 0u ? viewport_.Height : rt->height();
            D3D12_RECT vr{
                (std::max)(0L, static_cast<LONG>(viewport_.X)),
                (std::max)(0L, static_cast<LONG>(viewport_.Y)),
                (std::min)(static_cast<LONG>(rt->width()), static_cast<LONG>(viewport_.X + effW)),
                (std::min)(static_cast<LONG>(rt->height()), static_cast<LONG>(viewport_.Y + effH))
            };
            if (vr.right > vr.left && vr.bottom > vr.top) {
                push_rect(vr);
            }
        }
        if (hasRectConstraint && numRects == 0u) {
            return kD3DOk;
        }
        const D3D12_RECT* pD12Rects = numRects ? (heapRects.empty() ? stackRects : heapRects.data()) : nullptr;

        if (Flags & kD3DClearTarget) {
            if (rt && rt->resource() && rt->rtv_slot() != 0xFFFFFFFFu) {
                transition_surface_for_rtv(rt);
                float rgba[4];
                color_u32_to_float4(Color, rgba);
                cmdList_->ClearRenderTargetView(rtv_handle(rt->rtv_slot()), rgba, numRects, pD12Rects);
            }
        }
        if ((Flags & (kD3DClearZBuffer | kD3DClearStencil)) && currentDs_ &&
            currentDs_->resource() && currentDs_->dsv_slot() != 0xFFFFFFFFu) {
            D3D12_CLEAR_FLAGS dsvFlags = static_cast<D3D12_CLEAR_FLAGS>(0);
            if (Flags & kD3DClearZBuffer) dsvFlags |= D3D12_CLEAR_FLAG_DEPTH;
            if ((Flags & kD3DClearStencil) && currentDs_->dxgi_format() == DXGI_FORMAT_D24_UNORM_S8_UINT) {
                dsvFlags |= D3D12_CLEAR_FLAG_STENCIL;
            }
            if (dsvFlags != 0) {
                D3D12_RECT stackDsvRects[16];
                PodVec<D3D12_RECT> heapDsvRects;
                UINT numDsvRects = 0u;
                for (UINT i = 0; i < numRects; ++i) {
                    D3D12_RECT dr = pD12Rects[i];
                    dr.right = (std::min)(dr.right, static_cast<LONG>(currentDs_->width()));
                    dr.bottom = (std::min)(dr.bottom, static_cast<LONG>(currentDs_->height()));
                    if (dr.right > dr.left && dr.bottom > dr.top) {
                        if (numDsvRects < 16u && heapDsvRects.empty()) {
                            stackDsvRects[numDsvRects++] = dr;
                        } else {
                            if (heapDsvRects.empty()) {
                                for (UINT j = 0; j < numDsvRects; ++j) heapDsvRects.push_back(stackDsvRects[j]);
                            }
                            heapDsvRects.push_back(dr);
                            numDsvRects = static_cast<UINT>(heapDsvRects.size());
                        }
                    }
                }
                const D3D12_RECT* pDsvRects = numDsvRects ? (heapDsvRects.empty() ? stackDsvRects : heapDsvRects.data()) : nullptr;
                if (numRects == 0u || numDsvRects > 0u) {
                    cmdList_->ClearDepthStencilView(
                        dsv_handle(currentDs_->dsv_slot()), dsvFlags, Z,
                        static_cast<UINT8>(Stencil & 0xFFu), numDsvRects, pDsvRects);
                }
            }
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) {
        if (!pMatrix) return kD3DErrInvalidCall;
        if (recordingSb_) {
            if (State == D3DTS_WORLD) { recordingSb_->hasWorld = true; std::memcpy(recordingSb_->world, pMatrix, 64); }
            else if (State == D3DTS_VIEW) { recordingSb_->hasView = true; std::memcpy(recordingSb_->view, pMatrix, 64); }
            else if (State == D3DTS_PROJECTION) { recordingSb_->hasProj = true; std::memcpy(recordingSb_->proj, pMatrix, 64); }
            return kD3DOk;
        }
        if (State == D3DTS_WORLD) {
            if (std::memcmp(matWorld_, pMatrix, 64) != 0) {
                std::memcpy(matWorld_, pMatrix, 64);
                frameCbDirty_ = true;
            }
        } else if (State == D3DTS_VIEW) {
            if (std::memcmp(matView_, pMatrix, 64) != 0) {
                std::memcpy(matView_, pMatrix, 64);
                frameCbDirty_ = true;
                viewProjDirty_ = true;
            }
        } else if (State == D3DTS_PROJECTION) {
            if (std::memcmp(matProj_, pMatrix, 64) != 0) {
                std::memcpy(matProj_, pMatrix, 64);
                frameCbDirty_ = true;
                viewProjDirty_ = true;
            }
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix) {
        if (!pMatrix) return kD3DErrInvalidCall;
        if (State == D3DTS_WORLD) std::memcpy(pMatrix, matWorld_, 64);
        else if (State == D3DTS_VIEW) std::memcpy(pMatrix, matView_, 64);
        else if (State == D3DTS_PROJECTION) std::memcpy(pMatrix, matProj_, 64);
        else mat_identity(reinterpret_cast<float*>(pMatrix));
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE MultiplyTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) {
        if (!pMatrix) return kD3DErrInvalidCall;
        const auto* m = reinterpret_cast<const float*>(pMatrix);
        if (State == D3DTS_WORLD) {
            mat_mul(m, matWorld_, matWorld_);
            frameCbDirty_ = true;
        } else if (State == D3DTS_VIEW) {
            mat_mul(m, matView_, matView_);
            frameCbDirty_ = true;
            viewProjDirty_ = true;
        } else if (State == D3DTS_PROJECTION) {
            mat_mul(m, matProj_, matProj_);
            frameCbDirty_ = true;
            viewProjDirty_ = true;
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE SetViewport(const D3DVIEWPORT9* pViewport) {
        if (!pViewport) return kD3DErrInvalidCall;
        if (recordingSb_) {
            recordingSb_->hasViewport = true;
            recordingSb_->viewport = *pViewport;
        } else if (std::memcmp(&viewport_, pViewport, sizeof(viewport_)) != 0) {
            viewport_ = *pViewport;
            viewportDirty_ = true;
            frameCbDirty_ = true;
        }
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetViewport(D3DVIEWPORT9* pViewport) {
        if (!pViewport) return kD3DErrInvalidCall;
        *pViewport = viewport_;
        return kD3DOk;
    }

    // -----------------------------------------------------------------------
    // 0xA8..0xCC Material, lights, clip planes, render states
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE SetMaterial(const D3DMATERIAL9* pMaterial) {
        if (!pMaterial) return kD3DErrInvalidCall;
        if (std::memcmp(&material_, pMaterial, sizeof(material_)) != 0) {
            material_ = *pMaterial;
            lightCbDirty_ = true;
        }
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetMaterial(D3DMATERIAL9* pMaterial) {
        if (!pMaterial) return kD3DErrInvalidCall;
        *pMaterial = material_;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE SetLight(DWORD Index, const D3DLIGHT9* pLight) {
        if (!pLight || Index >= 8u) return kD3DErrInvalidCall;
        if (std::memcmp(&lights_[Index], pLight, sizeof(D3DLIGHT9)) != 0) {
            lights_[Index] = *pLight;
            lightCbDirty_ = true;
        }
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetLight(DWORD Index, D3DLIGHT9* pLight) {
        if (!pLight || Index >= 8u) return kD3DErrInvalidCall;
        *pLight = lights_[Index];
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE LightEnable(DWORD Index, BOOL Enable) {
        if (Index >= 8u) return kD3DErrInvalidCall;
        const bool en = (Enable != FALSE);
        if (lightEnabled_[Index] != en) {
            lightEnabled_[Index] = en;
            lightCbDirty_ = true;
        }
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetLightEnable(DWORD Index, BOOL* pEnable) {
        if (!pEnable || Index >= 8u) return kD3DErrInvalidCall;
        *pEnable = lightEnabled_[Index] ? TRUE : FALSE;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE SetClipPlane(DWORD Index, const float* pPlane) {
        if (!pPlane || Index >= 6u) return kD3DErrInvalidCall;
        std::memcpy(clipPlanes_[Index], pPlane, 4 * sizeof(float));
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetClipPlane(DWORD Index, float* pPlane) {
        if (!pPlane || Index >= 6u) return kD3DErrInvalidCall;
        std::memcpy(pPlane, clipPlanes_[Index], 4 * sizeof(float));
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE SetRenderState(DWORD State, DWORD Value) {
        if (State < 210u) {
            if (recordingSb_) {
                recordingSb_->hasRs[State] = true;
                recordingSb_->rs[State] = Value;
            } else if (renderStates_[State] != Value) {
                renderStates_[State] = Value;
                switch (State) {
                case D3DRS_ALPHABLENDENABLE:
                case D3DRS_ZWRITEENABLE:
                case D3DRS_DESTBLEND:
                case D3DRS_ZENABLE:
                case D3DRS_SRCBLEND:
                    psoDirty_ = true;
                    shaderDirty_ = true;
                    break;
                case D3DRS_BLENDOP:
                case D3DRS_COLORWRITEENABLE:
                case D3DRS_CULLMODE:
                case D3DRS_FILLMODE:
                case D3DRS_ZFUNC:
                case D3DRS_STENCILENABLE:
                case D3DRS_STENCILMASK:
                case D3DRS_STENCILWRITEMASK:
                case D3DRS_STENCILFAIL:
                case D3DRS_STENCILZFAIL:
                case D3DRS_STENCILPASS:
                case D3DRS_STENCILFUNC:
                case 47u: // D3DRS_ZBIAS
                    psoDirty_ = true;
                    break;
                case D3DRS_FOGENABLE:
                case D3DRS_FOGTABLEMODE:
                case D3DRS_FOGVERTEXMODE:
                case D3DRS_FOGSTART:
                case D3DRS_FOGEND:
                case D3DRS_FOGDENSITY:
                case D3DRS_FOGCOLOR:
                    frameCbDirty_ = true;
                    break;
                case D3DRS_LIGHTING:
                case D3DRS_AMBIENT:
                case D3DRS_ALPHATESTENABLE:
                case D3DRS_ALPHAFUNC:
                case D3DRS_ALPHAREF:
                    lightCbDirty_ = true;
                    break;
                case D3DRS_TEXTUREFACTOR:
                    lightCbDirty_ = true;
                    effectCbDirty_ = true;
                    break;
                default:
                    break;
                }
            }
        }
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetRenderState(DWORD State, DWORD* pValue) {
        if (!pValue) return kD3DErrInvalidCall;
        *pValue = (State < 210u) ? renderStates_[State] : 0u;
        return kD3DOk;
    }

    // -----------------------------------------------------------------------
    // 0xD0..0xE4 State blocks (D3D8 DWORD tokens)
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE BeginStateBlock() {
        if (recordingSb_) return kD3DErrInvalidCall;
        recordingSb_ = new StateBlockEntry();
        recordingSb_->alive = true;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE EndStateBlock(DWORD* pToken) {
        if (!pToken || !recordingSb_) return kD3DErrInvalidCall;
        *pToken = alloc_state_block(recordingSb_);
        recordingSb_ = nullptr;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE ApplyStateBlock(DWORD Token) {
        StateBlockEntry* sb = get_state_block(Token);
        if (!sb) return kD3DErrInvalidCall;
        for (DWORD i = 0; i < 210u; ++i) {
            if (sb->hasRs[i]) renderStates_[i] = sb->rs[i];
        }
        for (DWORD s = 0; s < 8u; ++s) {
            for (DWORD t = 0; t < 32u; ++t) {
                if (sb->hasTss[s][t]) tss_[s][t] = sb->tss[s][t];
            }
        }
        if (sb->hasVs) currentVertexShader_ = sb->vsHandle;
        if (sb->hasPs) currentPixelShader_ = sb->psHandle;
        if (sb->hasWorld) std::memcpy(matWorld_, sb->world, 64);
        if (sb->hasView) std::memcpy(matView_, sb->view, 64);
        if (sb->hasProj) std::memcpy(matProj_, sb->proj, 64);
        if (sb->hasViewport) viewport_ = sb->viewport;
        mark_all_dirty();
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE CaptureStateBlock(DWORD Token) {
        StateBlockEntry* sb = get_state_block(Token);
        if (!sb) return kD3DErrInvalidCall;
        for (DWORD i = 0; i < 210u; ++i) {
            if (sb->hasRs[i]) sb->rs[i] = renderStates_[i];
        }
        for (DWORD s = 0; s < 8u; ++s) {
            for (DWORD t = 0; t < 32u; ++t) {
                if (sb->hasTss[s][t]) sb->tss[s][t] = tss_[s][t];
            }
        }
        if (sb->hasVs) sb->vsHandle = currentVertexShader_;
        if (sb->hasPs) sb->psHandle = currentPixelShader_;
        if (sb->hasWorld) std::memcpy(sb->world, matWorld_, 64);
        if (sb->hasView) std::memcpy(sb->view, matView_, 64);
        if (sb->hasProj) std::memcpy(sb->proj, matProj_, 64);
        if (sb->hasViewport) sb->viewport = viewport_;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE DeleteStateBlock(DWORD Token) {
        if (Token == 0u || Token > stateBlocks_.size()) return kD3DOk;
        delete stateBlocks_[Token - 1];
        stateBlocks_[Token - 1] = nullptr;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateStateBlock(D3DSTATEBLOCKTYPE Type, DWORD* pToken) {
        if (!pToken) return kD3DErrInvalidCall;
        auto* sb = new StateBlockEntry();
        sb->alive = true;
        const bool all = (Type == D3DSBT_ALL);
        const bool pixel = all || (Type == D3DSBT_PIXELSTATE);
        const bool vertex = all || (Type == D3DSBT_VERTEXSTATE);
        for (DWORD i = 0; i < 210u; ++i) {
            if (all || pixel || vertex) {
                sb->hasRs[i] = true;
                sb->rs[i] = renderStates_[i];
            }
        }
        if (pixel || all) {
            for (DWORD s = 0; s < 8u; ++s) {
                for (DWORD t = 0; t < 32u; ++t) {
                    sb->hasTss[s][t] = true;
                    sb->tss[s][t] = tss_[s][t];
                }
            }
            sb->hasPs = true;
            sb->psHandle = currentPixelShader_;
        }
        if (vertex || all) {
            sb->hasVs = true;
            sb->vsHandle = currentVertexShader_;
        }
        if (all) {
            sb->hasWorld = sb->hasView = sb->hasProj = sb->hasViewport = true;
            std::memcpy(sb->world, matWorld_, 64);
            std::memcpy(sb->view, matView_, 64);
            std::memcpy(sb->proj, matProj_, 64);
            sb->viewport = viewport_;
        }
        *pToken = alloc_state_block(sb);
        return kD3DOk;
    }

    // -----------------------------------------------------------------------
    // 0xE8..0x114 Clip status, textures, texture stage/sampler states, palettes
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE SetClipStatus(const D3DCLIPSTATUS9* pClipStatus) {
        if (pClipStatus) clipStatus_ = *pClipStatus;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetClipStatus(D3DCLIPSTATUS9* pClipStatus) {
        if (!pClipStatus) return kD3DErrInvalidCall;
        *pClipStatus = clipStatus_;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetTexture(DWORD Stage, void** ppTexture) {
        if (!ppTexture || Stage >= 8u) return kD3DErrInvalidCall;
        *ppTexture = boundTextures_[Stage];
        if (boundTextures_[Stage]) boundTextures_[Stage]->AddRef();
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE SetTexture(DWORD Stage, void* pTexture) {
        if (Stage >= 8u) return kD3DErrInvalidCall;
        auto* tex = static_cast<DX12TextureWrapper*>(pTexture);
        if (boundTextures_[Stage] != tex) {
            if (tex) tex->AddRef();
            if (boundTextures_[Stage]) boundTextures_[Stage]->Release();
            boundTextures_[Stage] = tex;
            if (Stage < 4u) {
                if (tex) boundTexMask_ |= (1u << Stage);
                else boundTexMask_ &= ~(1u << Stage);
                texDirty_ = true;
                sampDirty_ = true;
                stageSampDirty_[Stage] = true;
                if (Stage < 2u) {
                    lightCbDirty_ = true;
                }
                if (Stage == 0u && modernOpts_.enableVolumetricSmoke) {
                    shaderDirty_ = true;
                }
            }
        }
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetTextureStageState(DWORD Stage, DWORD Type, DWORD* pValue) {
        if (!pValue || Stage >= 8u || Type >= 32u) return kD3DErrInvalidCall;
        *pValue = tss_[Stage][Type];
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE SetTextureStageState(DWORD Stage, DWORD Type, DWORD Value) {
        if (Stage >= 8u || Type >= 32u) return kD3DOk;
        if (recordingSb_) {
            recordingSb_->hasTss[Stage][Type] = true;
            recordingSb_->tss[Stage][Type] = Value;
        } else if (tss_[Stage][Type] != Value) {
            tss_[Stage][Type] = Value;
            if (Stage < 4u) {
                if (Stage == 0u && Type == D3DTSS_COLOROP) {
                    shaderDirty_ = true;
                    lightCbDirty_ = true;
                } else if (Stage < 2u &&
                           (Type == D3DTSS_COLOROP || Type == D3DTSS_COLORARG1 || Type == D3DTSS_COLORARG2 ||
                            Type == D3DTSS_ALPHAOP || Type == D3DTSS_ALPHAARG1 || Type == D3DTSS_ALPHAARG2)) {
                    lightCbDirty_ = true;
                } else if (Stage < 2u && Type == 11u /* D3DTSS_TEXCOORDINDEX */) {
                    layoutDirty_ = true;
                    psoDirty_ = true;
                } else if (Stage == 0u &&
                           (Type == D3DTSS_BUMPENVMAT00 || Type == D3DTSS_BUMPENVMAT01 ||
                            Type == D3DTSS_BUMPENVMAT10 || Type == D3DTSS_BUMPENVMAT11 ||
                            Type == D3DTSS_BUMPENVLSCALE || Type == D3DTSS_BUMPENVLOFFSET)) {
                    effectCbDirty_ = true;
                } else if ((Type >= 13u && Type <= 21u) || Type == 25u) {
                    sampDirty_ = true;
                    stageSampDirty_[Stage] = true;
                }
            }
        }
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE ValidateDevice(DWORD* pNumPasses) {
        if (pNumPasses) *pNumPasses = 1u;
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetInfo(DWORD, void*, DWORD) { return S_FALSE; }
    virtual HRESULT STDMETHODCALLTYPE SetPaletteEntries(UINT, const PALETTEENTRY*) { return kD3DOk; }
    virtual HRESULT STDMETHODCALLTYPE GetPaletteEntries(UINT, PALETTEENTRY*) { return kD3DOk; }
    virtual HRESULT STDMETHODCALLTYPE SetCurrentTexturePalette(UINT p) { currentPalette_ = p; return kD3DOk; }
    virtual HRESULT STDMETHODCALLTYPE GetCurrentTexturePalette(UINT* p) {
        if (!p) return kD3DErrInvalidCall;
        *p = currentPalette_;
        return kD3DOk;
    }

    // -----------------------------------------------------------------------
    // 0x118..0x128 Draw calls
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount) {
        if (PrimitiveCount == 0u || !streams_[0].vb) return kD3DOk;
        return draw_internal(PrimitiveType, false, StartVertex, 0u, 0, PrimitiveCount,
                             nullptr, 0u, nullptr, DXGI_FORMAT_UNKNOWN, 0u, 0u);
    }

    virtual HRESULT STDMETHODCALLTYPE DrawIndexedPrimitive(D3DPRIMITIVETYPE Type, UINT minIndex, UINT NumVertices,
                                                           UINT startIndex, UINT primCount) {
        if (primCount == 0u || !streams_[0].vb || !boundIb_) return kD3DOk;
        return draw_internal(Type, true, 0u, startIndex, baseVertexIndex_, primCount,
                             nullptr, 0u, nullptr, boundIb_->dxgi_index_format(), minIndex, NumVertices);
    }

    virtual HRESULT STDMETHODCALLTYPE DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount,
                                                      const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) {
        if (PrimitiveCount == 0u || !pVertexStreamZeroData || VertexStreamZeroStride == 0u) return kD3DOk;
        return draw_internal(PrimitiveType, false, 0u, 0u, 0, PrimitiveCount,
                             pVertexStreamZeroData, VertexStreamZeroStride, nullptr, DXGI_FORMAT_UNKNOWN, 0u, 0u);
    }

    virtual HRESULT STDMETHODCALLTYPE DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex,
                                                             UINT NumVertexIndices, UINT PrimitiveCount,
                                                             const void* pIndexData, D3DFORMAT IndexDataFormat,
                                                             const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) {
        if (PrimitiveCount == 0u || !pIndexData || !pVertexStreamZeroData || VertexStreamZeroStride == 0u) return kD3DOk;
        const DXGI_FORMAT idxFmt = (IndexDataFormat == D3DFMT_INDEX32) ? DXGI_FORMAT_R32_UINT : DXGI_FORMAT_R16_UINT;
        return draw_internal(PrimitiveType, true, 0u, 0u, 0, PrimitiveCount,
                             pVertexStreamZeroData, VertexStreamZeroStride, pIndexData, idxFmt,
                             0u, MinVertexIndex + NumVertexIndices);
    }

    virtual HRESULT STDMETHODCALLTYPE ProcessVertices(UINT, UINT, UINT, void*, DWORD) {
        return E_NOTIMPL;
    }

    // -----------------------------------------------------------------------
    // 0x12C..0x148 Vertex shaders & FVFs
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE CreateVertexShader(const DWORD* pDeclaration, const DWORD* pFunction,
                                                         DWORD* pHandle, DWORD) {
        if (!pDeclaration || !pHandle) return kD3DErrInvalidCall;
        *pHandle = 0u;
        auto* entry = new ParsedVertexShader();
        if (!parse_d3d8_decl(pDeclaration, entry->attrs)) {
            delete entry;
            return kD3DErrInvalidCall;
        }
        classify_d3d8_vs(pFunction, *entry);
        const DWORD slot = alloc_vertex_shader(entry);
        *pHandle = (slot << 1) | 1u;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE SetVertexShader(DWORD Handle) {
        if (recordingSb_) {
            recordingSb_->hasVs = true;
            recordingSb_->vsHandle = Handle;
        } else if (currentVertexShader_ != Handle) {
            currentVertexShader_ = Handle;
            shaderDirty_ = true;
            layoutDirty_ = true;
            psoDirty_ = true;
            frameCbDirty_ = true;
            lightCbDirty_ = true;
            effectCbDirty_ = true;
            dynLightCbDirty_ = true;
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetVertexShader(DWORD* pHandle) {
        if (!pHandle) return kD3DErrInvalidCall;
        *pHandle = currentVertexShader_;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE DeleteVertexShader(DWORD Handle) {
        if ((Handle & 1u) == 0u) return kD3DOk;
        const DWORD slot = Handle >> 1;
        if (slot == 0u || slot > vertexShaders_.size()) return kD3DOk;
        delete vertexShaders_[slot - 1];
        vertexShaders_[slot - 1] = nullptr;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE SetVertexShaderConstant(DWORD Register, const void* pConstantData, DWORD ConstantCount) {
        if (!pConstantData) return kD3DErrInvalidCall;
        if (Register >= 96u || ConstantCount == 0u) return kD3DOk;
        const DWORD count = (std::min)(ConstantCount, 96u - Register);
        const std::size_t bytes = static_cast<std::size_t>(count) * 16u;
        if (std::memcmp(vsConst_[Register], pConstantData, bytes) == 0) {
            return kD3DOk;
        }
        std::memcpy(vsConst_[Register], pConstantData, bytes);
        const DWORD r0 = Register;
        const DWORD r1 = Register + count - 1u;
        if (r0 <= 24u) frameCbDirty_ = true;
        if ((r0 <= 4u && r1 >= 4u) || (r0 <= 10u && r1 >= 8u) || (r0 <= 18u && r1 >= 16u)) {
            lightCbDirty_ = true;
        }
        if ((r0 <= 13u && r1 >= 9u) || (r0 <= 24u && r1 >= 20u) || (r0 <= 60u && r1 >= 60u)) {
            effectCbDirty_ = true;
        }
        if ((r0 <= 20u && r1 >= 8u) || (r0 <= 37u && r1 >= 25u)) {
            dynLightCbDirty_ = true;
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderConstant(DWORD Register, void* pConstantData, DWORD ConstantCount) {
        if (!pConstantData) return kD3DErrInvalidCall;
        auto* dst = static_cast<float*>(pConstantData);
        for (DWORD i = 0; i < ConstantCount; ++i) {
            if (Register + i < 96u) {
                std::memcpy(dst + i * 4, vsConst_[Register + i], 4 * sizeof(float));
            }
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderDeclaration(DWORD, void*, DWORD*) { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderFunction(DWORD, void*, DWORD*) { return E_NOTIMPL; }

    // -----------------------------------------------------------------------
    // 0x14C..0x158 Stream sources & indices
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE SetStreamSource(UINT StreamNumber, void* pStreamData, UINT Stride) {
        if (StreamNumber >= 16u) return kD3DErrInvalidCall;
        auto* vb = static_cast<DX12VertexBufferWrapper*>(pStreamData);
        if (streams_[StreamNumber].vb != vb) {
            const bool hadVb = (streams_[StreamNumber].vb != nullptr);
            const bool hasVb = (vb != nullptr);
            if (vb) vb->AddRef();
            if (streams_[StreamNumber].vb) streams_[StreamNumber].vb->Release();
            streams_[StreamNumber].vb = vb;
            if (StreamNumber > 0u && hadVb != hasVb) {
                layoutDirty_ = true;
                psoDirty_ = true;
            }
        }
        streams_[StreamNumber].stride = Stride;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetStreamSource(UINT StreamNumber, void** ppStreamData, UINT* pStride) {
        if (!ppStreamData || StreamNumber >= 16u) return kD3DErrInvalidCall;
        *ppStreamData = streams_[StreamNumber].vb;
        if (streams_[StreamNumber].vb) streams_[StreamNumber].vb->AddRef();
        if (pStride) *pStride = streams_[StreamNumber].stride;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE SetIndices(void* pIndexData, UINT BaseVertexIndex) {
        baseVertexIndex_ = static_cast<INT>(BaseVertexIndex);
        auto* ib = static_cast<DX12IndexBufferWrapper*>(pIndexData);
        if (boundIb_ != ib) {
            if (ib) ib->AddRef();
            if (boundIb_) boundIb_->Release();
            boundIb_ = ib;
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetIndices(void** ppIndexData, UINT* pBaseVertexIndex) {
        if (pBaseVertexIndex) *pBaseVertexIndex = static_cast<UINT>(baseVertexIndex_);
        if (!ppIndexData) return kD3DErrInvalidCall;
        *ppIndexData = boundIb_;
        if (boundIb_) boundIb_->AddRef();
        return kD3DOk;
    }

    // -----------------------------------------------------------------------
    // 0x15C..0x174 Pixel shaders
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE CreatePixelShader(const DWORD* pFunction, DWORD* pHandle) {
        if (!pFunction || !pHandle) return kD3DErrInvalidCall;
        // All custom D3D8 pixel shaders in rend_dxg.dll map to CarMegaPS.
        const DWORD slot = alloc_pixel_shader(ShaderId::CarMegaPS);
        *pHandle = slot;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE SetPixelShader(DWORD Handle) {
        if (recordingSb_) {
            recordingSb_->hasPs = true;
            recordingSb_->psHandle = Handle;
        } else if (currentPixelShader_ != Handle) {
            currentPixelShader_ = Handle;
            shaderDirty_ = true;
            psoDirty_ = true;
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetPixelShader(DWORD* pHandle) {
        if (!pHandle) return kD3DErrInvalidCall;
        *pHandle = currentPixelShader_;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE DeletePixelShader(DWORD Handle) {
        if (Handle == 0u || Handle > pixelShaders_.size()) return kD3DOk;
        pixelShaders_[Handle - 1] = ShaderId::Count;
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE SetPixelShaderConstant(DWORD Register, const void* pConstantData, DWORD ConstantCount) {
        if (!pConstantData) return kD3DErrInvalidCall;
        const auto* src = static_cast<const float*>(pConstantData);
        for (DWORD i = 0; i < ConstantCount; ++i) {
            if (Register + i < 8u) {
                std::memcpy(psConst_[Register + i], src + i * 4, 4 * sizeof(float));
            }
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetPixelShaderConstant(DWORD Register, void* pConstantData, DWORD ConstantCount) {
        if (!pConstantData) return kD3DErrInvalidCall;
        auto* dst = static_cast<float*>(pConstantData);
        for (DWORD i = 0; i < ConstantCount; ++i) {
            if (Register + i < 8u) {
                std::memcpy(dst + i * 4, psConst_[Register + i], 4 * sizeof(float));
            }
        }
        return kD3DOk;
    }

    virtual HRESULT STDMETHODCALLTYPE GetPixelShaderFunction(DWORD, void*, DWORD*) { return E_NOTIMPL; }

    // -----------------------------------------------------------------------
    // 0x178..0x180 Patches
    // -----------------------------------------------------------------------
    virtual HRESULT STDMETHODCALLTYPE DrawRectPatch(UINT, const float*, const D3DRECTPATCH_INFO*) { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE DrawTriPatch(UINT, const float*, const D3DTRIPATCH_INFO*) { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE DeletePatch(UINT) { return kD3DOk; }

private:
    struct StreamBinding {
        DX12VertexBufferWrapper* vb = nullptr;
        UINT stride = 0u;
    };

    struct UploadAlloc {
        void* cpuPtr = nullptr;
        D3D12_GPU_VIRTUAL_ADDRESS gpuAddr = 0ull;
        UINT64 offset = 0ull;
    };

    void init_default_state() {
        std::memset(renderStates_, 0, sizeof(renderStates_));
        renderStates_[D3DRS_ZENABLE] = D3DZB_TRUE;
        renderStates_[D3DRS_FILLMODE] = D3DFILL_SOLID;
        renderStates_[D3DRS_SHADEMODE] = D3DSHADE_GOURAUD;
        renderStates_[D3DRS_ZWRITEENABLE] = TRUE;
        renderStates_[D3DRS_ALPHATESTENABLE] = FALSE;
        renderStates_[D3DRS_SRCBLEND] = D3DBLEND_ONE;
        renderStates_[D3DRS_DESTBLEND] = D3DBLEND_ZERO;
        renderStates_[D3DRS_CULLMODE] = D3DCULL_CCW;
        renderStates_[D3DRS_ZFUNC] = D3DCMP_LESSEQUAL;
        renderStates_[D3DRS_ALPHAREF] = 0u;
        renderStates_[D3DRS_ALPHAFUNC] = D3DCMP_ALWAYS;
        renderStates_[D3DRS_ALPHABLENDENABLE] = FALSE;
        renderStates_[D3DRS_FOGENABLE] = FALSE;
        renderStates_[D3DRS_FOGCOLOR] = 0u;
        renderStates_[D3DRS_FOGTABLEMODE] = D3DFOG_NONE;
        renderStates_[D3DRS_FOGVERTEXMODE] = D3DFOG_NONE;
        renderStates_[D3DRS_STENCILENABLE] = FALSE;
        renderStates_[D3DRS_STENCILFAIL] = D3DSTENCILOP_KEEP;
        renderStates_[D3DRS_STENCILZFAIL] = D3DSTENCILOP_KEEP;
        renderStates_[D3DRS_STENCILPASS] = D3DSTENCILOP_KEEP;
        renderStates_[D3DRS_STENCILFUNC] = D3DCMP_ALWAYS;
        renderStates_[D3DRS_STENCILREF] = 0u;
        renderStates_[D3DRS_STENCILMASK] = 0xFFFFFFFFu;
        renderStates_[D3DRS_STENCILWRITEMASK] = 0xFFFFFFFFu;
        renderStates_[D3DRS_TEXTUREFACTOR] = 0xFFFFFFFFu;
        renderStates_[D3DRS_LIGHTING] = FALSE;
        renderStates_[D3DRS_AMBIENT] = 0u;
        renderStates_[D3DRS_COLORWRITEENABLE] = 0xFu;
        renderStates_[D3DRS_BLENDOP] = D3DBLENDOP_ADD;

        std::memset(tss_, 0, sizeof(tss_));
        for (UINT s = 0; s < 8u; ++s) {
            tss_[s][D3DTSS_COLOROP] = (s == 0u) ? D3DTOP_MODULATE : D3DTOP_DISABLE;
            tss_[s][D3DTSS_COLORARG1] = D3DTA_TEXTURE;
            tss_[s][D3DTSS_COLORARG2] = D3DTA_CURRENT;
            tss_[s][D3DTSS_ALPHAOP] = (s == 0u) ? D3DTOP_SELECTARG1 : D3DTOP_DISABLE;
            tss_[s][D3DTSS_ALPHAARG1] = D3DTA_TEXTURE;
            tss_[s][D3DTSS_ALPHAARG2] = D3DTA_CURRENT;
            tss_[s][11] = s;                  // TEXCOORDINDEX
            // D3D8 sampler states mapped into TSS 13..25
            tss_[s][13] = D3DTADDRESS_WRAP;   // ADDRESSU
            tss_[s][14] = D3DTADDRESS_WRAP;   // ADDRESSV
            tss_[s][15] = 0u;                 // BORDERCOLOR
            tss_[s][16] = D3DTEXF_LINEAR;     // MAGFILTER
            tss_[s][17] = D3DTEXF_LINEAR;     // MINFILTER
            tss_[s][18] = D3DTEXF_LINEAR;     // MIPFILTER
            tss_[s][19] = 0u;                 // MIPMAPLODBIAS
            tss_[s][20] = 0u;                 // MAXMIPLEVEL
            tss_[s][21] = 16u;                // MAXANISOTROPY (16x default!)
            tss_[s][25] = D3DTADDRESS_WRAP;   // ADDRESSW
        }

        mat_identity(matWorld_);
        mat_identity(matView_);
        mat_identity(matProj_);
        mat_identity(cachedMatViewProj_);
        std::memset(&material_, 0, sizeof(material_));
        material_.Diffuse = {1.0f, 1.0f, 1.0f, 1.0f};
        material_.Ambient = {1.0f, 1.0f, 1.0f, 1.0f};
        std::memset(lights_, 0, sizeof(lights_));
        std::memset(lightEnabled_, 0, sizeof(lightEnabled_));
        std::memset(vsConst_, 0, sizeof(vsConst_));
        std::memset(psConst_, 0, sizeof(psConst_));
        mark_all_dirty();
    }

    void mark_all_dirty() {
        shaderDirty_ = true;
        layoutDirty_ = true;
        psoDirty_ = true;
        frameCbDirty_ = true;
        viewProjDirty_ = true;
        lightCbDirty_ = true;
        effectCbDirty_ = true;
        dynLightCbDirty_ = true;
        texDirty_ = true;
        sampDirty_ = true;
        for (UINT s = 0; s < 4u; ++s) stageSampDirty_[s] = true;
        viewportDirty_ = true;
        cachedPso_ = nullptr;
        cachedSrvBase_ = 0xFFFFFFFFu;
        cachedSampBase_ = 0xFFFFFFFFu;
    }

    D3D12_CPU_DESCRIPTOR_HANDLE rtv_handle(UINT slot) const {
        D3D12_CPU_DESCRIPTOR_HANDLE h = rtvHeap_->GetCPUDescriptorHandleForHeapStart();
        h.ptr += static_cast<SIZE_T>(slot) * rtvDescSize_;
        return h;
    }

    D3D12_CPU_DESCRIPTOR_HANDLE dsv_handle(UINT slot) const {
        D3D12_CPU_DESCRIPTOR_HANDLE h = dsvHeap_->GetCPUDescriptorHandleForHeapStart();
        h.ptr += static_cast<SIZE_T>(slot) * dsvDescSize_;
        return h;
    }

    D3D12_CPU_DESCRIPTOR_HANDLE cpu_srv_handle(UINT slot) const {
        D3D12_CPU_DESCRIPTOR_HANDLE h = srvCpuHeap_->GetCPUDescriptorHandleForHeapStart();
        h.ptr += static_cast<SIZE_T>(slot) * srvDescSize_;
        return h;
    }

    D3D12_CPU_DESCRIPTOR_HANDLE gpu_srv_cpu_handle(UINT slot) const {
        D3D12_CPU_DESCRIPTOR_HANDLE h = srvGpuHeap_->GetCPUDescriptorHandleForHeapStart();
        h.ptr += static_cast<SIZE_T>(slot) * srvDescSize_;
        return h;
    }

    D3D12_GPU_DESCRIPTOR_HANDLE gpu_srv_gpu_handle(UINT slot) const {
        D3D12_GPU_DESCRIPTOR_HANDLE h = srvGpuHeap_->GetGPUDescriptorHandleForHeapStart();
        h.ptr += static_cast<UINT64>(slot) * srvDescSize_;
        return h;
    }

    D3D12_CPU_DESCRIPTOR_HANDLE cpu_samp_handle(UINT slot) const {
        D3D12_CPU_DESCRIPTOR_HANDLE h = sampCpuHeap_->GetCPUDescriptorHandleForHeapStart();
        h.ptr += static_cast<SIZE_T>(slot) * sampDescSize_;
        return h;
    }

    D3D12_CPU_DESCRIPTOR_HANDLE gpu_samp_cpu_handle(UINT slot) const {
        D3D12_CPU_DESCRIPTOR_HANDLE h = sampGpuHeap_->GetCPUDescriptorHandleForHeapStart();
        h.ptr += static_cast<SIZE_T>(slot) * sampDescSize_;
        return h;
    }

    D3D12_GPU_DESCRIPTOR_HANDLE gpu_samp_gpu_handle(UINT slot) const {
        D3D12_GPU_DESCRIPTOR_HANDLE h = sampGpuHeap_->GetGPUDescriptorHandleForHeapStart();
        h.ptr += static_cast<UINT64>(slot) * sampDescSize_;
        return h;
    }

    DX12SurfaceWrapper* active_rt() const {
        return currentRt_ ? currentRt_ : backBuffers_[frameIndex_];
    }

    HRESULT create_upload_buffer(UINT64 bytes, ID3D12Resource** outRes, void** outMapped) {
        D3D12_HEAP_PROPERTIES hp{};
        hp.Type = D3D12_HEAP_TYPE_UPLOAD;
        D3D12_RESOURCE_DESC rd{};
        rd.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
        rd.Width = (std::max)(UINT64(256), bytes);
        rd.Height = 1u;
        rd.DepthOrArraySize = 1u;
        rd.MipLevels = 1u;
        rd.Format = DXGI_FORMAT_UNKNOWN;
        rd.SampleDesc.Count = 1u;
        rd.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

        ID3D12Resource* res = nullptr;
        HRESULT hr = device_->CreateCommittedResource(
            &hp, D3D12_HEAP_FLAG_NONE, &rd, D3D12_RESOURCE_STATE_GENERIC_READ,
            nullptr, IID_PPV_ARGS(&res));
        if (FAILED(hr) || !res) return hr;

        void* ptr = nullptr;
        D3D12_RANGE readRange{0, 0};
        hr = res->Map(0, &readRange, &ptr);
        if (FAILED(hr)) {
            res->Release();
            return hr;
        }
        *outRes = res;
        *outMapped = ptr;
        return kD3DOk;
    }

    HRESULT create_root_signature() {
        D3D12_DESCRIPTOR_RANGE srvRange{};
        srvRange.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
        srvRange.NumDescriptors = 4u;
        srvRange.BaseShaderRegister = 0u;
        srvRange.RegisterSpace = 0u;
        srvRange.OffsetInDescriptorsFromTableStart = 0u;

        D3D12_DESCRIPTOR_RANGE sampRange{};
        sampRange.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SAMPLER;
        sampRange.NumDescriptors = 4u;
        sampRange.BaseShaderRegister = 0u;
        sampRange.RegisterSpace = 0u;
        sampRange.OffsetInDescriptorsFromTableStart = 0u;

        D3D12_ROOT_PARAMETER params[6]{};
        for (UINT i = 0; i < 4u; ++i) {
            params[i].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
            params[i].Descriptor.ShaderRegister = i;
            params[i].Descriptor.RegisterSpace = 0u;
            params[i].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
        }
        params[4].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
        params[4].DescriptorTable.NumDescriptorRanges = 1u;
        params[4].DescriptorTable.pDescriptorRanges = &srvRange;
        params[4].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

        params[5].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
        params[5].DescriptorTable.NumDescriptorRanges = 1u;
        params[5].DescriptorTable.pDescriptorRanges = &sampRange;
        params[5].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

        D3D12_ROOT_SIGNATURE_DESC rsDesc{};
        rsDesc.NumParameters = 6u;
        rsDesc.pParameters = params;
        rsDesc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

        ID3DBlob* blob = nullptr;
        ID3DBlob* errBlob = nullptr;
        HRESULT hr = D3D12SerializeRootSignature(&rsDesc, D3D_ROOT_SIGNATURE_VERSION_1, &blob, &errBlob);
        safe_release(errBlob);
        if (FAILED(hr) || !blob) return hr;

        hr = device_->CreateRootSignature(0u, blob->GetBufferPointer(), blob->GetBufferSize(),
                                          IID_PPV_ARGS(&rootSignature_));
        blob->Release();
        return hr;
    }

    HRESULT create_fallback_resources() {
        // 1) 1x1 white fallback texture at CPU SRV slot 0.
        D3D12_RESOURCE_DESC texDesc{};
        texDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
        texDesc.Width = 1u;
        texDesc.Height = 1u;
        texDesc.DepthOrArraySize = 1u;
        texDesc.MipLevels = 1u;
        texDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        texDesc.SampleDesc.Count = 1u;

        D3D12_HEAP_PROPERTIES hp{};
        hp.Type = D3D12_HEAP_TYPE_DEFAULT;
        HRESULT hr = device_->CreateCommittedResource(
            &hp, D3D12_HEAP_FLAG_NONE, &texDesc, D3D12_RESOURCE_STATE_COPY_DEST,
            nullptr, IID_PPV_ARGS(&whiteTex_));
        if (FAILED(hr)) return hr;

        D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{};
        srvDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
        srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
        srvDesc.Texture2D.MipLevels = 1u;
        device_->CreateShaderResourceView(whiteTex_, &srvDesc, cpu_srv_handle(0u));

        // 2) 64-byte static default vertex attribute buffer (Slot 1, PER_INSTANCE_DATA step 0):
        //    offset  0: float4(0, 0, 1, 0) (default normal)
        //    offset 16: float4(1, 1, 1, 1) (default white color)
        //    offset 32: float4(0, 0, 0, 0) (default UV)
        void* mapped = nullptr;
        hr = create_upload_buffer(256u, &defaultAttrVb_, &mapped);
        if (FAILED(hr)) return hr;
        auto* f = static_cast<float*>(mapped);
        f[0] = 0.0f; f[1] = 0.0f; f[2] = 1.0f; f[3] = 0.0f;
        f[4] = 1.0f; f[5] = 1.0f; f[6] = 1.0f; f[7] = 1.0f;
        f[8] = 0.0f; f[9] = 0.0f; f[10] = 0.0f; f[11] = 0.0f;
        defaultAttrVb_->Unmap(0, nullptr);

        // Upload the 1x1 white pixel once on the command list.
        ensure_recording();
        UploadAlloc up = alloc_upload(256u, D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT);
        if (up.cpuPtr) {
            *static_cast<std::uint32_t*>(up.cpuPtr) = 0xFFFFFFFFu;
            D3D12_TEXTURE_COPY_LOCATION dstLoc{};
            dstLoc.pResource = whiteTex_;
            dstLoc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
            dstLoc.SubresourceIndex = 0u;

            D3D12_TEXTURE_COPY_LOCATION srcLoc{};
            srcLoc.pResource = uploadRing_;
            srcLoc.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
            srcLoc.PlacedFootprint.Offset = up.offset;
            srcLoc.PlacedFootprint.Footprint.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            srcLoc.PlacedFootprint.Footprint.Width = 1u;
            srcLoc.PlacedFootprint.Footprint.Height = 1u;
            srcLoc.PlacedFootprint.Footprint.Depth = 1u;
            srcLoc.PlacedFootprint.Footprint.RowPitch = D3D12_TEXTURE_DATA_PITCH_ALIGNMENT;
            cmdList_->CopyTextureRegion(&dstLoc, 0u, 0u, 0u, &srcLoc, nullptr);
            transition_resource(whiteTex_, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        }

        // 3) Canonical default sampler at CPU sampler slot 0 (used for unbound texture stages
        //    and fallback when all 512 persistent GPU sampler tables are occupied).
        D3D12_SAMPLER_DESC defSamp{};
        defSamp.Filter = D3D12_FILTER_ANISOTROPIC;
        defSamp.AddressU = D3D12_TEXTURE_ADDRESS_MODE_WRAP;
        defSamp.AddressV = D3D12_TEXTURE_ADDRESS_MODE_WRAP;
        defSamp.AddressW = D3D12_TEXTURE_ADDRESS_MODE_WRAP;
        defSamp.MipLODBias = 0.0f;
        defSamp.MaxAnisotropy = 16u;
        defSamp.ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER;
        defSamp.MinLOD = 0.0f;
        defSamp.MaxLOD = D3D12_FLOAT32_MAX;
        device_->CreateSampler(&defSamp, cpu_samp_handle(0u));
        SamplerKey defSampKey{};
        std::memset(&defSampKey, 0, sizeof(defSampKey));
        defSampKey.addrU = D3DTADDRESS_WRAP;
        defSampKey.addrV = D3DTADDRESS_WRAP;
        defSampKey.addrW = D3DTADDRESS_WRAP;
        defSampKey.magFilter = D3DTEXF_LINEAR;
        defSampKey.minFilter = D3DTEXF_LINEAR;
        defSampKey.mipFilter = D3DTEXF_LINEAR;
        defSampKey.maxAniso = 16u;
        samplerCache_.push_back({defSampKey, 0u});

        // Pre-populate persistent GPU sampler table 0 with (0, 0, 0, 0).
        const UINT defaultQuad[4]{0u, 0u, 0u, 0u};
        get_or_alloc_gpu_sampler_table(defaultQuad);

        // 4) Dedicated point-clamp & linear-clamp samplers for modern FX passes.
        pointClampSampSlot_ = cpuSampAlloc_.alloc();
        if (pointClampSampSlot_ != 0xFFFFFFFFu) {
            D3D12_SAMPLER_DESC pc{};
            pc.Filter = D3D12_FILTER_MIN_MAG_MIP_POINT;
            pc.AddressU = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
            pc.AddressV = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
            pc.AddressW = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
            pc.MaxAnisotropy = 1u;
            pc.ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER;
            pc.MinLOD = 0.0f;
            pc.MaxLOD = D3D12_FLOAT32_MAX;
            device_->CreateSampler(&pc, cpu_samp_handle(pointClampSampSlot_));
        } else {
            pointClampSampSlot_ = 0u;
        }

        linearClampSampSlot_ = cpuSampAlloc_.alloc();
        if (linearClampSampSlot_ != 0xFFFFFFFFu) {
            D3D12_SAMPLER_DESC lc{};
            lc.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR;
            lc.AddressU = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
            lc.AddressV = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
            lc.AddressW = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
            lc.MaxAnisotropy = 1u;
            lc.ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER;
            lc.MinLOD = 0.0f;
            lc.MaxLOD = D3D12_FLOAT32_MAX;
            device_->CreateSampler(&lc, cpu_samp_handle(linearClampSampSlot_));
        } else {
            linearClampSampSlot_ = 0u;
        }
        return kD3DOk;
    }

    HRESULT create_typeless_depth_stencil(UINT width, UINT height, D3DFORMAT fmt, DX12SurfaceWrapper** outSurf) {
        if (!outSurf || !device_ || width == 0u || height == 0u) return kD3DErrInvalidCall;
        *outSurf = nullptr;
        const DXGI_FORMAT dsvFmt = d3dfmt_to_dxgi(fmt);
        const DXGI_FORMAT resFmt = depth_dsv_to_typeless(dsvFmt);

        D3D12_RESOURCE_DESC desc{};
        desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
        desc.Width = width;
        desc.Height = height;
        desc.DepthOrArraySize = 1u;
        desc.MipLevels = 1u;
        desc.Format = resFmt;
        desc.SampleDesc.Count = 1u;
        desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

        D3D12_HEAP_PROPERTIES heapProps{};
        heapProps.Type = D3D12_HEAP_TYPE_DEFAULT;
        D3D12_CLEAR_VALUE clearVal{};
        clearVal.Format = dsvFmt;
        clearVal.DepthStencil.Depth = 1.0f;
        clearVal.DepthStencil.Stencil = 0u;

        ID3D12Resource* res = nullptr;
        HRESULT hr = device_->CreateCommittedResource(
            &heapProps, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_DEPTH_WRITE,
            &clearVal, IID_PPV_ARGS(&res));
        if (FAILED(hr) || !res) return hr;

        const UINT dsvSlot = dsvAlloc_.alloc();
        if (dsvSlot == 0xFFFFFFFFu) {
            res->Release();
            return kD3DErrOutOfVideoMemory;
        }
        D3D12_DEPTH_STENCIL_VIEW_DESC dsvDesc{};
        dsvDesc.Format = dsvFmt;
        dsvDesc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;
        device_->CreateDepthStencilView(res, &dsvDesc, dsv_handle(dsvSlot));

        auto* surf = new DX12SurfaceWrapper(this, DX12SurfaceWrapper::Kind::DepthStencil,
                                            width, height, fmt, D3DUSAGE_DEPTHSTENCIL, D3DPOOL_DEFAULT);
        surf->set_resource(res, true, D3D12_RESOURCE_STATE_DEPTH_WRITE);
        surf->set_dsv_slot(dsvSlot);
        *outSurf = surf;
        return kD3DOk;
    }

    void create_modern_fx_resources() {
        if (!device_ || backBufferWidth_ == 0u || backBufferHeight_ == 0u) return;

        D3D12_HEAP_PROPERTIES hp{};
        hp.Type = D3D12_HEAP_TYPE_DEFAULT;

        // 1) Readable depth copy texture (for XeGTAO, Volumetric Smoke, and SMAA T2x reprojection)
        if ((modernOpts_.enableXeGTAO || modernOpts_.enableVolumetricSmoke || modernOpts_.enableSmaaT2x) &&
            autoDepthStencil_ && autoDepthStencil_->resource()) {
            const DXGI_FORMAT dsvFmt = autoDepthStencil_->dxgi_format();
            const DXGI_FORMAT typelessFmt = depth_dsv_to_typeless(dsvFmt);
            const DXGI_FORMAT srvFmt = depth_dsv_to_srv(dsvFmt);
            if (srvFmt != DXGI_FORMAT_UNKNOWN) {
                D3D12_RESOURCE_DESC rd{};
                rd.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
                rd.Width = backBufferWidth_;
                rd.Height = backBufferHeight_;
                rd.DepthOrArraySize = 1u;
                rd.MipLevels = 1u;
                rd.Format = typelessFmt;
                rd.SampleDesc.Count = 1u;
                rd.Flags = D3D12_RESOURCE_FLAG_NONE;

                ID3D12Resource* res = nullptr;
                if (SUCCEEDED(device_->CreateCommittedResource(
                        &hp, D3D12_HEAP_FLAG_NONE, &rd, D3D12_RESOURCE_STATE_COMMON,
                        nullptr, IID_PPV_ARGS(&res))) && res) {
                    const UINT srvSlot = cpuSrvAlloc_.alloc();
                    if (srvSlot != 0xFFFFFFFFu) {
                        D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{};
                        srvDesc.Format = srvFmt;
                        srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
                        srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
                        srvDesc.Texture2D.MipLevels = 1u;
                        device_->CreateShaderResourceView(res, &srvDesc, cpu_srv_handle(srvSlot));
                        depthCopyTex_ = res;
                        depthCopyState_ = D3D12_RESOURCE_STATE_COMMON;
                        depthCopySrvSlot_ = srvSlot;
                    } else {
                        res->Release();
                    }
                }
            }
        }

        // 2) XeGTAO raw AO texture (half-res R8_UNORM RTV+SRV; bilaterally upsampled at full-res)
        if (modernOpts_.enableXeGTAO) {
            const UINT aoW = (std::max)(1u, backBufferWidth_ / 2u);
            const UINT aoH = (std::max)(1u, backBufferHeight_ / 2u);
            D3D12_RESOURCE_DESC rd{};
            rd.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
            rd.Width = aoW;
            rd.Height = aoH;
            rd.DepthOrArraySize = 1u;
            rd.MipLevels = 1u;
            rd.Format = DXGI_FORMAT_R8_UNORM;
            rd.SampleDesc.Count = 1u;
            rd.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

            D3D12_CLEAR_VALUE cv{};
            cv.Format = DXGI_FORMAT_R8_UNORM;
            cv.Color[0] = 1.0f;
            cv.Color[1] = 1.0f;
            cv.Color[2] = 1.0f;
            cv.Color[3] = 1.0f;

            ID3D12Resource* res = nullptr;
            if (SUCCEEDED(device_->CreateCommittedResource(
                    &hp, D3D12_HEAP_FLAG_NONE, &rd, D3D12_RESOURCE_STATE_COMMON,
                    &cv, IID_PPV_ARGS(&res))) && res) {
                const UINT rtvSlot = rtvAlloc_.alloc();
                const UINT srvSlot = cpuSrvAlloc_.alloc();
                if (rtvSlot != 0xFFFFFFFFu && srvSlot != 0xFFFFFFFFu) {
                    device_->CreateRenderTargetView(res, nullptr, rtv_handle(rtvSlot));
                    D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{};
                    srvDesc.Format = DXGI_FORMAT_R8_UNORM;
                    srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
                    srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
                    srvDesc.Texture2D.MipLevels = 1u;
                    device_->CreateShaderResourceView(res, &srvDesc, cpu_srv_handle(srvSlot));
                    xegtaoRawTex_ = res;
                    xegtaoRawState_ = D3D12_RESOURCE_STATE_COMMON;
                    xegtaoRawRtvSlot_ = rtvSlot;
                    xegtaoRawSrvSlot_ = srvSlot;
                    xegtaoWidth_ = aoW;
                    xegtaoHeight_ = aoH;
                } else {
                    if (rtvSlot != 0xFFFFFFFFu) rtvAlloc_.free(rtvSlot);
                    if (srvSlot != 0xFFFFFFFFu) cpuSrvAlloc_.free(srvSlot);
                    res->Release();
                }
            }
        }

        auto create_rt_srv_tex = [&](UINT w, UINT h, DXGI_FORMAT fmt,
                                     ID3D12Resource*& outRes, D3D12_RESOURCE_STATES& outState,
                                     UINT& outRtv, UINT& outSrv) {
            D3D12_RESOURCE_DESC rd{};
            rd.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
            rd.Width = w;
            rd.Height = h;
            rd.DepthOrArraySize = 1u;
            rd.MipLevels = 1u;
            rd.Format = fmt;
            rd.SampleDesc.Count = 1u;
            rd.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

            D3D12_CLEAR_VALUE cv{};
            cv.Format = fmt;

            ID3D12Resource* res = nullptr;
            if (SUCCEEDED(device_->CreateCommittedResource(
                    &hp, D3D12_HEAP_FLAG_NONE, &rd, D3D12_RESOURCE_STATE_COMMON,
                    &cv, IID_PPV_ARGS(&res))) && res) {
                const UINT rtvSlot = rtvAlloc_.alloc();
                const UINT srvSlot = cpuSrvAlloc_.alloc();
                if (rtvSlot != 0xFFFFFFFFu && srvSlot != 0xFFFFFFFFu) {
                    device_->CreateRenderTargetView(res, nullptr, rtv_handle(rtvSlot));
                    D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{};
                    srvDesc.Format = fmt;
                    srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
                    srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
                    srvDesc.Texture2D.MipLevels = 1u;
                    device_->CreateShaderResourceView(res, &srvDesc, cpu_srv_handle(srvSlot));
                    outRes = res;
                    outState = D3D12_RESOURCE_STATE_COMMON;
                    outRtv = rtvSlot;
                    outSrv = srvSlot;
                } else {
                    if (rtvSlot != 0xFFFFFFFFu) rtvAlloc_.free(rtvSlot);
                    if (srvSlot != 0xFFFFFFFFu) cpuSrvAlloc_.free(srvSlot);
                    res->Release();
                }
            }
        };

        // 3) Real-Time Reflections (256x256 ping-pong RTV+SRV)
        if (modernOpts_.enableRealtimeReflections) {
            create_rt_srv_tex(kRtReflectSize, kRtReflectSize, DXGI_FORMAT_R8G8B8A8_UNORM,
                              rtReflectTex_, rtReflectState_, rtReflectRtvSlot_, rtReflectSrvSlot_);
            create_rt_srv_tex(kRtReflectSize, kRtReflectSize, DXGI_FORMAT_R8G8B8A8_UNORM,
                              rtReflectTempTex_, rtReflectTempState_, rtReflectTempRtvSlot_, rtReflectTempSrvSlot_);
        }

        // 3b) Backbuffer scene color copy SRV (shared by Real-Time Reflections and SMAA T2x)
        if (modernOpts_.enableRealtimeReflections || modernOpts_.enableSmaaT2x) {
            D3D12_RESOURCE_DESC scRd{};
            scRd.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
            scRd.Width = backBufferWidth_;
            scRd.Height = backBufferHeight_;
            scRd.DepthOrArraySize = 1u;
            scRd.MipLevels = 1u;
            scRd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            scRd.SampleDesc.Count = 1u;
            scRd.Flags = D3D12_RESOURCE_FLAG_NONE;

            ID3D12Resource* scRes = nullptr;
            if (SUCCEEDED(device_->CreateCommittedResource(
                    &hp, D3D12_HEAP_FLAG_NONE, &scRd, D3D12_RESOURCE_STATE_COMMON,
                    nullptr, IID_PPV_ARGS(&scRes))) && scRes) {
                const UINT srvSlot = cpuSrvAlloc_.alloc();
                if (srvSlot != 0xFFFFFFFFu) {
                    D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{};
                    srvDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
                    srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
                    srvDesc.Shader4ComponentMapping = D3D12_ENCODE_SHADER_4_COMPONENT_MAPPING(
                        0, 1, 2, D3D12_SHADER_COMPONENT_MAPPING_FORCE_VALUE_1);
                    srvDesc.Texture2D.MipLevels = 1u;
                    device_->CreateShaderResourceView(scRes, &srvDesc, cpu_srv_handle(srvSlot));
                    sceneColorCopyTex_ = scRes;
                    sceneColorCopyState_ = D3D12_RESOURCE_STATE_COMMON;
                    sceneColorCopySrvSlot_ = srvSlot;
                } else {
                    scRes->Release();
                }
            }
        }

        // 4) SMAA T2x + Reprojection (LUTs + full-res edges/weights/blend + ping-pong history)
        if (modernOpts_.enableSmaaT2x) {
            auto create_srv_only_tex = [&](UINT w, UINT h, DXGI_FORMAT fmt,
                                           ID3D12Resource*& outRes, UINT& outSrv) {
                D3D12_RESOURCE_DESC rd{};
                rd.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
                rd.Width = w;
                rd.Height = h;
                rd.DepthOrArraySize = 1u;
                rd.MipLevels = 1u;
                rd.Format = fmt;
                rd.SampleDesc.Count = 1u;
                rd.Flags = D3D12_RESOURCE_FLAG_NONE;

                ID3D12Resource* res = nullptr;
                if (SUCCEEDED(device_->CreateCommittedResource(
                        &hp, D3D12_HEAP_FLAG_NONE, &rd, D3D12_RESOURCE_STATE_COMMON,
                        nullptr, IID_PPV_ARGS(&res))) && res) {
                    const UINT srvSlot = cpuSrvAlloc_.alloc();
                    if (srvSlot != 0xFFFFFFFFu) {
                        D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{};
                        srvDesc.Format = fmt;
                        srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
                        srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
                        srvDesc.Texture2D.MipLevels = 1u;
                        device_->CreateShaderResourceView(res, &srvDesc, cpu_srv_handle(srvSlot));
                        outRes = res;
                        outSrv = srvSlot;
                    } else {
                        res->Release();
                    }
                }
            };

            create_srv_only_tex(nr::graphics::smaa::kAreaTexWidth, nr::graphics::smaa::kAreaTexHeight,
                                DXGI_FORMAT_R8G8_UNORM, smaaAreaTex_, smaaAreaSrvSlot_);
            create_srv_only_tex(nr::graphics::smaa::kSearchTexWidth, nr::graphics::smaa::kSearchTexHeight,
                                DXGI_FORMAT_R8_UNORM, smaaSearchTex_, smaaSearchSrvSlot_);
            smaaLutsUploaded_ = false;

            create_rt_srv_tex(backBufferWidth_, backBufferHeight_, DXGI_FORMAT_R8G8_UNORM,
                              smaaEdgesTex_, smaaEdgesState_, smaaEdgesRtvSlot_, smaaEdgesSrvSlot_);
            create_rt_srv_tex(backBufferWidth_, backBufferHeight_, DXGI_FORMAT_R8G8B8A8_UNORM,
                              smaaWeightsTex_, smaaWeightsState_, smaaWeightsRtvSlot_, smaaWeightsSrvSlot_);
            create_rt_srv_tex(backBufferWidth_, backBufferHeight_, DXGI_FORMAT_R8G8B8A8_UNORM,
                              smaaBlendTex_, smaaBlendState_, smaaBlendRtvSlot_, smaaBlendSrvSlot_);
            // Use B8G8R8A8_UNORM for history targets to match swapchain backbuffer format for CopyTextureRegion.
            for (UINT i = 0u; i < 2u; ++i) {
                create_rt_srv_tex(backBufferWidth_, backBufferHeight_, DXGI_FORMAT_B8G8R8A8_UNORM,
                                  smaaHistoryTex_[i], smaaHistoryState_[i],
                                  smaaHistoryRtvSlot_[i], smaaHistorySrvSlot_[i]);
            }
            smaaHistoryValid_ = false;
            smaaHistoryWidth_ = 0u;
            smaaHistoryHeight_ = 0u;
        }
    }

    void release_modern_fx_resources() {
        if (depthCopySrvSlot_ != 0xFFFFFFFFu) { free_cpu_srv_slot(depthCopySrvSlot_); depthCopySrvSlot_ = 0xFFFFFFFFu; }
        safe_release(depthCopyTex_);
        depthCopyState_ = D3D12_RESOURCE_STATE_COMMON;

        if (xegtaoRawRtvSlot_ != 0xFFFFFFFFu) { free_rtv_slot(xegtaoRawRtvSlot_); xegtaoRawRtvSlot_ = 0xFFFFFFFFu; }
        if (xegtaoRawSrvSlot_ != 0xFFFFFFFFu) { free_cpu_srv_slot(xegtaoRawSrvSlot_); xegtaoRawSrvSlot_ = 0xFFFFFFFFu; }
        safe_release(xegtaoRawTex_);
        xegtaoRawState_ = D3D12_RESOURCE_STATE_COMMON;

        if (rtReflectRtvSlot_ != 0xFFFFFFFFu) { free_rtv_slot(rtReflectRtvSlot_); rtReflectRtvSlot_ = 0xFFFFFFFFu; }
        if (rtReflectSrvSlot_ != 0xFFFFFFFFu) { free_cpu_srv_slot(rtReflectSrvSlot_); rtReflectSrvSlot_ = 0xFFFFFFFFu; }
        safe_release(rtReflectTex_);
        rtReflectState_ = D3D12_RESOURCE_STATE_COMMON;

        if (rtReflectTempRtvSlot_ != 0xFFFFFFFFu) { free_rtv_slot(rtReflectTempRtvSlot_); rtReflectTempRtvSlot_ = 0xFFFFFFFFu; }
        if (rtReflectTempSrvSlot_ != 0xFFFFFFFFu) { free_cpu_srv_slot(rtReflectTempSrvSlot_); rtReflectTempSrvSlot_ = 0xFFFFFFFFu; }
        safe_release(rtReflectTempTex_);
        rtReflectTempState_ = D3D12_RESOURCE_STATE_COMMON;

        if (sceneColorCopySrvSlot_ != 0xFFFFFFFFu) { free_cpu_srv_slot(sceneColorCopySrvSlot_); sceneColorCopySrvSlot_ = 0xFFFFFFFFu; }
        safe_release(sceneColorCopyTex_);
        sceneColorCopyState_ = D3D12_RESOURCE_STATE_COMMON;

        if (smaaAreaSrvSlot_ != 0xFFFFFFFFu) { free_cpu_srv_slot(smaaAreaSrvSlot_); smaaAreaSrvSlot_ = 0xFFFFFFFFu; }
        safe_release(smaaAreaTex_);
        if (smaaSearchSrvSlot_ != 0xFFFFFFFFu) { free_cpu_srv_slot(smaaSearchSrvSlot_); smaaSearchSrvSlot_ = 0xFFFFFFFFu; }
        safe_release(smaaSearchTex_);
        smaaLutsUploaded_ = false;

        if (smaaEdgesRtvSlot_ != 0xFFFFFFFFu) { free_rtv_slot(smaaEdgesRtvSlot_); smaaEdgesRtvSlot_ = 0xFFFFFFFFu; }
        if (smaaEdgesSrvSlot_ != 0xFFFFFFFFu) { free_cpu_srv_slot(smaaEdgesSrvSlot_); smaaEdgesSrvSlot_ = 0xFFFFFFFFu; }
        safe_release(smaaEdgesTex_);
        smaaEdgesState_ = D3D12_RESOURCE_STATE_COMMON;

        if (smaaWeightsRtvSlot_ != 0xFFFFFFFFu) { free_rtv_slot(smaaWeightsRtvSlot_); smaaWeightsRtvSlot_ = 0xFFFFFFFFu; }
        if (smaaWeightsSrvSlot_ != 0xFFFFFFFFu) { free_cpu_srv_slot(smaaWeightsSrvSlot_); smaaWeightsSrvSlot_ = 0xFFFFFFFFu; }
        safe_release(smaaWeightsTex_);
        smaaWeightsState_ = D3D12_RESOURCE_STATE_COMMON;

        if (smaaBlendRtvSlot_ != 0xFFFFFFFFu) { free_rtv_slot(smaaBlendRtvSlot_); smaaBlendRtvSlot_ = 0xFFFFFFFFu; }
        if (smaaBlendSrvSlot_ != 0xFFFFFFFFu) { free_cpu_srv_slot(smaaBlendSrvSlot_); smaaBlendSrvSlot_ = 0xFFFFFFFFu; }
        safe_release(smaaBlendTex_);
        smaaBlendState_ = D3D12_RESOURCE_STATE_COMMON;

        for (UINT i = 0u; i < 2u; ++i) {
            if (smaaHistoryRtvSlot_[i] != 0xFFFFFFFFu) { free_rtv_slot(smaaHistoryRtvSlot_[i]); smaaHistoryRtvSlot_[i] = 0xFFFFFFFFu; }
            if (smaaHistorySrvSlot_[i] != 0xFFFFFFFFu) { free_cpu_srv_slot(smaaHistorySrvSlot_[i]); smaaHistorySrvSlot_[i] = 0xFFFFFFFFu; }
            safe_release(smaaHistoryTex_[i]);
            smaaHistoryState_[i] = D3D12_RESOURCE_STATE_COMMON;
        }
        smaaHistoryValid_ = false;
        smaaHistoryWidth_ = 0u;
        smaaHistoryHeight_ = 0u;

        if (lastStaticEnvMap_) {
            lastStaticEnvMap_->Release();
            lastStaticEnvMap_ = nullptr;
        }
        rtReflectReady_ = false;
        rendered3dThisFrame_ = false;
        any3dRenderedThisFrame_ = false;
        postFxDoneThisFrame_ = false;
        rtReflectDoneThisFrame_ = false;
        smaaDoneThisFrame_ = false;
        depthCopiedThisFrame_ = false;
    }

    HRESULT create_swapchain_targets(bool createAutoDs, D3DFORMAT autoDsFmt) {
        for (UINT i = 0; i < kFrameCount; ++i) {
            ID3D12Resource* bbRes = nullptr;
            HRESULT hr = swapChain_->GetBuffer(i, IID_PPV_ARGS(&bbRes));
            if (FAILED(hr) || !bbRes) return hr;
            const UINT rtvSlot = rtvAlloc_.alloc();
            if (rtvSlot == 0xFFFFFFFFu) {
                bbRes->Release();
                return kD3DErrOutOfVideoMemory;
            }
            device_->CreateRenderTargetView(bbRes, nullptr, rtv_handle(rtvSlot));
            auto* surf = new DX12SurfaceWrapper(this, DX12SurfaceWrapper::Kind::SwapChainBackBuffer,
                                                backBufferWidth_, backBufferHeight_,
                                                D3DFMT_X8R8G8B8, D3DUSAGE_RENDERTARGET, D3DPOOL_DEFAULT);
            surf->set_resource(bbRes, true, D3D12_RESOURCE_STATE_PRESENT);
            surf->set_rtv_slot(rtvSlot);
            backBuffers_[i] = surf;
        }

        if (createAutoDs) {
            D3DFORMAT dsFmt = is_depth_d3dfmt(autoDsFmt) ? autoDsFmt : D3DFMT_D24S8;
            if (modernOpts_.enableXeGTAO || modernOpts_.enableVolumetricSmoke || modernOpts_.enableSmaaT2x) {
                HRESULT hr = create_typeless_depth_stencil(backBufferWidth_, backBufferHeight_, dsFmt, &autoDepthStencil_);
                if (FAILED(hr)) return hr;
            } else {
                void* dsObj = nullptr;
                HRESULT hr = CreateDepthStencilSurface(backBufferWidth_, backBufferHeight_, dsFmt, D3DMULTISAMPLE_NONE, &dsObj);
                if (FAILED(hr)) return hr;
                autoDepthStencil_ = static_cast<DX12SurfaceWrapper*>(dsObj);
            }
            currentDs_ = autoDepthStencil_;
            currentDs_->AddRef();
            depthIs16Bit_ = (dsFmt == D3DFMT_D16 || dsFmt == D3DFMT_D16_LOCKABLE);
        }

        create_modern_fx_resources();
        return kD3DOk;
    }

    void release_swapchain_targets() {
        release_modern_fx_resources();
        if (currentRt_) { currentRt_->Release(); currentRt_ = nullptr; }
        if (currentDs_) { currentDs_->Release(); currentDs_ = nullptr; }
        if (autoDepthStencil_) { autoDepthStencil_->Release(); autoDepthStencil_ = nullptr; }
        for (UINT i = 0; i < kFrameCount; ++i) {
            if (backBuffers_[i]) {
                backBuffers_[i]->Release();
                backBuffers_[i] = nullptr;
            }
        }
    }

    void wait_for_fence(UINT64 targetValue) {
        if (!fence_ || targetValue == 0ull) return;
        if (fence_->GetCompletedValue() < targetValue) {
            fence_->SetEventOnCompletion(targetValue, fenceEvent_);
            WaitForSingleObject(fenceEvent_, INFINITE);
        }
    }

    void flush_gpu() {
        if (!cmdQueue_ || !fence_) return;
        if (cmdListOpen_) {
            cmdList_->Close();
            cmdListOpen_ = false;
            ID3D12CommandList* lists[] = {cmdList_};
            cmdQueue_->ExecuteCommandLists(1, lists);
        }
        const UINT64 val = ++nextFenceValue_;
        cmdQueue_->Signal(fence_, val);
        wait_for_fence(val);
        ++frameCounter_;
    }

    void ensure_recording() {
        if (cmdListOpen_ || !cmdList_ || !cmdAllocators_[frameIndex_]) return;
        wait_for_fence(frameFenceValues_[frameIndex_]);
        drain_deferred_releases(frameIndex_);
        cmdAllocators_[frameIndex_]->Reset();
        cmdList_->Reset(cmdAllocators_[frameIndex_], nullptr);
        cmdListOpen_ = true;

        uploadCursor_ = 0ull;
        gpuSrvCursor_ = 0u;
        ++srvTableEpoch_;
        if (srvTableEpoch_ == 0u) {
            std::memset(srvTableHash_, 0, sizeof(srvTableHash_));
            srvTableEpoch_ = 1u;
        }
        cmdState_.reset();

        cmdList_->SetGraphicsRootSignature(rootSignature_);
        ID3D12DescriptorHeap* heaps[2] = {srvGpuHeap_, sampGpuHeap_};
        cmdList_->SetDescriptorHeaps(2, heaps);

        if (defaultAttrVb_) {
            D3D12_VERTEX_BUFFER_VIEW defVbv{};
            defVbv.BufferLocation = defaultAttrVb_->GetGPUVirtualAddress();
            defVbv.SizeInBytes = 256u;
            defVbv.StrideInBytes = 64u;
            cmdList_->IASetVertexBuffers(kDefaultAttrInputSlot, 1u, &defVbv);
        }
    }

    void drain_deferred_releases(UINT idx) {
        auto& q = deferredRelease_[idx];
        for (auto* res : q) {
            if (res) res->Release();
        }
        q.clear();
    }

    UploadAlloc alloc_upload(UINT64 bytes, UINT64 alignment) {
        UINT64 aligned = align_up_u64(uploadCursor_, alignment);
        if (aligned + bytes > kUploadSliceBytes) {
            // Mid-frame ring wrap: flush GPU and restart current slice cleanly.
            flush_gpu();
            ensure_recording();
            aligned = 0ull;
        }
        if (bytes > kUploadSliceBytes) {
            return {};
        }
        const UINT64 baseOffset = static_cast<UINT64>(frameIndex_) * kUploadSliceBytes + aligned;
        uploadCursor_ = aligned + bytes;
        UploadAlloc out{};
        out.cpuPtr = uploadRingMapped_ + baseOffset;
        out.gpuAddr = uploadRing_->GetGPUVirtualAddress() + baseOffset;
        out.offset = baseOffset;
        return out;
    }

    void transition_resource(ID3D12Resource* res, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after) {
        if (!res || before == after || !cmdListOpen_) return;
        D3D12_RESOURCE_BARRIER b{};
        b.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
        b.Transition.pResource = res;
        b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
        b.Transition.StateBefore = before;
        b.Transition.StateAfter = after;
        cmdList_->ResourceBarrier(1u, &b);
    }

    void transition_surface_for_rtv(DX12SurfaceWrapper* rt) {
        if (!rt || !rt->resource()) return;
        if (rt->parent_texture()) {
            transition_resource(rt->resource(), rt->parent_texture()->state(), D3D12_RESOURCE_STATE_RENDER_TARGET);
            rt->parent_texture()->set_state(D3D12_RESOURCE_STATE_RENDER_TARGET);
        } else {
            transition_resource(rt->resource(), rt->state(), D3D12_RESOURCE_STATE_RENDER_TARGET);
            rt->set_state(D3D12_RESOURCE_STATE_RENDER_TARGET);
        }
    }

    void upload_texture_if_dirty(DX12TextureWrapper* tex) {
        if (!tex || !tex->resource() || !tex->is_dirty()) return;
        ensure_recording();
        transition_resource(tex->resource(), tex->state(), D3D12_RESOURCE_STATE_COPY_DEST);
        tex->set_state(D3D12_RESOURCE_STATE_COPY_DEST);

        const D3D12_RESOURCE_DESC resDesc = tex->resource()->GetDesc();
        const UINT mipCount = tex->level_count();
        for (UINT m = 0; m < mipCount; ++m) {
            DX12SurfaceWrapper* surf = tex->mip_surface(m);
            if (!surf || !surf->cpu_dirty() || !surf->cpu_data()) continue;

            D3D12_PLACED_SUBRESOURCE_FOOTPRINT fp{};
            UINT numRows = 0u;
            UINT64 rowSizeInBytes = 0ull;
            UINT64 totalBytes = 0ull;
            device_->GetCopyableFootprints(&resDesc, m, 1u, 0ull, &fp, &numRows, &rowSizeInBytes, &totalBytes);

            UploadAlloc up = alloc_upload(totalBytes, D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT);
            if (!up.cpuPtr) continue;

            const auto* src = surf->cpu_data();
            auto* dst = static_cast<std::uint8_t*>(up.cpuPtr);
            const UINT srcPitch = surf->row_pitch();
            const UINT dstPitch = fp.Footprint.RowPitch;

            if (surf->d3d_format() == D3DFMT_R8G8B8) {
                for (UINT y = 0; y < surf->height(); ++y) {
                    const std::uint8_t* sRow = src + static_cast<std::size_t>(y) * srcPitch;
                    std::uint8_t* dRow = dst + static_cast<std::size_t>(y) * dstPitch;
                    for (UINT x = 0; x < surf->width(); ++x) {
                        dRow[x * 4 + 0] = sRow[x * 3 + 0];
                        dRow[x * 4 + 1] = sRow[x * 3 + 1];
                        dRow[x * 4 + 2] = sRow[x * 3 + 2];
                        dRow[x * 4 + 3] = 255u;
                    }
                }
            } else if (surf->d3d_format() == D3DFMT_A4R4G4B4 || surf->d3d_format() == D3DFMT_X4R4G4B4) {
                const bool opaque = (surf->d3d_format() == D3DFMT_X4R4G4B4);
                for (UINT y = 0; y < surf->height(); ++y) {
                    const auto* sRow = reinterpret_cast<const std::uint16_t*>(src + static_cast<std::size_t>(y) * srcPitch);
                    std::uint8_t* dRow = dst + static_cast<std::size_t>(y) * dstPitch;
                    for (UINT x = 0; x < surf->width(); ++x) {
                        const std::uint16_t v = sRow[x];
                        const std::uint8_t b = static_cast<std::uint8_t>((v & 0x000Fu) * 17u);
                        const std::uint8_t g = static_cast<std::uint8_t>(((v >> 4) & 0x000Fu) * 17u);
                        const std::uint8_t r = static_cast<std::uint8_t>(((v >> 8) & 0x000Fu) * 17u);
                        const std::uint8_t a = opaque ? 255u : static_cast<std::uint8_t>(((v >> 12) & 0x000Fu) * 17u);
                        dRow[x * 4 + 0] = b;
                        dRow[x * 4 + 1] = g;
                        dRow[x * 4 + 2] = r;
                        dRow[x * 4 + 3] = a;
                    }
                }
            } else if (surf->d3d_format() == D3DFMT_L6V5U5) {
                for (UINT y = 0; y < surf->height(); ++y) {
                    const auto* sRow = reinterpret_cast<const std::uint16_t*>(src + static_cast<std::size_t>(y) * srcPitch);
                    auto* dRow = reinterpret_cast<std::int8_t*>(dst + static_cast<std::size_t>(y) * dstPitch);
                    for (UINT x = 0; x < surf->width(); ++x) {
                        const std::uint16_t v = sRow[x];
                        dRow[x * 4 + 0] = static_cast<std::int8_t>((v & 0x1Fu) << 3);
                        dRow[x * 4 + 1] = static_cast<std::int8_t>(((v >> 5) & 0x1Fu) << 3);
                        dRow[x * 4 + 2] = static_cast<std::int8_t>((((v >> 10) & 0x3Fu) << 1));
                        dRow[x * 4 + 3] = 127;
                    }
                }
            } else {
                const std::size_t copyBytes = static_cast<std::size_t>((std::min)(static_cast<UINT64>(srcPitch), rowSizeInBytes));
                if (srcPitch == dstPitch && copyBytes == srcPitch) {
                    std::memcpy(dst, src, static_cast<std::size_t>(numRows) * copyBytes);
                } else {
                    for (UINT r = 0; r < numRows; ++r) {
                        std::memcpy(dst + static_cast<std::size_t>(r) * dstPitch,
                                    src + static_cast<std::size_t>(r) * srcPitch, copyBytes);
                    }
                }
            }

            D3D12_TEXTURE_COPY_LOCATION dstLoc{};
            dstLoc.pResource = tex->resource();
            dstLoc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
            dstLoc.SubresourceIndex = m;

            D3D12_TEXTURE_COPY_LOCATION srcLoc{};
            srcLoc.pResource = uploadRing_;
            srcLoc.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
            srcLoc.PlacedFootprint = fp;
            srcLoc.PlacedFootprint.Offset = up.offset;

            cmdList_->CopyTextureRegion(&dstLoc, 0u, 0u, 0u, &srcLoc, nullptr);
            surf->set_cpu_dirty(false);
        }

        transition_resource(tex->resource(), D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        tex->set_state(D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        tex->clear_dirty();
    }

    UINT get_or_create_sampler(UINT stage) {
        // Canonicalize unbound texture stages to default sampler slot 0 so stale
        // TSS state on unused stages never causes combinatorial sampler explosions.
        if (!boundTextures_[stage]) {
            return 0u;
        }
        SamplerKey key;
        std::memset(&key, 0, sizeof(key));
        key.addrU = static_cast<std::uint8_t>(tss_[stage][13]);
        key.addrV = static_cast<std::uint8_t>(tss_[stage][14]);
        key.addrW = static_cast<std::uint8_t>(tss_[stage][25]);
        key.magFilter = static_cast<std::uint8_t>(tss_[stage][16]);
        key.minFilter = static_cast<std::uint8_t>(tss_[stage][17]);
        key.mipFilter = static_cast<std::uint8_t>(tss_[stage][18]);
        const DWORD maxAniso = tss_[stage][21];
        key.maxAniso = static_cast<std::uint8_t>(maxAniso == 0u ? 16u : (std::min)(maxAniso, DWORD(16)));
        const bool usesBorder = (key.addrU == D3DTADDRESS_BORDER || key.addrV == D3DTADDRESS_BORDER ||
                                 key.addrW == D3DTADDRESS_BORDER);
        key.borderColor = usesBorder ? tss_[stage][15] : 0u;
        float lodBias = dword_as_float(tss_[stage][19]);
        if (!std::isfinite(lodBias) || lodBias == 0.0f) {
            lodBias = 0.0f;
            key.mipLodBiasBits = 0u;
        } else {
            lodBias = (std::max)(-16.0f, (std::min)(15.99f, lodBias));
            std::memcpy(&key.mipLodBiasBits, &lodBias, sizeof(lodBias));
        }

        for (const auto& e : samplerCache_) {
            if (e.key == key) return e.cpuSlot;
        }

        const UINT slot = cpuSampAlloc_.alloc();
        if (slot == 0xFFFFFFFFu) {
            return 0u;
        }

        D3D12_SAMPLER_DESC desc{};
        const bool aniso = (key.minFilter == D3DTEXF_ANISOTROPIC || key.magFilter == D3DTEXF_ANISOTROPIC || key.maxAniso > 1u);
        if (aniso) {
            desc.Filter = D3D12_FILTER_ANISOTROPIC;
            desc.MaxAnisotropy = key.maxAniso;
        } else {
            const bool minL = (key.minFilter != D3DTEXF_POINT);
            const bool magL = (key.magFilter != D3DTEXF_POINT);
            const bool mipL = (key.mipFilter != D3DTEXF_POINT && key.mipFilter != D3DTEXF_NONE);
            if (minL && magL && mipL) desc.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR;
            else if (minL && magL) desc.Filter = D3D12_FILTER_MIN_MAG_LINEAR_MIP_POINT;
            else if (!minL && !magL && !mipL) desc.Filter = D3D12_FILTER_MIN_MAG_MIP_POINT;
            else desc.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR;
            desc.MaxAnisotropy = 1u;
        }
        desc.AddressU = map_d3d_address(key.addrU);
        desc.AddressV = map_d3d_address(key.addrV);
        desc.AddressW = map_d3d_address(key.addrW);
        desc.MipLODBias = lodBias;
        desc.ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER;
        color_u32_to_float4(key.borderColor, desc.BorderColor);
        desc.MinLOD = 0.0f;
        desc.MaxLOD = (key.mipFilter == D3DTEXF_NONE) ? 0.0f : D3D12_FLOAT32_MAX;

        device_->CreateSampler(&desc, cpu_samp_handle(slot));
        samplerCache_.push_back({key, slot});
        return slot;
    }

    void resolve_active_shaders(ShaderId& outVs, ShaderId& outPs, const ParsedVertexShader*& outParsedVs) const {
        outParsedVs = nullptr;
        if (currentVertexShader_ & 1u) {
            const DWORD slot = currentVertexShader_ >> 1;
            if (slot > 0u && slot <= vertexShaders_.size() && vertexShaders_[slot - 1]) {
                outParsedVs = vertexShaders_[slot - 1];
                outVs = outParsedVs->defaultVsId;
                outPs = outParsedVs->defaultPsId;

                if (outParsedVs->isFx1Candidate) {
                    const DWORD op0 = tss_[0][D3DTSS_COLOROP];
                    if (op0 == D3DTOP_BUMPENVMAPLUMINANCE) {
                        outVs = ShaderId::Fx1BumpEnvLumVS;
                        outPs = ShaderId::Fx1BumpEnvLumPS;
                    } else if (op0 == D3DTOP_BUMPENVMAP) {
                        outVs = ShaderId::Fx1BumpEnvNoLumVS;
                        outPs = ShaderId::Fx1BumpEnvNoLumPS;
                    } else {
                        outVs = ShaderId::Fx0EnvMapShinyVS;
                        outPs = ShaderId::Fx0EnvMapShinyPS;
                    }
                }
                if (outVs != ShaderId::ShadowVolumeVS &&
                    currentPixelShader_ != 0u && currentPixelShader_ <= pixelShaders_.size() &&
                    pixelShaders_[currentPixelShader_ - 1] != ShaderId::Count) {
                    outPs = pixelShaders_[currentPixelShader_ - 1];
                }
                return;
            }
        }

        // Fixed-function pipeline (FVF) -> Ui2d, VolumetricSmoke, Particle, or FfpWorld SM 6.0 shaders
        const DWORD fvf = currentVertexShader_;
        if ((fvf & D3DFVF_POSITION_MASK) == D3DFVF_XYZRHW) {
            if (modernOpts_.enableVolumetricSmoke &&
                (fvf & D3DFVF_DIFFUSE) != 0u &&
                (fvf & D3DFVF_TEXCOUNT_MASK) >= D3DFVF_TEX1 &&
                renderStates_[D3DRS_ZENABLE] != 0u &&
                renderStates_[D3DRS_ZWRITEENABLE] == 0u &&
                renderStates_[D3DRS_ALPHABLENDENABLE] != 0u &&
                renderStates_[D3DRS_SRCBLEND] == D3DBLEND_SRCALPHA &&
                renderStates_[D3DRS_DESTBLEND] == D3DBLEND_INVSRCALPHA &&
                tss_[0][D3DTSS_COLOROP] == D3DTOP_MODULATE &&
                boundTextures_[0] != nullptr) {
                outVs = ShaderId::VolumetricSmokeVS;
                outPs = ShaderId::VolumetricSmokePS;
            } else {
                outVs = ShaderId::Ui2dVS;
                outPs = ShaderId::Ui2dPS;
            }
        } else if ((fvf & D3DFVF_NORMAL) == 0u && (fvf & D3DFVF_DIFFUSE) != 0u &&
                   ((fvf & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX1) &&
                   renderStates_[D3DRS_ALPHABLENDENABLE] != 0u &&
                   renderStates_[D3DRS_ZWRITEENABLE] == 0u) {
            outVs = ShaderId::ParticleVS;
            outPs = ShaderId::ParticlePS;
        } else {
            outVs = ShaderId::FfpWorldVS;
            outPs = ShaderId::FfpWorldPS;
        }
    }

    static bool find_decl_attr(const ParsedVertexShader* pvs, Word reg, DeclAttr& out) {
        if (!pvs) return false;
        for (const auto& a : pvs->attrs) {
            if (a.reg == reg) {
                out = a;
                return true;
            }
        }
        return false;
    }

    static D3D12_INPUT_ELEMENT_DESC make_default_elem(const char* sem, UINT idx, DXGI_FORMAT fmt, UINT offsetBytes) {
        D3D12_INPUT_ELEMENT_DESC e{};
        e.SemanticName = sem;
        e.SemanticIndex = idx;
        e.Format = fmt;
        e.InputSlot = kDefaultAttrInputSlot;
        e.AlignedByteOffset = offsetBytes;
        e.InputSlotClass = D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA;
        e.InstanceDataStepRate = 0u;
        return e;
    }

    static D3D12_INPUT_ELEMENT_DESC make_stream_elem(const char* sem, UINT idx, DXGI_FORMAT fmt, UINT slot, UINT offsetBytes) {
        D3D12_INPUT_ELEMENT_DESC e{};
        e.SemanticName = sem;
        e.SemanticIndex = idx;
        e.Format = fmt;
        e.InputSlot = slot;
        e.AlignedByteOffset = offsetBytes;
        e.InputSlotClass = D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA;
        e.InstanceDataStepRate = 0u;
        return e;
    }

    void build_input_layout(ShaderId vsId, const ParsedVertexShader* pvs,
                            D3D12_INPUT_ELEMENT_DESC outElems[16], UINT& outCount,
                            UINT* outUsedStreams = nullptr) const {
        outCount = 0u;
        UINT usedStreams = 0u;

        auto push_elem = [&](const D3D12_INPUT_ELEMENT_DESC& e) {
            if (outCount < 16u) outElems[outCount++] = e;
        };

        // Helper for custom D3D8 vertex declaration lookup.
        auto push_decl_or_default = [&](const char* sem, UINT semIdx, Word reg, DXGI_FORMAT fallbackFmt, UINT defOff) {
            DeclAttr a{};
            if (find_decl_attr(pvs, reg, a) && a.stream < 16u &&
                (a.stream == 0u || streams_[a.stream].vb != nullptr)) {
                push_elem(make_stream_elem(sem, semIdx, a.format, a.stream, a.offset));
                usedStreams |= (1u << a.stream);
            } else {
                push_elem(make_default_elem(sem, semIdx, fallbackFmt, defOff));
            }
        };

        if (pvs) {
            bool matchedCustom = true;
            switch (vsId) {
            case ShaderId::CarMegaVS:
                push_decl_or_default("POSITION", 0, 0, DXGI_FORMAT_R32G32B32_FLOAT, 32u);
                push_decl_or_default("NORMAL",   0, 3, DXGI_FORMAT_R32G32B32_FLOAT, 0u);
                push_decl_or_default("COLOR",    0, 5, DXGI_FORMAT_R32G32B32A32_FLOAT, 16u);
                push_decl_or_default("TEXCOORD", 0, 7, DXGI_FORMAT_R32G32_FLOAT, 32u);
                push_decl_or_default("TEXCOORD", 1, 8, DXGI_FORMAT_R32G32_FLOAT, 32u);
                push_decl_or_default("TEXCOORD", 2, 9, DXGI_FORMAT_R32G32_FLOAT, 32u);
                push_decl_or_default("TEXCOORD", 3, 10, DXGI_FORMAT_R32G32_FLOAT, 32u);
                break;
            case ShaderId::Fx0EnvMapOnlyVS:
            case ShaderId::Fx2DynLightVS:
            case ShaderId::ShadowVolumeVS:
                push_decl_or_default("POSITION", 0, 0, DXGI_FORMAT_R32G32B32_FLOAT, 32u);
                push_decl_or_default("NORMAL",   0, 3, DXGI_FORMAT_R32G32B32_FLOAT, 0u);
                push_decl_or_default("COLOR",    0, 5, DXGI_FORMAT_R32G32B32A32_FLOAT, 16u);
                break;
            case ShaderId::Fx0EnvMapShinyVS:
                push_decl_or_default("POSITION", 0, 0, DXGI_FORMAT_R32G32B32_FLOAT, 32u);
                push_decl_or_default("NORMAL",   0, 3, DXGI_FORMAT_R32G32B32_FLOAT, 0u);
                push_decl_or_default("COLOR",    1, 6, DXGI_FORMAT_R32G32B32A32_FLOAT, 16u);
                push_decl_or_default("TEXCOORD", 0, 7, DXGI_FORMAT_R32G32_FLOAT, 32u);
                push_decl_or_default("TEXCOORD", 1, 9, DXGI_FORMAT_R32G32_FLOAT, 32u);
                break;
            case ShaderId::Fx1BumpEnvLumVS:
            case ShaderId::Fx1BumpEnvNoLumVS:
                push_decl_or_default("POSITION", 0, 0, DXGI_FORMAT_R32G32B32_FLOAT, 32u);
                push_decl_or_default("NORMAL",   0, 3, DXGI_FORMAT_R32G32B32_FLOAT, 0u);
                push_decl_or_default("COLOR",    1, 6, DXGI_FORMAT_R32_FLOAT, 32u);
                push_decl_or_default("TEXCOORD", 0, 7, DXGI_FORMAT_R32G32_FLOAT, 32u);
                push_decl_or_default("TEXCOORD", 1, 9, DXGI_FORMAT_R32G32_FLOAT, 32u);
                break;
            case ShaderId::Fx3WithShinyVS:
                push_decl_or_default("POSITION", 0, 0, DXGI_FORMAT_R32G32B32_FLOAT, 32u);
                push_decl_or_default("NORMAL",   0, 4, DXGI_FORMAT_R32G32B32_FLOAT, 0u);
                push_decl_or_default("COLOR",    0, 7, DXGI_FORMAT_R32G32B32A32_FLOAT, 16u);
                push_decl_or_default("TEXCOORD", 0, 8, DXGI_FORMAT_R32G32_FLOAT, 32u);
                push_decl_or_default("TEXCOORD", 1, 10, DXGI_FORMAT_R32G32_FLOAT, 32u);
                push_decl_or_default("TEXCOORD", 2, 12, DXGI_FORMAT_R32G32_FLOAT, 32u);
                break;
            case ShaderId::Fx3NoShinyVS:
                push_decl_or_default("POSITION", 0, 0, DXGI_FORMAT_R32G32B32_FLOAT, 32u);
                push_decl_or_default("NORMAL",   0, 4, DXGI_FORMAT_R32G32B32_FLOAT, 0u);
                push_decl_or_default("COLOR",    0, 7, DXGI_FORMAT_R32G32B32A32_FLOAT, 16u);
                push_decl_or_default("TEXCOORD", 0, 8, DXGI_FORMAT_R32G32_FLOAT, 32u);
                push_decl_or_default("TEXCOORD", 1, 10, DXGI_FORMAT_R32G32_FLOAT, 32u);
                break;
            default:
                matchedCustom = false;
                break;
            }
            if (matchedCustom) {
                if (outUsedStreams) *outUsedStreams = usedStreams ? usedStreams : 1u;
                return;
            }
        }

        // Parse FVF offsets for Ui2dVS, ParticleVS, and FfpWorldVS.
        const DWORD fvf = (currentVertexShader_ & 1u) ? 0u : currentVertexShader_;
        UINT off = 0u;
        UINT posOff = 0u;
        bool hasRhw = false;
        const DWORD posType = fvf & D3DFVF_POSITION_MASK;
        if (posType == D3DFVF_XYZRHW) {
            hasRhw = true;
            posOff = off;
            off += 16u;
        } else if (posType == D3DFVF_XYZB1) {
            posOff = off;
            off += 16u;
        } else if (posType == D3DFVF_XYZB2) {
            posOff = off;
            off += 20u;
        } else if (posType == D3DFVF_XYZB3) {
            posOff = off;
            off += 24u;
        } else if (posType == D3DFVF_XYZB4) {
            posOff = off;
            off += 28u;
        } else if (posType == D3DFVF_XYZB5) {
            posOff = off;
            off += 32u;
        } else {
            posOff = off;
            off += 12u;
        }
        bool hasNormal = false;
        UINT normOff = 0u;
        if (fvf & D3DFVF_NORMAL) {
            hasNormal = true;
            normOff = off;
            off += 12u;
        }
        if (fvf & D3DFVF_PSIZE) off += 4u;
        bool hasDiffuse = false;
        UINT diffOff = 0u;
        if (fvf & D3DFVF_DIFFUSE) {
            hasDiffuse = true;
            diffOff = off;
            off += 4u;
        }
        if (fvf & D3DFVF_SPECULAR) off += 4u;
        const UINT texCount = (fvf & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
        UINT texOff[8]{};
        auto tex_coord_bytes = [&](UINT idx) -> UINT {
            const DWORD bits = (fvf >> (16u + idx * 2u)) & 0x3u;
            switch (bits) {
            case 1u: return 12u; // 3 floats
            case 2u: return 16u; // 4 floats
            case 3u: return 4u;  // 1 float
            default: return 8u;  // 2 floats
            }
        };
        const UINT maxTc = (std::min)(texCount, 8u);
        for (UINT ti = 0u; ti < maxTc; ++ti) {
            texOff[ti] = off;
            off += tex_coord_bytes(ti);
        }
        const UINT tc0 = tss_[0][11] & 0xFFFFu; // D3DTSS_TEXCOORDINDEX stage 0
        const UINT tc1 = tss_[1][11] & 0xFFFFu; // D3DTSS_TEXCOORDINDEX stage 1
        const UINT effTc0 = (tc0 < maxTc) ? tc0 : 0u;
        const UINT effTc1 = (tc1 < maxTc) ? tc1 : 0u;
        const bool hasUv0 = (maxTc >= 1u);
        const bool hasUv1 = (maxTc >= 1u);

        if (vsId == ShaderId::Ui2dVS || vsId == ShaderId::VolumetricSmokeVS) {
            push_elem(make_stream_elem("POSITION", 0, hasRhw ? DXGI_FORMAT_R32G32B32A32_FLOAT : DXGI_FORMAT_R32G32B32_FLOAT, 0u, posOff));
            push_elem(hasDiffuse ? make_stream_elem("COLOR", 0, DXGI_FORMAT_B8G8R8A8_UNORM, 0u, diffOff)
                                 : make_default_elem("COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 16u));
            push_elem(hasUv0 ? make_stream_elem("TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0u, texOff[effTc0])
                             : make_default_elem("TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 32u));
        } else if (vsId == ShaderId::ParticleVS) {
            push_elem(make_stream_elem("POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0u, posOff));
            push_elem(hasDiffuse ? make_stream_elem("COLOR", 0, DXGI_FORMAT_B8G8R8A8_UNORM, 0u, diffOff)
                                 : make_default_elem("COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 16u));
            push_elem(hasUv0 ? make_stream_elem("TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0u, texOff[effTc0])
                             : make_default_elem("TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 32u));
        } else {
            push_elem(make_stream_elem("POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0u, posOff));
            push_elem(hasNormal ? make_stream_elem("NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0u, normOff)
                                : make_default_elem("NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0u));
            push_elem(hasDiffuse ? make_stream_elem("COLOR", 0, DXGI_FORMAT_B8G8R8A8_UNORM, 0u, diffOff)
                                 : make_default_elem("COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 16u));
            push_elem(hasUv0 ? make_stream_elem("TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0u, texOff[effTc0])
                             : make_default_elem("TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 32u));
            push_elem(hasUv1 ? make_stream_elem("TEXCOORD", 1, DXGI_FORMAT_R32G32_FLOAT, 0u, texOff[effTc1])
                             : make_default_elem("TEXCOORD", 1, DXGI_FORMAT_R32G32_FLOAT, 32u));
        }
        if (outUsedStreams) *outUsedStreams = 1u;
    }

    void load_vs_mat_t(UINT reg, float dst[16]) const {
        float tmp[16];
        std::memcpy(tmp, &vsConst_[reg][0], 64);
        mat_transpose(tmp, dst);
    }

    void pack_frame_cb(ShaderId vsId, const DX12SurfaceWrapper* rt, FrameCBData& frame) {
        std::memset(&frame, 0, sizeof(frame));
        cachedUnjitteredViewProjValid_ = false;
        const bool customVs = (currentVertexShader_ & 1u) != 0u;
        if (customVs) {
            switch (vsId) {
            case ShaderId::CarMegaVS:
                load_vs_mat_t(0u, frame.gMatWorld);
                load_vs_mat_t(4u, frame.gMatWorldView);
                load_vs_mat_t(8u, frame.gMatViewProject);
                load_vs_mat_t(12u, frame.gMatWorldViewProject);
                std::memcpy(frame.gEyePosition, vsConst_[19], 16);
                std::memcpy(cachedUnjitteredViewProj_, frame.gMatViewProject, 64);
                cachedUnjitteredViewProjValid_ = true;
                break;
            case ShaderId::Fx0EnvMapOnlyVS:
            case ShaderId::Fx0EnvMapShinyVS:
            case ShaderId::Fx1BumpEnvLumVS:
            case ShaderId::Fx1BumpEnvNoLumVS:
                load_vs_mat_t(0u, frame.gMatWorld);
                load_vs_mat_t(4u, frame.gMatViewProject);
                std::memcpy(frame.gEyePosition, vsConst_[8], 16);
                load_vs_mat_t(14u, frame.gMatWorldViewProject);
                load_vs_mat_t(18u, frame.gMatWorldView);
                std::memcpy(cachedUnjitteredViewProj_, frame.gMatViewProject, 64);
                cachedUnjitteredViewProjValid_ = true;
                break;
            case ShaderId::Fx2DynLightVS:
                load_vs_mat_t(0u, frame.gMatWorldViewProject);
                load_vs_mat_t(21u, frame.gMatWorldView);
                break;
            case ShaderId::Fx3WithShinyVS:
            case ShaderId::Fx3NoShinyVS:
                load_vs_mat_t(0u, frame.gMatWorld);
                load_vs_mat_t(4u, frame.gMatWorldViewProject);
                load_vs_mat_t(12u, frame.gMatWorldView);
                break;
            case ShaderId::ShadowVolumeVS:
                load_vs_mat_t(0u, frame.gMatWorldViewProject);
                break;
            default:
                load_vs_mat_t(0u, frame.gMatWorld);
                load_vs_mat_t(4u, frame.gMatWorldView);
                load_vs_mat_t(8u, frame.gMatViewProject);
                load_vs_mat_t(12u, frame.gMatWorldViewProject);
                std::memcpy(frame.gEyePosition, vsConst_[19], 16);
                std::memcpy(cachedUnjitteredViewProj_, frame.gMatViewProject, 64);
                cachedUnjitteredViewProjValid_ = true;
                break;
            }
        } else {
            if (viewProjDirty_) {
                mat_mul(matView_, matProj_, cachedMatViewProj_);
                viewProjDirty_ = false;
            }
            std::memcpy(frame.gMatWorld, matWorld_, 64);
            mat_mul(matWorld_, matView_, frame.gMatWorldView);
            std::memcpy(frame.gMatViewProject, cachedMatViewProj_, 64);
            mat_mul(matWorld_, cachedMatViewProj_, frame.gMatWorldViewProject);
            std::memcpy(cachedUnjitteredViewProj_, cachedMatViewProj_, 64);
            cachedUnjitteredViewProjValid_ = true;
            // Approximate camera world position from view matrix translation.
            frame.gEyePosition[0] = -(matView_[12] * matView_[0] + matView_[13] * matView_[1] + matView_[14] * matView_[2]);
            frame.gEyePosition[1] = -(matView_[12] * matView_[4] + matView_[13] * matView_[5] + matView_[14] * matView_[6]);
            frame.gEyePosition[2] = -(matView_[12] * matView_[8] + matView_[13] * matView_[9] + matView_[14] * matView_[10]);
            frame.gEyePosition[3] = 1.0f;

            if (vsId == ShaderId::VolumetricSmokeVS) {
                // Inverse view matrix (3x3 transpose + eyePos in row 3) for world-space 3D smoke FBM
                frame.gMatWorld[0]  = matView_[0];  frame.gMatWorld[1]  = matView_[4];  frame.gMatWorld[2]  = matView_[8];  frame.gMatWorld[3]  = 0.0f;
                frame.gMatWorld[4]  = matView_[1];  frame.gMatWorld[5]  = matView_[5];  frame.gMatWorld[6]  = matView_[9];  frame.gMatWorld[7]  = 0.0f;
                frame.gMatWorld[8]  = matView_[2];  frame.gMatWorld[9]  = matView_[6];  frame.gMatWorld[10] = matView_[10]; frame.gMatWorld[11] = 0.0f;
                frame.gMatWorld[12] = frame.gEyePosition[0];
                frame.gMatWorld[13] = frame.gEyePosition[1];
                frame.gMatWorld[14] = frame.gEyePosition[2];
                frame.gMatWorld[15] = 1.0f;

                const float* proj = (std::fabs(last3dProj_[0]) > 0.01f) ? last3dProj_ : matProj_;
                frame.gMatWorldView[0] = (std::fabs(proj[0]) > 1e-5f) ? (1.0f / proj[0]) : 0.75f;
                frame.gMatWorldView[5] = (std::fabs(proj[5]) > 1e-5f) ? (1.0f / proj[5]) : 0.56f;
            }
        }

        // SMAA T2x subpixel projection jitter (+/-0.25 px alternating) on fullscreen 3D main-backbuffer draws only.
        // Non-fullscreen viewports (e.g. Weekend / Player Info previews) run unjittered SMAA 1x to prevent bobbing.
        // cachedUnjitteredViewProj_ remains unjittered so static objects have exact zero velocity.
        if (modernOpts_.enableSmaaT2x && currentRt_ == nullptr &&
            vsId != ShaderId::Ui2dVS && vsId != ShaderId::VolumetricSmokeVS) {
            const UINT effVpW = viewport_.Width > 0u ? viewport_.Width : (rt ? rt->width() : backBufferWidth_);
            const UINT effVpH = viewport_.Height > 0u ? viewport_.Height : (rt ? rt->height() : backBufferHeight_);
            const bool isFullscreen3d =
                (effVpW * 4u >= backBufferWidth_ * 3u && effVpH * 4u >= backBufferHeight_ * 3u);
            const bool is3dProj = customVs ||
                (std::fabs(matProj_[0]) > 0.01f && std::fabs(matProj_[5]) > 0.01f && matProj_[11] > 0.5f);
            if (is3dProj && isFullscreen3d) {
                const float jitterX = (smaaFrameIdx_ & 1u) ? 0.25f : -0.25f;
                const float jitterY = (smaaFrameIdx_ & 1u) ? -0.25f : 0.25f;
                const float jx = jitterX * (2.0f / static_cast<float>((std::max)(1u, effVpW)));
                const float jy = -jitterY * (2.0f / static_cast<float>((std::max)(1u, effVpH)));
                apply_clip_jitter(frame.gMatWorldViewProject, jx, jy);
                if (cachedUnjitteredViewProjValid_) {
                    apply_clip_jitter(frame.gMatViewProject, jx, jy);
                }
            }
        }

        // Fog parameters
        const bool fogOn = renderStates_[D3DRS_FOGENABLE] != 0u;
        const DWORD fogMode = renderStates_[D3DRS_FOGTABLEMODE] != D3DFOG_NONE
                                  ? renderStates_[D3DRS_FOGTABLEMODE]
                                  : renderStates_[D3DRS_FOGVERTEXMODE];
        frame.gFogParams[0] = dword_as_float(renderStates_[D3DRS_FOGSTART]);
        frame.gFogParams[1] = dword_as_float(renderStates_[D3DRS_FOGEND]);
        frame.gFogParams[2] = dword_as_float(renderStates_[D3DRS_FOGDENSITY]);
        frame.gFogParams[3] = fogOn ? static_cast<float>(fogMode) : 0.0f;
        color_u32_to_float4(renderStates_[D3DRS_FOGCOLOR], frame.gFogColor);

        // Pre-transformed D3DFVF_XYZRHW (Ui2dVS & VolumetricSmokeVS) vertices are already in
        // render-target pixel coordinates [0..rtW, 0..rtH], so map against full RT size while the
        // rasterizer uses a full-RT viewport and a viewport_-clamped scissor rect.
        const bool isScreenSpace = (vsId == ShaderId::Ui2dVS || vsId == ShaderId::VolumetricSmokeVS);
        const float vpW = (isScreenSpace && rt)
                              ? static_cast<float>((std::max)(1u, rt->width()))
                              : static_cast<float>((std::max)(1ul, viewport_.Width));
        const float vpH = (isScreenSpace && rt)
                              ? static_cast<float>((std::max)(1u, rt->height()))
                              : static_cast<float>((std::max)(1ul, viewport_.Height));
        frame.gViewportParams[0] = vpW;
        frame.gViewportParams[1] = vpH;
        frame.gViewportParams[2] = 1.0f / vpW;
        frame.gViewportParams[3] = 1.0f / vpH;
    }

    void pack_light_cb(ShaderId vsId, LightMaterialCBData& lm) const {
        std::memset(&lm, 0, sizeof(lm));
        const bool customVs = (currentVertexShader_ & 1u) != 0u;
        const bool lightingOn = !customVs && (renderStates_[D3DRS_LIGHTING] != 0u);
        bool anyLight = false;
        if (customVs) {
            switch (vsId) {
            case ShaderId::CarMegaVS:
                std::memcpy(lm.gLightDir, vsConst_[16], 16);
                lm.gLightDir[3] = 1.0f;
                std::memcpy(lm.gLightAmbient, vsConst_[17], 16);
                std::memcpy(lm.gLightDiffuse, vsConst_[18], 16);
                break;
            case ShaderId::Fx3WithShinyVS:
            case ShaderId::Fx3NoShinyVS:
                std::memcpy(lm.gLightDir, vsConst_[8], 16);
                lm.gLightDir[3] = 1.0f;
                std::memcpy(lm.gLightAmbient, vsConst_[9], 16);
                std::memcpy(lm.gLightDiffuse, vsConst_[10], 16);
                break;
            case ShaderId::ShadowVolumeVS:
                std::memcpy(lm.gLightDir, vsConst_[4], 16);
                lm.gLightDir[3] = 1.0f;
                break;
            default:
                lm.gLightDir[3] = 1.0f;
                break;
            }
        } else {
            color_u32_to_float4(renderStates_[D3DRS_AMBIENT], lm.gLightAmbient);
            for (UINT i = 0; i < 8u; ++i) {
                if (lightEnabled_[i]) {
                    anyLight = true;
                    lm.gLightDir[0] = -lights_[i].Direction.x;
                    lm.gLightDir[1] = -lights_[i].Direction.y;
                    lm.gLightDir[2] = -lights_[i].Direction.z;
                    lm.gLightDiffuse[0] = lights_[i].Diffuse.r;
                    lm.gLightDiffuse[1] = lights_[i].Diffuse.g;
                    lm.gLightDiffuse[2] = lights_[i].Diffuse.b;
                    lm.gLightDiffuse[3] = lights_[i].Diffuse.a;
                    lm.gLightAmbient[0] += lights_[i].Ambient.r;
                    lm.gLightAmbient[1] += lights_[i].Ambient.g;
                    lm.gLightAmbient[2] += lights_[i].Ambient.b;
                    break;
                }
            }
            lm.gLightDir[3] = (lightingOn && anyLight) ? 1.0f : 0.0f;
            if (vsId == ShaderId::VolumetricSmokeVS) {
                std::memcpy(lm.gLightDir, last3dLightDir_, 16);
            }
        }
        if (customVs || (lightingOn && anyLight)) {
            lm.gMaterialDiffuse[0] = material_.Diffuse.r;
            lm.gMaterialDiffuse[1] = material_.Diffuse.g;
            lm.gMaterialDiffuse[2] = material_.Diffuse.b;
            lm.gMaterialDiffuse[3] = material_.Diffuse.a;
        } else {
            lm.gMaterialDiffuse[0] = 1.0f;
            lm.gMaterialDiffuse[1] = 1.0f;
            lm.gMaterialDiffuse[2] = 1.0f;
            lm.gMaterialDiffuse[3] = 1.0f;
        }
        lm.gMaterialEmissive[0] = material_.Emissive.r;
        lm.gMaterialEmissive[1] = material_.Emissive.g;
        lm.gMaterialEmissive[2] = material_.Emissive.b;
        if (renderStates_[D3DRS_ALPHATESTENABLE] != 0u) {
            const DWORD alphaFunc = renderStates_[D3DRS_ALPHAFUNC];
            const float ref = static_cast<float>(renderStates_[D3DRS_ALPHAREF] & 0xFFu);
            if (alphaFunc == D3DCMP_ALWAYS) {
                lm.gMaterialEmissive[3] = -1.0f;
            } else if (alphaFunc == D3DCMP_GREATER) {
                lm.gMaterialEmissive[3] = (ref + 0.5f) / 255.0f;
            } else {
                lm.gMaterialEmissive[3] = ref / 255.0f;
            }
        } else {
            lm.gMaterialEmissive[3] = -1.0f;
        }
        color_u32_to_float4(renderStates_[D3DRS_TEXTUREFACTOR], lm.gTextureFactor);

        auto stage_uses_texture = [&](UINT s) -> bool {
            if (!boundTextures_[s]) return false;
            const DWORD cop = tss_[s][D3DTSS_COLOROP];
            if (cop == D3DTOP_DISABLE) return false;
            const DWORD ca1 = tss_[s][D3DTSS_COLORARG1] & D3DTA_SELECTMASK;
            const DWORD ca2 = tss_[s][D3DTSS_COLORARG2] & D3DTA_SELECTMASK;
            bool colorUsesTex = false;
            if (cop == D3DTOP_SELECTARG1) colorUsesTex = (ca1 == D3DTA_TEXTURE);
            else if (cop == D3DTOP_SELECTARG2) colorUsesTex = (ca2 == D3DTA_TEXTURE);
            else colorUsesTex = (ca1 == D3DTA_TEXTURE || ca2 == D3DTA_TEXTURE);
            if (colorUsesTex) return true;
            const bool hasTexCoords = customVs ||
                                      (((currentVertexShader_ & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT) > 0u);
            if (!hasTexCoords) return false;
            const DWORD aop = tss_[s][D3DTSS_ALPHAOP];
            if (aop == D3DTOP_DISABLE) return false;
            const DWORD aa1 = tss_[s][D3DTSS_ALPHAARG1] & D3DTA_SELECTMASK;
            const DWORD aa2 = tss_[s][D3DTSS_ALPHAARG2] & D3DTA_SELECTMASK;
            if (aop == D3DTOP_SELECTARG1) return aa1 == D3DTA_TEXTURE;
            if (aop == D3DTOP_SELECTARG2) return aa2 == D3DTA_TEXTURE;
            return (aa1 == D3DTA_TEXTURE || aa2 == D3DTA_TEXTURE);
        };
        const bool tex0On = stage_uses_texture(0u);
        const bool tex1On = stage_uses_texture(1u);
        std::uint32_t stage0Mode = 0u;
        if (tex0On) {
            const DWORD cop0 = tss_[0][D3DTSS_COLOROP];
            const DWORD ca1_0 = tss_[0][D3DTSS_COLORARG1] & D3DTA_SELECTMASK;
            const DWORD aop0 = tss_[0][D3DTSS_ALPHAOP];
            const DWORD aa1_0 = tss_[0][D3DTSS_ALPHAARG1] & D3DTA_SELECTMASK;
            const DWORD aa2_0 = tss_[0][D3DTSS_ALPHAARG2] & D3DTA_SELECTMASK;
            const bool alphaUsesTfactor =
                (aop0 == D3DTOP_SELECTARG1 && aa1_0 == D3DTA_TFACTOR) ||
                (aop0 == D3DTOP_SELECTARG2 && aa2_0 == D3DTA_TFACTOR) ||
                ((aop0 == D3DTOP_MODULATE || aop0 == D3DTOP_MODULATE2X) &&
                 (aa1_0 == D3DTA_TFACTOR || aa2_0 == D3DTA_TFACTOR));
            if (alphaUsesTfactor) {
                if (aop0 == D3DTOP_MODULATE2X) {
                    stage0Mode = 5u;
                } else if (aop0 == D3DTOP_MODULATE) {
                    stage0Mode = 4u;
                } else {
                    stage0Mode = 6u;
                }
            } else if (cop0 == D3DTOP_SELECTARG1 && ca1_0 == D3DTA_TEXTURE) {
                stage0Mode = 2u;
            } else if (cop0 == D3DTOP_SELECTARG1 && ca1_0 == D3DTA_DIFFUSE &&
                       aop0 == D3DTOP_SELECTARG1 && aa1_0 == D3DTA_TEXTURE) {
                stage0Mode = 3u;
            } else {
                stage0Mode = 1u;
            }
        }
        lm.gStageConfig[0] = stage0Mode;
        lm.gStageConfig[1] = tex1On ? 1u : 0u;
        lm.gStageConfig[2] = map_d3d_stage_op(tss_[1][D3DTSS_COLOROP]);
        lm.gStageConfig[3] = map_d3d_stage_op(tss_[1][D3DTSS_ALPHAOP]);
    }

    void pack_effect_cb(ShaderId vsId, EffectCBData& fx) const {
        std::memset(&fx, 0, sizeof(fx));
        mat_identity(fx.gEnvRotate);
        fx.gEnvParams[0] = 5.0f;
        fx.gEnvParams[1] = 30.0f;
        if (currentVertexShader_ & 1u) {
            switch (vsId) {
            case ShaderId::CarMegaVS:
                if (vsConst_[20][0] > 0.0f) fx.gEnvParams[0] = vsConst_[20][0];
                load_vs_mat_t(21u, fx.gEnvRotate);
                break;
            case ShaderId::Fx0EnvMapOnlyVS:
            case ShaderId::Fx0EnvMapShinyVS:
            case ShaderId::Fx1BumpEnvLumVS:
            case ShaderId::Fx1BumpEnvNoLumVS:
                if (vsConst_[9][0] > 0.0f) fx.gEnvParams[0] = vsConst_[9][0];
                load_vs_mat_t(10u, fx.gEnvRotate);
                break;
            case ShaderId::ShadowVolumeVS:
                if (vsConst_[60][0] > 0.0f) fx.gEnvParams[1] = vsConst_[60][0];
                break;
            default:
                break;
            }
        }
        fx.gBumpEnvMat[0] = dword_as_float(tss_[0][D3DTSS_BUMPENVMAT00]);
        fx.gBumpEnvMat[1] = dword_as_float(tss_[0][D3DTSS_BUMPENVMAT01]);
        fx.gBumpEnvMat[2] = dword_as_float(tss_[0][D3DTSS_BUMPENVMAT10]);
        fx.gBumpEnvMat[3] = dword_as_float(tss_[0][D3DTSS_BUMPENVMAT11]);
        fx.gBumpLumParams[0] = dword_as_float(tss_[0][D3DTSS_BUMPENVLSCALE]);
        fx.gBumpLumParams[1] = dword_as_float(tss_[0][D3DTSS_BUMPENVLOFFSET]);
        color_u32_to_float4(renderStates_[D3DRS_TEXTUREFACTOR], fx.gShadowColor);
    }

    void pack_dyn_light_cb(ShaderId vsId, DynLightCBData& dyn) const {
        std::memset(&dyn, 0, sizeof(dyn));
        mat_identity(dyn.gMatLightmapOrientationT);
        if (currentVertexShader_ & 1u) {
            if (vsId == ShaderId::CarMegaVS) {
                load_vs_mat_t(25u, dyn.gMatLightmapOrientationT);
                std::memcpy(dyn.gLightmapPos, vsConst_[29], 16);
                dyn.gDynFadeParams[0] = vsConst_[30][0];
                dyn.gDynFadeParams[1] = vsConst_[31][0];
                dyn.gDynFadeParams[2] = vsConst_[32][0];
                dyn.gDynFadeParams[3] = vsConst_[33][0];
                dyn.gDynScaleParams[0] = vsConst_[34][0];
                dyn.gDynScaleParams[1] = vsConst_[35][0];
                dyn.gDynScaleParams[2] = vsConst_[36][0];
                dyn.gDynScaleParams[3] = vsConst_[37][0];
            } else if (vsId == ShaderId::Fx2DynLightVS) {
                load_vs_mat_t(8u, dyn.gMatLightmapOrientationT);
                std::memcpy(dyn.gLightmapPos, vsConst_[12], 16);
                dyn.gDynFadeParams[0] = vsConst_[13][0];
                dyn.gDynFadeParams[1] = vsConst_[14][0];
                dyn.gDynFadeParams[2] = vsConst_[15][0];
                dyn.gDynFadeParams[3] = vsConst_[16][0];
                dyn.gDynScaleParams[0] = vsConst_[17][0];
                dyn.gDynScaleParams[1] = vsConst_[18][0];
                dyn.gDynScaleParams[2] = vsConst_[19][0];
                dyn.gDynScaleParams[3] = vsConst_[20][0];
            }
        }
    }

    void rehash_pso_table(std::size_t newCap) {
        psoHashBuckets_.resize(newCap);
        for (std::size_t i = 0; i < newCap; ++i) psoHashBuckets_[i] = 0xFFFFFFFFu;
        const std::size_t mask = newCap - 1u;
        for (std::size_t idx = 0; idx < psoCache_.size(); ++idx) {
            std::size_t slot = static_cast<std::size_t>(psoCache_[idx].hash) & mask;
            while (psoHashBuckets_[slot] != 0xFFFFFFFFu) {
                slot = (slot + 1u) & mask;
            }
            psoHashBuckets_[slot] = static_cast<UINT>(idx);
        }
    }

    ID3D12PipelineState* get_or_create_pso(const PsoKey& key, const D3D12_INPUT_ELEMENT_DESC* layout, UINT layoutCount) {
        const std::uint64_t keyHash = fnv1a_hash(&key, sizeof(PsoKey));
        if (lastPso_ && lastPsoHash_ == keyHash && lastPsoKey_ == key) {
            return lastPso_;
        }
        if (!psoHashBuckets_.empty()) {
            const std::size_t mask = psoHashBuckets_.size() - 1u;
            std::size_t slot = static_cast<std::size_t>(keyHash) & mask;
            while (psoHashBuckets_[slot] != 0xFFFFFFFFu) {
                const auto& entry = psoCache_[psoHashBuckets_[slot]];
                if (entry.hash == keyHash && entry.key == key) {
                    lastPsoHash_ = keyHash;
                    lastPsoKey_ = key;
                    lastPso_ = entry.pso;
                    return entry.pso;
                }
                slot = (slot + 1u) & mask;
            }
        }

        const CompiledShaderBlob& vsBlob = get_compiled_shader(key.vsId);
        const CompiledShaderBlob& psBlob = get_compiled_shader(key.psId);
        if (!vsBlob.dxil_bytes || !psBlob.dxil_bytes) return nullptr;

        D3D12_GRAPHICS_PIPELINE_STATE_DESC desc{};
        desc.pRootSignature = rootSignature_;
        desc.VS.pShaderBytecode = vsBlob.dxil_bytes;
        desc.VS.BytecodeLength = vsBlob.dxil_byte_count;
        desc.PS.pShaderBytecode = psBlob.dxil_bytes;
        desc.PS.BytecodeLength = psBlob.dxil_byte_count;
        desc.InputLayout.pInputElementDescs = layout;
        desc.InputLayout.NumElements = layoutCount;

        desc.BlendState.AlphaToCoverageEnable = FALSE;
        desc.BlendState.IndependentBlendEnable = FALSE;
        auto& rt0 = desc.BlendState.RenderTarget[0];
        rt0.BlendEnable = key.blendEnable ? TRUE : FALSE;
        rt0.SrcBlend = map_d3d_blend(key.srcBlend, false);
        rt0.DestBlend = map_d3d_blend(key.dstBlend, false);
        rt0.BlendOp = map_d3d_blend_op(key.blendOp);
        rt0.SrcBlendAlpha = map_d3d_blend(key.srcBlend, true);
        rt0.DestBlendAlpha = map_d3d_blend(key.dstBlend, true);
        rt0.BlendOpAlpha = map_d3d_blend_op(key.blendOp);
        rt0.RenderTargetWriteMask = key.colorWriteMask & 0xFu;

        desc.SampleMask = 0xFFFFFFFFu;

        desc.RasterizerState.FillMode = (key.fillMode == D3DFILL_WIREFRAME) ? D3D12_FILL_MODE_WIREFRAME : D3D12_FILL_MODE_SOLID;
        if (key.cullMode == D3DCULL_NONE) desc.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
        else if (key.cullMode == D3DCULL_CW) desc.RasterizerState.CullMode = D3D12_CULL_MODE_FRONT;
        else desc.RasterizerState.CullMode = D3D12_CULL_MODE_BACK;
        desc.RasterizerState.FrontCounterClockwise = FALSE;
        desc.RasterizerState.DepthBias = key.depthBias;
        desc.RasterizerState.DepthBiasClamp = 0.0f;
        desc.RasterizerState.SlopeScaledDepthBias = 0.0f;
        desc.RasterizerState.DepthClipEnable = TRUE;

        desc.DepthStencilState.DepthEnable = (key.depthEnable && key.dsvFormat != DXGI_FORMAT_UNKNOWN) ? TRUE : FALSE;
        desc.DepthStencilState.DepthWriteMask = key.depthWrite ? D3D12_DEPTH_WRITE_MASK_ALL : D3D12_DEPTH_WRITE_MASK_ZERO;
        desc.DepthStencilState.DepthFunc = map_d3d_cmp(key.depthFunc);
        desc.DepthStencilState.StencilEnable = (key.stencilEnable && key.dsvFormat == DXGI_FORMAT_D24_UNORM_S8_UINT) ? TRUE : FALSE;
        desc.DepthStencilState.StencilReadMask = key.stencilReadMask;
        desc.DepthStencilState.StencilWriteMask = key.stencilWriteMask;
        desc.DepthStencilState.FrontFace.StencilFailOp = map_d3d_stencil_op(key.stencilFail);
        desc.DepthStencilState.FrontFace.StencilDepthFailOp = map_d3d_stencil_op(key.stencilZFail);
        desc.DepthStencilState.FrontFace.StencilPassOp = map_d3d_stencil_op(key.stencilPass);
        desc.DepthStencilState.FrontFace.StencilFunc = map_d3d_cmp(key.stencilFunc);
        desc.DepthStencilState.BackFace = desc.DepthStencilState.FrontFace;

        desc.PrimitiveTopologyType = key.topoType;
        desc.NumRenderTargets = 1u;
        desc.RTVFormats[0] = key.rtvFormat;
        desc.DSVFormat = key.dsvFormat;
        desc.SampleDesc.Count = 1u;

        ID3D12PipelineState* pso = nullptr;
        const HRESULT hr = device_->CreateGraphicsPipelineState(&desc, IID_PPV_ARGS(&pso));
        if (FAILED(hr) || !pso) return nullptr;

        const UINT newIdx = static_cast<UINT>(psoCache_.size());
        psoCache_.push_back({keyHash, key, pso});
        if (psoHashBuckets_.empty() || (psoCache_.size() * 2u) >= psoHashBuckets_.size()) {
            const std::size_t nextCap = psoHashBuckets_.empty() ? 256u : psoHashBuckets_.size() * 2u;
            rehash_pso_table(nextCap);
        } else {
            const std::size_t mask = psoHashBuckets_.size() - 1u;
            std::size_t slot = static_cast<std::size_t>(keyHash) & mask;
            while (psoHashBuckets_[slot] != 0xFFFFFFFFu) {
                slot = (slot + 1u) & mask;
            }
            psoHashBuckets_[slot] = newIdx;
        }
        lastPsoHash_ = keyHash;
        lastPsoKey_ = key;
        lastPso_ = pso;
        return pso;
    }

    static std::uint32_t hash_slot_quad(const UINT slots[4]) {
        std::uint32_t h = 2166136261u;
        for (UINT i = 0; i < 4u; ++i) {
            h ^= slots[i];
            h *= 16777619u;
        }
        return h;
    }

    UINT get_or_alloc_gpu_sampler_table(const UINT cpuSlots[4]) {
        const std::uint32_t mask = kSampTableHashSize - 1u;
        std::uint32_t idx = hash_slot_quad(cpuSlots) & mask;
        for (UINT probe = 0u; probe < kSampTableHashSize; ++probe) {
            auto& entry = sampTableHash_[idx];
            if (!entry.used) {
                if (gpuSampCursor_ + 4u > kMaxGpuSamplerDescriptors) {
                    return 0u; // Fall back to pre-populated default sampler table 0 (never flush_gpu!)
                }
                const UINT base = gpuSampCursor_;
                gpuSampCursor_ += 4u;
                const D3D12_CPU_DESCRIPTOR_HANDLE dstStart = gpu_samp_cpu_handle(base);
                const UINT dstSize = 4u;
                D3D12_CPU_DESCRIPTOR_HANDLE srcHandles[4]{
                    cpu_samp_handle(cpuSlots[0]), cpu_samp_handle(cpuSlots[1]),
                    cpu_samp_handle(cpuSlots[2]), cpu_samp_handle(cpuSlots[3])
                };
                const UINT srcSizes[4]{1u, 1u, 1u, 1u};
                device_->CopyDescriptors(1u, &dstStart, &dstSize, 4u, srcHandles, srcSizes,
                                         D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER);
                entry.used = true;
                for (UINT s = 0; s < 4u; ++s) entry.cpuSlots[s] = cpuSlots[s];
                entry.gpuBase = base;
                return base;
            }
            if (entry.cpuSlots[0] == cpuSlots[0] && entry.cpuSlots[1] == cpuSlots[1] &&
                entry.cpuSlots[2] == cpuSlots[2] && entry.cpuSlots[3] == cpuSlots[3]) {
                return entry.gpuBase;
            }
            idx = (idx + 1u) & mask;
        }
        return 0u;
    }

    bool find_cached_gpu_srv_table(const UINT cpuSlots[4], UINT& outGpuBase) const {
        const std::uint32_t mask = kSrvTableHashSize - 1u;
        std::uint32_t idx = hash_slot_quad(cpuSlots) & mask;
        for (UINT probe = 0u; probe < 16u; ++probe) {
            const auto& entry = srvTableHash_[idx];
            if (entry.epoch != srvTableEpoch_) return false;
            if (entry.cpuSlots[0] == cpuSlots[0] && entry.cpuSlots[1] == cpuSlots[1] &&
                entry.cpuSlots[2] == cpuSlots[2] && entry.cpuSlots[3] == cpuSlots[3]) {
                outGpuBase = entry.gpuBase;
                return true;
            }
            idx = (idx + 1u) & mask;
        }
        return false;
    }

    UINT alloc_gpu_srv_table(const UINT cpuSlots[4]) {
        const UINT base = frameIndex_ * kGpuSrvSliceDescriptors + gpuSrvCursor_;
        gpuSrvCursor_ += 4u;
        const D3D12_CPU_DESCRIPTOR_HANDLE dstStart = gpu_srv_cpu_handle(base);
        const UINT dstSize = 4u;
        D3D12_CPU_DESCRIPTOR_HANDLE srcHandles[4]{
            cpu_srv_handle(cpuSlots[0]), cpu_srv_handle(cpuSlots[1]),
            cpu_srv_handle(cpuSlots[2]), cpu_srv_handle(cpuSlots[3])
        };
        const UINT srcSizes[4]{1u, 1u, 1u, 1u};
        device_->CopyDescriptors(1u, &dstStart, &dstSize, 4u, srcHandles, srcSizes,
                                 D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

        const std::uint32_t mask = kSrvTableHashSize - 1u;
        std::uint32_t idx = hash_slot_quad(cpuSlots) & mask;
        for (UINT probe = 0u; probe < 16u; ++probe) {
            auto& entry = srvTableHash_[idx];
            if (entry.epoch != srvTableEpoch_) {
                entry.epoch = srvTableEpoch_;
                for (UINT s = 0; s < 4u; ++s) entry.cpuSlots[s] = cpuSlots[s];
                entry.gpuBase = base;
                break;
            }
            idx = (idx + 1u) & mask;
        }
        return base;
    }

    bool snapshot_scene_depth() {
        if (!autoDepthStencil_ || !autoDepthStencil_->resource() || !depthCopyTex_ ||
            depthCopySrvSlot_ == 0xFFFFFFFFu || !cmdListOpen_) {
            return false;
        }
        ID3D12Resource* srcDs = autoDepthStencil_->resource();
        transition_resource(srcDs, autoDepthStencil_->state(), D3D12_RESOURCE_STATE_COPY_SOURCE);
        transition_resource(depthCopyTex_, depthCopyState_, D3D12_RESOURCE_STATE_COPY_DEST);
        cmdList_->CopyResource(depthCopyTex_, srcDs);
        transition_resource(srcDs, D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_DEPTH_WRITE);
        autoDepthStencil_->set_state(D3D12_RESOURCE_STATE_DEPTH_WRITE);
        transition_resource(depthCopyTex_, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        depthCopyState_ = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
        depthCopiedThisFrame_ = true;
        return true;
    }

    void run_xegtao_pass(DX12SurfaceWrapper* bb) {
        if (!modernOpts_.enableXeGTAO || !xegtaoRawTex_ || xegtaoRawRtvSlot_ == 0xFFFFFFFFu ||
            xegtaoRawSrvSlot_ == 0xFFFFFFFFu || !depthCopyTex_ || depthCopySrvSlot_ == 0xFFFFFFFFu ||
            !bb || !bb->resource() || bb->rtv_slot() == 0xFFFFFFFFu) {
            return;
        }
        const float p00 = last3dProj_[0];
        const float p11 = last3dProj_[5];
        const float p22 = last3dProj_[10];
        const float p32 = last3dProj_[14];
        if (std::fabs(p00) < 1e-5f || std::fabs(p11) < 1e-5f) {
            return;
        }
        if (!snapshot_scene_depth()) {
            return;
        }

        const float w = static_cast<float>((std::max)(1u, backBufferWidth_));
        const float h = static_cast<float>((std::max)(1u, backBufferHeight_));
        const UINT aoW = (std::max)(1u, xegtaoWidth_);
        const UINT aoH = (std::max)(1u, xegtaoHeight_);
        const float aoWf = static_cast<float>(aoW);
        const float aoHf = static_cast<float>(aoH);

        XeGTAOCBData rawCb{};
        rawCb.gProjParams[0] = 1.0f / p00;
        rawCb.gProjParams[1] = 1.0f / p11;
        rawCb.gProjParams[2] = p22;
        rawCb.gProjParams[3] = p32;
        rawCb.gViewportParams[0] = aoWf;
        rawCb.gViewportParams[1] = aoHf;
        rawCb.gViewportParams[2] = 1.0f / aoWf;
        rawCb.gViewportParams[3] = 1.0f / aoHf;
        rawCb.gAoParams[0] = 1.15f;
        rawCb.gAoParams[1] = 1.60f;
        rawCb.gAoParams[2] = 0.6f;
        rawCb.gAoParams[3] = 0.5f * aoHf * std::fabs(p11);
        rawCb.gQualityParams[0] = 4.0f;
        rawCb.gQualityParams[1] = 4.0f;
        rawCb.gQualityParams[2] = 0.2f;
        rawCb.gQualityParams[3] = static_cast<float>(frameCounter_ & 63ull);
        rawCb.gDenoiseParams[0] = 1.25f;
        rawCb.gDenoiseParams[1] = 0.04f;
        rawCb.gDenoiseParams[2] = 0.85f;
        rawCb.gDenoiseParams[3] = 180.0f;

        XeGTAOCBData denoiseCb = rawCb;
        denoiseCb.gViewportParams[0] = w;
        denoiseCb.gViewportParams[1] = h;
        denoiseCb.gViewportParams[2] = 1.0f / w;
        denoiseCb.gViewportParams[3] = 1.0f / h;
        denoiseCb.gAoParams[3] = 0.5f * h * std::fabs(p11);

        const UINT64 cbStride = align_up_u64(sizeof(XeGTAOCBData), 256ull);
        UploadAlloc cbAlloc = alloc_upload(2ull * cbStride, 256ull);
        if (!cbAlloc.cpuPtr) return;
        std::memcpy(cbAlloc.cpuPtr, &rawCb, sizeof(XeGTAOCBData));
        std::memcpy(static_cast<std::uint8_t*>(cbAlloc.cpuPtr) + cbStride, &denoiseCb, sizeof(XeGTAOCBData));

        PsoKey rawKey;
        std::memset(&rawKey, 0, sizeof(rawKey));
        rawKey.vsId = ShaderId::FullscreenVS;
        rawKey.psId = ShaderId::XeGtaoPS;
        rawKey.rtvFormat = DXGI_FORMAT_R8_UNORM;
        rawKey.dsvFormat = DXGI_FORMAT_UNKNOWN;
        rawKey.topoType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
        rawKey.colorWriteMask = 0xFu;
        rawKey.cullMode = D3DCULL_NONE;
        rawKey.fillMode = D3DFILL_SOLID;
        ID3D12PipelineState* rawPso = get_or_create_pso(rawKey, nullptr, 0u);

        PsoKey denoiseKey;
        std::memset(&denoiseKey, 0, sizeof(denoiseKey));
        denoiseKey.vsId = ShaderId::FullscreenVS;
        denoiseKey.psId = ShaderId::XeGtaoDenoisePS;
        denoiseKey.rtvFormat = bb->dxgi_format();
        denoiseKey.dsvFormat = DXGI_FORMAT_UNKNOWN;
        denoiseKey.topoType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
        denoiseKey.blendEnable = 1u;
        denoiseKey.srcBlend = D3DBLEND_ZERO;
        denoiseKey.dstBlend = D3DBLEND_SRCCOLOR;
        denoiseKey.blendOp = D3DBLENDOP_ADD;
        denoiseKey.colorWriteMask = 0x7u; // RGB only, preserve backbuffer alpha
        denoiseKey.cullMode = D3DCULL_NONE;
        denoiseKey.fillMode = D3DFILL_SOLID;
        ID3D12PipelineState* denoisePso = get_or_create_pso(denoiseKey, nullptr, 0u);
        if (!rawPso || !denoisePso) return;

        const UINT sampSlots[4]{pointClampSampSlot_, linearClampSampSlot_, 0u, 0u};
        const UINT sampBase = get_or_alloc_gpu_sampler_table(sampSlots);

        const UINT rawSrvSlots[4]{depthCopySrvSlot_, 0u, 0u, 0u};
        UINT rawSrvBase = 0u;
        if (!find_cached_gpu_srv_table(rawSrvSlots, rawSrvBase)) {
            rawSrvBase = alloc_gpu_srv_table(rawSrvSlots);
        }

        const UINT denoiseSrvSlots[4]{depthCopySrvSlot_, xegtaoRawSrvSlot_, 0u, 0u};
        UINT denoiseSrvBase = 0u;
        if (!find_cached_gpu_srv_table(denoiseSrvSlots, denoiseSrvBase)) {
            denoiseSrvBase = alloc_gpu_srv_table(denoiseSrvSlots);
        }

        // Pass 1: Half-resolution Raw XeGTAO into xegtaoRawTex_
        transition_resource(xegtaoRawTex_, xegtaoRawState_, D3D12_RESOURCE_STATE_RENDER_TARGET);
        xegtaoRawState_ = D3D12_RESOURCE_STATE_RENDER_TARGET;

        const D3D12_CPU_DESCRIPTOR_HANDLE rawRtv = rtv_handle(xegtaoRawRtvSlot_);
        cmdList_->OMSetRenderTargets(1u, &rawRtv, FALSE, nullptr);

        D3D12_VIEWPORT halfVp{0.0f, 0.0f, aoWf, aoHf, 0.0f, 1.0f};
        D3D12_RECT halfScissor{0, 0, static_cast<LONG>(aoW), static_cast<LONG>(aoH)};
        cmdList_->RSSetViewports(1u, &halfVp);
        cmdList_->RSSetScissorRects(1u, &halfScissor);
        cmdList_->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        cmdList_->SetPipelineState(rawPso);
        cmdList_->SetGraphicsRootConstantBufferView(0u, cbAlloc.gpuAddr);
        cmdList_->SetGraphicsRootDescriptorTable(4u, gpu_srv_gpu_handle(rawSrvBase));
        cmdList_->SetGraphicsRootDescriptorTable(5u, gpu_samp_gpu_handle(sampBase));
        cmdList_->DrawInstanced(3u, 1u, 0u, 0u);

        // Pass 2: Full-resolution depth-aware bilateral upsample/denoise + multiplicative composite onto backbuffer
        transition_resource(xegtaoRawTex_, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        xegtaoRawState_ = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;

        transition_surface_for_rtv(bb);
        const D3D12_CPU_DESCRIPTOR_HANDLE bbRtv = rtv_handle(bb->rtv_slot());
        cmdList_->OMSetRenderTargets(1u, &bbRtv, FALSE, nullptr);

        D3D12_VIEWPORT fullVp{0.0f, 0.0f, w, h, 0.0f, 1.0f};
        D3D12_RECT fullScissor{0, 0, static_cast<LONG>(backBufferWidth_), static_cast<LONG>(backBufferHeight_)};
        const UINT clipW = last3dViewport_.Width > 0u ? last3dViewport_.Width : backBufferWidth_;
        const UINT clipH = last3dViewport_.Height > 0u ? last3dViewport_.Height : backBufferHeight_;
        D3D12_RECT aoScissor{
            (std::max)(0L, static_cast<LONG>(last3dViewport_.X)),
            (std::max)(0L, static_cast<LONG>(last3dViewport_.Y)),
            (std::min)(static_cast<LONG>(backBufferWidth_), static_cast<LONG>(last3dViewport_.X + clipW)),
            (std::min)(static_cast<LONG>(backBufferHeight_), static_cast<LONG>(last3dViewport_.Y + clipH))
        };
        if (aoScissor.right <= aoScissor.left || aoScissor.bottom <= aoScissor.top) {
            aoScissor = fullScissor;
        }
        cmdList_->RSSetViewports(1u, &fullVp);
        cmdList_->RSSetScissorRects(1u, &aoScissor);
        cmdList_->SetPipelineState(denoisePso);
        cmdList_->SetGraphicsRootConstantBufferView(0u, cbAlloc.gpuAddr + cbStride);
        cmdList_->SetGraphicsRootDescriptorTable(4u, gpu_srv_gpu_handle(denoiseSrvBase));
        cmdList_->DrawInstanced(3u, 1u, 0u, 0u);
    }

    void run_rt_reflect_pass(DX12SurfaceWrapper* bb) {
        if (!modernOpts_.enableRealtimeReflections || !rtReflectTex_ || !rtReflectTempTex_ ||
            !sceneColorCopyTex_ || rtReflectRtvSlot_ == 0xFFFFFFFFu || rtReflectSrvSlot_ == 0xFFFFFFFFu ||
            rtReflectTempRtvSlot_ == 0xFFFFFFFFu || rtReflectTempSrvSlot_ == 0xFFFFFFFFu ||
            sceneColorCopySrvSlot_ == 0xFFFFFFFFu || !bb || !bb->resource()) {
            return;
        }

        // Ensure optional static envmap fallback is uploaded and in SRV state
        UINT fallbackSrvSlot = 0u;
        float fallbackWeight = 0.0f;
        if (lastStaticEnvMap_ && lastStaticEnvMap_->resource() &&
            lastStaticEnvMap_->srv_cpu_slot() != 0xFFFFFFFFu) {
            upload_texture_if_dirty(lastStaticEnvMap_);
            transition_resource(lastStaticEnvMap_->resource(), lastStaticEnvMap_->state(),
                                D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
            lastStaticEnvMap_->set_state(D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
            fallbackSrvSlot = lastStaticEnvMap_->srv_cpu_slot();
            fallbackWeight = 0.35f;
        }

        // Copy backbuffer -> sceneColorCopyTex_
        transition_resource(bb->resource(), bb->state(), D3D12_RESOURCE_STATE_COPY_SOURCE);
        transition_resource(sceneColorCopyTex_, sceneColorCopyState_, D3D12_RESOURCE_STATE_COPY_DEST);
        cmdList_->CopyResource(sceneColorCopyTex_, bb->resource());
        transition_resource(bb->resource(), D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
        bb->set_state(D3D12_RESOURCE_STATE_RENDER_TARGET);
        transition_resource(sceneColorCopyTex_, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        sceneColorCopyState_ = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;

        PsoKey prefilterKey;
        std::memset(&prefilterKey, 0, sizeof(prefilterKey));
        prefilterKey.vsId = ShaderId::FullscreenVS;
        prefilterKey.psId = ShaderId::RtReflectPrefilterPS;
        prefilterKey.rtvFormat = DXGI_FORMAT_R8G8B8A8_UNORM;
        prefilterKey.dsvFormat = DXGI_FORMAT_UNKNOWN;
        prefilterKey.topoType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
        prefilterKey.colorWriteMask = 0xFu;
        prefilterKey.cullMode = D3DCULL_NONE;
        prefilterKey.fillMode = D3DFILL_SOLID;
        ID3D12PipelineState* prefilterPso = get_or_create_pso(prefilterKey, nullptr, 0u);

        PsoKey blurKey = prefilterKey;
        blurKey.psId = ShaderId::RtReflectBlurPS;
        ID3D12PipelineState* blurPso = get_or_create_pso(blurKey, nullptr, 0u);
        if (!prefilterPso || !blurPso) return;

        const float invRefl = 1.0f / static_cast<float>(kRtReflectSize);
        RtReflectCBData cb{};
        std::memcpy(cb.gMatViewProject, last3dViewProj_, 64);
        cb.gEyePosition[0] = last3dEyePos_[0];
        cb.gEyePosition[1] = last3dEyePos_[1];
        cb.gEyePosition[2] = last3dEyePos_[2];
        cb.gEyePosition[3] = 120.0f;

        const float lLenSq = last3dLightDir_[0] * last3dLightDir_[0] +
                             last3dLightDir_[1] * last3dLightDir_[1] +
                             last3dLightDir_[2] * last3dLightDir_[2];
        if (lLenSq > 1e-4f) {
            cb.gLightDir[0] = last3dLightDir_[0];
            cb.gLightDir[1] = last3dLightDir_[1];
            cb.gLightDir[2] = last3dLightDir_[2];
        } else {
            cb.gLightDir[0] = 0.4f;
            cb.gLightDir[1] = 0.3f;
            cb.gLightDir[2] = 0.866f;
        }
        cb.gLightDir[3] = 0.85f;

        cb.gSkyZenithColor[0] = 0.24f;
        cb.gSkyZenithColor[1] = 0.46f;
        cb.gSkyZenithColor[2] = 0.78f;
        cb.gSkyZenithColor[3] = 0.40f;
        cb.gSkyHorizonColor[0] = 0.68f;
        cb.gSkyHorizonColor[1] = 0.78f;
        cb.gSkyHorizonColor[2] = 0.88f;
        cb.gSkyHorizonColor[3] = fallbackWeight;
        cb.gGroundColor[0] = 0.16f;
        cb.gGroundColor[1] = 0.17f;
        cb.gGroundColor[2] = 0.19f;
        cb.gGroundColor[3] = 0.85f;
        cb.gPrefilterParams[0] = invRefl;
        cb.gPrefilterParams[1] = invRefl;
        cb.gPrefilterParams[2] = 0.015f;
        cb.gPrefilterParams[3] = 0.22f;
        cb.gBlurDir[0] = invRefl;
        cb.gBlurDir[1] = 0.0f;
        cb.gBlurDir[2] = 0.15f;
        cb.gBlurDir[3] = 0.0f;

        UploadAlloc cbH = alloc_upload(align_up_u64(sizeof(RtReflectCBData), 256ull), 256ull);
        if (!cbH.cpuPtr) return;
        std::memcpy(cbH.cpuPtr, &cb, sizeof(RtReflectCBData));

        cb.gBlurDir[0] = 0.0f;
        cb.gBlurDir[1] = invRefl;
        UploadAlloc cbV = alloc_upload(align_up_u64(sizeof(RtReflectCBData), 256ull), 256ull);
        if (!cbV.cpuPtr) return;
        std::memcpy(cbV.cpuPtr, &cb, sizeof(RtReflectCBData));

        const UINT sampSlots[4]{linearClampSampSlot_, linearClampSampSlot_, 0u, 0u};
        const UINT sampBase = get_or_alloc_gpu_sampler_table(sampSlots);

        const UINT prefilterSrvSlots[4]{sceneColorCopySrvSlot_, fallbackSrvSlot, 0u, 0u};
        UINT prefilterSrvBase = 0u;
        if (!find_cached_gpu_srv_table(prefilterSrvSlots, prefilterSrvBase)) {
            prefilterSrvBase = alloc_gpu_srv_table(prefilterSrvSlots);
        }

        const UINT blurHSrvSlots[4]{rtReflectSrvSlot_, 0u, 0u, 0u};
        UINT blurHSrvBase = 0u;
        if (!find_cached_gpu_srv_table(blurHSrvSlots, blurHSrvBase)) {
            blurHSrvBase = alloc_gpu_srv_table(blurHSrvSlots);
        }

        const UINT blurVSrvSlots[4]{rtReflectTempSrvSlot_, 0u, 0u, 0u};
        UINT blurVSrvBase = 0u;
        if (!find_cached_gpu_srv_table(blurVSrvSlots, blurVSrvBase)) {
            blurVSrvBase = alloc_gpu_srv_table(blurVSrvSlots);
        }

        D3D12_VIEWPORT reflVp{0.0f, 0.0f, static_cast<float>(kRtReflectSize), static_cast<float>(kRtReflectSize), 0.0f, 1.0f};
        D3D12_RECT reflScissor{0, 0, static_cast<LONG>(kRtReflectSize), static_cast<LONG>(kRtReflectSize)};
        cmdList_->RSSetViewports(1u, &reflVp);
        cmdList_->RSSetScissorRects(1u, &reflScissor);
        cmdList_->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        cmdList_->SetGraphicsRootDescriptorTable(5u, gpu_samp_gpu_handle(sampBase));

        // Pass 1: Prefilter live scene + sky + fallback envmap into rtReflectTex_
        transition_resource(rtReflectTex_, rtReflectState_, D3D12_RESOURCE_STATE_RENDER_TARGET);
        rtReflectState_ = D3D12_RESOURCE_STATE_RENDER_TARGET;
        const D3D12_CPU_DESCRIPTOR_HANDLE reflRtv = rtv_handle(rtReflectRtvSlot_);
        cmdList_->OMSetRenderTargets(1u, &reflRtv, FALSE, nullptr);
        cmdList_->SetPipelineState(prefilterPso);
        cmdList_->SetGraphicsRootConstantBufferView(0u, cbH.gpuAddr);
        cmdList_->SetGraphicsRootDescriptorTable(4u, gpu_srv_gpu_handle(prefilterSrvBase));
        cmdList_->DrawInstanced(3u, 1u, 0u, 0u);

        // Pass 2: Horizontal glossy blur rtReflectTex_ -> rtReflectTempTex_
        transition_resource(rtReflectTex_, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        rtReflectState_ = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
        transition_resource(rtReflectTempTex_, rtReflectTempState_, D3D12_RESOURCE_STATE_RENDER_TARGET);
        rtReflectTempState_ = D3D12_RESOURCE_STATE_RENDER_TARGET;
        const D3D12_CPU_DESCRIPTOR_HANDLE tempRtv = rtv_handle(rtReflectTempRtvSlot_);
        cmdList_->OMSetRenderTargets(1u, &tempRtv, FALSE, nullptr);
        cmdList_->SetPipelineState(blurPso);
        cmdList_->SetGraphicsRootConstantBufferView(0u, cbH.gpuAddr);
        cmdList_->SetGraphicsRootDescriptorTable(4u, gpu_srv_gpu_handle(blurHSrvBase));
        cmdList_->DrawInstanced(3u, 1u, 0u, 0u);

        // Pass 3: Vertical glossy blur rtReflectTempTex_ -> rtReflectTex_
        transition_resource(rtReflectTempTex_, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        rtReflectTempState_ = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
        transition_resource(rtReflectTex_, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
        rtReflectState_ = D3D12_RESOURCE_STATE_RENDER_TARGET;
        cmdList_->OMSetRenderTargets(1u, &reflRtv, FALSE, nullptr);
        cmdList_->SetGraphicsRootConstantBufferView(0u, cbV.gpuAddr);
        cmdList_->SetGraphicsRootDescriptorTable(4u, gpu_srv_gpu_handle(blurVSrvBase));
        cmdList_->DrawInstanced(3u, 1u, 0u, 0u);

        transition_resource(rtReflectTex_, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        rtReflectState_ = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
        rtReflectReady_ = true;
    }

    bool upload_smaa_luts_if_needed() {
        if (smaaLutsUploaded_) return true;
        if (!device_ || !cmdListOpen_ || !smaaAreaTex_ || !smaaSearchTex_) return false;

        auto upload_lut = [&](ID3D12Resource* tex, const std::uint8_t* srcBytes, UINT srcPitch, UINT height) -> bool {
            const D3D12_RESOURCE_DESC resDesc = tex->GetDesc();
            D3D12_PLACED_SUBRESOURCE_FOOTPRINT fp{};
            UINT numRows = 0u;
            UINT64 rowSizeInBytes = 0ull;
            UINT64 totalBytes = 0ull;
            device_->GetCopyableFootprints(&resDesc, 0u, 1u, 0ull, &fp, &numRows, &rowSizeInBytes, &totalBytes);

            UploadAlloc up = alloc_upload(totalBytes, D3D12_TEXTURE_DATA_PLACEMENT_ALIGNMENT);
            if (!up.cpuPtr) return false;

            auto* dst = static_cast<std::uint8_t*>(up.cpuPtr);
            const UINT dstPitch = fp.Footprint.RowPitch;
            const std::size_t copyBytes = static_cast<std::size_t>((std::min)(static_cast<UINT64>(srcPitch), rowSizeInBytes));
            const UINT rows = (std::min)(numRows, height);
            for (UINT r = 0u; r < rows; ++r) {
                std::memcpy(dst + static_cast<std::size_t>(r) * dstPitch,
                            srcBytes + static_cast<std::size_t>(r) * srcPitch, copyBytes);
            }

            transition_resource(tex, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_COPY_DEST);

            D3D12_TEXTURE_COPY_LOCATION dstLoc{};
            dstLoc.pResource = tex;
            dstLoc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
            dstLoc.SubresourceIndex = 0u;

            D3D12_TEXTURE_COPY_LOCATION srcLoc{};
            srcLoc.pResource = uploadRing_;
            srcLoc.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
            srcLoc.PlacedFootprint = fp;
            srcLoc.PlacedFootprint.Offset = up.offset;

            cmdList_->CopyTextureRegion(&dstLoc, 0u, 0u, 0u, &srcLoc, nullptr);
            transition_resource(tex, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
            return true;
        };

        if (!upload_lut(smaaAreaTex_, nr::graphics::smaa::kAreaTexBytes,
                        nr::graphics::smaa::kAreaTexPitch, nr::graphics::smaa::kAreaTexHeight)) {
            return false;
        }
        if (!upload_lut(smaaSearchTex_, nr::graphics::smaa::kSearchTexBytes,
                        nr::graphics::smaa::kSearchTexPitch, nr::graphics::smaa::kSearchTexHeight)) {
            return false;
        }
        smaaLutsUploaded_ = true;
        return true;
    }

    void run_smaa_pass(DX12SurfaceWrapper* bb) {
        if (!modernOpts_.enableSmaaT2x || !bb || !bb->resource() ||
            !sceneColorCopyTex_ || sceneColorCopySrvSlot_ == 0xFFFFFFFFu ||
            !depthCopyTex_ || depthCopySrvSlot_ == 0xFFFFFFFFu ||
            !smaaAreaTex_ || smaaAreaSrvSlot_ == 0xFFFFFFFFu ||
            !smaaSearchTex_ || smaaSearchSrvSlot_ == 0xFFFFFFFFu ||
            !smaaEdgesTex_ || smaaEdgesRtvSlot_ == 0xFFFFFFFFu || smaaEdgesSrvSlot_ == 0xFFFFFFFFu ||
            !smaaWeightsTex_ || smaaWeightsRtvSlot_ == 0xFFFFFFFFu || smaaWeightsSrvSlot_ == 0xFFFFFFFFu ||
            !smaaBlendTex_ || smaaBlendRtvSlot_ == 0xFFFFFFFFu || smaaBlendSrvSlot_ == 0xFFFFFFFFu ||
            !smaaHistoryTex_[0] || !smaaHistoryTex_[1] ||
            smaaHistoryRtvSlot_[0] == 0xFFFFFFFFu || smaaHistorySrvSlot_[0] == 0xFFFFFFFFu ||
            smaaHistoryRtvSlot_[1] == 0xFFFFFFFFu || smaaHistorySrvSlot_[1] == 0xFFFFFFFFu) {
            return;
        }
        if (!upload_smaa_luts_if_needed()) {
            return;
        }

        // Pass 0: Copy backbuffer -> sceneColorCopyTex_ (and snapshot depth if not already copied).
        if (!depthCopiedThisFrame_) {
            if (!snapshot_scene_depth()) {
                return;
            }
        }
        transition_resource(bb->resource(), bb->state(), D3D12_RESOURCE_STATE_COPY_SOURCE);
        transition_resource(sceneColorCopyTex_, sceneColorCopyState_, D3D12_RESOURCE_STATE_COPY_DEST);
        cmdList_->CopyResource(sceneColorCopyTex_, bb->resource());
        transition_resource(bb->resource(), D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
        bb->set_state(D3D12_RESOURCE_STATE_RENDER_TARGET);
        transition_resource(sceneColorCopyTex_, D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        sceneColorCopyState_ = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;

        // Build SmaaCB (112 bytes) with camera-cut / resize / sub-viewport guard.
        const float w = static_cast<float>((std::max)(1u, backBufferWidth_));
        const float h = static_cast<float>((std::max)(1u, backBufferHeight_));
        const UINT currIdx = smaaFrameIdx_ & 1u;
        const UINT prevIdx = currIdx ^ 1u;
        const UINT lastVpW = last3dViewport_.Width > 0u ? last3dViewport_.Width : backBufferWidth_;
        const UINT lastVpH = last3dViewport_.Height > 0u ? last3dViewport_.Height : backBufferHeight_;
        const bool last3dIsFullscreen =
            (lastVpW * 4u >= backBufferWidth_ * 3u && lastVpH * 4u >= backBufferHeight_ * 3u);

        SmaaCBData cb{};
        cb.gRtMetrics[0] = 1.0f / w;
        cb.gRtMetrics[1] = 1.0f / h;
        cb.gRtMetrics[2] = w;
        cb.gRtMetrics[3] = h;
        if (!last3dIsFullscreen) {
            // Non-fullscreen viewport: run unjittered SMAA 1x (zero bobbing).
            cb.gSubsampleIndices[0] = 0.0f;
            cb.gSubsampleIndices[1] = 0.0f;
            cb.gSubsampleIndices[2] = 0.0f;
            cb.gSubsampleIndices[3] = 0.0f;
        } else if (currIdx == 0u) {
            cb.gSubsampleIndices[0] = 1.0f;
            cb.gSubsampleIndices[1] = 1.0f;
            cb.gSubsampleIndices[2] = 1.0f;
            cb.gSubsampleIndices[3] = 0.0f;
        } else {
            cb.gSubsampleIndices[0] = 2.0f;
            cb.gSubsampleIndices[1] = 2.0f;
            cb.gSubsampleIndices[2] = 2.0f;
            cb.gSubsampleIndices[3] = 0.0f;
        }

        bool canReproject = last3dIsFullscreen &&
                            smaaHistoryValid_ &&
                            smaaHistoryWidth_ == backBufferWidth_ &&
                            smaaHistoryHeight_ == backBufferHeight_ &&
                            smaaPrevViewport_.X == last3dViewport_.X &&
                            smaaPrevViewport_.Y == last3dViewport_.Y &&
                            smaaPrevViewport_.Width == last3dViewport_.Width &&
                            smaaPrevViewport_.Height == last3dViewport_.Height;
        if (canReproject) {
            const float dx = last3dEyePos_[0] - smaaPrevEyePos_[0];
            const float dy = last3dEyePos_[1] - smaaPrevEyePos_[1];
            const float dz = last3dEyePos_[2] - smaaPrevEyePos_[2];
            if ((dx * dx + dy * dy + dz * dz) > (15.0f * 15.0f)) {
                canReproject = false;
            }
        }

        float invCurrVP[16]{};
        if (canReproject && mat_inverse(last3dViewProj_, invCurrVP)) {
            mat_mul(invCurrVP, smaaPrevViewProj_, cb.gCurrToPrevClip);
        } else {
            canReproject = false;
            mat_identity(cb.gCurrToPrevClip);
        }
        cb.gReprojParams[0] = 30.0f;
        cb.gReprojParams[1] = canReproject ? 0.5f : 0.0f;
        cb.gReprojParams[2] = 1.25f;
        cb.gReprojParams[3] = 0.0f;

        UploadAlloc cbAlloc = alloc_upload(align_up_u64(sizeof(SmaaCBData), 256ull), 256ull);
        if (!cbAlloc.cpuPtr) return;
        std::memcpy(cbAlloc.cpuPtr, &cb, sizeof(SmaaCBData));

        auto get_smaa_pso = [&](ShaderId psId, DXGI_FORMAT rtvFmt) -> ID3D12PipelineState* {
            PsoKey key;
            std::memset(&key, 0, sizeof(key));
            key.vsId = ShaderId::FullscreenVS;
            key.psId = psId;
            key.rtvFormat = rtvFmt;
            key.dsvFormat = DXGI_FORMAT_UNKNOWN;
            key.topoType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
            key.colorWriteMask = 0xFu;
            key.cullMode = D3DCULL_NONE;
            key.fillMode = D3DFILL_SOLID;
            return get_or_create_pso(key, nullptr, 0u);
        };

        ID3D12PipelineState* edgePso = get_smaa_pso(ShaderId::SmaaEdgePS, DXGI_FORMAT_R8G8_UNORM);
        ID3D12PipelineState* weightPso = get_smaa_pso(ShaderId::SmaaWeightPS, DXGI_FORMAT_R8G8B8A8_UNORM);
        ID3D12PipelineState* blendPso = get_smaa_pso(ShaderId::SmaaBlendPS, DXGI_FORMAT_R8G8B8A8_UNORM);
        ID3D12PipelineState* reprojPso = get_smaa_pso(ShaderId::SmaaReprojectPS, DXGI_FORMAT_B8G8R8A8_UNORM);
        if (!edgePso || !weightPso || !blendPso || !reprojPso) return;

        // Shared sampler table for all 4 passes: s0=linear-clamp, s1=linear-clamp, s2=point-clamp
        const UINT sampSlots[4]{linearClampSampSlot_, linearClampSampSlot_, pointClampSampSlot_, 0u};
        const UINT sampBase = get_or_alloc_gpu_sampler_table(sampSlots);

        auto get_srv_table = [&](UINT s0, UINT s1, UINT s2) -> UINT {
            const UINT slots[4]{s0, s1, s2, 0u};
            UINT base = 0u;
            if (!find_cached_gpu_srv_table(slots, base)) {
                base = alloc_gpu_srv_table(slots);
            }
            return base;
        };

        const UINT edgeSrvBase = get_srv_table(sceneColorCopySrvSlot_, 0u, 0u);
        const UINT weightSrvBase = get_srv_table(smaaEdgesSrvSlot_, smaaAreaSrvSlot_, smaaSearchSrvSlot_);
        const UINT blendSrvBase = get_srv_table(sceneColorCopySrvSlot_, smaaWeightsSrvSlot_, depthCopySrvSlot_);
        const UINT reprojSrvBase = get_srv_table(smaaBlendSrvSlot_, smaaHistorySrvSlot_[prevIdx], depthCopySrvSlot_);

        D3D12_VIEWPORT fullVp{0.0f, 0.0f, w, h, 0.0f, 1.0f};
        D3D12_RECT fullScissor{0, 0, static_cast<LONG>(backBufferWidth_), static_cast<LONG>(backBufferHeight_)};
        cmdList_->RSSetViewports(1u, &fullVp);
        cmdList_->RSSetScissorRects(1u, &fullScissor);
        cmdList_->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        cmdList_->SetGraphicsRootConstantBufferView(0u, cbAlloc.gpuAddr);
        cmdList_->SetGraphicsRootDescriptorTable(5u, gpu_samp_gpu_handle(sampBase));

        const float clearZero[4]{0.0f, 0.0f, 0.0f, 0.0f};

        // Pass 1: Color Edge Detection (FullscreenVS + SmaaEdgePS) -> smaaEdgesTex_
        transition_resource(smaaEdgesTex_, smaaEdgesState_, D3D12_RESOURCE_STATE_RENDER_TARGET);
        smaaEdgesState_ = D3D12_RESOURCE_STATE_RENDER_TARGET;
        const D3D12_CPU_DESCRIPTOR_HANDLE edgesRtv = rtv_handle(smaaEdgesRtvSlot_);
        cmdList_->ClearRenderTargetView(edgesRtv, clearZero, 0u, nullptr);
        cmdList_->OMSetRenderTargets(1u, &edgesRtv, FALSE, nullptr);
        cmdList_->SetPipelineState(edgePso);
        cmdList_->SetGraphicsRootDescriptorTable(4u, gpu_srv_gpu_handle(edgeSrvBase));
        cmdList_->DrawInstanced(3u, 1u, 0u, 0u);

        // Pass 2: Blending Weight Calculation (FullscreenVS + SmaaWeightPS) -> smaaWeightsTex_
        transition_resource(smaaEdgesTex_, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        smaaEdgesState_ = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
        transition_resource(smaaWeightsTex_, smaaWeightsState_, D3D12_RESOURCE_STATE_RENDER_TARGET);
        smaaWeightsState_ = D3D12_RESOURCE_STATE_RENDER_TARGET;
        const D3D12_CPU_DESCRIPTOR_HANDLE weightsRtv = rtv_handle(smaaWeightsRtvSlot_);
        cmdList_->ClearRenderTargetView(weightsRtv, clearZero, 0u, nullptr);
        cmdList_->OMSetRenderTargets(1u, &weightsRtv, FALSE, nullptr);
        cmdList_->SetPipelineState(weightPso);
        cmdList_->SetGraphicsRootDescriptorTable(4u, gpu_srv_gpu_handle(weightSrvBase));
        cmdList_->DrawInstanced(3u, 1u, 0u, 0u);

        // Pass 3: Neighborhood Blending + Encoded Velocity (FullscreenVS + SmaaBlendPS) -> smaaBlendTex_
        transition_resource(smaaWeightsTex_, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        smaaWeightsState_ = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
        transition_resource(smaaBlendTex_, smaaBlendState_, D3D12_RESOURCE_STATE_RENDER_TARGET);
        smaaBlendState_ = D3D12_RESOURCE_STATE_RENDER_TARGET;
        const D3D12_CPU_DESCRIPTOR_HANDLE blendRtv = rtv_handle(smaaBlendRtvSlot_);
        cmdList_->OMSetRenderTargets(1u, &blendRtv, FALSE, nullptr);
        cmdList_->SetPipelineState(blendPso);
        cmdList_->SetGraphicsRootDescriptorTable(4u, gpu_srv_gpu_handle(blendSrvBase));
        cmdList_->DrawInstanced(3u, 1u, 0u, 0u);

        // Pass 4: Temporal Resolve with Reprojection (FullscreenVS + SmaaReprojectPS) -> smaaHistoryTex_[currIdx]
        transition_resource(smaaBlendTex_, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        smaaBlendState_ = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
        transition_resource(smaaHistoryTex_[prevIdx], smaaHistoryState_[prevIdx], D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        smaaHistoryState_[prevIdx] = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
        transition_resource(smaaHistoryTex_[currIdx], smaaHistoryState_[currIdx], D3D12_RESOURCE_STATE_RENDER_TARGET);
        smaaHistoryState_[currIdx] = D3D12_RESOURCE_STATE_RENDER_TARGET;
        const D3D12_CPU_DESCRIPTOR_HANDLE histRtv = rtv_handle(smaaHistoryRtvSlot_[currIdx]);
        cmdList_->OMSetRenderTargets(1u, &histRtv, FALSE, nullptr);
        cmdList_->SetPipelineState(reprojPso);
        cmdList_->SetGraphicsRootDescriptorTable(4u, gpu_srv_gpu_handle(reprojSrvBase));
        cmdList_->DrawInstanced(3u, 1u, 0u, 0u);

        // Copy resolved T2x result back to backbuffer, respecting last3dViewport_ sub-rect (Weekend/Player Info preview).
        const UINT clipW = last3dViewport_.Width > 0u ? last3dViewport_.Width : backBufferWidth_;
        const UINT clipH = last3dViewport_.Height > 0u ? last3dViewport_.Height : backBufferHeight_;
        const UINT boxLeft = (std::min)(backBufferWidth_, static_cast<UINT>(last3dViewport_.X));
        const UINT boxTop = (std::min)(backBufferHeight_, static_cast<UINT>(last3dViewport_.Y));
        const UINT boxRight = (std::min)(backBufferWidth_, boxLeft + clipW);
        const UINT boxBottom = (std::min)(backBufferHeight_, boxTop + clipH);

        transition_resource(smaaHistoryTex_[currIdx], D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);
        smaaHistoryState_[currIdx] = D3D12_RESOURCE_STATE_COPY_SOURCE;
        transition_resource(bb->resource(), bb->state(), D3D12_RESOURCE_STATE_COPY_DEST);

        if (boxRight > boxLeft && boxBottom > boxTop &&
            (boxLeft > 0u || boxTop > 0u || boxRight < backBufferWidth_ || boxBottom < backBufferHeight_)) {
            D3D12_TEXTURE_COPY_LOCATION dstLoc{};
            dstLoc.pResource = bb->resource();
            dstLoc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
            dstLoc.SubresourceIndex = 0u;

            D3D12_TEXTURE_COPY_LOCATION srcLoc{};
            srcLoc.pResource = smaaHistoryTex_[currIdx];
            srcLoc.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
            srcLoc.SubresourceIndex = 0u;

            D3D12_BOX srcBox{};
            srcBox.left = boxLeft;
            srcBox.top = boxTop;
            srcBox.front = 0u;
            srcBox.right = boxRight;
            srcBox.bottom = boxBottom;
            srcBox.back = 1u;

            cmdList_->CopyTextureRegion(&dstLoc, boxLeft, boxTop, 0u, &srcLoc, &srcBox);
        } else {
            cmdList_->CopyResource(bb->resource(), smaaHistoryTex_[currIdx]);
        }

        transition_resource(bb->resource(), D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_RENDER_TARGET);
        bb->set_state(D3D12_RESOURCE_STATE_RENDER_TARGET);
        transition_resource(smaaHistoryTex_[currIdx], D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
        smaaHistoryState_[currIdx] = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;

        // Update history tracking for next frame's reprojection (only for fullscreen T2x viewports).
        if (last3dIsFullscreen) {
            std::memcpy(smaaPrevViewProj_, last3dViewProj_, 64);
            std::memcpy(smaaPrevEyePos_, last3dEyePos_, 16);
            smaaPrevViewport_ = last3dViewport_;
            smaaHistoryWidth_ = backBufferWidth_;
            smaaHistoryHeight_ = backBufferHeight_;
            smaaHistoryValid_ = true;
        } else {
            smaaHistoryValid_ = false;
        }
    }

    void run_modern_post_fx(DX12SurfaceWrapper* bb, bool isPreClearPass = false) {
        if (!bb || !bb->resource()) {
            return;
        }
        const bool runAoOrRefl =
            (modernOpts_.enableXeGTAO || modernOpts_.enableRealtimeReflections) &&
            rendered3dThisFrame_ && !postFxDoneThisFrame_;
        const bool runSmaa =
            !isPreClearPass && modernOpts_.enableSmaaT2x &&
            any3dRenderedThisFrame_ && !smaaDoneThisFrame_;
        if (!runAoOrRefl && !runSmaa) {
            return;
        }

        // Ensure ample upload-ring and GPU-SRV-heap headroom so post-FX never flushes mid-pass.
        const UINT64 neededUpload = (runSmaa && !smaaLutsUploaded_) ? (512ull * 1024ull) : 4096ull;
        if (align_up_u64(uploadCursor_, 256ull) + neededUpload > kUploadSliceBytes ||
            gpuSrvCursor_ + 64u > kGpuSrvSliceDescriptors) {
            flush_gpu();
            ensure_recording();
        }
        if (!cmdListOpen_) return;

        if (runAoOrRefl) {
            postFxDoneThisFrame_ = true;
            if (modernOpts_.enableXeGTAO) {
                run_xegtao_pass(bb);
            }
            if (modernOpts_.enableRealtimeReflections && !rtReflectDoneThisFrame_) {
                rtReflectDoneThisFrame_ = true;
                run_rt_reflect_pass(bb);
            }
        }
        if (runSmaa) {
            smaaDoneThisFrame_ = true;
            run_smaa_pass(bb);
        }
        cmdState_.reset();
    }

    HRESULT draw_internal(D3DPRIMITIVETYPE primType, bool indexed, UINT startVertex,
                          UINT startIndex, INT baseVertex, UINT primCount,
                          const void* upVerts, UINT upStride,
                          const void* upIndices, DXGI_FORMAT indexFmt,
                          UINT minIndex, UINT numVertices) {
        ensure_recording();
        if (!cmdListOpen_) return E_FAIL;

        DX12SurfaceWrapper* rt = active_rt();
        if (!rt || !rt->resource() || rt->rtv_slot() == 0xFFFFFFFFu) return kD3DOk;

        if (shaderDirty_) {
            ShaderId nextVs = ShaderId::FfpWorldVS;
            ShaderId nextPs = ShaderId::FfpWorldPS;
            const ParsedVertexShader* nextPvs = nullptr;
            resolve_active_shaders(nextVs, nextPs, nextPvs);
            if (nextVs != cachedVsId_ || nextPs != cachedPsId_ || nextPvs != cachedPvs_) {
                if (nextVs != cachedVsId_ || nextPvs != cachedPvs_) {
                    layoutDirty_ = true;
                    frameCbDirty_ = true;
                    lightCbDirty_ = true;
                    effectCbDirty_ = true;
                    dynLightCbDirty_ = true;
                }
                if (nextPs != cachedPsId_) {
                    texDirty_ = true;
                    sampDirty_ = true;
                    effectCbDirty_ = true;
                    lightCbDirty_ = true;
                }
                cachedVsId_ = nextVs;
                cachedPsId_ = nextPs;
                cachedPvs_ = nextPvs;
                psoDirty_ = true;
            }
            shaderDirty_ = false;
        }
        const ShaderId vsId = cachedVsId_;
        const ShaderId psId = cachedPsId_;
        const ParsedVertexShader* pvs = cachedPvs_;

        // Trigger XeGTAO + Real-Time Reflection capture + SMAA T2x once per pass at the first
        // non-stencil, non-depth-tested 2D UI draw after 3D rendering on the main swapchain backbuffer.
        if ((modernOpts_.enableXeGTAO || modernOpts_.enableRealtimeReflections || modernOpts_.enableSmaaT2x) &&
            currentRt_ == nullptr && vsId == ShaderId::Ui2dVS &&
            renderStates_[D3DRS_STENCILENABLE] == 0u &&
            renderStates_[D3DRS_ZENABLE] == 0u &&
            (((modernOpts_.enableXeGTAO || modernOpts_.enableRealtimeReflections) &&
              rendered3dThisFrame_ && !postFxDoneThisFrame_) ||
             (modernOpts_.enableSmaaT2x && any3dRenderedThisFrame_ && !smaaDoneThisFrame_))) {
            run_modern_post_fx(rt, false);
        }

        // Topology mapping (D3DPT_TRIANGLEFAN -> indexed TRIANGLELIST)
        const bool isFan = (primType == D3DPT_TRIANGLEFAN);
        D3D12_PRIMITIVE_TOPOLOGY iaTopo = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        D3D12_PRIMITIVE_TOPOLOGY_TYPE psoTopo = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
        UINT vertCount = 0u;
        switch (primType) {
        case D3DPT_POINTLIST:
            iaTopo = D3D_PRIMITIVE_TOPOLOGY_POINTLIST;
            psoTopo = D3D12_PRIMITIVE_TOPOLOGY_TYPE_POINT;
            vertCount = primCount;
            break;
        case D3DPT_LINELIST:
            iaTopo = D3D_PRIMITIVE_TOPOLOGY_LINELIST;
            psoTopo = D3D12_PRIMITIVE_TOPOLOGY_TYPE_LINE;
            vertCount = primCount * 2u;
            break;
        case D3DPT_LINESTRIP:
            iaTopo = D3D_PRIMITIVE_TOPOLOGY_LINESTRIP;
            psoTopo = D3D12_PRIMITIVE_TOPOLOGY_TYPE_LINE;
            vertCount = primCount + 1u;
            break;
        case D3DPT_TRIANGLELIST:
            iaTopo = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
            psoTopo = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
            vertCount = primCount * 3u;
            break;
        case D3DPT_TRIANGLESTRIP:
            iaTopo = D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP;
            psoTopo = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
            vertCount = primCount + 2u;
            break;
        case D3DPT_TRIANGLEFAN:
            iaTopo = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
            psoTopo = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
            vertCount = primCount + 2u;
            break;
        default:
            return kD3DErrInvalidCall;
        }

        // Upload any dirty textures bound to stages 0..3 BEFORE binding pipeline state
        // (texture uploads may flush the upload ring on very large uploads).
        DX12TextureWrapper* activeRtTex = rt->parent_texture();
        for (UINT s = 0u, m = boundTexMask_; m != 0u; ++s, m >>= 1u) {
            if ((m & 1u) == 0u) continue;
            DX12TextureWrapper* tex = boundTextures_[s];
            if (tex) {
                if (tex->is_dirty()) {
                    upload_texture_if_dirty(tex);
                }
                if (tex != activeRtTex && tex->state() != D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE) {
                    transition_resource(tex->resource(), tex->state(),
                                        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
                    tex->set_state(D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
                }
            }
        }

        // Snapshot scene depth once per frame before the first Volumetric Smoke draw.
        if (psId == ShaderId::VolumetricSmokePS && currentRt_ == nullptr &&
            rendered3dThisFrame_ && !depthCopiedThisFrame_ && depthCopyTex_) {
            snapshot_scene_depth();
        }

        if (layoutDirty_) {
            build_input_layout(vsId, pvs, cachedLayout_, cachedLayoutCount_, &cachedUsedStreams_);
            cachedLayoutHash_ = fnv1a_hash(
                cachedLayout_, static_cast<std::size_t>(cachedLayoutCount_) * sizeof(D3D12_INPUT_ELEMENT_DESC));
            layoutDirty_ = false;
            psoDirty_ = true;
        }
        const UINT usedStreams = cachedUsedStreams_;

        const bool useDs = (currentDs_ && currentDs_->resource() && currentDs_->dsv_slot() != 0xFFFFFFFFu &&
                            currentDs_->width() >= rt->width() && currentDs_->height() >= rt->height());

        ID3D12PipelineState* pso = cachedPso_;
        if (psoDirty_ || !pso || psoTopo != cachedPsoTopo_ || rt != cachedPsoRt_ || currentDs_ != cachedPsoDs_) {
            // Build canonicalized PSO key (memset guarantees zeroed padding bytes for memcmp equality;
            // unused blend/depth/stencil sub-fields are zeroed when disabled to maximize cache hits).
            PsoKey key;
            std::memset(&key, 0, sizeof(key));
            key.vsId = vsId;
            key.psId = psId;
            key.layoutHash = cachedLayoutHash_;
            key.rtvFormat = rt->dxgi_format();
            key.dsvFormat = useDs ? currentDs_->dxgi_format() : DXGI_FORMAT_UNKNOWN;
            key.topoType = psoTopo;
            key.blendEnable = renderStates_[D3DRS_ALPHABLENDENABLE] ? 1u : 0u;
            if (key.blendEnable) {
                key.srcBlend = static_cast<std::uint8_t>(renderStates_[D3DRS_SRCBLEND]);
                key.dstBlend = static_cast<std::uint8_t>(renderStates_[D3DRS_DESTBLEND]);
                key.blendOp = static_cast<std::uint8_t>(renderStates_[D3DRS_BLENDOP]);
            }
            key.colorWriteMask = static_cast<std::uint8_t>(renderStates_[D3DRS_COLORWRITEENABLE] & 0xFu);
            key.cullMode = static_cast<std::uint8_t>(renderStates_[D3DRS_CULLMODE]);
            key.fillMode = static_cast<std::uint8_t>(renderStates_[D3DRS_FILLMODE]);
            key.depthEnable = (useDs && renderStates_[D3DRS_ZENABLE]) ? 1u : 0u;
            if (key.depthEnable) {
                key.depthWrite = renderStates_[D3DRS_ZWRITEENABLE] ? 1u : 0u;
                key.depthFunc = static_cast<std::uint8_t>(renderStates_[D3DRS_ZFUNC]);
            }
            key.stencilEnable = (useDs && key.dsvFormat == DXGI_FORMAT_D24_UNORM_S8_UINT &&
                                 renderStates_[D3DRS_STENCILENABLE]) ? 1u : 0u;
            if (key.stencilEnable) {
                key.stencilReadMask = static_cast<std::uint8_t>(renderStates_[D3DRS_STENCILMASK] & 0xFFu);
                key.stencilWriteMask = static_cast<std::uint8_t>(renderStates_[D3DRS_STENCILWRITEMASK] & 0xFFu);
                key.stencilFail = static_cast<std::uint8_t>(renderStates_[D3DRS_STENCILFAIL]);
                key.stencilZFail = static_cast<std::uint8_t>(renderStates_[D3DRS_STENCILZFAIL]);
                key.stencilPass = static_cast<std::uint8_t>(renderStates_[D3DRS_STENCILPASS]);
                key.stencilFunc = static_cast<std::uint8_t>(renderStates_[D3DRS_STENCILFUNC]);
            }
            const DWORD zbias = renderStates_[47]; // D3DRS_ZBIAS
            key.depthBias = (zbias == 0u) ? 0 : -static_cast<std::int32_t>(zbias) * (depthIs16Bit_ ? 1 : 3);

            pso = get_or_create_pso(key, cachedLayout_, cachedLayoutCount_);
            if (!pso) return kD3DOk;
            cachedPso_ = pso;
            cachedPsoTopo_ = psoTopo;
            cachedPsoRt_ = rt;
            cachedPsoDs_ = currentDs_;
            psoDirty_ = false;
        }

        // Real-Time Reflections: capture static envmap fallback and check if live rtReflectTex_ binds on t0.
        bool rtReflectBind = false;
        if (modernOpts_.enableRealtimeReflections &&
            (psId == ShaderId::CarMegaPS || psId == ShaderId::Fx0EnvMapOnlyPS || psId == ShaderId::Fx0EnvMapShinyPS)) {
            if (boundTextures_[0] && boundTextures_[0] != lastStaticEnvMap_) {
                boundTextures_[0]->AddRef();
                if (lastStaticEnvMap_) lastStaticEnvMap_->Release();
                lastStaticEnvMap_ = boundTextures_[0];
            }
            rtReflectBind = (rtReflectReady_ && rtReflectTex_ && rtReflectSrvSlot_ != 0xFFFFFFFFu);
        }

        // Volumetric Smoke: check if scene depth copy binds on t1 with point-clamp sampler s1.
        const bool smokeHasDepth = (psId == ShaderId::VolumetricSmokePS && currentRt_ == nullptr &&
                                    depthCopiedThisFrame_ && depthCopyTex_ && depthCopySrvSlot_ != 0xFFFFFFFFu);
        if (rtReflectBind != cachedLastRtReflectBound_ || smokeHasDepth != cachedLastSmokeHasDepth_) {
            texDirty_ = true;
            sampDirty_ = true;
            cachedLastRtReflectBound_ = rtReflectBind;
            cachedLastSmokeHasDepth_ = smokeHasDepth;
        }

        // Resolve persistent 4-sampler table only when sampler state changed.
        UINT sampBase = cachedSampBase_;
        if (sampDirty_ || sampBase == 0xFFFFFFFFu) {
            for (UINT s = 0; s < 4u; ++s) {
                if (stageSampDirty_[s]) {
                    cachedStageSampSlots_[s] = get_or_create_sampler(s);
                    stageSampDirty_[s] = false;
                }
            }
            UINT sampCpuSlots[4]{
                cachedStageSampSlots_[0], cachedStageSampSlots_[1],
                cachedStageSampSlots_[2], cachedStageSampSlots_[3]
            };
            if (rtReflectBind) sampCpuSlots[0] = linearClampSampSlot_;
            if (smokeHasDepth) sampCpuSlots[1] = pointClampSampSlot_;
            sampBase = get_or_alloc_gpu_sampler_table(sampCpuSlots);
            cachedSampBase_ = sampBase;
            sampDirty_ = false;
        }

        // Resolve 4-SRV table only when bound textures changed or new frame epoch started.
        UINT cachedSrvBase = cachedSrvBase_;
        bool srvTableCached = (!texDirty_ && cachedSrvEpoch_ == srvTableEpoch_ && cachedSrvBase != 0xFFFFFFFFu);
        if (!srvTableCached) {
            for (UINT s = 0; s < 4u; ++s) {
                const bool isFeedbackRt = (boundTextures_[s] != nullptr && boundTextures_[s] == activeRtTex);
                cachedSrvCpuSlots_[s] = (!isFeedbackRt && boundTextures_[s] && boundTextures_[s]->srv_cpu_slot() != 0xFFFFFFFFu)
                                            ? boundTextures_[s]->srv_cpu_slot()
                                            : 0u;
            }
            if (rtReflectBind) cachedSrvCpuSlots_[0] = rtReflectSrvSlot_;
            if (smokeHasDepth) cachedSrvCpuSlots_[1] = depthCopySrvSlot_;
            srvTableCached = find_cached_gpu_srv_table(cachedSrvCpuSlots_, cachedSrvBase);
            if (srvTableCached) {
                cachedSrvBase_ = cachedSrvBase;
                cachedSrvEpoch_ = srvTableEpoch_;
            }
            texDirty_ = false;
        }

        bool anyDynamicVb = false;
        if (!upVerts) {
            if (usedStreams == 1u) {
                anyDynamicVb = (streams_[0].vb && streams_[0].vb->needs_dyn_snapshot());
            } else {
                for (UINT s = 0u; s < 8u; ++s) {
                    if ((usedStreams & (1u << s)) != 0u && streams_[s].vb && streams_[s].vb->needs_dyn_snapshot()) {
                        anyDynamicVb = true;
                        break;
                    }
                }
            }
        }
        const bool dynamicIb = (indexed && !upIndices && boundIb_ && boundIb_->needs_dyn_snapshot());
        const UINT srcIdxBytes = (indexFmt == DXGI_FORMAT_R32_UINT) ? 4u : 2u;
        const std::uint8_t* srcIdxBase = nullptr;
        UINT srcIdxAvailCount = 0u;
        if (indexed) {
            if (upIndices) {
                srcIdxBase = static_cast<const std::uint8_t*>(upIndices);
                srcIdxAvailCount = vertCount;
            } else if (boundIb_ && boundIb_->cpu_ptr()) {
                const UINT byteOff = startIndex * srcIdxBytes;
                if (byteOff < boundIb_->length()) {
                    srcIdxBase = boundIb_->cpu_ptr() + byteOff;
                    srcIdxAvailCount = (boundIb_->length() - byteOff) / srcIdxBytes;
                }
            }
        }

        auto read_src_idx = [&](UINT i) -> std::uint32_t {
            if (!srcIdxBase || i >= srcIdxAvailCount) return 0u;
            if (srcIdxBytes == 4u) {
                std::uint32_t v = 0u;
                std::memcpy(&v, srcIdxBase + static_cast<std::size_t>(i) * 4u, 4u);
                return v;
            }
            std::uint16_t v = 0u;
            std::memcpy(&v, srcIdxBase + static_cast<std::size_t>(i) * 2u, 2u);
            return static_cast<std::uint32_t>(v);
        };

        // Compute exact dynamic vertex range [dynVertStart, dynVertCount) when any bound
        // stream requires a per-draw upload snapshot. Prefer caller-supplied (minIndex,
        // numVertices) from DrawIndexedPrimitive for O(1) slicing without scanning the IB.
        UINT dynVertStart = 0u;
        UINT dynVertCount = 0u;
        INT drawBaseVertex = baseVertex;
        if (anyDynamicVb && streams_[0].vb) {
            const UINT stride0 = streams_[0].stride ? streams_[0].stride : 32u;
            const UINT maxVertsInVb = streams_[0].vb->length() / stride0;
            if (maxVertsInVb == 0u) return kD3DOk;
            if (indexed) {
                const std::int64_t startVtx64 =
                    static_cast<std::int64_t>(baseVertex) + static_cast<std::int64_t>(minIndex);
                if (numVertices > 0u && startVtx64 >= 0) {
                    const UINT firstV = static_cast<UINT>(startVtx64);
                    if (firstV >= maxVertsInVb) return kD3DOk;
                    dynVertStart = firstV;
                    dynVertCount = (std::min)(numVertices, maxVertsInVb - firstV);
                    drawBaseVertex = -static_cast<INT>(minIndex);
                } else if (srcIdxBase && vertCount > 0u && (upIndices || (boundIb_ && boundIb_->has_cpu_shadow()))) {
                    UINT minIdx = 0xFFFFFFFFu;
                    UINT maxIdx = 0u;
                    for (UINT i = 0; i < vertCount; ++i) {
                        const UINT idx = read_src_idx(i);
                        if (idx < minIdx) minIdx = idx;
                        if (idx > maxIdx) maxIdx = idx;
                    }
                    const INT firstV = (std::max)(0, baseVertex + static_cast<INT>(minIdx));
                    const INT lastV = (std::min)(static_cast<INT>(maxVertsInVb) - 1,
                                                 baseVertex + static_cast<INT>(maxIdx));
                    if (lastV < firstV) return kD3DOk;
                    dynVertStart = static_cast<UINT>(firstV);
                    dynVertCount = static_cast<UINT>(lastV - firstV + 1);
                    drawBaseVertex = baseVertex - static_cast<INT>(dynVertStart);
                } else {
                    dynVertStart = 0u;
                    dynVertCount = maxVertsInVb;
                    drawBaseVertex = baseVertex;
                }
            } else {
                if (startVertex >= maxVertsInVb) return kD3DOk;
                dynVertStart = startVertex;
                dynVertCount = (std::min)(vertCount, maxVertsInVb - startVertex);
            }
        }

        const UINT upVertCount = (indexed && numVertices > 0u) ? numVertices : vertCount;
        UINT64 neededUpload = 4ull * 512ull; // b0..b3 CBVs with 256-byte alignment slack
        if (upVerts) {
            neededUpload += static_cast<UINT64>(upVertCount) * upStride + 64ull;
        } else if (anyDynamicVb) {
            for (UINT s = 0u; s < 8u; ++s) {
                if ((usedStreams & (1u << s)) != 0u && streams_[s].vb && streams_[s].vb->needs_dyn_snapshot()) {
                    const UINT st = streams_[s].stride ? streams_[s].stride : 32u;
                    neededUpload += static_cast<UINT64>(dynVertCount) * st + 64ull;
                }
            }
        }
        const bool useStaticFanIb = (isFan && !indexed && staticFanIb_ && primCount <= kMaxStaticFanPrims);
        if (isFan && !useStaticFanIb) {
            neededUpload += static_cast<UINT64>(primCount) * 3ull * sizeof(std::uint32_t) + 64ull;
        } else if (indexed && (upIndices || dynamicIb)) {
            neededUpload += static_cast<UINT64>(vertCount) * srcIdxBytes + 64ull;
        }

        if (align_up_u64(uploadCursor_, 256ull) + neededUpload > kUploadSliceBytes ||
            (!srvTableCached && gpuSrvCursor_ + 4u > kGpuSrvSliceDescriptors)) {
            flush_gpu();
            ensure_recording();
            srvTableCached = false;
            cachedSrvBase_ = 0xFFFFFFFFu;
        }

        transition_surface_for_rtv(rt);
        const UINT rtvSlot = rt->rtv_slot();
        const UINT dsvSlot = useDs ? currentDs_->dsv_slot() : 0xFFFFFFFFu;
        if (cmdState_.rtvSlot != rtvSlot || cmdState_.dsvSlot != dsvSlot) {
            const D3D12_CPU_DESCRIPTOR_HANDLE rtvH = rtv_handle(rtvSlot);
            if (useDs) {
                const D3D12_CPU_DESCRIPTOR_HANDLE dsvH = dsv_handle(dsvSlot);
                cmdList_->OMSetRenderTargets(1u, &rtvH, FALSE, &dsvH);
            } else {
                cmdList_->OMSetRenderTargets(1u, &rtvH, FALSE, nullptr);
            }
            cmdState_.rtvSlot = rtvSlot;
            cmdState_.dsvSlot = dsvSlot;
        }

        // Viewport & scissor (skip recompute + memcmp when unchanged):
        // For D3DFVF_XYZRHW (Ui2dVS & VolumetricSmokeVS), D3D8 bypasses the viewport transform
        // (vertices are already in render-target pixel coords) and clips to the viewport rect.
        const bool isScreenSpace = (vsId == ShaderId::Ui2dVS || vsId == ShaderId::VolumetricSmokeVS);
        if (viewportDirty_ || !cmdState_.hasVp || !cmdState_.hasScissor || isScreenSpace != cachedLastWasUi2d_) {
            D3D12_VIEWPORT vp{};
            if (isScreenSpace) {
                vp.TopLeftX = 0.0f;
                vp.TopLeftY = 0.0f;
                vp.Width = static_cast<float>((std::max)(1u, rt->width()));
                vp.Height = static_cast<float>((std::max)(1u, rt->height()));
                vp.MinDepth = 0.0f;
                vp.MaxDepth = 1.0f;
            } else {
                const UINT effVpW = viewport_.Width > 0u ? viewport_.Width : rt->width();
                const UINT effVpH = viewport_.Height > 0u ? viewport_.Height : rt->height();
                vp.TopLeftX = static_cast<float>(viewport_.X);
                vp.TopLeftY = static_cast<float>(viewport_.Y);
                vp.Width = static_cast<float>((std::max)(1u, effVpW));
                vp.Height = static_cast<float>((std::max)(1u, effVpH));
                float minZ = (std::max)(0.0f, (std::min)(1.0f, viewport_.MinZ));
                float maxZ = (std::max)(0.0f, (std::min)(1.0f, viewport_.MaxZ));
                if (maxZ < minZ) {
                    minZ = 0.0f;
                    maxZ = 1.0f;
                }
                vp.MinDepth = minZ;
                vp.MaxDepth = maxZ;
            }
            if (!cmdState_.hasVp || std::memcmp(&cmdState_.vp, &vp, sizeof(vp)) != 0) {
                cmdList_->RSSetViewports(1u, &vp);
                cmdState_.vp = vp;
                cmdState_.hasVp = true;
            }

            const UINT effScW = viewport_.Width > 0u ? viewport_.Width : rt->width();
            const UINT effScH = viewport_.Height > 0u ? viewport_.Height : rt->height();
            D3D12_RECT scissor{
                (std::max)(0L, static_cast<LONG>(viewport_.X)),
                (std::max)(0L, static_cast<LONG>(viewport_.Y)),
                (std::min)(static_cast<LONG>(rt->width()), static_cast<LONG>(viewport_.X + effScW)),
                (std::min)(static_cast<LONG>(rt->height()), static_cast<LONG>(viewport_.Y + effScH))
            };
            if (scissor.right <= scissor.left || scissor.bottom <= scissor.top) {
                scissor = {0, 0, static_cast<LONG>(rt->width()), static_cast<LONG>(rt->height())};
            }
            if (!cmdState_.hasScissor || std::memcmp(&cmdState_.scissor, &scissor, sizeof(scissor)) != 0) {
                cmdList_->RSSetScissorRects(1u, &scissor);
                cmdState_.scissor = scissor;
                cmdState_.hasScissor = true;
            }
            viewportDirty_ = false;
            cachedLastWasUi2d_ = isScreenSpace;
        }

        if (cmdState_.pso != pso) {
            cmdList_->SetPipelineState(pso);
            cmdState_.pso = pso;
        }
        if (cmdState_.topo != iaTopo) {
            cmdList_->IASetPrimitiveTopology(iaTopo);
            cmdState_.topo = iaTopo;
        }
        const UINT stencilRef = renderStates_[D3DRS_STENCILREF] & 0xFFu;
        if (cmdState_.stencilRef != stencilRef) {
            cmdList_->OMSetStencilRef(stencilRef);
            cmdState_.stencilRef = stencilRef;
        }

        // Upload & bind b0..b3 constant buffers independently using granular dirty flags
        // (skip packing, memcmp, upload, and SetGraphicsRootConstantBufferView when clean!).
        const bool isSmokePs = (psId == ShaderId::VolumetricSmokePS);
        if (frameCbDirty_ || isSmokePs) {
            pack_frame_cb(vsId, rt, cachedFrameCb_);
            frameCbDirty_ = false;
            if (!cmdState_.hasCb[0] || std::memcmp(&cmdState_.cb0, &cachedFrameCb_, sizeof(FrameCBData)) != 0) {
                UploadAlloc cb0 = alloc_upload(align_up_u64(sizeof(FrameCBData), 256ull), 256ull);
                if (!cb0.cpuPtr) return kD3DOk;
                std::memcpy(cb0.cpuPtr, &cachedFrameCb_, sizeof(FrameCBData));
                cmdList_->SetGraphicsRootConstantBufferView(0u, cb0.gpuAddr);
                cmdState_.cb0 = cachedFrameCb_;
                cmdState_.hasCb[0] = true;
            }
        } else if (!cmdState_.hasCb[0]) {
            UploadAlloc cb0 = alloc_upload(align_up_u64(sizeof(FrameCBData), 256ull), 256ull);
            if (!cb0.cpuPtr) return kD3DOk;
            std::memcpy(cb0.cpuPtr, &cachedFrameCb_, sizeof(FrameCBData));
            cmdList_->SetGraphicsRootConstantBufferView(0u, cb0.gpuAddr);
            cmdState_.cb0 = cachedFrameCb_;
            cmdState_.hasCb[0] = true;
        }

        if (lightCbDirty_ || isSmokePs) {
            pack_light_cb(vsId, cachedLmCb_);
            if (isSmokePs) {
                cachedLmCb_.gStageConfig[1] = smokeHasDepth ? 1u : 0u;
            }
            lightCbDirty_ = false;
            if (!cmdState_.hasCb[1] || std::memcmp(&cmdState_.cb1, &cachedLmCb_, sizeof(LightMaterialCBData)) != 0) {
                UploadAlloc cb1 = alloc_upload(align_up_u64(sizeof(LightMaterialCBData), 256ull), 256ull);
                if (!cb1.cpuPtr) return kD3DOk;
                std::memcpy(cb1.cpuPtr, &cachedLmCb_, sizeof(LightMaterialCBData));
                cmdList_->SetGraphicsRootConstantBufferView(1u, cb1.gpuAddr);
                cmdState_.cb1 = cachedLmCb_;
                cmdState_.hasCb[1] = true;
            }
        } else if (!cmdState_.hasCb[1]) {
            UploadAlloc cb1 = alloc_upload(align_up_u64(sizeof(LightMaterialCBData), 256ull), 256ull);
            if (!cb1.cpuPtr) return kD3DOk;
            std::memcpy(cb1.cpuPtr, &cachedLmCb_, sizeof(LightMaterialCBData));
            cmdList_->SetGraphicsRootConstantBufferView(1u, cb1.gpuAddr);
            cmdState_.cb1 = cachedLmCb_;
            cmdState_.hasCb[1] = true;
        }

        if (effectCbDirty_ || isSmokePs) {
            pack_effect_cb(vsId, cachedFxCb_);
            if (isSmokePs) {
                cachedFxCb_.gEnvParams[2] = 1.5f;
                cachedFxCb_.gEnvParams[3] = static_cast<float>(GetTickCount64() - startTickMs_) * 0.001f;
                const float* proj = (std::fabs(last3dProj_[0]) > 0.01f) ? last3dProj_ : matProj_;
                cachedFxCb_.gBumpLumParams[2] = proj[10];
                cachedFxCb_.gBumpLumParams[3] = proj[14];
            }
            effectCbDirty_ = false;
            if (!cmdState_.hasCb[2] || std::memcmp(&cmdState_.cb2, &cachedFxCb_, sizeof(EffectCBData)) != 0) {
                UploadAlloc cb2 = alloc_upload(align_up_u64(sizeof(EffectCBData), 256ull), 256ull);
                if (!cb2.cpuPtr) return kD3DOk;
                std::memcpy(cb2.cpuPtr, &cachedFxCb_, sizeof(EffectCBData));
                cmdList_->SetGraphicsRootConstantBufferView(2u, cb2.gpuAddr);
                cmdState_.cb2 = cachedFxCb_;
                cmdState_.hasCb[2] = true;
            }
        } else if (!cmdState_.hasCb[2]) {
            UploadAlloc cb2 = alloc_upload(align_up_u64(sizeof(EffectCBData), 256ull), 256ull);
            if (!cb2.cpuPtr) return kD3DOk;
            std::memcpy(cb2.cpuPtr, &cachedFxCb_, sizeof(EffectCBData));
            cmdList_->SetGraphicsRootConstantBufferView(2u, cb2.gpuAddr);
            cmdState_.cb2 = cachedFxCb_;
            cmdState_.hasCb[2] = true;
        }

        const bool usesDynLightCb = (vsId == ShaderId::CarMegaVS || vsId == ShaderId::Fx2DynLightVS);
        if ((dynLightCbDirty_ && usesDynLightCb) || !cmdState_.hasCb[3]) {
            if (dynLightCbDirty_) {
                pack_dyn_light_cb(vsId, cachedDynCb_);
                dynLightCbDirty_ = false;
            }
            if (!cmdState_.hasCb[3] || std::memcmp(&cmdState_.cb3, &cachedDynCb_, sizeof(DynLightCBData)) != 0) {
                UploadAlloc cb3 = alloc_upload(align_up_u64(sizeof(DynLightCBData), 256ull), 256ull);
                if (!cb3.cpuPtr) return kD3DOk;
                std::memcpy(cb3.cpuPtr, &cachedDynCb_, sizeof(DynLightCBData));
                cmdList_->SetGraphicsRootConstantBufferView(3u, cb3.gpuAddr);
                cmdState_.cb3 = cachedDynCb_;
                cmdState_.hasCb[3] = true;
            }
        }

        // Track 3D perspective camera state on the main backbuffer for XeGTAO, RT Reflections, Volumetric Smoke & SMAA T2x.
        if ((modernOpts_.enableXeGTAO || modernOpts_.enableRealtimeReflections ||
             modernOpts_.enableVolumetricSmoke || modernOpts_.enableSmaaT2x) &&
            currentRt_ == nullptr && vsId != ShaderId::Ui2dVS &&
            vsId != ShaderId::VolumetricSmokeVS && vsId != ShaderId::ShadowVolumeVS) {
            const UINT effVpW = viewport_.Width > 0u ? viewport_.Width : rt->width();
            const UINT effVpH = viewport_.Height > 0u ? viewport_.Height : rt->height();
            if (std::fabs(matProj_[0]) > 0.01f && std::fabs(matProj_[5]) > 0.01f && matProj_[11] > 0.5f &&
                effVpW >= backBufferWidth_ / 2u && effVpH >= backBufferHeight_ / 2u) {
                rendered3dThisFrame_ = true;
                any3dRenderedThisFrame_ = true;
                std::memcpy(last3dProj_, matProj_, 64);
                if (cachedUnjitteredViewProjValid_) {
                    std::memcpy(last3dViewProj_, cachedUnjitteredViewProj_, 64);
                    std::memcpy(last3dEyePos_, cachedFrameCb_.gEyePosition, 16);
                }
                const float lLenSq = cachedLmCb_.gLightDir[0] * cachedLmCb_.gLightDir[0] +
                                     cachedLmCb_.gLightDir[1] * cachedLmCb_.gLightDir[1] +
                                     cachedLmCb_.gLightDir[2] * cachedLmCb_.gLightDir[2];
                if (lLenSq > 1e-4f) {
                    std::memcpy(last3dLightDir_, cachedLmCb_.gLightDir, 16);
                }
                last3dViewport_ = viewport_;
            }
        }

        // Bind cached 4-SRV table & persistent 4-sampler table (skip redundant root table calls)
        UINT srvBase = cachedSrvBase;
        if (!srvTableCached) {
            srvBase = alloc_gpu_srv_table(cachedSrvCpuSlots_);
            cachedSrvBase_ = srvBase;
            cachedSrvEpoch_ = srvTableEpoch_;
        }
        if (cmdState_.srvBase != srvBase) {
            cmdList_->SetGraphicsRootDescriptorTable(4u, gpu_srv_gpu_handle(srvBase));
            cmdState_.srvBase = srvBase;
        }
        if (cmdState_.sampBase != sampBase) {
            cmdList_->SetGraphicsRootDescriptorTable(5u, gpu_samp_gpu_handle(sampBase));
            cmdState_.sampBase = sampBase;
        }

        auto bind_vb = [&](UINT slot, const D3D12_VERTEX_BUFFER_VIEW& vbv) {
            if (!cmdState_.hasVbv[slot] ||
                cmdState_.vbv[slot].BufferLocation != vbv.BufferLocation ||
                cmdState_.vbv[slot].SizeInBytes != vbv.SizeInBytes ||
                cmdState_.vbv[slot].StrideInBytes != vbv.StrideInBytes) {
                cmdList_->IASetVertexBuffers(slot, 1u, &vbv);
                cmdState_.vbv[slot] = vbv;
                cmdState_.hasVbv[slot] = true;
            }
        };
        auto bind_ib = [&](const D3D12_INDEX_BUFFER_VIEW& ibv) {
            if (!cmdState_.hasIbv ||
                cmdState_.ibv.BufferLocation != ibv.BufferLocation ||
                cmdState_.ibv.SizeInBytes != ibv.SizeInBytes ||
                cmdState_.ibv.Format != ibv.Format) {
                cmdList_->IASetIndexBuffer(&ibv);
                cmdState_.ibv = ibv;
                cmdState_.hasIbv = true;
            }
        };

        // Bind vertex buffer(s)
        UINT drawStartVertex = startVertex;
        if (upVerts) {
            const UINT64 vBytes = static_cast<UINT64>(upVertCount) * upStride;
            UploadAlloc vAlloc = alloc_upload(vBytes, 16ull);
            if (!vAlloc.cpuPtr) return kD3DOk;
            std::memcpy(vAlloc.cpuPtr, upVerts, static_cast<std::size_t>(vBytes));
            D3D12_VERTEX_BUFFER_VIEW vbv{};
            vbv.BufferLocation = vAlloc.gpuAddr;
            vbv.SizeInBytes = static_cast<UINT>(vBytes);
            vbv.StrideInBytes = upStride;
            bind_vb(0u, vbv);
            drawStartVertex = 0u;
        } else if (anyDynamicVb) {
            for (UINT s = 0u; s < 8u; ++s) {
                if ((usedStreams & (1u << s)) == 0u) continue;
                auto* vb = streams_[s].vb;
                if (!vb) continue;
                const UINT st = streams_[s].stride ? streams_[s].stride : 32u;
                const UINT64 srcByteOff = static_cast<UINT64>(dynVertStart) * st;
                if (vb->needs_dyn_snapshot()) {
                    if (!vb->cpu_ptr() || srcByteOff >= vb->length()) {
                        if (s == 0u) return kD3DOk;
                        continue;
                    }
                    const UINT64 avail = static_cast<UINT64>(vb->length()) - srcByteOff;
                    const UINT64 vBytes = (std::min)(static_cast<UINT64>(dynVertCount) * st, avail);
                    D3D12_GPU_VIRTUAL_ADDRESS gpuAddr = 0ull;
                    if (!vb->try_reuse_snapshot(frameCounter_, srcByteOff, vBytes, gpuAddr)) {
                        UploadAlloc vAlloc = alloc_upload(vBytes, 16ull);
                        if (!vAlloc.cpuPtr) return kD3DOk;
                        std::memcpy(vAlloc.cpuPtr, vb->cpu_ptr() + srcByteOff, static_cast<std::size_t>(vBytes));
                        gpuAddr = vAlloc.gpuAddr;
                        vb->record_snapshot(frameCounter_, srcByteOff, vBytes, gpuAddr);
                    }
                    D3D12_VERTEX_BUFFER_VIEW vbv{};
                    vbv.BufferLocation = gpuAddr;
                    vbv.SizeInBytes = static_cast<UINT>(vBytes);
                    vbv.StrideInBytes = st;
                    bind_vb(s, vbv);
                } else if (vb->resource() && srcByteOff < vb->length()) {
                    vb->mark_drawn(frameCounter_);
                    D3D12_VERTEX_BUFFER_VIEW vbv{};
                    vbv.BufferLocation = vb->gpu_address() + srcByteOff;
                    vbv.SizeInBytes = static_cast<UINT>(vb->length() - srcByteOff);
                    vbv.StrideInBytes = st;
                    bind_vb(s, vbv);
                }
            }
            drawStartVertex = 0u;
        } else if (usedStreams == 1u) {
            auto* vb0 = streams_[0].vb;
            if (vb0 && vb0->resource()) {
                vb0->mark_drawn(frameCounter_);
                D3D12_VERTEX_BUFFER_VIEW svbv{};
                svbv.BufferLocation = vb0->gpu_address();
                svbv.SizeInBytes = vb0->length();
                svbv.StrideInBytes = streams_[0].stride ? streams_[0].stride : 32u;
                bind_vb(0u, svbv);
            }
        } else {
            for (UINT s = 0u; s < 8u; ++s) {
                if ((usedStreams & (1u << s)) == 0u) continue;
                if (streams_[s].vb && streams_[s].vb->resource()) {
                    streams_[s].vb->mark_drawn(frameCounter_);
                    D3D12_VERTEX_BUFFER_VIEW svbv{};
                    svbv.BufferLocation = streams_[s].vb->gpu_address();
                    svbv.SizeInBytes = streams_[s].vb->length();
                    svbv.StrideInBytes = streams_[s].stride ? streams_[s].stride : 32u;
                    bind_vb(s, svbv);
                }
            }
        }

        // Handle D3DPT_TRIANGLEFAN (BOTH non-indexed AND indexed!) by expanding to a
        // triangle-list index buffer. Non-indexed fans <= kMaxStaticFanPrims reuse the
        // pre-built staticFanIb_ with BaseVertexLocation = drawStartVertex (zero upload).
        if (isFan) {
            const UINT triIndexCount = primCount * 3u;
            if (useStaticFanIb) {
                bind_ib(staticFanIbView_);
                cmdList_->DrawIndexedInstanced(triIndexCount, 1u, 0u, static_cast<INT>(drawStartVertex), 0u);
                return kD3DOk;
            }
            UploadAlloc iAlloc = alloc_upload(static_cast<UINT64>(triIndexCount) * sizeof(std::uint32_t), 4ull);
            if (!iAlloc.cpuPtr) return kD3DOk;
            auto* dstIdx = static_cast<std::uint32_t*>(iAlloc.cpuPtr);
            if (indexed) {
                const std::uint32_t i0 = read_src_idx(0u);
                for (UINT t = 0; t < primCount; ++t) {
                    dstIdx[t * 3 + 0] = i0;
                    dstIdx[t * 3 + 1] = read_src_idx(t + 1u);
                    dstIdx[t * 3 + 2] = read_src_idx(t + 2u);
                }
            } else {
                for (UINT t = 0; t < primCount; ++t) {
                    dstIdx[t * 3 + 0] = drawStartVertex;
                    dstIdx[t * 3 + 1] = drawStartVertex + t + 1u;
                    dstIdx[t * 3 + 2] = drawStartVertex + t + 2u;
                }
            }
            D3D12_INDEX_BUFFER_VIEW ibv{};
            ibv.BufferLocation = iAlloc.gpuAddr;
            ibv.SizeInBytes = triIndexCount * sizeof(std::uint32_t);
            ibv.Format = DXGI_FORMAT_R32_UINT;
            bind_ib(ibv);
            cmdList_->DrawIndexedInstanced(triIndexCount, 1u, 0u, indexed ? drawBaseVertex : 0, 0u);
            return kD3DOk;
        }

        if (indexed) {
            if (upIndices || dynamicIb) {
                if (!srcIdxBase || srcIdxAvailCount < vertCount) return kD3DOk;
                const UINT64 iBytes = static_cast<UINT64>(vertCount) * srcIdxBytes;
                D3D12_GPU_VIRTUAL_ADDRESS ibGpuAddr = 0ull;
                const UINT64 ibSrcOff = static_cast<UINT64>(startIndex) * srcIdxBytes;
                if (!upIndices && boundIb_ &&
                    boundIb_->try_reuse_snapshot(frameCounter_, ibSrcOff, iBytes, ibGpuAddr)) {
                    // Reused cached dynamic IB snapshot in upload ring.
                } else {
                    UploadAlloc iAlloc = alloc_upload(iBytes, 4ull);
                    if (!iAlloc.cpuPtr) return kD3DOk;
                    std::memcpy(iAlloc.cpuPtr, srcIdxBase, static_cast<std::size_t>(iBytes));
                    ibGpuAddr = iAlloc.gpuAddr;
                    if (!upIndices && boundIb_) {
                        boundIb_->record_snapshot(frameCounter_, ibSrcOff, iBytes, ibGpuAddr);
                    }
                }
                D3D12_INDEX_BUFFER_VIEW ibv{};
                ibv.BufferLocation = ibGpuAddr;
                ibv.SizeInBytes = static_cast<UINT>(iBytes);
                ibv.Format = indexFmt;
                bind_ib(ibv);
                cmdList_->DrawIndexedInstanced(vertCount, 1u, 0u, drawBaseVertex, 0u);
            } else {
                boundIb_->mark_drawn(frameCounter_);
                D3D12_INDEX_BUFFER_VIEW ibv{};
                ibv.BufferLocation = boundIb_->gpu_address();
                ibv.SizeInBytes = boundIb_->length();
                ibv.Format = boundIb_->dxgi_index_format();
                bind_ib(ibv);
                cmdList_->DrawIndexedInstanced(vertCount, 1u, startIndex, drawBaseVertex, 0u);
            }
        } else {
            cmdList_->DrawInstanced(vertCount, 1u, drawStartVertex, 0u);
        }
        return kD3DOk;
    }

    DWORD alloc_state_block(StateBlockEntry* sb) {
        for (std::size_t i = 0; i < stateBlocks_.size(); ++i) {
            if (!stateBlocks_[i]) {
                stateBlocks_[i] = sb;
                return static_cast<DWORD>(i + 1);
            }
        }
        stateBlocks_.push_back(sb);
        return static_cast<DWORD>(stateBlocks_.size());
    }

    StateBlockEntry* get_state_block(DWORD token) const {
        if (token == 0u || token > stateBlocks_.size()) return nullptr;
        return stateBlocks_[token - 1];
    }

    DWORD alloc_vertex_shader(ParsedVertexShader* vs) {
        for (std::size_t i = 0; i < vertexShaders_.size(); ++i) {
            if (!vertexShaders_[i]) {
                vertexShaders_[i] = vs;
                return static_cast<DWORD>(i + 1);
            }
        }
        vertexShaders_.push_back(vs);
        return static_cast<DWORD>(vertexShaders_.size());
    }

    DWORD alloc_pixel_shader(ShaderId ps) {
        for (std::size_t i = 0; i < pixelShaders_.size(); ++i) {
            if (pixelShaders_[i] == ShaderId::Count) {
                pixelShaders_[i] = ps;
                return static_cast<DWORD>(i + 1);
            }
        }
        pixelShaders_.push_back(ps);
        return static_cast<DWORD>(pixelShaders_.size());
    }

    DX12ApiWrapper* api_;
    UINT adapterOrdinal_;
    D3DDEVTYPE deviceType_;
    HWND focusWindow_;
    DWORD behaviorFlags_;
    UINT64 dedicatedVram_;
    ULONG refs_;

    // DX12 core objects
    IDXGIFactory4* factory_ = nullptr;
    ID3D12Device* device_ = nullptr;
    ID3D12CommandQueue* cmdQueue_ = nullptr;
    IDXGISwapChain3* swapChain_ = nullptr;
    ID3D12CommandAllocator* cmdAllocators_[kFrameCount]{};
    ID3D12GraphicsCommandList* cmdList_ = nullptr;
    bool cmdListOpen_ = false;
    ID3D12Fence* fence_ = nullptr;
    HANDLE fenceEvent_ = nullptr;
    UINT64 nextFenceValue_ = 0ull;
    UINT64 frameFenceValues_[kFrameCount]{};
    UINT64 frameCounter_ = 1ull;
    UINT frameIndex_ = 0u;
    bool allowTearing_ = false;

    // Descriptor heaps & allocators
    ID3D12DescriptorHeap* rtvHeap_ = nullptr;
    ID3D12DescriptorHeap* dsvHeap_ = nullptr;
    ID3D12DescriptorHeap* srvCpuHeap_ = nullptr;
    ID3D12DescriptorHeap* srvGpuHeap_ = nullptr;
    ID3D12DescriptorHeap* sampCpuHeap_ = nullptr;
    ID3D12DescriptorHeap* sampGpuHeap_ = nullptr;
    UINT rtvDescSize_ = 0u;
    UINT dsvDescSize_ = 0u;
    UINT srvDescSize_ = 0u;
    UINT sampDescSize_ = 0u;
    DescriptorSlotAllocator rtvAlloc_;
    DescriptorSlotAllocator dsvAlloc_;
    DescriptorSlotAllocator cpuSrvAlloc_;
    DescriptorSlotAllocator cpuSampAlloc_;
    UINT gpuSrvCursor_ = 0u;
    UINT gpuSampCursor_ = 0u;

    // Root signature, upload ring, fallback resources
    ID3D12RootSignature* rootSignature_ = nullptr;
    ID3D12Resource* uploadRing_ = nullptr;
    std::uint8_t* uploadRingMapped_ = nullptr;
    UINT64 uploadCursor_ = 0ull;
    ID3D12Resource* whiteTex_ = nullptr;
    ID3D12Resource* defaultAttrVb_ = nullptr;
    static constexpr UINT kMaxStaticFanPrims = 1024u;
    ID3D12Resource* staticFanIb_ = nullptr;
    D3D12_INDEX_BUFFER_VIEW staticFanIbView_{};
    UINT boundTexMask_ = 0u;

    // SwapChain & active targets
    D3D8PresentParameters presentParams_{};
    UINT backBufferWidth_ = 800u;
    UINT backBufferHeight_ = 600u;
    DX12SurfaceWrapper* backBuffers_[kFrameCount]{};
    DX12SurfaceWrapper* autoDepthStencil_ = nullptr;
    DX12SurfaceWrapper* currentRt_ = nullptr;
    DX12SurfaceWrapper* currentDs_ = nullptr;
    bool depthIs16Bit_ = false;
    BOOL cursorVisible_ = TRUE;
    D3DGAMMARAMP gammaRamp_{};
    D3DVIEWPORT9 viewport_{};
    D3DCLIPSTATUS9 clipStatus_{};

    // Tracked D3D8 pipeline state
    float matWorld_[16]{};
    float matView_[16]{};
    float matProj_[16]{};
    D3DMATERIAL9 material_{};
    D3DLIGHT9 lights_[8]{};
    bool lightEnabled_[8]{};
    float clipPlanes_[6][4]{};
    DWORD renderStates_[210]{};
    DWORD tss_[8][32]{};
    DX12TextureWrapper* boundTextures_[8]{};
    StreamBinding streams_[16]{};
    DX12IndexBufferWrapper* boundIb_ = nullptr;
    INT baseVertexIndex_ = 0;
    DWORD currentVertexShader_ = 0u;
    DWORD currentPixelShader_ = 0u;
    UINT currentPalette_ = 0u;
    float vsConst_[96][4]{};
    float psConst_[8][4]{};

    struct PersistentSamplerTableEntry {
        bool used = false;
        UINT cpuSlots[4]{};
        UINT gpuBase = 0u;
    };

    struct FrameSrvTableEntry {
        UINT epoch = 0u;
        UINT cpuSlots[4]{};
        UINT gpuBase = 0u;
    };

    struct CmdListState {
        ID3D12PipelineState* pso = nullptr;
        D3D12_PRIMITIVE_TOPOLOGY topo = D3D_PRIMITIVE_TOPOLOGY_UNDEFINED;
        UINT stencilRef = 0xFFFFFFFFu;
        UINT rtvSlot = 0xFFFFFFFFu;
        UINT dsvSlot = 0xFFFFFFFFu;
        UINT srvBase = 0xFFFFFFFFu;
        UINT sampBase = 0xFFFFFFFFu;
        bool hasVp = false;
        D3D12_VIEWPORT vp{};
        bool hasScissor = false;
        D3D12_RECT scissor{};
        bool hasCb[4]{};
        FrameCBData cb0{};
        LightMaterialCBData cb1{};
        EffectCBData cb2{};
        DynLightCBData cb3{};
        bool hasVbv[8]{};
        D3D12_VERTEX_BUFFER_VIEW vbv[8]{};
        bool hasIbv = false;
        D3D12_INDEX_BUFFER_VIEW ibv{};

        void reset() {
            pso = nullptr;
            topo = D3D_PRIMITIVE_TOPOLOGY_UNDEFINED;
            stencilRef = 0xFFFFFFFFu;
            rtvSlot = 0xFFFFFFFFu;
            dsvSlot = 0xFFFFFFFFu;
            srvBase = 0xFFFFFFFFu;
            sampBase = 0xFFFFFFFFu;
            hasVp = false;
            hasScissor = false;
            for (UINT i = 0; i < 4u; ++i) hasCb[i] = false;
            for (UINT i = 0; i < 8u; ++i) hasVbv[i] = false;
            hasIbv = false;
        }
    };

    StateBlockEntry* recordingSb_ = nullptr;
    PodVec<StateBlockEntry*> stateBlocks_;
    PodVec<ParsedVertexShader*> vertexShaders_;
    PodVec<ShaderId> pixelShaders_;
    PodVec<PsoCacheEntry> psoCache_;
    PodVec<UINT> psoHashBuckets_;
    std::uint64_t lastPsoHash_ = 0ull;
    PsoKey lastPsoKey_{};
    ID3D12PipelineState* lastPso_ = nullptr;
    PodVec<SamplerCacheEntry> samplerCache_;
    PersistentSamplerTableEntry sampTableHash_[kSampTableHashSize]{};
    FrameSrvTableEntry srvTableHash_[kSrvTableHashSize]{};
    UINT srvTableEpoch_ = 0u;
    CmdListState cmdState_{};
    PodVec<ID3D12Resource*> deferredRelease_[kFrameCount];

    // Granular dirty flags & cached draw state (skips per-draw PSO/layout/CB/SRV/sampler/VP work)
    bool shaderDirty_ = true;
    bool layoutDirty_ = true;
    bool psoDirty_ = true;
    bool frameCbDirty_ = true;
    bool viewProjDirty_ = true;
    bool lightCbDirty_ = true;
    bool effectCbDirty_ = true;
    bool dynLightCbDirty_ = true;
    bool texDirty_ = true;
    bool sampDirty_ = true;
    bool stageSampDirty_[4]{true, true, true, true};
    bool viewportDirty_ = true;

    ShaderId cachedVsId_ = ShaderId::FfpWorldVS;
    ShaderId cachedPsId_ = ShaderId::FfpWorldPS;
    const ParsedVertexShader* cachedPvs_ = nullptr;
    D3D12_INPUT_ELEMENT_DESC cachedLayout_[16]{};
    UINT cachedLayoutCount_ = 0u;
    std::uint64_t cachedLayoutHash_ = 0ull;
    UINT cachedUsedStreams_ = 1u;
    D3D12_PRIMITIVE_TOPOLOGY_TYPE cachedPsoTopo_ = D3D12_PRIMITIVE_TOPOLOGY_TYPE_UNDEFINED;
    DX12SurfaceWrapper* cachedPsoRt_ = nullptr;
    DX12SurfaceWrapper* cachedPsoDs_ = nullptr;
    ID3D12PipelineState* cachedPso_ = nullptr;

    float cachedMatViewProj_[16]{};
    FrameCBData cachedFrameCb_{};
    LightMaterialCBData cachedLmCb_{};
    EffectCBData cachedFxCb_{};
    DynLightCBData cachedDynCb_{};

    UINT cachedSrvCpuSlots_[4]{};
    UINT cachedSrvBase_ = 0xFFFFFFFFu;
    UINT cachedSrvEpoch_ = 0u;
    UINT cachedStageSampSlots_[4]{0u, 0u, 0u, 0u};
    UINT cachedSampBase_ = 0xFFFFFFFFu;
    bool cachedLastWasUi2d_ = false;
    bool cachedLastSmokeHasDepth_ = false;
    bool cachedLastRtReflectBound_ = false;

    // Modern graphics options & FX resources (XeGTAO, Real-Time Reflections, Volumetric Smoke)
    ModernGfxOptions modernOpts_{};
    UINT64 startTickMs_ = 0ull;
    UINT pointClampSampSlot_ = 0u;
    UINT linearClampSampSlot_ = 0u;

    ID3D12Resource* depthCopyTex_ = nullptr;
    D3D12_RESOURCE_STATES depthCopyState_ = D3D12_RESOURCE_STATE_COMMON;
    UINT depthCopySrvSlot_ = 0xFFFFFFFFu;

    ID3D12Resource* xegtaoRawTex_ = nullptr;
    D3D12_RESOURCE_STATES xegtaoRawState_ = D3D12_RESOURCE_STATE_COMMON;
    UINT xegtaoRawRtvSlot_ = 0xFFFFFFFFu;
    UINT xegtaoRawSrvSlot_ = 0xFFFFFFFFu;
    UINT xegtaoWidth_ = 1u;
    UINT xegtaoHeight_ = 1u;

    ID3D12Resource* rtReflectTex_ = nullptr;
    D3D12_RESOURCE_STATES rtReflectState_ = D3D12_RESOURCE_STATE_COMMON;
    UINT rtReflectRtvSlot_ = 0xFFFFFFFFu;
    UINT rtReflectSrvSlot_ = 0xFFFFFFFFu;

    ID3D12Resource* rtReflectTempTex_ = nullptr;
    D3D12_RESOURCE_STATES rtReflectTempState_ = D3D12_RESOURCE_STATE_COMMON;
    UINT rtReflectTempRtvSlot_ = 0xFFFFFFFFu;
    UINT rtReflectTempSrvSlot_ = 0xFFFFFFFFu;

    ID3D12Resource* sceneColorCopyTex_ = nullptr;
    D3D12_RESOURCE_STATES sceneColorCopyState_ = D3D12_RESOURCE_STATE_COMMON;
    UINT sceneColorCopySrvSlot_ = 0xFFFFFFFFu;

    // SMAA T2x + Reprojection resources & temporal history state
    ID3D12Resource* smaaAreaTex_ = nullptr;
    UINT smaaAreaSrvSlot_ = 0xFFFFFFFFu;
    ID3D12Resource* smaaSearchTex_ = nullptr;
    UINT smaaSearchSrvSlot_ = 0xFFFFFFFFu;
    bool smaaLutsUploaded_ = false;

    ID3D12Resource* smaaEdgesTex_ = nullptr;
    D3D12_RESOURCE_STATES smaaEdgesState_ = D3D12_RESOURCE_STATE_COMMON;
    UINT smaaEdgesRtvSlot_ = 0xFFFFFFFFu;
    UINT smaaEdgesSrvSlot_ = 0xFFFFFFFFu;

    ID3D12Resource* smaaWeightsTex_ = nullptr;
    D3D12_RESOURCE_STATES smaaWeightsState_ = D3D12_RESOURCE_STATE_COMMON;
    UINT smaaWeightsRtvSlot_ = 0xFFFFFFFFu;
    UINT smaaWeightsSrvSlot_ = 0xFFFFFFFFu;

    ID3D12Resource* smaaBlendTex_ = nullptr;
    D3D12_RESOURCE_STATES smaaBlendState_ = D3D12_RESOURCE_STATE_COMMON;
    UINT smaaBlendRtvSlot_ = 0xFFFFFFFFu;
    UINT smaaBlendSrvSlot_ = 0xFFFFFFFFu;

    ID3D12Resource* smaaHistoryTex_[2]{nullptr, nullptr};
    D3D12_RESOURCE_STATES smaaHistoryState_[2]{D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_STATE_COMMON};
    UINT smaaHistoryRtvSlot_[2]{0xFFFFFFFFu, 0xFFFFFFFFu};
    UINT smaaHistorySrvSlot_[2]{0xFFFFFFFFu, 0xFFFFFFFFu};

    UINT smaaFrameIdx_ = 0u;
    UINT smaaHistoryWidth_ = 0u;
    UINT smaaHistoryHeight_ = 0u;
    bool smaaHistoryValid_ = false;
    bool smaaDoneThisFrame_ = false;
    bool any3dRenderedThisFrame_ = false;
    bool cachedUnjitteredViewProjValid_ = false;
    float cachedUnjitteredViewProj_[16]{};
    float smaaPrevViewProj_[16]{};
    float smaaPrevEyePos_[4]{};
    D3DVIEWPORT9 smaaPrevViewport_{};

    DX12TextureWrapper* lastStaticEnvMap_ = nullptr;
    bool rtReflectReady_ = false;
    bool rendered3dThisFrame_ = false;
    bool postFxDoneThisFrame_ = false;
    bool rtReflectDoneThisFrame_ = false;
    bool depthCopiedThisFrame_ = false;
    float last3dProj_[16]{};
    float last3dViewProj_[16]{};
    float last3dEyePos_[4]{};
    float last3dLightDir_[4]{};
    D3DVIEWPORT9 last3dViewport_{};
};

// ---------------------------------------------------------------------------
// IDirect3D8 -> DXGI 1.4/1.6 Adapter Enumeration & Direct3D 12 Device Factory
// ---------------------------------------------------------------------------
class DX12ApiWrapper {
public:
    explicit DX12ApiWrapper(IDXGIFactory4* factory) : factory_(factory), refs_(1) {
        enumerate_adapters();
    }

    ~DX12ApiWrapper() {
        for (auto* a : adapters_) {
            if (a) a->Release();
        }
        safe_release(factory_);
    }

    // IUnknown + IDirect3D8 vtable (exact 17-slot D3D8 layout)
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) {
        if (!ppvObj) return E_POINTER;
        if (IsEqualGUID(riid, IID_IUnknown)) {
            *ppvObj = this;
            AddRef();
            return S_OK;
        }
        *ppvObj = nullptr;
        return E_NOINTERFACE;
    }
    virtual ULONG STDMETHODCALLTYPE AddRef() { return ++refs_; }
    virtual ULONG STDMETHODCALLTYPE Release() {
        const ULONG r = --refs_;
        if (r == 0) delete this;
        return r;
    }
    virtual HRESULT STDMETHODCALLTYPE RegisterSoftwareDevice(void*) { return E_NOTIMPL; }
    virtual UINT STDMETHODCALLTYPE GetAdapterCount() {
        return static_cast<UINT>(adapters_.size());
    }
    virtual HRESULT STDMETHODCALLTYPE GetAdapterIdentifier(UINT Adapter, DWORD, D3D8AdapterIdentifier* pIdentifier) {
        if (!pIdentifier || Adapter >= adapters_.size()) return kD3DErrInvalidCall;
        std::memset(pIdentifier, 0, sizeof(*pIdentifier));
        DXGI_ADAPTER_DESC1 desc{};
        if (FAILED(adapters_[Adapter]->GetDesc1(&desc))) return kD3DErrInvalidCall;

        nr::graphics::query_windows_video_driver_info(
            &desc.AdapterLuid, desc.VendorId, desc.DeviceId,
            pIdentifier->Driver, sizeof(pIdentifier->Driver),
            nullptr, 0, &pIdentifier->DriverVersion);
        if (pIdentifier->Driver[0] == '\0') {
            std::snprintf(pIdentifier->Driver, sizeof(pIdentifier->Driver), "d3d12.dll");
        }
        int written = WideCharToMultiByte(CP_UTF8, 0, desc.Description, -1,
                                          pIdentifier->Description, sizeof(pIdentifier->Description) - 1,
                                          nullptr, nullptr);
        if (written <= 0) {
            std::snprintf(pIdentifier->Description, sizeof(pIdentifier->Description), "Direct3D 12 Hardware Adapter");
        }
        pIdentifier->VendorId = desc.VendorId;
        pIdentifier->DeviceId = desc.DeviceId;
        pIdentifier->SubSysId = desc.SubSysId;
        pIdentifier->Revision = desc.Revision;
        pIdentifier->DeviceIdentifier.Data1 = desc.AdapterLuid.LowPart;
        pIdentifier->DeviceIdentifier.Data2 = static_cast<unsigned short>(desc.AdapterLuid.HighPart & 0xFFFF);
        pIdentifier->DeviceIdentifier.Data3 = static_cast<unsigned short>((desc.AdapterLuid.HighPart >> 16) & 0xFFFF);
        return kD3DOk;
    }
    virtual UINT STDMETHODCALLTYPE GetAdapterModeCount(UINT Adapter) {
        populate_modes(Adapter);
        return static_cast<UINT>(cachedModes_.size());
    }
    virtual HRESULT STDMETHODCALLTYPE EnumAdapterModes(UINT Adapter, UINT Mode, D3DDISPLAYMODE* pMode) {
        if (!pMode) return kD3DErrInvalidCall;
        if (cachedAdapter_ != Adapter) {
            populate_modes(Adapter);
        }
        if (Mode >= cachedModes_.size()) return kD3DErrInvalidCall;
        *pMode = cachedModes_[Mode];
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE GetAdapterDisplayMode(UINT Adapter, D3DDISPLAYMODE* pMode) {
        if (!pMode) return kD3DErrInvalidCall;
        pMode->Width = static_cast<UINT>(GetSystemMetrics(SM_CXSCREEN));
        pMode->Height = static_cast<UINT>(GetSystemMetrics(SM_CYSCREEN));
        pMode->RefreshRate = 60u;
        pMode->Format = D3DFMT_X8R8G8B8;
        if (Adapter < adapters_.size()) {
            IDXGIOutput* out = nullptr;
            if (SUCCEEDED(adapters_[Adapter]->EnumOutputs(0u, &out)) && out) {
                DXGI_OUTPUT_DESC od{};
                if (SUCCEEDED(out->GetDesc(&od))) {
                    pMode->Width = static_cast<UINT>(od.DesktopCoordinates.right - od.DesktopCoordinates.left);
                    pMode->Height = static_cast<UINT>(od.DesktopCoordinates.bottom - od.DesktopCoordinates.top);
                }
                out->Release();
            }
        }
        return kD3DOk;
    }
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceType(UINT Adapter, D3DDEVTYPE CheckType, D3DFORMAT DisplayFormat,
                                                      D3DFORMAT BackBufferFormat, BOOL) {
        if (Adapter >= adapters_.size() || CheckType != D3DDEVTYPE_HAL) return kD3DErrNotAvailable;
        if (DisplayFormat == D3DFMT_X8R8G8B8 || DisplayFormat == D3DFMT_A8R8G8B8 ||
            DisplayFormat == D3DFMT_R5G6B5 || DisplayFormat == D3DFMT_X1R5G5B5) {
            if (BackBufferFormat == D3DFMT_X8R8G8B8 || BackBufferFormat == D3DFMT_A8R8G8B8 ||
                BackBufferFormat == D3DFMT_R5G6B5 || BackBufferFormat == D3DFMT_X1R5G5B5) {
                return kD3DOk;
            }
        }
        return kD3DErrNotAvailable;
    }
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceFormat(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT,
                                                        DWORD Usage, D3DRESOURCETYPE, D3DFORMAT CheckFormat) {
        if (Adapter >= adapters_.size() || DeviceType != D3DDEVTYPE_HAL) return kD3DErrNotAvailable;
        if (Usage & D3DUSAGE_DEPTHSTENCIL) {
            return is_depth_d3dfmt(CheckFormat) ? kD3DOk : kD3DErrNotAvailable;
        }
        switch (CheckFormat) {
        case D3DFMT_A8R8G8B8:
        case D3DFMT_X8R8G8B8:
        // Intentionally reject D3DFMT_R8G8B8 (matching D3D9 hardware drivers): NR2003's
        // texture format table lists D3DFMT_R8G8B8 ahead of D3DFMT_X8R8G8B8 with 32-bit
        // pixel packers, so accepting R8G8B8 causes 4-byte writes into 3-byte buffers.
        case D3DFMT_R5G6B5:
        case D3DFMT_A1R5G5B5:
        case D3DFMT_X1R5G5B5:
        case D3DFMT_A4R4G4B4:
        case D3DFMT_X4R4G4B4:
        case D3DFMT_A8:
        case D3DFMT_L8:
        case D3DFMT_A8L8:
        case D3DFMT_DXT1:
        case D3DFMT_DXT2:
        case D3DFMT_DXT3:
        case D3DFMT_DXT4:
        case D3DFMT_DXT5:
        case D3DFMT_V8U8:
        case D3DFMT_L6V5U5:
        case D3DFMT_X8L8V8U8:
        case D3DFMT_Q8W8V8U8:
            return kD3DOk;
        default:
            return kD3DErrNotAvailable;
        }
    }
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceMultiSampleType(UINT Adapter, D3DDEVTYPE DeviceType,
                                                                 D3DFORMAT, BOOL,
                                                                 D3DMULTISAMPLE_TYPE MultiSampleType) {
        if (Adapter >= adapters_.size() || DeviceType != D3DDEVTYPE_HAL) return kD3DErrNotAvailable;
        return (MultiSampleType == D3DMULTISAMPLE_NONE) ? kD3DOk : kD3DErrNotAvailable;
    }
    virtual HRESULT STDMETHODCALLTYPE CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE DeviceType,
                                                             D3DFORMAT, D3DFORMAT,
                                                             D3DFORMAT DepthStencilFormat) {
        if (Adapter >= adapters_.size() || DeviceType != D3DDEVTYPE_HAL) return kD3DErrNotAvailable;
        return is_depth_d3dfmt(DepthStencilFormat) ? kD3DOk : kD3DErrNotAvailable;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDeviceCaps(UINT Adapter, D3DDEVTYPE DeviceType, D3D8Caps* pCaps) {
        if (!pCaps || Adapter >= adapters_.size() || DeviceType != D3DDEVTYPE_HAL) return kD3DErrInvalidCall;
        populate_dx12_d3d8_caps(Adapter, *pCaps);
        return kD3DOk;
    }
    virtual HMONITOR STDMETHODCALLTYPE GetAdapterMonitor(UINT Adapter) {
        if (Adapter < adapters_.size()) {
            IDXGIOutput* out = nullptr;
            if (SUCCEEDED(adapters_[Adapter]->EnumOutputs(0u, &out)) && out) {
                DXGI_OUTPUT_DESC od{};
                HMONITOR mon = SUCCEEDED(out->GetDesc(&od)) ? od.Monitor : nullptr;
                out->Release();
                if (mon) return mon;
            }
        }
        return MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    }
    virtual HRESULT STDMETHODCALLTYPE CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow,
                                                   DWORD BehaviorFlags, D3D8PresentParameters* pPP8,
                                                   void** ppReturnedDeviceInterface) {
        if (!pPP8 || !ppReturnedDeviceInterface || Adapter >= adapters_.size()) return kD3DErrInvalidCall;
        *ppReturnedDeviceInterface = nullptr;

        DXGI_ADAPTER_DESC1 desc{};
        adapters_[Adapter]->GetDesc1(&desc);
        UINT64 dedicatedVram = static_cast<UINT64>(desc.DedicatedVideoMemory);
        IDXGIAdapter3* adapter3 = nullptr;
        if (SUCCEEDED(adapters_[Adapter]->QueryInterface(__uuidof(IDXGIAdapter3),
                                                         reinterpret_cast<void**>(&adapter3))) &&
            adapter3) {
            DXGI_QUERY_VIDEO_MEMORY_INFO memInfo{};
            if (SUCCEEDED(adapter3->QueryVideoMemoryInfo(0u, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &memInfo)) &&
                memInfo.Budget > dedicatedVram) {
                dedicatedVram = memInfo.Budget;
            }
            adapter3->Release();
        }
        if (dedicatedVram == 0u) {
            dedicatedVram = static_cast<UINT64>(desc.SharedSystemMemory);
        }

        auto* dev = new DX12DeviceWrapper(this, Adapter, DeviceType, hFocusWindow, BehaviorFlags,
                                          dedicatedVram);
        const HRESULT hr = dev->initialize(factory_, adapters_[Adapter], *pPP8);
        if (FAILED(hr)) {
            dev->Release();
            return hr;
        }
        AddRef();
        *ppReturnedDeviceInterface = dev;
        return kD3DOk;
    }

private:
    void enumerate_adapters() {
        IDXGIAdapter1* adapter = nullptr;
        for (UINT i = 0; factory_->EnumAdapters1(i, &adapter) != DXGI_ERROR_NOT_FOUND; ++i) {
            DXGI_ADAPTER_DESC1 desc{};
            if (SUCCEEDED(adapter->GetDesc1(&desc)) && (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) == 0u) {
                if (SUCCEEDED(D3D12CreateDevice(adapter, D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device), nullptr))) {
                    adapters_.push_back(adapter);
                    continue;
                }
            }
            adapter->Release();
        }
        // Fallback to WARP software adapter if no hardware DX12 adapter was found.
        if (adapters_.empty()) {
            IDXGIAdapter1* warp = nullptr;
            if (SUCCEEDED(factory_->EnumWarpAdapter(IID_PPV_ARGS(&warp))) && warp) {
                adapters_.push_back(warp);
            }
        }
    }

    void populate_modes(UINT Adapter) {
        cachedAdapter_ = Adapter;
        cachedModes_.clear();
        if (Adapter >= adapters_.size()) return;

        IDXGIOutput* out = nullptr;
        if (SUCCEEDED(adapters_[Adapter]->EnumOutputs(0u, &out)) && out) {
            UINT count = 0u;
            if (SUCCEEDED(out->GetDisplayModeList(DXGI_FORMAT_B8G8R8A8_UNORM, 0u, &count, nullptr)) && count > 0u) {
                PodVec<DXGI_MODE_DESC> list;
                list.resize(count);
                if (SUCCEEDED(out->GetDisplayModeList(DXGI_FORMAT_B8G8R8A8_UNORM, 0u, &count, list.data()))) {
                    for (UINT i = 0; i < count; ++i) {
                        const UINT hz = list[i].RefreshRate.Denominator
                                            ? (list[i].RefreshRate.Numerator / list[i].RefreshRate.Denominator)
                                            : 60u;
                        D3DDISPLAYMODE m{list[i].Width, list[i].Height, hz, D3DFMT_X8R8G8B8};
                        bool dup = false;
                        for (const auto& existing : cachedModes_) {
                            if (existing.Width == m.Width && existing.Height == m.Height &&
                                existing.RefreshRate == m.RefreshRate && existing.Format == m.Format) {
                                dup = true;
                                break;
                            }
                        }
                        if (!dup) {
                            cachedModes_.push_back(m);
                        }
                    }
                }
            }
            out->Release();
        }
        if (cachedModes_.empty()) {
            cachedModes_.push_back({800u, 600u, 60u, D3DFMT_X8R8G8B8});
            cachedModes_.push_back({1024u, 768u, 60u, D3DFMT_X8R8G8B8});
            cachedModes_.push_back({1280u, 720u, 60u, D3DFMT_X8R8G8B8});
            cachedModes_.push_back({1920u, 1080u, 60u, D3DFMT_X8R8G8B8});
        }
    }

    IDXGIFactory4* factory_;
    ULONG refs_;
    PodVec<IDXGIAdapter1*> adapters_;
    UINT cachedAdapter_ = 0xFFFFFFFFu;
    PodVec<D3DDISPLAYMODE> cachedModes_;
};

// ---------------------------------------------------------------------------
// Out-of-line member definitions requiring complete types
// ---------------------------------------------------------------------------
HRESULT DX12DeviceWrapper::initialize(IDXGIFactory4* factory, IDXGIAdapter1* adapter,
                                      const D3D8PresentParameters& pp) {
    factory_ = factory;
    if (factory_) factory_->AddRef();

    HRESULT hr = D3D12CreateDevice(adapter, D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&device_));
    if (FAILED(hr) || !device_) return hr;

    D3D12_COMMAND_QUEUE_DESC qd{};
    qd.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    hr = device_->CreateCommandQueue(&qd, IID_PPV_ARGS(&cmdQueue_));
    if (FAILED(hr)) return hr;

    // Check tearing support via IDXGIFactory5.
    IDXGIFactory5* factory5 = nullptr;
    if (SUCCEEDED(factory_->QueryInterface(IID_PPV_ARGS(&factory5))) && factory5) {
        BOOL tearing = FALSE;
        if (SUCCEEDED(factory5->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING, &tearing, sizeof(tearing)))) {
            allowTearing_ = (tearing != FALSE);
        }
        factory5->Release();
    }

    // Create descriptor heaps (RTV, DSV, CPU SRV, GPU SRV ring, CPU Sampler, GPU Sampler ring).
    auto create_heap = [&](D3D12_DESCRIPTOR_HEAP_TYPE type, UINT num, bool shaderVisible,
                           ID3D12DescriptorHeap** outHeap) -> HRESULT {
        D3D12_DESCRIPTOR_HEAP_DESC hd{};
        hd.Type = type;
        hd.NumDescriptors = num;
        hd.Flags = shaderVisible ? D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE : D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
        return device_->CreateDescriptorHeap(&hd, IID_PPV_ARGS(outHeap));
    };

    if (FAILED(hr = create_heap(D3D12_DESCRIPTOR_HEAP_TYPE_RTV, kMaxRtvDescriptors, false, &rtvHeap_))) return hr;
    if (FAILED(hr = create_heap(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, kMaxDsvDescriptors, false, &dsvHeap_))) return hr;
    if (FAILED(hr = create_heap(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, kMaxCpuSrvDescriptors, false, &srvCpuHeap_))) return hr;
    if (FAILED(hr = create_heap(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, kMaxGpuSrvDescriptors, true, &srvGpuHeap_))) return hr;
    if (FAILED(hr = create_heap(D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER, kMaxCpuSamplerDescriptors, false, &sampCpuHeap_))) return hr;
    if (FAILED(hr = create_heap(D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER, kMaxGpuSamplerDescriptors, true, &sampGpuHeap_))) return hr;

    rtvDescSize_ = device_->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
    dsvDescSize_ = device_->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_DSV);
    srvDescSize_ = device_->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    sampDescSize_ = device_->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER);

    rtvAlloc_.init(kMaxRtvDescriptors, 0u);
    dsvAlloc_.init(kMaxDsvDescriptors, 0u);
    cpuSrvAlloc_.init(kMaxCpuSrvDescriptors, 1u); // Slot 0 reserved for 1x1 white fallback texture
    cpuSampAlloc_.init(kMaxCpuSamplerDescriptors, 1u); // Slot 0 reserved for canonical default sampler

    for (UINT i = 0; i < kFrameCount; ++i) {
        hr = device_->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&cmdAllocators_[i]));
        if (FAILED(hr)) return hr;
    }
    hr = device_->CreateCommandList(0u, D3D12_COMMAND_LIST_TYPE_DIRECT, cmdAllocators_[0], nullptr, IID_PPV_ARGS(&cmdList_));
    if (FAILED(hr)) return hr;
    cmdList_->Close();
    cmdListOpen_ = false;

    hr = device_->CreateFence(0ull, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence_));
    if (FAILED(hr)) return hr;
    fenceEvent_ = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    if (!fenceEvent_) return HRESULT_FROM_WIN32(GetLastError());

    if (FAILED(hr = create_root_signature())) return hr;

    void* ringPtr = nullptr;
    if (FAILED(hr = create_upload_buffer(kUploadRingBytes, &uploadRing_, &ringPtr))) return hr;
    uploadRingMapped_ = static_cast<std::uint8_t*>(ringPtr);

    {
        const UINT64 fanIbBytes = static_cast<UINT64>(kMaxStaticFanPrims) * 3ull * sizeof(std::uint16_t);
        void* fanPtr = nullptr;
        if (SUCCEEDED(create_upload_buffer(fanIbBytes, &staticFanIb_, &fanPtr)) && fanPtr) {
            auto* dst = static_cast<std::uint16_t*>(fanPtr);
            for (UINT t = 0u; t < kMaxStaticFanPrims; ++t) {
                dst[t * 3u + 0u] = 0u;
                dst[t * 3u + 1u] = static_cast<std::uint16_t>(t + 1u);
                dst[t * 3u + 2u] = static_cast<std::uint16_t>(t + 2u);
            }
            staticFanIb_->Unmap(0, nullptr);
            staticFanIbView_.BufferLocation = staticFanIb_->GetGPUVirtualAddress();
            staticFanIbView_.SizeInBytes = static_cast<UINT>(fanIbBytes);
            staticFanIbView_.Format = DXGI_FORMAT_R16_UINT;
        }
    }

    HWND hwnd = pp.hDeviceWindow ? pp.hDeviceWindow : focusWindow_;
    if (!pp.Windowed && hwnd) {
        dxg_configure_borderless_fullscreen_window(hwnd, nullptr);
    }

    backBufferWidth_ = (std::max)(1u, pp.BackBufferWidth);
    backBufferHeight_ = (std::max)(1u, pp.BackBufferHeight);
    presentParams_ = pp;

    DXGI_SWAP_CHAIN_DESC1 scDesc{};
    scDesc.Width = backBufferWidth_;
    scDesc.Height = backBufferHeight_;
    scDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    scDesc.SampleDesc.Count = 1u;
    scDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    scDesc.BufferCount = kFrameCount;
    scDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    scDesc.Flags = allowTearing_ ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0u;

    IDXGISwapChain1* sc1 = nullptr;
    hr = factory_->CreateSwapChainForHwnd(cmdQueue_, hwnd, &scDesc, nullptr, nullptr, &sc1);
    if (FAILED(hr) || !sc1) return hr;
    factory_->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER);
    hr = sc1->QueryInterface(IID_PPV_ARGS(&swapChain_));
    sc1->Release();
    if (FAILED(hr) || !swapChain_) return hr;

    frameIndex_ = swapChain_->GetCurrentBackBufferIndex();
    modernOpts_ = nr::graphics::get_cached_modern_gfx_options(false);

    if (FAILED(hr = create_swapchain_targets(pp.EnableAutoDepthStencil != FALSE, pp.AutoDepthStencilFormat))) {
        return hr;
    }
    if (FAILED(hr = create_fallback_resources())) {
        return hr;
    }

    viewport_.X = 0u;
    viewport_.Y = 0u;
    viewport_.Width = backBufferWidth_;
    viewport_.Height = backBufferHeight_;
    viewport_.MinZ = 0.0f;
    viewport_.MaxZ = 1.0f;
    return kD3DOk;
}

DX12DeviceWrapper::~DX12DeviceWrapper() {
    flush_gpu();

    for (UINT i = 0; i < 8u; ++i) {
        if (boundTextures_[i]) { boundTextures_[i]->Release(); boundTextures_[i] = nullptr; }
    }
    for (UINT i = 0; i < 16u; ++i) {
        if (streams_[i].vb) { streams_[i].vb->Release(); streams_[i].vb = nullptr; }
    }
    if (boundIb_) { boundIb_->Release(); boundIb_ = nullptr; }

    delete recordingSb_;
    for (auto* sb : stateBlocks_) delete sb;
    for (auto* vs : vertexShaders_) delete vs;
    for (auto& e : psoCache_) safe_release(e.pso);

    release_swapchain_targets();
    for (UINT i = 0; i < kFrameCount; ++i) {
        drain_deferred_releases(i);
    }
    safe_release(staticFanIb_);
    safe_release(defaultAttrVb_);
    safe_release(whiteTex_);
    if (uploadRing_) {
        if (uploadRingMapped_) {
            uploadRing_->Unmap(0, nullptr);
            uploadRingMapped_ = nullptr;
        }
        uploadRing_->Release();
        uploadRing_ = nullptr;
    }
    safe_release(rootSignature_);
    safe_release(sampGpuHeap_);
    safe_release(sampCpuHeap_);
    safe_release(srvGpuHeap_);
    safe_release(srvCpuHeap_);
    safe_release(dsvHeap_);
    safe_release(rtvHeap_);
    safe_release(swapChain_);
    safe_release(cmdList_);
    for (UINT i = 0; i < kFrameCount; ++i) {
        safe_release(cmdAllocators_[i]);
    }
    if (fenceEvent_) {
        CloseHandle(fenceEvent_);
        fenceEvent_ = nullptr;
    }
    safe_release(fence_);
    safe_release(cmdQueue_);
    safe_release(device_);
    safe_release(factory_);
    if (api_) api_->Release();
}

HRESULT STDMETHODCALLTYPE DX12DeviceWrapper::GetDirect3D(void** ppD3D8) {
    if (!ppD3D8 || !api_) return kD3DErrInvalidCall;
    api_->AddRef();
    *ppD3D8 = api_;
    return kD3DOk;
}

DX12SurfaceWrapper::~DX12SurfaceWrapper() {
    if (device_) {
        if (rtvSlot_ != 0xFFFFFFFFu) device_->free_rtv_slot(rtvSlot_);
        if (dsvSlot_ != 0xFFFFFFFFu) device_->free_dsv_slot(dsvSlot_);
    }
    if (ownsResource_ && resource_) {
        if (device_ && kind_ != Kind::SwapChainBackBuffer) {
            device_->defer_release_resource(resource_);
        } else {
            resource_->Release();
        }
        resource_ = nullptr;
    }
}

HRESULT STDMETHODCALLTYPE DX12SurfaceWrapper::GetDevice(void** ppDevice) {
    if (!ppDevice || !device_) return kD3DErrInvalidCall;
    device_->AddRef();
    *ppDevice = device_;
    return kD3DOk;
}

HRESULT STDMETHODCALLTYPE DX12SurfaceWrapper::GetContainer(REFIID riid, void** ppContainer) {
    if (!ppContainer) return kD3DErrInvalidCall;
    *ppContainer = nullptr;
    if (IsEqualGUID(riid, kIID_IDirect3DTexture8) && parentTexture_) {
        parentTexture_->AddRef();
        *ppContainer = parentTexture_;
        return kD3DOk;
    }
    return E_NOINTERFACE;
}

HRESULT STDMETHODCALLTYPE DX12SurfaceWrapper::UnlockRect() {
    if (!lockedReadOnly_) {
        cpuDirty_ = true;
        if (parentTexture_) {
            parentTexture_->mark_dirty();
        }
    }
    return kD3DOk;
}

DX12TextureWrapper::~DX12TextureWrapper() {
    for (auto* m : mips_) {
        if (m) {
            m->set_texture_parent(nullptr, 0u);
            m->Release();
        }
    }
    if (device_ && srvCpuSlot_ != 0xFFFFFFFFu) {
        device_->free_cpu_srv_slot(srvCpuSlot_);
    }
    if (resource_) {
        if (device_) {
            device_->defer_release_resource(resource_);
        } else {
            resource_->Release();
        }
        resource_ = nullptr;
    }
}

HRESULT STDMETHODCALLTYPE DX12TextureWrapper::GetDevice(void** ppDevice) {
    if (!ppDevice || !device_) return kD3DErrInvalidCall;
    device_->AddRef();
    *ppDevice = device_;
    return kD3DOk;
}

DX12VertexBufferWrapper::~DX12VertexBufferWrapper() {
    if (resource_) {
        if (mapped_) {
            resource_->Unmap(0, nullptr);
            mapped_ = nullptr;
        }
        if (device_) {
            device_->defer_release_resource(resource_);
        } else {
            resource_->Release();
        }
        resource_ = nullptr;
    }
}

HRESULT STDMETHODCALLTYPE DX12VertexBufferWrapper::GetDevice(void** ppDevice) {
    if (!ppDevice || !device_) return kD3DErrInvalidCall;
    device_->AddRef();
    *ppDevice = device_;
    return kD3DOk;
}

HRESULT STDMETHODCALLTYPE DX12VertexBufferWrapper::Lock(UINT OffsetToLock, UINT SizeToLock, BYTE** ppbData, DWORD Flags) {
    if (!ppbData || OffsetToLock > length_) return kD3DErrInvalidCall;
    (void)SizeToLock;
    const bool readOnly = (Flags & D3DLOCK_READONLY) != 0u;
    if (!readOnly) ++version_;
    if (dynamic_ || cpuShadowActive_) {
        std::uint8_t* base = cpuShadow_.data();
        if (!base) return kD3DErrInvalidCall;
        *ppbData = base + OffsetToLock;
        return kD3DOk;
    }
    if (!mapped_) return kD3DErrInvalidCall;
    const bool isDiscard = (Flags & D3DLOCK_DISCARD) != 0u;
    const bool inFlight = (device_ != nullptr && lastDrawFrame_ != 0ull &&
                           device_->frame_counter() >= lastDrawFrame_ &&
                           (device_->frame_counter() - lastDrawFrame_) < kFrameCount);
    const bool hazard = !readOnly && (isDiscard || inFlight);
    if (hazard) {
        cpuShadow_.resize(length_);
        if (cpuShadow_.data()) {
            if (!isDiscard) {
                std::memcpy(cpuShadow_.data(), mapped_, length_);
            }
            cpuShadowActive_ = true;
            *ppbData = cpuShadow_.data() + OffsetToLock;
            return kD3DOk;
        }
    }
    *ppbData = mapped_ + OffsetToLock;
    return kD3DOk;
}

DX12IndexBufferWrapper::~DX12IndexBufferWrapper() {
    if (resource_) {
        if (mapped_) {
            resource_->Unmap(0, nullptr);
            mapped_ = nullptr;
        }
        if (device_) {
            device_->defer_release_resource(resource_);
        } else {
            resource_->Release();
        }
        resource_ = nullptr;
    }
}

HRESULT STDMETHODCALLTYPE DX12IndexBufferWrapper::GetDevice(void** ppDevice) {
    if (!ppDevice || !device_) return kD3DErrInvalidCall;
    device_->AddRef();
    *ppDevice = device_;
    return kD3DOk;
}

HRESULT STDMETHODCALLTYPE DX12IndexBufferWrapper::Lock(UINT OffsetToLock, UINT SizeToLock, BYTE** ppbData, DWORD Flags) {
    if (!ppbData || OffsetToLock > length_) return kD3DErrInvalidCall;
    (void)SizeToLock;
    const bool readOnly = (Flags & D3DLOCK_READONLY) != 0u;
    if (!readOnly) ++version_;
    if (dynamic_ || cpuShadowActive_) {
        std::uint8_t* base = cpuShadow_.data();
        if (!base) return kD3DErrInvalidCall;
        *ppbData = base + OffsetToLock;
        return kD3DOk;
    }
    if (!mapped_) return kD3DErrInvalidCall;
    const bool isDiscard = (Flags & D3DLOCK_DISCARD) != 0u;
    const bool inFlight = (device_ != nullptr && lastDrawFrame_ != 0ull &&
                           device_->frame_counter() >= lastDrawFrame_ &&
                           (device_->frame_counter() - lastDrawFrame_) < kFrameCount);
    const bool hazard = !readOnly && (isDiscard || inFlight);
    if (hazard) {
        cpuShadow_.resize(length_);
        if (cpuShadow_.data()) {
            if (!isDiscard) {
                std::memcpy(cpuShadow_.data(), mapped_, length_);
            }
            cpuShadowActive_ = true;
            *ppbData = cpuShadow_.data() + OffsetToLock;
            return kD3DOk;
        }
    }
    *ppbData = mapped_ + OffsetToLock;
    return kD3DOk;
}

HRESULT STDMETHODCALLTYPE DX12SwapChainWrapper::Present(const RECT* pSourceRect, const RECT* pDestRect,
                                                        HWND hDestWindowOverride, const RGNDATA* pDirtyRegion) {
    return device_ ? device_->Present(pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion) : kD3DErrInvalidCall;
}

HRESULT STDMETHODCALLTYPE DX12SwapChainWrapper::GetBackBuffer(UINT BackBuffer, D3DBACKBUFFER_TYPE Type, void** ppBackBuffer) {
    return device_ ? device_->GetBackBuffer(BackBuffer, Type, ppBackBuffer) : kD3DErrInvalidCall;
}

} // namespace

void* WINAPI dxg_create_dx12() {
    IDXGIFactory4* factory = nullptr;
    if (FAILED(CreateDXGIFactory1(IID_PPV_ARGS(&factory))) || !factory) {
        return nullptr;
    }
    return new DX12ApiWrapper(factory);
}

void* WINAPI dxg_create_d3d9() {
    return dxg_create_dx12();
}

void dxg_configure_borderless_fullscreen_window(HWND hwnd, RECT* outMonitorRect) {
    RECT monRect{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    if (hwnd) {
        HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (monitor && GetMonitorInfoA(monitor, &mi)) {
            monRect = mi.rcMonitor;
        }
        LONG style = GetWindowLongA(hwnd, GWL_STYLE);
        style &= ~(WS_CAPTION | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_SYSMENU | WS_BORDER | WS_DLGFRAME);
        style |= (WS_POPUP | WS_VISIBLE);
        SetWindowLongA(hwnd, GWL_STYLE, style);

        LONG exStyle = GetWindowLongA(hwnd, GWL_EXSTYLE);
        exStyle &= ~(WS_EX_DLGMODALFRAME | WS_EX_CLIENTEDGE | WS_EX_STATICEDGE | WS_EX_WINDOWEDGE);
        SetWindowLongA(hwnd, GWL_EXSTYLE, exStyle);

        const int width = monRect.right - monRect.left;
        const int height = monRect.bottom - monRect.top;
        SetWindowPos(hwnd, HWND_TOP, monRect.left, monRect.top, width, height,
                     SWP_FRAMECHANGED | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
    }
    if (outMonitorRect) {
        *outMonitorRect = monRect;
    }
}

} // namespace nr::graphics
