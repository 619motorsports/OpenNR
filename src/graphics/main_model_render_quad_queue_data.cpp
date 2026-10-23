#include "main_model_render_quad_queue.h"

namespace nr2003::network {
// Native stage: count WORD, then64 records of35 bytes. The alignment gap is excluded.
std::uint8_t model_render_quad_stage_00e84ca0[2 + 64 * 35]{};
// Native ring: reset BYTE, three DWORDs, then1024 records of31 bytes. No trailing padding.
std::uint8_t preparation_state_00e85580[13 + 1024 * 31]{};
}
