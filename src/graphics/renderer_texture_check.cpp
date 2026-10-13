#include "renderer_texture_descriptor.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_renderer_texture_descriptor_name() {
    assert(std::strcmp(texture_descriptor_name_005e4360(nullptr), "TextureDescriptor") == 0);
}

}
