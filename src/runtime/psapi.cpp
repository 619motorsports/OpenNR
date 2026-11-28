#include <windows.h>
#include <dbghelp.h>
#include <intrin.h>
#include <psapi.h>
#include <winternl.h>
#include <cstddef>
#include <cstring>

static_assert(sizeof(void*) == 4, "Bundled PSAPI is Win32 x86");

extern "C" {
__declspec(dllimport) NTSTATUS NTAPI NtSetInformationProcess(HANDLE, PROCESSINFOCLASS, PVOID, ULONG);
__declspec(dllimport) NTSTATUS NTAPI NtQueryVirtualMemory(HANDLE, PVOID, ULONG, PVOID, SIZE_T, PSIZE_T);
__declspec(dllimport) NTSTATUS NTAPI NtAllocateVirtualMemory(HANDLE, PVOID*, ULONG_PTR, PSIZE_T, ULONG, ULONG);
__declspec(dllimport) NTSTATUS NTAPI NtCreateProfile(PHANDLE, HANDLE, PVOID, SIZE_T, ULONG, PULONG, ULONG, ULONG, ULONG_PTR);
__declspec(dllimport) NTSTATUS NTAPI NtSetIntervalProfile(ULONG, ULONG);
__declspec(dllimport) NTSTATUS NTAPI NtStartProfile(HANDLE);
__declspec(dllimport) NTSTATUS NTAPI NtStopProfile(HANDLE);
__declspec(dllimport) NTSTATUS NTAPI NtWriteFile(HANDLE, HANDLE, PIO_APC_ROUTINE, PVOID, PIO_STATUS_BLOCK, PVOID, ULONG, PLARGE_INTEGER, PULONG);
__declspec(dllimport) NTSTATUS NTAPI RtlAdjustPrivilege(ULONG, BOOLEAN, BOOLEAN, PBOOLEAN);
__declspec(dllimport) NTSTATUS NTAPI RtlUnicodeToOemN(PCHAR, ULONG, PULONG, PCWCH, ULONG);
__declspec(dllimport) NTSTATUS NTAPI RtlMultiByteToUnicodeN(PWCH, ULONG, PULONG, PCCH, ULONG);
__declspec(dllimport) ULONG __cdecl DbgPrint(PCSTR, ...);
}

