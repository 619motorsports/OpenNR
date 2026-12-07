#include "../platform/msvc_alias.h"
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <windows.h>

namespace {

using Byte = std::uint8_t;
using WideUnit = std::uint16_t;
using Word = std::uintptr_t;
using Count = std::int32_t;
using StringHandle = Word;

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "Paintkit uses the Win32 x86 ABI");

struct Message {
    std::uint32_t size;
    std::uint32_t id;
    std::uint32_t argumentCount;
};

template<std::size_t N>
struct Packet {
    Message message;
    Word arguments[N];
};

NR_ASSERT_LAYOUT_32((sizeof(Message) == 0x0c), "");
NR_ASSERT_LAYOUT_32((sizeof(Packet<1>) == 0x10), "");
NR_ASSERT_LAYOUT_32((sizeof(Packet<2>) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(Packet<3>) == 0x18), "");

class Subscriber;
struct MessageBus;

// play50.dll 100244CC: +10 dispatches; +14 and +18 change subscriptions.
struct MessageBusVtable {
    Word unused[4];
    Count (__thiscall* dispatch)(MessageBus*, Message*);
    Count (__thiscall* subscribe)(MessageBus*, Subscriber*, std::uint32_t, std::uint32_t);
    Count (__thiscall* unsubscribe)(MessageBus*, Subscriber*, std::uint32_t, std::uint32_t);
};

struct MessageBus {
    const MessageBusVtable* vtable;
};

NR_ASSERT_LAYOUT_32((offsetof(MessageBusVtable, dispatch) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(MessageBusVtable, subscribe) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(MessageBusVtable, unsubscribe) == 0x18), "");

enum MessageId : std::uint32_t {
    StringData = 0x9ca5,
    ResizeString = 0x9ca6,
    StringLength = 0x9ca7,
    StringToEscapedString = 0x9d6c,
    EscapedStringToString,
    WideToUtf8Buffer,
    Utf8ToWideBuffer,
    EscapeBuffer,
    UnescapeBuffer,
    StringToEscapedBuffer,
    EscapedBufferToString,
    StringToUtf8Buffer,
    Utf8BufferToString,
};

// 100050B0: MSVC's deleting destructor is first, followed by these four methods.
class Subscriber {
public:
    virtual ~Subscriber() = default;
    virtual char* __thiscall name() noexcept = 0;
    virtual Count __thiscall receive(const Message*, Count*) noexcept = 0;
    virtual bool __thiscall initialize(MessageBus*) noexcept = 0;
    virtual void __thiscall uninitialize() noexcept {}

protected:
    MessageBus* bus_ = nullptr;
};

// 100011C0 -> 100013D0. An unpaired surrogate is encoded as one 16-bit unit.
Count wideToUtf8(const WideUnit* source, Count length, Byte* destination) noexcept {
    constexpr Byte lead[] = {0, 0, 0xc0, 0xe0, 0xf0};
    Count written = 0;
    for (Count i = 0; i < length;) {
        std::uint32_t value = source[i++];
        if (value >= 0xd800 && value <= 0xdbff && i < length) {
            const std::uint32_t low = source[i];
            if (low >= 0xdc00 && low <= 0xdfff) {
                value = 0x10000 + ((value - 0xd800) << 10) + (low - 0xdc00);
                ++i;
            }
        }
        const Count width = value < 0x80 ? 1 : value < 0x800 ? 2 : value < 0x10000 ? 3 : 4;
        if (destination) {
            for (Count j = width - 1; j > 0; --j) {
                destination[written + j] = static_cast<Byte>(0x80 | (value & 0x3f));
                value >>= 6;
            }
            destination[written] = static_cast<Byte>(value | lead[width]);
        }
        written += width;
    }
    return written;
}

// 10001000 -> 100012D0. The old decoder accepts up to six bytes,
// does not check continuation bytes, and emits one wide unit per complete sequence.
Count utf8ToWide(const Byte* source, Count length, WideUnit* destination) noexcept {
    constexpr std::uint32_t offsets[] = {
        0, 0x3080, 0xe2080, 0x03c82080, 0xfa082080, 0x82082080,
    };
    Count written = 0;
    for (Count i = 0; i < length;) {
        const Byte first = source[i++];
        const Count trailing = first < 0xc0 ? 0 : first < 0xe0 ? 1 : first < 0xf0 ? 2 :
                               first < 0xf8 ? 3 : first < 0xfc ? 4 : 5;
        if (trailing > length - i) {
            break;
        }
        if (destination) {
            std::uint32_t value = first;
            for (Count end = i + trailing; i < end; ++i) {
                value = (value << 6) + source[i];
            }
            value -= offsets[trailing];
            destination[written] = static_cast<WideUnit>(value <= 0xffff ? value : 0xfffd);
        } else {
            i += trailing;
        }
        ++written;
    }
    return written;
}

