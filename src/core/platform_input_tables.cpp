#include "platform_input.h"

namespace nr2003::core {

void* const input_context_table_006f85c8[1] = {
    reinterpret_cast<void*>(delete_input_context_005d3140)
};
void* const input_device_table_006f85cc[1] = {
    reinterpret_cast<void*>(delete_input_device_005d3120)
};
static_assert(sizeof(input_context_table_006f85c8) == 4);
static_assert(sizeof(input_device_table_006f85cc) == 4);

}
