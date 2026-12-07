#include "../platform/msvc_alias.h"
#include "session_voice_lifecycle.h"
#include "game_session_lifecycle.h"
#include "game_main.h"
#include "../menus/resource_manager.h"
#include "../menus/sound_dispatch_voice.h"
#include "session_voice_load.h"
#include "../runtime/rts.h"
#include "session_voice_decode.h"
#include "../menus/view_object_initialize.h"
#include "session_voice_interfaces.h"
#include "../physics/track_coordinates.h"

// === src/core/session_voice_lifecycle.cpp ===
namespace nr2003::core {
namespace {
SessionVoiceRecord* primary_records() {
    return reinterpret_cast<SessionVoiceRecord*>(session_voice_storage_0089e474 + 12);
}

void clear_primary_states() {
    for (std::uint32_t i = 0; i != 413; ++i) primary_records()[i].state = 0;
}

void release_records(SessionVoiceRecord* records, std::uint32_t count) {
    for (std::uint32_t i = 0; i != count; ++i) {
        void* const resource = records[i].resource;
        if (resource != nullptr)
            menus::resource_manager_00611db0()->release_00612950(resource);
        records[i].resource = nullptr;
        records[i].state = 0;
    }
}

bool dispatch_enabled() {
    return *static_cast<volatile std::uint8_t*>(menus::sound_dispatch_enabled_00732a3a) != 0;
}
}

// Main 00453190..00453199 supplies the native ECX receiver.
std::uint32_t __cdecl begin_session_views_00453190() {
    return reinterpret_cast<SessionVoiceControl*>(session_voice_storage_0089e474)->initialize_004538c0();
}

// Main 004531A0..004531A9.
void __cdecl end_session_views_004531a0() {
    reinterpret_cast<SessionVoiceControl*>(session_voice_storage_0089e474)->shutdown_00453930();
}

// Main 004538C0..0045392C.
std::uint32_t __thiscall SessionVoiceControl::initialize_004538c0() {
    if (static_cast<std::uint8_t>(mode_0056e2b0()) != 0) return 1;
    clear_primary_states();
    if (load_session_voice_primary_004533f0() == 0) return 0;
    if (prepare_session_voice_004536e0() != 0 && load_session_voice_secondary_00453700() != 0) {
        if (complete_session_voice_00453800() != 0) {
            set_callback_00454940(0);
            set_session_voice_active_00454890(1);
            return 1;
        }
        release_session_voice_secondary_004537c0();
    }
    release_session_voice_primary_00453640();
    return 0;
}

// Main 00453930..00453959 includes a tail jump to 00453680.
void __thiscall SessionVoiceControl::shutdown_00453930() {
    if (static_cast<std::uint8_t>(mode_0056e2b0()) != 0) return;
    set_session_voice_text_004548f0(nullptr);
    set_session_voice_active_00454890(0);
    release_session_voice_secondary_004537c0();
    release_session_voice_primary_00453640();
    reset_session_voice_primary_00453680();
}

// Main 00453640..0045367B samples the dispatch mode once.
void __cdecl release_session_voice_primary_00453640() {
    if (!dispatch_enabled()) release_records(primary_records(), 413);
}

// Main 00453680..004536D1 retains the distinct dispatch-mode route.
void __cdecl reset_session_voice_primary_00453680() {
    if (dispatch_enabled()) clear_primary_states();
    else release_records(primary_records(), 413);
}

// Main 004537C0..004537FB.
void __cdecl release_session_voice_secondary_004537c0() {
    if (!dispatch_enabled()) release_records(session_voice_secondary_008a1e58, 132);
}

// Main 004536E0..004536E5 and 00453800..00453805 genuinely return one.
std::uint32_t __cdecl prepare_session_voice_004536e0() { return 1; }
std::uint32_t __cdecl complete_session_voice_00453800() { return 1; }

// Main 00454890..004548A2 samples mode before reading the argument byte.
void __cdecl set_session_voice_active_00454890(std::uint8_t value) {
    if (static_cast<std::uint8_t>(mode_0056e2b0()) == 0) session_voice_active_0089e46c = value;
}

// Main 00454940..0045494B ignores the receiver and retains callee argument cleanup.
void __thiscall SessionVoiceControl::set_callback_00454940(std::uint32_t value) {
    session_voice_callback_0089e460 = value;
}
}

