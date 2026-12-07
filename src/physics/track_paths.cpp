#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include <cstring>
#include "coefficient_loader.h"
#include "runtime/rts.h"
#include "track_frame.h"
#include "track_path_startup_state.h"
#include "track_path_geometry.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "runtime/rts_startup.h"
#include <cstdint>

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern float track_surface_scale_0074b3d4;

float __cdecl track_length_0051692a();
double __cdecl crt_floor_006c4b4f(double);

// Server 007483E0 contains a pointer to 00B8E290, not the rows themselves.
std::uint8_t* volatile track_notify_rows_007483e0 =
    server_zero_state_00760000 + (0x00b8e290 - 0x00760000);

namespace {
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

constexpr std::uint8_t* path_state(std::uint32_t address) {
    return server_zero_state_00760000 + (address - 0x00760000);
}

__forceinline void* volatile& path_buffer(std::uint32_t address) {
    return *reinterpret_cast<void* volatile*>(path_state(address));
}
}

#pragma runtime_checks("", off)
// Server 0050CE80. Reload the saved scale after freeing the scratch buffer.
__declspec(noinline) void __cdecl release_track_path_scratch_0050ce80() {
    void* const scratch = path_buffer(0x00b8eb60);
    if (scratch) ::_memFree(scratch);
    const auto scale = *reinterpret_cast<const volatile std::uint32_t*>(path_state(0x00b8eb38));
    if (scratch) path_buffer(0x00b8eb60) = nullptr;
    *reinterpret_cast<volatile std::uint32_t*>(&track_surface_scale_0074b3d4) = scale;
}

struct TrackPathSpline {
    void __thiscall release_00526680();
};

// Server 00526680. The receiver stays fixed across the free call.
__declspec(noinline) void __thiscall TrackPathSpline::release_00526680() {
    auto& buffer = *reinterpret_cast<void* volatile*>(reinterpret_cast<std::uintptr_t>(this) + 0x18);
    void* const allocation = buffer;
    if (allocation) ::_memFree(allocation);
    buffer = nullptr;
}

// Server 0050C3C0. Null paths do not reach the RTS free import.
__declspec(noinline) void __cdecl delete_track_path_0050c3c0(void* path) {
    if (path) ::_memFree(path);
}

// Server 0050CB60. Load each next buffer before clearing the previous slot.
void __cdecl release_track_paths_0050cb60() {
    release_track_path_scratch_0050ce80();
    reinterpret_cast<TrackPathSpline*>(path_state(0x00bd69c4))->release_00526680();
    reinterpret_cast<TrackPathSpline*>(path_state(0x00bd692c))->release_00526680();
    reinterpret_cast<TrackPathSpline*>(path_state(0x00bd6910))->release_00526680();
    reinterpret_cast<TrackPathSpline*>(path_state(0x00bd68e8))->release_00526680();
    reinterpret_cast<TrackPathSpline*>(path_state(0x00bd69f8))->release_00526680();

    static constexpr std::uint32_t next_buffer_addresses[] = {
        0x00b8eb18, 0x00b8eb1c, 0x00b8eb20, 0x00b8eb24, 0x00b8eb28,
        0x00b8eb2c, 0x00b8eb30, 0x00b8eb54, 0x00b8eb58, 0x00b8eb5c,
    };
    auto* previous_slot = &path_buffer(0x00b8eb14);
    void* current = *previous_slot;
    for (const auto address : next_buffer_addresses) {
        if (current) ::_memFree(current);
        auto* const next_slot = &path_buffer(address);
        current = *next_slot;
        *previous_slot = nullptr;
        previous_slot = next_slot;
    }
    if (current) ::_memFree(current);
    *previous_slot = nullptr;

    volatile auto* const loaded = path_state(0x00b8eaec);
    for (int index = 12; index >= 0; --index) {
        if (!loaded[index]) continue;
        auto* const rows = reinterpret_cast<void* volatile*>(track_notify_rows_007483e0);
        delete_track_path_0050c3c0(rows[index]);
        auto* const updated_rows = reinterpret_cast<void* volatile*>(track_notify_rows_007483e0);
        loaded[index] = 0;
        updated_rows[index] = nullptr;
    }
}
#pragma runtime_checks("", restore)
}

