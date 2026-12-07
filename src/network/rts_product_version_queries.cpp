#include "../platform/msvc_alias.h"
#include "rts_product_version.h"
#include "rts_message_format.h"
#include "rts_product_version_queries.h"
#include "physics/rts_deferred_loader.h"
#include "physics/rts_profile_native_error.h"
#include <Windows.h>
#include <intrin.h>
#include "rts_product_startup.h"

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(int) == 4 && sizeof(std::int32_t) == 4), "");

extern "C" {
extern char rts_trim_set_1002bb90[3];
extern char rts_version_query_prefix_1002bc78[26];
}

#pragma intrinsic(__movsd, __movsb)

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace {

// The native REPNE SCASB reads bytes only through the first terminator.
std::uint32_t string_length(const volatile char* text) {
    std::uint32_t length = 0;
    while (text[length] != '\0') ++length;
    return length;
}

}

// rts.dll 10014570. The public signature is void; stock leaves the copy's result in EAX.
char* __cdecl rts_trim_strncpy_10014570(char* destination, const char* source, int capacity) {
    using namespace nr::physics;
    source += rts_strspn_10017bb0(source, rts_trim_set_1002bb90);
    const auto length = static_cast<int>(string_length(source));
    auto count = static_cast<int>(static_cast<std::uint32_t>(capacity) - 1u);
    if (length < count) count = length;
    while (count > 0 && rts_strchr(rts_trim_set_1002bb90,
            static_cast<signed char>(source[count - 1])) != nullptr) {
        --count;
    }
    const auto copied = rts_strncpy(destination, source, static_cast<std::uint32_t>(count));
    *reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(destination) +
        static_cast<std::uint32_t>(count)) = '\0';
    return copied;
}

// rts.dll 10014880. The query and output counts are not clamped by the original.
__declspec(safebuffers) success __cdecl rts_version_info_get_string_10014880(
    char* file, char* key, char* destination, int count) {
    struct Frame {
        void* value;
        DWORD handle;
        UINT length;
        char query[128];
    } frame;
    NR_ASSERT_LAYOUT_32((sizeof(Frame) == 0x8c), "");

    const auto size = ::GetFileVersionInfoSizeA(file, &frame.handle);
    if (size == 0) return static_cast<success>(0);
    const auto allocation = ::GlobalAlloc(GMEM_FIXED, size);
    if (allocation == nullptr) return static_cast<success>(0);

    auto result = static_cast<success>(0);
    if (::GetFileVersionInfoA(file, frame.handle, size, allocation) != 0) {
        const volatile char* prefix = rts_version_query_prefix_1002bc78;
        std::uint32_t index = 0;
        char byte;
        do {
            byte = prefix[index];
            frame.query[index++] = byte;
        } while (byte != '\0');

        const auto key_bytes = string_length(key) + 1u;
        auto* end = frame.query + string_length(frame.query);
        const auto dwords = key_bytes / 4u;
        __movsd(reinterpret_cast<unsigned long*>(end), reinterpret_cast<const unsigned long*>(key), dwords);
        __movsb(reinterpret_cast<unsigned char*>(end + dwords * 4u),
            reinterpret_cast<const unsigned char*>(key + dwords * 4u), key_bytes & 3u);

        if (::VerQueryValueA(allocation, frame.query, &frame.value, &frame.length) != 0) {
            nr::physics::rts_strncpy(destination, static_cast<const char*>(frame.value),
                static_cast<std::uint32_t>(count));
            result = static_cast<success>(1);
        }
    }
    ::GlobalFree(allocation);
    return result;
}

// rts.dll 10014970. Keep the startup writer and both product-name readers on the same bytes.
const char* __cdecl rts_product_name_10014970() {
    return nr2003::network::rts_product_name_1002bbe8;
}

// rts.dll 10014A00. Each read follows the preceding write, including for aliased outputs.
int* __cdecl rts_product_version_10014a00(int* major, int* minor, int* mini, int* micro) {
    const auto& numbers = nr2003::network::rts_product_version_numbers_10058b30;
    *static_cast<volatile int*>(major) = numbers[0];
    *static_cast<volatile int*>(minor) = numbers[1];
    *static_cast<volatile int*>(mini) = numbers[2];
    *static_cast<volatile int*>(micro) = numbers[3];
    return micro;
}

// rts.dll 10014BD0. The release warning policy is one RET, with registers untouched.
void __cdecl rts_warn_general_10014bd0(int, const char*, const char*, unsigned long) {}

// rts.dll 100149E0..100149E5. The four-DWORD owner already exists.
int __cdecl productMiniVersion() {
    return nr2003::network::rts_product_version_numbers_10058b30[2];
}

// rts.dll 100149F0..100149F5.
int __cdecl productMicroVersion() {
    return nr2003::network::rts_product_version_numbers_10058b30[3];
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