// === src/core/session_voice_load.cpp ===
namespace nr2003::core {
// The signed -1 case in 00450EF3 depends on names immediately preceding rows.
alignas(4) SessionVoiceDefinitionStorage session_voice_definitions_0072e394 = {
#include "session_voice_definitions.inc"
};

namespace {
// Keep each stock .data literal block writable, with its original padding.
// The concatenated literal supplies the final NUL of each block.
alignas(4) char extra_name_bytes[] =
    "RADON1.WAV\0\0" "RADON2.WAV\0\0" "RADON3.WAV\0\0"
    "RADON4.WAV\0\0" "NOISE1.WAV\0\0" "NOISE2.WAV\0\0"
    "RADOFF1.WAV\0" "RADOFF2.WAV\0" "RADOFF3.WAV\0"
    "RADOFF4.WAV";
NR_ASSERT_LAYOUT_32((sizeof(extra_name_bytes) == 120), "");

alignas(4) char secondary_name_bytes[] =
    "THE.WAV\0" "THEOHCAR.WAV\0\0\0\0" "THEDBLOHCAR.WAV\0"
    "THETRPLOHCAR.WAV\0\0\0\0" "THEOH.WAV\0\0\0" "THEDBLOH.WAV\0\0\0\0"
    "THE1.WAV\0\0\0\0" "THE2.WAV\0\0\0\0" "THE3.WAV\0\0\0\0"
    "THE4.WAV\0\0\0\0" "THE5.WAV\0\0\0\0" "THE6.WAV\0\0\0\0"
    "THE7.WAV\0\0\0\0" "THE8.WAV\0\0\0\0" "THE9.WAV\0\0\0\0"
    "01CAR.WAV\0\0\0" "02CAR.WAV\0\0\0" "03CAR.WAV\0\0\0"
    "04CAR.WAV\0\0\0" "05CAR.WAV\0\0\0" "06CAR.WAV\0\0\0"
    "07CAR.WAV\0\0\0" "08CAR.WAV\0\0\0" "09CAR.WAV\0\0\0"
    "1CAR.WAV\0\0\0\0" "2CAR.WAV\0\0\0\0" "3CAR.WAV\0\0\0\0"
    "4CAR.WAV\0\0\0\0" "5CAR.WAV\0\0\0\0" "6CAR.WAV\0\0\0\0"
    "7CAR.WAV\0\0\0\0" "8CAR.WAV\0\0\0\0" "9CAR.WAV\0\0\0\0"
    "10CAR.WAV\0\0\0" "11CAR.WAV\0\0\0" "12CAR.WAV\0\0\0"
    "13CAR.WAV\0\0\0" "14CAR.WAV\0\0\0" "15CAR.WAV\0\0\0"
    "16CAR.WAV\0\0\0" "17CAR.WAV\0\0\0" "18CAR.WAV\0\0\0"
    "19CAR.WAV\0\0\0" "20CAR.WAV\0\0\0" "21CAR.WAV\0\0\0"
    "22CAR.WAV\0\0\0" "23CAR.WAV\0\0\0" "24CAR.WAV\0\0\0"
    "25CAR.WAV\0\0\0" "26CAR.WAV\0\0\0" "27CAR.WAV\0\0\0"
    "28CAR.WAV\0\0\0" "29CAR.WAV\0\0\0" "30CAR.WAV\0\0\0"
    "31CAR.WAV\0\0\0" "32CAR.WAV\0\0\0" "33CAR.WAV\0\0\0"
    "34CAR.WAV\0\0\0" "35CAR.WAV\0\0\0" "36CAR.WAV\0\0\0"
    "37CAR.WAV\0\0\0" "38CAR.WAV\0\0\0" "39CAR.WAV\0\0\0"
    "40CAR.WAV\0\0\0" "41CAR.WAV\0\0\0" "42CAR.WAV\0\0\0"
    "43CAR.WAV\0\0\0" "44CAR.WAV\0\0\0" "45CAR.WAV\0\0\0"
    "46CAR.WAV\0\0\0" "47CAR.WAV\0\0\0" "48CAR.WAV\0\0\0"
    "49CAR.WAV\0\0\0" "50CAR.WAV\0\0\0" "51CAR.WAV\0\0\0"
    "52CAR.WAV\0\0\0" "53CAR.WAV\0\0\0" "54CAR.WAV\0\0\0"
    "55CAR.WAV\0\0\0" "56CAR.WAV\0\0\0" "57CAR.WAV\0\0\0"
    "58CAR.WAV\0\0\0" "59CAR.WAV\0\0\0" "60CAR.WAV\0\0\0"
    "61CAR.WAV\0\0\0" "62CAR.WAV\0\0\0" "63CAR.WAV\0\0\0"
    "64CAR.WAV\0\0\0" "65CAR.WAV\0\0\0" "66CAR.WAV\0\0\0"
    "67CAR.WAV\0\0\0" "68CAR.WAV\0\0\0" "69CAR.WAV\0\0\0"
    "70CAR.WAV\0\0\0" "71CAR.WAV\0\0\0" "72CAR.WAV\0\0\0"
    "73CAR.WAV\0\0\0" "74CAR.WAV\0\0\0" "75CAR.WAV\0\0\0"
    "76CAR.WAV\0\0\0" "77CAR.WAV\0\0\0" "78CAR.WAV\0\0\0"
    "79CAR.WAV\0\0\0" "80CAR.WAV\0\0\0" "81CAR.WAV\0\0\0"
    "82CAR.WAV\0\0\0" "83CAR.WAV\0\0\0" "84CAR.WAV\0\0\0"
    "85CAR.WAV\0\0\0" "86CAR.WAV\0\0\0" "87CAR.WAV\0\0\0"
    "88CAR.WAV\0\0\0" "89CAR.WAV\0\0\0" "90CAR.WAV\0\0\0"
    "91CAR.WAV\0\0\0" "92CAR.WAV\0\0\0" "93CAR.WAV\0\0\0"
    "94CAR.WAV\0\0\0" "95CAR.WAV\0\0\0" "96CAR.WAV\0\0\0"
    "97CAR.WAV\0\0\0" "98CAR.WAV\0\0\0" "99CAR.WAV\0\0\0"
    "THE100CAR.WAV\0\0\0" "THE200CAR.WAV\0\0\0" "THE300CAR.WAV\0\0\0"
    "THE400CAR.WAV\0\0\0" "THE500CAR.WAV\0\0\0" "THE600CAR.WAV\0\0\0"
    "THE700CAR.WAV\0\0\0" "THE800CAR.WAV\0\0\0" "THE900CAR.WAV\0\0\0\0\0\0";
NR_ASSERT_LAYOUT_32((sizeof(secondary_name_bytes) == 1640), "");
}

const char* volatile session_voice_extra_names_00732ab8[] = {
    extra_name_bytes + 0x000, extra_name_bytes + 0x00c, extra_name_bytes + 0x018,
    extra_name_bytes + 0x024, extra_name_bytes + 0x030, extra_name_bytes + 0x03c,
    extra_name_bytes + 0x048, extra_name_bytes + 0x054, extra_name_bytes + 0x060,
    extra_name_bytes + 0x06c,
};
NR_ASSERT_LAYOUT_32((sizeof(session_voice_extra_names_00732ab8) == 40), "");

const char* volatile session_voice_secondary_names_00733148[] = {
    secondary_name_bytes + 0x000, secondary_name_bytes + 0x008, secondary_name_bytes + 0x018,
    secondary_name_bytes + 0x028, secondary_name_bytes + 0x03c, secondary_name_bytes + 0x048,
    secondary_name_bytes + 0x058, secondary_name_bytes + 0x064, secondary_name_bytes + 0x070,
    secondary_name_bytes + 0x07c, secondary_name_bytes + 0x088, secondary_name_bytes + 0x094,
    secondary_name_bytes + 0x0a0, secondary_name_bytes + 0x0ac, secondary_name_bytes + 0x0b8,
    secondary_name_bytes + 0x0c4, secondary_name_bytes + 0x0d0, secondary_name_bytes + 0x0dc,
    secondary_name_bytes + 0x0e8, secondary_name_bytes + 0x0f4, secondary_name_bytes + 0x100,
    secondary_name_bytes + 0x10c, secondary_name_bytes + 0x118, secondary_name_bytes + 0x124,
    secondary_name_bytes + 0x130, secondary_name_bytes + 0x13c, secondary_name_bytes + 0x148,
    secondary_name_bytes + 0x154, secondary_name_bytes + 0x160, secondary_name_bytes + 0x16c,
    secondary_name_bytes + 0x178, secondary_name_bytes + 0x184, secondary_name_bytes + 0x190,
    secondary_name_bytes + 0x19c, secondary_name_bytes + 0x1a8, secondary_name_bytes + 0x1b4,
    secondary_name_bytes + 0x1c0, secondary_name_bytes + 0x1cc, secondary_name_bytes + 0x1d8,
    secondary_name_bytes + 0x1e4, secondary_name_bytes + 0x1f0, secondary_name_bytes + 0x1fc,
    secondary_name_bytes + 0x208, secondary_name_bytes + 0x214, secondary_name_bytes + 0x220,
    secondary_name_bytes + 0x22c, secondary_name_bytes + 0x238, secondary_name_bytes + 0x244,
    secondary_name_bytes + 0x250, secondary_name_bytes + 0x25c, secondary_name_bytes + 0x268,
    secondary_name_bytes + 0x274, secondary_name_bytes + 0x280, secondary_name_bytes + 0x28c,
    secondary_name_bytes + 0x298, secondary_name_bytes + 0x2a4, secondary_name_bytes + 0x2b0,
    secondary_name_bytes + 0x2bc, secondary_name_bytes + 0x2c8, secondary_name_bytes + 0x2d4,
    secondary_name_bytes + 0x2e0, secondary_name_bytes + 0x2ec, secondary_name_bytes + 0x2f8,
    secondary_name_bytes + 0x304, secondary_name_bytes + 0x310, secondary_name_bytes + 0x31c,
    secondary_name_bytes + 0x328, secondary_name_bytes + 0x334, secondary_name_bytes + 0x340,
    secondary_name_bytes + 0x34c, secondary_name_bytes + 0x358, secondary_name_bytes + 0x364,
    secondary_name_bytes + 0x370, secondary_name_bytes + 0x37c, secondary_name_bytes + 0x388,
    secondary_name_bytes + 0x394, secondary_name_bytes + 0x3a0, secondary_name_bytes + 0x3ac,
    secondary_name_bytes + 0x3b8, secondary_name_bytes + 0x3c4, secondary_name_bytes + 0x3d0,
    secondary_name_bytes + 0x3dc, secondary_name_bytes + 0x3e8, secondary_name_bytes + 0x3f4,
    secondary_name_bytes + 0x400, secondary_name_bytes + 0x40c, secondary_name_bytes + 0x418,
    secondary_name_bytes + 0x424, secondary_name_bytes + 0x430, secondary_name_bytes + 0x43c,
    secondary_name_bytes + 0x448, secondary_name_bytes + 0x454, secondary_name_bytes + 0x460,
    secondary_name_bytes + 0x46c, secondary_name_bytes + 0x478, secondary_name_bytes + 0x484,
    secondary_name_bytes + 0x490, secondary_name_bytes + 0x49c, secondary_name_bytes + 0x4a8,
    secondary_name_bytes + 0x4b4, secondary_name_bytes + 0x4c0, secondary_name_bytes + 0x4cc,
    secondary_name_bytes + 0x4d8, secondary_name_bytes + 0x4e4, secondary_name_bytes + 0x4f0,
    secondary_name_bytes + 0x4fc, secondary_name_bytes + 0x508, secondary_name_bytes + 0x514,
    secondary_name_bytes + 0x520, secondary_name_bytes + 0x52c, secondary_name_bytes + 0x538,
    secondary_name_bytes + 0x544, secondary_name_bytes + 0x550, secondary_name_bytes + 0x55c,
    secondary_name_bytes + 0x568, secondary_name_bytes + 0x574, secondary_name_bytes + 0x580,
    secondary_name_bytes + 0x58c, secondary_name_bytes + 0x598, secondary_name_bytes + 0x5a4,
    secondary_name_bytes + 0x5b0, secondary_name_bytes + 0x5bc, secondary_name_bytes + 0x5c8,
    secondary_name_bytes + 0x5d4, secondary_name_bytes + 0x5e4, secondary_name_bytes + 0x5f4,
    secondary_name_bytes + 0x604, secondary_name_bytes + 0x614, secondary_name_bytes + 0x624,
    secondary_name_bytes + 0x634, secondary_name_bytes + 0x644, secondary_name_bytes + 0x654,
};
NR_ASSERT_LAYOUT_32((sizeof(session_voice_secondary_names_00733148) == 528), "");

alignas(4) char session_voice_primary_directory_00733580[12] = "sound/spcc";
alignas(4) char session_voice_primary_fallback_0073358c[12] = "NOISE1.WAV";
alignas(4) char session_voice_primary_fallback_directory_00733598[12] = "sound/spcc";
alignas(4) char session_voice_default_name_007335a4[12] = "NOISE1.WAV";
alignas(4) char session_voice_secondary_directory_007335b0[12] = "sound/spcc";
alignas(4) char session_voice_secondary_fallback_007335bc[12] = "NOISE1.WAV";
alignas(4) char session_voice_secondary_fallback_directory_007335c8[12] = "sound/spcc";
alignas(4) char session_voice_subdirectory_007336d8[8] = "SPCC";
alignas(4) char session_voice_sound_directory_007336e0[8] = "SOUND";

namespace {
SessionVoiceRecord* primary() {
    return reinterpret_cast<SessionVoiceRecord*>(session_voice_storage_0089e474 + 12);
}
void clear_resource_flag(void* resource) {
    auto* data = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(resource) + 12);
    if (data != nullptr) *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(data) + 45) = 0;
}
void** table_of(void* object) { return *static_cast<void** volatile*>(object); }
}

