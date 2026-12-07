#pragma once

// Portable D3D8/D3D9 ABI types, enums, and constants for cross-platform rend_vk.
// On Windows (_WIN32), delegates directly to <windows.h> and <d3d9.h>.
// On Linux / macOS (#ifndef _WIN32), provides exact fixed-width ABI definitions
// needed by dxg_vk_backend.cpp with zero Windows SDK dependency.

#ifdef _WIN32

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <d3d9.h>

#else // !_WIN32

#include <cstddef>
#include <cstdint>
#include <cstring>

// Calling convention macros (no-ops on non-Windows)
#ifndef WINAPI
#define WINAPI
#endif
#ifndef STDMETHODCALLTYPE
#define STDMETHODCALLTYPE
#endif
#ifndef CALLBACK
#define CALLBACK
#endif

// Fundamental Win32 fixed-width types (exact 32-bit Win32 ABI sizes on LP64)
using BYTE    = std::uint8_t;
using WORD    = std::uint16_t;
using DWORD   = std::uint32_t;
using UINT    = std::uint32_t;
using INT     = std::int32_t;
using LONG    = std::int32_t;
using ULONG   = std::uint32_t;
using BOOL    = std::int32_t;
using HRESULT = std::int32_t;
using HANDLE  = void*;
using HWND    = void*;
using HINSTANCE = void*;
using HMODULE = void*;
using HMONITOR = void*;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

// HRESULT status codes
constexpr HRESULT S_OK           = static_cast<HRESULT>(0x00000000);
constexpr HRESULT S_FALSE        = static_cast<HRESULT>(0x00000001);
constexpr HRESULT E_NOTIMPL      = static_cast<HRESULT>(0x80004001);
constexpr HRESULT E_NOINTERFACE  = static_cast<HRESULT>(0x80004002);
constexpr HRESULT E_POINTER      = static_cast<HRESULT>(0x80004003);
constexpr HRESULT E_FAIL         = static_cast<HRESULT>(0x80004005);
constexpr HRESULT E_OUTOFMEMORY  = static_cast<HRESULT>(0x8007000E);
constexpr HRESULT E_INVALIDARG   = static_cast<HRESULT>(0x80070057);

#ifndef SUCCEEDED
#define SUCCEEDED(hr) (static_cast<HRESULT>(hr) >= 0)
#endif
#ifndef FAILED
#define FAILED(hr) (static_cast<HRESULT>(hr) < 0)
#endif

#ifndef MAKEFOURCC
#define MAKEFOURCC(ch0, ch1, ch2, ch3)                                    \
    ((static_cast<DWORD>(static_cast<BYTE>(ch0))) |                       \
     (static_cast<DWORD>(static_cast<BYTE>(ch1)) << 8) |                  \
     (static_cast<DWORD>(static_cast<BYTE>(ch2)) << 16) |                 \
     (static_cast<DWORD>(static_cast<BYTE>(ch3)) << 24))
#endif

// Win32 basic structs
struct GUID {
    std::uint32_t Data1;
    std::uint16_t Data2;
    std::uint16_t Data3;
    std::uint8_t  Data4[8];
};
using REFGUID = const GUID&;
using REFIID  = const GUID&;

constexpr GUID IID_IUnknown = {
    0x00000000u, 0x0000u, 0x0000u, {0xC0u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x46u}
};

inline bool IsEqualGUID(REFGUID a, REFGUID b) {
    return std::memcmp(&a, &b, sizeof(GUID)) == 0;
}

union LARGE_INTEGER {
    struct {
        DWORD LowPart;
        LONG  HighPart;
    };
    std::int64_t QuadPart;
};

struct LUID {
    DWORD LowPart;
    LONG  HighPart;
};

struct POINT {
    LONG x;
    LONG y;
};

struct RECT {
    LONG left;
    LONG top;
    LONG right;
    LONG bottom;
};

struct PALETTEENTRY {
    BYTE peRed;
    BYTE peGreen;
    BYTE peBlue;
    BYTE peFlags;
};

struct RGNDATAHEADER {
    DWORD dwSize;
    DWORD iType;
    DWORD nCount;
    DWORD nRgnSize;
    RECT  rcBound;
};

struct RGNDATA {
    RGNDATAHEADER rdh;
    char          Buffer[1];
};

struct IUnknown {
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) = 0;
    virtual ULONG   STDMETHODCALLTYPE AddRef() = 0;
    virtual ULONG   STDMETHODCALLTYPE Release() = 0;
};

// ---------------------------------------------------------------------------
// D3D8 / D3D9 Error Codes
// ---------------------------------------------------------------------------
constexpr HRESULT D3D_OK                 = S_OK;
constexpr HRESULT D3DERR_OUTOFVIDEOMEMORY = static_cast<HRESULT>(0x8876017C);
constexpr HRESULT D3DERR_NOTFOUND        = static_cast<HRESULT>(0x88760866);
constexpr HRESULT D3DERR_NOTAVAILABLE    = static_cast<HRESULT>(0x8876086A);
constexpr HRESULT D3DERR_INVALIDCALL     = static_cast<HRESULT>(0x8876086C);
constexpr HRESULT D3DERR_DEVICELOST      = static_cast<HRESULT>(0x88760868);
constexpr HRESULT D3DERR_DEVICENOTRESET  = static_cast<HRESULT>(0x88760869);

