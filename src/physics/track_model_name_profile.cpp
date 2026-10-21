#include "track_model_name_profile.h"
#include "core/crt_strings.h"
#include "runtime/rts.h"

namespace nr::physics {
TrackModelNameProfile* __fastcall delete_track_model_name_profile_00451800(
    TrackModelNameProfile* profile, void*, std::uint8_t flags) {
    reinterpret_cast<nr2003::core::SeriesProfileValue*>(profile)->destroy_005cfcd2();
    const auto current_flags = *static_cast<volatile std::uint8_t*>(&flags);
    if ((current_flags & 1u) != 0 && profile != nullptr) ::_memFree(profile);
    return profile;
}

void __fastcall initialize_track_model_name_profile_0040e810(
    TrackModelNameProfile* profile, void*, std::int32_t file_id, const char* section,
    const char* key, const char* description, char* destination, std::int32_t save, std::int32_t load) {
    profile->value.initialize_005cfcc6(file_id, section, key, description, save, load);
    auto* output = *static_cast<char* const volatile*>(&destination);
    profile->destination = output;
    nr2003::core::copy_n_006c4b00(profile->default_value, output, 64);
    nr2003::core::copy_n_006c4b00(profile->current_value, profile->default_value, 64);
}

void __fastcall reset_track_model_name_default_0040e860(TrackModelNameProfile* profile, void*) {
    nr2003::core::copy_n_006c4b00(profile->default_value, profile->destination, 64);
}

void __fastcall set_track_model_name_0040e880(TrackModelNameProfile* profile, void*, char* input, bool parsed) {
    auto* output = profile->destination;
    if (input != nullptr && output != nullptr) {
        auto byte = *reinterpret_cast<const volatile signed char*>(input);
        while (byte != 0 && nr2003::core::is_space_006c4cd1(byte) != 0) {
            byte = *reinterpret_cast<const volatile signed char*>(++input);
        }
        nr2003::core::copy_n_006c4b00(output, input, 64);
        *reinterpret_cast<volatile char*>(output + 63) = '\0';
        std::int32_t length = 0;
        while (*reinterpret_cast<const volatile char*>(output + length) != '\0') ++length;
        while (length != 0 && nr2003::core::is_space_006c4cd1(
                *reinterpret_cast<const volatile signed char*>(output + length - 1)) != 0) {
            *reinterpret_cast<volatile char*>(output + --length) = '\0';
        }
    }
    if (*static_cast<volatile bool*>(&parsed)) {
        nr2003::core::copy_n_006c4b00(profile->current_value, output, 64);
    }
}

void __fastcall restore_track_model_name_default_0040e910(TrackModelNameProfile* profile, void*) {
    nr2003::core::copy_n_006c4b00(profile->destination, profile->default_value, 64);
}

bool __fastcall track_model_name_equals_default_0040e930(TrackModelNameProfile* profile, void*) {
    return nr2003::core::compare_n_006c4fe0(profile->destination, profile->default_value, 64) == 0;
}

const char* __fastcall track_model_name_value_0040e950(TrackModelNameProfile* profile, void*, char*, std::uint32_t) {
    return profile->destination;
}

const char* __fastcall track_model_name_default_0040e960(TrackModelNameProfile* profile, void*, char*, std::uint32_t) {
    return profile->default_value;
}

const char* __fastcall track_model_name_parsed_0040e970(TrackModelNameProfile* profile, void*, char*, std::uint32_t) {
    return profile->current_value;
}
}
