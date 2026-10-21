#include "track_model_resources.h"
#include "runtime/rts.h"

namespace nr::physics {
std::uint32_t __cdecl load_model_persistent_005d36d0(
    const char* name, PersistentObject* volatile* output) {
    PapyFile* volatile file = reinterpret_cast<PapyFile*>(const_cast<char*>(name));
    const auto opened = ::libfileOpenRead(const_cast<PapyFile**>(&file), name);
    auto* current_output = *static_cast<PersistentObject* volatile* const volatile*>(&output);
    if (static_cast<int>(opened) == 0) {
        *current_output = nullptr;
        return 0;
    }
    const auto result = read_model_persistent_005d3720(file, current_output);
    ::fileClose(file);
    return result;
}
}
