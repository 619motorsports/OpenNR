#include "filter_startup.h"
#include <intrin.h>

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 00469890..0046998D, 254 bytes. Both original homes are backend output cells.
__declspec(noinline) std::int32_t __cdecl load_filter_00469890(void**, const char*) {
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word output = homes[0];
    if (output == 0) return 0;
    const Word path = homes[1];
    if (path == 0) return 0;
    const auto home = file_home_directory_005cfd1a();
    if (file_change_directory_005cfd14(home) == 0 || file_change_directory_005cfd14(filter_text_00735894) == 0) {
        *reinterpret_cast<volatile Word*>(output) = 0;
        return 0;
    }
    if (file_open_read_005cfd0e(reinterpret_cast<PapyFile**>(const_cast<Word*>(homes)), reinterpret_cast<const char*>(path)) == 0) {
        *reinterpret_cast<volatile Word*>(output) = 0;
        return 0;
    }
    const Word size = file_size_005cfe22(reinterpret_cast<PapyFile*>(homes[0]));
    if (static_cast<std::int32_t>(size) > 0) {
        const auto status = mem_allocate_005cfce4(reinterpret_cast<void**>(const_cast<Word*>(homes + 1)), size);
        const Word cell = homes[1];
        const Word buffer = (0u - static_cast<Word>(status != 0)) & cell;
        *reinterpret_cast<volatile Word*>(output) = buffer;
        if (buffer != 0) {
            if (file_read_exact_005cfdb6(reinterpret_cast<PapyFile*>(homes[0]), reinterpret_cast<void*>(buffer), size) == 1) {
                const Word count = *reinterpret_cast<const volatile Word*>(buffer + 4u);
                for (Word index = 8; static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count); ++index) {
                    auto* byte = reinterpret_cast<volatile std::uint8_t*>(buffer + index);
                    const auto value = *byte;
                    *byte = value ^ 0xBAu;
                }
                fix_filter_pointers_004e34f0(reinterpret_cast<void*>(buffer), reinterpret_cast<void*>(buffer + count));
                file_close_005cfd08(reinterpret_cast<PapyFile*>(homes[0]));
                return 1;
            }
            memory_free_005cfccc(reinterpret_cast<void*>(buffer));
        }
    }
    file_close_005cfd08(reinterpret_cast<PapyFile*>(homes[0]));
    *reinterpret_cast<volatile Word*>(output) = 0;
    return 0;
}
#pragma optimize("", on)

}
