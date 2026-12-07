#include "../platform/msvc_alias.h"
#include "diagnostic_file_cleanup.h"
#include "core/crt_stream_state.h"

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::menus {
// NR2003.exe 006577E0..00657801. Capture the stream before address publication.
std::uint32_t __thiscall DiagnosticFileCleanupOpaque::cleanup_006577e0() {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(this);
    const auto stream = words[1];
    words[0] = reinterpret_cast<std::uintptr_t>(diagnostic_file_cleanup_table_006fcbc4);
    std::uint32_t result = stream;
    if (stream != 0) {
        result = static_cast<std::uint32_t>(nr2003::core::crt_close_stream_006c8c99(
            reinterpret_cast<nr2003::core::CrtStream*>(stream)));
    }
    words[1] = 0;
    return result;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

