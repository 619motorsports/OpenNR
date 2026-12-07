#include "../platform/msvc_alias.h"
#include "tapi_devices.h"
#include "tapi_static_startup.h"
#include "../runtime/rts.h"

#include <cstddef>
#include <cstring>

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t tapi_disabled_00f5661c;
extern std::uint8_t tapi_initialized_00f56609;
extern HLINEAPP tapi_application_00f5660c;
extern DWORD tapi_device_count_00f56610;

std::uintptr_t __cdecl tapi_export(const char*, volatile std::uintptr_t&);
LONG WINAPI tapi_get_device_id_006c04ca(HLINE, DWORD, HCALL, DWORD, LPVARSTRING, LPCSTR);

namespace {

constexpr std::uintptr_t zero_base = 0x00760000;
constexpr std::uintptr_t device_table = 0x00f53370;
constexpr std::size_t device_stride = 0xc0;
constexpr std::size_t name_offset = 4;
constexpr std::size_t name_size = 0x40;
constexpr std::size_t configuration_offset = name_offset + name_size;
constexpr std::size_t version_offset = 0xbc;
constexpr auto* tapi_records_00f53978 = server_zero_state_00760000 + (0x00f53978 - zero_base);
constexpr std::size_t connection_in_use_offset = 8;
constexpr char modem_class_00752a3c[] = "comm/datamodem";

NR_ASSERT_LAYOUT_32((sizeof(HANDLE) == 4 && sizeof(DCB) == 28), "");
NR_ASSERT_LAYOUT_32((offsetof(LINEDEVCAPS, dwBearerModes) == 0x34), "");
NR_ASSERT_LAYOUT_32((offsetof(LINEDEVCAPS, dwMediaModes) == 0x3c), "");
NR_ASSERT_LAYOUT_32((offsetof(LINEDEVCAPS, dwLineFeatures) == 0xec), "");
NR_ASSERT_LAYOUT_32((offsetof(COMMPROP, wcProvChar) == 0x3c), "");
NR_ASSERT_LAYOUT_32((offsetof(VARSTRING, dwStringOffset) == 0x14), "");

template<std::uintptr_t Address, class T>
volatile T& image_cell() {
    NR_ASSERT_LAYOUT_32((Address >= zero_base && Address - zero_base + sizeof(T) <= sizeof(server_zero_state_00760000)), "");
    return *reinterpret_cast<T*>(server_zero_state_00760000 + (Address - zero_base));
}

std::uint8_t* device_slot(std::uint32_t index) {
    return server_zero_state_00760000 + (device_table - zero_base) + index * device_stride;
}

template<class Function, std::uintptr_t Address>
Function tapi_function(const char* name) {
    const auto address = tapi_export(name, image_cell<Address, std::uintptr_t>());
    return address == ~std::uintptr_t{0} ? nullptr : reinterpret_cast<Function>(address);
}

template<class Header>
struct QueryBuffer {
    Header header;
    std::uint8_t payload[0x1000 - sizeof(Header)];

    const std::uint8_t* bytes() const { return reinterpret_cast<const std::uint8_t*>(this); }
};

NR_ASSERT_LAYOUT_32((sizeof(QueryBuffer<LINEDEVCAPS>) == 0x1000), "");
NR_ASSERT_LAYOUT_32((sizeof(QueryBuffer<VARSTRING>) == 0x1000), "");
NR_ASSERT_LAYOUT_32((sizeof(QueryBuffer<COMMPROP>) == 0x1000), "");

// 005C9DE0, 005C9E90, 005C9EF0, 005C9F80 and 005C9FF0 match the Main parameter routines.
void write_parameters(std::uint8_t* slot, const QueryBuffer<LINEDEVCAPS>& capabilities,
                      const QueryBuffer<COMMPROP>& properties, const DCB& state) {
    auto* const configuration = reinterpret_cast<std::uint32_t*>(slot + configuration_offset);
    const auto* const dcb = reinterpret_cast<const std::uint8_t*>(&state);
    const auto* const provider = properties.bytes() + offsetof(COMMPROP, wcProvChar);
    network::tapi_supported_rates_005ca2d0(configuration, properties.bytes(), capabilities.bytes());
    network::tapi_supported_flow_005ca380(configuration, dcb, provider);
    network::tapi_supported_parity_005ca3e0(configuration, properties.bytes(), dcb);
    network::tapi_supported_stop_bits_005ca470(configuration, properties.bytes(), dcb);
    network::tapi_supported_flags_005ca4e0(configuration, provider);
}

bool query_open_line(DWORD device, std::uint8_t* slot, HLINE line,
                     const QueryBuffer<LINEDEVCAPS>& capabilities) {
    QueryBuffer<VARSTRING> identity;
    std::memset(&identity, 0, sizeof identity);
    identity.header.dwTotalSize = sizeof identity;
    if (tapi_get_device_id_006c04ca(line, 0, 0, LINECALLSELECT_LINE, &identity.header,
                                   modem_class_00752a3c) != 0) return false;

    HANDLE port;
    std::memcpy(&port, identity.bytes() + identity.header.dwStringOffset, sizeof port);
    QueryBuffer<COMMPROP> properties;
    std::memset(&properties, 0, sizeof properties);
    properties.header.wPacketLength = sizeof properties;
    // The original only reads the DCB after a successful GetCommState.
    DCB state;
    const bool accepted = GetCommProperties(port, &properties.header) &&
        (properties.header.dwProvSubType == PST_MODEM || ::versionGetWindowsVersion() >= 3) &&
        GetCommState(port, &state);
    if (accepted) {
        write_parameters(slot, capabilities, properties, state);
        std::memcpy(slot, &device, sizeof device);
        if (capabilities.header.dwStringFormat == STRINGFORMAT_ASCII) {
            const auto size = capabilities.header.dwLineNameSize;
            const auto limit = size < name_size ? size : name_size - 1;
            const auto* const source = capabilities.bytes() + capabilities.header.dwLineNameOffset;
            auto* const name = slot + name_offset;
            std::size_t length = 0;
            while (length < limit && source[length] != 0) {
                name[length] = source[length];
                ++length;
            }
            name[length] = 0;
        }
    }
    CloseHandle(port);
    return accepted;
}

} // namespace

