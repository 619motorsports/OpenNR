#include "resource_objects.h"

namespace nr2003 {
namespace menus {

void* base_resource_table_006f8da4[3] = {
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(destroy_base_005fab50)
};

void* bitmap_resource_table_006faa70[3] = {
    reinterpret_cast<void*>(valid_bitmap_0061b7f0),
    reinterpret_cast<void*>(read_bitmap_0061b6b0),
    reinterpret_cast<void*>(destroy_bitmap_0061b800)
};

void* bff_resource_table_006f8d98[3] = {
    reinterpret_cast<void*>(valid_bff_005fab10),
    reinterpret_cast<void*>(read_bff_005f9fa0),
    reinterpret_cast<void*>(destroy_bff_005fab20)
};

void* wave_resource_table_006fa01c[3] = {
    reinterpret_cast<void*>(valid_wave_00612c60),
    reinterpret_cast<void*>(read_wave_00619c90),
    reinterpret_cast<void*>(destroy_wave_00612c70)
};

}
}
