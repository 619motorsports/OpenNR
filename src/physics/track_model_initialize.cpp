#include "track_model_resources.h"
#include "track_startup.h"
#include "pit_lane_query.h"
#include "core/game_main.h"
#include "core/profile_series.h"

#include "core/game_background.h"
#include "core/series_flag.h"
#include "graphics/renderer_texture_callers.h"

#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#include "graphics/server_startup_image.h"
#include "runtime/rts_startup.h"
#else
#include "core/car_resources.h"
#include "core/embedded_car_interface.h"
#include "graphics/main_image.h"
#include "menus/session_profile.h"
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const char* volatile track_model_group_names_0071e8d0[];
extern const char* volatile track_model_action_names_0074ab20[];
extern char track_model_directory_0074ab54[];
extern char track_model_time_key_0074ab5c[];
extern char track_model_paint_key_0074ab68[];
extern char track_model_time_key_0074ab74[];
extern char track_model_paint_key_0074ab80[];
std::uint32_t __cdecl mode_0056ddc0();
void __cdecl release_track_models_00525380();
std::uint32_t __cdecl initialize_track_model_group_005256e0(std::uint8_t*, const char*);
std::uint32_t __cdecl car_context_004233a0();
bool __cdecl allows_class_0056bc60(std::int32_t, std::int32_t);
extern std::int32_t camera_class_slots_0072133c[5];
}
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
extern std::uint8_t foreground_class_slots_0072233c[];
}
#endif