// Main 004534B0..004534E8.
const char* __cdecl session_voice_name_004534b0(std::int32_t index) {
    if (index >= 0 && index < 403) return session_voice_definitions_0072e394.rows[index].filename;
    if (index >= 403 && index < 413) return session_voice_extra_names_00732ab8[index - 403];
    return session_voice_default_name_007335a4;
}

// Main 004534F0..0045350F.
std::uint32_t __cdecl session_voice_state_004534f0(std::int32_t index) {
    return index >= 0 && index < 403 ? session_voice_definitions_0072e394.rows[index].message_id : 0;
}

// Main 004533F0..004534AE.
std::uint32_t __cdecl load_session_voice_primary_004533f0() {
    if (*static_cast<volatile std::uint8_t*>(menus::sound_dispatch_enabled_00732a3a) != 0) {
        for (std::int32_t i = 0; i != 413; ++i) {
            primary()[i].name = session_voice_name_004534b0(i);
            primary()[i].state = session_voice_state_004534f0(i);
            primary()[i].load_required = 1;
            refresh_session_voice_00453510(primary() + i);
        }
    } else {
        for (std::int32_t i = 0; i != 413; ++i) {
            const auto* name = session_voice_name_004534b0(i);
            auto* resource = menus::resource_manager_00611db0()->load_00612160(
                session_voice_primary_directory_00733580, name);
            primary()[i].resource = resource;
            if (resource == nullptr) {
                resource = menus::resource_manager_00611db0()->load_00612160(
                    session_voice_primary_fallback_directory_00733598, session_voice_primary_fallback_0073358c);
                primary()[i].resource = resource;
                if (resource == nullptr) { release_session_voice_primary_00453640(); return 0; }
                primary()[i].state = 0;
            } else {
                clear_resource_flag(resource);
                primary()[i].state = session_voice_state_004534f0(i);
            }
        }
    }
    return 1;
}

