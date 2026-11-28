#include "paintkit_sprstuff_channels.h"
#include "paintkit_sprstuff_images.h"
#include "paintkit_sprstuff_modes.h"
#include "paintkit_sprstuff_outline.h"
#include "paintkit_sprstuff_pair.h"
#include "paintkit_sprstuff_registration.h"
#include "paintkit_sprstuff_single.h"
#include "paintkit_sprstuff_transform.h"

#include <windows.h>

#include <new>

namespace nr2003::paintkit::sprstuff {
namespace {

struct Arguments {
    const Word* words;
    Word count;
    Word operator[](unsigned i) const noexcept { return words[i]; }
    Int integer(unsigned i) const noexcept { return static_cast<Int>(words[i]); }
    template<class T> T* pointer(unsigned i) const noexcept { return reinterpret_cast<T*>(words[i]); }
};

SingleRaster single(const Arguments& a, Word mask, Int mask_x, Int mask_y, Word mode, Int setting) {
    return {a[0], a.integer(5), a.integer(6), a.integer(7), a.integer(8),
            a[1], a[2], a[3], a[4], a[9], mask, mask_x, mask_y, mode, setting};
}

PairRaster pair(const Arguments& a, Word flags, Word mask, Int mask_x, Int mask_y,
                Word mode, Int threshold) {
    return {a[0], a[1], a.integer(2), a.integer(3), a.integer(4), a.integer(5),
            a.integer(6), a.integer(7), a.integer(8), a.integer(9),
            flags, mask, mask_x, mask_y, mode, threshold};
}

class SpriteStuff final : public SpriteStuffSubscriber {
public:
    Int __thiscall receive(play50::Packet* packet, Word* result) override;

private:
    OutlineCache outlines_;
};

// 1001F0F0. The handled flag is separate from the result word.
Int SpriteStuff::receive(play50::Packet* packet, Word* result) {
    if (!packet || !result || packet->size < sizeof *packet) return 0;
    const Arguments a{reinterpret_cast<const Word*>(packet + 1), (packet->size - sizeof *packet) / sizeof(Word)};
    switch (packet->id) {
        case 0x88e5:
            if (a.count >= 3) affineTransform(dispatch(), a[0], a[1], a.pointer<float>(2));
            break;
        case 0x894f:
            if (a.count >= 15) {
                rasterSingle(dispatch(), single(a, a[10], a.integer(11), a.integer(12), a[13], a.integer(14)));
                *result = 1;
            }
            break;
        case 0x8950:
            if (a.count >= 16) *result = rasterPair(dispatch(), pair(a, a[10], a[11], a.integer(12),
                                                                   a.integer(13), a[14], a.integer(15)));
            break;
        case 0x8951:
            if (a.count >= 7) *result = readPixel(dispatch(), a[0], a.integer(1), a.integer(2),
                                                  a.pointer<Word>(3), a.pointer<Word>(4), a.pointer<Word>(5),
                                                  a.pointer<Word>(6));
            break;
        case 0x8952:
            if (a.count >= 7) *result = updatePixel(dispatch(), a[0], a.integer(1), a.integer(2),
                                                    a.integer(3), a.integer(4), a.integer(5), a.integer(6));
            break;
        case 0x8953: {
            const bool pattern = packet->argumentCount > 13;
            if (a.count >= (pattern ? 15u : 13u)) {
                channelRaster(dispatch(), a[0], a[1], a.integer(2), a.integer(3), a.integer(4), a.integer(5),
                              a[6], a.integer(7), a.integer(8), a.integer(9), a.integer(10),
                              a.pointer<Int>(11), a.pointer<Int>(12), pattern ? a.integer(13) : 0,
                              pattern ? a.pointer<const Word>(14) : nullptr);
                *result = 1;
            }
            break;
        }
        case 0x8962:
            if (a.count >= 5) reflectTurn(dispatch(), a[0], a[1], a[2] != 0, a[3] != 0, a.integer(4));
            break;
        case 0x896c:
            if (a.count >= 6) *result = alphaBounds(dispatch(), a[0], a.pointer<Word>(1), a.pointer<Word>(2),
                                                    a.pointer<Word>(3), a.pointer<Word>(4), a.integer(5));
            break;
        case 0x896d:
            if (a.count >= 12) {
                rasterSingle(dispatch(), single(a, 0, 0, 0, a[10], a.integer(11)));
                *result = 1;
            }
            break;
        case 0x896e:
            if (a.count >= 13) *result = rasterPair(dispatch(), pair(a, a[10], 0, 0, 0, a[11], a.integer(12)));
            break;
        case 0x896f:
            if (a.count >= 14) { rasterMode(dispatch(), a.words); *result = 1; }
            break;
        case 0x8970:
            if (a.count >= 13) {
                rasterSingle(dispatch(), single(a, a[10], a.integer(11), a.integer(12), 2, 0));
                *result = 1;
            }
            break;
        case 0x8971:
            if (a.count >= 10) *result = rasterPair(dispatch(), {a[0], a[1], a.integer(2), a.integer(3),
                a.integer(4), a.integer(5), a.integer(6), a.integer(7), a.integer(4), a.integer(5),
                a[8], 0, 0, 0, a[9], 0});
            break;
        case 0x8972:
            if (a.count >= 5) *result = writeImage(dispatch(), a[0], a[1], a[2], a.integer(3), a.pointer<const Word>(4));
            break;
        case 0x8973: case 0x8974: {
            const bool developer_data = packet->id == 0x8974;
            if (a.count >= (developer_data ? 5u : 4u)) *result = readImage(dispatch(), a[0], a[1], a.pointer<Word>(2),
                a.pointer<Word>(3), developer_data ? a.pointer<Word>(4) : nullptr);
            break;
        }
        case 0x8975:
            if (a.count >= 17) *result = rasterPairArray(dispatch(), pair(a, a[10], a[11], a.integer(12),
                a.integer(13), a[14], a.integer(15)), a.pointer<const Int>(2), a.pointer<const Int>(3), a.integer(16));
            break;
        case 0x8976:
            if (a.count >= 3) *result = outlines_.build(dispatch(), a[0], a[1], a[2]);
            break;
        case 0x8977:
            if (a.count >= 7) *result = outlines_.paint(dispatch(), a[0], a.integer(1), a[2], a.integer(3),
                                                        a.integer(4), a[5], a[6]);
            break;
        case 0x8978:
            if (a.count >= 1) *result = outlines_.free(a.integer(0));
            break;
        case 0x8979: *result = outlines_.reset(); break;
        default: return 0;
    }
    return 1;
}

SpriteStuff* receiver;

} // namespace
} // namespace nr2003::paintkit::sprstuff

extern "C" bool __stdcall InitSubscriber(nr2003::paintkit::play50::Dispatch* host) { // 10023570
    using namespace nr2003::paintkit::sprstuff;
    return host && initializeSubscriber(receiver, host);
}

extern "C" void __cdecl DeInitSubscriber() { // 10023590
    using namespace nr2003::paintkit::sprstuff;
    deinitializeSubscriber(receiver);
}

extern "C" const char* __cdecl GetName() { // 100235A0
    using namespace nr2003::paintkit::sprstuff;
    return subscriberName(receiver);
}

BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID) { // 100235C0
    using namespace nr2003::paintkit::sprstuff;
    if (reason == DLL_PROCESS_ATTACH && !receiver) receiver = new (std::nothrow) SpriteStuff;
    if (reason == DLL_PROCESS_DETACH) {
        delete receiver;
        receiver = nullptr;
    }
    return TRUE;
}