// 10001030, 10001130 and 10006158.
const char* escapeCode(Byte value) noexcept {
    switch (value) {
    case '\\': return "5c";
    case '/':  return "2f";
    case ':':  return "3a";
    case '*':  return "2a";
    case '"':  return "22";
    case '<':  return "3c";
    case '>':  return "3e";
    case '|':  return "7c";
    case '%':  return "25";
    case 0:
    case '?':  return "3f";
    default:   return nullptr;
    }
}

Count escapeBytes(const Byte* source, Count length, Byte* destination) noexcept {
    Count written = 0;
    for (Count i = 0; i < length; ++i) {
        const Byte value = source[i];
        if (const char* code = escapeCode(value)) {
            if (destination) {
                destination[written] = '%';
                destination[written + 1] = static_cast<Byte>(code[0]);
                destination[written + 2] = static_cast<Byte>(code[1]);
            }
            written += 3;
        } else {
            if (destination) {
                destination[written] = value;
            }
            ++written;
        }
    }
    return written;
}

// 100011F0 reads the second digit twice. Only its 0x3232 case can match.
Count unescapeBytes(const Byte* source, Count length, Byte* destination) noexcept {
    Count written = 0;
    for (Count i = 0; i < length; ++i) {
        Byte value = source[i];
        if (value == '%') {
            if (length - i < 3) {
                break;
            }
            i += 2;
            value = source[i] == '2' ? '"' : '?';
        }
        if (destination) {
            destination[written] = value;
        }
        ++written;
    }
    return written;
}

// 10001E7B/10001E70 used the old static CRT's new/delete. Use this DLL's CRT.
std::unique_ptr<Byte[]> allocateBytes(std::size_t size) noexcept {
    return std::unique_ptr<Byte[]>(new (std::nothrow) Byte[size]);
}

char moduleName[] = "Unicode Support module";
char initFailed[] = "UnicodeSupport init failed";

class ConvertSubscriber final : public Subscriber {
public:
    // 10001E00
    char* __thiscall name() noexcept override { return moduleName; }

    // 10001CF0
    bool __thiscall initialize(MessageBus* bus) noexcept override {
        if (!bus) {
            return false;
        }
        bus_ = bus;
        bus_->vtable->subscribe(bus_, this, StringToEscapedString, Utf8BufferToString);
        return true;
    }

    // 10001D20
    void __thiscall uninitialize() noexcept override {
        bus_->vtable->unsubscribe(bus_, this, StringToEscapedString, Utf8BufferToString);
    }

    // 10001530, with case targets in the jump table at 10001CC4.
    Count __thiscall receive(const Message* message, Count* result) noexcept override;

private:
    struct StringView {
        WideUnit* data;
        Count length;
    };

    WideUnit* stringData(StringHandle string) const noexcept {
        Packet<1> request{{sizeof(request), StringData, 1}, {string}};
        return reinterpret_cast<WideUnit*>(static_cast<Word>(
            bus_->vtable->dispatch(bus_, &request.message)));
    }

    StringView stringView(StringHandle string) const noexcept {
        WideUnit* const data = stringData(string);
        Packet<1> request{{sizeof(request), StringLength, 1}, {string}};
        return {data, bus_->vtable->dispatch(bus_, &request.message)};
    }

    bool resizeString(StringHandle* string, Count length) const noexcept {
        Packet<2> request{{sizeof(request), ResizeString, 2},
                          {reinterpret_cast<Word>(string), static_cast<Word>(length)}};
        return bus_->vtable->dispatch(bus_, &request.message) == length;
    }
};

NR_ASSERT_LAYOUT_32((sizeof(ConvertSubscriber) == 8), "");

