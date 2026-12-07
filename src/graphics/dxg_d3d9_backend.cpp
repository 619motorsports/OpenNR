#include "../platform/msvc_alias.h"
#include "dxg_d3d9_backend.h"
#include "modern_gfx_options.h"
#include "shaders/smaa_d3d9.h"
#include "smaa_luts.h"
#include "video_driver_info.h"

#include <d3d9.h>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace nr::graphics {

NR_ASSERT_LAYOUT_32((sizeof(video_driver_detail::D3D9AdapterIdentifierMin) == sizeof(D3DADAPTER_IDENTIFIER9)), "");
NR_ASSERT_LAYOUT_32((offsetof(video_driver_detail::D3D9AdapterIdentifierMin, DriverVersion) ==
              offsetof(D3DADAPTER_IDENTIFIER9, DriverVersion)), "");
NR_ASSERT_LAYOUT_32((offsetof(video_driver_detail::D3D9AdapterIdentifierMin, VendorId) ==
              offsetof(D3DADAPTER_IDENTIFIER9, VendorId)), "");
NR_ASSERT_LAYOUT_32((offsetof(video_driver_detail::D3D9AdapterIdentifierMin, DeviceId) ==
              offsetof(D3DADAPTER_IDENTIFIER9, DeviceId)), "");

namespace {

using Word = std::uint32_t;

// Lightweight exception-free dynamic array so rend_dxg.dll needs no MSVCP140.dll dependency.
template<class T>
class PodVec {
public:
    PodVec() = default;
    ~PodVec() { std::free(data_); }
    PodVec(const PodVec&) = delete;
    PodVec& operator=(const PodVec&) = delete;

