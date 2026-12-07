#include "renderer_texture_cache.h"
#include "core/crt_strings.h"
#include "core/task_thread.h"
#include <intrin.h>

using nr2003::core::compare_n_006c4fe0;
using nr2003::core::copy_n_006c4b00;

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error The texture key uses the Win32 MSVC ABI.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

// Server 005E4390..005E43B7; 006C4610 is the same bounded copy as Main 006C4B00.
__declspec(noinline) void* __fastcall texture_cache_key_005e4390(void* output, void*, const char*, void*) {
#else
namespace nr2003::menus {

// NR2003.exe 005E4880..005E48A7. Read the payload home after copying.
__declspec(noinline) void* __fastcall texture_cache_key_005e4880(void* output, void*, const char*, void*) {
#endif
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    const auto* source = static_cast<const char*>(homes[0]);
    copy_n_006c4b00(static_cast<char*>(output), source, 0x100);
    auto* payload = homes[1];
    const auto image = *static_cast<void* volatile*>(payload);
    *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(output) + 0x100) = image;
    return output;
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E43C0..005E43E9.
__declspec(noinline) void* __fastcall copy_texture_cache_key_005e43c0(void* output, void*, const void*) {
#else
// NR2003.exe 005E48B0..005E48D9. Keep the captured source through copying.
__declspec(noinline) void* __fastcall copy_texture_cache_key_005e48b0(void* output, void*, const void*) {
#endif
    auto* homes = reinterpret_cast<const void* volatile*>(_AddressOfReturnAddress()) + 1;
    const auto* source = static_cast<const std::uint8_t*>(homes[0]);
    copy_n_006c4b00(static_cast<char*>(output), reinterpret_cast<const char*>(source), 0x100);
    auto* image = *reinterpret_cast<void* const volatile*>(source + 0x100);
    *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(output) + 0x100) = image;
    return output;
}

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 005E49E0. An identical key pointer takes the native true branch.
bool __fastcall texture_cache_less_005e49e0(void* left, void*, const void* right) {
    return left == right ||
        compare_n_006c4fe0(static_cast<const char*>(left), static_cast<const char*>(right), 0x100) < 0;
}
#endif

}

