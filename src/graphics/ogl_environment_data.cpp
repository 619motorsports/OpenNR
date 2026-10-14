#include "ogl_environment.h"

namespace nr::graphics {
volatile std::uint32_t ogl_environment_api_1017ab4c = 0;
char* volatile ogl_environment_block_1017a9cc = nullptr;
char** volatile ogl_environment_vector_1017a9a0 = nullptr;
volatile std::uint32_t ogl_environment_initialized_10195524 = 0;
volatile std::uint32_t ogl_multibyte_initialized_10195528 = 0;
static_assert(sizeof(char*) == 4);
}
