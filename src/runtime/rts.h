#pragma once

enum success : int;
class PapyFile;

__declspec(dllimport) success __cdecl _memAlloc(void**, unsigned long);
__declspec(dllimport) void __cdecl _memFree(void*);
__declspec(dllimport) success __cdecl libfileOpenRead(PapyFile**, const char*);
__declspec(dllimport) success __cdecl fileClose(PapyFile*);
__declspec(dllimport) success __cdecl fileChDir(const char*);
__declspec(dllimport) const char* __cdecl fileGetHomeDir();
__declspec(dllimport) success __cdecl fileFindFirstDir(char*, const char*);
__declspec(dllimport) success __cdecl fileFindNextDir(char*);
__declspec(dllimport) void __cdecl fileFindDone();
__declspec(dllimport) bool __cdecl fileExists(const char*);
__declspec(dllimport) success __cdecl libfileBegin();
__declspec(dllimport) void __cdecl libfileEnd();
__declspec(dllimport) success __cdecl rtsBegin(const char*, void*, bool);
__declspec(dllimport) void __cdecl rtsEnd();
__declspec(dllimport) double __cdecl secondsPastExpiration();
__declspec(dllimport) const char* __cdecl productName();
__declspec(dllimport) const char* __cdecl productVersionString();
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
    __declspec(dllimport) static success __cdecl Load(int, const char* const);
    __declspec(dllimport) static success __cdecl Save(int, const char* const);
};

// Only existing native object addresses pass through this declaration.
class messageQueue {
public:
    __declspec(dllimport) bool __thiscall write(unsigned long, const char*);
};
