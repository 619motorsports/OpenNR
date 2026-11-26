#include "track_model_group_profile.h"
#include "core/series_profiles.h"
#include "core/task_thread.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/crt_error_text.h"
#include "runtime/rts.h"
#include <intrin.h>

using GroupProfileBase = nr2003::core::SeriesProfileValue;
extern "C" void __fastcall server_season_initialize_005cf7d6(GroupProfileBase*, void*,
    std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
extern "C" void __fastcall server_season_uninitialize_005cf7d0(GroupProfileBase*, void*);

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl format_006c4a91(char*, const char*, ...);
int scan_track_profile_float(const char*, float&);
int __cdecl crt_classify_006cb68b(int, int);
extern const std::uint16_t* volatile crt_ctype_0075c2c0;
extern volatile std::int32_t crt_character_width_0075c4cc;
}
#endif

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
#pragma float_control(precise, off, push)

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
#pragma pack(push, 1)
struct ModelGroupWord { volatile std::uint32_t value; };
struct ModelGroupFloat { volatile float value; };
#pragma pack(pop)
static_assert(sizeof(ModelGroupWord) == 4 && alignof(ModelGroupWord) == 1);
static_assert(sizeof(ModelGroupFloat) == 4 && alignof(ModelGroupFloat) == 1);

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto* action_keys = server_zero_state_00760000 + (0x00bd0d68 - 0x00760000);
constexpr auto* profiles = server_zero_state_00760000 + (0x00bd13f8 - 0x00760000);
constexpr auto* profile_text = server_zero_state_00760000 + (0x00bd4898 - 0x00760000);

char left_key_0074ab2c[] = "file_l";
char right_key_0074ab34[] = "file_r";
char scale_key_0074ab3c[] = "frame_size";
const char* volatile profile_keys[3] = {left_key_0074ab2c, right_key_0074ab34, scale_key_0074ab3c}; // 0074AB48
char action_format[] = "action_%d"; // 0074AB8C
char profile_file[] = "pitcrew.ini"; // 0074AB98
volatile std::uint32_t left_suffix = 0x6f64332e; // 0074ABA4
volatile std::uint8_t left_suffix_end = 0; // 0074ABA8
volatile std::uint32_t right_suffix = 0x6f64332e; // 0074ABAC
volatile std::uint8_t right_suffix_end = 0; // 0074ABB0
constexpr auto format_action = format_006c4a91;

int classify(int c, int mask) {
    if (crt_character_width_0075c4cc > 1) return crt_classify_006cb68b(c, mask);
    return static_cast<std::uint8_t>(crt_ctype_0075c2c0[c]) & mask;
}

