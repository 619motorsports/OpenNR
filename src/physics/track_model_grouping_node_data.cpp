#include "track_model_grouping_node.h"
#include "track_model_pointer_archive.h"
#include "graphics/renderer_clone_methods.h"

namespace nr::physics {
char grouping_node_name_00754ed8[23] = "GroupingNodeDescriptor";
void* const grouping_node_table_006f8624[6] = {
    reinterpret_cast<void*>(archive_model_transform_005e03c0),
    reinterpret_cast<void*>(grouping_node_class_005e3b70),
    reinterpret_cast<void*>(delete_grouping_node_005e3b80),
    reinterpret_cast<void*>(nr2003::menus::describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(nr2003::menus::query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(nr2003::menus::pure_call_006c4ac0)
};
static_assert(sizeof(grouping_node_table_006f8624) == 24);
}
