#include "paintkit_play50_resources.h"
#include "paintkit_play50_view.h"

#include <memory>

namespace {
using namespace nr2003::paintkit::play50;

struct Play50Module {
    DispatchOwner catalog;
    PlayView view{catalog};
    std::unique_ptr<Subscriber> loader{createPluginLoader()};
    Dispatch* host = nullptr;
};

Play50Module play50;
} // namespace

extern "C" Dispatch* __cdecl GetAP() { // 0x10007250
    return play50.catalog.dispatch();
}

extern "C" bool __stdcall InitSubscriber(Dispatch* host) { // 0x100071B0
    play50.host = host;
    initializePluginLoader(play50.loader.get(), host);
    play50.catalog.initializeResourceSubscriber(host);
    return play50.view.initialize(host);
}

extern "C" void __cdecl DeInitSubscriber() { // 0x10007200
    play50.view.uninitialize();
    // Stock registers PlayDoc again before the loader unregisters.
    play50.catalog.initializeResourceSubscriber(play50.host);
    uninitializePluginLoader(play50.loader.get());
}
