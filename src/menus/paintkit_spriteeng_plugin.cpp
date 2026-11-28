#include "paintkit_spriteeng_leases.h"

#include "paintkit_play50_dispatch.h"

#include <cstring>
#include <limits>

namespace nr2003::paintkit::spriteeng {
namespace {

using Int = std::int32_t;
using Word = std::uint32_t;
using Byte = std::uint8_t;
using play50::Dispatch;
using play50::Packet;

constexpr Word commands[]{
    0x88cf, 0x88d0, 0x88d1, 0x88d7, 0x88ea, 0x88ef, 0x8901, 0x8944, 0x8945, 0x88d5,
    0x88cd, 0x88ce, 0x8900, 0x891c, 0x891d, 0x88e4, 0x88e6, 0x8906, 0x8903, 0x88e9,
    0x8904, 0x8907, 0x8912, 0x8913, 0x8947, 0x8948, 0x8949, 0x894a, 0x894e, 0x8954,
    0x8955, 0x8956, 0x8957, 0x8958, 0x8959, 0x895a, 0x895b, 0x895c, 0x895d, 0x895e,
    0x8961, 0x88f0,
};

struct Arguments {
    const Word* values;
    Word count;

    Word operator[](unsigned index) const { return values[index]; }
    Int integer(unsigned index) const { return static_cast<Int>(values[index]); }
    float real(unsigned index) const {
        float value;
        std::memcpy(&value, values + index, sizeof value);
        return value;
    }
    template<class T> T* pointer(unsigned index) const { return reinterpret_cast<T*>(values[index]); }
    SpritePosition point(unsigned index) const { return {integer(index), integer(index + 1)}; }
    BitmapDamage rectangle(unsigned index) const {
        return {integer(index), integer(index + 1), integer(index + 2), integer(index + 3)};
    }
};

class SpriteEngine final : public play50::Subscriber {
public:
    ~SpriteEngine() override { destroySpriteScene(state_); }
    const char* __thiscall name() override { return "SpriteEngine"; }
    bool __thiscall initialize(Dispatch* host) override; // 0x10003B60
    void __thiscall uninitialize() override; // 0x10003F10
    Int __thiscall receive(Packet* packet, Word* result) override; // 0x10004240

private:
    SpriteLeaseState state_;
};

bool SpriteEngine::initialize(Dispatch* host) {
    if (!host || state_.dispatch) return false;
    initializeSpriteDisplay(state_, *host);
    for (Word command : commands) host->vtable->subscribe(host, this, command, 0);
    return true;
}

void SpriteEngine::uninitialize() {
    if (auto* host = state_.dispatch) {
        for (Word command : commands) host->vtable->unsubscribe(host, this, command, 0);
        state_.dispatch = nullptr;
    }
}

Int SpriteEngine::receive(Packet* packet, Word* result) {
    if (!packet || !result || packet->size < sizeof(Packet)) return 1;
    const Arguments a{reinterpret_cast<const Word*>(packet + 1), (packet->size - sizeof(Packet)) / sizeof(Word)};
    switch (packet->id) {
        case 0x88cd: if (a.count >= 1) *result = selectSpriteBacking(state_, a[0]); break;
        case 0x88ce: if (a.count >= 1) setBackgroundIndex(state_, a[0]); break;
        case 0x88cf: removeBitmaps(state_, 0, 0); break;
        case 0x88d0:
            if (a.count >= 5) placeBitmap(state_, a[0], a[1], static_cast<std::uint16_t>(a[4]), {}, a.point(2), 100.0);
            break;
        case 0x88d1: if (a.count >= 2) removeBitmaps(state_, a[0], a[1]); break;
        case 0x88d5:
            if (a.count >= 3) *result = queryBitmapSize(state_, a[0], a.pointer<Int>(1), a.pointer<Int>(2));
            break;
        case 0x88d7:
            if (a.count >= 8) *result = placeBitmap(state_, a[0], a[1], static_cast<std::uint16_t>(a[2]),
                                                   a.point(3), a.point(5), a.real(7));
            break;
        case 0x88e4: if (a.count >= 2) setSpriteDisplayOrigin(state_, a.point(0)); break;
        case 0x88e6: if (a.count >= 2) setSpriteTableResource(state_, a[0], a[1]); break;
        case 0x88e9:
            if (a.count >= 5) *result = reinterpret_cast<Word>(
                createSolidSprite(state_, a[0], a[1], a[2], a[3], static_cast<Byte>(a[4])));
            break;
        case 0x88ea: if (a.count >= 5) moveBitmap(state_, a[0], 0, a.point(1), a[3], a[4]); break;
        case 0x88ef: if (a.count >= 6) moveBitmap(state_, a[0], a[1], a.point(2), a[4], a[5]); break;
        case 0x88f0: if (a.count >= 3) setSpritePalette(a.pointer<const Byte>(0), a[1], a[2]); break;
        case 0x8900: if (a.count >= 5) blitSpriteRegion(state_, a[0], a[1], a.point(2), a.real(4)); break;
        case 0x8901: if (a.count >= 2) markSpriteDirty(state_, a[0], a[1]); break;
        case 0x8903:
            if (a.count >= 2 && a[0] < 16) {
                const auto* bytes = a.pointer<const Byte>(1);
                Word payload = 0;
                if (bytes && std::memcmp(bytes, "TBL1", 4) == 0) std::memcpy(&payload, bytes + 4, sizeof payload);
                if (payload <= (std::numeric_limits<Word>::max)() - 8)
                    setSpriteTable(state_, a[0], bytes, payload + 8);
            }
            break;
        case 0x8904: if (a.count >= 2) applySpriteTable(state_, a[0], a[1]); break;
        case 0x8906: if (a.count >= 2) remapSpriteTable(state_, a[0], a.pointer<const Byte>(1), 512); break;
        case 0x8907: if (a.count >= 8) floodSpriteRegion(state_, a[0], a[1], a[2], a[3], a[4], a[5]); break;
        case 0x8912: if (a.count >= 3) *result = readSpriteFile(state_, a[0], a[1], a[2]); break;
        case 0x8913: if (a.count >= 4) *result = writeSpriteFile(state_, a[0], a[1], a[2], a.pointer<Word>(3)); break;
        case 0x891c: presentSpriteFrame(state_); break;
        case 0x891d: if (a.count >= 4) invalidateSpriteRect(state_, a.rectangle(0)); break;
        case 0x8944: if (a.count >= 2) querySpriteDisplayOrigin(state_, a.pointer<Int>(0), a.pointer<Int>(1)); break;
        case 0x8945: if (a.count >= 2) *result = viewAtPoint(state_.first, a.integer(0), a.integer(1)); break;
        case 0x8947: if (a.count >= 2) *result = reinterpret_cast<Word>(findView(state_.first, a[0], a[1])); break;
        case 0x8948: if (a.count >= 6) invalidateBitmapRect(state_, a[0], a[1], a.rectangle(2)); break;
        case 0x8949:
            if (a.count >= 4 && a[3]) {
                const BitmapAcquirePacket request{{0x1c, 0x8949, 4}, a[0], a[1], a[2], a.pointer<sprstuff::PixelReply>(3)};
                acquireBitmap(state_, request, *result);
            }
            break;
        case 0x894a:
            if (a.count >= 3) releaseBitmap(state_, {{0x18, 0x894a, 3}, a[0], a[1], a[2]}, *result);
            break;
        case 0x894e:
            if (a.count >= 7) *result = reinterpret_cast<Word>(setSpriteColor(state_, a[0], a[1], a[2],
                a.integer(3), a.integer(4), a.integer(5), a.integer(6)));
            break;
        case 0x8954: if (a.count >= 4) setBackgroundArgb(state_, a[0], a[1], a[2], a[3]); break;
        case 0x8955: if (a.count >= 5) *result = cropSprite(state_, a[0], a.point(1), a[3], a[4]); break;
        case 0x8956:
        case 0x8957: if (a.count >= 2) requestBitmapStorage(state_, a[0], a[1], packet->id == 0x8956); break;
        case 0x8958: if (a.count >= 1) changeSpriteDisplayMode(state_, a[0]); break;
        case 0x8959:
            if (a.count >= 6) *result = reinterpret_cast<Word>(copySpriteRegion(state_, a[0], a[1], a.point(2), a[4], a[5]));
            break;
        case 0x895a:
            if (a.count >= 4) *result = describeSprites(state_, a.integer(0), a.pointer<SpriteDescription>(1), a.integer(2), a[3]);
            break;
        case 0x895b: if (a.count >= 2) *result = queryBitmapAlphaMode(state_, a[0], a[1]); break;
        case 0x895c:
            if (a.count >= 3) {
                if (auto* sprite = findView(state_.first, a[0], a[1])) setAlphaMode(*sprite, a[2]);
            }
            break;
        case 0x895d: if (a.count >= 1) freeBitmap({{0x10, 0x895d, 1}, a.pointer<Byte>(0)}); break;
        case 0x895e: if (a.count >= 1) state_.notifyBitmapChanges = a[0] != 0; break;
        case 0x8961:
            if (a.count >= 4) checkPoint(state_.first, static_cast<Int>(state_.displayWidth),
                static_cast<Int>(state_.displayHeight), a[0], a[1], a.integer(2), a.integer(3), *result);
            break;
    }
    return 1;
}

SpriteEngine engine; // 0x10003600

} // namespace
} // namespace nr2003::paintkit::spriteeng

extern "C" bool __stdcall InitSubscriber(nr2003::paintkit::play50::Dispatch* host) { // 0x100035B0
    return nr2003::paintkit::spriteeng::engine.initialize(host);
}

extern "C" void __cdecl DeInitSubscriber() { // 0x100035D0
    nr2003::paintkit::spriteeng::engine.uninitialize();
}

extern "C" const char* __cdecl GetName() { // 0x100035E0
    return nr2003::paintkit::spriteeng::engine.name();
}
