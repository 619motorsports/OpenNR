#include "../platform/msvc_alias.h"
#include "dxg_renderer_dispatch.h"

#include "runtime/rts_startup.h"

#include <windows.h>
#include <unknwn.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr::graphics {

struct DxgRendererAdapter;
struct DxgRendererAux;

void __cdecl pure_call_10085c1c();
void __cdecl seed_dxg_random_10061aa0(std::int32_t seed, std::uint32_t stream);
void __fastcall release_dxg_renderer_child_10009520(DxgRenderer*);

using Byte = std::uint8_t;
using Word = std::uint32_t;

CRITICAL_SECTION dxg_renderer_lock_100b5974;
char dxg_adapter_default_name_100b5ab8[4];

alignas(4) Byte dxg_device_cache_100c3278[0x400];
alignas(4) Byte dxg_device_cache_100c3678[0x2000];
alignas(4) Byte dxg_device_cache_100c4680[0x800];
alignas(4) Byte dxg_device_cache_100c4ea8[0x1000];
Byte* dxg_device_cache_head_100c3268;
Byte* dxg_device_cache_head_100c4e88;
Byte* dxg_device_cache_head_100c4ea0;
Byte* dxg_device_cache_head_100c56ac;
Word dxg_device_cache_count_100c3264;
Word dxg_device_cache_count_100c4e90;
Word dxg_device_cache_count_100c56b0;
Word dxg_device_cache_count_100c56b4;
Word dxg_device_cache_users_100c56b8;

namespace {

constexpr std::size_t rendererSize = 0x9dd6;
constexpr std::size_t adapterFirst = 0x7c;
constexpr std::size_t adapterStride = 0x961;
constexpr std::size_t adapterCount = 16;
constexpr std::size_t adapterObject = 0x9690;
constexpr std::size_t currentContext = 0x96a4;
constexpr std::size_t auxiliaryObject = 0x9dce;
constexpr Word one = 0x3f800000;

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(CRITICAL_SECTION) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(DxgRendererDispatch<136>) == 0x220), "");
NR_ASSERT_LAYOUT_32((sizeof(DxgRendererDispatch<132>) == 0x210), "");
NR_ASSERT_LAYOUT_32((sizeof(DxgRendererDispatch<13>) == 0x34), "");
static_assert(adapterFirst + adapterCount * adapterStride == 0x968c);
NR_ASSERT_LAYOUT_32((auxiliaryObject + sizeof(void*) == 0x9dd2), "");
NR_ASSERT_LAYOUT_32((0x9dd2 + sizeof(Word) == rendererSize), "");

template<class T>
T load(const Byte* source) {
    T value;
    std::memcpy(&value, source, sizeof(value));
    return value;
}

template<class T>
void store(Byte* target, T value) {
    std::memcpy(target, &value, sizeof(value));
}

struct WordDefault {
    std::uint16_t offset;
    Word value;
};

struct ByteDefault {
    std::uint16_t offset;
    Byte value;
};

constexpr WordDefault baseWords[] = {
    {0x11, 0}, {0x15, one}, {0x19, 0}, {0x1d, 0}, {0x21, one}, {0x25, 0},
    {0x2b, 0}, {0x35, 64}, {0x39, 640}, {0x3d, 480}, {0x41, 16},
    {0x45, 0}, {0x49, 0}, {0x4d, 0}, {0x63, 0}, {0x67, 0},
};

constexpr ByteDefault baseBytes[] = {
    {0x10, 0}, {0x29, 1}, {0x2a, 1}, {0x2f, 1}, {0x30, 0}, {0x31, 0},
    {0x32, 1}, {0x33, 1}, {0x34, 0}, {0x51, 1}, {0x52, 1},
};

constexpr WordDefault tailWords[] = {
    {0x9694, one}, {0x969c, one}, {0x9dab, 128}, {0x9daf, 128}, {0x9db8, one},
    {0x968c, 0}, {0x9690, 0}, {0x96a0, 0}, {0x96a4, 0}, {0x96a8, 0}, {0x96ac, 0},
    {0x96b0, 0}, {0x9d92, 0}, {0x9d96, 0}, {0x9d9a, 0}, {0x9da3, 5}, {0x9da7, 9},
    {0x9db3, 64}, {0x9dbc, 0x42480000}, {0x9dc0, 0x42960000}, {0x9dc6, 0},
    {0x9dca, 0}, {0x9dd2, 0x447a0000},
};

constexpr ByteDefault tailBytes[] = {
    {0x9cb4, 0}, {0x9da2, 1}, {0x9db7, 0}, {0x9dc4, 1}, {0x9dc5, 0},
};

