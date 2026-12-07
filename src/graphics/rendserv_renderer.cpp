#include "../platform/msvc_alias.h"
#include "rendserv_renderer_state.h"
#include "rendserv_viewport_draw.h"
#include "../runtime/rts_startup.h"

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

namespace nr::graphics {

void __cdecl rendserv_seed_10029000(std::int32_t seed, std::uint32_t index);
using ExitCallback = void (__cdecl*)();

extern "C" {
extern const void* const rendserv_renderer_table_100344a8[134];
extern const void* const rendserv_renderer_base_table_100346c0[132];
std::int32_t __cdecl rendserv_subservices_init_10013810();
void __cdecl rendserv_subservices_drop_100139b0();
// The unused EDX parameter keeps the stock ECX receiver and single stack argument.
std::int32_t __fastcall rendserv_renderer_select_100060c0(RendservRenderer*, void*, void*);
void __fastcall rendserv_renderer_delete_selection_100060a0(RendservRenderer*, void*, void*);
void __cdecl rendserv_pure_call_10029160();
ExitCallback __cdecl rendserv_append_exit_10029169(ExitCallback);
bool __fastcall rendserv_false_10004df0();
std::uint32_t __fastcall rendserv_get_loading_class_name_10023650(const void*);
std::uint32_t __fastcall rendserv_get_loading_constructor_10005c10(const void*);
const char* __fastcall rendserv_profile_key_name_10005c20(const void*);

CRITICAL_SECTION rendserv_renderer_lock_10042220;
RendservRenderer* volatile rendserv_active_renderer_10042244;
RendservRenderer* volatile rendserv_published_renderer_10042250;
}

namespace {
using ServiceRelease = bool (__thiscall*)(void*);
using ServiceRetain = void (__thiscall*)(void*);
using ServiceDelete = void* (__thiscall*)(void*, std::uint32_t);

// The stock template starts with a zero byte in the zero-filled part of .data.
const volatile char empty_name_10042254[] = "";
constexpr std::uint32_t float_one = 0x3f800000;

// 10005d80. The last three writes are intentional, including the two repeated zeros.
void __cdecl default_state_10005d80(void* output) {
    auto* words = static_cast<volatile std::uint32_t*>(output);
    for (std::size_t i = 0; i != 22; ++i) words[i] = 0;
    words[9] = 0;
    words[10] = 0;
    words[11] = float_one;
}

// 10005da0. Outputs can alias, so their store order matters.
std::int32_t __cdecl default_values_10005da0(
    std::uint32_t* a, std::uint32_t* b, std::uint32_t* c, std::uint32_t* d,
    std::uint32_t* e, std::uint32_t* f, std::uint32_t* g, std::uint32_t* h,
    std::uint32_t* i, std::uint32_t* j, std::uint32_t* k) {
    *static_cast<volatile std::uint32_t*>(a) = 0;
    *static_cast<volatile std::uint32_t*>(b) = 0;
    *static_cast<volatile std::uint32_t*>(d) = 0;
    *static_cast<volatile std::uint32_t*>(c) = 0;
    *static_cast<volatile std::uint32_t*>(e) = 0;
    *static_cast<volatile std::uint32_t*>(g) = float_one;
    *static_cast<volatile std::uint32_t*>(f) = 0;
    *static_cast<volatile std::uint32_t*>(h) = 0;
    *static_cast<volatile std::uint32_t*>(j) = 0;
    *static_cast<volatile std::uint32_t*>(i) = float_one;
    *static_cast<volatile std::uint32_t*>(k) = 0;
    return 0;
}
} // namespace

extern "C" const void* const rendserv_service_base_10034370[2] = {
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
};

namespace {

const void* const mode_base_10034974[] = {
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
};

const void* const mode_table_10034454[] = {
    reinterpret_cast<const void*>(&rendserv_get_loading_class_name_10023650),
    reinterpret_cast<const void*>(&rendserv_get_loading_constructor_10005c10),
    reinterpret_cast<const void*>(&rendserv_profile_key_name_10005c20),
};

extern const void* const gdi_lifetime_10034948[3];
extern const void* const gdi_methods_10034954[8];

} // namespace

extern "C" __declspec(noinline) void __fastcall rendserv_service_ref_retain_100050f0(ServiceRef* ref) {
    ref->count = static_cast<std::int32_t>(static_cast<std::uint32_t>(ref->count) + 1u);
}

extern "C" __declspec(noinline) bool __fastcall rendserv_service_ref_release_10005100(ServiceRef* ref) {
    const auto count = static_cast<std::int32_t>(static_cast<std::uint32_t>(ref->count) - 1u);
    ref->count = count;
    if (count > 0)
        return false;
    reinterpret_cast<ServiceDelete>(const_cast<void*>(ref->table[2]))(ref, 1);
    return true;
}

extern "C" void* __fastcall delete_ref_100052d0(ServiceRef* ref, void*, std::uint32_t flags) {
    ref->table = rendserv_ref_base_10034430;
    if (flags & 1u) ::_memFree(ref);
    return ref;
}

extern "C" void __fastcall add_service_ref_10004c60(void* device) {
    rendserv_service_ref_retain_100050f0(reinterpret_cast<ServiceRef*>(static_cast<std::byte*>(device) + 4));
}

extern "C" bool __fastcall release_service_ref_10004c70(void* device) {
    return rendserv_service_ref_release_10005100(reinterpret_cast<ServiceRef*>(static_cast<std::byte*>(device) + 4));
}

extern "C" void __fastcall add_gdi_ref_10027d90(ServiceRef* ref) { rendserv_service_ref_retain_100050f0(ref); }
extern "C" bool __fastcall release_gdi_ref_10027da0(ServiceRef* ref) { return rendserv_service_ref_release_10005100(ref); }

namespace {

// 1000A270. Release modes before the secondary interface returns to its base table.
void destroy_gdi(RendererService& device) {
    device.table = gdi_methods_10034954;
    device.refs.table = gdi_lifetime_10034948;
    for (std::uint32_t n = 0; n < device.count; ++n) {
        if (auto* const mode = device.modes[n]) {
            mode->table = mode_table_10034454;
            ::_memFree(mode);
        }
        device.modes[n] = nullptr;
    }
    device.count = 0;
    if (auto* const modes = device.modes) ::_memFree(modes);
    device.modes = nullptr;
    device.refs.table = rendserv_ref_base_10034430;
}

void* __fastcall delete_gdi_1000a390(ServiceRef* ref, void*, std::uint32_t flags) {
    auto* const device = reinterpret_cast<RendererService*>(
        reinterpret_cast<std::byte*>(ref) - offsetof(RendererService, refs));
    destroy_gdi(*device);
    if (flags & 1u) ::_memFree(device);
    return device;
}

GdiMode* __fastcall get_mode_1000a340(RendererService* device, void*, std::uint32_t index) {
    return index < device->count ? device->modes[index] : nullptr;
}

const volatile char* __fastcall get_device_name_1000a360(RendererService* device) { return device->name; }
bool __fastcall get_device_ready_1000a370(RendererService* device) { return device->ready; }
const char* __fastcall get_device_type_1000a380(void*, void*, std::uint32_t) { return "GDI"; }

} // namespace

extern "C" const void* const rendserv_ref_base_10034430[3] = {
    reinterpret_cast<const void*>(&rendserv_service_ref_retain_100050f0),
    reinterpret_cast<const void*>(&rendserv_service_ref_release_10005100),
    reinterpret_cast<const void*>(&delete_ref_100052d0),
};

namespace {
const void* const gdi_lifetime_10034948[] = {
    reinterpret_cast<const void*>(&add_gdi_ref_10027d90), reinterpret_cast<const void*>(&release_gdi_ref_10027da0),
    reinterpret_cast<const void*>(&delete_gdi_1000a390),
};
const void* const gdi_methods_10034954[] = {
    reinterpret_cast<const void*>(&add_service_ref_10004c60), reinterpret_cast<const void*>(&release_service_ref_10004c70),
    reinterpret_cast<const void*>(&rendserv_profile_key_name_10005c20), reinterpret_cast<const void*>(&get_mode_1000a340),
    reinterpret_cast<const void*>(&get_device_name_1000a360), reinterpret_cast<const void*>(&get_device_ready_1000a370),
    reinterpret_cast<const void*>(&rendserv_false_10004df0), reinterpret_cast<const void*>(&get_device_type_1000a380),
};

template<class T> T* allocate_device_part(std::uint32_t size) {
    void* memory;
    return static_cast<int>(::_memAlloc(&memory, size)) != 0 ? static_cast<T*>(memory) : nullptr;
}

struct DriverNames {
    const void* const* volatile table;
    ServiceRef refs;
    volatile std::uint32_t count;
    volatile char names[16][0x80];
};
NR_ASSERT_LAYOUT_32((sizeof(DriverNames) == 0x810 && offsetof(DriverNames, names) == 0x10), "");

const volatile char* __fastcall get_driver_name_1000a2f0(
    const DriverNames* names, void*, std::uint32_t index) {
    return index < names->count ? names->names[index] : nullptr;
}

} // namespace

extern "C" void* __fastcall delete_driver_names_1000a310(ServiceRef* ref, void*, std::uint32_t flags) {
    ref->table = rendserv_ref_base_10034430;
    auto* const list = reinterpret_cast<std::byte*>(ref) - offsetof(DriverNames, refs);
    if (flags & 1) ::_memFree(list);
    return list;
}

namespace {

const void* const driver_names_ref_1003492c[] = {
    reinterpret_cast<const void*>(&add_gdi_ref_10027d90),
    reinterpret_cast<const void*>(&release_gdi_ref_10027da0),
    reinterpret_cast<const void*>(&delete_driver_names_1000a310),
};
const void* const driver_names_methods_10034938[] = {
    reinterpret_cast<const void*>(&add_service_ref_10004c60),
    reinterpret_cast<const void*>(&release_service_ref_10004c70),
    reinterpret_cast<const void*>(&rendserv_profile_key_name_10005c20),
    reinterpret_cast<const void*>(&get_driver_name_1000a2f0),
};

// 1000A0F0. Only a desktop depth of 16 or 32 advertises a mode.
std::int32_t load_gdi_mode(RendererService& device) {
    auto* const active = rendserv_active_renderer_10042244;
    const auto index = active->word_26;
    auto& slot = active->slots[index];
    const auto desktop = ::GetDesktopWindow();
    const auto dc = ::GetDC(desktop);
    const auto depth = ::GetDeviceCaps(dc, BITSPIXEL);
    ::ReleaseDC(desktop, dc);
    device.count = 0;
    slot.word_80 = 0;
    if (depth != 16 && depth != 32)
        return 0;
    slot.first_mode.width = 800;
    slot.first_mode.height = 600;
    slot.first_mode.depth = depth;
    slot.word_80 = 1;
    device.count = 0;
    device.modes = allocate_device_part<GdiMode*>(sizeof(GdiMode*));
    if (!device.modes)
        return 0;
    auto* const mode = allocate_device_part<GdiMode>(sizeof(GdiMode));
    if (mode != nullptr) {
        ::new (mode) GdiMode;
        mode->table = mode_base_10034974;
        mode->width = 0;
        mode->height = 0;
        mode->depth = 0;
        mode->slot = 0;
        mode->table = mode_table_10034454;
    }
    device.modes[0] = mode;
    if (!mode)
        return 0;
    mode->width = slot.first_mode.width;
    mode->height = slot.first_mode.height;
    mode->depth = slot.first_mode.depth;
    mode->slot = index;
    ++device.count;
    device.count = 1;
    return 1;
}

const volatile char* publish_gdi_driver_name(RendservRenderer* renderer) {
    auto& name = rendserv_active_renderer_10042244->slots[0].name;
    renderer->word_689e = 1;
    constexpr char stock_name[0x80] = "GDI";
    for (std::size_t n = 0; n < sizeof(stock_name); ++n)
        name[n] = stock_name[n];
    name[0x7f] = '\0';
    return name;
}
} // namespace

extern "C" std::int32_t __fastcall rendserv_get_driver_names_10009f30(
    RendservRenderer* renderer, void*, void** output) {
    auto* list = allocate_device_part<DriverNames>(sizeof(DriverNames));
    if (list) {
        ::new (list) DriverNames;
        list->table = rendserv_service_base_10034370;
        list->refs.count = 1;
        list->refs.table = rendserv_ref_base_10034430;
        list->count = 0;
        list->table = driver_names_methods_10034938;
        list->refs.table = driver_names_ref_1003492c;
    }
    *output = list;
    if (!list) return 0;
    publish_gdi_driver_name(renderer);
    rendserv_active_renderer_10042244->word_26 = 0;
    const auto count = renderer->word_689e;
    for (std::size_t i = 0; i < count; ++i) {
        const volatile char* source = renderer->slots[i].name;
        volatile char* destination = list->names[i];
        char byte;
        do {
            byte = *source++;
            *destination++ = byte;
        } while (byte != '\0');
    }
    list->count = count;
    return 1;
}

extern "C" std::int32_t __fastcall rendserv_initialize_gdi_1000a020(RendservRenderer* renderer) {
    const auto* name = publish_gdi_driver_name(renderer);
    auto* const device = allocate_device_part<RendererService>(sizeof(RendererService));
    if (device != nullptr) {
        ::new (device) RendererService;
        device->table = rendserv_service_base_10034370;
        device->refs.count = 1;
        device->refs.table = rendserv_ref_base_10034430;
        device->count = 0;
        device->modes = nullptr;
        device->ready = false;
        device->table = gdi_methods_10034954;
        device->refs.table = gdi_lifetime_10034948;
        std::size_t n = 0;
        char ch;
        do {
            ch = empty_name_10042254[n];
            device->name[n++] = ch;
        } while (ch != '\0');
    }
    renderer->service = device;
    if (!device)
        return 0;
    std::size_t n = 0;
    char ch;
    do {
        ch = name[n];
        device->name[n++] = ch;
    } while (ch != '\0');
    device->name[0x7f] = '\0';
    device->ready = true;
    return load_gdi_mode(*device);
}

namespace {
using ModeWord = std::uint32_t (__thiscall*)(const void*);
using ModeLookup = GdiMode* (__thiscall*)(RendererService*, std::uint32_t);
using CloseSelection = std::int32_t (__thiscall*)(RendservRenderer*);

std::int32_t __fastcall set_window_10005b60(GdiSelection* selection, void*, HWND window) {
    selection->window = window;
    return 1;
}

const void* const window_table_10034450[] = {reinterpret_cast<const void*>(&set_window_10005b60)};

GdiMode* volatile configured_mode_1004220c;
GdiSelection* volatile configured_selection_10042210;
volatile std::uint8_t selection_call_done_10042214;
volatile std::int32_t selection_call_result_10042218;

void release_surface(GdiSelection& selection) {
    if (auto* const surface = selection.surface)
        reinterpret_cast<ServiceDelete>(const_cast<void*>(surface->table[0]))(surface, 1);
    selection.surface = nullptr;
}

// 10005B70 and 10005BA0. Publish the result before marking completion.
std::int32_t close_surface(GdiSelection* selection) {
    configured_selection_10042210 = selection;
    configured_mode_1004220c = nullptr;
    selection_call_done_10042214 = 0;
    selection_call_result_10042218 = 0;
    release_surface(*configured_selection_10042210);
    selection_call_result_10042218 = 1;
    selection_call_done_10042214 = 1;
    return selection_call_result_10042218;
}

std::int32_t mode_field(const GdiMode& mode, unsigned slot) {
    return static_cast<std::int32_t>(
        reinterpret_cast<ModeWord>(const_cast<void*>(mode.table[slot]))(&mode));
}

// 10005980. Publish the new DIB before opening it.
bool allocate_surface(GdiSelection& selection, const GdiMode& mode) {
    selection.surface = rendserv_gdi_surface_allocate(&selection);
    if (selection.surface) {
        const auto height = mode_field(mode, 1);
        const auto width = mode_field(mode, 0);
        if (rendserv_gdi_surface_init_10007220(selection.surface, nullptr, selection.window,
                                               width, height, 24) != 0)
            return true;
    }
    release_surface(selection);
    return false;
}

bool open_surface(GdiSelection& selection, const GdiMode& mode) { // 100058A0
    const auto height = mode_field(mode, 1);
    const auto width = mode_field(mode, 0);
    ::SetWindowPos(selection.window, HWND_NOTOPMOST, 0, 0, width, height, SWP_NOMOVE);
    RECT measured;
    ::GetClientRect(selection.window, &measured);
    const auto borderWidth = mode_field(mode, 0) + measured.left - measured.right;
    const auto borderHeight = mode_field(mode, 1) + measured.top - measured.bottom;
    const auto outerHeight = mode_field(mode, 1) + borderHeight;
    const auto outerWidth = mode_field(mode, 0) + borderWidth;
    ::SetWindowPos(selection.window, HWND_NOTOPMOST, 0, 0, outerWidth, outerHeight, SWP_NOMOVE);
    ::GetClientRect(selection.window, &selection.client);
    if (!allocate_surface(selection, mode))
        return false;
    selection.mode.width = mode.width;
    selection.mode.height = mode.height;
    selection.mode.depth = mode.depth;
    selection.mode.slot = mode.slot;
    return true;
}

std::int32_t change_surface(GdiSelection* selection, GdiMode* mode) { // 10005BC0
    configured_selection_10042210 = selection;
    configured_mode_1004220c = mode;
    selection_call_done_10042214 = 0;
    selection_call_result_10042218 = 0;
    auto* const candidate = configured_mode_1004220c;
    auto* const target = configured_selection_10042210;
    selection_call_result_10042218 = open_surface(*target, *candidate);
    selection_call_done_10042214 = 1;
    return selection_call_result_10042218;
}

std::int32_t find_selection_mode(GdiSelection& selection) { // 10005A40
    ::GetClientRect(selection.window, &selection.client);
    if (selection.surface)
        return 1;
    auto* const device = rendserv_active_renderer_10042244->service;
    if (!device)
        return 0;
    for (int pass = 0; pass != 2; ++pass) {
        const auto count = static_cast<std::int32_t>(
            reinterpret_cast<ModeWord>(const_cast<void*>(device->table[2]))(device));
        for (std::int32_t index = 0; index < count; ++index) {
            auto* const mode = reinterpret_cast<ModeLookup>(const_cast<void*>(device->table[3]))(device, index);
            const auto width = rendserv_active_renderer_10042244->width;
            if (static_cast<std::uint32_t>(mode_field(*mode, 0)) != width)
                continue;
            const auto height = rendserv_active_renderer_10042244->height;
            if (static_cast<std::uint32_t>(mode_field(*mode, 1)) != height)
                continue;
            if (pass == 0) {
                const auto depth = rendserv_active_renderer_10042244->depth;
                if (static_cast<std::uint32_t>(mode_field(*mode, 2)) != depth)
                    continue;
            }
            if (change_surface(&selection, mode) == 1)
                return 1;
        }
    }
    return 0;
}

struct GdiState {
    const void* const* volatile table;
    volatile std::uint32_t entries, enabled;
    volatile std::uint8_t flags[5];
};
GdiState gdi_state_100422ac;

void reset_gdi_state(GdiState& state) { // 1000A520
    state.entries = 256;
    state.enabled = 1;
    for (auto& flag : state.flags)
        flag = 0;
}

extern const void* const gdi_state_table_10034994[1];

void* __fastcall delete_gdi_state_1000a540(GdiState* state, void*, unsigned flags) {
    state->table = gdi_state_table_10034994;
    if (flags & 1u) ::_memFree(state);
    return state;
}

const void* const gdi_state_table_10034994[] = {reinterpret_cast<const void*>(&delete_gdi_state_1000a540)};

void __cdecl shutdown_gdi_state_1000a510() {
    gdi_state_100422ac.table = gdi_state_table_10034994;
}
} // namespace

extern "C" void __cdecl rendserv_init_gdi_state_1000a4b0() {
    gdi_state_100422ac.table = gdi_state_table_10034994;
    reset_gdi_state(gdi_state_100422ac);
    rendserv_append_exit_10029169(shutdown_gdi_state_1000a510);
}

extern "C" void* __fastcall rendserv_construct_selection_10005780(
    void* receiver, void*, HWND window, std::uint32_t display, std::uint32_t, std::uint32_t) {
    auto* const selection = ::new (receiver) GdiSelection;
    selection->window = window;
    selection->flags = 2;
    selection->display = display;
    selection->mode.width = 0;
    selection->mode.height = 0;
    selection->mode.depth = 0;
    selection->mode.slot = 0;
    selection->mode.table = mode_table_10034454;
    selection->surface = nullptr;
    selection->table = window_table_10034450;
    return selection;
}

extern "C" void* __fastcall rendserv_create_selection_10006060(
    RendservRenderer* renderer, void*, HWND window, std::uint32_t display,
    std::uint32_t height, std::uint32_t depth) {
    void* storage = renderer;
    if (!::_memAlloc(&storage, sizeof(GdiSelection)) || !storage) return nullptr;
    return rendserv_construct_selection_10005780(storage, nullptr, window, display, height, depth);
}

extern "C" void* __fastcall rendserv_create_window_selection_10006040(
    RendservRenderer* renderer, void*, HWND window) {
    using Create = void* (__thiscall*)(RendservRenderer*, HWND, unsigned, unsigned, unsigned);
    return reinterpret_cast<Create>(const_cast<void*>(renderer->table[0]))(renderer, window, 3, 1, 0);
}

namespace {
void discard_mode_resources(RendservRenderer* renderer) {
    using Reset = void (__thiscall*)(RendservRenderer*);
    reinterpret_cast<Reset>(const_cast<void*>(renderer->table[96]))(renderer);
}

std::int32_t change_selected_mode(GdiSelection& selection, GdiMode* mode) { // 0x100057E0
    GdiMode previous{mode_table_10034454, selection.mode.width, selection.mode.height,
                     selection.mode.depth, selection.mode.slot};
    if (previous.slot != mode->slot) return 0;
    if (previous.width == mode->width && previous.height == mode->height && previous.depth == mode->depth)
        return 1;
    discard_mode_resources(rendserv_active_renderer_10042244);
    close_surface(&selection);
    const auto result = change_surface(&selection, mode);
    if (result != 1) {
        close_surface(&selection);
        change_surface(&selection, &previous);
    }
    return result;
}
} // namespace

extern "C" void* __fastcall rendserv_change_selection_mode_100069d0(
    RendservRenderer* renderer, void*, GdiMode* mode) {
    auto* const selected = static_cast<GdiSelection*>(renderer->selection);
    if (!selected || change_selected_mode(*selected, mode) != 1) return nullptr;
    const auto* const methods = renderer->table;
    const auto height = mode_field(*mode, 1);
    const auto width = mode_field(*mode, 0);
    using SetViewport = void (__thiscall*)(RendservRenderer*, unsigned, unsigned, unsigned, unsigned);
    reinterpret_cast<SetViewport>(const_cast<void*>(methods[3]))(renderer, 0, 0, width, height);
    discard_mode_resources(renderer);
    rendserv_enable_clip_100061e0(rendserv_active_renderer_10042244);
    return renderer->selection;
}

extern "C" std::int32_t __fastcall rendserv_renderer_select_100060c0(
    RendservRenderer* renderer, void*, void* value) {
    if (!renderer->service && rendserv_initialize_gdi_1000a020(rendserv_active_renderer_10042244) != 1)
        return 0;
    if (value == nullptr) {
        if (renderer->selection != nullptr) {
            reinterpret_cast<CloseSelection>(const_cast<void*>(renderer->table[0x44 / 4]))(renderer);
            renderer->selection = nullptr;
        }
        return 1;
    }
    const auto result = find_selection_mode(*static_cast<GdiSelection*>(value));
    if (result == 1) {
        renderer->selection = value;
        reset_gdi_state(gdi_state_100422ac);
    }
    return result;
}

extern "C" void __fastcall rendserv_renderer_delete_selection_100060a0(
    RendservRenderer*, void*, void* value) {
    if (auto* const selection = static_cast<GdiSelection*>(value)) {
        selection->table = window_table_10034450;
        close_surface(selection);
        selection->window = nullptr;
        selection->mode.table = mode_table_10034454;
        ::_memFree(selection);
    }
}

extern "C" std::int32_t __fastcall rendserv_renderer_get_gdi_10006a40(
    RendservRenderer* renderer, void*, void** output) {
    if (!renderer->service && rendserv_initialize_gdi_1000a020(rendserv_active_renderer_10042244) != 1)
        return 0;
    auto* const device = renderer->service;
    if (!device)
        return 0;
    reinterpret_cast<ServiceRetain>(const_cast<void*>(device->table[0]))(device);
    auto* const retained = renderer->service;
    *output = retained;
    return retained != nullptr;
}

// 10005e20. Do not clear the unused bytes or move the table switch.
__declspec(noinline) RendservRenderer* RendservRenderer::initialize_10005e20() {
    table = rendserv_renderer_base_table_100346c0;
    state_defaults = default_state_10005d80;
    value_defaults = default_values_10005da0;
    flag_10 = 0;
    flag_11 = 0;
    width = 800;
    height = 600;
    depth = 16;
    word_1e = 0;
    word_22 = 0;
    word_26 = 0;
    flag_32 = 0;
    word_45 = 0;
    word_49 = 0;
    for (auto& slot : slots) {
        slot.word_80 = 0;
        std::size_t i = 0;
        char ch;
        do {
            ch = empty_name_10042254[i];
            slot.name[i] = ch;
            ++i;
        } while (ch != '\0');
    }
    word_68a6 = float_one;
    word_68ae = float_one;
    word_689e = 0;
    service = nullptr;
    word_68b2 = 0;
    selection = nullptr;
    flag_68ba = 0;
    table = rendserv_renderer_table_100344a8;
    word_39 = 0;
    word_35 = 0;
    word_41 = 480;
    word_3d = 640;
    word_45 = 0;
    word_49 = 0;
    word_4d = 0;
    word_51 = 0;
    word_55 = 640;
    word_59 = 480;
    flag_5d = 0;
    rendserv_seed_10029000(2, 0);
    ::InitializeCriticalSection(&rendserv_renderer_lock_10042220);
    return this;
}

// 10005f40. Save the selection before restoring the table. The selection call can clear it.
void RendservRenderer::destroy_10005f40() {
    void* const saved_selection = selection;
    table = rendserv_renderer_table_100344a8;
    if (saved_selection != nullptr) {
        rendserv_renderer_select_100060c0(this, nullptr, nullptr);
        rendserv_renderer_delete_selection_100060a0(this, nullptr, saved_selection);
    }
    auto* const saved_service = service;
    if (saved_service != nullptr)
        reinterpret_cast<ServiceRelease>(const_cast<void*>(saved_service->table[1]))(saved_service);
    service = nullptr;
    ::DeleteCriticalSection(&rendserv_renderer_lock_10042220);
    word_22 = 0;
    rendserv_active_renderer_10042244 = nullptr;
}

// 10005d50. The CRT entry wrapper calls this; it is not the PE entry point.
extern "C" BOOL WINAPI rendserv_dll_main_10005d50(HINSTANCE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_DETACH && rendserv_active_renderer_10042244 != nullptr) {
        ::ChangeDisplaySettingsA(nullptr, 0);
        rendserv_active_renderer_10042244 = nullptr;
    }
    return TRUE;
}

