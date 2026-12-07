#include "../platform/msvc_alias.h"
#include "paintkit_play50_dispatch.h"

#include <exception>
#include <functional>
#include <map>
#include <new>
#include <string>
#include <string_view>
#include <windows.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error Play50 plugins require the 32-bit Windows Microsoft C++ ABI.
#endif

namespace nr2003::paintkit::play50 {

namespace {

constexpr Word attachPlugin = 0xabe0;
constexpr Word loadPlugin = 0xabe1;
constexpr Word unloadPluginGroup = 0xabe2;
constexpr Word unloadAllPlugins = 0xabe3;
constexpr char emptyName[] = "";

// 0x1002452c: the wrapper owns the Win32 module reference.
class ModuleSubscriber final : public Subscriber {
public:
    ~ModuleSubscriber() override { // 0x10006de0, 0x10006e00
        if (module) {
            FreeLibrary(module);
        }
    }

    bool resolveExports() {
        init_ = reinterpret_cast<Init>(GetProcAddress(module, "InitSubscriber"));
        deinit_ = reinterpret_cast<Deinit>(GetProcAddress(module, "DeInitSubscriber"));
        name_ = reinterpret_cast<GetName>(GetProcAddress(module, "GetName"));
        return init_ && deinit_;
    }

    const char* __thiscall name() override { // 0x10006dd0
        return name_ ? name_() : emptyName;
    }

    std::int32_t __thiscall receive(Packet*, Word*) override { // 0x10006d90
        return 0;
    }

    bool __thiscall initialize(Dispatch* parent) override { // 0x10006da0
        return init_ && deinit_ && init_(parent);
    }

    void __thiscall uninitialize() override { // 0x10006dc0
        if (deinit_) {
            deinit_();
        }
    }

    HMODULE module = nullptr;

private:
    using Init = bool (__stdcall*)(Dispatch*);
    using Deinit = void (__cdecl*)();
    using GetName = const char* (__cdecl*)();

    Init init_ = nullptr;
    Deinit deinit_ = nullptr;
    GetName name_ = nullptr;
};

NR_ASSERT_LAYOUT_32((sizeof(ModuleSubscriber) == 0x14), "");

class PluginLoader final : public Subscriber {
public:
    const char* __thiscall name() override { return emptyName; }
    std::int32_t __thiscall receive(Packet*, Word* result) override;

    bool __thiscall initialize(Dispatch* parent) override { // 0x100066a0
        parent_ = parent;
        parent_->vtable->subscribe(parent_, this, attachPlugin, unloadAllPlugins);
        return true;
    }

    void __thiscall uninitialize() override { // 0x100066c0
        unloadAll();
        parent_->vtable->unsubscribe(parent_, this, attachPlugin, unloadAllPlugins);
    }

private:
    bool attach(Subscriber* subscriber, const char* group);
    bool load(const char* path, const char* group);
    void unloadGroup(const char* group);
    void unloadAll();

    Dispatch* parent_ = nullptr;
    // The native destructor erases keys only. Uninitialization destroys children.
    std::multimap<std::string, Subscriber*, std::less<>> children_;
};

bool PluginLoader::attach(Subscriber* subscriber, const char* group) { // 0x10006b50
    if (!subscriber->initialize(parent_)) {
        return false;
    }
    children_.emplace(group, subscriber);
    return true;
}

bool PluginLoader::load(const char* path, const char* group) { // 0x10006ce0
    auto* subscriber = new (std::nothrow) ModuleSubscriber;
    const HMODULE module = LoadLibraryA(path);
    if (!subscriber) {
        // Stock faults at the module store after the load call.
        std::terminate();
    }
    subscriber->module = module;
    if (!module) {
        static_cast<void>(GetLastError());
    } else if (subscriber->resolveExports() && attach(subscriber, group)) {
        return true;
    }
    delete subscriber;
    return false;
}

void PluginLoader::unloadGroup(const char* group) { // 0x10006e20
    const auto [first, last] = children_.equal_range(std::string_view(group));
    for (auto it = first; it != last; ++it) {
        if (it->second) {
            it->second->uninitialize();
            delete it->second;
        }
    }
    const auto [eraseFirst, eraseLast] = children_.equal_range(std::string_view(group));
    children_.erase(eraseFirst, eraseLast);
}

void PluginLoader::unloadAll() { // 0x10007010
    for (auto it = children_.begin(); it != children_.end(); ++it) {
        auto* subscriber = it->second;
        subscriber->uninitialize();
        delete subscriber;
    }
    children_.clear();
}

std::int32_t __thiscall PluginLoader::receive(Packet* packet, Word* result) { // 0x10007120
    const auto* words = reinterpret_cast<const Word*>(packet + 1);
    switch (packet->id) {
    case attachPlugin:
        *result = attach(reinterpret_cast<Subscriber*>(words[0]),
                         reinterpret_cast<const char*>(words[1]));
        break;
    case loadPlugin:
        *result = load(reinterpret_cast<const char*>(words[0]),
                       reinterpret_cast<const char*>(words[1]));
        break;
    case unloadPluginGroup:
        unloadGroup(reinterpret_cast<const char*>(words[0]));
        break;
    case unloadAllPlugins:
        unloadAll();
        break;
    }
    return 1;
}

} // namespace

Subscriber* createPluginLoader() {
    return new PluginLoader;
}

bool initializePluginLoader(Subscriber* loader, Dispatch* parent) {
    return static_cast<PluginLoader*>(loader)->initialize(parent);
}

void uninitializePluginLoader(Subscriber* loader) {
    static_cast<PluginLoader*>(loader)->uninitialize();
}

void destroyPluginLoader(Subscriber* loader) {
    delete static_cast<PluginLoader*>(loader);
}

} // namespace nr2003::paintkit::play50
