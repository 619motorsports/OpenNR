#include "season_lifetime.h"

namespace nr2003::core {

// NR2003.exe 00582020.
SeasonEventNameProfile* __fastcall season_delete_00582020(SeasonEventNameProfile* profile, void*, std::uint8_t flags) {
    profile->value.destroy_005cfcd2();
    if ((flags & 1) && profile)
        memory_free_005cfccc(profile);
    return profile;
}

}
