#include "crt_termination.h"

// === src/core/crt_termination.cpp ===
namespace nr2003::core {

void __cdecl crt_normal_exit_006c7abf(std::int32_t code) {
  crt_finalize_exit_006c7aff(code, 0, 0);
}
void __cdecl crt_cleanup_exit_006c7ae1() {
  crt_finalize_exit_006c7aff(0, 0, 1);
}
void __cdecl crt_quick_cleanup_exit_006c7af0() {
  crt_finalize_exit_006c7aff(0, 1, 1);
}

// NR2003.exe 0x006C7AFF (doexit).
void __cdecl crt_finalize_exit_006c7aff(std::int32_t code, std::int32_t quick,
                                        std::int32_t retcaller) {
  lock_exit_array_006c7ba4();
  if (crt_exit_finished_00f9f23c == 1) {
    TerminateProcess(GetCurrentProcess(), static_cast<UINT>(code));
  }
  crt_exit_started_00f9f238 = 1;
  crt_exit_returns_00f9f234 = static_cast<std::uint8_t>(retcaller);
  if (quick == 0) {
    if (exit_functions_00fafcb0 != nullptr) {
      auto *cursor = exit_next_00fafcac - 1;
      while (cursor >= exit_functions_00fafcb0) {
        if (*cursor != nullptr)
          (*cursor)();
        --cursor;
      }
    }
    crt_run_table_006c7bb6(crt_preterminators_0071e7d0,
                           crt_preterminators_0071e7d0 + 3);
  }
  crt_run_table_006c7bb6(crt_terminators_0071e7e0,
                         crt_terminators_0071e7e0 + 2);
  if (retcaller != 0) {
    unlock_exit_array_006c7bad();
    return;
  }
  crt_exit_finished_00f9f23c = 1;
  ExitProcess(static_cast<UINT>(code));
}

} // namespace nr2003::core

// === src/core/crt_termination_data.cpp ===
namespace nr2003::core {

ExitFunction crt_preterminators_0071e7d0[4] = {
    nullptr, crt_stream_cleanup_006c7c78, crt_handle_cleanup_006dad79, nullptr
};
ExitFunction crt_terminators_0071e7e0[3] = {nullptr, crt_restore_exception_filter_006d3b67, nullptr};

}

// === src/core/crt_termination_walker.cpp ===
namespace nr2003::core {

// NR2003.exe 006C7BB6..006C7BCF. Reload the end argument after each callback.
void __cdecl crt_run_table_006c7bb6(ExitFunction* start, ExitFunction* end) {
    auto* current = start;
    ExitFunction* volatile& limit = end;
    while (reinterpret_cast<std::uintptr_t>(current) < reinterpret_cast<std::uintptr_t>(limit)) {
        const auto function = *current;
        if (function) function();
        current = reinterpret_cast<ExitFunction*>(reinterpret_cast<std::uintptr_t>(current) + 4);
    }
}

}
