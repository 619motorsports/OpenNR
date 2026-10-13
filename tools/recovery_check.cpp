#include "core/series_flag.h"
#include "menus/menu_flag.h"
#include "network/crc32.h"
#include "physics/mechanical_drag.h"
#include "physics/suspension_condition.h"
#include "physics/tire_condition.h"

int main() {
    nr2003::core::check_series_classes();
    nr2003::menus::check_set_byte_00489120();
    nr2003::network::check_crc32();
    nr::physics::check_mechanical_drag();
    nr::physics::check_suspension_condition();
    nr::physics::check_tire_condition();
}