#else
#include "core/crt_floor.h"

namespace nr::physics {
using namespace nr2003::core;

#pragma runtime_checks("", off)
// Main 0050D050, 374 bytes. Read each next buffer before clearing the previous field.
void __cdecl release_track_paths_0050d050() {
    using U=std::uint32_t;
    release_track_path_scratch_0050d370();
    reinterpret_cast<TrackPathSpline*>(track_pair_default_00bd7954)->release_00526b70();
    reinterpret_cast<TrackPathSpline*>(track_path_field_00bd78bc)->release_00526b70();
    reinterpret_cast<TrackPathSpline*>(track_path_field_00bd78a0)->release_00526b70();
    reinterpret_cast<TrackPathSpline*>(track_path_field_00bd7878)->release_00526b70();
    reinterpret_cast<TrackPathSpline*>(track_path_field_00bd7988)->release_00526b70();
    std::uint8_t* const fields[]={track_path_field_00b8faa4,track_path_field_00b8faa8,
        track_path_field_00b8faac,track_path_field_00b8fab0,track_path_field_00b8fab4,
        track_path_field_00b8fab8,track_path_field_00b8fabc,track_path_field_00b8fac0,
        track_path_field_00b8fae4,track_path_field_00b8fae8,track_path_field_00b8faec};
    void* current=*reinterpret_cast<void* volatile*>(fields[0]);
    for(U index=0;index<11;++index) {
        if(current)memory_free_005cfccc(current);
        void* next=nullptr;
        if(index+1u<11u)next=*reinterpret_cast<void* volatile*>(fields[index+1u]);
        *reinterpret_cast<volatile U*>(fields[index])=0;
        current=next;
    }
    for(std::int32_t index=12;index>=0;--index) {
        if(*reinterpret_cast<volatile std::uint8_t*>(track_path_loaded_00b8fa7c+index)) {
            const U rows=*reinterpret_cast<volatile U*>(track_notify_rows_00749378);
            void* path=*reinterpret_cast<void* volatile*>(rows+static_cast<U>(index)*4u);
            delete_track_path_0050c8b0(path);
            const U updated_rows=*reinterpret_cast<volatile U*>(track_notify_rows_00749378);
            *reinterpret_cast<volatile std::uint8_t*>(track_path_loaded_00b8fa7c+index)=0;
            *reinterpret_cast<volatile U*>(updated_rows+static_cast<U>(index)*4u)=0;
        }
    }
}

#pragma runtime_checks("", restore)

}
#endif

