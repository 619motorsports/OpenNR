#include "rts_directory_find.h"

namespace nr::physics {

// rts.dll 100058C0, 375 bytes. Restore the saved directory on the native failure paths.
std::uint32_t __cdecl rts_directory_raw_100058c0(std::uint32_t path) {
    char entry[1032];
    char directory[1032];
    if (rts_file_get_directory_direct_10005880(directory) == 0) return 0;
    const auto captured = *reinterpret_cast<volatile std::uint32_t*>(&path);
    const auto* input = reinterpret_cast<const char*>(captured);
    if (rts_change_directory_direct_10007bb0(input) == 0) return 0;
    auto result = rts_directory_raw_100056b0(reinterpret_cast<std::uint32_t>(entry), reinterpret_cast<std::uint32_t>(rts_remove_files_1002b280));
    while (result == 1) {
        rts_directory_find_done_10005e30();
        if (rts_directory_raw_10005690(reinterpret_cast<std::uint32_t>(entry)) == 0) {
            rts_change_directory_direct_10007bb0(directory);
            return 0;
        }
        result = rts_directory_raw_100056b0(reinterpret_cast<std::uint32_t>(entry), reinterpret_cast<std::uint32_t>(rts_remove_files_1002b280));
    }
    for (;;) {
        if (rts_directory_raw_10005800(reinterpret_cast<std::uint32_t>(entry), reinterpret_cast<std::uint32_t>(rts_remove_directories_1002b284)) != 1) break;
        bool found = false;
        do {
            if (!rts_find_equal_bytes(entry, rts_remove_dot_1002b286, 2) &&
                !rts_find_equal_bytes(entry, rts_remove_parent_1002b288, 3)) {
                found = true;
                break;
            }
        } while (rts_directory_raw_10005850(reinterpret_cast<std::uint32_t>(entry)) == 1);
        rts_directory_find_done_10005e30();
        if (!found) break;
        if (rts_directory_raw_100058c0(reinterpret_cast<std::uint32_t>(entry)) == 0) {
            rts_change_directory_direct_10007bb0(directory);
            return 0;
        }
    }
    if (rts_change_directory_direct_10007bb0(directory) == 0) return 0;
    return rts_remove_directory_crt_100170fe(input) == 0;
}

// rts.dll 100170FE, 42 bytes. Preserve the native zero-last-error success path.
std::int32_t __cdecl rts_remove_directory_crt_100170fe(const char* path) {
    const auto error = RemoveDirectoryA(path) != 0 ? 0u : GetLastError();
    if (error != 0) {
        rts_dosmaperr(error);
        return -1;
    }
    return 0;
}

}
