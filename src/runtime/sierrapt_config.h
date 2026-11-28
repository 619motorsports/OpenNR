#pragma once

#include <windows.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

namespace sierra_pt {

// The dialog handlers pass no stack arguments and do not read a result.
using HelpCallback = void (__cdecl*)();

using CrtCallback = void (__cdecl*)();
int __cdecl crt_atexit_10049414(CrtCallback callback);
void __cdecl initialize_patch_description_default_10001b30();
void __cdecl initialize_updater_app_100174a0();
void __cdecl initialize_proxy_address_10029c00();
void __cdecl initialize_proxy_filename_10029ca0();

struct SierraCountedString {
    BYTE allocator;
    char* bytes;
    std::uint32_t length, capacity;
};
static_assert(sizeof(SierraCountedString) == 0x10 && offsetof(SierraCountedString, bytes) == 4);

void reset_counted_string_10017be0(SierraCountedString&);
void grow_counted_string_10017af0(SierraCountedString&, std::uint32_t);
[[noreturn]] void __cdecl throw_transport_string_length_10056720();
SierraCountedString* __cdecl collect_key_seed_100483a0(SierraCountedString*);

struct FrameworkApp {
    FrameworkApp() { construct_1005e977(nullptr); }
    ~FrameworkApp() { destroy_1005eac1(); }

    FrameworkApp* __thiscall construct_1005e977(const char* name);
    void __thiscall destroy_1005eac1();

    void* const* methods;
    std::byte frameworkStorage[0xbc];
};
static_assert(sizeof(FrameworkApp) == 0xc0);

// The original ServerContext can outlive an individual lookup (0x10002460).
struct DirectoryServerContext : std::enable_shared_from_this<DirectoryServerContext> {
    // Network-order port and IPv4 address, in that order (0x1001F010).
    using Endpoint = std::array<std::uint8_t, 6>;

    std::recursive_mutex mutex;
    std::vector<Endpoint> endpoints;
    bool shuffleEnabled = true;
    bool shuffled = false;

    void clear();
};

struct ValidationPatch {
    char* patchName;
    char* hostName;
    char* field08;
    char* hostText;
    char* field10;
    char* downloadPath;
    char* targetVersion;
    char* sourceVersion;
    char* field20;
    BYTE visitHost;
    std::byte padding25[3];
    DWORD size;
    DWORD checksum;
    DWORD failures;
    DWORD aborts;
};
static_assert(sizeof(ValidationPatch) == 0x38 && offsetof(ValidationPatch, patchName) == 0 &&
              offsetof(ValidationPatch, hostName) == 4 &&
              offsetof(ValidationPatch, hostText) == 0x0c &&
              offsetof(ValidationPatch, downloadPath) == 0x14 &&
              offsetof(ValidationPatch, targetVersion) == 0x18 &&
              offsetof(ValidationPatch, visitHost) == 0x24 &&
              offsetof(ValidationPatch, size) == 0x28 &&
              offsetof(ValidationPatch, checksum) == 0x2c &&
              offsetof(ValidationPatch, failures) == 0x30 && offsetof(ValidationPatch, aborts) == 0x34);

// The updater owns the +0x24 sentinel and the patch records; the selector borrows them.
struct ValidationPatchBank {
    struct Node {
        Node* next;
        Node* previous;
        ValidationPatch* patch;
    };
    static_assert(sizeof(Node) == 0xc && offsetof(Node, patch) == 8);

    ValidationPatchBank();
    ~ValidationPatchBank();
    ValidationPatchBank(const ValidationPatchBank&) = delete;
    ValidationPatchBank& operator=(const ValidationPatchBank&) = delete;

    void clear();
    void append(ValidationPatch* patch);
    const Node* head() const { return head_; }

private:
    Node* head_;
    unsigned count_ = 0;
};

struct UpdaterState {
    explicit UpdaterState(const std::string& defaultDescriptionExe);
    ~UpdaterState();
    UpdaterState(const UpdaterState&) = delete;
    UpdaterState& operator=(const UpdaterState&) = delete;

    // The caller owns the window. Dialog code consumes its HWND, not an MFC object.
    HWND parentWindow = nullptr;
    std::string productName;
    std::string displayName;
    std::vector<std::string> directoryServers;
    const std::shared_ptr<DirectoryServerContext> directoryContext;

    HelpCallback optionalPatchHelp = nullptr;
    HelpCallback selectHelp = nullptr;
    HelpCallback proxyHelp = nullptr;
    HelpCallback downloadHelp = nullptr;
    HelpCallback visitHostHelp = nullptr;

