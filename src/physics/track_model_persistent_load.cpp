#include "track_model_resources.h"
#include "runtime/rts.h"

// Main 005D36D0 / Server 005D31E0 open and close the same RTS file handle.
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::uint32_t __cdecl load_track_archive_005d31e0(const char* name, PersistentObject** output) {
    constexpr auto read_archive = read_track_archive_005d3230;
#else
namespace nr::physics {
std::uint32_t __cdecl load_model_persistent_005d36d0(const char* name, PersistentObject* volatile* output) {
    constexpr auto read_archive = read_model_persistent_005d3720;
#endif
    PapyFile* volatile file = reinterpret_cast<PapyFile*>(const_cast<char*>(name));
    const auto opened = ::libfileOpenRead(const_cast<PapyFile**>(&file), name);
    auto* const current_output = *static_cast<decltype(output) const volatile*>(&output);
    if (static_cast<int>(opened) == 0) {
        *current_output = nullptr;
        return 0;
    }
    const auto result = read_archive(file, current_output);
    ::fileClose(file);
    return result;
}
}
