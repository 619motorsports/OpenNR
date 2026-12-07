#pragma once
#include "../platform/msvc_alias.h"

#include "paintkit_play50_router.h"
#include "paintkit_spriteeng_views.h"
#include "paintkit_sprstuff_pixels.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace nr2003::paintkit::play50 {
struct Dispatch;
}

namespace nr2003::paintkit::spriteeng {

struct BitmapAcquirePacket {
    play50::Packet header{0x1c, 0x8949, 4};
    std::uint32_t id, selector, request;
    sprstuff::PixelReply* reply;
};

struct BitmapReleasePacket {
    play50::Packet header{0x18, 0x894a, 3};
    std::uint32_t id, selector, update;
};

struct BitmapFreePacket {
    play50::Packet header{0x10, 0x895d, 1};
    std::uint8_t* pixels;
};

NR_ASSERT_LAYOUT_32((sizeof(BitmapAcquirePacket) == 0x1c && offsetof(BitmapAcquirePacket, id) == 0x0c &&
              offsetof(BitmapAcquirePacket, selector) == 0x10 &&
              offsetof(BitmapAcquirePacket, request) == 0x14 &&
              offsetof(BitmapAcquirePacket, reply) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(BitmapReleasePacket) == 0x18 && offsetof(BitmapReleasePacket, update) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(BitmapFreePacket) == 0x10 && offsetof(BitmapFreePacket, pixels) == 0x0c), "");

struct BitmapDamage {
    std::int32_t left, top, right, bottom;
};

struct SpriteLeaseRecord : SpriteView {
    SpriteLeaseRecord() : SpriteView{} {}
    ~SpriteLeaseRecord();
    SpriteLeaseRecord(const SpriteLeaseRecord&) = delete;
    SpriteLeaseRecord& operator=(const SpriteLeaseRecord&) = delete;

    double inverseScale = 1.0;
    double sampleOffsetX = 0.0, sampleOffsetY = 0.0;
    BitmapDamage lastDrawn{};

    // Adopt a SpriteEng allocation. Hit testing reads the same live storage via SpriteView.
    void adoptStorage(std::uint8_t* allocation, std::uint32_t bytes);
    std::uint8_t* storage() const { return storage_; }
    std::uint32_t storageBytes() const { return storageBytes_; }
    std::uint32_t streamBytes = 0;

    std::uint32_t leaseCount = 0;
    std::uint32_t savedFormat = 0;
    bool dirty = false;
    std::vector<BitmapDamage> pendingDamage;
    std::vector<BitmapDamage> exposedDamage;

private:
    std::uint8_t* storage_ = nullptr;
    std::uint32_t storageBytes_ = 0;
};

struct SpritePosition {
    std::int32_t x, y;
};

struct SpriteLeaseState {
    // All linked views belong to stable SpriteLeaseRecords, in SpriteEng list order.
    SpriteLeaseRecord* first = nullptr;
    play50::Dispatch* dispatch = nullptr;

