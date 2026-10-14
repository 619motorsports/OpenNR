#include "season_lifetime.h"

namespace nr2003::core {

// NR2003.exe 00412E70.
SeasonNameProfile* __fastcall season_delete_00412e70(SeasonNameProfile* profile, void*, std::uint8_t flags) {
    profile->value.destroy_005cfcd2();
    if ((flags & 1) && profile)
        memory_free_005cfccc(profile);
    return profile;
}

// NR2003.exe 00412D60.
void __fastcall season_set_value_00412d60(SeasonNameProfile* profile, void*, char* input, bool parsed) {
    char* destination = profile->destination;
    if (input && destination) {
        while (*input && is_space_006c4cd1(static_cast<signed char>(*input)))
            ++input;
        copy_n_006c4b00(destination, input, 256);
        destination[255] = '\0';
        int length = 0;
        while (destination[length])
            ++length;
        while (length && is_space_006c4cd1(static_cast<signed char>(destination[length - 1])))
            destination[--length] = '\0';
    }
    if (parsed)
        copy_n_006c4b00(profile->current_value, destination, 256);
}

// NR2003.exe 00412E00.
void __fastcall season_restore_default_00412e00(SeasonNameProfile* profile, void*) {
    copy_n_006c4b00(profile->destination, profile->default_value, 256);
}

// NR2003.exe 00412E20.
bool __fastcall season_equals_default_00412e20(SeasonNameProfile* profile, void*) {
    return compare_n_006c4fe0(profile->destination, profile->default_value, 256) == 0;
}

// NR2003.exe 00412E40.
const char* __fastcall season_value_string_00412e40(SeasonNameProfile* profile, void*, char*, std::uint32_t) {
    return profile->destination;
}

// NR2003.exe 00412E50.
const char* __fastcall season_default_string_00412e50(SeasonNameProfile* profile, void*, char*, std::uint32_t) {
    return profile->default_value;
}

// NR2003.exe 00412E60.
const char* __fastcall season_parsed_string_00412e60(SeasonNameProfile* profile, void*, char*, std::uint32_t) {
    return profile->current_value;
}

// NR2003.exe 00412CE0.
void __fastcall season_initialize_00412ce0(SeasonNameProfile* profile, void*,
    std::int32_t file_id, const char* section, const char* key, const char* description,
    char* destination, std::int32_t argument_6, std::int32_t argument_7) {
    profile->value.initialize_005cfcc6(file_id, section, key, description, argument_6, argument_7);
    profile->destination = destination;
    copy_n_006c4b00(profile->default_value, destination, 256);
    copy_n_006c4b00(profile->current_value, profile->default_value, 256);
}

// NR2003.exe 00412D40.
void __fastcall season_reset_default_00412d40(SeasonNameProfile* profile, void*) {
    copy_n_006c4b00(profile->default_value, profile->destination, 256);
}

}
