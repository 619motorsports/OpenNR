#include "../platform/msvc_alias.h"
#include "config_section_data.h"
#include <cstdint>

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(double) == 8 && sizeof(float) == 4), "");

namespace nr2003::menus::config {
// Each section owns one observed scalar, not the gaps between native points.
#pragma section(".rdata$A", read)
__declspec(allocate(".rdata$A")) const volatile double
x_section_camber_limit_0042f390 = 1.047197551195964;

#pragma section(".rdata$B", read)
__declspec(allocate(".rdata$B")) const volatile double
section_height_limit_0042f398 = 20000.0;

#pragma section(".rdata$C", read)
__declspec(allocate(".rdata$C")) const volatile double
section_offset_limit_0042f3a0 = 1000.0;

#pragma section(".rdata$D", read)
__declspec(allocate(".rdata$D")) const volatile double
vertex_copy_upper_0042f828 = 1.0001;

#pragma section(".rdata$E", read)
__declspec(allocate(".rdata$E")) const volatile float
vertex_copy_lower_0042f830 = 0.9999f;

#pragma section(".rdata$F", read)
__declspec(allocate(".rdata$F")) const volatile double
w_section_height_limit_0042f3f0 = 100.0;

#pragma section(".rdata$G", read)
__declspec(allocate(".rdata$G")) extern const volatile double aspect_threshold_0042f2e8 = 1.34;

// Initial selection and display settings from Config 004320F0..00432117.
volatile std::int32_t dialog_result_004320f0 = 3;
volatile std::int32_t board_index_004320f4 = -1;
volatile std::int32_t desktop_depth_004320f8 = -1;
volatile std::int32_t fullscreen_004320fc = 1;
volatile std::int32_t window_width_00432100 = 800;
volatile std::int32_t window_height_00432104 = 600;
volatile std::int32_t window_depth_00432108 = 16;
char profile_file_name_0043210c[] = "app.ini";
const char* volatile profile_name_00432114 = profile_file_name_0043210c;

// The separator reads at 0043213A..00432147 are single native words.
extern const char command_delimiters_00432128[] = " \t\n\r";
extern const char quoted_delimiters_00432130[] = "\n\r\"";
extern const char argument_delimiters_00432134[] = " \t\n\r";
extern const volatile std::uint16_t command_separator_0043213a[] = {'\\'};
extern const char next_argument_delimiters_0043213c[] = " \t\n\r";
extern const volatile std::uint16_t argument_separator_00432142[] = {' '};
extern const volatile std::uint16_t profile_separator_00432144[] = {'\\'};
extern const volatile std::uint16_t launch_separator_00432146[] = {'\\'};
extern const char window_class_00432148[] = "PapyrusConfig";
extern const char window_title_00432158[] = "NASCAR Racing 2003 Season Config";
volatile std::int32_t renderer_state_00432378 = -1;
volatile std::uint8_t renderer_windowed_0043237c = 1;
extern const char help_file_00432380[] = "config.hlp";
extern const char width_delimiters_0043238c[] = "x ";
extern const char height_delimiters_00432390[] = "x ";
extern const char depth_delimiters_00432394[] = "x ";
extern const char renderer_pattern_00432398[] = "*.dll";
extern const char tooltip_class_00432424[] = "tooltips_class32";
volatile std::int32_t viewport_left_0043245c = 65535;

#pragma section(".data$GC", read, write)
__declspec(allocate(".data$GC")) ConfigGeometryCallback volatile
geometry_loaded_callback_00436d08 = nullptr;
} // namespace nr2003::menus::config
