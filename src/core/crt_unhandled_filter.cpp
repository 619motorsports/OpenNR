#include "crt_c_initializers.h"
#include "crt_error.h"
#include "../network/crt_thread.h"

namespace nr2003::core {

extern "C" __declspec(noreturn) void __cdecl crt_abort_006d7724();

// NR2003.exe 0x006D38BC: MSVC CRT terminate() handler with nested SEH guard.
void __cdecl crt_cpp_unhandled_006d38bc() {
  using TerminateHandler = void(__cdecl *)();
  __try {
    auto *const thread_data =
        reinterpret_cast<std::uint8_t *>(get_thread_data_006cfaf9());
    if (*reinterpret_cast<TerminateHandler *>(thread_data + 0x60) != nullptr) {
      __try {
        auto *const current_data =
            reinterpret_cast<std::uint8_t *>(get_thread_data_006cfaf9());
        (*reinterpret_cast<TerminateHandler *>(current_data + 0x60))();
      } __except (EXCEPTION_EXECUTE_HANDLER) {
      }
    }
  } __finally {
    crt_abort_006d7724();
  }
}

// NR2003.exe 0x006D3B10: unhandled exception filter forwarding C++ EH to terminate().
LONG WINAPI crt_unhandled_filter_006d3b10(EXCEPTION_POINTERS *pointers) {
  if (pointers && pointers->ExceptionRecord) {
    const auto *rec = pointers->ExceptionRecord;
    if (rec->ExceptionCode == 0xe06d7363u && rec->NumberParameters == 3u &&
        rec->ExceptionInformation[0] == 0x19930520u) {
      crt_cpp_unhandled_006d38bc();
    }
  }
  if (crt_previous_exception_filter_00f9f4e4 != nullptr &&
      crt_validate_filter_006d770c(crt_previous_exception_filter_00f9f4e4) !=
          0) {
    return crt_previous_exception_filter_00f9f4e4(pointers);
  }
  return 0;
}

} // namespace nr2003::core
