#include "renderer_texture_callers.h"
#include "menus/bff_input.h"
#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error This recovered function requires MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern void* renderer_00f5d8e4;
#else
namespace nr2003::menus {
#endif

#pragma runtime_checks("", off)
// Main 005D39D0 / Server 005D34E0 bind one view, then release the source image.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint32_t __cdecl bind_texture_image_005d34e0(void*, void**, std::uint32_t) {
    auto& renderer_slot = static_cast<void* volatile&>(renderer_00f5d8e4);
#else
__declspec(noinline) std::uint32_t __cdecl bind_texture_image_005d39d0(void*, void**, std::uint32_t) {
    auto& renderer_slot = static_cast<void* volatile&>(renderer_00f5e874);
#endif
    using Word = std::uint32_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* image = reinterpret_cast<std::uint8_t*>(homes[0]);
    Word result = 1;
    auto* view = *reinterpret_cast<void* volatile*>(image + 0x18);
    if (view) {
        auto* output = reinterpret_cast<void* volatile*>(homes[1]);
        *output = view;
        auto* table = *reinterpret_cast<void** volatile*>(view);
        using Retain = void (__fastcall*)(void*, void*);
        const auto retain = *reinterpret_cast<Retain volatile*>(table);
        retain(view, table);
    } else {
        auto* renderer = renderer_slot;
        if (renderer) {
            const Word flags = homes[2];
            auto* table = *reinterpret_cast<void** volatile*>(renderer);
            auto* output = reinterpret_cast<void**>(homes[1]);
            using Bind = Word (__fastcall*)(void*, void*, void**, void*, Word);
            const auto bind = *reinterpret_cast<Bind volatile*>(reinterpret_cast<std::uint8_t*>(table) + 0xF4);
            result = bind(renderer, output, output, image, flags);
        } else {
            result = 0;
        }
    }
    const Word count = *reinterpret_cast<const volatile Word*>(image + 4) - 1u;
    *reinterpret_cast<volatile Word*>(image + 4) = count;
    if (static_cast<std::int32_t>(count) <= 0) {
        auto* table = *reinterpret_cast<void** volatile*>(image);
        using Destroy = void* (__thiscall*)(void*, Word);
        const auto destroy = *reinterpret_cast<Destroy volatile*>(table);
        destroy(image, 1);
    }
    return result == 1 ? 1u : 0u;
}
#pragma runtime_checks("", restore)

}