// ---------------------------------------------------------------------------
// D3D8 / D3D9 Color & Math Structs
// ---------------------------------------------------------------------------
using D3DCOLOR = DWORD;

struct D3DVECTOR {
    float x;
    float y;
    float z;
};

struct D3DCOLORVALUE {
    float r;
    float g;
    float b;
    float a;
};

struct D3DMATRIX {
    union {
        struct {
            float _11, _12, _13, _14;
            float _21, _22, _23, _24;
            float _31, _32, _33, _34;
            float _41, _42, _43, _44;
        };
        float m[4][4];
    };
};

struct D3DRECT {
    LONG x1;
    LONG y1;
    LONG x2;
    LONG y2;
};

// ---------------------------------------------------------------------------
// D3D8 / D3D9 Enums
// ---------------------------------------------------------------------------
enum D3DFORMAT : std::uint32_t {
    D3DFMT_UNKNOWN      = 0,
    D3DFMT_R8G8B8       = 20,
    D3DFMT_A8R8G8B8     = 21,
    D3DFMT_X8R8G8B8     = 22,
    D3DFMT_R5G6B5       = 23,
    D3DFMT_X1R5G5B5     = 24,
    D3DFMT_A1R5G5B5     = 25,
    D3DFMT_A4R4G4B4     = 26,
    D3DFMT_R3G3B2       = 27,
    D3DFMT_A8           = 28,
    D3DFMT_A8R3G3B2     = 29,
    D3DFMT_X4R4G4B4     = 30,
    D3DFMT_A2B10G10R10  = 31,
    D3DFMT_A8B8G8R8     = 32,
    D3DFMT_X8B8G8R8     = 33,
    D3DFMT_G16R16       = 34,
    D3DFMT_A2R10G10B10  = 35,
    D3DFMT_A8P8         = 40,
    D3DFMT_P8           = 41,
    D3DFMT_L8           = 50,
    D3DFMT_A8L8         = 51,
    D3DFMT_A4L4         = 52,
    D3DFMT_V8U8         = 60,
    D3DFMT_L6V5U5       = 61,
    D3DFMT_X8L8V8U8     = 62,
    D3DFMT_Q8W8V8U8     = 63,
    D3DFMT_V16U16       = 64,
    D3DFMT_D16_LOCKABLE = 70,
    D3DFMT_D32          = 71,
    D3DFMT_D15S1        = 73,
    D3DFMT_D24S8        = 75,
    D3DFMT_D24X8        = 77,
    D3DFMT_D24X4S4      = 79,
    D3DFMT_D16          = 80,
    D3DFMT_VERTEXDATA   = 100,
    D3DFMT_INDEX16      = 101,
    D3DFMT_INDEX32      = 102,
    D3DFMT_DXT1         = MAKEFOURCC('D', 'X', 'T', '1'),
    D3DFMT_DXT2         = MAKEFOURCC('D', 'X', 'T', '2'),
    D3DFMT_DXT3         = MAKEFOURCC('D', 'X', 'T', '3'),
    D3DFMT_DXT4         = MAKEFOURCC('D', 'X', 'T', '4'),
    D3DFMT_DXT5         = MAKEFOURCC('D', 'X', 'T', '5'),
};

enum D3DPOOL : std::uint32_t {
    D3DPOOL_DEFAULT   = 0,
    D3DPOOL_MANAGED   = 1,
    D3DPOOL_SYSTEMMEM = 2,
    D3DPOOL_SCRATCH   = 3,
};

enum D3DRESOURCETYPE : std::uint32_t {
    D3DRTYPE_SURFACE       = 1,
    D3DRTYPE_VOLUME        = 2,
    D3DRTYPE_TEXTURE       = 3,
    D3DRTYPE_VOLUMETEXTURE = 4,
    D3DRTYPE_CUBETEXTURE   = 5,
    D3DRTYPE_VERTEXBUFFER  = 6,
    D3DRTYPE_INDEXBUFFER   = 7,
};

enum D3DDEVTYPE : std::uint32_t {
    D3DDEVTYPE_HAL = 1,
    D3DDEVTYPE_REF = 2,
    D3DDEVTYPE_SW  = 3,
};

enum D3DMULTISAMPLE_TYPE : std::uint32_t {
    D3DMULTISAMPLE_NONE       = 0,
    D3DMULTISAMPLE_NONMASKABLE = 1,
    D3DMULTISAMPLE_2_SAMPLES  = 2,
    D3DMULTISAMPLE_4_SAMPLES  = 4,
    D3DMULTISAMPLE_8_SAMPLES  = 8,
};

