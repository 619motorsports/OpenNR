#include "rts_persistent_archive_lifecycle.h"
#include "rts_persistent_fields.h"
#include "rts_startup_providers.h"
#include "rts_archive_file.h"

namespace nr::physics {
std::uint32_t __thiscall RtsArchiveLifecycle::open_name_10001b60(const char* name, std::uint32_t volatile mode) {
    const auto direction = mode;
    const auto opened = direction == 0
        ? rts_profile_open_read_10008340(reinterpret_cast<void**>(this), name)
        : rts_archive_create_report_10005c60(reinterpret_cast<void**>(this), name);
    if (opened != 1) return 0;
    auto* file = persistent_detail::pointer(persistent_detail::word(this));
    *reinterpret_cast<volatile std::uint8_t*>(persistent_detail::add(this, 4)) = 1;
    return open_file_10001bc0(file, direction);
}
}
