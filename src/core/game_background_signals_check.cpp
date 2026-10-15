#include "game_background.h"
#include <cstdio>
#include <climits>
#include <initializer_list>

namespace nr2003::core {

bool check_game_background_signals() {
    const auto saved_foreground = task_signals_007559b8.foreground_begin;
    const auto saved_signal = task_signals_007559b8.third_signal;
    const auto saved_low = task_scheduler_00f72154.expected_wake_low;
    const auto saved_high = task_scheduler_00f72154.expected_wake_high;
    alignas(16) std::uint8_t saved_fpu[108];
    __asm { fnsave saved_fpu }
    bool good = true;
    for (const LONG value : {-1L, 0L, 1L, LONG_MIN, LONG_MAX}) {
        task_signals_007559b8.foreground_begin = value;
        task_signals_007559b8.third_signal = value;
        good &= foreground_running_005f7c80() == (value != 0);
        good &= task_signal_pending_005f8f5c(&task_signals_007559b8.third_signal) == (value != -1);
        good &= clock_smash_pending_005f7c20() == (value != -1);
        clear_clock_smash_005f7c40();
        good &= task_signals_007559b8.third_signal == -1;
    }
    task_scheduler_00f72154.expected_wake_low = 0x89ABCDEF;
    task_scheduler_00f72154.expected_wake_high = 0xFEDCBA98;
    good &= expected_task_wake_005f7ff0() == 0xFEDCBA9889ABCDEFull;
    for (std::uint32_t rounding = 0; rounding != 8; ++rounding) {
        for (std::uint32_t precision = 0; precision != 8; ++precision) {
            reset_game_control_word_00567704(rounding, precision);
            const auto actual = game_control_word_005676f0();
            // The x87 reports reserved control bit 6 as one after FLDCW.
            const auto expected = 0x7F | ((rounding & 3) << 10) | ((precision & 3) << 8);
            if (actual != expected) {
                std::fprintf(stderr, "Control word %u/%u: %04x != %04x\n", rounding, precision, actual, expected);
                good = false;
            }
        }
    }
    __asm { frstor saved_fpu }
    task_signals_007559b8.foreground_begin = saved_foreground;
    task_signals_007559b8.third_signal = saved_signal;
    task_scheduler_00f72154.expected_wake_low = saved_low;
    task_scheduler_00f72154.expected_wake_high = saved_high;
    if (!good) std::fputs("Background signal/control check failed\n", stderr);
    return good;
}

}