// Main 00453700..004537B3. The dispatch route really refreshes the primary bank.
std::uint32_t __cdecl load_session_voice_secondary_00453700() {
    if (*static_cast<volatile std::uint8_t*>(menus::sound_dispatch_enabled_00732a3a) != 0) {
        for (std::uint32_t i = 0; i != 132; ++i) {
            session_voice_secondary_008a1e58[i].name = session_voice_secondary_names_00733148[i];
            session_voice_secondary_008a1e58[i].load_required = 1;
            refresh_session_voice_00453510(primary() + i);
        }
    } else {
        for (std::uint32_t i = 0; i != 132; ++i) {
            const auto* name = session_voice_secondary_names_00733148[i];
            auto* resource = menus::resource_manager_00611db0()->load_00612160(
                session_voice_secondary_directory_007335b0, name);
            session_voice_secondary_008a1e58[i].resource = resource;
            if (resource == nullptr) {
                resource = menus::resource_manager_00611db0()->load_00612160(
                    session_voice_secondary_fallback_directory_007335c8, session_voice_secondary_fallback_007335bc);
                session_voice_secondary_008a1e58[i].resource = resource;
                if (resource == nullptr) { release_session_voice_primary_00453640(); return 0; }
            } else clear_resource_flag(resource);
            session_voice_secondary_008a1e58[i].state = 0;
        }
    }
    return 1;
}

// Main 00453510..0045363D captures the source and name before its guards.
void __cdecl refresh_session_voice_00453510(SessionVoiceRecord* record) {
    void* const source = static_cast<std::uint8_t* volatile&>(menus::sound_dispatch_source_00732a3c);
    const char* const name = record->name;
    if (source == nullptr || name == nullptr) return;
    if (record->load_required == 0) {
        const auto first = record->value_08;
        auto* table = table_of(source);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[9])(source, first);
        const auto second = record->value_0c;
        table = table_of(source);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[10])(source, second);
        return;
    }
    if (static_cast<int>(::fileChDir(::fileGetHomeDir())) == 0) return;
    if (static_cast<int>(::fileChDir(session_voice_sound_directory_007336e0)) == 0) return;
    if (static_cast<int>(::fileChDir(session_voice_subdirectory_007336d8)) == 0) return;
    ::PapyFile* volatile file;
    if (static_cast<int>(::libfileOpenRead(const_cast<::PapyFile**>(&file), name)) != 1) return;
    auto* const opened_file = file;
    std::uint32_t first = 0, second = 0, third = 0;
    void* const temporary = decode_session_voice_004ed770(opened_file, 0x3f800000, 0, source, 0, 1,
        &first, reinterpret_cast<std::uint16_t*>(&second), reinterpret_cast<std::uint16_t*>(&third));
    auto* table = table_of(source);
    record->load_required = 0;
    record->value_08 = reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[11])(source);
    table = table_of(source);
    const auto value = reinterpret_cast<std::uint32_t(__thiscall*)(void*)>(table[20])(source);
    const auto captured_second = *static_cast<volatile std::uint32_t*>(&second);
    const auto captured_first = *static_cast<volatile std::uint32_t*>(&first);
    record->value_0c = value;
    const auto captured_third = *static_cast<volatile std::uint32_t*>(&third);
    record->value_14 = captured_second;
    table = table_of(source);
    record->value_10 = captured_first;
    record->value_18 = captured_third;
    reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[8])(source, 0);
    ::fileClose(file);
    if (temporary != nullptr)
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table_of(temporary)[0])(temporary, 1);
}

// Main 004548F0..00454924.
void __cdecl set_session_voice_text_004548f0(const wchar_t* text) {
    session_voice_text_ready_008a19bd = 0;
    if (text != nullptr) crt_wide_copy_006c5ac2(session_voice_text_008a1a48, text);
    else *static_cast<volatile wchar_t*>(session_voice_text_008a1a48) = 0;
    session_voice_text_ready_008a19bd = 1;
}
}

// === src/core/session_voice_decode.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 004ED770..004ED9B3. Successful streaming keeps the native open MMIO handle.
void* __cdecl decode_session_voice_004ed770(::PapyFile* volatile file, std::uint32_t volatile scale,
    std::uint32_t volatile repeat, void* volatile source, std::uint32_t volatile clone,
    std::uint32_t streaming, std::uint32_t* volatile rate, std::uint16_t* volatile bits,
    std::uint16_t* volatile channels) {
    WAVEFORMATEX format;
    if (static_cast<std::uint8_t>(streaming) == 0) {
        format.wFormatTag = 1;
        format.nChannels = *reinterpret_cast<const volatile std::uint16_t*>(channels);
        format.nSamplesPerSec = *reinterpret_cast<const volatile std::uint32_t*>(rate);
        format.wBitsPerSample = *reinterpret_cast<const volatile std::uint16_t*>(bits);
        return create_session_voice_004ed9c0(source, clone, &format, repeat, scale, rate, bits, channels);
    }
    auto* captured_file = file;
    const auto size = static_cast<std::int32_t>(::fileSize(captured_file));
    auto length = size < 0x800 ? size : 0x800;
    const auto open = &::mmioOpenA;
    char* buffer = nullptr;
    std::int32_t attempt = 0;
    while (attempt < 5 && length <= size) {
        if (buffer != nullptr) menus::mem_free_005cfccc(buffer);
        void* volatile allocation;
        const auto allocated = static_cast<std::uint32_t>(menus::mem_allocate_005cfce4(const_cast<void**>(&allocation), std::uint32_t(length)));
        const auto returned = reinterpret_cast<std::uintptr_t>(allocation);
        buffer = reinterpret_cast<char*>((0u - std::uint32_t(allocated != 0)) & returned);
        ::fileSeekFromStart(captured_file, 0);
        if (static_cast<std::uint32_t>(::_fileReadExact(captured_file, buffer, std::uint32_t(length))) != 0) {
            MMIOINFO info;
            auto* words = reinterpret_cast<volatile std::uint32_t*>(&info);
            for (unsigned i = 0; i != 18; ++i) words[i] = 0;
            HMMIO handle = nullptr;
            info.pchBuffer = buffer;
            info.cchBuffer = length;
            info.fccIOProc = 0x204d454d;
            handle = open(nullptr, &info, 0);
            if (handle != nullptr) {
                MMCKINFO container;
                if (menus::read_wave_header_004edea0(&handle, &container, &format)) {
                    MMCKINFO data;
                    data.ckid = 0x61746164;
                    if (::mmioDescend(handle, &data, &container, 0x10) == 0) {
                        auto* const captured_source = source;
                        auto* table = *reinterpret_cast<void** volatile*>(captured_source);
                        reinterpret_cast<void (__thiscall*)(void*, ::PapyFile*)>(table[8])(captured_source, file);
                        const auto offset = *static_cast<volatile DWORD*>(&data.dwDataOffset);
                        table = *reinterpret_cast<void** volatile*>(captured_source);
                        reinterpret_cast<void (__thiscall*)(void*, std::uint32_t)>(table[9])(captured_source, offset);
                        const auto bytes = *static_cast<volatile DWORD*>(&data.cksize);
                        table = *reinterpret_cast<void** volatile*>(captured_source);
                        reinterpret_cast<void (__thiscall*)(void*, std::uint32_t)>(table[10])(captured_source, bytes);
                        if (buffer != nullptr) menus::mem_free_005cfccc(buffer);
                        return create_session_voice_004ed9c0(captured_source, clone, &format, repeat, scale, rate, bits, channels);
                    }
                }
                ::mmioClose(handle, 0);
            }
        }
        captured_file = file;
        length = static_cast<std::int32_t>(std::uint32_t(length) + 0x400u);
        ++attempt;
    }
    if (buffer != nullptr) menus::mem_free_005cfccc(buffer);
    return nullptr;
}

