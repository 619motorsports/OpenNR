#include "../platform/msvc_alias.h"
#include "paintkit_script_vm.h"

#include <cstdlib>
#include <cstring>
#include <forward_list>
#include <map>
#include <memory>
#include <new>
#include <utility>
#include <vector>
#include <windows.h>

namespace nr2003::paintkit::script {
namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;

constexpr Word resourceLoaded = 0x15;
constexpr Word resourceUnloaded = 0x16;
constexpr Word scriptType = 0x50524353; // SCRP
constexpr Word eventType = 0x544e5645; // EVNT
constexpr Word variableType = 0x49524156; // VARI
constexpr Word executeScript = 0x9c41;
constexpr Word memoryBase = 0x9c42;
constexpr Word frameOffset = 0x9c43;
constexpr Word stackOffset = 0x9c44;
constexpr Word firstStringMessage = 0x9ca5;
constexpr Word lastStringMessage = 0x9cab;

constexpr Count defaultStackBytes = 2000;
constexpr Count defaultMemoryBytes = 6000;

class Subscriber {
public:
    // MSVC Win32 emits the deleting destructor in the first slot.
    virtual ~Subscriber() = default;
    virtual const char* __thiscall name() noexcept = 0;
    virtual Count __thiscall receive(Message*, Word* result) = 0;
    virtual bool __thiscall initialize(Host*) = 0;
    virtual void __thiscall uninitialize() = 0;
};

// The shared StringPool declaration only needs slot +0x10. Read other
// Play50 slots by offset without changing that declaration.
using Borrow = const Byte* (__thiscall*)(Host*, Word id, Word type);
using Release = Count (__thiscall*)(Host*, Word id, Word type);
using ChangeSubscription = Count (__thiscall*)(Host*, Subscriber*, Word first, Word last);

template<class Slot, std::size_t offset>
Slot hostSlot(Host* host) noexcept {
    NR_ASSERT_LAYOUT_32((sizeof(Slot) == sizeof(Word)), "");
    Slot slot;
    const auto address = reinterpret_cast<std::uintptr_t>(host->vtable) + offset;
    std::memcpy(&slot, reinterpret_cast<const void*>(address), sizeof(slot));
    return slot;
}

const Byte* borrow(Host* host, Word id, Word type) {
    return hostSlot<Borrow, 0x00>(host)(host, id, type);
}

void release(Host* host, Word id, Word type) {
    hostSlot<Release, 0x08>(host)(host, id, type);
}

void subscribe(Host* host, Subscriber* self, Word first, Word last = 0) {
    hostSlot<ChangeSubscription, 0x14>(host)(host, self, first, last);
}

void unsubscribe(Host* host, Subscriber* self, Word first, Word last = 0) {
    hostSlot<ChangeSubscription, 0x18>(host)(host, self, first, last);
}

Word send(Host* host, Message& message) {
    return static_cast<Word>(host->vtable->send(host, &message));
}

Word* arguments(Message* message) noexcept {
    return reinterpret_cast<Word*>(message + 1);
}

Word readWord(const Byte* source) noexcept {
    Word value;
    std::memcpy(&value, source, sizeof(value));
    return value;
}

void writeWord(Byte* destination, Word value) noexcept {
    std::memcpy(destination, &value, sizeof(value));
}

template<class T>
T* pointer(Word value) noexcept {
    return reinterpret_cast<T*>(static_cast<std::uintptr_t>(value));
}

class EventProcessor final : public Subscriber {
public:
    const char* __thiscall name() noexcept override { return "EventProcessor"; }
    Count __thiscall receive(Message*, Word* result) override;

    // 0x10007370, 0x100073a0. Loaded event subscriptions are separate.
    bool __thiscall initialize(Host* host) override {
        host_ = host;
        subscribe(host_, this, resourceLoaded);
        subscribe(host_, this, resourceUnloaded);
        return true;
    }

    void __thiscall uninitialize() override {
        unsubscribe(host_, this, resourceLoaded);
        unsubscribe(host_, this, resourceUnloaded);
    }

    void destroyDefinitions() noexcept { definitions_.clear(); }

private:
    struct Binding {
        Word scriptId;
        Word selector;
    };

    struct Definition {
        Word owner;
        std::vector<Word> descriptors;
        std::vector<Binding> bindings;

        Word selectScript(Word selector) const noexcept;
    };

    void load(Word id, Word owner);
    void unload(Word id, Word owner);

