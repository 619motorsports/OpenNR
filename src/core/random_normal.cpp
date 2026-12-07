#include "../platform/msvc_alias.h"
#include "random.h"
#include "random_sampling.h"

namespace nr2003::core {

// NR2003.exe 005F56E0. The named legacy body returns extended data in ST(0).
long double __cdecl sample_main_normal(std::uint32_t)
    NR_MSVC_ALIAS("?random_normal_005f56e0@core@nr2003@@YAXI@Z");

long double __cdecl sample_main_normal(std::uint32_t index) {
    return random_sampling::normal(random_seeds_00f6eae4, index);
}

}
