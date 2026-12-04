#pragma once

#include "task_scheduler.h"

namespace nr2003::core {

DWORD WINAPI task_thread_entry_005f92c0(void* argument);
void __cdecl start_server_005f7ec0();
void __cdecl background_entry_005f7ea0();
void __cdecl server_entry_005f7ef0();
void __cdecl server_sleep_005f7fa0();
void __cdecl advance_background_005f7f10();
void __cdecl count_ignored_interrupt_005f7cf0();
void __cdecl service_tasks_005f7780(bool interrupt, bool communication);
char* __cdecl copy_n_006c4b00(char* destination, const char* source, std::size_t count);

}
