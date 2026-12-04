#pragma once

enum success : int;
class PapyFile;
struct piffParseList {
    unsigned long identifier;
    int (__cdecl* callback)(void*, unsigned long, unsigned long, long, PapyFile*);
};

class PersistentObject;

class PersistentLoadingInfo {
protected:
    __declspec(dllimport) static PersistentLoadingInfo** __cdecl getHead();
};

namespace nr2003::core {
struct LoadingHeadAccess : ::PersistentLoadingInfo {
    using PersistentLoadingInfo::getHead;
};
}

__declspec(dllimport) success __cdecl libfileBegin();
__declspec(dllimport) void __cdecl libfileEnd();
__declspec(dllimport) success __cdecl _memAlloc(void**, unsigned long);
__declspec(dllimport) void __cdecl _memFree(void*);
__declspec(dllimport) unsigned long __cdecl memTotalPhysical();
__declspec(dllimport) success __cdecl libfileOpenRead(PapyFile**, const char*);
__declspec(dllimport) success __cdecl fileClose(PapyFile*);
__declspec(dllimport) const char* __cdecl fileName(PapyFile*);
__declspec(dllimport) success __cdecl fileChDir(const char*);
__declspec(dllimport) const char* __cdecl fileGetHomeDir();
__declspec(dllimport) success __cdecl piffPeekChunkHeader(unsigned long*, unsigned long*, long*, PapyFile*);
__declspec(dllimport) success __cdecl piffParseContainer(void*, piffParseList*, int, PapyFile*);
__declspec(dllimport) success __cdecl fileGetDir(char*);
__declspec(dllimport) success __cdecl rtsBegin(const char*, void*, bool);
__declspec(dllimport) void __cdecl rtsEnd();
__declspec(dllimport) void* __cdecl rtsGetHandle();
