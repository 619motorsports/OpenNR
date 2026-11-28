#include "renderer_texture_cache_startup.h"
#include "core/crt_startup.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());

// Server 005E8BD0. CRT slot 3466.
void __cdecl cpp_initializer_005e8bd0() {
    initialize_texture_cache_005e8be0();
    register_texture_cache_cleanup_005e8c10();
}

// Server 005E8C10.
void __cdecl register_texture_cache_cleanup_005e8c10() {
    register_exit_006c4a50(dispose_texture_cache_005e8c20);
}
}
#else
namespace nr2003::menus {
// Main 005E90C0. CRT slot 3466.
void __cdecl start_texture_cache_005e90c0() {
    initialize_texture_cache_005e90d0();
    register_texture_cache_cleanup_005e9100();
}

// Main 005E9100.
void __cdecl register_texture_cache_cleanup_005e9100() {
    nr2003::core::register_exit_006c4f40(dispose_texture_cache_005e9110);
}
}
#endif

