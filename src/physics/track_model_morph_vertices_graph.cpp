#include "track_model_morph_vertices.h"
#include "rts_persistent_fields.h"
#include <intrin.h>
#include <initializer_list>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr::physics {
using namespace persistent_detail;
using U = std::uint32_t;
namespace {
template<class T> T method(void* object, U offset) {
    return reinterpret_cast<T>(word(pointer(word(object)), offset));
}
}
void* __fastcall clone_model_morph_vertices_005dc7e0(void* object, void*, void* context) {
    auto* original = object;
    auto* captured = context;
    using Lookup = void*(__thiscall*)(void*, void*);
    if (auto* found = method<Lookup>(captured, 0xc)(captured, original)) return found;
    auto* clone = create_model_morph_vertices_005d82c0();
    if (!clone) return nullptr;
    if (!static_cast<std::uint8_t>(copy_model_morph_vertices_005dbb10(original, nullptr, clone, captured))) {
        PersistentObject::release(static_cast<PersistentObject*>(clone));
        return nullptr;
    }
    using Publish = void(__thiscall*)(void*, void*, void*);
    method<Publish>(captured, 8)(captured, original, clone);
    return clone;
}

// Main 005DBA00.
void* __fastcall build_model_morph_vertices_005dba00(void* object, void*, void* builder) {
    auto* target = create_model_morph_vertices_005d82c0();
    if (!target) return nullptr;
    using GetCount = U(__thiscall*)(void*);
    word(target, 0x0c) = method<GetCount>(builder, 8)(builder);
    word(target, 0x10) = word(object, 0x10);
    for (U row = 0; static_cast<std::int32_t>(row) < static_cast<std::int32_t>(word(object, 0x10)); ++row) {
        for (const U channel_offset : {0x14u, 0x18u, 0x1cu, 0x24u, 0x28u, 0x2cu}) {
            auto* channel = nr2003::menus::allocate_vertex_channel_005da010(word(target, 0x0c));
            word(pointer(word(target, channel_offset)), row * 4u) = address(channel);
        }
    }
    struct Visitor {
        void* const* table;
        void* target;
        void* source;
    } visitor{ morph_vertex_visitor_table_006f8780, target, object };
    using Visit = void(__thiscall*)(void*, void*);
    method<Visit>(builder, 0x0c)(builder, &visitor);
    return target;
}

__declspec(noinline) void __fastcall visit_morph_vertices_005db950(void* object, void*, U, U, U, U) {
    auto* original = object;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    auto* target = pointer(word(original, 4));
    if (static_cast<std::int32_t>(word(target, 0x10)) <= 0) return;
    U source_index = home[1];
    const U destination_index = home[0];
    U row = 0;
    do {
        auto* source = pointer(word(original, 8));
        auto* to = pointer(word(pointer(word(target, 0x14)), row * 4u));
        auto* from = pointer(word(pointer(word(source, 0x14)), row * 4u));
        word(to, destination_index * 8u) = word(from, source_index * 8u);
        source_index = home[1];
        word(to, destination_index * 8u + 4u) = word(from, source_index * 8u + 4u);

        source = pointer(word(original, 8));
        target = pointer(word(original, 4));
        from = pointer(word(pointer(word(source, 0x18)), row * 4u));
        to = pointer(word(pointer(word(target, 0x18)), row * 4u));
        word(to, destination_index * 8u) = word(from, source_index * 8u);
        source_index = home[1];
        word(to, destination_index * 8u + 4u) = word(from, source_index * 8u + 4u);

        source = pointer(word(original, 8));
        from = pointer(word(pointer(word(source, 0x1c)), row * 4u));
        target = pointer(word(original, 4));
        auto* column = pointer(word(target, 0x1c));
        const auto lower = word(from, source_index * 8u);
        to = pointer(word(column, row * 4u));
        word(to, destination_index * 8u) = lower;
        source_index = home[1];
        word(to, destination_index * 8u + 4u) = word(from, source_index * 8u + 4u);
        target = pointer(word(original, 4));
        ++row;
    } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(word(target, 0x10)));
}
U __fastcall morph_vertices_count_005dbad0(void* object) { return word(object, 0xc); }

// Main 005DBAE0.
void __fastcall morph_vertices_coordinates_005dbae0(void* object, void*, U index, float* out) {
    const auto* x_channel = reinterpret_cast<const double*>(word(pointer(word(object, 0x14))));
    out[0] = static_cast<float>(x_channel[index]);
    const auto* y_channel = reinterpret_cast<const double*>(word(pointer(word(object, 0x18))));
    out[1] = static_cast<float>(y_channel[index]);
    const auto* z_channel = reinterpret_cast<const double*>(word(pointer(word(object, 0x1c))));
    out[2] = static_cast<float>(z_channel[index]);
}

__declspec(noinline) void __fastcall describe_model_morph_vertices_005dc790(void* object, void*, void*) {
    auto* original = object;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    auto* context = pointer(home[0]);
    nr2003::menus::begin_renderer_description_005d8b90(const_cast<U*>(home), nullptr, context, original);
    auto* indent = add(context, 4);
    nr2003::menus::renderer_diagnostic_006c75a5(morph_vertices_count_format_00754ad8, indent, word(original, 0x0c));
    nr2003::menus::renderer_diagnostic_006c75a5(morph_keyframes_count_format_00754af0, indent, word(original, 0x10));
    nr2003::menus::end_renderer_description_005d8be0(const_cast<U*>(home));
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