namespace {
using Word = std::uint32_t;

template<class T>
auto& path_word(void* address) {
    return *static_cast<volatile T*>(address);
}

template<class T>
auto& path_word(const void* address) {
    return *static_cast<const volatile T*>(address);
}

struct PathLoaderState {
    char* track_name;
    const volatile float* density;
    void* count;
    const volatile void* notification_cell;
    volatile std::uint8_t* loaded;
    volatile float* sum;
    volatile float* reference;
    const volatile float* divisor;
    const volatile float* speed_scale;
    const void* modes;
    const void* names;
    const char* directory;
    const void* extension;
    void* row_buffers[8];
    void* vector_buffers[3];
    void* splines[5];
};

#if defined(NR2003_SERVER_FOREGROUND)
using namespace nr2003::server;
constexpr auto track_length = track_length_0051692a;
constexpr auto track_floor = crt_floor_006c4b4f;
constexpr auto load_coefficients = load_ai_coefficients_0050e980;
constexpr auto configure_path_model = configure_track_path_model_0050c890;
constexpr auto read_path_file = load_track_path_file_0050c140;
constexpr auto derive_distance = derive_track_path_distance_0050b3f0;
constexpr auto build_spline = build_track_path_spline_005266a0;
constexpr auto init_path_scratch = initialize_track_path_scratch_0050cd10;
constexpr auto release_paths = release_track_paths_0050cb60;
constexpr auto change_directory = ::fileChDir;
constexpr auto home_directory = ::fileGetHomeDir;
constexpr auto allocate_rows = ::_memAlloc;

const PathLoaderState path_loader{
    reinterpret_cast<char*>(path_state(0x00b8e3e0)),
    reinterpret_cast<const volatile float*>(path_state(0x00b8e884)),
    path_state(0x00b8eb10), &track_notify_rows_007483e0, path_state(0x00b8eaec),
    reinterpret_cast<volatile float*>(path_state(0x00b8e2c8)),
    reinterpret_cast<volatile float*>(path_state(0x00b8eacc)),
    reinterpret_cast<const volatile float*>(track_path_divisor_006f30b0),
    reinterpret_cast<const volatile float*>(track_child_update_speed_bias_006eee48),
    track_path_options_0071d7f4, track_path_names_00748458,
    reinterpret_cast<const char*>(track_path_directory_007484f4), track_path_extension_007484fc,
    {path_state(0x00b8eb14), path_state(0x00b8eb18), path_state(0x00b8eb1c), path_state(0x00b8eb20),
     path_state(0x00b8eb24), path_state(0x00b8eb28), path_state(0x00b8eb2c), path_state(0x00b8eb30)},
    {path_state(0x00b8eb54), path_state(0x00b8eb58), path_state(0x00b8eb5c)},
    {path_state(0x00bd69c4), path_state(0x00bd692c), path_state(0x00bd6910),
     path_state(0x00bd68e8), path_state(0x00bd69f8)}
};
#else
using namespace nr::physics;
using namespace nr2003::core;
constexpr auto track_length = track_length_00516e1a;
constexpr auto track_floor = crt_floor_006c503f;
constexpr auto load_coefficients = load_ai_coefficients_0050ee70;
constexpr auto configure_path_model = configure_track_path_model_0050cd80;
constexpr auto read_path_file = load_track_path_file_0050c630;
constexpr auto derive_distance = derive_track_path_distance_0050b8e0;
constexpr auto build_spline = build_track_path_spline_00526b90;
constexpr auto init_path_scratch = initialize_track_path_scratch_0050d200;
constexpr auto release_paths = release_track_paths_0050d050;
constexpr auto change_directory = file_change_directory_005cfd14;
constexpr auto home_directory = file_home_directory_005cfd1a;
constexpr auto allocate_rows = nr2003::menus::mem_allocate_005cfce4;

const PathLoaderState path_loader{
    reinterpret_cast<char*>(track_path_track_name_00b8f370),
    reinterpret_cast<const volatile float*>(track_path_density_00b8f814),
    track_frame_row_00b8faa0, track_notify_rows_00749378, track_path_loaded_00b8fa7c,
    reinterpret_cast<volatile float*>(model_prepare_scalar_00b8f258),
    reinterpret_cast<volatile float*>(track_reference_00b8fa5c),
    reinterpret_cast<const volatile float*>(track_path_divisor_006f40b0),
    reinterpret_cast<const volatile float*>(track_child_update_speed_bias_006efe48),
    track_path_options_0071e7f4, track_path_names_007493f0,
    reinterpret_cast<const char*>(track_path_directory_0074948c), track_path_extension_00749494,
    {track_path_field_00b8faa4, track_path_field_00b8faa8, track_path_field_00b8faac, track_path_field_00b8fab0,
     track_path_field_00b8fab4, track_path_field_00b8fab8, track_path_field_00b8fabc, track_path_field_00b8fac0},
    {track_path_field_00b8fae4, track_path_field_00b8fae8, track_path_field_00b8faec},
    {track_pair_default_00bd7954, track_path_field_00bd78bc, track_path_field_00bd78a0,
     track_path_field_00bd7878, track_path_field_00bd7988}
};
#endif

char* copy_path_name(char* output, const char* input) {
    while ((*output = *input++) != '\0') ++output;
    return output;
}


void* volatile* live_path_rows() {
    return *static_cast<void* volatile* const volatile*>(path_loader.notification_cell);
}

void derive_path(unsigned target, int reference) {
    auto* const rows = live_path_rows();
    const auto source = reference < 0 ? nullptr : rows[reference];
    derive_distance(rows[target], nullptr, nr::platform::ptr_to_u32(source));
}

bool build_path_spline(unsigned slot, void* volatile* rows, unsigned base,
                       unsigned left, unsigned right) {
    const auto left_path = nr::platform::ptr_to_u32(rows[left]);
    const auto right_path = nr::platform::ptr_to_u32(rows[right]);
    const auto base_path = nr::platform::ptr_to_u32(rows[base]);
    return static_cast<std::uint8_t>(
        build_spline(path_loader.splines[slot], nullptr, base_path, right_path, left_path)) != 0;
}

void derive_path_triplet(unsigned base) {
    derive_path(base, -1);
    derive_path(base + 2, static_cast<int>(base));
    derive_path(base + 1, static_cast<int>(base));
}

Word fail_path_load() {
    release_paths();
    return 0;
}

// Main 0050C8D0..0050CD79 / Server 0050C3E0..0050C889.
Word load_track_paths(const char* track) {
    const auto& state = path_loader;
    const auto* const modes = static_cast<const volatile Word*>(state.modes);
    const auto* const names = static_cast<const char* const volatile*>(state.names);
    auto* const loaded = state.loaded;

    copy_path_name(state.track_name, track);
    auto& count = path_word<Word>(state.count);
    count = track_path_row_count(track_length, track_floor, *state.density);
    load_coefficients(track);
    configure_path_model();

    live_path_rows()[-1] = nullptr;
    for (unsigned index = 0; index < 13; ++index) {
        live_path_rows()[index] = nullptr;
        loaded[index] = 0;
    }

    bool success = true;
    const Word row_bytes = 4u * count + 12u;
    for (void* buffer : state.row_buffers)
        if (allocate_rows(static_cast<void**>(buffer), row_bytes) == 0) success = false;
    // Allocator callbacks in the first eight requests can change the row count.
    const Word vector_bytes = (3u * count + 9u) * 8u;
    for (void* buffer : state.vector_buffers)
        if (allocate_rows(static_cast<void**>(buffer), vector_bytes) == 0) success = false;

    if (!success || change_directory(home_directory()) == 0 ||
        change_directory(state.directory) == 0 || change_directory(track) == 0)
        return fail_path_load();

    *state.sum = 0.0f;
    for (unsigned index = 0; index < 13; ++index) {
        if (modes[index] == 0) continue;
        char filename[16];
        auto* const suffix = copy_path_name(filename, names[index]);
        const Word extension = path_word<Word>(state.extension);
        std::memcpy(suffix, &extension, sizeof(extension));
        if (auto* const path = read_path_file(filename, index)) {
            live_path_rows()[index] = path;
            path_word<Word>(path) = index;
            loaded[index] = 1;
        } else if (modes[index] != 2) {
            success = false;
        }
    }

    const bool base_loaded = normalize_track_path_sum(*state.sum, *state.divisor, loaded[0]);
    if (base_loaded && loaded[1] && loaded[2]) {
        derive_path_triplet(0);
        const Word offset = count * 28u;
        auto* const rows = live_path_rows();
        const auto end = nr::platform::ptr_to_u32(rows[0]) + offset;
        scale_track_path_reference(*state.reference, *reinterpret_cast<const volatile float*>(end),
                                   *state.speed_scale);
        if (!build_path_spline(0, rows, 0, 1, 2)) success = false;
    } else {
        success = false;
    }
    if (loaded[3] && loaded[4] && loaded[5]) {
        derive_path_triplet(3);
        if (!build_path_spline(1, live_path_rows(), 3, 4, 5)) success = false;
    } else {
        success = false;
    }
    // A missing optional pit1 triplet is fine; a failed build of it is not.
    if (loaded[6] && loaded[7] && loaded[8]) {
        derive_path_triplet(6);
        if (!build_path_spline(2, live_path_rows(), 6, 7, 8)) success = false;
    }
    if (loaded[9] && loaded[10]) {
        derive_path(10, 0);
        derive_path(9, 0);
    }
    if (!(loaded[0] && loaded[9] && loaded[10]) ||
        !build_path_spline(3, live_path_rows(), 0, 9, 10))
        success = false;

    if (!(loaded[12] && loaded[9] && loaded[10])) return fail_path_load();
    derive_path(12, -1);
    if (!build_path_spline(4, live_path_rows(), 12, 9, 10) || !success)
        return fail_path_load();

    init_path_scratch();
    return 1;
}
}

