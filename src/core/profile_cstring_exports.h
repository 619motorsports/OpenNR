#pragma once
#include "../platform/msvc_alias.h"

#include "core/season_profile_fields.h"

#define NR_CSTRING_CLASS_8 "07@@"
#define NR_CSTRING_CLASS_16 "0BA@@@"
#define NR_CSTRING_CLASS_20 "0BE@@@"
#define NR_CSTRING_CLASS_24 "0BI@@@"
#define NR_CSTRING_CLASS_32 "0CA@@@"
#define NR_CSTRING_CLASS_36 "0CE@@@"
#define NR_CSTRING_CLASS_48 "0DA@@@"
#define NR_CSTRING_CLASS_52 "0DE@@@"
#define NR_CSTRING_CLASS_64 "0EA@@@"
#define NR_CSTRING_CLASS_68 "0EE@@@"
#define NR_CSTRING_CLASS_80 "0FA@@@"
#define NR_CSTRING_CLASS_81 "0FB@@@"
#define NR_CSTRING_CLASS_96 "0GA@@@"
#define NR_CSTRING_CLASS_128 "0IA@@@"
#define NR_CSTRING_CLASS_256 "0BAA@@@"
#define NR_CSTRING_CLASS_257 "0BAB@@@"
#define NR_CSTRING_CLASS_1029 "0EAF@@@"
#define NR_CSTRING_CLASS(width) "?$ProfileCString@$" NR_CSTRING_CLASS_##width
#define NR_CSTRING_LABEL(prefix, method, width, signature) prefix "?" method "@" NR_CSTRING_CLASS(width) signature
#define NR_CSTRING_MAIN "?nr2003_main_"
#define NR_CSTRING_SERVER "?nr2003_server_"

