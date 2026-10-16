#include "rts_file_mutations.h"
#include "rts_directory_operation.h"

namespace nr::physics {

// rts.dll 10005670, 24 bytes. Retain the complete DWORD success result.
std::uint32_t __cdecl rts_directory_raw_10005670(std::uint32_t source, std::uint32_t destination) {
    return rts_rename_crt_1001706f(reinterpret_cast<const char*>(source), reinterpret_cast<const char*>(destination)) == 0;
}

// rts.dll 10005690, 19 bytes.
std::uint32_t __cdecl rts_directory_raw_10005690(std::uint32_t path) {
    return rts_delete_crt_1001709d(reinterpret_cast<const char*>(path)) == 0;
}

// rts.dll 100058A0, 19 bytes.
std::uint32_t __cdecl rts_directory_raw_100058a0(std::uint32_t path) {
    return rts_create_directory_crt_100170d2(reinterpret_cast<const char*>(path)) == 0;
}

}
