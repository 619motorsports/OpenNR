#include "track_material_profile.h"
#include "core/series_flag.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/server_material_state.h"
#include "runtime/rts.h"

using nr2003::core::SeriesProfileValue;
extern "C" void __fastcall server_season_initialize_005cf7d6(
    SeriesProfileValue*, void*, std::int32_t, const char*, const char*, const char*,
    std::int32_t, std::int32_t);
extern "C" void __fastcall server_season_uninitialize_005cf7d0(SeriesProfileValue*, void*);

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {

using nr::physics::PhysicsFloatProfile;

template<std::uint32_t Address, class T>
constexpr std::uint8_t* material_bytes() {
    static_assert(Address >= 0x760000 && Address - 0x760000 + sizeof(T) <= sizeof(server_zero_state_00760000));
    return server_zero_state_00760000 + (Address - 0x760000);
}

template<std::uint32_t Address, class T>
T& material_cell() {
    return *reinterpret_cast<T*>(material_bytes<Address, T>());
}

struct ScalarBinding {
    std::uint8_t* base;
    std::uint8_t* category;
    volatile float* live;
    std::uint8_t* override_storage;

    PhysicsFloatProfile& base_profile() const { return *reinterpret_cast<PhysicsFloatProfile*>(base); }
    PhysicsFloatProfile& category_profile() const { return *reinterpret_cast<PhysicsFloatProfile*>(category); }
    volatile float& override_value() const { return *reinterpret_cast<volatile float*>(override_storage); }
};

constexpr ScalarBinding scalars[]{
    {material_bytes<0xBA6328, PhysicsFloatProfile>(), material_bytes<0xBB2FD0, PhysicsFloatProfile>(),
        &track_tire_wear_0074aa40, material_bytes<0xBAC984, float>()},
    {material_bytes<0xBA62F8, PhysicsFloatProfile>(), material_bytes<0xBA628C, PhysicsFloatProfile>(),
        &track_tire_heat_0074aa44, material_bytes<0xBAC994, float>()},
    {material_bytes<0xBCE76C, PhysicsFloatProfile>(), material_bytes<0xBA62C0, PhysicsFloatProfile>(),
        &track_tire_wear_loss_0074aa48, material_bytes<0xBA6358, float>()},
    {material_bytes<0xBBFC38, PhysicsFloatProfile>(), material_bytes<0xBCE730, PhysicsFloatProfile>(),
        &track_tire_wear_exponent_0074aa4c, material_bytes<0xBAC98C, float>()},
};

struct ProfileText {
    const char* key;
    const char* description;
};

// Server 0074A904..0074AA3C and the pointer tables at 0074E840/0074EB48.
constexpr ProfileText scalar_text[]{
    {"track_tire_wear", "relative tire wear (>1.0 -> more wear)"},
    {"track_tire_heat", "relative tire heating (>1.0 -> more heat)"},
    {"track_tire_wear_loss", "% grip lost for fully worn tire (0.2 -> 20% of grip lost)"},
    {"track_tire_wear_exp", "controls grip/wear curve (<1.0 -> more wear at beginning, >1.0 more at end)"},
};
constexpr ProfileText material_text[]{
    {"track_undefined_grip", "relative grip for undefined material"},
    {"track_asphalt_grip", "relative grip for asphalt material"},
    {"track_concrete_grip", "relative grip for concrete material"},
    {"track_rumble_grip", "relative grip for rumble strip"},
    {"track_paint_grip", "relative grip for paint material"},
    {"track_grass_grip", "relative grip for grass material"},
    {"track_dirt_grip", "relative grip for sand material"},
    {"track_sand_grip", "relative grip for gravel material"},
    {"track_gravel_grip", "relative grip for water material"},
    {"track_water_grip", "relative grip for armco material"},
    {"track_armco_grip", "relative grip for tire wall material"},
    {"track_tire_wall_grip", "relative grip for hay bale material"},
    {"track_haybale_grip", "relative grip for chain fence material"},
    {"track_chain_fence_grip", "relative grip for shrub material"},
    {"track_shrub_grip", "relative grip for forest material"},
    {"track_forest_grip", "relative grip for wood fence material"},
    {"track_wood_fence_grip", "relative grip for chassis material"},
    {"track_chassis_grip", "relative grip for opp wheel material"},
    {"track_opp_wheel_grip", "relative grip for wheel material"},
    {"track_wheel_grip", nullptr},
};
constexpr std::size_t material_count = sizeof(material_text) / sizeof(material_text[0]);
constexpr std::int32_t profile_file = 0x28;
constexpr char base_section[] = "track";
constexpr char override_prefix[] = "track_";
constexpr std::uint32_t missing_override_006f3610 = 0xCCEB79A3u;
constexpr std::uint32_t unit_grip = 0x3F800000u;
constexpr std::uint32_t grip_scales_006f5570[material_count]{
    0x3F4CCCCDu, 0x3F4CCCCDu, 0x3F449BA6u, 0x3F449BA6u, 0x3F3851EBu,
    0x3EED9168u, 0x3F051EB8u, 0x3F23D70Bu, 0x3F23D70Bu, 0x3DA3D70Bu,
    0x3F3851EBu, 0x3F4CCCCDu, 0x3EB851EBu, 0x3F0F5C29u, 0x3EA3D70Bu,
    0x3EA3D70Bu, 0x3F23D70Bu, 0x3F3851EBu, 0x3F4CCCCDu, 0x3F4CCCCDu,
};
static_assert(sizeof(track_material_grips_0074eb98) == sizeof(grip_scales_006f5570));

std::uint32_t read_float_bits(const volatile float* source) {
    std::uint32_t bits;
    __asm {
        mov eax, source
        mov ecx, dword ptr [eax]
        mov bits, ecx
    }
    return bits;
}

void write_float_bits(volatile float* target, std::uint32_t bits) {
    __asm {
        mov eax, target
        mov ecx, bits
        mov dword ptr [eax], ecx
    }
}

void register_profile(PhysicsFloatProfile& profile, const char* section, const ProfileText& text) {
    // CRT slots 2150..2159 already installed the Server float profile table.
    server_season_initialize_005cf7d6(&profile.base, nullptr, profile_file, section,
        text.key, text.description, 2, 2);
}

void bind_scalar(PhysicsFloatProfile& profile, volatile float& destination) {
    const auto bits = read_float_bits(&destination);
    write_float_bits(&profile.default_value, bits);
    profile.destination = const_cast<float*>(&destination);
    write_float_bits(&profile.current_value, bits);
}

void bind_grip(PhysicsFloatProfile& profile, volatile float& destination) {
    auto* const source = &destination;
    auto* const defaults = &profile.default_value;
    auto* const current = &profile.current_value;
    __asm {
        mov eax, source
        fld dword ptr [eax]
        mov ecx, defaults
        fst dword ptr [ecx]
        mov ecx, current
        fstp dword ptr [ecx]
    }
    profile.destination = const_cast<float*>(source);
}

void apply_scalar_override(volatile float* target, const volatile float* source) {
    const auto* const sentinel = &missing_override_006f3610;
    __asm {
        mov ecx, source
        mov edx, sentinel
        fld dword ptr [ecx]
        fcomp dword ptr [edx]
        fnstsw ax
        test ah, 44h
        jnp skip_override
        mov eax, dword ptr [ecx]
        mov ecx, target
        mov dword ptr [ecx], eax
    skip_override:
    }
}

void scale_grip(volatile float* grip, const std::uint32_t* scale) {
    __asm {
        mov edx, scale
        mov ecx, grip
        fld dword ptr [edx]
        fmul dword ptr [ecx]
        fstp dword ptr [ecx]
    }
}

} // namespace