// 10005fa0, export 49.
extern "C" std::int32_t __cdecl rendserv_renderer_bind_10005fa0(void** output) {
    void* volatile* const output_slot = output;
    rendserv_active_renderer_10042244 = nullptr;
    *output_slot = nullptr;
    if (rendserv_subservices_init_10013810() != 1) return 0;

    // Stock passes the address of its incoming output argument's stack home.
    // This local preserves that home's initial value without depending on compiler stack layout.
    void* allocation_home = output;
    if (static_cast<int>(::_memAlloc(&allocation_home, sizeof(RendservRenderer))) == 0 ||
        allocation_home == nullptr) {
        rendserv_active_renderer_10042244 = nullptr;
        *output_slot = nullptr;
        return 0;
    }
    auto* const renderer = (::new (allocation_home) RendservRenderer)->initialize_10005e20();
    rendserv_active_renderer_10042244 = renderer;
    if (renderer == nullptr) {
        *output_slot = nullptr;
        return 0;
    }
    *output_slot = renderer;
    rendserv_published_renderer_10042250 = renderer;
    return 1;
}

// 10006010, export 50. Stock leaves the published pointer unchanged.
extern "C" void __cdecl rendserv_renderer_unbind_10006010() {
    rendserv_subservices_drop_100139b0();
    auto* const renderer = rendserv_active_renderer_10042244;
    if (renderer != nullptr) {
        renderer->destroy_10005f40();
        ::_memFree(renderer);
        rendserv_active_renderer_10042244 = nullptr;
    }
}

