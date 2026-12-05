#include "game_background.h"
#include "../graphics/main_model_draw_dependencies.h"
#include "../graphics/main_model_render_selection.h"
#include "../graphics/main_renderer.h"
#include "../graphics/renderer_texture_callers.h"
#include "../menus/audio_backend_two.h"
#include "../menus/audio_device_lifetime.h"
#include "../menus/startup_audio.h"
#include "../menus/view_tables.h"
#include "../network/communication.h"
#include "../network/context_status_ratio.h"
#include "../network/context_transfers.h"
#include "../network/recording_ambient.h"
#include "../network/recording_effect_queue.h"
#include "../network/recording_events.h"
#include "../network/recording_lifecycle.h"
#include "../network/recording_playback_reset.h"
#include "../network/recording_playback_step.h"
#include "../network/session_activation.h"
#include "../network/session_chat.h"
#include "../network/session_contexts.h"
#include "../network/session_queues.h"
#include "../network/session_transition.h"
#include "../network/socket_startup.h"
#include "../physics/pit_lane_query.h"
#include "../physics/track_model_resource_queries.h"
#include "../physics/track_startup.h"
#include "../runtime/rts.h"
#include "background_configuration_file.h"
#include "background_queue_dispatch.h"
#include "background_state_release.h"
#include "background_task_update_detach.h"
#include "crt_formatted_output.h"
#include "crt_locale.h"
#include "embedded_car_interface.h"
#include "game_server_session_transition.h"
#include "game_voice_transport.h"
#include "interface_startup.h"
#include "platform_input.h"
#include "profile_series.h"
#include "series_flag.h"
#include "series_selection.h"
#include "session_model_lifetime.h"
#include "task_scheduler.h"
#include <cfloat>

// === src/core/game_background_signals.cpp ===
namespace nr2003::core {

// NR2003.exe 005F7C80, eleven bytes.
bool __cdecl foreground_running_005f7c80() { return task_signals_007559b8.foreground_begin != 0; }

// NR2003.exe 005F7C20, nineteen bytes; 005F7C40, twelve bytes.
bool __cdecl clock_smash_pending_005f7c20() {
    return task_signal_pending_005f8f5c(&task_signals_007559b8.third_signal) != 0;
}
void __cdecl clear_clock_smash_005f7c40() {
    initialize_task_signal_005f8f30(&task_signals_007559b8.third_signal);
}

// NR2003.exe 005F8F5C, nineteen bytes.
std::int32_t __cdecl task_signal_pending_005f8f5c(volatile LONG* signal) { return *signal != -1 ? 1 : 0; }

// NR2003.exe 005F7FF0, twelve bytes. Preserve the two separate volatile reads.
std::uint64_t __cdecl expected_task_wake_005f7ff0() {
    const auto low = task_scheduler_00f72154.expected_wake_low;
    const auto high = task_scheduler_00f72154.expected_wake_high;
    return (static_cast<std::uint64_t>(high) << 32) | low;
}

}

// === src/core/game_background_control.cpp ===
namespace nr2003::core {

// 005676F0. FSTCW waits for pending x87 exceptions.
std::uint32_t __cdecl game_control_word_005676f0() {
    std::uint16_t control;
    __asm fstcw control
    return control;
}

// 00567704. Clear FP exceptions and update both x87 CW and SSE2 MXCSR so
// UCRT std::rint/std::lrint (which read MXCSR) match the x87 rounding mode.
void __cdecl reset_game_control_word_00567704(std::uint32_t rounding, std::uint32_t precision) {
    unsigned int rc = _RC_NEAR;
    switch (rounding & 3u) {
        case 0u: rc = _RC_NEAR; break;
        case 1u: rc = _RC_DOWN; break;
        case 2u: rc = _RC_UP;   break;
        case 3u: rc = _RC_CHOP; break;
    }
    unsigned int pc = _PC_64;
    switch (precision & 3u) {
        case 0u: pc = _PC_24; break;
        case 2u: pc = _PC_53; break;
        case 3u: pc = _PC_64; break;
        default: pc = _PC_64; break;
    }
    (void)_clearfp();
    (void)_control87(rc | pc | _MCW_EM, _MCW_RC | _MCW_PC | _MCW_EM);
}

}
