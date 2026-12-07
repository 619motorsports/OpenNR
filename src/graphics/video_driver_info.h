#pragma once

#ifdef _WIN32
#include <windows.h>
#else
#include "d3d8_portable_types.h"
#endif
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace nr::graphics {

namespace video_driver_detail {

inline void copy_str_safe(char* dst, std::size_t cap, const char* src) {
    if (!dst || cap == 0) return;
    if (!src) {
        dst[0] = '\0';
        return;
    }
    std::size_t i = 0;
    for (; i + 1 < cap && src[i] != '\0'; ++i) {
        dst[i] = src[i];
    }
    dst[i] = '\0';
}

inline char ascii_lower(char c) {
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

inline bool contains_ci(const char* haystack, const char* needle) {
    if (!haystack || !needle || !needle[0]) return false;
    for (const char* h = haystack; *h; ++h) {
        const char* p = h;
        const char* q = needle;
        while (*p && *q && ascii_lower(*p) == ascii_lower(*q)) {
            ++p;
            ++q;
        }
        if (*q == '\0') return true;
    }
    return false;
}

inline bool parse_dotted_driver_version(const char* text, LARGE_INTEGER* outVersion) {
    if (!text || !outVersion) return false;
    unsigned parts[4] = {};
    const char* p = text;
    for (int i = 0; i < 4; ++i) {
        while (*p == ' ' || *p == '\t') ++p;
        if (*p < '0' || *p > '9') return false;
        unsigned val = 0;
        while (*p >= '0' && *p <= '9') {
            val = val * 10u + static_cast<unsigned>(*p - '0');
            ++p;
        }
        parts[i] = val & 0xFFFFu;
        if (i < 3) {
            if (*p != '.') return false;
            ++p;
        }
    }
    outVersion->HighPart = static_cast<LONG>((parts[0] << 16) | parts[1]);
    outVersion->LowPart = static_cast<DWORD>((parts[2] << 16) | parts[3]);
    return outVersion->QuadPart != 0;
}

inline void extract_driver_basename(const char* raw, char* out, std::size_t cap) {
    if (!out || cap == 0) return;
    out[0] = '\0';
    if (!raw || !raw[0]) return;

    const char* base = raw;
    for (const char* p = raw; *p; ++p) {
        if (*p == '\\' || *p == '/') base = p + 1;
    }
    if (!base[0]) return;

    const bool hasDot = (std::strchr(base, '.') != nullptr);
    if (hasDot) {
        copy_str_safe(out, cap, base);
    } else {
        std::snprintf(out, cap, "%s.dll", base);
    }
}

#ifdef _WIN32
// ABI-exact subset of D3DADAPTER_IDENTIFIER9 (from d3d9types.h, #pragma pack(4), 1100 bytes on x86).
#pragma pack(push, 4)
struct D3D9AdapterIdentifierMin {
    char Driver[512];
    char Description[512];
    char DeviceName[32];
    LARGE_INTEGER DriverVersion;
    DWORD VendorId;
    DWORD DeviceId;
    DWORD SubSysId;
    DWORD Revision;
    GUID DeviceIdentifier;
    DWORD WHQLLevel;
};
#pragma pack(pop)
static_assert(offsetof(D3D9AdapterIdentifierMin, DriverVersion) == 0x420);
static_assert(offsetof(D3D9AdapterIdentifierMin, VendorId) == 0x428);
static_assert(offsetof(D3D9AdapterIdentifierMin, DeviceId) == 0x42c);
static_assert(sizeof(D3D9AdapterIdentifierMin) == 0x44c);

inline bool query_via_d3d9(const LUID* adapterLuid,
                           std::uint32_t vendorId,
                           std::uint32_t deviceId,
                           char* outDriver,
                           std::size_t driverCap,
                           char* outDescription,
                           std::size_t descCap,
                           LARGE_INTEGER* outVersion) {
    HMODULE d3d9 = ::LoadLibraryA("d3d9.dll");
    if (!d3d9) return false;

    using Direct3DCreate9ExFn = HRESULT (WINAPI*)(UINT, void**);
    using Direct3DCreate9Fn = void* (WINAPI*)(UINT);
    constexpr UINT kD3dSdkVersion = 32;

    void* obj = nullptr;
    bool isEx = false;
    auto* createEx = reinterpret_cast<Direct3DCreate9ExFn>(::GetProcAddress(d3d9, "Direct3DCreate9Ex"));
    if (createEx && SUCCEEDED(createEx(kD3dSdkVersion, &obj)) && obj) {
        isEx = true;
    } else {
        auto* create9 = reinterpret_cast<Direct3DCreate9Fn>(::GetProcAddress(d3d9, "Direct3DCreate9"));
        if (create9) obj = create9(kD3dSdkVersion);
    }
    if (!obj) {
        ::FreeLibrary(d3d9);
        return false;
    }

    auto** vtbl = *reinterpret_cast<void***>(obj);
    using ReleaseFn = ULONG (STDMETHODCALLTYPE*)(void*);
    using GetAdapterCountFn = UINT (STDMETHODCALLTYPE*)(void*);
    using GetAdapterIdentifierFn = HRESULT (STDMETHODCALLTYPE*)(void*, UINT, DWORD, D3D9AdapterIdentifierMin*);
    using GetAdapterLuidFn = HRESULT (STDMETHODCALLTYPE*)(void*, UINT, LUID*);

    auto* release = reinterpret_cast<ReleaseFn>(vtbl[2]);
    auto* getCount = reinterpret_cast<GetAdapterCountFn>(vtbl[4]);
    auto* getId = reinterpret_cast<GetAdapterIdentifierFn>(vtbl[5]);
    auto* getLuid = isEx ? reinterpret_cast<GetAdapterLuidFn>(vtbl[21]) : nullptr;

    const UINT count = getCount(obj);
    D3D9AdapterIdentifierMin matched{};
    bool found = false;
    bool exactLuidMatch = false;

    const bool hasLuid = adapterLuid && (adapterLuid->LowPart != 0 || adapterLuid->HighPart != 0);
    const bool hasPciIds = (vendorId != 0 && deviceId != 0);

    for (UINT i = 0; i < count; ++i) {
        if (hasLuid && getLuid) {
            LUID luid{};
            if (SUCCEEDED(getLuid(obj, i, &luid)) &&
                luid.LowPart == adapterLuid->LowPart &&
                luid.HighPart == adapterLuid->HighPart) {
                D3D9AdapterIdentifierMin id{};
                if (SUCCEEDED(getId(obj, i, 0, &id))) {
                    matched = id;
                    found = true;
                    exactLuidMatch = true;
                    break;
                }
            }
        }
        if (!found) {
            D3D9AdapterIdentifierMin id{};
            if (SUCCEEDED(getId(obj, i, 0, &id))) {
                if (hasPciIds && id.VendorId == vendorId && id.DeviceId == deviceId) {
                    matched = id;
                    found = true;
                    if (!hasLuid) break;
                } else if (!hasPciIds && !hasLuid && i == 0) {
                    matched = id;
                    found = true;
                    break;
                }
            }
        }
    }

    release(obj);
    ::FreeLibrary(d3d9);

    if (!found) return false;
    (void)exactLuidMatch;

    bool gotAny = false;
    if (outDriver && driverCap > 0 && matched.Driver[0] != '\0') {
        matched.Driver[sizeof(matched.Driver) - 1] = '\0';
        copy_str_safe(outDriver, driverCap, matched.Driver);
        gotAny = true;
    }
    if (outDescription && descCap > 0 && matched.Description[0] != '\0') {
        matched.Description[sizeof(matched.Description) - 1] = '\0';
        copy_str_safe(outDescription, descCap, matched.Description);
    }
    if (outVersion && matched.DriverVersion.QuadPart != 0) {
        *outVersion = matched.DriverVersion;
        gotAny = true;
    }
    return gotAny;
}

inline bool read_reg_first_string(HKEY key, const char* valueName, char* out, std::size_t cap) {
    if (!out || cap == 0) return false;
    out[0] = '\0';
    DWORD type = 0;
    char buf[1024]{};
    DWORD bytes = sizeof(buf) - 2;
    if (::RegQueryValueExA(key, valueName, nullptr, &type, reinterpret_cast<LPBYTE>(buf), &bytes) != ERROR_SUCCESS) {
        return false;
    }
    if (type != REG_SZ && type != REG_EXPAND_SZ && type != REG_MULTI_SZ) return false;
    buf[sizeof(buf) - 1] = '\0';
    if (buf[0] == '\0') return false;
    copy_str_safe(out, cap, buf);
    return out[0] != '\0';
}

inline bool query_via_display_registry(std::uint32_t vendorId,
                                       std::uint32_t deviceId,
                                       char* outDriver,
                                       std::size_t driverCap,
                                       char* outDescription,
                                       std::size_t descCap,
                                       LARGE_INTEGER* outVersion) {
    if (vendorId == 0 || deviceId == 0) return false;

    static constexpr char kDisplayClassPath[] =
        "SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e968-e325-11ce-bfc1-08002be10318}";

    HKEY classKey = nullptr;
    if (::RegOpenKeyExA(HKEY_LOCAL_MACHINE, kDisplayClassPath, 0,
                        KEY_READ | KEY_WOW64_64KEY, &classKey) != ERROR_SUCCESS) {
        return false;
    }

    char venNeedle[16]{};
    char devNeedle[16]{};
    std::snprintf(venNeedle, sizeof(venNeedle), "ven_%04x", vendorId & 0xFFFFu);
    std::snprintf(devNeedle, sizeof(devNeedle), "dev_%04x", deviceId & 0xFFFFu);

    bool gotAny = false;
    for (DWORD idx = 0; ; ++idx) {
        char subName[64]{};
        DWORD subNameLen = sizeof(subName);
        if (::RegEnumKeyExA(classKey, idx, subName, &subNameLen, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) {
            break;
        }
        if (subName[0] < '0' || subName[0] > '9') continue;

        HKEY subKey = nullptr;
        if (::RegOpenKeyExA(classKey, subName, 0, KEY_READ | KEY_WOW64_64KEY, &subKey) != ERROR_SUCCESS) {
            continue;
        }

        char matchId[256]{};
        if (read_reg_first_string(subKey, "MatchingDeviceId", matchId, sizeof(matchId)) &&
            contains_ci(matchId, venNeedle) && contains_ci(matchId, devNeedle)) {
            if (outDriver && driverCap > 0 && outDriver[0] == '\0') {
                char rawDriver[512]{};
                if (read_reg_first_string(subKey, "UserModeDriverNameWow", rawDriver, sizeof(rawDriver)) ||
                    read_reg_first_string(subKey, "UserModeDriverName", rawDriver, sizeof(rawDriver)) ||
                    read_reg_first_string(subKey, "InstalledDisplayDrivers", rawDriver, sizeof(rawDriver))) {
                    extract_driver_basename(rawDriver, outDriver, driverCap);
                    if (outDriver[0] != '\0') gotAny = true;
                }
            }
            if (outDescription && descCap > 0 && outDescription[0] == '\0') {
                read_reg_first_string(subKey, "DriverDesc", outDescription, descCap);
            }
            if (outVersion && outVersion->QuadPart == 0) {
                char verStr[128]{};
                if (read_reg_first_string(subKey, "DriverVersion", verStr, sizeof(verStr)) &&
                    parse_dotted_driver_version(verStr, outVersion)) {
                    gotAny = true;
                }
            }
            ::RegCloseKey(subKey);
            if (gotAny) break;
            continue;
        }
        ::RegCloseKey(subKey);
    }

    ::RegCloseKey(classKey);
    return gotAny;
}

// ABI-exact subset of DXGI_ADAPTER_DESC1 (from dxgi.h).
struct DxgiAdapterDesc1Min {
    WCHAR Description[128];
    UINT VendorId;
    UINT DeviceId;
    UINT SubSysId;
    UINT Revision;
    SIZE_T DedicatedVideoMemory;
    SIZE_T DedicatedSystemMemory;
    SIZE_T SharedSystemMemory;
    LUID AdapterLuid;
    UINT Flags;
};

inline bool query_via_dxgi_umd_version(const LUID* adapterLuid,
                                       std::uint32_t vendorId,
                                       std::uint32_t deviceId,
                                       char* outDescription,
                                       std::size_t descCap,
                                       LARGE_INTEGER* outVersion) {
    if (!outVersion || outVersion->QuadPart != 0) return false;

    HMODULE dxgi = ::LoadLibraryA("dxgi.dll");
    if (!dxgi) return false;

    using CreateDXGIFactory1Fn = HRESULT (WINAPI*)(REFIID, void**);
    auto* createFactory1 = reinterpret_cast<CreateDXGIFactory1Fn>(::GetProcAddress(dxgi, "CreateDXGIFactory1"));
    if (!createFactory1) {
        ::FreeLibrary(dxgi);
        return false;
    }

    static constexpr GUID kIID_IDXGIFactory1 = {
        0x770aae78, 0xf26f, 0x4dba, {0xa8, 0x29, 0x25, 0x3c, 0x83, 0xd1, 0xb3, 0x87}};
    static constexpr GUID kIID_IDXGIDevice = {
        0x54ec77fa, 0x1377, 0x44e6, {0x8c, 0x32, 0x88, 0xfd, 0x5f, 0x44, 0xc8, 0x4c}};

    void* factory = nullptr;
    if (FAILED(createFactory1(kIID_IDXGIFactory1, &factory)) || !factory) {
        ::FreeLibrary(dxgi);
        return false;
    }

    auto** fVtbl = *reinterpret_cast<void***>(factory);
    using ReleaseFn = ULONG (STDMETHODCALLTYPE*)(void*);
    using EnumAdapters1Fn = HRESULT (STDMETHODCALLTYPE*)(void*, UINT, void**);
    using CheckInterfaceSupportFn = HRESULT (STDMETHODCALLTYPE*)(void*, REFGUID, LARGE_INTEGER*);
    using GetDesc1Fn = HRESULT (STDMETHODCALLTYPE*)(void*, DxgiAdapterDesc1Min*);

    auto* fRelease = reinterpret_cast<ReleaseFn>(fVtbl[2]);
    auto* enumAdapters1 = reinterpret_cast<EnumAdapters1Fn>(fVtbl[12]);

    const bool hasLuid = adapterLuid && (adapterLuid->LowPart != 0 || adapterLuid->HighPart != 0);
    const bool hasPciIds = (vendorId != 0 && deviceId != 0);

    bool found = false;
    for (UINT i = 0; ; ++i) {
        void* adapter = nullptr;
        if (FAILED(enumAdapters1(factory, i, &adapter)) || !adapter) break;

        auto** aVtbl = *reinterpret_cast<void***>(adapter);
        auto* aRelease = reinterpret_cast<ReleaseFn>(aVtbl[2]);
        auto* checkSupport = reinterpret_cast<CheckInterfaceSupportFn>(aVtbl[9]);
        auto* getDesc1 = reinterpret_cast<GetDesc1Fn>(aVtbl[10]);

        DxgiAdapterDesc1Min desc{};
        if (SUCCEEDED(getDesc1(adapter, &desc))) {
            const bool match =
                (hasLuid && desc.AdapterLuid.LowPart == adapterLuid->LowPart &&
                 desc.AdapterLuid.HighPart == adapterLuid->HighPart) ||
                (!hasLuid && hasPciIds && desc.VendorId == vendorId && desc.DeviceId == deviceId) ||
                (!hasLuid && !hasPciIds && i == 0);
            if (match) {
                LARGE_INTEGER umdVer{};
                if (SUCCEEDED(checkSupport(adapter, kIID_IDXGIDevice, &umdVer)) && umdVer.QuadPart != 0) {
                    *outVersion = umdVer;
                    found = true;
                }
                if (outDescription && descCap > 0 && outDescription[0] == '\0') {
                    ::WideCharToMultiByte(CP_UTF8, 0, desc.Description, -1,
                                          outDescription, static_cast<int>(descCap - 1),
                                          nullptr, nullptr);
                    outDescription[descCap - 1] = '\0';
                }
                aRelease(adapter);
                break;
            }
        }
        aRelease(adapter);
    }

    fRelease(factory);
    ::FreeLibrary(dxgi);
    return found;
}
#endif // _WIN32

} // namespace video_driver_detail

// Query the real Windows GPU video driver DLL name, adapter description, and 4-part
// LARGE_INTEGER DriverVersion (Product.Version.SubVersion.Build) for a GPU adapter.
//
// Resolution order:
//   1. Dynamically loaded d3d9.dll (Direct3DCreate9Ex -> GetAdapterLUID + GetAdapterIdentifier),
//      matching adapterLuid when provided or vendorId/deviceId otherwise.
//   2. Windows Display Class registry (HKLM\...\Control\Class\{4d36e968-...}) matching
//      PCI ven_XXXX&dev_YYYY for UserModeDriverNameWow/UserModeDriverName/InstalledDisplayDrivers
//      and DriverVersion.
//   3. Dynamically loaded dxgi.dll (IDXGIAdapter::CheckInterfaceSupport(IID_IDXGIDevice))
//      for DriverVersion if still zero.
//
// Any output pointer may be nullptr (or cap == 0) to skip populating that field.
// Returns true if real Windows driver name or version was populated.
inline bool query_windows_video_driver_info(const LUID* adapterLuid,
                                            std::uint32_t vendorId,
                                            std::uint32_t deviceId,
                                            char* outDriver,
                                            std::size_t driverCap,
                                            char* outDescription,
                                            std::size_t descCap,
                                            LARGE_INTEGER* outVersion) {
    if (outDriver && driverCap > 0) outDriver[0] = '\0';
    if (outDescription && descCap > 0) outDescription[0] = '\0';
    if (outVersion) outVersion->QuadPart = 0;

#ifdef _WIN32
    bool ok = video_driver_detail::query_via_d3d9(
        adapterLuid, vendorId, deviceId, outDriver, driverCap, outDescription, descCap, outVersion);

    const bool needDriver = (outDriver && driverCap > 0 && outDriver[0] == '\0');
    const bool needVersion = (outVersion && outVersion->QuadPart == 0);
    if (needDriver || needVersion) {
        if (video_driver_detail::query_via_display_registry(
                vendorId, deviceId, outDriver, driverCap, outDescription, descCap, outVersion)) {
            ok = true;
        }
    }

    if (outVersion && outVersion->QuadPart == 0) {
        if (video_driver_detail::query_via_dxgi_umd_version(
                adapterLuid, vendorId, deviceId, outDescription, descCap, outVersion)) {
            ok = true;
        }
    }

    return ok;
#else
    (void)adapterLuid;
    (void)vendorId;
    (void)deviceId;
#ifdef __APPLE__
    constexpr const char* kDefaultDriver = "MoltenVK";
#else
    constexpr const char* kDefaultDriver = "libvulkan.so.1";
#endif
    if (outDriver && driverCap > 0) {
        video_driver_detail::copy_str_safe(outDriver, driverCap, kDefaultDriver);
        return true;
    }
    return false;
#endif
}

} // namespace nr::graphics