    std::uint8_t* backingPixels = nullptr;
    std::uint32_t backingWidth = 0, backingHeight = 0;
    bool ownsBacking = false;
    std::uint32_t displayWidth = 0, displayHeight = 0, displayPitch = 0;
    std::uint32_t displayFormat = 0;
    SpritePosition displayOrigin{};
    std::vector<BitmapDamage> pendingDisplayDamage;
    std::vector<BitmapDamage> frameDamage;
    bool notifyBitmapChanges = false;
    std::uint32_t backgroundArgb = 0xff000000;
    std::uint8_t backgroundIndex = 0;
    bool backgroundUsesArgb = false;
    std::vector<std::uint8_t> spriteTables[16];
};

std::uint8_t* allocateSpritePixels(std::uint32_t bytes);
void acquireBitmap(SpriteLeaseState& state, const BitmapAcquirePacket& packet, std::uint32_t& result);
void releaseBitmap(SpriteLeaseState& state, const BitmapReleasePacket& packet, std::uint32_t& result);
void freeBitmap(const BitmapFreePacket& packet);
bool queryBitmapSize(SpriteLeaseState& state, std::uint32_t id, std::int32_t* width, std::int32_t* height);
std::uint32_t queryBitmapAlphaMode(const SpriteLeaseState& state, std::uint32_t id, std::uint32_t selector);
void requestBitmapStorage(SpriteLeaseState& state, std::uint32_t id, std::uint32_t selector, bool packed);
void expandSpriteStorage(SpriteLeaseState& state, SpriteLeaseRecord& record);
void packSpriteStorage(SpriteLeaseState& state, SpriteLeaseRecord& record);
bool expandBitmapLz(const std::uint8_t* source, std::uint32_t packedBytes,
                    std::uint8_t* output, std::uint32_t expandedBytes);
bool expandBitmapLzBounded(const std::uint8_t* source, std::uint32_t packedBytes,
                           std::uint8_t* output, std::uint32_t capacity, std::uint32_t& produced);
void markSpriteDirty(SpriteLeaseState& state, std::uint32_t id, std::uint32_t selector);
void changeSpriteDisplayMode(SpriteLeaseState& state, std::uint32_t mode);

struct SpriteSurface32 {
    std::uint8_t* pixels;
    std::uint32_t width, height, pitch;
    SpritePosition origin;
};

bool drawSpriteBitmap(const SpriteLeaseRecord& record, SpriteSurface32 surface, BitmapDamage clip);
bool drawBitmapBackground(const SpriteLeaseState& state, SpriteSurface32 surface, BitmapDamage clip);
void setBackgroundIndex(SpriteLeaseState& state, std::uint32_t index);
void setBackgroundArgb(SpriteLeaseState& state, std::uint32_t red, std::uint32_t green,
                       std::uint32_t blue, std::uint32_t alpha);
bool setSpritePalette(const std::uint8_t* rgb, std::uint32_t first, std::uint32_t count);
void coalesceSpriteDamage(std::vector<BitmapDamage>& destination, std::vector<BitmapDamage>& source);

SpriteLeaseRecord* loadSpriteRecord(play50::Dispatch& dispatch, std::uint32_t id, std::uint32_t selector,
                                   std::uint16_t depth);
bool placeBitmap(SpriteLeaseState& state, std::uint32_t id, std::uint32_t selector, std::uint16_t depth,
                 SpritePosition anchor, SpritePosition position, double percent);
bool scaleBitmap(SpriteLeaseState& state, std::uint32_t id, std::uint32_t selector, double percent);
void removeBitmaps(SpriteLeaseState& state, std::uint32_t id, std::uint32_t selector);
void invalidateSpriteRect(SpriteLeaseState& state, BitmapDamage region);
std::uint32_t presentSpriteFrame(SpriteLeaseState& state);
void initializeSpriteDisplay(SpriteLeaseState& state, play50::Dispatch& dispatch);
bool selectSpriteBacking(SpriteLeaseState& state, std::uint32_t bitmapId);
void destroySpriteScene(SpriteLeaseState& state);
void moveBitmap(SpriteLeaseState& state, std::uint32_t id, std::uint32_t selector, SpritePosition delta,
                std::uint32_t depthDelta, std::uint32_t scalePercent);
void setSpriteDisplayOrigin(SpriteLeaseState& state, SpritePosition position);
void querySpriteDisplayOrigin(const SpriteLeaseState& state, std::int32_t* x, std::int32_t* y);
void invalidateBitmapRect(SpriteLeaseState& state, std::uint32_t id, std::uint32_t selector, BitmapDamage region);
SpriteLeaseRecord* createSolidSprite(SpriteLeaseState& state, std::uint32_t id, std::uint32_t flags,
                                    std::uint32_t width, std::uint32_t height, std::uint8_t colorIndex);
const std::uint32_t* spritePaletteColors();
std::uint32_t spritePaletteColor(std::uint8_t index);
SpriteLeaseRecord* setSpriteColor(SpriteLeaseState& state, std::uint32_t id,
                                 std::uint32_t width, std::uint32_t height,
                                 std::int32_t red, std::int32_t green, std::int32_t blue, std::int32_t alpha);
bool cropSprite(SpriteLeaseState& state, std::uint32_t id, SpritePosition origin,
                std::uint32_t width, std::uint32_t height);
SpriteLeaseRecord* copySpriteRegion(SpriteLeaseState& state, std::uint32_t destination,
                                  std::uint32_t source, SpritePosition origin,
                                  std::uint32_t width, std::uint32_t height);
void blitSpriteRegion(SpriteLeaseState& state, std::uint32_t destination, std::uint32_t source,
                      SpritePosition position, float percent);
std::uint32_t readSpriteFile(SpriteLeaseState& state, std::uint32_t name, std::uint32_t offset,
                             std::uint32_t replacementId);
bool writeSpriteFile(SpriteLeaseState& state, std::uint32_t name, std::uint32_t id,
                     std::uint32_t offset, std::uint32_t* nextOffset);
bool validSpritePackedStorage(const std::uint8_t* pixels, std::uint32_t bytes,
                              std::uint32_t width, std::uint32_t height);
void floodSpriteRegion(SpriteLeaseState& state, std::uint32_t sourceId, std::uint32_t destinationId,
                       std::uint32_t fillIndex, std::uint32_t backgroundIndex, std::uint32_t x, std::uint32_t y);
struct SpriteDescription {
    std::uint32_t id, selector;
    std::int32_t left, top;
    std::uint32_t depth;
    std::int32_t spanX, spanY, scalePercent;
    std::uint32_t width, height, flags;
};
NR_ASSERT_LAYOUT_32((sizeof(SpriteDescription) == 44 && offsetof(SpriteDescription, flags) == 40), "");
std::uint32_t describeSprites(const SpriteLeaseState& state, std::int32_t id, SpriteDescription* output,
                              std::int32_t capacityDwords, std::uint32_t selectorThreshold);
void applySpriteTable(SpriteLeaseState& state, std::uint32_t id, std::uint32_t slot);
void setSpriteTable(SpriteLeaseState& state, std::uint32_t slot, const std::uint8_t* bytes, std::uint32_t size);
void setSpriteTableResource(SpriteLeaseState& state, std::uint32_t slot, std::uint32_t resourceId);
bool remapSpriteTable(SpriteLeaseState& state, std::uint32_t slot, const std::uint8_t* lookup, std::uint32_t size);

} // namespace nr2003::paintkit::spriteeng
