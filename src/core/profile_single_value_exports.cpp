#include "core/season_profile_fields.h"
#define NR2003_SINGLE_DEFINING_ROOTS
#include "core/profile_single_value_exports.h"
#undef NR2003_SINGLE_DEFINING_ROOTS
#include <intrin.h>
#include <type_traits>

#if !defined(__clang__) || !defined(_M_IX86)
#error Use Clang i386 for the native thiscall entries and COFF symbol names.
#endif

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
#include "runtime/rts_startup.h"
namespace nr2003::server {
const void* startup_integer_methods();
const void* startup_bool_methods();
const void* startup_float_methods();
bool scan_single_value_integer(const char*, void*);
int scan_single_value_float(const char*, void*, int);
int __cdecl format_006c4a91(char*, const char*, ...);
void __fastcall found_in_file_00401170(core::SeriesProfileValue*, void*, std::uint8_t);
void __fastcall found_on_command_line_00401180(core::SeriesProfileValue*, void*, std::uint8_t);
}
#else
#include "core/car_resources.h"
#include "graphics/startup_graphics_options.h"
#include "physics/coefficient_loader.h"
#include "physics/float_profile_format.h"
#endif

namespace nr2003::core {
// These are the RTS targets behind the two EXEs' ProfileValue import thunks.
void __thiscall single_base_initialize(SeriesProfileValue*, int, const char*, const char*, const char*, int, int)
    __asm__("?Initialize@ProfileValue@@UAEXHQBD00W4SaveOption@1@1@Z");
void __thiscall single_base_uninitialize(SeriesProfileValue*) __asm__("?Uninitialize@ProfileValue@@UAEXXZ");
void __thiscall single_base_construct(SeriesProfileValue*, int, const char*, const char*, const char*, int, int)
    __asm__("??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z");
void __thiscall single_base_destroy(SeriesProfileValue*) __asm__("??1ProfileValue@@UAE@XZ");

#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
void __thiscall single_found_file(SeriesProfileValue*, bool)
    __asm__("?set_found_in_file_00401170@SeriesProfileValue@core@nr2003@@QAEX_N@Z");
void __thiscall single_found_command(SeriesProfileValue*, bool)
    __asm__("?set_found_on_command_line_00401180@SeriesProfileValue@core@nr2003@@QAEX_N@Z");
#endif

#pragma pack(push, 1)
template<class T>
struct SingleValue {
    SeriesProfileValue value;
    T* destination;
    T default_value;
    T parsed_value;
};
#pragma pack(pop)

namespace {
using Word = std::uint32_t;
static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(float) == 4 && sizeof(double) == 8);

constexpr char int_format[] = "%d";
constexpr char long_format[] = "%ld";
constexpr char double_format[] = "%lf";

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
constexpr char float_format[] = "%f";
constexpr auto bool_format = int_format;
constexpr auto format_value = server::format_006c4a91;
#else
constexpr auto float_format = nr::physics::float_profile_format_0071e864;
constexpr auto bool_format = graphics::bool_format_0071e860;
constexpr auto format_value = format_006c4f81;
#endif

// The format literals are shared by the input and output paths in each image.
template<class T>
int scan_value(const char* input, const char* format, T* destination) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
    (void)format;
    if constexpr (std::is_same_v<T, float> || std::is_same_v<T, double>)
        return server::scan_single_value_float(input, destination, std::is_same_v<T, double>);
    else
        return server::scan_single_value_integer(input, destination);
#else
    return scan_006c4ac9(input, format, destination);
#endif
}

template<class T>
void copy_value(T& output, const T& input) {
    T bits;
    __builtin_memcpy(&bits, &input, sizeof(T));
    __builtin_memcpy(&output, &bits, sizeof(T));
}

