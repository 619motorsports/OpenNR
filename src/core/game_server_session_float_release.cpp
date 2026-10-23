#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_shutdown.h"
#include "protected_integer_lifecycle_internal.h"

namespace nr2003::core {
using namespace integer_lifecycle_detail;

// Main 0054F880, 717 bytes. Each returned cell can change the next receiver field.
void __fastcall destroy_session_float_record_0054f880(void* object) {
    auto* pool=&network::protected_pool_00f6eafc;
    auto count=word<std::int32_t>(pool,4);
    auto* cell=reinterpret_cast<U*>(word<U>(object,8));
    free_cell(pool,cell,0x600,count);
    count=word<std::int32_t>(pool,4);
    cell=reinterpret_cast<U*>(word<U>(object));
    free_cell(pool,cell,0x600,count);
    count=word<std::int32_t>(pool,4);
    cell=reinterpret_cast<U*>(word<U>(object,4));
    free_cell(pool,cell,0x600,count);
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0xc);
}

}
