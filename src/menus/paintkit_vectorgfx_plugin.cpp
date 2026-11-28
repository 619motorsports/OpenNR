#include "paintkit_vectorgfx_draw.h"
#include "paintkit_vectorgfx_raster.h"

#include <windows.h>

#include <new>

namespace nr2003::paintkit::vectorgfx {
namespace {

class VectorGraphics final : public play50::Subscriber {
public:
    const char* __thiscall name() override { return "Vector graphics renderer"; } // 1000C0C0

    bool __thiscall initialize(play50::Dispatch* host) override { // 10004680
        host_ = host;
        if (!host_) return false;
        host_->vtable->subscribe(host_, this, 0x9dd0, 0x9de5);
        return true;
    }

    void __thiscall uninitialize() override { // 100046A0
        if (host_) host_->vtable->unsubscribe(host_, this, 0x9dd0, 0x9de5);
    }

    std::int32_t __thiscall receive(play50::Packet* packet, Word* result) override { // 10001000
        if (!packet || !result) return 0;
        return receiveVectorStyle(style_, *packet, *result) ||
               receiveVectorGeometry(staging_, style_, *packet) ||
               receiveVectorRecords(records_, style_, staging_, *packet, *result) ||
               receiveVectorDraw(*this, host_, draw_, style_, staging_, records_, raster, *packet, *result);
    }

private:
    static void raster(play50::Subscriber& subscriber, play50::Dispatch* host,
                       const VectorDrawState&, VectorRecords& records, Word bitmap, bool flush_per_record) {
        auto& self = static_cast<VectorGraphics&>(subscriber);
        rasterVectorBitmap(host, records, self.style_.primary_option, bitmap, flush_per_record);
    }

    play50::Dispatch* host_ = nullptr;
    VectorDrawState draw_;
    VectorStyleState style_;
    PolylineGeometry staging_;
    VectorRecords records_;
};

VectorGraphics* renderer;

} // namespace
} // namespace nr2003::paintkit::vectorgfx

extern "C" bool __stdcall InitSubscriber(nr2003::paintkit::play50::Dispatch* host) { // 1000BE20
    const auto renderer = nr2003::paintkit::vectorgfx::renderer;
    return renderer && renderer->initialize(host);
}

extern "C" void __cdecl DeInitSubscriber() { // 1000BE40
    if (const auto renderer = nr2003::paintkit::vectorgfx::renderer) renderer->uninitialize();
}

extern "C" const char* __cdecl GetName() { // 1000BE50
    const auto renderer = nr2003::paintkit::vectorgfx::renderer;
    return renderer ? renderer->name() : "Error: Vector graphics renderer class is not created.";
}

BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID) { // 1000BE70
    using namespace nr2003::paintkit::vectorgfx;
    if (reason == DLL_PROCESS_ATTACH && !renderer) renderer = new (std::nothrow) VectorGraphics;
    if (reason == DLL_PROCESS_DETACH) {
        delete renderer;
        renderer = nullptr;
    }
    return TRUE;
}