enum D3DSWAPEFFECT : std::uint32_t {
    D3DSWAPEFFECT_DISCARD    = 1,
    D3DSWAPEFFECT_FLIP       = 2,
    D3DSWAPEFFECT_COPY       = 3,
    D3DSWAPEFFECT_COPY_VSYNC = 4,
};

enum D3DBACKBUFFER_TYPE : std::uint32_t {
    D3DBACKBUFFER_TYPE_MONO  = 0,
    D3DBACKBUFFER_TYPE_LEFT  = 1,
    D3DBACKBUFFER_TYPE_RIGHT = 2,
};

enum D3DPRIMITIVETYPE : std::uint32_t {
    D3DPT_POINTLIST     = 1,
    D3DPT_LINELIST      = 2,
    D3DPT_LINESTRIP     = 3,
    D3DPT_TRIANGLELIST  = 4,
    D3DPT_TRIANGLESTRIP = 5,
    D3DPT_TRIANGLEFAN   = 6,
};

enum D3DSTATEBLOCKTYPE : std::uint32_t {
    D3DSBT_ALL         = 1,
    D3DSBT_PIXELSTATE  = 2,
    D3DSBT_VERTEXSTATE = 3,
};

enum D3DTRANSFORMSTATETYPE : std::uint32_t {
    D3DTS_VIEW        = 2,
    D3DTS_PROJECTION  = 3,
    D3DTS_TEXTURE0    = 16,
    D3DTS_TEXTURE1    = 17,
    D3DTS_TEXTURE2    = 18,
    D3DTS_TEXTURE3    = 19,
    D3DTS_TEXTURE4    = 20,
    D3DTS_TEXTURE5    = 21,
    D3DTS_TEXTURE6    = 22,
    D3DTS_TEXTURE7    = 23,
    D3DTS_WORLD       = 256,
};

enum D3DLIGHTTYPE : std::uint32_t {
    D3DLIGHT_POINT       = 1,
    D3DLIGHT_SPOT        = 2,
    D3DLIGHT_DIRECTIONAL = 3,
};

enum D3DRENDERSTATETYPE : std::uint32_t {
    D3DRS_ZENABLE          = 7,
    D3DRS_FILLMODE         = 8,
    D3DRS_SHADEMODE        = 9,
    D3DRS_ZWRITEENABLE     = 14,
    D3DRS_ALPHATESTENABLE  = 15,
    D3DRS_SRCBLEND         = 19,
    D3DRS_DESTBLEND        = 20,
    D3DRS_CULLMODE         = 22,
    D3DRS_ZFUNC            = 23,
    D3DRS_ALPHAREF         = 24,
    D3DRS_ALPHAFUNC        = 25,
    D3DRS_DITHERENABLE     = 26,
    D3DRS_ALPHABLENDENABLE = 27,
    D3DRS_FOGENABLE        = 28,
    D3DRS_SPECULARENABLE   = 29,
    D3DRS_FOGCOLOR         = 34,
    D3DRS_FOGTABLEMODE     = 35,
    D3DRS_FOGSTART         = 36,
    D3DRS_FOGEND           = 37,
    D3DRS_FOGDENSITY       = 38,
    D3DRS_ZBIAS            = 47,
    D3DRS_RANGEFOGENABLE   = 48,
    D3DRS_STENCILENABLE    = 52,
    D3DRS_STENCILFAIL      = 53,
    D3DRS_STENCILZFAIL     = 54,
    D3DRS_STENCILPASS      = 55,
    D3DRS_STENCILFUNC      = 56,
    D3DRS_STENCILREF       = 57,
    D3DRS_STENCILMASK      = 58,
    D3DRS_STENCILWRITEMASK = 59,
    D3DRS_TEXTUREFACTOR    = 60,
    D3DRS_CLIPPING         = 136,
    D3DRS_LIGHTING         = 137,
    D3DRS_AMBIENT          = 139,
    D3DRS_FOGVERTEXMODE    = 140,
    D3DRS_COLORVERTEX      = 141,
    D3DRS_LOCALVIEWER      = 142,
    D3DRS_NORMALIZENORMALS = 143,
    D3DRS_COLORWRITEENABLE = 168,
    D3DRS_BLENDOP          = 171,
};

enum D3DTEXTURESTAGESTATETYPE : std::uint32_t {
    D3DTSS_COLOROP               = 1,
    D3DTSS_COLORARG1             = 2,
    D3DTSS_COLORARG2             = 3,
    D3DTSS_ALPHAOP               = 4,
    D3DTSS_ALPHAARG1             = 5,
    D3DTSS_ALPHAARG2             = 6,
    D3DTSS_BUMPENVMAT00          = 7,
    D3DTSS_BUMPENVMAT01          = 8,
    D3DTSS_BUMPENVMAT10          = 9,
    D3DTSS_BUMPENVMAT11          = 10,
    D3DTSS_TEXCOORDINDEX         = 11,
    D3DTSS_BUMPENVLSCALE         = 22,
    D3DTSS_BUMPENVLOFFSET        = 23,
    D3DTSS_TEXTURETRANSFORMFLAGS = 24,
    D3DTSS_COLORARG0             = 26,
    D3DTSS_ALPHAARG0             = 27,
    D3DTSS_RESULTARG             = 28,
};

