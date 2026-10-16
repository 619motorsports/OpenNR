#include "rts_file_create.h"
#include "../network/rts_runtime_file_lifecycle.h"
#include "../network/rts_message_format.h"

namespace nr::physics {
char rts_file_pool_unknown_error_1002b338[70] = "FileRegistry::AddFileEntry(): Unable to add unknown file to registry.";
char rts_file_pool_named_error_1002b380[65] = "FileRegistry::AddFileEntry(): Unable to add file %s to registry.";
}

namespace nr2003::network {

// rts.dll 10007940, 133 bytes. The native pool has twenty packed five-byte slots.
std::uint32_t RtsOpenFilePool::add_10007940(void*, const char*) {
    auto* slot = reinterpret_cast<volatile std::uint8_t*>(this);
    for (std::uint32_t index = 0; index != 20; ++index, slot += 5) {
        if (slot[4] == 0) {
            void* file;
            __asm {
                mov eax, dword ptr [ebp + 8]
                mov file, eax
            }
            slot[4] = 1;
            *reinterpret_cast<void* volatile*>(slot) = file;
            return 1;
        }
    }
    const char* name;
    __asm {
        mov eax, dword ptr [ebp + 12]
        mov name, eax
    }
    char buffer[512];
    if (name == nullptr) rts_format_buffer_100166e0(buffer, nr::physics::rts_file_pool_unknown_error_1002b338);
    else rts_format_buffer_100166e0(buffer, nr::physics::rts_file_pool_named_error_1002b380, name);
    return 0;
}

// rts.dll 100079D0, 38 bytes. Remove every matching slot with an exact active BYTE of one.
void RtsOpenFilePool::remove_100079d0(void* file) {
    auto* target = *reinterpret_cast<void* volatile*>(&file);
    auto* slot = reinterpret_cast<volatile std::uint8_t*>(this);
    for (std::uint32_t index = 0; index != 20; ++index, slot += 5) {
        if (slot[4] == 1 && *reinterpret_cast<void* volatile*>(slot) == target) {
            slot[4] = 0;
            *reinterpret_cast<void* volatile*>(slot) = nullptr;
        }
    }
}

}
