#include "../platform/msvc_alias.h"
#include <windows.h>
#include <mmsystem.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error SoundExt requires the 32-bit Windows Microsoft C++ ABI.
#endif

namespace {

using Word = std::uint32_t;
using Int = std::int32_t;

enum class MessageId : Word {
    SoundProbe = 0x88ee,
    ReadSetting = 0x8930,
    Tick = 0x9d09,
    StartWave = 0x9d0a,
    StopWave = 0x9d0b,
    SetPaused = 0x9d0c,
    QuerySound = 0x9d0d,
    LastSoundMessage = 0x9d10,
    GetWindow = 0xc3b5,
};

struct Message {
    Word size;
    MessageId id;
    Word flags;
};

struct SoundMessage {
    Message header;
    Word first;
    Word second;
};

struct SettingMessage {
    Message header;
    const char* section;
    const char* key;
    Int defaultValue;
};

NR_ASSERT_LAYOUT_32((sizeof(Message) == 0x0c && offsetof(Message, id) == 0x04), "");
NR_ASSERT_LAYOUT_32((sizeof(SoundMessage) == 0x14 && offsetof(SoundMessage, first) == 0x0c), "");
NR_ASSERT_LAYOUT_32((sizeof(SettingMessage) == 0x18 && offsetof(SettingMessage, defaultValue) == 0x14), "");

struct WaveReader;
struct Host;
class SoundSubscriber;

// Play50 range reader: vtable 10024608. The range end is exclusive.
struct WaveReaderVtable {
    const std::byte* (__thiscall* readRange)(WaveReader*, Word begin, Word end); // 1000D470
    void (__thiscall* releaseRange)(WaveReader*, Word begin, Word end);         // 1000D620
    const void* unused08;
    const void* unused0c;
    WaveReader* (__thiscall* destroy)(WaveReader*, Word flags);                 // 1000CA90
};

struct WaveReader {
    const WaveReaderVtable* vtable;
};

// Play50 GetAP returns the host with this vtable at 100244CC.
struct HostVtable {
    const void* unused00;
    WaveReader* (__thiscall* openResource)(Host*, Word id, Word type);            // 10006280
    const void* unused08;
    const void* unused0c;
    Int (__thiscall* send)(Host*, const Message*);                              // 100069E0
    Int (__thiscall* subscribe)(Host*, SoundSubscriber*, MessageId, MessageId); // 10006700
    Int (__thiscall* unsubscribe)(Host*, SoundSubscriber*, MessageId, MessageId); // 100068E0
};

struct Host {
    const HostVtable* vtable;
};

NR_ASSERT_LAYOUT_32((offsetof(WaveReaderVtable, destroy) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(HostVtable, openResource) == 0x04 && offsetof(HostVtable, send) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(HostVtable, subscribe) == 0x14 && offsetof(HostVtable, unsubscribe) == 0x18), "");

struct BufferClock {
    Word samples[2];
    Int sampleRates[2];
    Int active; // 0 idle, 1/2 playing, -1/-2 paused.
    Word startedAt;
    Word updatedAt;
    Word channel;

    explicit BufferClock(Word number) : samples{0, 0}, active(0), channel(number) {} // 10001720

    void reset() {
        active = 0;
        samples[0] = 0;
        samples[1] = 0;
    }

    void update() { // 100010A0
        if (active <= 0) return;
        updatedAt = timeGetTime();
        const auto buffer = active - 1;
        const Int duration = static_cast<Int>(samples[buffer] * 1000u) / sampleRates[buffer];
        if (static_cast<Int>(updatedAt - startedAt) <= duration) return;
        startedAt += duration;
        samples[buffer] = 0;
        active = 3 - active;
        if (samples[active - 1] == 0) active = 0;
    }
};

NR_ASSERT_LAYOUT_32((sizeof(BufferClock) == 0x20), "");

template <typename T>
T load(const std::byte* data, std::size_t offset) {
    T value;
    std::memcpy(&value, data + offset, sizeof(value));
    return value;
}

struct Channel {
    Word waveId;
    Word number = 0;
    Word position;
    Word end;
    WaveReader* reader = nullptr;
    std::int16_t pairCount;
    std::int16_t pairFirst[4];
    std::int16_t pairSecond[4];
    Word speakerCount;
    Int sampleRate;
    BufferClock* clock = nullptr;