enum D3DTEXTUREOP : std::uint32_t {
    D3DTOP_DISABLE                   = 1,
    D3DTOP_SELECTARG1                = 2,
    D3DTOP_SELECTARG2                = 3,
    D3DTOP_MODULATE                  = 4,
    D3DTOP_MODULATE2X                = 5,
    D3DTOP_MODULATE4X                = 6,
    D3DTOP_ADD                       = 7,
    D3DTOP_ADDSIGNED                 = 8,
    D3DTOP_ADDSIGNED2X               = 9,
    D3DTOP_SUBTRACT                  = 10,
    D3DTOP_ADDSMOOTH                 = 11,
    D3DTOP_BLENDDIFFUSEALPHA         = 12,
    D3DTOP_BLENDTEXTUREALPHA         = 13,
    D3DTOP_BLENDFACTORALPHA          = 14,
    D3DTOP_BLENDTEXTUREALPHAPM       = 15,
    D3DTOP_BLENDCURRENTALPHA         = 16,
    D3DTOP_PREMODULATE               = 17,
    D3DTOP_MODULATEALPHA_ADDCOLOR    = 18,
    D3DTOP_MODULATECOLOR_ADDALPHA    = 19,
    D3DTOP_MODULATEINVALPHA_ADDCOLOR = 20,
    D3DTOP_MODULATEINVCOLOR_ADDALPHA = 21,
    D3DTOP_BUMPENVMAP                = 22,
    D3DTOP_BUMPENVMAPLUMINANCE       = 23,
    D3DTOP_DOTPRODUCT3               = 24,
    D3DTOP_MULTIPLYADD               = 25,
    D3DTOP_LERP                      = 26,
};

enum D3DBLEND : std::uint32_t {
    D3DBLEND_ZERO            = 1,
    D3DBLEND_ONE             = 2,
    D3DBLEND_SRCCOLOR        = 3,
    D3DBLEND_INVSRCCOLOR     = 4,
    D3DBLEND_SRCALPHA        = 5,
    D3DBLEND_INVSRCALPHA     = 6,
    D3DBLEND_DESTALPHA       = 7,
    D3DBLEND_INVDESTALPHA    = 8,
    D3DBLEND_DESTCOLOR       = 9,
    D3DBLEND_INVDESTCOLOR    = 10,
    D3DBLEND_SRCALPHASAT     = 11,
    D3DBLEND_BOTHSRCALPHA    = 12,
    D3DBLEND_BOTHINVSRCALPHA = 13,
    D3DBLEND_BLENDFACTOR     = 14,
    D3DBLEND_INVBLENDFACTOR  = 15,
};

enum D3DBLENDOP : std::uint32_t {
    D3DBLENDOP_ADD         = 1,
    D3DBLENDOP_SUBTRACT    = 2,
    D3DBLENDOP_REVSUBTRACT = 3,
    D3DBLENDOP_MIN         = 4,
    D3DBLENDOP_MAX         = 5,
};

enum D3DCMPFUNC : std::uint32_t {
    D3DCMP_NEVER        = 1,
    D3DCMP_LESS         = 2,
    D3DCMP_EQUAL        = 3,
    D3DCMP_LESSEQUAL    = 4,
    D3DCMP_GREATER      = 5,
    D3DCMP_NOTEQUAL     = 6,
    D3DCMP_GREATEREQUAL = 7,
    D3DCMP_ALWAYS       = 8,
};

enum D3DSTENCILOP : std::uint32_t {
    D3DSTENCILOP_KEEP    = 1,
    D3DSTENCILOP_ZERO    = 2,
    D3DSTENCILOP_REPLACE = 3,
    D3DSTENCILOP_INCRSAT = 4,
    D3DSTENCILOP_DECRSAT = 5,
    D3DSTENCILOP_INVERT  = 6,
    D3DSTENCILOP_INCR    = 7,
    D3DSTENCILOP_DECR    = 8,
};

enum D3DCULL : std::uint32_t {
    D3DCULL_NONE = 1,
    D3DCULL_CW   = 2,
    D3DCULL_CCW  = 3,
};

enum D3DFILLMODE : std::uint32_t {
    D3DFILL_POINT     = 1,
    D3DFILL_WIREFRAME = 2,
    D3DFILL_SOLID     = 3,
};

enum D3DTEXTUREADDRESS : std::uint32_t {
    D3DTADDRESS_WRAP       = 1,
    D3DTADDRESS_MIRROR     = 2,
    D3DTADDRESS_CLAMP      = 3,
    D3DTADDRESS_BORDER     = 4,
    D3DTADDRESS_MIRRORONCE = 5,
};