    std::map<Word, std::forward_list<Definition>> definitions_;
    Host* host_ = nullptr;
};

// 0x10007140. An empty binding table does not enter the map.
void EventProcessor::load(Word id, Word owner) {
    const Byte* body = borrow(host_, id, eventType);
    if (!body) {
        return;
    }
    const Word descriptorCount = readWord(body + 0x10);
    const Byte* descriptors = body + 0x14;
    const Byte* bindings = descriptors + descriptorCount * sizeof(Word);
    const Word bindingCount = readWord(bindings);
    bindings += sizeof(Word);
    if (bindingCount != 0) {
        Definition definition{owner, {}, {}};
        definition.descriptors.reserve(descriptorCount);
        for (Word index = 0; index < descriptorCount; ++index, descriptors += sizeof(Word)) {
            definition.descriptors.push_back(readWord(descriptors));
        }
        definition.bindings.reserve(bindingCount);
        for (Word index = 0; index < bindingCount; ++index, bindings += 2 * sizeof(Word)) {
            definition.bindings.push_back({readWord(bindings), readWord(bindings + sizeof(Word))});
        }
        auto [entry, first] = definitions_.try_emplace(id);
        entry->second.push_front(std::move(definition));
        if (first) {
            subscribe(host_, this, id);
        }
    }
    release(host_, id, eventType);
}

// 0x1000708d. Remove all definitions for the owner, not just the newest.
void EventProcessor::unload(Word id, Word owner) {
    const auto entry = definitions_.find(id);
    if (entry == definitions_.end()) {
        return;
    }
    auto& definitions = entry->second;
    definitions.remove_if([owner](const Definition& definition) { return definition.owner == owner; });
    if (definitions.empty()) {
        unsubscribe(host_, this, id);
        definitions_.erase(entry);
    }
}

// 0x10006f47. A match stops the scan even if its script ID is zero.
Word EventProcessor::Definition::selectScript(Word selector) const noexcept {
    Word fallback = 0;
    for (const auto& binding : bindings) {
        if (binding.selector == selector) {
            return binding.scriptId != 0 ? binding.scriptId : fallback;
        }
        if (binding.selector == 0) {
            fallback = binding.scriptId;
        }
    }
    return fallback;
}

Count __thiscall EventProcessor::receive(Message* message, Word* result) {
    if (message->id == resourceLoaded || message->id == resourceUnloaded) {
        const Word* args = arguments(message);
        if (args[1] == eventType) {
            if (message->id == resourceLoaded) {
                load(args[0], args[2]);
            } else {
                unload(args[0], args[2]);
            }
        }
        return 0;
    }

    const auto entry = definitions_.find(message->id);
    if (entry == definitions_.end()) {
        return 0;
    }
    const Definition& definition = entry->second.front();
    Word* args = arguments(message);
    const Word scriptId = definition.descriptors.empty()
        ? definition.bindings.front().scriptId : definition.selectScript(args[0]);
    if (scriptId == 0) {
        return 0;
    }

    // 0x10006fd0. Query the memory base for each marked nonzero argument.
    for (std::size_t index = definition.descriptors.size(); index != 0;) {
        --index;
        if ((definition.descriptors[index] & 0x40) != 0 && args[index] != 0) {
            Message request{sizeof(Message), memoryBase, 0};
            args[index] -= send(host_, request);
        }
    }
    struct {
        Message message;
        Word scriptId;
        Message* original;
    } request{{0x14, executeScript, 2}, scriptId, message};
    *result = send(host_, request.message);
    return 1;
}

} // namespace

struct BackingMemory {
    std::unique_ptr<Byte[]> bytes;
    Count capacity;
};

NR_ASSERT_LAYOUT_32((sizeof(BackingMemory) == 8), "");

class ScriptEngine final : public Subscriber {
public:
    ScriptEngine();
    ~ScriptEngine() override;
    const char* __thiscall name() noexcept override { return "ScriptEngine"; }
    Count __thiscall receive(Message*, Word* result) override;
    bool __thiscall initialize(Host*) override;
    void __thiscall uninitialize() override;

private:
    friend struct VmContext;

    void setupMemory(Count memoryBytes, Count stackBytes);
    Count notifyVariables(Message* message);
    Word execute(Word scriptId, Message* inputs);
    void executeResource(Word scriptId, Count argumentCount);

    std::unique_ptr<BackingMemory> memory_; // Native +0x04
    StringPool strings_;                   // Native +0x08
    // Stock leaves the first caller frame and script ID unspecified.
    Count frameBase_ = 0;
    Count stackPointer_;
    Word currentScript_ = 0;
    Count stackBytes_;
    Count reserved_ = 0;
    Word depth_;
    Host* host_ = nullptr;
    EventProcessor events_;                // Native +0x1f6c; modern map storage
};