// Main 004ED9C0..004EDB01. All three optional outputs receive DWORD stores.
void* __cdecl create_session_voice_004ed9c0(void* volatile source, std::uint32_t volatile clone,
    const WAVEFORMATEX* input, std::uint32_t volatile repeat, std::uint32_t volatile scale,
    std::uint32_t* volatile rate, std::uint16_t* volatile bits, std::uint16_t* volatile channels) {
    auto& format = *static_cast<const volatile WAVEFORMATEX*>(input);
    auto* destination = rate;
    if (destination != nullptr) *static_cast<volatile std::uint32_t*>(destination) = format.nSamplesPerSec;
    auto* bits_destination = bits;
    if (bits_destination != nullptr) *reinterpret_cast<volatile std::uint32_t*>(bits_destination) = format.wBitsPerSample;
    auto* channels_destination = channels;
    if (channels_destination != nullptr) *reinterpret_cast<volatile std::uint32_t*>(channels_destination) = format.nChannels;
    if (format.wFormatTag != 1) return nullptr;
    const auto mono = format.nChannels == 1;
    const auto sample_rate = format.nSamplesPerSec;
    int kind;
    if (mono && sample_rate == 0x1588 && format.wBitsPerSample == 8) kind = 0;
    else if (sample_rate == 0x5622 && format.wBitsPerSample == 16) kind = mono ? 1 : 2;
    else return nullptr;
    auto* captured_source = source;
    void* provider;
    auto* table = *reinterpret_cast<void** volatile*>(captured_source);
    if (static_cast<std::uint8_t>(clone) != 0)
        provider = reinterpret_cast<void* (__thiscall*)(void*)>(table[0])(captured_source);
    else {
        provider = captured_source;
        reinterpret_cast<void (__thiscall*)(void*)>(table[1])(captured_source);
    }
    menus::WaveVoice* voice;
    if (kind == 0) voice = allocate_session_voice_004f2860(0x2e);
    else if (kind == 1) voice = allocate_session_voice_004f2f50(0x2e);
    else voice = allocate_session_voice_004f25d0(0x2e);
    if (!voice) return nullptr;
    if (kind == 0) return initialize_session_voice_004f2720(voice, nullptr, scale, repeat, provider);
    if (kind == 1) return initialize_session_voice_004f2e10(voice, nullptr, scale, repeat, provider);
    return initialize_session_voice_004f2490(voice, nullptr, scale, repeat, provider);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/session_voice_factories.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
namespace {
menus::WaveVoice* take_voice() {
    auto* pool = *static_cast<menus::WaveVoicePool* volatile*>(&menus::wave_voice_pool_00a57430);
    auto* first = static_cast<volatile menus::WaveVoicePool*>(pool)->first;
    auto* last = static_cast<volatile menus::WaveVoicePool*>(pool)->last;
    if (first == last) return nullptr;
    static_cast<volatile menus::WaveVoicePool*>(pool)->first = *reinterpret_cast<void* volatile*>(first);
    return static_cast<menus::WaveVoice*>(first);
}
}
// Main 004F2860..004F2876, 004F2F50..004F2F66, and 004F25D0..004F25E6.
menus::WaveVoice* __cdecl allocate_session_voice_004f2860(std::uint32_t) { return take_voice(); }
menus::WaveVoice* __cdecl allocate_session_voice_004f2f50(std::uint32_t) { return take_voice(); }
menus::WaveVoice* __cdecl allocate_session_voice_004f25d0(std::uint32_t) { return take_voice(); }

// Main 004F1250..004F1258.
menus::WaveBuffer* __fastcall clear_session_wave_buffer_004f1250(menus::WaveBuffer* buffer) { buffer->block = nullptr; return buffer; }

// Main 004F2720..004F274E.
menus::WaveVoice* __fastcall initialize_session_voice_004f2720(menus::WaveVoice* voice, void*,
    std::uint32_t volatile scale, std::uint32_t repeat, void* volatile source) {
    const auto captured_repeat = repeat;
    menus::WaveBuffer buffer;
    clear_session_wave_buffer_004f1250(&buffer);
    using Initialize = menus::WaveVoice* (__fastcall*)(menus::WaveVoice*, void*, std::uint32_t, menus::WaveBuffer, std::uint32_t);
    reinterpret_cast<Initialize>(menus::initialize_pcm_voice_004edb70)(voice, nullptr, scale, buffer, captured_repeat);
    const auto captured_source = reinterpret_cast<std::uint32_t>(source);
    static_cast<volatile menus::WaveVoice*>(voice)->table = const_cast<void**>(session_voice_table_006f3ba4);
    static_cast<volatile menus::WaveVoice*>(voice)->unknown_1c = captured_source;
    return voice;
}
// Main 004F2E10..004F2E3E.
menus::WaveVoice* __fastcall initialize_session_voice_004f2e10(menus::WaveVoice* voice, void*,
    std::uint32_t volatile scale, std::uint32_t repeat, void* volatile source) {
    const auto captured_repeat = repeat;
    menus::WaveBuffer buffer;
    clear_session_wave_buffer_004f1250(&buffer);
    using Initialize = menus::WaveVoice* (__fastcall*)(menus::WaveVoice*, void*, std::uint32_t, menus::WaveBuffer, std::uint32_t);
    reinterpret_cast<Initialize>(menus::initialize_pcm_voice_004edb70)(voice, nullptr, scale, buffer, captured_repeat);
    const auto captured_source = reinterpret_cast<std::uint32_t>(source);
    static_cast<volatile menus::WaveVoice*>(voice)->table = const_cast<void**>(session_voice_table_006f3bd8);
    static_cast<volatile menus::WaveVoice*>(voice)->unknown_1c = captured_source;
    return voice;
}
// Main 004F2490..004F24BE.
menus::WaveVoice* __fastcall initialize_session_voice_004f2490(menus::WaveVoice* voice, void*,
    std::uint32_t volatile scale, std::uint32_t repeat, void* volatile source) {
    const auto captured_repeat = repeat;
    menus::WaveBuffer buffer;
    clear_session_wave_buffer_004f1250(&buffer);
    using Initialize = menus::WaveVoice* (__fastcall*)(menus::WaveVoice*, void*, std::uint32_t, menus::WaveBuffer, std::uint32_t);
    reinterpret_cast<Initialize>(menus::initialize_pcm_voice_004edb70)(voice, nullptr, scale, buffer, captured_repeat);
    const auto captured_source = reinterpret_cast<std::uint32_t>(source);
    static_cast<volatile menus::WaveVoice*>(voice)->table = const_cast<void**>(session_voice_table_006f3b70);
    static_cast<volatile menus::WaveVoice*>(voice)->unknown_1c = captured_source;
    return voice;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/session_voice_source_lifetime.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
namespace {
void copy_fields(SessionSourceVoice* voice, SessionSourceVoice* result, void* const* table) {
    auto* source = static_cast<volatile SessionSourceVoice*>(voice);
    auto* target = static_cast<volatile SessionSourceVoice*>(result);
    auto argument = source->argument_04;
    auto scale = *reinterpret_cast<volatile std::uint32_t*>(&voice->scale);
    target->argument_04 = argument;
    auto root_scale = *reinterpret_cast<volatile std::uint32_t*>(&voice->root_scale);
    *reinterpret_cast<volatile std::uint32_t*>(&result->root_scale) = root_scale;
    auto* block = source->input.block;
    *reinterpret_cast<volatile std::uint32_t*>(&result->scale) = scale;
    target->table = menus::wave_voice_table_006f3938;
    target->input.block = block;
    if (block) ++reinterpret_cast<volatile std::uint32_t*>(block)[0];
    auto* data = source->data;
    auto* cursor = source->cursor;
    target->data = data;
    auto provider = source->unknown_1c;
    target->cursor = cursor;
    auto value20 = source->unknown_20;
    target->unknown_1c = provider;
    auto value24 = source->unknown_24;
    target->unknown_20 = value20;
    auto value28 = source->unknown_28;
    target->unknown_24 = value24;
    auto value29 = source->unknown_29;
    target->unknown_28 = value28;
    auto value2b = source->unknown_2b;
    target->unknown_29 = value29;
    auto value2d = source->argument_2d;
    target->unknown_2b = value2b;
    target->argument_2d = value2d;
    target->table = const_cast<void**>(table);
}
}
// Main 004F2E40..004F2E63 and 004F24C0..004F24E3.
void __fastcall dispose_source_mono_004f2e40(SessionSourceVoice* voice) {
    auto* current = static_cast<volatile SessionSourceVoice*>(voice);
    auto* provider = reinterpret_cast<void*>(current->unknown_1c);
    current->table = const_cast<void**>(session_voice_table_006f3bd8);
    if (provider) {
        auto* table = *reinterpret_cast<void** volatile*>(provider);
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(provider);
        current->unknown_1c = 0;
    }
    menus::dispose_pcm_voice_004edbd0(voice);
}
void __fastcall dispose_source_nonmono_004f24c0(SessionSourceVoice* voice) {
    auto* current = static_cast<volatile SessionSourceVoice*>(voice);
    auto* provider = reinterpret_cast<void*>(current->unknown_1c);
    current->table = const_cast<void**>(session_voice_table_006f3b70);
    if (provider) {
        auto* table = *reinterpret_cast<void** volatile*>(provider);
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(provider);
        current->unknown_1c = 0;
    }
    menus::dispose_pcm_voice_004edbd0(voice);
}
// Main 004F2F10..004F2F2E and 004F2590..004F25AE.
void* __fastcall attach_source_mono_004f2f10(SessionSourceVoice* voice, void*, void* provider) {
    void* result = nullptr;
    if (provider) result = reinterpret_cast<void*(__thiscall*)(void*)>((*reinterpret_cast<void** volatile*>(provider))[0])(provider);
    static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c = reinterpret_cast<std::uint32_t>(result);
    return result;
}
void* __fastcall attach_source_nonmono_004f2590(SessionSourceVoice* voice, void*, void* provider) {
    void* result = nullptr;
    if (provider) result = reinterpret_cast<void*(__thiscall*)(void*)>((*reinterpret_cast<void** volatile*>(provider))[0])(provider);
    static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c = reinterpret_cast<std::uint32_t>(result);
    return result;
}
// Main 004F2E70..004F2F09 and 004F24F0..004F2589.
SessionSourceVoice* __fastcall clone_source_mono_004f2e70(SessionSourceVoice* voice) {
    auto* result = allocate_session_voice_004f2f50(0x2e);
    if (result) copy_fields(voice, result, session_voice_table_006f3bd8);
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    attach_source_mono_004f2f10(result, nullptr, provider);
    return result;
}
SessionSourceVoice* __fastcall clone_source_nonmono_004f24f0(SessionSourceVoice* voice) {
    auto* result = allocate_session_voice_004f25d0(0x2e);
    if (result) copy_fields(voice, result, session_voice_table_006f3b70);
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    attach_source_nonmono_004f2590(result, nullptr, provider);
    return result;
}
// Main 004F2F70..004F2F81 and 004F25F0..004F2601.
void __cdecl free_source_mono_004f2f70(SessionSourceVoice* voice, std::uint32_t) {
    auto* pool = *static_cast<menus::WaveVoicePool* volatile*>(&menus::wave_voice_pool_00a57430);
    auto* tail = static_cast<volatile menus::WaveVoicePool*>(pool)->last;
    static_cast<volatile menus::WaveVoicePool*>(pool)->last = voice;
    *reinterpret_cast<void* volatile*>(tail) = voice;
}
void __cdecl free_source_nonmono_004f25f0(SessionSourceVoice* voice, std::uint32_t) {
    auto* pool = *static_cast<menus::WaveVoicePool* volatile*>(&menus::wave_voice_pool_00a57430);
    auto* tail = static_cast<volatile menus::WaveVoicePool*>(pool)->last;
    static_cast<volatile menus::WaveVoicePool*>(pool)->last = voice;
    *reinterpret_cast<void* volatile*>(tail) = voice;
}
// Main 004F3050..004F306F and 004F2700..004F271F.
SessionSourceVoice* __fastcall delete_source_mono_004f3050(SessionSourceVoice* voice, void*, std::uint32_t volatile flags) {
    dispose_source_mono_004f2e40(voice);
    if (static_cast<std::uint8_t>(flags) & 1) free_source_mono_004f2f70(voice, 0x2e);
    return voice;
}
SessionSourceVoice* __fastcall delete_source_nonmono_004f2700(SessionSourceVoice* voice, void*, std::uint32_t volatile flags) {
    dispose_source_nonmono_004f24c0(voice);
    if (static_cast<std::uint8_t>(flags) & 1) free_source_nonmono_004f25f0(voice, 0x2e);
    return voice;
}
// Main 004F2750..004F2773.
void __fastcall dispose_source_5512_004f2750(SessionSourceVoice* voice) {
    auto* current = static_cast<volatile SessionSourceVoice*>(voice);
    auto* provider = reinterpret_cast<void*>(current->unknown_1c);
    current->table = const_cast<void**>(session_voice_table_006f3ba4);
    if (provider) {
        auto* table = *reinterpret_cast<void** volatile*>(provider);
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(provider);
        current->unknown_1c = 0;
    }
    menus::dispose_pcm_voice_004edbd0(voice);
}
// Main 004F2820..004F283E.
void* __fastcall attach_source_5512_004f2820(SessionSourceVoice* voice, void*, void* provider) {
    void* result = nullptr;
    if (provider) result = reinterpret_cast<void*(__thiscall*)(void*)>((*reinterpret_cast<void** volatile*>(provider))[0])(provider);
    static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c = reinterpret_cast<std::uint32_t>(result);
    return result;
}
// Main 004F2780..004F2819.
SessionSourceVoice* __fastcall clone_source_5512_004f2780(SessionSourceVoice* voice) {
    auto* result = allocate_session_voice_004f2860(0x2e);
    if (result) copy_fields(voice, result, session_voice_table_006f3ba4);
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    attach_source_5512_004f2820(result, nullptr, provider);
    return result;
}
// Main 004F2880..004F2891.
void __cdecl free_source_5512_004f2880(SessionSourceVoice* voice, std::uint32_t) {
    auto* pool = *static_cast<menus::WaveVoicePool* volatile*>(&menus::wave_voice_pool_00a57430);
    auto* tail = static_cast<volatile menus::WaveVoicePool*>(pool)->last;
    static_cast<volatile menus::WaveVoicePool*>(pool)->last = voice;
    *reinterpret_cast<void* volatile*>(tail) = voice;
}
// Main 004F2DF0..004F2E0F.
SessionSourceVoice* __fastcall delete_source_5512_004f2df0(SessionSourceVoice* voice, void*, std::uint32_t volatile flags) {
    dispose_source_5512_004f2750(voice);
    if (static_cast<std::uint8_t>(flags) & 1) free_source_5512_004f2880(voice, 0x2e);
    return voice;
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/session_voice_source_playback.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// Main 004F2F30..004F2F4C and 004F25B0..004F25CD use logical shifts.
std::uint32_t __fastcall source_mono_length_004f2f30(SessionSourceVoice* voice) {
    auto* current = static_cast<volatile SessionSourceVoice*>(voice);
    if (current->argument_2d) return 0xffffffff;
    auto* provider = reinterpret_cast<void*>(current->unknown_1c);
    if (!provider) return 0;
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>((*reinterpret_cast<void** volatile*>(provider))[12])(provider) >> 1;
}
std::uint32_t __fastcall source_nonmono_length_004f25b0(SessionSourceVoice* voice) {
    auto* current = static_cast<volatile SessionSourceVoice*>(voice);
    if (current->argument_2d) return 0xffffffff;
    auto* provider = reinterpret_cast<void*>(current->unknown_1c);
    if (!provider) return 0;
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>((*reinterpret_cast<void** volatile*>(provider))[12])(provider) >> 2;
}
// Main 004F2F90..004F2FCF. Keep all public words live beside the count local.
std::uint32_t __fastcall read_source_mono_004f2f90(SessionSourceVoice* voice, void*, void* volatile output,
    std::uint32_t volatile samples, std::uint32_t volatile) {
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    if (!provider) return 0;
    std::uint32_t count = 0;
    const auto same = output;
    output = same;
    auto* table = *reinterpret_cast<void** volatile*>(provider);
    reinterpret_cast<void(__thiscall*)(void*, void**, std::uint32_t, std::uint32_t, std::uint32_t*)>(table[5])(
        provider, const_cast<void**>(&output), samples * 2u, 2, &count);
    return count >> 1;
}
// Main 004F2610..004F2651.
std::uint32_t __fastcall read_source_nonmono_004f2610(SessionSourceVoice* voice, void*, void* volatile output,
    std::uint32_t volatile samples, std::uint32_t volatile) {
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    if (!provider) return 0;
    std::uint32_t count = 0;
    const auto same = output;
    output = same;
    auto* table = *reinterpret_cast<void** volatile*>(provider);
    reinterpret_cast<void(__thiscall*)(void*, void**, std::uint32_t, std::uint32_t, std::uint32_t*)>(table[5])(
        provider, const_cast<void**>(&output), samples * 4u, 4, &count);
    return count >> 2;
}
namespace {
struct SkipResult { std::uint32_t count; void* output; };
NR_ASSERT_LAYOUT_32((sizeof(SkipResult) == 8 && offsetof(SkipResult, output) == 4), "");
}
// Main 004F2FD0..004F300F and 004F2660..004F26A1.
std::uint32_t __fastcall skip_source_mono_004f2fd0(SessionSourceVoice* voice, void*, std::uint32_t volatile samples) {
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    if (!provider) return 0;
    SkipResult result;
    result.count = 0;
    result.output = nullptr;
    auto* table = *reinterpret_cast<void** volatile*>(provider);
    reinterpret_cast<void(__thiscall*)(void*, void**, std::uint32_t, std::uint32_t, std::uint32_t*)>(table[5])(
        provider, &result.output, samples * 2u, 2, &result.count);
    return result.count >> 1;
}
std::uint32_t __fastcall skip_source_nonmono_004f2660(SessionSourceVoice* voice, void*, std::uint32_t volatile samples) {
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    if (!provider) return 0;
    SkipResult result;
    result.count = 0;
    result.output = nullptr;
    auto* table = *reinterpret_cast<void** volatile*>(provider);
    reinterpret_cast<void(__thiscall*)(void*, void**, std::uint32_t, std::uint32_t, std::uint32_t*)>(table[5])(
        provider, &result.output, samples * 4u, 4, &result.count);
    return result.count >> 2;
}
// Main 004F3010..004F3012 and 004F26B0..004F26B2 are empty callee-cleanup bodies.
void __fastcall seek_source_mono_004f3010(SessionSourceVoice*, void*, std::uint32_t) {}
void __fastcall seek_source_nonmono_004f26b0(SessionSourceVoice*, void*, std::uint32_t) {}
// Main 004F3020..004F3026 and 004F26C0..004F26C6 load the existing zero constant.
float __fastcall source_mono_position_004f3020(SessionSourceVoice*) { return nr::physics::track_zero_006ea454; }
float __fastcall source_nonmono_position_004f26c0(SessionSourceVoice*) { return nr::physics::track_zero_006ea454; }
// Main 004F3030..004F3035, 004F26D0..004F26D5, 004F3040..004F3045, 004F26E0..004F26E5.
std::uint32_t __fastcall source_mono_width_004f3030(SessionSourceVoice*) { return 2; }
std::uint32_t __fastcall source_nonmono_width_004f26d0(SessionSourceVoice*) { return 4; }
std::uint32_t __fastcall source_mono_format_004f3040(SessionSourceVoice*) { return 1; }
std::uint32_t __fastcall source_nonmono_format_004f26e0(SessionSourceVoice*) { return 1; }
// Main 004F26F0..004F26F2 defines only AL.
bool __fastcall source_nonmono_stereo_004f26f0(SessionSourceVoice*) { return true; }
// Main 004F2840..004F2859 returns the provider length without scaling.
std::uint32_t __fastcall source_5512_length_004f2840(SessionSourceVoice* voice) {
    auto* current = static_cast<volatile SessionSourceVoice*>(voice);
    if (current->argument_2d) return 0xffffffff;
    auto* provider = reinterpret_cast<void*>(current->unknown_1c);
    if (!provider) return 0;
    return reinterpret_cast<std::uint32_t(__thiscall*)(void*)>((*reinterpret_cast<void** volatile*>(provider))[12])(provider);
}
// Main 004F2D20..004F2DAC. The provider writes the public samples word.
std::uint32_t __fastcall skip_source_5512_004f2d20(SessionSourceVoice* voice, void*, std::uint32_t volatile samples) {
    struct Scratch { void* output; SessionSourceVoice* voice; } volatile scratch;
    NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 8 && offsetof(Scratch, voice) == 4), "");
    scratch.voice = voice;
    auto* provider = reinterpret_cast<void*>(static_cast<volatile SessionSourceVoice*>(voice)->unknown_1c);
    if (!provider) return 0;
    const auto phase = static_cast<volatile SessionSourceVoice*>(voice)->unknown_28;
    const auto requested = samples;
    const auto total = phase + requested;
    const auto count = (total >> 2) + ((total & 3) != 0);
    samples = 0;
    scratch.output = nullptr;
    auto* table = *reinterpret_cast<void** volatile*>(provider);
    reinterpret_cast<void(__thiscall*)(void*, void**, std::uint32_t, std::uint32_t, std::uint32_t*)>(table[5])(
        provider, const_cast<void**>(&scratch.output), count, 1, const_cast<std::uint32_t*>(&samples));
    auto result = static_cast<std::uint32_t>((4 - static_cast<int>(phase)) % 4) + samples * 4u;
    if (result > requested) result = requested;
    static_cast<volatile SessionSourceVoice*>(scratch.voice)->unknown_28 = (phase + result) & 3;
    return result;
}
// Main 004F2DB0..004F2DB2 is an empty callee-cleanup body.
void __fastcall seek_source_5512_004f2db0(SessionSourceVoice*, void*, std::uint32_t) {}
// Main 004F2DC0..004F2DC6 loads the existing zero constant.
float __fastcall source_5512_position_004f2dc0(SessionSourceVoice*) { return nr::physics::track_zero_006ea454; }
// Main 004F2DD0..004F2DD5 and 004F2DE0..004F2DE5.
std::uint32_t __fastcall source_5512_width_004f2dd0(SessionSourceVoice*) { return 1; }
std::uint32_t __fastcall source_5512_format_004f2de0(SessionSourceVoice*) { return 4; }

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/session_voice_source_tables.cpp ===
namespace nr2003::core {
// Main 006F3B70..006F3BA3 and 006F3BD8..006F3C0B. Adjacent tables bound both owners.
void* const session_voice_table_006f3b70[13] = {
    reinterpret_cast<void*>(&delete_source_nonmono_004f2700), reinterpret_cast<void*>(&clone_source_nonmono_004f24f0),
    reinterpret_cast<void*>(&source_nonmono_length_004f25b0), reinterpret_cast<void*>(&read_source_nonmono_004f2610),
    reinterpret_cast<void*>(&skip_source_nonmono_004f2660), reinterpret_cast<void*>(&menus::reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(&seek_source_nonmono_004f26b0), reinterpret_cast<void*>(&source_nonmono_position_004f26c0),
    reinterpret_cast<void*>(&menus::voice_unit_004ecee0), reinterpret_cast<void*>(&source_nonmono_stereo_004f26f0),
    reinterpret_cast<void*>(&menus::voice_true_004ecf00), reinterpret_cast<void*>(&source_nonmono_width_004f26d0),
    reinterpret_cast<void*>(&source_nonmono_format_004f26e0)
};
void* const session_voice_table_006f3bd8[13] = {
    reinterpret_cast<void*>(&delete_source_mono_004f3050), reinterpret_cast<void*>(&clone_source_mono_004f2e70),
    reinterpret_cast<void*>(&source_mono_length_004f2f30), reinterpret_cast<void*>(&read_source_mono_004f2f90),
    reinterpret_cast<void*>(&skip_source_mono_004f2fd0), reinterpret_cast<void*>(&menus::reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(&seek_source_mono_004f3010), reinterpret_cast<void*>(&source_mono_position_004f3020),
    reinterpret_cast<void*>(&menus::voice_unit_004ecee0), reinterpret_cast<void*>(&menus::voice_false_004ecef0),
    reinterpret_cast<void*>(&menus::voice_true_004ecf00), reinterpret_cast<void*>(&source_mono_width_004f3030),
    reinterpret_cast<void*>(&source_mono_format_004f3040)
};
// Main 006F3BA4..006F3BD7 lies between the two complete 22050 Hz tables.
void* const session_voice_table_006f3ba4[13] = {
    reinterpret_cast<void*>(&delete_source_5512_004f2df0), reinterpret_cast<void*>(&clone_source_5512_004f2780),
    reinterpret_cast<void*>(&source_5512_length_004f2840), reinterpret_cast<void*>(&read_source_5512_004f28a0),
    reinterpret_cast<void*>(&skip_source_5512_004f2d20), reinterpret_cast<void*>(&menus::reset_pcm_cursor_004edc60),
    reinterpret_cast<void*>(&seek_source_5512_004f2db0), reinterpret_cast<void*>(&source_5512_position_004f2dc0),
    reinterpret_cast<void*>(&menus::voice_unit_004ecee0), reinterpret_cast<void*>(&menus::voice_false_004ecef0),
    reinterpret_cast<void*>(&menus::voice_true_004ecf00), reinterpret_cast<void*>(&source_5512_width_004f2dd0),
    reinterpret_cast<void*>(&source_5512_format_004f2de0)
};
NR_ASSERT_LAYOUT_32((sizeof(session_voice_table_006f3ba4) == 52), "");
NR_ASSERT_LAYOUT_32((sizeof(session_voice_table_006f3b70) == 52 && sizeof(session_voice_table_006f3bd8) == 52), "");
}
