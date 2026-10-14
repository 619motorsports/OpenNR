#include "ogl_text_wrappers.h"

namespace nr::graphics {

// Four original DWORD fields in the renderer PE's virtual zero-fill tail.
std::uint32_t ogl_classify_mode_1017ab60 = 0;
std::uint32_t ogl_mapping_mode_1017abb4 = 0;
std::uint32_t ogl_locale_lcid_1017ab9c = 0;
std::uint32_t ogl_locale_codepage_1017abac = 0;

static_assert(sizeof(ogl_classify_mode_1017ab60) == 4);
static_assert(sizeof(ogl_mapping_mode_1017abb4) == 4);
static_assert(sizeof(ogl_locale_lcid_1017ab9c) == 4);
static_assert(sizeof(ogl_locale_codepage_1017abac) == 4);

}