enum D3DTEXTUREFILTERTYPE : std::uint32_t {
    D3DTEXF_NONE            = 0,
    D3DTEXF_POINT           = 1,
    D3DTEXF_LINEAR          = 2,
    D3DTEXF_ANISOTROPIC     = 3,
    D3DTEXF_PYRAMIDALQUAD   = 6,
    D3DTEXF_GAUSSIANQUAD    = 7,
};

enum D3DZBUFFERTYPE : std::uint32_t {
    D3DZB_FALSE = 0,
    D3DZB_TRUE  = 1,
    D3DZB_USEW  = 2,
};

enum D3DFOGMODE : std::uint32_t {
    D3DFOG_NONE   = 0,
    D3DFOG_EXP    = 1,
    D3DFOG_EXP2   = 2,
    D3DFOG_LINEAR = 3,
};

// ---------------------------------------------------------------------------
// D3D8 / D3D9 Flags & Constants
// ---------------------------------------------------------------------------
constexpr DWORD D3DUSAGE_RENDERTARGET = 0x00000001u;
constexpr DWORD D3DUSAGE_DEPTHSTENCIL = 0x00000002u;
constexpr DWORD D3DUSAGE_WRITEONLY    = 0x00000008u;
constexpr DWORD D3DUSAGE_DYNAMIC      = 0x00000200u;

constexpr DWORD D3DLOCK_READONLY      = 0x00000010u;
constexpr DWORD D3DLOCK_DISCARD       = 0x00002000u;
constexpr DWORD D3DLOCK_NOOVERWRITE   = 0x00001000u;

constexpr DWORD D3DCLEAR_TARGET       = 0x00000001u;
constexpr DWORD D3DCLEAR_ZBUFFER      = 0x00000002u;
constexpr DWORD D3DCLEAR_STENCIL      = 0x00000004u;

constexpr DWORD D3DPRESENT_INTERVAL_DEFAULT   = 0x00000000u;
constexpr DWORD D3DPRESENT_INTERVAL_ONE       = 0x00000001u;
constexpr DWORD D3DPRESENT_INTERVAL_IMMEDIATE = 0x80000000u;

constexpr DWORD D3DCREATE_HARDWARE_VERTEXPROCESSING = 0x00000040u;

// FVF flags
constexpr DWORD D3DFVF_POSITION_MASK  = 0x0000400Eu;
constexpr DWORD D3DFVF_XYZ            = 0x00000002u;
constexpr DWORD D3DFVF_XYZRHW         = 0x00000004u;
constexpr DWORD D3DFVF_XYZB1          = 0x00000006u;
constexpr DWORD D3DFVF_XYZB2          = 0x00000008u;
constexpr DWORD D3DFVF_XYZB3          = 0x0000000Au;
constexpr DWORD D3DFVF_XYZB4          = 0x0000000Cu;
constexpr DWORD D3DFVF_XYZB5          = 0x0000000Eu;
constexpr DWORD D3DFVF_NORMAL         = 0x00000010u;
constexpr DWORD D3DFVF_PSIZE          = 0x00000020u;
constexpr DWORD D3DFVF_DIFFUSE        = 0x00000040u;
constexpr DWORD D3DFVF_SPECULAR       = 0x00000080u;
constexpr DWORD D3DFVF_TEXCOUNT_MASK  = 0x00000F00u;
constexpr DWORD D3DFVF_TEXCOUNT_SHIFT = 8u;
constexpr DWORD D3DFVF_TEX0           = 0x00000000u;
constexpr DWORD D3DFVF_TEX1           = 0x00000100u;

// Texture argument constants
constexpr DWORD D3DTA_SELECTMASK      = 0x0000000Fu;
constexpr DWORD D3DTA_DIFFUSE         = 0x00000000u;
constexpr DWORD D3DTA_CURRENT         = 0x00000001u;
constexpr DWORD D3DTA_TEXTURE         = 0x00000002u;
constexpr DWORD D3DTA_TFACTOR         = 0x00000003u;
constexpr DWORD D3DTA_SPECULAR        = 0x00000004u;
constexpr DWORD D3DTA_COMPLEMENT      = 0x00000010u;
constexpr DWORD D3DTA_ALPHAREPLICATE  = 0x00000020u;

// Shader token constants
constexpr DWORD D3DSIO_COMMENT        = 0x0000FFFEu;
constexpr DWORD D3DSP_REGNUM_MASK     = 0x000007FFu;
constexpr DWORD D3DSP_REGTYPE_SHIFT   = 28u;
constexpr DWORD D3DSP_REGTYPE_MASK    = 0x70000000u;
constexpr DWORD D3DSPR_CONST          = 2u;
constexpr DWORD D3DSPR_TEXCRDOUT      = 6u;

// Caps bitfields
constexpr DWORD D3DCAPS_READ_SCANLINE                = 0x00020000u;
constexpr DWORD D3DCAPS2_FULLSCREENGAMMA             = 0x00020000u;
constexpr DWORD D3DCAPS2_DYNAMICTEXTURES             = 0x20000000u;
constexpr DWORD D3DCURSORCAPS_COLOR                  = 0x00000001u;

