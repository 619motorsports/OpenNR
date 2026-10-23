#pragma once
#include "rts_runtime_startup.h"
#include "../graphics/rts_program_profile_native.h"

namespace nr::physics {
void __cdecl rts_initializer_1000d800();
}
namespace nr2003::network {
void __cdecl rts_construct_program_profile_1000d810();
void __cdecl rts_register_program_profile_exit_1000d820();
void __cdecl rts_destroy_program_profile_global_1000d830();
}
