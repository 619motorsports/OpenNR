#include "session_topics.h"
#include "core/series_profiles.h"
#include "core/profile_series.h"
#include "network/tapi_static_startup.h"

namespace nr2003::core {
// Main 004514D0..00451534. Load results do not suppress profile destruction.
void __cdecl prepare_session_topics_004514d0() {
    SeriesIntegerProfile profile;
    construct_profile_005cfd02(&profile.value, nullptr, 0,
        session_topic_section_00732968, session_topic_key_0073295c,
        session_topic_description_0089e3fa, 2, 2);
    const auto mask = session_topic_mask_00898914;
    static_cast<volatile decltype(profile.destination)&>(profile.destination) =
        const_cast<std::uint32_t*>(&session_topic_mask_00898914);
    static_cast<volatile std::uint32_t&>(profile.default_value) = mask;
    static_cast<volatile std::uint32_t&>(profile.current_value) = mask;
    static_cast<volatile decltype(profile.value.table)&>(profile.value.table) = integer_profile_table_006ec710;
    file_change_directory_005cfd14(file_home_directory_005cfd1a());
    load_profile_005cfd26(0, session_topic_filename_00732970);
    profile.value.destroy_005cfcd2();
}
}