// Server 0056BC00..0056BC29. The saved selection gets only the signed upper-bound test.
char* __cdecl series_category_name_0056bc00(std::int32_t index) {
    if (index <= -1) index = material_cell<0xC5B350, const volatile std::int32_t>();
    if (index >= material_cell<0xC5BA90, const volatile std::int32_t>())
        return &material_cell<0xC5BB67, char>();
    const auto first = reinterpret_cast<std::uintptr_t>(material_bytes<0xC5B414, char>());
    return reinterpret_cast<char*>(first + static_cast<std::uint32_t>(index) * sizeof(core::SeriesRecord));
}

// Server 0050F6E0..0050FB42. The RTS load result does not affect the return value.
std::uint32_t __cdecl load_track_material_profile_0050f6e0(const char* filename) {
    constexpr std::size_t exponent = 3;
    for (std::size_t i = 0; i <= exponent; ++i) {
        auto& profile = scalars[i].base_profile();
        register_profile(profile, base_section, scalar_text[i]);
        bind_scalar(profile, *scalars[i].live);
    }

    auto& section = material_cell<0xBA6248, char[64]>();
    for (std::size_t i = 0; i < sizeof(override_prefix); ++i) section[i] = override_prefix[i];
    auto* category = series_category_name_0056bc00(-1);
    char* section_end = section;
    while (*section_end) ++section_end;
    while ((*section_end++ = *category++) != '\0') {}

    for (const auto& scalar : scalars) write_float_bits(&scalar.override_value(), missing_override_006f3610);
    for (std::size_t i = 0; i < exponent; ++i) {
        auto& profile = scalars[i].category_profile();
        register_profile(profile, section, scalar_text[i]);
        bind_scalar(profile, scalars[i].override_value());
    }
    const auto& last = scalars[exponent];
    auto& last_profile = last.category_profile();
    register_profile(last_profile, section, scalar_text[exponent]);
    const auto exponent_bits = read_float_bits(&last.override_value());
    write_float_bits(&last_profile.current_value, exponent_bits);
    auto& overrides = material_cell<0xBA61E0, volatile float[material_count]>();
    for (auto& value : overrides) write_float_bits(&value, missing_override_006f3610);
    for (auto& grip : track_material_grips_0074eb98) write_float_bits(&grip, unit_grip);
    write_float_bits(&last_profile.default_value, exponent_bits);
    last_profile.destination = const_cast<float*>(&last.override_value());

    auto& materials = material_cell<0xB9BC30, PhysicsFloatProfile[material_count]>();
    auto& category_materials = material_cell<0xBBFC68, PhysicsFloatProfile[material_count]>();
    for (std::size_t i = 0; i < material_count; ++i) {
        register_profile(materials[i], base_section, material_text[i]);
        bind_grip(materials[i], track_material_grips_0074eb98[i]);
        register_profile(category_materials[i], section, material_text[i]);
        bind_grip(category_materials[i], overrides[i]);
    }

    ::ProfileManager::Load(profile_file, filename);
    for (const auto& scalar : scalars) server_season_uninitialize_005cf7d0(&scalar.base_profile().base, nullptr);
    for (const auto& scalar : scalars) server_season_uninitialize_005cf7d0(&scalar.category_profile().base, nullptr);
    for (std::size_t i = 0; i < material_count; ++i) {
        server_season_uninitialize_005cf7d0(&materials[i].base, nullptr);
        server_season_uninitialize_005cf7d0(&category_materials[i].base, nullptr);
    }

    for (const auto& scalar : scalars) apply_scalar_override(scalar.live, &scalar.override_value());
    for (std::size_t i = 0; i < material_count; ++i) {
        const auto bits = read_float_bits(&overrides[i]);
        if (bits != missing_override_006f3610) write_float_bits(&track_material_grips_0074eb98[i], bits);
    }
    for (std::size_t i = 0; i < material_count; ++i)
        scale_grip(&track_material_grips_0074eb98[i], &grip_scales_006f5570[i]);
    return 1;
}

} // namespace nr2003::server