#if defined(NR2003_SERVER_FOREGROUND)
std::uint32_t __cdecl nr2003::server::load_track_paths_0050c3e0(const char* track) {
    return load_track_paths(track);
}
#else
std::uint32_t __cdecl nr::physics::load_track_paths_0050c8d0(const char* track) {
    return load_track_paths(track);
}
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
void* __cdecl create_texture_descriptor_005d8210();
void* __cdecl create_track_raceline_descriptor_005e4960();
void* __cdecl create_track_groove_descriptor_005e48f0();
}
#else
namespace nr2003::menus {
void* __cdecl create_texture_descriptor_005d8700();
}
namespace nr::physics {
void* __cdecl create_track_raceline_descriptor_005e4e50();
void* __cdecl create_track_groove_descriptor_005e4de0();
extern std::uint8_t track_path_field_00b8f808[];
}
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::uint32_t __cdecl build_track_groove_samples_005bc7d0(const void*, float*, float*);
std::uint32_t __cdecl write_track_groove_texture_005bbde0(
    const void*, const void*, const void*, const float*, const float*, const void*);
std::uint32_t __cdecl write_track_raceline_texture_005bc460(const void*, const float*, const void*);
void __cdecl fill_track_raceline_columns(const void*, const float*, double*, double*,
    const volatile std::int32_t&, const volatile float&);