constexpr WordDefault finalWords[] = {
    {0x9d9e, 7}, {0x57, 0}, {0x53, 0}, {0x5f, 480}, {0x5b, 640}, {0x63, 0},
    {0x67, 0}, {0x6b, 0}, {0x6f, 0}, {0x73, 640}, {0x77, 480},
};

template<class Field, std::size_t Size>
void apply_defaults(Byte* record, const Field (&fields)[Size]) {
    for (const auto& field : fields) store(record + field.offset, field.value);
}

// 10008E30. Clear 22 words and set the field at 0x2C to 1.0.
Word __cdecl default_renderer_record_10008e30(void* record) {
    std::memset(record, 0, 22 * sizeof(Word));
    store(static_cast<Byte*>(record) + 0x2c, one);
    return 0;
}

// 10008E50 and 10008ED0. Keep store order when output pointers alias.
Word __cdecl default_renderer_outputs_10008e50(Word* a, Word* b, Word* c, Word* d,
                                             Word* e, Word* f, Word* g, Word* h,
                                             Word* i, Word* j, Word* k) {
    *a = 0;
    *b = 0;
    *d = 0;
    *c = 0;
    *e = 0;
    *g = one;
    *f = 0;
    *h = 0;
    *j = 0;
    *i = one;
    *k = 0;
    return 0;
}

Word __cdecl default_renderer_outputs_10008ed0(Word* a, Word* b, Word* c, Word* d,
                                             Word* e, Word* f, Word*, Word* h,
                                             Word* i, Word* j, Word* k, Word* l, Word* m) {
    *a = 0;
    *b = 0;
    *d = 0;
    *c = 0;
    *e = 0;
    *f = 0;
    *j = 0;
    *h = 0;
    *i = one;
    *m = 0;
    *k = one;
    *l = 0;
    return 0;
}

const DxgRendererDispatch<1> auxiliaryBaseTable_10097510{{pure_call_10085c1c}};

// 10061130. Only the 4-by-4 matrix is initialized.
void set_identity_matrix(Byte* matrix) {
    for (unsigned row = 0; row < 4; ++row) {
        for (unsigned column = 0; column < 4; ++column) {
            store(matrix + (row * 4 + column) * sizeof(Word), row == column ? one : 0u);
        }
    }
}

} // namespace

// 100535F0. Publish the four cache cursors without clearing their storage.
bool __cdecl initialize_dxg_device_caches_100535f0() {
    dxg_device_cache_head_100c56ac = dxg_device_cache_100c3678;
    dxg_device_cache_head_100c4e88 = dxg_device_cache_100c4ea8;
    dxg_device_cache_head_100c3268 = dxg_device_cache_100c4680;
    dxg_device_cache_head_100c4ea0 = dxg_device_cache_100c3278;
    return true;
}

namespace {

template<std::size_t Offset, std::size_t Stride, std::size_t Size>
void release_cached_devices(Byte (&storage)[Size]) {
    for (std::size_t offset = Offset; offset < Size; offset += Stride) {
        if (auto* device = load<IUnknown*>(storage + offset)) device->Release();
    }
}

} // namespace

// 10053660. The cache entries hold COM references.
Byte __cdecl clear_dxg_device_caches_10053660() {
    release_cached_devices<8, 16>(dxg_device_cache_100c3678);
    release_cached_devices<0, 8>(dxg_device_cache_100c4ea8);
    dxg_device_cache_count_100c3264 = 0;
    std::memset(dxg_device_cache_100c3678, 0, sizeof(dxg_device_cache_100c3678));
    std::memset(dxg_device_cache_100c4ea8, 0, sizeof(dxg_device_cache_100c4ea8));
    dxg_device_cache_count_100c4e90 = 0;
    release_cached_devices<8, 16>(dxg_device_cache_100c4680);
    release_cached_devices<0, 8>(dxg_device_cache_100c3278);
    dxg_device_cache_count_100c56b4 = 0;
    std::memset(dxg_device_cache_100c4680, 0, sizeof(dxg_device_cache_100c4680));
    std::memset(dxg_device_cache_100c3278, 0, sizeof(dxg_device_cache_100c3278));
    dxg_device_cache_count_100c56b0 = 0;
    initialize_dxg_device_caches_100535f0();
    return 1;
}

// 10053620 and 10053640. Read the count again after releasing the cache.
bool __cdecl release_dxg_device_caches_10053620() {
    const auto users = dxg_device_cache_users_100c56b8;
    if (users == 0 || users >= 0x80000000u) return false;
    if (users == 1) clear_dxg_device_caches_10053660();
    --dxg_device_cache_users_100c56b8;
    return true;
}

// 10053630. The cache owner retains independently of renderer construction.
void __cdecl retain_dxg_device_caches_10053630() {
    ++dxg_device_cache_users_100c56b8;
}

