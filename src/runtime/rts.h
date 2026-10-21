#pragma once

#include "../network/rts_ring.h"

enum success : int;
void* __cdecl rtsGetHandle();
enum eFailedLoadReturnFlags : int;
class PapyFile;
class PersistentObject {
public:
    __declspec(dllimport) static bool __cdecl release(PersistentObject*);
};
class Archive {
public:
    __declspec(dllimport) success __thiscall transferBytes(void*, unsigned int);
    __declspec(dllimport) success __thiscall transferPersistentObject(PersistentObject**);
    __declspec(dllimport) success __thiscall transferString(char**);
    __declspec(dllimport) success __thiscall transferPointer(void**, unsigned int);
    __declspec(dllimport) success __thiscall transferPointerButNotData(void**, unsigned int);
};
extern "C" {
void __cdecl ringbufInit(void*, int, int, void*);
int __cdecl ringbufUsed(void*);
void __cdecl ringbufAdvanceTail(void*, int);
void __cdecl ringbufAdvanceHead(void*, int);
void __cdecl ringbufRead(void*, int, void*);
void* __cdecl ringbufTail(void*);
void* __cdecl ringbufHead(void*);
void* __cdecl ringbufPeekNFromTail(void*, int);
int __cdecl ringbufAvail(void*);
void __cdecl ringbufWrite(void*, int, const void*);
}
class PDevice {
    void* implementation;
public:
    __declspec(dllimport) __thiscall PDevice();
    __declspec(dllimport) __thiscall ~PDevice();
    __declspec(dllimport) bool __thiscall CreateFileA(const char*);
    __declspec(dllimport) bool __thiscall CloseHandle();
    __declspec(dllimport) bool __thiscall DeviceIoControl(unsigned long, void*, unsigned long,
        void*, unsigned long, unsigned long*);
};
struct piffParseList;