constexpr DWORD D3DDEVCAPS_EXECUTESYSTEMMEMORY       = 0x00000010u;
constexpr DWORD D3DDEVCAPS_EXECUTEVIDEOMEMORY        = 0x00000020u;
constexpr DWORD D3DDEVCAPS_TLVERTEXSYSTEMMEMORY      = 0x00000040u;
constexpr DWORD D3DDEVCAPS_TLVERTEXVIDEOMEMORY       = 0x00000080u;
constexpr DWORD D3DDEVCAPS_TEXTUREVIDEOMEMORY        = 0x00000200u;
constexpr DWORD D3DDEVCAPS_DRAWPRIMTLVERTEX          = 0x00000400u;
constexpr DWORD D3DDEVCAPS_CANRENDERAFTERFLIP        = 0x00000800u;
constexpr DWORD D3DDEVCAPS_HWTRANSFORMANDLIGHT       = 0x00010000u;
constexpr DWORD D3DDEVCAPS_HWRASTERIZATION           = 0x00080000u;
constexpr DWORD D3DDEVCAPS_PUREDEVICE                = 0x00100000u;

constexpr DWORD D3DPMISCCAPS_MASKZ                   = 0x00000002u;
constexpr DWORD D3DPMISCCAPS_CULLNONE                = 0x00000010u;
constexpr DWORD D3DPMISCCAPS_CULLCW                  = 0x00000020u;
constexpr DWORD D3DPMISCCAPS_CULLCCW                 = 0x00000040u;
constexpr DWORD D3DPMISCCAPS_COLORWRITEENABLE        = 0x00000080u;
constexpr DWORD D3DPMISCCAPS_BLENDOP                 = 0x00000800u;

constexpr DWORD D3DPRASTERCAPS_DITHER                = 0x00000001u;
constexpr DWORD D3DPRASTERCAPS_ZTEST                 = 0x00000010u;
constexpr DWORD D3DPRASTERCAPS_FOGVERTEX             = 0x00000080u;
constexpr DWORD D3DPRASTERCAPS_FOGTABLE              = 0x00000100u;
constexpr DWORD D3DPRASTERCAPS_MIPMAPLODBIAS         = 0x00002000u;
constexpr DWORD D3DPRASTERCAPS_FOGRANGE              = 0x00010000u;
constexpr DWORD D3DPRASTERCAPS_ANISOTROPY            = 0x00020000u;
constexpr DWORD D3DPRASTERCAPS_WFOG                  = 0x00100000u;
constexpr DWORD D3DPRASTERCAPS_ZFOG                  = 0x00200000u;
constexpr DWORD D3DPRASTERCAPS_DEPTHBIAS             = 0x04000000u;

constexpr DWORD D3DPSHADECAPS_COLORGOURAUDRGB        = 0x00000008u;
constexpr DWORD D3DPSHADECAPS_SPECULARGOURAUDRGB     = 0x00000200u;
constexpr DWORD D3DPSHADECAPS_ALPHAGOURAUDBLEND      = 0x00004000u;
constexpr DWORD D3DPSHADECAPS_FOGGOURAUD             = 0x00080000u;

constexpr DWORD D3DPTEXTURECAPS_PERSPECTIVE          = 0x00000001u;
constexpr DWORD D3DPTEXTURECAPS_ALPHA                = 0x00000004u;
constexpr DWORD D3DPTEXTURECAPS_CUBEMAP              = 0x00000800u;
constexpr DWORD D3DPTEXTURECAPS_MIPMAP               = 0x00004000u;

constexpr DWORD D3DPTFILTERCAPS_MINFPOINT            = 0x00000100u;
constexpr DWORD D3DPTFILTERCAPS_MINFLINEAR           = 0x00000200u;
constexpr DWORD D3DPTFILTERCAPS_MINFANISOTROPIC      = 0x00000400u;
constexpr DWORD D3DPTFILTERCAPS_MIPFPOINT            = 0x00010000u;
constexpr DWORD D3DPTFILTERCAPS_MIPFLINEAR           = 0x00020000u;
constexpr DWORD D3DPTFILTERCAPS_MAGFPOINT            = 0x01000000u;
constexpr DWORD D3DPTFILTERCAPS_MAGFLINEAR           = 0x02000000u;
constexpr DWORD D3DPTFILTERCAPS_MAGFANISOTROPIC      = 0x04000000u;

constexpr DWORD D3DPTADDRESSCAPS_WRAP                = 0x00000001u;
constexpr DWORD D3DPTADDRESSCAPS_MIRROR              = 0x00000002u;
constexpr DWORD D3DPTADDRESSCAPS_CLAMP               = 0x00000004u;
constexpr DWORD D3DPTADDRESSCAPS_BORDER              = 0x00000008u;
constexpr DWORD D3DPTADDRESSCAPS_INDEPENDENTUV       = 0x00000010u;

