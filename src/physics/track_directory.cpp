#include "track_startup.h"
#include "runtime/rts_startup.h"

namespace {
// A failed change leaves the last directory reached in place.
std::uint32_t change_track_directory(const char* tracks, const char* track) {
    return static_cast<int>(::fileChDir(::fileGetHomeDir())) != 0 &&
        static_cast<int>(::fileChDir(tracks)) != 0 &&
        static_cast<int>(::fileChDir(track)) != 0;
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
char track_directory_0074e554[7] = "tracks";

// Server 00572270 uses its own directory name.
std::uint32_t __cdecl change_track_directory_00572270(const char* track) {
    return change_track_directory(track_directory_0074e554, track);
}
}
#else
namespace nr::physics {
extern char track_directory_0074f4ec[];

// Main 00572760 uses the same RTS calls.
std::uint32_t __cdecl change_track_directory_00572760(const char* track) {
    return change_track_directory(track_directory_0074f4ec, track);
}

}
#endif
