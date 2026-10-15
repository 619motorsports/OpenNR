#include "view_registry_update.h"
#include "network/socket_startup.h"

namespace nr2003::menus {

std::uint8_t __fastcall update_registry_clock_00611090(ViewRegistry* registry) {
    auto* fields = static_cast<volatile ViewRegistry*>(registry);
    if (!fields->flag_241f) {
        fields->flag_241f = 1;
        fields->value_2420 = nr2003::network::interrupt_count_005f7cd0();
        fields->value_2424 = 0;
        return 1;
    }
    auto now = static_cast<std::uint32_t>(nr2003::network::interrupt_count_005f7cd0());
    auto previous = fields->value_2420;
    fields->value_2420 = now;
    fields->value_2424 = now - previous;
    return 0;
}

}