// Server 006C45D9/006CAB5B for "%d %d" (0074ABB8): one lookahead and wrapping words.
bool scan_pair(const char* text, std::int32_t& first, std::int32_t& second) {
    auto remaining = nr2003::core::crt_strlen_006cbb00(text);
    const auto read = [&]() -> int {
        if (remaining == 0) return -1;
        --remaining;
        return static_cast<unsigned char>(*text++);
    };
    int c = read();
    const auto skip_space = [&] {
        while (classify(c, 8)) c = read();
    };
    const auto scan_word = [&](std::int32_t& out) {
        skip_space();
        const bool negative = c == '-';
        if (negative || c == '+') c = read();
        if (!classify(c, 4)) return false;
        std::uint32_t value = 0;
        do {
            value = value * 10u + static_cast<std::uint32_t>(c - '0');
            c = read();
        } while (classify(c, 4));
        out = static_cast<std::int32_t>(negative ? 0u - value : value);
        return true;
    };
    if (!scan_word(first) || c == -1) return false;
    skip_space(); // Format whitespace consumes zero or more bytes before the second %d.
    return scan_word(second);
}
#else
auto& action_keys = track_model_action_keys_00bd1cf8;
auto& profiles = track_model_profiles_00bd2388;
auto& profile_text = track_model_profile_text_00bd5828;
auto& profile_keys = track_model_profile_keys_0074bae0;
auto& action_format = track_model_action_format_0074bb24;
auto& profile_file = track_model_profile_file_0074bb30;
auto& left_suffix = track_model_left_suffix_0074bb3c;
auto& left_suffix_end = track_model_left_suffix_0074bb40;
auto& right_suffix = track_model_right_suffix_0074bb44;
auto& right_suffix_end = track_model_right_suffix_0074bb48;
constexpr auto format_action = nr2003::core::format_006c4f81;
#endif
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) void __cdecl clear_track_model_profile_text_005256c0() {
#else
void __cdecl clear_track_model_profile_text_00525bb0() {
#endif
    for (std::uint32_t offset = 0; offset != 0xcc0; offset += 4) {
        reinterpret_cast<ModelGroupWord*>(profile_text + offset)->value = 0;
    }
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint32_t __cdecl initialize_track_model_group_005256e0(std::uint8_t*, const char*) {
    const auto* homes = static_cast<const volatile std::uintptr_t*>(_AddressOfReturnAddress()) + 1;
    auto* group = reinterpret_cast<std::uint8_t*>(homes[0]);
#else
std::uint32_t __cdecl initialize_track_model_group_00525bd0(std::uint8_t* group, const char* section) {
#endif
    group[0] = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x40)->value = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x104)->value = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x108)->value = 0;
    group[0x20] = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x116)->value = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x1da)->value = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x1de)->value = 0;
    reinterpret_cast<ModelGroupWord*>(group + 0x1ec)->value = 0;
    for (unsigned index = 0; index != 48; ++index) {
        reinterpret_cast<ModelGroupWord*>(group + 0x1f4 + index * 8)->value = 0;
        reinterpret_cast<ModelGroupWord*>(group + 0x1f0 + index * 8)->value = 0;
    }
#if defined(NR2003_SERVER_FOREGROUND)
    clear_track_model_profile_text_005256c0();
#else
    clear_track_model_profile_text_00525bb0();
#endif
    for (unsigned index = 0; index != 51; ++index) {
        const char* key;
        if (index < 3) {
            key = profile_keys[index];
        } else {
            auto* action_key = reinterpret_cast<char*>(action_keys + (index - 3) * 0x20);
            format_action(action_key, action_format, index - 3);
            key = action_key;
        }
#if defined(NR2003_SERVER_FOREGROUND)
        // Formatting precedes the section-home read for each action.
        const auto current_section = reinterpret_cast<const char*>(homes[1]);
        auto* profile = profiles + index * 0xa6;
        server_season_initialize_005cf7d6(reinterpret_cast<GroupProfileBase*>(profile),
            nullptr, 0x65, current_section, key, nullptr, 2, 2);
#else
        const auto current_section = *static_cast<const char* const volatile*>(&section);
        auto* profile = profiles + index * 0xa6;
        reinterpret_cast<nr2003::core::SeriesProfileValue*>(profile)->initialize_005cfcc6(
            0x65, current_section, key, nullptr, 2, 2);
#endif
        auto* text = profile_text + index * 0x40;
        reinterpret_cast<ModelGroupWord*>(profile + 0x22)->value = reinterpret_cast<std::uintptr_t>(text);
        nr2003::core::copy_n_006c4b00(reinterpret_cast<char*>(profile + 0x26), reinterpret_cast<char*>(text), 0x40);
        nr2003::core::copy_n_006c4b00(reinterpret_cast<char*>(profile + 0x66), reinterpret_cast<char*>(profile + 0x26), 0x40);
    }
#if defined(NR2003_SERVER_FOREGROUND)
    ::ProfileManager::Load(0x65, profile_file); // 005CF836
#else
    nr2003::core::load_profile_005cfd26(0x65, profile_file);