Count __thiscall ConvertSubscriber::receive(const Message* message, Count* result) noexcept {
    switch (message->id) {
    case StringToEscapedString: { // 1000155B
        const auto& args = reinterpret_cast<const Packet<2>*>(message)->arguments;
        const StringView source = stringView(args[0]);
        if (!source.length) {
            break;
        }
        const Count utf8Length = wideToUtf8(source.data, source.length, nullptr);
        const auto utf8 = allocateBytes(static_cast<Word>(utf8Length) + 1);
        wideToUtf8(source.data, source.length, utf8.get());
        const Count length = escapeBytes(utf8.get(), utf8Length, nullptr);
        *result = length;
        if (auto* output = reinterpret_cast<StringHandle*>(args[1])) {
            const auto escaped = allocateBytes(static_cast<Word>(length) + 1);
            escapeBytes(utf8.get(), utf8Length, escaped.get());
            if (resizeString(output, length)) {
                auto* const data = stringData(*output);
                for (Count i = 0; i < length; ++i) {
                    data[i] = static_cast<WideUnit>(static_cast<std::int8_t>(escaped[i]));
                }
            }
        }
        break;
    }
    case EscapedStringToString: { // 10001702
        const auto& args = reinterpret_cast<const Packet<2>*>(message)->arguments;
        const StringView source = stringView(args[0]);
        if (!source.length) {
            break;
        }
        auto narrow = allocateBytes(static_cast<Word>(source.length));
        for (Count i = 0; i < source.length; ++i) {
            narrow[i] = static_cast<Byte>(source.data[i]);
        }
        const Count utf8Length = unescapeBytes(narrow.get(), source.length, nullptr);
        const auto utf8 = allocateBytes(static_cast<Word>(utf8Length) + 1);
        unescapeBytes(narrow.get(), source.length, utf8.get());
        narrow.reset();
        const Count length = utf8ToWide(utf8.get(), utf8Length, nullptr);
        *result = length;
        if (auto* output = reinterpret_cast<StringHandle*>(args[1]); output && resizeString(output, length)) {
            utf8ToWide(utf8.get(), utf8Length, stringData(*output));
        }
        break;
    }
    case WideToUtf8Buffer: // 10001886
    case Utf8ToWideBuffer: // 100018C5
    case EscapeBuffer:    // 10001904
    case UnescapeBuffer: { // 10001943
        const auto& args = reinterpret_cast<const Packet<3>*>(message)->arguments;
        const Count length = static_cast<Count>(args[1]);
        if (!args[0] || !length) {
            break;
        }
        const auto* const bytes = reinterpret_cast<const Byte*>(args[0]);
        auto* const output = reinterpret_cast<Byte*>(args[2]);
        switch (message->id) {
        case WideToUtf8Buffer:
            *result = wideToUtf8(reinterpret_cast<const WideUnit*>(bytes), length, output);
            break;
        case Utf8ToWideBuffer:
            *result = utf8ToWide(bytes, length, reinterpret_cast<WideUnit*>(output));
            break;
        case EscapeBuffer:
            *result = escapeBytes(bytes, length, output);
            break;
        case UnescapeBuffer:
            *result = unescapeBytes(bytes, length, output);
            break;
        }
        break;
    }
    case StringToEscapedBuffer: { // 10001982
        const auto& args = reinterpret_cast<const Packet<2>*>(message)->arguments;
        const StringView source = stringView(args[0]);
        if (!source.length) {
            break;
        }
        const Count utf8Length = wideToUtf8(source.data, source.length, nullptr);
        const auto utf8 = allocateBytes(static_cast<Word>(utf8Length) + 1);
        wideToUtf8(source.data, source.length, utf8.get());
        *result = escapeBytes(utf8.get(), utf8Length, reinterpret_cast<Byte*>(args[1]));
        break;
    }
    case EscapedBufferToString: { // 10001A45
        const auto& args = reinterpret_cast<const Packet<3>*>(message)->arguments;
        const auto* const source = reinterpret_cast<const Byte*>(args[0]);
        const Count count = static_cast<Count>(args[1]);
        if (!source || !count) {
            break;
        }
        const Count utf8Length = unescapeBytes(source, count, nullptr);
        const auto utf8 = allocateBytes(static_cast<Word>(utf8Length) + 1);
        unescapeBytes(source, count, utf8.get());
        const Count length = utf8ToWide(utf8.get(), utf8Length, nullptr);
        *result = length;
        if (auto* output = reinterpret_cast<StringHandle*>(args[2]); output && resizeString(output, length)) {
            utf8ToWide(utf8.get(), utf8Length, stringData(*output));
        }
        break;
    }
    case StringToUtf8Buffer: { // 10001B38
        const auto& args = reinterpret_cast<const Packet<2>*>(message)->arguments;
        const StringView source = stringView(args[0]);
        if (!source.length) {
            break;
        }
        *result = wideToUtf8(source.data, source.length, nullptr);
        if (auto* output = reinterpret_cast<Byte*>(args[1])) {
            wideToUtf8(source.data, source.length, output);
        }
        break;
    }
    case Utf8BufferToString: { // 10001BD5
        const auto& args = reinterpret_cast<const Packet<3>*>(message)->arguments;
        const auto* const source = reinterpret_cast<const Byte*>(args[0]);
        const Count count = static_cast<Count>(args[1]);
        if (!source || !count) {
            break;
        }
        const Count length = utf8ToWide(source, count, nullptr);
        *result = length;
        if (auto* output = reinterpret_cast<StringHandle*>(args[2]); output && resizeString(output, length)) {
            utf8ToWide(source, count, stringData(*output));
        }
        break;
    }
    default:
        return 0;
    }
    return 1;
}

Subscriber* subscriber; // 100064C0

} // namespace

// 10001D90. The current CRT supplies the PE entry wrapper (stock 10001F6B).
extern "C" BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH && !subscriber) {
        subscriber = new (std::nothrow) ConvertSubscriber;
    } else if (reason == DLL_PROCESS_DETACH) {
        delete subscriber;
        subscriber = nullptr;
    }
    return TRUE;
}

// 10001D60. Export by name and ordinal through the module definition file.
extern "C" void __cdecl DeInitSubscriber() noexcept {
    if (subscriber) {
        subscriber->uninitialize();
    }
}

// 10001D70
extern "C" char* __cdecl GetName() noexcept {
    return subscriber ? subscriber->name() : initFailed;
}

// 10001D40. The caller reads AL; this export pops the host pointer from the stack.
extern "C" bool __stdcall InitSubscriber(MessageBus* bus) noexcept {
    return subscriber && subscriber->initialize(bus);
}
