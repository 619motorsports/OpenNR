#include "season_lifetime.h"

namespace nr2003::core {

// NR2003.exe 00582020.
SeasonEventNameProfile* __fastcall season_delete_00582020(SeasonEventNameProfile* profile, void*, std::uint8_t flags) {
    profile->value.destroy_005cfcd2();
    if ((flags & 1) && profile)
        memory_free_005cfccc(profile);
    return profile;
}

// NR2003.exe 00581F20.
void __fastcall season_set_value_00581f20(SeasonEventNameProfile* profile, void*, char* input, bool parsed) {
    char* destination = profile->destination;
    if (input && destination) {
        while (*input && is_space_006c4cd1(static_cast<signed char>(*input)))
            ++input;
        copy_n_006c4b00(destination, input, 48);
        destination[47] = '\0';
        int length = 0;
        while (destination[length])
            ++length;
        while (length && is_space_006c4cd1(static_cast<signed char>(destination[length - 1])))
            destination[--length] = '\0';
    }
    if (parsed)
        copy_n_006c4b00(profile->current_value, profile->destination, 48);
}

// NR2003.exe 00581FB0.
void __fastcall season_restore_default_00581fb0(SeasonEventNameProfile* profile, void*) {
    copy_n_006c4b00(profile->destination, profile->default_value, 48);
}

// NR2003.exe 00581FD0.
bool __fastcall season_equals_default_00581fd0(SeasonEventNameProfile* profile, void*) {
    return compare_n_006c4fe0(profile->destination, profile->default_value, 48) == 0;
}

// NR2003.exe 00581FF0.
const char* __fastcall season_value_string_00581ff0(SeasonEventNameProfile* profile, void*, char*, std::uint32_t) {
    return profile->destination;
}

// NR2003.exe 00582000.
const char* __fastcall season_default_string_00582000(SeasonEventNameProfile* profile, void*, char*, std::uint32_t) {
    return profile->default_value;
}

// NR2003.exe 00582010.
const char* __fastcall season_parsed_string_00582010(SeasonEventNameProfile* profile, void*, char*, std::uint32_t) {
    return profile->current_value;
}

// NR2003.exe 00581EB0.
void __fastcall season_initialize_00581eb0(SeasonEventNameProfile* profile, void*,
    std::int32_t file_id, const char* section, const char* key, const char* description,
    char* destination, std::int32_t argument_6, std::int32_t argument_7) {
    profile->value.initialize_005cfcc6(file_id, section, key, description, argument_6, argument_7);
    profile->destination = destination;
    copy_n_006c4b00(profile->default_value, destination, 48);
    copy_n_006c4b00(profile->current_value, profile->default_value, 48);
}

// NR2003.exe 00581F00.
void __fastcall season_reset_default_00581f00(SeasonEventNameProfile* profile, void*) {
    copy_n_006c4b00(profile->default_value, profile->destination, 48);
}

}
