#pragma once

#include "paintkit_play50_display.h"
#include "paintkit_play50_dispatch.h"
#include "paintkit_play50_input.h"

#include <array>
#include <cstddef>

namespace nr2003::paintkit::play50 {

class DispatchOwner;
Subscriber* createDataTableSubscriber();

Word paletteArgb(std::uint8_t index);

class PlayView final : public Subscriber, private PlayViewInputServices {
public:
    explicit PlayView(DispatchOwner& catalog);
    ~PlayView() override;
    PlayView(const PlayView&) = delete;
    PlayView& operator=(const PlayView&) = delete;

    const char* __thiscall name() override;
    std::int32_t __thiscall receive(Packet* packet, Word* result) override;
    bool __thiscall initialize(Dispatch* host) override;
    void __thiscall uninitialize() override;

    void runTimedScripts(Word now);

    bool startupFailed() const noexcept { return startupFailed_; }
    bool usesSystemCursor() const noexcept { return systemCursor_; }

private:
    Dispatch& inputDispatch() override { return *host_; }
    bool displayEnabled() const override { return display_.enabled(); }
    bool pumpEnabled() const override { return pumpEnabled_; }
    bool inputSuppressedUntilFrame() const override { return suppressInputUntilFrame_; }
    bool cursorHidden() const override { return display_.hidden(); }
    Word cursorResourceId() const override { return display_.cursorId(); }
    Word& cursorX() override { return display_.cursorX(); }
    Word& cursorY() override { return display_.cursorY(); }
    void updateCursor() override { display_.updateCursor(host_, systemCursor_); }

    bool start();
    bool pumpFrame();
    void scheduleScript(Word slot, Word interval, Word resource, Word repeat);
    void pauseScript(Word slot, bool pause);
    bool initializePalette();
    void publishPalette(const std::uint8_t* colors, Word first, Word count, Word brightness);
    void readPalette(std::uint8_t* colors, int first, int count) const;
    bool selectPalette(std::uint16_t id, std::uint16_t brightness);
    bool mapPalettes(std::uint8_t* output, Word from, Word to, int first, int count) const;
    bool loadConfiguredPlugins();
    void createProfileDirectories();
    Word resolveStartupId(Word id) const;
    bool readLibraryPath(Word id, char* path) const;
    Word probeLibrary(Word id) const;
    bool mountLibrary(Word id, Word options);
    void queueLibraryChange(Word operation);
    void drainLibraryChanges();
    void checkScriptResources();

    DispatchOwner& catalog_;
    PlayViewDisplay display_;
    Dispatch* host_ = nullptr;
    void* palette_ = nullptr;
    struct PaletteEntry { std::uint8_t red, green, blue, flags; };
    struct Palette {
        std::uint16_t version = 0x300;
        std::uint16_t count = 256;
        std::array<PaletteEntry, 256> colors{};
    } paletteData_;
    Word brightness_ = 100;
    std::array<Word, 20> libraryChanges_{};
    struct TimedScript {
        Word started, interval, repeat, resource, pausedRepeat;
    };
    std::array<TimedScript, 16> timedScripts_{};
    std::size_t readChange_ = 0;
    std::size_t writeChange_ = 0;
    Word pendingChanges_ = 0;
    Word framesPerSecond_ = 0;
    Word lastFrame_ = 0;
    bool pumpEnabled_ = false;
    bool suppressInputUntilFrame_ = true;
    bool initializing_ = false;
    bool startupFailed_ = false;
    bool systemCursor_ = false;
};

} // namespace nr2003::paintkit::play50