    void clear() { size_ = 0; }
    std::size_t size() const { return size_; }
    T* data() { return data_; }
    const T* data() const { return data_; }
    T& operator[](std::size_t i) { return data_[i]; }
    const T& operator[](std::size_t i) const { return data_[i]; }
    T* begin() { return data_; }
    T* end() { return data_ + size_; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + size_; }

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

void convert_caps(const D3DCAPS9& src, D3D8Caps& dst) {
    dst.DeviceType = src.DeviceType;
    dst.AdapterOrdinal = src.AdapterOrdinal;
    dst.Caps = src.Caps;
    dst.Caps2 = src.Caps2;
    dst.Caps3 = src.Caps3;
    dst.PresentationIntervals = src.PresentationIntervals;
    dst.CursorCaps = src.CursorCaps;
    dst.DevCaps = src.DevCaps;
    dst.PrimitiveMiscCaps = src.PrimitiveMiscCaps;
    dst.RasterCaps = src.RasterCaps;
    dst.ZCmpCaps = src.ZCmpCaps;
    dst.SrcBlendCaps = src.SrcBlendCaps;
    dst.DestBlendCaps = src.DestBlendCaps;
    dst.AlphaCmpCaps = src.AlphaCmpCaps;
    dst.ShadeCaps = src.ShadeCaps;
    dst.TextureCaps = src.TextureCaps;
    dst.TextureFilterCaps = src.TextureFilterCaps;
    dst.CubeTextureFilterCaps = src.CubeTextureFilterCaps;
    dst.VolumeTextureFilterCaps = src.VolumeTextureFilterCaps;
    dst.TextureAddressCaps = src.TextureAddressCaps;
    dst.VolumeTextureAddressCaps = src.VolumeTextureAddressCaps;
    dst.LineCaps = src.LineCaps;
    dst.MaxTextureWidth = src.MaxTextureWidth;
    dst.MaxTextureHeight = src.MaxTextureHeight;
    dst.MaxVolumeExtent = src.MaxVolumeExtent;
    dst.MaxTextureRepeat = src.MaxTextureRepeat;
    dst.MaxTextureAspectRatio = src.MaxTextureAspectRatio;
    dst.MaxAnisotropy = src.MaxAnisotropy;
    dst.MaxVertexW = src.MaxVertexW;
    dst.GuardBandLeft = src.GuardBandLeft;
    dst.GuardBandTop = src.GuardBandTop;
    dst.GuardBandRight = src.GuardBandRight;
    dst.GuardBandBottom = src.GuardBandBottom;
    dst.ExtentsAdjust = src.ExtentsAdjust;
    dst.StencilCaps = src.StencilCaps;
    dst.FVFCaps = src.FVFCaps;
    dst.TextureOpCaps = src.TextureOpCaps;
    dst.MaxTextureBlendStages = src.MaxTextureBlendStages;
    dst.MaxSimultaneousTextures = src.MaxSimultaneousTextures;
    dst.VertexProcessingCaps = src.VertexProcessingCaps;
    dst.MaxActiveLights = src.MaxActiveLights;
    dst.MaxUserClipPlanes = src.MaxUserClipPlanes;
    dst.MaxVertexBlendMatrices = src.MaxVertexBlendMatrices;
    dst.MaxVertexBlendMatrixIndex = src.MaxVertexBlendMatrixIndex;
    dst.MaxPointSize = src.MaxPointSize;
    dst.MaxPrimitiveCount = src.MaxPrimitiveCount;
    dst.MaxVertexIndex = src.MaxVertexIndex;
    dst.MaxStreams = src.MaxStreams;
    dst.MaxStreamStride = src.MaxStreamStride;
    dst.VertexShaderVersion = src.VertexShaderVersion;
    dst.MaxVertexShaderConst = src.MaxVertexShaderConst;
    dst.PixelShaderVersion = src.PixelShaderVersion;
    dst.MaxPixelShaderValue = src.PixelShader1xMaxValue;
}

void convert_surface_desc(const D3DSURFACE_DESC& src, D3D8SurfaceDesc& dst) {
    dst.Format = src.Format;
    dst.Type = src.Type;
    dst.Usage = src.Usage;
    dst.Pool = src.Pool;
    dst.Size = 0;
    dst.MultiSampleType = src.MultiSampleType;
    dst.Width = src.Width;
    dst.Height = src.Height;
}

D3DPRESENT_PARAMETERS convert_present_params(const D3D8PresentParameters& src) {
    D3DPRESENT_PARAMETERS dst{};
    dst.BackBufferWidth = src.BackBufferWidth;
    dst.BackBufferHeight = src.BackBufferHeight;
    dst.BackBufferFormat = src.BackBufferFormat;
    dst.BackBufferCount = src.BackBufferCount;
    dst.MultiSampleType = src.MultiSampleType;
    dst.MultiSampleQuality = 0;
    dst.hDeviceWindow = src.hDeviceWindow;
    dst.Windowed = src.Windowed;
    dst.EnableAutoDepthStencil = src.EnableAutoDepthStencil;
    dst.AutoDepthStencilFormat = src.AutoDepthStencilFormat;
    dst.Flags = src.Flags;
    dst.FullScreen_RefreshRateInHz = src.Windowed ? 0u : src.FullScreen_RefreshRateInHz;

    // D3D8 D3DSWAPEFFECT_COPY_VSYNC (4) was removed in D3D9; map to COPY + INTERVAL_ONE.
    if (src.SwapEffect == 4u) {
        dst.SwapEffect = D3DSWAPEFFECT_COPY;
        dst.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
    } else {
        dst.SwapEffect = static_cast<D3DSWAPEFFECT>(src.SwapEffect);
        dst.PresentationInterval = src.FullScreen_PresentationInterval;
    }

    // In windowed mode with FLIP, D3D9 requires DISCARD or COPY.
    if (dst.Windowed && dst.SwapEffect == D3DSWAPEFFECT_FLIP) {
        dst.SwapEffect = D3DSWAPEFFECT_DISCARD;
    }
    if (dst.BackBufferCount == 0) {
        dst.BackBufferCount = 1;
    }
    return dst;
}

bool map_tss_to_sampler(DWORD d3d8State, D3DSAMPLERSTATETYPE& outSamplerState) {
    switch (d3d8State) {
    case 13: outSamplerState = D3DSAMP_ADDRESSU; return true;
    case 14: outSamplerState = D3DSAMP_ADDRESSV; return true;
    case 15: outSamplerState = D3DSAMP_BORDERCOLOR; return true;
    case 16: outSamplerState = D3DSAMP_MAGFILTER; return true;
    case 17: outSamplerState = D3DSAMP_MINFILTER; return true;
    case 18: outSamplerState = D3DSAMP_MIPFILTER; return true;
    case 19: outSamplerState = D3DSAMP_MIPMAPLODBIAS; return true;
    case 20: outSamplerState = D3DSAMP_MAXMIPLEVEL; return true;
    case 21: outSamplerState = D3DSAMP_MAXANISOTROPY; return true;
    case 25: outSamplerState = D3DSAMP_ADDRESSW; return true;
    default: return false;
    }
}

void map_vreg_semantic(Word reg, BYTE& usage, BYTE& usageIndex) {
    switch (reg) {
    case 0:  usage = D3DDECLUSAGE_POSITION; usageIndex = 0; break;
    case 1:  usage = D3DDECLUSAGE_TEXCOORD; usageIndex = 0; break;
    case 2:  usage = D3DDECLUSAGE_TEXCOORD; usageIndex = 1; break;
    case 3:  usage = D3DDECLUSAGE_NORMAL;   usageIndex = 0; break;
    case 4:  usage = D3DDECLUSAGE_NORMAL;   usageIndex = 1; break;
    case 5:  usage = D3DDECLUSAGE_COLOR;    usageIndex = 0; break;
    case 6:  usage = D3DDECLUSAGE_COLOR;    usageIndex = 1; break;
    case 7:  usage = D3DDECLUSAGE_TEXCOORD; usageIndex = 2; break;
    case 8:  usage = D3DDECLUSAGE_TEXCOORD; usageIndex = 3; break;
    case 9:  usage = D3DDECLUSAGE_TEXCOORD; usageIndex = 4; break;
    case 10: usage = D3DDECLUSAGE_TEXCOORD; usageIndex = 5; break;
    case 11: usage = D3DDECLUSAGE_TEXCOORD; usageIndex = 6; break;
    case 12: usage = D3DDECLUSAGE_TEXCOORD; usageIndex = 7; break;
    case 13: usage = D3DDECLUSAGE_TANGENT;  usageIndex = 0; break;
    case 14: usage = D3DDECLUSAGE_BINORMAL; usageIndex = 0; break;
    default: usage = D3DDECLUSAGE_POSITION; usageIndex = 1; break;
    }
}

struct DeclaredReg {
    Word reg;
    BYTE usage;
    BYTE usageIndex;
};

struct ConstDef {
    Word reg;
    Word values[4];
};

bool translate_d3d8_vertex_decl(const DWORD* pDecl,
                                PodVec<D3DVERTEXELEMENT9>& outElements,
                                PodVec<DeclaredReg>& outRegs,
                                PodVec<ConstDef>& outConsts) {
    outElements.clear();
    outRegs.clear();
    outConsts.clear();
    if (!pDecl) return false;

    WORD stream = 0;
    WORD offset = 0;
    const DWORD* cur = pDecl;
    while (*cur != 0xFFFFFFFFu) {
        const DWORD token = *cur++;
        const DWORD tokenType = (token >> 29) & 0x7u;
        if (tokenType == 1u) {
            // D3DVSD_TOKEN_STREAM
            stream = static_cast<WORD>(token & 0xFu);
            offset = 0;
        } else if (tokenType == 2u) {
            // D3DVSD_TOKEN_STREAMDATA
            if (token & 0x10000000u) {
                // D3DVSD_SKIP
                const WORD skipCount = static_cast<WORD>((token >> 16) & 0xFu);
                offset = static_cast<WORD>(offset + skipCount * 4u);
            } else {
                const Word reg = token & 0x1Fu;
                const DWORD dataType = (token >> 16) & 0xFu;
                BYTE declType = D3DDECLTYPE_FLOAT3;
                WORD size = 12;
                switch (dataType) {
                case 0: declType = D3DDECLTYPE_FLOAT1;   size = 4;  break;
                case 1: declType = D3DDECLTYPE_FLOAT2;   size = 8;  break;
                case 2: declType = D3DDECLTYPE_FLOAT3;   size = 12; break;
                case 3: declType = D3DDECLTYPE_FLOAT4;   size = 16; break;
                case 4: declType = D3DDECLTYPE_D3DCOLOR; size = 4;  break;
                case 5: declType = D3DDECLTYPE_UBYTE4;   size = 4;  break;
                case 6: declType = D3DDECLTYPE_SHORT2;   size = 4;  break;
                case 7: declType = D3DDECLTYPE_SHORT4;   size = 8;  break;
                default: return false;
                }
                BYTE usage = 0, usageIndex = 0;
                map_vreg_semantic(reg, usage, usageIndex);
                D3DVERTEXELEMENT9 elem{};
                elem.Stream = stream;
                elem.Offset = offset;
                elem.Type = declType;
                elem.Method = D3DDECLMETHOD_DEFAULT;
                elem.Usage = usage;
                elem.UsageIndex = usageIndex;
                outElements.push_back(elem);
                outRegs.push_back({reg, usage, usageIndex});
                offset = static_cast<WORD>(offset + size);
            }
        } else if (tokenType == 4u) {
            // D3DVSD_TOKEN_CONSTMEM
            const Word baseReg = token & 0x7Fu;
            const Word count = (token >> 25) & 0xFu;
            for (Word i = 0; i < count; ++i) {
                ConstDef def{};
                def.reg = baseReg + i;
                def.values[0] = *cur++;
                def.values[1] = *cur++;
                def.values[2] = *cur++;
                def.values[3] = *cur++;
                outConsts.push_back(def);
            }
        } else if (tokenType == 0u) {
            // NOP
        } else {
            break;
        }
    }
    outElements.push_back(D3DDECL_END());
    return true;
}

// Upgrades D3D8 vs.1.0/vs.1.1 bytecode to D3D9 vs_1_1 bytecode with dcl_* and def instructions.
void upgrade_vs_bytecode_to_d3d9(const DWORD* pFunction,
                                 const PodVec<DeclaredReg>& regs,
                                 const PodVec<ConstDef>& consts,
                                 PodVec<DWORD>& outCode) {
    outCode.clear();
    if (!pFunction) return;

    DWORD version = pFunction[0];
    if (version == 0xFFFE0100u) {
        version = 0xFFFE0101u; // vs.1.0 -> vs_1_1
    }
    outCode.push_back(version);

    // Emit D3DSIO_DCL for every declared input register.
    for (const auto& r : regs) {
        outCode.push_back(D3DSIO_DCL);
        outCode.push_back(0x80000000u | (static_cast<DWORD>(r.usage) & 0x1Fu) |
                          ((static_cast<DWORD>(r.usageIndex) & 0xFu) << 16));
        outCode.push_back(0x800F0000u | (static_cast<DWORD>(D3DSPR_INPUT) << 28) | (r.reg & 0x7FFu));
    }

    // Emit D3DSIO_DEF for any constants embedded in the D3D8 vertex declaration.
    for (const auto& c : consts) {
        outCode.push_back(D3DSIO_DEF);
        outCode.push_back(0x800F0000u | (static_cast<DWORD>(D3DSPR_CONST) << 28) | (c.reg & 0x7FFu));
        outCode.push_back(c.values[0]);
        outCode.push_back(c.values[1]);
        outCode.push_back(c.values[2]);
        outCode.push_back(c.values[3]);
    }

    // Copy instruction stream up to D3DVS_END (0x0000FFFF), normalizing D3D8 vs.1.0 idioms
    // that D3D9 vs_1_1 validation rejects (m3x3/m4x3/m3x2 write masks, scalar rsq/rcp replicate
    // swizzles, and uninitialized temp-lane reads after m3x3).
    std::uint8_t tempInit[16]{};
    const DWORD* cur = pFunction + 1;
    while (*cur != 0x0000FFFFu) {
        const DWORD opToken = *cur++;
        const DWORD opcode = opToken & 0xFFFFu;
        if (opcode == D3DSIO_COMMENT) {
            const DWORD commentWords = (opToken >> 16) & 0x7FFFu;
            outCode.push_back(opToken);
            for (DWORD i = 0; i < commentWords; ++i) {
                outCode.push_back(*cur++);
            }
            continue;
        }
        if (opcode == D3DSIO_DEF) {
            outCode.push_back(opToken);
            for (int i = 0; i < 5 && *cur != 0x0000FFFFu; ++i) {
                outCode.push_back(*cur++);
            }
            continue;
        }

        DWORD params[8]{};
        std::size_t paramCount = 0;
        while ((*cur & 0x80000000u) != 0 && *cur != 0x0000FFFFu) {
            if (paramCount < 8) {
                params[paramCount++] = *cur;
            }
            ++cur;
        }

        DWORD outOpToken = opToken;
        if (paramCount > 0) {
            DWORD& dst = params[0];
            const DWORD dstType = (dst & D3DSP_REGTYPE_MASK) >> D3DSP_REGTYPE_SHIFT;
            const DWORD dstNum = dst & D3DSP_REGNUM_MASK;

            // D3D9 vs_1_1 rejects D3DSIO_SUB (accepted in D3D8 vs.1.0); lower `sub dst, a, b` -> `add dst, a, -b`.
            if (opcode == D3DSIO_SUB && paramCount >= 3) {
                outOpToken = (opToken & ~0xFFFFu) | D3DSIO_ADD;
                DWORD& src1 = params[2];
                const DWORD mod = src1 & D3DSP_SRCMOD_MASK;
                if (mod == D3DSPSM_NEG) {
                    src1 = (src1 & ~D3DSP_SRCMOD_MASK) | D3DSPSM_NONE;
                } else if (mod == D3DSPSM_NONE) {
                    src1 = (src1 & ~D3DSP_SRCMOD_MASK) | D3DSPSM_NEG;
                }
            }
            // D3D9 vs_1_1 requires scalar rasterizer outputs (oFog=1, oPts=2) to use write mask .xyzw (0x000F0000).
            if (dstType == D3DSPR_RASTOUT && (dstNum == 1u || dstNum == 2u)) {
                dst = (dst & ~D3DSP_WRITEMASK_ALL) | D3DSP_WRITEMASK_ALL;
            }
            // Matrix instructions in D3D9 vs_1_1 require exact output write masks.
            if (opcode == D3DSIO_M3x3 || opcode == D3DSIO_M4x3) {
                dst = (dst & ~D3DSP_WRITEMASK_ALL) | (D3DSP_WRITEMASK_0 | D3DSP_WRITEMASK_1 | D3DSP_WRITEMASK_2);
            } else if (opcode == D3DSIO_M3x2) {
                dst = (dst & ~D3DSP_WRITEMASK_ALL) | (D3DSP_WRITEMASK_0 | D3DSP_WRITEMASK_1);
            }
            // Scalar instructions (rcp, rsq, exp, log, expp, logp) require a replicate swizzle on src0.
            if ((opcode == D3DSIO_RCP || opcode == D3DSIO_RSQ || opcode == D3DSIO_EXP ||
                 opcode == D3DSIO_LOG || opcode == D3DSIO_EXPP || opcode == D3DSIO_LOGP) &&
                paramCount >= 2) {
                DWORD& src = params[1];
                const DWORD swiz = (src >> 16) & 0xFFu;
                if (swiz != 0x00u && swiz != 0x55u && swiz != 0xAAu && swiz != 0xFFu) {
                    const DWORD srcType = (src & D3DSP_REGTYPE_MASK) >> D3DSP_REGTYPE_SHIFT;
                    const DWORD srcNum = src & D3DSP_REGNUM_MASK;
                    DWORD ch = (swiz >> 6) & 3u;
                    if (srcType == D3DSPR_TEMP && srcNum < 16 && (tempInit[srcNum] & (1u << ch)) == 0) {
                        ch = swiz & 3u;
                    }
                    const DWORD rep = ch | (ch << 2) | (ch << 4) | (ch << 6);
                    src = (src & ~0x00FF0000u) | (rep << 16);
                }
            }
            // Narrow component-wise vector ops that would read uninitialized temp lanes (e.g., mad r5, r1, r5, r2 after m3x3 r1).
            const bool componentWise = (opcode == D3DSIO_MOV || opcode == D3DSIO_ADD || opcode == D3DSIO_SUB ||
                                        opcode == D3DSIO_MUL || opcode == D3DSIO_MAD || opcode == D3DSIO_MIN ||
                                        opcode == D3DSIO_MAX || opcode == D3DSIO_SLT || opcode == D3DSIO_SGE ||
                                        opcode == D3DSIO_FRC);
            if (componentWise) {
                const DWORD wm = (dst >> 16) & 0xFu;
                DWORD validMask = wm;
                for (std::size_t s = 1; s < paramCount; ++s) {
                    const DWORD srcType = (params[s] & D3DSP_REGTYPE_MASK) >> D3DSP_REGTYPE_SHIFT;
                    const DWORD srcNum = params[s] & D3DSP_REGNUM_MASK;
                    if (srcType == D3DSPR_TEMP && srcNum < 16) {
                        const DWORD swiz = (params[s] >> 16) & 0xFFu;
                        for (int c = 0; c < 4; ++c) {
                            if (validMask & (1u << c)) {
                                const DWORD sc = (swiz >> (2 * c)) & 3u;
                                if ((tempInit[srcNum] & (1u << sc)) == 0) {
                                    validMask &= ~(1u << c);
                                }
                            }
                        }
                    }
                }
                if (validMask != 0 && validMask != wm) {
                    dst = (dst & ~D3DSP_WRITEMASK_ALL) | (validMask << 16);
                }
            }
            if (dstType == D3DSPR_TEMP && dstNum < 16) {
                tempInit[dstNum] |= static_cast<std::uint8_t>((dst >> 16) & 0xFu);
            }
        }

        outCode.push_back(outOpToken);
        for (std::size_t i = 0; i < paramCount; ++i) {
            outCode.push_back(params[i]);
        }
    }
    outCode.push_back(0x0000FFFFu);
}

// Detects the base constant register (cN..cN+3) of the transposed WorldViewProjection
// matrix used to write oPos in a D3D8 vs.1.0/vs.1.1 vertex shader.
// Covers all NR2003 shaders: CarMegaVS (c12), Fx2DynLightVS (c0), ShadowVolumeVS (c0),
// Fx0EnvMap* / Fx1BumpEnv* (c14), Fx3* (c4). Returns -1 if no WVP matrix is found.
int detect_vs_wvp_base_reg(const DWORD* pFunction, DWORD maxConstReg) {
    if (!pFunction) return -1;
    int dp4Reg[4] = {-1, -1, -1, -1};
    const DWORD* cur = pFunction + 1;
    while (*cur != 0x0000FFFFu) {
        const DWORD opToken = *cur++;
        const DWORD opcode = opToken & 0xFFFFu;
        if (opcode == D3DSIO_COMMENT) {
            const DWORD commentWords = (opToken >> 16) & 0x7FFFu;
            cur += commentWords;
            continue;
        }
        if (opcode == D3DSIO_DEF) {
            for (int i = 0; i < 5 && *cur != 0x0000FFFFu; ++i) {
                ++cur;
            }
            continue;
        }
        DWORD params[8]{};
        std::size_t paramCount = 0;
        while ((*cur & 0x80000000u) != 0u && *cur != 0x0000FFFFu) {
            if (paramCount < 8) {
                params[paramCount++] = *cur;
            }
            ++cur;
        }
        if (paramCount >= 3u) {
            const DWORD dst = params[0];
            const DWORD dstType = (dst & D3DSP_REGTYPE_MASK) >> D3DSP_REGTYPE_SHIFT;
            const DWORD dstNum = dst & D3DSP_REGNUM_MASK;
            if (dstType == D3DSPR_RASTOUT && dstNum == 0u) { // oPos
                const DWORD src1 = params[2];
                const DWORD src1Type = (src1 & D3DSP_REGTYPE_MASK) >> D3DSP_REGTYPE_SHIFT;
                const DWORD src1Num = src1 & D3DSP_REGNUM_MASK;
                if (src1Type == D3DSPR_CONST) {
                    if (opcode == D3DSIO_M4x4 && src1Num + 4u <= maxConstReg) {
                        return static_cast<int>(src1Num);
                    }
                    if (opcode == D3DSIO_DP4) {
                        const DWORD wm = (dst >> 16) & 0xFu;
                        if (wm == 1u) dp4Reg[0] = static_cast<int>(src1Num);
                        else if (wm == 2u) dp4Reg[1] = static_cast<int>(src1Num);
                        else if (wm == 4u) dp4Reg[2] = static_cast<int>(src1Num);
                        else if (wm == 8u) dp4Reg[3] = static_cast<int>(src1Num);
                    }
                }
            }
        }
    }
    if (dp4Reg[0] >= 0 &&
        dp4Reg[1] == dp4Reg[0] + 1 &&
        dp4Reg[3] == dp4Reg[0] + 3 &&
        static_cast<DWORD>(dp4Reg[0] + 4) <= maxConstReg) {
        return dp4Reg[0];
    }
    return -1;
}

// ---------------------------------------------------------------------------
// SMAA T2x + Reprojection helpers (zero extra link dependencies)
// ---------------------------------------------------------------------------
constexpr D3DFORMAT kD3DFMT_INTZ = static_cast<D3DFORMAT>(MAKEFOURCC('I', 'N', 'T', 'Z'));

struct SmaaD3DShaderMacro {
    const char* Name;
    const char* Definition;
};

struct SmaaID3DBlob : public IUnknown {
    virtual void* STDMETHODCALLTYPE GetBufferPointer() = 0;
    virtual SIZE_T STDMETHODCALLTYPE GetBufferSize() = 0;
};

using PFN_D3DCompile = HRESULT(WINAPI*)(
    LPCVOID pSrcData, SIZE_T SrcDataSize, LPCSTR pSourceName,
    const SmaaD3DShaderMacro* pDefines, void* pInclude,
    LPCSTR pEntrypoint, LPCSTR pTarget,
    UINT Flags1, UINT Flags2,
    SmaaID3DBlob** ppCode, SmaaID3DBlob** ppErrorMsgs);

constexpr UINT kD3DCompileOptimizationLevel3 = (1u << 15);

struct SmaaCB {
    float gRtMetrics[4];        // c0: (1/W, 1/H, W, H)
    float gSubsampleIndices[4]; // c1: frame 0: (1,1,1,0), frame 1: (2,2,2,0)
    float gReprojParams[4];     // c2: (weightScale=30, maxBlend, clampGamma=1.25, 0)
    float gCurrToPrevClip[16];  // c3..c6: row_major inv(currViewProj) * prevViewProj
};
NR_ASSERT_LAYOUT_32((sizeof(SmaaCB) == 112), "");

struct SmaaVertex {
    float x, y, z, w;
    float u, v;
};

constexpr SmaaVertex kSmaaFullscreenTri[3] = {
    {-1.0f,  1.0f, 0.0f, 1.0f, 0.0f, 0.0f},
    { 3.0f,  1.0f, 0.0f, 1.0f, 2.0f, 0.0f},
    {-1.0f, -3.0f, 0.0f, 1.0f, 0.0f, 2.0f},
};

constexpr D3DVERTEXELEMENT9 kSmaaVertexDecl[] = {
    {0, 0,  D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 16, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

NR_ASSERT_LAYOUT_32((sizeof(D3DMATRIX) == 64), "");

void mat4_identity(float out[16]) {
    std::memset(out, 0, 16u * sizeof(float));
    out[0] = out[5] = out[10] = out[15] = 1.0f;
}

void mat4_mul(const float a[16], const float b[16], float out[16]) {
    float r[16]{};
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

bool mat4_inverse(const float m[16], float out[16]) {
    double a[4][8]{};
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            a[r][c] = static_cast<double>(m[r * 4 + c]);
            a[r][c + 4] = (r == c) ? 1.0 : 0.0;
        }
    }
    for (int col = 0; col < 4; ++col) {
        int pivot = col;
        double maxAbs = std::fabs(a[col][col]);
        for (int r = col + 1; r < 4; ++r) {
            const double v = std::fabs(a[r][col]);
            if (v > maxAbs) {
                maxAbs = v;
                pivot = r;
            }
        }
        if (maxAbs < 1e-12) {
            return false;
        }
        if (pivot != col) {
            for (int c = 0; c < 8; ++c) {
                const double tmp = a[col][c];
                a[col][c] = a[pivot][c];
                a[pivot][c] = tmp;
            }
        }
        const double invDiag = 1.0 / a[col][col];
        for (int c = 0; c < 8; ++c) {
            a[col][c] *= invDiag;
        }
        for (int r = 0; r < 4; ++r) {
            if (r == col) continue;
            const double f = a[r][col];
            if (f == 0.0) continue;
            for (int c = 0; c < 8; ++c) {
                a[r][c] -= f * a[col][c];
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

bool is_perspective_proj(const float p[16]) {
    return std::fabs(p[0]) > 0.01f && std::fabs(p[5]) > 0.01f && p[11] > 0.5f;
}

class D3D9ApiWrapper;
class D3D9DeviceWrapper;
class D3D9SwapChainWrapper;
class D3D9TextureWrapper;
class D3D9SurfaceWrapper;
class D3D9VertexBufferWrapper;
class D3D9IndexBufferWrapper;

// ---------------------------------------------------------------------------
// IDirect3DSurface8 -> IDirect3DSurface9
// ---------------------------------------------------------------------------
class D3D9SurfaceWrapper {
public:
    D3D9SurfaceWrapper(D3D9DeviceWrapper* dev, IDirect3DSurface9* surf)
        : device_(dev), surface_(surf), refs_(1) {}

    ~D3D9SurfaceWrapper() {
        if (surface_) surface_->Release();
    }

    IDirect3DSurface9* raw() const { return surface_; }

    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj);
    virtual ULONG STDMETHODCALLTYPE AddRef() { return ++refs_; }
    virtual ULONG STDMETHODCALLTYPE Release() {
        const ULONG r = --refs_;
        if (r == 0) delete this;
        return r;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDevice(void** ppDevice);
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID refguid, const void* pData, DWORD SizeOfData, DWORD Flags) {
        return surface_->SetPrivateData(refguid, pData, SizeOfData, Flags);
    }
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID refguid, void* pData, DWORD* pSizeOfData) {
        return surface_->GetPrivateData(refguid, pData, pSizeOfData);
    }
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID refguid) {
        return surface_->FreePrivateData(refguid);
    }
    virtual HRESULT STDMETHODCALLTYPE GetContainer(REFIID riid, void** ppContainer);
    virtual HRESULT STDMETHODCALLTYPE GetDesc(D3D8SurfaceDesc* pDesc) {
        if (!pDesc) return D3DERR_INVALIDCALL;
        D3DSURFACE_DESC desc9{};
        const HRESULT hr = surface_->GetDesc(&desc9);
        if (SUCCEEDED(hr)) convert_surface_desc(desc9, *pDesc);
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE LockRect(D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) {
        return surface_->LockRect(pLockedRect, pRect, Flags);
    }
    virtual HRESULT STDMETHODCALLTYPE UnlockRect() {
        return surface_->UnlockRect();
    }

private:
    D3D9DeviceWrapper* device_;
    IDirect3DSurface9* surface_;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3DTexture8 -> IDirect3DTexture9
// ---------------------------------------------------------------------------
class D3D9TextureWrapper {
public:
    D3D9TextureWrapper(D3D9DeviceWrapper* dev, IDirect3DTexture9* tex)
        : device_(dev), texture_(tex), refs_(1) {}

    ~D3D9TextureWrapper() {
        if (texture_) texture_->Release();
    }

    IDirect3DTexture9* raw() const { return texture_; }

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
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID refguid, const void* pData, DWORD SizeOfData, DWORD Flags) {
        return texture_->SetPrivateData(refguid, pData, SizeOfData, Flags);
    }
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID refguid, void* pData, DWORD* pSizeOfData) {
        return texture_->GetPrivateData(refguid, pData, pSizeOfData);
    }
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID refguid) {
        return texture_->FreePrivateData(refguid);
    }
    virtual DWORD STDMETHODCALLTYPE SetPriority(DWORD PriorityNew) {
        return texture_->SetPriority(PriorityNew);
    }
    virtual DWORD STDMETHODCALLTYPE GetPriority() {
        return texture_->GetPriority();
    }
    virtual void STDMETHODCALLTYPE PreLoad() {
        texture_->PreLoad();
    }
    virtual D3DRESOURCETYPE STDMETHODCALLTYPE GetType() {
        return texture_->GetType();
    }
    virtual DWORD STDMETHODCALLTYPE SetLOD(DWORD LODNew) {
        return texture_->SetLOD(LODNew);
    }
    virtual DWORD STDMETHODCALLTYPE GetLOD() {
        return texture_->GetLOD();
    }
    virtual DWORD STDMETHODCALLTYPE GetLevelCount() {
        return texture_->GetLevelCount();
    }
    virtual HRESULT STDMETHODCALLTYPE GetLevelDesc(UINT Level, D3D8SurfaceDesc* pDesc) {
        if (!pDesc) return D3DERR_INVALIDCALL;
        D3DSURFACE_DESC desc9{};
        const HRESULT hr = texture_->GetLevelDesc(Level, &desc9);
        if (SUCCEEDED(hr)) convert_surface_desc(desc9, *pDesc);
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE GetSurfaceLevel(UINT Level, void** ppSurfaceLevel) {
        if (!ppSurfaceLevel) return D3DERR_INVALIDCALL;
        *ppSurfaceLevel = nullptr;
        IDirect3DSurface9* surf9 = nullptr;
        const HRESULT hr = texture_->GetSurfaceLevel(Level, &surf9);
        if (SUCCEEDED(hr) && surf9) {
            *ppSurfaceLevel = new D3D9SurfaceWrapper(device_, surf9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE LockRect(UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags) {
        return texture_->LockRect(Level, pLockedRect, pRect, Flags);
    }
    virtual HRESULT STDMETHODCALLTYPE UnlockRect(UINT Level) {
        return texture_->UnlockRect(Level);
    }
    virtual HRESULT STDMETHODCALLTYPE AddDirtyRect(const RECT* pDirtyRect) {
        return texture_->AddDirtyRect(pDirtyRect);
    }

private:
    D3D9DeviceWrapper* device_;
    IDirect3DTexture9* texture_;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3DVertexBuffer8 -> IDirect3DVertexBuffer9
// ---------------------------------------------------------------------------
class D3D9VertexBufferWrapper {
public:
    D3D9VertexBufferWrapper(D3D9DeviceWrapper* dev, IDirect3DVertexBuffer9* vb)
        : device_(dev), vb_(vb), refs_(1) {}

    ~D3D9VertexBufferWrapper() {
        if (vb_) vb_->Release();
    }

    IDirect3DVertexBuffer9* raw() const { return vb_; }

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
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID refguid, const void* pData, DWORD SizeOfData, DWORD Flags) {
        return vb_->SetPrivateData(refguid, pData, SizeOfData, Flags);
    }
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID refguid, void* pData, DWORD* pSizeOfData) {
        return vb_->GetPrivateData(refguid, pData, pSizeOfData);
    }
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID refguid) {
        return vb_->FreePrivateData(refguid);
    }
    virtual DWORD STDMETHODCALLTYPE SetPriority(DWORD PriorityNew) { return vb_->SetPriority(PriorityNew); }
    virtual DWORD STDMETHODCALLTYPE GetPriority() { return vb_->GetPriority(); }
    virtual void STDMETHODCALLTYPE PreLoad() { vb_->PreLoad(); }
    virtual D3DRESOURCETYPE STDMETHODCALLTYPE GetType() { return vb_->GetType(); }
    virtual HRESULT STDMETHODCALLTYPE Lock(UINT OffsetToLock, UINT SizeToLock, BYTE** ppbData, DWORD Flags) {
        return vb_->Lock(OffsetToLock, SizeToLock, reinterpret_cast<void**>(ppbData), Flags);
    }
    virtual HRESULT STDMETHODCALLTYPE Unlock() { return vb_->Unlock(); }
    virtual HRESULT STDMETHODCALLTYPE GetDesc(D3DVERTEXBUFFER_DESC* pDesc) { return vb_->GetDesc(pDesc); }

private:
    D3D9DeviceWrapper* device_;
    IDirect3DVertexBuffer9* vb_;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3DIndexBuffer8 -> IDirect3DIndexBuffer9
// ---------------------------------------------------------------------------
class D3D9IndexBufferWrapper {
public:
    D3D9IndexBufferWrapper(D3D9DeviceWrapper* dev, IDirect3DIndexBuffer9* ib)
        : device_(dev), ib_(ib), refs_(1) {}

    ~D3D9IndexBufferWrapper() {
        if (ib_) ib_->Release();
    }

    IDirect3DIndexBuffer9* raw() const { return ib_; }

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
    virtual HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID refguid, const void* pData, DWORD SizeOfData, DWORD Flags) {
        return ib_->SetPrivateData(refguid, pData, SizeOfData, Flags);
    }
    virtual HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID refguid, void* pData, DWORD* pSizeOfData) {
        return ib_->GetPrivateData(refguid, pData, pSizeOfData);
    }
    virtual HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID refguid) {
        return ib_->FreePrivateData(refguid);
    }
    virtual DWORD STDMETHODCALLTYPE SetPriority(DWORD PriorityNew) { return ib_->SetPriority(PriorityNew); }
    virtual DWORD STDMETHODCALLTYPE GetPriority() { return ib_->GetPriority(); }
    virtual void STDMETHODCALLTYPE PreLoad() { ib_->PreLoad(); }
    virtual D3DRESOURCETYPE STDMETHODCALLTYPE GetType() { return ib_->GetType(); }
    virtual HRESULT STDMETHODCALLTYPE Lock(UINT OffsetToLock, UINT SizeToLock, BYTE** ppbData, DWORD Flags) {
        return ib_->Lock(OffsetToLock, SizeToLock, reinterpret_cast<void**>(ppbData), Flags);
    }
    virtual HRESULT STDMETHODCALLTYPE Unlock() { return ib_->Unlock(); }
    virtual HRESULT STDMETHODCALLTYPE GetDesc(D3DINDEXBUFFER_DESC* pDesc) { return ib_->GetDesc(pDesc); }

private:
    D3D9DeviceWrapper* device_;
    IDirect3DIndexBuffer9* ib_;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3DSwapChain8 -> IDirect3DSwapChain9
// ---------------------------------------------------------------------------
class D3D9SwapChainWrapper {
public:
    D3D9SwapChainWrapper(D3D9DeviceWrapper* dev, IDirect3DSwapChain9* sc)
        : device_(dev), swapChain_(sc), refs_(1) {}

    ~D3D9SwapChainWrapper() {
        if (swapChain_) swapChain_->Release();
    }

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
                                              HWND hDestWindowOverride, const RGNDATA* pDirtyRegion) {
        return swapChain_->Present(pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion, 0);
    }
    virtual HRESULT STDMETHODCALLTYPE GetBackBuffer(UINT BackBuffer, D3DBACKBUFFER_TYPE Type, void** ppBackBuffer) {
        if (!ppBackBuffer) return D3DERR_INVALIDCALL;
        *ppBackBuffer = nullptr;
        IDirect3DSurface9* surf9 = nullptr;
        const HRESULT hr = swapChain_->GetBackBuffer(BackBuffer, Type, &surf9);
        if (SUCCEEDED(hr) && surf9) {
            *ppBackBuffer = new D3D9SurfaceWrapper(device_, surf9);
        }
        return hr;
    }

private:
    D3D9DeviceWrapper* device_;
    IDirect3DSwapChain9* swapChain_;
    ULONG refs_;
};

// ---------------------------------------------------------------------------
// IDirect3DDevice8 -> IDirect3DDevice9
// ---------------------------------------------------------------------------
class D3D9DeviceWrapper {
public:
    D3D9DeviceWrapper(D3D9ApiWrapper* api, IDirect3DDevice9* dev,
                      UINT adapterOrdinal, D3DDEVTYPE deviceType,
                      const D3DPRESENT_PARAMETERS& pp);

    ~D3D9DeviceWrapper();

    IDirect3DDevice9* raw() const { return device_; }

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
    virtual HRESULT STDMETHODCALLTYPE TestCooperativeLevel() {
        return device_->TestCooperativeLevel();
    }
    virtual UINT STDMETHODCALLTYPE GetAvailableTextureMem() {
        const UINT reported = device_->GetAvailableTextureMem();
        // Guard against 32-bit byte-counter wrap-around on modern >4 GiB GPUs.
        if (reported < (4u * 1024u * 1024u) || reported >= 0xFF000000u) {
            return 0xFFF00000u;
        }
        return reported;
    }
    virtual HRESULT STDMETHODCALLTYPE ResourceManagerDiscardBytes(DWORD) {
        return device_->EvictManagedResources();
    }
    virtual HRESULT STDMETHODCALLTYPE GetDirect3D(void** ppD3D8);

    // 0x1C..0x30
    virtual HRESULT STDMETHODCALLTYPE GetDeviceCaps(D3D8Caps* pCaps) {
        if (!pCaps) return D3DERR_INVALIDCALL;
        D3DCAPS9 caps9{};
        const HRESULT hr = device_->GetDeviceCaps(&caps9);
        if (SUCCEEDED(hr)) convert_caps(caps9, *pCaps);
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDisplayMode(D3DDISPLAYMODE* pMode) {
        return device_->GetDisplayMode(0, pMode);
    }
    virtual HRESULT STDMETHODCALLTYPE GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS* pParameters) {
        return device_->GetCreationParameters(pParameters);
    }
    virtual HRESULT STDMETHODCALLTYPE SetCursorProperties(UINT XHotSpot, UINT YHotSpot, void* pCursorBitmap) {
        auto* surf = static_cast<D3D9SurfaceWrapper*>(pCursorBitmap);
        return device_->SetCursorProperties(XHotSpot, YHotSpot, surf ? surf->raw() : nullptr);
    }
    virtual void STDMETHODCALLTYPE SetCursorPosition(int X, int Y, DWORD Flags) {
        device_->SetCursorPosition(X, Y, Flags);
    }
    virtual BOOL STDMETHODCALLTYPE ShowCursor(BOOL bShow) {
        return device_->ShowCursor(bShow);
    }

    // 0x34..0x4C
    virtual HRESULT STDMETHODCALLTYPE CreateAdditionalSwapChain(D3D8PresentParameters* pPP8, void** ppSwapChain) {
        if (!pPP8 || !ppSwapChain) return D3DERR_INVALIDCALL;
        *ppSwapChain = nullptr;
        D3DPRESENT_PARAMETERS pp9 = convert_present_params(*pPP8);
        IDirect3DSwapChain9* sc9 = nullptr;
        const HRESULT hr = device_->CreateAdditionalSwapChain(&pp9, &sc9);
        if (SUCCEEDED(hr) && sc9) {
            *ppSwapChain = new D3D9SwapChainWrapper(this, sc9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE Reset(D3D8PresentParameters* pPP8) {
        if (!pPP8) return D3DERR_INVALIDCALL;
        release_smaa_default_resources();
        D3DPRESENT_PARAMETERS pp9 = convert_present_params(*pPP8);
        const HRESULT hr = device_->Reset(&pp9);
        if (SUCCEEDED(hr)) {
            pPP8->BackBufferWidth = pp9.BackBufferWidth;
            pPP8->BackBufferHeight = pp9.BackBufferHeight;
            pPP8->BackBufferFormat = pp9.BackBufferFormat;
            pPP8->BackBufferCount = pp9.BackBufferCount;
            multiSampleType_ = pp9.MultiSampleType;
            autoDepthStencil_ = pp9.EnableAutoDepthStencil != FALSE;
            modernOpts_ = get_cached_modern_gfx_options(true);
            reset_smaa_frame_state();
            init_smaa_resources();
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE Present(const RECT* pSourceRect, const RECT* pDestRect,
                                              HWND hDestWindowOverride, const RGNDATA* pDirtyRegion) {
        if (smaaReady_ && modernOpts_.enableSmaaT2x &&
            rendered3dThisFrame_ && !smaaDoneThisFrame_) {
            run_smaa_t2x();
        }
        const HRESULT hr = device_->Present(pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion);
        if (smaaRanThisFrame_ && last3dIsFullscreen_) {
            std::memcpy(prev3dViewProj_, last3dViewProj_, sizeof(prev3dViewProj_));
            prev3dViewport_ = last3dViewport_;
            smaaHasHistory_ = true;
            smaaHistoryIdx_ ^= 1u;
            smaaFrameIdx_ ^= 1u;
        } else {
            smaaHasHistory_ = false;
        }
        rendered3dThisFrame_ = false;
        last3dIsFullscreen_ = false;
        smaaDoneThisFrame_ = false;
        smaaRanThisFrame_ = false;
        if (smaaReady_ && modernOpts_.enableSmaaT2x && onMainRt_ && is_perspective_proj(matProj_)) {
            apply_projection_transform();
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE GetBackBuffer(UINT BackBuffer, D3DBACKBUFFER_TYPE Type, void** ppBackBuffer) {
        if (!ppBackBuffer) return D3DERR_INVALIDCALL;
        *ppBackBuffer = nullptr;
        IDirect3DSurface9* surf9 = nullptr;
        const HRESULT hr = device_->GetBackBuffer(0, BackBuffer, Type, &surf9);
        if (SUCCEEDED(hr) && surf9) {
            *ppBackBuffer = new D3D9SurfaceWrapper(this, surf9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE GetRasterStatus(D3DRASTER_STATUS* pRasterStatus) {
        return device_->GetRasterStatus(0, pRasterStatus);
    }
    virtual void STDMETHODCALLTYPE SetGammaRamp(DWORD Flags, const D3DGAMMARAMP* pRamp) {
        device_->SetGammaRamp(0, Flags, pRamp);
    }
    virtual void STDMETHODCALLTYPE GetGammaRamp(D3DGAMMARAMP* pRamp) {
        device_->GetGammaRamp(0, pRamp);
    }

    // 0x50..0x78 Resource creation & surface transfers
    virtual HRESULT STDMETHODCALLTYPE CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage,
                                                    D3DFORMAT Format, D3DPOOL Pool, void** ppTexture) {
        if (!ppTexture) return D3DERR_INVALIDCALL;
        *ppTexture = nullptr;
        IDirect3DTexture9* tex9 = nullptr;
        const HRESULT hr = device_->CreateTexture(Width, Height, Levels, Usage, Format, Pool, &tex9, nullptr);
        if (SUCCEEDED(hr) && tex9) {
            *ppTexture = new D3D9TextureWrapper(this, tex9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateVolumeTexture(UINT, UINT, UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, void**) {
        return E_NOTIMPL;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateCubeTexture(UINT, UINT, DWORD, D3DFORMAT, D3DPOOL, void**) {
        return E_NOTIMPL;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, void** ppVB) {
        if (!ppVB) return D3DERR_INVALIDCALL;
        *ppVB = nullptr;
        IDirect3DVertexBuffer9* vb9 = nullptr;
        const HRESULT hr = device_->CreateVertexBuffer(Length, Usage, FVF, Pool, &vb9, nullptr);
        if (SUCCEEDED(hr) && vb9) {
            *ppVB = new D3D9VertexBufferWrapper(this, vb9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, void** ppIB) {
        if (!ppIB) return D3DERR_INVALIDCALL;
        *ppIB = nullptr;
        IDirect3DIndexBuffer9* ib9 = nullptr;
        const HRESULT hr = device_->CreateIndexBuffer(Length, Usage, Format, Pool, &ib9, nullptr);
        if (SUCCEEDED(hr) && ib9) {
            *ppIB = new D3D9IndexBufferWrapper(this, ib9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format,
                                                         D3DMULTISAMPLE_TYPE MultiSample, BOOL Lockable, void** ppSurface) {
        if (!ppSurface) return D3DERR_INVALIDCALL;
        *ppSurface = nullptr;
        IDirect3DSurface9* surf9 = nullptr;
        const HRESULT hr = device_->CreateRenderTarget(Width, Height, Format, MultiSample, 0, Lockable, &surf9, nullptr);
        if (SUCCEEDED(hr) && surf9) {
            *ppSurface = new D3D9SurfaceWrapper(this, surf9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format,
                                                                D3DMULTISAMPLE_TYPE MultiSample, void** ppSurface) {
        if (!ppSurface) return D3DERR_INVALIDCALL;
        *ppSurface = nullptr;
        IDirect3DSurface9* surf9 = nullptr;
        const HRESULT hr = device_->CreateDepthStencilSurface(Width, Height, Format, MultiSample, 0, FALSE, &surf9, nullptr);
        if (SUCCEEDED(hr) && surf9) {
            *ppSurface = new D3D9SurfaceWrapper(this, surf9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateImageSurface(UINT Width, UINT Height, D3DFORMAT Format, void** ppSurface) {
        if (!ppSurface) return D3DERR_INVALIDCALL;
        *ppSurface = nullptr;
        IDirect3DSurface9* surf9 = nullptr;
        HRESULT hr = device_->CreateOffscreenPlainSurface(Width, Height, Format, D3DPOOL_SYSTEMMEM, &surf9, nullptr);
        if (FAILED(hr)) {
            hr = device_->CreateOffscreenPlainSurface(Width, Height, Format, D3DPOOL_SCRATCH, &surf9, nullptr);
        }
        if (SUCCEEDED(hr) && surf9) {
            *ppSurface = new D3D9SurfaceWrapper(this, surf9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE CopyRects(void* pSourceSurface, const RECT* pSourceRectsArray, UINT cRects,
                                                void* pDestinationSurface, const POINT* pDestPointsArray) {
        auto* srcWrap = static_cast<D3D9SurfaceWrapper*>(pSourceSurface);
        auto* dstWrap = static_cast<D3D9SurfaceWrapper*>(pDestinationSurface);
        if (!srcWrap || !dstWrap) return D3DERR_INVALIDCALL;
        IDirect3DSurface9* src = srcWrap->raw();
        IDirect3DSurface9* dst = dstWrap->raw();

        D3DSURFACE_DESC srcDesc{}, dstDesc{};
        if (FAILED(src->GetDesc(&srcDesc)) || FAILED(dst->GetDesc(&dstDesc))) {
            return D3DERR_INVALIDCALL;
        }

        const UINT count = (cRects == 0 || !pSourceRectsArray) ? 1u : cRects;
        for (UINT i = 0; i < count; ++i) {
            RECT sr = (cRects == 0 || !pSourceRectsArray)
                          ? RECT{0, 0, static_cast<LONG>(srcDesc.Width), static_cast<LONG>(srcDesc.Height)}
                          : pSourceRectsArray[i];
            POINT dp = pDestPointsArray ? pDestPointsArray[i] : POINT{0, 0};
            RECT dr{dp.x, dp.y, dp.x + (sr.right - sr.left), dp.y + (sr.bottom - sr.top)};

            if (srcDesc.Pool == D3DPOOL_SYSTEMMEM && dstDesc.Pool == D3DPOOL_DEFAULT) {
                const HRESULT hr = device_->UpdateSurface(src, &sr, dst, &dp);
                if (FAILED(hr)) return hr;
            } else if (srcDesc.Pool == D3DPOOL_DEFAULT && dstDesc.Pool == D3DPOOL_SYSTEMMEM) {
                const HRESULT hr = device_->GetRenderTargetData(src, dst);
                if (FAILED(hr)) return hr;
            } else if (srcDesc.Pool == D3DPOOL_DEFAULT && dstDesc.Pool == D3DPOOL_DEFAULT &&
                       (dstDesc.Usage & D3DUSAGE_RENDERTARGET) != 0 &&
                       SUCCEEDED(device_->StretchRect(src, &sr, dst, &dr, D3DTEXF_NONE))) {
                // Fast GPU-to-GPU copy when destination is a render target.
            } else {
                // Lockable CPU-to-CPU copy (including DEFAULT lockable/RT -> DEFAULT DYNAMIC
                // texture such as **dynlight %d** from ID3DXRenderToSurface::EndScene, and
                // SYSTEMMEM/SCRATCH/MANAGED surfaces).
                IDirect3DSurface9* srcToLock = src;
                IDirect3DSurface9* tempSys = nullptr;
                D3DLOCKED_RECT sl{}, dl{};
                HRESULT hr = srcToLock->LockRect(&sl, &sr, D3DLOCK_READONLY);
                if (FAILED(hr) && srcDesc.Pool == D3DPOOL_DEFAULT &&
                    (srcDesc.Usage & D3DUSAGE_RENDERTARGET) != 0) {
                    hr = device_->CreateOffscreenPlainSurface(srcDesc.Width, srcDesc.Height, srcDesc.Format,
                                                              D3DPOOL_SYSTEMMEM, &tempSys, nullptr);
                    if (FAILED(hr)) return hr;
                    hr = device_->GetRenderTargetData(src, tempSys);
                    if (FAILED(hr)) {
                        tempSys->Release();
                        return hr;
                    }
                    srcToLock = tempSys;
                    hr = srcToLock->LockRect(&sl, &sr, D3DLOCK_READONLY);
                }
                if (FAILED(hr)) {
                    if (tempSys) tempSys->Release();
                    return hr;
                }
                hr = dst->LockRect(&dl, &dr, 0);
                if (FAILED(hr)) {
                    srcToLock->UnlockRect();
                    if (tempSys) {
                        hr = device_->UpdateSurface(tempSys, &sr, dst, &dp);
                        tempSys->Release();
                        if (SUCCEEDED(hr)) continue;
                    }
                    return hr;
                }
                const LONG w = sr.right - sr.left;
                const LONG h = sr.bottom - sr.top;
                const bool dxt1 = (srcDesc.Format == D3DFMT_DXT1);
                const bool dxtN = (srcDesc.Format == D3DFMT_DXT2 || srcDesc.Format == D3DFMT_DXT3 ||
                                   srcDesc.Format == D3DFMT_DXT4 || srcDesc.Format == D3DFMT_DXT5);
                if (dxt1 || dxtN) {
                    const LONG rows = (std::max)(1L, (h + 3) / 4);
                    const std::size_t rowBytes = static_cast<std::size_t>((std::max)(1L, (w + 3) / 4)) * (dxt1 ? 8u : 16u);
                    for (LONG r = 0; r < rows; ++r) {
                        std::memcpy(static_cast<std::uint8_t*>(dl.pBits) + r * dl.Pitch,
                                    static_cast<const std::uint8_t*>(sl.pBits) + r * sl.Pitch, rowBytes);
                    }
                } else {
                    std::size_t bpp = 4;
                    switch (srcDesc.Format) {
                    case D3DFMT_R8G8B8: bpp = 3; break;
                    case D3DFMT_R5G6B5: case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5:
                    case D3DFMT_A4R4G4B4: case D3DFMT_X4R4G4B4: case D3DFMT_A8L8:
                    case D3DFMT_V8U8: case D3DFMT_L6V5U5: bpp = 2; break;
                    case D3DFMT_A8: case D3DFMT_L8: case D3DFMT_P8: case D3DFMT_R3G3B2: bpp = 1; break;
                    default: bpp = 4; break;
                    }
                    const std::size_t rowBytes = static_cast<std::size_t>(w) * bpp;
                    for (LONG y = 0; y < h; ++y) {
                        std::memcpy(static_cast<std::uint8_t*>(dl.pBits) + y * dl.Pitch,
                                    static_cast<const std::uint8_t*>(sl.pBits) + y * sl.Pitch, rowBytes);
                    }
                }
                dst->UnlockRect();
                srcToLock->UnlockRect();
                if (tempSys) tempSys->Release();
            }
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE UpdateTexture(void* pSourceTexture, void* pDestinationTexture) {
        auto* src = static_cast<D3D9TextureWrapper*>(pSourceTexture);
        auto* dst = static_cast<D3D9TextureWrapper*>(pDestinationTexture);
        return device_->UpdateTexture(src ? src->raw() : nullptr, dst ? dst->raw() : nullptr);
    }
    virtual HRESULT STDMETHODCALLTYPE GetFrontBuffer(void* pDestSurface) {
        auto* dst = static_cast<D3D9SurfaceWrapper*>(pDestSurface);
        return device_->GetFrontBufferData(0, dst ? dst->raw() : nullptr);
    }

    // 0x7C..0xA4 Render targets, scene, clear, transforms, viewport
    virtual HRESULT STDMETHODCALLTYPE SetRenderTarget(void* pRenderTarget, void* pNewZStencil) {
        HRESULT hr = D3D_OK;
        bool mainRtChanged = false;
        if (pRenderTarget) {
            auto* rt = static_cast<D3D9SurfaceWrapper*>(pRenderTarget);
            hr = device_->SetRenderTarget(0, rt->raw());
            if (FAILED(hr)) return hr;
            const bool nowMain = (mainBackBuffer_ != nullptr && rt->raw() == mainBackBuffer_);
            if (nowMain != onMainRt_) {
                onMainRt_ = nowMain;
                mainRtChanged = true;
            }
        }
        auto* ds = static_cast<D3D9SurfaceWrapper*>(pNewZStencil);
        hr = device_->SetDepthStencilSurface(ds ? ds->raw() : nullptr);
        if (SUCCEEDED(hr) && ds && ds->raw()) {
            D3DSURFACE_DESC dsDesc{};
            if (SUCCEEDED(ds->raw()->GetDesc(&dsDesc))) {
                depthIs16Bit_ = (dsDesc.Format == D3DFMT_D16 ||
                                 dsDesc.Format == D3DFMT_D16_LOCKABLE ||
                                 dsDesc.Format == D3DFMT_D15S1);
            }
        }
        if (mainRtChanged) {
            if (!onMainRt_) {
                unjitter_vs_constants();
            }
            if (smaaReady_ && modernOpts_.enableSmaaT2x && is_perspective_proj(matProj_)) {
                apply_projection_transform();
            }
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE GetRenderTarget(void** ppRenderTarget) {
        if (!ppRenderTarget) return D3DERR_INVALIDCALL;
        *ppRenderTarget = nullptr;
        IDirect3DSurface9* rt9 = nullptr;
        const HRESULT hr = device_->GetRenderTarget(0, &rt9);
        if (SUCCEEDED(hr) && rt9) {
            *ppRenderTarget = new D3D9SurfaceWrapper(this, rt9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE GetDepthStencilSurface(void** ppZStencilSurface) {
        if (!ppZStencilSurface) return D3DERR_INVALIDCALL;
        *ppZStencilSurface = nullptr;
        IDirect3DSurface9* ds9 = nullptr;
        const HRESULT hr = device_->GetDepthStencilSurface(&ds9);
        if (SUCCEEDED(hr) && ds9) {
            *ppZStencilSurface = new D3D9SurfaceWrapper(this, ds9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE BeginScene() {
        const HRESULT hr = device_->BeginScene();
        if (SUCCEEDED(hr)) inScene_ = true;
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE EndScene() {
        const HRESULT hr = device_->EndScene();
        if (SUCCEEDED(hr)) inScene_ = false;
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE Clear(DWORD Count, const D3DRECT* pRects, DWORD Flags,
                                            D3DCOLOR Color, float Z, DWORD Stencil) {
        return device_->Clear(Count, pRects, Flags, Color, Z, Stencil);
    }
    virtual HRESULT STDMETHODCALLTYPE SetTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) {
        if (pMatrix) {
            if (State == D3DTS_VIEW) {
                std::memcpy(matView_, pMatrix, sizeof(matView_));
            } else if (State == D3DTS_PROJECTION) {
                std::memcpy(matProj_, pMatrix, sizeof(matProj_));
                if (smaaReady_ && modernOpts_.enableSmaaT2x && onMainRt_ && is_perspective_proj(matProj_)) {
                    return apply_projection_transform();
                }
            }
        }
        return device_->SetTransform(State, pMatrix);
    }
    virtual HRESULT STDMETHODCALLTYPE GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix) {
        if (State == D3DTS_PROJECTION && pMatrix && smaaReady_ && modernOpts_.enableSmaaT2x) {
            std::memcpy(pMatrix, matProj_, sizeof(matProj_));
            return D3D_OK;
        }
        return device_->GetTransform(State, pMatrix);
    }
    virtual HRESULT STDMETHODCALLTYPE MultiplyTransform(D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix) {
        if (pMatrix) {
            if (State == D3DTS_VIEW) {
                float rhs[16]{};
                std::memcpy(rhs, pMatrix, sizeof(rhs));
                mat4_mul(rhs, matView_, matView_);
            } else if (State == D3DTS_PROJECTION) {
                float rhs[16]{};
                std::memcpy(rhs, pMatrix, sizeof(rhs));
                mat4_mul(rhs, matProj_, matProj_);
                if (smaaReady_ && modernOpts_.enableSmaaT2x && onMainRt_ && is_perspective_proj(matProj_)) {
                    return apply_projection_transform();
                }
            }
        }
        return device_->MultiplyTransform(State, pMatrix);
    }
    virtual HRESULT STDMETHODCALLTYPE SetViewport(const D3DVIEWPORT9* pViewport) {
        const HRESULT hr = device_->SetViewport(pViewport);
        if (SUCCEEDED(hr) && pViewport && !recordingStateBlock_) {
            viewport_ = *pViewport;
            if (smaaReady_ && modernOpts_.enableSmaaT2x && onMainRt_ && is_perspective_proj(matProj_)) {
                apply_projection_transform();
            }
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE GetViewport(D3DVIEWPORT9* pViewport) {
        return device_->GetViewport(pViewport);
    }

    // 0xA8..0xCC Material, lights, clip planes, render states
    virtual HRESULT STDMETHODCALLTYPE SetMaterial(const D3DMATERIAL9* pMaterial) {
        return device_->SetMaterial(pMaterial);
    }
    virtual HRESULT STDMETHODCALLTYPE GetMaterial(D3DMATERIAL9* pMaterial) {
        return device_->GetMaterial(pMaterial);
    }
    virtual HRESULT STDMETHODCALLTYPE SetLight(DWORD Index, const D3DLIGHT9* pLight) {
        return device_->SetLight(Index, pLight);
    }
    virtual HRESULT STDMETHODCALLTYPE GetLight(DWORD Index, D3DLIGHT9* pLight) {
        return device_->GetLight(Index, pLight);
    }
    virtual HRESULT STDMETHODCALLTYPE LightEnable(DWORD Index, BOOL Enable) {
        return device_->LightEnable(Index, Enable);
    }
    virtual HRESULT STDMETHODCALLTYPE GetLightEnable(DWORD Index, BOOL* pEnable) {
        return device_->GetLightEnable(Index, pEnable);
    }
    virtual HRESULT STDMETHODCALLTYPE SetClipPlane(DWORD Index, const float* pPlane) {
        return device_->SetClipPlane(Index, pPlane);
    }
    virtual HRESULT STDMETHODCALLTYPE GetClipPlane(DWORD Index, float* pPlane) {
        return device_->GetClipPlane(Index, pPlane);
    }
    virtual HRESULT STDMETHODCALLTYPE SetRenderState(DWORD State, DWORD Value) {
        switch (State) {
        case 10:  // D3DRS_LINEPATTERN (removed in D3D9)
        case 30:  // D3DRS_ZVISIBLE (removed in D3D9)
        case 40:  // D3DRS_EDGEANTIALIAS (removed in D3D9)
        case 164: // D3DRS_PATCHSEGMENTS (removed in D3D9)
            return D3D_OK;
        case 47: { // D3DRS_ZBIAS -> D3DRS_DEPTHBIAS
            lastZBias_ = Value;
            // Scale D3D8 integer ZBIAS (0..16) to D3D9 normalized DEPTHBIAS according to
            // the active depth-buffer precision. On a 24-bit Z-buffer (D24S8/D24X8, 1 LSB
            // = 1/16777215 ~= 5.96e-8), a 16-bit-scale step (-1e-5) pulls biased passes
            // (car window envmap/shiny ZBIAS=1, dynlight/bump ZBIAS=8) meters forward at
            // 100-300m, causing distant cars to bleed through and appear transparent.
            const float step = depthIs16Bit_ ? (1.0f / 65535.0f) : 2.0e-7f;
            const float bias = (Value == 0u) ? 0.0f : -static_cast<float>(Value) * step;
            DWORD bits = 0;
            std::memcpy(&bits, &bias, sizeof(bits));
            return device_->SetRenderState(D3DRS_DEPTHBIAS, bits);
        }
        case 153: // D3DRS_SOFTWAREVERTEXPROCESSING
            return device_->SetSoftwareVertexProcessing(Value != 0);
        default:
            if (!recordingStateBlock_) {
                if (State == D3DRS_ZENABLE) rsZEnable_ = Value;
                else if (State == D3DRS_STENCILENABLE) rsStencilEnable_ = Value;
            }
            return device_->SetRenderState(static_cast<D3DRENDERSTATETYPE>(State), Value);
        }
    }
    virtual HRESULT STDMETHODCALLTYPE GetRenderState(DWORD State, DWORD* pValue) {
        if (!pValue) return D3DERR_INVALIDCALL;
        switch (State) {
        case 10: case 30: case 40: case 164:
            *pValue = 0;
            return D3D_OK;
        case 47:
            *pValue = lastZBias_;
            return D3D_OK;
        case 153:
            *pValue = device_->GetSoftwareVertexProcessing() ? 1u : 0u;
            return D3D_OK;
        default:
            return device_->GetRenderState(static_cast<D3DRENDERSTATETYPE>(State), pValue);
        }
    }

    // 0xD0..0xE4 State blocks (D3D8 DWORD tokens <-> IDirect3DStateBlock9*)
    virtual HRESULT STDMETHODCALLTYPE BeginStateBlock() {
        const HRESULT hr = device_->BeginStateBlock();
        if (SUCCEEDED(hr)) {
            recordingStateBlock_ = true;
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE EndStateBlock(DWORD* pToken) {
        if (!pToken) return D3DERR_INVALIDCALL;
        *pToken = 0;
        recordingStateBlock_ = false;
        IDirect3DStateBlock9* sb = nullptr;
        const HRESULT hr = device_->EndStateBlock(&sb);
        if (SUCCEEDED(hr) && sb) {
            *pToken = alloc_state_block(sb);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE ApplyStateBlock(DWORD Token) {
        IDirect3DStateBlock9* sb = get_state_block(Token);
        if (!sb) return D3DERR_INVALIDCALL;
        unjitter_vs_constants();
        const HRESULT hr = sb->Apply();
        if (SUCCEEDED(hr)) {
            sync_state_after_state_block();
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE CaptureStateBlock(DWORD Token) {
        IDirect3DStateBlock9* sb = get_state_block(Token);
        if (!sb) return D3DERR_INVALIDCALL;
        // Restore raw unjittered VS constants before capturing so ID3DXEffect
        // technique state blocks never bake a frame's T2x jitter into saved state.
        unjitter_vs_constants();
        return sb->Capture();
    }
    virtual HRESULT STDMETHODCALLTYPE DeleteStateBlock(DWORD Token) {
        if (Token == 0 || Token > stateBlocks_.size()) return D3D_OK;
        if (auto* sb = stateBlocks_[Token - 1]) {
            sb->Release();
            stateBlocks_[Token - 1] = nullptr;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE CreateStateBlock(D3DSTATEBLOCKTYPE Type, DWORD* pToken) {
        if (!pToken) return D3DERR_INVALIDCALL;
        *pToken = 0;
        IDirect3DStateBlock9* sb = nullptr;
        const HRESULT hr = device_->CreateStateBlock(Type, &sb);
        if (SUCCEEDED(hr) && sb) {
            *pToken = alloc_state_block(sb);
        }
        return hr;
    }

    // 0xE8..0x114 Clip status, textures, texture stage/sampler states, validate, palettes
    virtual HRESULT STDMETHODCALLTYPE SetClipStatus(const D3DCLIPSTATUS9* pClipStatus) {
        return device_->SetClipStatus(pClipStatus);
    }
    virtual HRESULT STDMETHODCALLTYPE GetClipStatus(D3DCLIPSTATUS9* pClipStatus) {
        return device_->GetClipStatus(pClipStatus);
    }
    virtual HRESULT STDMETHODCALLTYPE GetTexture(DWORD Stage, void** ppTexture) {
        if (!ppTexture) return D3DERR_INVALIDCALL;
        *ppTexture = nullptr;
        IDirect3DBaseTexture9* base = nullptr;
        const HRESULT hr = device_->GetTexture(Stage, &base);
        if (SUCCEEDED(hr) && base) {
            IDirect3DTexture9* tex9 = nullptr;
            if (SUCCEEDED(base->QueryInterface(__uuidof(IDirect3DTexture9), reinterpret_cast<void**>(&tex9)))) {
                *ppTexture = new D3D9TextureWrapper(this, tex9);
            }
            base->Release();
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE SetTexture(DWORD Stage, void* pTexture) {
        auto* tex = static_cast<D3D9TextureWrapper*>(pTexture);
        return device_->SetTexture(Stage, tex ? tex->raw() : nullptr);
    }
    virtual HRESULT STDMETHODCALLTYPE GetTextureStageState(DWORD Stage, DWORD Type, DWORD* pValue) {
        D3DSAMPLERSTATETYPE samp{};
        if (map_tss_to_sampler(Type, samp)) {
            return device_->GetSamplerState(Stage, samp, pValue);
        }
        return device_->GetTextureStageState(Stage, static_cast<D3DTEXTURESTAGESTATETYPE>(Type), pValue);
    }
    virtual HRESULT STDMETHODCALLTYPE SetTextureStageState(DWORD Stage, DWORD Type, DWORD Value) {
        D3DSAMPLERSTATETYPE samp{};
        if (map_tss_to_sampler(Type, samp)) {
            if (samp == D3DSAMP_MAGFILTER && Value == D3DTEXF_ANISOTROPIC &&
                !(caps_.TextureFilterCaps & D3DPTFILTERCAPS_MAGFANISOTROPIC)) {
                Value = D3DTEXF_LINEAR;
            } else if (samp == D3DSAMP_MINFILTER && Value == D3DTEXF_ANISOTROPIC &&
                       !(caps_.TextureFilterCaps & D3DPTFILTERCAPS_MINFANISOTROPIC)) {
                Value = D3DTEXF_LINEAR;
            } else if (samp == D3DSAMP_MAXANISOTROPY) {
                const DWORD maxAniso = caps_.MaxAnisotropy > 0 ? caps_.MaxAnisotropy : 1u;
                if (Value < 1u) Value = 1u;
                if (Value > maxAniso) Value = maxAniso;
            }
            return device_->SetSamplerState(Stage, samp, Value);
        }
        return device_->SetTextureStageState(Stage, static_cast<D3DTEXTURESTAGESTATETYPE>(Type), Value);
    }
    virtual HRESULT STDMETHODCALLTYPE ValidateDevice(DWORD* pNumPasses) {
        return device_->ValidateDevice(pNumPasses);
    }
    virtual HRESULT STDMETHODCALLTYPE GetInfo(DWORD, void*, DWORD) {
        return S_FALSE;
    }
    virtual HRESULT STDMETHODCALLTYPE SetPaletteEntries(UINT PaletteNumber, const PALETTEENTRY* pEntries) {
        return device_->SetPaletteEntries(PaletteNumber, pEntries);
    }
    virtual HRESULT STDMETHODCALLTYPE GetPaletteEntries(UINT PaletteNumber, PALETTEENTRY* pEntries) {
        return device_->GetPaletteEntries(PaletteNumber, pEntries);
    }
    virtual HRESULT STDMETHODCALLTYPE SetCurrentTexturePalette(UINT PaletteNumber) {
        return device_->SetCurrentTexturePalette(PaletteNumber);
    }
    virtual HRESULT STDMETHODCALLTYPE GetCurrentTexturePalette(UINT* pPaletteNumber) {
        return device_->GetCurrentTexturePalette(pPaletteNumber);
    }

    // 0x118..0x128 Draw calls
    virtual HRESULT STDMETHODCALLTYPE DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount) {
        if (PrimitiveCount == 0u) return D3D_OK;
        before_draw_call();
        return device_->DrawPrimitive(PrimitiveType, StartVertex, PrimitiveCount);
    }
    virtual HRESULT STDMETHODCALLTYPE DrawIndexedPrimitive(D3DPRIMITIVETYPE Type, UINT minIndex, UINT NumVertices,
                                                           UINT startIndex, UINT primCount) {
        if (primCount == 0u || NumVertices == 0u) return D3D_OK;
        before_draw_call();
        return device_->DrawIndexedPrimitive(Type, baseVertexIndex_, minIndex, NumVertices, startIndex, primCount);
    }
    virtual HRESULT STDMETHODCALLTYPE DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount,
                                                      const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) {
        if (PrimitiveCount == 0u || !pVertexStreamZeroData || VertexStreamZeroStride == 0u) return D3D_OK;
        before_draw_call();
        return device_->DrawPrimitiveUP(PrimitiveType, PrimitiveCount, pVertexStreamZeroData, VertexStreamZeroStride);
    }
    virtual HRESULT STDMETHODCALLTYPE DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex,
                                                             UINT NumVertexIndices, UINT PrimitiveCount,
                                                             const void* pIndexData, D3DFORMAT IndexDataFormat,
                                                             const void* pVertexStreamZeroData, UINT VertexStreamZeroStride) {
        if (PrimitiveCount == 0u || NumVertexIndices == 0u || !pIndexData || !pVertexStreamZeroData ||
            VertexStreamZeroStride == 0u) return D3D_OK;
        before_draw_call();
        return device_->DrawIndexedPrimitiveUP(PrimitiveType, MinVertexIndex, NumVertexIndices, PrimitiveCount,
                                               pIndexData, IndexDataFormat, pVertexStreamZeroData, VertexStreamZeroStride);
    }
    virtual HRESULT STDMETHODCALLTYPE ProcessVertices(UINT SrcStartIndex, UINT DestIndex, UINT VertexCount,
                                                      void* pDestBuffer, DWORD Flags) {
        auto* vb = static_cast<D3D9VertexBufferWrapper*>(pDestBuffer);
        return device_->ProcessVertices(SrcStartIndex, DestIndex, VertexCount, vb ? vb->raw() : nullptr, nullptr, Flags);
    }

    // 0x12C..0x148 Vertex shaders & FVFs
    virtual HRESULT STDMETHODCALLTYPE CreateVertexShader(const DWORD* pDeclaration, const DWORD* pFunction,
                                                         DWORD* pHandle, DWORD) {
        if (!pDeclaration || !pHandle) return D3DERR_INVALIDCALL;
        *pHandle = 0;

        PodVec<D3DVERTEXELEMENT9> elements;
        PodVec<DeclaredReg> regs;
        PodVec<ConstDef> consts;
        if (!translate_d3d8_vertex_decl(pDeclaration, elements, regs, consts)) {
            return D3DERR_INVALIDCALL;
        }

        IDirect3DVertexDeclaration9* decl9 = nullptr;
        HRESULT hr = device_->CreateVertexDeclaration(elements.data(), &decl9);
        if (FAILED(hr)) return hr;

        IDirect3DVertexShader9* vs9 = nullptr;
        if (pFunction) {
            PodVec<DWORD> upgraded;
            upgrade_vs_bytecode_to_d3d9(pFunction, regs, consts, upgraded);
            hr = device_->CreateVertexShader(upgraded.data(), &vs9);
            if (FAILED(hr)) {
                decl9->Release();
                return hr;
            }
        }

        const int wvpBaseReg = pFunction ? detect_vs_wvp_base_reg(pFunction, kMaxTrackedVsConsts) : -1;
        const DWORD slot = alloc_vertex_shader({decl9, vs9, wvpBaseReg});
        *pHandle = (slot << 1) | 1u; // Bit 0 set => custom shader handle (never collides with FVF).
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetVertexShader(DWORD Handle) {
        if (!recordingStateBlock_) {
            currentVertexShader_ = Handle;
        }
        if ((Handle & 1u) == 0u) {
            device_->SetVertexShader(nullptr);
            return device_->SetFVF(Handle);
        }
        const DWORD slot = Handle >> 1;
        if (slot == 0 || slot > vertexShaders_.size()) return D3DERR_INVALIDCALL;
        const auto& entry = vertexShaders_[slot - 1];
        if (!entry.decl) return D3DERR_INVALIDCALL;
        HRESULT hr = device_->SetVertexDeclaration(entry.decl);
        if (FAILED(hr)) return hr;
        return device_->SetVertexShader(entry.vs);
    }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShader(DWORD* pHandle) {
        if (!pHandle) return D3DERR_INVALIDCALL;
        *pHandle = currentVertexShader_;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE DeleteVertexShader(DWORD Handle) {
        if ((Handle & 1u) == 0u) return D3D_OK;
        const DWORD slot = Handle >> 1;
        if (slot == 0 || slot > vertexShaders_.size()) return D3D_OK;
        auto& entry = vertexShaders_[slot - 1];
        if (entry.vs) {
            entry.vs->Release();
            entry.vs = nullptr;
        }
        if (entry.decl) {
            entry.decl->Release();
            entry.decl = nullptr;
        }
        entry.wvpBaseReg = -1;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetVertexShaderConstant(DWORD Register, const void* pConstantData, DWORD ConstantCount) {
        const auto* src = static_cast<const float*>(pConstantData);
        if (!recordingStateBlock_ && src && ConstantCount > 0u) {
            if (Register < kMaxTrackedVsConsts) {
                const DWORD copyCount = (std::min)(ConstantCount, kMaxTrackedVsConsts - Register);
                std::memcpy(&vsConstRaw_[Register][0], src, static_cast<std::size_t>(copyCount) * 4u * sizeof(float));
                for (DWORD i = 0u; i < copyCount; ++i) {
                    vsConstValid_[Register + i] = true;
                }
            }
            if (jitteredWvpBase_ >= 0) {
                const DWORD jBase = static_cast<DWORD>(jitteredWvpBase_);
                if (Register < jBase + 4u && Register + ConstantCount > jBase) {
                    jitteredWvpBase_ = -1;
                }
            }
        }
        return device_->SetVertexShaderConstantF(Register, src, ConstantCount);
    }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderConstant(DWORD Register, void* pConstantData, DWORD ConstantCount) {
        if (jitteredWvpBase_ >= 0 && pConstantData && ConstantCount > 0u) {
            const DWORD jBase = static_cast<DWORD>(jitteredWvpBase_);
            if (Register < jBase + 2u && Register + ConstantCount > jBase) {
                unjitter_vs_constants();
            }
        }
        return device_->GetVertexShaderConstantF(Register, static_cast<float*>(pConstantData), ConstantCount);
    }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderDeclaration(DWORD, void*, DWORD*) {
        return E_NOTIMPL;
    }
    virtual HRESULT STDMETHODCALLTYPE GetVertexShaderFunction(DWORD, void*, DWORD*) {
        return E_NOTIMPL;
    }

    // 0x14C..0x158 Stream sources & indices
    virtual HRESULT STDMETHODCALLTYPE SetStreamSource(UINT StreamNumber, void* pStreamData, UINT Stride) {
        auto* vb = static_cast<D3D9VertexBufferWrapper*>(pStreamData);
        return device_->SetStreamSource(StreamNumber, vb ? vb->raw() : nullptr, 0, Stride);
    }
    virtual HRESULT STDMETHODCALLTYPE GetStreamSource(UINT StreamNumber, void** ppStreamData, UINT* pStride) {
        if (!ppStreamData) return D3DERR_INVALIDCALL;
        *ppStreamData = nullptr;
        IDirect3DVertexBuffer9* vb9 = nullptr;
        UINT offset = 0;
        const HRESULT hr = device_->GetStreamSource(StreamNumber, &vb9, &offset, pStride);
        if (SUCCEEDED(hr) && vb9) {
            *ppStreamData = new D3D9VertexBufferWrapper(this, vb9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE SetIndices(void* pIndexData, UINT BaseVertexIndex) {
        baseVertexIndex_ = static_cast<INT>(BaseVertexIndex);
        auto* ib = static_cast<D3D9IndexBufferWrapper*>(pIndexData);
        return device_->SetIndices(ib ? ib->raw() : nullptr);
    }
    virtual HRESULT STDMETHODCALLTYPE GetIndices(void** ppIndexData, UINT* pBaseVertexIndex) {
        if (pBaseVertexIndex) *pBaseVertexIndex = static_cast<UINT>(baseVertexIndex_);
        if (!ppIndexData) return D3DERR_INVALIDCALL;
        *ppIndexData = nullptr;
        IDirect3DIndexBuffer9* ib9 = nullptr;
        const HRESULT hr = device_->GetIndices(&ib9);
        if (SUCCEEDED(hr) && ib9) {
            *ppIndexData = new D3D9IndexBufferWrapper(this, ib9);
        }
        return hr;
    }

    // 0x15C..0x174 Pixel shaders
    virtual HRESULT STDMETHODCALLTYPE CreatePixelShader(const DWORD* pFunction, DWORD* pHandle) {
        if (!pFunction || !pHandle) return D3DERR_INVALIDCALL;
        *pHandle = 0;
        IDirect3DPixelShader9* ps9 = nullptr;
        const HRESULT hr = device_->CreatePixelShader(pFunction, &ps9);
        if (SUCCEEDED(hr) && ps9) {
            *pHandle = alloc_pixel_shader(ps9);
        }
        return hr;
    }
    virtual HRESULT STDMETHODCALLTYPE SetPixelShader(DWORD Handle) {
        currentPixelShader_ = Handle;
        if (Handle == 0) {
            return device_->SetPixelShader(nullptr);
        }
        if (Handle > pixelShaders_.size() || !pixelShaders_[Handle - 1]) {
            return D3DERR_INVALIDCALL;
        }
        return device_->SetPixelShader(pixelShaders_[Handle - 1]);
    }
    virtual HRESULT STDMETHODCALLTYPE GetPixelShader(DWORD* pHandle) {
        if (!pHandle) return D3DERR_INVALIDCALL;
        *pHandle = currentPixelShader_;
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE DeletePixelShader(DWORD Handle) {
        if (Handle == 0 || Handle > pixelShaders_.size()) return D3D_OK;
        if (auto* ps = pixelShaders_[Handle - 1]) {
            ps->Release();
            pixelShaders_[Handle - 1] = nullptr;
        }
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE SetPixelShaderConstant(DWORD Register, const void* pConstantData, DWORD ConstantCount) {
        return device_->SetPixelShaderConstantF(Register, static_cast<const float*>(pConstantData), ConstantCount);
    }
    virtual HRESULT STDMETHODCALLTYPE GetPixelShaderConstant(DWORD Register, void* pConstantData, DWORD ConstantCount) {
        return device_->GetPixelShaderConstantF(Register, static_cast<float*>(pConstantData), ConstantCount);
    }
    virtual HRESULT STDMETHODCALLTYPE GetPixelShaderFunction(DWORD, void*, DWORD*) {
        return E_NOTIMPL;
    }

    // 0x178..0x180 Patches
    virtual HRESULT STDMETHODCALLTYPE DrawRectPatch(UINT Handle, const float* pNumSegs, const D3DRECTPATCH_INFO* pInfo) {
        return device_->DrawRectPatch(Handle, pNumSegs, pInfo);
    }
    virtual HRESULT STDMETHODCALLTYPE DrawTriPatch(UINT Handle, const float* pNumSegs, const D3DTRIPATCH_INFO* pInfo) {
        return device_->DrawTriPatch(Handle, pNumSegs, pInfo);
    }
    virtual HRESULT STDMETHODCALLTYPE DeletePatch(UINT Handle) {
        return device_->DeletePatch(Handle);
    }

private:
    static constexpr DWORD kMaxTrackedVsConsts = 96u;

    struct VertexShaderEntry {
        IDirect3DVertexDeclaration9* decl{};
        IDirect3DVertexShader9* vs{};
        int wvpBaseReg = -1;
    };

    DWORD alloc_state_block(IDirect3DStateBlock9* sb) {
        for (std::size_t i = 0; i < stateBlocks_.size(); ++i) {
            if (!stateBlocks_[i]) {
                stateBlocks_[i] = sb;
                return static_cast<DWORD>(i + 1);
            }
        }
        stateBlocks_.push_back(sb);
        return static_cast<DWORD>(stateBlocks_.size());
    }

    IDirect3DStateBlock9* get_state_block(DWORD token) const {
        if (token == 0 || token > stateBlocks_.size()) return nullptr;
        return stateBlocks_[token - 1];
    }

    DWORD alloc_vertex_shader(VertexShaderEntry entry) {
        for (std::size_t i = 0; i < vertexShaders_.size(); ++i) {
            if (!vertexShaders_[i].decl && !vertexShaders_[i].vs) {
                vertexShaders_[i] = entry;
                return static_cast<DWORD>(i + 1);
            }
        }
        vertexShaders_.push_back(entry);
        return static_cast<DWORD>(vertexShaders_.size());
    }

    DWORD alloc_pixel_shader(IDirect3DPixelShader9* ps) {
        for (std::size_t i = 0; i < pixelShaders_.size(); ++i) {
            if (!pixelShaders_[i]) {
                pixelShaders_[i] = ps;
                return static_cast<DWORD>(i + 1);
            }
        }
        pixelShaders_.push_back(ps);
        return static_cast<DWORD>(pixelShaders_.size());
    }

    void reset_smaa_frame_state() {
        mat4_identity(matView_);
        mat4_identity(matProj_);
        mat4_identity(last3dViewProj_);
        mat4_identity(prev3dViewProj_);
        viewport_ = {0u, 0u, backBufferWidth_, backBufferHeight_, 0.0f, 1.0f};
        last3dViewport_ = viewport_;
        prev3dViewport_ = viewport_;
        onMainRt_ = true;
        inScene_ = false;
        rsZEnable_ = autoDepthStencil_ ? 1u : 0u;
        rsStencilEnable_ = 0u;
        rendered3dThisFrame_ = false;
        last3dIsFullscreen_ = false;
        smaaDoneThisFrame_ = false;
        smaaRanThisFrame_ = false;
        smaaHasHistory_ = false;
        smaaFrameIdx_ = 0u;
        smaaHistoryIdx_ = 0u;
        recordingStateBlock_ = false;
        jitteredWvpBase_ = -1;
        jitteredDxNdc_ = 0.0f;
        jitteredDyNdc_ = 0.0f;
        std::memset(vsConstValid_, 0, sizeof(vsConstValid_));
    }

    int get_active_vs_wvp_base() const {
        if ((currentVertexShader_ & 1u) == 0u) return -1;
        const DWORD slot = currentVertexShader_ >> 1;
        if (slot == 0u || slot > vertexShaders_.size()) return -1;
        return vertexShaders_[slot - 1].wvpBaseReg;
    }

    void unjitter_vs_constants() {
        if (jitteredWvpBase_ < 0 || !device_) return;
        const DWORD base = static_cast<DWORD>(jitteredWvpBase_);
        if (base + 2u <= kMaxTrackedVsConsts && vsConstValid_[base] && vsConstValid_[base + 1u]) {
            device_->SetVertexShaderConstantF(base, &vsConstRaw_[base][0], 2u);
        }
        jitteredWvpBase_ = -1;
    }

    void sync_vs_jitter_for_draw() {
        const int activeBase = get_active_vs_wvp_base();
        const bool wantJitter = (activeBase >= 0) && is_smaa_t2x_jitter_active();
        if (jitteredWvpBase_ >= 0 && (!wantJitter || jitteredWvpBase_ != activeBase)) {
            unjitter_vs_constants();
        }
        if (!wantJitter) return;
        const DWORD base = static_cast<DWORD>(activeBase);
        if (base + 4u > kMaxTrackedVsConsts ||
            !vsConstValid_[base] || !vsConstValid_[base + 1u] || !vsConstValid_[base + 3u]) {
            return;
        }
        float dxNdc = 0.0f;
        float dyNdc = 0.0f;
        get_smaa_jitter_ndc(dxNdc, dyNdc);
        if (jitteredWvpBase_ == activeBase && jitteredDxNdc_ == dxNdc && jitteredDyNdc_ == dyNdc) {
            return;
        }
        float patched[2 * 4];
        for (int k = 0; k < 4; ++k) {
            patched[0 * 4 + k] = vsConstRaw_[base + 0u][k] + dxNdc * vsConstRaw_[base + 3u][k];
            patched[1 * 4 + k] = vsConstRaw_[base + 1u][k] + dyNdc * vsConstRaw_[base + 3u][k];
        }
        device_->SetVertexShaderConstantF(base, patched, 2u);
        jitteredWvpBase_ = activeBase;
        jitteredDxNdc_ = dxNdc;
        jitteredDyNdc_ = dyNdc;
    }

    void sync_state_after_state_block() {
        if (!device_) return;
        jitteredWvpBase_ = -1;

        D3DVIEWPORT9 vp{};
        if (SUCCEEDED(device_->GetViewport(&vp))) {
            viewport_ = vp;
        }
        device_->GetRenderState(D3DRS_ZENABLE, &rsZEnable_);
        device_->GetRenderState(D3DRS_STENCILENABLE, &rsStencilEnable_);

        IDirect3DVertexShader9* activeVs = nullptr;
        if (SUCCEEDED(device_->GetVertexShader(&activeVs))) {
            if (activeVs) {
                for (std::size_t i = 0; i < vertexShaders_.size(); ++i) {
                    if (vertexShaders_[i].vs == activeVs) {
                        currentVertexShader_ = (static_cast<DWORD>(i + 1) << 1) | 1u;
                        break;
                    }
                }
                activeVs->Release();
            } else {
                DWORD fvf = 0u;
                if (SUCCEEDED(device_->GetFVF(&fvf))) {
                    currentVertexShader_ = fvf;
                }
            }
        }

        if (SUCCEEDED(device_->GetVertexShaderConstantF(0u, &vsConstRaw_[0][0], kMaxTrackedVsConsts))) {
            std::memset(vsConstValid_, 1, sizeof(vsConstValid_));
        }

        if (smaaReady_ && modernOpts_.enableSmaaT2x && onMainRt_ && is_perspective_proj(matProj_)) {
            apply_projection_transform();
        }
    }

    bool is_fullscreen_viewport(const D3DVIEWPORT9& vp) const {
        if (backBufferWidth_ == 0u || backBufferHeight_ == 0u) return false;
        const UINT effW = vp.Width > 0u ? vp.Width : backBufferWidth_;
        const UINT effH = vp.Height > 0u ? vp.Height : backBufferHeight_;
        return effW * 4u >= backBufferWidth_ * 3u && effH * 4u >= backBufferHeight_ * 3u;
    }

    bool is_smaa_t2x_jitter_active() const {
        return smaaReady_ && modernOpts_.enableSmaaT2x && onMainRt_ &&
               is_perspective_proj(matProj_) && is_fullscreen_viewport(viewport_);
    }

    void get_smaa_jitter_ndc(float& dxNdc, float& dyNdc) const {
        const UINT vpW = viewport_.Width > 0u ? viewport_.Width : backBufferWidth_;
        const UINT vpH = viewport_.Height > 0u ? viewport_.Height : backBufferHeight_;
        if (vpW == 0u || vpH == 0u) {
            dxNdc = 0.0f;
            dyNdc = 0.0f;
            return;
        }
        const float jx = (smaaFrameIdx_ == 0u) ? -0.25f : +0.25f;
        const float jy = (smaaFrameIdx_ == 0u) ? +0.25f : -0.25f;
        dxNdc = (2.0f * jx) / static_cast<float>(vpW);
        dyNdc = (-2.0f * jy) / static_cast<float>(vpH);
    }

    HRESULT apply_projection_transform() {
        D3DMATRIX proj{};
        std::memcpy(&proj, matProj_, sizeof(proj));
        if (is_smaa_t2x_jitter_active()) {
            float dxNdc = 0.0f;
            float dyNdc = 0.0f;
            get_smaa_jitter_ndc(dxNdc, dyNdc);
            proj._11 += dxNdc * proj._14;
            proj._21 += dxNdc * proj._24;
            proj._31 += dxNdc * proj._34;
            proj._41 += dxNdc * proj._44;
            proj._12 += dyNdc * proj._14;
            proj._22 += dyNdc * proj._24;
            proj._32 += dyNdc * proj._34;
            proj._42 += dyNdc * proj._44;
        }
        return device_->SetTransform(D3DTS_PROJECTION, &proj);
    }

    void before_draw_call() {
        sync_vs_jitter_for_draw();
        if (!smaaReady_ || !modernOpts_.enableSmaaT2x || !onMainRt_) return;
        const bool isFvf = (currentVertexShader_ & 1u) == 0u;
        const bool isXyzRhw = isFvf && ((currentVertexShader_ & D3DFVF_POSITION_MASK) == D3DFVF_XYZRHW);
        if (isXyzRhw) {
            if (rendered3dThisFrame_ && !smaaDoneThisFrame_) {
                DWORD stencilEn = rsStencilEnable_;
                DWORD zEn = rsZEnable_;
                device_->GetRenderState(D3DRS_STENCILENABLE, &stencilEn);
                device_->GetRenderState(D3DRS_ZENABLE, &zEn);
                if (stencilEn == 0u && zEn == 0u) {
                    run_smaa_t2x();
                }
            }
            return;
        }
        if (rsStencilEnable_ == 0u && is_perspective_proj(matProj_)) {
            const UINT effVpW = viewport_.Width > 0u ? viewport_.Width : backBufferWidth_;
            const UINT effVpH = viewport_.Height > 0u ? viewport_.Height : backBufferHeight_;
            if (effVpW >= 32u && effVpH >= 32u) {
                const bool isFull = is_fullscreen_viewport(viewport_);
                if (!rendered3dThisFrame_ || isFull || !last3dIsFullscreen_) {
                    rendered3dThisFrame_ = true;
                    last3dIsFullscreen_ = isFull;
                    mat4_mul(matView_, matProj_, last3dViewProj_);
                    last3dViewport_ = viewport_;
                    if (last3dViewport_.Width == 0u) last3dViewport_.Width = backBufferWidth_;
                    if (last3dViewport_.Height == 0u) last3dViewport_.Height = backBufferHeight_;
                }
            }
        }
    }

    void init_smaa_resources();
    bool init_smaa_static_resources();
    void release_smaa_default_resources();
    void release_smaa_all_resources();
    void run_smaa_t2x();

    D3D9ApiWrapper* api_;
    IDirect3DDevice9* device_;
    ULONG refs_;
    UINT adapterOrdinal_ = D3DADAPTER_DEFAULT;
    D3DDEVTYPE deviceType_ = D3DDEVTYPE_HAL;
    D3DCAPS9 caps_{};
    DWORD lastZBias_ = 0;
    bool depthIs16Bit_ = false;
    INT baseVertexIndex_ = 0;
    DWORD currentVertexShader_ = 0;
    DWORD currentPixelShader_ = 0;
    PodVec<IDirect3DStateBlock9*> stateBlocks_;
    PodVec<VertexShaderEntry> vertexShaders_;
    PodVec<IDirect3DPixelShader9*> pixelShaders_;
    bool recordingStateBlock_ = false;
    int jitteredWvpBase_ = -1;
    float jitteredDxNdc_ = 0.0f;
    float jitteredDyNdc_ = 0.0f;
    float vsConstRaw_[kMaxTrackedVsConsts][4]{};
    bool vsConstValid_[kMaxTrackedVsConsts]{};

    // SMAA T2x + Reprojection state & resources
    ModernGfxOptions modernOpts_{};
    UINT backBufferWidth_ = 0;
    UINT backBufferHeight_ = 0;
    D3DFORMAT backBufferFormat_ = D3DFMT_X8R8G8B8;
    D3DMULTISAMPLE_TYPE multiSampleType_ = D3DMULTISAMPLE_NONE;
    bool autoDepthStencil_ = false;
    bool smaaStaticAttempted_ = false;
    bool smaaStaticReady_ = false;
    bool smaaAreaIsRgba_ = false;
    bool smaaReady_ = false;
    bool onMainRt_ = true;
    bool inScene_ = false;
    DWORD rsZEnable_ = 1u;
    DWORD rsStencilEnable_ = 0u;
    bool rendered3dThisFrame_ = false;
    bool last3dIsFullscreen_ = false;
    bool smaaDoneThisFrame_ = false;
    bool smaaRanThisFrame_ = false;
    bool smaaHasHistory_ = false;
    UINT smaaFrameIdx_ = 0u;
    UINT smaaHistoryIdx_ = 0u;
    D3DVIEWPORT9 viewport_{};
    D3DVIEWPORT9 last3dViewport_{};
    D3DVIEWPORT9 prev3dViewport_{};
    float matView_[16]{};
    float matProj_[16]{};
    float last3dViewProj_[16]{};
    float prev3dViewProj_[16]{};

    HMODULE d3dCompilerMod_ = nullptr;
    IDirect3DVertexDeclaration9* smaaVertDecl_ = nullptr;
    IDirect3DVertexShader9* smaaVs_ = nullptr;
    IDirect3DPixelShader9* smaaEdgePs_ = nullptr;
    IDirect3DPixelShader9* smaaWeightPs_ = nullptr;
    IDirect3DPixelShader9* smaaBlendPs_ = nullptr;
    IDirect3DPixelShader9* smaaReprojectPs_ = nullptr;
    IDirect3DTexture9* smaaAreaTex_ = nullptr;
    IDirect3DTexture9* smaaSearchTex_ = nullptr;
    IDirect3DTexture9* smaaDummyDepthTex_ = nullptr;

    // D3DPOOL_DEFAULT & device-lost-sensitive SMAA resources
    IDirect3DSurface9* mainBackBuffer_ = nullptr;
    IDirect3DTexture9* smaaIntzTex_ = nullptr;
    IDirect3DSurface9* smaaIntzSurf_ = nullptr;
    IDirect3DTexture9* smaaColorCopyTex_ = nullptr;
    IDirect3DSurface9* smaaColorCopySurf_ = nullptr;
    IDirect3DTexture9* smaaEdgesTex_ = nullptr;
    IDirect3DSurface9* smaaEdgesSurf_ = nullptr;
    IDirect3DTexture9* smaaWeightsTex_ = nullptr;
    IDirect3DSurface9* smaaWeightsSurf_ = nullptr;
    IDirect3DTexture9* smaaBlendTex_ = nullptr;
    IDirect3DSurface9* smaaBlendSurf_ = nullptr;
    IDirect3DTexture9* smaaHistoryTex_[2]{};
    IDirect3DSurface9* smaaHistorySurf_[2]{};
};

// ---------------------------------------------------------------------------
// IDirect3D8 -> IDirect3D9
// ---------------------------------------------------------------------------
class D3D9ApiWrapper {
public:
    explicit D3D9ApiWrapper(IDirect3D9* d3d9) : d3d9_(d3d9), refs_(1) {}

    ~D3D9ApiWrapper() {
        if (d3d9_) d3d9_->Release();
    }

    IDirect3D9* raw() const { return d3d9_; }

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
    virtual HRESULT STDMETHODCALLTYPE RegisterSoftwareDevice(void* pInitializeFunction) {
        return d3d9_->RegisterSoftwareDevice(pInitializeFunction);
    }
    virtual UINT STDMETHODCALLTYPE GetAdapterCount() {
        return d3d9_->GetAdapterCount();
    }
    virtual HRESULT STDMETHODCALLTYPE GetAdapterIdentifier(UINT Adapter, DWORD, D3D8AdapterIdentifier* pIdentifier) {
        if (!pIdentifier) return D3DERR_INVALIDCALL;
        D3DADAPTER_IDENTIFIER9 id9{};
        // D3D9 does not accept D3DENUM_NO_WHQL_LEVEL (2); Flags must be 0.
        const HRESULT hr = d3d9_->GetAdapterIdentifier(Adapter, 0, &id9);
        if (FAILED(hr)) return hr;
        std::memcpy(pIdentifier->Driver, id9.Driver, sizeof(pIdentifier->Driver));
        pIdentifier->Driver[sizeof(pIdentifier->Driver) - 1] = '\0';
        std::memcpy(pIdentifier->Description, id9.Description, sizeof(pIdentifier->Description));
        pIdentifier->Description[sizeof(pIdentifier->Description) - 1] = '\0';
        pIdentifier->DriverVersion = id9.DriverVersion;
        pIdentifier->VendorId = id9.VendorId;
        pIdentifier->DeviceId = id9.DeviceId;
        pIdentifier->SubSysId = id9.SubSysId;
        pIdentifier->Revision = id9.Revision;
        pIdentifier->DeviceIdentifier = id9.DeviceIdentifier;
        pIdentifier->WHQLLevel = id9.WHQLLevel;
        if (pIdentifier->Driver[0] == '\0' || pIdentifier->DriverVersion.QuadPart == 0) {
            char fallbackDriver[512]{};
            LARGE_INTEGER fallbackVersion{};
            if (query_windows_video_driver_info(nullptr, pIdentifier->VendorId, pIdentifier->DeviceId,
                                                fallbackDriver, sizeof(fallbackDriver),
                                                nullptr, 0, &fallbackVersion)) {
                if (pIdentifier->Driver[0] == '\0' && fallbackDriver[0] != '\0') {
                    std::memcpy(pIdentifier->Driver, fallbackDriver, sizeof(pIdentifier->Driver));
                }
                if (pIdentifier->DriverVersion.QuadPart == 0 && fallbackVersion.QuadPart != 0) {
                    pIdentifier->DriverVersion = fallbackVersion;
                }
            }
        }
        return hr;
    }
    virtual UINT STDMETHODCALLTYPE GetAdapterModeCount(UINT Adapter) {
        populate_modes(Adapter);
        return static_cast<UINT>(cachedModes_.size());
    }
    virtual HRESULT STDMETHODCALLTYPE EnumAdapterModes(UINT Adapter, UINT Mode, D3DDISPLAYMODE* pMode) {
        if (!pMode) return D3DERR_INVALIDCALL;
        if (cachedAdapter_ != Adapter) {
            populate_modes(Adapter);
        }
        if (Mode >= cachedModes_.size()) return D3DERR_INVALIDCALL;
        *pMode = cachedModes_[Mode];
        return D3D_OK;
    }
    virtual HRESULT STDMETHODCALLTYPE GetAdapterDisplayMode(UINT Adapter, D3DDISPLAYMODE* pMode) {
        return d3d9_->GetAdapterDisplayMode(Adapter, pMode);
    }
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceType(UINT Adapter, D3DDEVTYPE CheckType, D3DFORMAT DisplayFormat,
                                                      D3DFORMAT BackBufferFormat, BOOL Windowed) {
        return d3d9_->CheckDeviceType(Adapter, CheckType, DisplayFormat, BackBufferFormat, Windowed);
    }
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceFormat(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat,
                                                        DWORD Usage, D3DRESOURCETYPE RType, D3DFORMAT CheckFormat) {
        return d3d9_->CheckDeviceFormat(Adapter, DeviceType, AdapterFormat, Usage, RType, CheckFormat);
    }
    virtual HRESULT STDMETHODCALLTYPE CheckDeviceMultiSampleType(UINT Adapter, D3DDEVTYPE DeviceType,
                                                                 D3DFORMAT SurfaceFormat, BOOL Windowed,
                                                                 D3DMULTISAMPLE_TYPE MultiSampleType) {
        return d3d9_->CheckDeviceMultiSampleType(Adapter, DeviceType, SurfaceFormat, Windowed, MultiSampleType, nullptr);
    }
    virtual HRESULT STDMETHODCALLTYPE CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE DeviceType,
                                                             D3DFORMAT AdapterFormat, D3DFORMAT RenderTargetFormat,
                                                             D3DFORMAT DepthStencilFormat) {
        return d3d9_->CheckDepthStencilMatch(Adapter, DeviceType, AdapterFormat, RenderTargetFormat, DepthStencilFormat);
    }
    virtual HRESULT STDMETHODCALLTYPE GetDeviceCaps(UINT Adapter, D3DDEVTYPE DeviceType, D3D8Caps* pCaps) {
        if (!pCaps) return D3DERR_INVALIDCALL;
        D3DCAPS9 caps9{};
        const HRESULT hr = d3d9_->GetDeviceCaps(Adapter, DeviceType, &caps9);
        if (SUCCEEDED(hr)) convert_caps(caps9, *pCaps);
        return hr;
    }
    virtual HMONITOR STDMETHODCALLTYPE GetAdapterMonitor(UINT Adapter) {
        return d3d9_->GetAdapterMonitor(Adapter);
    }
    virtual HRESULT STDMETHODCALLTYPE CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow,
                                                   DWORD BehaviorFlags, D3D8PresentParameters* pPP8,
                                                   void** ppReturnedDeviceInterface) {
        if (!pPP8 || !ppReturnedDeviceInterface) return D3DERR_INVALIDCALL;
        *ppReturnedDeviceInterface = nullptr;
        D3DPRESENT_PARAMETERS pp9 = convert_present_params(*pPP8);
        IDirect3DDevice9* dev9 = nullptr;
        const HRESULT hr = d3d9_->CreateDevice(Adapter, DeviceType, hFocusWindow, BehaviorFlags, &pp9, &dev9);
        if (SUCCEEDED(hr) && dev9) {
            pPP8->BackBufferWidth = pp9.BackBufferWidth;
            pPP8->BackBufferHeight = pp9.BackBufferHeight;
            pPP8->BackBufferFormat = pp9.BackBufferFormat;
            pPP8->BackBufferCount = pp9.BackBufferCount;
            AddRef();
            *ppReturnedDeviceInterface = new D3D9DeviceWrapper(this, dev9, Adapter, DeviceType, pp9);
        }
        return hr;
    }

private:
    void populate_modes(UINT Adapter) {
        cachedAdapter_ = Adapter;
        cachedModes_.clear();
        static constexpr D3DFORMAT kFormats[] = {D3DFMT_X8R8G8B8, D3DFMT_R5G6B5, D3DFMT_X1R5G5B5};
        for (D3DFORMAT fmt : kFormats) {
            const UINT count = d3d9_->GetAdapterModeCount(Adapter, fmt);
            for (UINT i = 0; i < count; ++i) {
                D3DDISPLAYMODE mode{};
                if (SUCCEEDED(d3d9_->EnumAdapterModes(Adapter, fmt, i, &mode))) {
                    cachedModes_.push_back(mode);
                }
            }
        }
    }

    IDirect3D9* d3d9_;
    ULONG refs_;
    UINT cachedAdapter_ = 0xFFFFFFFFu;
    PodVec<D3DDISPLAYMODE> cachedModes_;
};

// Out-of-line member definitions requiring complete types.
D3D9DeviceWrapper::D3D9DeviceWrapper(D3D9ApiWrapper* api, IDirect3DDevice9* dev,
                                     UINT adapterOrdinal, D3DDEVTYPE deviceType,
                                     const D3DPRESENT_PARAMETERS& pp)
    : api_(api),
      device_(dev),
      refs_(1),
      adapterOrdinal_(adapterOrdinal),
      deviceType_(deviceType),
      backBufferWidth_(pp.BackBufferWidth),
      backBufferHeight_(pp.BackBufferHeight),
      backBufferFormat_(pp.BackBufferFormat),
      multiSampleType_(pp.MultiSampleType),
      autoDepthStencil_(pp.EnableAutoDepthStencil != FALSE) {
    if (device_) {
        device_->GetDeviceCaps(&caps_);
    }
    modernOpts_ = get_cached_modern_gfx_options(true);
    reset_smaa_frame_state();
    init_smaa_resources();
}

D3D9DeviceWrapper::~D3D9DeviceWrapper() {
    release_smaa_all_resources();
    for (auto* sb : stateBlocks_) {
        if (sb) sb->Release();
    }
    for (auto& vs : vertexShaders_) {
        if (vs.vs) vs.vs->Release();
        if (vs.decl) vs.decl->Release();
    }
    for (auto* ps : pixelShaders_) {
        if (ps) ps->Release();
    }
    if (device_) device_->Release();
    if (api_) api_->Release();
}

void D3D9DeviceWrapper::release_smaa_default_resources() {
    smaaReady_ = false;
    if (device_) {
        if (smaaIntzSurf_) {
            IDirect3DSurface9* curDs = nullptr;
            if (SUCCEEDED(device_->GetDepthStencilSurface(&curDs)) && curDs) {
                if (curDs == smaaIntzSurf_) {
                    device_->SetDepthStencilSurface(nullptr);
                }
                curDs->Release();
            }
        }
        device_->SetTexture(0, nullptr);
        device_->SetTexture(1, nullptr);
        device_->SetTexture(2, nullptr);
    }
    auto safe_release = [](auto*& ptr) {
        if (ptr) {
            ptr->Release();
            ptr = nullptr;
        }
    };
    safe_release(smaaHistorySurf_[0]);
    safe_release(smaaHistorySurf_[1]);
    safe_release(smaaHistoryTex_[0]);
    safe_release(smaaHistoryTex_[1]);
    safe_release(smaaBlendSurf_);
    safe_release(smaaBlendTex_);
    safe_release(smaaWeightsSurf_);
    safe_release(smaaWeightsTex_);
    safe_release(smaaEdgesSurf_);
    safe_release(smaaEdgesTex_);
    safe_release(smaaColorCopySurf_);
    safe_release(smaaColorCopyTex_);
    safe_release(smaaIntzSurf_);
    safe_release(smaaIntzTex_);
    safe_release(mainBackBuffer_);
}

void D3D9DeviceWrapper::release_smaa_all_resources() {
    release_smaa_default_resources();
    auto safe_release = [](auto*& ptr) {
        if (ptr) {
            ptr->Release();
            ptr = nullptr;
        }
    };
    safe_release(smaaDummyDepthTex_);
    safe_release(smaaSearchTex_);
    safe_release(smaaAreaTex_);
    safe_release(smaaReprojectPs_);
    safe_release(smaaBlendPs_);
    safe_release(smaaWeightPs_);
    safe_release(smaaEdgePs_);
    safe_release(smaaVs_);
    safe_release(smaaVertDecl_);
    smaaStaticReady_ = false;
    if (d3dCompilerMod_) {
        FreeLibrary(d3dCompilerMod_);
        d3dCompilerMod_ = nullptr;
    }
}

bool D3D9DeviceWrapper::init_smaa_static_resources() {
    if (smaaStaticAttempted_) return smaaStaticReady_;
    smaaStaticAttempted_ = true;
    smaaStaticReady_ = false;

    if (!device_ || !api_ || !api_->raw()) return false;
    // Require Shader Model 3.0 for SMAA D3D9 shaders.
    if (caps_.VertexShaderVersion < D3DVS_VERSION(3, 0) ||
        caps_.PixelShaderVersion < D3DPS_VERSION(3, 0)) {
        return false;
    }

    if (!d3dCompilerMod_) {
        d3dCompilerMod_ = LoadLibraryA("d3dcompiler_47.dll");
        if (!d3dCompilerMod_) {
            d3dCompilerMod_ = LoadLibraryA("d3dcompiler_43.dll");
        }
    }
    if (!d3dCompilerMod_) return false;

    const auto compileFn = reinterpret_cast<PFN_D3DCompile>(
        GetProcAddress(d3dCompilerMod_, "D3DCompile"));
    if (!compileFn) return false;

    D3DDISPLAYMODE dispMode{};
    D3DFORMAT adapterFmt = D3DFMT_X8R8G8B8;
    if (SUCCEEDED(device_->GetDisplayMode(0, &dispMode)) && dispMode.Format != D3DFMT_UNKNOWN) {
        adapterFmt = dispMode.Format;
    }

    // 1. AreaTex (160x560): prefer D3DFMT_A8L8 (.ra), fall back to D3DFMT_A8R8G8B8 (.rg + SMAA_D3D9_AREATEX_RGBA=1)
    const bool a8l8Ok = SUCCEEDED(api_->raw()->CheckDeviceFormat(
        adapterOrdinal_, deviceType_, adapterFmt, 0u, D3DRTYPE_TEXTURE, D3DFMT_A8L8));
    smaaAreaIsRgba_ = !a8l8Ok;
    const D3DFORMAT areaFmt = a8l8Ok ? D3DFMT_A8L8 : D3DFMT_A8R8G8B8;
    if (FAILED(device_->CreateTexture(smaa::kAreaTexWidth, smaa::kAreaTexHeight, 1u, 0u,
                                      areaFmt, D3DPOOL_MANAGED, &smaaAreaTex_, nullptr)) ||
        !smaaAreaTex_) {
        return false;
    }
    {
        D3DLOCKED_RECT lr{};
        if (FAILED(smaaAreaTex_->LockRect(0u, &lr, nullptr, 0u))) {
            release_smaa_all_resources();
            return false;
        }
        auto* dstBase = static_cast<std::uint8_t*>(lr.pBits);
        for (std::uint32_t y = 0; y < smaa::kAreaTexHeight; ++y) {
            const std::uint8_t* srcRow = smaa::kAreaTexBytes + static_cast<std::size_t>(y) * smaa::kAreaTexPitch;
            if (!smaaAreaIsRgba_) {
                std::memcpy(dstBase + static_cast<std::size_t>(y) * static_cast<std::size_t>(lr.Pitch),
                            srcRow, smaa::kAreaTexPitch);
            } else {
                auto* dstRow = reinterpret_cast<std::uint32_t*>(
                    dstBase + static_cast<std::size_t>(y) * static_cast<std::size_t>(lr.Pitch));
                for (std::uint32_t x = 0; x < smaa::kAreaTexWidth; ++x) {
                    const std::uint32_t r = srcRow[x * 2u + 0u];
                    const std::uint32_t g = srcRow[x * 2u + 1u];
                    dstRow[x] = 0xFF000000u | (r << 16) | (g << 8);
                }
            }
        }
        smaaAreaTex_->UnlockRect(0u);
    }

    // 2. SearchTex (64x16): prefer D3DFMT_L8 (.r), fall back to D3DFMT_A8R8G8B8 (.r)
    const bool l8Ok = SUCCEEDED(api_->raw()->CheckDeviceFormat(
        adapterOrdinal_, deviceType_, adapterFmt, 0u, D3DRTYPE_TEXTURE, D3DFMT_L8));
    const D3DFORMAT searchFmt = l8Ok ? D3DFMT_L8 : D3DFMT_A8R8G8B8;
    if (FAILED(device_->CreateTexture(smaa::kSearchTexWidth, smaa::kSearchTexHeight, 1u, 0u,
                                      searchFmt, D3DPOOL_MANAGED, &smaaSearchTex_, nullptr)) ||
        !smaaSearchTex_) {
        release_smaa_all_resources();
        return false;
    }
    {
        D3DLOCKED_RECT lr{};
        if (FAILED(smaaSearchTex_->LockRect(0u, &lr, nullptr, 0u))) {
            release_smaa_all_resources();
            return false;
        }
        auto* dstBase = static_cast<std::uint8_t*>(lr.pBits);
        for (std::uint32_t y = 0; y < smaa::kSearchTexHeight; ++y) {
            const std::uint8_t* srcRow = smaa::kSearchTexBytes + static_cast<std::size_t>(y) * smaa::kSearchTexPitch;
            if (l8Ok) {
                std::memcpy(dstBase + static_cast<std::size_t>(y) * static_cast<std::size_t>(lr.Pitch),
                            srcRow, smaa::kSearchTexPitch);
            } else {
                auto* dstRow = reinterpret_cast<std::uint32_t*>(
                    dstBase + static_cast<std::size_t>(y) * static_cast<std::size_t>(lr.Pitch));
                for (std::uint32_t x = 0; x < smaa::kSearchTexWidth; ++x) {
                    const std::uint32_t v = srcRow[x];
                    dstRow[x] = 0xFF000000u | (v << 16) | (v << 8) | v;
                }
            }
        }
        smaaSearchTex_->UnlockRect(0u);
    }

    // 3. 1x1 dummy depth texture (0.5f) for non-INTZ fallback
    if (FAILED(device_->CreateTexture(1u, 1u, 1u, 0u, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED,
                                      &smaaDummyDepthTex_, nullptr)) ||
        !smaaDummyDepthTex_) {
        release_smaa_all_resources();
        return false;
    }
    {
        D3DLOCKED_RECT lr{};
        if (SUCCEEDED(smaaDummyDepthTex_->LockRect(0u, &lr, nullptr, 0u))) {
            *static_cast<std::uint32_t*>(lr.pBits) = 0xFF808080u;
            smaaDummyDepthTex_->UnlockRect(0u);
        }
    }

    // 4. Vertex declaration & compiled SM 3.0 shaders
    if (FAILED(device_->CreateVertexDeclaration(kSmaaVertexDecl, &smaaVertDecl_)) || !smaaVertDecl_) {
        release_smaa_all_resources();
        return false;
    }

    auto compile_vs = [&](const char* src, const char* name, IDirect3DVertexShader9** outVs) -> bool {
        SmaaID3DBlob* code = nullptr;
        SmaaID3DBlob* err = nullptr;
        const HRESULT hr = compileFn(src, std::strlen(src), name, nullptr, nullptr,
                                     "VSMain", "vs_3_0", kD3DCompileOptimizationLevel3, 0u,
                                     &code, &err);
        if (err) err->Release();
        if (FAILED(hr) || !code) {
            if (code) code->Release();
            return false;
        }
        const HRESULT chr = device_->CreateVertexShader(
            static_cast<const DWORD*>(code->GetBufferPointer()), outVs);
        code->Release();
        return SUCCEEDED(chr) && (*outVs != nullptr);
    };

    auto compile_ps = [&](const char* src, const char* name,
                          const SmaaD3DShaderMacro* defines, IDirect3DPixelShader9** outPs) -> bool {
        SmaaID3DBlob* code = nullptr;
        SmaaID3DBlob* err = nullptr;
        const HRESULT hr = compileFn(src, std::strlen(src), name, defines, nullptr,
                                     "PSMain", "ps_3_0", kD3DCompileOptimizationLevel3, 0u,
                                     &code, &err);
        if (err) err->Release();
        if (FAILED(hr) || !code) {
            if (code) code->Release();
            return false;
        }
        const HRESULT chr = device_->CreatePixelShader(
            static_cast<const DWORD*>(code->GetBufferPointer()), outPs);
        code->Release();
        return SUCCEEDED(chr) && (*outPs != nullptr);
    };

    const SmaaD3DShaderMacro rgbaDefines[] = {
        {"SMAA_D3D9_AREATEX_RGBA", "1"},
        {nullptr, nullptr}
    };
    const SmaaD3DShaderMacro* weightDefines = smaaAreaIsRgba_ ? rgbaDefines : nullptr;

    if (!compile_vs(smaa::d3d9::kFullscreenVS, "smaa_vs.hlsl", &smaaVs_) ||
        !compile_ps(smaa::d3d9::kEdgePS, "smaa_edge_ps.hlsl", nullptr, &smaaEdgePs_) ||
        !compile_ps(smaa::d3d9::kWeightPS, "smaa_weight_ps.hlsl", weightDefines, &smaaWeightPs_) ||
        !compile_ps(smaa::d3d9::kBlendPS, "smaa_blend_ps.hlsl", nullptr, &smaaBlendPs_) ||
        !compile_ps(smaa::d3d9::kReprojectPS, "smaa_reproject_ps.hlsl", nullptr, &smaaReprojectPs_)) {
        release_smaa_all_resources();
        return false;
    }

    smaaStaticReady_ = true;
    return true;
}

void D3D9DeviceWrapper::init_smaa_resources() {
    release_smaa_default_resources();
    if (!device_ || !modernOpts_.enableSmaaT2x) return;
    if (!init_smaa_static_resources()) return;

    if (FAILED(device_->GetBackBuffer(0u, 0u, D3DBACKBUFFER_TYPE_MONO, &mainBackBuffer_)) ||
        !mainBackBuffer_) {
        release_smaa_default_resources();
        return;
    }
    D3DSURFACE_DESC bbDesc{};
    if (SUCCEEDED(mainBackBuffer_->GetDesc(&bbDesc))) {
        backBufferWidth_ = bbDesc.Width;
        backBufferHeight_ = bbDesc.Height;
        backBufferFormat_ = bbDesc.Format;
        multiSampleType_ = bbDesc.MultiSampleType;
    }
    if (backBufferWidth_ == 0u || backBufferHeight_ == 0u) {
        release_smaa_default_resources();
        return;
    }
    viewport_ = {0u, 0u, backBufferWidth_, backBufferHeight_, 0.0f, 1.0f};
    last3dViewport_ = viewport_;
    prev3dViewport_ = viewport_;

    auto create_rt = [&](D3DFORMAT fmt, IDirect3DTexture9** outTex, IDirect3DSurface9** outSurf) -> bool {
        if (FAILED(device_->CreateTexture(backBufferWidth_, backBufferHeight_, 1u,
                                          D3DUSAGE_RENDERTARGET, fmt, D3DPOOL_DEFAULT,
                                          outTex, nullptr)) || !*outTex) {
            return false;
        }
        if (FAILED((*outTex)->GetSurfaceLevel(0u, outSurf)) || !*outSurf) {
            return false;
        }
        return true;
    };

    // Match backbuffer format for color copy when possible so StretchRect never needs conversion.
    if (!create_rt(backBufferFormat_, &smaaColorCopyTex_, &smaaColorCopySurf_)) {
        if (!create_rt(D3DFMT_A8R8G8B8, &smaaColorCopyTex_, &smaaColorCopySurf_)) {
            release_smaa_default_resources();
            return;
        }
    }
    if (!create_rt(D3DFMT_A8R8G8B8, &smaaEdgesTex_, &smaaEdgesSurf_) ||
        !create_rt(D3DFMT_A8R8G8B8, &smaaWeightsTex_, &smaaWeightsSurf_) ||
        !create_rt(D3DFMT_A8R8G8B8, &smaaBlendTex_, &smaaBlendSurf_) ||
        !create_rt(D3DFMT_A8R8G8B8, &smaaHistoryTex_[0], &smaaHistorySurf_[0]) ||
        !create_rt(D3DFMT_A8R8G8B8, &smaaHistoryTex_[1], &smaaHistorySurf_[1])) {
        release_smaa_default_resources();
        return;
    }

    // Optional readable INTZ depth buffer (non-MSAA only; falls back to 1x1 0.5f dummy depth if unsupported).
    if (multiSampleType_ == D3DMULTISAMPLE_NONE && autoDepthStencil_ && api_ && api_->raw()) {
        D3DDISPLAYMODE dispMode{};
        D3DFORMAT adapterFmt = D3DFMT_X8R8G8B8;
        if (SUCCEEDED(device_->GetDisplayMode(0u, &dispMode)) && dispMode.Format != D3DFMT_UNKNOWN) {
            adapterFmt = dispMode.Format;
        }
        const bool intzOk =
            SUCCEEDED(api_->raw()->CheckDeviceFormat(
                adapterOrdinal_, deviceType_, adapterFmt,
                D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_TEXTURE, kD3DFMT_INTZ)) &&
            SUCCEEDED(api_->raw()->CheckDepthStencilMatch(
                adapterOrdinal_, deviceType_, adapterFmt, backBufferFormat_, kD3DFMT_INTZ));
        if (intzOk) {
            if (SUCCEEDED(device_->CreateTexture(backBufferWidth_, backBufferHeight_, 1u,
                                                 D3DUSAGE_DEPTHSTENCIL, kD3DFMT_INTZ, D3DPOOL_DEFAULT,
                                                 &smaaIntzTex_, nullptr)) &&
                smaaIntzTex_) {
                if (SUCCEEDED(smaaIntzTex_->GetSurfaceLevel(0u, &smaaIntzSurf_)) && smaaIntzSurf_) {
                    if (SUCCEEDED(device_->SetDepthStencilSurface(smaaIntzSurf_))) {
                        depthIs16Bit_ = false;
                    } else {
                        smaaIntzSurf_->Release();
                        smaaIntzSurf_ = nullptr;
                        smaaIntzTex_->Release();
                        smaaIntzTex_ = nullptr;
                    }
                } else {
                    smaaIntzTex_->Release();
                    smaaIntzTex_ = nullptr;
                }
            }
        }
    }

    smaaReady_ = true;
}

void D3D9DeviceWrapper::run_smaa_t2x() {
    if (!smaaReady_ || !modernOpts_.enableSmaaT2x || !mainBackBuffer_) return;
    if (backBufferWidth_ == 0u || backBufferHeight_ == 0u) return;

    smaaDoneThisFrame_ = true;
    unjitter_vs_constants();

    // Surgically save ONLY the D3D9 states that SMAA modifies (never touching lights,
    // materials, transforms, D3DRS_LIGHTING, D3DTSS_*, etc. like D3DSBT_ALL would).
    IDirect3DSurface9* savedRt = nullptr;
    IDirect3DSurface9* savedDs = nullptr;
    device_->GetRenderTarget(0u, &savedRt);
    device_->GetDepthStencilSurface(&savedDs);

    D3DVIEWPORT9 savedVp{};
    const bool hasSavedVp = SUCCEEDED(device_->GetViewport(&savedVp));

    static constexpr D3DRENDERSTATETYPE kSavedRs[] = {
        D3DRS_ZENABLE,
        D3DRS_ZWRITEENABLE,
        D3DRS_STENCILENABLE,
        D3DRS_ALPHABLENDENABLE,
        D3DRS_ALPHATESTENABLE,
        D3DRS_CULLMODE,
        D3DRS_SCISSORTESTENABLE,
        D3DRS_SRGBWRITEENABLE,
        D3DRS_COLORWRITEENABLE,
        D3DRS_CLIPPLANEENABLE,
        D3DRS_FOGENABLE,
        D3DRS_FILLMODE,
    };
    constexpr std::size_t kSavedRsCount = sizeof(kSavedRs) / sizeof(kSavedRs[0]);
    DWORD savedRs[kSavedRsCount]{};
    for (std::size_t i = 0; i < kSavedRsCount; ++i) {
        device_->GetRenderState(kSavedRs[i], &savedRs[i]);
    }

    static constexpr D3DSAMPLERSTATETYPE kSavedSamp[] = {
        D3DSAMP_ADDRESSU,
        D3DSAMP_ADDRESSV,
        D3DSAMP_MIPFILTER,
        D3DSAMP_SRGBTEXTURE,
        D3DSAMP_MINFILTER,
        D3DSAMP_MAGFILTER,
    };
    constexpr std::size_t kSavedSampCount = sizeof(kSavedSamp) / sizeof(kSavedSamp[0]);
    DWORD savedSamp[3][kSavedSampCount]{};
    IDirect3DBaseTexture9* savedTex[3]{};
    for (DWORD s = 0; s < 3u; ++s) {
        device_->GetTexture(s, &savedTex[s]);
        for (std::size_t i = 0; i < kSavedSampCount; ++i) {
            device_->GetSamplerState(s, kSavedSamp[i], &savedSamp[s][i]);
        }
    }

    IDirect3DVertexBuffer9* savedVb0 = nullptr;
    UINT savedVb0Offset = 0u;
    UINT savedVb0Stride = 0u;
    const bool hasSavedVb0 = SUCCEEDED(device_->GetStreamSource(0u, &savedVb0, &savedVb0Offset, &savedVb0Stride));

    IDirect3DVertexShader9* savedVs = nullptr;
    IDirect3DPixelShader9* savedPs = nullptr;
    IDirect3DVertexDeclaration9* savedDecl = nullptr;
    DWORD savedFvf = 0u;
    device_->GetVertexShader(&savedVs);
    device_->GetPixelShader(&savedPs);
    device_->GetVertexDeclaration(&savedDecl);
    const bool hasSavedFvf = SUCCEEDED(device_->GetFVF(&savedFvf));

    float savedVsC0[4]{};
    float savedPsC0_6[7 * 4]{};
    const bool hasSavedVsC0 = SUCCEEDED(device_->GetVertexShaderConstantF(0u, savedVsC0, 1u));
    const bool hasSavedPsC0_6 = SUCCEEDED(device_->GetPixelShaderConstantF(0u, savedPsC0_6, 7u));

    const bool startedScene = !inScene_;
    bool sceneOk = true;
    if (startedScene) {
        sceneOk = SUCCEEDED(device_->BeginScene());
    }

    // 1. Snapshot backbuffer color into smaaColorCopySurf_
    const HRESULT copyHr = sceneOk
        ? device_->StretchRect(mainBackBuffer_, nullptr, smaaColorCopySurf_, nullptr, D3DTEXF_NONE)
        : E_FAIL;
    if (SUCCEEDED(copyHr)) {
        SmaaCB cb{};
        const float w = static_cast<float>(backBufferWidth_);
        const float h = static_cast<float>(backBufferHeight_);
        cb.gRtMetrics[0] = 1.0f / w;
        cb.gRtMetrics[1] = 1.0f / h;
        cb.gRtMetrics[2] = w;
        cb.gRtMetrics[3] = h;

        const bool useT2x = last3dIsFullscreen_;
        if (!useT2x) {
            // Non-fullscreen 3D preview box: run unjittered SMAA 1x (zero bobbing).
            cb.gSubsampleIndices[0] = 0.0f;
            cb.gSubsampleIndices[1] = 0.0f;
            cb.gSubsampleIndices[2] = 0.0f;
            cb.gSubsampleIndices[3] = 0.0f;
            smaaHasHistory_ = false;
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

        cb.gReprojParams[0] = 30.0f;
        cb.gReprojParams[1] = 0.0f;
        cb.gReprojParams[2] = 1.25f;
        cb.gReprojParams[3] = 0.0f;

        const bool sameVp =
            last3dViewport_.X == prev3dViewport_.X &&
            last3dViewport_.Y == prev3dViewport_.Y &&
            last3dViewport_.Width == prev3dViewport_.Width &&
            last3dViewport_.Height == prev3dViewport_.Height;

        float invCurrVp[16]{};
        if (useT2x && smaaHasHistory_ && sameVp && mat4_inverse(last3dViewProj_, invCurrVp)) {
            mat4_mul(invCurrVp, prev3dViewProj_, cb.gCurrToPrevClip);
            cb.gReprojParams[1] = 0.5f;
        } else {
            mat4_identity(cb.gCurrToPrevClip);
            cb.gReprojParams[1] = 0.0f;
        }

        // Only sample INTZ if it was actually the active depth-stencil surface.
        IDirect3DTexture9* depthTex =
            (smaaIntzTex_ && smaaIntzSurf_ && savedDs == smaaIntzSurf_)
                ? smaaIntzTex_
                : smaaDummyDepthTex_;

        // Unbind depth-stencil while sampling INTZ depth texture.
        device_->SetDepthStencilSurface(nullptr);

        const D3DVIEWPORT9 fullVp{0u, 0u, backBufferWidth_, backBufferHeight_, 0.0f, 1.0f};
        device_->SetViewport(&fullVp);

        device_->SetRenderState(D3DRS_ZENABLE, FALSE);
        device_->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        device_->SetRenderState(D3DRS_STENCILENABLE, FALSE);
        device_->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        device_->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        device_->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
        device_->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
        device_->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
        device_->SetRenderState(D3DRS_COLORWRITEENABLE, 0x0Fu);
        device_->SetRenderState(D3DRS_CLIPPLANEENABLE, 0u);
        device_->SetRenderState(D3DRS_FOGENABLE, FALSE);
        device_->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);

        for (DWORD s = 0; s < 3u; ++s) {
            device_->SetSamplerState(s, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
            device_->SetSamplerState(s, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
            device_->SetSamplerState(s, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
            device_->SetSamplerState(s, D3DSAMP_SRGBTEXTURE, FALSE);
        }

        device_->SetVertexDeclaration(smaaVertDecl_);
        device_->SetVertexShader(smaaVs_);
        device_->SetVertexShaderConstantF(0u, cb.gRtMetrics, 1u);
        device_->SetPixelShaderConstantF(0u, cb.gRtMetrics, 7u);

        // Pass 1: Edge Detection (SmaaEdgePS)
        device_->SetRenderTarget(0u, smaaEdgesSurf_);
        device_->Clear(0u, nullptr, D3DCLEAR_TARGET, 0x00000000u, 1.0f, 0u);
        device_->SetPixelShader(smaaEdgePs_);
        device_->SetTexture(0u, smaaColorCopyTex_);
        device_->SetTexture(1u, nullptr);
        device_->SetTexture(2u, nullptr);
        device_->SetSamplerState(0u, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(0u, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device_->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 1u, kSmaaFullscreenTri, sizeof(SmaaVertex));

        // Pass 2: Blending Weight Calculation (SmaaWeightPS)
        device_->SetRenderTarget(0u, smaaWeightsSurf_);
        device_->Clear(0u, nullptr, D3DCLEAR_TARGET, 0x00000000u, 1.0f, 0u);
        device_->SetPixelShader(smaaWeightPs_);
        device_->SetTexture(0u, smaaEdgesTex_);
        device_->SetTexture(1u, smaaAreaTex_);
        device_->SetTexture(2u, smaaSearchTex_);
        device_->SetSamplerState(0u, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(0u, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(1u, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(1u, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(2u, D3DSAMP_MINFILTER, D3DTEXF_POINT);
        device_->SetSamplerState(2u, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
        device_->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 1u, kSmaaFullscreenTri, sizeof(SmaaVertex));

        // Pass 3: Neighborhood Blending + Velocity Encoding (SmaaBlendPS)
        device_->SetRenderTarget(0u, smaaBlendSurf_);
        device_->SetPixelShader(smaaBlendPs_);
        device_->SetTexture(0u, smaaColorCopyTex_);
        device_->SetTexture(1u, smaaWeightsTex_);
        device_->SetTexture(2u, depthTex);
        device_->SetSamplerState(0u, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(0u, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(1u, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(1u, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(2u, D3DSAMP_MINFILTER, D3DTEXF_POINT);
        device_->SetSamplerState(2u, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
        device_->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 1u, kSmaaFullscreenTri, sizeof(SmaaVertex));

        // Pass 4: Temporal Reprojection (SmaaReprojectPS; acts as passthrough when maxBlend == 0)
        const UINT currHist = smaaHistoryIdx_;
        const UINT prevHist = currHist ^ 1u;
        device_->SetRenderTarget(0u, smaaHistorySurf_[currHist]);
        device_->SetPixelShader(smaaReprojectPs_);
        device_->SetTexture(0u, smaaBlendTex_);
        device_->SetTexture(1u, smaaHistoryTex_[prevHist]);
        device_->SetTexture(2u, depthTex);
        device_->SetSamplerState(0u, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(0u, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(1u, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(1u, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        device_->SetSamplerState(2u, D3DSAMP_MINFILTER, D3DTEXF_POINT);
        device_->SetSamplerState(2u, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
        device_->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 1u, kSmaaFullscreenTri, sizeof(SmaaVertex));

        device_->SetTexture(0u, nullptr);
        device_->SetTexture(1u, nullptr);
        device_->SetTexture(2u, nullptr);

        // Copy resolved 3D viewport sub-rect back to backbuffer
        const UINT vpW = last3dViewport_.Width > 0u ? last3dViewport_.Width : backBufferWidth_;
        const UINT vpH = last3dViewport_.Height > 0u ? last3dViewport_.Height : backBufferHeight_;
        RECT copyRect{};
        copyRect.left = (std::max)(0L, static_cast<LONG>(last3dViewport_.X));
        copyRect.top = (std::max)(0L, static_cast<LONG>(last3dViewport_.Y));
        copyRect.right = (std::min)(static_cast<LONG>(backBufferWidth_),
                                    static_cast<LONG>(last3dViewport_.X + vpW));
        copyRect.bottom = (std::min)(static_cast<LONG>(backBufferHeight_),
                                     static_cast<LONG>(last3dViewport_.Y + vpH));
        if (copyRect.right > copyRect.left && copyRect.bottom > copyRect.top) {
            if (SUCCEEDED(device_->StretchRect(smaaHistorySurf_[currHist], &copyRect,
                                               mainBackBuffer_, &copyRect, D3DTEXF_NONE))) {
                smaaRanThisFrame_ = true;
            }
        }
    }

    if (startedScene && sceneOk) {
        device_->EndScene();
    }

    // Surgically restore all modified states.
    device_->SetRenderTarget(0u, savedRt);
    device_->SetDepthStencilSurface(savedDs);
    if (savedRt) savedRt->Release();
    if (savedDs) savedDs->Release();

    if (hasSavedVp) {
        device_->SetViewport(&savedVp);
    }

    for (std::size_t i = 0; i < kSavedRsCount; ++i) {
        device_->SetRenderState(kSavedRs[i], savedRs[i]);
    }
    for (DWORD s = 0; s < 3u; ++s) {
        device_->SetTexture(s, savedTex[s]);
        if (savedTex[s]) savedTex[s]->Release();
        for (std::size_t i = 0; i < kSavedSampCount; ++i) {
            device_->SetSamplerState(s, kSavedSamp[i], savedSamp[s][i]);
        }
    }

    if (hasSavedVb0) {
        device_->SetStreamSource(0u, savedVb0, savedVb0Offset, savedVb0Stride);
    }
    if (savedVb0) savedVb0->Release();

    if (hasSavedVsC0) {
        device_->SetVertexShaderConstantF(0u, savedVsC0, 1u);
    }
    if (hasSavedPsC0_6) {
        device_->SetPixelShaderConstantF(0u, savedPsC0_6, 7u);
    }

    device_->SetVertexShader(savedVs);
    device_->SetPixelShader(savedPs);
    if (savedVs) savedVs->Release();
    if (savedPs) savedPs->Release();

    if (hasSavedFvf && savedFvf != 0u) {
        device_->SetFVF(savedFvf);
    } else {
        device_->SetVertexDeclaration(savedDecl);
    }
    if (savedDecl) savedDecl->Release();
}

HRESULT STDMETHODCALLTYPE D3D9DeviceWrapper::GetDirect3D(void** ppD3D8) {
    if (!ppD3D8) return D3DERR_INVALIDCALL;
    if (!api_) {
        *ppD3D8 = nullptr;
        return D3DERR_INVALIDCALL;
    }
    api_->AddRef();
    *ppD3D8 = api_;
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE D3D9SurfaceWrapper::QueryInterface(REFIID riid, void** ppvObj) {
    if (!ppvObj) return E_POINTER;
    if (IsEqualGUID(riid, IID_IUnknown) || IsEqualGUID(riid, kIID_IDirect3DSurface8)) {
        *ppvObj = this;
        AddRef();
        return S_OK;
    }
    *ppvObj = nullptr;
    return E_NOINTERFACE;
}

HRESULT STDMETHODCALLTYPE D3D9SurfaceWrapper::GetDevice(void** ppDevice) {
    if (!ppDevice || !device_) return D3DERR_INVALIDCALL;
    device_->AddRef();
    *ppDevice = device_;
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE D3D9SurfaceWrapper::GetContainer(REFIID riid, void** ppContainer) {
    if (!ppContainer) return D3DERR_INVALIDCALL;
    *ppContainer = nullptr;
    if (IsEqualGUID(riid, kIID_IDirect3DTexture8)) {
        IDirect3DTexture9* tex9 = nullptr;
        const HRESULT hr = surface_->GetContainer(__uuidof(IDirect3DTexture9), reinterpret_cast<void**>(&tex9));
        if (SUCCEEDED(hr) && tex9) {
            *ppContainer = new D3D9TextureWrapper(device_, tex9);
        }
        return hr;
    }
    return E_NOINTERFACE;
}

HRESULT STDMETHODCALLTYPE D3D9TextureWrapper::GetDevice(void** ppDevice) {
    if (!ppDevice || !device_) return D3DERR_INVALIDCALL;
    device_->AddRef();
    *ppDevice = device_;
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE D3D9VertexBufferWrapper::GetDevice(void** ppDevice) {
    if (!ppDevice || !device_) return D3DERR_INVALIDCALL;
    device_->AddRef();
    *ppDevice = device_;
    return D3D_OK;
}

HRESULT STDMETHODCALLTYPE D3D9IndexBufferWrapper::GetDevice(void** ppDevice) {
    if (!ppDevice || !device_) return D3DERR_INVALIDCALL;
    device_->AddRef();
    *ppDevice = device_;
    return D3D_OK;
}

} // namespace

void* WINAPI dxg_create_d3d9() {
    IDirect3D9* d3d9 = Direct3DCreate9(D3D_SDK_VERSION);
    if (!d3d9) return nullptr;
    return new D3D9ApiWrapper(d3d9);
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
