#include "renderer_texture_image_lifetime.h"

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86 inline assembly.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using menus::RendererTextureDescriptor;
namespace {
constexpr auto create_texture = create_texture_descriptor_005d8210;
constexpr auto copy_texture_data = copy_texture_data_005de6b0;
constexpr auto copy_base = copy_renderer_object_data_005d8800;
constexpr auto load_image_data = load_texture_image_005e9ca0;
constexpr auto image_table = texture_image_table_006f75d8;
}
#else
namespace nr2003::menus {
namespace {
constexpr auto create_texture = create_texture_descriptor_005d8700;
constexpr auto copy_texture_data = copy_texture_data_005deba0;
constexpr auto copy_base = copy_renderer_object_data_005d8cf0;
constexpr auto load_image_data = load_texture_image_005ea190;
constexpr auto image_table = texture_image_table_006f85d8;
}
#endif

#pragma optimize("", off)
// Main 005DECE0 / Server 005DE7F0.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void* __fastcall copy_texture_graph_005de7f0(
#else
__declspec(noinline) void* __fastcall copy_texture_graph_005dece0(
#endif
    void* source, void* inherited_edx, void* volatile context_home) {
    auto* context = context_home;
    auto* table = *reinterpret_cast<void** volatile*>(context);
    using Find = void* (__fastcall*)(void*, void*, void*);
    auto find = *reinterpret_cast<Find volatile*>(reinterpret_cast<std::uint8_t*>(table) + 0x0C);
    auto* cached = find(context, inherited_edx, source);
    if (cached) return cached;
    auto* object = create_texture();
    if (!object) return object;
    if (copy_texture_data(source, nullptr, object, context) == 0) {
        PersistentObject::release(static_cast<PersistentObject*>(object));
        return nullptr;
    }
    table = *reinterpret_cast<void** volatile*>(context);
    using Insert = void (__fastcall*)(void*, void*, void*, void*);
    auto insert = *reinterpret_cast<Insert volatile*>(reinterpret_cast<std::uint8_t*>(table) + 8);
    insert(context, table, source, object);
    return object;
}
#pragma optimize("", on)

#pragma optimize("", off)
// Main 005DEBA0 / Server 005DE6B0. Preserve both argument words.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint8_t __fastcall copy_texture_data_005de6b0(
#else
__declspec(noinline) std::uint8_t __fastcall copy_texture_data_005deba0(
#endif
    void* source, void* inherited_edx, void* volatile destination_home, void* volatile context_home) {
    const auto context = context_home;
    auto* destination = static_cast<volatile RendererTextureDescriptor*>(destination_home);
    auto* input = static_cast<volatile RendererTextureDescriptor*>(source);
    auto* result_home = reinterpret_cast<volatile std::uint8_t*>(&context_home);
    auto result = static_cast<std::uint8_t>(copy_base(
        source, inherited_edx, const_cast<RendererTextureDescriptor*>(destination), context));
    *result_home = result;
    if (result == 0) return result;
    destination->flag_14 = input->flag_14;
    destination->flag_15 = input->flag_15;
    auto* text = reinterpret_cast<const volatile std::uint8_t*>(input->filename);
    if (text) {
        std::uint32_t remaining = 0xFFFFFFFFu;
        do {
            const auto byte = *text++;
            --remaining;
            if (byte == 0) break;
        } while (remaining != 0);
        const auto allocated = _memAlloc(const_cast<void**>(&destination_home), ~remaining);
        auto* candidate = destination_home;
        auto* output = allocated != 0 ? static_cast<volatile std::uint8_t*>(candidate) : nullptr;
        destination->filename = reinterpret_cast<char*>(const_cast<std::uint8_t*>(output));
        if (output) {
            text = reinterpret_cast<const volatile std::uint8_t*>(input->filename);
            std::uint8_t byte;
            do {
                byte = *text++;
                *output++ = byte;
            } while (byte != 0);
        } else {
            *result_home = 0;
        }
        result = *result_home;
    }
    const auto image = input->image;
    if (!image || result == 0) return result;
    void* volatile allocation = source;
    const auto allocated = _memAlloc(const_cast<void**>(&allocation), 0x42);
    auto* created = allocated != 0 ? static_cast<std::uint8_t*>(allocation) : nullptr;
    if (created) {
        *reinterpret_cast<volatile std::uint32_t*>(created + 4) = 1;
        for (std::uint32_t offset = 8; offset <= 0x18; offset += 4)
            *reinterpret_cast<volatile std::uint32_t*>(created + offset) = 0;
        *reinterpret_cast<volatile std::uint16_t*>(created + 0x24) = 1;
        *reinterpret_cast<volatile std::uint16_t*>(created + 0x26) = 1;
        *reinterpret_cast<volatile std::uint32_t*>(created + 0x28) = 0;
        *reinterpret_cast<volatile std::uint32_t*>(created + 0x30) = 0;
        *reinterpret_cast<volatile std::uint8_t*>(created + 0x34) = 0;
        *reinterpret_cast<volatile std::uint32_t*>(created + 0x35) = 0;
        *reinterpret_cast<volatile std::uint32_t*>(created + 0x3D) = 0;
        *reinterpret_cast<volatile std::uint8_t*>(created + 0x41) = 0;
        *reinterpret_cast<void** volatile*>(created) = image_table;
    }
    destination->image = created;
    if (!created) return 0;
    const auto filename = input->filename;
    if (libfileOpenRead(reinterpret_cast<::PapyFile**>(const_cast<void**>(&destination_home)), filename) != 1)
        return 0;
    const auto file = destination_home;
    const auto load_name = input->filename;
    const auto load_image = input->image;
    result = load_image_data(load_image, const_cast<char*>(load_name), load_name,
        reinterpret_cast<PapyFile*>(file), 0, 0, 1) == 1 ? *result_home : std::uint8_t{0};
    const auto closing = destination_home;
    fileClose(reinterpret_cast<::PapyFile*>(closing));
    return result;
}
#pragma optimize("", on)

}
