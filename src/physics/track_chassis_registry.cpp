#include "../platform/msvc_alias.h"
#include "core/task_clock_math.h"

#include <array>
#include <cstddef>
#include <cstdint>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl refresh_chassis_force_feedback_0054f9e0();
std::int32_t __cdecl task_get_rate_005f7760();
void __cdecl reset_session_model_state_00550040();
void __cdecl initialize_session_packets_00551310();
}
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
void __cdecl refresh_chassis_force_feedback_0054fed0();
void __cdecl reset_session_model_state_00550530();
void __cdecl initialize_session_packets_00551800();
}
namespace nr2003::network { std::int32_t __cdecl task_rate_005f7c50(); }
#endif

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto zero_state = nr2003::server::server_zero_state_00760000;
constexpr std::uintptr_t zero_base = 0x00760000;
constexpr std::uintptr_t root_count_address = 0x00e836c4;
constexpr std::uintptr_t roots_address = 0x00e83900;
constexpr auto default_value = zero_state + (0x00d46dd4 - zero_base);
#else
constexpr auto zero_state = nr2003::core::main_zero_state_00761000;
constexpr std::uintptr_t zero_base = 0x00761000;
constexpr std::uintptr_t root_count_address = 0x00e84654;
constexpr std::uintptr_t roots_address = 0x00e84890;
constexpr auto default_value = zero_state + (0x00d47d64 - zero_base);
#endif
float unit_value = 1.0f; // Main 0074FD5C / Server 0074EDC4.

#pragma pack(push, 1)
struct Preset {
    char name[32];
    char parent_name[32];
    std::uint32_t flags;
    std::uint32_t offset_bits[3];
    std::uint8_t variant;
    std::uint32_t parameter_bits[7];
};

struct ChassisEntry {
    Preset preset;
    ChassisEntry* parent;
    ChassisEntry* next_sibling;
    ChassisEntry* first_child;
    std::uint32_t runtime_words[7];
    void* references[284];
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(Preset) == 0x6d), "");
NR_ASSERT_LAYOUT_32((offsetof(ChassisEntry, parent) == 0x6d), "");
NR_ASSERT_LAYOUT_32((offsetof(ChassisEntry, first_child) == 0x75), "");
NR_ASSERT_LAYOUT_32((offsetof(ChassisEntry, references) == 0x95), "");
NR_ASSERT_LAYOUT_32((sizeof(ChassisEntry) == 0x505), "");

// Main 00727290 / Server 00726290. These values match in both images.
constexpr Preset presets[]{
    {"chassis",  "inertial", 0x027, {}, 0, {0, 0, 0, 0x44123333, 0x421e6666, 0x43a2999a, 0x43a20000}},
    {"ballast",  "chassis",  0x000, {}, 0, {0, 0, 0, 0x4308147b}},
    {"fuel",     "chassis",  0x000, {0x3eb33333, 0, 0x3d4ccccd}, 0,
     {0, 0, 0, 0x42794458, 0x40c769e0, 0x40c769e0, 0x40c769e0}},
    {"lfsusp",   "chassis",  0x004, {0x3fc28f5c, 0x3f43126f, 0xbe1eb852}, 0, {}},
    {"lfhub",    "lfsusp",   0x300, {}, 0, {0, 0, 0, 0x41f00000, 0x3f59999a, 0x3dcccccd, 0x3f59999a}},
    {"lfwheel",  "lfhub",    0x050, {}, 0, {0, 0, 0, 0, 0, 0x3fdae148}},
    {"rfsusp",   "chassis",  0x004, {0x3fc28f5c, 0xbf43126f, 0xbe1eb852}, 0, {}},
    {"rfhub",    "rfsusp",   0x300, {}, 0, {0, 0, 0, 0x41f00000, 0x3f59999a, 0x3dcccccd, 0x3f59999a}},
    {"rfwheel",  "rfhub",    0x050, {}, 0, {0, 0, 0, 0, 0, 0x3fdae148}},
    {"raxle",    "chassis",  0x00c, {0xbf649ba6, 0, 0xbe6147ae}, 1,
     {0, 0, 0, 0x42c30000, 0x40a00000, 0x3f000000, 0x40a00000}},
    {"lrwheel",  "raxle",    0x050, {0, 0x3f43126f, 0}, 1,
     {0, 0, 0, 0x42200000, 0x3faccccd, 0x3fd47ae1, 0x3faccccd}},
    {"rrwheel",  "raxle",    0x050, {0, 0xbf43126f, 0}, 1,
     {0, 0, 0, 0x42200000, 0x3faccccd, 0x3fd47ae1, 0x3faccccd}},
    {"engine",   "chassis",  0x048, {}, 0, {0x43340000, 0, 0, 0, 0x3df5c28f}},
    {"clutch",   "chassis",  0x048, {}, 0, {0x43340000, 0, 0, 0, 0x3da3d70a}},
    {"outshaft", "chassis",  0x048, {}, 0, {0x43340000, 0, 0, 0, 0x3df5c28f}},
    {"head",     "chassis",  0x007, {0x3d4ccccd, 0, 0x3ed1eb85}, 0, {0, 0, 0, 0x40400000}},
};