// 10011590. Allocate through RTS. Leave the fourth word in each entry intact.
DxgRendererAux* __cdecl create_dxg_renderer_aux_10011590() {
    void* storage;
    if (::_memAlloc(&storage, 0x1d5d) == 0 || !storage) return nullptr;

    auto* bytes = static_cast<Byte*>(storage);
    store(bytes, &auxiliaryBaseTable_10097510);
    for (std::size_t offset = 4; offset < 0x1004; offset += 0x10) {
        std::memset(bytes + offset, 0, 3 * sizeof(Word));
    }
    set_identity_matrix(bytes + 0x1d1c);
    store(bytes, &dxg_renderer_aux_table_100974dc);
    return static_cast<DxgRendererAux*>(storage);
}

// 100115F0. This allocation has no destructor call at this site.
void __cdecl free_dxg_renderer_aux_100115f0(DxgRendererAux* auxiliary) {
    if (auxiliary) ::_memFree(auxiliary);
}

// 10009670. Detach only if this context is still active.
void __fastcall delete_dxg_render_context_10009670(DxgRenderer* renderer, void*, DxgRenderContext* context) {
    const auto* bytes = reinterpret_cast<const Byte*>(renderer);
    if (load<DxgRenderContext*>(bytes + currentContext) == context) {
        using SetContext = std::int32_t (__thiscall*)(DxgRenderer*, DxgRenderContext*);
        const auto* table = load<const Byte*>(bytes);
        load<SetContext>(table + 0x1c)(renderer, nullptr);
    }
    if (context) {
        destroy_dxg_render_context_10007bb0(context);
        ::_memFree(context);
    }
}

// 10009230. Leave every byte that the native constructor does not write intact.
DxgRenderer* __fastcall construct_dxg_renderer_10009230(DxgRenderer* renderer) {
    auto* bytes = reinterpret_cast<Byte*>(renderer);
    store(bytes, &dxg_renderer_base_table_10097238);
    store(bytes + 0x04, default_renderer_record_10008e30);
    store(bytes + 0x08, default_renderer_outputs_10008e50);
    store(bytes + 0x0c, default_renderer_outputs_10008ed0);
    apply_defaults(bytes, baseWords);
    apply_defaults(bytes, baseBytes);

    for (std::size_t i = 0; i < adapterCount; ++i) {
        auto* adapter = bytes + adapterFirst + i * adapterStride;
        store(adapter, Word{0});
        store(adapter + 4, Word{1});
        adapter[0xdc] = 0;
        store(adapter + 0x15d, Word{0});
        std::strcpy(reinterpret_cast<char*>(adapter + 0x5d), dxg_adapter_default_name_100b5ab8);
    }

    apply_defaults(bytes, tailWords);
    apply_defaults(bytes, tailBytes);
    store(bytes, &dxg_renderer_table_10097018);
    apply_defaults(bytes, finalWords);
    bytes[0x7b] = 0;

    seed_dxg_random_10061aa0(2, 0);
    InitializeCriticalSection(&dxg_renderer_lock_100b5974);
    initialize_dxg_device_caches_100535f0();
    store(bytes + auxiliaryObject, create_dxg_renderer_aux_10011590());
    return renderer;
}

// 10009480. The caller frees the renderer itself.
void __fastcall destroy_dxg_renderer_10009480(DxgRenderer* renderer) {
    auto* bytes = reinterpret_cast<Byte*>(renderer);
    auto* auxiliary = load<DxgRendererAux*>(bytes + auxiliaryObject);
    store(bytes, &dxg_renderer_table_10097018);
    free_dxg_renderer_aux_100115f0(auxiliary);
    store(bytes + auxiliaryObject, static_cast<DxgRendererAux*>(nullptr));
    release_dxg_device_caches_10053620();

    if (auto* context = load<DxgRenderContext*>(bytes + currentContext)) {
        set_dxg_renderer_context_100096a0(renderer, nullptr, nullptr);
        delete_dxg_render_context_10009670(renderer, nullptr, context);
    }
    if (auto* adapter = load<DxgRendererAdapter*>(bytes + adapterObject)) {
        using Release = bool (__thiscall*)(DxgRendererAdapter*);
        load<Release>(load<const Byte*>(reinterpret_cast<const Byte*>(adapter)) + 4)(adapter);
    }
    store(bytes + adapterObject, static_cast<DxgRendererAdapter*>(nullptr));
    DeleteCriticalSection(&dxg_renderer_lock_100b5974);
    store(bytes + 0x49, Word{0});
    dxg_active_renderer_100b5aa0 = nullptr;
    release_dxg_renderer_child_10009520(renderer);
}

} // namespace nr::graphics