constexpr DWORD D3DLINECAPS_TEXTURE                  = 0x00000001u;
constexpr DWORD D3DLINECAPS_ZTEST                    = 0x00000002u;
constexpr DWORD D3DLINECAPS_BLEND                    = 0x00000004u;
constexpr DWORD D3DLINECAPS_ALPHACMP                 = 0x00000008u;
constexpr DWORD D3DLINECAPS_FOG                      = 0x00000010u;

constexpr DWORD D3DSTENCILCAPS_KEEP                  = 0x00000001u;
constexpr DWORD D3DSTENCILCAPS_ZERO                  = 0x00000002u;
constexpr DWORD D3DSTENCILCAPS_REPLACE               = 0x00000004u;
constexpr DWORD D3DSTENCILCAPS_INCRSAT               = 0x00000008u;
constexpr DWORD D3DSTENCILCAPS_DECRSAT               = 0x00000010u;
constexpr DWORD D3DSTENCILCAPS_INVERT                = 0x00000020u;
constexpr DWORD D3DSTENCILCAPS_INCR                  = 0x00000040u;
constexpr DWORD D3DSTENCILCAPS_DECR                  = 0x00000080u;

constexpr DWORD D3DFVFCAPS_DONOTSTRIPELEMENTS        = 0x00080000u;

constexpr DWORD D3DTEXOPCAPS_DISABLE                 = 0x00000001u;
constexpr DWORD D3DTEXOPCAPS_SELECTARG1              = 0x00000002u;
constexpr DWORD D3DTEXOPCAPS_SELECTARG2              = 0x00000004u;
constexpr DWORD D3DTEXOPCAPS_MODULATE                = 0x00000008u;
constexpr DWORD D3DTEXOPCAPS_MODULATE2X              = 0x00000010u;
constexpr DWORD D3DTEXOPCAPS_MODULATE4X              = 0x00000020u;
constexpr DWORD D3DTEXOPCAPS_ADD                     = 0x00000040u;
constexpr DWORD D3DTEXOPCAPS_ADDSIGNED               = 0x00000080u;
constexpr DWORD D3DTEXOPCAPS_SUBTRACT                = 0x00000200u;
constexpr DWORD D3DTEXOPCAPS_BLENDDIFFUSEALPHA       = 0x00000800u;
constexpr DWORD D3DTEXOPCAPS_BLENDTEXTUREALPHA       = 0x00001000u;
constexpr DWORD D3DTEXOPCAPS_BLENDFACTORALPHA        = 0x00002000u;
constexpr DWORD D3DTEXOPCAPS_BLENDCURRENTALPHA       = 0x00008000u;
constexpr DWORD D3DTEXOPCAPS_MODULATEALPHA_ADDCOLOR  = 0x00020000u;
constexpr DWORD D3DTEXOPCAPS_BUMPENVMAP              = 0x00200000u;
constexpr DWORD D3DTEXOPCAPS_BUMPENVMAPLUMINANCE     = 0x00400000u;
constexpr DWORD D3DTEXOPCAPS_LERP                    = 0x02000000u;

constexpr DWORD D3DVTXPCAPS_TEXGEN                   = 0x00000001u;
constexpr DWORD D3DVTXPCAPS_MATERIALSOURCE7          = 0x00000002u;
constexpr DWORD D3DVTXPCAPS_DIRECTIONALLIGHTS        = 0x00000008u;
constexpr DWORD D3DVTXPCAPS_POSITIONALLIGHTS         = 0x00000010u;
constexpr DWORD D3DVTXPCAPS_LOCALVIEWER              = 0x00000020u;

// ---------------------------------------------------------------------------
// D3D8 / D3D9 Structs
// ---------------------------------------------------------------------------
struct D3DMATERIAL9 {
    D3DCOLORVALUE Diffuse;
    D3DCOLORVALUE Ambient;
    D3DCOLORVALUE Specular;
    D3DCOLORVALUE Emissive;
    float         Power;
};
using D3DMATERIAL8 = D3DMATERIAL9;

struct D3DLIGHT9 {
    D3DLIGHTTYPE  Type;
    D3DCOLORVALUE Diffuse;
    D3DCOLORVALUE Specular;
    D3DCOLORVALUE Ambient;
    D3DVECTOR     Position;
    D3DVECTOR     Direction;
    float         Range;
    float         Falloff;
    float         Attenuation0;
    float         Attenuation1;
    float         Attenuation2;
    float         Theta;
    float         Phi;
};
using D3DLIGHT8 = D3DLIGHT9;

struct D3DVIEWPORT9 {
    DWORD X;
    DWORD Y;
    DWORD Width;
    DWORD Height;
    float MinZ;
    float MaxZ;
};
using D3DVIEWPORT8 = D3DVIEWPORT9;

struct D3DLOCKED_RECT {
    INT   Pitch;
    void* pBits;
};

struct D3DSURFACE_DESC {
    D3DFORMAT           Format;
    D3DRESOURCETYPE     Type;
    DWORD               Usage;
    D3DPOOL             Pool;
    D3DMULTISAMPLE_TYPE MultiSampleType;
    DWORD               MultiSampleQuality;
    UINT                Width;
    UINT                Height;
};

