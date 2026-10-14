#include "rts.h"
#include "core/application.h"
#include "core/car_resources.h"
#include "core/game_main.h"
#include "core/task_scheduler.h"
#include "core/task_clock.h"
#include "core/series_profiles.h"
#include "network/session_queues.h"

#include <intrin.h>
#include <new>

namespace nr2003::core {

void __cdecl memory_free_005cfccc(void* memory) { ::_memFree(memory); }
char* __cdecl file_home_directory_005cfd1a() { return const_cast<char*>(::fileGetHomeDir()); }
std::int32_t __cdecl file_change_directory_005cfd14(const char* name) { return static_cast<int>(::fileChDir(name)); }
std::int32_t __cdecl file_open_read_005cfd0e(PapyFile** file, const char* name) {
    return static_cast<int>(::libfileOpenRead(reinterpret_cast<::PapyFile**>(file), name));
}
std::int32_t __cdecl file_close_005cfd08(PapyFile* file) { return static_cast<int>(::fileClose(reinterpret_cast<::PapyFile*>(file))); }
std::int32_t __cdecl file_find_first_directory_005cfd3e(char* name, const char* pattern) { return static_cast<int>(::fileFindFirstDir(name, pattern)); }
std::int32_t __cdecl file_find_next_directory_005cfd38(char* name) { return static_cast<int>(::fileFindNextDir(name)); }
void __cdecl file_find_done_005cfd32() { ::fileFindDone(); }
bool __cdecl file_exists_005cfd74(const char* name) { return ::fileExists(name); }
std::int32_t __cdecl load_profile_005cfd26(std::int32_t id, const char* name) { return static_cast<int>(::ProfileManager::Load(id, name)); }
std::int32_t __cdecl save_profile_005cfd44(std::int32_t id, const char* name) { return static_cast<int>(::ProfileManager::Save(id, name)); }
void __thiscall SeriesProfileValue::initialize_005cfcc6(std::int32_t id, const char* section,
    const char* key, const char* description, std::int32_t option_5, std::int32_t option_6) {
    reinterpret_cast<::ProfileValue*>(this)->ProfileValue::Initialize(id, section, key, description,
        static_cast<::ProfileValue::SaveOption>(option_5), static_cast<::ProfileValue::SaveOption>(option_6));
}
void __thiscall SeriesProfileValue::uninitialize_005cfcc0() {
    reinterpret_cast<::ProfileValue*>(this)->ProfileValue::Uninitialize();
}
void __thiscall SeriesProfileValue::destroy_005cfcd2() {
    reinterpret_cast<::ProfileValue*>(this)->ProfileValue::~ProfileValue();
}
std::int32_t __cdecl rts_begin_006c3938(char* command, HWND* window, bool third) { return static_cast<int>(::rtsBegin(command, window, third)); }
void __cdecl rts_end_006c3932() { ::rtsEnd(); }
RtsTaskPredicate __cdecl replace_foreground_006c3950(RtsTaskPredicate function) { return ::replaceInForegroundFct(function); }
RtsTaskPredicate __cdecl replace_background_006c394a(RtsTaskPredicate function) { return ::replaceInBackgroundFct(function); }
RtsTaskPredicate __cdecl replace_server_006c3944(RtsTaskPredicate function) { return ::replaceInServerFct(function); }
RtsActionRequest __cdecl replace_action_request_006c393e(RtsActionRequest function) { return ::replaceBgRequestFGActionFct(function); }
void __cdecl papy_exit_process_006c38c6(std::uint32_t code, bool error) { ::PapyExitProcess(code, error); }
static_assert(sizeof(TaskClockDevice) == sizeof(::PDevice));
void __thiscall TaskClockDevice::construct_006c38cc() { new (this) ::PDevice; }
void __thiscall TaskClockDevice::destroy_006c38d2() { reinterpret_cast<::PDevice*>(this)->~PDevice(); }
bool __thiscall TaskClockDevice::open_006c38de(const char* name) { return reinterpret_cast<::PDevice*>(this)->CreateFileA(name); }
bool __thiscall TaskClockDevice::close_006c38e4() { return reinterpret_cast<::PDevice*>(this)->CloseHandle(); }
bool __thiscall TaskClockDevice::ioctl_006c38d8(std::uint32_t code, void* input, std::uint32_t input_size,
    void* output, std::uint32_t output_size, std::uint32_t* bytes) {
    return reinterpret_cast<::PDevice*>(this)->DeviceIoControl(code, input, input_size, output,
        output_size, reinterpret_cast<unsigned long*>(bytes));
}
std::int32_t __cdecl windows_version_005cfeb2() { return ::versionGetWindowsVersion(); }
double __cdecl seconds_past_expiration_005cfdaa() { return ::secondsPastExpiration(); }
void __cdecl test_stack_usage_begin_005cfda4(const char* name, std::uint32_t size) { ::testStackUsageBegin(name, size); }
void __cdecl test_stack_usage_end_005cfd80(const char* name, std::uint32_t size) { ::testStackUsageEnd(name, size); }
std::int32_t __cdecl libfile_begin_005cfd9e() { return static_cast<int>(::libfileBegin()); }
void __cdecl libfile_end_005cfd86() { ::libfileEnd(); }
std::uint64_t __cdecl rdtsc_005cfcfc() { return __rdtsc(); }
const char* __cdecl product_name_005cfd98() { return ::productName(); }
const char* __cdecl product_version_005cfd92() { return ::productVersionString(); }
const char* __cdecl confidentiality_message_005cfd8c() { return ::confidentialityMessage(); }

}

namespace nr2003::menus {

struct PapyFile;
std::int32_t __cdecl mem_allocate_005cfce4(void** output, std::uint32_t size) { return static_cast<int>(::_memAlloc(output, size)); }
void __cdecl mem_free_005cfccc(void* allocation) { ::_memFree(allocation); }
const char* __cdecl file_home_005cfd1a() { return ::fileGetHomeDir(); }
std::int32_t __cdecl file_chdir_005cfd14(const char* name) { return static_cast<int>(::fileChDir(name)); }
std::int32_t __cdecl file_open_read_005cfd0e(PapyFile** file, const char* name) {
    return static_cast<int>(::libfileOpenRead(reinterpret_cast<::PapyFile**>(file), name));
}
std::int32_t __cdecl file_close_005cfd08(PapyFile* file) { return static_cast<int>(::fileClose(reinterpret_cast<::PapyFile*>(file))); }

}

namespace nr2003::network {

void __cdecl ring_init_005cff00(void* ring, int count, int size, void* storage) { ::ringbufInit(ring, count, size, storage); }
int __cdecl ring_used_005cfcde(void* ring) { return ::ringbufUsed(ring); }
void __cdecl ring_write_005cff2a(void* ring, int count, const void* data) { ::ringbufWrite(ring, count, data); }
void __cdecl ring_read_005cff60(void* ring, int count, void* data) { ::ringbufRead(ring, count, data); }
void* __cdecl ring_tail_005cff66(void* ring) { return ::ringbufTail(ring); }
void __cdecl ring_advance_tail_005cff6c(void* ring, int count) { ::ringbufAdvanceTail(ring, count); }
bool __fastcall message_read_005cfe2e(::messageQueue* queue, void*, unsigned long* type, char* data, int size) {
    return queue->read(type, data, size);
}

}
