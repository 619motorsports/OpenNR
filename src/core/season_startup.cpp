#include "season_startup.h"
#include "crt_formatted_output.h"
#include "task_thread.h"

namespace nr2003::core {

// NR2003.exe 00581710..00581CB8.
__declspec(naked) void __cdecl begin_00581710() {
    __asm {
        SUB ESP,0x18
        PUSH EBX
        PUSH EBP
        PUSH ESI
        PUSH EDI
        XOR EBX,EBX
        XOR EDI,EDI
        MOV ESI,offset season_event_labels_00d68ab0
    season_00581720:
        INC EDI
        PUSH EDI
        PUSH offset season_text_0074fe80
        PUSH ESI
        CALL format_006c4f81
        ADD ESI,0x10
        ADD ESP,0xc
        CMP ESI,offset season_event_labels_00d68ab0 + 1024
        JL season_00581720
        MOV EDI,0x1
        XOR ESI,ESI
    season_00581742:
        PUSH EDI
        LEA EAX,[ESI + season_day_labels_00d68990]
        PUSH offset season_text_0074fe88
        PUSH EAX
        CALL format_006c4f81
        PUSH EDI
        LEA ECX,[ESI + season_hour_labels_00d47dc8]
        PUSH offset season_text_0074fe98
        PUSH ECX
        CALL format_006c4f81
        PUSH EDI
        LEA EDX,[ESI + season_minute_labels_00d68a28]
        PUSH offset season_text_0074fea8
        PUSH EDX
        CALL format_006c4f81
        ADD ESP,0x24
        INC EDI
        ADD ESI,0x10
        LEA EAX,[EDI - 0x1]
        CMP EAX,0x8
        JL season_00581742
        PUSH EBX
        PUSH 0x2
        PUSH offset season_text_0074feb8
        PUSH offset season_text_0074fecc
        PUSH offset season_text_0074fed4
        PUSH 0x3c
        MOV ECX,offset season_name_profile_00d4ae00
        MOV byte ptr [season_name_00d68eb8],0x0
        CALL SeriesProfileValue::initialize_005cfcc6
        PUSH 0x100
        PUSH offset season_name_00d68eb8
        PUSH offset season_name_profile_00d4ae00 + 38
        MOV dword ptr [season_name_profile_00d4ae00 + 34],offset season_name_00d68eb8
        CALL copy_n_006c4b00
        PUSH 0x100
        PUSH offset season_name_profile_00d4ae00 + 38
        PUSH offset season_name_profile_00d4ae00 + 294
        CALL copy_n_006c4b00
        ADD ESP,0x18
        MOV ECX,offset season_year_profile_00d4add0
        MOV dword ptr [season_year_00d68fb8],EBX
        PUSH EBX
        PUSH 0x2
        PUSH offset season_text_0074fedc
        PUSH offset season_text_0074fef0
        PUSH offset season_text_0074fef8
        PUSH 0x3c
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV EAX,[season_year_00d68fb8]
        PUSH EBX
        PUSH 0x2
        PUSH offset season_text_0074ff00
        PUSH offset season_text_0074ff20
        PUSH offset season_text_0074ff2c
        PUSH 0x3c
        MOV ECX,offset season_event_count_profile_00d65c48
        MOV [season_year_profile_00d4add0 + 38],EAX
        MOV dword ptr [season_year_profile_00d4add0 + 34],offset season_year_00d68fb8
        MOV [season_year_profile_00d4add0 + 42],EAX
        MOV dword ptr [season_event_count_00d68fbc],EBX
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV EAX,[season_event_count_00d68fbc]
        XOR EBP,EBP
        MOV [season_event_count_profile_00d65c48 + 38],EAX
        MOV [season_event_count_profile_00d65c48 + 42],EAX
        XOR ESI,ESI
        XOR EAX,EAX
        MOV dword ptr [season_event_count_profile_00d65c48 + 34],offset season_event_count_00d68fbc
        MOV dword ptr [ESP + 0x1c],EBX
        MOV dword ptr [ESP + 0x24],EBX
        MOV EDI,offset season_event_labels_00d68ab0
        MOV dword ptr [ESP + 0x14],EBP
        MOV dword ptr [ESP + 0x20],EAX
        MOV dword ptr [ESP + 0x18],EAX
        JMP season_00581880
    season_0058187c:
        MOV EBP,dword ptr [ESP + 0x14]
    season_00581880:
        MOV ECX,dword ptr [ESP + 0x1c]
        PUSH 0x0
        PUSH 0x2
        PUSH offset season_text_0074ff34
        LEA EAX,[ECX + season_track_names_00d54228]
        PUSH offset season_text_0074ff54
        PUSH EDI
        PUSH 0x3c
        LEA ECX,[EBP + season_track_profiles_00d5c2c8]
        MOV byte ptr [EAX],0x0
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV EDX,dword ptr [ESP + 0x1c]
        LEA EBP,[EBP + season_track_profiles_00d5c2c8 + 38]
        PUSH 0x20
        LEA EAX,[EDX + season_track_names_00d54228]
        PUSH EAX
        PUSH EBP
        MOV dword ptr [EBP - 0x4],EAX
        CALL copy_n_006c4b00
        PUSH 0x20
        PUSH EBP
        ADD EBP,0x20
        PUSH EBP
        CALL copy_n_006c4b00
        MOV EAX,dword ptr [ESP + 0x38]
        ADD ESP,0x18
        LEA ECX,[EBX + season_event_name_profiles_00d667f8]
        PUSH 0x0
        PUSH 0x2
        PUSH offset season_text_0074ff64
        LEA EAX,[EAX + season_event_names_00d5dc48]
        PUSH offset season_text_0074ff78
        PUSH EDI
        PUSH 0x3c
        MOV byte ptr [EAX],0x0
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV ECX,dword ptr [ESP + 0x20]
        LEA EBP,[EBX + season_event_name_profiles_00d667f8 + 38]
        PUSH 0x30
        LEA EAX,[ECX + season_event_names_00d5dc48]
        PUSH EAX
        PUSH EBP
        MOV dword ptr [EBP - 0x4],EAX
        CALL copy_n_006c4b00
        PUSH 0x30
        PUSH EBP
        ADD EBP,0x30
        PUSH EBP
        CALL copy_n_006c4b00
        MOV EDX,dword ptr [ESP + 0x38]
        ADD ESP,0x18
        LEA ECX,[EBX + season_short_name_profiles_00d48c50]
        PUSH 0x0
        PUSH 0x2
        PUSH offset season_text_0074ff80
        LEA EBP,[EDX + season_short_names_00d48050]
        PUSH offset season_text_0074ff98
        PUSH EDI
        PUSH 0x3c
        MOV byte ptr [EBP],0x0
        CALL SeriesProfileValue::initialize_005cfcc6
        LEA EAX,[EBX + season_short_name_profiles_00d48c50 + 38]
        PUSH 0x30
        PUSH EBP
        PUSH EAX
        MOV dword ptr [EBX + season_short_name_profiles_00d48c50 + 34],EBP
        CALL copy_n_006c4b00
        LEA EAX,[EBX + season_short_name_profiles_00d48c50 + 38]
        PUSH 0x30
        PUSH EAX
        LEA EAX,[EBX + season_short_name_profiles_00d48c50 + 86]
        PUSH EAX
        CALL copy_n_006c4b00
        MOV ECX,dword ptr [ESP + 0x34]
        ADD ESP,0x18
        LEA EBP,[ECX + season_artwork_names_00d50c28]
        PUSH 0x0
        PUSH 0x2
        PUSH offset season_text_0074ffa4
        MOV byte ptr [EBP],0x0
        PUSH offset season_text_0074ffcc
        MOV EDX,dword ptr [ESP + 0x24]
        PUSH EDI
        PUSH 0x3c
        LEA ECX,[EDX + season_artwork_profiles_00d520a8]
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV EAX,dword ptr [ESP + 0x14]
        PUSH 0x20
        PUSH EBP
        MOV dword ptr [EAX + season_artwork_profiles_00d520a8 + 34],EBP
        LEA EAX,[EAX + season_artwork_profiles_00d520a8 + 38]
        PUSH EAX
        CALL copy_n_006c4b00
        MOV EAX,dword ptr [ESP + 0x20]
        MOV ECX,dword ptr [ESP + 0x20]
        PUSH 0x20
        LEA EAX,[EAX + season_artwork_profiles_00d520a8 + 38]
        LEA EDX,[ECX + season_artwork_profiles_00d520a8 + 70]
        PUSH EAX
        PUSH EDX
        CALL copy_n_006c4b00
        MOV EAX,dword ptr [ESP + 0x30]
        ADD ESP,0x18
        LEA ECX,[ESI + season_month_profiles_00d64fc8]
        PUSH 0x0
        PUSH 0x2
        PUSH offset season_text_0074ffdc
        LEA EBP,[EAX + season_months_00d65b48]
        PUSH offset season_text_0074fff8
        PUSH EDI
        PUSH 0x3c
        MOV dword ptr [EBP],0x0
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV ECX,dword ptr [ESP + 0x18]
        MOV EAX,dword ptr [EBP]
        PUSH 0x0
        PUSH 0x2
        MOV dword ptr [ESI + season_month_profiles_00d64fc8 + 34],EBP
        PUSH offset season_text_00750000
        LEA EBP,[ECX + season_days_00d47e50]
        PUSH offset season_text_00750018
        PUSH EDI
        PUSH 0x3c
        LEA ECX,[ESI + season_day_profiles_00d65c78]
        MOV dword ptr [ESI + season_month_profiles_00d64fc8 + 38],EAX
        MOV dword ptr [ESI + season_month_profiles_00d64fc8 + 42],EAX
        MOV dword ptr [EBP],0x0
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV EDX,dword ptr [ESP + 0x18]
        MOV EAX,dword ptr [EBP]
        PUSH 0x0
        PUSH 0x2
        MOV dword ptr [ESI + season_day_profiles_00d65c78 + 34],EBP
        PUSH offset season_text_0075001c
        LEA EBP,[EDX + season_laps_00d54a28]
        PUSH offset season_text_00750040
        PUSH EDI
        PUSH 0x3c
        LEA ECX,[ESI + season_lap_profiles_00d51528]
        MOV dword ptr [ESI + season_day_profiles_00d65c78 + 38],EAX
        MOV dword ptr [ESI + season_day_profiles_00d65c78 + 42],EAX
        MOV dword ptr [EBP],0x0
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV EAX,dword ptr [EBP]
        PUSH 0x0
        MOV dword ptr [ESI + season_lap_profiles_00d51528 + 38],EAX
        MOV dword ptr [ESI + season_lap_profiles_00d51528 + 42],EAX
        MOV EAX,dword ptr [ESP + 0x1c]
        PUSH 0x2
        MOV dword ptr [ESI + season_lap_profiles_00d51528 + 34],EBP
        PUSH offset season_text_00750050
        LEA EBP,[EAX + season_grids_00d47f50]
        PUSH offset season_text_00750074
        PUSH EDI
        PUSH 0x3c
        LEA ECX,[ESI + season_grid_profiles_00d5e848]
        MOV dword ptr [EBP],0x0
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV EAX,dword ptr [EBP]
        MOV dword ptr [ESI + season_grid_profiles_00d5e848 + 34],EBP
        MOV dword ptr [ESI + season_grid_profiles_00d5e848 + 38],EAX
        MOV dword ptr [ESI + season_grid_profiles_00d5e848 + 42],EAX
        MOV ECX,dword ptr [ESP + 0x18]
        PUSH 0x0
        PUSH 0x2
        PUSH offset season_text_00750084
        LEA EBP,[ECX + season_session_counts_00d51428]
        PUSH offset season_text_007500a4
        PUSH EDI
        PUSH 0x3c
        LEA ECX,[ESI + season_session_count_profiles_00d55b48]
        MOV dword ptr [EBP],0x0
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV EAX,dword ptr [EBP]
        MOV EDX,dword ptr [ESP + 0x1c]
        MOV dword ptr [ESI + season_session_count_profiles_00d55b48 + 34],EBP
        MOV EBP,dword ptr [ESP + 0x24]
        MOV dword ptr [ESI + season_session_count_profiles_00d55b48 + 38],EAX
        MOV dword ptr [ESI + season_session_count_profiles_00d55b48 + 42],EAX
        MOV dword ptr [ESP + 0x10],EDX
        MOV dword ptr [ESP + 0x1c],0x0
    season_00581b44:
        MOV ECX,dword ptr [ESP + 0x1c]
        MOV EAX,dword ptr [ESP + 0x10]
        PUSH 0x0
        PUSH 0x2
        LEA EDX,[ECX + season_day_labels_00d68990]
        PUSH offset season_text_007500b0
        LEA EAX,[EAX + season_session_days_00d55328]
        PUSH EDX
        PUSH EDI
        PUSH 0x3c
        LEA ECX,[EBP + season_session_day_profiles_00d4b028]
        MOV dword ptr [EAX],0x0
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV EAX,dword ptr [ESP + 0x10]
        MOV EDX,dword ptr [ESP + 0x1c]
        PUSH 0x0
        PUSH 0x2
        LEA ECX,[EAX + season_session_days_00d55328]
        PUSH offset season_text_007500d4
        MOV dword ptr [EBP + season_session_day_profiles_00d4b028 + 34],ECX
        MOV EAX,dword ptr [ECX]
        MOV ECX,dword ptr [ESP + 0x1c]
        MOV dword ptr [EBP + season_session_day_profiles_00d4b028 + 38],EAX
        MOV dword ptr [EBP + season_session_day_profiles_00d4b028 + 42],EAX
        LEA EAX,[ECX + season_session_hours_00d53a28]
        LEA ECX,[EBP + season_session_hour_profiles_00d566c8]
        MOV dword ptr [EAX],0x0
        LEA EAX,[EDX + season_hour_labels_00d47dc8]
        PUSH EAX
        PUSH EDI
        PUSH 0x3c
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV ECX,dword ptr [ESP + 0x10]
        MOV EDX,dword ptr [ESP + 0x10]
        PUSH 0x0
        PUSH 0x2
        MOV EAX,dword ptr [ECX + season_session_hours_00d53a28]
        LEA ECX,[ECX + season_session_hours_00d53a28]
        MOV dword ptr [EBP + season_session_hour_profiles_00d566c8 + 38],EAX
        MOV dword ptr [EBP + season_session_hour_profiles_00d566c8 + 42],EAX
        LEA EAX,[EDX + season_session_minutes_00d54b28]
        MOV dword ptr [EBP + season_session_hour_profiles_00d566c8 + 34],ECX
        PUSH offset season_text_00750100
        MOV dword ptr [EAX],0x0
        MOV EAX,dword ptr [ESP + 0x28]
        LEA ECX,[EAX + season_minute_labels_00d68a28]
        PUSH ECX
        PUSH EDI
        PUSH 0x3c
        LEA ECX,[EBP + season_session_minute_profiles_00d5f3c8]
        CALL SeriesProfileValue::initialize_005cfcc6
        MOV EDX,dword ptr [ESP + 0x10]
        ADD EBP,0x2e
        MOV EAX,dword ptr [EDX + season_session_minutes_00d54b28]
        LEA ECX,[EDX + season_session_minutes_00d54b28]
        MOV dword ptr [EBP + season_session_minute_profiles_00d5f3c8 - 8],EAX
        MOV dword ptr [EBP + season_session_minute_profiles_00d5f3c8 - 4],EAX
        MOV EAX,dword ptr [ESP + 0x1c]
        MOV dword ptr [EBP + season_session_minute_profiles_00d5f3c8 - 12],ECX
        MOV ECX,EDX
        ADD EAX,0x10
        ADD ECX,0x4
        CMP EAX,0x80
        MOV dword ptr [ESP + 0x10],ECX
        MOV dword ptr [ESP + 0x1c],EAX
        JL season_00581b44
        MOV EAX,dword ptr [ESP + 0x18]
        MOV EDX,dword ptr [ESP + 0x20]
        MOV ECX,dword ptr [ESP + 0x14]
        ADD EAX,0x4
        ADD EBX,0x86
        MOV dword ptr [ESP + 0x18],EAX
        MOV EAX,dword ptr [ESP + 0x10]
        ADD EDX,0x30
        ADD ECX,0x66
        ADD ESI,0x2e
        ADD EDI,0x10
        CMP EBX,0x2180
        MOV dword ptr [ESP + 0x20],EDX
        MOV dword ptr [ESP + 0x14],ECX
        MOV dword ptr [ESP + 0x24],EBP
        MOV dword ptr [ESP + 0x1c],EAX
        JL season_0058187c
        MOV ECX,0x8
        XOR EAX,EAX
        MOV EDI,offset season_reset_values_00d55b28
        rep stosd
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        ADD ESP,0x18
        RET
    }
}

}