namespace {
// Stock PSAPI 5.0, image base 0x690a0000. Addresses below refer to that image.
constexpr auto systemBasic = static_cast<SYSTEM_INFORMATION_CLASS>(0);
constexpr auto systemProcesses = static_cast<SYSTEM_INFORMATION_CLASS>(5);
constexpr auto systemModules = static_cast<SYSTEM_INFORMATION_CLASS>(11);
constexpr auto processQuota = static_cast<PROCESSINFOCLASS>(1);
constexpr auto processVmCounters = static_cast<PROCESSINFOCLASS>(3);
constexpr auto processWsWatch = static_cast<PROCESSINFOCLASS>(15);
constexpr auto lengthMismatch = static_cast<NTSTATUS>(0xc0000004);
constexpr auto privilegeNotHeld = static_cast<NTSTATUS>(0xc0000061);
constexpr auto workingSetQuota = static_cast<NTSTATUS>(0xc00000a1);
constexpr auto accessDenied = static_cast<NTSTATUS>(0xc0000022);
constexpr auto portAlreadySet = static_cast<NTSTATUS>(0xc0000048);
constexpr auto unsuccessful = static_cast<NTSTATUS>(0xc0000001);
constexpr ULONG memoryWorkingSet = 1;
constexpr ULONG memorySectionName = 2;

struct DriverEntry {
    PVOID section;
    PVOID mappedBase;
    PVOID imageBase;
    ULONG imageSize;
    ULONG flags;
    USHORT loadOrder;
    USHORT initOrder;
    USHORT loadCount;
    USHORT fileNameOffset;
    char path[256];
};

struct DriverProbe {
    ULONG count;
    DriverEntry first;
};

struct LoaderEntry {
    LIST_ENTRY loadOrder;
    LIST_ENTRY memoryOrder;
    LIST_ENTRY initOrder;
    HMODULE imageBase;
    PVOID entryPoint;
    ULONG imageSize;
    UNICODE_STRING fullName;
    UNICODE_STRING baseName;
    BYTE tail[0x14];
};

struct VmCounters {
    ULONG peakVirtualSize;
    ULONG virtualSize;
    ULONG pageFaultCount;
    SIZE_T peakWorkingSet;
    SIZE_T workingSet;
    SIZE_T peakPagedPool;
    SIZE_T pagedPool;
    SIZE_T peakNonPagedPool;
    SIZE_T nonPagedPool;
    SIZE_T pagefile;
    SIZE_T peakPagefile;
};

static_assert(sizeof(DriverEntry) == 0x11c && sizeof(DriverProbe) == 0x120);
static_assert(sizeof(LoaderEntry) == 0x48 && offsetof(LoaderEntry, baseName) == 0x2c);
static_assert(sizeof(VmCounters) == 0x2c && sizeof(PROCESS_MEMORY_COUNTERS) == 0x28);
static_assert(sizeof(PROCESS_BASIC_INFORMATION) == 0x18);
static_assert(offsetof(PEB, Ldr) == 0x0c && offsetof(PEB, ProcessParameters) == 0x10);
static_assert(offsetof(PEB_LDR_DATA, InMemoryOrderModuleList) == 0x14);
static_assert(offsetof(SYSTEM_PROCESS_INFORMATION, UniqueProcessId) == 0x44);

BOOL ntFailure(NTSTATUS status) {
    SetLastError(RtlNtStatusToDosError(status));
    return FALSE;
}

// Shared class-11 two-query sequence, 0x690a116c and 0x690a1226.
HLOCAL queryDrivers(ULONG& count) {
    DriverProbe probe;
    ULONG returned;
    NTSTATUS status = NtQuerySystemInformation(systemModules, &probe, sizeof(probe), &returned);
    if (status < 0 && status != lengthMismatch) {
        ntFailure(status);
        return nullptr;
    }
    count = probe.count;
    const ULONG bytes = sizeof(ULONG) + count * sizeof(DriverEntry);
    HLOCAL list = LocalAlloc(LMEM_FIXED, bytes);
    if (list) {
        status = NtQuerySystemInformation(systemModules, list, bytes, &returned);
        if (status >= 0) return list;
        LocalFree(list);
        ntFailure(status);
    }
    return nullptr;
}

const DriverEntry* driverEntries(const void* list) {
    return reinterpret_cast<const DriverEntry*>(static_cast<const ULONG*>(list) + 1);
}

// 0x690a1106, 0x690a1728 and lookup 0x690a116c (miss tail 0x690a1653).
DWORD driverName(PVOID imageBase, LPSTR output, DWORD capacity, bool baseOnly) {
    ULONG count;
    HLOCAL list = queryDrivers(count);
    if (!list) return 0;
    char path[sizeof(DriverEntry::path)];
    const auto* entry = driverEntries(list);
    for (ULONG i = 0; i < count; ++i) {
        if (entry[i].imageBase != imageBase) continue;
        const auto offset = baseOnly ? entry[i].fileNameOffset : 0;
        std::memcpy(path, entry[i].path, sizeof(path));
        LocalFree(list);
        const DWORD total = static_cast<DWORD>(std::strlen(path + offset)) + 1;
        const DWORD copied = capacity < total ? capacity : total;
        if (copied) std::memcpy(output, path + offset, copied);
        return copied == total ? copied - 1 : copied;
    }
    LocalFree(list);
    SetLastError(ERROR_INVALID_HANDLE);
    return 0;
}

// 0x690a16d8 and 0x690a1789. Return the ANSI count, not the conversion count.
DWORD driverNameWide(PVOID imageBase, LPWSTR output, DWORD capacity, bool baseOnly) {
    auto* buffer = static_cast<char*>(LocalAlloc(LMEM_FIXED, capacity));
    if (!buffer) return 0;
    DWORD count = driverName(imageBase, buffer, capacity, baseOnly);
    if (!MultiByteToWideChar(CP_ACP, 0, buffer, count + (count < capacity), output, capacity))
        count = 0;
    LocalFree(buffer);
    return count;
}

// Conversion tails at 0x690a185e, 0x690a1b1d and 0x690a1bd4.
template <typename WideCall>
DWORD narrowName(LPSTR output, DWORD capacity, WideCall wideCall) {
    auto* buffer = static_cast<WCHAR*>(LocalAlloc(LMEM_FIXED, capacity * 2));
    if (!buffer) return 0;
    DWORD count = wideCall(buffer);
    if (!WideCharToMultiByte(CP_ACP, 0, buffer, count + (count < capacity), output, capacity, nullptr, nullptr))
        count = 0;
    LocalFree(buffer);
    return count;
}

bool processPeb(HANDLE process, PPEB& peb) {
    PROCESS_BASIC_INFORMATION info;
    const NTSTATUS status = NtQueryInformationProcess(process, ProcessBasicInformation, &info, sizeof(info), nullptr);
    if (status < 0) {
        ntFailure(status);
        return false;
    }
    peb = info.PebBaseAddress;
    return true;
}

template <typename T>
bool readRemote(HANDLE process, const void* base, ULONG_PTR offset, T& value) {
    const auto* source = reinterpret_cast<const void*>(reinterpret_cast<ULONG_PTR>(base) + offset);
    return ReadProcessMemory(process, source, &value, sizeof(value), nullptr) != FALSE;
}

const void* loaderRecord(const LIST_ENTRY* link) {
    return reinterpret_cast<const void*>(reinterpret_cast<ULONG_PTR>(link) - offsetof(LoaderEntry, memoryOrder));
}

// 0x690a18bb: null selects the PEB image base, not necessarily the first entry.
bool findModule(HANDLE process, HMODULE module, LoaderEntry& entry) {
    PPEB peb;
    if (!processPeb(process, peb)) return false;
    if (!module && !readRemote(process, peb, 8, module)) return false;
    PPEB_LDR_DATA loader;
    if (!readRemote(process, peb, offsetof(PEB, Ldr), loader)) return false;
    if (loader) {
        auto* head = reinterpret_cast<const LIST_ENTRY*>(reinterpret_cast<ULONG_PTR>(loader) +
                                                        offsetof(PEB_LDR_DATA, InMemoryOrderModuleList));
        LIST_ENTRY* link;
        if (!readRemote(process, head, 0, link)) return false;
        while (link != head) {
            if (!readRemote(process, loaderRecord(link), 0, entry)) return false;
            if (entry.imageBase == module) return true;
            link = entry.memoryOrder.Flink;
        }
    }
    SetLastError(ERROR_INVALID_HANDLE);
    return false;
}

// 0x690a1ac7 and 0x690a1b7e use MaximumLength, including any terminator.
DWORD moduleName(HANDLE process, HMODULE module, LPWSTR output, DWORD capacity, bool baseOnly) {
    LoaderEntry entry;
    if (!findModule(process, module, entry)) return 0;
    const auto& name = baseOnly ? entry.baseName : entry.fullName;
    const DWORD available = capacity * 2;
    const DWORD copied = available < name.MaximumLength ? available : name.MaximumLength;
    if (!ReadProcessMemory(process, name.Buffer, output, copied, nullptr)) return 0;
    return (copied == name.MaximumLength ? copied - 2 : copied) >> 1;
}

// The process-parameters bit is checked afresh at both entry notifications.
PPEB currentPeb() {
    return reinterpret_cast<PPEB>(__readfsdword(0x30));
}

HANDLE currentProcess() {
    return reinterpret_cast<HANDLE>(static_cast<LONG_PTR>(-1));
}

template <typename Proc>
Proc ntCrt(const char* name) {
    return reinterpret_cast<Proc>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), name));
}