#else
namespace nr::physics {
std::uint32_t __cdecl build_track_groove_samples_005bccc0(const void*, float*, float*);
std::uint32_t __cdecl write_track_groove_texture_005bc2d0(
    const void*, const void*, const void*, const float*, const float*, const void*);
std::uint32_t __cdecl write_track_raceline_texture_005bc950(const void*, const float*, const void*);
void __cdecl fill_track_raceline_columns(const void*, const float*, double*, double*,
    const volatile std::int32_t&, const volatile float&);
#endif
void __cdecl fill_track_groove_columns(const void*, const void*, const void*,
    const float*, const float*, double* const (&)[5], const volatile std::int32_t&,
    const float* const volatile&, const float* const volatile&, const float* const volatile&);

namespace {
using TrackPathRows = const void* const volatile*;

#if defined(NR2003_SERVER_FOREGROUND)
success allocate_texture_samples(void** output, std::uint32_t size) { return ::_memAlloc(output, size); }
void free_texture_samples(void* samples) { ::_memFree(samples); }
constexpr auto build_groove_samples = build_track_groove_samples_005bc7d0;
constexpr auto write_groove_texture = write_track_groove_texture_005bbde0;
constexpr auto write_raceline_texture = write_track_raceline_texture_005bc460;
constexpr auto create_path_texture = create_texture_descriptor_005d8210;
constexpr auto create_raceline_descriptor = create_track_raceline_descriptor_005e4960;
constexpr auto create_groove_descriptor = create_track_groove_descriptor_005e48f0;

const volatile float& raceline_time_scale() {
    return *reinterpret_cast<const volatile float*>(path_state(0x00b8e878));
}

TrackPathRows texture_path_rows() {
    return reinterpret_cast<TrackPathRows>(track_notify_rows_007483e0);
}

volatile std::int32_t& texture_sample_count() {
    return *reinterpret_cast<volatile std::int32_t*>(path_state(0x00b8eb10));
}

const float* raceline_samples() {
    return *reinterpret_cast<const float* volatile*>(path_state(0x00b8eb1c));
}
#else
constexpr auto allocate_texture_samples = nr2003::menus::mem_allocate_005cfce4;
constexpr auto free_texture_samples = memory_free_005cfccc;
constexpr auto build_groove_samples = build_track_groove_samples_005bccc0;
constexpr auto write_groove_texture = write_track_groove_texture_005bc2d0;
constexpr auto write_raceline_texture = write_track_raceline_texture_005bc950;
constexpr auto create_path_texture = nr2003::menus::create_texture_descriptor_005d8700;
constexpr auto create_raceline_descriptor = create_track_raceline_descriptor_005e4e50;
constexpr auto create_groove_descriptor = create_track_groove_descriptor_005e4de0;

const volatile float& raceline_time_scale() {
    return *reinterpret_cast<const volatile float*>(track_path_field_00b8f808);
}

TrackPathRows texture_path_rows() {
    return *reinterpret_cast<TrackPathRows volatile*>(track_notify_rows_00749378);
}

volatile std::int32_t& texture_sample_count() {
    return *reinterpret_cast<volatile std::int32_t*>(track_frame_row_00b8faa0);
}

const float* raceline_samples() {
    return *reinterpret_cast<const float* volatile*>(track_path_field_00b8faac);
}
#endif

const float* const volatile& groove_reference(unsigned side) {
    return *static_cast<const float* const volatile*>(path_loader.row_buffers[3 + side]);
}

// The descriptor fields are four-byte aligned, even the double at +14h.
#pragma pack(push, 4)
struct TrackRaceLineDescriptor {
    std::uint32_t base[3];
    std::int32_t count;
    void* texture;
    double scale;
    double* lateral;
    double* opacity;
    std::uint32_t width_near[2];
    std::uint32_t width_far[2];
};

struct TrackGrooveDescriptor {
    std::uint32_t base[3];
    std::int32_t count;
    void* texture;
    double scale;
    double* columns[5];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(TrackRaceLineDescriptor) == 0x34), "");
NR_ASSERT_LAYOUT_32((sizeof(TrackGrooveDescriptor) == 0x30), "");

using TextureTable = void* const volatile*;
TextureTable texture_table(void* object) {
    return *reinterpret_cast<TextureTable const volatile*>(object);
}

bool load_path_texture(void* texture, const char* filename) {
    using SetFilename = std::uint32_t (__thiscall*)(void*, const char*);
    using LoadTexture = std::uint32_t (__fastcall*)(void*, void*, std::uint32_t, std::uint32_t);
    reinterpret_cast<SetFilename>(texture_table(texture)[7])(texture, filename);
    const auto table = texture_table(texture);
    // The native +18h call leaves the reloaded table in EDX for the loader.
    return reinterpret_cast<LoadTexture>(table[6])(texture, const_cast<void**>(table), 1, 1) != 0;
}

#pragma runtime_checks("", off)
std::uint32_t write_raceline(const void* path, const float* samples, const void* request) {
    auto* const texture = create_path_texture();
    if (!texture) return 0;
    if (!load_path_texture(texture, "raceline.mip")) {
        PersistentObject::release(static_cast<PersistentObject*>(texture));
        return 0;
    }
    auto* const descriptor = static_cast<volatile TrackRaceLineDescriptor*>(create_raceline_descriptor());
    if (!descriptor) {
        PersistentObject::release(static_cast<PersistentObject*>(texture));
        return 0;
    }

    void* lateral_home;
    const auto allocated_lateral = allocate_texture_samples(
        &lateral_home, static_cast<std::uint32_t>(texture_sample_count()) * 8u);
    if (!allocated_lateral) lateral_home = nullptr;
    auto* const lateral = static_cast<double*>(lateral_home);
    void* opacity_home;
    const auto allocated_opacity = allocate_texture_samples(
        &opacity_home, static_cast<std::uint32_t>(texture_sample_count()) * 8u);
    auto* const opacity = allocated_opacity ? static_cast<double*>(opacity_home) : nullptr;
    if (!lateral || !opacity) {
        // Native exits pass the filename descriptor twice and free argument 2,
        // not the second allocation or the newly allocated TrackRaceLineDescriptor.
        if (lateral) free_texture_samples(lateral);
        if (samples) free_texture_samples(const_cast<float*>(samples));
        PersistentObject::release(static_cast<PersistentObject*>(texture));
        PersistentObject::release(static_cast<PersistentObject*>(texture));
        return 0;
    }

    fill_track_raceline_columns(path, samples, lateral, opacity,
        texture_sample_count(), raceline_time_scale());

    descriptor->lateral = lateral;
    descriptor->opacity = opacity;
    descriptor->width_near[0] = 0x40000000;
    descriptor->width_near[1] = 0x3fd33333;
    descriptor->width_far[0] = 0x40000000;
    descriptor->width_far[1] = 0x3fd33333;
    descriptor->scale = 3.0;
    const auto count = texture_sample_count();
    descriptor->texture = texture;
    descriptor->count = count;
    auto& previous = *reinterpret_cast<PersistentObject* volatile*>(
        const_cast<std::uint8_t*>(static_cast<const std::uint8_t*>(request)) + 0x28);
    if (auto* const replaced = previous) PersistentObject::release(replaced);
    previous = reinterpret_cast<PersistentObject*>(const_cast<TrackRaceLineDescriptor*>(descriptor));
    return 1;
}

std::uint32_t write_groove(const void* raceline, const void* minrace, const void* maxrace,
    const float* magnitudes, const float* normalized_x, const void* request) {
    auto* const texture = static_cast<PersistentObject*>(create_path_texture());
    if (!texture) return 0;
    if (!load_path_texture(texture, "groove.mip")) {
        PersistentObject::release(texture);
        return 0;
    }
    auto* const descriptor = static_cast<volatile TrackGrooveDescriptor*>(create_groove_descriptor());
    if (!descriptor) {
        PersistentObject::release(texture);
        return 0;
    }

    // A and B share one allocator output home; C, D and E each have their own.
    void* homes[4];
    const auto allocate_column = [](void*& home) {
        const auto result = allocate_texture_samples(
            &home, static_cast<std::uint32_t>(texture_sample_count()) * 8u);
        return result ? static_cast<double*>(home) : nullptr;
    };
    double* const columns[] = {
        allocate_column(homes[0]), allocate_column(homes[0]), allocate_column(homes[1]),
        allocate_column(homes[2]), allocate_column(homes[3]),
    };
    if (!columns[0] || !columns[1] || !columns[2] || !columns[3] || !columns[4]) {
        for (auto* column : columns) {
            if (column) free_texture_samples(column);
        }
        // Both native release calls take the saved TextureDescriptor.
        PersistentObject::release(texture);
        PersistentObject::release(texture);
        return 0;
    }

    fill_track_groove_columns(raceline, minrace, maxrace, magnitudes, normalized_x, columns,
        texture_sample_count(), groove_reference(0), groove_reference(1), groove_reference(2));
    for (unsigned i = 0; i != 5; ++i) descriptor->columns[i] = columns[i];
    descriptor->scale = 3.0;
    const auto count = texture_sample_count();
    descriptor->texture = texture;
    descriptor->count = count;
    auto& previous = *reinterpret_cast<PersistentObject* volatile*>(
        const_cast<std::uint8_t*>(static_cast<const std::uint8_t*>(request)) + 0x24);
    if (auto* const replaced = previous) PersistentObject::release(replaced);
    previous = reinterpret_cast<PersistentObject*>(const_cast<TrackGrooveDescriptor*>(descriptor));
    return 1;
}
#pragma runtime_checks("", restore)
}

