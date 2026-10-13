#include "renderer_appearance.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_renderer_appearance_name() {
    assert(std::strcmp(appearance_name_005e43a0(nullptr), "AppearanceDescriptor") == 0);
}

}
