#include "core/series_flag.h"
#include "core/command_line.h"
#include "core/series_selection.h"
#include "menus/menu_flag.h"
#include "menus/resource_manager.h"
#include "network/crc32.h"
#include "network/socket_service.h"
#include "physics/mechanical_drag.h"
#include "physics/model_damage_totals.h"
#include "physics/model_initialize.h"
#include "physics/suspension_condition.h"
#include "physics/tire_condition.h"

int main() {
    nr2003::core::check_series_classes();
    nr2003::core::check_command_line();
    nr2003::core::check_category_points();
    nr2003::menus::check_set_byte_00489120();
    nr2003::menus::check_resource_tree();
    nr2003::network::check_crc32();
    nr2003::network::check_network_service_primitives();
    nr::physics::check_mechanical_drag();
    nr::physics::check_suspension_condition();
    nr::physics::check_tire_condition();
    nr::physics::check_model_damage_totals();
    nr::physics::check_model_initialize();
}
