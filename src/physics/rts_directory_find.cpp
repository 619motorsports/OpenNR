#include "rts_directory_find.h"

namespace nr::physics {

// RTS 10025390, 10025394, 10025398, and 100253AC.
const std::uint32_t rts_find_hidden_10025390[] = {FILE_ATTRIBUTE_HIDDEN};
const std::uint32_t rts_find_system_10025394[] = {FILE_ATTRIBUTE_SYSTEM};
const std::uint32_t rts_find_directory_10025398[] = {FILE_ATTRIBUTE_DIRECTORY};
const std::uint32_t rts_find_offline_100253ac[] = {FILE_ATTRIBUTE_OFFLINE};

// rts.dll 10005E30, 20 bytes. Reset the search mode before closing the actual finder.
void __cdecl rts_directory_find_done_10005e30() {
    rts_directory_find_mode_1003bde8 = 0;
    reinterpret_cast<RtsFileFinder*>(rts_directory_finder_1003bd78)->close_1000d0d0();
}

// rts.dll 100056E0, 288 bytes. The initial result overwrites the actual incoming pattern word.
std::uint32_t __cdecl rts_find_directory_entry_100056e0(std::int32_t mode, char* output, const char* pattern) {
    auto* finder = reinterpret_cast<RtsFileFinder*>(rts_directory_finder_1003bd78);
    const auto* initial_pattern = *reinterpret_cast<const char* volatile*>(&pattern);
    const auto started = initial_pattern != nullptr;
    std::uint32_t result = started ? finder->first_1000d0e0(initial_pattern) : finder->next_1000d270();
    *reinterpret_cast<volatile std::uint32_t*>(&pattern) = result;
    if (result == 1) {
        const auto captured_mode = *reinterpret_cast<volatile std::int32_t*>(&mode);
        do {
            const auto attributes = finder->attribute_1000d300();
            const auto offline = *reinterpret_cast<const volatile std::uint32_t*>(rts_find_offline_100253ac);
            const auto system = *reinterpret_cast<const volatile std::uint32_t*>(rts_find_system_10025394);
            const auto hidden = *reinterpret_cast<const volatile std::uint32_t*>(rts_find_hidden_10025390);
            if ((attributes & (offline | system | hidden)) == 0) {
                const auto directory = *reinterpret_cast<const volatile std::uint32_t*>(rts_find_directory_10025398);
                bool accepted;
                if (captured_mode == 1) {
                    accepted = false;
                    if ((attributes & directory) != 0 &&
                        !rts_find_equal_bytes(finder->name_1000d310(), rts_find_dot_1002b278, 2) &&
                        !rts_find_equal_bytes(finder->name_1000d310(), rts_find_parent_1002b27c, 3)) accepted = true;
                } else accepted = (attributes & directory) == 0;
                if (accepted) {
                    const auto* name = finder->name_1000d310();
                    auto* destination = *reinterpret_cast<char* volatile*>(&output);
                    rts_find_copy_text(destination, name);
                    break;
                }
            }
            result = finder->next_1000d270();
        } while (result == 1);
    }
    if (started && *reinterpret_cast<volatile std::uint32_t*>(&pattern) == 1 && result == 0)
        rts_directory_find_done_10005e30();
    return result;
}

// rts.dll 100056B0, 43 bytes.
std::uint32_t __cdecl rts_directory_raw_100056b0(std::uint32_t output, std::uint32_t pattern) {
    if (rts_directory_find_mode_1003bde8 != 0) return 0;
    const auto result = rts_find_directory_entry_100056e0(0, reinterpret_cast<char*>(output), reinterpret_cast<const char*>(pattern));
    if (result == 1) rts_directory_find_mode_1003bde8 = 1;
    return result;
}

// rts.dll 10005800, 48 bytes.
std::uint32_t __cdecl rts_directory_raw_10005800(std::uint32_t output, std::uint32_t pattern) {
    if (rts_directory_find_mode_1003bde8 != 0) return 0;
    const auto result = rts_find_directory_entry_100056e0(1, reinterpret_cast<char*>(output), reinterpret_cast<const char*>(pattern));
    if (result == 1) rts_directory_find_mode_1003bde8 = 2;
    return result;
}

// rts.dll 10005830, 30 bytes.
std::uint32_t __cdecl rts_directory_raw_10005830(std::uint32_t output) {
    if (rts_directory_find_mode_1003bde8 != 1) return 0;
    return rts_find_directory_entry_100056e0(0, reinterpret_cast<char*>(output), nullptr);
}

// rts.dll 10005850, 30 bytes.
std::uint32_t __cdecl rts_directory_raw_10005850(std::uint32_t output) {
    if (rts_directory_find_mode_1003bde8 != 2) return 0;
    return rts_find_directory_entry_100056e0(1, reinterpret_cast<char*>(output), nullptr);
}

}