#endif
    for (unsigned index = 0; index != 51; ++index) {
        auto* profile = reinterpret_cast<nr2003::core::SeriesProfileValue*>(profiles + index * 0xa6);
#if defined(NR2003_SERVER_FOREGROUND)
        server_season_uninitialize_005cf7d0(profile, nullptr);
#else
        profile->uninitialize_005cfcc0();
#endif
    }
    auto* text = profile_text;
    const auto left_initial = *reinterpret_cast<volatile std::uint8_t*>(text);
#if defined(NR2003_SERVER_FOREGROUND)
    // Both suffix copies and pair stores use the same post-unregister group.
    auto* current_group = reinterpret_cast<std::uint8_t*>(homes[0]);
#else
    auto* current_group = *static_cast<std::uint8_t* const volatile*>(&group);
#endif
    if (left_initial != 0) {
        auto* output = current_group;
        auto cursor = reinterpret_cast<std::uintptr_t>(text);
        const auto suffix = left_suffix;
        for (std::uint32_t remaining = 0xffffffffu; remaining != 0; --remaining) {
            const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor++);
            if (byte == 0) break;
        }
        --cursor;
        const auto last = left_suffix_end;
        reinterpret_cast<ModelGroupWord*>(cursor)->value = suffix;
        *reinterpret_cast<volatile std::uint8_t*>(cursor + 4u) = last;
        std::uint8_t byte;
        do {
            byte = *reinterpret_cast<const volatile std::uint8_t*>(text++);
            *reinterpret_cast<volatile std::uint8_t*>(output++) = byte;
        } while (byte != 0);
    }
    auto* output = current_group + 0x20;
    text = profile_text + 0x40;
    if (*reinterpret_cast<volatile std::uint8_t*>(text) != 0) {
        auto cursor = reinterpret_cast<std::uintptr_t>(text);
        const auto last = right_suffix_end;
        for (std::uint32_t remaining = 0xffffffffu; remaining != 0; --remaining) {
            const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor++);
            if (byte == 0) break;
        }
        --cursor;
        const auto suffix = right_suffix;
        reinterpret_cast<ModelGroupWord*>(cursor)->value = suffix;
        *reinterpret_cast<volatile std::uint8_t*>(cursor + 4u) = last;
        std::uint8_t byte;
        do {
            byte = *reinterpret_cast<const volatile std::uint8_t*>(text++);
            *reinterpret_cast<volatile std::uint8_t*>(output++) = byte;
        } while (byte != 0);
    }
    if (*reinterpret_cast<volatile std::uint8_t*>(current_group) != 0 ||
        *reinterpret_cast<volatile std::uint8_t*>(current_group + 0x20) != 0) {
        volatile float scale = 1.0f;
#if defined(NR2003_SERVER_FOREGROUND)
        // Server 006C45D9 with "%f" (0074ABB4).
        scan_track_profile_float(reinterpret_cast<char*>(profile_text + 0x80), const_cast<float&>(scale));
#else
        nr2003::core::scan_006c4ac9(reinterpret_cast<char*>(profile_text + 0x80),
            track_model_scale_format_0074bb4c, const_cast<float*>(&scale));
#endif
        for (unsigned index = 0; index != 48; ++index) {
            std::int32_t first, second;
            const auto* pair = reinterpret_cast<const char*>(profile_text + 0xc0 + index * 0x40);
#if defined(NR2003_SERVER_FOREGROUND)
            if (!scan_pair(pair, first, second)) break;
#else
            if (nr2003::core::scan_006c4ac9(pair, track_model_pair_format_0074bb50, &first, &second) != 2) break;
#endif
            reinterpret_cast<ModelGroupFloat*>(current_group + 0x1f0 + index * 8)->value =
                static_cast<float>(static_cast<double>(first) * scale);
            reinterpret_cast<ModelGroupFloat*>(current_group + 0x1f4 + index * 8)->value =
                static_cast<float>(static_cast<double>(second) * scale);
            auto* count = reinterpret_cast<ModelGroupWord*>(current_group + 0x1ec);
            count->value = count->value + 1u;
        }
    }
    return 1;
}
}
#pragma float_control(pop)
#pragma optimize("", on)
#pragma runtime_checks("", restore)
