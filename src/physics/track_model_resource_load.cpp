#include "track_model_resources.h"
#include "runtime/rts.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// Server 005D39C0.
std::uint32_t __cdecl load_track_model_resource_005d39c0(const char* name, void* volatile* output,
                                                       std::uint32_t first, std::uint32_t second) {
    constexpr auto load = [](const char* path, PersistentObject* volatile* slot) {
        return load_track_archive_005d31e0(path, const_cast<PersistentObject**>(slot));
    };
    constexpr auto create = create_model_resource_005d33d0;
#else
namespace nr::physics {

// NR2003.exe 005D3EB0..005D3F06. Release the current persistent object after conversion.
std::uint32_t __cdecl load_track_model_resource_005d3eb0(const char* name, void* volatile* output,
                                                      std::uint32_t first, std::uint32_t second) {
    constexpr auto load = load_model_persistent_005d36d0;
    constexpr auto create = create_model_resource_005d38c0;
#endif
    PersistentObject* volatile persistent = nullptr;
    const auto loaded = load(name, &persistent);
    auto* const destination = *static_cast<decltype(output) const volatile*>(&output);
    if (loaded == 0) {
        *destination = nullptr;
        return 0;
    }
    const auto result = create(persistent, destination, first, second);
    PersistentObject::release(persistent);
    return result;
}

}
