#pragma once
#include "../platform/msvc_alias.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#include <type_traits>
#endif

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
#ifndef _WIN32
template<class T>
struct ProfilePtr32 {
    std::uint32_t token;
    T get() const volatile {
        return nr::platform::u32_to_ptr<std::remove_pointer_t<T>>(token);
    }
    ProfilePtr32& operator=(T ptr) {
        token = nr::platform::ptr_to_u32(ptr);
        return *this;
    }
    void operator=(T ptr) volatile {
        token = nr::platform::ptr_to_u32(ptr);
    }
    ProfilePtr32& operator=(std::nullptr_t) {
        token = 0u;
        return *this;
    }
    void operator=(std::nullptr_t) volatile {
        token = 0u;
    }
    operator T() const { return get(); }
    operator T() const volatile { return get(); }
    explicit operator bool() const volatile { return get() != nullptr; }
    template<class U = std::remove_pointer_t<T>, std::enable_if_t<!std::is_void_v<U>, int> = 0>
    U& operator*() const volatile { return *get(); }
    template<class U = std::remove_pointer_t<T>, std::enable_if_t<!std::is_void_v<U>, int> = 0>
    U& operator[](std::size_t index) const volatile { return get()[index]; }
    bool operator==(T other) const volatile { return get() == other; }
    bool operator!=(T other) const volatile { return get() != other; }
    bool operator==(std::nullptr_t) const volatile { return get() == nullptr; }
    bool operator!=(std::nullptr_t) const volatile { return get() != nullptr; }
};
using ProfileTablePtr32 = ProfilePtr32<void**>;
template<class T>
using ProfileFieldPtr = std::conditional_t<std::is_pointer_v<T>, ProfilePtr32<T>, T>;
#else
template<class T>
using ProfileFieldPtr = T;
#endif

struct SeriesProfileValue {
#ifndef _WIN32
    ProfileTablePtr32 table;
#else
    void** table;
#endif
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
    ProfileFieldPtr<char*> destination;
    char default_value[0x20];
    char current_value[0x20];

    SeriesNameProfile* __thiscall delete_00446110(std::uint8_t flags);
};

struct SeriesIntegerProfile {
    SeriesProfileValue value;
    ProfileFieldPtr<std::uint32_t*> destination;
    std::uint32_t default_value;
    std::uint32_t current_value;

    SeriesIntegerProfile* __thiscall delete_00411220(std::uint8_t flags);
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(SeriesProfileValue) == 0x22), "Profile base span");
NR_ASSERT_LAYOUT_32((sizeof(SeriesNameProfile) == 0x66), "Name profile span");
NR_ASSERT_LAYOUT_32((sizeof(SeriesIntegerProfile) == 0x2E), "Integer profile span");
NR_ASSERT_LAYOUT_32((offsetof(SeriesNameProfile, destination) == 0x22), "Name destination offset");
NR_ASSERT_LAYOUT_32((offsetof(SeriesNameProfile, default_value) == 0x26), "Name default offset");
NR_ASSERT_LAYOUT_32((offsetof(SeriesNameProfile, current_value) == 0x46), "Name current offset");
NR_ASSERT_LAYOUT_32((offsetof(SeriesIntegerProfile, current_value) == 0x2A), "Integer current offset");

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