VmContext::Byte* VmContext::memoryBase() const noexcept { return memory->bytes.get(); }
Count& VmContext::stackOffset() noexcept { return engine->stackPointer_; }
Count VmContext::frameOffset() const noexcept { return engine->frameBase_; }
StringPool& VmContext::strings() noexcept { return engine->strings_; }

void VmContext::executeNested(Word id, Count argc) { engine->executeResource(id, argc); }
VmContext::Word VmContext::sendMessage(Message& message) { return send(engine->host_, message); }

ScriptEngine::ScriptEngine() {
    setupMemory(defaultMemoryBytes, defaultStackBytes);
}

// 0x10006820. This is not the host's unregistration call.
ScriptEngine::~ScriptEngine() {
    memory_.reset();
    events_.destroyDefinitions();
    for (StringEntry* entry : strings_.slots) {
        if (entry) {
            std::free(entry->data);
            std::free(entry);
        }
    }
}

// 0x10006780 and 0x10001980. Replace the bytes without resetting string slots.
void ScriptEngine::setupMemory(Count memoryBytes, Count stackBytes) {
    const auto capacity = static_cast<Count>(static_cast<Word>(memoryBytes) + stackBytes);
    memory_.reset();
    memory_.reset(new (std::nothrow) BackingMemory);
    if (memory_) {
        memory_->bytes = std::make_unique<Byte[]>(static_cast<Word>(capacity));
        memory_->capacity = capacity;
    }
    stackBytes_ = stackBytes;
    stackPointer_ = capacity;
    depth_ = 0;
}

// 0x10006ab0. Finish registration before asking the host for sizes.
bool __thiscall ScriptEngine::initialize(Host* host) {
    host_ = host;
    strings_.host = host;
    events_.initialize(host);
    subscribe(host_, this, executeScript, stackOffset);
    subscribe(host_, this, firstStringMessage, lastStringMessage);
    subscribe(host_, this, resourceLoaded);
    subscribe(host_, this, resourceUnloaded);

    struct ConfigurationQuery {
        Message message;
        const char* section;
        const char* key;
        Count fallback;
    };
    NR_ASSERT_LAYOUT_32((sizeof(ConfigurationQuery) == 0x18), "");
    ConfigurationQuery stack{{0x18, 0x8930, 3}, "Common", "ScriptStack", defaultStackBytes};
    ConfigurationQuery memory{{0x18, 0x8930, 3}, "Common", "ScriptMem", defaultMemoryBytes};
    Host* const configurationHost = host_;
    const auto stackBytes = static_cast<Count>(send(configurationHost, stack.message));
    const auto memoryBytes = static_cast<Count>(send(configurationHost, memory.message));
    setupMemory(memoryBytes, stackBytes);
    return true;
}

// 0x10006bb0. Leave memory, definitions, and strings for process detach.
void __thiscall ScriptEngine::uninitialize() {
    unsubscribe(host_, this, executeScript, stackOffset);
    unsubscribe(host_, this, firstStringMessage, lastStringMessage);
    unsubscribe(host_, this, resourceLoaded);
    unsubscribe(host_, this, resourceUnloaded);
    events_.uninitialize();
}

Count ScriptEngine::notifyVariables(Message* message) {
    const Word* args = arguments(message);
    if (args[1] != variableType) {
        return 0;
    }
    const bool loading = message->id == resourceLoaded;
    const Byte* record = borrow(host_, args[0], variableType);
    // 0x10006c9b. Load assumes the resource exists; unload checks it.
    if (!loading && !record) {
        return 1;
    }
    if (readWord(record + 4) == 8) {
        const auto count = static_cast<Count>(readWord(record + 8));
        const auto offset = static_cast<Count>(readWord(record + 12));
        for (Count index = 0; index < count; ++index) {
            Byte* cell = memory_->bytes.get() + offset + index * sizeof(Word);
            StringHandle handle = readWord(cell);
            if (loading) {
                if (handle == 0) {
                    writeWord(cell, strings_.create(nullptr));
                } else {
                    strings_.retainOrMaterialize(handle);
                }
            } else if (handle != 0) {
                strings_.release(&handle);
                if (handle == 0) {
                    writeWord(cell, handle);
                }
            }
        }
    }
    release(host_, args[0], variableType);
    return 0;
}