extern "C" {
// 100063A0 and 100063D0. The object stores lower and upper bounds.
void __fastcall rendserv_set_viewport_100063a0(RendservRenderer* renderer, void*,
                                               std::uint32_t x, std::uint32_t y,
                                               std::uint32_t width, std::uint32_t height) {
    renderer->word_39 = y;
    renderer->word_41 = y + height;
    renderer->word_35 = x;
    renderer->word_3d = x + width;
}

void __fastcall rendserv_get_viewport_100063d0(
    const RendservRenderer* renderer, void*, volatile std::uint32_t* x, volatile std::uint32_t* y,
    volatile std::uint32_t* width, volatile std::uint32_t* height) {
    const auto left = renderer->word_35;
    *x = left;
    const auto top = renderer->word_39;
    *y = top;
    const auto right = renderer->word_3d;
    const auto bottom = renderer->word_41;
    *width = right - left;
    *height = bottom - top;
}

void __fastcall rendserv_set_origin_10006400(
    RendservRenderer* renderer, void*, std::uint32_t x, std::uint32_t y) {
    renderer->word_45 = x;
    renderer->word_49 = y;
}

void __fastcall rendserv_get_origin_10006420(
    const RendservRenderer* renderer, void*, volatile std::uint32_t* output) {
    const auto x = renderer->word_45;
    const auto y = renderer->word_49;
    output[0] = x;
    output[1] = y;
}

void __fastcall rendserv_get_clip_10006470(
    const RendservRenderer* renderer, void*, volatile std::uint32_t* x, volatile std::uint32_t* y,
    volatile std::uint32_t* width, volatile std::uint32_t* height) {
    *x = renderer->word_4d;
    *y = renderer->word_51;
    *width = renderer->word_55;
    *height = renderer->word_59;
}

volatile std::uint32_t rendserv_draw_color_1004221c;

void __cdecl rendserv_init_draw_color_100064a0() {
    auto* const color = reinterpret_cast<volatile std::uint8_t*>(&rendserv_draw_color_1004221c);
    for (unsigned i = 0; i != 4; ++i)
        color[i] = 0xff;
}

void __fastcall rendserv_set_draw_color_100064d0(void*, void*, const std::uint32_t* color) {
    rendserv_draw_color_1004221c = *color;
}

bool __fastcall rendserv_is_selection_10006140(const RendservRenderer* renderer, void*, const void* value) {
    return renderer->selection == value;
}

void* __fastcall rendserv_get_selection_10006160(const RendservRenderer* renderer) {
    return renderer->selection;
}

bool __fastcall rendserv_selection_has_window_10006170(void*, void*, const GdiSelection* selection,
                                                       HWND window) {
    return selection != nullptr && selection->window == window;
}

std::int32_t __fastcall rendserv_selection_mode_available_10006190(RendservRenderer*, void*, unsigned, unsigned) {
    return 1;
}

void __fastcall rendserv_discard_mode_resources_100061b0(RendservRenderer*) {}

std::int32_t __fastcall rendserv_renderer_close_selection_10006a30() { return 1; }

void __fastcall rendserv_configure_mode_10006990(
    RendservRenderer* renderer, void*, std::uint32_t, std::uint32_t option, std::uint32_t slot,
    std::uint32_t width, std::uint32_t height, std::uint32_t depth, std::uint32_t flags, std::uint32_t) {
    renderer->word_1e = option;
    renderer->flag_10 = static_cast<std::uint8_t>(flags);
    renderer->width = width;
    renderer->height = height;
    renderer->flag_32 = 0;
    renderer->depth = depth;
    renderer->word_26 = slot;
}

void* __fastcall rendserv_selected_surface_10006ca0(const RendservRenderer* renderer) {
    return renderer->selection;
}

std::uint8_t __fastcall rendserv_renderer_flag_10006cd0(const RendservRenderer* renderer) {
    return renderer->flag_68ba;
}

std::uint8_t __fastcall rendserv_renderer_flag_10006d00(const RendservRenderer* renderer) {
    return renderer->flag_68bb;
}

std::uint32_t __fastcall rendserv_get_state_word_10006d10(const RendservRenderer* renderer) {
    return renderer->word_68aa;
}

void __fastcall rendserv_set_state_word_10006d20(RendservRenderer* renderer, void*, std::uint32_t word) {
    renderer->word_68aa = word;
}

float __fastcall rendserv_get_scale_10006d30(const RendservRenderer* renderer) {
    const auto bits = renderer->word_68ae;
    float scale;
    std::memcpy(&scale, &bits, sizeof(scale));
    return scale;
}

void __fastcall rendserv_set_scale_10006d40(RendservRenderer* renderer, void*, std::uint32_t bits) {
    renderer->word_68ae = bits;
}

float __fastcall rendserv_get_bias_10006d50(const RendservRenderer* renderer) {
    const auto bits = renderer->word_68b2;
    float bias;
    std::memcpy(&bias, &bits, sizeof(bias));
    return bias;
}

void __fastcall rendserv_set_bias_10006d60(RendservRenderer* renderer, void*, std::uint32_t bits) {
    renderer->word_68b2 = bits;
}
}
} // namespace nr::graphics