// Server CRT row 3394: 005C8150 jumps to 005C8160, which returns at 005C81B2.
void __cdecl start_tapi_records_005c8150() {
    network::detail::initialize_tapi_record_bank(tapi_records_00f53978);
}

std::int32_t __cdecl query_tapi_device_005c8e50(std::uint32_t device, std::uint8_t* slot) {
    constexpr DWORD version_1_4 = 0x10004;
    const auto& application = static_cast<const volatile HLINEAPP&>(tapi_application_00f5660c);
    std::memcpy(slot, &device, sizeof device);

    // 006C0D8F writes the negotiated version into the device slot.
    LINEEXTENSIONID extension;
    auto* const version = reinterpret_cast<DWORD*>(slot + version_offset);
    const auto negotiate = tapi_function<decltype(&::lineNegotiateAPIVersion), 0x00f9cc30>("lineNegotiateAPIVersion");
    if (!negotiate || negotiate(application, device, version_1_4, version_1_4, version, &extension) != 0)
        return 0;
    const auto negotiated_version = *version;

    // 006C01A4 uses the unsuffixed ANSI export.
    QueryBuffer<LINEDEVCAPS> capabilities;
    std::memset(&capabilities, 0, sizeof capabilities);
    capabilities.header.dwTotalSize = sizeof capabilities;
    const auto get_caps = tapi_function<decltype(&::lineGetDevCapsA), 0x00f9cb88>("lineGetDevCaps");
    if (!get_caps || get_caps(application, device, negotiated_version, 0, &capabilities.header) != 0 ||
        !(capabilities.header.dwBearerModes & LINEBEARERMODE_VOICE) ||
        !(capabilities.header.dwMediaModes & LINEMEDIAMODE_DATAMODEM) ||
        !(capabilities.header.dwLineFeatures & LINEFEATURE_MAKECALL)) return 0;

    // 006C0E31 opens a query line without a socket callback instance.
    HLINE line;
    const auto open = tapi_function<decltype(&::lineOpenA), 0x00f9cc38>("lineOpen");
    if (!open || open(application, device, &line, negotiated_version, 0, 0, LINECALLPRIVILEGE_OWNER,
                      LINEMEDIAMODE_DATAMODEM, nullptr) != 0) return 0;
    const auto accepted = query_open_line(device, slot, line, capabilities);
    // 006BF10C runs even if the device ID or the serial query failed.
    if (const auto close = tapi_function<decltype(&::lineClose), 0x00f9caa4>("lineClose")) close(line);
    return accepted;
}

void __cdecl disable_tapi_005c82c0() {
    static_cast<volatile std::uint8_t&>(tapi_disabled_00f5661c) = 1;
}

void __cdecl enable_tapi_005c82d0() {
    static_cast<volatile std::uint8_t&>(tapi_disabled_00f5661c) = 0;
}

std::int32_t __cdecl enumerate_tapi_devices_005c82e0() {
    if (!static_cast<const volatile std::uint8_t&>(tapi_initialized_00f56609)) return 0;
    const auto& total = static_cast<const volatile DWORD&>(tapi_device_count_00f56610);
    auto hardware_count = total;
    auto& accepted = image_cell<0x00f56614, std::uint32_t>();
    accepted = 0;
    std::uint32_t slot = 0;
    for (std::uint32_t device = 0; device < hardware_count; ++device) {
        if (query_tapi_device_005c8e50(device, device_slot(slot)) == 1) accepted = accepted + 1;
        hardware_count = total;
        if (device + 1 < hardware_count) slot = accepted;
    }
    auto* const in_use = tapi_records_00f53978 + connection_in_use_offset;
    for (unsigned index = 0; index != network::detail::tapi_record_count; ++index)
        static_cast<volatile std::uint8_t&>(in_use[index * network::detail::tapi_record_stride]) = 0;
    image_cell<0x00f56608, std::uint8_t>() = 1;
    return 1;
}

void __cdecl reset_tapi_devices_005c8360() {
    if (static_cast<const volatile std::uint8_t&>(tapi_disabled_00f5661c)) return;
    image_cell<0x00f56614, std::uint32_t>() = 0;
    image_cell<0x00f56608, std::uint8_t>() = 0;
}

std::uint32_t __cdecl tapi_available_devices_005c9d40() {
    const auto disabled = static_cast<const volatile std::uint8_t&>(tapi_disabled_00f5661c);
    const auto accepted = image_cell<0x00f56614, std::uint32_t>();
    return disabled ? 0 : accepted;
}

std::int32_t __cdecl tapi_device_name_005c9d60(std::uint32_t index, void* output) {
    if (index >= tapi_available_devices_005c9d40()) return 0;
    std::memcpy(output, device_slot(index) + name_offset, name_size);
    return 1;
}

std::int32_t __cdecl tapi_device_configuration_005c9da0(std::uint32_t index, void* output) {
    if (index >= tapi_available_devices_005c9d40()) return 0;
    std::memcpy(output, device_slot(index) + configuration_offset, version_offset - configuration_offset);
    return 1;
}

} // namespace nr2003::server