// 0x10006c10. The handled flag is separate from the result word.
Count __thiscall ScriptEngine::receive(Message* message, Word* result) {
    const Word* args = arguments(message);
    switch (message->id) {
    case resourceLoaded:
    case resourceUnloaded:
        return notifyVariables(message);
    case executeScript:
        *result = execute(args[0], pointer<Message>(args[1]));
        return 1;
    case memoryBase:
        *result = reinterpret_cast<std::uintptr_t>(memory_->bytes.get());
        return 1;
    case frameOffset:
        *result = static_cast<Word>(frameBase_);
        return 1;
    case stackOffset:
        *result = static_cast<Word>(stackPointer_);
        return 1;
    case 0x9ca5:
        *result = reinterpret_cast<std::uintptr_t>(strings_.data(args[0]));
        return 1;
    case 0x9ca6:
        *result = static_cast<Word>(strings_.resize(pointer<StringHandle>(args[0]), static_cast<Count>(args[1])));
        return 1;
    case 0x9ca7:
        *result = static_cast<Word>(strings_.length(args[0]));
        return 1;
    case 0x9ca8:
        *result = strings_.create(pointer<const WideUnit>(args[0]));
        return 1;
    case 0x9ca9:
        *result = strings_.retainOrMaterialize(args[0]);
        return 1;
    case 0x9caa:
        strings_.release(pointer<StringHandle>(args[0]));
        return 1;
    case 0x9cab:
        *result = static_cast<Word>(strings_.replaceFromUtf8(pointer<StringHandle>(args[0]),
            pointer<const Byte>(args[1]), static_cast<Count>(args[2])));
        return 1;
    default:
        return 0;
    }
}

// 0x100069e0. The return slot is read even if SCRP lookup failed.
Word ScriptEngine::execute(Word scriptId, Message* inputs) {
    ++depth_;
    const Word* inputWords = arguments(inputs);
    for (Word index = 0; index < inputs->argumentCount; ++index) {
        stackPointer_ -= 4;
        writeWord(memory_->bytes.get() + stackPointer_, inputWords[index]);
    }
    executeResource(scriptId, static_cast<Count>(inputs->argumentCount));
    const Word result = readWord(memory_->bytes.get() + stackPointer_ - 4);
    stackPointer_ = static_cast<Count>(static_cast<Word>(stackPointer_) + 4 * inputs->argumentCount);
    if (depth_ == 1) {
        Message completion{sizeof(Message), 0x9caf, 0};
        send(host_, completion);
    }
    --depth_;
    return result;
}

// 0x100068d0. Install the callee frame, then restore the caller before release.
void ScriptEngine::executeResource(Word scriptId, Count argumentCount) {
    const Byte* resource = borrow(host_, scriptId, scriptType);
    if (!resource) {
        return;
    }
    VmContext context{resource + 0x10, static_cast<Count>(readWord(resource) - 0x0c), 0,
        this, memory_.get(), static_cast<Count>(readWord(resource + 8)),
        static_cast<Count>(readWord(resource + 12)), {}};
    const Count callerFrame = frameBase_;
    const Count callerStack = stackPointer_;
    const Word callerScript = currentScript_;
    currentScript_ = scriptId;
    Word adjustedStack = static_cast<Word>(callerStack);
    if (argumentCount != -1) {
        adjustedStack += 4 * static_cast<Word>(argumentCount) - context.expectedArgBytes;
    }
    frameBase_ = static_cast<Count>(adjustedStack + context.expectedArgBytes);
    stackPointer_ = static_cast<Count>(static_cast<Word>(frameBase_) - context.localsAndArgsBytes);
    const auto localEnd = static_cast<Count>(static_cast<Word>(frameBase_) - context.expectedArgBytes);
    if (stackPointer_ < localEnd && stackPointer_ >= 0 && localEnd <= memory_->capacity) {
        std::memset(memory_->bytes.get() + stackPointer_, 0, localEnd - stackPointer_);
    }
    const Word result = context.run();
    frameBase_ = callerFrame;
    stackPointer_ = callerStack;
    currentScript_ = callerScript;
    writeWord(memory_->bytes.get() + callerStack - 4, result);
    release(host_, scriptId, scriptType);
}

namespace {
ScriptEngine* singleton;
}

} // namespace nr2003::paintkit::script

using namespace nr2003::paintkit::script;

// 0x100018f0. The current CRT supplies the PE wrapper.
extern "C" BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH && !singleton) {
        singleton = new (std::nothrow) ScriptEngine;
    } else if (reason == DLL_PROCESS_DETACH) {
        delete singleton;
        singleton = nullptr;
    }
    return TRUE;
}

// 0x100018c0, ordinal 1
extern "C" void __cdecl DeInitSubscriber() {
    if (singleton) {
        singleton->uninitialize();
    }
}

// 0x100018d0, ordinal 2
extern "C" const char* __cdecl GetName() noexcept {
    return singleton ? singleton->name() : "ScriptExec failed";
}

// 0x100018a0, ordinal 3. The caller reads AL.
extern "C" bool __stdcall InitSubscriber(Host* host) {
    return singleton && singleton->initialize(host);
}