constexpr auto entry_count = sizeof(presets) / sizeof(presets[0]);
constexpr auto make_registry() {
    std::array<ChassisEntry, entry_count> result{};
    for (std::size_t i = 0; i < entry_count; ++i) {
        auto& entry = result[i];
        entry.preset = presets[i];
        for (auto& reference : entry.references) reference = default_value;
        for (std::size_t j = 0; j < 10; ++j) {
            entry.references[0x57 + 4 * j] = &unit_value;
            entry.references[0x91 + 4 * j] = &unit_value;
        }
    }
    return result;
}

auto registry = make_registry();
volatile std::int32_t registry_count = entry_count;

bool equal_name(const volatile char* a, const volatile char* b) {
    for (;;) {
        const auto next = *a++;
        if (next != *b++) return false;
        if (next == '\0') return true;
    }
}

ChassisEntry* find_entry(const volatile char* name, std::int32_t count) {
    for (std::int32_t i = 0; i < count; ++i) {
        if (equal_name(name, registry[i].preset.name)) return &registry[i];
    }
    return nullptr;
}

// Main 005B2A30..005B2B1F / Server 005B2540..005B262F.
std::uint32_t rebuild_registry() {
    auto& root_count = *reinterpret_cast<volatile std::uint32_t*>(zero_state + (root_count_address - zero_base));
    auto* const roots = reinterpret_cast<ChassisEntry* volatile*>(zero_state + (roots_address - zero_base));
    auto count = registry_count;
    root_count = 0;
    for (std::int32_t i = 0; i < count; ++i, count = registry_count) {
        auto& entry = static_cast<volatile ChassisEntry&>(registry[i]);
        entry.parent = nullptr;
        entry.first_child = nullptr;
        entry.next_sibling = nullptr;
    }
    for (std::int32_t i = 0; i < count; ++i, count = registry_count) {
        auto& entry = registry[i];
        if (auto* parent = find_entry(entry.preset.parent_name, count)) {
            static_cast<volatile ChassisEntry&>(entry).parent = parent;
            auto* destination = &static_cast<volatile ChassisEntry*>(parent)->first_child;
            while (auto* child = *destination) destination = &static_cast<volatile ChassisEntry*>(child)->next_sibling;
            *destination = &entry;
        } else {
            const auto index = root_count;
            roots[index] = &entry;
            root_count = index + 1;
        }
    }
    return root_count;
}

// Main 005B2C40 / Server 005B2750. Count this node, its children and its siblings.
std::uint32_t count_values(const volatile ChassisEntry& entry) {
    const auto flags = entry.preset.flags;
    auto count = 2 * ((flags & 1) + ((flags >> 1) & 1) + ((flags >> 2) & 1));
    if (flags & 0x398) count += 2;
    else if (flags & 0x20) count += 7;
    if (const auto* child = entry.first_child) count += count_values(*child);
    if (const auto* sibling = entry.next_sibling) count += count_values(*sibling);
    return count;
}

