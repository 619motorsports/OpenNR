#include "renderer_texture_descriptor.h"

#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using menus::RendererTextureDescriptor;
namespace { constexpr auto archive_base = archive_renderer_object_005dfe10; }
#else
namespace nr2003::menus {
namespace { constexpr auto archive_base = archive_renderer_object_005e0300; }
#endif

// Main 005E29E0 / Server 005E24F0.
#if defined(NR2003_SERVER_FOREGROUND)
std::uint32_t __fastcall archive_texture_descriptor_005e24f0(void* object, void* edx, Archive* archive) {
#else
std::uint32_t __fastcall archive_texture_descriptor_005e29e0(void* object, void* edx, Archive* archive) {
#endif
    using Word = std::uint32_t;
    if (archive_base(object, edx, archive) != 1) return 0;

    auto* descriptor = static_cast<RendererTextureDescriptor*>(object);
    auto* bytes = reinterpret_cast<volatile std::uint8_t*>(archive);
    const auto mode = [&] { return *reinterpret_cast<const volatile Word*>(bytes + 5); };
    std::int32_t version = 2;
    if (!archive->transferBytes(&version, 4) || !archive->transferString(&descriptor->filename))
        return 0;
    if (mode() == 0 && version < 2) descriptor->flag_14 = 0;
    else if (!archive->transferBytes(&descriptor->flag_14, 1)) return 0;
    if (mode() != 0) return 1;

    using Callback = eFailedLoadReturnFlags (__cdecl*)(int);
    auto* const callback = static_cast<Callback*>(_AddressOfReturnAddress()) + 1;
    *static_cast<volatile Callback*>(callback) = nullptr;
    fileGetFailedLoadCallback(callback);

    Word flags;
    // Stock writes only the low byte of this stack word.
    __asm__ volatile("" : "=m"(flags));
    const auto load = [&] {
        reinterpret_cast<volatile std::uint8_t&>(flags) = bytes[0x0a];
        auto* table = *static_cast<void** volatile*>(object);
        using Load = Word (__fastcall*)(void*, void*, Word, Word);
        return reinterpret_cast<Load>(table[6])(object, table, 0, flags) == 1;
    };

    if (!static_cast<volatile RendererTextureDescriptor*>(descriptor)->flag_14 ||
        !*static_cast<volatile Callback*>(callback))
        return load();

    filePushDir();
    bool loaded = false;
    while (const int action = static_cast<int>((*static_cast<volatile Callback*>(callback))(0))) {
        if (action == 2 && load()) {
            loaded = true;
            break;
        }
    }
    filePopDir();
    return loaded;
}
}

