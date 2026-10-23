#include "ogl_basic_adapter.h"
#include "ogl_named_resource_virtuals.h"

namespace nr::graphics {
// rend_ogl.dll 1006577C..10065787, independently installed secondary interface.
void* const ogl_basic_adapter_reference_table_1006577c[3] = {
    reinterpret_cast<void*>(&retain_ogl_named_secondary_100317b0),
    reinterpret_cast<void*>(&release_ogl_named_secondary_10057d00),
    reinterpret_cast<void*>(&delete_ogl_basic_adapter_1000a7e0)
};
// rend_ogl.dll 10065788..10065797; the next table is independently installed.
void* const ogl_basic_adapter_table_10065788[4] = {
    reinterpret_cast<void*>(&retain_ogl_named_resource_10055410),
    reinterpret_cast<void*>(&release_ogl_named_resource_10055420),
    reinterpret_cast<void*>(&has_ogl_basic_adapter_1000a7b0),
    reinterpret_cast<void*>(&get_ogl_basic_adapter_label_1000a7c0)
};
}