struct D3DVERTEXBUFFER_DESC {
    D3DFORMAT       Format;
    D3DRESOURCETYPE Type;
    DWORD           Usage;
    D3DPOOL         Pool;
    UINT            Size;
    DWORD           FVF;
};

struct D3DINDEXBUFFER_DESC {
    D3DFORMAT       Format;
    D3DRESOURCETYPE Type;
    DWORD           Usage;
    D3DPOOL         Pool;
    UINT            Size;
};

struct D3DDISPLAYMODE {
    UINT      Width;
    UINT      Height;
    UINT      RefreshRate;
    D3DFORMAT Format;
};

struct D3DPRESENT_PARAMETERS {
    UINT                BackBufferWidth;
    UINT                BackBufferHeight;
    D3DFORMAT           BackBufferFormat;
    UINT                BackBufferCount;
    D3DMULTISAMPLE_TYPE MultiSampleType;
    DWORD               MultiSampleQuality;
    D3DSWAPEFFECT       SwapEffect;
    HWND                hDeviceWindow;
    BOOL                Windowed;
    BOOL                EnableAutoDepthStencil;
    D3DFORMAT           AutoDepthStencilFormat;
    DWORD               Flags;
    UINT                FullScreen_RefreshRateInHz;
    UINT                PresentationInterval;
};

struct D3DDEVICE_CREATION_PARAMETERS {
    UINT       AdapterOrdinal;
    D3DDEVTYPE DeviceType;
    HWND       hFocusWindow;
    DWORD      BehaviorFlags;
};

struct D3DRASTER_STATUS {
    BOOL InVBlank;
    UINT ScanLine;
};

struct D3DGAMMARAMP {
    WORD red[256];
    WORD green[256];
    WORD blue[256];
};

struct D3DCLIPSTATUS9 {
    DWORD ClipUnion;
    DWORD ClipIntersection;
};

struct D3DRECTPATCH_INFO {
    UINT  StartVertexOffsetWidth;
    UINT  StartVertexOffsetHeight;
    UINT  Width;
    UINT  Height;
    UINT  Stride;
    DWORD Basis;
    DWORD Degree;
};

struct D3DTRIPATCH_INFO {
    UINT  StartVertexOffset;
    UINT  NumVertices;
    DWORD Basis;
    DWORD Degree;
};

#pragma pack(push, 4)
struct D3DADAPTER_IDENTIFIER8 {
    char          Driver[512];
    char          Description[512];
    LARGE_INTEGER DriverVersion;
    DWORD         VendorId;
    DWORD         DeviceId;
    DWORD         SubSysId;
    DWORD         Revision;
    GUID          DeviceIdentifier;
    DWORD         WHQLLevel;
};
#pragma pack(pop)

struct D3DCAPS8 {
    D3DDEVTYPE DeviceType;
    UINT       AdapterOrdinal;
    DWORD      Caps;
    DWORD      Caps2;
    DWORD      Caps3;
    DWORD      PresentationIntervals;
    DWORD      CursorCaps;
    DWORD      DevCaps;
    DWORD      PrimitiveMiscCaps;
    DWORD      RasterCaps;
    DWORD      ZCmpCaps;
    DWORD      SrcBlendCaps;
    DWORD      DestBlendCaps;
    DWORD      AlphaCmpCaps;
    DWORD      ShadeCaps;
    DWORD      TextureCaps;
    DWORD      TextureFilterCaps;
    DWORD      CubeTextureFilterCaps;
    DWORD      VolumeTextureFilterCaps;
    DWORD      TextureAddressCaps;
    DWORD      VolumeTextureAddressCaps;
    DWORD      LineCaps;
    DWORD      MaxTextureWidth;
    DWORD      MaxTextureHeight;
    DWORD      MaxVolumeExtent;
    DWORD      MaxTextureRepeat;
    DWORD      MaxTextureAspectRatio;
    DWORD      MaxAnisotropy;
    float      MaxVertexW;
    float      GuardBandLeft;
    float      GuardBandTop;
    float      GuardBandRight;
    float      GuardBandBottom;
    float      ExtentsAdjust;
    DWORD      StencilCaps;
    DWORD      FVFCaps;
    DWORD      TextureOpCaps;
    DWORD      MaxTextureBlendStages;
    DWORD      MaxSimultaneousTextures;
    DWORD      VertexProcessingCaps;
    DWORD      MaxActiveLights;
    DWORD      MaxUserClipPlanes;
    DWORD      MaxVertexBlendMatrices;
    DWORD      MaxVertexBlendMatrixIndex;
    float      MaxPointSize;
    DWORD      MaxPrimitiveCount;
    DWORD      MaxVertexIndex;
    DWORD      MaxStreams;
    DWORD      MaxStreamStride;
    DWORD      VertexShaderVersion;
    DWORD      MaxVertexShaderConst;
    DWORD      PixelShaderVersion;
    float      MaxPixelShaderValue;
};

#endif // _WIN32
