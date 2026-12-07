#include "../platform/ptr32.h"
#include "track_path_startup_state.h"
#include "track_path_geometry.h"
#include "coefficient_loader.h"
#include "track_frame.h"
#include "core/crt_floor.h"
#include "core/crt_startup.h"
#include "core/task_clock_math.h"

namespace nr::physics {
using namespace nr2003::core;
using nr2003::menus::mem_allocate_005cfce4;

#pragma runtime_checks("", off)
// Main 00526B70, 28 bytes. Clear the captured receiver's buffer after release.
void __thiscall TrackPathSpline::release_00526b70() {
    const auto address=nr::platform::ptr_to_u32(this)+0x18u;
    void* const buffer=*reinterpret_cast<void* volatile*>(address);
    if(buffer)memory_free_005cfccc(buffer);
    *reinterpret_cast<volatile std::uint32_t*>(address)=0;
}

#pragma runtime_checks("", restore)

}
