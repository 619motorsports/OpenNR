#include "track_startup.h"
#include "core/profile_series.h"

namespace nr::physics {
extern char track_directory_0074f4ec[];
}

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::physics {

// NR2003.exe 00572760..0057279C. Each failure leaves the current directory as it is.
std::uint32_t __cdecl change_track_directory_00572760(const char* track) {
    using namespace nr2003::core;
    if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) == 0) return 0;
    if (file_change_directory_005cfd14(track_directory_0074f4ec) == 0) return 0;
    if (file_change_directory_005cfd14(track) == 0) return 0;
    return 1;
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