struct ProfileSource {
    const char* name;
    ULONG source;
};

// 0x690a5038 is a null first entry in this build; no code populates it.
const ProfileSource profileSources[] = {{nullptr, 0}};

struct ProfileOptions {
    ULONG interval;
    ULONG bucketShift;
    const char* file;
    bool listSamples;
    bool kernel;
    ULONG primarySource;
    ULONG secondarySource;
    bool secondary;
};

ProfileOptions profileOptions = {0x1312, 2, "profile.out", false, false, 0, 0, false};

// 0x690a2eac, restricted to the observed delimiter string at 0x690a15ec.
char* nextOption(char*& cursor) {
    while (*cursor == ' ' || *cursor == '\t') ++cursor;
    if (!*cursor) return nullptr;
    char* option = cursor;
    while (*cursor && *cursor != ' ' && *cursor != '\t') ++cursor;
    if (*cursor) *cursor++ = '\0';
    return option;
}

// 0x690a2f4a. FILE_MAP_WRITE is required because tokenization edits the view.
void readProfileOptions() {
    HANDLE mapping = OpenFileMappingA(FILE_MAP_WRITE, FALSE, "ProfileStartupParameters");
    if (!mapping) return;
    auto* view = static_cast<char*>(MapViewOfFile(mapping, FILE_MAP_WRITE, 0, 0, 0));
    if (view) {
        using ParseInt = int (__cdecl*)(const char*);
        using CompareNoCase = int (__cdecl*)(const char*, const char*);
        char* cursor = view;
        while (char* option = nextOption(cursor)) {
            if (*option != '-' && *option != '/') continue;
            const char* argument = option + 2;
            switch (option[1]) {
            case 'A': case 'a': profileOptions.listSamples = true; break;
            case 'B': case 'b': profileOptions.bucketShift = ntCrt<ParseInt>("atoi")(argument); break;
            case 'F': case 'f':
                profileOptions.file = lstrcpyA(static_cast<char*>(HeapAlloc(GetProcessHeap(), 0, lstrlenA(argument) + 1)), argument);
                break;
            case 'I': case 'i': profileOptions.interval = ntCrt<ParseInt>("atoi")(argument); break;
            case 'K': case 'k': profileOptions.kernel = true; break;
            case 'S': case 's':
                for (const auto* entry = profileSources; entry->name; ++entry) {
                    if (ntCrt<CompareNoCase>("_stricmp")(entry->name, argument) != 0) continue;
                    if (option[1] == 'S') {
                        profileOptions.secondarySource = entry->source;
                        profileOptions.secondary = true;
                    } else {
                        profileOptions.primarySource = entry->source;
                    }
                    break;
                }
                break;
            }
        }
        UnmapViewOfFile(view);
    }
    CloseHandle(mapping);
}

struct ProfileModule {
    HANDLE primaryHandle;
    HANDLE secondaryHandle;
    PVOID imageBase;
    ULONG imageSize;
    ULONG* primary;
    ULONG* secondary;
    SIZE_T bufferSize;
    ULONG bucketShift;
    const UNICODE_STRING* baseName;
    char* symbolFile;
};

constexpr ULONG maxProfileModules = 100;
ProfileModule profileModules[maxProfileModules];
ULONG profileCount;