    ~Channel() { delete clock; } // 10001790; only DeInit or a stop destroys the reader.

    void configure(Word slot, Word speakers) { // 10001720
        waveId = 0;
        speakerCount = speakers;
        sampleRate = 22050;
        // The stock helper reports success even if this allocation fails.
        clock = new (std::nothrow) BufferClock(slot);
    }

    void stop() { // Inlined at 10001297, 10001379, 100013B5, and 10001575.
        clock->reset();
        waveId = 0;
        if (reader) {
            reader->vtable->destroy(reader, 1);
            reader = nullptr;
        }
    }

    // 10001000 and 10001030 read the compressed WAVE header, not PCM data.
    bool readHeader(const std::byte* data, Word& dataBegin, Word& dataEnd) {
        if (load<Word>(data, 0) != 0x31504441u || load<Word>(data, 8) != 0x20726468u) {
            return false; // "ADP1", "hdr "
        }
        const Word headerSize = load<Word>(data, 0x0c);
        const Word dataSize = load<Word>(data, 4) - headerSize - 8;
        pairCount = load<std::int16_t>(data, 0x14);
        for (int i = 0; i < pairCount && i < 4; ++i) {
            pairFirst[i] = load<std::int16_t>(data, 0x16 + 4 * i);
            pairSecond[i] = load<std::int16_t>(data, 0x18 + 4 * i);
        }
        dataBegin = headerSize + 0x10;
        dataEnd = dataBegin + dataSize;
        return reinterpret_cast<std::uintptr_t>(data) + dataBegin != 0;
    }

    void start(WaveReader* wave, Word id, Word slot) { // 10001560
        stop();
        if (waveId != 0) return;
        const auto* data = wave->vtable->readRange(wave, 0, 0x26);
        Word dataBegin;
        Word dataEnd;
        // Stock neither installs nor releases the reader on a bad header.
        if (!readHeader(data, dataBegin, dataEnd)) return;
        waveId = id;
        number = slot;
        position = dataBegin;
        end = dataEnd;
        reader = wave;
        pump();
        pump();
    }

    void pump() { // 10001640
        if (waveId == 0) return;
        clock->update();
        unsigned slot = 0;
        if (clock->samples[0] != 0) {
            if (clock->samples[1] != 0) return;
            slot = 1;
        }

        const Word capacity = speakerCount == 1 ? 32768u : 65536u;
        const Word remaining = (end - position) * 4u;
        const Word bytes = remaining < capacity ? remaining : capacity;
        const Word inputSize = bytes / 4;
        const auto* data = reader->vtable->readRange(reader, position, position + inputSize);
        // SoundNone models elapsed playback without decoding or sending PCM.
        if (data && bytes != 0) {
            BufferClock& queued = *clock;
            queued.samples[slot] = bytes / (speakerCount * 2u);
            queued.sampleRates[slot] = sampleRate;
            if (queued.active == 0) {
                queued.startedAt = timeGetTime();
                queued.updatedAt = queued.startedAt;
                queued.active = static_cast<Int>(slot + 1);
            }
            reader->vtable->releaseRange(reader, position, position + inputSize);
        }
        position += inputSize;
    }

    void setPaused(bool paused) { // 1000140D
        if (paused) {
            clock->update();
            if (clock->active > 0) clock->active = -clock->active;
        } else if (waveId && clock->active < 0) {
            clock->active = -clock->active;
            const Word now = timeGetTime();
            clock->startedAt += now - clock->updatedAt;
            clock->updatedAt = now;
        }
    }
};

NR_ASSERT_LAYOUT_32((sizeof(Channel) == 0x34 && offsetof(Channel, clock) == 0x30), "");

char soundName[] = "Sound subsystem: SoundNone"; // 100071E0
char failedName[] = "SoundExt failed";           // 100071FC
char soundSection[] = "Common";                  // 100071D4

// Stock vtable 100060D0, in slot order. Play50 calls receive at +08 with
// ECX=this, two stack words, and a full EAX return.
class SoundSubscriber {
public:
    SoundSubscriber() {} // 10001480
    virtual __thiscall ~SoundSubscriber() = default; // +00; 100014E0 -> 10001500
    virtual const char* __thiscall name() { return soundName; } // +04; 100017B0