#else

namespace nr::physics {

// NR2003.exe 0x0050FBD0, complete original body.
__declspec(naked) std::uint32_t __cdecl load_track_material_profile_0050fbd0(const char*) {
    __asm {
        MOV EAX,[track_profile_pointer_0074b910]
        MOV ECX,dword ptr [track_profile_pointer_0074b89c]
        PUSH 0x2
        PUSH 0x2
        PUSH EAX
        PUSH ECX
        PUSH offset track_profile_text_0074b9e8
        PUSH 0x28
        MOV ECX,offset track_wear_profile_00ba72b8
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV EDX,dword ptr [track_tire_wear_0074b9d8]
        MOV ECX,dword ptr [track_profile_pointer_0074b940]
        MOV dword ptr [track_wear_profile_00ba72b8 + 0x26],EDX
        MOV EAX,EDX
        MOV EDX,dword ptr [track_profile_pointer_0074b8b0]
        PUSH 0x2
        PUSH 0x2
        PUSH ECX
        PUSH EDX
        PUSH offset track_profile_text_0074b9f0
        PUSH 0x28
        MOV ECX,offset track_heat_profile_00ba7288
        MOV dword ptr [track_wear_profile_00ba72b8 + 0x22],offset track_tire_wear_0074b9d8
        MOV dword ptr [track_wear_profile_00ba72b8 + 0x2a],EAX
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV EAX,[track_tire_heat_0074b9dc]
        MOV EDX,dword ptr [track_profile_pointer_0074b980]
        MOV dword ptr [track_heat_profile_00ba7288 + 0x26],EAX
        MOV ECX,EAX
        MOV EAX,[track_profile_pointer_0074b8cc]
        PUSH 0x2
        PUSH 0x2
        PUSH EDX
        PUSH EAX
        MOV dword ptr [track_heat_profile_00ba7288 + 0x2a],ECX
        PUSH offset track_profile_text_0074b9f8
        PUSH 0x28
        MOV ECX,offset track_loss_profile_00bcf6fc
        MOV dword ptr [track_heat_profile_00ba7288 + 0x22],offset track_tire_heat_0074b9dc
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV ECX,dword ptr [track_tire_wear_loss]
        MOV EAX,[track_profile_pointer_0074b9d4]
        MOV dword ptr [track_loss_profile_00bcf6fc + 0x26],ECX
        MOV EDX,ECX
        MOV ECX,dword ptr [track_profile_pointer_0074b8e4]
        PUSH 0x2
        PUSH 0x2
        PUSH EAX
        PUSH ECX
        PUSH offset track_profile_text_0074ba00
        PUSH 0x28
        MOV ECX,offset track_exponent_profile_00bc0bc8
        MOV dword ptr [track_loss_profile_00bcf6fc + 0x22],offset track_tire_wear_loss
        MOV dword ptr [track_loss_profile_00bcf6fc + 0x2a],EDX
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV EDX,dword ptr [track_tire_wear_exp]
        MOV dword ptr [track_exponent_profile_00bc0bc8 + 0x22],offset track_tire_wear_exp
        MOV EAX,EDX
        MOV dword ptr [track_exponent_profile_00bc0bc8 + 0x26],EDX
        MOV dword ptr [track_exponent_profile_00bc0bc8 + 0x2a],EAX
        XOR EAX,EAX
    L0050fccf:
        MOV CL,byte ptr [EAX + track_profile_text_0074ba08]
        MOV byte ptr [EAX + track_material_section_00ba71d8],CL
        INC EAX
        TEST CL,CL
        JNZ L0050fccf
        PUSH ESI
        PUSH EDI
        PUSH -0x1
        CALL nr2003::core::series_category_name_0056c0f0
        MOV EDI,EAX
        OR ECX,0xffffffff
        XOR EAX,EAX
        ADD ESP,0x4
        REPNE SCASB
        NOT ECX
        SUB EDI,ECX
        PUSH 0x2
        MOV ESI,EDI
        MOV EDX,ECX
        MOV EDI,offset track_material_section_00ba71d8
        OR ECX,0xffffffff
        REPNE SCASB
        MOV ECX,EDX
        DEC EDI
        SHR ECX,0x2
        REP MOVSD
        MOV EAX,[track_profile_pointer_0074b910]
        MOV ECX,EDX
        AND ECX,0x3
        PUSH 0x2
        REP MOVSB
        MOV ECX,dword ptr [track_profile_pointer_0074b89c]
        PUSH EAX
        PUSH ECX
        PUSH offset track_material_section_00ba71d8
        PUSH 0x28
        MOV ECX,offset track_wear_override_profile_00bb3f60
        MOV dword ptr [track_wear_override_00bad914],0xcceb79a3
        MOV dword ptr [track_heat_override_00bad924],0xcceb79a3
        MOV dword ptr [track_loss_override_00ba72e8],0xcceb79a3
        MOV dword ptr [track_exponent_override_00bad91c],0xcceb79a3
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV EDX,dword ptr [track_wear_override_00bad914]
        MOV ECX,dword ptr [track_profile_pointer_0074b940]
        MOV dword ptr [track_wear_override_profile_00bb3f60 + 0x26],EDX
        MOV EAX,EDX
        MOV EDX,dword ptr [track_profile_pointer_0074b8b0]
        PUSH 0x2
        PUSH 0x2
        PUSH ECX
        PUSH EDX
        PUSH offset track_material_section_00ba71d8
        PUSH 0x28
        MOV ECX,offset track_heat_override_profile_00ba721c
        MOV dword ptr [track_wear_override_profile_00bb3f60 + 0x22],offset track_wear_override_00bad914
        MOV dword ptr [track_wear_override_profile_00bb3f60 + 0x2a],EAX
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV EAX,[track_heat_override_00bad924]
        MOV EDX,dword ptr [track_profile_pointer_0074b980]
        MOV dword ptr [track_heat_override_profile_00ba721c + 0x26],EAX
        MOV ECX,EAX
        MOV EAX,[track_profile_pointer_0074b8cc]
        PUSH 0x2
        PUSH 0x2
        PUSH EDX
        PUSH EAX
        MOV dword ptr [track_heat_override_profile_00ba721c + 0x2a],ECX
        PUSH offset track_material_section_00ba71d8
        PUSH 0x28
        MOV ECX,offset track_loss_override_profile_00ba7250
        MOV dword ptr [track_heat_override_profile_00ba721c + 0x22],offset track_heat_override_00bad924
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV ECX,dword ptr [track_loss_override_00ba72e8]
        MOV EAX,[track_profile_pointer_0074b9d4]
        MOV dword ptr [track_loss_override_profile_00ba7250 + 0x26],ECX
        MOV EDX,ECX
        MOV ECX,dword ptr [track_profile_pointer_0074b8e4]
        PUSH 0x2
        PUSH 0x2
        PUSH EAX
        PUSH ECX
        PUSH offset track_material_section_00ba71d8
        MOV dword ptr [track_loss_override_profile_00ba7250 + 0x22],offset track_loss_override_00ba72e8
        MOV dword ptr [track_loss_override_profile_00ba7250 + 0x2a],EDX
        PUSH 0x28
        MOV ECX,offset track_exponent_override_profile_00bcf6c0
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        MOV EDX,dword ptr [track_exponent_override_00bad91c]
        MOV ECX,0x14
        MOV EAX,EDX
        MOV EDI,offset track_material_overrides_00ba7170
        MOV dword ptr [track_exponent_override_profile_00bcf6c0 + 0x2a],EAX
        MOV EAX,0xcceb79a3
        REP STOSD
        MOV ECX,0x14
        MOV EAX,0x3f800000
        MOV EDI,offset track_material_grips_0074fb30
        XOR ESI,ESI
        REP STOSD
        MOV dword ptr [track_exponent_override_profile_00bcf6c0 + 0x26],EDX
        MOV dword ptr [track_exponent_override_profile_00bcf6c0 + 0x22],offset track_exponent_override_00bad91c
        XOR EDI,EDI
    L0050fe61:
        MOV ECX,dword ptr [EDI + track_material_descriptions_0074fae0]
        MOV EDX,dword ptr [EDI + track_material_keys_0074f7d8]
        PUSH 0x2
        PUSH 0x2
        PUSH ECX
        PUSH EDX
        PUSH offset track_profile_text_0074ba10
        PUSH 0x28
        LEA ECX,[ESI + track_material_profiles_00b9cbc0]
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        FLD dword ptr [EDI + track_material_grips_0074fb30]
        MOV ECX,dword ptr [EDI + track_material_keys_0074f7d8]
        LEA EAX,[EDI + track_material_grips_0074fb30]
        FST dword ptr [ESI + track_material_profiles_00b9cbc0 + 0x26]
        FSTP dword ptr [ESI + track_material_profiles_00b9cbc0 + 0x2a]
        MOV dword ptr [ESI + track_material_profiles_00b9cbc0 + 0x22],EAX
        MOV EAX,dword ptr [EDI + track_material_descriptions_0074fae0]
        PUSH 0x2
        PUSH 0x2
        PUSH EAX
        PUSH ECX
        PUSH offset track_material_section_00ba71d8
        PUSH 0x28
        LEA ECX,[ESI + track_material_override_profiles_00bc0bf8]
        CALL nr2003::core::SeriesProfileValue::initialize_005cfcc6
        FLD dword ptr [EDI + track_material_overrides_00ba7170]
        LEA EAX,[EDI + track_material_overrides_00ba7170]
        ADD EDI,0x4
        FST dword ptr [ESI + track_material_override_profiles_00bc0bf8 + 0x26]
        FSTP dword ptr [ESI + track_material_override_profiles_00bc0bf8 + 0x2a]
        MOV dword ptr [ESI + track_material_override_profiles_00bc0bf8 + 0x22],EAX
        ADD ESI,0x2e
        CMP ESI,0x398
        JL L0050fe61
        MOV EDX,dword ptr [ESP + 0xc]
        PUSH EDX
        PUSH 0x28
        CALL nr2003::core::load_profile_005cfd26
        ADD ESP,0x8
        MOV ECX,offset track_wear_profile_00ba72b8
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_heat_profile_00ba7288
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_loss_profile_00bcf6fc
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_exponent_profile_00bc0bc8
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_wear_override_profile_00bb3f60
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_heat_override_profile_00ba721c
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_loss_override_profile_00ba7250
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        MOV ECX,offset track_exponent_override_profile_00bcf6c0
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        XOR ESI,ESI
    L0050ff58:
        LEA ECX,[ESI + track_material_profiles_00b9cbc0]
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        LEA ECX,[ESI + track_material_override_profiles_00bc0bf8]
        CALL nr2003::core::SeriesProfileValue::uninitialize_005cfcc0
        ADD ESI,0x2e
        CMP ESI,0x398
        JL L0050ff58
        FLD dword ptr [track_wear_override_00bad914]
        FCOMP dword ptr [track_profile_sentinel_006f4610]
        POP EDI
        POP ESI
        FNSTSW AX
        TEST AH,0x44
        JNP L0050ff98
        MOV EAX,[track_wear_override_00bad914]
        MOV [track_tire_wear_0074b9d8],EAX
    L0050ff98:
        FLD dword ptr [track_heat_override_00bad924]
        FCOMP dword ptr [track_profile_sentinel_006f4610]
        FNSTSW AX
        TEST AH,0x44
        JNP L0050ffb7
        MOV ECX,dword ptr [track_heat_override_00bad924]
        MOV dword ptr [track_tire_heat_0074b9dc],ECX
    L0050ffb7:
        FLD dword ptr [track_loss_override_00ba72e8]
        FCOMP dword ptr [track_profile_sentinel_006f4610]
        FNSTSW AX
        TEST AH,0x44
        JNP L0050ffd6
        MOV EDX,dword ptr [track_loss_override_00ba72e8]
        MOV dword ptr [track_tire_wear_loss],EDX
    L0050ffd6:
        FLD dword ptr [track_exponent_override_00bad91c]
        FCOMP dword ptr [track_profile_sentinel_006f4610]
        FNSTSW AX
        TEST AH,0x44
        JNP L0050fff3
        MOV EAX,[track_exponent_override_00bad91c]
        MOV [track_tire_wear_exp],EAX
    L0050fff3:
        XOR EAX,EAX
    L0050fff5:
        MOV ECX,dword ptr [EAX + track_material_overrides_00ba7170]
        CMP ECX,0xcceb79a3
        JZ L00510009
        MOV dword ptr [EAX + track_material_grips_0074fb30],ECX
    L00510009:
        ADD EAX,0x4
        CMP EAX,0x50
        JL L0050fff5
        XOR EAX,EAX
    L00510013:
        FLD dword ptr [EAX + track_material_scales_006f6570]
        FMUL dword ptr [EAX + track_material_grips_0074fb30]
        ADD EAX,0x4
        CMP EAX,0x50
        FSTP dword ptr [EAX + track_material_grips_0074fb30 - 0x4]
        JL L00510013
        MOV EAX,0x1
        RET
    }
}

}
#endif
