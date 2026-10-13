#pragma once

#include "surface_conversion.h"
#include "runtime/rts.h"

namespace nr::graphics {

std::int32_t read_surface(PixelSurface** output, PapyFile* file);
std::int32_t skip_surface(PapyFile* file);
std::int32_t __stdcall skip_surface_stream(PapyFile* file);

}
