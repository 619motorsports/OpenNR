#include "rts_file_pool_startup.h"
#include "rts_runtime_file_lifecycle.h"
#include "../physics/rts_profile.h"

#pragma runtime_checks("", off)
namespace nr2003::network {
// RTS 10007920..1000792B returns the captured receiver after clearing its slots.
__declspec(noinline) void* __fastcall rts_file_pool_construct_10007920(void* object) {
    reinterpret_cast<RtsOpenFilePool*>(object)->clear_10007a00();
    return object;
}
// RTS 10007930 is the complete empty destructor.
__declspec(noinline) void __fastcall rts_file_pool_destroy_10007930(void*) {}

// RTS 10005260..10005269 uses the existing canonical pool owner.
__declspec(noinline) void* __cdecl rts_construct_file_pool_10005260() {
    return rts_file_pool_construct_10007920(rts_file_pool_1003bd80);
}
// RTS 10005270..1000527B retains the actual exit-registration provider.
__declspec(noinline) std::int32_t __cdecl rts_register_file_pool_exit_10005270() {
    return nr::physics::rts_register_exit_100167b9(&rts_destroy_file_pool_10005280);
}
// RTS 10005280..10005289 uses the same canonical owner during destruction.
__declspec(noinline) void __cdecl rts_destroy_file_pool_10005280() {
    rts_file_pool_destroy_10007930(rts_file_pool_1003bd80);
}
}
namespace nr::physics {
// RTS 10005250..10005259 preserves constructor-before-registration order.
__declspec(noinline) void __cdecl rts_initializer_10005250() {
    nr2003::network::rts_construct_file_pool_10005260();
    nr2003::network::rts_register_file_pool_exit_10005270();
}
}
#pragma runtime_checks("", restore)
