#pragma once
#include "../platform/msvc_alias.h"

#include <cstdint>

#if defined(NR2003_BUILD_SERVER_INITIALIZERS) || defined(NR2003_SINGLE_SERVER)
#define NR2003_SINGLE_PREFIX "?nr2003_server_"
#else
#define NR2003_SINGLE_PREFIX "?nr2003_main_"
#endif
#define NR2003_SINGLE_TYPE(tag) "?$ProfileSingleValue@" tag "_FORMAT@ProfileValue@@@@"
#define NR2003_SINGLE_METHOD(method, tag, signature) NR2003_SINGLE_PREFIX "?" method "@" NR2003_SINGLE_TYPE(tag) signature
#define NR2003_SINGLE_CONFIG(type) "HQBD00AA" type "W4SaveOption@ProfileValue@@2@Z"
#define NR2003_SINGLE_DEFAULT_CTOR(tag) NR2003_SINGLE_PREFIX "??0" NR2003_SINGLE_TYPE(tag) "QAE@XZ"

namespace nr::physics { struct PhysicsFloatProfile; }

namespace nr2003::core { struct SeriesIntegerProfile; }
namespace nr2003::graphics { struct ProfileSingleValueBool; }

#if !defined(NR2003_SINGLE_DEFINING_ROOTS)
// The unused EDX parameter makes these MSVC declarations stack-compatible with the thiscall roots.
namespace nr2003::core {
#if defined(__clang__)
#define NR2003_SINGLE_DECL(declaration, name, bytes, label) declaration NR_MSVC_ALIAS(label);
#else
#define NR2003_SINGLE_DECL(declaration, name, bytes, label) \
    declaration; __pragma(comment(linker, "/alternatename:@" #name "@" #bytes "=" label))
#endif
#define NR2003_SINGLE_DECLARE(suffix, profile, type, tag, code, result) \
    NR2003_SINGLE_DECL(extern "C" result __fastcall single_set_##suffix(profile*, void*, char*, std::uint8_t), \
        single_set_##suffix, 16, NR2003_SINGLE_METHOD("SetValue", tag, "UAEXPAD_N@Z")) \
    NR2003_SINGLE_DECL(extern "C" void __fastcall single_restore_##suffix(profile*, void*), \
        single_restore_##suffix, 8, NR2003_SINGLE_METHOD("RestoreDefault", tag, "UAEXXZ")) \
    NR2003_SINGLE_DECL(extern "C" std::uint32_t __fastcall single_equal_##suffix(profile*, void*), \
        single_equal_##suffix, 8, NR2003_SINGLE_METHOD("ValueEqualsDefault", tag, "UAE_NXZ")) \
    NR2003_SINGLE_DECL(extern "C" const char* __fastcall single_live_##suffix(profile*, void*, char*, std::uint32_t), \
        single_live_##suffix, 16, NR2003_SINGLE_METHOD("ValueStringRep", tag, "UAEQBDPADI@Z")) \
    NR2003_SINGLE_DECL(extern "C" const char* __fastcall single_saved_##suffix(profile*, void*, char*, std::uint32_t), \
        single_saved_##suffix, 16, NR2003_SINGLE_METHOD("DefaultStringRep", tag, "UAEQBDPADI@Z")) \
    NR2003_SINGLE_DECL(extern "C" const char* __fastcall single_parsed_##suffix(profile*, void*, char*, std::uint32_t), \
        single_parsed_##suffix, 16, NR2003_SINGLE_METHOD("ParsedStringRep", tag, "UAEQBDPADI@Z")) \
    NR2003_SINGLE_DECL(extern "C" result __fastcall single_initialize_##suffix(profile*, void*, int, const char*, const char*, const char*, type*, int, int), \
        single_initialize_##suffix, 36, NR2003_SINGLE_METHOD("Initialize", tag, "UAEX" NR2003_SINGLE_CONFIG(code))) \
    NR2003_SINGLE_DECL(extern "C" void __fastcall single_reset_##suffix(profile*, void*), \
        single_reset_##suffix, 8, NR2003_SINGLE_METHOD("ResetDefaultValue", tag, "UAEXXZ"))

NR2003_SINGLE_DECLARE(integer, SeriesIntegerProfile, std::uint32_t, "HUINT", "H", void)
NR2003_SINGLE_DECLARE(boolean, graphics::ProfileSingleValueBool, std::uint8_t, "_NUBOOL", "_N", void)
NR2003_SINGLE_DECLARE(float, nr::physics::PhysicsFloatProfile, float, "MUFLOAT", "M", std::uint32_t)
NR2003_SINGLE_DECL(extern "C" nr::physics::PhysicsFloatProfile* __fastcall single_construct_default_float(
                       nr::physics::PhysicsFloatProfile*, void*),
    single_construct_default_float, 8, NR2003_SINGLE_DEFAULT_CTOR("MUFLOAT"))
#undef NR2003_SINGLE_DECLARE
#undef NR2003_SINGLE_DECL
}
#endif
