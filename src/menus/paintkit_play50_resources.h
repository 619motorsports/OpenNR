#pragma once
#include "../platform/msvc_alias.h"

#include "paintkit_play50_dispatch.h"

#include <memory>

namespace nr2003::paintkit::play50 {

struct ResourceReaderVtable {
    const std::byte* (__thiscall* read)(ResourceReader*, Word first, Word end);
    void (__thiscall* releaseRange)(ResourceReader*, Word first, Word end);
    Word (__thiscall* size)(ResourceReader*);
    Word (__thiscall* segmented)(ResourceReader*);
    ResourceReader* (__thiscall* destroy)(ResourceReader*, Word flags);
};

struct ResourceReader {
    const ResourceReaderVtable* vtable;
};

NR_ASSERT_LAYOUT_32((sizeof(ResourceReaderVtable) == 0x14 &&
              offsetof(ResourceReaderVtable, destroy) == 0x10 &&
              sizeof(ResourceReader) == 4), "");

// The application owns the catalog separately from PlayView and its window.
class DispatchOwner {
public:
    DispatchOwner();
    ~DispatchOwner();
    DispatchOwner(const DispatchOwner&) = delete;
    DispatchOwner& operator=(const DispatchOwner&) = delete;

    Dispatch* dispatch() noexcept;
    bool initializeResourceSubscriber(Dispatch* parent = nullptr);
    void uninitializeResourceSubscriber();

    // The caller resolves [Libs] to a path and supplies the archive's numeric ID.
    using LibraryPathResolver = const char* (*)(void*, Word);
    bool hasLibrary(Word libraryId) const;
    Word mountLibrary(Word libraryId, const char* path, Word options);
    bool unmountLibrary(Word libraryId);
    void clearLibraries();
    bool setLibrariesEnabled(Word libraryId, bool enabled, LibraryPathResolver resolve = nullptr,
                             void* context = nullptr);
    void scheduleResourceRead(Word budgetMilliseconds);
    void retireSubcatalogRange(const std::byte* token);

private:
    struct State;
    std::unique_ptr<State> state_;
};

} // namespace nr2003::paintkit::play50
