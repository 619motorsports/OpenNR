#include "track_model_resources.h"
#include "runtime/rts.h"

namespace nr::physics {

// NR2003.exe 005D3EB0..005D3F06. Release the current persistent object after conversion.
std::uint32_t __cdecl load_track_model_resource_005d3eb0(const char* name, void* volatile* output,
                                                      std::uint32_t first, std::uint32_t second) {
    PersistentObject* volatile persistent = nullptr;
    if (load_model_persistent_005d36d0(name, &persistent) == 0) {
        *output = nullptr;
        return 0;
    }
    const auto result = create_model_resource_005d38c0(persistent, output, first, second);
    PersistentObject::release(persistent);
    return result;
}

}