template<class T>
Word set_value(SingleValue<T>* profile, char* input, const char* format, int* input_home,
               const volatile std::uint8_t* parsed) {
    if constexpr (std::is_same_v<T, std::uint8_t>) {
        const int scanned = scan_value(input, format, input_home);
        auto* fields = static_cast<volatile SingleValue<T>*>(profile);
        auto* output = static_cast<volatile T*>(fields->destination);
        *output = scanned == 1 ? static_cast<std::uint8_t>(*static_cast<volatile int*>(input_home) != 0)
                               : fields->default_value;
        const auto flag = *parsed;
        if (flag) fields->parsed_value = *output;
        return flag;
    } else {
        auto* output = profile->destination;
        const Word scanned = static_cast<Word>(scan_value(input, format, output));
        if (scanned != 1) copy_value(*output, profile->default_value);
        const auto flag = *parsed;
        if (flag) copy_value(profile->parsed_value, *output);
        return (scanned & 0xffffff00u) | flag;
    }
}

template<class T>
const char* string_rep(char* output, const char* format, const T& value) {
    if constexpr (std::is_same_v<T, float>) {
        double promoted;
        __asm__ volatile("flds %1; fstpl %0" : "=m"(promoted) : "m"(value) : "st");
        format_value(output, format, promoted);
    } else {
        format_value(output, format, value);
    }
    return output;
}

template<class T>
Word equals_default(SingleValue<T>* profile) {
    if constexpr (std::is_same_v<T, float> || std::is_same_v<T, double>) {
        std::uint16_t status;
        if constexpr (std::is_same_v<T, float>)
            __asm__ volatile("flds %1; fcomps %2; fnstsw %%ax"
                : "=a"(status) : "m"(*profile->destination), "m"(profile->default_value) : "st");
        else
            __asm__ volatile("fldl %1; fcompl %2; fnstsw %%ax"
                : "=a"(status) : "m"(*profile->destination), "m"(profile->default_value) : "st");
        // Ordered, equal: C3 is set and C2 (unordered) is clear.
        return (status & 0x4400) == 0x4000;
    } else {
        return *profile->destination == profile->default_value;
    }
}

template<class T>
void initialize_payload(SingleValue<T>* profile, T* destination) {
    static_cast<T* volatile&>(profile->destination) = destination;
    if constexpr (std::is_same_v<T, float>)
        __asm__ volatile("flds %2; fsts %0; fstps %1"
            : "=m"(profile->default_value), "=m"(profile->parsed_value) : "m"(*destination) : "st", "memory");
    else if constexpr (std::is_same_v<T, double>)
        __asm__ volatile("fldl %2; fstl %0; fstpl %1"
            : "=m"(profile->default_value), "=m"(profile->parsed_value) : "m"(*destination) : "st", "memory");
    else {
        const T seed = *static_cast<volatile T*>(destination);
        auto* fields = static_cast<volatile SingleValue<T>*>(profile);
        fields->default_value = seed;
        fields->parsed_value = seed;
    }
}

void install_table(SeriesProfileValue& value, const void* table) {
    static_cast<void** volatile&>(value.table) = static_cast<void**>(const_cast<void*>(table));
}

const void* integer_table() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
    return server::startup_integer_methods();
#else
    return integer_profile_table_006ec710;
#endif
}

const void* boolean_table() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
    return server::startup_bool_methods();
#else
    return graphics::bool_profile_table_006ed680;
#endif
}

const void* float_table() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
    return server::startup_float_methods();
#else
    return nr::physics::float_profile_table_006ed6e8;
#endif
}
}

