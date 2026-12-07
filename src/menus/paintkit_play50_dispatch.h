#pragma once
#include "../platform/msvc_alias.h"

#include "paintkit_play50_router.h"

#include <cstddef>

namespace nr2003::paintkit::play50 {

using Word = std::uint32_t;

struct Dispatch;
struct ResourceReader;

class Subscriber {
public:
    virtual ~Subscriber() = default;
    virtual const char* __thiscall name() = 0;
    virtual std::int32_t __thiscall receive(Packet*, Word* result) = 0;
    virtual bool __thiscall initialize(Dispatch*) = 0;
    virtual void __thiscall uninitialize() = 0;
};

struct DispatchVtable {
    const std::byte* (__thiscall* borrow)(Dispatch*, Word id, Word type);
    ResourceReader* (__thiscall* openReader)(Dispatch*, Word id, Word type);
    Word (__thiscall* release)(Dispatch*, Word id, Word type);
    Word (__thiscall* reserved0c)(Dispatch*, Word, Word);
    Word (__thiscall* send)(Dispatch*, Packet*);
    std::int32_t (__thiscall* subscribe)(Dispatch*, Subscriber*, Word first, Word last);
    std::int32_t (__thiscall* unsubscribe)(Dispatch*, Subscriber*, Word first, Word last);
    void (__thiscall* forget)(Dispatch*, Subscriber*);
    Word (__thiscall* resourceSize)(Dispatch*, Word id, Word type);
};

struct Dispatch {
    const DispatchVtable* vtable;
};

NR_ASSERT_LAYOUT_32((sizeof(void*) == sizeof(Word)), "");
NR_ASSERT_LAYOUT_32((sizeof(Subscriber) == 4 && offsetof(Dispatch, vtable) == 0), "");
NR_ASSERT_LAYOUT_32((offsetof(DispatchVtable, send) == 0x10 &&
              offsetof(DispatchVtable, subscribe) == 0x14 &&
              offsetof(DispatchVtable, unsubscribe) == 0x18 &&
              offsetof(DispatchVtable, resourceSize) == 0x20), "");

Subscriber* createPluginLoader();
bool initializePluginLoader(Subscriber* loader, Dispatch* parent);
void uninitializePluginLoader(Subscriber* loader);
void destroyPluginLoader(Subscriber* loader);

} // namespace nr2003::paintkit::play50
