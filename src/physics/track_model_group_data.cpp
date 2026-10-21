#include "track_model_group.h"
#include "track_model_pointer_archive.h"

namespace nr::physics {
char group_descriptor_name_00754ef0[16] = "GroupDescriptor";
void* const group_descriptor_table_006f863c[6] = {
    reinterpret_cast<void*>(archive_model_children_005e0430),
    reinterpret_cast<void*>(model_group_class_005e3bb0),
    reinterpret_cast<void*>(delete_model_group_005e3bc0),
    reinterpret_cast<void*>(describe_model_group_005d8f00),
    reinterpret_cast<void*>(query_model_group_005d8f40),
    reinterpret_cast<void*>(clone_model_group_005d8f80)
};
static_assert(sizeof(group_descriptor_table_006f863c) == 24);
}
