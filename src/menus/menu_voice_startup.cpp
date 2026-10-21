#include "menu_voice_lifecycle.h"
#include "../core/crt_startup.h"

namespace nr2003::menus {
// Main 004F05C0: the native exit callback is a single RET.
void __cdecl finalize_menu_voice_pool_004f05c0() {}
std::int32_t __cdecl register_menu_voice_pool_exit_004f05b0() {
    return core::register_exit_006c4f40(finalize_menu_voice_pool_004f05c0);
}
std::int32_t __cdecl start_menu_voice_pool_004f0550() {
    initialize_menu_voice_pool_004f0560();
    return register_menu_voice_pool_exit_004f05b0();
}
void __cdecl publish_menu_voice_pool_004f05d0() {
    network::publish_session_reference_pool_004f05e0();
}
}
