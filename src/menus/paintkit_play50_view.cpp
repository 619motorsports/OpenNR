#include "paintkit_play50_view.h"
#include "paintkit_play50_animation.h"
#include "paintkit_play50_buttons.h"
#include "paintkit_play50_resources.h"
#include "paintkit_play50_unicode.h"

#include <windows.h>
#include <mmsystem.h>

#include <algorithm>
#include <charconv>
#include <cstring>

namespace nr2003::paintkit::play50 {
namespace {

// Both lifecycle methods visit the same single-event registrations in this order.
constexpr Word events[] = {
    0xc419, 0xc41a, 0xc425, 0xc426, 0xc427, 0xc428, 0x9caf,
    0x88c6, 0x88c7, 0x88c5, 0x88be, 0x88bf, 0x88c0, 0x88c1, 0x88c2,
    0x88bc, 0x88bd, 0x88cb, 0x88d3, 0x88d4, 0x88cc, 0x88c8, 0x88d2,
    0x88d9, 0x88df, 0x88ec, 0x88ed, 0x88f0, 0x88f1, 0x88f2, 0x8902,
    0x88f3, 0x8946, 0x88eb,
};
constexpr char viewName[] = "PlayView";
constexpr Word libraryPathCapacity = 0x103;
constexpr Word loadOperation = 0x10000;
constexpr Word scriptResource = 0x50524353; // SCRP
constexpr Word stringResource = 0x20525453; // STR + space
constexpr Word colorTable = 0x4c425443; // CTBL
Word lastInputPoll_1002cfe4;
std::array<Word, 256> packedPalette_1002c484;

std::uint64_t systemFileTime() {
    FILETIME value;
    GetSystemTimeAsFileTime(&value);
    return (static_cast<std::uint64_t>(value.dwHighDateTime) << 32) | value.dwLowDateTime;
}

const auto clockOrigin_1002efc0 = systemFileTime(); // 0x100131E8
constexpr long double secondsPerMillisecond = 0x1.0624dd2f1a9fcp-10L;

enum class LibraryProbe : Word { accessible, mounted, noPath, cannotOpen };

Word word(const void* address) noexcept { return reinterpret_cast<Word>(address); }

template <typename T>
T* pointer(Word value) noexcept { return reinterpret_cast<T*>(value); }

template <typename... Args>
Word send(Dispatch* dispatch, Word id, Args... args) {
    constexpr Word count = sizeof...(Args);
    if constexpr (count == 0) {
        Packet packet{sizeof(Packet), id, 0};
        return dispatch->vtable->send(dispatch, &packet);
    } else {
        struct {
            Packet packet;
            Word arguments[count];
        } call{{sizeof(Packet) + count * sizeof(Word), id, count}, {static_cast<Word>(args)...}};
        return dispatch->vtable->send(dispatch, &call.packet);
    }
}

void decimalKey(Word id, char (&key)[12]) {
    *std::to_chars(key, key + sizeof(key) - 1, static_cast<std::int32_t>(id)).ptr = '\0';
}

Word configuredInt(Dispatch* host, const char* section, const char* key, Word fallback) {
    return send(host, 0x8930, word(section), word(key), fallback);
}

bool configuredPath(Dispatch* host, const char* section, Word id, char* output, Word capacity) {
    char key[12];
    decimalKey(id, key);
    output[0] = '\0';
    return send(host, 0x8933, word(section), word(key), word(""), word(output), capacity) != 0;
}

void diskNotice(Dispatch* host, Word id, LibraryProbe status) {
    if (status == LibraryProbe::cannotOpen) {
        char key[12];
        decimalKey(id, key);
        send(host, 0x19, 3, configuredInt(host, "Disks", key, 1));
    } else {
        send(host, 0x19, static_cast<Word>(status), 0);
    }
}

void readColorTable(Dispatch* host, const Word* args) {
    const auto* bytes = host->vtable->borrow(host, args[0], colorTable);
    if (bytes != nullptr) {
        std::int16_t count;
        std::memcpy(&count, bytes, sizeof(count));
        auto first = static_cast<std::int32_t>(args[2]);
        auto colors = static_cast<std::int32_t>(args[3]);
        if (first < 0) first = 0;
        if (first >= count) first = count - 1;
        if (colors > count - first) colors = count - first;
        if (first >= 0 && colors > 0)
            std::memcpy(pointer<void>(args[1]), bytes + 2 + first * 3, colors * 3);
    }
    host->vtable->release(host, args[0], colorTable);
}

Word floatWord(float value) {
    Word bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

Word readClock(const Word* args) { // 0x1000E3F3
    SYSTEMTIME current;
    GetLocalTime(&current);
    if (args[2]) *pointer<Word>(args[2]) = current.wSecond;
    if (args[1]) *pointer<Word>(args[1]) = current.wMinute;
    if (args[0]) *pointer<Word>(args[0]) = current.wHour;
    if (args[3]) *pointer<Word>(args[3]) = current.wDay;
    if (args[4]) *pointer<Word>(args[4]) = current.wMonth;
    if (args[5]) *pointer<Word>(args[5]) = current.wYear;
    if (args[6]) *pointer<Word>(args[6]) = current.wDayOfWeek ? current.wDayOfWeek : 7;

    LARGE_INTEGER frequency, counter{};
    if (QueryPerformanceFrequency(&frequency)) {
        QueryPerformanceCounter(&counter);
        return floatWord(static_cast<float>(static_cast<long double>(counter.LowPart) / frequency.LowPart));
    }
    const auto elapsed = (static_cast<std::int64_t>(systemFileTime() - clockOrigin_1002efc0) / 10000);
    return floatWord(static_cast<float>(static_cast<std::int32_t>(elapsed) * secondsPerMillisecond));
}

struct Rgb { std::uint8_t red, green, blue; };

int paletteDistance(const Rgb& a, const Rgb& b) { // 0x1000F070
    const int redWeight = (a.red + b.red) / 2;
    const int red = a.red - b.red, green = a.green - b.green, blue = a.blue - b.blue;
    return ((512 + redWeight) * red * red >> 8) + 4 * green * green +
           ((767 - redWeight) * blue * blue >> 8);
}

// 0x1000B9F7. Equality takes the past branch and reports negative zero.
Word frameTimeWord(Word deadline, Word observed) {
    const bool early = deadline > observed;
    const Word delta = early ? deadline - observed : observed - deadline;
    return floatWord(static_cast<float>(early ? delta * secondsPerMillisecond
                                             : -(delta * secondsPerMillisecond)));
}

} // namespace

Word paletteArgb(std::uint8_t index) {
    return packedPalette_1002c484[index];
}

PlayView::PlayView(DispatchOwner& catalog) : catalog_(catalog) {}

PlayView::~PlayView() {
    if (palette_ != nullptr) DeleteObject(static_cast<HGDIOBJ>(palette_));
}

const char* __thiscall PlayView::name() { return viewName; } // 0x10009E70

bool __thiscall PlayView::initialize(Dispatch* host) { // 0x10009F30
    host_ = host;
    for (const auto id : events) host_->vtable->subscribe(host_, this, id, 0);
    return true;
}

void __thiscall PlayView::uninitialize() { // 0x1000A1D0
    send(host_, 0xabe5);
    catalog_.clearLibraries();
    for (const auto id : events) host_->vtable->unsubscribe(host_, this, id, 0);
    send(host_, 0xabe2, word(viewName));
}

bool PlayView::initializePalette() { // 0x100056E0
    for (auto& color : paletteData_.colors) color = {0, 0, 0, PC_RESERVED};
    paletteData_.colors.back() = {255, 255, 255, 0};
    const auto palette = CreatePalette(reinterpret_cast<const LOGPALETTE*>(&paletteData_));
    if (palette == nullptr) return false;
    if (palette_ != nullptr) DeleteObject(static_cast<HGDIOBJ>(palette_));
    palette_ = palette;
    return true;
}

void PlayView::publishPalette(const std::uint8_t* colors, Word first, Word count, Word brightness) { // 0x10005860
    if (brightness != 0xffffffffu) brightness_ = (std::min)(brightness, 100u);
    if (first > 256 || count > 256 - first) return;
    auto& base = paletteData_.colors;
    if (colors) { // 0x10005750
        for (Word i = first; i < first + count; ++i, colors += 3)
            base[i] = {colors[0], colors[1], colors[2], PC_RESERVED};
        for (Word i = first + count; i < 256; ++i) base[i].flags = PC_RESERVED;
        base.front() = {0, 0, 0, PC_RESERVED};
        base.back() = {255, 255, 255, PC_RESERVED};
        for (Word i = 0; i < base.size(); ++i) {
            const auto& color = base[i];
            const Word alpha = i == 0 || i == 255 ? 0 : 0xff000000u;
            packedPalette_1002c484[i] = alpha | (Word(color.red) << 16) | (Word(color.green) << 8) | color.blue;
        }
    }

    if (count == 0) {
        send(host_, 0xc3b7, word(base.data() + first), 1, first, count);
        return;
    }
    std::array<PaletteEntry, 256> output;
    for (Word i = first; i < first + count; ++i) {
        const auto& color = base[i];
        output[i] = {static_cast<std::uint8_t>(color.red * brightness_ / 100),
                     static_cast<std::uint8_t>(color.green * brightness_ / 100),
                     static_cast<std::uint8_t>(color.blue * brightness_ / 100), color.flags};
    }
    if (first == 0) output.front() = {0, 0, 0, base.front().flags};
    if (first + count == 256) output.back() = {255, 255, 255, base.back().flags};
    send(host_, 0xc3b7, word(output.data() + first), 1, first, count);
}

void PlayView::readPalette(std::uint8_t* colors, int first, int count) const { // 0x100059B0
    if (first < 0 || first >= 256) return;
    count = (std::min)(count, 256 - first);
    for (int i = 0; i < count; ++i, colors += 3) {
        const auto& color = paletteData_.colors[first + i];
        colors[0] = color.red;
        colors[1] = color.green;
        colors[2] = color.blue;
    }
}

bool PlayView::selectPalette(std::uint16_t id, std::uint16_t brightness) { // 0x1000ED60
    if (id == 0) {
        send(host_, 0x88f0, 0, 1, 0xfe, brightness);
        return true;
    }
    const auto* bytes = host_->vtable->borrow(host_, id, colorTable);
    if (!bytes) return false;
    std::uint16_t count;
    std::memcpy(&count, bytes, sizeof(count));
    send(host_, 0x88f0, word(bytes + 2), 0, count, brightness);
    host_->vtable->release(host_, id, colorTable);
    return true;
}

bool PlayView::mapPalettes(std::uint8_t* output, Word from, Word to, int first, int count) const { // 0x1000F0C0
    if (!output || first < 0 || first > 256 || count > 256 - first) return false;
    const auto load = [this](Word id, Rgb (&colors)[256], unsigned needed) {
        if (id == 0) {
            readPalette(reinterpret_cast<std::uint8_t*>(colors), 0, 256);
            return true;
        }
        const auto* bytes = host_->vtable->borrow(host_, id, colorTable);
        if (!bytes) return false;
        std::uint16_t entries;
        std::memcpy(&entries, bytes, sizeof(entries));
        if (entries >= needed)
            std::memcpy(colors, bytes + 2, sizeof(Rgb) * needed);
        host_->vtable->release(host_, id, colorTable);
        return entries >= needed;
    };
    Rgb source[256], target[256];
    const unsigned sourceSize = count > 0 ? first + count : 0;
    if (!load(from, source, sourceSize) || !load(to, target, count > 0 ? 255 : 0)) return false;

    for (int i = first; i < first + count; ++i) {
        int best = 0x7fffffff, nearest = 0;
        for (int j = 1; j < 255; ++j) {
            const int distance = paletteDistance(source[i], target[j]);
            if (distance < best) {
                best = distance;
                nearest = j;
            }
        }
        if (i > 0 && i < 255) output[i] = static_cast<std::uint8_t>(nearest);
    }
    output[0] = 0;
    output[255] = 255;
    for (int j = 1; j < 255; ++j) {
        int best = 0x7fffffff, nearest = 0;
        for (int i = 0; i < count; ++i) {
            const int distance = paletteDistance(source[first + i], target[j]);
            if (distance < best) {
                best = distance;
                nearest = i;
            }
        }
        output[256 + j] = static_cast<std::uint8_t>(nearest);
    }
    return true;
}

bool PlayView::loadConfiguredPlugins() { // 0x1000A565
    for (Word id = 1;; ++id) {
        char path[MAX_PATH];
        if (!configuredPath(host_, "DLLs", id, path, sizeof(path))) return true;
        if (send(host_, 0xabe1, word(path), word(viewName)) == 0) {
            send(host_, 0xc47c, word(path), word("JS Artist initialization failed :"), 1);
            return false;
        }
    }
}

void PlayView::createProfileDirectories() { // 0x1000A8BE
    char path[MAX_PATH]{};
    send(host_, 0x8932, word(path), sizeof(path));
    if (auto* last = std::strrchr(path, '\\')) *last = '\0';

    auto* first = path;
    if (path[0] == '\\' && path[1] == '\\') {
        first = path + 2;
    } else if (path[0] != '\0' && path[1] == ':') {
        first = path + (path[2] == '\0' ? 2 : 3);
    }
    for (auto* sep = std::strchr(first, '\\'); sep != nullptr; sep = std::strchr(sep + 1, '\\')) {
        if (sep == path) continue;
        *sep = '\0';
        CreateDirectoryA(path, nullptr);
        *sep = '\\';
    }
    if (*path != '\0') CreateDirectoryA(path, nullptr);
}

bool PlayView::start() { // 0x1000D8F7 -> 0x1000A4D0
    framesPerSecond_ = configuredInt(host_, "Common", "FPS", 10);
    initializing_ = true;
    systemCursor_ = configuredInt(host_, "Common", "SystemCursor", 0) != 0;
    if (!initializePalette() || !loadConfiguredPlugins()) return false;

    const auto attach = [this](Subscriber* subscriber) {
        if (subscriber == nullptr) return false;
        if (send(host_, 0xabe0, word(subscriber), word(viewName)) == 0) delete subscriber;
        return true;
    };
    if (!attach(createInputSubscriber(*this)) || !attach(createDataTableSubscriber()) ||
        !attach(createUnicodeTextSubscriber()) || !attach(createAnimationSubscriber(catalog_)) ||
        !attach(createButtonManagerSubscriber())) return false;
    send(host_, 0xabe4);
    createProfileDirectories();

    checkScriptResources();
    do {
        if (mountLibrary(0, 5)) return true;
    } while (send(host_, 0xc3c6) != 0);
    return false;
}

Word PlayView::resolveStartupId(Word id) const {
    return id != 0 ? id : configuredInt(host_, "Common", "StartUp", 1);
}

bool PlayView::readLibraryPath(Word id, char* path) const { // 0x10009630
    if (configuredPath(host_, "Libs", id, path, libraryPathCapacity)) return path[0] != '\0';
    path[0] = '\0';
    return false;
}

Word PlayView::probeLibrary(Word id) const { // 0x100096E0
    id = resolveStartupId(id);
    if (catalog_.hasLibrary(id)) return static_cast<Word>(LibraryProbe::mounted);
    char path[libraryPathCapacity];
    if (!readLibraryPath(id, path)) return static_cast<Word>(LibraryProbe::noPath);
    const auto file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                 FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return static_cast<Word>(LibraryProbe::cannotOpen);
    CloseHandle(file);
    return static_cast<Word>(LibraryProbe::accessible);
}

bool PlayView::mountLibrary(Word id, Word options) { // 0x1000EF50 -> 0x10009840
    id = resolveStartupId(static_cast<std::uint16_t>(id));
    char path[libraryPathCapacity];
    return readLibraryPath(id, path) && catalog_.mountLibrary(id, path, options) != 0;
}

void PlayView::queueLibraryChange(Word operation) {
    libraryChanges_[writeChange_] = operation;
    if (++writeChange_ == libraryChanges_.size()) writeChange_ = 0;
    ++pendingChanges_;
}

void PlayView::checkScriptResources() { // 0x1000BB40
    for (auto& slot : timedScripts_) {
        if (host_->vtable->borrow(host_, slot.resource, scriptResource) != nullptr) {
            host_->vtable->release(host_, slot.resource, scriptResource);
        } else {
            slot.repeat = 0;
            slot.resource = 0;
        }
    }
}

void PlayView::scheduleScript(Word index, Word interval, Word resource, Word repeat) { // 0x1000BB90
    if (index >= timedScripts_.size()) return;
    auto& slot = timedScripts_[index];
    slot.started = timeGetTime();
    slot.interval = interval * 10u;
    slot.repeat = repeat;
    slot.resource = resource & 0xffffu;
}

void PlayView::pauseScript(Word index, bool pause) { // 0x1000E200
    if (index >= timedScripts_.size()) return;
    auto& slot = timedScripts_[index];
    if (pause && slot.repeat != 0) {
        slot.pausedRepeat = slot.repeat;
        slot.started -= timeGetTime();
        slot.repeat = 0;
    } else if (!pause && slot.repeat == 0) {
        slot.repeat = slot.pausedRepeat;
        slot.started += timeGetTime();
        slot.pausedRepeat = 0;
    }
}

void PlayView::runTimedScripts(Word now) { // 0x1000BA70
    for (Word index = 0; index < timedScripts_.size(); ++index) {
        auto& slot = timedScripts_[index];
        if (slot.repeat == 0 || slot.started + slot.interval > now)
            continue;
        if (slot.repeat != 0xffffffffu)
            --slot.repeat;
        slot.started = now;
        if (slot.resource == 0) {
            send(host_, 0x11, index);
        } else {
            struct {
                Packet header;
                Word slot;
            } trigger{{16, 0x11, 1}, index};
            send(host_, 0x9c41, slot.resource, word(&trigger));
        }
    }
}

bool PlayView::pumpFrame() { // 0x1000B7C0
    const Word now = timeGetTime();
    runTimedScripts(now);
    bool inputChanged = false;
    if (now >= lastInputPoll_1002cfe4 + 10u) {
        lastInputPoll_1002cfe4 = now;
        inputChanged = send(host_, 0x891e, 0) != 0;
    }
    if (framesPerSecond_ == 0) return startupFailed_;
    const Word interval = 1000u / framesPerSecond_;
    const bool frameDue = now >= lastFrame_ + interval;
    if (frameDue) {
        if (now - lastFrame_ > 2000u / framesPerSecond_) lastFrame_ = now;
        lastFrame_ += interval;
        suppressInputUntilFrame_ = false;
        send(host_, 0x891e, 1);
        send(host_, 0x8908);
    }
    if (frameDue || inputChanged) {
        send(host_, 0x891c);
        constexpr Word noOffset = 0x80000000u;
        Word x = noOffset, y = noOffset;
        send(host_, 0x88cc, word(&x), word(&y));
        if (x != noOffset || y != noOffset)
            send(host_, 0x9150, x, y);
    }
    send(host_, 0x9d09);
    const Word beforeRead = timeGetTime();
    catalog_.scheduleResourceRead(lastFrame_ + 1000u / framesPerSecond_ - beforeRead);
    if (frameDue) {
        const auto nextFrame = lastFrame_ + 1000u / framesPerSecond_;
        send(host_, 0x5a, frameTimeWord(nextFrame, timeGetTime()));
        runTimedScripts(timeGetTime());
    }
    return startupFailed_;
}

void PlayView::drainLibraryChanges() { // 0x1000D9D2
    while (pendingChanges_ != 0) {
        const Word operation = libraryChanges_[readChange_];
        if (++readChange_ == libraryChanges_.size()) readChange_ = 0;
        --pendingChanges_;
        const auto id = static_cast<std::uint16_t>(operation);
        if (operation & loadOperation) {
            mountLibrary(id, 5);
        } else if (catalog_.hasLibrary(id)) {
            // The native ANIM enumerator at 0x1000D3F0 always returns zero.
            const bool removed = catalog_.unmountLibrary(id);
            checkScriptResources();
            if (removed) send(host_, 4, id);
        }
    }
}

std::int32_t __thiscall PlayView::receive(Packet* packet, Word* result) { // 0x1000D850
    if (const auto handled = display_.receive(host_, systemCursor_, packet, result)) return handled;
    const auto* args = reinterpret_cast<const Word*>(packet + 1);
    switch (packet->id) {
        case 0xc419:
            *result = 0;
            if (start()) *result = 1;
            else startupFailed_ = true;
            return 0;
        case 0xc41a:
            *result = 0;
            if (pumpEnabled_) {
                if (pumpFrame()) send(host_, 0xc3c1);
                *result = 1;
            }
            return 0;
        case 0xc426:
        case 0xc427:
            pumpEnabled_ = packet->id == 0xc426;
            return 1;
        case 0xc428: // 0x1000BC40 and 0x1000ED60
            suppressInputUntilFrame_ = true;
            send(host_, 0x891d, 0, 0, 0, 0);
            send(host_, 0x891c);
            selectPalette(0, 0xffff);
            return 1;
        case 0xc425:
            *result = send(host_, 8) == 0;
            return 1;
        case 0x9caf:
            drainLibraryChanges();
            return 0;
        case 0x88c5:
        case 0x88c6: {
            const bool replace = packet->id == 0x88c5;
            const Word id = args[replace ? 1 : 0];
            const auto status = static_cast<LibraryProbe>(probeLibrary(id));
            *result = 0;
            if (status != LibraryProbe::accessible) {
                diskNotice(host_, id, status);
            } else if (!replace && static_cast<std::int32_t>(args[1]) <= 4) {
                *result = mountLibrary(id, args[1]);
            } else {
                if (replace) queueLibraryChange(static_cast<std::uint16_t>(args[0]));
                queueLibraryChange(static_cast<std::uint16_t>(id) | loadOperation);
                *result = id;
            }
            return 1;
        }
        case 0x88c7:
            queueLibraryChange(static_cast<std::uint16_t>(args[0]));
            *result = 0;
            return 1;
        case 0x88bc:
        case 0x88cb:
            scheduleScript(args[0], args[1], args[2], packet->id == 0x88bc ? 0xffffffffu : 1);
            return 1;
        case 0x88bd:
            if (args[0] < timedScripts_.size()) {
                auto& slot = timedScripts_[args[0]];
                slot.repeat = 0;
                slot.resource = 0;
            }
            return 1;
        case 0x88ec:
            pauseScript(args[0], args[1] != 0);
            return 1;
        case 0x88d2:
            startupFailed_ = true;
            return 1;
        case 0x88ed: {
            struct {
                const PlayView* view;
                char path[libraryPathCapacity];
            } query{this, {}};
            catalog_.setLibrariesEnabled(args[0], args[1] != 0, [](void* context, Word id) -> const char* {
                auto& state = *static_cast<decltype(query)*>(context);
                state.view->readLibraryPath(id, state.path);
                return state.path;
            }, &query);
            return 1;
        }
        case 0x88d3:
        case 0x88d4:
            *result = send(host_, packet->id == 0x88d3 ? 0x91c9 : 0x91ca,
                           args[0], args[1], args[2], args[3]) == args[3];
            return 1;
        case 0x88d9: {
            const auto* bytes = host_->vtable->borrow(host_, args[1], stringResource);
            if (bytes == nullptr) {
                *result = 0;
            } else {
                std::uint16_t length;
                std::memcpy(&length, bytes, sizeof(length));
                *result = send(host_, 0x9cab, args[0], word(bytes + 2), length);
                host_->vtable->release(host_, args[1], stringResource);
            }
            return 1;
        }
        case 0x88de: // This branch exists in the native table but is not registered.
            *result = 0;
            return 1;
        case 0x88df: {
            auto* output = pointer<Word>(args[1]);
            Word value;
            switch (args[0]) {
                case 1:
                    if (output != nullptr) output[1] = 0;
                    value = 0;
                    break;
                case 2: value = initializing_ ? 8 : 24; break;
                case 6: value = 1; break;
                case 7: {
                    MEMORYSTATUS memory{};
                    memory.dwLength = sizeof(memory);
                    GlobalMemoryStatus(&memory);
                    value = memory.dwAvailPhys + memory.dwAvailPageFile;
                    break;
                }
                case 8: value = framesPerSecond_; break;
                default:
                    *result = 0;
                    return 1;
            }
            if (output != nullptr) *output = value;
            *result = 1;
            return 1;
        }
        case 0x88c8:
            *result = selectPalette(static_cast<std::uint16_t>(args[0]), static_cast<std::uint16_t>(args[1]));
            return 1;
        case 0x88f0:
            publishPalette(pointer<const std::uint8_t>(args[0]), args[1], args[2], args[3]);
            if (!initializing_) send(host_, 0x891d, 0, 0, 0, 0);
            return 1;
        case 0x88f1:
            readPalette(pointer<std::uint8_t>(args[0]), static_cast<int>(args[1]), static_cast<int>(args[2]));
            return 1;
        case 0x88f2:
            readColorTable(host_, args);
            return 1;
        case 0x8902:
            *result = readClock(args);
            return 1;
        case 0x88f3:
            *result = mapPalettes(pointer<std::uint8_t>(args[0]), args[1], args[2],
                                  static_cast<int>(args[3]), static_cast<int>(args[4]));
            return 1;
        case 0x88eb:
            return 1;
        default:
            return 0;
    }
}

} // namespace nr2003::paintkit::play50
