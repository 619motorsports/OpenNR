#include "track_sections.h"

#include "track_model_resources.h"
#include "core/crt_memory.h"
#include "graphics/renderer_texture_callers.h"
#include "runtime/rts.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const void* const flagger_view_006f5d48[];
extern const void* const flagger_view_006f5d5c[];
extern const void* const flagger_view_006f5d64[];
extern const void* const flagger_view_006f5d78[];
}
#define SECTION_ENTRY(main, server) server
namespace nr2003::server {
#else
namespace nr2003::core { extern std::uint8_t main_zero_state_00761000[0x84f000]; }
#define SECTION_ENTRY(main, server) main
namespace nr::physics {
#endif

namespace {

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto* section_state = server_zero_state_00760000 + (0x00d94500 - 0x00760000);
constexpr auto load_model = load_track_model_resource_005d39c0;
constexpr auto bind_texture = bind_texture_path_005d3890;
constexpr auto base_methods = flagger_view_006f5d5c;
constexpr auto start_finish_methods = flagger_view_006f5d48;
constexpr auto stop_go_methods = flagger_view_006f5d64;
constexpr auto pit_methods = flagger_view_006f5d78;
#define SCENE_NAME(field, address, text) char field[] = text;
#else
constexpr auto* section_state = nr2003::core::main_zero_state_00761000 + (0x00d95490 - 0x00761000);
constexpr auto load_model = load_track_model_resource_005d3eb0;
constexpr auto bind_texture = nr2003::menus::bind_texture_path_005d3d80;
constexpr auto base_methods = track_section_view_006f6d5c;
constexpr auto start_finish_methods = track_section_view_006f6d48;
constexpr auto stop_go_methods = track_section_view_006f6d64;
constexpr auto pit_methods = track_section_view_006f6d78;
#define SCENE_NAME(field, address, text) const auto* const field = reinterpret_cast<const char*>(track_section_view_##address);
#endif

// Main 00750C34 / Server 0074FC9C: keep each lookup and model name separate.
SCENE_NAME(checkered, 00750c34, "flag_checkered.mip")
SCENE_NAME(green, 00750c48, "flag_green.mip")
SCENE_NAME(yellow, 00750c58, "flag_yellow.mip")
SCENE_NAME(red, 00750c68, "flag_red.mip")
SCENE_NAME(white, 00750c78, "flag_white.mip")
SCENE_NAME(black, 00750c88, "flag_black.mip")
SCENE_NAME(start_finish_time, 00750c98, "timeValue")
SCENE_NAME(start_finish_waving, 00750ca4, "flagger_sf_flag_waving1_show")
SCENE_NAME(start_finish_still, 00750cc4, "show_nonanimated_flagger_sf")
SCENE_NAME(start_finish_weekend, 00750ce0, "Weekend")
SCENE_NAME(start_finish_material, 00750ce8, "flagger_sf_flag_material")
SCENE_NAME(stop_go_0, 00750d04, "flagger_stopgo_0.3do")
SCENE_NAME(stop_go_model_0, 00750d1c, "flagger_stopgo_0.3do")
SCENE_NAME(stop_go_1, 00750d34, "flagger_stopgo_1.3do")
SCENE_NAME(stop_go_model_1, 00750d4c, "flagger_stopgo_1.3do")
SCENE_NAME(stop_go_time, 00750d64, "timeValue")
SCENE_NAME(stop_go_weekend, 00750d70, "Weekend")
SCENE_NAME(pit_0, 00750d78, "flagger_pit_0.3do")
SCENE_NAME(pit_model_0, 00750d8c, "flagger_pit_0.3do")
SCENE_NAME(pit_1, 00750da0, "flagger_pit_1.3do")
SCENE_NAME(pit_model_1, 00750db4, "flagger_pit_1.3do")
SCENE_NAME(pit_green, 00750dc8, "flag_green.mip")
SCENE_NAME(pit_red, 00750dd8, "flag_red.mip")
SCENE_NAME(pit_time, 00750de8, "timeValue")
SCENE_NAME(pit_waving, 00750df4, "flagger_pf_flag_waving1_show")
SCENE_NAME(pit_still, 00750e14, "show_nonanimated_flagger_pit")
SCENE_NAME(pit_weekend, 00750e34, "Weekend")
SCENE_NAME(pit_material, 00750e3c, "flagger_pit_flag_material")
#undef SCENE_NAME

#pragma pack(push, 1)
template<class T> struct PackedField { T value; };
#pragma pack(pop)

template<class T>
volatile T& field(void* base, unsigned offset) {
    return reinterpret_cast<volatile PackedField<T>*>(static_cast<std::uint8_t*>(base) + offset)->value;
}
template<class T>
const volatile T& field(const void* base, unsigned offset) {
    return reinterpret_cast<const volatile PackedField<T>*>(static_cast<const std::uint8_t*>(base) + offset)->value;
}

void* volatile& slot(unsigned offset) { return field<void*>(section_state, offset); }
void** output_slot(void* volatile& value) { return const_cast<void**>(&value); }

template<class Method>
Method method(void* receiver, unsigned offset) {
    return reinterpret_cast<Method>(field<void*>(field<void*>(receiver, 0), offset));
}
using QueryTransform = std::uint32_t (__thiscall*)(void*, unsigned, void**);
using QueryNamed = std::uint32_t (__thiscall*)(void*, const char*, void**);
using QueryChild = std::uint32_t (__thiscall*)(void*, void**);
using SetValue = void (__thiscall*)(void*, float);
using Attach = void (__thiscall*)(void*, void*);

const char* resource_name(const void* object) {
    return field<const char*>(field<const void*>(object, 0x50), 0x0c);
}

bool names_equal(const char* actual, const char* expected) {
    while (*actual == *expected) {
        if (*expected == '\0') return true;
        ++actual;
        ++expected;
    }
    return false;
}

void copy_name(char* output, const char* source) {
    char value;
    do { value = *source++; *output++ = value; } while (value != 0);
}

bool texture(const char* name, unsigned offset) {
    return bind_texture(name, output_slot(slot(offset))) != 0;
}

bool transform(void* volatile& model, unsigned offset) {
    auto* const current = model;
    return method<QueryTransform>(current, 0x1c)(current, 0, output_slot(slot(offset))) == 1;
}

void lookup_control(void* volatile& model, const char* name, unsigned offset) {
    auto* const current = model;
    auto& control = slot(offset);
    if (method<QueryNamed>(current, 0x24)(current, name, output_slot(control)) == 1) {
        auto* const receiver = control;
        method<SetValue>(receiver, 0)(receiver, 0.0f);
    } else {
        control = nullptr;
    }
}

void lookup_material(void* volatile& model, const char* name, unsigned control_offset, unsigned child_offset) {
    auto* const current = model;
    auto& control = slot(control_offset);
    if (method<QueryNamed>(current, 0x28)(current, name, output_slot(control)) == 1) {
        auto* const receiver = control;
        auto& child = slot(child_offset);
        if (method<QueryChild>(receiver, 4)(receiver, output_slot(child)) != 1) child = nullptr;
    } else {
        control = nullptr;
    }
}

void* allocate_row(unsigned bytes) {
    void* row = nullptr;
    return static_cast<int>(::_memAlloc(&row, bytes)) != 0 ? row : nullptr;
}

// The six source coordinates are doubles. Each row stores them as floats.
void row_coordinates(void* row, unsigned offset, const void* object) {
    for (unsigned i = 0; i < 6; ++i)
        field<float>(row, offset + 4 * i) = static_cast<float>(field<double>(object, 0x0c + 8 * i));
}

void attach_row(void* volatile& model, void* row) {
    auto* const current = model;
    method<Attach>(current, 0x0c)(current, row);
}

bool match_variant(const char* actual, const char* first, const char* second, unsigned& index) {
    if (names_equal(actual, first)) {
        index = 0;
        return true;
    }
    if (names_equal(actual, second)) {
        index = 1;
        return true;
    }
    return false;
}
}

// Main 00598920 / Server 00598430.
std::uint32_t __cdecl SECTION_ENTRY(recognize_start_finish_flagger_00598920, recognize_start_finish_flagger_00598430)(
    const void* object) {
    char name[128];
    if (!copy_flagger_model_name_00412c10(1, name) || !names_equal(resource_name(object), name)) {
        if (!copy_flagger_model_name_00412c10(2, name) || !names_equal(resource_name(object), name)) return 0;
    }
    auto& model = slot(0x1b8);
    if (load_model(name, &model, 0, 0) != 1) return 0;
    if (texture(checkered, 0x1e8) && texture(green, 0x1d8) && texture(yellow, 0x1e0) &&
        texture(red, 0x1e4) && texture(white, 0x1dc) && texture(black, 0x1ec) && transform(model, 0x1d4)) {
        lookup_control(model, start_finish_time, 0x1bc);
        lookup_control(model, start_finish_waving, 0x1c0);
        lookup_control(model, start_finish_still, 0x1c8);
        lookup_control(model, start_finish_weekend, 0x1c4);
        lookup_material(model, start_finish_material, 0x1cc, 0x1d0);
        auto* const row = allocate_row(0x43);
        if (row) {
            row_coordinates(row, 0x24, object);
            field<const void*>(row, 0) = base_methods;
            field<const void*>(row, 0) = start_finish_methods;
            field<void*>(row, 0x08) = model;
            field<void*>(row, 0x0c) = slot(0x1d4);
            field<void*>(row, 0x10) = slot(0x1bc);
            field<void*>(row, 0x14) = slot(0x1c0);
            field<void*>(row, 0x18) = slot(0x1cc);
            field<void*>(row, 0x1c) = slot(0x1c4);
            field<void*>(row, 0x20) = slot(0x1c8);
            slot(0x1f0) = row;
            attach_row(model, row);
            return 1;
        }
        slot(0x1f0) = nullptr;
    }
    SECTION_ENTRY(clear_start_finish_flagger_005985c0, clear_start_finish_flagger_005980d0)();
    return 0;
}

// Main 00598C70 / Server 00598780.
std::uint32_t __cdecl SECTION_ENTRY(recognize_stop_go_flagger_00598c70, recognize_stop_go_flagger_00598780)(
    const void* object) {
    unsigned index;
    if (!match_variant(resource_name(object), stop_go_0, stop_go_1, index)) return 0;
    const unsigned offset = index * 4;
    char name[128];
    copy_name(name, index == 0 ? stop_go_model_0 : stop_go_model_1);
    auto& model = slot(0x40 + offset);
    if (load_model(name, &model, 0, 0) != 1) return 0;
    if (transform(model, 0x6c + offset)) {
        lookup_control(model, stop_go_time, 0xa0 + offset);
        lookup_control(model, stop_go_weekend, 0x20 + offset);
        auto* const row = allocate_row(0x36);
        if (row) {
            row_coordinates(row, 0x18, object);
            field<const void*>(row, 0) = base_methods;
            field<const void*>(row, 0) = stop_go_methods;
            field<void*>(row, 0x08) = model;
            field<void*>(row, 0x0c) = slot(0x6c + offset);
            field<void*>(row, 0x10) = slot(0xa0 + offset);
            field<void*>(row, 0x14) = slot(0x20 + offset);
            slot(0x98 + offset) = row;
            attach_row(model, row);
            return 1;
        }
        slot(0x98 + offset) = nullptr;
    }
    SECTION_ENTRY(clear_stop_go_flagger_005986e0, clear_stop_go_flagger_005981f0)(index);
    return 0;
}

// Main 00598E20 / Server 00598930.
std::uint32_t __cdecl SECTION_ENTRY(recognize_pit_flagger_00598e20, recognize_pit_flagger_00598930)(const void* object) {
    unsigned index;
    if (!match_variant(resource_name(object), pit_0, pit_1, index)) return 0;
    const unsigned offset = index * 4;
    char name[128];
    copy_name(name, index == 0 ? pit_model_0 : pit_model_1);
    auto& model = slot(0x14 + offset);
    if (load_model(name, &model, 0, 0) != 1) return 0;
    if ((slot(0x1f4) || texture(pit_green, 0x1f4)) &&
        (slot(0x1f8) || texture(pit_red, 0x1f8)) && transform(model, 0x84 + offset)) {
        lookup_control(model, pit_time, 0x58 + offset);
        lookup_control(model, pit_waving, 0x50 + offset);
        lookup_control(model, pit_still, 0x38 + offset);
        lookup_control(model, pit_weekend, 0x74 + offset);
        lookup_material(model, pit_material, 0x48 + offset, 0x7c + offset);
        auto* const row = allocate_row(0x42);
        if (row) {
            row_coordinates(row, 0x24, object);
            field<const void*>(row, 0) = base_methods;
            field<const void*>(row, 0) = pit_methods;
            field<void*>(row, 0x08) = model;
            field<void*>(row, 0x0c) = slot(0x84 + offset);
            field<void*>(row, 0x10) = slot(0x58 + offset);
            field<void*>(row, 0x14) = slot(0x50 + offset);
            field<void*>(row, 0x18) = slot(0x48 + offset);
            field<void*>(row, 0x1c) = slot(0x74 + offset);
            field<void*>(row, 0x20) = slot(0x38 + offset);
            slot(0x28 + offset) = row;
            attach_row(model, row);
            return 1;
        }
        slot(0x28 + offset) = nullptr;
    }
    SECTION_ENTRY(clear_pit_flagger_00598770, clear_pit_flagger_00598280)(index);
    return 0;
}

// Main 00598820 / Server 00598330. Consumed rows leave the current index unchanged.
std::uint32_t __cdecl SECTION_ENTRY(initialize_track_sections_00598820, initialize_track_sections_00598330)(
    const void* object_list) {
    if (initialize_flagger_profiles_00412be0() == 0) return 0;
    if (slot(0x1b8)) SECTION_ENTRY(release_start_finish_flagger_005985a0, release_start_finish_flagger_005980b0)(0);
    for (std::int32_t i = 0; i < 2; ++i) {
        if (slot(0x40 + 4 * i))
            SECTION_ENTRY(release_stop_go_flagger_005986b0, release_stop_go_flagger_005981c0)(0, i);
    }
    for (std::int32_t i = 0; i < 2; ++i) {
        if (slot(0x14 + 4 * i))
            SECTION_ENTRY(release_pit_flagger_00598740, release_pit_flagger_00598250)(0, i);
    }

    auto& count = field<std::int32_t>(const_cast<void*>(object_list), 0x14);
    auto& table = field<void**>(object_list, 0x18);
    for (std::int32_t i = 0; i < count;) {
        auto read_object = [&]() { return static_cast<void* volatile*>(table)[i]; };
        auto* const object = read_object();
        if (object && field<void*>(object, 0x50) &&
            (SECTION_ENTRY(recognize_start_finish_flagger_00598920, recognize_start_finish_flagger_00598430)(object) ||
             SECTION_ENTRY(recognize_stop_go_flagger_00598c70, recognize_stop_go_flagger_00598780)(read_object()) ||
             SECTION_ENTRY(recognize_pit_flagger_00598e20, recognize_pit_flagger_00598930)(read_object()))) {
            PersistentObject::release(static_cast<PersistentObject*>(read_object()));
            const auto last = count - 1;
            if (i < last) {
                auto** const rows = table;
                nr2003::core::crt_move_006c5390(rows + i, rows + i + 1, (last - i) * sizeof(void*));
            }
            count = count - 1;
        } else {
            ++i;
        }
    }
    return 1;
}

}
#undef SECTION_ENTRY