// 0x690a2160..0x690a2226: one retry on STATUS_WORKING_SET_QUOTA.
NTSTATUS startProfile(HANDLE profile, SIZE_T size, ULONG pageSize) {
    NTSTATUS status = NtStartProfile(profile);
    if (status == workingSetQuota) {
        SIZE_T minimum, maximum;
        GetProcessWorkingSetSize(currentProcess(), &minimum, &maximum);
        const SIZE_T extra = size + 10 * pageSize;
        SetProcessWorkingSetSize(currentProcess(), minimum + extra, maximum + extra);
        status = NtStartProfile(profile);
    }
    return status;
}

// 0x690a1d99: user modules first, then optional kernel modules, deduped by base.
NTSTATUS initializeProfile() {
    struct {
        ULONG prelude[2];
        ULONG pageSize;
        ULONG rest[8];
    } basic;
    NTSTATUS status = NtQuerySystemInformation(systemBasic, &basic, sizeof(basic), nullptr);
    if (status < 0) return status;

    struct {
        ULONG count;
        DriverEntry entries[(64000 - 4) / sizeof(DriverEntry)];
        BYTE tail[(64000 - 4) % sizeof(DriverEntry)];
    } kernel;
    static_assert(sizeof(kernel) == 64000);
    ULONG driverCount = 0;
    if (profileOptions.kernel) {
        ULONG returned;
        status = NtQuerySystemInformation(systemModules, &kernel, sizeof(kernel), &returned);
        if (status < 0) {
            DbgPrint("query system info failed status - %lx\n", status);
            profileOptions.kernel = false;
        } else {
            driverCount = kernel.count;
            BOOLEAN old;
            NTSTATUS privilege = RtlAdjustPrivilege(11, TRUE, FALSE, &old);
            if (privilege < 0 || privilege == 0x106)
                DbgPrint("Enable system profile privilege failed - status 0x%lx\n", privilege);
            status = RtlAdjustPrivilege(5, TRUE, FALSE, &old);
            if (status < 0 || status == 0x106)
                DbgPrint("Unable to increase quota privilege (status=0x%lx)\n", status);
        }
    }

    auto* head = &currentPeb()->Ldr->InMemoryOrderModuleList;
    LIST_ENTRY* node = head->Flink;
    ULONG driver = 0;
    while (profileCount < maxProfileModules) {
        PVOID imageBase;
        ULONG imageSize;
        const UNICODE_STRING* baseName;
        char* symbolFile;
        if (node != head) {
            const auto* entry = static_cast<const LoaderEntry*>(loaderRecord(node));
            node = node->Flink;
            imageBase = entry->imageBase;
            imageSize = entry->imageSize;
            baseName = &entry->baseName;
            symbolFile = static_cast<char*>(HeapAlloc(GetProcessHeap(), 0, 256));
            ULONG written;
            status = RtlUnicodeToOemN(symbolFile, 256, &written, baseName->Buffer, baseName->Length);
            symbolFile[written] = '\0';
            if (status != 0) continue;
        } else {
            if (driver >= driverCount) break;
            const auto& entry = kernel.entries[driver++];
            imageBase = entry.imageBase;
            imageSize = entry.imageSize;
            const char* name = entry.path + entry.fileNameOffset;
            const ULONG length = lstrlenA(name) + 1;
            const ULONG wideBytes = length * 2;
            symbolFile = lstrcpyA(static_cast<char*>(HeapAlloc(GetProcessHeap(), 0, length)), name);
            auto* wide = static_cast<UNICODE_STRING*>(HeapAlloc(GetProcessHeap(), 0, sizeof(UNICODE_STRING) + wideBytes));
            wide->Buffer = reinterpret_cast<WCHAR*>(wide + 1);
            ULONG written;
            RtlMultiByteToUnicodeN(wide->Buffer, wideBytes, &written, name, length);
            wide->Length = static_cast<USHORT>(written);
            baseName = wide;
        }
        ULONG previous = 0;
        while (previous < profileCount && profileModules[previous].imageBase != imageBase) ++previous;
        if (previous != profileCount) continue;

        auto& module = profileModules[profileCount];
        module.imageBase = imageBase;
        module.imageSize = imageSize;
        module.baseName = baseName;
        module.symbolFile = symbolFile;
        module.bucketShift = profileOptions.bucketShift;
        SIZE_T bytes = ((imageSize << 2) >> (module.bucketShift & 31)) + 4;
        PVOID buffer = nullptr;
        status = NtAllocateVirtualMemory(currentProcess(), &buffer, 0, &bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        if (status < 0) {
            DbgPrint("RtlInitializeProfile : alloc VM failed %lx\n", status);
            return status;
        }
        module.primary = static_cast<ULONG*>(buffer);
        module.bufferSize = bytes;
        status = NtCreateProfile(&module.primaryHandle, currentProcess(), imageBase, imageSize,
                                 module.bucketShift, module.primary, module.bufferSize,
                                 profileOptions.primarySource, static_cast<ULONG_PTR>(-1));
        if (!status && profileOptions.secondary) {
            buffer = nullptr;
            status = NtAllocateVirtualMemory(currentProcess(), &buffer, 0, &bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
            if (status < 0) {
                DbgPrint("RtlInitializeProfile : secondary alloc VM failed %lx\n", status);
                return status;
            }
            module.secondary = static_cast<ULONG*>(buffer);
            status = NtCreateProfile(&module.secondaryHandle, currentProcess(), imageBase, imageSize,
                                     module.bucketShift, module.secondary, module.bufferSize,
                                     profileOptions.secondarySource, static_cast<ULONG_PTR>(-1));
        }
        if (status != 0) {
            DbgPrint("create profile %wZ failed - status %lx\n", baseName, status);
            return status;
        }
        ++profileCount;
    }
    NtSetIntervalProfile(profileOptions.interval, profileOptions.primarySource);
    if (profileOptions.secondary) NtSetIntervalProfile(profileOptions.interval, profileOptions.secondarySource);
    for (ULONG i = 0; i < profileCount; ++i) {
        const auto& module = profileModules[i];
        status = startProfile(module.primaryHandle, module.bufferSize, basic.pageSize);
        if (status != 0) {
            DbgPrint("start profile %wZ failed - status %lx\n", module.baseName, status);
            return status;
        }
        if (profileOptions.secondary) {
            status = startProfile(module.secondaryHandle, module.bufferSize, basic.pageSize);
            if (status != 0) {
                DbgPrint("start secondary profile %wZ failed - status %lx\n", module.baseName, status);
                return status;
            }
        }
    }
    return status;
}

// 0x690a22e5: wrapping 32-bit multiply before division, then decimal scaling.
ULONG profileRatio(ULONG primary, ULONG secondary, ULONG& fraction) {
    ULONG ratio = (secondary * 100000u) / primary;
    while (ratio > 100000u) ratio /= 100000u;
    fraction = ratio % 1000;
    return ratio / 1000;
}

struct SymbolBuffer {
    IMAGEHLP_SYMBOL symbol;
    char tail[1024];
};

static_assert(sizeof(IMAGEHLP_MODULE) == 0x23c && offsetof(IMAGEHLP_MODULE, SymType) == 0x18);
static_assert(sizeof(IMAGEHLP_SYMBOL) == 0x18 && offsetof(IMAGEHLP_SYMBOL, Name) == 0x14);
static_assert(sizeof(SymbolBuffer) == 0x418);

struct ProfileReport {
    using Format = int (__cdecl*)(char*, const char*, ...);
    Format format;
    HANDLE file;
    char line[512];

    // 0x690a1d76: the report intentionally ignores each NtWriteFile status.
    template <typename... Args>
    void write(const char* pattern, Args... args) {
        const int length = format(line, pattern, args...);
        IO_STATUS_BLOCK io;
        NtWriteFile(file, nullptr, nullptr, nullptr, &io, line, length, nullptr, nullptr);
    }
};

DWORD bucketAddress(const ProfileModule& module, ULONG bucket) {
    return reinterpret_cast<DWORD>(module.imageBase) + (bucket * 4) * (1u << ((module.bucketShift - 2) & 31));
}

void writeSymbol(ProfileReport& report, const ProfileModule& module, const IMAGEHLP_SYMBOL& symbol,
                 ULONG mainCount, ULONG secondaryCount, ULONG begin, ULONG end) {
    const char* name = reinterpret_cast<const char*>(&symbol) + offsetof(IMAGEHLP_SYMBOL, Name);
    if (!profileOptions.secondary) {
        report.write("%d,%wZ,%s (%08lx)\n", mainCount, module.baseName, name, symbol.Address);
    } else if (!secondaryCount) {
        report.write("%d,%d, -- ,%wZ,%s (%08lx)\n", mainCount, 0, module.baseName, name, symbol.Address);
    } else {
        ULONG fraction;
        const ULONG percent = profileRatio(mainCount, secondaryCount, fraction);
        report.write("%d,%d,%2.2d.%3.3d,%wZ,%s (%08lx)\n", mainCount, secondaryCount, percent,
                     fraction, module.baseName, name, symbol.Address);
    }
    if (!profileOptions.listSamples) return;
    for (ULONG i = begin; i < end; ++i) {
        const ULONG primary = module.primary[i];
        if (!primary) continue;
        const auto address = reinterpret_cast<void*>(bucketAddress(module, i));
        if (!profileOptions.secondary) {
            report.write("\t%p:%d\n", address, primary);
        } else if (!module.secondary[i]) {
            report.write("\t%p:%d, %d, --\n", address, primary, 0);
        } else {
            ULONG fraction;
            const ULONG percent = profileRatio(primary, module.secondary[i], fraction);
            report.write("\t%p:%d, %d, %2.2d.%3.3d\n", address, primary, module.secondary[i], percent, fraction);
        }
    }
}

// 0x690a2332: IMAGEHLP calls stay delay-loaded; the native outer SEH swallows faults.
NTSTATUS dumpProfile() {
    __try {
        static SymbolBuffer buffers[2];
        for (auto& buffer : buffers) {
            buffer.symbol.SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
            buffer.symbol.MaxNameLength = 1024;
        }
        SymSetOptions(0x23);
        SymInitialize(currentProcess(), nullptr, FALSE);
        static char symbolPath[4096];
        SymGetSearchPath(currentProcess(), symbolPath, sizeof(symbolPath));
        static SymbolBuffer noSymbol;
        std::memset(&noSymbol, 0, sizeof(noSymbol));
        noSymbol.symbol.SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
        noSymbol.symbol.MaxNameLength = 1024;
        static const char noSymbolText[] = "No Symbol Found";
        auto* name = reinterpret_cast<char*>(&noSymbol) + offsetof(IMAGEHLP_SYMBOL, Name);
        name[0] = sizeof(noSymbolText) - 1;
        std::memcpy(name + 1, noSymbolText, sizeof(noSymbolText));

        ProfileReport report;
        report.format = ntCrt<ProfileReport::Format>("sprintf"); // NTDLL's counted %wZ, not CRT sprintf.
        report.file = CreateFileA(profileOptions.file, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                  nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (report.file == INVALID_HANDLE_VALUE) return unsuccessful;
        for (ULONG i = 0; i < profileCount; ++i) NtStopProfile(profileModules[i].primaryHandle);
        if (profileCount == maxProfileModules)
            report.write("Overflowed the maximum number of modules: %d\n", maxProfileModules);

        IMAGEHLP_MODULE info;
        info.SizeOfStruct = sizeof(info);
        unsigned scratch = 0;
        for (ULONG i = 0; i < profileCount; ++i) {
            const auto& module = profileModules[i];
            const ULONG end = module.bufferSize / sizeof(ULONG);
            ULONG total = 0;
            for (ULONG bucket = end; bucket != 0;) total += module.primary[--bucket];
            if (!total) continue;
            const DWORD base = reinterpret_cast<DWORD>(module.imageBase);
            const bool hasSymbols = SymLoadModule(currentProcess(), nullptr, module.symbolFile, nullptr, base, 0) &&
                SymGetModuleInfo(currentProcess(), base, &info) && info.SymType != SymNone;
            report.write("%d,%wZ,Total%s\n", total, module.baseName, hasSymbols ? "" : " (NO SYMBOLS)");
            if (!hasSymbols) continue;

            const IMAGEHLP_SYMBOL* active = nullptr;
            ULONG begin = 0, primary = 0, secondary = 0;
            for (ULONG bucket = 0; bucket < end; ++bucket) {
                const ULONG hits = module.primary[bucket];
                if (!hits) continue;
                auto& next = buffers[scratch].symbol;
                const DWORD address = bucketAddress(module, bucket);
                DWORD displacement;
                const bool resolved = SymGetSymFromAddr(currentProcess(), address, &displacement, &next) != FALSE;
                const ULONG secondHits = profileOptions.secondary ? module.secondary[bucket] : 0;
                if (resolved && active && active->Address == next.Address) {
                    primary += hits;
                    secondary += secondHits;
                    continue;
                }
                if (!resolved && !primary && !secondary) {
                    report.write("%d,%wZ,Unknown (%p)\n", 0, module.baseName, reinterpret_cast<void*>(address));
                    continue;
                }
                if ((!resolved || (active && active->Address)) && (primary || secondary))
                    writeSymbol(report, module, *active, primary, secondary, begin, bucket);
                if (resolved) {
                    active = &next;
                    scratch ^= 1;
                } else {
                    active = &noSymbol.symbol;
                }
                begin = bucket;
                primary = hits;
                // The stock transition carries the accumulated secondary count forward.
                secondary += secondHits;
            }
            if (primary || secondary) writeSymbol(report, module, *active, primary, secondary, begin, end);
            SymUnloadModule(currentProcess(), base);
        }
        for (ULONG i = 0; i < profileCount; ++i)
            std::memset(profileModules[i].primary, 0, profileModules[i].bufferSize);
        CloseHandle(report.file);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }
    return 0;
}
} // namespace

// Export names and ordinals are assigned in psapi_exports.def.
extern "C" {

// 0x690a1cde
BOOL WINAPI PsEmptyWorkingSet(HANDLE process) {
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    ULONG quota[8];
    NTSTATUS status = NtQueryInformationProcess(process, processQuota, quota, sizeof(quota), nullptr);
    if (status >= 0) {
        quota[2] = quota[3] = static_cast<ULONG>(-1);
        status = NtSetInformationProcess(process, processQuota, quota, sizeof(quota));
        if (status >= 0 || status == privilegeNotHeld) return TRUE;
    }
    return ntFailure(status);
}

// 0x690a1226; guarded caller stores at 0x690a12c3 and 0x690a12e6.
BOOL WINAPI PsEnumDeviceDrivers(LPVOID* output, DWORD bytes, LPDWORD needed) {
    ULONG count;
    HLOCAL list = queryDrivers(count);
    if (!list) return FALSE;
    __try {
        const auto* entry = driverEntries(list);
        for (ULONG i = 0; i < count && i < bytes / sizeof(*output); ++i) output[i] = entry[i].imageBase;
        *needed = count * sizeof(*output);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        const auto status = static_cast<NTSTATUS>(GetExceptionCode());
        LocalFree(list);
        return ntFailure(status);
    }
    LocalFree(list);
    return TRUE;
}

// 0x690a1981
BOOL WINAPI PsEnumProcessModules(HANDLE process, HMODULE* output, DWORD bytes, LPDWORD needed) {
    PPEB peb;
    if (!processPeb(process, peb)) return FALSE;
    PPEB_LDR_DATA loader;
    if (!readRemote(process, peb, offsetof(PEB, Ldr), loader)) return FALSE;
    const auto* head = reinterpret_cast<const LIST_ENTRY*>(reinterpret_cast<ULONG_PTR>(loader) +
                                                           offsetof(PEB_LDR_DATA, InMemoryOrderModuleList));
    LIST_ENTRY* link;
    if (!readRemote(process, head, 0, link)) return FALSE;
    DWORD count = 0;
    while (link != head) {
        LoaderEntry entry;
        if (!readRemote(process, loaderRecord(link), 0, entry)) return FALSE;
        if (count < bytes / sizeof(*output)) {
            __try {
                output[count] = entry.imageBase;
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                return ntFailure(static_cast<NTSTATUS>(GetExceptionCode()));
            }
        }
        ++count;
        link = entry.memoryOrder.Flink;
    }
    __try {
        *needed = count * sizeof(*output);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return ntFailure(static_cast<NTSTATUS>(GetExceptionCode()));
    }
    return TRUE;
}

// 0x690a3106
BOOL WINAPI PsEnumProcesses(DWORD* output, DWORD bytes, LPDWORD needed) {
    HLOCAL list;
    NTSTATUS status;
    for (ULONG size = 0x8000;; size += 0x8000) {
        list = LocalAlloc(LMEM_FIXED, size);
        if (!list) return FALSE;
        status = NtQuerySystemInformation(systemProcesses, list, size, nullptr);
        if (status != lengthMismatch) break;
        LocalFree(list);
    }
    // A non-length NT failure in the original leaves the allocation outstanding.
    if (status < 0) return ntFailure(status);
    DWORD count = 0;
    auto* entry = static_cast<const SYSTEM_PROCESS_INFORMATION*>(list);
    for (;;) {
        if (count < bytes / sizeof(*output)) {
            __try {
                output[count] = reinterpret_cast<DWORD>(entry->UniqueProcessId);
            } __except (EXCEPTION_EXECUTE_HANDLER) {
                const auto exception = static_cast<NTSTATUS>(GetExceptionCode());
                LocalFree(list);
                return ntFailure(exception);
            }
            ++count;
        }
        if (!entry->NextEntryOffset) break;
        entry = reinterpret_cast<const SYSTEM_PROCESS_INFORMATION*>(reinterpret_cast<const BYTE*>(entry) + entry->NextEntryOffset);
    }
    __try {
        *needed = count * sizeof(*output);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        const auto exception = static_cast<NTSTATUS>(GetExceptionCode());
        LocalFree(list);
        return ntFailure(exception);
    }
    LocalFree(list);
    return TRUE;
}

// 0x690a1106, 0x690a1789, 0x690a1728, 0x690a16d8
DWORD WINAPI PsGetDeviceDriverBaseNameA(PVOID base, LPSTR output, DWORD capacity) {
    return driverName(base, output, capacity, true);
}
DWORD WINAPI PsGetDeviceDriverBaseNameW(PVOID base, LPWSTR output, DWORD capacity) {
    return driverNameWide(base, output, capacity, true);
}
DWORD WINAPI PsGetDeviceDriverFileNameA(PVOID base, LPSTR output, DWORD capacity) {
    return driverName(base, output, capacity, false);
}
DWORD WINAPI PsGetDeviceDriverFileNameW(PVOID base, LPWSTR output, DWORD capacity) {
    return driverNameWide(base, output, capacity, false);
}

// 0x690a17e1
DWORD WINAPI PsGetMappedFileNameW(HANDLE process, PVOID address, LPWSTR output, DWORD capacity) {
    struct {
        UNICODE_STRING name;
        BYTE data[0x208];
    } section;
    SIZE_T returned;
    const NTSTATUS status = NtQueryVirtualMemory(process, address, memorySectionName, &section, sizeof(section), &returned);
    if (status < 0) {
        ntFailure(status);
        return 0;
    }
    const DWORD available = capacity * 2;
    const DWORD copied = available < section.name.MaximumLength ? available : section.name.MaximumLength;
    if (copied) std::memcpy(output, section.name.Buffer, copied);
    return (copied == section.name.MaximumLength ? copied - 2 : copied) >> 1;
}

// 0x690a185e, 0x690a1bd4, 0x690a1b7e, 0x690a1b1d, 0x690a1ac7
DWORD WINAPI PsGetMappedFileNameA(HANDLE process, PVOID address, LPSTR output, DWORD capacity) {
    return narrowName(output, capacity, [&](WCHAR* buffer) { return PsGetMappedFileNameW(process, address, buffer, capacity); });
}
DWORD WINAPI PsGetModuleBaseNameA(HANDLE process, HMODULE module, LPSTR output, DWORD capacity) {
    return narrowName(output, capacity, [&](WCHAR* buffer) { return moduleName(process, module, buffer, capacity, true); });
}
DWORD WINAPI PsGetModuleBaseNameW(HANDLE process, HMODULE module, LPWSTR output, DWORD capacity) {
    return moduleName(process, module, output, capacity, true);
}
DWORD WINAPI PsGetModuleFileNameExA(HANDLE process, HMODULE module, LPSTR output, DWORD capacity) {
    return narrowName(output, capacity, [&](WCHAR* buffer) { return moduleName(process, module, buffer, capacity, false); });
}
DWORD WINAPI PsGetModuleFileNameExW(HANDLE process, HMODULE module, LPWSTR output, DWORD capacity) {
    return moduleName(process, module, output, capacity, false);
}

// 0x690a1c35. On a null module input, the output base remains null.
BOOL WINAPI PsGetModuleInformation(HANDLE process, HMODULE module, LPMODULEINFO output, DWORD bytes) {
    if (bytes < sizeof(*output)) {
        SetLastError(ERROR_INSUFFICIENT_BUFFER);
        return FALSE;
    }
    LoaderEntry entry;
    if (!findModule(process, module, entry)) return FALSE;
    __try {
        auto* const fields = static_cast<volatile MODULEINFO*>(output);
        fields->lpBaseOfDll = module;
        fields->SizeOfImage = entry.imageSize;
        fields->EntryPoint = entry.entryPoint;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return ntFailure(static_cast<NTSTATUS>(GetExceptionCode()));
    }
    return TRUE;
}

// 0x690a3233. Only the initial peak-pagefile store is covered by the native scope.
BOOL WINAPI PsGetProcessMemoryInfo(HANDLE process, PPROCESS_MEMORY_COUNTERS output, DWORD bytes) {
    auto* const fields = static_cast<volatile PROCESS_MEMORY_COUNTERS*>(output);
    __try {
        fields->PeakPagefileUsage = 0;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return ntFailure(static_cast<NTSTATUS>(GetExceptionCode()));
    }
    if (bytes < sizeof(*output)) {
        SetLastError(ERROR_INSUFFICIENT_BUFFER);
        return FALSE;
    }
    VmCounters counters;
    const NTSTATUS status = NtQueryInformationProcess(process, processVmCounters, &counters, sizeof(counters), nullptr);
    if (status < 0) return ntFailure(status);
    fields->cb = sizeof(*output);
    fields->PageFaultCount = counters.pageFaultCount;
    fields->PeakWorkingSetSize = counters.peakWorkingSet;
    fields->WorkingSetSize = counters.workingSet;
    fields->QuotaPeakPagedPoolUsage = counters.peakPagedPool;
    fields->QuotaPagedPoolUsage = counters.pagedPool;
    fields->QuotaPeakNonPagedPoolUsage = counters.peakNonPagedPool;
    fields->QuotaNonPagedPoolUsage = counters.nonPagedPool;
    fields->PagefileUsage = counters.pagefile;
    fields->PeakPagefileUsage = counters.peakPagefile;
    return TRUE;
}

// 0x690a3351, 0x690a3317, 0x690a1d42
BOOL WINAPI PsGetWsChanges(HANDLE process, PPSAPI_WS_WATCH_INFORMATION output, DWORD bytes) {
    const NTSTATUS status = NtQueryInformationProcess(process, processWsWatch, output, bytes, nullptr);
    return status >= 0 ? TRUE : ntFailure(status);
}
BOOL WINAPI PsInitializeProcessForWsWatch(HANDLE process) {
    const NTSTATUS status = NtSetInformationProcess(process, processWsWatch, nullptr, 0);
    return status >= 0 || status == portAlreadySet || status == accessDenied ? TRUE : ntFailure(status);
}
BOOL WINAPI PsQueryWorkingSet(HANDLE process, PVOID output, DWORD bytes) {
    const NTSTATUS status = NtQueryVirtualMemory(process, nullptr, memoryWorkingSet, output, bytes, nullptr);
    return status >= 0 ? TRUE : ntFailure(status);
}

// 0x690a10bc, including attach/detach tails at 0x690a2e93 and 0x690a2ea2.
BOOL WINAPI DllMain(HINSTANCE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) DisableThreadLibraryCalls(module);
    else if (reason != DLL_PROCESS_DETACH) return TRUE;
    const auto* parameters = reinterpret_cast<const BYTE*>(currentPeb()->ProcessParameters);
    if (parameters[8] & 2) {
        if (reason == DLL_PROCESS_ATTACH) {
            readProfileOptions();
            initializeProfile();
        } else {
            dumpProfile();
        }
    }
    return TRUE;
}

} // extern "C"
