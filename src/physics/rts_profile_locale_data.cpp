#include "rts_profile_locale.h"

namespace nr::physics {

std::uint32_t rts_profile_locale_ids_10058c1c[6]{};
std::int32_t rts_profile_locale_writers_10059250{};
std::int32_t rts_profile_locale_readers_10059254{};
CRITICAL_SECTION rts_profile_static_lock_10058ba8{};
CRITICAL_SECTION rts_profile_static_lock_10058bc0{};
CRITICAL_SECTION rts_profile_static_lock_10058bd8{};
CRITICAL_SECTION rts_profile_static_lock_10058bf0{};
CRITICAL_SECTION* rts_profile_lock_table_1002cae0[48] = {
    nullptr, &rts_profile_static_lock_10058ba8, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr,
    nullptr, &rts_profile_static_lock_10058bd8, nullptr, nullptr,
    nullptr, &rts_profile_static_lock_10058bf0, nullptr, nullptr,
    nullptr, &rts_profile_static_lock_10058bc0
};

static_assert(sizeof(CRITICAL_SECTION) == 24, "Original native lock span");
static_assert(sizeof(rts_profile_lock_table_1002cae0) == 192, "Original native lock table span");

}