    virtual Int __thiscall receive(const Message* message, Int* result) { // +08; 100012D0
        switch (message->id) {
        case MessageId::SoundProbe:
            return 1;
        case MessageId::Tick:
            for (auto& channel : channels_) channel.pump();
            return 1;
        case MessageId::StartWave: {
            const auto& event = *reinterpret_cast<const SoundMessage*>(message);
            if (auto* wave = host_->vtable->openResource(host_, event.first, 0x45564157u)) {
                channels_[event.second].start(wave, event.first, event.second);
            }
            return 1;
        }
        case MessageId::StopWave: {
            const auto& event = *reinterpret_cast<const SoundMessage*>(message);
            for (auto& channel : channels_) {
                if (event.first ? channel.waveId == event.first
                                : (event.second == 0 || channel.number == event.second)) {
                    channel.stop();
                }
            }
            return 1;
        }
        case MessageId::SetPaused: {
            const auto& event = *reinterpret_cast<const SoundMessage*>(message);
            channels_[event.first].setPaused(event.second != 0);
            return 1;
        }
        case MessageId::QuerySound:
            *result = 0;
            return 1;
        default:
            return 0;
        }
    }

    virtual bool __thiscall init(Host* host) { // +0C; 10001110
        host_ = host;
        const Message query{sizeof(Message), MessageId::GetWindow, 0};
        host_->vtable->send(host_, &query);
        for (Word slot = 0; slot < 6; ++slot) {
            const char key[] = {'C', 'H', static_cast<char>('0' + slot), '\0'};
            const SettingMessage setting{{sizeof(SettingMessage), MessageId::ReadSetting, 3},
                                         soundSection, key, 2};
            const Int speakers = host_->vtable->send(host_, &setting.header);
            channels_[slot].configure(slot, static_cast<Word>(speakers));
        }
        host->vtable->subscribe(host, this, MessageId::SoundProbe, {});
        host->vtable->subscribe(host, this, MessageId::Tick, MessageId::LastSoundMessage);
        return true;
    }

    virtual void __thiscall deinit() { // +10; 10001260
        host_->vtable->unsubscribe(host_, this, MessageId::SoundProbe, {});
        host_->vtable->unsubscribe(host_, this, MessageId::Tick, MessageId::LastSoundMessage);
        for (auto& channel : channels_) {
            channel.stop();
            delete channel.clock;
            channel.clock = nullptr;
        }
    }

private:
    Channel channels_[6];
    Host* host_;
};

NR_ASSERT_LAYOUT_32((sizeof(SoundSubscriber) == 0x140), "");
SoundSubscriber* subscriber; // 100076C0

} // namespace

// The current compiler CRT replaces the stock entry wrapper (10001F71),
// exception and array helpers, and allocation and deletion services.
extern "C" BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID) { // 10001810
    if (reason == DLL_PROCESS_ATTACH && subscriber == nullptr) {
        subscriber = new (std::nothrow) SoundSubscriber;
    } else if (reason == DLL_PROCESS_DETACH) {
        delete subscriber;
        subscriber = nullptr;
    }
    return TRUE;
}

extern "C" void __cdecl DeInitSubscriber() { // 100017E0
    if (subscriber) subscriber->deinit();
}

extern "C" const char* __cdecl GetName() { // 100017F0
    return subscriber ? subscriber->name() : failedName;
}

extern "C" bool __stdcall InitSubscriber(Host* host) { // 100017C0
    return subscriber && subscriber->init(host);
}