#if defined(NR2003_SERVER_FOREGROUND)
std::uint32_t __cdecl write_track_raceline_texture_005bc460(
    const void* path, const float* samples, const void* request) {
#else
std::uint32_t __cdecl write_track_raceline_texture_005bc950(
    const void* path, const float* samples, const void* request) {
#endif
    return write_raceline(path, samples, request);
}

#if defined(NR2003_SERVER_FOREGROUND)
std::uint32_t __cdecl write_track_groove_texture_005bbde0(
#else
std::uint32_t __cdecl write_track_groove_texture_005bc2d0(
#endif
    const void* raceline, const void* minrace, const void* maxrace,
    const float* magnitudes, const float* normalized_x, const void* request) {
    return write_groove(raceline, minrace, maxrace, magnitudes, normalized_x, request);
}

// Copy each word unchanged, including NaNs, and reread the source and count.
#if defined(NR2003_SERVER_FOREGROUND)
std::uint32_t __cdecl copy_track_raceline_samples_005bc850(const void*, float* samples) {
#else
std::uint32_t __cdecl copy_track_raceline_samples_005bcd40(const void*, float* samples) {
#endif
    for (std::int32_t i = 0; i < texture_sample_count(); ++i) {
        std::uint32_t sample;
        std::memcpy(&sample, raceline_samples() + i, sizeof(sample));
        std::memcpy(samples + i, &sample, sizeof(sample));
    }
    return 1;
}

#if defined(NR2003_SERVER_FOREGROUND)
std::uint32_t __cdecl prepare_track_path_textures_005bbce0(const void* request) {
    constexpr auto copy_raceline_samples = copy_track_raceline_samples_005bc850;
#else
std::uint32_t __cdecl prepare_track_path_textures_005bc1d0(const void* request) {
    constexpr auto copy_raceline_samples = copy_track_raceline_samples_005bcd40;
#endif
    const auto rows = texture_path_rows();
    const auto* const raceline = rows[0x2c / sizeof(void*)];
    if (!raceline) return 1;
    const auto count = texture_sample_count();
    if (count < 1) return 1;
    if (*reinterpret_cast<const std::int32_t*>(static_cast<const std::uint8_t*>(request) + 0x10) < 1) return 1;

    const auto* const minrace = rows[0x04 / sizeof(void*)];
    const auto* const maxrace = rows[0x08 / sizeof(void*)];
    const auto bytes = static_cast<std::uint32_t>(count) * 4u;

    // The allocator reuses one output slot; keep the first result before the second call.
    void* allocation;
    if (!allocate_texture_samples(&allocation, bytes) || !allocation) return 1;
    auto* const samples = static_cast<float*>(allocation);
    if (!allocate_texture_samples(&allocation, bytes) || !allocation) {
        free_texture_samples(samples);
        return 1;
    }
    auto* const normalized_x = static_cast<float*>(allocation);

    if (build_groove_samples(raceline, samples, normalized_x) == 1) {
        write_groove_texture(raceline, minrace, maxrace, samples, normalized_x, request);
    }
    if (copy_raceline_samples(raceline, samples) == 1) {
        write_raceline_texture(raceline, samples, request);
    }
    free_texture_samples(samples);
    free_texture_samples(normalized_x);
    return 1;
}
}
