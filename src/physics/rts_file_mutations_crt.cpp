#include "rts_file_mutations.h"

namespace nr::physics {

// rts.dll 1001706F, 46 bytes. A zero last-error value retains the native success path.
std::int32_t __cdecl rts_rename_crt_1001706f(const char* source, const char* destination) {
    const auto error = MoveFileA(source, destination) != 0 ? 0u : GetLastError();
    if (error != 0) {
        rts_dosmaperr(error);
        return -1;
    }
    return 0;
}

// rts.dll 1001709D, 42 bytes.
std::int32_t __cdecl rts_delete_crt_1001709d(const char* path) {
    const auto error = DeleteFileA(path) != 0 ? 0u : GetLastError();
    if (error != 0) {
        rts_dosmaperr(error);
        return -1;
    }
    return 0;
}

// rts.dll 100170D2, 44 bytes.
std::int32_t __cdecl rts_create_directory_crt_100170d2(const char* path) {
    const auto error = CreateDirectoryA(path, nullptr) != 0 ? 0u : GetLastError();
    if (error != 0) {
        rts_dosmaperr(error);
        return -1;
    }
    return 0;
}

}
