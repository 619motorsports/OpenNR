#pragma once

#include <cstdint>
#include <cstddef>

// Main imports these methods from the RTS instance that loads the profiles.
#pragma comment(linker, "/alternatename:?construct_profile_005cfd02@core@nr2003@@YIPAUSeriesProfileValue@12@PAU312@PAXHPBD22HH@Z=??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z")
#pragma comment(linker, "/alternatename:?initialize_005cfcc6@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z=?Initialize@ProfileValue@@UAEXHQBD00W4SaveOption@1@1@Z")
#pragma comment(linker, "/alternatename:?uninitialize_005cfcc0@SeriesProfileValue@core@nr2003@@QAEXXZ=?Uninitialize@ProfileValue@@UAEXXZ")
#pragma comment(linker, "/alternatename:?destroy_005cfcd2@SeriesProfileValue@core@nr2003@@QAEXXZ=??1ProfileValue@@UAE@XZ")

namespace nr2003 {
namespace core {

#pragma pack(push, 1)
struct SeriesProfileValue {
    void** table;
    std::uint8_t unknown_04[0x1E];

    void __thiscall initialize_005cfcc6(std::int32_t file_id, const char* section,
                                      const char* key, const char* description,
                                      std::int32_t argument_5, std::int32_t argument_6);
    void __thiscall uninitialize_005cfcc0();
    void __thiscall destroy_005cfcd2();
    // Original RTS bodies. The existing import boundaries remain separate.
    void __thiscall initialize_rts_100127b0(std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
    void __thiscall uninitialize_rts_10012800();
    void __thiscall destroy_rts_10012810();
    SeriesProfileValue* __thiscall delete_rts_10002f50(std::uint8_t);
    void __thiscall set_found_in_file_rts_10002ea0(bool);
    void __thiscall set_found_on_command_line_rts_10002eb0(bool);
    std::int32_t __thiscall file_id_rts_10002ec0() const;
    const char* __thiscall section_name_rts_10002ed0() const;
    const char* __thiscall key_name_rts_10002ee0() const;
    const char* __thiscall comment_rts_10002ef0() const;
    std::int32_t __thiscall value_option_rts_10002f00() const;
    std::int32_t __thiscall default_option_rts_10002f10() const;
    // Original bool exports return raw AL, without normalization or changing upper EAX.
    std::uint8_t __thiscall found_in_file_rts_10002f20() const;
    std::uint8_t __thiscall found_on_command_line_rts_10002f30() const;
    SeriesProfileValue* __thiscall next_value_rts_10002f40() const;
    void __thiscall set_found_in_file_00401170(bool found);
    void __thiscall set_found_on_command_line_00401180(bool found);
};

struct SeriesNameProfile {
    SeriesProfileValue value;
    char* destination;
    char default_value[0x20];
    char current_value[0x20];

    SeriesNameProfile* __thiscall delete_00446110(std::uint8_t flags);
    void __thiscall set_value_004025c0(char* input, bool parsed);
    void __thiscall restore_default_00402650();
    bool __thiscall equals_default_00402670();
    const char* __thiscall value_string_00402690(char* buffer, std::uint32_t capacity);
    const char* __thiscall default_string_004026a0(char* buffer, std::uint32_t capacity);
    const char* __thiscall parsed_string_004026b0(char* buffer, std::uint32_t capacity);
    void __thiscall initialize_00402550(std::int32_t file_id, const char* section,
                                      const char* key, const char* description, char* destination,
                                      std::int32_t argument_6, std::int32_t argument_7);
    void __thiscall reset_default_004025a0();
};

struct SeriesIntegerProfile {
    SeriesProfileValue value;
    std::uint32_t* destination;
    std::uint32_t default_value;
    std::uint32_t current_value;

    SeriesIntegerProfile* __thiscall delete_00411220(std::uint8_t flags);
    void __thiscall set_value_00402710(char* input, bool parsed);
    void __thiscall restore_default_00402750();
    bool __thiscall equals_default_00402760();
    const char* __thiscall value_string_00402780(char* buffer, std::uint32_t capacity);
    const char* __thiscall default_string_004027b0(char* buffer, std::uint32_t capacity);
    const char* __thiscall parsed_string_004027e0(char* buffer, std::uint32_t capacity);
    void __thiscall initialize_004026c0(std::int32_t file_id, const char* section,
                                      const char* key, const char* description, std::uint32_t* destination,
                                      std::int32_t argument_6, std::int32_t argument_7);
    void __thiscall reset_default_00402700();
};
#pragma pack(pop)

static_assert(sizeof(SeriesProfileValue) == 0x22, "Profile base span");
static_assert(sizeof(SeriesNameProfile) == 0x66, "Name profile span");
static_assert(sizeof(SeriesIntegerProfile) == 0x2E, "Integer profile span");
static_assert(offsetof(SeriesNameProfile, destination) == 0x22, "Name destination offset");
static_assert(offsetof(SeriesNameProfile, default_value) == 0x26, "Name default offset");
static_assert(offsetof(SeriesNameProfile, current_value) == 0x46, "Name current offset");
static_assert(offsetof(SeriesIntegerProfile, current_value) == 0x2A, "Integer current offset");

extern SeriesIntegerProfile category_profile_00c5c2ac;
extern void* name_profile_table_006ef59c[];
extern void* integer_profile_table_006ec710[];
extern char* category_names_0074ed80[4];
void __cdecl initialize_name_profile_0056bc30();
void __cdecl initialize_category_profile_0056bc90();
void __cdecl initialize_class_profile_0056bcf0();
void __cdecl load_series_0056bd60();
std::int32_t __cdecl load_profile_005cfd26(std::int32_t file_id, const char* filename);
std::int32_t __cdecl file_find_first_directory_005cfd3e(char* name, const char* pattern);
std::int32_t __cdecl file_find_next_directory_005cfd38(char* name);
void __cdecl file_find_done_005cfd32();
bool __cdecl file_exists_005cfd74(const char* name);
std::uint32_t __cdecl is_space_006c4cd1(std::int32_t character);
std::int32_t __cdecl scan_006c4ac9(const char* input, const char* format, ...);
std::int32_t __cdecl format_006c4f81(char* output, const char* format, ...);

}
}
