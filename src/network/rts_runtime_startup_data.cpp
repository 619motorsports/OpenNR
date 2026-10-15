#include "rts_runtime_startup.h"

namespace nr2003::network {

void* volatile rts_runtime_handle_1004ea44{};
volatile std::uint8_t rts_runtime_mmx_1004d294{};
volatile std::uint8_t rts_runtime_sse_1004d295{};
volatile std::uint8_t rts_runtime_sse2_1004ea40{};
char rts_runtime_cwd_fallback_1002bb3c[2] = ".";
char rts_runtime_error_prefix_1002bb40[4] = "-ke";
char rts_runtime_memory_prefix_1002bb44[4] = "-km";
char rts_runtime_profile_prefix_1002bb48[4] = "-kp";
char rts_runtime_default_options_1002bb4c[12] = "OPTIONS.INI";
char rts_runtime_options_message_1002bb58[54] = "\nOverriding default behavior with Options file: '%s'\n";

}
