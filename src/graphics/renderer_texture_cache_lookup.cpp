#include "renderer_texture_image_lifetime.h"
#if !defined(NR2003_SERVER_FOREGROUND)
#include "core/crt_strings.h"
#endif

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
namespace {

// Server 006C4AF0..006C4B27 matches Main 006C4FE0..006C5017 byte for byte.
// Scan the first string (including its terminator) before comparing bytes.
int compare_cache_names(const char* first, const char* second) {
    const auto* left = reinterpret_cast<const volatile std::uint8_t*>(first);
    const auto* right = reinterpret_cast<const volatile std::uint8_t*>(second);
    unsigned length = 0;
    while (length != 0x100) {
        const auto byte = left[length++];
        if (byte == 0) break;
    }
    unsigned i = 0;
    for (;;) {
        const auto b = right[i];
        const auto a = left[i];
        if (a != b || i + 1 == length) break;
        ++i;
    }
    const auto b = right[i];
    const auto a = left[i];
    if (a != b) return a < b ? -1 : 1;
    return 0;
}

}

// server.exe 005E40B0..005E40BB.
__declspec(noinline) void* __fastcall texture_cache_end_005e40b0(void* tree, void*, void* output) {
    *static_cast<void* volatile*>(output) = &static_cast<menus::ResourceTree*>(tree)->sentinel;
    return output;
}

// server.exe 005E44F0..005E4519. Identical key pointers take the left branch.
__declspec(noinline) bool __fastcall texture_cache_less_005e44f0(void* key, void*, const void* other) {
    return key == other ||
        compare_cache_names(static_cast<const char*>(key), static_cast<const char*>(other)) < 0;
}

// server.exe 005E40C0..005E4135.
__declspec(noinline) void* __fastcall texture_cache_find_005e40c0(void* tree, void*, void* output, const char* query) {
    using menus::ResourceNodeBase;
    using menus::ResourceTree;
#else
namespace nr2003::menus {
namespace {

int compare_cache_names(const char* first, const char* second) {
    return core::compare_n_006c4fe0(first, second, 0x100);
}

}

// NR2003.exe 005E45A0..005E45AB.
__declspec(noinline) void* __fastcall texture_cache_end_005e45a0(void* tree, void*, void* output) {
    *static_cast<void* volatile*>(output) = &static_cast<ResourceTree*>(tree)->sentinel;
    return output;
}

// NR2003.exe 005E45B0..005E4625.
__declspec(noinline) void* __fastcall texture_cache_find_005e45b0(void* tree, void*, void* output, const char* query) {
#endif
    auto* end = &static_cast<ResourceTree*>(tree)->sentinel;
    ResourceNodeBase* candidate = nullptr;
    auto* node = static_cast<volatile ResourceNodeBase*>(end)->left;
    while (node) {
        const auto* name = reinterpret_cast<const char*>(node + 1);
        if (name == query || compare_cache_names(name, query) < 0) {
            node = static_cast<volatile ResourceNodeBase*>(node)->right;
        } else {
            candidate = node;
            node = static_cast<volatile ResourceNodeBase*>(node)->left;
        }
    }
    auto* result = end;
    if (candidate) {
        const auto* name = reinterpret_cast<const char*>(candidate + 1);
        if (query != name && compare_cache_names(query, name) >= 0) result = candidate;
    }
    *static_cast<void* volatile*>(output) = result;
    return output;
}

}
