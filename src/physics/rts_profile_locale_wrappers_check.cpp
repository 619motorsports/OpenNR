#include "rts_profile_locale_wrappers.h"
#include <cassert>

namespace nr::physics {

void check_rts_locale_strncnt() {
    const char text[] = "abc\0xyz";
    assert(rts_strncnt(text, 0) == 0);
    assert(rts_strncnt(text, 1) == 1);
    assert(rts_strncnt(text, 2) == 2);
    assert(rts_strncnt(text, 3) == 3);
    assert(rts_strncnt(text, 4) == 3);
    assert(rts_strncnt(text, 7) == 3);
    const char empty[] = "";
    assert(rts_strncnt(empty, 0) == 0);
    assert(rts_strncnt(empty, 1) == 0);
    const char bounded[] = {'a', 'b', 'c', 'd'};
    assert(rts_strncnt(bounded, 3) == 3);
    const char boundaryNull[] = {'a', 'b', 'c', '\0'};
    assert(rts_strncnt(boundaryNull, 3) == 3);
}

}
