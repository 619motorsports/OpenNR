#include "../platform/msvc_alias.h"
#include "model_wear.h"
#include "core/game_server.h"

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::physics {

// NR2003.exe 00544BF0..00544BF5 returns the existing session address.
void* __cdecl race_configuration_00544bf0() {
    return nr2003::core::game_server_session_00bebd38;
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