// The chassis state words move by the same offset as the registry roots.
template<class T, std::uintptr_t ServerAddress>
volatile T& chassis_cell() {
#if defined(NR2003_SERVER_FOREGROUND)
    constexpr auto address = ServerAddress;
#else
    constexpr auto address = ServerAddress + 0xf90;
#endif
    return *reinterpret_cast<volatile T*>(zero_state + (address - zero_base));
}

template<auto RefreshForceFeedback, auto ReadRate, auto ResetModel, auto ResetPackets>
std::uint32_t initialize_chassis() {
    if (rebuild_registry() != 1) return 0;
    auto* const chassis = find_entry("chassis", registry_count);
    chassis_cell<ChassisEntry*, 0x00bf5e8c>() = chassis;
    if (count_values(*chassis) != 45) return 0;

    chassis_cell<std::uint32_t, 0x00bf5434>() = 0;
    chassis_cell<std::uint8_t, 0x00bf5f2b>() = 0;
    RefreshForceFeedback();
    // Main 0074FD74 / Server 0074EDDC contain the same step in seconds.
    static constexpr float step = 0x1.c71c72p-9f;
    chassis_cell<std::uint32_t, 0x00bf5f0c>() = nr2003::core::x87_chassis_ticks(step, ReadRate);
    chassis_cell<std::uint8_t, 0x00bf5f28>() = 1;
    ResetModel();
    ResetPackets();
    return 1;
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::uint32_t __cdecl initialize_chassis_registry_005b24d0() { return rebuild_registry(); }
void* __cdecl find_chassis_entry_005b2630(const char* name) { return find_entry(name, registry_count); }
std::uint32_t __cdecl count_chassis_values_005b2750(const void* entry) {
    return count_values(*static_cast<const volatile ChassisEntry*>(entry));
}

// Server 0054FFA0.
std::uint32_t __cdecl initialize_track_chassis_0054ffa0() {
    return initialize_chassis<refresh_chassis_force_feedback_0054f9e0, task_get_rate_005f7760,
        reset_session_model_state_00550040, initialize_session_packets_00551310>();
}
}
#else
namespace nr::physics {
std::uint32_t __cdecl initialize_chassis_registry_005b29c0() { return rebuild_registry(); }
void* __cdecl find_chassis_entry_005b2b20(const char* name) { return find_entry(name, registry_count); }
std::uint32_t __cdecl count_chassis_values_005b2c40(const void* entry) {
    return count_values(*static_cast<const volatile ChassisEntry*>(entry));
}

// Main 00550490.
std::uint32_t __cdecl initialize_track_chassis_00550490() {
    using namespace nr2003::core;
    return initialize_chassis<refresh_chassis_force_feedback_0054fed0, nr2003::network::task_rate_005f7c50,
        reset_session_model_state_00550530, initialize_session_packets_00551800>();
}
}
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
__declspec(noinline) std::uint32_t __cdecl is_callback_dispatch_handle_005b2490(const void* handle) {
    constexpr auto slots_address = 0x00e834e4u;
#else
namespace nr2003::core {
__declspec(noinline) std::uint32_t __cdecl is_callback_dispatch_handle_005b2980(const void* handle) {
    constexpr auto slots_address = 0x00e84474u;
#endif
    const auto address = reinterpret_cast<std::uintptr_t>(handle);
    const auto registry_base = reinterpret_cast<std::uintptr_t>(registry.data());
    if (address >= registry_base) {
        const auto count = static_cast<std::uint32_t>(registry_count);
        const auto registry_end = registry_base + count * 0x505u;
        if (address < registry_end) return 1;
    }

    const auto slots_begin = reinterpret_cast<std::uintptr_t>(zero_state + (slots_address - zero_base));
    return address >= slots_begin && address < slots_begin + 9 * sizeof(std::uint32_t);
}
}
