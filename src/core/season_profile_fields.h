#pragma once
#include "../platform/msvc_alias.h"

#include "series_profiles.h"
#include <cstring>

namespace nr2003::core {

template<class IsSpace, class Copy>
void copy_profile_string(char* destination, const char* input, std::size_t size, IsSpace is_space, Copy copy) {
    if (!input || !destination) return;
    while (*input && is_space(static_cast<signed char>(*input))) ++input;
    copy(destination, input, size);
    destination[size - 1] = '\0';
    auto* end = destination;
    while (*end) ++end;
    while (end != destination && is_space(static_cast<signed char>(end[-1]))) *--end = '\0';
}

inline void initialize_profile_fields(SeriesProfileValue& value, void** table) {
    value.table = table;
    std::memset(value.unknown_04 + 4, 0, 12);
    value.unknown_04[24] = 0;
    value.unknown_04[25] = 0;
    std::memset(value.unknown_04 + 26, 0, 4);
}

#pragma pack(push, 1)
struct ProfileStartupWords {
    volatile ProfileFieldPtr<const void*> table;
    std::int32_t file_id;
    volatile ProfileFieldPtr<const char*> section;
    volatile ProfileFieldPtr<const char*> key;
    volatile ProfileFieldPtr<const char*> description;
    std::int32_t save_option, default_save_option;
    volatile std::uint8_t found_in_file, found_on_command_line;
    volatile ProfileFieldPtr<SeriesProfileValue*> next;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ProfileStartupWords) == sizeof(SeriesProfileValue)), "");
NR_ASSERT_LAYOUT_32((offsetof(ProfileStartupWords, next) == 0x1e), "");

inline constexpr std::size_t race_profile_string_size = 257;

#pragma pack(push, 1)
template<std::size_t Length>
struct BoundedStringProfile {
    SeriesProfileValue value;
    ProfileFieldPtr<char*> destination;
    char default_value[Length], current_value[Length];
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(BoundedStringProfile<24>) == 0x56), "");
NR_ASSERT_LAYOUT_32((sizeof(BoundedStringProfile<64>) == 0xa6), "");
NR_ASSERT_LAYOUT_32((offsetof(BoundedStringProfile<race_profile_string_size>, current_value) == 0x127), "");

enum class StartupProfile { Boolean, Integer, Float, Name, LongName, RaceName };

inline void clear_profile_startup_fields(ProfileStartupWords& fields) {
    fields.section = nullptr;
    fields.key = nullptr;
    fields.description = nullptr;
    fields.found_in_file = 0;
    fields.found_on_command_line = 0;
    fields.next = nullptr;
}

template<class Profile, auto& ZeroState, std::size_t Base, std::size_t Records, std::size_t Guard,
         std::size_t Count, std::uint8_t GuardBit, auto Destroy, auto RegisterExit>
struct GuardedProfileBank {
    NR_ASSERT_LAYOUT_32((Records >= Base && Records - Base + Count * sizeof(Profile) <= sizeof ZeroState), "");
    NR_ASSERT_LAYOUT_32((Guard >= Base && Guard - Base < sizeof ZeroState), "");

    static void start(const void* table) {
        for (std::size_t i = 0; i < Count; ++i) {
            auto& fields = *reinterpret_cast<ProfileStartupWords*>(record(i));
            clear_profile_startup_fields(fields);
            fields.table = table;
        }
        RegisterExit(finish);
    }

private:
    static std::uint8_t* record(std::size_t index) {
        return ZeroState + (Records - Base) + index * sizeof(Profile);
    }

    static void __cdecl finish() {
        auto& guard = *static_cast<volatile std::uint8_t*>(ZeroState + (Guard - Base));
        const auto prior = guard;
        if (prior & GuardBit) return;
        guard = prior | GuardBit;
        for (std::size_t i = Count; i != 0; --i)
            Destroy(*reinterpret_cast<SeriesProfileValue*>(record(i - 1)));
    }
};

void check_season_profile_fields();

}