    ValidationPatchBank validationPatches;
    // SierraPt updater +0x2c. The source dialog borrows this list item.
    ValidationPatch* activeValidationPatch = nullptr;
    BYTE mixedPatchSiteTypes = 0; // Updater +0x30; written by 10002F00.

    std::string currentVersion;
    std::string patchVersion;
    std::string patchFile;
    std::string extraConfig;
    DWORD motdTimeout = 120000;
    DWORD versionTimeout = 120000;
    DWORD patchTimeout = 120000;
    DWORD patchDescriptionTimeout = 120000;
    std::string patchDescriptionExe;
    std::string patchTypes;
    bool debug = false;

    void setPatchFolder(const char* folder);
    const std::string& patchFolder();
    void readDefaultDownloadHost(char (&host)[MAX_PATH]) const;
    BOOL setCustomResourceDll(const char* name);
    BOOL setLanguageDll(const char* name);
    std::array<HMODULE, 3> resourceModules() const noexcept;

private:
    HMODULE customResourceDll_ = nullptr;
    HMODULE languageDll_ = nullptr;
    std::string patchFolder_;
};

UpdaterState& updaterState() noexcept;
void assignConfigString(std::string& destination, const char* value);

struct alignas(DWORD) ProxyTheme {
    COLORREF dialogText = 0;
    COLORREF dialogBackground = 0;
    HBRUSH dialogBrush = nullptr;
    COLORREF controlText = 0;
    COLORREF controlBackground = 0;
    HBRUSH controlBrush = nullptr;
    COLORREF palette[73]{};
    COLORREF inverseSelection = 0;
    BYTE customColors = 0;

    ProxyTheme() = default;
    ProxyTheme(const ProxyTheme&) = delete;
    ProxyTheme& operator=(const ProxyTheme&) = delete;
    ~ProxyTheme();
};

void load_proxy_theme(ProxyTheme&, const UpdaterState&, UINT bitmapId, UINT colorStringId);
bool uses_owner_draw_10007a10(const ProxyTheme&);
int* __cdecl crt_errno_1004ccf7();

namespace message_dialog {
std::string loadUpdaterText(const UpdaterState& state, UINT id);
}

// The address is borrowed until the next load or write.
const std::string& readProxyAddress(bool reload = false);
bool writeProxyAddress(const std::string& address);

bool browseFromSierraUp(std::string_view url);

} // namespace sierra_pt

extern "C" {
void __cdecl SP_AddDirectoryServer(const char* server);
bool __cdecl SP_BrowseToWebPage(const char* url);
bool __cdecl SP_CheckMessageOfTheDay(bool showProgress);
void __cdecl SP_ClearDirectoryServers();
// Use a writable buffer and a positive capacity, including the terminator.
int __cdecl SP_GetPatchFile(char* destination, int capacity);
int __cdecl SP_GetPatchVersion(char* destination, int capacity);
bool __cdecl SP_SelectOptionalPatch();
void __cdecl SP_SetCurrentVersion(const char* version);
BOOL __cdecl SP_SetCustomResourceDll(const char* name);
void __cdecl SP_SetDebug(int enabled);
void __cdecl SP_SetDisplayName(const char* name);
void __cdecl SP_SetDownloadDlgHelpCallback(sierra_pt::HelpCallback callback);
// The export definition must also map SP_SetExtraConfig (@17) to this body (@18).
void __cdecl SP_SetLanguage(const char* config);
BOOL __cdecl SP_SetLanguageDll(const char* name);
void __cdecl SP_SetMotdTimeout(DWORD milliseconds);
void __cdecl SP_SetOptionalPatchDlgHelpCallback(sierra_pt::HelpCallback callback);
void __cdecl SP_SetParentWindow(HWND window);
void __cdecl SP_SetPatchDescriptionExe(const char* name);
void __cdecl SP_SetPatchDescriptionTimeout(DWORD milliseconds);
void __cdecl SP_SetPatchFolder(const char* folder);
void __cdecl SP_SetPatchTimeout(DWORD milliseconds);
void __cdecl SP_SetPatchTypes(const char* types);
void __cdecl SP_SetProductName(const char* name);
void __cdecl SP_SetProxyDlgHelpCallback(sierra_pt::HelpCallback callback);
void __cdecl SP_SetSelectDlgHelpCallback(sierra_pt::HelpCallback callback);
void __cdecl SP_SetVersionTimeout(DWORD milliseconds);
void __cdecl SP_SetVisitHostDlgHelpCallback(sierra_pt::HelpCallback callback);
}