__declspec(dllimport) success __cdecl _memAlloc(void**, unsigned long);
__declspec(dllimport) void __cdecl _memFree(void*);
__declspec(dllimport) success __cdecl libfileOpenRead(PapyFile**, const char*);
__declspec(dllimport) success __cdecl fileClose(PapyFile*);
__declspec(dllimport) const char* __cdecl fileName(PapyFile*);
__declspec(dllimport) unsigned long __cdecl fileSize(PapyFile*);
__declspec(dllimport) success __cdecl fileReadUint16(PapyFile*, unsigned short*);
__declspec(dllimport) success __cdecl fileReadInt16(PapyFile*, short*);
__declspec(dllimport) success __cdecl fileReadFloat(PapyFile*, float*);
__declspec(dllimport) success __cdecl _fileReadExact(PapyFile*, void*, unsigned long);
__declspec(dllimport) success __cdecl fileWrite(PapyFile*, const void*, unsigned long);
__declspec(dllimport) success __cdecl _fileReadInt32(PapyFile*, long*);
__declspec(dllimport) success __cdecl _fileReadUint32(PapyFile*, unsigned long*);
__declspec(dllimport) success __cdecl fileReadUint8(PapyFile*, unsigned char*);
__declspec(dllimport) success __cdecl fileSeekFromCurrent(PapyFile*, long);
__declspec(dllimport) success __cdecl fileSeekFromStart(PapyFile*, long);
success __cdecl fileGetDir(char*);
#pragma comment(linker, "/alternatename:?fileGetDir@@YA?AW4success@@PAD@Z=?rts_file_get_directory_10006140@physics@nr@@YAIPAD@Z")
__declspec(dllimport) unsigned long __cdecl fileGetCurrentPosition(PapyFile*);
__declspec(dllimport) success __cdecl filePushDir();
__declspec(dllimport) success __cdecl filePopDir();
__declspec(dllimport) success __cdecl fileGetFailedLoadCallback(eFailedLoadReturnFlags (__cdecl**)(int));
__declspec(dllimport) success __cdecl fileReadCompressed(PapyFile*, char*, unsigned long, unsigned long);
extern "C" __declspec(dllimport) unsigned long long __cdecl rdtsc();
__declspec(dllimport) success __cdecl piffPeekChunkHeader(unsigned long*, unsigned long*, long*, PapyFile*);
__declspec(dllimport) success __cdecl piffReadChunkHeader(unsigned long*, unsigned long*, long*, PapyFile*);
__declspec(dllimport) success __cdecl piffParseContainer(void*, piffParseList*, int, PapyFile*);
__declspec(dllimport) success __cdecl fileChDir(const char*);
__declspec(dllimport) const char* __cdecl fileGetHomeDir();
__declspec(dllimport) bool __cdecl fileCdromPresent();
__declspec(dllimport) const char* __cdecl fileGetCdromHomeDir();
__declspec(dllimport) success __cdecl fileFindFirstDir(char*, const char*);
__declspec(dllimport) success __cdecl fileFindNextDir(char*);
__declspec(dllimport) void __cdecl fileFindDone();
__declspec(dllimport) bool __cdecl fileExists(const char*);
__declspec(dllimport) success __cdecl libfileBegin();
__declspec(dllimport) void __cdecl libfileEnd();
success __cdecl rtsBegin(const char*, void*, bool);
void __cdecl rtsEnd();
using RtsTaskPredicate = bool (__cdecl*)();
using RtsForegroundAction = void (__cdecl*)(void*, void*);
using RtsActionRequest = void (__cdecl*)(RtsForegroundAction, void*, void*);
RtsTaskPredicate __cdecl replaceInForegroundFct(RtsTaskPredicate);
RtsTaskPredicate __cdecl replaceInBackgroundFct(RtsTaskPredicate);
RtsTaskPredicate __cdecl replaceInServerFct(RtsTaskPredicate);
RtsActionRequest __cdecl replaceBgRequestFGActionFct(RtsActionRequest);
__declspec(dllimport) void __cdecl PapyExitProcess(unsigned int, bool);
__declspec(dllimport) double __cdecl secondsPastExpiration();
int __cdecl versionGetWindowsVersion();
#pragma comment(linker, "/alternatename:?versionGetWindowsVersion@@YAHXZ=?rts_memory_windows_version_10014b60@physics@nr@@YAIXZ")
__declspec(dllimport) const char* __cdecl productName();
const char* __cdecl productVersionString();
success __cdecl productFromVersionString(char*, int*, int*, int*, int*, const char*);
int __cdecl productMajorVersion();
int __cdecl productMinorVersion();
__declspec(dllimport) const char* __cdecl confidentialityMessage();
extern "C" {
__declspec(dllimport) void __cdecl testStackUsageBegin(const char*, unsigned long);
__declspec(dllimport) void __cdecl testStackUsageEnd(const char*, unsigned long);
}

class ProfileValue {
public:
    enum SaveOption : int;
    __declspec(dllimport) virtual __thiscall ~ProfileValue();
    __declspec(dllimport) virtual void __thiscall Initialize(int, const char* const,
        const char* const, const char* const, SaveOption, SaveOption);
    __declspec(dllimport) virtual void __thiscall Uninitialize();
};

class ProfileManager {
public:
    __declspec(dllimport) static success __cdecl SetDefaults();
    __declspec(dllimport) static success __cdecl Load(int, const char* const);
    __declspec(dllimport) static success __cdecl Save(int, const char* const);
};

#pragma pack(push, 1)
class messageQueue {
    volatile int capacity_;
    unsigned char* volatile storage_;
    nr2003::network::RtsRingDescriptor ring_;
public:
    __thiscall messageQueue();
    __thiscall messageQueue(int, unsigned char*);
    bool __thiscall isEmpty();
    void __thiscall clear();
    void __thiscall init(int, unsigned char*);
    bool __thiscall write(unsigned long, const char*);
    bool __thiscall write(unsigned long, unsigned long);
    bool __thiscall read(unsigned long*, char*, int);
};
#pragma pack(pop)
static_assert(sizeof(messageQueue) == 28);

__declspec(dllimport) const char* __cdecl fileShortName(PapyFile*);
__declspec(dllimport) success __cdecl fileSetFailedLoadCallback(eFailedLoadReturnFlags (__cdecl*)(int));