namespace nr2003::core {
template<std::size_t Width> struct MainCString;
template<std::size_t Width> struct ServerCString;

#define NR_CSTRING_ARGS(...) __VA_ARGS__
#define NR_CSTRING_METHODS(operation, image, prefix, width) \
    operation(image, prefix, width, void, set, "SetValue", "UAEXPAD_N@Z", 16, (, char*, std::uint32_t)) \
    operation(image, prefix, width, void, restore, "RestoreDefault", "UAEXXZ", 8, ()) \
    operation(image, prefix, width, std::uint32_t, equals, "ValueEqualsDefault", "UAE_NXZ", 8, ()) \
    operation(image, prefix, width, const char*, live, "ValueStringRep", "UAEQBDPADI@Z", 16, (, char*, std::uint32_t)) \
    operation(image, prefix, width, const char*, saved, "DefaultStringRep", "UAEQBDPADI@Z", 16, (, char*, std::uint32_t)) \
    operation(image, prefix, width, const char*, parsed, "ParsedStringRep", "UAEQBDPADI@Z", 16, (, char*, std::uint32_t)) \
    operation(image, prefix, width, void, initialize, "Initialize", "UAEXHQBD00QADW4SaveOption@ProfileValue@@2@Z", 36, (, int, const char*, const char*, const char*, char*, int, int)) \
    operation(image, prefix, width, void, reset, "ResetDefaultValue", "UAEXXZ", 8, ())

#if defined(NR_CSTRING_DEFINITIONS)
template<std::size_t Width> struct MainCStringImplementation;
template<std::size_t Width> struct ServerCStringImplementation;
#if defined(_WIN32) && defined(__i386__)
#define NR_CSTRING_DEFINE(image, prefix, width, ret, name, exported, abi, bytes, args) \
    static ret __thiscall name(Profile* NR_CSTRING_ARGS args) \
        NR_MSVC_ALIAS(NR_CSTRING_LABEL(prefix, exported, width, abi));
#elif defined(__APPLE__)
#define NR_CSTRING_DEFINE(image, prefix, width, ret, name, exported, abi, bytes, args) \
    static ret __thiscall name(Profile* NR_CSTRING_ARGS args) \
        __asm__("_nr_cstring_" #image "_" #name "_" #width);
#else
#define NR_CSTRING_DEFINE(image, prefix, width, ret, name, exported, abi, bytes, args) \
    static ret __thiscall name(Profile* NR_CSTRING_ARGS args) \
        __asm__("nr_cstring_" #image "_" #name "_" #width);
#endif
#define NR_DECLARE_CSTRING(Table, image, prefix, width) \
    template<> struct Table<width> { \
        using Profile = BoundedStringProfile<width>; \
        NR_CSTRING_METHODS(NR_CSTRING_DEFINE, image, prefix, width) \
    };
#else
// MSVC cannot spell arbitrary COFF symbols in declarations. The unused EDX
// argument makes these fastcall spellings ABI-identical to stock thiscall.
// The linker resolves the relocation to the implementation itself.
#define NR_CSTRING_IMPORT(image, prefix, width, ret, name, exported, abi, bytes, args) \
    extern "C" ret __fastcall nr_cstring_##image##_##name##_##width( \
        BoundedStringProfile<width>*, void* NR_CSTRING_ARGS args); \
    __pragma(comment(linker, "/alternatename:@nr_cstring_" #image "_" #name "_" #width "@" #bytes "=" \
                             NR_CSTRING_LABEL(prefix, exported, width, abi)))
#define NR_CSTRING_REFERENCE(image, prefix, width, ret, name, exported, abi, bytes, args) \
    static constexpr auto& name = nr_cstring_##image##_##name##_##width;
#define NR_DECLARE_CSTRING(Table, image, prefix, width) \
    NR_CSTRING_METHODS(NR_CSTRING_IMPORT, image, prefix, width) \
    template<> struct Table<width> { \
        using Profile = BoundedStringProfile<width>; \
        NR_CSTRING_METHODS(NR_CSTRING_REFERENCE, image, prefix, width) \
    };
#endif
#if defined(NR_CSTRING_DEFINITIONS)
#define NR_DECLARE_CSTRING_WIDTH(width) \
    NR_DECLARE_CSTRING(MainCStringImplementation, main, NR_CSTRING_MAIN, width) \
    NR_DECLARE_CSTRING(ServerCStringImplementation, server, NR_CSTRING_SERVER, width)
#else
#define NR_DECLARE_CSTRING_WIDTH(width) \
    NR_DECLARE_CSTRING(MainCString, main, NR_CSTRING_MAIN, width) \
    NR_DECLARE_CSTRING(ServerCString, server, NR_CSTRING_SERVER, width)
#endif
NR_DECLARE_CSTRING_WIDTH(8)
NR_DECLARE_CSTRING_WIDTH(16)
NR_DECLARE_CSTRING_WIDTH(20)
NR_DECLARE_CSTRING_WIDTH(24)
NR_DECLARE_CSTRING_WIDTH(32)
NR_DECLARE_CSTRING_WIDTH(36)
NR_DECLARE_CSTRING_WIDTH(48)
NR_DECLARE_CSTRING_WIDTH(52)
NR_DECLARE_CSTRING_WIDTH(64)
NR_DECLARE_CSTRING_WIDTH(68)
NR_DECLARE_CSTRING_WIDTH(80)
NR_DECLARE_CSTRING_WIDTH(81)
NR_DECLARE_CSTRING_WIDTH(96)
NR_DECLARE_CSTRING_WIDTH(128)
NR_DECLARE_CSTRING_WIDTH(256)
NR_DECLARE_CSTRING_WIDTH(257)
NR_DECLARE_CSTRING_WIDTH(1029)
#undef NR_DECLARE_CSTRING_WIDTH
#undef NR_DECLARE_CSTRING
#undef NR_CSTRING_METHODS
#undef NR_CSTRING_DEFINE
#undef NR_CSTRING_IMPORT
#undef NR_CSTRING_REFERENCE
}
