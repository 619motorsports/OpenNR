#include "track_model_state_switch.h"

namespace nr::physics {
void* const state_switch_table_006f866c[6] = {
    reinterpret_cast<void*>(archive_model_state_switch_005e0640),
    reinterpret_cast<void*>(model_state_switch_class_005e3c30),
    reinterpret_cast<void*>(delete_model_state_switch_005e3c40),
    reinterpret_cast<void*>(describe_model_state_switch_005d94f0),
    reinterpret_cast<void*>(query_model_state_switch_005d9530),
    reinterpret_cast<void*>(clone_model_state_switch_005d9570),
};
char state_switch_class_name_00754f14[22] = "StateSwitchDescriptor";
char state_switch_registry_name_007546ac[22] = "StateSwitchDescriptor";
char state_switch_weather_00754e7c[8] = "weather";
char state_switch_weekend_00754e84[8] = "weekend";
char state_switch_day_night_00754e8c[10] = "day_night";
ModelDescriptorRegistration state_switch_registration_00f6e338 = {};
}
