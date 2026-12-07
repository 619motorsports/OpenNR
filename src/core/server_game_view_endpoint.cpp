#include "../platform/msvc_alias.h"
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>

#include "server_native_view_strings.h"
#include "crt_strings.h"

#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)

namespace nr2003::server {

extern const std::uint16_t* volatile crt_ctype_0075c2c0;
extern volatile std::int32_t crt_character_width_0075c4cc;
int __cdecl crt_classify_006cb68b(int, int);

namespace {

using view_text::Text;

#pragma pack(push, 1)
struct Endpoint {
    volatile std::uint8_t retain_name;
    std::uint8_t padding[3];
    Text name;
    volatile sockaddr_in socket;
    volatile std::uint8_t valid;
};
struct NetworkWord { volatile std::uint32_t value; };
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((offsetof(Endpoint, name) == 4 && offsetof(Endpoint, socket) == 0x14 &&
              offsetof(Endpoint, valid) == 0x24 && offsetof(hostent, h_addr_list) == 0xc), "");

struct TextCleanup {
    Text& text;
    bool armed = true;

    ~TextCleanup() noexcept(false) {
        if (armed) view_text::destroy(text);
    }
};

bool table_classifies(std::uint8_t byte, unsigned mask) {
    const auto* types = reinterpret_cast<const volatile std::uint8_t*>(crt_ctype_0075c2c0);
    return (types[2u * byte] & mask) != 0;
}

// Server 006C59F8 -> 006C596D. The conversion uses the active Server locale
// and accumulates modulo 2^32 before the socket routine narrows the port.
std::uint32_t parse_port(const volatile char* cursor) {
    for (;;) {
        const auto width = crt_character_width_0075c4cc;
        const auto byte = static_cast<std::uint8_t>(*cursor);
        const bool space = width > 1 ? crt_classify_006cb68b(byte, 8) != 0 : table_classifies(byte, 8);
        if (!space) break;
        ++cursor;
    }
    const auto first = static_cast<std::uint8_t>(*cursor++);
    auto digit = first;
    if (first == '-' || first == '+') digit = static_cast<std::uint8_t>(*cursor++);
    std::uint32_t port = 0;
    while (crt_character_width_0075c4cc > 1 ? crt_classify_006cb68b(digit, 4) != 0 : table_classifies(digit, 4)) {
        port = port * 10u + digit - '0';
        digit = static_cast<std::uint8_t>(*cursor++);
    }
    return first == '-' ? 0u - port : port;
}

// The 00640950 search is called with count=1 and position=0 here. Retain the
// post-finder comparison and reread the original data slot on a match.
std::uint32_t find_separator(const Text& text) {
    auto remaining = text.length;
    if (remaining == 0) return view_text::unbounded;
    const char* cursor = text.data;
    for (;;) {
        const auto* found = static_cast<const char*>(core::find_byte_006c7500(cursor, ':', remaining));
        if (found == nullptr) return view_text::unbounded;
        const auto address = reinterpret_cast<std::uintptr_t>(found);
        if (*static_cast<const volatile char*>(found) == ':')
            return address - reinterpret_cast<std::uintptr_t>(text.data);
        remaining -= address - reinterpret_cast<std::uintptr_t>(cursor) + 1u;
        cursor = found + 1;
    }
}

// Server 00638660 receives the parser's separate host temporary, never the
// receiver name itself. The resolved address replaces the native source home.
__declspec(noinline) bool __fastcall resolve_endpoint(Endpoint* endpoint, void*, const Text*, std::uint32_t) {
    auto* const homes = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress());
    const auto& host = *reinterpret_cast<const Text*>(homes[1]);
    auto* const socket = reinterpret_cast<volatile NetworkWord*>(&endpoint->socket);
    socket[0].value = 0;
    socket[1].value = 0;
    socket[2].value = 0;
    socket[3].value = 0;
    endpoint->valid = 0;

    // Server WinSock cells 006E8438 (ordinal 10) and 006E845C (ordinal 52).
    const auto address = ::inet_addr(view_text::characters(host));
    homes[1] = address;
    if (address == INADDR_NONE) {
        const volatile auto* entry = ::gethostbyname(view_text::characters(host));
        if (entry == nullptr) return false;
        const auto* list = reinterpret_cast<char* const volatile*>(entry->h_addr_list);
        const auto* first = reinterpret_cast<const volatile NetworkWord*>(*list);
        homes[1] = first->value;
    }

    if (endpoint->retain_name != 0) view_text::assign_distinct(endpoint->name, host);
    else view_text::erase_all(endpoint->name);

    const auto port = homes[2];
    const auto resolved = homes[1];
    endpoint->socket.sin_family = AF_INET;
    endpoint->socket.sin_addr.s_addr = resolved;
    endpoint->socket.sin_port = ::htons(static_cast<u_short>(port)); // 006E8468, ordinal 9.
    endpoint->valid = 1;
    return true;
}

} // namespace

// Server 00638890: receiver in ECX, source on the stack, result in AL.
bool __fastcall parse_view_endpoint_00638890(void* receiver, void*, const void* source) {
    auto* const endpoint = static_cast<Endpoint*>(receiver);
    const auto& text = *static_cast<const Text*>(source);
    const auto position = find_separator(text);
    if (position == view_text::unbounded) {
        endpoint->valid = 0;
        return false;
    }

    alignas(4) Text port;
    view_text::construct_substring(port, text, position + 1u, view_text::unbounded);
    TextCleanup port_cleanup{port};
    const auto* const port_data = view_text::characters(port);

    alignas(4) Text host;
    view_text::construct_substring(host, text, 0, position);
    TextCleanup host_cleanup{host};
    const auto number = parse_port(port_data);
    const auto result = resolve_endpoint(endpoint, nullptr, &host, number);

    // The native normal exit reads the port data before clearing the host.
    // Exceptional exits destroy the active temporaries in reverse order.
    view_text::release_data(host.data);
    auto* const current_port_data = port.data;
    host.data = nullptr;
    host.length = 0;
    host.capacity = 0;
    view_text::release_data(current_port_data);
    host_cleanup.armed = false;
    port_cleanup.armed = false;
    return result;
}

} // namespace nr2003::server