#define SINGLE_LABEL NR2003_SINGLE_METHOD
#define SINGLE_CONFIGURATION NR2003_SINGLE_CONFIG
#define SINGLE_METHODS(suffix, type, tag, type_code, format) \
    using Profile_##suffix = SingleValue<type>; \
    static_assert(sizeof(Profile_##suffix) == 0x26 + 2 * sizeof(type)); \
    static_assert(offsetof(Profile_##suffix, destination) == 0x22); \
    static_assert(offsetof(Profile_##suffix, parsed_value) == 0x26 + sizeof(type)); \
    const char* __thiscall live_##suffix(Profile_##suffix*, char*, Word) \
        __asm__(SINGLE_LABEL("ValueStringRep", tag, "UAEQBDPADI@Z")); \
    const char* __thiscall live_##suffix(Profile_##suffix* profile, char* output, Word size) { \
        return size < 20 ? nullptr : string_rep(output, format, *profile->destination); \
    } \
    const char* __thiscall saved_##suffix(Profile_##suffix*, char*, Word) \
        __asm__(SINGLE_LABEL("DefaultStringRep", tag, "UAEQBDPADI@Z")); \
    const char* __thiscall saved_##suffix(Profile_##suffix* profile, char* output, Word size) { \
        return size < 20 ? nullptr : string_rep(output, format, profile->default_value); \
    } \
    const char* __thiscall parsed_##suffix(Profile_##suffix*, char*, Word) \
        __asm__(SINGLE_LABEL("ParsedStringRep", tag, "UAEQBDPADI@Z")); \
    const char* __thiscall parsed_##suffix(Profile_##suffix* profile, char* output, Word size) { \
        return size < 20 ? nullptr : string_rep(output, format, profile->parsed_value); \
    } \
    Word __thiscall equal_##suffix(Profile_##suffix*) \
        __asm__(SINGLE_LABEL("ValueEqualsDefault", tag, "UAE_NXZ")); \
    Word __thiscall equal_##suffix(Profile_##suffix* profile) { return equals_default(profile); } \
    void __thiscall reset_##suffix(Profile_##suffix*) \
        __asm__(SINGLE_LABEL("ResetDefaultValue", tag, "UAEXXZ")); \
    void __thiscall reset_##suffix(Profile_##suffix* profile) { copy_value(profile->default_value, *profile->destination); } \
    void __thiscall restore_##suffix(Profile_##suffix*) \
        __asm__(SINGLE_LABEL("RestoreDefault", tag, "UAEXXZ")); \
    void __thiscall restore_##suffix(Profile_##suffix* profile) { copy_value(*profile->destination, profile->default_value); } \
    Word __thiscall set_##suffix(Profile_##suffix*, char*, Word) \
        __asm__(SINGLE_LABEL("SetValue", tag, "UAEXPAD_N@Z")); \
    __declspec(noinline) Word __thiscall set_##suffix(Profile_##suffix* profile, char*, Word) { \
        auto* homes = static_cast<int*>(_AddressOfReturnAddress()) + 1; \
        auto* input = *reinterpret_cast<char* const volatile*>(homes); \
        return set_value(profile, input, format, homes, reinterpret_cast<const volatile std::uint8_t*>(homes + 1)); \
    } \
    Word __thiscall initialize_##suffix(Profile_##suffix*, int, const char*, const char*, const char*, type*, int, int) \
        __asm__(SINGLE_LABEL("Initialize", tag, "UAEX" SINGLE_CONFIGURATION(type_code))); \
    __declspec(noinline) Word __thiscall initialize_##suffix(Profile_##suffix* profile, int file, const char* section, \
        const char* key, const char* description, type*, int save, int save_default) { \
        auto* homes = static_cast<type* const volatile*>(_AddressOfReturnAddress()) + 1; \
        single_base_initialize(&profile->value, file, section, key, description, save, save_default); \
        auto* output = homes[4]; \
        initialize_payload(profile, output); \
        return reinterpret_cast<Word>(output); \
    }

SINGLE_METHODS(integer, int, "HUINT", "H", int_format)
SINGLE_METHODS(long, long, "JULONG", "J", long_format)
SINGLE_METHODS(float, float, "MUFLOAT", "M", float_format)
SINGLE_METHODS(double, double, "NUDOUBLE", "N", double_format)
SINGLE_METHODS(boolean, std::uint8_t, "_NUBOOL", "_N", bool_format)

namespace {
template<class T>
SingleValue<T>* __thiscall delete_single(SingleValue<T>* profile, Word flags) {
    single_base_destroy(&profile->value);
    if ((flags & 1) && profile) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
        ::_memFree(profile);
#else
        memory_free_005cfccc(profile);
#endif
    }
    return profile;
}
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
#define LONG_TABLE long_profile_table_006eec34
#define DOUBLE_TABLE double_profile_table_006eec68
#define FOUND_FILE server::found_in_file_00401170
#define FOUND_COMMAND server::found_on_command_line_00401180
#else
#define LONG_TABLE long_profile_table_006efc34
#define DOUBLE_TABLE double_profile_table_006efc68
#define FOUND_FILE single_found_file
#define FOUND_COMMAND single_found_command
#endif

// No earlier source owner for these two stock tables. The other three
// constructors use the exact tables already installed by the startup paths.
#define SINGLE_TABLE(symbol, suffix, type) \
    __declspec(allocate(".rdata")) extern const void* const symbol[13] = { \
        reinterpret_cast<const void*>(delete_single<type>), \
        reinterpret_cast<const void*>(single_base_initialize), reinterpret_cast<const void*>(single_base_uninitialize), \
        reinterpret_cast<const void*>(set_##suffix), reinterpret_cast<const void*>(restore_##suffix), \
        reinterpret_cast<const void*>(equal_##suffix), reinterpret_cast<const void*>(live_##suffix), \
        reinterpret_cast<const void*>(saved_##suffix), reinterpret_cast<const void*>(parsed_##suffix), \
        reinterpret_cast<const void*>(FOUND_FILE), reinterpret_cast<const void*>(FOUND_COMMAND), \
        reinterpret_cast<const void*>(initialize_##suffix), reinterpret_cast<const void*>(reset_##suffix) \
    }
SINGLE_TABLE(LONG_TABLE, long, long);
SINGLE_TABLE(DOUBLE_TABLE, double, double);

#define SINGLE_CONFIGURED_CTOR(suffix, type, tag, type_code, table) \
    Profile_##suffix* __thiscall construct_##suffix(Profile_##suffix*, int, const char*, const char*, const char*, \
        type*, int, int) __asm__(NR2003_SINGLE_PREFIX "??0" NR2003_SINGLE_TYPE(tag) "QAE@" SINGLE_CONFIGURATION(type_code)); \
    __declspec(noinline) Profile_##suffix* __thiscall construct_##suffix(Profile_##suffix* profile, int file, \
        const char* section, const char* key, const char* description, type*, int save, int save_default) { \
        auto* homes = static_cast<type* const volatile*>(_AddressOfReturnAddress()) + 1; \
        single_base_construct(&profile->value, file, section, key, description, save, save_default); \
        auto* output = homes[4]; \
        install_table(profile->value, table); \
        static_cast<type* volatile&>(profile->destination) = output; \
        const type seed = *output; \
        profile->default_value = seed; \
        profile->parsed_value = seed; \
        return profile; \
    }

#define SINGLE_DEFAULT_CTOR(suffix, tag, table) \
    Profile_##suffix* __thiscall default_construct_##suffix(Profile_##suffix*) \
        __asm__(NR2003_SINGLE_DEFAULT_CTOR(tag)); \
    Profile_##suffix* __thiscall default_construct_##suffix(Profile_##suffix* profile) { \
        clear_profile_startup_fields(*reinterpret_cast<ProfileStartupWords*>(&profile->value)); \
        install_table(profile->value, table); \
        return profile; \
    }

SINGLE_CONFIGURED_CTOR(integer, int, "HUINT", "H", integer_table())
SINGLE_DEFAULT_CTOR(integer, "HUINT", integer_table())
SINGLE_CONFIGURED_CTOR(long, long, "JULONG", "J", LONG_TABLE)
SINGLE_CONFIGURED_CTOR(float, float, "MUFLOAT", "M", float_table())
SINGLE_DEFAULT_CTOR(float, "MUFLOAT", float_table())
SINGLE_CONFIGURED_CTOR(double, double, "NUDOUBLE", "N", DOUBLE_TABLE)
SINGLE_CONFIGURED_CTOR(boolean, std::uint8_t, "_NUBOOL", "_N", boolean_table())
SINGLE_DEFAULT_CTOR(boolean, "_NUBOOL", boolean_table())

#undef SINGLE_DEFAULT_CTOR
#undef SINGLE_CONFIGURED_CTOR
#undef SINGLE_TABLE
#undef FOUND_COMMAND
#undef FOUND_FILE
#undef DOUBLE_TABLE
#undef LONG_TABLE
#undef SINGLE_METHODS
#undef SINGLE_CONFIGURATION
#undef SINGLE_LABEL
}
