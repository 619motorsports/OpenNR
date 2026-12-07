#include "dxg_vk_backend.h"
#include "d3d8_portable_types.h"
#include "modern_gfx_options.h"
#include "smaa_luts.h"
#include "video_driver_info.h"
#include "vk_loader_minimal.h"
#include "shaders/compiled_shaders.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#ifndef _WIN32
#include <chrono>
#ifndef NO_SDL_VULKAN_TYPEDEFS
#define NO_SDL_VULKAN_TYPEDEFS
#endif
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#endif

namespace nr::graphics {

namespace {

using Word = std::uint32_t;
using shaders::ShaderId;

std::uint64_t monotonic_ms() {
#ifdef _WIN32
    return GetTickCount64();
#else
    using namespace std::chrono;
    return static_cast<std::uint64_t>(
        duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count());
#endif
}

bool is_valid_window(HWND hwnd) {
#ifdef _WIN32
    return hwnd != nullptr && IsWindow(hwnd) != FALSE;
#else
    return hwnd != nullptr;
#endif
}

constexpr std::uint32_t kSpirvMagic = 0x07230203u;
constexpr std::uint32_t kFramesInFlight = 3u;
constexpr std::uint32_t kMaxTexStages = 4u;
constexpr std::uint32_t kMaxStreams = 8u;
constexpr std::uint32_t kDefaultAttrBinding = kMaxStreams;
constexpr VkDeviceSize  kUniformRingBytes = 32u * 1024u * 1024u;
constexpr VkDeviceSize  kDynamicGeoRingBytes = 32u * 1024u * 1024u;
constexpr std::uint32_t kMaxDescSetsPerFrame = 32768u;
constexpr std::uint32_t kDescCacheSize = 4096u;
constexpr std::uint32_t kDescCacheMask = kDescCacheSize - 1u;
// VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC = 8 (Vulkan 1.0+ core spec value).
constexpr VkDescriptorType kVkDescTypeUniformBufferDynamic = static_cast<VkDescriptorType>(8u);

// Lightweight exception-free dynamic array (zero MSVCP140.dll dependency).
template<class T>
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
            auto* next = static_cast<T*>(std::realloc(data_, n * sizeof(T)));
            if (!next) return;
            data_ = next;
            cap_ = n;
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

// D3D8 interface GUIDs queried by rend_dxg's D3DX8 helpers.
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
static_assert(sizeof(D3D8AdapterIdentifier) == 0x42c);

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
#if UINTPTR_MAX == 0xFFFFFFFFu
static_assert(sizeof(D3D8PresentParameters) == 0x34);
#endif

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
static_assert(sizeof(D3D8SurfaceDesc) == 0x20);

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
static_assert(sizeof(D3D8Caps) == 0xd4);

// ---------------------------------------------------------------------------
// Constant buffer layouts matching src/graphics/shaders/common.hlsli (bindings 0..3)
// ---------------------------------------------------------------------------
struct alignas(16) FrameCB {
    float gMatWorld[16];
    float gMatWorldView[16];
    float gMatViewProject[16];
    float gMatWorldViewProject[16];
    float gEyePosition[4];
    float gFogParams[4];
    float gFogColor[4];
    float gViewportParams[4];
};

struct alignas(16) LightMaterialCB {
    float gLightDir[4];
    float gLightAmbient[4];
    float gLightDiffuse[4];
    float gMaterialDiffuse[4];
    float gMaterialEmissive[4];
    std::uint32_t gStageConfig[4];
    float gTextureFactor[4];
};

struct alignas(16) EffectCB {
    float gEnvRotate[16];
    float gEnvParams[4];
    float gBumpEnvMat[4];
    float gBumpLumParams[4];
    float gShadowColor[4];
};

struct alignas(16) DynLightCB {
    float gMatLightmapOrientationT[16];
    float gLightmapPos[4];
    float gDynFadeParams[4];
    float gDynScaleParams[4];
};

struct alignas(16) XeGTAOCB {
    float gProjParams[4];      // x = 1/P00, y = 1/P11, z = P22, w = P32
    float gViewportParams[4];  // x = width, y = height, z = 1/width, w = 1/height
    float gAoParams[4];        // x = worldRadius, y = power, z = falloffRange, w = projScale
    float gQualityParams[4];   // x = sliceCount, y = stepsPerSlice, z = thinOccluderComp, w = frameIndex
    float gDenoiseParams[4];   // x = blurBeta, y = depthSensitivity, z = aoStrength, w = maxFadeDist
};
static_assert(sizeof(XeGTAOCB) == 80u);
static_assert(sizeof(XeGTAOCB) <= sizeof(FrameCB));

struct alignas(16) RtReflectCB {
    float gMatViewProject[16];
    float gEyePosition[4];     // xyz = eye pos, w = probeDist
    float gLightDir[4];        // xyz = normalized sun dir, w = sunSpecIntensity
    float gSkyZenithColor[4];  // rgb = zenith, a = uvScale (0.40)
    float gSkyHorizonColor[4]; // rgb = horizon, a = fallbackEnvWeight
    float gGroundColor[4];     // rgb = ground, a = sceneReflectStrength
    float gPrefilterParams[4]; // xy = 1/W, 1/H, z = sampleSpreadUV, w = roughness
    float gBlurDir[4];         // xy = blur step, z = edgeFadeWidth, w = 0
};
static_assert(sizeof(RtReflectCB) == 176u);
static_assert(sizeof(RtReflectCB) <= sizeof(FrameCB));

struct alignas(16) SmaaCB {
    float gRtMetrics[4];       // (1/W, 1/H, W, H)
    float gSubsampleIndices[4];// T2x frame 0: (1,1,1,0), frame 1: (2,2,2,0)
    float gReprojParams[4];    // x = weightScale (30), y = maxBlend (0.5 or 0), z = clampGamma (1.25), w = 0
    float gCurrToPrevClip[16]; // row-major inv(currUnjitteredViewProj) * prevUnjitteredViewProj
};
static_assert(sizeof(SmaaCB) == 112u);
static_assert(sizeof(SmaaCB) <= sizeof(FrameCB));

constexpr UINT kRtReflectSize = 256u;

// ---------------------------------------------------------------------------
// Math & format helpers
// ---------------------------------------------------------------------------
void mat4_identity(float out[16]) {
    std::memset(out, 0, 16 * sizeof(float));
    out[0] = out[5] = out[10] = out[15] = 1.0f;
}

void mat4_mul(const float a[16], const float b[16], float out[16]) {
    float r[16];
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            r[row * 4 + col] =
                a[row * 4 + 0] * b[0 * 4 + col] +
                a[row * 4 + 1] * b[1 * 4 + col] +
                a[row * 4 + 2] * b[2 * 4 + col] +
                a[row * 4 + 3] * b[3 * 4 + col];
        }
    }
    std::memcpy(out, r, sizeof(r));
}

void mat4_transpose(const float m[16], float out[16]) {
    float r[16];
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            r[i * 4 + j] = m[j * 4 + i];
    std::memcpy(out, r, sizeof(r));
}

bool mat4_invert(const float m[16], float out[16]) {
    double aug[4][8]{};
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            aug[r][c] = static_cast<double>(m[r * 4 + c]);
            aug[r][4 + c] = (r == c) ? 1.0 : 0.0;
        }
    }
    for (int col = 0; col < 4; ++col) {
        int pivot = col;
        double maxAbs = std::fabs(aug[col][col]);
        for (int r = col + 1; r < 4; ++r) {
            const double v = std::fabs(aug[r][col]);
            if (v > maxAbs) {
                maxAbs = v;
                pivot = r;
            }
        }
        if (maxAbs < 1e-12) return false;
        if (pivot != col) {
            for (int c = 0; c < 8; ++c) {
                const double tmp = aug[col][c];
                aug[col][c] = aug[pivot][c];
                aug[pivot][c] = tmp;
            }
        }
        const double invDiag = 1.0 / aug[col][col];
        for (int c = 0; c < 8; ++c) aug[col][c] *= invDiag;
        for (int r = 0; r < 4; ++r) {
            if (r == col) continue;
            const double factor = aug[r][col];
            if (factor != 0.0) {
                for (int c = 0; c < 8; ++c) aug[r][c] -= factor * aug[col][c];
            }
        }
    }
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            out[r * 4 + c] = static_cast<float>(aug[r][4 + c]);
        }
    }
    return true;
}

void apply_clip_jitter(float m[16], float ndcJitterX, float ndcJitterY) {
    // Row-vector clip transform (clip = v * M): clip.x += jx * clip.w, clip.y += jy * clip.w.
    for (int r = 0; r < 4; ++r) {
        const float w = m[r * 4 + 3];
        m[r * 4 + 0] += ndcJitterX * w;
        m[r * 4 + 1] += ndcJitterY * w;
    }
}

void unpack_d3dcolor(D3DCOLOR c, float out[4]) {
    out[0] = static_cast<float>((c >> 16) & 0xFFu) / 255.0f;
    out[1] = static_cast<float>((c >>  8) & 0xFFu) / 255.0f;
    out[2] = static_cast<float>((c >>  0) & 0xFFu) / 255.0f;
    out[3] = static_cast<float>((c >> 24) & 0xFFu) / 255.0f;
}

float dword_to_float(DWORD v) {
    float f = 0.0f;
    std::memcpy(&f, &v, sizeof(f));
    return f;
}

std::uint32_t d3dfmt_block_size(D3DFORMAT fmt) {
    switch (fmt) {
    case D3DFMT_DXT1: return 8u;
    case D3DFMT_DXT2: case D3DFMT_DXT3: case D3DFMT_DXT4: case D3DFMT_DXT5: return 16u;
    default: return 0u;
    }
}

std::uint32_t d3dfmt_bpp(D3DFORMAT fmt) {
    switch (fmt) {
    case D3DFMT_A8: case D3DFMT_L8: case D3DFMT_P8: case D3DFMT_R3G3B2: return 1u;
    case D3DFMT_R5G6B5: case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5:
    case D3DFMT_A4R4G4B4: case D3DFMT_X4R4G4B4: case D3DFMT_A8L8:
    case D3DFMT_V8U8: case D3DFMT_L6V5U5: case D3DFMT_D16: case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D15S1: return 2u;
    case D3DFMT_R8G8B8: return 3u;
    default: return 4u;
    }
}

std::uint32_t surface_row_pitch(D3DFORMAT fmt, UINT width) {
    const std::uint32_t bs = d3dfmt_block_size(fmt);
    if (bs != 0u) {
        return (std::max)(1u, (width + 3u) / 4u) * bs;
    }
    return width * d3dfmt_bpp(fmt);
}

std::uint32_t surface_byte_size(D3DFORMAT fmt, UINT width, UINT height) {
    const std::uint32_t bs = d3dfmt_block_size(fmt);
    if (bs != 0u) {
        return (std::max)(1u, (width + 3u) / 4u) * (std::max)(1u, (height + 3u) / 4u) * bs;
    }
    return width * height * d3dfmt_bpp(fmt);
}

bool d3dfmt_needs_rgba8_expand(D3DFORMAT fmt) {
    switch (fmt) {
    case D3DFMT_R8G8B8:
    case D3DFMT_R5G6B5:
    case D3DFMT_X1R5G5B5:
    case D3DFMT_A1R5G5B5:
    case D3DFMT_A4R4G4B4:
    case D3DFMT_X4R4G4B4:
    case D3DFMT_A8:
    case D3DFMT_L8:
    case D3DFMT_A8L8:
    case D3DFMT_V8U8:
    case D3DFMT_L6V5U5:
    case D3DFMT_X8L8V8U8:
        return true;
    default:
        return false;
    }
}

VkFormat map_d3d_to_vk_format(D3DFORMAT fmt, VkFormat preferredDepthStencil) {
    switch (fmt) {
    case D3DFMT_A8R8G8B8:
    case D3DFMT_X8R8G8B8: return VK_FORMAT_B8G8R8A8_UNORM;
    case D3DFMT_A8B8G8R8:
    case D3DFMT_X8B8G8R8: return VK_FORMAT_R8G8B8A8_UNORM;
    case D3DFMT_DXT1:     return VK_FORMAT_BC1_RGBA_UNORM_BLOCK;
    case D3DFMT_DXT2:
    case D3DFMT_DXT3:     return VK_FORMAT_BC2_UNORM_BLOCK;
    case D3DFMT_DXT4:
    case D3DFMT_DXT5:     return VK_FORMAT_BC3_UNORM_BLOCK;
    case D3DFMT_D24S8:
    case D3DFMT_D24X8:
    case D3DFMT_D24X4S4:
    case D3DFMT_D15S1:
    case D3DFMT_D32:      return preferredDepthStencil;
    case D3DFMT_D16:
    case D3DFMT_D16_LOCKABLE: return VK_FORMAT_D16_UNORM;
    default:
        if (d3dfmt_needs_rgba8_expand(fmt)) return VK_FORMAT_R8G8B8A8_UNORM;
        return VK_FORMAT_B8G8R8A8_UNORM;
    }
}

bool is_depth_format(D3DFORMAT fmt) {
    switch (fmt) {
    case D3DFMT_D16: case D3DFMT_D16_LOCKABLE: case D3DFMT_D15S1:
    case D3DFMT_D24S8: case D3DFMT_D24X8: case D3DFMT_D24X4S4:
    case D3DFMT_D32: return true;
    default: return false;
    }
}

bool d3dfmt_force_alpha_one(D3DFORMAT fmt) {
    return fmt == D3DFMT_X8R8G8B8 || fmt == D3DFMT_X8B8G8R8;
}

bool vk_format_has_stencil(VkFormat fmt) {
    return fmt == VK_FORMAT_D24_UNORM_S8_UINT || fmt == VK_FORMAT_D32_SFLOAT_S8_UINT;
}

void expand_to_rgba8(D3DFORMAT fmt, UINT w, UINT h, const std::uint8_t* src, std::uint8_t* dst) {
    const std::size_t count = static_cast<std::size_t>(w) * h;
    for (std::size_t i = 0; i < count; ++i) {
        std::uint8_t r = 255, g = 255, b = 255, a = 255;
        switch (fmt) {
        case D3DFMT_R8G8B8:
            b = src[i * 3 + 0]; g = src[i * 3 + 1]; r = src[i * 3 + 2]; a = 255;
            break;
        case D3DFMT_R5G6B5: {
            const std::uint16_t p = static_cast<std::uint16_t>(src[i * 2] | (src[i * 2 + 1] << 8));
            r = static_cast<std::uint8_t>(((p >> 11) & 31) * 255 / 31);
            g = static_cast<std::uint8_t>(((p >>  5) & 63) * 255 / 63);
            b = static_cast<std::uint8_t>(( p        & 31) * 255 / 31);
            break;
        }
        case D3DFMT_X1R5G5B5:
        case D3DFMT_A1R5G5B5: {
            const std::uint16_t p = static_cast<std::uint16_t>(src[i * 2] | (src[i * 2 + 1] << 8));
            r = static_cast<std::uint8_t>(((p >> 10) & 31) * 255 / 31);
            g = static_cast<std::uint8_t>(((p >>  5) & 31) * 255 / 31);
            b = static_cast<std::uint8_t>(( p        & 31) * 255 / 31);
            a = (fmt == D3DFMT_A1R5G5B5) ? ((p & 0x8000u) ? 255u : 0u) : 255u;
            break;
        }
        case D3DFMT_A4R4G4B4:
        case D3DFMT_X4R4G4B4: {
            const std::uint16_t p = static_cast<std::uint16_t>(src[i * 2] | (src[i * 2 + 1] << 8));
            r = static_cast<std::uint8_t>(((p >> 8) & 15) * 17);
            g = static_cast<std::uint8_t>(((p >> 4) & 15) * 17);
            b = static_cast<std::uint8_t>(( p       & 15) * 17);
            a = (fmt == D3DFMT_A4R4G4B4) ? static_cast<std::uint8_t>(((p >> 12) & 15) * 17) : 255u;
            break;
        }
        case D3DFMT_A8:
            r = g = b = 255; a = src[i];
            break;
        case D3DFMT_L8:
            r = g = b = src[i]; a = 255;
            break;
        case D3DFMT_A8L8:
            r = g = b = src[i * 2 + 0]; a = src[i * 2 + 1];
            break;
        case D3DFMT_V8U8: {
            // Signed du/dv in [-128..127] -> biased [0..255] in R/G; B=255 (lum=1)
            const std::int8_t du = static_cast<std::int8_t>(src[i * 2 + 0]);
            const std::int8_t dv = static_cast<std::int8_t>(src[i * 2 + 1]);
            r = static_cast<std::uint8_t>(static_cast<int>(du) + 128);
            g = static_cast<std::uint8_t>(static_cast<int>(dv) + 128);
            b = 255; a = 255;
            break;
        }
        case D3DFMT_L6V5U5: {
            const std::uint16_t p = static_cast<std::uint16_t>(src[i * 2] | (src[i * 2 + 1] << 8));
            int du = static_cast<int>(p & 31); if (du >= 16) du -= 32;
            int dv = static_cast<int>((p >> 5) & 31); if (dv >= 16) dv -= 32;
            const int lum = static_cast<int>((p >> 10) & 63);
            r = static_cast<std::uint8_t>(128 + du * 8);
            g = static_cast<std::uint8_t>(128 + dv * 8);
            b = static_cast<std::uint8_t>(lum * 255 / 63);
            a = 255;
            break;
        }
        case D3DFMT_X8L8V8U8: {
            const std::int8_t du = static_cast<std::int8_t>(src[i * 4 + 0]);
            const std::int8_t dv = static_cast<std::int8_t>(src[i * 4 + 1]);
            r = static_cast<std::uint8_t>(static_cast<int>(du) + 128);
            g = static_cast<std::uint8_t>(static_cast<int>(dv) + 128);
            b = src[i * 4 + 2];
            a = 255;
            break;
        }
        default:
            break;
        }
        dst[i * 4 + 0] = r;
        dst[i * 4 + 1] = g;
        dst[i * 4 + 2] = b;
        dst[i * 4 + 3] = a;
    }
}

VkCompareOp map_compare_op(DWORD d3dCmp) {
    switch (d3dCmp) {
    case D3DCMP_NEVER:        return VK_COMPARE_OP_NEVER;
    case D3DCMP_LESS:         return VK_COMPARE_OP_LESS;
    case D3DCMP_EQUAL:        return VK_COMPARE_OP_EQUAL;
    case D3DCMP_LESSEQUAL:    return VK_COMPARE_OP_LESS_OR_EQUAL;
    case D3DCMP_GREATER:      return VK_COMPARE_OP_GREATER;
    case D3DCMP_NOTEQUAL:     return VK_COMPARE_OP_NOT_EQUAL;
    case D3DCMP_GREATEREQUAL: return VK_COMPARE_OP_GREATER_OR_EQUAL;
    default:                  return VK_COMPARE_OP_ALWAYS;
    }
}

VkStencilOp map_stencil_op(DWORD d3dOp) {
    switch (d3dOp) {
    case D3DSTENCILOP_KEEP:    return VK_STENCIL_OP_KEEP;
    case D3DSTENCILOP_ZERO:    return VK_STENCIL_OP_ZERO;
    case D3DSTENCILOP_REPLACE: return VK_STENCIL_OP_REPLACE;
    case D3DSTENCILOP_INCRSAT: return VK_STENCIL_OP_INCREMENT_AND_CLAMP;
    case D3DSTENCILOP_DECRSAT: return VK_STENCIL_OP_DECREMENT_AND_CLAMP;
    case D3DSTENCILOP_INVERT:  return VK_STENCIL_OP_INVERT;
    case D3DSTENCILOP_INCR:    return VK_STENCIL_OP_INCREMENT_AND_WRAP;
    case D3DSTENCILOP_DECR:    return VK_STENCIL_OP_DECREMENT_AND_WRAP;
    default:                   return VK_STENCIL_OP_KEEP;
    }
}

VkBlendFactor map_blend_factor(DWORD d3dBlend) {
    switch (d3dBlend) {
    case D3DBLEND_ZERO:            return VK_BLEND_FACTOR_ZERO;
    case D3DBLEND_ONE:             return VK_BLEND_FACTOR_ONE;
    case D3DBLEND_SRCCOLOR:        return VK_BLEND_FACTOR_SRC_COLOR;
    case D3DBLEND_INVSRCCOLOR:     return VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
    case D3DBLEND_SRCALPHA:        return VK_BLEND_FACTOR_SRC_ALPHA;
    case D3DBLEND_INVSRCALPHA:     return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    case D3DBLEND_DESTALPHA:       return VK_BLEND_FACTOR_DST_ALPHA;
    case D3DBLEND_INVDESTALPHA:    return VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA;
    case D3DBLEND_DESTCOLOR:       return VK_BLEND_FACTOR_DST_COLOR;
    case D3DBLEND_INVDESTCOLOR:    return VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR;
    case D3DBLEND_SRCALPHASAT:     return VK_BLEND_FACTOR_SRC_ALPHA_SATURATE;
    case D3DBLEND_BLENDFACTOR:     return VK_BLEND_FACTOR_CONSTANT_COLOR;
    case D3DBLEND_INVBLENDFACTOR:  return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR;
    default:                       return VK_BLEND_FACTOR_ONE;
    }
}

VkBlendOp map_blend_op(DWORD d3dOp) {
    switch (d3dOp) {
    case D3DBLENDOP_SUBTRACT:    return VK_BLEND_OP_SUBTRACT;
    case D3DBLENDOP_REVSUBTRACT: return VK_BLEND_OP_REVERSE_SUBTRACT;
    case D3DBLENDOP_MIN:         return VK_BLEND_OP_MIN;
    case D3DBLENDOP_MAX:         return VK_BLEND_OP_MAX;
    default:                     return VK_BLEND_OP_ADD;
    }
}

VkSamplerAddressMode map_address_mode(DWORD d3dAddr) {
    switch (d3dAddr) {
    case D3DTADDRESS_MIRROR:     return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
    case D3DTADDRESS_CLAMP:      return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    case D3DTADDRESS_BORDER:     return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER;
    case D3DTADDRESS_MIRRORONCE: return VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE;
    default:                     return VK_SAMPLER_ADDRESS_MODE_REPEAT;
    }
}

VkPrimitiveTopology map_topology(D3DPRIMITIVETYPE pt) {
    switch (pt) {
    case D3DPT_POINTLIST:     return VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    case D3DPT_LINELIST:      return VK_PRIMITIVE_TOPOLOGY_LINE_LIST;
    case D3DPT_LINESTRIP:     return VK_PRIMITIVE_TOPOLOGY_LINE_STRIP;
    case D3DPT_TRIANGLESTRIP: return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
    case D3DPT_TRIANGLEFAN:   return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN;
    default:                  return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    }
}

std::uint32_t prim_to_vertex_count(D3DPRIMITIVETYPE pt, UINT primCount) {
    switch (pt) {
    case D3DPT_POINTLIST:     return primCount;
    case D3DPT_LINELIST:      return primCount * 2u;
    case D3DPT_LINESTRIP:     return primCount + 1u;
    case D3DPT_TRIANGLELIST:  return primCount * 3u;
    case D3DPT_TRIANGLESTRIP:
    case D3DPT_TRIANGLEFAN:   return primCount + 2u;
    default:                  return primCount * 3u;
    }
}

std::uint32_t map_ffp_op(DWORD d3dOp) {
    switch (d3dOp) {
    case D3DTOP_DISABLE:           return 0u;
    case D3DTOP_SELECTARG1:        return 1u;
    case D3DTOP_SELECTARG2:        return 2u;
    case D3DTOP_MODULATE:          return 3u;
    case D3DTOP_MODULATE2X:        return 4u;
    case D3DTOP_ADD:               return 5u;
    case D3DTOP_BLENDDIFFUSEALPHA: return 6u;
    case D3DTOP_BLENDTEXTUREALPHA: return 7u;
    default:                       return 3u;
    }
}

std::uint64_t fnv1a_hash(const void* data, std::size_t bytes) {
    const auto* p = static_cast<const std::uint8_t*>(data);
    std::uint64_t h = 14695981039346656037ULL;
    for (std::size_t i = 0; i < bytes; ++i) {
        h ^= p[i];
        h *= 1099511628211ULL;
    }
    return h;
}

void fill_vulkan_d3d8_caps(const VkPhysicalDeviceProperties& props,
                           const VkPhysicalDeviceFeatures& feats,
                           UINT adapterOrdinal,
                           D3D8Caps& dst) {
    std::memset(&dst, 0, sizeof(dst));
    dst.DeviceType = D3DDEVTYPE_HAL;
    dst.AdapterOrdinal = adapterOrdinal;
    dst.Caps = D3DCAPS_READ_SCANLINE;
    dst.Caps2 = D3DCAPS2_FULLSCREENGAMMA | D3DCAPS2_DYNAMICTEXTURES;
    dst.Caps3 = 0;
    dst.PresentationIntervals = D3DPRESENT_INTERVAL_ONE | D3DPRESENT_INTERVAL_IMMEDIATE;
    dst.CursorCaps = D3DCURSORCAPS_COLOR;
    dst.DevCaps = D3DDEVCAPS_EXECUTESYSTEMMEMORY | D3DDEVCAPS_EXECUTEVIDEOMEMORY |
                  D3DDEVCAPS_TLVERTEXSYSTEMMEMORY | D3DDEVCAPS_TLVERTEXVIDEOMEMORY |
                  D3DDEVCAPS_TEXTUREVIDEOMEMORY | D3DDEVCAPS_DRAWPRIMTLVERTEX |
                  D3DDEVCAPS_CANRENDERAFTERFLIP | D3DDEVCAPS_HWTRANSFORMANDLIGHT |
                  D3DDEVCAPS_HWRASTERIZATION | D3DDEVCAPS_PUREDEVICE;
    dst.PrimitiveMiscCaps = D3DPMISCCAPS_MASKZ | D3DPMISCCAPS_CULLNONE |
                            D3DPMISCCAPS_CULLCW | D3DPMISCCAPS_CULLCCW |
                            D3DPMISCCAPS_COLORWRITEENABLE | D3DPMISCCAPS_BLENDOP;
    dst.RasterCaps = D3DPRASTERCAPS_DITHER | D3DPRASTERCAPS_ZTEST | D3DPRASTERCAPS_FOGVERTEX |
                     D3DPRASTERCAPS_FOGTABLE | D3DPRASTERCAPS_MIPMAPLODBIAS |
                     D3DPRASTERCAPS_FOGRANGE | D3DPRASTERCAPS_ANISOTROPY |
                     D3DPRASTERCAPS_WFOG | D3DPRASTERCAPS_ZFOG | D3DPRASTERCAPS_DEPTHBIAS;
    dst.ZCmpCaps = 0xFFu;
    dst.SrcBlendCaps = 0x1FFFu;
    dst.DestBlendCaps = 0x1FFFu;
    dst.AlphaCmpCaps = 0xFFu;
    dst.ShadeCaps = D3DPSHADECAPS_COLORGOURAUDRGB | D3DPSHADECAPS_SPECULARGOURAUDRGB |
                    D3DPSHADECAPS_ALPHAGOURAUDBLEND | D3DPSHADECAPS_FOGGOURAUD;
    dst.TextureCaps = D3DPTEXTURECAPS_PERSPECTIVE | D3DPTEXTURECAPS_ALPHA |
                      D3DPTEXTURECAPS_MIPMAP | D3DPTEXTURECAPS_CUBEMAP;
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
    const DWORD maxDim = props.limits.maxImageDimension2D > 0 ? props.limits.maxImageDimension2D : 4096u;
    dst.MaxTextureWidth = (std::min)(maxDim, static_cast<DWORD>(16384u));
    dst.MaxTextureHeight = (std::min)(maxDim, static_cast<DWORD>(16384u));
    dst.MaxVolumeExtent = 2048u;
    dst.MaxTextureRepeat = 8192u;
    dst.MaxTextureAspectRatio = dst.MaxTextureWidth;
    const DWORD maxAniso = feats.samplerAnisotropy
                               ? static_cast<DWORD>((std::min)(props.limits.maxSamplerAnisotropy, 16.0f))
                               : 1u;
    dst.MaxAnisotropy = (std::max)(static_cast<DWORD>(1u), maxAniso);
    dst.MaxVertexW = 1e10f;
    dst.GuardBandLeft = -8192.0f;
    dst.GuardBandTop = -8192.0f;
    dst.GuardBandRight = 8192.0f;
    dst.GuardBandBottom = 8192.0f;
    dst.StencilCaps = D3DSTENCILCAPS_KEEP | D3DSTENCILCAPS_ZERO | D3DSTENCILCAPS_REPLACE |
                      D3DSTENCILCAPS_INCRSAT | D3DSTENCILCAPS_DECRSAT | D3DSTENCILCAPS_INVERT |
                      D3DSTENCILCAPS_INCR | D3DSTENCILCAPS_DECR;
    dst.FVFCaps = 8u | D3DFVFCAPS_DONOTSTRIPELEMENTS;
    dst.TextureOpCaps = D3DTEXOPCAPS_DISABLE | D3DTEXOPCAPS_SELECTARG1 | D3DTEXOPCAPS_SELECTARG2 |
                        D3DTEXOPCAPS_MODULATE | D3DTEXOPCAPS_MODULATE2X | D3DTEXOPCAPS_MODULATE4X |
                        D3DTEXOPCAPS_ADD | D3DTEXOPCAPS_ADDSIGNED | D3DTEXOPCAPS_SUBTRACT |
                        D3DTEXOPCAPS_BLENDDIFFUSEALPHA | D3DTEXOPCAPS_BLENDTEXTUREALPHA |
                        D3DTEXOPCAPS_BLENDFACTORALPHA | D3DTEXOPCAPS_BLENDCURRENTALPHA |
                        D3DTEXOPCAPS_BUMPENVMAP | D3DTEXOPCAPS_BUMPENVMAPLUMINANCE |
                        D3DTEXOPCAPS_MODULATEALPHA_ADDCOLOR | D3DTEXOPCAPS_LERP;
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
    dst.MaxStreams = kMaxStreams;
    dst.MaxStreamStride = 256u;
    dst.VertexShaderVersion = 0xFFFE0101u; // vs.1.1
    dst.MaxVertexShaderConst = 96u;
    dst.PixelShaderVersion = 0xFFFF0104u;  // ps.1.4
    dst.MaxPixelShaderValue = 8.0f;
}

class VkApiWrapper;
class VkDeviceWrapper;
class VkSwapChainWrapper;
class VkTextureWrapper;
class VkSurfaceWrapper;
class VkVertexBufferWrapper;
class VkIndexBufferWrapper;

// Shared refcounted liveness token so child COM wrappers never dereference a
// destroyed VkDeviceWrapper or call vkDestroy* on an already-destroyed VkDevice.
struct VkDeviceLifetime {
    bool alive = true;
    ULONG refs = 1;
    void add_ref() { ++refs; }
    void release() {
        if (--refs == 0) delete this;
    }
};

struct DeferredVkResource {
    VkFramebuffer  framebuffer = VK_NULL_U64;
    VkImageView    imageView = VK_NULL_U64;
    VkImage        image = VK_NULL_U64;
    VkBuffer       buffer = VK_NULL_U64;
    VkDeviceMemory memory = VK_NULL_U64;
    bool           mapped = false;
};

// ---------------------------------------------------------------------------
// Vertex declaration parsing for custom D3D8 shaders
// ---------------------------------------------------------------------------
struct VkDeclElement {
    std::uint16_t stream;
    std::uint16_t offset;
    std::uint8_t  reg;
    std::uint8_t  dataType;
    VkFormat      format;
};

struct VkCustomVertexShader {
    bool active = false;
    bool isFx1Candidate = false;
    ShaderId mappedVs = ShaderId::FfpWorldVS;
    ShaderId mappedPsHint = ShaderId::FfpWorldPS;
    std::uint32_t elementCount = 0;
    VkDeclElement elements[16]{};
};

struct VkCustomPixelShader {
    bool active = false;
    ShaderId mappedPs = ShaderId::FfpWorldPS;
};

// Fingerprint D3D8 vertex shader declaration + bytecode to map onto our
// compiled SM 6.0 SPIR-V shaders (CarMega, FX0..FX3, ShadowVolume, FfpWorld).
void parse_d3d8_vs_decl(const DWORD* pDecl, const DWORD* pFunction, VkCustomVertexShader& out) {
    out = {};
    out.active = true;
    out.mappedVs = ShaderId::FfpWorldVS;
    out.mappedPsHint = ShaderId::FfpWorldPS;
    if (!pDecl) return;

    std::uint16_t stream = 0;
    std::uint16_t offset = 0;
    std::uint32_t regMask = 0;
    bool v6IsFloat1 = false;
    const DWORD* cur = pDecl;
    while (*cur != 0xFFFFFFFFu) {
        const DWORD token = *cur++;
        const DWORD tokenType = (token >> 29) & 0x7u;
        if (tokenType == 1u) {
            stream = static_cast<std::uint16_t>(token & 0xFu);
            offset = 0;
        } else if (tokenType == 2u) {
            if (token & 0x10000000u) {
                const std::uint16_t skipCount = static_cast<std::uint16_t>((token >> 16) & 0xFu);
                offset = static_cast<std::uint16_t>(offset + skipCount * 4u);
            } else {
                const std::uint8_t reg = static_cast<std::uint8_t>(token & 0x1Fu);
                const DWORD dataType = (token >> 16) & 0xFu;
                VkFormat fmt = VK_FORMAT_R32G32B32_SFLOAT;
                std::uint16_t sz = 12;
                switch (dataType) {
                case 0: fmt = VK_FORMAT_R32_SFLOAT;          sz = 4;  break;
                case 1: fmt = VK_FORMAT_R32G32_SFLOAT;       sz = 8;  break;
                case 2: fmt = VK_FORMAT_R32G32B32_SFLOAT;    sz = 12; break;
                case 3: fmt = VK_FORMAT_R32G32B32A32_SFLOAT; sz = 16; break;
                case 4: fmt = VK_FORMAT_B8G8R8A8_UNORM;      sz = 4;  break;
                case 5: fmt = VK_FORMAT_R8G8B8A8_UINT;       sz = 4;  break;
                case 6: fmt = VK_FORMAT_R16G16_SINT;         sz = 4;  break;
                case 7: fmt = VK_FORMAT_R16G16B16A16_SINT;   sz = 8;  break;
                default: break;
                }
                if (out.elementCount < 16u) {
                    out.elements[out.elementCount++] = {stream, offset, reg, static_cast<std::uint8_t>(dataType), fmt};
                }
                if (reg < 32u) {
                    regMask |= (1u << reg);
                    if (reg == 6u && dataType == 0u) v6IsFloat1 = true;
                }
                offset = static_cast<std::uint16_t>(offset + sz);
            }
        } else if (tokenType == 4u) {
            const DWORD count = (token >> 25) & 0xFu;
            cur += count * 4u;
        } else if (tokenType != 0u) {
            break;
        }
    }

    // Inspect vs.1.0/1.1 bytecode instructions & outputs to distinguish all 9 shader families.
    std::uint32_t instrCount = 0;
    bool writesTexcoord = false;
    bool readsConst64 = false;
    if (pFunction) {
        const DWORD* f = pFunction + 1;
        while (*f != 0x0000FFFFu && instrCount < 2048u) {
            const DWORD op = *f++;
            const DWORD opcode = op & 0xFFFFu;
            if (opcode == D3DSIO_COMMENT) {
                const DWORD words = (op >> 16) & 0x7FFFu;
                f += words;
                continue;
            }
            ++instrCount;
            bool firstParam = true;
            while ((*f & 0x80000000u) != 0u && *f != 0x0000FFFFu) {
                const DWORD param = *f++;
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

    const bool hasV3 = (regMask & (1u << 3)) != 0;
    const bool hasV4 = (regMask & (1u << 4)) != 0;
    const bool hasV6 = (regMask & (1u << 6)) != 0;
    const bool hasV7 = (regMask & (1u << 7)) != 0;
    const bool hasV8 = (regMask & (1u << 8)) != 0;
    const bool hasV9 = (regMask & (1u << 9)) != 0;
    const bool hasV10 = (regMask & (1u << 10)) != 0;
    const bool hasV12 = (regMask & (1u << 12)) != 0;

    if (hasV8 && hasV9 && hasV10 && hasV3) {
        out.mappedVs = ShaderId::CarMegaVS;
        out.mappedPsHint = ShaderId::CarMegaPS;
    } else if (hasV4 && hasV12) {
        out.mappedVs = ShaderId::Fx3WithShinyVS;
        out.mappedPsHint = ShaderId::Fx3ShinyPS;
    } else if (hasV4 && hasV10) {
        out.mappedVs = ShaderId::Fx3NoShinyVS;
        out.mappedPsHint = ShaderId::Fx3ShinyPS;
    } else if (hasV6 && hasV7 && hasV9) {
        out.isFx1Candidate = true;
        if (v6IsFloat1) {
            out.mappedVs = ShaderId::Fx1BumpEnvLumVS;
            out.mappedPsHint = ShaderId::Fx1BumpEnvLumPS;
        } else {
            out.mappedVs = ShaderId::Fx0EnvMapShinyVS;
            out.mappedPsHint = ShaderId::Fx0EnvMapShinyPS;
        }
    } else if (!writesTexcoord && instrCount > 0u && instrCount <= 16u) {
        out.mappedVs = ShaderId::ShadowVolumeVS;
        out.mappedPsHint = ShaderId::ShadowVolumePS;
    } else if (readsConst64) {
        out.mappedVs = ShaderId::Fx0EnvMapOnlyVS;
        out.mappedPsHint = ShaderId::Fx0EnvMapOnlyPS;
    } else if (writesTexcoord) {
        out.mappedVs = ShaderId::Fx2DynLightVS;
        out.mappedPsHint = ShaderId::Fx2DynLightPS;
    } else {
        out.mappedVs = ShaderId::FfpWorldVS;
        out.mappedPsHint = ShaderId::FfpWorldPS;
    }
}

// ---------------------------------------------------------------------------
// IDirect3DSurface8 -> Vulkan VkImage / CPU staging surface
// ---------------------------------------------------------------------------
class VkSurfaceWrapper {
public:
    VkSurfaceWrapper(VkDeviceWrapper* dev, UINT w, UINT h, D3DFORMAT fmt,
                     DWORD usage, D3DPOOL pool, VkTextureWrapper* parentTex = nullptr,
                     UINT mipLevel = 0, bool isBackBuffer = false);

    ~VkSurfaceWrapper();

    bool allocate_cpu_shadow() {
        if (cpuData_) return true;
        const std::uint32_t sz = desc_.Size > 0 ? desc_.Size : 4u;
        cpuData_ = static_cast<std::uint8_t*>(std::calloc(1, sz));
        return cpuData_ != nullptr;
    }

    const D3D8SurfaceDesc& desc() const { return desc_; }
    std::uint8_t* cpu_data() const { return cpuData_; }
    bool is_dirty() const { return dirty_; }
    void mark_dirty();
    void clear_dirty() { dirty_ = false; }
    bool is_back_buffer() const { return isBackBuffer_; }
    VkTextureWrapper* parent_texture() const { return parentTex_; }
    UINT mip_level() const { return mipLevel_; }

    VkImage image() const { return image_; }
    VkImageView view() const { return view_; }
    VkFormat vk_format() const { return vkFormat_; }
    VkImageLayout layout() const { return layout_; }
    VkImageLayout& layout_ref() { return layout_; }
    void set_layout(VkImageLayout l) { layout_ = l; }
    void set_gpu_handles(VkImage img, VkDeviceMemory mem, VkImageView vw, VkFormat fmt, VkImageLayout lay) {
        image_ = img;
        memory_ = mem;
        view_ = vw;
        vkFormat_ = fmt;
        layout_ = lay;
    }

    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj);
    virtual ULONG STDMETHODCALLTYPE AddRef() { return ++refs_; }
    virtual ULONG STDMETHODCALLTYPE Release() {
        const ULONG r = --refs_;
        if (r == 0) delete this;
        return r;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDevice(void** ppDevice);
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, const void*, DWORD, DWORD) { return D3D_OK; }
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, void*, DWORD*) { return D3DERR_NOTFOUND; }
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) { return D3D_OK; }
    virtual HRESULT STDMETHODCALLTYPE GetContainer(REFIID riid, void** ppContainer);
    virtual HRESULT STDMETHODCALLTYPE GetDesc(D3D8SurfaceDesc* pDesc) {
        if (!pDesc) return D3DERR_INVALIDCALL;
        *pDesc = desc_;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE LockRect(D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags);
    virtual HRESULT STDMETHODCALLTYPE UnlockRect();

private:
    VkDeviceWrapper* device_;
    VkDeviceLifetime* lifetime_ = nullptr;
    VkTextureWrapper* parentTex_;
    UINT mipLevel_;
    bool isBackBuffer_;
    D3D8SurfaceDesc desc_{};
    std::uint8_t* cpuData_ = nullptr;
    bool dirty_ = false;
    VkImage image_ = VK_NULL_U64;
    VkDeviceMemory memory_ = VK_NULL_U64;
    VkImageView view_ = VK_NULL_U64;
    VkFormat vkFormat_ = VK_FORMAT_UNDEFINED;
    VkImageLayout layout_ = VK_IMAGE_LAYOUT_UNDEFINED;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3DTexture8 -> Vulkan VkImage + VkImageView + mip surfaces
// ---------------------------------------------------------------------------
class VkTextureWrapper {
public:
    VkTextureWrapper(VkDeviceWrapper* dev, UINT w, UINT h, UINT levels,
                     DWORD usage, D3DFORMAT fmt, D3DPOOL pool);
    ~VkTextureWrapper();

    bool init_gpu();
    void upload_dirty_mips();
    bool has_dirty_mips() const { return hasDirtyMips_; }
    void mark_has_dirty_mips() { hasDirtyMips_ = true; }

    VkImage image() const { return image_; }
    VkImageView view() const { return view_; }
    VkFormat vk_format() const { return vkFormat_; }
    D3DFORMAT d3d_format() const { return format_; }
    UINT width() const { return width_; }
    UINT height() const { return height_; }
    UINT level_count() const { return levelCount_; }
    VkSurfaceWrapper* surface(UINT level) const {
        return (level < surfaces_.size()) ? surfaces_[level] : nullptr;
    }
    VkImageLayout layout() const { return layout_; }
    VkImageLayout& layout_ref() { return layout_; }
    void set_layout(VkImageLayout l) { layout_ = l; }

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
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, const void*, DWORD, DWORD) { return D3D_OK; }
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, void*, DWORD*) { return D3DERR_NOTFOUND; }
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) { return D3D_OK; }
    virtual DWORD STDMETHODCALLTYPE SetPriority(DWORD p) { const DWORD old = priority_; priority_ = p; return old; }
    virtual DWORD STDMETHODCALLTYPE GetPriority() { return priority_; }
    virtual void STDMETHODCALLTYPE PreLoad() {}
    virtual D3DRESOURCETYPE STDMETHODCALLTYPE GetType() { return D3DRTYPE_TEXTURE; }
    virtual DWORD STDMETHODCALLTYPE SetLOD(DWORD l) { const DWORD old = lod_; lod_ = l; return old; }
    virtual DWORD STDMETHODCALLTYPE GetLOD() { return lod_; }
    virtual DWORD STDMETHODCALLTYPE GetLevelCount() { return levelCount_; }
    virtual HRESULT STDMETHODCALLTYPE GetLevelDesc(UINT Level, D3D8SurfaceDesc* pDesc) {
        if (!pDesc || Level >= surfaces_.size()) return D3DERR_INVALIDCALL;
        return surfaces_[Level]->GetDesc(pDesc);
    }
    virtual HRESULT STDMETHODCALLTYPE GetSurfaceLevel(UINT Level, void** ppSurfaceLevel) {
        if (!ppSurfaceLevel || Level >= surfaces_.size()) return D3DERR_INVALIDCALL;
        surfaces_[Level]->AddRef();
        *ppSurfaceLevel = surfaces_[Level];
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE LockRect(UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) {
        if (Level >= surfaces_.size()) return D3DERR_INVALIDCALL;
        return surfaces_[Level]->LockRect(pLockedRect, pRect, Flags);
    }
    virtual HRESULT STDMETHODCALLTYPE UnlockRect(UINT Level) {
        if (Level >= surfaces_.size()) return D3DERR_INVALIDCALL;
        return surfaces_[Level]->UnlockRect();
    }
    virtual HRESULT STDMETHODCALLTYPE AddDirtyRect(const RECT*) {
        if (!surfaces_.empty()) surfaces_[0]->mark_dirty();
        return D3D_OK;
    }

private:
    VkDeviceWrapper* device_;
    VkDeviceLifetime* lifetime_ = nullptr;
    UINT width_;
    UINT height_;
    UINT levelCount_;
    DWORD usage_;
    D3DFORMAT format_;
    D3DPOOL pool_;
    VkFormat vkFormat_ = VK_FORMAT_B8G8R8A8_UNORM;
    VkImage image_ = VK_NULL_U64;
    VkDeviceMemory memory_ = VK_NULL_U64;
    VkImageView view_ = VK_NULL_U64;
    VkImageLayout layout_ = VK_IMAGE_LAYOUT_UNDEFINED;
    PodVec<VkSurfaceWrapper*> surfaces_;
    bool hasDirtyMips_ = false;
    DWORD priority_ = 0;
    DWORD lod_ = 0;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3DVertexBuffer8 -> host-visible coherent VkBuffer
// ---------------------------------------------------------------------------
class VkVertexBufferWrapper {
public:
    VkVertexBufferWrapper(VkDeviceWrapper* dev, UINT length, DWORD usage, DWORD fvf, D3DPOOL pool);
    ~VkVertexBufferWrapper();

    bool init_gpu();
    VkBuffer buffer() const { return buffer_; }
    UINT size() const { return desc_.Size; }
    DWORD fvf() const { return desc_.FVF; }
    const std::uint8_t* cpu_bytes() const {
        return cpuShadow_ ? cpuShadow_ : static_cast<const std::uint8_t*>(mapped_);
    }
    bool needs_dyn_snapshot() const { return isDynamic_ || cpuShadowActive_; }
    void mark_drawn(std::uint64_t frame) { lastDrawFrame_ = frame; }
    bool try_reuse_snapshot(std::uint64_t geoEpoch, VkDeviceSize byteOff, VkDeviceSize bytes, VkDeviceSize& outDynOff) const {
        if (snapEpoch_ == geoEpoch && snapVersion_ == version_ && snapBytes_ > 0u &&
            byteOff >= snapByteOff_ && (byteOff + bytes) <= (snapByteOff_ + snapBytes_)) {
            outDynOff = snapDynOff_ + (byteOff - snapByteOff_);
            return true;
        }
        return false;
    }
    void record_snapshot(std::uint64_t geoEpoch, VkDeviceSize byteOff, VkDeviceSize bytes, VkDeviceSize dynOff) {
        snapEpoch_ = geoEpoch;
        snapVersion_ = version_;
        snapByteOff_ = byteOff;
        snapBytes_ = bytes;
        snapDynOff_ = dynOff;
    }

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
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, const void*, DWORD, DWORD) { return D3D_OK; }
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, void*, DWORD*) { return D3DERR_NOTFOUND; }
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) { return D3D_OK; }
    virtual DWORD STDMETHODCALLTYPE SetPriority(DWORD p) { const DWORD old = priority_; priority_ = p; return old; }
    virtual DWORD STDMETHODCALLTYPE GetPriority() { return priority_; }
    virtual void STDMETHODCALLTYPE PreLoad() {}
    virtual D3DRESOURCETYPE STDMETHODCALLTYPE GetType() { return D3DRTYPE_VERTEXBUFFER; }
    virtual HRESULT STDMETHODCALLTYPE Lock(UINT OffsetToLock, UINT SizeToLock, BYTE** ppbData, DWORD Flags);
    virtual HRESULT STDMETHODCALLTYPE Unlock() { return D3D_OK; }
    virtual HRESULT STDMETHODCALLTYPE GetDesc(D3DVERTEXBUFFER_DESC* pDesc) {
        if (!pDesc) return D3DERR_INVALIDCALL;
        *pDesc = desc_;
        return D3D_OK;
    }

private:
    VkDeviceWrapper* device_;
    VkDeviceLifetime* lifetime_ = nullptr;
    D3DVERTEXBUFFER_DESC desc_{};
    bool isDynamic_ = false;
    bool cpuShadowActive_ = false;
    std::uint64_t lastDrawFrame_ = ~0ULL;
    std::uint64_t version_ = 1ULL;
    std::uint64_t snapEpoch_ = 0ULL;
    std::uint64_t snapVersion_ = 0ULL;
    VkDeviceSize snapByteOff_ = 0u;
    VkDeviceSize snapBytes_ = 0u;
    VkDeviceSize snapDynOff_ = 0u;
    std::uint8_t* cpuShadow_ = nullptr;
    VkBuffer buffer_ = VK_NULL_U64;
    VkDeviceMemory memory_ = VK_NULL_U64;
    void* mapped_ = nullptr;
    DWORD priority_ = 0;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3DIndexBuffer8 -> host-visible coherent VkBuffer (or CPU shadow if dynamic)
// ---------------------------------------------------------------------------
class VkIndexBufferWrapper {
public:
    VkIndexBufferWrapper(VkDeviceWrapper* dev, UINT length, DWORD usage, D3DFORMAT format, D3DPOOL pool);
    ~VkIndexBufferWrapper();

    bool init_gpu();
    VkBuffer buffer() const { return buffer_; }
    UINT size() const { return desc_.Size; }
    VkIndexType index_type() const {
        return (desc_.Format == D3DFMT_INDEX32) ? VK_INDEX_TYPE_UINT32 : VK_INDEX_TYPE_UINT16;
    }
    const std::uint8_t* cpu_bytes() const {
        return cpuShadow_ ? cpuShadow_ : static_cast<const std::uint8_t*>(mapped_);
    }
    bool needs_dyn_snapshot() const { return isDynamic_ || cpuShadowActive_; }
    void mark_drawn(std::uint64_t frame) { lastDrawFrame_ = frame; }
    bool try_reuse_snapshot(std::uint64_t geoEpoch, VkDeviceSize byteOff, VkDeviceSize bytes, VkDeviceSize& outDynOff) const {
        if (snapEpoch_ == geoEpoch && snapVersion_ == version_ && snapBytes_ > 0u &&
            byteOff >= snapByteOff_ && (byteOff + bytes) <= (snapByteOff_ + snapBytes_)) {
            outDynOff = snapDynOff_ + (byteOff - snapByteOff_);
            return true;
        }
        return false;
    }
    void record_snapshot(std::uint64_t geoEpoch, VkDeviceSize byteOff, VkDeviceSize bytes, VkDeviceSize dynOff) {
        snapEpoch_ = geoEpoch;
        snapVersion_ = version_;
        snapByteOff_ = byteOff;
        snapBytes_ = bytes;
        snapDynOff_ = dynOff;
    }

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
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, const void*, DWORD, DWORD) { return D3D_OK; }
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, void*, DWORD*) { return D3DERR_NOTFOUND; }
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID) { return D3D_OK; }
    virtual DWORD STDMETHODCALLTYPE SetPriority(DWORD p) { const DWORD old = priority_; priority_ = p; return old; }
    virtual DWORD STDMETHODCALLTYPE GetPriority() { return priority_; }
    virtual void STDMETHODCALLTYPE PreLoad() {}
    virtual D3DRESOURCETYPE STDMETHODCALLTYPE GetType() { return D3DRTYPE_INDEXBUFFER; }
    virtual HRESULT STDMETHODCALLTYPE Lock(UINT OffsetToLock, UINT SizeToLock, BYTE** ppbData, DWORD Flags);
    virtual HRESULT STDMETHODCALLTYPE Unlock() { return D3D_OK; }
    virtual HRESULT STDMETHODCALLTYPE GetDesc(D3DINDEXBUFFER_DESC* pDesc) {
        if (!pDesc) return D3DERR_INVALIDCALL;
        *pDesc = desc_;
        return D3D_OK;
    }

private:
    VkDeviceWrapper* device_;
    VkDeviceLifetime* lifetime_ = nullptr;
    D3DINDEXBUFFER_DESC desc_{};
    bool isDynamic_ = false;
    bool cpuShadowActive_ = false;
    std::uint64_t lastDrawFrame_ = ~0ULL;
    std::uint64_t version_ = 1ULL;
    std::uint64_t snapEpoch_ = 0ULL;
    std::uint64_t snapVersion_ = 0ULL;
    VkDeviceSize snapByteOff_ = 0u;
    VkDeviceSize snapBytes_ = 0u;
    VkDeviceSize snapDynOff_ = 0u;
    std::uint8_t* cpuShadow_ = nullptr;
    VkBuffer buffer_ = VK_NULL_U64;
    VkDeviceMemory memory_ = VK_NULL_U64;
    void* mapped_ = nullptr;
    DWORD priority_ = 0;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3DSwapChain8 -> Vulkan swapchain proxy
// ---------------------------------------------------------------------------
class VkSwapChainWrapper {
public:
    explicit VkSwapChainWrapper(VkDeviceWrapper* dev);
    ~VkSwapChainWrapper();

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
    VkDeviceWrapper* device_;
    VkDeviceLifetime* lifetime_ = nullptr;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// Pipeline & sampler cache keys
// ---------------------------------------------------------------------------
struct VkSamplerKey {
    std::uint32_t addressU;
    std::uint32_t addressV;
    std::uint32_t minFilter;
    std::uint32_t magFilter;
    std::uint32_t mipFilter;
    std::uint32_t maxAniso;
    bool operator==(const VkSamplerKey& o) const {
        return std::memcmp(this, &o, sizeof(*this)) == 0;
    }
};

struct VkSamplerCacheEntry {
    VkSamplerKey key;
    VkSampler sampler;
};

struct VkPipelineKey {
    std::uint32_t vsId;
    std::uint32_t psId;
    std::uint64_t vertexLayoutHash;
    std::uint32_t topology;
    std::uint32_t cullMode;
    std::uint32_t fillMode;
    std::uint32_t blendEnable;
    std::uint32_t srcBlend;
    std::uint32_t dstBlend;
    std::uint32_t blendOp;
    std::uint32_t colorWriteMask;
    std::uint32_t depthTest;
    std::uint32_t depthWrite;
    std::uint32_t depthFunc;
    std::uint32_t stencilEnable;
    std::uint32_t stencilFail;
    std::uint32_t stencilZFail;
    std::uint32_t stencilPass;
    std::uint32_t stencilFunc;
    std::uint32_t stencilMask;
    std::uint32_t stencilWriteMask;
    std::uint64_t renderPass;

    bool operator==(const VkPipelineKey& o) const {
        return std::memcmp(this, &o, sizeof(*this)) == 0;
    }
};

struct VkPipelineCacheEntry {
    std::uint64_t hash;
    VkPipelineKey key;
    VkPipeline pipeline;
};

struct VkDescSetCacheKey {
    VkImageView views[kMaxTexStages];
    VkSampler samplers[kMaxTexStages];
};

struct VkDescSetCacheEntry {
    std::uint32_t epoch = 0u;
    std::uint64_t hash = 0ULL;
    VkDescSetCacheKey key{};
    VkDescriptorSet set = VK_NULL_U64;
};

struct VkCmdState {
    VkPipeline pipe = VK_NULL_U64;
    VkDescriptorSet descSet = VK_NULL_U64;
    std::uint32_t dynOffsets[4]{};
    bool hasVp = false;
    VkViewport vp{};
    bool hasScissor = false;
    VkRect2D scissor{};
    bool hasDepthBias = false;
    float depthBias = 0.0f;
    bool hasStencilRef = false;
    std::uint32_t stencilRef = 0u;
    bool hasBlendConst = false;
    DWORD blendConstRaw = 0u;
    bool hasIb = false;
    VkBuffer ib = VK_NULL_U64;
    VkDeviceSize ibOff = 0u;
    VkIndexType ibType = VK_INDEX_TYPE_UINT16;
    bool hasVb[kMaxStreams + 1u]{};
    VkBuffer vb[kMaxStreams + 1u]{};
    VkDeviceSize vbOff[kMaxStreams + 1u]{};

    bool hasCb[4]{};
    std::uint32_t cbOff[4]{};
    FrameCB cb0{};
    LightMaterialCB cb1{};
    EffectCB cb2{};
    DynLightCB cb3{};

    void reset_bindings() {
        pipe = VK_NULL_U64;
        descSet = VK_NULL_U64;
        hasVp = false;
        hasScissor = false;
        hasDepthBias = false;
        hasStencilRef = false;
        hasBlendConst = false;
        hasIb = false;
        for (std::uint32_t i = 0; i <= kMaxStreams; ++i) hasVb[i] = false;
    }

    void reset_all() {
        reset_bindings();
        for (std::uint32_t i = 0; i < 4u; ++i) {
            hasCb[i] = false;
            cbOff[i] = 0u;
        }
    }
};

struct VkOffscreenRpEntry {
    VkFormat colorFormat;
    VkFormat depthFormat;
    VkRenderPass renderPass;
};

struct VkOffscreenFbEntry {
    VkRenderPass renderPass;
    VkImageView colorView;
    VkImageView depthView;
    UINT width;
    UINT height;
    VkFramebuffer framebuffer;
};

struct VkStateSnapshot {
    bool valid = false;
    bool hasRs[256]{};
    DWORD renderStates[256]{};
    bool hasTss[kMaxTexStages][32]{};
    DWORD tss[kMaxTexStages][32]{};
    bool hasVs = false;
    DWORD currentVertexShader = 0;
    bool hasPs = false;
    DWORD currentPixelShader = 0;
    bool hasWorld = false;
    bool hasView = false;
    bool hasProj = false;
    bool hasViewport = false;
    float world[16]{};
    float view[16]{};
    float proj[16]{};
    D3DVIEWPORT9 viewport{};
};

struct VkFrameResources {
    VkCommandPool commandPool = VK_NULL_U64;
    VkCommandBuffer commandBuffer = nullptr;
    VkSemaphore imageAvailable = VK_NULL_U64;
    VkSemaphore renderFinished = VK_NULL_U64;
    VkFence inFlight = VK_NULL_U64;
    VkDescriptorPool descriptorPool = VK_NULL_U64;
    std::uint32_t descSetsUsed = 0;
    bool imageAvailableConsumed = false;

    VkBuffer uniformBuffer = VK_NULL_U64;
    VkDeviceMemory uniformMemory = VK_NULL_U64;
    std::uint8_t* uniformMapped = nullptr;
    VkDeviceSize uniformOffset = 0;

    VkBuffer dynGeoBuffer = VK_NULL_U64;
    VkDeviceMemory dynGeoMemory = VK_NULL_U64;
    std::uint8_t* dynGeoMapped = nullptr;
    VkDeviceSize dynGeoOffset = 0;

    PodVec<DeferredVkResource> deferredDestroy;
};

// ---------------------------------------------------------------------------
// IDirect3DDevice8 -> Vulkan 1.2 native renderer
// ---------------------------------------------------------------------------
class VkDeviceWrapper {
public:
    VkDeviceWrapper(VkApiWrapper* api, UINT adapterOrdinal, VkPhysicalDevice physDev,
                    const VkPhysicalDeviceProperties& props,
                    const VkPhysicalDeviceFeatures& feats,
                    const VkPhysicalDeviceMemoryProperties& memProps,
                    HWND focusHwnd, const D3D8PresentParameters& pp);
    ~VkDeviceWrapper();

    bool initialize();

    // Helpers used by resource wrappers
    const VkDeviceDispatch& vk() const { return vk_; }
    VkDevice raw_device() const { return device_; }
    VkFormat preferred_depth_format() const { return depthFormat_; }
    bool is_frame_active() const { return frameActive_; }
    VkCommandBuffer active_command_buffer() const { return frameActive_ ? frames_[frameIndex_].commandBuffer : nullptr; }
    void flush_active_render_pass() { end_active_render_pass(); }
    void mark_bound_tex_prep_dirty() { boundTexPrepDirty_ = true; }
    std::uint64_t frame_counter() const { return frameCounter_; }
    VkDeviceLifetime* acquire_lifetime() const {
        if (lifetime_) lifetime_->add_ref();
        return lifetime_;
    }

    void defer_destroy_resource(const DeferredVkResource& res) {
        if (!device_) return;
        if (res.imageView != VK_NULL_U64) {
            invalidate_framebuffers_for_view(res.imageView, false);
        }
        frames_[frameIndex_].deferredDestroy.push_back(res);
    }

    void drain_deferred_destroy(std::uint32_t slot) {
        if (!device_ || slot >= kFramesInFlight) return;
        auto& q = frames_[slot].deferredDestroy;
        for (std::size_t i = 0; i < q.size(); ++i) {
            const auto& r = q[i];
            if (r.framebuffer != VK_NULL_U64) vk_.vkDestroyFramebuffer(device_, r.framebuffer, nullptr);
            if (r.mapped && r.memory != VK_NULL_U64) vk_.vkUnmapMemory(device_, r.memory);
            if (r.imageView != VK_NULL_U64) vk_.vkDestroyImageView(device_, r.imageView, nullptr);
            if (r.image != VK_NULL_U64) vk_.vkDestroyImage(device_, r.image, nullptr);
            if (r.buffer != VK_NULL_U64) vk_.vkDestroyBuffer(device_, r.buffer, nullptr);
            if (r.memory != VK_NULL_U64) vk_.vkFreeMemory(device_, r.memory, nullptr);
        }
        q.clear();
    }

    void invalidate_framebuffers_for_view(VkImageView view, bool immediate = true) {
        if (!device_ || view == VK_NULL_U64) return;
        for (std::size_t i = 0; i < offscreenFramebuffers_.size(); ) {
            auto& e = offscreenFramebuffers_[i];
            if (e.colorView == view || e.depthView == view) {
                if (e.framebuffer != VK_NULL_U64) {
                    if (immediate) {
                        vk_.vkDestroyFramebuffer(device_, e.framebuffer, nullptr);
                    } else {
                        DeferredVkResource fbRes{};
                        fbRes.framebuffer = e.framebuffer;
                        frames_[frameIndex_].deferredDestroy.push_back(fbRes);
                    }
                }
                e = offscreenFramebuffers_[offscreenFramebuffers_.size() - 1];
                offscreenFramebuffers_.resize(offscreenFramebuffers_.size() - 1);
            } else {
                ++i;
            }
        }
    }

    std::uint32_t find_memory_type(std::uint32_t typeBits, VkFlags requiredProps) const {
        for (std::uint32_t i = 0; i < memProps_.memoryTypeCount; ++i) {
            if ((typeBits & (1u << i)) != 0u &&
                (memProps_.memoryTypes[i].propertyFlags & requiredProps) == requiredProps) {
                return i;
            }
        }
        return 0xFFFFFFFFu;
    }

    bool create_buffer(VkDeviceSize size, VkFlags usage, VkFlags memFlags,
                       VkBuffer& outBuf, VkDeviceMemory& outMem, void** outMapped = nullptr) const {
        VkBufferCreateInfo bci{};
        bci.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bci.size = size > 0 ? size : 16;
        bci.usage = usage;
        bci.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        if (vk_.vkCreateBuffer(device_, &bci, nullptr, &outBuf) != VK_SUCCESS) return false;

        VkMemoryRequirements req{};
        vk_.vkGetBufferMemoryRequirements(device_, outBuf, &req);
        const std::uint32_t memType = find_memory_type(req.memoryTypeBits, memFlags);
        if (memType == 0xFFFFFFFFu) {
            vk_.vkDestroyBuffer(device_, outBuf, nullptr);
            outBuf = VK_NULL_U64;
            return false;
        }
        VkMemoryAllocateInfo mai{};
        mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        mai.allocationSize = req.size;
        mai.memoryTypeIndex = memType;
        if (vk_.vkAllocateMemory(device_, &mai, nullptr, &outMem) != VK_SUCCESS) {
            vk_.vkDestroyBuffer(device_, outBuf, nullptr);
            outBuf = VK_NULL_U64;
            return false;
        }
        vk_.vkBindBufferMemory(device_, outBuf, outMem, 0);
        if (outMapped) {
            if (vk_.vkMapMemory(device_, outMem, 0, VK_WHOLE_SIZE, 0, outMapped) != VK_SUCCESS) {
                *outMapped = nullptr;
            }
        }
        return true;
    }

    bool create_image_2d(UINT w, UINT h, UINT mipLevels, VkFormat format, VkFlags usage,
                         VkFlags aspectMask, VkImage& outImg, VkDeviceMemory& outMem,
                         VkImageView& outView, bool forceAlphaOne = false) const {
        VkImageCreateInfo ici{};
        ici.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        ici.imageType = VK_IMAGE_TYPE_2D;
        ici.format = format;
        ici.extent = {w > 0 ? w : 1u, h > 0 ? h : 1u, 1u};
        ici.mipLevels = mipLevels > 0 ? mipLevels : 1u;
        ici.arrayLayers = 1u;
        ici.samples = VK_SAMPLE_COUNT_1_BIT;
        ici.tiling = VK_IMAGE_TILING_OPTIMAL;
        ici.usage = usage;
        ici.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        ici.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        if (vk_.vkCreateImage(device_, &ici, nullptr, &outImg) != VK_SUCCESS) return false;

        VkMemoryRequirements req{};
        vk_.vkGetImageMemoryRequirements(device_, outImg, &req);
        std::uint32_t memType = find_memory_type(req.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        if (memType == 0xFFFFFFFFu) {
            memType = find_memory_type(req.memoryTypeBits, 0u);
        }
        if (memType == 0xFFFFFFFFu) {
            vk_.vkDestroyImage(device_, outImg, nullptr);
            outImg = VK_NULL_U64;
            return false;
        }
        VkMemoryAllocateInfo mai{};
        mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        mai.allocationSize = req.size;
        mai.memoryTypeIndex = memType;
        if (vk_.vkAllocateMemory(device_, &mai, nullptr, &outMem) != VK_SUCCESS) {
            vk_.vkDestroyImage(device_, outImg, nullptr);
            outImg = VK_NULL_U64;
            return false;
        }
        vk_.vkBindImageMemory(device_, outImg, outMem, 0);

        VkImageViewCreateInfo ivci{};
        ivci.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        ivci.image = outImg;
        ivci.viewType = VK_IMAGE_VIEW_TYPE_2D;
        ivci.format = format;
        if (forceAlphaOne) {
            ivci.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
            ivci.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
            ivci.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
            ivci.components.a = VK_COMPONENT_SWIZZLE_ONE;
        }
        ivci.subresourceRange.aspectMask = aspectMask;
        ivci.subresourceRange.baseMipLevel = 0;
        ivci.subresourceRange.levelCount = ici.mipLevels;
        ivci.subresourceRange.baseArrayLayer = 0;
        ivci.subresourceRange.layerCount = 1;
        if (vk_.vkCreateImageView(device_, &ivci, nullptr, &outView) != VK_SUCCESS) {
            vk_.vkFreeMemory(device_, outMem, nullptr);
            vk_.vkDestroyImage(device_, outImg, nullptr);
            outImg = VK_NULL_U64;
            outMem = VK_NULL_U64;
            return false;
        }
        return true;
    }

    VkCommandBuffer begin_one_time_commands() {
        VkCommandBufferAllocateInfo ai{};
        ai.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        ai.commandPool = transferPool_;
        ai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        ai.commandBufferCount = 1;
        VkCommandBuffer cmd = nullptr;
        if (vk_.vkAllocateCommandBuffers(device_, &ai, &cmd) != VK_SUCCESS) return nullptr;
        VkCommandBufferBeginInfo bi{};
        bi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        vk_.vkBeginCommandBuffer(cmd, &bi);
        return cmd;
    }

    void end_one_time_commands(VkCommandBuffer cmd) {
        if (!cmd) return;
        vk_.vkEndCommandBuffer(cmd);
        VkSubmitInfo si{};
        si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        si.commandBufferCount = 1;
        si.pCommandBuffers = &cmd;
        vk_.vkQueueSubmit(graphicsQueue_, 1, &si, VK_NULL_U64);
        vk_.vkQueueWaitIdle(graphicsQueue_);
        vk_.vkFreeCommandBuffers(device_, transferPool_, 1, &cmd);
    }

    void transition_image_layout(VkCommandBuffer cmd, VkImage img, VkFlags aspectMask,
                                 UINT baseMip, UINT mipCount,
                                 VkImageLayout oldLayout, VkImageLayout newLayout) {
        if (oldLayout == newLayout || img == VK_NULL_U64) return;
        VkImageMemoryBarrier b{};
        b.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        b.oldLayout = oldLayout;
        b.newLayout = newLayout;
        b.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        b.image = img;
        b.subresourceRange = {aspectMask, baseMip, mipCount, 0u, 1u};

        VkFlags srcStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
        VkFlags dstStage = VK_PIPELINE_STAGE_ALL_COMMANDS_BIT;
        if (oldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL) {
            b.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            srcStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        } else if (oldLayout == VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL) {
            b.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
            srcStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        } else if (oldLayout == VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL) {
            b.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
            srcStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        } else if (oldLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL) {
            b.srcAccessMask = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
            srcStage = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
        } else if (oldLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL) {
            b.srcAccessMask = VK_ACCESS_SHADER_READ_BIT;
            srcStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
        }

        if (newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL) {
            b.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            dstStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        } else if (newLayout == VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL) {
            b.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
            dstStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        } else if (newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL) {
            b.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
            dstStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
        } else if (newLayout == VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL) {
            b.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_COLOR_ATTACHMENT_READ_BIT;
            dstStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        } else if (newLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL) {
            b.dstAccessMask = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
            dstStage = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
        } else if (newLayout == VK_IMAGE_LAYOUT_PRESENT_SRC_KHR) {
            b.dstAccessMask = 0;
            dstStage = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
        }

        vk_.vkCmdPipelineBarrier(cmd, srcStage, dstStage, 0, 0, nullptr, 0, nullptr, 1, &b);
    }

    bool upload_texture_mips_batched(VkImage img, D3DFORMAT d3dFmt,
                                     VkSurfaceWrapper* const* surfaces, UINT totalLevels) {
        if (!frameActive_ || img == VK_NULL_U64 || !surfaces || totalLevels == 0u || totalLevels > 16u) {
            return false;
        }
        const bool expand = d3dfmt_needs_rgba8_expand(d3dFmt);
        UINT dirtyIdx[16]{};
        std::size_t mipBytes[16]{};
        UINT dirtyCount = 0u;
        VkDeviceSize totalBytes = 0u;
        for (UINT i = 0; i < totalLevels; ++i) {
            VkSurfaceWrapper* s = surfaces[i];
            if (!s || !s->is_dirty() || !s->cpu_data()) continue;
            const UINT w = s->desc().Width;
            const UINT h = s->desc().Height;
            if (w == 0u || h == 0u) continue;
            const std::size_t sz = expand
                ? (static_cast<std::size_t>(w) * h * 4u)
                : static_cast<std::size_t>(surface_byte_size(d3dFmt, w, h));
            dirtyIdx[dirtyCount] = i;
            mipBytes[dirtyCount] = sz;
            totalBytes += (static_cast<VkDeviceSize>(sz) + 15u) & ~VkDeviceSize{15u};
            ++dirtyCount;
        }
        if (dirtyCount == 0u) return true;
        if (totalBytes + 64u > kDynamicGeoRingBytes) return false;

        end_active_render_pass();
        if (!ensure_draw_budget(0u, totalBytes + 64u, 0u)) return false;

        VkBufferImageCopy regions[16]{};
        for (UINT k = 0; k < dirtyCount; ++k) {
            VkSurfaceWrapper* s = surfaces[dirtyIdx[k]];
            VkDeviceSize srcOff = 0u;
            void* dst = alloc_dyn_geo(static_cast<VkDeviceSize>(mipBytes[k]), 16u, srcOff);
            if (!dst) return false;
            if (expand) {
                expand_to_rgba8(d3dFmt, s->desc().Width, s->desc().Height,
                                s->cpu_data(), static_cast<std::uint8_t*>(dst));
            } else {
                std::memcpy(dst, s->cpu_data(), mipBytes[k]);
            }
            regions[k].bufferOffset = srcOff;
            regions[k].imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, dirtyIdx[k], 0u, 1u};
            regions[k].imageOffset = {0, 0, 0};
            regions[k].imageExtent = {s->desc().Width, s->desc().Height, 1u};
        }

        auto& f = frames_[frameIndex_];
        VkCommandBuffer cmd = f.commandBuffer;
        const VkImageLayout firstLayout = surfaces[0] ? surfaces[0]->layout() : VK_IMAGE_LAYOUT_UNDEFINED;
        bool allSameLayout = true;
        for (UINT i = 1u; i < totalLevels; ++i) {
            if (!surfaces[i] || surfaces[i]->layout() != firstLayout) {
                allSameLayout = false;
                break;
            }
        }

        if (allSameLayout) {
            transition_image_layout(cmd, img, VK_IMAGE_ASPECT_COLOR_BIT, 0u, totalLevels,
                                    firstLayout, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
            vk_.vkCmdCopyBufferToImage(cmd, f.dynGeoBuffer, img,
                                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, dirtyCount, regions);
            transition_image_layout(cmd, img, VK_IMAGE_ASPECT_COLOR_BIT, 0u, totalLevels,
                                    VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                    VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
            for (UINT i = 0u; i < totalLevels; ++i) {
                if (surfaces[i]) {
                    surfaces[i]->set_layout(VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                    surfaces[i]->clear_dirty();
                }
            }
        } else {
            for (UINT k = 0; k < dirtyCount; ++k) {
                VkSurfaceWrapper* s = surfaces[dirtyIdx[k]];
                transition_image_layout(cmd, img, VK_IMAGE_ASPECT_COLOR_BIT, dirtyIdx[k], 1u,
                                        s->layout(), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
                s->set_layout(VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
            }
            vk_.vkCmdCopyBufferToImage(cmd, f.dynGeoBuffer, img,
                                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, dirtyCount, regions);
            for (UINT i = 0u; i < totalLevels; ++i) {
                VkSurfaceWrapper* s = surfaces[i];
                if (!s) continue;
                if (s->layout() == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL ||
                    s->layout() == VK_IMAGE_LAYOUT_UNDEFINED) {
                    transition_image_layout(cmd, img, VK_IMAGE_ASPECT_COLOR_BIT, i, 1u,
                                            s->layout(), VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                    s->set_layout(VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                }
                s->clear_dirty();
            }
        }
        return true;
    }

    void upload_image_mip(VkImage img, VkImageLayout& currentLayout, UINT mipLevel,
                          UINT w, UINT h, D3DFORMAT d3dFmt, const std::uint8_t* cpuData) {
        if (img == VK_NULL_U64 || !cpuData || w == 0 || h == 0) return;

        const bool expand = d3dfmt_needs_rgba8_expand(d3dFmt);
        const std::size_t uploadBytes = expand
            ? (static_cast<std::size_t>(w) * h * 4u)
            : static_cast<std::size_t>(surface_byte_size(d3dFmt, w, h));

        // Fast async path during an active frame: stream via dynGeoBuffer on the active
        // command buffer with ZERO vkCreateBuffer / vkAllocateMemory / vkQueueWaitIdle stalls.
        if (frameActive_ && uploadBytes <= kDynamicGeoRingBytes) {
            end_active_render_pass();
            if (ensure_draw_budget(0u, static_cast<VkDeviceSize>(uploadBytes) + 32u, 0u)) {
                VkDeviceSize srcOff = 0u;
                void* dst = alloc_dyn_geo(static_cast<VkDeviceSize>(uploadBytes), 16u, srcOff);
                if (dst) {
                    if (expand) {
                        expand_to_rgba8(d3dFmt, w, h, cpuData, static_cast<std::uint8_t*>(dst));
                    } else {
                        std::memcpy(dst, cpuData, uploadBytes);
                    }
                    auto& f = frames_[frameIndex_];
                    VkCommandBuffer cmd = f.commandBuffer;
                    transition_image_layout(cmd, img, VK_IMAGE_ASPECT_COLOR_BIT, mipLevel, 1,
                                            currentLayout, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
                    VkBufferImageCopy region{};
                    region.bufferOffset = srcOff;
                    region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, mipLevel, 0u, 1u};
                    region.imageOffset = {0, 0, 0};
                    region.imageExtent = {w, h, 1u};
                    vk_.vkCmdCopyBufferToImage(cmd, f.dynGeoBuffer, img,
                                               VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
                    transition_image_layout(cmd, img, VK_IMAGE_ASPECT_COLOR_BIT, mipLevel, 1,
                                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                    currentLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
                    return;
                }
            }
        }

        VkBuffer stagingBuf = VK_NULL_U64;
        VkDeviceMemory stagingMem = VK_NULL_U64;
        void* mapped = nullptr;
        if (!create_buffer(uploadBytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                           VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                           stagingBuf, stagingMem, &mapped) || !mapped) {
            return;
        }
        if (expand) {
            expand_to_rgba8(d3dFmt, w, h, cpuData, static_cast<std::uint8_t*>(mapped));
        } else {
            std::memcpy(mapped, cpuData, uploadBytes);
        }
        vk_.vkUnmapMemory(device_, stagingMem);

        if (frameActive_) {
            end_active_render_pass();
            VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;
            transition_image_layout(cmd, img, VK_IMAGE_ASPECT_COLOR_BIT, mipLevel, 1,
                                    currentLayout, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
            VkBufferImageCopy region{};
            region.bufferOffset = 0;
            region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, mipLevel, 0u, 1u};
            region.imageOffset = {0, 0, 0};
            region.imageExtent = {w, h, 1u};
            vk_.vkCmdCopyBufferToImage(cmd, stagingBuf, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
            transition_image_layout(cmd, img, VK_IMAGE_ASPECT_COLOR_BIT, mipLevel, 1,
                                    VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
            currentLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            DeferredVkResource res{};
            res.buffer = stagingBuf;
            res.memory = stagingMem;
            defer_destroy_resource(res);
            return;
        }

        VkCommandBuffer cmd = begin_one_time_commands();
        transition_image_layout(cmd, img, VK_IMAGE_ASPECT_COLOR_BIT, mipLevel, 1,
                                currentLayout, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

        VkBufferImageCopy region{};
        region.bufferOffset = 0;
        region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, mipLevel, 0u, 1u};
        region.imageOffset = {0, 0, 0};
        region.imageExtent = {w, h, 1u};
        vk_.vkCmdCopyBufferToImage(cmd, stagingBuf, img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);

        transition_image_layout(cmd, img, VK_IMAGE_ASPECT_COLOR_BIT, mipLevel, 1,
                                VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        end_one_time_commands(cmd);
        currentLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

        vk_.vkDestroyBuffer(device_, stagingBuf, nullptr);
        vk_.vkFreeMemory(device_, stagingMem, nullptr);
    }

    // -----------------------------------------------------------------------
    // IDirect3DDevice8 COM vtable (0x00 .. 0x180)
    // -----------------------------------------------------------------------
    // 0x00..0x08 IUnknown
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

    // 0x0C..0x18
    virtual HRESULT STDMETHODCALLTYPE TestCooperativeLevel() { return D3D_OK; }
    virtual UINT STDMETHODCALLTYPE GetAvailableTextureMem() {
        std::uint64_t totalVram = 0;
        for (std::uint32_t i = 0; i < memProps_.memoryHeapCount; ++i) {
            if ((memProps_.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT) != 0u) {
                totalVram += memProps_.memoryHeaps[i].size;
            }
        }
        if (totalVram == 0) totalVram = 256ULL * 1024ULL * 1024ULL;
        const std::uint64_t capped = (std::min)(totalVram, static_cast<std::uint64_t>(0x7FFF0000u));
        return static_cast<UINT>(capped);
    }
    virtual HRESULT STDMETHODCALLTYPE ResourceManagerDiscardBytes(DWORD) { return D3D_OK; }
    virtual HRESULT STDMETHODCALLTYPE GetDirect3D(void** ppD3D8);

    // 0x1C..0x30
    virtual HRESULT STDMETHODCALLTYPE GetDeviceCaps(D3D8Caps* pCaps) {
        if (!pCaps) return D3DERR_INVALIDCALL;
        fill_vulkan_d3d8_caps(props_, feats_, adapterOrdinal_, *pCaps);
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDisplayMode(D3DDISPLAYMODE* pMode) {
        if (!pMode) return D3DERR_INVALIDCALL;
        pMode->Width = swapchainExtent_.width;
        pMode->Height = swapchainExtent_.height;
        pMode->RefreshRate = 60u;
        pMode->Format = D3DFMT_X8R8G8B8;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS* pParameters) {
        if (!pParameters) return D3DERR_INVALIDCALL;
        pParameters->AdapterOrdinal = adapterOrdinal_;
        pParameters->DeviceType = D3DDEVTYPE_HAL;
        pParameters->hFocusWindow = focusHwnd_;
        pParameters->BehaviorFlags = D3DCREATE_HARDWARE_VERTEXPROCESSING;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetCursorProperties(UINT, UINT, void*) { return D3D_OK; }
    virtual void STDMETHODCALLTYPE SetCursorPosition(int, int, DWORD) {}
    virtual BOOL STDMETHODCALLTYPE ShowCursor(BOOL bShow) {
        const BOOL prev = cursorVisible_;
        cursorVisible_ = bShow;
        return prev;
    }

    // 0x34..0x4C
    virtual HRESULT STDMETHODCALLTYPE CreateAdditionalSwapChain(D3D8PresentParameters*, void** ppSwapChain) {
        if (!ppSwapChain) return D3DERR_INVALIDCALL;
        *ppSwapChain = new VkSwapChainWrapper(this);
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE Reset(D3D8PresentParameters* pPP8) {
        if (!pPP8) return D3DERR_INVALIDCALL;
        if (device_) {
            vk_.vkDeviceWaitIdle(device_);
            for (std::uint32_t i = 0; i < kFramesInFlight; ++i) {
                drain_deferred_destroy(i);
            }
        }
        renderPassActive_ = false;
        frameActive_ = false;
        presentParams_ = *pPP8;
        if (pPP8->hDeviceWindow) targetHwnd_ = pPP8->hDeviceWindow;
        if (lastStaticEnvMap_) { lastStaticEnvMap_->Release(); lastStaticEnvMap_ = nullptr; }
        modernOpts_ = nr::graphics::get_cached_modern_gfx_options(true);
        destroy_swapchain_resources();
        if (targetHwnd_ && !is_valid_window(targetHwnd_)) return D3D_OK;
        return create_swapchain_resources() ? D3D_OK : D3DERR_INVALIDCALL;
    }
    virtual HRESULT STDMETHODCALLTYPE Present(const RECT*, const RECT*, HWND, const RGNDATA*) {
        if (!device_ || swapchain_ == VK_NULL_U64) return D3D_OK;
        if (targetHwnd_ && !is_valid_window(targetHwnd_)) {
            renderPassActive_ = false;
            frameActive_ = false;
            return D3D_OK;
        }
        if (frameActive_ &&
            ((rendered3dThisFrame_ && !postFxDoneThisFrame_ &&
              (modernOpts_.enableXeGTAO || (modernOpts_.enableRealtimeReflections && !rtReflectDoneThisFrame_))) ||
             (modernOpts_.enableSmaaT2x && rendered3dAnyThisFrame_ && !smaaDoneThisFrame_))) {
            run_post_fx_passes(true);
            postFxDoneThisFrame_ = true;
        }
        if (modernOpts_.enableSmaaT2x) {
            if (rendered3dAnyThisFrame_) {
                smaaFrameIdx_ ^= 1u;
            } else {
                smaaHistoryValid_ = false;
            }
        }
        end_active_render_pass();

        if (!frameActive_) {
            if (!begin_frame()) return D3D_OK;
        }
        VkFrameResources& fr = frames_[frameIndex_];
        if (swapchainImageIndex_ < swapchainImages_.size()) {
            transition_image_layout(fr.commandBuffer, swapchainImages_[swapchainImageIndex_],
                                    VK_IMAGE_ASPECT_COLOR_BIT, 0, 1,
                                    swapchainLayouts_[swapchainImageIndex_],
                                    VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
            swapchainLayouts_[swapchainImageIndex_] = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        }
        vk_.vkEndCommandBuffer(fr.commandBuffer);

        const VkFlags waitStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        VkSubmitInfo si{};
        si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        if (!fr.imageAvailableConsumed) {
            si.waitSemaphoreCount = 1;
            si.pWaitSemaphores = &fr.imageAvailable;
            si.pWaitDstStageMask = &waitStage;
            fr.imageAvailableConsumed = true;
        }
        si.commandBufferCount = 1;
        si.pCommandBuffers = &fr.commandBuffer;
        si.signalSemaphoreCount = 1;
        si.pSignalSemaphores = &fr.renderFinished;
        vk_.vkQueueSubmit(graphicsQueue_, 1, &si, fr.inFlight);

        VkPresentInfoKHR pi{};
        pi.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        pi.waitSemaphoreCount = 1;
        pi.pWaitSemaphores = &fr.renderFinished;
        pi.swapchainCount = 1;
        pi.pSwapchains = &swapchain_;
        pi.pImageIndices = &swapchainImageIndex_;
        const VkResult pr = vk_.vkQueuePresentKHR(presentQueue_, &pi);
        frameActive_ = false;
        ++frameCounter_;
        frameIndex_ = (frameIndex_ + 1u) % kFramesInFlight;

        if ((pr == VK_ERROR_OUT_OF_DATE_KHR || pr == VK_SUBOPTIMAL_KHR) &&
            (!targetHwnd_ || is_valid_window(targetHwnd_))) {
            vk_.vkDeviceWaitIdle(device_);
            destroy_swapchain_resources();
            create_swapchain_resources();
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetBackBuffer(UINT, D3DBACKBUFFER_TYPE, void** ppBackBuffer) {
        if (!ppBackBuffer) return D3DERR_INVALIDCALL;
        if (!backBufferProxy_) {
            backBufferProxy_ = new VkSurfaceWrapper(
                this, swapchainExtent_.width, swapchainExtent_.height,
                D3DFMT_X8R8G8B8, D3DUSAGE_RENDERTARGET, D3DPOOL_DEFAULT, nullptr, 0, true);
        }
        backBufferProxy_->AddRef();
        *ppBackBuffer = backBufferProxy_;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetRasterStatus(D3DRASTER_STATUS* pRasterStatus) {
        if (!pRasterStatus) return D3DERR_INVALIDCALL;
        pRasterStatus->InVBlank = FALSE;
        pRasterStatus->ScanLine = 0;
        return D3D_OK;
    }
    virtual void STDMETHODCALLTYPE SetGammaRamp(DWORD, const D3DGAMMARAMP* pRamp) {
        if (pRamp) gammaRamp_ = *pRamp;
    }
    virtual void STDMETHODCALLTYPE GetGammaRamp(D3DGAMMARAMP* pRamp) {
        if (pRamp) *pRamp = gammaRamp_;
    }

    // 0x50..0x78 Resource creation & surface transfers
    virtual HRESULT STDMETHODCALLTYPE CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage,
                                                    D3DFORMAT Format, D3DPOOL Pool, void** ppTexture) {
        if (!ppTexture || Width == 0 || Height == 0) return D3DERR_INVALIDCALL;
        auto* tex = new VkTextureWrapper(this, Width, Height, Levels, Usage, Format, Pool);
        if (!tex->init_gpu()) {
            tex->Release();
            return D3DERR_OUTOFVIDEOMEMORY;
        }
        *ppTexture = tex;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateVolumeTexture(UINT, UINT, UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, void**) {
        return E_NOTIMPL;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateCubeTexture(UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, void**) {
        return E_NOTIMPL;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, void** ppVB) {
        if (!ppVB || Length == 0) return D3DERR_INVALIDCALL;
        auto* vb = new VkVertexBufferWrapper(this, Length, Usage, FVF, Pool);
        if (!vb->init_gpu()) {
            vb->Release();
            return D3DERR_OUTOFVIDEOMEMORY;
        }
        *ppVB = vb;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, void** ppIB) {
        if (!ppIB || Length == 0) return D3DERR_INVALIDCALL;
        auto* ib = new VkIndexBufferWrapper(this, Length, Usage, Format, Pool);
        if (!ib->init_gpu()) {
            ib->Release();
            return D3DERR_OUTOFVIDEOMEMORY;
        }
        *ppIB = ib;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format,
                                                         D3DMULTISAMPLE_TYPE, BOOL, void** ppSurface) {
        if (!ppSurface || Width == 0 || Height == 0) return D3DERR_INVALIDCALL;
        auto* surf = new VkSurfaceWrapper(this, Width, Height, Format, D3DUSAGE_RENDERTARGET, D3DPOOL_DEFAULT);
        const VkFormat vkFmt = map_d3d_to_vk_format(Format, depthFormat_);
        VkImage img = VK_NULL_U64;
        VkDeviceMemory mem = VK_NULL_U64;
        VkImageView vw = VK_NULL_U64;
        if (!create_image_2d(Width, Height, 1, vkFmt,
                             VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT |
                             VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                             VK_IMAGE_ASPECT_COLOR_BIT, img, mem, vw)) {
            surf->Release();
            return D3DERR_OUTOFVIDEOMEMORY;
        }
        surf->set_gpu_handles(img, mem, vw, vkFmt, VK_IMAGE_LAYOUT_UNDEFINED);
        *ppSurface = surf;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format,
                                                                D3DMULTISAMPLE_TYPE, void** ppSurface) {
        if (!ppSurface || Width == 0 || Height == 0) return D3DERR_INVALIDCALL;
        auto* surf = new VkSurfaceWrapper(this, Width, Height, Format, D3DUSAGE_DEPTHSTENCIL, D3DPOOL_DEFAULT);
        const VkFormat vkFmt = map_d3d_to_vk_format(Format, depthFormat_);
        const VkFlags aspect = vk_format_has_stencil(vkFmt)
            ? (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT)
            : VK_IMAGE_ASPECT_DEPTH_BIT;
        VkImage img = VK_NULL_U64;
        VkDeviceMemory mem = VK_NULL_U64;
        VkImageView vw = VK_NULL_U64;
        if (!create_image_2d(Width, Height, 1, vkFmt,
                             VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
                             aspect, img, mem, vw)) {
            surf->Release();
            return D3DERR_OUTOFVIDEOMEMORY;
        }
        surf->set_gpu_handles(img, mem, vw, vkFmt, VK_IMAGE_LAYOUT_UNDEFINED);
        *ppSurface = surf;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateImageSurface(UINT Width, UINT Height, D3DFORMAT Format, void** ppSurface) {
        if (!ppSurface || Width == 0 || Height == 0) return D3DERR_INVALIDCALL;
        auto* surf = new VkSurfaceWrapper(this, Width, Height, Format, 0, D3DPOOL_SYSTEMMEM);
        if (!surf->allocate_cpu_shadow()) {
            surf->Release();
            return E_OUTOFMEMORY;
        }
        *ppSurface = surf;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE CopyRects(void* pSourceSurface, const RECT* pSourceRectsArray, UINT cRects,
                                                void* pDestinationSurface, const POINT* pDestPointsArray) {
        auto* src = static_cast<VkSurfaceWrapper*>(pSourceSurface);
        auto* dst = static_cast<VkSurfaceWrapper*>(pDestinationSurface);
        if (!src || !dst) return D3DERR_INVALIDCALL;

        const D3D8SurfaceDesc& sd = src->desc();
        const D3D8SurfaceDesc& dd = dst->desc();
        const UINT count = (cRects == 0 || !pSourceRectsArray) ? 1u : cRects;

        // GPU-to-GPU image copy when both surfaces have VkImages (e.g. ID3DXRenderToSurface / **dynlight %d**).
        VkImage srcImg = src->parent_texture() ? src->parent_texture()->image() : src->image();
        VkImage dstImg = dst->parent_texture() ? dst->parent_texture()->image() : dst->image();
        VkFormat srcVkFmt = src->parent_texture() ? src->parent_texture()->vk_format() : src->vk_format();
        VkFormat dstVkFmt = dst->parent_texture() ? dst->parent_texture()->vk_format() : dst->vk_format();
        if (srcImg != VK_NULL_U64 && dstImg != VK_NULL_U64 && !src->is_dirty()) {
            if (srcImg == dstImg && src->mip_level() == dst->mip_level()) {
                dst->clear_dirty();
                return D3D_OK;
            }
            const bool useFrameCmd = frameActive_;
            VkCommandBuffer cmd = nullptr;
            if (useFrameCmd) {
                end_active_render_pass();
                cmd = frames_[frameIndex_].commandBuffer;
            } else {
                cmd = begin_one_time_commands();
            }
            if (cmd) {
                VkImageLayout srcOld = src->parent_texture() ? src->parent_texture()->layout() : src->layout();
                VkImageLayout dstOld = dst->parent_texture() ? dst->parent_texture()->layout() : dst->layout();
                transition_image_layout(cmd, srcImg, VK_IMAGE_ASPECT_COLOR_BIT, src->mip_level(), 1,
                                        srcOld, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
                transition_image_layout(cmd, dstImg, VK_IMAGE_ASPECT_COLOR_BIT, dst->mip_level(), 1,
                                        dstOld, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
                for (UINT i = 0; i < count; ++i) {
                    const RECT rawSr = (cRects == 0 || !pSourceRectsArray)
                        ? RECT{0, 0, static_cast<LONG>(sd.Width), static_cast<LONG>(sd.Height)}
                        : pSourceRectsArray[i];
                    const POINT rawDp = pDestPointsArray ? pDestPointsArray[i] : POINT{0, 0};
                    const LONG sx0 = (std::max)(static_cast<LONG>(0), (std::min)(rawSr.left, static_cast<LONG>(sd.Width)));
                    const LONG sy0 = (std::max)(static_cast<LONG>(0), (std::min)(rawSr.top, static_cast<LONG>(sd.Height)));
                    const LONG sx1 = (std::max)(sx0, (std::min)(rawSr.right, static_cast<LONG>(sd.Width)));
                    const LONG sy1 = (std::max)(sy0, (std::min)(rawSr.bottom, static_cast<LONG>(sd.Height)));
                    const LONG dx0 = (std::max)(static_cast<LONG>(0), (std::min)(rawDp.x, static_cast<LONG>(dd.Width)));
                    const LONG dy0 = (std::max)(static_cast<LONG>(0), (std::min)(rawDp.y, static_cast<LONG>(dd.Height)));
                    const LONG copyW = (std::min)(sx1 - sx0, static_cast<LONG>(dd.Width) - dx0);
                    const LONG copyH = (std::min)(sy1 - sy0, static_cast<LONG>(dd.Height) - dy0);
                    if (copyW <= 0 || copyH <= 0) continue;

                    if (srcVkFmt == dstVkFmt) {
                        VkImageCopy region{};
                        region.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, src->mip_level(), 0u, 1u};
                        region.srcOffset = {sx0, sy0, 0};
                        region.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, dst->mip_level(), 0u, 1u};
                        region.dstOffset = {dx0, dy0, 0};
                        region.extent = {static_cast<std::uint32_t>(copyW),
                                         static_cast<std::uint32_t>(copyH), 1u};
                        vk_.vkCmdCopyImage(cmd, srcImg, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                           dstImg, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
                    } else if (vk_.vkCmdBlitImage) {
                        VkImageBlit blit{};
                        blit.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, src->mip_level(), 0u, 1u};
                        blit.srcOffsets[0] = {sx0, sy0, 0};
                        blit.srcOffsets[1] = {sx0 + copyW, sy0 + copyH, 1};
                        blit.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, dst->mip_level(), 0u, 1u};
                        blit.dstOffsets[0] = {dx0, dy0, 0};
                        blit.dstOffsets[1] = {dx0 + copyW, dy0 + copyH, 1};
                        vk_.vkCmdBlitImage(cmd, srcImg, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                           dstImg, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                                           1, &blit, VK_FILTER_NEAREST);
                    }
                }
                transition_image_layout(cmd, srcImg, VK_IMAGE_ASPECT_COLOR_BIT, src->mip_level(), 1,
                                        VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                transition_image_layout(cmd, dstImg, VK_IMAGE_ASPECT_COLOR_BIT, dst->mip_level(), 1,
                                        VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                if (!useFrameCmd) {
                    end_one_time_commands(cmd);
                }
                src->set_layout(VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                dst->set_layout(VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                dst->clear_dirty();
                if (src->parent_texture()) src->parent_texture()->set_layout(VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                if (dst->parent_texture()) dst->parent_texture()->set_layout(VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                return D3D_OK;
            }
        }

        // CPU shadow-to-shadow copy + mark destination dirty for GPU upload.
        if (!src->allocate_cpu_shadow() || !dst->allocate_cpu_shadow()) return E_OUTOFMEMORY;
        const std::uint32_t srcPitch = surface_row_pitch(sd.Format, sd.Width);
        const std::uint32_t dstPitch = surface_row_pitch(dd.Format, dd.Width);
        const std::uint32_t bs = d3dfmt_block_size(sd.Format);
        const std::uint32_t bpp = d3dfmt_bpp(sd.Format);

        for (UINT i = 0; i < count; ++i) {
            const RECT sr = (cRects == 0 || !pSourceRectsArray)
                ? RECT{0, 0, static_cast<LONG>(sd.Width), static_cast<LONG>(sd.Height)}
                : pSourceRectsArray[i];
            const POINT dp = pDestPointsArray ? pDestPointsArray[i] : POINT{0, 0};
            const LONG w = (std::max)(static_cast<LONG>(0), sr.right - sr.left);
            const LONG h = (std::max)(static_cast<LONG>(0), sr.bottom - sr.top);
            if (w == 0 || h == 0) continue;

            if (bs != 0u) {
                const LONG rows = (std::max)(static_cast<LONG>(1), (h + 3) / 4);
                const std::size_t rowBytes = static_cast<std::size_t>((std::max)(static_cast<LONG>(1), (w + 3) / 4)) * bs;
                const std::size_t sxOff = static_cast<std::size_t>(sr.left / 4) * bs;
                const std::size_t dxOff = static_cast<std::size_t>(dp.x / 4) * bs;
                if (sxOff == 0u && dxOff == 0u && rowBytes == srcPitch && srcPitch == dstPitch) {
                    std::memcpy(dst->cpu_data() + static_cast<std::size_t>(dp.y / 4) * dstPitch,
                                src->cpu_data() + static_cast<std::size_t>(sr.top / 4) * srcPitch,
                                static_cast<std::size_t>(rows) * rowBytes);
                } else {
                    for (LONG r = 0; r < rows; ++r) {
                        std::memcpy(dst->cpu_data() + (dp.y / 4 + r) * dstPitch + dxOff,
                                    src->cpu_data() + (sr.top / 4 + r) * srcPitch + sxOff,
                                    rowBytes);
                    }
                }
            } else {
                const std::size_t rowBytes = static_cast<std::size_t>(w) * bpp;
                if (sr.left == 0 && dp.x == 0 && rowBytes == srcPitch && srcPitch == dstPitch) {
                    std::memcpy(dst->cpu_data() + static_cast<std::size_t>(dp.y) * dstPitch,
                                src->cpu_data() + static_cast<std::size_t>(sr.top) * srcPitch,
                                static_cast<std::size_t>(h) * rowBytes);
                } else {
                    for (LONG y = 0; y < h; ++y) {
                        std::memcpy(dst->cpu_data() + (dp.y + y) * dstPitch + dp.x * bpp,
                                    src->cpu_data() + (sr.top + y) * srcPitch + sr.left * bpp,
                                    rowBytes);
                    }
                }
            }
        }
        dst->mark_dirty();
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE UpdateTexture(void* pSourceTexture, void* pDestinationTexture) {
        auto* src = static_cast<VkTextureWrapper*>(pSourceTexture);
        auto* dst = static_cast<VkTextureWrapper*>(pDestinationTexture);
        if (!src || !dst) return D3DERR_INVALIDCALL;
        const UINT levels = (std::min)(src->level_count(), dst->level_count());
        for (UINT i = 0; i < levels; ++i) {
            CopyRects(src->surface(i), nullptr, 0, dst->surface(i), nullptr);
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetFrontBuffer(void*) { return D3D_OK; }

    // 0x7C..0xA4 Render targets, scene, clear, transforms, viewport
    virtual HRESULT STDMETHODCALLTYPE SetRenderTarget(void* pRenderTarget, void* pNewZStencil) {
        auto* rt = static_cast<VkSurfaceWrapper*>(pRenderTarget);
        auto* ds = static_cast<VkSurfaceWrapper*>(pNewZStencil);
        const bool rtChanged = (rt != nullptr && rt != activeRenderTarget_);
        const bool dsChanged = (ds != activeDepthStencil_);
        if (rtChanged || dsChanged) {
            end_active_render_pass();
        }
        if (rt) {
            if (rtChanged) {
                if (activeRenderTarget_) activeRenderTarget_->Release();
                activeRenderTarget_ = rt;
                activeRenderTarget_->AddRef();
            }
            viewport_.X = 0u;
            viewport_.Y = 0u;
            viewport_.Width = current_rt_width();
            viewport_.Height = current_rt_height();
            viewport_.MinZ = 0.0f;
            viewport_.MaxZ = 1.0f;
            viewportDirty_ = true;
            frameCbDirty_ = true;
        }
        if (dsChanged) {
            if (activeDepthStencil_) activeDepthStencil_->Release();
            activeDepthStencil_ = ds;
            if (activeDepthStencil_) activeDepthStencil_->AddRef();
        }
        if (activeDepthStencil_) {
            const D3DFORMAT fmt = activeDepthStencil_->desc().Format;
            const bool is16 = (fmt == D3DFMT_D16 || fmt == D3DFMT_D16_LOCKABLE || fmt == D3DFMT_D15S1);
            if (depthIs16Bit_ != is16) {
                depthIs16Bit_ = is16;
                dynStateDirty_ = true;
            }
        }
        if (rtChanged || dsChanged) {
            pipelineDirty_ = true;
            descSetDirty_ = true;
            boundTexPrepDirty_ = true;
            viewportDirty_ = true;
            dynStateDirty_ = true;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetRenderTarget(void** ppRenderTarget) {
        if (!ppRenderTarget) return D3DERR_INVALIDCALL;
        if (activeRenderTarget_) {
            activeRenderTarget_->AddRef();
            *ppRenderTarget = activeRenderTarget_;
            return D3D_OK;
        }
        return GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, ppRenderTarget);
    }
    virtual HRESULT STDMETHODCALLTYPE GetDepthStencilSurface(void** ppZStencilSurface) {
        if (!ppZStencilSurface) return D3DERR_INVALIDCALL;
        if (activeDepthStencil_) {
            activeDepthStencil_->AddRef();
            *ppZStencilSurface = activeDepthStencil_;
            return D3D_OK;
        }
        *ppZStencilSurface = nullptr;
        return D3DERR_NOTFOUND;
    }
    virtual HRESULT STDMETHODCALLTYPE BeginScene() {
        inScene_ = true;
        if (!frameActive_) begin_frame();
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE EndScene() {
        inScene_ = false;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE Clear(DWORD Count, const D3DRECT* pRects, DWORD Flags,
                                            D3DCOLOR Color, float Z, DWORD Stencil) {
        if (!frameActive_ && !begin_frame()) return D3D_OK;
        // Cockpit Z-clear hook: NR2003 clears Z between 3D world and 3D cockpit in
        // draw_primary_final (dxg_scene_scope.cpp:1358). Run XeGTAO (and once-per-frame
        // RT Reflections) on the world depth BEFORE it gets wiped, then reset 3D flags
        // so the cockpit pass also receives its own XeGTAO pass before 2D HUD.
        const bool isMainBackbuffer = (!activeRenderTarget_ || activeRenderTarget_->is_back_buffer());
        if (isMainBackbuffer && (Flags & D3DCLEAR_ZBUFFER) != 0u &&
            rendered3dThisFrame_ && !postFxDoneThisFrame_ &&
            Count == 0u &&
            (viewport_.Width == 0u || viewport_.Width >= swapchainExtent_.width / 2u) &&
            (viewport_.Height == 0u || viewport_.Height >= swapchainExtent_.height / 2u)) {
            if (modernOpts_.enableXeGTAO || (modernOpts_.enableRealtimeReflections && !rtReflectDoneThisFrame_)) {
                run_post_fx_passes(false);
                viewportDirty_ = true;
                dynStateDirty_ = true;
                descSetDirty_ = true;
            }
            rendered3dThisFrame_ = false;
            postFxDoneThisFrame_ = false;
            depthCopiedForSmokeThisFrame_ = false;
        }
        ensure_active_render_pass();
        if (!renderPassActive_) return D3D_OK;

        VkClearAttachment atts[2]{};
        std::uint32_t attCount = 0;
        if (Flags & D3DCLEAR_TARGET) {
            atts[attCount].aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            atts[attCount].colorAttachment = 0;
            unpack_d3dcolor(Color, atts[attCount].clearValue.color.float32);
            ++attCount;
        }
        if ((Flags & (D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL)) && activeDepthFormat_ != VK_FORMAT_UNDEFINED) {
            VkFlags mask = 0;
            if (Flags & D3DCLEAR_ZBUFFER) mask |= VK_IMAGE_ASPECT_DEPTH_BIT;
            if ((Flags & D3DCLEAR_STENCIL) && vk_format_has_stencil(activeDepthFormat_)) {
                mask |= VK_IMAGE_ASPECT_STENCIL_BIT;
            }
            if (mask != 0u) {
                atts[attCount].aspectMask = mask;
                atts[attCount].clearValue.depthStencil.depth = Z;
                atts[attCount].clearValue.depthStencil.stencil = Stencil;
                ++attCount;
            }
        }
        if (attCount == 0) return D3D_OK;

        const std::int32_t rtW = static_cast<std::int32_t>(current_rt_width());
        const std::int32_t rtH = static_cast<std::int32_t>(current_rt_height());
        auto clamp_clear_rect = [&](std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2, VkClearRect& out) -> bool {
            x1 = (std::max)(0, (std::min)(x1, rtW));
            y1 = (std::max)(0, (std::min)(y1, rtH));
            x2 = (std::max)(x1, (std::min)(x2, rtW));
            y2 = (std::max)(y1, (std::min)(y2, rtH));
            if (x2 <= x1 || y2 <= y1) return false;
            out.rect.offset = {x1, y1};
            out.rect.extent = {static_cast<std::uint32_t>(x2 - x1), static_cast<std::uint32_t>(y2 - y1)};
            out.baseArrayLayer = 0;
            out.layerCount = 1;
            return true;
        };

        VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;
        if (Count > 0 && pRects) {
            for (DWORD i = 0; i < Count; ++i) {
                VkClearRect cr{};
                if (clamp_clear_rect(pRects[i].x1, pRects[i].y1, pRects[i].x2, pRects[i].y2, cr)) {
                    vk_.vkCmdClearAttachments(cmd, attCount, atts, 1, &cr);
                }
            }
        } else {
            VkClearRect cr{};
            const std::int32_t vx = static_cast<std::int32_t>(viewport_.X);
            const std::int32_t vy = static_cast<std::int32_t>(viewport_.Y);
            const std::int32_t vw = static_cast<std::int32_t>(viewport_.Width > 0 ? viewport_.Width : current_rt_width());
            const std::int32_t vh = static_cast<std::int32_t>(viewport_.Height > 0 ? viewport_.Height : current_rt_height());
            if (clamp_clear_rect(vx, vy, vx + vw, vy + vh, cr)) {
                vk_.vkCmdClearAttachments(cmd, attCount, atts, 1, &cr);
            }
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) {
        if (!pMatrix) return D3DERR_INVALIDCALL;
        if (recordingStateBlock_) {
            if (State == D3DTS_WORLD) { recordingSnapshot_.hasWorld = true; std::memcpy(recordingSnapshot_.world, pMatrix, 16 * sizeof(float)); }
            else if (State == D3DTS_VIEW) { recordingSnapshot_.hasView = true; std::memcpy(recordingSnapshot_.view, pMatrix, 16 * sizeof(float)); }
            else if (State == D3DTS_PROJECTION) { recordingSnapshot_.hasProj = true; std::memcpy(recordingSnapshot_.proj, pMatrix, 16 * sizeof(float)); }
            return D3D_OK;
        }
        if (State == D3DTS_WORLD) {
            if (std::memcmp(matWorld_, pMatrix, 16 * sizeof(float)) != 0) {
                std::memcpy(matWorld_, pMatrix, 16 * sizeof(float));
                ffpMatricesDirty_ = true;
                frameCbDirty_ = true;
            }
        } else if (State == D3DTS_VIEW) {
            if (std::memcmp(matView_, pMatrix, 16 * sizeof(float)) != 0) {
                std::memcpy(matView_, pMatrix, 16 * sizeof(float));
                ffpMatricesDirty_ = true;
                viewProjDirty_ = true;
                frameCbDirty_ = true;
            }
        } else if (State == D3DTS_PROJECTION) {
            if (std::memcmp(matProj_, pMatrix, 16 * sizeof(float)) != 0) {
                std::memcpy(matProj_, pMatrix, 16 * sizeof(float));
                ffpMatricesDirty_ = true;
                viewProjDirty_ = true;
                frameCbDirty_ = true;
            }
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix) {
        if (!pMatrix) return D3DERR_INVALIDCALL;
        if (State == D3DTS_WORLD) std::memcpy(pMatrix, matWorld_, 16 * sizeof(float));
        else if (State == D3DTS_VIEW) std::memcpy(pMatrix, matView_, 16 * sizeof(float));
        else if (State == D3DTS_PROJECTION) std::memcpy(pMatrix, matProj_, 16 * sizeof(float));
        else mat4_identity(reinterpret_cast<float*>(pMatrix));
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE MultiplyTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) {
        if (!pMatrix) return D3DERR_INVALIDCALL;
        float lhs[16];
        std::memcpy(lhs, pMatrix, sizeof(lhs));
        if (State == D3DTS_WORLD) { mat4_mul(lhs, matWorld_, matWorld_); ffpMatricesDirty_ = true; frameCbDirty_ = true; }
        else if (State == D3DTS_VIEW) { mat4_mul(lhs, matView_, matView_); ffpMatricesDirty_ = true; viewProjDirty_ = true; frameCbDirty_ = true; }
        else if (State == D3DTS_PROJECTION) { mat4_mul(lhs, matProj_, matProj_); ffpMatricesDirty_ = true; viewProjDirty_ = true; frameCbDirty_ = true; }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetViewport(const D3DVIEWPORT9* pViewport) {
        if (!pViewport) return D3DERR_INVALIDCALL;
        if (recordingStateBlock_) {
            recordingSnapshot_.hasViewport = true;
            recordingSnapshot_.viewport = *pViewport;
            return D3D_OK;
        }
        if (std::memcmp(&viewport_, pViewport, sizeof(viewport_)) != 0) {
            viewport_ = *pViewport;
            viewportDirty_ = true;
            frameCbDirty_ = true;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetViewport(D3DVIEWPORT9* pViewport) {
        if (!pViewport) return D3DERR_INVALIDCALL;
        *pViewport = viewport_;
        return D3D_OK;
    }

    // 0xA8..0xCC Material, lights, clip planes, render states
    virtual HRESULT STDMETHODCALLTYPE SetMaterial(const D3DMATERIAL9* pMaterial) {
        if (pMaterial && std::memcmp(&material_, pMaterial, sizeof(material_)) != 0) {
            material_ = *pMaterial;
            lightCbDirty_ = true;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetMaterial(D3DMATERIAL9* pMaterial) {
        if (!pMaterial) return D3DERR_INVALIDCALL;
        *pMaterial = material_;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetLight(DWORD Index, const D3DLIGHT9* pLight) {
        if (Index < 8u && pLight && std::memcmp(&lights_[Index], pLight, sizeof(D3DLIGHT9)) != 0) {
            lights_[Index] = *pLight;
            lightCbDirty_ = true;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetLight(DWORD Index, D3DLIGHT9* pLight) {
        if (Index >= 8u || !pLight) return D3DERR_INVALIDCALL;
        *pLight = lights_[Index];
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE LightEnable(DWORD Index, BOOL Enable) {
        if (Index < 8u) {
            const bool en = (Enable != FALSE);
            if (lightEnabled_[Index] != en) {
                lightEnabled_[Index] = en;
                lightCbDirty_ = true;
            }
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetLightEnable(DWORD Index, BOOL* pEnable) {
        if (Index >= 8u || !pEnable) return D3DERR_INVALIDCALL;
        *pEnable = lightEnabled_[Index] ? TRUE : FALSE;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetClipPlane(DWORD Index, const float* pPlane) {
        if (Index < 6u && pPlane) std::memcpy(clipPlanes_[Index], pPlane, 4 * sizeof(float));
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetClipPlane(DWORD Index, float* pPlane) {
        if (Index >= 6u || !pPlane) return D3DERR_INVALIDCALL;
        std::memcpy(pPlane, clipPlanes_[Index], 4 * sizeof(float));
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetRenderState(DWORD State, DWORD Value) {
        if (State < 256u) {
            if (recordingStateBlock_) {
                recordingSnapshot_.hasRs[State] = true;
                recordingSnapshot_.renderStates[State] = Value;
            } else {
                if (renderStates_[State] == Value) return D3D_OK;
                renderStates_[State] = Value;
                switch (State) {
                case D3DRS_ALPHABLENDENABLE:
                case D3DRS_ZENABLE:
                case D3DRS_ZWRITEENABLE:
                case D3DRS_SRCBLEND:
                case D3DRS_DESTBLEND:
                    shaderDirty_ = true;
                    pipelineDirty_ = true;
                    break;
                case D3DRS_CULLMODE:
                case D3DRS_FILLMODE:
                case D3DRS_BLENDOP:
                case D3DRS_COLORWRITEENABLE:
                case D3DRS_ZFUNC:
                case D3DRS_STENCILENABLE:
                case D3DRS_STENCILFAIL:
                case D3DRS_STENCILZFAIL:
                case D3DRS_STENCILPASS:
                case D3DRS_STENCILFUNC:
                case D3DRS_STENCILMASK:
                case D3DRS_STENCILWRITEMASK:
                    pipelineDirty_ = true;
                    break;
                case D3DRS_FOGENABLE:
                case D3DRS_FOGCOLOR:
                case D3DRS_FOGTABLEMODE:
                case D3DRS_FOGSTART:
                case D3DRS_FOGEND:
                case D3DRS_FOGDENSITY:
                case D3DRS_FOGVERTEXMODE:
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
                    dynStateDirty_ = true;
                    break;
                case 47: // D3DRS_ZBIAS
                case D3DRS_STENCILREF:
                    dynStateDirty_ = true;
                    break;
                default:
                    break;
                }
            }
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetRenderState(DWORD State, DWORD* pValue) {
        if (!pValue) return D3DERR_INVALIDCALL;
        *pValue = (State < 256u) ? renderStates_[State] : 0u;
        return D3D_OK;
    }

    // 0xD0..0xE4 State blocks
    virtual HRESULT STDMETHODCALLTYPE BeginStateBlock() {
        recordingStateBlock_ = true;
        recordingSnapshot_ = VkStateSnapshot{};
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE EndStateBlock(DWORD* pToken) {
        if (!pToken) return D3DERR_INVALIDCALL;
        recordingStateBlock_ = false;
        recordingSnapshot_.valid = true;
        *pToken = alloc_state_block(recordingSnapshot_);
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE ApplyStateBlock(DWORD Token) {
        if (Token == 0 || Token > stateBlocks_.size() || !stateBlocks_[Token - 1].valid) {
            return D3DERR_INVALIDCALL;
        }
        apply_snapshot(stateBlocks_[Token - 1]);
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE CaptureStateBlock(DWORD Token) {
        if (Token == 0 || Token > stateBlocks_.size() || !stateBlocks_[Token - 1].valid) {
            return D3DERR_INVALIDCALL;
        }
        capture_snapshot(stateBlocks_[Token - 1]);
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE DeleteStateBlock(DWORD Token) {
        if (Token > 0 && Token <= stateBlocks_.size()) {
            stateBlocks_[Token - 1].valid = false;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateStateBlock(D3DSTATEBLOCKTYPE Type, DWORD* pToken) {
        if (!pToken) return D3DERR_INVALIDCALL;
        VkStateSnapshot snap{};
        const bool all = (Type == D3DSBT_ALL);
        const bool pixel = all || (Type == D3DSBT_PIXELSTATE);
        const bool vertex = all || (Type == D3DSBT_VERTEXSTATE);
        if (all || pixel || vertex) {
            for (std::uint32_t i = 0; i < 256u; ++i) snap.hasRs[i] = true;
        }
        if (pixel) {
            for (std::uint32_t s = 0; s < kMaxTexStages; ++s) {
                for (std::uint32_t t = 0; t < 32u; ++t) snap.hasTss[s][t] = true;
            }
            snap.hasPs = true;
        }
        if (vertex) {
            snap.hasVs = true;
        }
        if (all) {
            snap.hasWorld = snap.hasView = snap.hasProj = snap.hasViewport = true;
        }
        capture_snapshot(snap);
        snap.valid = true;
        *pToken = alloc_state_block(snap);
        return D3D_OK;
    }

    // 0xE8..0x114 Clip status, textures, texture stage/sampler states, validate, palettes
    virtual HRESULT STDMETHODCALLTYPE SetClipStatus(const D3DCLIPSTATUS9* pClipStatus) {
        if (pClipStatus) clipStatus_ = *pClipStatus;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetClipStatus(D3DCLIPSTATUS9* pClipStatus) {
        if (!pClipStatus) return D3DERR_INVALIDCALL;
        *pClipStatus = clipStatus_;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetTexture(DWORD Stage, void** ppTexture) {
        if (!ppTexture) return D3DERR_INVALIDCALL;
        *ppTexture = nullptr;
        if (Stage < kMaxTexStages && boundTextures_[Stage]) {
            boundTextures_[Stage]->AddRef();
            *ppTexture = boundTextures_[Stage];
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetTexture(DWORD Stage, void* pTexture) {
        if (Stage >= kMaxTexStages) return D3D_OK;
        auto* tex = static_cast<VkTextureWrapper*>(pTexture);
        if (tex == boundTextures_[Stage]) return D3D_OK;
        if (boundTextures_[Stage]) boundTextures_[Stage]->Release();
        boundTextures_[Stage] = tex;
        if (boundTextures_[Stage]) boundTextures_[Stage]->AddRef();
        descSetDirty_ = true;
        boundTexPrepDirty_ = true;
        if (Stage <= 1u) lightCbDirty_ = true;
        if (Stage == 0u && modernOpts_.enableVolumetricSmoke) shaderDirty_ = true;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetTextureStageState(DWORD Stage, DWORD Type, DWORD* pValue) {
        if (!pValue) return D3DERR_INVALIDCALL;
        *pValue = (Stage < kMaxTexStages && Type < 32u) ? tss_[Stage][Type] : 0u;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetTextureStageState(DWORD Stage, DWORD Type, DWORD Value) {
        if (Stage < kMaxTexStages && Type < 32u) {
            if (recordingStateBlock_) {
                recordingSnapshot_.hasTss[Stage][Type] = true;
                recordingSnapshot_.tss[Stage][Type] = Value;
            } else {
                if (tss_[Stage][Type] != Value) {
                    tss_[Stage][Type] = Value;
                    switch (Type) {
                    case 13u: // ADDRESSU
                    case 14u: // ADDRESSV
                    case 16u: // MAGFILTER
                    case 17u: // MINFILTER
                    case 18u: // MIPFILTER
                    case 21u: // MAXANISOTROPY
                        stageSamplerDirty_[Stage] = true;
                        descSetDirty_ = true;
                        break;
                    case 11u: // TEXCOORDINDEX
                        if (Stage <= 1u) layoutDirty_ = true;
                        break;
                    case D3DTSS_COLOROP:
                        if (Stage == 0u) shaderDirty_ = true;
                        if (Stage <= 1u) lightCbDirty_ = true;
                        break;
                    case D3DTSS_COLORARG1:
                    case D3DTSS_COLORARG2:
                    case D3DTSS_ALPHAOP:
                    case D3DTSS_ALPHAARG1:
                    case D3DTSS_ALPHAARG2:
                        if (Stage <= 1u) lightCbDirty_ = true;
                        break;
                    case D3DTSS_BUMPENVMAT00:
                    case D3DTSS_BUMPENVMAT01:
                    case D3DTSS_BUMPENVMAT10:
                    case D3DTSS_BUMPENVMAT11:
                    case D3DTSS_BUMPENVLSCALE:
                    case D3DTSS_BUMPENVLOFFSET:
                        if (Stage == 0u) effectCbDirty_ = true;
                        break;
                    default:
                        break;
                    }
                }
            }
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE ValidateDevice(DWORD* pNumPasses) {
        if (pNumPasses) *pNumPasses = 1u;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetInfo(DWORD, void*, DWORD) { return S_FALSE; }
    virtual HRESULT STDMETHODCALLTYPE SetPaletteEntries(UINT, const PALETTEENTRY*) { return D3D_OK; }
    virtual HRESULT STDMETHODCALLTYPE GetPaletteEntries(UINT, PALETTEENTRY*) { return D3D_OK; }
    virtual HRESULT STDMETHODCALLTYPE SetCurrentTexturePalette(UINT) { return D3D_OK; }
    virtual HRESULT STDMETHODCALLTYPE GetCurrentTexturePalette(UINT* pPaletteNumber) {
        if (pPaletteNumber) *pPaletteNumber = 0;
        return D3D_OK;
    }

    // 0x118..0x128 Draw calls
    virtual HRESULT STDMETHODCALLTYPE DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount) {
        if (PrimitiveCount == 0 || !boundStreams_[0]) return D3D_OK;
        const std::uint32_t vtxCount = prim_to_vertex_count(PrimitiveType, PrimitiveCount);
        VkDeviceSize neededDynGeo = 0;
        for (std::uint32_t s = 0, m = boundStreamMask_; m != 0u; ++s, m >>= 1u) {
            if ((m & 1u) == 0u) continue;
            auto* vb = boundStreams_[s];
            if (!vb || !vb->needs_dyn_snapshot()) continue;
            const std::uint32_t stride = boundStreamStrides_[s] > 0 ? boundStreamStrides_[s] : 32u;
            neededDynGeo += static_cast<VkDeviceSize>(vtxCount) * stride + 32u;
        }
        std::uint32_t usedStreams = 1u;
        if (!prepare_draw(PrimitiveType, boundStreamStrides_[0], neededDynGeo, &usedStreams)) return D3D_OK;
        VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;
        VkBuffer dynBuf = frames_[frameIndex_].dynGeoBuffer;

        bool anyDynamic = false;
        for (std::uint32_t s = 0, m = usedStreams & boundStreamMask_; m != 0u; ++s, m >>= 1u) {
            if ((m & 1u) != 0u && boundStreams_[s] && boundStreams_[s]->needs_dyn_snapshot()) {
                anyDynamic = true;
                break;
            }
        }

        std::uint32_t firstVertex = StartVertex;
        for (std::uint32_t s = 0, m = usedStreams; m != 0u; ++s, m >>= 1u) {
            if ((m & 1u) == 0u) continue;
            auto* vb = boundStreams_[s];
            if (!vb) continue;
            const std::uint32_t stride = boundStreamStrides_[s] > 0 ? boundStreamStrides_[s] : 32u;
            if (anyDynamic && vb->needs_dyn_snapshot()) {
                const VkDeviceSize byteOff = static_cast<VkDeviceSize>(StartVertex) * stride;
                const VkDeviceSize needBytes = static_cast<VkDeviceSize>(vtxCount) * stride;
                if (byteOff >= vb->size() || !vb->cpu_bytes()) {
                    if (s == 0u) return D3D_OK;
                    if (defaultAttrBuffer_ != VK_NULL_U64) {
                        bind_vertex_buffer_cached(cmd, s, defaultAttrBuffer_, 0u);
                    }
                    continue;
                }
                const VkDeviceSize copyBytes = (std::min)(needBytes, static_cast<VkDeviceSize>(vb->size()) - byteOff);
                VkDeviceSize dstOff = 0;
                if (!vb->try_reuse_snapshot(dynGeoEpoch_, byteOff, copyBytes, dstOff)) {
                    void* dst = alloc_dyn_geo(copyBytes, 16, dstOff);
                    if (!dst) return D3D_OK;
                    std::memcpy(dst, vb->cpu_bytes() + byteOff, static_cast<std::size_t>(copyBytes));
                    vb->record_snapshot(dynGeoEpoch_, byteOff, copyBytes, dstOff);
                }
                bind_vertex_buffer_cached(cmd, s, dynBuf, dstOff);
                firstVertex = 0;
            } else if (vb->buffer() != VK_NULL_U64) {
                const VkDeviceSize off = anyDynamic ? (static_cast<VkDeviceSize>(StartVertex) * stride) : 0u;
                if (off >= vb->size()) {
                    if (s == 0u) return D3D_OK;
                    if (defaultAttrBuffer_ != VK_NULL_U64) {
                        bind_vertex_buffer_cached(cmd, s, defaultAttrBuffer_, 0u);
                    }
                    continue;
                }
                bind_vertex_buffer_cached(cmd, s, vb->buffer(), off);
                vb->mark_drawn(frameCounter_);
                if (anyDynamic) firstVertex = 0;
            }
        }
        if (defaultAttrBuffer_ != VK_NULL_U64) {
            bind_vertex_buffer_cached(cmd, kDefaultAttrBinding, defaultAttrBuffer_, 0u);
        }
        vk_.vkCmdDraw(cmd, vtxCount, 1, firstVertex, 0);
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE DrawIndexedPrimitive(D3DPRIMITIVETYPE Type, UINT MinIndex, UINT NumVertices,
                                                           UINT startIndex, UINT primCount) {
        if (primCount == 0 || !boundStreams_[0] || !boundIndexBuffer_) return D3D_OK;
        const std::uint32_t idxCount = prim_to_vertex_count(Type, primCount);
        const std::uint32_t idxElemSize = (boundIndexBuffer_->index_type() == VK_INDEX_TYPE_UINT32) ? 4u : 2u;

        // Pre-compute dynamic vertex/index slice bounds so we reserve exact dynGeoBuffer
        // headroom BEFORE prepare_draw() enters the render pass or binds pipeline state.
        bool anyDynamicVb = false;
        for (std::uint32_t s = 0, m = boundStreamMask_; m != 0u; ++s, m >>= 1u) {
            if ((m & 1u) != 0u && boundStreams_[s] && boundStreams_[s]->needs_dyn_snapshot()) {
                anyDynamicVb = true;
                break;
            }
        }

        std::uint32_t dynVertStart = 0u;
        std::uint32_t dynVertCount = 0u;
        bool useSlice = false;
        std::int32_t vertexOffset = baseVertexIndex_;
        if (anyDynamicVb && boundStreams_[0]) {
            const std::uint32_t stride0 = boundStreamStrides_[0] > 0 ? boundStreamStrides_[0] : 32u;
            const std::uint32_t maxVertsInVb = boundStreams_[0]->size() / stride0;
            if (maxVertsInVb == 0u) return D3D_OK;
            const std::int64_t startVtx64 =
                static_cast<std::int64_t>(baseVertexIndex_) + static_cast<std::int64_t>(MinIndex);
            if (NumVertices > 0u && startVtx64 >= 0) {
                const std::uint32_t firstV = static_cast<std::uint32_t>(startVtx64);
                if (firstV >= maxVertsInVb) return D3D_OK;
                dynVertStart = firstV;
                dynVertCount = (std::min)(static_cast<std::uint32_t>(NumVertices), maxVertsInVb - firstV);
                vertexOffset = -static_cast<std::int32_t>(MinIndex);
                useSlice = true;
            } else if (boundIndexBuffer_->cpu_bytes() && idxCount > 0u) {
                const VkDeviceSize ibByteOff = static_cast<VkDeviceSize>(startIndex) * idxElemSize;
                if (ibByteOff < boundIndexBuffer_->size()) {
                    const std::uint8_t* srcIdxBase = boundIndexBuffer_->cpu_bytes() + ibByteOff;
                    const std::uint32_t availIdx =
                        static_cast<std::uint32_t>((boundIndexBuffer_->size() - ibByteOff) / idxElemSize);
                    const std::uint32_t scanCount = (std::min)(idxCount, availIdx);
                    std::uint32_t minIdx = 0xFFFFFFFFu;
                    std::uint32_t maxIdx = 0u;
                    for (std::uint32_t i = 0; i < scanCount; ++i) {
                        std::uint32_t idx = 0u;
                        if (idxElemSize == 4u) {
                            std::memcpy(&idx, srcIdxBase + static_cast<std::size_t>(i) * 4u, 4u);
                        } else {
                            std::uint16_t idx16 = 0u;
                            std::memcpy(&idx16, srcIdxBase + static_cast<std::size_t>(i) * 2u, 2u);
                            idx = idx16;
                        }
                        if (idx < minIdx) minIdx = idx;
                        if (idx > maxIdx) maxIdx = idx;
                    }
                    if (minIdx <= maxIdx) {
                        const std::int32_t firstV = (std::max)(0, baseVertexIndex_ + static_cast<std::int32_t>(minIdx));
                        const std::int32_t lastV = (std::min)(static_cast<std::int32_t>(maxVertsInVb) - 1,
                                                              baseVertexIndex_ + static_cast<std::int32_t>(maxIdx));
                        if (lastV < firstV) return D3D_OK;
                        dynVertStart = static_cast<std::uint32_t>(firstV);
                        dynVertCount = static_cast<std::uint32_t>(lastV - firstV + 1);
                        vertexOffset = baseVertexIndex_ - static_cast<std::int32_t>(dynVertStart);
                        useSlice = true;
                    }
                }
            }
        }

        VkDeviceSize neededDynGeo = 0;
        if (boundIndexBuffer_->needs_dyn_snapshot()) {
            neededDynGeo += static_cast<VkDeviceSize>(idxCount) * idxElemSize + 32u;
        }
        if (anyDynamicVb) {
            for (std::uint32_t s = 0, m = boundStreamMask_; m != 0u; ++s, m >>= 1u) {
                if ((m & 1u) == 0u) continue;
                auto* vb = boundStreams_[s];
                if (!vb || !vb->needs_dyn_snapshot()) continue;
                const std::uint32_t stride = boundStreamStrides_[s] > 0 ? boundStreamStrides_[s] : 32u;
                const VkDeviceSize vbNeed = useSlice
                    ? static_cast<VkDeviceSize>(dynVertCount) * stride
                    : static_cast<VkDeviceSize>(vb->size());
                neededDynGeo += vbNeed + 32u;
            }
        }

        std::uint32_t usedStreams = 1u;
        if (!prepare_draw(Type, boundStreamStrides_[0], neededDynGeo, &usedStreams)) return D3D_OK;
        VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;
        VkBuffer dynBuf = frames_[frameIndex_].dynGeoBuffer;

        // Bind index buffer (snapshot exact drawn slice if dynamic or modified in-frame).
        std::uint32_t firstIndex = startIndex;
        if (boundIndexBuffer_->needs_dyn_snapshot()) {
            const VkDeviceSize ibByteOff = static_cast<VkDeviceSize>(startIndex) * idxElemSize;
            const VkDeviceSize ibNeed = static_cast<VkDeviceSize>(idxCount) * idxElemSize;
            if (ibByteOff >= boundIndexBuffer_->size() || !boundIndexBuffer_->cpu_bytes()) return D3D_OK;
            const VkDeviceSize ibCopy = (std::min)(ibNeed, static_cast<VkDeviceSize>(boundIndexBuffer_->size()) - ibByteOff);
            VkDeviceSize dstIbOff = 0;
            if (!boundIndexBuffer_->try_reuse_snapshot(dynGeoEpoch_, ibByteOff, ibCopy, dstIbOff)) {
                void* ibDst = alloc_dyn_geo(ibCopy, 4, dstIbOff);
                if (!ibDst) return D3D_OK;
                std::memcpy(ibDst, boundIndexBuffer_->cpu_bytes() + ibByteOff, static_cast<std::size_t>(ibCopy));
                boundIndexBuffer_->record_snapshot(dynGeoEpoch_, ibByteOff, ibCopy, dstIbOff);
            }
            bind_index_buffer_cached(cmd, dynBuf, dstIbOff, boundIndexBuffer_->index_type());
            firstIndex = 0;
        } else if (boundIndexBuffer_->buffer() != VK_NULL_U64) {
            bind_index_buffer_cached(cmd, boundIndexBuffer_->buffer(), 0, boundIndexBuffer_->index_type());
            boundIndexBuffer_->mark_drawn(frameCounter_);
        } else {
            return D3D_OK;
        }

        // Check whether any ACTUALLY used stream is dynamic; if none are, bind static buffers directly.
        bool activeDynamicVb = false;
        for (std::uint32_t s = 0, m = usedStreams & boundStreamMask_; m != 0u; ++s, m >>= 1u) {
            if ((m & 1u) != 0u && boundStreams_[s] && boundStreams_[s]->needs_dyn_snapshot()) {
                activeDynamicVb = true;
                break;
            }
        }
        const bool canSlice = activeDynamicVb && useSlice;
        const std::int32_t finalVertexOffset = canSlice ? vertexOffset : baseVertexIndex_;

        for (std::uint32_t s = 0, m = usedStreams; m != 0u; ++s, m >>= 1u) {
            if ((m & 1u) == 0u) continue;
            auto* vb = boundStreams_[s];
            if (!vb) continue;
            const std::uint32_t stride = boundStreamStrides_[s] > 0 ? boundStreamStrides_[s] : 32u;
            if (vb->needs_dyn_snapshot()) {
                if (!vb->cpu_bytes() || vb->size() == 0) {
                    if (s == 0u) return D3D_OK;
                    if (defaultAttrBuffer_ != VK_NULL_U64) {
                        bind_vertex_buffer_cached(cmd, s, defaultAttrBuffer_, 0u);
                    }
                    continue;
                }
                const VkDeviceSize srcByteOff = canSlice ? (static_cast<VkDeviceSize>(dynVertStart) * stride) : 0u;
                if (srcByteOff >= vb->size()) {
                    if (s == 0u) return D3D_OK;
                    if (defaultAttrBuffer_ != VK_NULL_U64) {
                        bind_vertex_buffer_cached(cmd, s, defaultAttrBuffer_, 0u);
                    }
                    continue;
                }
                const VkDeviceSize avail = static_cast<VkDeviceSize>(vb->size()) - srcByteOff;
                const VkDeviceSize copyBytes = canSlice
                    ? (std::min)(static_cast<VkDeviceSize>(dynVertCount) * stride, avail)
                    : static_cast<VkDeviceSize>(vb->size());
                VkDeviceSize dstVbOff = 0;
                if (!vb->try_reuse_snapshot(dynGeoEpoch_, srcByteOff, copyBytes, dstVbOff)) {
                    void* vbDst = alloc_dyn_geo(copyBytes, 16, dstVbOff);
                    if (!vbDst) return D3D_OK;
                    std::memcpy(vbDst, vb->cpu_bytes() + srcByteOff, static_cast<std::size_t>(copyBytes));
                    vb->record_snapshot(dynGeoEpoch_, srcByteOff, copyBytes, dstVbOff);
                }
                bind_vertex_buffer_cached(cmd, s, dynBuf, dstVbOff);
            } else if (vb->buffer() != VK_NULL_U64) {
                const VkDeviceSize off = canSlice ? (static_cast<VkDeviceSize>(dynVertStart) * stride) : 0u;
                if (off >= vb->size()) {
                    if (s == 0u) return D3D_OK;
                    if (defaultAttrBuffer_ != VK_NULL_U64) {
                        bind_vertex_buffer_cached(cmd, s, defaultAttrBuffer_, 0u);
                    }
                    continue;
                }
                bind_vertex_buffer_cached(cmd, s, vb->buffer(), off);
                vb->mark_drawn(frameCounter_);
            }
        }
        if (defaultAttrBuffer_ != VK_NULL_U64) {
            bind_vertex_buffer_cached(cmd, kDefaultAttrBinding, defaultAttrBuffer_, 0u);
        }
        vk_.vkCmdDrawIndexed(cmd, idxCount, 1, firstIndex, finalVertexOffset, 0);
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount,
                                                      const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) {
        if (PrimitiveCount == 0 || !pVertexStreamZeroData || VertexStreamZeroStride == 0) return D3D_OK;
        const std::uint32_t vtxCount = prim_to_vertex_count(PrimitiveType, PrimitiveCount);
        const VkDeviceSize vbBytes = static_cast<VkDeviceSize>(vtxCount) * VertexStreamZeroStride;
        if (!prepare_draw(PrimitiveType, VertexStreamZeroStride, vbBytes + 32u)) return D3D_OK;

        VkDeviceSize vbOff = 0;
        void* dst = alloc_dyn_geo(vbBytes, 16, vbOff);
        if (!dst) return D3D_OK;
        std::memcpy(dst, pVertexStreamZeroData, static_cast<std::size_t>(vbBytes));

        VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;
        VkBuffer vb = frames_[frameIndex_].dynGeoBuffer;
        bind_vertex_buffer_cached(cmd, 0, vb, vbOff);
        if (defaultAttrBuffer_ != VK_NULL_U64) {
            bind_vertex_buffer_cached(cmd, kDefaultAttrBinding, defaultAttrBuffer_, 0u);
        }
        vk_.vkCmdDraw(cmd, vtxCount, 1, 0, 0);
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex,
                                                             UINT NumVertexIndices, UINT PrimitiveCount,
                                                             const void* pIndexData, D3DFORMAT IndexDataFormat,
                                                             const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) {
        if (PrimitiveCount == 0 || !pIndexData || !pVertexStreamZeroData || VertexStreamZeroStride == 0) return D3D_OK;
        const std::uint32_t idxCount = prim_to_vertex_count(PrimitiveType, PrimitiveCount);
        const std::uint32_t idxElemSize = (IndexDataFormat == D3DFMT_INDEX32) ? 4u : 2u;
        const VkDeviceSize vbBytes = static_cast<VkDeviceSize>(MinVertexIndex + NumVertexIndices) * VertexStreamZeroStride;
        const VkDeviceSize ibBytes = static_cast<VkDeviceSize>(idxCount) * idxElemSize;
        if (!prepare_draw(PrimitiveType, VertexStreamZeroStride, vbBytes + ibBytes + 64u)) return D3D_OK;

        VkDeviceSize vbOff = 0, ibOff = 0;
        void* vbDst = alloc_dyn_geo(vbBytes, 16, vbOff);
        void* ibDst = alloc_dyn_geo(ibBytes, 4, ibOff);
        if (!vbDst || !ibDst) return D3D_OK;
        std::memcpy(vbDst, pVertexStreamZeroData, static_cast<std::size_t>(vbBytes));
        std::memcpy(ibDst, pIndexData, static_cast<std::size_t>(ibBytes));

        VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;
        VkBuffer buf = frames_[frameIndex_].dynGeoBuffer;
        bind_vertex_buffer_cached(cmd, 0, buf, vbOff);
        if (defaultAttrBuffer_ != VK_NULL_U64) {
            bind_vertex_buffer_cached(cmd, kDefaultAttrBinding, defaultAttrBuffer_, 0u);
        }
        bind_index_buffer_cached(cmd, buf, ibOff,
                                 (IndexDataFormat == D3DFMT_INDEX32) ? VK_INDEX_TYPE_UINT32 : VK_INDEX_TYPE_UINT16);
        vk_.vkCmdDrawIndexed(cmd, idxCount, 1, 0, 0, 0);
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE ProcessVertices(UINT, UINT, UINT, void*, DWORD) { return D3D_OK; }

    // 0x12C..0x148 Vertex shaders & FVFs
    virtual HRESULT STDMETHODCALLTYPE CreateVertexShader(const DWORD* pDeclaration, const DWORD* pFunction,
                                                         DWORD* pHandle, DWORD) {
        if (!pDeclaration || !pHandle) return D3DERR_INVALIDCALL;
        VkCustomVertexShader entry{};
        parse_d3d8_vs_decl(pDeclaration, pFunction, entry);
        const DWORD slot = alloc_vertex_shader(entry);
        *pHandle = (slot << 1) | 1u;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetVertexShader(DWORD Handle) {
        if (recordingStateBlock_) {
            recordingSnapshot_.hasVs = true;
            recordingSnapshot_.currentVertexShader = Handle;
        } else if (currentVertexShader_ != Handle) {
            currentVertexShader_ = Handle;
            shaderDirty_ = true;
            layoutDirty_ = true;
            pipelineDirty_ = true;
            frameCbDirty_ = true;
            lightCbDirty_ = true;
            effectCbDirty_ = true;
            dynLightCbDirty_ = true;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShader(DWORD* pHandle) {
        if (!pHandle) return D3DERR_INVALIDCALL;
        *pHandle = currentVertexShader_;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE DeleteVertexShader(DWORD Handle) {
        if ((Handle & 1u) == 0u) return D3D_OK;
        const DWORD slot = Handle >> 1;
        if (slot > 0 && slot <= vertexShaders_.size()) {
            vertexShaders_[slot - 1].active = false;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetVertexShaderConstant(DWORD Register, const void* pConstantData, DWORD ConstantCount) {
        if (!pConstantData) return D3DERR_INVALIDCALL;
        if (Register >= 96u || ConstantCount == 0u) return D3D_OK;
        const DWORD count = (std::min)(ConstantCount, 96u - Register);
        const std::size_t bytes = static_cast<std::size_t>(count) * 4u * sizeof(float);
        if (std::memcmp(vsConstants_[Register], pConstantData, bytes) != 0) {
            std::memcpy(vsConstants_[Register], pConstantData, bytes);
            const DWORD end = Register + count;
            if (Register < 25u) frameCbDirty_ = true;
            if (Register < 19u && end > 4u) lightCbDirty_ = true;
            if ((Register < 25u && end > 9u) || (Register <= 60u && end > 60u)) effectCbDirty_ = true;
            if (Register < 38u && end > 8u) dynLightCbDirty_ = true;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderConstant(DWORD Register, void* pConstantData, DWORD ConstantCount) {
        if (!pConstantData) return D3DERR_INVALIDCALL;
        auto* dst = static_cast<float*>(pConstantData);
        for (DWORD i = 0; i < ConstantCount && (Register + i) < 96u; ++i) {
            std::memcpy(dst + i * 4, vsConstants_[Register + i], 4 * sizeof(float));
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderDeclaration(DWORD, void*, DWORD*) { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderFunction(DWORD, void*, DWORD*) { return E_NOTIMPL; }

    // 0x14C..0x158 Stream sources & indices
    virtual HRESULT STDMETHODCALLTYPE SetStreamSource(UINT StreamNumber, void* pStreamData, UINT Stride) {
        if (StreamNumber >= kMaxStreams) return D3D_OK;
        auto* vb = static_cast<VkVertexBufferWrapper*>(pStreamData);
        if (vb != boundStreams_[StreamNumber]) {
            const bool wasBound = (boundStreams_[StreamNumber] != nullptr);
            const bool nowBound = (vb != nullptr);
            if (boundStreams_[StreamNumber]) boundStreams_[StreamNumber]->Release();
            boundStreams_[StreamNumber] = vb;
            if (boundStreams_[StreamNumber]) boundStreams_[StreamNumber]->AddRef();
            if (wasBound != nowBound) {
                if (nowBound) boundStreamMask_ |= (1u << StreamNumber);
                else boundStreamMask_ &= ~(1u << StreamNumber);
                if (StreamNumber > 0u) layoutDirty_ = true;
            }
        }
        if (boundStreamStrides_[StreamNumber] != Stride) {
            boundStreamStrides_[StreamNumber] = Stride;
            layoutDirty_ = true;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetStreamSource(UINT StreamNumber, void** ppStreamData, UINT* pStride) {
        if (!ppStreamData) return D3DERR_INVALIDCALL;
        *ppStreamData = nullptr;
        if (StreamNumber < kMaxStreams) {
            if (boundStreams_[StreamNumber]) {
                boundStreams_[StreamNumber]->AddRef();
                *ppStreamData = boundStreams_[StreamNumber];
            }
            if (pStride) *pStride = boundStreamStrides_[StreamNumber];
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetIndices(void* pIndexData, UINT BaseVertexIndex) {
        baseVertexIndex_ = static_cast<std::int32_t>(BaseVertexIndex);
        auto* ib = static_cast<VkIndexBufferWrapper*>(pIndexData);
        if (ib != boundIndexBuffer_) {
            if (boundIndexBuffer_) boundIndexBuffer_->Release();
            boundIndexBuffer_ = ib;
            if (boundIndexBuffer_) boundIndexBuffer_->AddRef();
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetIndices(void** ppIndexData, UINT* pBaseVertexIndex) {
        if (pBaseVertexIndex) *pBaseVertexIndex = static_cast<UINT>(baseVertexIndex_);
        if (!ppIndexData) return D3DERR_INVALIDCALL;
        *ppIndexData = nullptr;
        if (boundIndexBuffer_) {
            boundIndexBuffer_->AddRef();
            *ppIndexData = boundIndexBuffer_;
        }
        return D3D_OK;
    }

    // 0x15C..0x174 Pixel shaders
    virtual HRESULT STDMETHODCALLTYPE CreatePixelShader(const DWORD*, DWORD* pHandle) {
        if (!pHandle) return D3DERR_INVALIDCALL;
        VkCustomPixelShader entry{};
        entry.active = true;
        entry.mappedPs = ShaderId::CarMegaPS;
        *pHandle = alloc_pixel_shader(entry);
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetPixelShader(DWORD Handle) {
        if (recordingStateBlock_) {
            recordingSnapshot_.hasPs = true;
            recordingSnapshot_.currentPixelShader = Handle;
        } else if (currentPixelShader_ != Handle) {
            currentPixelShader_ = Handle;
            shaderDirty_ = true;
            pipelineDirty_ = true;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetPixelShader(DWORD* pHandle) {
        if (!pHandle) return D3DERR_INVALIDCALL;
        *pHandle = currentPixelShader_;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE DeletePixelShader(DWORD Handle) {
        if (Handle > 0 && Handle <= pixelShaders_.size()) {
            pixelShaders_[Handle - 1].active = false;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetPixelShaderConstant(DWORD Register, const void* pConstantData, DWORD ConstantCount) {
        if (!pConstantData) return D3DERR_INVALIDCALL;
        const auto* src = static_cast<const float*>(pConstantData);
        for (DWORD i = 0; i < ConstantCount && (Register + i) < 16u; ++i) {
            std::memcpy(psConstants_[Register + i], src + i * 4, 4 * sizeof(float));
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetPixelShaderConstant(DWORD Register, void* pConstantData, DWORD ConstantCount) {
        if (!pConstantData) return D3DERR_INVALIDCALL;
        auto* dst = static_cast<float*>(pConstantData);
        for (DWORD i = 0; i < ConstantCount && (Register + i) < 16u; ++i) {
            std::memcpy(dst + i * 4, psConstants_[Register + i], 4 * sizeof(float));
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetPixelShaderFunction(DWORD, void*, DWORD*) { return E_NOTIMPL; }

    // 0x178..0x180 Patches
    virtual HRESULT STDMETHODCALLTYPE DrawRectPatch(UINT, const float*, const D3DRECTPATCH_INFO*) { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE DrawTriPatch(UINT, const float*, const D3DTRIPATCH_INFO*) { return E_NOTIMPL; }
    virtual HRESULT STDMETHODCALLTYPE DeletePatch(UINT) { return D3D_OK; }

private:
    bool create_swapchain_resources();
    void destroy_swapchain_resources();
    bool create_descriptor_and_pipeline_layouts();
    bool load_spirv_shader_modules();
    bool create_default_white_texture();
    bool create_smaa_lut_textures();
    bool create_default_attr_buffer();
    bool create_frame_resources();
    VkRenderPass get_or_create_offscreen_render_pass(VkFormat colorFmt, VkFormat depthFmt);
    VkFramebuffer get_or_create_offscreen_framebuffer(VkRenderPass rp, VkImageView colorView,
                                                      VkImageView depthView, UINT w, UINT h);
    bool begin_frame();
    bool flush_mid_frame();
    bool ensure_draw_budget(VkDeviceSize neededUniformBytes, VkDeviceSize neededDynGeoBytes,
                            std::uint32_t neededDescSets);
    void ensure_active_render_pass();
    void end_active_render_pass();
    void copy_scene_depth_for_sampling();
    void run_post_fx_passes(bool allowSmaa = true);
    void run_xegtao_pass();
    void run_realtime_reflections_pass();
    void run_smaa_t2x_pass();
    bool prepare_draw(D3DPRIMITIVETYPE pt, UINT stride, VkDeviceSize neededDynGeoBytes = 0,
                      std::uint32_t* outUsedStreams = nullptr);
    void select_shaders(ShaderId& outVs, ShaderId& outPs) const;
    VkSampler get_or_create_sampler(DWORD stage);
    VkDescriptorSet get_or_create_descriptor_set(const VkDescSetCacheKey& key);
    void reset_desc_set_cache() {
        ++descSetCacheEpoch_;
        if (descSetCacheEpoch_ == 0u) {
            std::memset(descSetCache_, 0, sizeof(descSetCache_));
            descSetCacheEpoch_ = 1u;
        }
    }
    void bind_vertex_buffer_cached(VkCommandBuffer cmd, std::uint32_t binding, VkBuffer buf, VkDeviceSize off) {
        if (!cmdState_.hasVb[binding] || cmdState_.vb[binding] != buf || cmdState_.vbOff[binding] != off) {
            vk_.vkCmdBindVertexBuffers(cmd, binding, 1, &buf, &off);
            cmdState_.hasVb[binding] = true;
            cmdState_.vb[binding] = buf;
            cmdState_.vbOff[binding] = off;
        }
    }
    void bind_index_buffer_cached(VkCommandBuffer cmd, VkBuffer buf, VkDeviceSize off, VkIndexType type) {
        if (!cmdState_.hasIb || cmdState_.ib != buf || cmdState_.ibOff != off || cmdState_.ibType != type) {
            vk_.vkCmdBindIndexBuffer(cmd, buf, off, type);
            cmdState_.hasIb = true;
            cmdState_.ib = buf;
            cmdState_.ibOff = off;
            cmdState_.ibType = type;
        }
    }
    void rebuild_pipeline_hash_table(std::size_t bucketCount);
    VkPipeline get_or_create_pipeline(const VkPipelineKey& key,
                                      const VkVertexInputBindingDescription* bindings,
                                      std::uint32_t bindingCount,
                                      const VkVertexInputAttributeDescription* attrs,
                                      std::uint32_t attrCount);
    void* alloc_uniform(VkDeviceSize bytes, VkDeviceSize& outOffset);
    void* alloc_dyn_geo(VkDeviceSize bytes, VkDeviceSize align, VkDeviceSize& outOffset);

    UINT current_rt_width() const {
        if (activeRenderTarget_ && !activeRenderTarget_->is_back_buffer()) {
            return activeRenderTarget_->desc().Width;
        }
        return swapchainExtent_.width;
    }
    UINT current_rt_height() const {
        if (activeRenderTarget_ && !activeRenderTarget_->is_back_buffer()) {
            return activeRenderTarget_->desc().Height;
        }
        return swapchainExtent_.height;
    }

    void init_default_states() {
        mat4_identity(matWorld_);
        mat4_identity(matView_);
        mat4_identity(matProj_);
        ffpMatricesDirty_ = true;
        viewProjDirty_ = true;
        std::memset(renderStates_, 0, sizeof(renderStates_));
        renderStates_[D3DRS_ZENABLE] = D3DZB_TRUE;
        renderStates_[D3DRS_FILLMODE] = D3DFILL_SOLID;
        renderStates_[D3DRS_ZWRITEENABLE] = TRUE;
        renderStates_[D3DRS_SRCBLEND] = D3DBLEND_ONE;
        renderStates_[D3DRS_DESTBLEND] = D3DBLEND_ZERO;
        renderStates_[D3DRS_CULLMODE] = D3DCULL_CCW;
        renderStates_[D3DRS_ZFUNC] = D3DCMP_LESSEQUAL;
        renderStates_[D3DRS_ALPHAFUNC] = D3DCMP_ALWAYS;
        renderStates_[D3DRS_COLORWRITEENABLE] = 0x0Fu;
        renderStates_[D3DRS_BLENDOP] = D3DBLENDOP_ADD;
        renderStates_[D3DRS_STENCILFAIL] = D3DSTENCILOP_KEEP;
        renderStates_[D3DRS_STENCILZFAIL] = D3DSTENCILOP_KEEP;
        renderStates_[D3DRS_STENCILPASS] = D3DSTENCILOP_KEEP;
        renderStates_[D3DRS_STENCILFUNC] = D3DCMP_ALWAYS;
        renderStates_[D3DRS_STENCILMASK] = 0xFFFFFFFFu;
        renderStates_[D3DRS_STENCILWRITEMASK] = 0xFFFFFFFFu;
        renderStates_[D3DRS_TEXTUREFACTOR] = 0xFFFFFFFFu;

        std::memset(tss_, 0, sizeof(tss_));
        for (std::uint32_t s = 0; s < kMaxTexStages; ++s) {
            tss_[s][D3DTSS_COLOROP] = (s == 0) ? D3DTOP_MODULATE : D3DTOP_DISABLE;
            tss_[s][D3DTSS_COLORARG1] = D3DTA_TEXTURE;
            tss_[s][D3DTSS_COLORARG2] = D3DTA_CURRENT;
            tss_[s][D3DTSS_ALPHAOP] = (s == 0) ? D3DTOP_SELECTARG1 : D3DTOP_DISABLE;
            tss_[s][D3DTSS_ALPHAARG1] = D3DTA_TEXTURE;
            tss_[s][D3DTSS_ALPHAARG2] = D3DTA_CURRENT;
            tss_[s][11] = s;                // TEXCOORDINDEX
            tss_[s][13] = D3DTADDRESS_WRAP; // ADDRESSU
            tss_[s][14] = D3DTADDRESS_WRAP; // ADDRESSV
            tss_[s][16] = D3DTEXF_LINEAR;   // MAGFILTER
            tss_[s][17] = D3DTEXF_LINEAR;   // MINFILTER
            tss_[s][18] = D3DTEXF_LINEAR;   // MIPFILTER
            tss_[s][21] = 1u;               // MAXANISOTROPY
            stageSamplerDirty_[s] = true;
        }
        material_.Diffuse = {1.0f, 1.0f, 1.0f, 1.0f};
        material_.Ambient = {1.0f, 1.0f, 1.0f, 1.0f};
        mark_all_draw_state_dirty();
    }

    void mark_all_draw_state_dirty() {
        shaderDirty_ = true;
        layoutDirty_ = true;
        pipelineDirty_ = true;
        frameCbDirty_ = true;
        lightCbDirty_ = true;
        effectCbDirty_ = true;
        dynLightCbDirty_ = true;
        descSetDirty_ = true;
        cachedDescSet_ = VK_NULL_U64;
        viewportDirty_ = true;
        dynStateDirty_ = true;
        boundTexPrepDirty_ = true;
    }

    void capture_snapshot(VkStateSnapshot& s) const {
        for (std::uint32_t i = 0; i < 256u; ++i) {
            if (s.hasRs[i]) s.renderStates[i] = renderStates_[i];
        }
        for (std::uint32_t st = 0; st < kMaxTexStages; ++st) {
            for (std::uint32_t t = 0; t < 32u; ++t) {
                if (s.hasTss[st][t]) s.tss[st][t] = tss_[st][t];
            }
        }
        if (s.hasVs) s.currentVertexShader = currentVertexShader_;
        if (s.hasPs) s.currentPixelShader = currentPixelShader_;
        if (s.hasWorld) std::memcpy(s.world, matWorld_, sizeof(matWorld_));
        if (s.hasView) std::memcpy(s.view, matView_, sizeof(matView_));
        if (s.hasProj) std::memcpy(s.proj, matProj_, sizeof(matProj_));
        if (s.hasViewport) s.viewport = viewport_;
    }

    void apply_snapshot(const VkStateSnapshot& s) {
        for (std::uint32_t i = 0; i < 256u; ++i) {
            if (s.hasRs[i]) renderStates_[i] = s.renderStates[i];
        }
        for (std::uint32_t st = 0; st < kMaxTexStages; ++st) {
            for (std::uint32_t t = 0; t < 32u; ++t) {
                if (s.hasTss[st][t]) {
                    tss_[st][t] = s.tss[st][t];
                    if (t == 13u || t == 14u || t == 16u || t == 17u || t == 18u || t == 21u) {
                        stageSamplerDirty_[st] = true;
                    }
                }
            }
        }
        if (s.hasVs) currentVertexShader_ = s.currentVertexShader;
        if (s.hasPs) currentPixelShader_ = s.currentPixelShader;
        if (s.hasWorld) { std::memcpy(matWorld_, s.world, sizeof(matWorld_)); ffpMatricesDirty_ = true; }
        if (s.hasView) { std::memcpy(matView_, s.view, sizeof(matView_)); ffpMatricesDirty_ = true; viewProjDirty_ = true; }
        if (s.hasProj) { std::memcpy(matProj_, s.proj, sizeof(matProj_)); ffpMatricesDirty_ = true; viewProjDirty_ = true; }
        if (s.hasViewport) viewport_ = s.viewport;
        mark_all_draw_state_dirty();
    }

    DWORD alloc_state_block(const VkStateSnapshot& snap) {
        for (std::size_t i = 0; i < stateBlocks_.size(); ++i) {
            if (!stateBlocks_[i].valid) {
                stateBlocks_[i] = snap;
                return static_cast<DWORD>(i + 1);
            }
        }
        stateBlocks_.push_back(snap);
        return static_cast<DWORD>(stateBlocks_.size());
    }

    DWORD alloc_vertex_shader(const VkCustomVertexShader& entry) {
        for (std::size_t i = 0; i < vertexShaders_.size(); ++i) {
            if (!vertexShaders_[i].active) {
                vertexShaders_[i] = entry;
                return static_cast<DWORD>(i + 1);
            }
        }
        vertexShaders_.push_back(entry);
        return static_cast<DWORD>(vertexShaders_.size());
    }

    DWORD alloc_pixel_shader(const VkCustomPixelShader& entry) {
        for (std::size_t i = 0; i < pixelShaders_.size(); ++i) {
            if (!pixelShaders_[i].active) {
                pixelShaders_[i] = entry;
                return static_cast<DWORD>(i + 1);
            }
        }
        pixelShaders_.push_back(entry);
        return static_cast<DWORD>(pixelShaders_.size());
    }

    VkApiWrapper* api_;
    UINT adapterOrdinal_;
    VkPhysicalDevice physDev_;
    VkPhysicalDeviceProperties props_{};
    VkPhysicalDeviceFeatures feats_{};
    VkPhysicalDeviceMemoryProperties memProps_{};
    HWND focusHwnd_;
    HWND targetHwnd_;
    D3D8PresentParameters presentParams_{};

    VkDeviceDispatch vk_{};
    VkDevice device_ = nullptr;
    std::uint32_t graphicsQueueFamily_ = 0;
    std::uint32_t presentQueueFamily_ = 0;
    VkQueue graphicsQueue_ = nullptr;
    VkQueue presentQueue_ = nullptr;

    VkSurfaceKHR surface_ = VK_NULL_U64;
    VkSwapchainKHR swapchain_ = VK_NULL_U64;
    VkFormat swapchainFormat_ = VK_FORMAT_B8G8R8A8_UNORM;
    VkFormat depthFormat_ = VK_FORMAT_D24_UNORM_S8_UINT;
    VkExtent2D swapchainExtent_{800u, 600u};
    PodVec<VkImage> swapchainImages_;
    PodVec<VkImageView> swapchainImageViews_;
    PodVec<VkImageLayout> swapchainLayouts_;
    PodVec<VkFramebuffer> swapchainFramebuffers_;

    VkImage depthImage_ = VK_NULL_U64;
    VkDeviceMemory depthMemory_ = VK_NULL_U64;
    VkImageView depthImageView_ = VK_NULL_U64;

    VkRenderPass mainRenderPass_ = VK_NULL_U64;
    VkRenderPass activeRenderPass_ = VK_NULL_U64;
    VkFormat activeDepthFormat_ = VK_FORMAT_D24_UNORM_S8_UINT;
    PodVec<VkOffscreenRpEntry> offscreenRenderPasses_;
    PodVec<VkOffscreenFbEntry> offscreenFramebuffers_;

    VkDescriptorSetLayout descSetLayout_ = VK_NULL_U64;
    VkPipelineLayout pipelineLayout_ = VK_NULL_U64;
    VkCommandPool transferPool_ = VK_NULL_U64;
    VkShaderModule shaderModules_[static_cast<std::size_t>(ShaderId::Count)]{};

    VkImage defaultWhiteImage_ = VK_NULL_U64;
    VkDeviceMemory defaultWhiteMemory_ = VK_NULL_U64;
    VkImageView defaultWhiteView_ = VK_NULL_U64;
    VkSampler defaultSampler_ = VK_NULL_U64;
    VkSampler pointClampSampler_ = VK_NULL_U64;
    VkSampler linearClampSampler_ = VK_NULL_U64;

    // Modern post-FX options & resources (XeGTAO, Real-Time Reflections, Volumetric Smoke, SMAA T2x)
    ModernGfxOptions modernOpts_{};
    bool depthSampledSupported_ = false;
    bool swapchainSupportsTransferSrc_ = false;
    bool swapchainSupportsTransferDst_ = false;
    std::uint64_t startTickMs_ = 0ULL;

    VkImage depthCopyImage_ = VK_NULL_U64;
    VkDeviceMemory depthCopyMemory_ = VK_NULL_U64;
    VkImageView depthCopyView_ = VK_NULL_U64;
    VkImageLayout depthCopyLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;

    VkImage xegtaoRawImage_ = VK_NULL_U64;
    VkDeviceMemory xegtaoRawMemory_ = VK_NULL_U64;
    VkImageView xegtaoRawView_ = VK_NULL_U64;
    VkImageLayout xegtaoRawLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;
    VkExtent2D xegtaoExtent_{1u, 1u};

    VkImage sceneColorCopyImage_ = VK_NULL_U64;
    VkDeviceMemory sceneColorCopyMemory_ = VK_NULL_U64;
    VkImageView sceneColorCopyView_ = VK_NULL_U64;
    VkImageLayout sceneColorCopyLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;

    VkImage rtReflectImage_ = VK_NULL_U64;
    VkDeviceMemory rtReflectMemory_ = VK_NULL_U64;
    VkImageView rtReflectView_ = VK_NULL_U64;
    VkImageLayout rtReflectLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;

    VkImage rtReflectTempImage_ = VK_NULL_U64;
    VkDeviceMemory rtReflectTempMemory_ = VK_NULL_U64;
    VkImageView rtReflectTempView_ = VK_NULL_U64;
    VkImageLayout rtReflectTempLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;
    bool rtReflectReady_ = false;
    VkTextureWrapper* lastStaticEnvMap_ = nullptr;

    // SMAA T2x + Reprojection resources (created lazily only when enableSmaaT2x is true)
    VkImage smaaAreaImage_ = VK_NULL_U64;
    VkDeviceMemory smaaAreaMemory_ = VK_NULL_U64;
    VkImageView smaaAreaView_ = VK_NULL_U64;
    VkImage smaaSearchImage_ = VK_NULL_U64;
    VkDeviceMemory smaaSearchMemory_ = VK_NULL_U64;
    VkImageView smaaSearchView_ = VK_NULL_U64;

    VkImage smaaEdgesImage_ = VK_NULL_U64;
    VkDeviceMemory smaaEdgesMemory_ = VK_NULL_U64;
    VkImageView smaaEdgesView_ = VK_NULL_U64;
    VkImageLayout smaaEdgesLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;

    VkImage smaaWeightsImage_ = VK_NULL_U64;
    VkDeviceMemory smaaWeightsMemory_ = VK_NULL_U64;
    VkImageView smaaWeightsView_ = VK_NULL_U64;
    VkImageLayout smaaWeightsLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;

    VkImage smaaBlendImage_ = VK_NULL_U64;
    VkDeviceMemory smaaBlendMemory_ = VK_NULL_U64;
    VkImageView smaaBlendView_ = VK_NULL_U64;
    VkImageLayout smaaBlendLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;

    VkImage smaaHistoryImage_[2]{VK_NULL_U64, VK_NULL_U64};
    VkDeviceMemory smaaHistoryMemory_[2]{VK_NULL_U64, VK_NULL_U64};
    VkImageView smaaHistoryView_[2]{VK_NULL_U64, VK_NULL_U64};
    VkImageLayout smaaHistoryLayout_[2]{VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_UNDEFINED};

    std::uint32_t smaaFrameIdx_ = 0u;
    std::uint32_t smaaHistoryIdx_ = 0u;
    bool smaaHistoryValid_ = false;
    bool smaaDoneThisFrame_ = false;
    float smaaPrevViewProj_[16]{};
    float smaaPrevEyePos_[4]{};
    D3DVIEWPORT9 smaaPrevViewport_{0, 0, 0, 0, 0.0f, 1.0f};
    float lastUnjitteredViewProj_[16]{};
    float lastUnjitteredEyePos_[4]{};

    // Per-frame 3D state tracking for post-FX & volumetric smoke
    bool rendered3dThisFrame_ = false;
    bool rendered3dAnyThisFrame_ = false;
    bool postFxDoneThisFrame_ = false;
    bool rtReflectDoneThisFrame_ = false;
    bool depthCopiedForSmokeThisFrame_ = false;
    float last3dProj_[16]{};
    float last3dViewProj_[16]{};
    float last3dEyePos_[4]{};
    float last3dLightDir_[4]{0.35f, 0.45f, 0.82f, 1.0f};
    D3DVIEWPORT9 last3dViewport_{0, 0, 800, 600, 0.0f, 1.0f};

    VkBuffer defaultAttrBuffer_ = VK_NULL_U64;
    VkDeviceMemory defaultAttrMemory_ = VK_NULL_U64;

    VkFrameResources frames_[kFramesInFlight]{};
    std::uint32_t frameIndex_ = 0;
    std::uint64_t frameCounter_ = 0;
    std::uint64_t dynGeoEpoch_ = 1ULL;
    std::uint32_t swapchainImageIndex_ = 0;
    bool frameActive_ = false;
    bool renderPassActive_ = false;
    bool inScene_ = false;

    PodVec<VkSamplerCacheEntry> samplerCache_;
    VkSampler stageSamplers_[kMaxTexStages]{};
    bool stageSamplerDirty_[kMaxTexStages]{true, true, true, true};

    PodVec<VkPipelineCacheEntry> pipelineCache_;
    PodVec<std::uint32_t> pipelineHashBuckets_;
    std::uint64_t lastPipelineHash_ = 0ULL;
    VkPipelineKey lastPipelineKey_{};
    VkPipeline lastPipeline_ = VK_NULL_U64;

    VkDescSetCacheEntry descSetCache_[kDescCacheSize]{};
    std::uint32_t descSetCacheEpoch_ = 0u;
    VkCmdState cmdState_{};

    bool ffpMatricesDirty_ = true;
    bool viewProjDirty_ = true;
    float cachedMatWorldView_[16]{};
    float cachedMatViewProj_[16]{};
    float cachedMatWorldViewProj_[16]{};
    float cachedEyePos_[4]{};

    // Granular per-draw dirty flags & cached state
    bool shaderDirty_ = true;
    ShaderId cachedVsId_ = ShaderId::FfpWorldVS;
    ShaderId cachedPsId_ = ShaderId::FfpWorldPS;

    bool layoutDirty_ = true;
    UINT cachedLayoutStride0_ = 0u;
    VkVertexInputBindingDescription cachedBindings_[kMaxStreams + 1u]{};
    std::uint32_t cachedBindingCount_ = 0u;
    VkVertexInputAttributeDescription cachedAttrs_[16]{};
    std::uint32_t cachedAttrCount_ = 0u;
    std::uint32_t cachedUsedStreams_ = 0u;
    std::uint64_t cachedVertexLayoutHash_ = 0ULL;

    bool pipelineDirty_ = true;
    D3DPRIMITIVETYPE cachedPrimType_ = D3DPT_TRIANGLELIST;
    VkPipeline cachedPipeline_ = VK_NULL_U64;

    bool frameCbDirty_ = true;
    bool lightCbDirty_ = true;
    bool effectCbDirty_ = true;
    bool dynLightCbDirty_ = true;
    bool descSetDirty_ = true;
    VkDescriptorSet cachedDescSet_ = VK_NULL_U64;
    bool viewportDirty_ = true;
    bool cachedLastWasScreenSpace_ = false;
    bool dynStateDirty_ = true;
    bool boundTexPrepDirty_ = true;
    std::uint32_t boundStreamMask_ = 0u;
    VkDeviceSize uboAlign_ = 256u;

    // D3D8 state mirror
    VkSurfaceWrapper* backBufferProxy_ = nullptr;
    VkSurfaceWrapper* activeRenderTarget_ = nullptr;
    VkSurfaceWrapper* activeDepthStencil_ = nullptr;
    VkTextureWrapper* boundTextures_[kMaxTexStages]{};
    VkVertexBufferWrapper* boundStreams_[kMaxStreams]{};
    UINT boundStreamStrides_[kMaxStreams]{};
    VkIndexBufferWrapper* boundIndexBuffer_ = nullptr;
    std::int32_t baseVertexIndex_ = 0;

    float matWorld_[16]{};
    float matView_[16]{};
    float matProj_[16]{};
    D3DVIEWPORT9 viewport_{0, 0, 800, 600, 0.0f, 1.0f};
    D3DMATERIAL9 material_{};
    D3DLIGHT9 lights_[8]{};
    bool lightEnabled_[8]{};
    float clipPlanes_[6][4]{};
    D3DCLIPSTATUS9 clipStatus_{};
    D3DGAMMARAMP gammaRamp_{};
    BOOL cursorVisible_ = TRUE;
    bool depthIs16Bit_ = false;

    DWORD renderStates_[256]{};
    DWORD tss_[kMaxTexStages][32]{};
    DWORD currentVertexShader_ = 0;
    DWORD currentPixelShader_ = 0;
    float vsConstants_[96][4]{};
    float psConstants_[16][4]{};

    bool recordingStateBlock_ = false;
    VkStateSnapshot recordingSnapshot_{};
    PodVec<VkStateSnapshot> stateBlocks_;
    PodVec<VkCustomVertexShader> vertexShaders_;
    PodVec<VkCustomPixelShader> pixelShaders_;

    VkDeviceLifetime* lifetime_ = nullptr;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3D8 -> Vulkan Instance + PhysicalDevice enumeration
// ---------------------------------------------------------------------------
class VkApiWrapper {
public:
    VkApiWrapper() : refs_(1) {}
    ~VkApiWrapper() {
        if (instance_ && inst_.vkDestroyInstance) {
            inst_.vkDestroyInstance(instance_, nullptr);
        }
        inst_.unload();
    }

    bool initialize() {
        if (!inst_.load_global()) return false;

        VkApplicationInfo appInfo{};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = "OpenNR2003";
        appInfo.applicationVersion = VK_MAKE_API_VERSION(0, 1, 2, 0);
        appInfo.pEngineName = "OpenNR2003-Vulkan";
        appInfo.engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0);
        appInfo.apiVersion = VK_API_VERSION_1_2;

        VkInstanceCreateInfo ici{};
        ici.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        ici.pApplicationInfo = &appInfo;
#ifdef _WIN32
        static const char* kInstExts[] = {
            "VK_KHR_surface",
            "VK_KHR_win32_surface"
        };
        ici.enabledExtensionCount = 2;
        ici.ppEnabledExtensionNames = kInstExts;
#else
        PodVec<const char*> instExts;
        Uint32 sdlExtCount = 0;
        const char* const* sdlExts = SDL_Vulkan_GetInstanceExtensions(&sdlExtCount);
        if (sdlExts && sdlExtCount > 0) {
            for (Uint32 i = 0; i < sdlExtCount; ++i) {
                if (sdlExts[i]) instExts.push_back(sdlExts[i]);
            }
        } else {
            instExts.push_back("VK_KHR_surface");
#ifdef __APPLE__
            instExts.push_back(VK_EXT_METAL_SURFACE_EXTENSION_NAME);
#endif
        }
#ifdef __APPLE__
        bool hasPortabilityEnum = false;
        for (const char* ext : instExts) {
            if (ext && std::strcmp(ext, VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME) == 0) {
                hasPortabilityEnum = true;
                break;
            }
        }
        bool portabilityAdvertised = false;
        if (inst_.vkEnumerateInstanceExtensionProperties) {
            std::uint32_t propCount = 0;
            if (inst_.vkEnumerateInstanceExtensionProperties(nullptr, &propCount, nullptr) == VK_SUCCESS && propCount > 0) {
                PodVec<VkExtensionProperties> props;
                props.resize(propCount);
                if (inst_.vkEnumerateInstanceExtensionProperties(nullptr, &propCount, props.data()) == VK_SUCCESS) {
                    for (std::uint32_t i = 0; i < propCount; ++i) {
                        if (std::strcmp(props[i].extensionName, VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME) == 0) {
                            portabilityAdvertised = true;
                            break;
                        }
                    }
                }
            }
        }
        if (portabilityAdvertised) {
            if (!hasPortabilityEnum) {
                instExts.push_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
            }
            ici.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
        }
#endif
        ici.enabledExtensionCount = static_cast<std::uint32_t>(instExts.size());
        ici.ppEnabledExtensionNames = instExts.empty() ? nullptr : instExts.data();
#endif

        if (inst_.vkCreateInstance(&ici, nullptr, &instance_) != VK_SUCCESS || !instance_) {
            return false;
        }
        if (!inst_.load_instance(instance_)) return false;

        std::uint32_t devCount = 0;
        if (inst_.vkEnumeratePhysicalDevices(instance_, &devCount, nullptr) != VK_SUCCESS || devCount == 0) {
            return false;
        }
        physicalDevices_.resize(devCount);
        if (inst_.vkEnumeratePhysicalDevices(instance_, &devCount, physicalDevices_.data()) != VK_SUCCESS) {
            return false;
        }
        // Prefer discrete GPUs first (adapter 0).
        for (std::size_t i = 1; i < physicalDevices_.size(); ++i) {
            VkPhysicalDeviceProperties p0{}, pi{};
            inst_.vkGetPhysicalDeviceProperties(physicalDevices_[0], &p0);
            inst_.vkGetPhysicalDeviceProperties(physicalDevices_[i], &pi);
            if (p0.deviceType != VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU &&
                pi.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
                VkPhysicalDevice tmp = physicalDevices_[0];
                physicalDevices_[0] = physicalDevices_[i];
                physicalDevices_[i] = tmp;
                break;
            }
        }
        return true;
    }

    const VkInstanceDispatch& inst() const { return inst_; }
    VkInstance instance() const { return instance_; }

    // IDirect3D8 COM vtable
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
    virtual HRESULT STDMETHODCALLTYPE RegisterSoftwareDevice(void*) { return D3D_OK; }
    virtual UINT STDMETHODCALLTYPE GetAdapterCount() {
        return static_cast<UINT>(physicalDevices_.size());
    }
    virtual HRESULT STDMETHODCALLTYPE GetAdapterIdentifier(UINT Adapter, DWORD, D3D8AdapterIdentifier* pIdentifier) {
        if (!pIdentifier || Adapter >= physicalDevices_.size()) return D3DERR_INVALIDCALL;
        std::memset(pIdentifier, 0, sizeof(*pIdentifier));
        VkPhysicalDeviceProperties props{};
        inst_.vkGetPhysicalDeviceProperties(physicalDevices_[Adapter], &props);
        nr::graphics::query_windows_video_driver_info(
            nullptr, props.vendorID, props.deviceID,
            pIdentifier->Driver, sizeof(pIdentifier->Driver),
            nullptr, 0, &pIdentifier->DriverVersion);
        if (pIdentifier->Driver[0] == '\0') {
            std::snprintf(pIdentifier->Driver, sizeof(pIdentifier->Driver), "%s", props.deviceName);
        }
        if (pIdentifier->DriverVersion.QuadPart == 0) {
            pIdentifier->DriverVersion.QuadPart = props.driverVersion;
        }
        std::snprintf(pIdentifier->Description, sizeof(pIdentifier->Description), "Vulkan: %s", props.deviceName);
        pIdentifier->VendorId = props.vendorID;
        pIdentifier->DeviceId = props.deviceID;
        std::memcpy(&pIdentifier->DeviceIdentifier, props.pipelineCacheUUID, sizeof(GUID));
        return D3D_OK;
    }
    virtual UINT STDMETHODCALLTYPE GetAdapterModeCount(UINT Adapter) {
        populate_modes(Adapter);
        return static_cast<UINT>(cachedModes_.size());
    }
    virtual HRESULT STDMETHODCALLTYPE EnumAdapterModes(UINT Adapter, UINT Mode, D3DDISPLAYMODE* pMode) {
        if (!pMode) return D3DERR_INVALIDCALL;
        if (cachedAdapter_ != Adapter) populate_modes(Adapter);
        if (Mode >= cachedModes_.size()) return D3DERR_INVALIDCALL;
        *pMode = cachedModes_[Mode];
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetAdapterDisplayMode(UINT, D3DDISPLAYMODE* pMode) {
        if (!pMode) return D3DERR_INVALIDCALL;
#ifdef _WIN32
        DEVMODEA dm{};
        dm.dmSize = sizeof(dm);
        if (EnumDisplaySettingsA(nullptr, ENUM_CURRENT_SETTINGS, &dm)) {
            pMode->Width = dm.dmPelsWidth;
            pMode->Height = dm.dmPelsHeight;
            pMode->RefreshRate = dm.dmDisplayFrequency;
            pMode->Format = D3DFMT_X8R8G8B8;
        } else {
            pMode->Width = static_cast<UINT>(GetSystemMetrics(SM_CXSCREEN));
            pMode->Height = static_cast<UINT>(GetSystemMetrics(SM_CYSCREEN));
            pMode->RefreshRate = 60u;
            pMode->Format = D3DFMT_X8R8G8B8;
        }
#else
        const SDL_DisplayID display = SDL_GetPrimaryDisplay();
        const SDL_DisplayMode* dm = display ? SDL_GetCurrentDisplayMode(display) : nullptr;
        if (dm && dm->w > 0 && dm->h > 0) {
            pMode->Width = static_cast<UINT>(dm->w);
            pMode->Height = static_cast<UINT>(dm->h);
            pMode->RefreshRate = dm->refresh_rate > 0.0f ? static_cast<UINT>(dm->refresh_rate + 0.5f) : 60u;
            pMode->Format = D3DFMT_X8R8G8B8;
        } else {
            pMode->Width = 1920u;
            pMode->Height = 1080u;
            pMode->RefreshRate = 60u;
            pMode->Format = D3DFMT_X8R8G8B8;
        }
#endif
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceType(UINT Adapter, D3DDEVTYPE, D3DFORMAT, D3DFORMAT, BOOL) {
        return (Adapter < physicalDevices_.size()) ? D3D_OK : D3DERR_INVALIDCALL;
    }
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceFormat(UINT Adapter, D3DDEVTYPE, D3DFORMAT,
                                                        DWORD Usage, D3DRESOURCETYPE, D3DFORMAT CheckFormat) {
        if (Adapter >= physicalDevices_.size()) return D3DERR_INVALIDCALL;
        if (Usage & D3DUSAGE_DEPTHSTENCIL) {
            return is_depth_format(CheckFormat) ? D3D_OK : D3DERR_NOTAVAILABLE;
        }
        // Reject D3DFMT_R8G8B8 (24-bit): NR2003's texture format table lists it before
        // X8R8G8B8 and packs 32-bit pixels into it; real D3D9/Vulkan GPUs reject R8G8B8
        // so NR2003 selects D3DFMT_X8R8G8B8 instead.
        switch (CheckFormat) {
        case D3DFMT_A8R8G8B8: case D3DFMT_X8R8G8B8:
        case D3DFMT_R5G6B5: case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5:
        case D3DFMT_A4R4G4B4: case D3DFMT_X4R4G4B4: case D3DFMT_A8:
        case D3DFMT_L8: case D3DFMT_A8L8: case D3DFMT_V8U8: case D3DFMT_L6V5U5:
        case D3DFMT_X8L8V8U8: case D3DFMT_DXT1: case D3DFMT_DXT2:
        case D3DFMT_DXT3: case D3DFMT_DXT4: case D3DFMT_DXT5:
            return D3D_OK;
        default:
            return D3DERR_NOTAVAILABLE;
        }
    }
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceMultiSampleType(UINT, D3DDEVTYPE, D3DFORMAT, BOOL,
                                                                 D3DMULTISAMPLE_TYPE MultiSampleType) {
        return (MultiSampleType == D3DMULTISAMPLE_NONE) ? D3D_OK : D3DERR_NOTAVAILABLE;
    }
    virtual HRESULT STDMETHODCALLTYPE CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE, D3DFORMAT,
                                                             D3DFORMAT, D3DFORMAT DepthStencilFormat) {
        if (Adapter >= physicalDevices_.size()) return D3DERR_INVALIDCALL;
        return is_depth_format(DepthStencilFormat) ? D3D_OK : D3DERR_NOTAVAILABLE;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDeviceCaps(UINT Adapter, D3DDEVTYPE, D3D8Caps* pCaps) {
        if (!pCaps || Adapter >= physicalDevices_.size()) return D3DERR_INVALIDCALL;
        VkPhysicalDeviceProperties props{};
        VkPhysicalDeviceFeatures feats{};
        inst_.vkGetPhysicalDeviceProperties(physicalDevices_[Adapter], &props);
        inst_.vkGetPhysicalDeviceFeatures(physicalDevices_[Adapter], &feats);
        fill_vulkan_d3d8_caps(props, feats, Adapter, *pCaps);
        return D3D_OK;
    }
    virtual HMONITOR STDMETHODCALLTYPE GetAdapterMonitor(UINT) {
#ifdef _WIN32
        return MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
#else
        return reinterpret_cast<HMONITOR>(static_cast<std::uintptr_t>(SDL_GetPrimaryDisplay()));
#endif
    }
    virtual HRESULT STDMETHODCALLTYPE CreateDevice(UINT Adapter, D3DDEVTYPE, HWND hFocusWindow,
                                                   DWORD, D3D8PresentParameters* pPP8,
                                                   void** ppReturnedDeviceInterface) {
        if (!pPP8 || !ppReturnedDeviceInterface || Adapter >= physicalDevices_.size()) {
            return D3DERR_INVALIDCALL;
        }
        *ppReturnedDeviceInterface = nullptr;

        VkPhysicalDevice physDev = physicalDevices_[Adapter];
        VkPhysicalDeviceProperties props{};
        VkPhysicalDeviceFeatures feats{};
        VkPhysicalDeviceMemoryProperties memProps{};
        inst_.vkGetPhysicalDeviceProperties(physDev, &props);
        inst_.vkGetPhysicalDeviceFeatures(physDev, &feats);
        inst_.vkGetPhysicalDeviceMemoryProperties(physDev, &memProps);

        AddRef();
        auto* dev = new VkDeviceWrapper(this, Adapter, physDev, props, feats, memProps, hFocusWindow, *pPP8);
        if (!dev->initialize()) {
            dev->Release();
            return D3DERR_NOTAVAILABLE;
        }
        *ppReturnedDeviceInterface = dev;
        return D3D_OK;
    }

private:
    void populate_modes(UINT Adapter) {
        cachedAdapter_ = Adapter;
        cachedModes_.clear();
#ifdef _WIN32
        DEVMODEA dm{};
        dm.dmSize = sizeof(dm);
        for (DWORD idx = 0; EnumDisplaySettingsA(nullptr, idx, &dm); ++idx) {
            if (dm.dmBitsPerPel != 32u || dm.dmPelsWidth < 640u || dm.dmPelsHeight < 480u) continue;
            bool dup = false;
            for (const auto& m : cachedModes_) {
                if (m.Width == dm.dmPelsWidth && m.Height == dm.dmPelsHeight &&
                    m.RefreshRate == dm.dmDisplayFrequency) {
                    dup = true;
                    break;
                }
            }
            if (!dup) {
                D3DDISPLAYMODE mode{};
                mode.Width = dm.dmPelsWidth;
                mode.Height = dm.dmPelsHeight;
                mode.RefreshRate = dm.dmDisplayFrequency;
                mode.Format = D3DFMT_X8R8G8B8;
                cachedModes_.push_back(mode);
            }
        }
#else
        const SDL_DisplayID display = SDL_GetPrimaryDisplay();
        if (display) {
            int modeCount = 0;
            SDL_DisplayMode** modes = SDL_GetFullscreenDisplayModes(display, &modeCount);
            if (modes && modeCount > 0) {
                for (int i = 0; i < modeCount; ++i) {
                    const SDL_DisplayMode* dm = modes[i];
                    if (!dm || dm->w < 640 || dm->h < 480) continue;
                    const UINT w = static_cast<UINT>(dm->w);
                    const UINT h = static_cast<UINT>(dm->h);
                    const UINT hz = dm->refresh_rate > 0.0f ? static_cast<UINT>(dm->refresh_rate + 0.5f) : 60u;
                    bool dup = false;
                    for (const auto& m : cachedModes_) {
                        if (m.Width == w && m.Height == h && m.RefreshRate == hz) {
                            dup = true;
                            break;
                        }
                    }
                    if (!dup) {
                        D3DDISPLAYMODE mode{};
                        mode.Width = w;
                        mode.Height = h;
                        mode.RefreshRate = hz;
                        mode.Format = D3DFMT_X8R8G8B8;
                        cachedModes_.push_back(mode);
                    }
                }
            }
            if (modes) SDL_free(modes);
        }
#endif
        if (cachedModes_.empty()) {
            cachedModes_.push_back({800u, 600u, 60u, D3DFMT_X8R8G8B8});
            cachedModes_.push_back({1024u, 768u, 60u, D3DFMT_X8R8G8B8});
            cachedModes_.push_back({1280u, 720u, 60u, D3DFMT_X8R8G8B8});
            cachedModes_.push_back({1920u, 1080u, 60u, D3DFMT_X8R8G8B8});
        }
    }

    VkInstanceDispatch inst_{};
    VkInstance instance_ = nullptr;
    PodVec<VkPhysicalDevice> physicalDevices_;
    UINT cachedAdapter_ = 0xFFFFFFFFu;
    PodVec<D3DDISPLAYMODE> cachedModes_;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// Out-of-line implementations
// ---------------------------------------------------------------------------
VkSurfaceWrapper::VkSurfaceWrapper(VkDeviceWrapper* dev, UINT w, UINT h, D3DFORMAT fmt,
                                   DWORD usage, D3DPOOL pool, VkTextureWrapper* parentTex,
                                   UINT mipLevel, bool isBackBuffer)
    : device_(dev), lifetime_(dev ? dev->acquire_lifetime() : nullptr),
      parentTex_(parentTex), mipLevel_(mipLevel), isBackBuffer_(isBackBuffer), refs_(1) {
    desc_.Format = fmt;
    desc_.Type = D3DRTYPE_SURFACE;
    desc_.Usage = usage;
    desc_.Pool = pool;
    desc_.Size = surface_byte_size(fmt, w, h);
    desc_.MultiSampleType = D3DMULTISAMPLE_NONE;
    desc_.Width = w;
    desc_.Height = h;
}

VkSurfaceWrapper::~VkSurfaceWrapper() {
    if (lifetime_ && lifetime_->alive && device_ && device_->raw_device() && !parentTex_) {
        if (view_ != VK_NULL_U64 || image_ != VK_NULL_U64 || memory_ != VK_NULL_U64) {
            DeferredVkResource res{};
            res.imageView = view_;
            res.image = image_;
            res.memory = memory_;
            device_->defer_destroy_resource(res);
        }
    }
    if (lifetime_) lifetime_->release();
    std::free(cpuData_);
}

HRESULT STDMETHODCALLTYPE VkSurfaceWrapper::QueryInterface(REFIID riid, void** ppvObj) {
    if (!ppvObj) return E_POINTER;
    if (IsEqualGUID(riid, IID_IUnknown) || IsEqualGUID(riid, kIID_IDirect3DSurface8)) {
        *ppvObj = this;
        AddRef();
        return S_OK;
    }
    *ppvObj = nullptr;
    return E_NOINTERFACE;
}

HRESULT STDMETHODCALLTYPE VkSurfaceWrapper::GetDevice(void** ppDevice) {
    if (!ppDevice || !lifetime_ || !lifetime_->alive || !device_) return D3DERR_INVALIDCALL;
    device_->AddRef();
    *ppDevice = device_;
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE VkSurfaceWrapper::GetContainer(REFIID riid, void** ppContainer) {
    if (!ppContainer) return D3DERR_INVALIDCALL;
    *ppContainer = nullptr;
    if (IsEqualGUID(riid, kIID_IDirect3DTexture8) && parentTex_) {
        parentTex_->AddRef();
        *ppContainer = parentTex_;
        return D3D_OK;
    }
    return E_NOINTERFACE;
}

void VkSurfaceWrapper::mark_dirty() {
    dirty_ = true;
    if (parentTex_) parentTex_->mark_has_dirty_mips();
    if (lifetime_ && lifetime_->alive && device_) {
        device_->mark_bound_tex_prep_dirty();
    }
}

HRESULT STDMETHODCALLTYPE VkSurfaceWrapper::LockRect(D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) {
    if (!pLockedRect) return D3DERR_INVALIDCALL;
    if (!allocate_cpu_shadow()) return E_OUTOFMEMORY;
    const std::uint32_t pitch = surface_row_pitch(desc_.Format, desc_.Width);
    pLockedRect->Pitch = static_cast<INT>(pitch);
    std::uint8_t* ptr = cpuData_;
    if (pRect) {
        const std::uint32_t bs = d3dfmt_block_size(desc_.Format);
        if (bs != 0u) {
            ptr += (pRect->top / 4) * pitch + (pRect->left / 4) * bs;
        } else {
            ptr += pRect->top * pitch + pRect->left * d3dfmt_bpp(desc_.Format);
        }
    }
    pLockedRect->pBits = ptr;
    if ((Flags & D3DLOCK_READONLY) == 0u) {
        mark_dirty();
    }
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE VkSurfaceWrapper::UnlockRect() {
    // Defer GPU upload until prepare_draw() actually samples this texture.
    // Avoids breaking the active render pass mid-frame and eliminates startup
    // vkQueueWaitIdle stalls across multi-mip uploads.
    return D3D_OK;
}

VkTextureWrapper::VkTextureWrapper(VkDeviceWrapper* dev, UINT w, UINT h, UINT levels,
                                   DWORD usage, D3DFORMAT fmt, D3DPOOL pool)
    : device_(dev), lifetime_(dev ? dev->acquire_lifetime() : nullptr),
      width_(w), height_(h), levelCount_(levels),
      usage_(usage), format_(fmt), pool_(pool), refs_(1) {
    if (levelCount_ == 0) {
        UINT mw = w, mh = h, c = 1;
        while (mw > 1 || mh > 1) {
            mw = (std::max)(1u, mw >> 1);
            mh = (std::max)(1u, mh >> 1);
            ++c;
        }
        levelCount_ = c;
    }
    UINT mw = w, mh = h;
    for (UINT i = 0; i < levelCount_; ++i) {
        surfaces_.push_back(new VkSurfaceWrapper(dev, mw, mh, fmt, usage, pool, this, i, false));
        mw = (std::max)(1u, mw >> 1);
        mh = (std::max)(1u, mh >> 1);
    }
}

VkTextureWrapper::~VkTextureWrapper() {
    for (auto* s : surfaces_) {
        if (s) s->Release();
    }
    if (lifetime_ && lifetime_->alive && device_ && device_->raw_device()) {
        if (view_ != VK_NULL_U64 || image_ != VK_NULL_U64 || memory_ != VK_NULL_U64) {
            DeferredVkResource res{};
            res.imageView = view_;
            res.image = image_;
            res.memory = memory_;
            device_->defer_destroy_resource(res);
        }
    }
    if (lifetime_) lifetime_->release();
}

bool VkTextureWrapper::init_gpu() {
    if (!lifetime_ || !lifetime_->alive || !device_) return false;
    vkFormat_ = map_d3d_to_vk_format(format_, device_->preferred_depth_format());
    VkFlags imgUsage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    if (usage_ & D3DUSAGE_RENDERTARGET) imgUsage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    return device_->create_image_2d(width_, height_, levelCount_, vkFormat_, imgUsage,
                                    VK_IMAGE_ASPECT_COLOR_BIT, image_, memory_, view_,
                                    d3dfmt_force_alpha_one(format_));
}

void VkTextureWrapper::upload_dirty_mips() {
    if (!hasDirtyMips_ || !lifetime_ || !lifetime_->alive || !device_) return;
    if (device_->upload_texture_mips_batched(image_, format_, surfaces_.data(), static_cast<UINT>(surfaces_.size()))) {
        hasDirtyMips_ = false;
        layout_ = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        return;
    }
    bool uploadedAny = false;
    for (UINT i = 0; i < surfaces_.size(); ++i) {
        VkSurfaceWrapper* s = surfaces_[i];
        if (s && s->is_dirty() && s->cpu_data()) {
            device_->upload_image_mip(image_, s->layout_ref(), i, s->desc().Width, s->desc().Height,
                                      format_, s->cpu_data());
            s->clear_dirty();
            uploadedAny = true;
        }
    }
    hasDirtyMips_ = false;
    // Transition any remaining UNDEFINED mip levels to SHADER_READ_ONLY_OPTIMAL so
    // mipmapped sampling never encounters an undefined subresource layout.
    if (uploadedAny && image_ != VK_NULL_U64) {
        bool anyUndef = false;
        for (UINT i = 0; i < surfaces_.size(); ++i) {
            if (surfaces_[i] && surfaces_[i]->layout() == VK_IMAGE_LAYOUT_UNDEFINED) {
                anyUndef = true;
                break;
            }
        }
        if (anyUndef) {
            const bool useFrameCmd = device_->is_frame_active();
            VkCommandBuffer cmd = nullptr;
            if (useFrameCmd) {
                device_->flush_active_render_pass();
                cmd = device_->active_command_buffer();
            } else {
                cmd = device_->begin_one_time_commands();
            }
            if (cmd) {
                for (UINT i = 0; i < surfaces_.size(); ++i) {
                    if (surfaces_[i] && surfaces_[i]->layout() == VK_IMAGE_LAYOUT_UNDEFINED) {
                        device_->transition_image_layout(cmd, image_, VK_IMAGE_ASPECT_COLOR_BIT, i, 1,
                                                         VK_IMAGE_LAYOUT_UNDEFINED,
                                                         VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                        surfaces_[i]->set_layout(VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                    }
                }
                if (!useFrameCmd) {
                    device_->end_one_time_commands(cmd);
                }
            }
        }
        layout_ = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    }
}

HRESULT STDMETHODCALLTYPE VkTextureWrapper::GetDevice(void** ppDevice) {
    if (!ppDevice || !lifetime_ || !lifetime_->alive || !device_) return D3DERR_INVALIDCALL;
    device_->AddRef();
    *ppDevice = device_;
    return D3D_OK;
}

VkVertexBufferWrapper::VkVertexBufferWrapper(VkDeviceWrapper* dev, UINT length, DWORD usage, DWORD fvf, D3DPOOL pool)
    : device_(dev), lifetime_(dev ? dev->acquire_lifetime() : nullptr),
      isDynamic_((usage & D3DUSAGE_DYNAMIC) != 0u), refs_(1) {
    desc_.Format = D3DFMT_VERTEXDATA;
    desc_.Type = D3DRTYPE_VERTEXBUFFER;
    desc_.Usage = usage;
    desc_.Pool = pool;
    desc_.Size = length;
    desc_.FVF = fvf;
}

VkVertexBufferWrapper::~VkVertexBufferWrapper() {
    std::free(cpuShadow_);
    if (lifetime_ && lifetime_->alive && device_ && device_->raw_device()) {
        if (buffer_ != VK_NULL_U64 || memory_ != VK_NULL_U64) {
            DeferredVkResource res{};
            res.buffer = buffer_;
            res.memory = memory_;
            res.mapped = (mapped_ != nullptr);
            device_->defer_destroy_resource(res);
        }
    }
    if (lifetime_) lifetime_->release();
}

bool VkVertexBufferWrapper::init_gpu() {
    if (!lifetime_ || !lifetime_->alive || !device_) return false;
    if (isDynamic_) {
        const std::size_t sz = desc_.Size > 0 ? desc_.Size : 16u;
        cpuShadow_ = static_cast<std::uint8_t*>(std::calloc(1, sz));
        return cpuShadow_ != nullptr;
    }
    return device_->create_buffer(desc_.Size, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                                  VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                                  buffer_, memory_, &mapped_);
}

HRESULT STDMETHODCALLTYPE VkVertexBufferWrapper::Lock(UINT OffsetToLock, UINT SizeToLock, BYTE** ppbData, DWORD Flags) {
    if (!ppbData || OffsetToLock > desc_.Size) return D3DERR_INVALIDCALL;
    (void)SizeToLock;
    const bool readOnly = (Flags & D3DLOCK_READONLY) != 0u;
    if (!readOnly) ++version_;
    if (cpuShadow_) {
        *ppbData = cpuShadow_ + OffsetToLock;
        return D3D_OK;
    }
    if (!mapped_) return D3DERR_INVALIDCALL;
    const bool isDiscard = (Flags & D3DLOCK_DISCARD) != 0u;
    const bool inFlightHazard = (lastDrawFrame_ != ~0ULL) && lifetime_ && lifetime_->alive && device_ &&
                                (device_->frame_counter() >= lastDrawFrame_) &&
                                ((device_->frame_counter() - lastDrawFrame_) < kFramesInFlight);
    if (!readOnly && (isDiscard || inFlightHazard) && desc_.Size > 0u) {
        cpuShadow_ = static_cast<std::uint8_t*>(std::malloc(desc_.Size));
        if (cpuShadow_) {
            if (!isDiscard) {
                std::memcpy(cpuShadow_, mapped_, desc_.Size);
            }
            cpuShadowActive_ = true;
            *ppbData = cpuShadow_ + OffsetToLock;
            return D3D_OK;
        }
    }
    *ppbData = static_cast<BYTE*>(mapped_) + OffsetToLock;
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE VkVertexBufferWrapper::GetDevice(void** ppDevice) {
    if (!ppDevice || !lifetime_ || !lifetime_->alive || !device_) return D3DERR_INVALIDCALL;
    device_->AddRef();
    *ppDevice = device_;
    return D3D_OK;
}

VkIndexBufferWrapper::VkIndexBufferWrapper(VkDeviceWrapper* dev, UINT length, DWORD usage, D3DFORMAT format, D3DPOOL pool)
    : device_(dev), lifetime_(dev ? dev->acquire_lifetime() : nullptr),
      isDynamic_((usage & D3DUSAGE_DYNAMIC) != 0u), refs_(1) {
    desc_.Format = format;
    desc_.Type = D3DRTYPE_INDEXBUFFER;
    desc_.Usage = usage;
    desc_.Pool = pool;
    desc_.Size = length;
}

VkIndexBufferWrapper::~VkIndexBufferWrapper() {
    std::free(cpuShadow_);
    if (lifetime_ && lifetime_->alive && device_ && device_->raw_device()) {
        if (buffer_ != VK_NULL_U64 || memory_ != VK_NULL_U64) {
            DeferredVkResource res{};
            res.buffer = buffer_;
            res.memory = memory_;
            res.mapped = (mapped_ != nullptr);
            device_->defer_destroy_resource(res);
        }
    }
    if (lifetime_) lifetime_->release();
}

bool VkIndexBufferWrapper::init_gpu() {
    if (!lifetime_ || !lifetime_->alive || !device_) return false;
    if (isDynamic_) {
        const std::size_t sz = desc_.Size > 0 ? desc_.Size : 16u;
        cpuShadow_ = static_cast<std::uint8_t*>(std::calloc(1, sz));
        return cpuShadow_ != nullptr;
    }
    return device_->create_buffer(desc_.Size, VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
                                  VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                                  buffer_, memory_, &mapped_);
}

HRESULT STDMETHODCALLTYPE VkIndexBufferWrapper::Lock(UINT OffsetToLock, UINT SizeToLock, BYTE** ppbData, DWORD Flags) {
    if (!ppbData || OffsetToLock > desc_.Size) return D3DERR_INVALIDCALL;
    (void)SizeToLock;
    const bool readOnly = (Flags & D3DLOCK_READONLY) != 0u;
    if (!readOnly) ++version_;
    if (cpuShadow_) {
        *ppbData = cpuShadow_ + OffsetToLock;
        return D3D_OK;
    }
    if (!mapped_) return D3DERR_INVALIDCALL;
    const bool isDiscard = (Flags & D3DLOCK_DISCARD) != 0u;
    const bool inFlightHazard = (lastDrawFrame_ != ~0ULL) && lifetime_ && lifetime_->alive && device_ &&
                                (device_->frame_counter() >= lastDrawFrame_) &&
                                ((device_->frame_counter() - lastDrawFrame_) < kFramesInFlight);
    if (!readOnly && (isDiscard || inFlightHazard) && desc_.Size > 0u) {
        cpuShadow_ = static_cast<std::uint8_t*>(std::malloc(desc_.Size));
        if (cpuShadow_) {
            if (!isDiscard) {
                std::memcpy(cpuShadow_, mapped_, desc_.Size);
            }
            cpuShadowActive_ = true;
            *ppbData = cpuShadow_ + OffsetToLock;
            return D3D_OK;
        }
    }
    *ppbData = static_cast<BYTE*>(mapped_) + OffsetToLock;
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE VkIndexBufferWrapper::GetDevice(void** ppDevice) {
    if (!ppDevice || !lifetime_ || !lifetime_->alive || !device_) return D3DERR_INVALIDCALL;
    device_->AddRef();
    *ppDevice = device_;
    return D3D_OK;
}

VkSwapChainWrapper::VkSwapChainWrapper(VkDeviceWrapper* dev)
    : device_(dev), lifetime_(dev ? dev->acquire_lifetime() : nullptr), refs_(1) {}

VkSwapChainWrapper::~VkSwapChainWrapper() {
    if (lifetime_) lifetime_->release();
}

HRESULT STDMETHODCALLTYPE VkSwapChainWrapper::Present(const RECT* s, const RECT* d, HWND h, const RGNDATA* r) {
    return (lifetime_ && lifetime_->alive && device_) ? device_->Present(s, d, h, r) : D3DERR_INVALIDCALL;
}

HRESULT STDMETHODCALLTYPE VkSwapChainWrapper::GetBackBuffer(UINT i, D3DBACKBUFFER_TYPE t, void** pp) {
    return (lifetime_ && lifetime_->alive && device_) ? device_->GetBackBuffer(i, t, pp) : D3DERR_INVALIDCALL;
}

// ---------------------------------------------------------------------------
// VkDeviceWrapper lifecycle & rendering internals
// ---------------------------------------------------------------------------
VkDeviceWrapper::VkDeviceWrapper(VkApiWrapper* api, UINT adapterOrdinal, VkPhysicalDevice physDev,
                                 const VkPhysicalDeviceProperties& props,
                                 const VkPhysicalDeviceFeatures& feats,
                                 const VkPhysicalDeviceMemoryProperties& memProps,
                                 HWND focusHwnd, const D3D8PresentParameters& pp)
    : api_(api), adapterOrdinal_(adapterOrdinal), physDev_(physDev),
      props_(props), feats_(feats), memProps_(memProps),
      focusHwnd_(focusHwnd), targetHwnd_(pp.hDeviceWindow ? pp.hDeviceWindow : focusHwnd),
      presentParams_(pp), lifetime_(new VkDeviceLifetime()), refs_(1) {
    uboAlign_ = (std::max)(VkDeviceSize{256}, props_.limits.minUniformBufferOffsetAlignment);
    init_default_states();
}

VkDeviceWrapper::~VkDeviceWrapper() {
    // 1. Wait for GPU idle BEFORE destroying ANY device-owned or bound wrapper resources.
    if (device_ && vk_.vkDeviceWaitIdle) {
        vk_.vkDeviceWaitIdle(device_);
    }
    renderPassActive_ = false;
    frameActive_ = false;

    // 2. Release internally held COM wrappers while VkDevice is still valid and idle.
    if (backBufferProxy_) { backBufferProxy_->Release(); backBufferProxy_ = nullptr; }
    if (activeRenderTarget_) { activeRenderTarget_->Release(); activeRenderTarget_ = nullptr; }
    if (activeDepthStencil_) { activeDepthStencil_->Release(); activeDepthStencil_ = nullptr; }
    for (std::uint32_t i = 0; i < kMaxTexStages; ++i) {
        if (boundTextures_[i]) { boundTextures_[i]->Release(); boundTextures_[i] = nullptr; }
    }
    if (lastStaticEnvMap_) { lastStaticEnvMap_->Release(); lastStaticEnvMap_ = nullptr; }
    for (std::uint32_t i = 0; i < kMaxStreams; ++i) {
        if (boundStreams_[i]) { boundStreams_[i]->Release(); boundStreams_[i] = nullptr; }
    }
    if (boundIndexBuffer_) { boundIndexBuffer_->Release(); boundIndexBuffer_ = nullptr; }

    // 3. Destroy all Vulkan device resources in strict spec order, then VkDevice.
    if (device_) {
        for (std::uint32_t i = 0; i < kFramesInFlight; ++i) {
            drain_deferred_destroy(i);
        }
        for (const auto& p : pipelineCache_) {
            if (p.pipeline != VK_NULL_U64) vk_.vkDestroyPipeline(device_, p.pipeline, nullptr);
        }
        pipelineCache_.clear();
        pipelineHashBuckets_.clear();
        lastPipeline_ = VK_NULL_U64;
        for (const auto& s : samplerCache_) {
            if (s.sampler != VK_NULL_U64) vk_.vkDestroySampler(device_, s.sampler, nullptr);
        }
        samplerCache_.clear();
        if (defaultSampler_ != VK_NULL_U64) {
            vk_.vkDestroySampler(device_, defaultSampler_, nullptr);
            defaultSampler_ = VK_NULL_U64;
        }
        if (pointClampSampler_ != VK_NULL_U64) {
            vk_.vkDestroySampler(device_, pointClampSampler_, nullptr);
            pointClampSampler_ = VK_NULL_U64;
        }
        if (linearClampSampler_ != VK_NULL_U64) {
            vk_.vkDestroySampler(device_, linearClampSampler_, nullptr);
            linearClampSampler_ = VK_NULL_U64;
        }
        for (auto& sm : shaderModules_) {
            if (sm != VK_NULL_U64) { vk_.vkDestroyShaderModule(device_, sm, nullptr); sm = VK_NULL_U64; }
        }
        for (std::uint32_t i = 0; i < kFramesInFlight; ++i) {
            auto& f = frames_[i];
            if (f.uniformMapped && f.uniformMemory != VK_NULL_U64) vk_.vkUnmapMemory(device_, f.uniformMemory);
            if (f.uniformBuffer != VK_NULL_U64) vk_.vkDestroyBuffer(device_, f.uniformBuffer, nullptr);
            if (f.uniformMemory != VK_NULL_U64) vk_.vkFreeMemory(device_, f.uniformMemory, nullptr);
            if (f.dynGeoMapped && f.dynGeoMemory != VK_NULL_U64) vk_.vkUnmapMemory(device_, f.dynGeoMemory);
            if (f.dynGeoBuffer != VK_NULL_U64) vk_.vkDestroyBuffer(device_, f.dynGeoBuffer, nullptr);
            if (f.dynGeoMemory != VK_NULL_U64) vk_.vkFreeMemory(device_, f.dynGeoMemory, nullptr);
            if (f.descriptorPool != VK_NULL_U64) vk_.vkDestroyDescriptorPool(device_, f.descriptorPool, nullptr);
            if (f.inFlight != VK_NULL_U64) vk_.vkDestroyFence(device_, f.inFlight, nullptr);
            if (f.renderFinished != VK_NULL_U64) vk_.vkDestroySemaphore(device_, f.renderFinished, nullptr);
            if (f.imageAvailable != VK_NULL_U64) vk_.vkDestroySemaphore(device_, f.imageAvailable, nullptr);
            if (f.commandPool != VK_NULL_U64) vk_.vkDestroyCommandPool(device_, f.commandPool, nullptr);
        }
        if (smaaAreaView_ != VK_NULL_U64) { vk_.vkDestroyImageView(device_, smaaAreaView_, nullptr); smaaAreaView_ = VK_NULL_U64; }
        if (smaaAreaImage_ != VK_NULL_U64) { vk_.vkDestroyImage(device_, smaaAreaImage_, nullptr); smaaAreaImage_ = VK_NULL_U64; }
        if (smaaAreaMemory_ != VK_NULL_U64) { vk_.vkFreeMemory(device_, smaaAreaMemory_, nullptr); smaaAreaMemory_ = VK_NULL_U64; }
        if (smaaSearchView_ != VK_NULL_U64) { vk_.vkDestroyImageView(device_, smaaSearchView_, nullptr); smaaSearchView_ = VK_NULL_U64; }
        if (smaaSearchImage_ != VK_NULL_U64) { vk_.vkDestroyImage(device_, smaaSearchImage_, nullptr); smaaSearchImage_ = VK_NULL_U64; }
        if (smaaSearchMemory_ != VK_NULL_U64) { vk_.vkFreeMemory(device_, smaaSearchMemory_, nullptr); smaaSearchMemory_ = VK_NULL_U64; }
        if (defaultWhiteView_ != VK_NULL_U64) vk_.vkDestroyImageView(device_, defaultWhiteView_, nullptr);
        if (defaultWhiteImage_ != VK_NULL_U64) vk_.vkDestroyImage(device_, defaultWhiteImage_, nullptr);
        if (defaultWhiteMemory_ != VK_NULL_U64) vk_.vkFreeMemory(device_, defaultWhiteMemory_, nullptr);
        if (defaultAttrBuffer_ != VK_NULL_U64) vk_.vkDestroyBuffer(device_, defaultAttrBuffer_, nullptr);
        if (defaultAttrMemory_ != VK_NULL_U64) vk_.vkFreeMemory(device_, defaultAttrMemory_, nullptr);
        if (transferPool_ != VK_NULL_U64) vk_.vkDestroyCommandPool(device_, transferPool_, nullptr);
        for (const auto& fb : offscreenFramebuffers_) {
            if (fb.framebuffer != VK_NULL_U64) vk_.vkDestroyFramebuffer(device_, fb.framebuffer, nullptr);
        }
        offscreenFramebuffers_.clear();
        for (const auto& rp : offscreenRenderPasses_) {
            if (rp.renderPass != VK_NULL_U64) vk_.vkDestroyRenderPass(device_, rp.renderPass, nullptr);
        }
        offscreenRenderPasses_.clear();
        destroy_swapchain_resources();
        if (pipelineLayout_ != VK_NULL_U64) vk_.vkDestroyPipelineLayout(device_, pipelineLayout_, nullptr);
        if (descSetLayout_ != VK_NULL_U64) vk_.vkDestroyDescriptorSetLayout(device_, descSetLayout_, nullptr);

        // Mark lifetime dead BEFORE vkDestroyDevice so any leaked child wrapper destroyed
        // later (e.g. during WM_DESTROY / DLL_PROCESS_DETACH) skips all Vulkan calls.
        if (lifetime_) lifetime_->alive = false;
        vk_.vkDestroyDevice(device_, nullptr);
        device_ = nullptr;
    } else if (lifetime_) {
        lifetime_->alive = false;
    }

    // 4. Destroy VkSurfaceKHR AFTER swapchain & VkDevice, BEFORE VkInstance.
    if (surface_ != VK_NULL_U64 && api_ && api_->instance() && api_->inst().vkDestroySurfaceKHR) {
        api_->inst().vkDestroySurfaceKHR(api_->instance(), surface_, nullptr);
        surface_ = VK_NULL_U64;
    }
    if (lifetime_) { lifetime_->release(); lifetime_ = nullptr; }
    if (api_) { api_->Release(); api_ = nullptr; }
}

HRESULT STDMETHODCALLTYPE VkDeviceWrapper::GetDirect3D(void** ppD3D8) {
    if (!ppD3D8 || !api_) return D3DERR_INVALIDCALL;
    api_->AddRef();
    *ppD3D8 = api_;
    return D3D_OK;
}

bool VkDeviceWrapper::initialize() {
    const auto& inst = api_->inst();
    if (!targetHwnd_) return false;

    if (!presentParams_.Windowed) {
        dxg_configure_borderless_fullscreen_window(targetHwnd_, nullptr);
    }

#ifdef _WIN32
    VkWin32SurfaceCreateInfoKHR sci{};
    sci.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
    sci.hinstance = GetModuleHandleA(nullptr);
    sci.hwnd = targetHwnd_;
    if (inst.vkCreateWin32SurfaceKHR(api_->instance(), &sci, nullptr, &surface_) != VK_SUCCESS) {
        return false;
    }
#else
    if (!SDL_Vulkan_CreateSurface(reinterpret_cast<SDL_Window*>(targetHwnd_),
                                  api_->instance(), nullptr, &surface_)) {
        return false;
    }
#endif

    std::uint32_t qfCount = 0;
    inst.vkGetPhysicalDeviceQueueFamilyProperties(physDev_, &qfCount, nullptr);
    if (qfCount == 0) return false;
    PodVec<VkQueueFamilyProperties> qfs;
    qfs.resize(qfCount);
    inst.vkGetPhysicalDeviceQueueFamilyProperties(physDev_, &qfCount, qfs.data());

    graphicsQueueFamily_ = 0xFFFFFFFFu;
    presentQueueFamily_ = 0xFFFFFFFFu;
    for (std::uint32_t i = 0; i < qfCount; ++i) {
        if ((qfs[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0u && graphicsQueueFamily_ == 0xFFFFFFFFu) {
            graphicsQueueFamily_ = i;
        }
        VkBool32 presentSupport = VK_FALSE;
        if (inst.vkGetPhysicalDeviceSurfaceSupportKHR) {
            inst.vkGetPhysicalDeviceSurfaceSupportKHR(physDev_, i, surface_, &presentSupport);
        }
        if (presentSupport == VK_TRUE && (qfs[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0u) {
            graphicsQueueFamily_ = i;
            presentQueueFamily_ = i;
            break;
        }
        if (presentSupport == VK_TRUE && presentQueueFamily_ == 0xFFFFFFFFu) {
            presentQueueFamily_ = i;
        }
    }
    if (graphicsQueueFamily_ == 0xFFFFFFFFu) return false;
    if (presentQueueFamily_ == 0xFFFFFFFFu) presentQueueFamily_ = graphicsQueueFamily_;

    // Load modern graphics options (XeGTAO, Real-Time Reflections, Volumetric Smoke).
    modernOpts_ = nr::graphics::get_cached_modern_gfx_options(true);
    startTickMs_ = monotonic_ms();

    // Select depth-stencil format: prefer D24_UNORM_S8_UINT, fallback D32_SFLOAT_S8_UINT.
    depthFormat_ = VK_FORMAT_D24_UNORM_S8_UINT;
    depthSampledSupported_ = true;
    if (inst.vkGetPhysicalDeviceFormatProperties) {
        VkFormatProperties fp{};
        inst.vkGetPhysicalDeviceFormatProperties(physDev_, VK_FORMAT_D24_UNORM_S8_UINT, &fp);
        if ((fp.optimalTilingFeatures & VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT) == 0u) {
            depthFormat_ = VK_FORMAT_D32_SFLOAT_S8_UINT;
            inst.vkGetPhysicalDeviceFormatProperties(physDev_, depthFormat_, &fp);
        }
        depthSampledSupported_ = (fp.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT) != 0u;
    }

    const float qPrio = 1.0f;
    VkDeviceQueueCreateInfo qcis[2]{};
    std::uint32_t qciCount = 1;
    qcis[0].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    qcis[0].queueFamilyIndex = graphicsQueueFamily_;
    qcis[0].queueCount = 1;
    qcis[0].pQueuePriorities = &qPrio;
    if (presentQueueFamily_ != graphicsQueueFamily_) {
        qcis[1].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        qcis[1].queueFamilyIndex = presentQueueFamily_;
        qcis[1].queueCount = 1;
        qcis[1].pQueuePriorities = &qPrio;
        qciCount = 2;
    }

    VkPhysicalDeviceFeatures enabledFeats{};
    enabledFeats.samplerAnisotropy = feats_.samplerAnisotropy;
    enabledFeats.textureCompressionBC = feats_.textureCompressionBC;
    enabledFeats.fillModeNonSolid = feats_.fillModeNonSolid;

    const char* devExts[2] = {"VK_KHR_swapchain", nullptr};
    std::uint32_t devExtCount = 1u;
#ifdef __APPLE__
    if (inst.vkEnumerateDeviceExtensionProperties) {
        std::uint32_t propCount = 0;
        if (inst.vkEnumerateDeviceExtensionProperties(physDev_, nullptr, &propCount, nullptr) == VK_SUCCESS && propCount > 0) {
            PodVec<VkExtensionProperties> props;
            props.resize(propCount);
            if (inst.vkEnumerateDeviceExtensionProperties(physDev_, nullptr, &propCount, props.data()) == VK_SUCCESS) {
                for (std::uint32_t i = 0; i < propCount; ++i) {
                    if (std::strcmp(props[i].extensionName, VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME) == 0) {
                        devExts[devExtCount++] = VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME;
                        break;
                    }
                }
            }
        }
    }
#endif
    VkDeviceCreateInfo dci{};
    dci.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    dci.queueCreateInfoCount = qciCount;
    dci.pQueueCreateInfos = qcis;
    dci.enabledExtensionCount = devExtCount;
    dci.ppEnabledExtensionNames = devExts;
    dci.pEnabledFeatures = &enabledFeats;

    if (inst.vkCreateDevice(physDev_, &dci, nullptr, &device_) != VK_SUCCESS || !device_) {
        return false;
    }
    if (!vk_.load_device(inst.vkGetDeviceProcAddr, device_)) return false;

    vk_.vkGetDeviceQueue(device_, graphicsQueueFamily_, 0, &graphicsQueue_);
    vk_.vkGetDeviceQueue(device_, presentQueueFamily_, 0, &presentQueue_);

    VkCommandPoolCreateInfo tpci{};
    tpci.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    tpci.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT | VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    tpci.queueFamilyIndex = graphicsQueueFamily_;
    if (vk_.vkCreateCommandPool(device_, &tpci, nullptr, &transferPool_) != VK_SUCCESS) return false;

    if (!create_descriptor_and_pipeline_layouts()) return false;
    if (!load_spirv_shader_modules()) return false;
    if (!create_default_white_texture()) return false;
    if (!create_default_attr_buffer()) return false;
    if (!create_swapchain_resources()) return false;
    if (!create_frame_resources()) return false;

    viewport_ = {0u, 0u, swapchainExtent_.width, swapchainExtent_.height, 0.0f, 1.0f};
    return true;
}

bool VkDeviceWrapper::create_descriptor_and_pipeline_layouts() {
    // Unified single-set layout matching common.hlsli:
    //   bindings 0..3  : UNIFORM_BUFFER_DYNAMIC (FrameCB, LightMaterialCB, EffectCB, DynLightCB)
    //   bindings 4..7  : SAMPLED_IMAGE          (gTex0..gTex3)
    //   bindings 8..11 : SAMPLER                (gSamp0..gSamp3)
    VkDescriptorSetLayoutBinding bindings[12]{};
    for (std::uint32_t i = 0; i < 4u; ++i) {
        bindings[i] = {i, kVkDescTypeUniformBufferDynamic, 1u,
                       VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
        bindings[4u + i] = {4u + i, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1u,
                            VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
        bindings[8u + i] = {8u + i, VK_DESCRIPTOR_TYPE_SAMPLER, 1u,
                            VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
    }

    VkDescriptorSetLayoutCreateInfo dlci{};
    dlci.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    dlci.bindingCount = 12;
    dlci.pBindings = bindings;
    if (vk_.vkCreateDescriptorSetLayout(device_, &dlci, nullptr, &descSetLayout_) != VK_SUCCESS) {
        return false;
    }

    VkPipelineLayoutCreateInfo plci{};
    plci.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    plci.setLayoutCount = 1;
    plci.pSetLayouts = &descSetLayout_;
    return vk_.vkCreatePipelineLayout(device_, &plci, nullptr, &pipelineLayout_) == VK_SUCCESS;
}

bool VkDeviceWrapper::load_spirv_shader_modules() {
    const std::size_t count = static_cast<std::size_t>(ShaderId::Count);
    for (std::size_t i = 0; i < count; ++i) {
        const auto& blob = shaders::get_compiled_shader(static_cast<ShaderId>(i));
        if (!blob.spirv_words || blob.spirv_word_count == 0 || blob.spirv_words[0] != kSpirvMagic) {
            return false;
        }
        VkShaderModuleCreateInfo smci{};
        smci.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        smci.codeSize = blob.spirv_word_count * sizeof(std::uint32_t);
        smci.pCode = blob.spirv_words;
        if (vk_.vkCreateShaderModule(device_, &smci, nullptr, &shaderModules_[i]) != VK_SUCCESS) {
            return false;
        }
    }
    return true;
}

bool VkDeviceWrapper::create_default_white_texture() {
    if (!create_image_2d(1, 1, 1, VK_FORMAT_B8G8R8A8_UNORM,
                         VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                         VK_IMAGE_ASPECT_COLOR_BIT, defaultWhiteImage_, defaultWhiteMemory_, defaultWhiteView_)) {
        return false;
    }
    const std::uint8_t white[4] = {255, 255, 255, 255};
    VkImageLayout lay = VK_IMAGE_LAYOUT_UNDEFINED;
    upload_image_mip(defaultWhiteImage_, lay, 0, 1, 1, D3DFMT_A8R8G8B8, white);

    // Canonical default sampler for unbound texture stages so descriptor cache keys stay compact.
    VkSamplerCreateInfo sci{};
    sci.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    sci.magFilter = VK_FILTER_LINEAR;
    sci.minFilter = VK_FILTER_LINEAR;
    sci.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
    sci.addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    sci.addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    sci.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    sci.anisotropyEnable = VK_FALSE;
    sci.maxAnisotropy = 1.0f;
    sci.minLod = 0.0f;
    sci.maxLod = VK_LOD_CLAMP_NONE;
    sci.borderColor = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
    if (vk_.vkCreateSampler(device_, &sci, nullptr, &defaultSampler_) != VK_SUCCESS) return false;

    // Dedicated point-clamp and linear-clamp samplers for XeGTAO, reflections, and soft smoke depth.
    VkSamplerCreateInfo psci = sci;
    psci.magFilter = VK_FILTER_NEAREST;
    psci.minFilter = VK_FILTER_NEAREST;
    psci.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    psci.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    psci.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    psci.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    psci.maxLod = 0.0f;
    if (vk_.vkCreateSampler(device_, &psci, nullptr, &pointClampSampler_) != VK_SUCCESS) return false;

    VkSamplerCreateInfo lsci = psci;
    lsci.magFilter = VK_FILTER_LINEAR;
    lsci.minFilter = VK_FILTER_LINEAR;
    lsci.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
    return vk_.vkCreateSampler(device_, &lsci, nullptr, &linearClampSampler_) == VK_SUCCESS;
}

bool VkDeviceWrapper::create_smaa_lut_textures() {
    if (smaaAreaImage_ != VK_NULL_U64 && smaaAreaView_ != VK_NULL_U64 &&
        smaaSearchImage_ != VK_NULL_U64 && smaaSearchView_ != VK_NULL_U64) {
        return true;
    }

    auto cleanup_luts = [&]() {
        if (smaaAreaView_ != VK_NULL_U64) { vk_.vkDestroyImageView(device_, smaaAreaView_, nullptr); smaaAreaView_ = VK_NULL_U64; }
        if (smaaAreaImage_ != VK_NULL_U64) { vk_.vkDestroyImage(device_, smaaAreaImage_, nullptr); smaaAreaImage_ = VK_NULL_U64; }
        if (smaaAreaMemory_ != VK_NULL_U64) { vk_.vkFreeMemory(device_, smaaAreaMemory_, nullptr); smaaAreaMemory_ = VK_NULL_U64; }
        if (smaaSearchView_ != VK_NULL_U64) { vk_.vkDestroyImageView(device_, smaaSearchView_, nullptr); smaaSearchView_ = VK_NULL_U64; }
        if (smaaSearchImage_ != VK_NULL_U64) { vk_.vkDestroyImage(device_, smaaSearchImage_, nullptr); smaaSearchImage_ = VK_NULL_U64; }
        if (smaaSearchMemory_ != VK_NULL_U64) { vk_.vkFreeMemory(device_, smaaSearchMemory_, nullptr); smaaSearchMemory_ = VK_NULL_U64; }
    };

    if (!create_image_2d(smaa::kAreaTexWidth, smaa::kAreaTexHeight, 1u, VK_FORMAT_R8G8_UNORM,
                         VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                         VK_IMAGE_ASPECT_COLOR_BIT, smaaAreaImage_, smaaAreaMemory_, smaaAreaView_)) {
        cleanup_luts();
        return false;
    }
    if (!create_image_2d(smaa::kSearchTexWidth, smaa::kSearchTexHeight, 1u, VK_FORMAT_R8_UNORM,
                         VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                         VK_IMAGE_ASPECT_COLOR_BIT, smaaSearchImage_, smaaSearchMemory_, smaaSearchView_)) {
        cleanup_luts();
        return false;
    }

    const VkDeviceSize areaOff = 0u;
    const VkDeviceSize searchOff = (static_cast<VkDeviceSize>(smaa::kAreaTexSize) + 15u) & ~VkDeviceSize{15u};
    const VkDeviceSize totalBytes = searchOff + static_cast<VkDeviceSize>(smaa::kSearchTexSize);

    VkBuffer stagingBuf = VK_NULL_U64;
    VkDeviceMemory stagingMem = VK_NULL_U64;
    void* mapped = nullptr;
    if (!create_buffer(totalBytes, VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                       VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                       stagingBuf, stagingMem, &mapped) || !mapped) {
        cleanup_luts();
        return false;
    }
    auto* dst = static_cast<std::uint8_t*>(mapped);
    std::memcpy(dst + areaOff, smaa::kAreaTexBytes, smaa::kAreaTexSize);
    std::memcpy(dst + searchOff, smaa::kSearchTexBytes, smaa::kSearchTexSize);
    vk_.vkUnmapMemory(device_, stagingMem);

    VkCommandBuffer cmd = begin_one_time_commands();
    if (!cmd) {
        vk_.vkDestroyBuffer(device_, stagingBuf, nullptr);
        vk_.vkFreeMemory(device_, stagingMem, nullptr);
        cleanup_luts();
        return false;
    }

    transition_image_layout(cmd, smaaAreaImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    transition_image_layout(cmd, smaaSearchImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

    VkBufferImageCopy areaRegion{};
    areaRegion.bufferOffset = areaOff;
    areaRegion.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0u, 0u, 1u};
    areaRegion.imageOffset = {0, 0, 0};
    areaRegion.imageExtent = {smaa::kAreaTexWidth, smaa::kAreaTexHeight, 1u};
    vk_.vkCmdCopyBufferToImage(cmd, stagingBuf, smaaAreaImage_,
                               VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1u, &areaRegion);

    VkBufferImageCopy searchRegion{};
    searchRegion.bufferOffset = searchOff;
    searchRegion.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0u, 0u, 1u};
    searchRegion.imageOffset = {0, 0, 0};
    searchRegion.imageExtent = {smaa::kSearchTexWidth, smaa::kSearchTexHeight, 1u};
    vk_.vkCmdCopyBufferToImage(cmd, stagingBuf, smaaSearchImage_,
                               VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1u, &searchRegion);

    transition_image_layout(cmd, smaaAreaImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    transition_image_layout(cmd, smaaSearchImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

    end_one_time_commands(cmd);
    vk_.vkDestroyBuffer(device_, stagingBuf, nullptr);
    vk_.vkFreeMemory(device_, stagingMem, nullptr);
    return true;
}

bool VkDeviceWrapper::create_default_attr_buffer() {
    // 64 bytes of constant default vertex attributes bound on kDefaultAttrBinding (instance rate, stride 0):
    //   offset  0 : default normal (0, 0, 1, 0)
    //   offset 16 : default color  (1, 1, 1, 1)
    //   offset 32 : default zero   (0, 0, 0, 0)
    const float defaults[16] = {
        0.0f, 0.0f, 1.0f, 0.0f,
        1.0f, 1.0f, 1.0f, 1.0f,
        0.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.0f
    };
    void* mapped = nullptr;
    if (!create_buffer(sizeof(defaults), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
                       VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                       defaultAttrBuffer_, defaultAttrMemory_, &mapped) || !mapped) {
        return false;
    }
    std::memcpy(mapped, defaults, sizeof(defaults));
    vk_.vkUnmapMemory(device_, defaultAttrMemory_);
    return true;
}

bool VkDeviceWrapper::create_swapchain_resources() {
#ifdef _WIN32
    if (targetHwnd_ && !IsWindow(targetHwnd_)) return false;
#endif
    const auto& inst = api_->inst();
    VkSurfaceCapabilitiesKHR caps{};
    if (inst.vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physDev_, surface_, &caps) != VK_SUCCESS) {
        return false;
    }
    if (caps.maxImageExtent.width == 0u || caps.maxImageExtent.height == 0u) {
        return false;
    }

    swapchainFormat_ = VK_FORMAT_B8G8R8A8_UNORM;
    VkColorSpaceKHR colorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;
    std::uint32_t fmtCount = 0;
    if (inst.vkGetPhysicalDeviceSurfaceFormatsKHR(physDev_, surface_, &fmtCount, nullptr) == VK_SUCCESS && fmtCount > 0) {
        PodVec<VkSurfaceFormatKHR> fmts;
        fmts.resize(fmtCount);
        inst.vkGetPhysicalDeviceSurfaceFormatsKHR(physDev_, surface_, &fmtCount, fmts.data());
        swapchainFormat_ = fmts[0].format;
        colorSpace = fmts[0].colorSpace;
        for (const auto& f : fmts) {
            if (f.format == VK_FORMAT_B8G8R8A8_UNORM && f.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
                swapchainFormat_ = f.format;
                colorSpace = f.colorSpace;
                break;
            }
        }
    }

    if (caps.currentExtent.width != 0xFFFFFFFFu && caps.currentExtent.width > 0 && caps.currentExtent.height > 0) {
        swapchainExtent_ = caps.currentExtent;
    } else {
#ifdef _WIN32
        RECT cr{};
        GetClientRect(targetHwnd_, &cr);
        const std::uint32_t cw = static_cast<std::uint32_t>((std::max)(1L, cr.right - cr.left));
        const std::uint32_t ch = static_cast<std::uint32_t>((std::max)(1L, cr.bottom - cr.top));
#else
        int pw = 0;
        int ph = 0;
        if (targetHwnd_) {
            SDL_GetWindowSizeInPixels(reinterpret_cast<SDL_Window*>(targetHwnd_), &pw, &ph);
        }
        const std::uint32_t cw = static_cast<std::uint32_t>((std::max)(1, pw));
        const std::uint32_t ch = static_cast<std::uint32_t>((std::max)(1, ph));
#endif
        swapchainExtent_.width = presentParams_.BackBufferWidth > 0 ? presentParams_.BackBufferWidth : cw;
        swapchainExtent_.height = presentParams_.BackBufferHeight > 0 ? presentParams_.BackBufferHeight : ch;
        swapchainExtent_.width = (std::max)(caps.minImageExtent.width, (std::min)(caps.maxImageExtent.width, swapchainExtent_.width));
        swapchainExtent_.height = (std::max)(caps.minImageExtent.height, (std::min)(caps.maxImageExtent.height, swapchainExtent_.height));
    }

    std::uint32_t imageCount = caps.minImageCount + 1u;
    if (caps.maxImageCount > 0 && imageCount > caps.maxImageCount) imageCount = caps.maxImageCount;

    VkPresentModeKHR presentMode = VK_PRESENT_MODE_FIFO_KHR;
    const bool wantVsync =
        (presentParams_.FullScreen_PresentationInterval == D3DPRESENT_INTERVAL_ONE) ||
        (presentParams_.SwapEffect == 4u);
    if (!wantVsync && inst.vkGetPhysicalDeviceSurfacePresentModesKHR) {
        std::uint32_t pmCount = 0;
        if (inst.vkGetPhysicalDeviceSurfacePresentModesKHR(physDev_, surface_, &pmCount, nullptr) == VK_SUCCESS && pmCount > 0) {
            PodVec<VkPresentModeKHR> modes;
            modes.resize(pmCount);
            if (inst.vkGetPhysicalDeviceSurfacePresentModesKHR(physDev_, surface_, &pmCount, modes.data()) == VK_SUCCESS) {
                for (const auto m : modes) {
                    if (m == VK_PRESENT_MODE_IMMEDIATE_KHR) {
                        presentMode = VK_PRESENT_MODE_IMMEDIATE_KHR;
                        break;
                    }
                    if (m == VK_PRESENT_MODE_MAILBOX_KHR) {
                        presentMode = VK_PRESENT_MODE_MAILBOX_KHR;
                    }
                }
            }
        }
    }

    VkSwapchainCreateInfoKHR sci{};
    sci.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    sci.surface = surface_;
    sci.minImageCount = imageCount;
    sci.imageFormat = swapchainFormat_;
    sci.imageColorSpace = colorSpace;
    sci.imageExtent = swapchainExtent_;
    sci.imageArrayLayers = 1;
    swapchainSupportsTransferSrc_ = (caps.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_SRC_BIT) != 0u;
    swapchainSupportsTransferDst_ = (caps.supportedUsageFlags & VK_IMAGE_USAGE_TRANSFER_DST_BIT) != 0u;
    sci.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                     (caps.supportedUsageFlags & (VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT));
    const std::uint32_t qFamilies[2] = {graphicsQueueFamily_, presentQueueFamily_};
    if (graphicsQueueFamily_ != presentQueueFamily_) {
        sci.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        sci.queueFamilyIndexCount = 2;
        sci.pQueueFamilyIndices = qFamilies;
    } else {
        sci.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }
    sci.preTransform = caps.currentTransform;
    sci.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    sci.presentMode = presentMode;
    sci.clipped = VK_TRUE;

    if (vk_.vkCreateSwapchainKHR(device_, &sci, nullptr, &swapchain_) != VK_SUCCESS) return false;

    std::uint32_t scImgCount = 0;
    vk_.vkGetSwapchainImagesKHR(device_, swapchain_, &scImgCount, nullptr);
    swapchainImages_.resize(scImgCount);
    swapchainImageViews_.resize(scImgCount);
    swapchainLayouts_.resize(scImgCount);
    swapchainFramebuffers_.resize(scImgCount);
    vk_.vkGetSwapchainImagesKHR(device_, swapchain_, &scImgCount, swapchainImages_.data());

    for (std::uint32_t i = 0; i < scImgCount; ++i) {
        swapchainLayouts_[i] = VK_IMAGE_LAYOUT_UNDEFINED;
        VkImageViewCreateInfo ivci{};
        ivci.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        ivci.image = swapchainImages_[i];
        ivci.viewType = VK_IMAGE_VIEW_TYPE_2D;
        ivci.format = swapchainFormat_;
        ivci.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u, 0u, 1u};
        if (vk_.vkCreateImageView(device_, &ivci, nullptr, &swapchainImageViews_[i]) != VK_SUCCESS) {
            return false;
        }
    }

    const bool needDepthSampling =
        (modernOpts_.enableXeGTAO || modernOpts_.enableVolumetricSmoke || modernOpts_.enableSmaaT2x) && depthSampledSupported_;
    const VkFlags depthUsage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT |
        (needDepthSampling ? (VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT) : 0u);
    const VkFlags depthFullAspect = vk_format_has_stencil(depthFormat_)
        ? (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT)
        : VK_IMAGE_ASPECT_DEPTH_BIT;
    if (!create_image_2d(swapchainExtent_.width, swapchainExtent_.height, 1, depthFormat_,
                         depthUsage, depthFullAspect,
                         depthImage_, depthMemory_, depthImageView_)) {
        return false;
    }

    if (needDepthSampling) {
        if (!create_image_2d(swapchainExtent_.width, swapchainExtent_.height, 1, depthFormat_,
                             VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
                             VK_IMAGE_ASPECT_DEPTH_BIT,
                             depthCopyImage_, depthCopyMemory_, depthCopyView_)) {
            depthCopyImage_ = VK_NULL_U64;
            depthCopyMemory_ = VK_NULL_U64;
            depthCopyView_ = VK_NULL_U64;
        }
        depthCopyLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;
    }

    if (modernOpts_.enableXeGTAO && depthCopyView_ != VK_NULL_U64) {
        const std::uint32_t aoW = (std::max)(1u, swapchainExtent_.width / 2u);
        const std::uint32_t aoH = (std::max)(1u, swapchainExtent_.height / 2u);
        xegtaoExtent_ = {aoW, aoH};
        if (!create_image_2d(aoW, aoH, 1, VK_FORMAT_R8G8B8A8_UNORM,
                             VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
                             VK_IMAGE_ASPECT_COLOR_BIT,
                             xegtaoRawImage_, xegtaoRawMemory_, xegtaoRawView_)) {
            xegtaoRawImage_ = VK_NULL_U64;
            xegtaoRawMemory_ = VK_NULL_U64;
            xegtaoRawView_ = VK_NULL_U64;
        }
        xegtaoRawLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;
    }

    const bool needSceneColorCopy =
        (modernOpts_.enableRealtimeReflections || modernOpts_.enableSmaaT2x) && swapchainSupportsTransferSrc_;
    if (needSceneColorCopy) {
        if (!create_image_2d(
                swapchainExtent_.width, swapchainExtent_.height, 1, swapchainFormat_,
                VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
                VK_IMAGE_ASPECT_COLOR_BIT,
                sceneColorCopyImage_, sceneColorCopyMemory_, sceneColorCopyView_)) {
            sceneColorCopyImage_ = VK_NULL_U64;
            sceneColorCopyMemory_ = VK_NULL_U64;
            sceneColorCopyView_ = VK_NULL_U64;
        }
        sceneColorCopyLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;
    }

    if (modernOpts_.enableRealtimeReflections && sceneColorCopyView_ != VK_NULL_U64) {
        const bool okRefl = create_image_2d(
            kRtReflectSize, kRtReflectSize, 1, VK_FORMAT_R8G8B8A8_UNORM,
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
            VK_IMAGE_ASPECT_COLOR_BIT,
            rtReflectImage_, rtReflectMemory_, rtReflectView_);
        const bool okTemp = okRefl && create_image_2d(
            kRtReflectSize, kRtReflectSize, 1, VK_FORMAT_R8G8B8A8_UNORM,
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
            VK_IMAGE_ASPECT_COLOR_BIT,
            rtReflectTempImage_, rtReflectTempMemory_, rtReflectTempView_);
        if (!okTemp) {
            if (rtReflectTempView_ != VK_NULL_U64) { vk_.vkDestroyImageView(device_, rtReflectTempView_, nullptr); rtReflectTempView_ = VK_NULL_U64; }
            if (rtReflectTempImage_ != VK_NULL_U64) { vk_.vkDestroyImage(device_, rtReflectTempImage_, nullptr); rtReflectTempImage_ = VK_NULL_U64; }
            if (rtReflectTempMemory_ != VK_NULL_U64) { vk_.vkFreeMemory(device_, rtReflectTempMemory_, nullptr); rtReflectTempMemory_ = VK_NULL_U64; }
            if (rtReflectView_ != VK_NULL_U64) { vk_.vkDestroyImageView(device_, rtReflectView_, nullptr); rtReflectView_ = VK_NULL_U64; }
            if (rtReflectImage_ != VK_NULL_U64) { vk_.vkDestroyImage(device_, rtReflectImage_, nullptr); rtReflectImage_ = VK_NULL_U64; }
            if (rtReflectMemory_ != VK_NULL_U64) { vk_.vkFreeMemory(device_, rtReflectMemory_, nullptr); rtReflectMemory_ = VK_NULL_U64; }
        }
        rtReflectLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;
        rtReflectTempLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;
        rtReflectReady_ = false;
    }

    smaaHistoryValid_ = false;
    smaaHistoryIdx_ = 0u;
    if (modernOpts_.enableSmaaT2x && swapchainSupportsTransferSrc_ && swapchainSupportsTransferDst_ &&
        depthCopyView_ != VK_NULL_U64 && sceneColorCopyView_ != VK_NULL_U64) {
        const VkFlags smaaUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                                  VK_IMAGE_USAGE_SAMPLED_BIT |
                                  VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
        const bool okLut = create_smaa_lut_textures();
        const bool okEdges = okLut && create_image_2d(
            swapchainExtent_.width, swapchainExtent_.height, 1u, VK_FORMAT_R8G8B8A8_UNORM,
            smaaUsage, VK_IMAGE_ASPECT_COLOR_BIT,
            smaaEdgesImage_, smaaEdgesMemory_, smaaEdgesView_);
        const bool okWeights = okEdges && create_image_2d(
            swapchainExtent_.width, swapchainExtent_.height, 1u, VK_FORMAT_R8G8B8A8_UNORM,
            smaaUsage, VK_IMAGE_ASPECT_COLOR_BIT,
            smaaWeightsImage_, smaaWeightsMemory_, smaaWeightsView_);
        const bool okBlend = okWeights && create_image_2d(
            swapchainExtent_.width, swapchainExtent_.height, 1u, VK_FORMAT_R8G8B8A8_UNORM,
            smaaUsage, VK_IMAGE_ASPECT_COLOR_BIT,
            smaaBlendImage_, smaaBlendMemory_, smaaBlendView_);
        const bool okHist0 = okBlend && create_image_2d(
            swapchainExtent_.width, swapchainExtent_.height, 1u, VK_FORMAT_R8G8B8A8_UNORM,
            smaaUsage, VK_IMAGE_ASPECT_COLOR_BIT,
            smaaHistoryImage_[0], smaaHistoryMemory_[0], smaaHistoryView_[0]);
        const bool okHist1 = okHist0 && create_image_2d(
            swapchainExtent_.width, swapchainExtent_.height, 1u, VK_FORMAT_R8G8B8A8_UNORM,
            smaaUsage, VK_IMAGE_ASPECT_COLOR_BIT,
            smaaHistoryImage_[1], smaaHistoryMemory_[1], smaaHistoryView_[1]);
        if (!okHist1) {
            auto destroy_smaa_target = [&](VkImage& img, VkDeviceMemory& mem, VkImageView& view) {
                if (view != VK_NULL_U64) { vk_.vkDestroyImageView(device_, view, nullptr); view = VK_NULL_U64; }
                if (img != VK_NULL_U64) { vk_.vkDestroyImage(device_, img, nullptr); img = VK_NULL_U64; }
                if (mem != VK_NULL_U64) { vk_.vkFreeMemory(device_, mem, nullptr); mem = VK_NULL_U64; }
            };
            destroy_smaa_target(smaaHistoryImage_[1], smaaHistoryMemory_[1], smaaHistoryView_[1]);
            destroy_smaa_target(smaaHistoryImage_[0], smaaHistoryMemory_[0], smaaHistoryView_[0]);
            destroy_smaa_target(smaaBlendImage_, smaaBlendMemory_, smaaBlendView_);
            destroy_smaa_target(smaaWeightsImage_, smaaWeightsMemory_, smaaWeightsView_);
            destroy_smaa_target(smaaEdgesImage_, smaaEdgesMemory_, smaaEdgesView_);
        }
        smaaEdgesLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;
        smaaWeightsLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;
        smaaBlendLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;
        smaaHistoryLayout_[0] = VK_IMAGE_LAYOUT_UNDEFINED;
        smaaHistoryLayout_[1] = VK_IMAGE_LAYOUT_UNDEFINED;
    }

    // Main render pass: LOAD_OP_LOAD / STORE_OP_STORE so Clear() and multi-pass draws preserve contents.
    VkAttachmentDescription atts[2]{};
    atts[0].format = swapchainFormat_;
    atts[0].samples = VK_SAMPLE_COUNT_1_BIT;
    atts[0].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    atts[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    atts[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    atts[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    atts[0].initialLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    atts[0].finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    atts[1].format = depthFormat_;
    atts[1].samples = VK_SAMPLE_COUNT_1_BIT;
    atts[1].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    atts[1].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    atts[1].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    atts[1].stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;
    atts[1].initialLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    atts[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

    VkAttachmentReference colorRef{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    VkAttachmentReference depthRef{1, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL};
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &colorRef;
    subpass.pDepthStencilAttachment = &depthRef;

    VkSubpassDependency dep{};
    dep.srcSubpass = VK_SUBPASS_EXTERNAL;
    dep.dstSubpass = 0;
    dep.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                       VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
                       VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
    dep.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    dep.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                       VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
                       VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
    dep.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
                        VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT |
                        VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

    VkRenderPassCreateInfo rpci{};
    rpci.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    rpci.attachmentCount = 2;
    rpci.pAttachments = atts;
    rpci.subpassCount = 1;
    rpci.pSubpasses = &subpass;
    rpci.dependencyCount = 1;
    rpci.pDependencies = &dep;
    if (vk_.vkCreateRenderPass(device_, &rpci, nullptr, &mainRenderPass_) != VK_SUCCESS) return false;

    for (std::uint32_t i = 0; i < scImgCount; ++i) {
        VkImageView fbAtts[2] = {swapchainImageViews_[i], depthImageView_};
        VkFramebufferCreateInfo fbci{};
        fbci.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        fbci.renderPass = mainRenderPass_;
        fbci.attachmentCount = 2;
        fbci.pAttachments = fbAtts;
        fbci.width = swapchainExtent_.width;
        fbci.height = swapchainExtent_.height;
        fbci.layers = 1;
        if (vk_.vkCreateFramebuffer(device_, &fbci, nullptr, &swapchainFramebuffers_[i]) != VK_SUCCESS) {
            return false;
        }
    }

    // Transition initial depth image to DEPTH_STENCIL_ATTACHMENT_OPTIMAL once.
    VkCommandBuffer cmd = begin_one_time_commands();
    transition_image_layout(cmd, depthImage_, VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT,
                            0, 1, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
    end_one_time_commands(cmd);
    viewport_ = {0u, 0u, swapchainExtent_.width, swapchainExtent_.height, 0.0f, 1.0f};
    return true;
}

void VkDeviceWrapper::destroy_swapchain_resources() {
    if (!device_) return;
    // Pipelines reference mainRenderPass_; destroy them before destroying the render pass.
    for (const auto& p : pipelineCache_) {
        if (p.pipeline != VK_NULL_U64) vk_.vkDestroyPipeline(device_, p.pipeline, nullptr);
    }
    pipelineCache_.clear();
    pipelineHashBuckets_.clear();
    lastPipeline_ = VK_NULL_U64;
    cachedPipeline_ = VK_NULL_U64;
    pipelineDirty_ = true;
    viewportDirty_ = true;
    frameCbDirty_ = true;
    if (backBufferProxy_) {
        backBufferProxy_->Release();
        backBufferProxy_ = nullptr;
    }
    for (auto fb : swapchainFramebuffers_) {
        if (fb != VK_NULL_U64) vk_.vkDestroyFramebuffer(device_, fb, nullptr);
    }
    swapchainFramebuffers_.clear();
    if (mainRenderPass_ != VK_NULL_U64) {
        vk_.vkDestroyRenderPass(device_, mainRenderPass_, nullptr);
        mainRenderPass_ = VK_NULL_U64;
    }
    if (xegtaoRawView_ != VK_NULL_U64) {
        invalidate_framebuffers_for_view(xegtaoRawView_);
        vk_.vkDestroyImageView(device_, xegtaoRawView_, nullptr);
        xegtaoRawView_ = VK_NULL_U64;
    }
    if (xegtaoRawImage_ != VK_NULL_U64) { vk_.vkDestroyImage(device_, xegtaoRawImage_, nullptr); xegtaoRawImage_ = VK_NULL_U64; }
    if (xegtaoRawMemory_ != VK_NULL_U64) { vk_.vkFreeMemory(device_, xegtaoRawMemory_, nullptr); xegtaoRawMemory_ = VK_NULL_U64; }
    xegtaoRawLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;

    if (rtReflectView_ != VK_NULL_U64) {
        invalidate_framebuffers_for_view(rtReflectView_);
        vk_.vkDestroyImageView(device_, rtReflectView_, nullptr);
        rtReflectView_ = VK_NULL_U64;
    }
    if (rtReflectImage_ != VK_NULL_U64) { vk_.vkDestroyImage(device_, rtReflectImage_, nullptr); rtReflectImage_ = VK_NULL_U64; }
    if (rtReflectMemory_ != VK_NULL_U64) { vk_.vkFreeMemory(device_, rtReflectMemory_, nullptr); rtReflectMemory_ = VK_NULL_U64; }
    rtReflectLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;

    if (rtReflectTempView_ != VK_NULL_U64) {
        invalidate_framebuffers_for_view(rtReflectTempView_);
        vk_.vkDestroyImageView(device_, rtReflectTempView_, nullptr);
        rtReflectTempView_ = VK_NULL_U64;
    }
    if (rtReflectTempImage_ != VK_NULL_U64) { vk_.vkDestroyImage(device_, rtReflectTempImage_, nullptr); rtReflectTempImage_ = VK_NULL_U64; }
    if (rtReflectTempMemory_ != VK_NULL_U64) { vk_.vkFreeMemory(device_, rtReflectTempMemory_, nullptr); rtReflectTempMemory_ = VK_NULL_U64; }
    rtReflectTempLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;
    rtReflectReady_ = false;

    auto destroy_smaa_res = [&](VkImage& img, VkDeviceMemory& mem, VkImageView& view, VkImageLayout& lay) {
        if (view != VK_NULL_U64) {
            invalidate_framebuffers_for_view(view);
            vk_.vkDestroyImageView(device_, view, nullptr);
            view = VK_NULL_U64;
        }
        if (img != VK_NULL_U64) { vk_.vkDestroyImage(device_, img, nullptr); img = VK_NULL_U64; }
        if (mem != VK_NULL_U64) { vk_.vkFreeMemory(device_, mem, nullptr); mem = VK_NULL_U64; }
        lay = VK_IMAGE_LAYOUT_UNDEFINED;
    };
    destroy_smaa_res(smaaEdgesImage_, smaaEdgesMemory_, smaaEdgesView_, smaaEdgesLayout_);
    destroy_smaa_res(smaaWeightsImage_, smaaWeightsMemory_, smaaWeightsView_, smaaWeightsLayout_);
    destroy_smaa_res(smaaBlendImage_, smaaBlendMemory_, smaaBlendView_, smaaBlendLayout_);
    destroy_smaa_res(smaaHistoryImage_[0], smaaHistoryMemory_[0], smaaHistoryView_[0], smaaHistoryLayout_[0]);
    destroy_smaa_res(smaaHistoryImage_[1], smaaHistoryMemory_[1], smaaHistoryView_[1], smaaHistoryLayout_[1]);
    smaaHistoryValid_ = false;
    smaaHistoryIdx_ = 0u;

    if (sceneColorCopyView_ != VK_NULL_U64) { vk_.vkDestroyImageView(device_, sceneColorCopyView_, nullptr); sceneColorCopyView_ = VK_NULL_U64; }
    if (sceneColorCopyImage_ != VK_NULL_U64) { vk_.vkDestroyImage(device_, sceneColorCopyImage_, nullptr); sceneColorCopyImage_ = VK_NULL_U64; }
    if (sceneColorCopyMemory_ != VK_NULL_U64) { vk_.vkFreeMemory(device_, sceneColorCopyMemory_, nullptr); sceneColorCopyMemory_ = VK_NULL_U64; }
    sceneColorCopyLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;

    if (depthCopyView_ != VK_NULL_U64) { vk_.vkDestroyImageView(device_, depthCopyView_, nullptr); depthCopyView_ = VK_NULL_U64; }
    if (depthCopyImage_ != VK_NULL_U64) { vk_.vkDestroyImage(device_, depthCopyImage_, nullptr); depthCopyImage_ = VK_NULL_U64; }
    if (depthCopyMemory_ != VK_NULL_U64) { vk_.vkFreeMemory(device_, depthCopyMemory_, nullptr); depthCopyMemory_ = VK_NULL_U64; }
    depthCopyLayout_ = VK_IMAGE_LAYOUT_UNDEFINED;

    if (depthImageView_ != VK_NULL_U64) {
        invalidate_framebuffers_for_view(depthImageView_);
        vk_.vkDestroyImageView(device_, depthImageView_, nullptr);
        depthImageView_ = VK_NULL_U64;
    }
    if (depthImage_ != VK_NULL_U64) { vk_.vkDestroyImage(device_, depthImage_, nullptr); depthImage_ = VK_NULL_U64; }
    if (depthMemory_ != VK_NULL_U64) { vk_.vkFreeMemory(device_, depthMemory_, nullptr); depthMemory_ = VK_NULL_U64; }
    for (auto iv : swapchainImageViews_) {
        if (iv != VK_NULL_U64) vk_.vkDestroyImageView(device_, iv, nullptr);
    }
    swapchainImageViews_.clear();
    swapchainImages_.clear();
    swapchainLayouts_.clear();
    if (swapchain_ != VK_NULL_U64) {
        vk_.vkDestroySwapchainKHR(device_, swapchain_, nullptr);
        swapchain_ = VK_NULL_U64;
    }
}

bool VkDeviceWrapper::create_frame_resources() {
    for (std::uint32_t i = 0; i < kFramesInFlight; ++i) {
        auto& f = frames_[i];
        VkCommandPoolCreateInfo cpci{};
        cpci.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        cpci.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        cpci.queueFamilyIndex = graphicsQueueFamily_;
        if (vk_.vkCreateCommandPool(device_, &cpci, nullptr, &f.commandPool) != VK_SUCCESS) return false;

        VkCommandBufferAllocateInfo cbai{};
        cbai.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        cbai.commandPool = f.commandPool;
        cbai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        cbai.commandBufferCount = 1;
        if (vk_.vkAllocateCommandBuffers(device_, &cbai, &f.commandBuffer) != VK_SUCCESS) return false;

        VkSemaphoreCreateInfo sci{};
        sci.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
        if (vk_.vkCreateSemaphore(device_, &sci, nullptr, &f.imageAvailable) != VK_SUCCESS) return false;
        if (vk_.vkCreateSemaphore(device_, &sci, nullptr, &f.renderFinished) != VK_SUCCESS) return false;

        VkFenceCreateInfo fci{};
        fci.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fci.flags = VK_FENCE_CREATE_SIGNALED_BIT;
        if (vk_.vkCreateFence(device_, &fci, nullptr, &f.inFlight) != VK_SUCCESS) return false;

        VkDescriptorPoolSize poolSizes[3] = {
            {kVkDescTypeUniformBufferDynamic, 4u * kMaxDescSetsPerFrame},
            {VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE,  4u * kMaxDescSetsPerFrame},
            {VK_DESCRIPTOR_TYPE_SAMPLER,        4u * kMaxDescSetsPerFrame}
        };
        VkDescriptorPoolCreateInfo dpci{};
        dpci.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        dpci.maxSets = kMaxDescSetsPerFrame;
        dpci.poolSizeCount = 3;
        dpci.pPoolSizes = poolSizes;
        if (vk_.vkCreateDescriptorPool(device_, &dpci, nullptr, &f.descriptorPool) != VK_SUCCESS) return false;

        void* uMap = nullptr;
        if (!create_buffer(kUniformRingBytes, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                           VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                           f.uniformBuffer, f.uniformMemory, &uMap)) {
            return false;
        }
        f.uniformMapped = static_cast<std::uint8_t*>(uMap);

        void* gMap = nullptr;
        if (!create_buffer(kDynamicGeoRingBytes,
                           VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT |
                           VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                           VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                           f.dynGeoBuffer, f.dynGeoMemory, &gMap)) {
            return false;
        }
        f.dynGeoMapped = static_cast<std::uint8_t*>(gMap);
    }
    return true;
}

bool VkDeviceWrapper::begin_frame() {
    if (frameActive_ || swapchain_ == VK_NULL_U64) return frameActive_;
#ifdef _WIN32
    if (targetHwnd_ && !IsWindow(targetHwnd_)) return false;
#endif
    auto& f = frames_[frameIndex_];
    vk_.vkWaitForFences(device_, 1, &f.inFlight, VK_TRUE, ~0ULL);
    drain_deferred_destroy(frameIndex_);

    VkResult acq = vk_.vkAcquireNextImageKHR(
        device_, swapchain_, ~0ULL, f.imageAvailable, VK_NULL_U64, &swapchainImageIndex_);
    if (acq == VK_ERROR_OUT_OF_DATE_KHR) {
        vk_.vkDeviceWaitIdle(device_);
        destroy_swapchain_resources();
        if (!create_swapchain_resources()) return false;
        acq = vk_.vkAcquireNextImageKHR(
            device_, swapchain_, ~0ULL, f.imageAvailable, VK_NULL_U64, &swapchainImageIndex_);
    }
    if (acq != VK_SUCCESS && acq != VK_SUBOPTIMAL_KHR) {
        return false;
    }

    // Only reset the fence once AcquireNextImage succeeds and we are guaranteed to submit.
    vk_.vkResetFences(device_, 1, &f.inFlight);
    vk_.vkResetCommandPool(device_, f.commandPool, 0);
    vk_.vkResetDescriptorPool(device_, f.descriptorPool, 0);
    f.uniformOffset = 0;
    f.dynGeoOffset = 0;
    f.descSetsUsed = 0;
    f.imageAvailableConsumed = false;
    ++dynGeoEpoch_;
    reset_desc_set_cache();
    cmdState_.reset_all();
    frameCbDirty_ = true;
    lightCbDirty_ = true;
    effectCbDirty_ = true;
    dynLightCbDirty_ = true;
    descSetDirty_ = true;
    cachedDescSet_ = VK_NULL_U64;
    viewportDirty_ = true;
    dynStateDirty_ = true;

    VkCommandBufferBeginInfo bi{};
    bi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vk_.vkBeginCommandBuffer(f.commandBuffer, &bi);

    if (swapchainImageIndex_ < swapchainImages_.size()) {
        transition_image_layout(f.commandBuffer, swapchainImages_[swapchainImageIndex_],
                                VK_IMAGE_ASPECT_COLOR_BIT, 0, 1,
                                swapchainLayouts_[swapchainImageIndex_],
                                VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        swapchainLayouts_[swapchainImageIndex_] = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    }

    frameActive_ = true;
    rendered3dThisFrame_ = false;
    rendered3dAnyThisFrame_ = false;
    postFxDoneThisFrame_ = false;
    rtReflectDoneThisFrame_ = false;
    smaaDoneThisFrame_ = false;
    depthCopiedForSmokeThisFrame_ = false;
    return true;
}

bool VkDeviceWrapper::flush_mid_frame() {
    if (!frameActive_ || !device_) return false;
    end_active_render_pass();

    auto& f = frames_[frameIndex_];
    vk_.vkEndCommandBuffer(f.commandBuffer);

    const VkFlags waitStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    VkSubmitInfo si{};
    si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    if (!f.imageAvailableConsumed) {
        si.waitSemaphoreCount = 1;
        si.pWaitSemaphores = &f.imageAvailable;
        si.pWaitDstStageMask = &waitStage;
        f.imageAvailableConsumed = true;
    }
    si.commandBufferCount = 1;
    si.pCommandBuffers = &f.commandBuffer;
    vk_.vkQueueSubmit(graphicsQueue_, 1, &si, f.inFlight);
    vk_.vkWaitForFences(device_, 1, &f.inFlight, VK_TRUE, ~0ULL);
    vk_.vkResetFences(device_, 1, &f.inFlight);
    drain_deferred_destroy(frameIndex_);

    vk_.vkResetCommandPool(device_, f.commandPool, 0);
    vk_.vkResetDescriptorPool(device_, f.descriptorPool, 0);
    f.uniformOffset = 0;
    f.dynGeoOffset = 0;
    f.descSetsUsed = 0;
    ++dynGeoEpoch_;
    reset_desc_set_cache();
    cmdState_.reset_all();
    frameCbDirty_ = true;
    lightCbDirty_ = true;
    effectCbDirty_ = true;
    dynLightCbDirty_ = true;
    descSetDirty_ = true;
    cachedDescSet_ = VK_NULL_U64;
    viewportDirty_ = true;
    dynStateDirty_ = true;

    VkCommandBufferBeginInfo bi{};
    bi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    return vk_.vkBeginCommandBuffer(f.commandBuffer, &bi) == VK_SUCCESS;
}

bool VkDeviceWrapper::ensure_draw_budget(VkDeviceSize neededUniformBytes,
                                         VkDeviceSize neededDynGeoBytes,
                                         std::uint32_t neededDescSets) {
    if (!frameActive_) return false;
    auto& f = frames_[frameIndex_];
    const VkDeviceSize uboAligned = (f.uniformOffset + uboAlign_ - 1u) & ~(uboAlign_ - 1u);
    const VkDeviceSize geoAligned = (f.dynGeoOffset + 15u) & ~VkDeviceSize{15u};
    const bool needFlush =
        (uboAligned + neededUniformBytes > kUniformRingBytes) ||
        (geoAligned + neededDynGeoBytes > kDynamicGeoRingBytes) ||
        (f.descSetsUsed + neededDescSets > kMaxDescSetsPerFrame);
    if (needFlush) {
        if (!flush_mid_frame()) return false;
    }
    return (neededUniformBytes <= kUniformRingBytes) &&
           (neededDynGeoBytes <= kDynamicGeoRingBytes) &&
           (neededDescSets <= kMaxDescSetsPerFrame);
}

VkRenderPass VkDeviceWrapper::get_or_create_offscreen_render_pass(VkFormat colorFmt, VkFormat depthFmt) {
    for (const auto& e : offscreenRenderPasses_) {
        if (e.colorFormat == colorFmt && e.depthFormat == depthFmt) return e.renderPass;
    }

    VkAttachmentDescription atts[2]{};
    atts[0].format = colorFmt;
    atts[0].samples = VK_SAMPLE_COUNT_1_BIT;
    atts[0].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    atts[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    atts[0].stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    atts[0].stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    atts[0].initialLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    atts[0].finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    const bool hasDepth = (depthFmt != VK_FORMAT_UNDEFINED);
    const bool hasStencil = vk_format_has_stencil(depthFmt);
    atts[1].format = depthFmt;
    atts[1].samples = VK_SAMPLE_COUNT_1_BIT;
    atts[1].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    atts[1].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    atts[1].stencilLoadOp = hasStencil ? VK_ATTACHMENT_LOAD_OP_LOAD : VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    atts[1].stencilStoreOp = hasStencil ? VK_ATTACHMENT_STORE_OP_STORE : VK_ATTACHMENT_STORE_OP_DONT_CARE;
    atts[1].initialLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    atts[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

    VkAttachmentReference colorRef{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
    VkAttachmentReference depthRef{1, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL};
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &colorRef;
    subpass.pDepthStencilAttachment = hasDepth ? &depthRef : nullptr;

    VkSubpassDependency dep{};
    dep.srcSubpass = VK_SUBPASS_EXTERNAL;
    dep.dstSubpass = 0;
    dep.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                       (hasDepth ? (VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT) : 0u);
    dep.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                        (hasDepth ? VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT : 0u);
    dep.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                       (hasDepth ? (VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT) : 0u);
    dep.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
                        VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                        (hasDepth ? (VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT) : 0u);

    VkRenderPassCreateInfo rpci{};
    rpci.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    rpci.attachmentCount = hasDepth ? 2u : 1u;
    rpci.pAttachments = atts;
    rpci.subpassCount = 1;
    rpci.pSubpasses = &subpass;
    rpci.dependencyCount = 1;
    rpci.pDependencies = &dep;

    VkRenderPass rp = VK_NULL_U64;
    if (vk_.vkCreateRenderPass(device_, &rpci, nullptr, &rp) == VK_SUCCESS) {
        offscreenRenderPasses_.push_back({colorFmt, depthFmt, rp});
    }
    return rp;
}

VkFramebuffer VkDeviceWrapper::get_or_create_offscreen_framebuffer(VkRenderPass rp, VkImageView colorView,
                                                                   VkImageView depthView, UINT w, UINT h) {
    for (const auto& e : offscreenFramebuffers_) {
        if (e.renderPass == rp && e.colorView == colorView && e.depthView == depthView &&
            e.width == w && e.height == h) {
            return e.framebuffer;
        }
    }
    VkImageView atts[2] = {colorView, depthView};
    VkFramebufferCreateInfo fbci{};
    fbci.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    fbci.renderPass = rp;
    fbci.attachmentCount = (depthView != VK_NULL_U64) ? 2u : 1u;
    fbci.pAttachments = atts;
    fbci.width = w;
    fbci.height = h;
    fbci.layers = 1;
    VkFramebuffer fb = VK_NULL_U64;
    if (vk_.vkCreateFramebuffer(device_, &fbci, nullptr, &fb) == VK_SUCCESS) {
        offscreenFramebuffers_.push_back({rp, colorView, depthView, w, h, fb});
    }
    return fb;
}

void VkDeviceWrapper::ensure_active_render_pass() {
    if (renderPassActive_ || !frameActive_) return;
    VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;

    VkRenderPass rp = mainRenderPass_;
    VkFramebuffer fb = swapchainFramebuffers_[swapchainImageIndex_];
    VkExtent2D ext = swapchainExtent_;
    VkFormat dsFmt = depthFormat_;

    if (activeRenderTarget_ && !activeRenderTarget_->is_back_buffer()) {
        VkImageView colorView = activeRenderTarget_->parent_texture()
                                    ? activeRenderTarget_->parent_texture()->view()
                                    : activeRenderTarget_->view();
        VkFormat colorFmt = activeRenderTarget_->parent_texture()
                                ? activeRenderTarget_->parent_texture()->vk_format()
                                : activeRenderTarget_->vk_format();
        const UINT rtW = activeRenderTarget_->desc().Width;
        const UINT rtH = activeRenderTarget_->desc().Height;

        VkImageView dsView = VK_NULL_U64;
        VkFormat offDsFmt = VK_FORMAT_UNDEFINED;
        if (activeDepthStencil_ && activeDepthStencil_->view() != VK_NULL_U64 &&
            activeDepthStencil_->desc().Width >= rtW && activeDepthStencil_->desc().Height >= rtH) {
            dsView = activeDepthStencil_->view();
            offDsFmt = activeDepthStencil_->vk_format();
            if (activeDepthStencil_->layout() != VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL) {
                const VkFlags dsAspect = vk_format_has_stencil(offDsFmt)
                    ? (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT)
                    : VK_IMAGE_ASPECT_DEPTH_BIT;
                transition_image_layout(cmd, activeDepthStencil_->image(), dsAspect, 0, 1,
                                        activeDepthStencil_->layout(),
                                        VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
                activeDepthStencil_->set_layout(VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
            }
        }

        if (colorView != VK_NULL_U64 && rtW > 0 && rtH > 0) {
            VkRenderPass offRp = get_or_create_offscreen_render_pass(colorFmt, offDsFmt);
            VkFramebuffer offFb = (offRp != VK_NULL_U64)
                ? get_or_create_offscreen_framebuffer(offRp, colorView, dsView, rtW, rtH)
                : VK_NULL_U64;
            if (offRp != VK_NULL_U64 && offFb != VK_NULL_U64) {
                VkImage rtImg = activeRenderTarget_->parent_texture()
                                    ? activeRenderTarget_->parent_texture()->image()
                                    : activeRenderTarget_->image();
                VkImageLayout rtLay = activeRenderTarget_->parent_texture()
                                          ? activeRenderTarget_->parent_texture()->layout()
                                          : activeRenderTarget_->layout();
                transition_image_layout(cmd, rtImg, VK_IMAGE_ASPECT_COLOR_BIT, 0, 1,
                                        rtLay, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
                if (activeRenderTarget_->parent_texture()) {
                    activeRenderTarget_->parent_texture()->set_layout(VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
                    if (auto* s0 = activeRenderTarget_->parent_texture()->surface(0)) {
                        s0->set_layout(VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
                    }
                } else {
                    activeRenderTarget_->set_layout(VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
                }
                rp = offRp;
                fb = offFb;
                ext = {rtW, rtH};
                dsFmt = offDsFmt;
            }
        }
    }

    if (activeRenderPass_ != rp || activeDepthFormat_ != dsFmt) {
        pipelineDirty_ = true;
    }
    activeRenderPass_ = rp;
    activeDepthFormat_ = dsFmt;

    VkRenderPassBeginInfo rpbi{};
    rpbi.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    rpbi.renderPass = rp;
    rpbi.framebuffer = fb;
    rpbi.renderArea = {{0, 0}, ext};
    vk_.vkCmdBeginRenderPass(cmd, &rpbi, VK_SUBPASS_CONTENTS_INLINE);
    renderPassActive_ = true;
    cmdState_.reset_bindings();
}

void VkDeviceWrapper::end_active_render_pass() {
    if (!renderPassActive_) return;
    vk_.vkCmdEndRenderPass(frames_[frameIndex_].commandBuffer);
    renderPassActive_ = false;
}

void VkDeviceWrapper::copy_scene_depth_for_sampling() {
    if (!frameActive_ || depthImage_ == VK_NULL_U64 || depthCopyImage_ == VK_NULL_U64) return;
    end_active_render_pass();

    VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;
    const VkFlags aspect = vk_format_has_stencil(depthFormat_)
        ? (VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT)
        : VK_IMAGE_ASPECT_DEPTH_BIT;

    transition_image_layout(cmd, depthImage_, aspect, 0u, 1u,
                            VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
                            VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    transition_image_layout(cmd, depthCopyImage_, aspect, 0u, 1u,
                            depthCopyLayout_,
                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

    VkImageCopy region{};
    region.srcSubresource = {aspect, 0u, 0u, 1u};
    region.srcOffset = {0, 0, 0};
    region.dstSubresource = {aspect, 0u, 0u, 1u};
    region.dstOffset = {0, 0, 0};
    region.extent = {swapchainExtent_.width, swapchainExtent_.height, 1u};
    vk_.vkCmdCopyImage(cmd, depthImage_, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                       depthCopyImage_, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);

    transition_image_layout(cmd, depthImage_, aspect, 0u, 1u,
                            VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                            VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
    transition_image_layout(cmd, depthCopyImage_, aspect, 0u, 1u,
                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    depthCopyLayout_ = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
}

void VkDeviceWrapper::run_post_fx_passes(bool allowSmaa) {
    if (!frameActive_) return;
    if (rendered3dThisFrame_) {
        if (modernOpts_.enableXeGTAO) {
            run_xegtao_pass();
        }
        if (modernOpts_.enableRealtimeReflections && !rtReflectDoneThisFrame_) {
            run_realtime_reflections_pass();
            rtReflectDoneThisFrame_ = true;
        }
    }
    if (allowSmaa && modernOpts_.enableSmaaT2x && rendered3dAnyThisFrame_ && !smaaDoneThisFrame_) {
        run_smaa_t2x_pass();
        smaaDoneThisFrame_ = true;
    }
}

void VkDeviceWrapper::run_xegtao_pass() {
    if (!frameActive_ || xegtaoRawImage_ == VK_NULL_U64 || xegtaoRawView_ == VK_NULL_U64 ||
        depthCopyView_ == VK_NULL_U64 || mainRenderPass_ == VK_NULL_U64 ||
        swapchainImageIndex_ >= swapchainFramebuffers_.size()) {
        return;
    }
    if (std::fabs(last3dProj_[0]) <= 0.01f || std::fabs(last3dProj_[5]) <= 0.01f) {
        return;
    }

    const VkDeviceSize uboAlign = (std::max)(VkDeviceSize{256}, props_.limits.minUniformBufferOffsetAlignment);
    const VkDeviceSize uboSlotBytes = (sizeof(FrameCB) + uboAlign - 1u) & ~(uboAlign - 1u);
    if (!ensure_draw_budget(2u * uboSlotBytes, 0u, 2u)) return;

    const std::uint32_t aoW = (std::max)(1u, xegtaoExtent_.width);
    const std::uint32_t aoH = (std::max)(1u, xegtaoExtent_.height);
    VkRenderPass rawRp = get_or_create_offscreen_render_pass(VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_UNDEFINED);
    VkFramebuffer rawFb = (rawRp != VK_NULL_U64)
        ? get_or_create_offscreen_framebuffer(rawRp, xegtaoRawView_, VK_NULL_U64, aoW, aoH)
        : VK_NULL_U64;
    if (rawRp == VK_NULL_U64 || rawFb == VK_NULL_U64) return;

    // Copy final 3D scene depth into depthCopyImage_ (zero layout hazard during mainRenderPass_).
    copy_scene_depth_for_sampling();

    const float W = static_cast<float>((std::max)(1u, swapchainExtent_.width));
    const float H = static_cast<float>((std::max)(1u, swapchainExtent_.height));
    const float aoWf = static_cast<float>(aoW);
    const float aoHf = static_cast<float>(aoH);
    const float vpH = static_cast<float>(last3dViewport_.Height > 0u ? last3dViewport_.Height : swapchainExtent_.height);
    const float aoVpH = (std::max)(1.0f, vpH * (aoHf / H));

    XeGTAOCB rawCb{};
    rawCb.gProjParams[0] = 1.0f / last3dProj_[0];
    rawCb.gProjParams[1] = 1.0f / last3dProj_[5];
    rawCb.gProjParams[2] = last3dProj_[10];
    rawCb.gProjParams[3] = last3dProj_[14];
    rawCb.gViewportParams[0] = aoWf;
    rawCb.gViewportParams[1] = aoHf;
    rawCb.gViewportParams[2] = 1.0f / aoWf;
    rawCb.gViewportParams[3] = 1.0f / aoHf;
    rawCb.gAoParams[0] = 1.15f;
    rawCb.gAoParams[1] = 1.60f;
    rawCb.gAoParams[2] = 0.85f;
    rawCb.gAoParams[3] = 0.5f * aoVpH * std::fabs(last3dProj_[5]);
    rawCb.gQualityParams[0] = 4.0f;
    rawCb.gQualityParams[1] = 4.0f;
    rawCb.gQualityParams[2] = 0.25f;
    rawCb.gQualityParams[3] = static_cast<float>(frameCounter_ & 63u);
    rawCb.gDenoiseParams[0] = 1.25f;
    rawCb.gDenoiseParams[1] = 0.04f;
    rawCb.gDenoiseParams[2] = 0.75f;
    rawCb.gDenoiseParams[3] = 180.0f;

    XeGTAOCB denoiseCb = rawCb;
    denoiseCb.gViewportParams[0] = W;
    denoiseCb.gViewportParams[1] = H;
    denoiseCb.gViewportParams[2] = 1.0f / W;
    denoiseCb.gViewportParams[3] = 1.0f / H;
    denoiseCb.gAoParams[3] = 0.5f * vpH * std::fabs(last3dProj_[5]);

    VkDeviceSize rawCbOff = 0u;
    void* rawCbDst = alloc_uniform(sizeof(FrameCB), rawCbOff);
    if (!rawCbDst) return;
    std::memset(rawCbDst, 0, sizeof(FrameCB));
    std::memcpy(rawCbDst, &rawCb, sizeof(rawCb));

    VkDeviceSize denoiseCbOff = 0u;
    void* denoiseCbDst = alloc_uniform(sizeof(FrameCB), denoiseCbOff);
    if (!denoiseCbDst) return;
    std::memset(denoiseCbDst, 0, sizeof(FrameCB));
    std::memcpy(denoiseCbDst, &denoiseCb, sizeof(denoiseCb));

    const std::int32_t rtWi = static_cast<std::int32_t>(swapchainExtent_.width);
    const std::int32_t rtHi = static_cast<std::int32_t>(swapchainExtent_.height);
    const std::int32_t scX0 = (std::max)(0, (std::min)(static_cast<std::int32_t>(last3dViewport_.X), rtWi));
    const std::int32_t scY0 = (std::max)(0, (std::min)(static_cast<std::int32_t>(last3dViewport_.Y), rtHi));
    const std::int32_t scW = static_cast<std::int32_t>(last3dViewport_.Width > 0u ? last3dViewport_.Width : swapchainExtent_.width);
    const std::int32_t scH = static_cast<std::int32_t>(last3dViewport_.Height > 0u ? last3dViewport_.Height : swapchainExtent_.height);
    const std::int32_t scX1 = (std::max)(scX0, (std::min)(scX0 + scW, rtWi));
    const std::int32_t scY1 = (std::max)(scY0, (std::min)(scY0 + scH, rtHi));
    VkRect2D scissor{{scX0, scY0}, {static_cast<std::uint32_t>(scX1 - scX0), static_cast<std::uint32_t>(scY1 - scY0)}};
    if (scissor.extent.width == 0u || scissor.extent.height == 0u) {
        scissor = {{0, 0}, swapchainExtent_};
    }

    // Negative viewport height matches FullscreenVS D3D clip-space Y (uv (0,0) = top-left).
    const VkViewport rawVp{0.0f, aoHf, aoWf, -aoHf, 0.0f, 1.0f};
    const VkRect2D rawScissor{{0, 0}, {aoW, aoH}};
    const VkViewport vp{0.0f, H, W, -H, 0.0f, 1.0f};
    const std::uint32_t rawDynOffsets[4] = {static_cast<std::uint32_t>(rawCbOff), 0u, 0u, 0u};
    const std::uint32_t denoiseDynOffsets[4] = {static_cast<std::uint32_t>(denoiseCbOff), 0u, 0u, 0u};
    const float zeroBlend[4] = {0.0f, 0.0f, 0.0f, 0.0f};

    // Pass 1: XeGtaoPS -> xegtaoRawImage_
    VkPipelineKey rawKey{};
    std::memset(&rawKey, 0, sizeof(rawKey));
    rawKey.vsId = static_cast<std::uint32_t>(ShaderId::FullscreenVS);
    rawKey.psId = static_cast<std::uint32_t>(ShaderId::XeGtaoPS);
    rawKey.topology = static_cast<std::uint32_t>(VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
    rawKey.cullMode = D3DCULL_NONE;
    rawKey.fillMode = D3DFILL_SOLID;
    rawKey.colorWriteMask = 0x0Fu;
    rawKey.renderPass = rawRp;
    VkPipeline rawPipe = get_or_create_pipeline(rawKey, nullptr, 0u, nullptr, 0u);
    if (rawPipe == VK_NULL_U64) return;

    VkDescSetCacheKey rawDkey{};
    rawDkey.views[0] = depthCopyView_;
    rawDkey.samplers[0] = pointClampSampler_;
    for (std::uint32_t s = 1u; s < kMaxTexStages; ++s) {
        rawDkey.views[s] = defaultWhiteView_;
        rawDkey.samplers[s] = defaultSampler_;
    }
    VkDescriptorSet rawDs = get_or_create_descriptor_set(rawDkey);
    if (rawDs == VK_NULL_U64) return;

    // Pass 2 pipeline & descriptor set (prepare before beginning render pass)
    VkPipelineKey denoiseKey{};
    std::memset(&denoiseKey, 0, sizeof(denoiseKey));
    denoiseKey.vsId = static_cast<std::uint32_t>(ShaderId::FullscreenVS);
    denoiseKey.psId = static_cast<std::uint32_t>(ShaderId::XeGtaoDenoisePS);
    denoiseKey.topology = static_cast<std::uint32_t>(VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
    denoiseKey.cullMode = D3DCULL_NONE;
    denoiseKey.fillMode = D3DFILL_SOLID;
    denoiseKey.blendEnable = 1u;
    denoiseKey.srcBlend = D3DBLEND_ZERO;
    denoiseKey.dstBlend = D3DBLEND_SRCCOLOR;
    denoiseKey.blendOp = D3DBLENDOP_ADD;
    denoiseKey.colorWriteMask = 0x07u; // RGB multiplicative composite, preserve backbuffer alpha
    denoiseKey.renderPass = mainRenderPass_;
    VkPipeline denoisePipe = get_or_create_pipeline(denoiseKey, nullptr, 0u, nullptr, 0u);
    if (denoisePipe == VK_NULL_U64) return;

    VkDescSetCacheKey denoiseDkey{};
    denoiseDkey.views[0] = depthCopyView_;
    denoiseDkey.samplers[0] = pointClampSampler_;
    denoiseDkey.views[1] = xegtaoRawView_;
    denoiseDkey.samplers[1] = linearClampSampler_;
    for (std::uint32_t s = 2u; s < kMaxTexStages; ++s) {
        denoiseDkey.views[s] = defaultWhiteView_;
        denoiseDkey.samplers[s] = defaultSampler_;
    }
    VkDescriptorSet denoiseDs = get_or_create_descriptor_set(denoiseDkey);
    if (denoiseDs == VK_NULL_U64) return;

    VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;
    transition_image_layout(cmd, xegtaoRawImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            xegtaoRawLayout_, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    xegtaoRawLayout_ = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkRenderPassBeginInfo rpbi{};
    rpbi.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    rpbi.renderPass = rawRp;
    rpbi.framebuffer = rawFb;
    rpbi.renderArea = {{0, 0}, {aoW, aoH}};
    vk_.vkCmdBeginRenderPass(cmd, &rpbi, VK_SUBPASS_CONTENTS_INLINE);
    vk_.vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, rawPipe);
    vk_.vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelineLayout_,
                                0u, 1u, &rawDs, 4u, rawDynOffsets);
    vk_.vkCmdSetViewport(cmd, 0u, 1u, &rawVp);
    vk_.vkCmdSetScissor(cmd, 0u, 1u, &rawScissor);
    vk_.vkCmdSetDepthBias(cmd, 0.0f, 0.0f, 0.0f);
    vk_.vkCmdSetStencilReference(cmd, VK_STENCIL_FACE_FRONT_AND_BACK, 0u);
    vk_.vkCmdSetBlendConstants(cmd, zeroBlend);
    vk_.vkCmdDraw(cmd, 3u, 1u, 0u, 0u);
    vk_.vkCmdEndRenderPass(cmd);

    transition_image_layout(cmd, xegtaoRawImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    xegtaoRawLayout_ = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

    // Pass 2: Full-resolution XeGtaoDenoisePS -> bilateral upsample + multiplicative composite onto backbuffer
    rpbi.renderPass = mainRenderPass_;
    rpbi.framebuffer = swapchainFramebuffers_[swapchainImageIndex_];
    rpbi.renderArea = {{0, 0}, swapchainExtent_};
    vk_.vkCmdBeginRenderPass(cmd, &rpbi, VK_SUBPASS_CONTENTS_INLINE);
    vk_.vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, denoisePipe);
    vk_.vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelineLayout_,
                                0u, 1u, &denoiseDs, 4u, denoiseDynOffsets);
    vk_.vkCmdSetViewport(cmd, 0u, 1u, &vp);
    vk_.vkCmdSetScissor(cmd, 0u, 1u, &scissor);
    vk_.vkCmdSetDepthBias(cmd, 0.0f, 0.0f, 0.0f);
    vk_.vkCmdSetStencilReference(cmd, VK_STENCIL_FACE_FRONT_AND_BACK, 0u);
    vk_.vkCmdSetBlendConstants(cmd, zeroBlend);
    vk_.vkCmdDraw(cmd, 3u, 1u, 0u, 0u);
    vk_.vkCmdEndRenderPass(cmd);

    cmdState_.reset_bindings();
}

void VkDeviceWrapper::run_realtime_reflections_pass() {
    if (!frameActive_ || sceneColorCopyImage_ == VK_NULL_U64 || sceneColorCopyView_ == VK_NULL_U64 ||
        rtReflectImage_ == VK_NULL_U64 || rtReflectView_ == VK_NULL_U64 ||
        rtReflectTempImage_ == VK_NULL_U64 || rtReflectTempView_ == VK_NULL_U64 ||
        swapchainImageIndex_ >= swapchainImages_.size()) {
        return;
    }

    const VkDeviceSize uboAlign = (std::max)(VkDeviceSize{256}, props_.limits.minUniformBufferOffsetAlignment);
    const VkDeviceSize uboSlotBytes = (sizeof(FrameCB) + uboAlign - 1u) & ~(uboAlign - 1u);
    if (!ensure_draw_budget(3u * uboSlotBytes, 0u, 3u)) return;

    VkRenderPass reflRp = get_or_create_offscreen_render_pass(VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_UNDEFINED);
    VkFramebuffer reflFb = (reflRp != VK_NULL_U64)
        ? get_or_create_offscreen_framebuffer(reflRp, rtReflectView_, VK_NULL_U64, kRtReflectSize, kRtReflectSize)
        : VK_NULL_U64;
    VkFramebuffer tempFb = (reflRp != VK_NULL_U64)
        ? get_or_create_offscreen_framebuffer(reflRp, rtReflectTempView_, VK_NULL_U64, kRtReflectSize, kRtReflectSize)
        : VK_NULL_U64;
    if (reflRp == VK_NULL_U64 || reflFb == VK_NULL_U64 || tempFb == VK_NULL_U64) return;

    end_active_render_pass();
    VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;

    // Copy current swapchain color (before 2D UI) into sceneColorCopyImage_.
    VkImage scImg = swapchainImages_[swapchainImageIndex_];
    transition_image_layout(cmd, scImg, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            swapchainLayouts_[swapchainImageIndex_],
                            VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    transition_image_layout(cmd, sceneColorCopyImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            sceneColorCopyLayout_,
                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

    VkImageCopy region{};
    region.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0u, 0u, 1u};
    region.srcOffset = {0, 0, 0};
    region.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0u, 0u, 1u};
    region.dstOffset = {0, 0, 0};
    region.extent = {swapchainExtent_.width, swapchainExtent_.height, 1u};
    vk_.vkCmdCopyImage(cmd, scImg, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                       sceneColorCopyImage_, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);

    transition_image_layout(cmd, scImg, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    swapchainLayouts_[swapchainImageIndex_] = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    transition_image_layout(cmd, sceneColorCopyImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    sceneColorCopyLayout_ = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

    const bool hasStaticEnv = (lastStaticEnvMap_ != nullptr &&
                               lastStaticEnvMap_->view() != VK_NULL_U64 &&
                               lastStaticEnvMap_->layout() == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    const VkImageView fallbackView = hasStaticEnv ? lastStaticEnvMap_->view() : defaultWhiteView_;

    const float invSize = 1.0f / static_cast<float>(kRtReflectSize);
    RtReflectCB cb{};
    std::memcpy(cb.gMatViewProject, last3dViewProj_, sizeof(cb.gMatViewProject));
    cb.gEyePosition[0] = last3dEyePos_[0];
    cb.gEyePosition[1] = last3dEyePos_[1];
    cb.gEyePosition[2] = last3dEyePos_[2];
    cb.gEyePosition[3] = 120.0f;

    float lx = last3dLightDir_[0], ly = last3dLightDir_[1], lz = last3dLightDir_[2];
    const float lLenSq = lx * lx + ly * ly + lz * lz;
    if (lLenSq > 1e-6f) {
        const float invL = 1.0f / std::sqrt(lLenSq);
        lx *= invL; ly *= invL; lz *= invL;
    } else {
        lx = 0.35f; ly = 0.45f; lz = 0.82f;
    }
    cb.gLightDir[0] = lx;
    cb.gLightDir[1] = ly;
    cb.gLightDir[2] = lz;
    cb.gLightDir[3] = 1.15f;

    cb.gSkyZenithColor[0] = 0.22f;
    cb.gSkyZenithColor[1] = 0.44f;
    cb.gSkyZenithColor[2] = 0.78f;
    cb.gSkyZenithColor[3] = 0.40f;
    cb.gSkyHorizonColor[0] = 0.72f;
    cb.gSkyHorizonColor[1] = 0.80f;
    cb.gSkyHorizonColor[2] = 0.90f;
    cb.gSkyHorizonColor[3] = hasStaticEnv ? 0.35f : 0.0f;
    cb.gGroundColor[0] = 0.16f;
    cb.gGroundColor[1] = 0.17f;
    cb.gGroundColor[2] = 0.19f;
    cb.gGroundColor[3] = 0.82f;
    cb.gPrefilterParams[0] = invSize;
    cb.gPrefilterParams[1] = invSize;
    cb.gPrefilterParams[2] = 0.015f;
    cb.gPrefilterParams[3] = 0.22f;
    cb.gBlurDir[0] = 0.0f;
    cb.gBlurDir[1] = 0.0f;
    cb.gBlurDir[2] = 0.15f;
    cb.gBlurDir[3] = 0.0f;

    VkDeviceSize prefilterOff = 0u, hBlurOff = 0u, vBlurOff = 0u;
    void* p0 = alloc_uniform(sizeof(FrameCB), prefilterOff);
    void* p1 = alloc_uniform(sizeof(FrameCB), hBlurOff);
    void* p2 = alloc_uniform(sizeof(FrameCB), vBlurOff);
    if (!p0 || !p1 || !p2) return;
    std::memset(p0, 0, sizeof(FrameCB));
    std::memcpy(p0, &cb, sizeof(cb));
    cb.gBlurDir[0] = invSize; cb.gBlurDir[1] = 0.0f;
    std::memset(p1, 0, sizeof(FrameCB));
    std::memcpy(p1, &cb, sizeof(cb));
    cb.gBlurDir[0] = 0.0f; cb.gBlurDir[1] = invSize;
    std::memset(p2, 0, sizeof(FrameCB));
    std::memcpy(p2, &cb, sizeof(cb));

    VkPipelineKey preKey{};
    std::memset(&preKey, 0, sizeof(preKey));
    preKey.vsId = static_cast<std::uint32_t>(ShaderId::FullscreenVS);
    preKey.psId = static_cast<std::uint32_t>(ShaderId::RtReflectPrefilterPS);
    preKey.topology = static_cast<std::uint32_t>(VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
    preKey.cullMode = D3DCULL_NONE;
    preKey.fillMode = D3DFILL_SOLID;
    preKey.colorWriteMask = 0x0Fu;
    preKey.renderPass = reflRp;
    VkPipeline prePipe = get_or_create_pipeline(preKey, nullptr, 0u, nullptr, 0u);

    VkPipelineKey blurKey = preKey;
    blurKey.psId = static_cast<std::uint32_t>(ShaderId::RtReflectBlurPS);
    VkPipeline blurPipe = get_or_create_pipeline(blurKey, nullptr, 0u, nullptr, 0u);
    if (prePipe == VK_NULL_U64 || blurPipe == VK_NULL_U64) return;

    VkDescSetCacheKey preDkey{};
    preDkey.views[0] = sceneColorCopyView_;
    preDkey.samplers[0] = linearClampSampler_;
    preDkey.views[1] = fallbackView;
    preDkey.samplers[1] = linearClampSampler_;
    preDkey.views[2] = defaultWhiteView_;
    preDkey.samplers[2] = defaultSampler_;
    preDkey.views[3] = defaultWhiteView_;
    preDkey.samplers[3] = defaultSampler_;
    VkDescriptorSet preDs = get_or_create_descriptor_set(preDkey);

    VkDescSetCacheKey hBlurDkey{};
    hBlurDkey.views[0] = rtReflectView_;
    hBlurDkey.samplers[0] = linearClampSampler_;
    for (std::uint32_t s = 1u; s < kMaxTexStages; ++s) {
        hBlurDkey.views[s] = defaultWhiteView_;
        hBlurDkey.samplers[s] = defaultSampler_;
    }
    VkDescriptorSet hBlurDs = get_or_create_descriptor_set(hBlurDkey);

    VkDescSetCacheKey vBlurDkey = hBlurDkey;
    vBlurDkey.views[0] = rtReflectTempView_;
    VkDescriptorSet vBlurDs = get_or_create_descriptor_set(vBlurDkey);
    if (preDs == VK_NULL_U64 || hBlurDs == VK_NULL_U64 || vBlurDs == VK_NULL_U64) return;

    const float reflDim = static_cast<float>(kRtReflectSize);
    const VkViewport vp{0.0f, reflDim, reflDim, -reflDim, 0.0f, 1.0f};
    const VkRect2D scissor{{0, 0}, {kRtReflectSize, kRtReflectSize}};
    const float zeroBlend[4] = {0.0f, 0.0f, 0.0f, 0.0f};

    auto draw_fs_pass = [&](VkFramebuffer fb, VkPipeline pipe, VkDescriptorSet ds, VkDeviceSize off) {
        const std::uint32_t dynOffsets[4] = {static_cast<std::uint32_t>(off), 0u, 0u, 0u};
        VkRenderPassBeginInfo rpbi{};
        rpbi.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        rpbi.renderPass = reflRp;
        rpbi.framebuffer = fb;
        rpbi.renderArea = {{0, 0}, {kRtReflectSize, kRtReflectSize}};
        vk_.vkCmdBeginRenderPass(cmd, &rpbi, VK_SUBPASS_CONTENTS_INLINE);
        vk_.vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipe);
        vk_.vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelineLayout_,
                                    0u, 1u, &ds, 4u, dynOffsets);
        vk_.vkCmdSetViewport(cmd, 0u, 1u, &vp);
        vk_.vkCmdSetScissor(cmd, 0u, 1u, &scissor);
        vk_.vkCmdSetDepthBias(cmd, 0.0f, 0.0f, 0.0f);
        vk_.vkCmdSetStencilReference(cmd, VK_STENCIL_FACE_FRONT_AND_BACK, 0u);
        vk_.vkCmdSetBlendConstants(cmd, zeroBlend);
        vk_.vkCmdDraw(cmd, 3u, 1u, 0u, 0u);
        vk_.vkCmdEndRenderPass(cmd);
    };

    // Pass 1: Prefilter -> rtReflectImage_
    transition_image_layout(cmd, rtReflectImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            rtReflectLayout_, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    rtReflectLayout_ = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    draw_fs_pass(reflFb, prePipe, preDs, prefilterOff);

    // Pass 2: Horizontal glossy blur (rtReflectImage_ -> rtReflectTempImage_)
    transition_image_layout(cmd, rtReflectImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    rtReflectLayout_ = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    transition_image_layout(cmd, rtReflectTempImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            rtReflectTempLayout_, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    rtReflectTempLayout_ = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    draw_fs_pass(tempFb, blurPipe, hBlurDs, hBlurOff);

    // Pass 3: Vertical glossy blur (rtReflectTempImage_ -> rtReflectImage_)
    transition_image_layout(cmd, rtReflectTempImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    rtReflectTempLayout_ = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    transition_image_layout(cmd, rtReflectImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    rtReflectLayout_ = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    draw_fs_pass(reflFb, blurPipe, vBlurDs, vBlurOff);

    transition_image_layout(cmd, rtReflectImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    rtReflectLayout_ = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    rtReflectReady_ = true;

    cmdState_.reset_bindings();
}

void VkDeviceWrapper::run_smaa_t2x_pass() {
    if (!frameActive_ || !vk_.vkCmdBlitImage ||
        smaaAreaView_ == VK_NULL_U64 || smaaSearchView_ == VK_NULL_U64 ||
        smaaEdgesImage_ == VK_NULL_U64 || smaaEdgesView_ == VK_NULL_U64 ||
        smaaWeightsImage_ == VK_NULL_U64 || smaaWeightsView_ == VK_NULL_U64 ||
        smaaBlendImage_ == VK_NULL_U64 || smaaBlendView_ == VK_NULL_U64 ||
        smaaHistoryImage_[0] == VK_NULL_U64 || smaaHistoryView_[0] == VK_NULL_U64 ||
        smaaHistoryImage_[1] == VK_NULL_U64 || smaaHistoryView_[1] == VK_NULL_U64 ||
        sceneColorCopyImage_ == VK_NULL_U64 || sceneColorCopyView_ == VK_NULL_U64 ||
        depthCopyImage_ == VK_NULL_U64 || depthCopyView_ == VK_NULL_U64 ||
        swapchainImageIndex_ >= swapchainImages_.size() ||
        swapchainExtent_.width == 0u || swapchainExtent_.height == 0u) {
        return;
    }

    const VkDeviceSize uboAlign = (std::max)(VkDeviceSize{256}, props_.limits.minUniformBufferOffsetAlignment);
    const VkDeviceSize uboSlotBytes = (sizeof(FrameCB) + uboAlign - 1u) & ~(uboAlign - 1u);
    if (!ensure_draw_budget(1u * uboSlotBytes, 0u, 4u)) return;

    const std::uint32_t currIdx = smaaHistoryIdx_ & 1u;
    const std::uint32_t prevIdx = currIdx ^ 1u;

    const UINT W = swapchainExtent_.width;
    const UINT H = swapchainExtent_.height;
    const float Wf = static_cast<float>(W);
    const float Hf = static_cast<float>(H);

    VkRenderPass smaaRp = get_or_create_offscreen_render_pass(VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_UNDEFINED);
    if (smaaRp == VK_NULL_U64) return;
    VkFramebuffer edgesFb = get_or_create_offscreen_framebuffer(smaaRp, smaaEdgesView_, VK_NULL_U64, W, H);
    VkFramebuffer weightsFb = get_or_create_offscreen_framebuffer(smaaRp, smaaWeightsView_, VK_NULL_U64, W, H);
    VkFramebuffer blendFb = get_or_create_offscreen_framebuffer(smaaRp, smaaBlendView_, VK_NULL_U64, W, H);
    VkFramebuffer histFb = get_or_create_offscreen_framebuffer(smaaRp, smaaHistoryView_[currIdx], VK_NULL_U64, W, H);
    if (edgesFb == VK_NULL_U64 || weightsFb == VK_NULL_U64 ||
        blendFb == VK_NULL_U64 || histFb == VK_NULL_U64) {
        return;
    }

    // Build SmaaCB (unjittered ViewProj reprojection with camera-cut / resize / sub-viewport guard).
    const std::uint32_t lastVpW = last3dViewport_.Width > 0u ? last3dViewport_.Width : W;
    const std::uint32_t lastVpH = last3dViewport_.Height > 0u ? last3dViewport_.Height : H;
    const bool last3dIsFullscreen = (lastVpW * 4u >= W * 3u && lastVpH * 4u >= H * 3u);

    SmaaCB cb{};
    cb.gRtMetrics[0] = 1.0f / Wf;
    cb.gRtMetrics[1] = 1.0f / Hf;
    cb.gRtMetrics[2] = Wf;
    cb.gRtMetrics[3] = Hf;
    if (!last3dIsFullscreen) {
        // Non-fullscreen viewport: run unjittered SMAA 1x (zero bobbing).
        cb.gSubsampleIndices[0] = 0.0f;
        cb.gSubsampleIndices[1] = 0.0f;
        cb.gSubsampleIndices[2] = 0.0f;
        cb.gSubsampleIndices[3] = 0.0f;
    } else if (smaaFrameIdx_ == 0u) {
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

    bool reprojOk = last3dIsFullscreen && smaaHistoryValid_ &&
                    (smaaHistoryLayout_[prevIdx] == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    if (reprojOk) {
        const float dx = last3dEyePos_[0] - smaaPrevEyePos_[0];
        const float dy = last3dEyePos_[1] - smaaPrevEyePos_[1];
        const float dz = last3dEyePos_[2] - smaaPrevEyePos_[2];
        const float distSq = dx * dx + dy * dy + dz * dz;
        if (distSq > 225.0f) { // > 15m camera cut
            reprojOk = false;
        }
        if (last3dViewport_.X != smaaPrevViewport_.X ||
            last3dViewport_.Y != smaaPrevViewport_.Y ||
            last3dViewport_.Width != smaaPrevViewport_.Width ||
            last3dViewport_.Height != smaaPrevViewport_.Height) {
            reprojOk = false;
        }
    }
    float invCurrVp[16]{};
    if (reprojOk && mat4_invert(last3dViewProj_, invCurrVp)) {
        mat4_mul(invCurrVp, smaaPrevViewProj_, cb.gCurrToPrevClip);
    } else {
        reprojOk = false;
        mat4_identity(cb.gCurrToPrevClip);
    }

    cb.gReprojParams[0] = 30.0f;
    cb.gReprojParams[1] = reprojOk ? 0.5f : 0.0f;
    cb.gReprojParams[2] = 1.25f;
    cb.gReprojParams[3] = 0.0f;

    VkDeviceSize smaaCbOff = 0u;
    void* cbDst = alloc_uniform(sizeof(FrameCB), smaaCbOff);
    if (!cbDst) return;
    std::memset(cbDst, 0, sizeof(FrameCB));
    std::memcpy(cbDst, &cb, sizeof(cb));

    // Prepare all 4 SMAA pipelines and descriptor sets before recording commands.
    VkPipelineKey baseKey{};
    std::memset(&baseKey, 0, sizeof(baseKey));
    baseKey.vsId = static_cast<std::uint32_t>(ShaderId::FullscreenVS);
    baseKey.topology = static_cast<std::uint32_t>(VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
    baseKey.cullMode = D3DCULL_NONE;
    baseKey.fillMode = D3DFILL_SOLID;
    baseKey.colorWriteMask = 0x0Fu;
    baseKey.renderPass = smaaRp;

    baseKey.psId = static_cast<std::uint32_t>(ShaderId::SmaaEdgePS);
    VkPipeline edgePipe = get_or_create_pipeline(baseKey, nullptr, 0u, nullptr, 0u);
    baseKey.psId = static_cast<std::uint32_t>(ShaderId::SmaaWeightPS);
    VkPipeline weightPipe = get_or_create_pipeline(baseKey, nullptr, 0u, nullptr, 0u);
    baseKey.psId = static_cast<std::uint32_t>(ShaderId::SmaaBlendPS);
    VkPipeline blendPipe = get_or_create_pipeline(baseKey, nullptr, 0u, nullptr, 0u);
    baseKey.psId = static_cast<std::uint32_t>(ShaderId::SmaaReprojectPS);
    VkPipeline reprojPipe = get_or_create_pipeline(baseKey, nullptr, 0u, nullptr, 0u);
    if (edgePipe == VK_NULL_U64 || weightPipe == VK_NULL_U64 ||
        blendPipe == VK_NULL_U64 || reprojPipe == VK_NULL_U64) {
        return;
    }

    VkDescSetCacheKey edgeDkey{};
    edgeDkey.views[0] = sceneColorCopyView_;
    edgeDkey.samplers[0] = linearClampSampler_;
    for (std::uint32_t s = 1u; s < kMaxTexStages; ++s) {
        edgeDkey.views[s] = defaultWhiteView_;
        edgeDkey.samplers[s] = defaultSampler_;
    }
    VkDescriptorSet edgeDs = get_or_create_descriptor_set(edgeDkey);

    VkDescSetCacheKey weightDkey{};
    weightDkey.views[0] = smaaEdgesView_;
    weightDkey.samplers[0] = linearClampSampler_;
    weightDkey.views[1] = smaaAreaView_;
    weightDkey.samplers[1] = linearClampSampler_;
    weightDkey.views[2] = smaaSearchView_;
    weightDkey.samplers[2] = pointClampSampler_;
    weightDkey.views[3] = defaultWhiteView_;
    weightDkey.samplers[3] = defaultSampler_;
    VkDescriptorSet weightDs = get_or_create_descriptor_set(weightDkey);

    VkDescSetCacheKey blendDkey{};
    blendDkey.views[0] = sceneColorCopyView_;
    blendDkey.samplers[0] = linearClampSampler_;
    blendDkey.views[1] = smaaWeightsView_;
    blendDkey.samplers[1] = linearClampSampler_;
    blendDkey.views[2] = depthCopyView_;
    blendDkey.samplers[2] = pointClampSampler_;
    blendDkey.views[3] = defaultWhiteView_;
    blendDkey.samplers[3] = defaultSampler_;
    VkDescriptorSet blendDs = get_or_create_descriptor_set(blendDkey);

    VkDescSetCacheKey reprojDkey{};
    reprojDkey.views[0] = smaaBlendView_;
    reprojDkey.samplers[0] = linearClampSampler_;
    reprojDkey.views[1] = reprojOk ? smaaHistoryView_[prevIdx] : defaultWhiteView_;
    reprojDkey.samplers[1] = linearClampSampler_;
    reprojDkey.views[2] = depthCopyView_;
    reprojDkey.samplers[2] = pointClampSampler_;
    reprojDkey.views[3] = defaultWhiteView_;
    reprojDkey.samplers[3] = defaultSampler_;
    VkDescriptorSet reprojDs = get_or_create_descriptor_set(reprojDkey);

    if (edgeDs == VK_NULL_U64 || weightDs == VK_NULL_U64 ||
        blendDs == VK_NULL_U64 || reprojDs == VK_NULL_U64) {
        return;
    }

    // Pass 0: Copy scene depth -> depthCopyImage_ and swapchain color -> sceneColorCopyImage_.
    copy_scene_depth_for_sampling();
    VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;
    VkImage scImg = swapchainImages_[swapchainImageIndex_];

    transition_image_layout(cmd, scImg, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            swapchainLayouts_[swapchainImageIndex_],
                            VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    swapchainLayouts_[swapchainImageIndex_] = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
    transition_image_layout(cmd, sceneColorCopyImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            sceneColorCopyLayout_,
                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

    VkImageCopy colorCopy{};
    colorCopy.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0u, 0u, 1u};
    colorCopy.srcOffset = {0, 0, 0};
    colorCopy.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0u, 0u, 1u};
    colorCopy.dstOffset = {0, 0, 0};
    colorCopy.extent = {W, H, 1u};
    vk_.vkCmdCopyImage(cmd, scImg, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                       sceneColorCopyImage_, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1u, &colorCopy);

    transition_image_layout(cmd, sceneColorCopyImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    sceneColorCopyLayout_ = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

    // Negative viewport height matches FullscreenVS D3D clip-space Y (uv (0,0) = top-left).
    const VkViewport vp{0.0f, Hf, Wf, -Hf, 0.0f, 1.0f};
    const VkRect2D fullScissor{{0, 0}, {W, H}};
    const std::uint32_t dynOffsets[4] = {static_cast<std::uint32_t>(smaaCbOff), 0u, 0u, 0u};
    const float zeroBlend[4] = {0.0f, 0.0f, 0.0f, 0.0f};

    auto draw_smaa_pass = [&](VkFramebuffer fb, VkPipeline pipe, VkDescriptorSet ds, bool clearTarget) {
        VkRenderPassBeginInfo rpbi{};
        rpbi.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        rpbi.renderPass = smaaRp;
        rpbi.framebuffer = fb;
        rpbi.renderArea = {{0, 0}, {W, H}};
        vk_.vkCmdBeginRenderPass(cmd, &rpbi, VK_SUBPASS_CONTENTS_INLINE);
        if (clearTarget) {
            VkClearAttachment clearAtt{};
            clearAtt.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            clearAtt.colorAttachment = 0u;
            VkClearRect clearRect{};
            clearRect.rect = {{0, 0}, {W, H}};
            clearRect.baseArrayLayer = 0u;
            clearRect.layerCount = 1u;
            vk_.vkCmdClearAttachments(cmd, 1u, &clearAtt, 1u, &clearRect);
        }
        vk_.vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipe);
        vk_.vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelineLayout_,
                                    0u, 1u, &ds, 4u, dynOffsets);
        vk_.vkCmdSetViewport(cmd, 0u, 1u, &vp);
        vk_.vkCmdSetScissor(cmd, 0u, 1u, &fullScissor);
        vk_.vkCmdSetDepthBias(cmd, 0.0f, 0.0f, 0.0f);
        vk_.vkCmdSetStencilReference(cmd, VK_STENCIL_FACE_FRONT_AND_BACK, 0u);
        vk_.vkCmdSetBlendConstants(cmd, zeroBlend);
        vk_.vkCmdDraw(cmd, 3u, 1u, 0u, 0u);
        vk_.vkCmdEndRenderPass(cmd);
    };

    // Pass 1: Edge Detection (clear to 0, t0 = sceneColorCopy -> smaaEdgesImage_)
    transition_image_layout(cmd, smaaEdgesImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            smaaEdgesLayout_, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    smaaEdgesLayout_ = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    draw_smaa_pass(edgesFb, edgePipe, edgeDs, true);
    transition_image_layout(cmd, smaaEdgesImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    smaaEdgesLayout_ = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

    // Pass 2: Blending Weight Calculation (clear to 0, t0=edges, t1=area, t2=search -> smaaWeightsImage_)
    transition_image_layout(cmd, smaaWeightsImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            smaaWeightsLayout_, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    smaaWeightsLayout_ = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    draw_smaa_pass(weightsFb, weightPipe, weightDs, true);
    transition_image_layout(cmd, smaaWeightsImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    smaaWeightsLayout_ = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

    // Pass 3: Neighborhood Blending + Encoded Velocity (t0=color, t1=weights, t2=depth -> smaaBlendImage_)
    transition_image_layout(cmd, smaaBlendImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            smaaBlendLayout_, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    smaaBlendLayout_ = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    draw_smaa_pass(blendFb, blendPipe, blendDs, false);
    transition_image_layout(cmd, smaaBlendImage_, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    smaaBlendLayout_ = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

    // Pass 4: Temporal Reprojection Resolve (t0=blend, t1=prevHistory, t2=depth -> smaaHistoryImage_[currIdx])
    transition_image_layout(cmd, smaaHistoryImage_[currIdx], VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            smaaHistoryLayout_[currIdx], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    smaaHistoryLayout_[currIdx] = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    draw_smaa_pass(histFb, reprojPipe, reprojDs, false);

    // Blit the last3dViewport_ sub-rect of smaaHistoryImage_[currIdx] back to swapchain
    // (preserving surrounding 2D UI in Weekend / Player Info sub-viewport screens and converting RGBA->BGRA).
    transition_image_layout(cmd, smaaHistoryImage_[currIdx], VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                            VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    transition_image_layout(cmd, scImg, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            swapchainLayouts_[swapchainImageIndex_],
                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    swapchainLayouts_[swapchainImageIndex_] = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;

    const std::int32_t rtWi = static_cast<std::int32_t>(W);
    const std::int32_t rtHi = static_cast<std::int32_t>(H);
    const std::int32_t scX0 = (std::max)(0, (std::min)(static_cast<std::int32_t>(last3dViewport_.X), rtWi));
    const std::int32_t scY0 = (std::max)(0, (std::min)(static_cast<std::int32_t>(last3dViewport_.Y), rtHi));
    const std::int32_t scW = static_cast<std::int32_t>(last3dViewport_.Width > 0u ? last3dViewport_.Width : W);
    const std::int32_t scH = static_cast<std::int32_t>(last3dViewport_.Height > 0u ? last3dViewport_.Height : H);
    const std::int32_t scX1 = (std::max)(scX0, (std::min)(scX0 + scW, rtWi));
    const std::int32_t scY1 = (std::max)(scY0, (std::min)(scY0 + scH, rtHi));
    if (scX1 > scX0 && scY1 > scY0) {
        VkImageBlit blit{};
        blit.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0u, 0u, 1u};
        blit.srcOffsets[0] = {scX0, scY0, 0};
        blit.srcOffsets[1] = {scX1, scY1, 1};
        blit.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0u, 0u, 1u};
        blit.dstOffsets[0] = {scX0, scY0, 0};
        blit.dstOffsets[1] = {scX1, scY1, 1};
        vk_.vkCmdBlitImage(cmd,
                           smaaHistoryImage_[currIdx], VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                           scImg, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                           1u, &blit, VK_FILTER_NEAREST);
    }

    transition_image_layout(cmd, smaaHistoryImage_[currIdx], VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    smaaHistoryLayout_[currIdx] = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

    transition_image_layout(cmd, scImg, VK_IMAGE_ASPECT_COLOR_BIT, 0u, 1u,
                            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                            VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    swapchainLayouts_[swapchainImageIndex_] = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    if (last3dIsFullscreen) {
        std::memcpy(smaaPrevViewProj_, last3dViewProj_, sizeof(smaaPrevViewProj_));
        std::memcpy(smaaPrevEyePos_, last3dEyePos_, sizeof(smaaPrevEyePos_));
        smaaPrevViewport_ = last3dViewport_;
        smaaHistoryValid_ = true;
        smaaHistoryIdx_ = currIdx ^ 1u;
    } else {
        smaaHistoryValid_ = false;
    }

    cmdState_.reset_bindings();
}

void* VkDeviceWrapper::alloc_uniform(VkDeviceSize bytes, VkDeviceSize& outOffset) {
    auto& f = frames_[frameIndex_];
    const VkDeviceSize aligned = (f.uniformOffset + uboAlign_ - 1u) & ~(uboAlign_ - 1u);
    if (aligned + bytes > kUniformRingBytes) return nullptr;
    outOffset = aligned;
    f.uniformOffset = aligned + bytes;
    return f.uniformMapped + aligned;
}

void* VkDeviceWrapper::alloc_dyn_geo(VkDeviceSize bytes, VkDeviceSize align, VkDeviceSize& outOffset) {
    auto& f = frames_[frameIndex_];
    const VkDeviceSize aligned = (f.dynGeoOffset + align - 1u) & ~(align - 1u);
    if (aligned + bytes > kDynamicGeoRingBytes) return nullptr;
    outOffset = aligned;
    f.dynGeoOffset = aligned + bytes;
    return f.dynGeoMapped + aligned;
}

void VkDeviceWrapper::select_shaders(ShaderId& outVs, ShaderId& outPs) const {
    if ((currentVertexShader_ & 1u) != 0u) {
        const DWORD slot = currentVertexShader_ >> 1;
        if (slot > 0 && slot <= vertexShaders_.size() && vertexShaders_[slot - 1].active) {
            const auto& vs = vertexShaders_[slot - 1];
            outVs = vs.mappedVs;
            outPs = vs.mappedPsHint;
            // Distinguish FX0 EMAndShiny vs FX1 EMBM by active stage 0 BUMPENVMAP op.
            if (vs.isFx1Candidate) {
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
                currentPixelShader_ != 0 && currentPixelShader_ <= pixelShaders_.size() &&
                pixelShaders_[currentPixelShader_ - 1].active) {
                outPs = pixelShaders_[currentPixelShader_ - 1].mappedPs;
            }
            return;
        }
    }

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
               (fvf & D3DFVF_TEXCOUNT_MASK) == D3DFVF_TEX1 &&
               renderStates_[D3DRS_ALPHABLENDENABLE] != 0u &&
               renderStates_[D3DRS_ZWRITEENABLE] == 0u) {
        outVs = ShaderId::ParticleVS;
        outPs = ShaderId::ParticlePS;
    } else {
        outVs = ShaderId::FfpWorldVS;
        outPs = ShaderId::FfpWorldPS;
    }
}

VkSampler VkDeviceWrapper::get_or_create_sampler(DWORD stage) {
    if (!stageSamplerDirty_[stage] && stageSamplers_[stage] != VK_NULL_U64) {
        return stageSamplers_[stage];
    }

    VkSamplerKey key{};
    key.addressU = tss_[stage][13];
    key.addressV = tss_[stage][14];
    key.magFilter = tss_[stage][16];
    key.minFilter = tss_[stage][17];
    key.mipFilter = tss_[stage][18];
    key.maxAniso = tss_[stage][21];

    for (const auto& e : samplerCache_) {
        if (e.key == key) {
            stageSamplers_[stage] = e.sampler;
            stageSamplerDirty_[stage] = false;
            return e.sampler;
        }
    }

    VkSamplerCreateInfo sci{};
    sci.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    sci.magFilter = (key.magFilter == D3DTEXF_POINT) ? VK_FILTER_NEAREST : VK_FILTER_LINEAR;
    sci.minFilter = (key.minFilter == D3DTEXF_POINT) ? VK_FILTER_NEAREST : VK_FILTER_LINEAR;
    sci.mipmapMode = (key.mipFilter == D3DTEXF_POINT) ? VK_SAMPLER_MIPMAP_MODE_NEAREST : VK_SAMPLER_MIPMAP_MODE_LINEAR;
    sci.addressModeU = map_address_mode(key.addressU);
    sci.addressModeV = map_address_mode(key.addressV);
    sci.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;
    const bool wantAniso = feats_.samplerAnisotropy &&
                           (key.minFilter == D3DTEXF_ANISOTROPIC || key.magFilter == D3DTEXF_ANISOTROPIC || key.maxAniso > 1u);
    sci.anisotropyEnable = wantAniso ? VK_TRUE : VK_FALSE;
    const float maxA = (std::min)(props_.limits.maxSamplerAnisotropy, 16.0f);
    sci.maxAnisotropy = wantAniso ? (std::max)(1.0f, (std::min)(static_cast<float>(key.maxAniso > 0 ? key.maxAniso : 16u), maxA)) : 1.0f;
    sci.minLod = 0.0f;
    sci.maxLod = (key.mipFilter == D3DTEXF_NONE) ? 0.0f : VK_LOD_CLAMP_NONE;
    sci.borderColor = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;

    VkSampler samp = VK_NULL_U64;
    if (vk_.vkCreateSampler(device_, &sci, nullptr, &samp) == VK_SUCCESS) {
        samplerCache_.push_back({key, samp});
        stageSamplers_[stage] = samp;
        stageSamplerDirty_[stage] = false;
    }
    return samp;
}

VkDescriptorSet VkDeviceWrapper::get_or_create_descriptor_set(const VkDescSetCacheKey& key) {
    std::uint64_t h = 14695981039346656037ULL;
    for (std::uint32_t i = 0; i < kMaxTexStages; ++i) {
        h ^= key.views[i];
        h *= 1099511628211ULL;
        h ^= key.samplers[i];
        h *= 1099511628211ULL;
    }
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;

    std::uint32_t insertSlot = 0xFFFFFFFFu;
    const std::uint32_t start = static_cast<std::uint32_t>(h) & kDescCacheMask;
    for (std::uint32_t probe = 0u; probe < 64u; ++probe) {
        const std::uint32_t slot = (start + probe) & kDescCacheMask;
        auto& entry = descSetCache_[slot];
        if (entry.epoch != descSetCacheEpoch_) {
            insertSlot = slot;
            break;
        }
        if (entry.hash == h && std::memcmp(&entry.key, &key, sizeof(key)) == 0) {
            return entry.set;
        }
    }

    auto& f = frames_[frameIndex_];
    VkDescriptorSet descSet = VK_NULL_U64;
    VkDescriptorSetAllocateInfo dsai{};
    dsai.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    dsai.descriptorPool = f.descriptorPool;
    dsai.descriptorSetCount = 1;
    dsai.pSetLayouts = &descSetLayout_;
    if (vk_.vkAllocateDescriptorSets(device_, &dsai, &descSet) != VK_SUCCESS) {
        return VK_NULL_U64;
    }
    ++f.descSetsUsed;

    const VkDescriptorBufferInfo bufInfos[4] = {
        {f.uniformBuffer, 0u, sizeof(FrameCB)},
        {f.uniformBuffer, 0u, sizeof(LightMaterialCB)},
        {f.uniformBuffer, 0u, sizeof(EffectCB)},
        {f.uniformBuffer, 0u, sizeof(DynLightCB)}
    };
    VkDescriptorImageInfo texInfos[4]{};
    VkDescriptorImageInfo sampInfos[4]{};
    for (std::uint32_t s = 0; s < kMaxTexStages; ++s) {
        texInfos[s].imageView = key.views[s];
        texInfos[s].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        sampInfos[s].sampler = key.samplers[s];
    }

    VkWriteDescriptorSet writes[12]{};
    for (std::uint32_t i = 0; i < 4u; ++i) {
        writes[i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, descSet, i, 0, 1,
                     kVkDescTypeUniformBufferDynamic, nullptr, &bufInfos[i], nullptr};
        writes[4u + i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, descSet, 4u + i, 0, 1,
                          VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, &texInfos[i], nullptr, nullptr};
        writes[8u + i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, descSet, 8u + i, 0, 1,
                          VK_DESCRIPTOR_TYPE_SAMPLER, &sampInfos[i], nullptr, nullptr};
    }
    vk_.vkUpdateDescriptorSets(device_, 12, writes, 0, nullptr);

    if (insertSlot != 0xFFFFFFFFu) {
        auto& entry = descSetCache_[insertSlot];
        entry.epoch = descSetCacheEpoch_;
        entry.hash = h;
        entry.key = key;
        entry.set = descSet;
    }
    return descSet;
}

void VkDeviceWrapper::rebuild_pipeline_hash_table(std::size_t bucketCount) {
    pipelineHashBuckets_.resize(bucketCount);
    std::memset(pipelineHashBuckets_.data(), 0, bucketCount * sizeof(std::uint32_t));
    const std::size_t mask = bucketCount - 1u;
    for (std::size_t i = 0; i < pipelineCache_.size(); ++i) {
        std::size_t slot = static_cast<std::size_t>(pipelineCache_[i].hash) & mask;
        while (pipelineHashBuckets_[slot] != 0u) {
            slot = (slot + 1u) & mask;
        }
        pipelineHashBuckets_[slot] = static_cast<std::uint32_t>(i + 1u);
    }
}

VkPipeline VkDeviceWrapper::get_or_create_pipeline(const VkPipelineKey& key,
                                                   const VkVertexInputBindingDescription* bindings,
                                                   std::uint32_t bindingCount,
                                                   const VkVertexInputAttributeDescription* attrs,
                                                   std::uint32_t attrCount) {
    const std::uint64_t hash = fnv1a_hash(&key, sizeof(key));
    if (lastPipeline_ != VK_NULL_U64 && lastPipelineHash_ == hash && lastPipelineKey_ == key) {
        return lastPipeline_;
    }

    if (!pipelineHashBuckets_.empty()) {
        const std::size_t mask = pipelineHashBuckets_.size() - 1u;
        std::size_t slot = static_cast<std::size_t>(hash) & mask;
        while (pipelineHashBuckets_[slot] != 0u) {
            const auto& e = pipelineCache_[pipelineHashBuckets_[slot] - 1u];
            if (e.hash == hash && e.key == key) {
                lastPipelineHash_ = hash;
                lastPipelineKey_ = key;
                lastPipeline_ = e.pipeline;
                return e.pipeline;
            }
            slot = (slot + 1u) & mask;
        }
    }

    const auto& vsBlob = shaders::get_compiled_shader(static_cast<ShaderId>(key.vsId));
    const auto& psBlob = shaders::get_compiled_shader(static_cast<ShaderId>(key.psId));

    VkPipelineShaderStageCreateInfo stages[2]{};
    stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    stages[0].module = shaderModules_[key.vsId];
    stages[0].pName = vsBlob.entry_point;

    stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    stages[1].module = shaderModules_[key.psId];
    stages[1].pName = psBlob.entry_point;

    VkPipelineVertexInputStateCreateInfo vis{};
    vis.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vis.vertexBindingDescriptionCount = bindingCount;
    vis.pVertexBindingDescriptions = bindings;
    vis.vertexAttributeDescriptionCount = attrCount;
    vis.pVertexAttributeDescriptions = attrs;

    VkPipelineInputAssemblyStateCreateInfo ias{};
    ias.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    ias.topology = static_cast<VkPrimitiveTopology>(key.topology);

    VkPipelineViewportStateCreateInfo vps{};
    vps.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    vps.viewportCount = 1;
    vps.scissorCount = 1;

    VkPipelineRasterizationStateCreateInfo rs{};
    rs.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rs.polygonMode = (key.fillMode == D3DFILL_WIREFRAME && feats_.fillModeNonSolid)
                         ? VK_POLYGON_MODE_LINE : VK_POLYGON_MODE_FILL;
    if (key.cullMode == D3DCULL_NONE) rs.cullMode = VK_CULL_MODE_NONE;
    else if (key.cullMode == D3DCULL_CW) rs.cullMode = VK_CULL_MODE_FRONT_BIT;
    else rs.cullMode = VK_CULL_MODE_BACK_BIT;
    rs.frontFace = VK_FRONT_FACE_CLOCKWISE;
    rs.depthBiasEnable = VK_TRUE;
    rs.lineWidth = 1.0f;

    VkPipelineMultisampleStateCreateInfo ms{};
    ms.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

    VkPipelineDepthStencilStateCreateInfo ds{};
    ds.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    ds.depthTestEnable = key.depthTest ? VK_TRUE : VK_FALSE;
    ds.depthWriteEnable = key.depthWrite ? VK_TRUE : VK_FALSE;
    ds.depthCompareOp = map_compare_op(key.depthFunc);
    ds.stencilTestEnable = key.stencilEnable ? VK_TRUE : VK_FALSE;
    ds.front.failOp = map_stencil_op(key.stencilFail);
    ds.front.depthFailOp = map_stencil_op(key.stencilZFail);
    ds.front.passOp = map_stencil_op(key.stencilPass);
    ds.front.compareOp = map_compare_op(key.stencilFunc);
    ds.front.compareMask = key.stencilMask;
    ds.front.writeMask = key.stencilWriteMask;
    ds.back = ds.front;

    VkPipelineColorBlendAttachmentState cba{};
    cba.blendEnable = key.blendEnable ? VK_TRUE : VK_FALSE;
    cba.srcColorBlendFactor = map_blend_factor(key.srcBlend);
    cba.dstColorBlendFactor = map_blend_factor(key.dstBlend);
    cba.colorBlendOp = map_blend_op(key.blendOp);
    cba.srcAlphaBlendFactor = cba.srcColorBlendFactor;
    cba.dstAlphaBlendFactor = cba.dstColorBlendFactor;
    cba.alphaBlendOp = cba.colorBlendOp;
    cba.colorWriteMask = key.colorWriteMask & 0x0Fu;

    VkPipelineColorBlendStateCreateInfo cb{};
    cb.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    cb.attachmentCount = 1;
    cb.pAttachments = &cba;

    static const VkDynamicState kDynStates[5] = {
        VK_DYNAMIC_STATE_VIEWPORT,
        VK_DYNAMIC_STATE_SCISSOR,
        VK_DYNAMIC_STATE_DEPTH_BIAS,
        VK_DYNAMIC_STATE_BLEND_CONSTANTS,
        VK_DYNAMIC_STATE_STENCIL_REFERENCE
    };
    VkPipelineDynamicStateCreateInfo dyn{};
    dyn.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dyn.dynamicStateCount = 5;
    dyn.pDynamicStates = kDynStates;

    VkGraphicsPipelineCreateInfo gpci{};
    gpci.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    gpci.stageCount = 2;
    gpci.pStages = stages;
    gpci.pVertexInputState = &vis;
    gpci.pInputAssemblyState = &ias;
    gpci.pViewportState = &vps;
    gpci.pRasterizationState = &rs;
    gpci.pMultisampleState = &ms;
    gpci.pDepthStencilState = &ds;
    gpci.pColorBlendState = &cb;
    gpci.pDynamicState = &dyn;
    gpci.layout = pipelineLayout_;
    gpci.renderPass = static_cast<VkRenderPass>(key.renderPass);
    gpci.subpass = 0;

    VkPipeline pipe = VK_NULL_U64;
    if (vk_.vkCreateGraphicsPipelines(device_, VK_NULL_U64, 1, &gpci, nullptr, &pipe) == VK_SUCCESS) {
        const std::size_t idx = pipelineCache_.size();
        pipelineCache_.push_back({hash, key, pipe});
        if (pipelineHashBuckets_.empty()) {
            rebuild_pipeline_hash_table(1024u);
        } else if ((pipelineCache_.size() * 2u) >= pipelineHashBuckets_.size()) {
            rebuild_pipeline_hash_table(pipelineHashBuckets_.size() * 2u);
        } else {
            const std::size_t mask = pipelineHashBuckets_.size() - 1u;
            std::size_t slot = static_cast<std::size_t>(hash) & mask;
            while (pipelineHashBuckets_[slot] != 0u) {
                slot = (slot + 1u) & mask;
            }
            pipelineHashBuckets_[slot] = static_cast<std::uint32_t>(idx + 1u);
        }
        lastPipelineHash_ = hash;
        lastPipelineKey_ = key;
        lastPipeline_ = pipe;
    }
    return pipe;
}

bool VkDeviceWrapper::prepare_draw(D3DPRIMITIVETYPE pt, UINT stride, VkDeviceSize neededDynGeoBytes,
                                   std::uint32_t* outUsedStreams) {
    if (!frameActive_ && !begin_frame()) return false;

    // Upload any dirty bound textures and transition rendered-to textures before checking
    // draw budgets or entering the render pass.
    VkTextureWrapper* activeRtTex = (activeRenderTarget_ && !activeRenderTarget_->is_back_buffer())
                                        ? activeRenderTarget_->parent_texture()
                                        : nullptr;
    if (boundTexPrepDirty_) {
        for (std::uint32_t s = 0; s < kMaxTexStages; ++s) {
            auto* tex = boundTextures_[s];
            if (!tex) continue;
            if (tex->has_dirty_mips()) tex->upload_dirty_mips();
            if (tex != activeRtTex && tex->image() != VK_NULL_U64 &&
                tex->layout() != VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL) {
                end_active_render_pass();
                VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;
                transition_image_layout(cmd, tex->image(), VK_IMAGE_ASPECT_COLOR_BIT,
                                        0, tex->level_count(), tex->layout(),
                                        VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                tex->set_layout(VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                for (UINT lv = 0; lv < tex->level_count(); ++lv) {
                    if (auto* surf = tex->surface(lv)) {
                        surf->set_layout(VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                    }
                }
            }
        }
        boundTexPrepDirty_ = false;
    }

    if (shaderDirty_) {
        ShaderId newVs = ShaderId::FfpWorldVS;
        ShaderId newPs = ShaderId::FfpWorldPS;
        select_shaders(newVs, newPs);
        if (newVs != cachedVsId_ || newPs != cachedPsId_) {
            const bool uiChanged = (newVs == ShaderId::Ui2dVS) != (cachedVsId_ == ShaderId::Ui2dVS);
            const bool smokeChanged = (newVs == ShaderId::VolumetricSmokeVS) != (cachedVsId_ == ShaderId::VolumetricSmokeVS);
            cachedVsId_ = newVs;
            cachedPsId_ = newPs;
            layoutDirty_ = true;
            pipelineDirty_ = true;
            descSetDirty_ = true;
            frameCbDirty_ = true;
            lightCbDirty_ = true;
            effectCbDirty_ = true;
            dynLightCbDirty_ = true;
            if (uiChanged || smokeChanged) viewportDirty_ = true;
        }
        shaderDirty_ = false;
    }
    const ShaderId vsId = cachedVsId_;
    const ShaderId psId = cachedPsId_;

    const bool isMainBackbuffer = (!activeRenderTarget_ || activeRenderTarget_->is_back_buffer());
    if (isMainBackbuffer && vsId == ShaderId::Ui2dVS &&
        renderStates_[D3DRS_ZENABLE] == 0u &&
        renderStates_[D3DRS_STENCILENABLE] == 0u &&
        ((rendered3dThisFrame_ && !postFxDoneThisFrame_) ||
         (modernOpts_.enableSmaaT2x && rendered3dAnyThisFrame_ && !smaaDoneThisFrame_))) {
        if (modernOpts_.enableXeGTAO ||
            (modernOpts_.enableRealtimeReflections && !rtReflectDoneThisFrame_) ||
            (modernOpts_.enableSmaaT2x && !smaaDoneThisFrame_)) {
            run_post_fx_passes(true);
            viewportDirty_ = true;
            dynStateDirty_ = true;
            descSetDirty_ = true;
        }
        postFxDoneThisFrame_ = true;
    }
    if (isMainBackbuffer && vsId == ShaderId::VolumetricSmokeVS &&
        rendered3dThisFrame_ && !depthCopiedForSmokeThisFrame_ && depthCopyImage_ != VK_NULL_U64) {
        copy_scene_depth_for_sampling();
        depthCopiedForSmokeThisFrame_ = true;
        lightCbDirty_ = true;
        descSetDirty_ = true;
    }

    // Ensure UBO ring, dynamic geometry ring, and descriptor pool have headroom BEFORE
    // entering the render pass or recording any state for this draw.
    const bool anyCbDirty = frameCbDirty_ || lightCbDirty_ || effectCbDirty_ || dynLightCbDirty_ ||
                            (psId == ShaderId::VolumetricSmokePS) ||
                            !cmdState_.hasCb[0] || !cmdState_.hasCb[1] || !cmdState_.hasCb[2] || !cmdState_.hasCb[3];
    const VkDeviceSize uboSlotBytes = (sizeof(FrameCB) + uboAlign_ - 1u) & ~(uboAlign_ - 1u);
    const VkDeviceSize neededUniformBytes = anyCbDirty ? (4u * uboSlotBytes) : 0u;
    const std::uint32_t neededDescSets = (descSetDirty_ || cachedDescSet_ == VK_NULL_U64) ? 1u : 0u;
    if (neededUniformBytes > 0u || neededDynGeoBytes > 0u || neededDescSets > 0u) {
        if (!ensure_draw_budget(neededUniformBytes, neededDynGeoBytes, neededDescSets)) return false;
    }

    ensure_active_render_pass();
    if (!renderPassActive_ || activeRenderPass_ == VK_NULL_U64) return false;

    // Build vertex input bindings & attributes only when vertex layout state changed.
    if (layoutDirty_ || cachedLayoutStride0_ != stride) {
        std::uint32_t bindingCount = 0;
        std::uint32_t attrCount = 0;
        std::uint32_t usedStreams = 0;
        bool usedDefaultBinding = false;

        auto push_default_attr = [&](std::uint32_t loc, VkFormat fmt, std::uint32_t defOff) {
            cachedAttrs_[attrCount++] = {loc, kDefaultAttrBinding, fmt, defOff};
            usedDefaultBinding = true;
        };

        bool handledCustom = false;
        if ((currentVertexShader_ & 1u) != 0u) {
            const DWORD slot = currentVertexShader_ >> 1;
            if (slot > 0 && slot <= vertexShaders_.size() && vertexShaders_[slot - 1].active) {
                const auto& decl = vertexShaders_[slot - 1];
                auto push_reg_or_default = [&](std::uint32_t loc, std::uint8_t reg, VkFormat defFmt, std::uint32_t defOff) {
                    for (std::uint32_t i = 0; i < decl.elementCount; ++i) {
                        const auto& e = decl.elements[i];
                        if (e.reg == reg && e.stream < kMaxStreams &&
                            (e.stream == 0 || boundStreams_[e.stream] != nullptr)) {
                            cachedAttrs_[attrCount++] = {loc, e.stream, e.format, e.offset};
                            usedStreams |= (1u << e.stream);
                            return;
                        }
                    }
                    push_default_attr(loc, defFmt, defOff);
                };

                switch (vsId) {
                case ShaderId::CarMegaVS:
                    push_reg_or_default(0, 0,  VK_FORMAT_R32G32B32_SFLOAT,    32u);
                    push_reg_or_default(1, 3,  VK_FORMAT_R32G32B32_SFLOAT,    0u);
                    push_reg_or_default(2, 5,  VK_FORMAT_R32G32B32A32_SFLOAT, 16u);
                    push_reg_or_default(3, 7,  VK_FORMAT_R32G32_SFLOAT,       32u);
                    push_reg_or_default(4, 8,  VK_FORMAT_R32G32_SFLOAT,       32u);
                    push_reg_or_default(5, 9,  VK_FORMAT_R32G32_SFLOAT,       32u);
                    push_reg_or_default(6, 10, VK_FORMAT_R32G32_SFLOAT,       32u);
                    handledCustom = true;
                    break;
                case ShaderId::Fx0EnvMapOnlyVS:
                case ShaderId::Fx2DynLightVS:
                case ShaderId::ShadowVolumeVS:
                    push_reg_or_default(0, 0,  VK_FORMAT_R32G32B32_SFLOAT,    32u);
                    push_reg_or_default(1, 3,  VK_FORMAT_R32G32B32_SFLOAT,    0u);
                    push_reg_or_default(2, 5,  VK_FORMAT_R32G32B32A32_SFLOAT, 16u);
                    handledCustom = true;
                    break;
                case ShaderId::Fx0EnvMapShinyVS:
                    push_reg_or_default(0, 0,  VK_FORMAT_R32G32B32_SFLOAT,    32u);
                    push_reg_or_default(1, 3,  VK_FORMAT_R32G32B32_SFLOAT,    0u);
                    push_reg_or_default(2, 6,  VK_FORMAT_R32G32B32A32_SFLOAT, 16u);
                    push_reg_or_default(3, 7,  VK_FORMAT_R32G32_SFLOAT,       32u);
                    push_reg_or_default(4, 9,  VK_FORMAT_R32G32_SFLOAT,       32u);
                    handledCustom = true;
                    break;
                case ShaderId::Fx1BumpEnvLumVS:
                case ShaderId::Fx1BumpEnvNoLumVS:
                    push_reg_or_default(0, 0,  VK_FORMAT_R32G32B32_SFLOAT,    32u);
                    push_reg_or_default(1, 3,  VK_FORMAT_R32G32B32_SFLOAT,    0u);
                    push_reg_or_default(2, 6,  VK_FORMAT_R32_SFLOAT,          32u);
                    push_reg_or_default(3, 7,  VK_FORMAT_R32G32_SFLOAT,       32u);
                    push_reg_or_default(4, 9,  VK_FORMAT_R32G32_SFLOAT,       32u);
                    handledCustom = true;
                    break;
                case ShaderId::Fx3WithShinyVS:
                    push_reg_or_default(0, 0,  VK_FORMAT_R32G32B32_SFLOAT,    32u);
                    push_reg_or_default(1, 4,  VK_FORMAT_R32G32B32_SFLOAT,    0u);
                    push_reg_or_default(2, 7,  VK_FORMAT_R32G32B32A32_SFLOAT, 16u);
                    push_reg_or_default(3, 8,  VK_FORMAT_R32G32_SFLOAT,       32u);
                    push_reg_or_default(4, 10, VK_FORMAT_R32G32_SFLOAT,       32u);
                    push_reg_or_default(5, 12, VK_FORMAT_R32G32_SFLOAT,       32u);
                    handledCustom = true;
                    break;
                case ShaderId::Fx3NoShinyVS:
                    push_reg_or_default(0, 0,  VK_FORMAT_R32G32B32_SFLOAT,    32u);
                    push_reg_or_default(1, 4,  VK_FORMAT_R32G32B32_SFLOAT,    0u);
                    push_reg_or_default(2, 7,  VK_FORMAT_R32G32B32A32_SFLOAT, 16u);
                    push_reg_or_default(3, 8,  VK_FORMAT_R32G32_SFLOAT,       32u);
                    push_reg_or_default(4, 10, VK_FORMAT_R32G32_SFLOAT,       32u);
                    handledCustom = true;
                    break;
                default:
                    break;
                }
            }
        }

        if (!handledCustom) {
            const DWORD fvf = (currentVertexShader_ & 1u) ? 0u : currentVertexShader_;
            std::uint32_t off = 0;
            const bool hasRhw = (fvf & D3DFVF_POSITION_MASK) == D3DFVF_XYZRHW;
            const std::uint32_t posOff = off;
            if (hasRhw) {
                off += 16u;
            } else {
                off += 12u;
                const DWORD posMask = fvf & D3DFVF_POSITION_MASK;
                if (posMask == D3DFVF_XYZB1) off += 4u;
                else if (posMask == D3DFVF_XYZB2) off += 8u;
                else if (posMask == D3DFVF_XYZB3) off += 12u;
                else if (posMask == D3DFVF_XYZB4) off += 16u;
                else if (posMask == D3DFVF_XYZB5) off += 20u;
            }
            const bool hasNormal = (fvf & D3DFVF_NORMAL) != 0u;
            const std::uint32_t normOff = off;
            if (hasNormal) off += 12u;
            if (fvf & D3DFVF_PSIZE) off += 4u;
            const bool hasDiffuse = (fvf & D3DFVF_DIFFUSE) != 0u;
            const std::uint32_t diffOff = off;
            if (hasDiffuse) off += 4u;
            if (fvf & D3DFVF_SPECULAR) off += 4u;
            const std::uint32_t texCount = (fvf & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
            std::uint32_t texOff[8]{};
            const std::uint32_t maxTc = (std::min)(texCount, 8u);
            for (std::uint32_t ti = 0; ti < maxTc; ++ti) {
                texOff[ti] = off;
                const DWORD bits = (fvf >> (16u + ti * 2u)) & 0x3u;
                switch (bits) {
                case 1u: off += 12u; break; // 3 floats
                case 2u: off += 16u; break; // 4 floats
                case 3u: off += 4u;  break; // 1 float
                default: off += 8u;  break; // 2 floats
                }
            }
            const std::uint32_t tc0 = tss_[0][11] & 0xFFFFu; // D3DTSS_TEXCOORDINDEX
            const std::uint32_t tc1 = tss_[1][11] & 0xFFFFu;
            const std::uint32_t effTc0 = (tc0 < maxTc) ? tc0 : 0u;
            const std::uint32_t effTc1 = (tc1 < maxTc) ? tc1 : 0u;

            usedStreams |= 1u;
            if (vsId == ShaderId::Ui2dVS || vsId == ShaderId::VolumetricSmokeVS) {
                cachedAttrs_[attrCount++] = {0, 0, hasRhw ? VK_FORMAT_R32G32B32A32_SFLOAT : VK_FORMAT_R32G32B32_SFLOAT, posOff};
                if (hasDiffuse) cachedAttrs_[attrCount++] = {1, 0, VK_FORMAT_B8G8R8A8_UNORM, diffOff};
                else push_default_attr(1, VK_FORMAT_R32G32B32A32_SFLOAT, 16u);
                if (maxTc >= 1u) cachedAttrs_[attrCount++] = {2, 0, VK_FORMAT_R32G32_SFLOAT, texOff[effTc0]};
                else push_default_attr(2, VK_FORMAT_R32G32_SFLOAT, 32u);
            } else if (vsId == ShaderId::ParticleVS) {
                cachedAttrs_[attrCount++] = {0, 0, VK_FORMAT_R32G32B32_SFLOAT, posOff};
                if (hasDiffuse) cachedAttrs_[attrCount++] = {1, 0, VK_FORMAT_B8G8R8A8_UNORM, diffOff};
                else push_default_attr(1, VK_FORMAT_R32G32B32A32_SFLOAT, 16u);
                if (maxTc >= 1u) cachedAttrs_[attrCount++] = {2, 0, VK_FORMAT_R32G32_SFLOAT, texOff[effTc0]};
                else push_default_attr(2, VK_FORMAT_R32G32_SFLOAT, 32u);
            } else {
                cachedAttrs_[attrCount++] = {0, 0, VK_FORMAT_R32G32B32_SFLOAT, posOff};
                if (hasNormal) cachedAttrs_[attrCount++] = {1, 0, VK_FORMAT_R32G32B32_SFLOAT, normOff};
                else push_default_attr(1, VK_FORMAT_R32G32B32_SFLOAT, 0u);
                if (hasDiffuse) cachedAttrs_[attrCount++] = {2, 0, VK_FORMAT_B8G8R8A8_UNORM, diffOff};
                else push_default_attr(2, VK_FORMAT_R32G32B32A32_SFLOAT, 16u);
                if (maxTc >= 1u) cachedAttrs_[attrCount++] = {3, 0, VK_FORMAT_R32G32_SFLOAT, texOff[effTc0]};
                else push_default_attr(3, VK_FORMAT_R32G32_SFLOAT, 32u);
                if (maxTc >= 1u) cachedAttrs_[attrCount++] = {4, 0, VK_FORMAT_R32G32_SFLOAT, texOff[effTc1]};
                else push_default_attr(4, VK_FORMAT_R32G32_SFLOAT, 32u);
            }
        }

        for (std::uint32_t s = 0; s < kMaxStreams; ++s) {
            if (usedStreams & (1u << s)) {
                const std::uint32_t st = (s == 0 && stride > 0) ? stride
                                         : (boundStreamStrides_[s] > 0 ? boundStreamStrides_[s] : 32u);
                cachedBindings_[bindingCount++] = {s, st, VK_VERTEX_INPUT_RATE_VERTEX};
            }
        }
        if (usedDefaultBinding) {
            cachedBindings_[bindingCount++] = {kDefaultAttrBinding, 0u, VK_VERTEX_INPUT_RATE_INSTANCE};
        }

        cachedBindingCount_ = bindingCount;
        cachedAttrCount_ = attrCount;
        cachedUsedStreams_ = usedStreams;
        cachedVertexLayoutHash_ = fnv1a_hash(cachedBindings_, bindingCount * sizeof(cachedBindings_[0])) ^
                                  (fnv1a_hash(cachedAttrs_, attrCount * sizeof(cachedAttrs_[0])) << 1);
        cachedLayoutStride0_ = stride;
        layoutDirty_ = false;
        pipelineDirty_ = true;
    }
    if (outUsedStreams) *outUsedStreams = cachedUsedStreams_;

    // Resolve graphics pipeline only when pipeline state, layout, or topology changed.
    if (pipelineDirty_ || cachedPrimType_ != pt || cachedPipeline_ == VK_NULL_U64) {
        VkPipelineKey pkey;
        std::memset(&pkey, 0, sizeof(pkey));
        pkey.vsId = static_cast<std::uint32_t>(vsId);
        pkey.psId = static_cast<std::uint32_t>(psId);
        pkey.vertexLayoutHash = cachedVertexLayoutHash_;
        pkey.topology = static_cast<std::uint32_t>(map_topology(pt));
        pkey.cullMode = renderStates_[D3DRS_CULLMODE];
        pkey.fillMode = renderStates_[D3DRS_FILLMODE];
        pkey.blendEnable = renderStates_[D3DRS_ALPHABLENDENABLE] ? 1u : 0u;
        if (pkey.blendEnable) {
            pkey.srcBlend = renderStates_[D3DRS_SRCBLEND];
            pkey.dstBlend = renderStates_[D3DRS_DESTBLEND];
            pkey.blendOp = renderStates_[D3DRS_BLENDOP];
        }
        pkey.colorWriteMask = renderStates_[D3DRS_COLORWRITEENABLE] & 0x0Fu;
        pkey.depthTest = (activeDepthFormat_ != VK_FORMAT_UNDEFINED && renderStates_[D3DRS_ZENABLE]) ? 1u : 0u;
        pkey.depthWrite = (activeDepthFormat_ != VK_FORMAT_UNDEFINED && renderStates_[D3DRS_ZWRITEENABLE]) ? 1u : 0u;
        if (pkey.depthTest) {
            pkey.depthFunc = renderStates_[D3DRS_ZFUNC];
        }
        pkey.stencilEnable = (vk_format_has_stencil(activeDepthFormat_) && renderStates_[D3DRS_STENCILENABLE]) ? 1u : 0u;
        if (pkey.stencilEnable) {
            pkey.stencilFail = renderStates_[D3DRS_STENCILFAIL];
            pkey.stencilZFail = renderStates_[D3DRS_STENCILZFAIL];
            pkey.stencilPass = renderStates_[D3DRS_STENCILPASS];
            pkey.stencilFunc = renderStates_[D3DRS_STENCILFUNC];
            pkey.stencilMask = renderStates_[D3DRS_STENCILMASK];
            pkey.stencilWriteMask = renderStates_[D3DRS_STENCILWRITEMASK];
        }
        pkey.renderPass = activeRenderPass_;

        cachedPipeline_ = get_or_create_pipeline(pkey, cachedBindings_, cachedBindingCount_,
                                                 cachedAttrs_, cachedAttrCount_);
        cachedPrimType_ = pt;
        pipelineDirty_ = false;
    }
    VkPipeline pipe = cachedPipeline_;
    if (pipe == VK_NULL_U64) return false;

    const bool customVs = (currentVertexShader_ & 1u) != 0u;
    const bool useSmokeSoftDepth =
        (psId == ShaderId::VolumetricSmokePS && isMainBackbuffer &&
         depthCopiedForSmokeThisFrame_ && depthCopyView_ != VK_NULL_U64);
    const bool needFrameCb = frameCbDirty_ || !cmdState_.hasCb[0];
    const bool needLightCb = lightCbDirty_ || !cmdState_.hasCb[1];
    const bool needEffectCb = effectCbDirty_ || !cmdState_.hasCb[2] || (psId == ShaderId::VolumetricSmokePS);
    const bool usesDynLightCb = (vsId == ShaderId::CarMegaVS || vsId == ShaderId::Fx2DynLightVS);
    const bool needDynLightCb = (dynLightCbDirty_ && usesDynLightCb) || !cmdState_.hasCb[3];

    auto upload_cb_if_changed = [&](std::uint32_t idx, const void* src, void* cached, VkDeviceSize bytes) -> bool {
        if (!cmdState_.hasCb[idx] || std::memcmp(src, cached, static_cast<std::size_t>(bytes)) != 0) {
            VkDeviceSize off = 0u;
            void* dst = alloc_uniform(bytes, off);
            if (!dst) return false;
            std::memcpy(dst, src, static_cast<std::size_t>(bytes));
            std::memcpy(cached, src, static_cast<std::size_t>(bytes));
            cmdState_.cbOff[idx] = static_cast<std::uint32_t>(off);
            cmdState_.hasCb[idx] = true;
        }
        return true;
    };

    const float rtW = static_cast<float>((std::max)(1u, current_rt_width()));
    const float rtH = static_cast<float>((std::max)(1u, current_rt_height()));
    const float vpW = static_cast<float>(viewport_.Width > 0 ? viewport_.Width : current_rt_width());
    const float vpH = static_cast<float>(viewport_.Height > 0 ? viewport_.Height : current_rt_height());

    // b0: FrameCB (only pack & upload when dirty)
    if (needFrameCb) {
        FrameCB fcb{};
        if (customVs) {
            switch (vsId) {
            case ShaderId::CarMegaVS:
                mat4_transpose(&vsConstants_[0][0], fcb.gMatWorld);
                mat4_transpose(&vsConstants_[4][0], fcb.gMatWorldView);
                mat4_transpose(&vsConstants_[8][0], fcb.gMatViewProject);
                mat4_transpose(&vsConstants_[12][0], fcb.gMatWorldViewProject);
                std::memcpy(fcb.gEyePosition, vsConstants_[19], 4 * sizeof(float));
                break;
            case ShaderId::Fx0EnvMapOnlyVS:
            case ShaderId::Fx0EnvMapShinyVS:
            case ShaderId::Fx1BumpEnvLumVS:
            case ShaderId::Fx1BumpEnvNoLumVS:
                mat4_transpose(&vsConstants_[0][0], fcb.gMatWorld);
                mat4_transpose(&vsConstants_[4][0], fcb.gMatViewProject);
                std::memcpy(fcb.gEyePosition, vsConstants_[8], 4 * sizeof(float));
                mat4_transpose(&vsConstants_[14][0], fcb.gMatWorldViewProject);
                mat4_transpose(&vsConstants_[18][0], fcb.gMatWorldView);
                break;
            case ShaderId::Fx2DynLightVS:
                mat4_transpose(&vsConstants_[0][0], fcb.gMatWorldViewProject);
                mat4_transpose(&vsConstants_[21][0], fcb.gMatWorldView);
                break;
            case ShaderId::Fx3WithShinyVS:
            case ShaderId::Fx3NoShinyVS:
                mat4_transpose(&vsConstants_[0][0], fcb.gMatWorld);
                mat4_transpose(&vsConstants_[4][0], fcb.gMatWorldViewProject);
                mat4_transpose(&vsConstants_[12][0], fcb.gMatWorldView);
                break;
            case ShaderId::ShadowVolumeVS:
                mat4_transpose(&vsConstants_[0][0], fcb.gMatWorldViewProject);
                break;
            default:
                mat4_transpose(&vsConstants_[0][0], fcb.gMatWorld);
                mat4_transpose(&vsConstants_[4][0], fcb.gMatWorldView);
                mat4_transpose(&vsConstants_[8][0], fcb.gMatViewProject);
                mat4_transpose(&vsConstants_[12][0], fcb.gMatWorldViewProject);
                std::memcpy(fcb.gEyePosition, vsConstants_[19], 4 * sizeof(float));
                break;
            }
        } else {
            if (ffpMatricesDirty_) {
                if (viewProjDirty_) {
                    mat4_mul(matView_, matProj_, cachedMatViewProj_);
                    cachedEyePos_[0] = -(matView_[12] * matView_[0] + matView_[13] * matView_[1] + matView_[14] * matView_[2]);
                    cachedEyePos_[1] = -(matView_[12] * matView_[4] + matView_[13] * matView_[5] + matView_[14] * matView_[6]);
                    cachedEyePos_[2] = -(matView_[12] * matView_[8] + matView_[13] * matView_[9] + matView_[14] * matView_[10]);
                    cachedEyePos_[3] = 1.0f;
                    viewProjDirty_ = false;
                }
                mat4_mul(matWorld_, matView_, cachedMatWorldView_);
                mat4_mul(matWorld_, cachedMatViewProj_, cachedMatWorldViewProj_);
                ffpMatricesDirty_ = false;
            }
            if (vsId == ShaderId::VolumetricSmokeVS) {
                // Inverse view matrix (3x3 transpose + eyePos in row 3) for world-anchored 3D FBM.
                fcb.gMatWorld[0]  = matView_[0];  fcb.gMatWorld[1]  = matView_[4];  fcb.gMatWorld[2]  = matView_[8];  fcb.gMatWorld[3]  = 0.0f;
                fcb.gMatWorld[4]  = matView_[1];  fcb.gMatWorld[5]  = matView_[5];  fcb.gMatWorld[6]  = matView_[9];  fcb.gMatWorld[7]  = 0.0f;
                fcb.gMatWorld[8]  = matView_[2];  fcb.gMatWorld[9]  = matView_[6];  fcb.gMatWorld[10] = matView_[10]; fcb.gMatWorld[11] = 0.0f;
                fcb.gMatWorld[12] = cachedEyePos_[0];
                fcb.gMatWorld[13] = cachedEyePos_[1];
                fcb.gMatWorld[14] = cachedEyePos_[2];
                fcb.gMatWorld[15] = 1.0f;

                const float* projSrc = (std::fabs(last3dProj_[0]) > 0.01f) ? last3dProj_ : matProj_;
                fcb.gMatWorldView[0] = (std::fabs(projSrc[0]) > 1e-5f) ? (1.0f / projSrc[0]) : 0.75f;
                fcb.gMatWorldView[5] = (std::fabs(projSrc[5]) > 1e-5f) ? (1.0f / projSrc[5]) : 0.56f;
            } else {
                std::memcpy(fcb.gMatWorld, matWorld_, sizeof(matWorld_));
                std::memcpy(fcb.gMatWorldView, cachedMatWorldView_, sizeof(cachedMatWorldView_));
            }
            std::memcpy(fcb.gMatViewProject, cachedMatViewProj_, sizeof(cachedMatViewProj_));
            std::memcpy(fcb.gMatWorldViewProject, cachedMatWorldViewProj_, sizeof(cachedMatWorldViewProj_));
            std::memcpy(fcb.gEyePosition, cachedEyePos_, sizeof(cachedEyePos_));
        }

        // Capture UNJITTERED ViewProj & EyePos before applying SMAA T2x subpixel jitter.
        if (customVs) {
            const float vpRow0Sum =
                std::fabs(fcb.gMatViewProject[0]) + std::fabs(fcb.gMatViewProject[1]) +
                std::fabs(fcb.gMatViewProject[2]) + std::fabs(fcb.gMatViewProject[3]);
            if (vpRow0Sum > 1e-5f) {
                std::memcpy(lastUnjitteredViewProj_, fcb.gMatViewProject, sizeof(lastUnjitteredViewProj_));
                std::memcpy(lastUnjitteredEyePos_, fcb.gEyePosition, sizeof(lastUnjitteredEyePos_));
            } else if (std::fabs(matProj_[0]) > 0.01f && std::fabs(matProj_[5]) > 0.01f) {
                mat4_mul(matView_, matProj_, lastUnjitteredViewProj_);
                lastUnjitteredEyePos_[0] = -(matView_[12] * matView_[0] + matView_[13] * matView_[1] + matView_[14] * matView_[2]);
                lastUnjitteredEyePos_[1] = -(matView_[12] * matView_[4] + matView_[13] * matView_[5] + matView_[14] * matView_[6]);
                lastUnjitteredEyePos_[2] = -(matView_[12] * matView_[8] + matView_[13] * matView_[9] + matView_[14] * matView_[10]);
                lastUnjitteredEyePos_[3] = 1.0f;
            }
        } else {
            std::memcpy(lastUnjitteredViewProj_, cachedMatViewProj_, sizeof(lastUnjitteredViewProj_));
            std::memcpy(lastUnjitteredEyePos_, cachedEyePos_, sizeof(lastUnjitteredEyePos_));
        }

        // Apply SMAA T2x +/-0.25 px alternating subpixel clip-space jitter on fullscreen main 3D draws only.
        // Non-fullscreen viewports (e.g. Weekend / Player Info previews) run unjittered SMAA 1x to prevent bobbing.
        const std::uint32_t effVpW = viewport_.Width > 0u ? viewport_.Width : swapchainExtent_.width;
        const std::uint32_t effVpH = viewport_.Height > 0u ? viewport_.Height : swapchainExtent_.height;
        const bool isFullscreen3d =
            (effVpW * 4u >= swapchainExtent_.width * 3u && effVpH * 4u >= swapchainExtent_.height * 3u);
        if (modernOpts_.enableSmaaT2x && isMainBackbuffer && isFullscreen3d &&
            vsId != ShaderId::Ui2dVS && vsId != ShaderId::VolumetricSmokeVS) {
            const float jxPx = (smaaFrameIdx_ == 0u) ? -0.25f : 0.25f;
            const float jyPx = (smaaFrameIdx_ == 0u) ?  0.25f : -0.25f;
            const float ndcJx =  2.0f * jxPx / vpW;
            const float ndcJy = -2.0f * jyPx / vpH;
            apply_clip_jitter(fcb.gMatWorldViewProject, ndcJx, ndcJy);
            apply_clip_jitter(fcb.gMatViewProject, ndcJx, ndcJy);
        }

        fcb.gFogParams[0] = dword_to_float(renderStates_[D3DRS_FOGSTART]);
        fcb.gFogParams[1] = dword_to_float(renderStates_[D3DRS_FOGEND]);
        fcb.gFogParams[2] = dword_to_float(renderStates_[D3DRS_FOGDENSITY]);
        const bool fogOn = renderStates_[D3DRS_FOGENABLE] != 0u;
        const DWORD fogMode = renderStates_[D3DRS_FOGTABLEMODE] != D3DFOG_NONE
                                  ? renderStates_[D3DRS_FOGTABLEMODE]
                                  : renderStates_[D3DRS_FOGVERTEXMODE];
        fcb.gFogParams[3] = fogOn ? static_cast<float>(fogMode) : 0.0f;
        unpack_d3dcolor(renderStates_[D3DRS_FOGCOLOR], fcb.gFogColor);

        if (vsId == ShaderId::Ui2dVS || vsId == ShaderId::VolumetricSmokeVS) {
            fcb.gViewportParams[0] = rtW;
            fcb.gViewportParams[1] = rtH;
            fcb.gViewportParams[2] = 1.0f / rtW;
            fcb.gViewportParams[3] = 1.0f / rtH;
        } else {
            fcb.gViewportParams[0] = vpW;
            fcb.gViewportParams[1] = vpH;
            fcb.gViewportParams[2] = 1.0f / vpW;
            fcb.gViewportParams[3] = 1.0f / vpH;
        }
        if (!upload_cb_if_changed(0u, &fcb, &cmdState_.cb0, sizeof(FrameCB))) return false;
        frameCbDirty_ = false;
    }

    // b1: LightMaterialCB (only pack & upload when dirty)
    if (needLightCb) {
        LightMaterialCB lcb{};
        if (customVs) {
            switch (vsId) {
            case ShaderId::CarMegaVS:
                std::memcpy(lcb.gLightDir, vsConstants_[16], 4 * sizeof(float));
                lcb.gLightDir[3] = 1.0f;
                std::memcpy(lcb.gLightAmbient, vsConstants_[17], 4 * sizeof(float));
                std::memcpy(lcb.gLightDiffuse, vsConstants_[18], 4 * sizeof(float));
                break;
            case ShaderId::Fx3WithShinyVS:
            case ShaderId::Fx3NoShinyVS:
                std::memcpy(lcb.gLightDir, vsConstants_[8], 4 * sizeof(float));
                lcb.gLightDir[3] = 1.0f;
                std::memcpy(lcb.gLightAmbient, vsConstants_[9], 4 * sizeof(float));
                std::memcpy(lcb.gLightDiffuse, vsConstants_[10], 4 * sizeof(float));
                break;
            case ShaderId::ShadowVolumeVS:
                std::memcpy(lcb.gLightDir, vsConstants_[4], 4 * sizeof(float));
                lcb.gLightDir[3] = 1.0f;
                break;
            default:
                lcb.gLightDir[3] = 1.0f;
                break;
            }
        }

        const bool lightingOn = !customVs && (renderStates_[D3DRS_LIGHTING] != 0u);
        bool anyLight = false;
        if (!customVs) {
            unpack_d3dcolor(renderStates_[D3DRS_AMBIENT], lcb.gLightAmbient);
            for (std::uint32_t i = 0; i < 8u; ++i) {
                if (lightEnabled_[i]) {
                    anyLight = true;
                    lcb.gLightDir[0] = -lights_[i].Direction.x;
                    lcb.gLightDir[1] = -lights_[i].Direction.y;
                    lcb.gLightDir[2] = -lights_[i].Direction.z;
                    lcb.gLightDiffuse[0] = lights_[i].Diffuse.r;
                    lcb.gLightDiffuse[1] = lights_[i].Diffuse.g;
                    lcb.gLightDiffuse[2] = lights_[i].Diffuse.b;
                    lcb.gLightDiffuse[3] = lights_[i].Diffuse.a;
                    lcb.gLightAmbient[0] += lights_[i].Ambient.r;
                    lcb.gLightAmbient[1] += lights_[i].Ambient.g;
                    lcb.gLightAmbient[2] += lights_[i].Ambient.b;
                    break;
                }
            }
            lcb.gLightDir[3] = (lightingOn && anyLight) ? 1.0f : 0.0f;
        }
        if (customVs || (lightingOn && anyLight)) {
            lcb.gMaterialDiffuse[0] = material_.Diffuse.r;
            lcb.gMaterialDiffuse[1] = material_.Diffuse.g;
            lcb.gMaterialDiffuse[2] = material_.Diffuse.b;
            lcb.gMaterialDiffuse[3] = material_.Diffuse.a;
        } else {
            lcb.gMaterialDiffuse[0] = 1.0f;
            lcb.gMaterialDiffuse[1] = 1.0f;
            lcb.gMaterialDiffuse[2] = 1.0f;
            lcb.gMaterialDiffuse[3] = 1.0f;
        }
        lcb.gMaterialEmissive[0] = material_.Emissive.r;
        lcb.gMaterialEmissive[1] = material_.Emissive.g;
        lcb.gMaterialEmissive[2] = material_.Emissive.b;
        if (renderStates_[D3DRS_ALPHATESTENABLE] != 0u) {
            const DWORD alphaFunc = renderStates_[D3DRS_ALPHAFUNC];
            const float ref = static_cast<float>(renderStates_[D3DRS_ALPHAREF] & 0xFFu);
            if (alphaFunc == D3DCMP_ALWAYS) {
                lcb.gMaterialEmissive[3] = -1.0f;
            } else if (alphaFunc == D3DCMP_GREATER) {
                lcb.gMaterialEmissive[3] = (ref + 0.5f) / 255.0f;
            } else {
                lcb.gMaterialEmissive[3] = ref / 255.0f;
            }
        } else {
            lcb.gMaterialEmissive[3] = -1.0f;
        }

        auto stage_uses_texture = [&](std::uint32_t s) -> bool {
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
            const bool hasTexCoords = ((currentVertexShader_ & 1u) != 0u) ||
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
        std::uint32_t stage0Mode = 0u;
        if (stage_uses_texture(0u)) {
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
        lcb.gStageConfig[0] = stage0Mode;
        lcb.gStageConfig[1] = (psId == ShaderId::VolumetricSmokePS)
            ? (useSmokeSoftDepth ? 1u : 0u)
            : (stage_uses_texture(1u) ? 1u : 0u);
        lcb.gStageConfig[2] = map_ffp_op(tss_[1][D3DTSS_COLOROP]);
        lcb.gStageConfig[3] = map_ffp_op(tss_[1][D3DTSS_ALPHAOP]);
        unpack_d3dcolor(renderStates_[D3DRS_TEXTUREFACTOR], lcb.gTextureFactor);
        if (psId == ShaderId::VolumetricSmokePS) {
            std::memcpy(lcb.gLightDir, last3dLightDir_, 4 * sizeof(float));
        }

        if (!upload_cb_if_changed(1u, &lcb, &cmdState_.cb1, sizeof(LightMaterialCB))) return false;
        lightCbDirty_ = false;
    }

    // b2: EffectCB (only pack & upload when dirty)
    if (needEffectCb) {
        EffectCB ecb{};
        mat4_identity(ecb.gEnvRotate);
        ecb.gEnvParams[0] = 5.0f;
        ecb.gEnvParams[1] = 30.0f;
        if (customVs) {
            if (vsId == ShaderId::CarMegaVS) {
                ecb.gEnvParams[0] = (vsConstants_[20][0] > 0.0f) ? vsConstants_[20][0] : 5.0f;
                mat4_transpose(&vsConstants_[21][0], ecb.gEnvRotate);
            } else if (vsId == ShaderId::Fx0EnvMapOnlyVS || vsId == ShaderId::Fx0EnvMapShinyVS ||
                       vsId == ShaderId::Fx1BumpEnvLumVS || vsId == ShaderId::Fx1BumpEnvNoLumVS) {
                if ((vsId == ShaderId::Fx0EnvMapOnlyVS || vsId == ShaderId::Fx0EnvMapShinyVS) &&
                    vsConstants_[9][0] > 0.0f) {
                    ecb.gEnvParams[0] = vsConstants_[9][0];
                }
                mat4_transpose(&vsConstants_[10][0], ecb.gEnvRotate);
            } else if (vsId == ShaderId::ShadowVolumeVS) {
                if (vsConstants_[60][0] > 0.0f) ecb.gEnvParams[1] = vsConstants_[60][0];
            }
        }
        ecb.gBumpEnvMat[0] = dword_to_float(tss_[0][D3DTSS_BUMPENVMAT00]);
        ecb.gBumpEnvMat[1] = dword_to_float(tss_[0][D3DTSS_BUMPENVMAT01]);
        ecb.gBumpEnvMat[2] = dword_to_float(tss_[0][D3DTSS_BUMPENVMAT10]);
        ecb.gBumpEnvMat[3] = dword_to_float(tss_[0][D3DTSS_BUMPENVMAT11]);
        ecb.gBumpLumParams[0] = dword_to_float(tss_[0][D3DTSS_BUMPENVLSCALE]);
        ecb.gBumpLumParams[1] = dword_to_float(tss_[0][D3DTSS_BUMPENVLOFFSET]);
        unpack_d3dcolor(renderStates_[D3DRS_TEXTUREFACTOR], ecb.gShadowColor);
        if (psId == ShaderId::VolumetricSmokePS) {
            const float* projSrc = (std::fabs(last3dProj_[0]) > 0.01f) ? last3dProj_ : matProj_;
            ecb.gEnvParams[2] = 1.5f;
            ecb.gEnvParams[3] = static_cast<float>(monotonic_ms() - startTickMs_) * 0.001f;
            ecb.gBumpLumParams[2] = projSrc[10];
            ecb.gBumpLumParams[3] = projSrc[14];
        }
        if (!upload_cb_if_changed(2u, &ecb, &cmdState_.cb2, sizeof(EffectCB))) return false;
        effectCbDirty_ = false;
    }

    // b3: DynLightCB (only pack & upload when dirty)
    if (needDynLightCb) {
        DynLightCB dcb{};
        mat4_identity(dcb.gMatLightmapOrientationT);
        if (customVs) {
            if (vsId == ShaderId::CarMegaVS) {
                mat4_transpose(&vsConstants_[25][0], dcb.gMatLightmapOrientationT);
                std::memcpy(dcb.gLightmapPos, vsConstants_[29], 4 * sizeof(float));
                dcb.gDynFadeParams[0] = vsConstants_[30][0];
                dcb.gDynFadeParams[1] = vsConstants_[31][0];
                dcb.gDynFadeParams[2] = vsConstants_[32][0];
                dcb.gDynFadeParams[3] = vsConstants_[33][0];
                dcb.gDynScaleParams[0] = vsConstants_[34][0];
                dcb.gDynScaleParams[1] = vsConstants_[35][0];
                dcb.gDynScaleParams[2] = vsConstants_[36][0];
                dcb.gDynScaleParams[3] = vsConstants_[37][0];
            } else if (vsId == ShaderId::Fx2DynLightVS) {
                mat4_transpose(&vsConstants_[8][0], dcb.gMatLightmapOrientationT);
                std::memcpy(dcb.gLightmapPos, vsConstants_[12], 4 * sizeof(float));
                dcb.gDynFadeParams[0] = vsConstants_[13][0];
                dcb.gDynFadeParams[1] = vsConstants_[14][0];
                dcb.gDynFadeParams[2] = vsConstants_[15][0];
                dcb.gDynFadeParams[3] = vsConstants_[16][0];
                dcb.gDynScaleParams[0] = vsConstants_[17][0];
                dcb.gDynScaleParams[1] = vsConstants_[18][0];
                dcb.gDynScaleParams[2] = vsConstants_[19][0];
                dcb.gDynScaleParams[3] = vsConstants_[20][0];
            }
        }
        if (!upload_cb_if_changed(3u, &dcb, &cmdState_.cb3, sizeof(DynLightCB))) return false;
        if (usesDynLightCb) dynLightCbDirty_ = false;
    }

    // Track main 3D scene camera/projection/lighting ONLY when a modern post-FX is enabled.
    if ((modernOpts_.enableXeGTAO || modernOpts_.enableRealtimeReflections ||
         modernOpts_.enableVolumetricSmoke || modernOpts_.enableSmaaT2x) &&
        (!rendered3dThisFrame_ || needFrameCb || needLightCb) &&
        isMainBackbuffer && vsId != ShaderId::Ui2dVS && vsId != ShaderId::VolumetricSmokeVS &&
        std::fabs(matProj_[0]) > 0.01f && std::fabs(matProj_[5]) > 0.01f && matProj_[11] > 0.5f &&
        vpW >= static_cast<float>(swapchainExtent_.width) * 0.5f &&
        vpH >= static_cast<float>(swapchainExtent_.height) * 0.5f) {
        rendered3dThisFrame_ = true;
        rendered3dAnyThisFrame_ = true;
        std::memcpy(last3dProj_, matProj_, sizeof(last3dProj_));
        std::memcpy(last3dViewProj_, lastUnjitteredViewProj_, sizeof(last3dViewProj_));
        std::memcpy(last3dEyePos_, lastUnjitteredEyePos_, sizeof(last3dEyePos_));
        last3dViewport_ = viewport_;
        const float lSq = cmdState_.cb1.gLightDir[0] * cmdState_.cb1.gLightDir[0] +
                          cmdState_.cb1.gLightDir[1] * cmdState_.cb1.gLightDir[1] +
                          cmdState_.cb1.gLightDir[2] * cmdState_.cb1.gLightDir[2];
        if (lSq > 1e-6f) {
            std::memcpy(last3dLightDir_, cmdState_.cb1.gLightDir, sizeof(last3dLightDir_));
        }
    }

    // Look up (or allocate/write once) descriptor set only when textures/samplers/RT/shader changed.
    if (descSetDirty_ || cachedDescSet_ == VK_NULL_U64) {
        VkDescSetCacheKey dkey{};
        for (std::uint32_t s = 0; s < kMaxTexStages; ++s) {
            const bool isFeedbackRt = (boundTextures_[s] != nullptr && boundTextures_[s] == activeRtTex);
            const bool hasTex = (!isFeedbackRt && boundTextures_[s] && boundTextures_[s]->view() != VK_NULL_U64);
            dkey.views[s] = hasTex ? boundTextures_[s]->view() : defaultWhiteView_;
            dkey.samplers[s] = hasTex ? get_or_create_sampler(s) : defaultSampler_;
        }
        if (psId == ShaderId::CarMegaPS || psId == ShaderId::Fx0EnvMapOnlyPS || psId == ShaderId::Fx0EnvMapShinyPS) {
            if (modernOpts_.enableRealtimeReflections) {
                if (boundTextures_[0] != nullptr && boundTextures_[0] != activeRtTex &&
                    boundTextures_[0]->view() != VK_NULL_U64 && boundTextures_[0] != lastStaticEnvMap_) {
                    if (lastStaticEnvMap_) lastStaticEnvMap_->Release();
                    lastStaticEnvMap_ = boundTextures_[0];
                    lastStaticEnvMap_->AddRef();
                }
                if (rtReflectReady_ && rtReflectView_ != VK_NULL_U64) {
                    dkey.views[0] = rtReflectView_;
                    dkey.samplers[0] = linearClampSampler_;
                }
            }
        }
        if (useSmokeSoftDepth) {
            dkey.views[1] = depthCopyView_;
            dkey.samplers[1] = pointClampSampler_;
        }
        cachedDescSet_ = get_or_create_descriptor_set(dkey);
        descSetDirty_ = false;
    }
    VkDescriptorSet descSet = cachedDescSet_;
    if (descSet == VK_NULL_U64) return false;

    VkCommandBuffer cmd = frames_[frameIndex_].commandBuffer;
    if (cmdState_.pipe != pipe) {
        vk_.vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipe);
        cmdState_.pipe = pipe;
    }
    const std::uint32_t dynOffsets[4] = {
        cmdState_.cbOff[0], cmdState_.cbOff[1], cmdState_.cbOff[2], cmdState_.cbOff[3]
    };
    if (cmdState_.descSet != descSet ||
        cmdState_.dynOffsets[0] != dynOffsets[0] || cmdState_.dynOffsets[1] != dynOffsets[1] ||
        cmdState_.dynOffsets[2] != dynOffsets[2] || cmdState_.dynOffsets[3] != dynOffsets[3]) {
        vk_.vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelineLayout_,
                                    0, 1, &descSet, 4u, dynOffsets);
        cmdState_.descSet = descSet;
        cmdState_.dynOffsets[0] = dynOffsets[0];
        cmdState_.dynOffsets[1] = dynOffsets[1];
        cmdState_.dynOffsets[2] = dynOffsets[2];
        cmdState_.dynOffsets[3] = dynOffsets[3];
    }

    // Viewport & scissor (only recompute when dirty, invalidated by new render pass, or 3D<->2D transition)
    const bool isScreenSpace = (vsId == ShaderId::Ui2dVS || vsId == ShaderId::VolumetricSmokeVS);
    if (isScreenSpace != cachedLastWasScreenSpace_) {
        viewportDirty_ = true;
        cachedLastWasScreenSpace_ = isScreenSpace;
    }
    if (viewportDirty_ || !cmdState_.hasVp || !cmdState_.hasScissor) {
        VkViewport vp{};
        if (isScreenSpace) {
            vp.x = 0.0f;
            vp.y = rtH;
            vp.width = rtW;
            vp.height = -rtH;
            vp.minDepth = 0.0f;
            vp.maxDepth = 1.0f;
        } else {
            vp.x = static_cast<float>(viewport_.X);
            vp.y = static_cast<float>(viewport_.Y) + vpH;
            vp.width = vpW;
            vp.height = -vpH;
            float minZ = (std::max)(0.0f, (std::min)(1.0f, viewport_.MinZ));
            float maxZ = (std::max)(0.0f, (std::min)(1.0f, viewport_.MaxZ));
            if (maxZ < minZ) {
                minZ = 0.0f;
                maxZ = 1.0f;
            }
            vp.minDepth = minZ;
            vp.maxDepth = maxZ;
        }
        if (!cmdState_.hasVp || std::memcmp(&cmdState_.vp, &vp, sizeof(vp)) != 0) {
            vk_.vkCmdSetViewport(cmd, 0, 1, &vp);
            cmdState_.vp = vp;
            cmdState_.hasVp = true;
        }

        const std::int32_t rtWi = static_cast<std::int32_t>(current_rt_width());
        const std::int32_t rtHi = static_cast<std::int32_t>(current_rt_height());
        const std::int32_t scX0 = (std::max)(0, (std::min)(static_cast<std::int32_t>(viewport_.X), rtWi));
        const std::int32_t scY0 = (std::max)(0, (std::min)(static_cast<std::int32_t>(viewport_.Y), rtHi));
        const std::int32_t scX1 = (std::max)(scX0, (std::min)(static_cast<std::int32_t>(viewport_.X) + static_cast<std::int32_t>(vpW), rtWi));
        const std::int32_t scY1 = (std::max)(scY0, (std::min)(static_cast<std::int32_t>(viewport_.Y) + static_cast<std::int32_t>(vpH), rtHi));
        VkRect2D scissor{{scX0, scY0}, {static_cast<std::uint32_t>(scX1 - scX0), static_cast<std::uint32_t>(scY1 - scY0)}};
        if (scissor.extent.width == 0u || scissor.extent.height == 0u) {
            scissor = {{0, 0}, {static_cast<std::uint32_t>((std::max)(1, rtWi)), static_cast<std::uint32_t>((std::max)(1, rtHi))}};
        }
        if (!cmdState_.hasScissor || std::memcmp(&cmdState_.scissor, &scissor, sizeof(scissor)) != 0) {
            vk_.vkCmdSetScissor(cmd, 0, 1, &scissor);
            cmdState_.scissor = scissor;
            cmdState_.hasScissor = true;
        }
        viewportDirty_ = false;
    }

    // Dynamic states: depth bias, stencil ref, blend constants (only check when dirty)
    if (dynStateDirty_ || !cmdState_.hasDepthBias || !cmdState_.hasStencilRef || !cmdState_.hasBlendConst) {
        const DWORD zbias = renderStates_[47]; // D3DRS_ZBIAS
        const float biasConst = (zbias == 0u) ? 0.0f : -static_cast<float>(zbias) * (depthIs16Bit_ ? 1.0f : 2.0f);
        if (!cmdState_.hasDepthBias || cmdState_.depthBias != biasConst) {
            vk_.vkCmdSetDepthBias(cmd, biasConst, 0.0f, 0.0f);
            cmdState_.depthBias = biasConst;
            cmdState_.hasDepthBias = true;
        }

        const std::uint32_t stencilRef = renderStates_[D3DRS_STENCILREF];
        if (!cmdState_.hasStencilRef || cmdState_.stencilRef != stencilRef) {
            vk_.vkCmdSetStencilReference(cmd, VK_STENCIL_FACE_FRONT_AND_BACK, stencilRef);
            cmdState_.stencilRef = stencilRef;
            cmdState_.hasStencilRef = true;
        }

        const DWORD texFactor = renderStates_[D3DRS_TEXTUREFACTOR];
        if (!cmdState_.hasBlendConst || cmdState_.blendConstRaw != texFactor) {
            float blendConst[4]{};
            unpack_d3dcolor(texFactor, blendConst);
            vk_.vkCmdSetBlendConstants(cmd, blendConst);
            cmdState_.blendConstRaw = texFactor;
            cmdState_.hasBlendConst = true;
        }
        dynStateDirty_ = false;
    }

    return true;
}

} // namespace

void* WINAPI dxg_create_vk() {
    auto* api = new VkApiWrapper();
    if (!api->initialize()) {
        api->Release();
        return nullptr;
    }
    return api;
}

void* WINAPI dxg_create_d3d9() {
    return dxg_create_vk();
}

void dxg_configure_borderless_fullscreen_window(HWND hwnd, RECT* outMonitorRect) {
#ifdef _WIN32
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
#else
    RECT monRect{0, 0, 1920, 1080};
    if (hwnd) {
        SDL_Window* win = reinterpret_cast<SDL_Window*>(hwnd);
        SDL_SetWindowFullscreenMode(win, nullptr);
        SDL_SetWindowFullscreen(win, true);
        SDL_Rect bounds{};
        const SDL_DisplayID display = SDL_GetDisplayForWindow(win);
        if (display && SDL_GetDisplayBounds(display, &bounds)) {
            monRect.left = bounds.x;
            monRect.top = bounds.y;
            monRect.right = bounds.x + bounds.w;
            monRect.bottom = bounds.y + bounds.h;
        } else {
            int pw = 0;
            int ph = 0;
            if (SDL_GetWindowSizeInPixels(win, &pw, &ph) && pw > 0 && ph > 0) {
                monRect.right = pw;
                monRect.bottom = ph;
            }
        }
    }
    if (outMonitorRect) {
        *outMonitorRect = monRect;
    }
#endif
}

} // namespace nr::graphics