namespace {
using namespace nr::physics;

#if defined(NR2003_SERVER_FOREGROUND)
using namespace nr2003::server;
constexpr auto* pit_map = server_zero_state_00760000 + (0x00bdae08 - 0x00760000);
constexpr auto* model_groups = server_zero_state_00760000 + 0xf0;
void* volatile& shared_texture() {
    return *reinterpret_cast<void* volatile*>(server_zero_state_00760000 + (0x00bd68dc - 0x00760000));
}
constexpr auto* group_names = track_model_group_names_0071e8d0;
constexpr auto* action_names = track_model_action_names_0074ab20;
constexpr auto* model_directory = track_model_directory_0074ab54;
constexpr auto* first_time_key = track_model_time_key_0074ab5c;
constexpr auto* first_paint_key = track_model_paint_key_0074ab68;
constexpr auto* second_time_key = track_model_time_key_0074ab74;
constexpr auto* second_paint_key = track_model_paint_key_0074ab80;
constexpr auto initialize_group = nr2003::server::initialize_track_model_group_005256e0;
constexpr auto load_resource = load_track_model_resource_005d39c0;
constexpr auto release_models = release_track_models_00525380;
constexpr auto mode = mode_0056ddc0;
auto change_directory(const char* path) { return ::fileChDir(path); }
auto home_directory() { return ::fileGetHomeDir(); }
#else
constexpr auto* model_groups = track_model_groups_00761080;
void* volatile& shared_texture() { return track_model_shared_00bd786c; }
constexpr auto* group_names = track_model_group_names_0071f8d0;
constexpr auto* action_names = track_model_action_names_0074bab8;
constexpr auto* model_directory = track_model_directory_0074baec;
constexpr auto* first_time_key = track_model_time_key_0074baf4;
constexpr auto* first_paint_key = track_model_paint_key_0074bb00;
constexpr auto* second_time_key = track_model_time_key_0074bb0c;
constexpr auto* second_paint_key = track_model_paint_key_0074bb18;
constexpr auto initialize_group = initialize_track_model_group_00525bd0;
constexpr auto load_resource = load_track_model_resource_005d3eb0;
constexpr auto release_models = release_track_models_00525870;
constexpr auto mode = nr2003::core::mode_0056e2b0;
constexpr auto change_directory = nr2003::core::file_change_directory_005cfd14;
constexpr auto home_directory = nr2003::core::file_home_directory_005cfd1a;
#endif

#pragma pack(push, 1)
struct ReferenceSlot {
    void* volatile value;
};
#pragma pack(pop)
static_assert(sizeof(ReferenceSlot) == 4);

ReferenceSlot& slot(std::uint8_t* address) {
    return *reinterpret_cast<ReferenceSlot*>(address);
}

std::int32_t query(void* object, unsigned entry, const char* name, ReferenceSlot& output) {
    using Query = std::int32_t (__thiscall*)(void*, const char*, void* volatile*);
    auto* table = *static_cast<void***>(object);
    return reinterpret_cast<Query>(table[entry])(object, name, &output.value);
}

void assign(void* object, void* value) {
    using Assign = void (__thiscall*)(void*, void*);
    auto* table = *static_cast<void***>(object);
    reinterpret_cast<Assign>(table[0])(object, value);
}

std::int32_t capture(void* object, void* volatile* output) {
    using Capture = std::int32_t (__thiscall*)(void*, void* volatile*);
    auto* table = *static_cast<void***>(object);
    return reinterpret_cast<Capture>(table[1])(object, output);
}

void release(void* object) {
    using Release = void (__thiscall*)(void*);
    auto* table = *static_cast<void***>(object);
    reinterpret_cast<Release>(table[1])(object);
}

void initialize_bank(std::uint8_t* group, unsigned root_offset, unsigned value_offset,
                     const char* time_key, const char* paint_key, void* volatile& temporary) {
    auto& root = slot(group + root_offset);
    auto& time = slot(group + value_offset);
    if (query(root.value, 9, time_key, time) == 1) assign(time.value, nullptr);
    else time.value = nullptr;

    unsigned found = 0;
    for (unsigned candidate = 0; candidate < 3; ++candidate) {
        auto* object = root.value;
        const auto* name = action_names[candidate];
        auto& action = slot(group + value_offset + 8 + found * 4);
        if (query(object, 9, name, action) == 1) {
            assign(action.value, nullptr);
            *reinterpret_cast<volatile std::uint8_t*>(group + value_offset + 16 + found) =
                static_cast<std::uint8_t>(candidate);
            if (++found == 2) break;
        }
    }
    while (found < 2) {
        slot(group + value_offset + 8 + found * 4).value = nullptr;
        *reinterpret_cast<volatile std::uint8_t*>(group + value_offset + 16 + found) = 0xFF;
        ++found;
    }

    auto& paint = slot(group + value_offset + 4);
    if (query(root.value, 10, paint_key, paint) != 1) {
        paint.value = nullptr;
        return;
    }
    auto* shared = shared_texture();
    auto* object = paint.value;
    if (shared == nullptr) {
        if (capture(object, &shared_texture()) != 1)
            shared_texture() = nullptr;
    } else {
        if (capture(object, &temporary) == 1) {
            release(temporary);
            auto* current = paint.value;
            auto* value = shared_texture();
            assign(current, value);
        }
    }
}

}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr2003::core {
#endif

namespace {
using nr2003::core::background_detail::background_field;

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto* session_model_cell(std::uint32_t address) {
    return server_zero_state_00760000 + (address - 0x00760000);
}

constexpr auto* class_views = session_model_cell(0x00871768);
constexpr auto* paint_textures = session_model_cell(0x00871730);
constexpr auto* crew_textures = session_model_cell(0x008716f8);
constexpr auto* resource_slots = session_model_cell(0x00875d7c);
constexpr auto* scene = session_model_cell(0x00c711d0);
constexpr auto class_allowed = allows_class_0056bc60;
auto total_physical() { return ::memTotalPhysical(); }
auto open_series_file(::PapyFile** file, const char* name) { return ::libfileOpenRead(file, name); }
auto close_series_file(::PapyFile* file) { return ::fileClose(file); }
constexpr auto read_series_texture = load_texture_file_005d36c0;
constexpr auto load_photo = load_startup_image_path_005d3590;
using SeriesFile = ::PapyFile;
using TextureFile = ::PapyFile;
using ClassPhoto = StartupImage;

std::int32_t class_slot_count_00427a30(std::int32_t car_class) {
    return static_cast<const volatile std::int32_t*>(camera_class_slots_0072133c)[car_class];
}

const char* series_root() { return "series"; }

const char* selected_series_directory() {
    using core::SeriesRecord;
    using core::SeriesState;
    auto* const state = session_model_cell(0x00c5b350);
    const auto selected = background_field<std::int32_t>(state, offsetof(SeriesState, selected));
    if (selected >= background_field<std::int32_t>(state, offsetof(SeriesState, count)))
        return reinterpret_cast<const char*>(state + offsetof(SeriesState, missing_directory));
    const auto offset = offsetof(SeriesState, records) + offsetof(SeriesRecord, directory) +
        static_cast<std::uint32_t>(selected) * sizeof(SeriesRecord);
    return reinterpret_cast<const char*>(state + offset);
}
#else
constexpr auto* session_model_cell(std::uint32_t address) {
    return main_zero_state_00761000 + (address - 0x00761000);
}

constexpr auto* class_views = session_model_cell(0x008726f8);
constexpr auto* paint_textures = session_model_cell(0x008726c0);
constexpr auto* crew_textures = session_model_cell(0x00872688);
constexpr auto* resource_slots = session_model_cell(0x00876d0c);
constexpr auto* scene = session_model_cell(0x00c72160);
constexpr auto class_allowed = allows_class_0056c150;
constexpr auto total_physical = session_total_physical_005cfd6e;
constexpr auto open_series_file = file_open_read_005cfd0e;
constexpr auto close_series_file = file_close_005cfd08;
constexpr auto read_series_texture = menus::load_texture_file_005d3bb0;
constexpr auto load_photo = menus::load_named_stp_005d3a80;
using SeriesFile = PapyFile;
using TextureFile = menus::PapyFile;
using ClassPhoto = void;

std::int32_t class_slot_count_00427a30(std::int32_t car_class) {
    return reinterpret_cast<const volatile std::int32_t*>(foreground_class_slots_0072233c)[car_class];
}

constexpr auto series_root = series_root_0056c020;
const char* selected_series_directory() { return series_directory_0056c0c0(-1); }
#endif

std::uint8_t* class_view(std::int32_t car_class, std::int32_t slot_index) {
    return class_views + (4 * car_class + slot_index) * 0x380;
}

std::uint32_t initialize_class_view_0042b030(std::int32_t car_class, std::int32_t slot_index) {
    auto* const view = class_view(car_class, slot_index);
    const auto context = car_context_004233a0();
    std::memset(view, 0, 0x380);
    ClassModelRequest request{context, slot_index, car_class};
    background_field<std::int32_t>(view, 0) = car_class;
    return car_class == 0 ? initialize_pace_car_model_00429370(view, &request)
                          : initialize_race_car_model_00429a80(view, &request);
}

void release_class_view_0042b0c0(std::int32_t car_class, std::int32_t slot_index) {
    nr2003::core::background_detail::release_class_view(class_view(car_class, slot_index), scene);
}

bool enter_selected_series_directory() {
    return change_directory(home_directory()) != 0 && change_directory(series_root()) != 0 &&
        change_directory(selected_series_directory()) != 0;
}

void* load_series_texture_00428590(const char* name) {
    if (!enter_selected_series_directory()) return nullptr;
    void* texture = nullptr;
    auto* file = reinterpret_cast<SeriesFile*>(const_cast<char*>(name));
    auto& current_file = static_cast<SeriesFile* volatile&>(file);
    if (open_series_file(&file, name) != 1) return nullptr;
    const auto loaded = read_series_texture(reinterpret_cast<TextureFile*>(current_file), &texture, 1, 0, 1);
    close_series_file(current_file);
    return loaded ? texture : nullptr;
}

// Main 00722C38 / Server 00721C38.
const char* volatile paint_names[]{
    "paintjob01.mip", "paintjob02.mip", "paintjob03.mip", "paintjob04.mip",
    "paintjob05.mip", "paintjob06.mip", "paintjob07.mip", "paintjob08.mip",
};
// Main 00722CB8 / Server 00721CB8.
const char* volatile crew_names[]{
    "crew01.mip", "crew02.mip", "crew03.mip", "crew04.mip",
    "crew05.mip", "crew06.mip", "crew07.mip", "crew08.mip",
};
constexpr struct {
    unsigned offset;
    const char* name;
} damage_maps[]{
    {4, "num_roof.stp"}, {12, "num_bumper.stp"},
    {8, "num_doors.stp"}, {16, "num_bumper_rear.stp"},
};
}

// 0042AE00. Photo load results do not change the texture result.
__declspec(noinline) std::uint32_t __cdecl initialize_class_resources_0042ae00() {
    const std::int32_t total = static_cast<std::uint8_t>(mode()) != 0 ? 1
        : (total_physical() > 0x06000000u ? 8 : 4);
    auto& count = background_field<std::int32_t>(resource_slots, 0);
    count = total;
    const auto step = 8 / total;
    bool loaded = true;
    std::int32_t index = 0;
    do {
        const auto* const paint_name = paint_names[index];
        auto* const paint = paint_name ? load_series_texture_00428590(paint_name) : nullptr;
        background_field<void*>(paint_textures, index * 4u) = paint;
        if (!paint) loaded = false;
        const auto* const crew_name = crew_names[index];
        auto* const crew = crew_name ? load_series_texture_00428590(crew_name) : nullptr;
        background_field<void*>(crew_textures, index * 4u) = crew;
        if (!crew) loaded = false;
        index += step;
    } while (index < count);

    if (enter_selected_series_directory()) {
        for (const auto& map : damage_maps) {
            auto& slot = background_field<ClassPhoto*>(resource_slots, map.offset);
            load_photo(map.name, const_cast<ClassPhoto**>(&slot));
        }
        if (loaded) return 1;
    } else {
        for (const auto& map : damage_maps)
            background_field<ClassPhoto*>(resource_slots, map.offset) = nullptr;
    }
    nr2003::core::background_detail::release_class_resources(paint_textures, crew_textures, resource_slots);
    count = 0;
    return 0;
}

// 0042AD40. A failed class load takes the retry limit from the last prior allowed class.
void __cdecl initialize_session_track_models_0042ad40(void* result, void*) {
    auto& loaded = *static_cast<volatile std::uint32_t*>(result);
    for (std::int32_t car_class = 0; car_class != 5; ++car_class) {
        if (!class_allowed(car_class, -1)) continue;
        (void)class_slot_count_00427a30(car_class); // Stock reads the count but starts with one slot.
        std::int32_t limit = 1;
        for (std::int32_t slot_index = 0; slot_index < limit; ++slot_index) {
            if (initialize_class_view_0042b030(car_class, slot_index) != 0) continue;
            for (auto prior_slot = slot_index; prior_slot > 0;)
                release_class_view_0042b0c0(car_class, --prior_slot);
            for (std::int32_t prior_class = 0; prior_class < car_class; ++prior_class) {
                if (!class_allowed(prior_class, -1)) continue;
                limit = class_slot_count_00427a30(prior_class);
                for (std::int32_t prior_slot = 0; prior_slot < limit; ++prior_slot)
                    release_class_view_0042b0c0(prior_class, prior_slot);
            }
            loaded = 0;
        }
    }
    loaded = initialize_class_resources_0042ae00() != 0;
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

// server.exe 00525020..00525376.
std::uint32_t __cdecl initialize_track_models_00525020() {
#else
namespace nr::physics {

// NR2003.exe 00536160..00536162.
std::int32_t __thiscall PitLaneMap::count_00536160() {
    return *reinterpret_cast<volatile std::int32_t*>(&value_00);
}

// NR2003.exe 00525510..00525866.
std::uint32_t __cdecl initialize_track_models_00525510() {
#endif
    bool first = false, second = false;
#if defined(NR2003_SERVER_FOREGROUND)
    const auto count = *reinterpret_cast<const volatile std::int32_t*>(pit_map);
#else
    const auto count = pit_lane_map_00bdbd98.count_00536160();
#endif
    auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - 1u);
    while (index >= 0) {
#if defined(NR2003_SERVER_FOREGROUND)
        const auto* segment = reinterpret_cast<PitLaneSegment*>(
            pit_map + offsetof(PitLaneMap, segments) + static_cast<std::uint32_t>(index) * sizeof(PitLaneSegment));
#else
        const auto* segment = pit_lane_map_00bdbd98.segment_00536260(index);
#endif
        if (*reinterpret_cast<const volatile std::uint8_t*>(segment->unknown_08) == 0) first = true;
        else second = true;
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) - 1u);
    }
    release_models();
    if (static_cast<std::uint8_t>(mode()) != 0) return 1;
    if (change_directory(home_directory()) == 0) return 1;
    if (change_directory(model_directory) == 0) return 1;

    auto* group = model_groups;
    for (index = 0; index < nr::physics::track_model_group_count_0040ecf0(); ++index, group += 0x370) {
        const auto* name = group_names[index];
        initialize_group(group, name);
    }
    group = model_groups;
    // Each bank reuses its own capture slot across groups.
    void* volatile temporary[2];
    for (index = 0; index < nr::physics::track_model_group_count_0040ecf0(); ++index, group += 0x370) {
        for (unsigned entry = 0; entry < 48; ++entry) {
            slot(group + 0x11A + entry * 4).value = nullptr;
            slot(group + 0x44 + entry * 4).value = nullptr;
        }
        if (first && *reinterpret_cast<volatile std::uint8_t*>(group) != 0 &&
            load_resource(reinterpret_cast<const char*>(group), &slot(group + 0x40).value, 0, 0) == 1)
            initialize_bank(group, 0x40, 0x104, first_time_key, first_paint_key, temporary[0]);
        if (second && *reinterpret_cast<volatile std::uint8_t*>(group + 0x20) != 0 &&
            load_resource(reinterpret_cast<const char*>(group + 0x20), &slot(group + 0x116).value, 0, 0) == 1)
            initialize_bank(group, 0x116, 0x1DA, second_time_key, second_paint_key, temporary[1]);
    }
    return 1;
}

}
