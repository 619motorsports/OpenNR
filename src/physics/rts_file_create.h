#pragma once

#include "rts_concrete_file.h"
#include "rts_directory_operation.h"

namespace nr::physics {

extern char rts_file_close_log_1002b2cc[6];
extern char rts_file_create_log_1002b2d4[7];
extern char rts_file_pool_unknown_error_1002b338[70];
extern char rts_file_pool_named_error_1002b380[65];
std::uint32_t __cdecl rts_file_create_10006df0(void**, const char*);

}
