#include "../platform/msvc_alias.h"
#include "dxg_renderer_dispatch.h"
#include "pixels.h"
#include "runtime/rts.h"

#include <cstring>
#include <new>

namespace nr::graphics {

struct TextureConfig;
extern volatile TextureConfig dxg_texture_config_100b5c14;
extern const DxgRendererDispatch<1> dxg_texture_record_table_10097010;
extern volatile std::uint32_t dxg_texture_pool_100ab098;
extern volatile std::uint32_t dxg_d3d_textures_100b7c28[];
extern volatile float dxg_startup_ratio_100b7c24;

std::int32_t __cdecl allocate_dxg_bitmap_10001290(PixelSurface**, std::uint32_t, std::int32_t, std::int32_t);
void __cdecl free_dxg_bitmap_10001f90(void*);
std::int32_t __fastcall populate_dxg_generated_texture_10018180(
    void*, void*, PixelSurface*, std::uint8_t, std::uint8_t, std::uint8_t, std::uint8_t, float, std::int32_t);
std::int32_t __stdcall begin_dxg_render_to_surface_scene_10065a3f(void*, void*, const void*);
std::int32_t __stdcall end_dxg_render_to_surface_scene_10065c79(void*);

const char* volatile dxg_generated_texture_name_format_100a9df4 = "**no share %d**";

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

constexpr Int invalid_call = static_cast<Int>(0x8876086cu);
constexpr Int out_of_memory = static_cast<Int>(0x8007000eu);
constexpr Int failed = static_cast<Int>(0x80004005u);
constexpr Int no_interface = static_cast<Int>(0x80004002u);

constexpr unsigned reset_child_field = 0x9d92;
constexpr unsigned child_texture = 4;
constexpr unsigned child_render_to_surface = 8;
constexpr unsigned child_surface = 0xc;

struct SurfaceDescription {
    Word format, type, usage, pool, size, multisample, width, height;
};
NR_ASSERT_LAYOUT_32((sizeof(SurfaceDescription) == 0x20), "");

template<class T> T load(const void* object, unsigned offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof value);
    return value;
}

template<class T> void store(void* object, unsigned offset, T value) {
    std::memcpy(static_cast<Byte*>(object) + offset, &value, sizeof value);
}

template<class Call> Call method(const void* object, unsigned offset) {
    return load<Call>(load<const void*>(object, 0), offset);
}

using ComReference = Word (__stdcall*)(void*);

struct RenderToSurfaceTable {
    Int (__stdcall* query_interface)(void*, const void*, void**);
    ComReference add_ref;
    ComReference release;
    Int (__stdcall* get_device)(void*, void**);
    Int (__stdcall* get_description)(void*, void*);
    Int (__stdcall* begin_scene)(void*, void*, const void*);
    Int (__stdcall* end_scene)(void*);
    Int (__stdcall* on_lost_device)(void*);
    Int (__stdcall* on_reset_device)(void*);
};
NR_ASSERT_LAYOUT_32((sizeof(RenderToSurfaceTable) == 0x24), "");

struct RenderToSurfaceDescription {
    Word width, height, format;
    Int depth_stencil;
    Word depth_stencil_format;
};
NR_ASSERT_LAYOUT_32((sizeof(RenderToSurfaceDescription) == 0x14), "");

struct SurfaceViewport {
    Word x, y, width, height;
    float min_z, max_z;
};
NR_ASSERT_LAYOUT_32((sizeof(SurfaceViewport) == 0x18), "");

struct RenderToSurface {
    const RenderToSurfaceTable* table;
    Word references;
    void* device;
    RenderToSurfaceDescription description;
    void* scratch_render_target;
    void* saved_render_target;
    void* depth_stencil;
    void* saved_depth_stencil;
    void* destination;
    Word destination_is_render_target;
    Word state_block;
    SurfaceViewport viewport;
};
NR_ASSERT_LAYOUT_32((sizeof(RenderToSurface) == 0x54 &&
              offsetof(RenderToSurface, references) == 0x04 &&
              offsetof(RenderToSurface, device) == 0x08 &&
              offsetof(RenderToSurface, description) == 0x0c &&
              offsetof(RenderToSurface, scratch_render_target) == 0x20 &&
              offsetof(RenderToSurface, destination) == 0x30 &&
              offsetof(RenderToSurface, state_block) == 0x38), "");

extern const RenderToSurfaceTable dxg_render_to_surface_table_1009b4b8;

// 10001020..1000103C. The RTS allocator receives the size in both its arguments.
void* allocate_dxg_object_10001020(Word size) {
    void* allocation = reinterpret_cast<void*>(size);
    return ::_memAlloc(&allocation, size) != 0 ? allocation : nullptr;
}

// 10065E15..10065E3B. Leave the description, destination flag and viewport untouched.
RenderToSurface* construct_dxg_render_to_surface_10065e15(void* storage) {
    auto* const self = ::new (storage) RenderToSurface;
    self->table = &dxg_render_to_surface_table_1009b4b8;
    self->references = 1;
    self->device = nullptr;
    self->scratch_render_target = nullptr;
    self->saved_render_target = nullptr;
    self->depth_stencil = nullptr;
    self->saved_depth_stencil = nullptr;
    self->destination = nullptr;
    self->state_block = 0;
    return self;
}

// 100659A6..100659F4. Keep the device before storing the description.
Int initialize_dxg_render_to_surface_100659a6(RenderToSurface* self, void* device, Word width,
                                              Word height, Word format, Int depth_stencil,
                                              Word depth_stencil_format) {
    if (!device) return invalid_call;
    if (self->device) return failed;
    self->device = device;
    method<ComReference>(device, 4)(device);
    self->description = {width, height, format, depth_stencil, depth_stencil_format};
    return 0;
}

void release_and_clear(void*& slot) {
    if (auto* object = slot) {
        method<ComReference>(object, 8)(object);
        slot = nullptr;
    }
}

// 10065D31..10065DA6. Release surfaces before deleting the state block.
Int __stdcall lose_dxg_render_to_surface_device_10065d31(void* object) {
    auto* const self = static_cast<RenderToSurface*>(object);
    release_and_clear(self->scratch_render_target);
    release_and_clear(self->saved_render_target);
    release_and_clear(self->depth_stencil);
    release_and_clear(self->saved_depth_stencil);
    release_and_clear(self->destination);
    if (const Word state_block = self->state_block) {
        if (auto* const device = self->device) {
            using DeleteStateBlock = Int (__stdcall*)(void*, Word);
            method<DeleteStateBlock>(device, 0xe0)(device, state_block);
        }
        self->state_block = 0;
    }
    return 0;
}

// 10065DAC..10065DCD and 10065220..1006523B.
RenderToSurface* delete_dxg_render_to_surface_10065220(RenderToSurface* self, Word flags) {
    self->table = &dxg_render_to_surface_table_1009b4b8;
    lose_dxg_render_to_surface_device_10065d31(self);
    release_and_clear(self->device);
    self->~RenderToSurface();
    if (flags & 1) ::_memFree(self);
    return self;
}

// 10076A21..10076A2D and 10065E3C..10065E5A. Native counts are not interlocked.
Word __stdcall add_ref_dxg_d3dx_object_10076a21(void* object) {
    const Word references = load<Word>(object, 4) + 1;
    store(object, 4, references);
    return references;
}

Word __stdcall release_dxg_render_to_surface_10065e3c(void* object) {
    auto* const self = static_cast<RenderToSurface*>(object);
    const Word references = --self->references;
    if (!references) delete_dxg_render_to_surface_10065220(self, 1);
    return references;
}

// 10065DCE..10065E14. The caller must supply a writable output, even on failure.
Int __stdcall query_dxg_render_to_surface_interface_10065dce(void* object, const void* iid, void** out) {
    constexpr Byte unknown[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0xc0, 0, 0, 0, 0, 0, 0, 0x46};
    constexpr Byte render_to_surface[16] = {
        0x90, 0x5b, 0xdf, 0x82, 0x4e, 0xe3, 0x6e, 0x49, 0xac, 0x1c, 0x62, 0x11, 0x7a, 0x6a, 0x59, 0x13};
    store(out, 0, static_cast<void*>(nullptr));
    if (std::memcmp(iid, unknown, sizeof unknown) != 0 &&
        std::memcmp(iid, render_to_surface, sizeof render_to_surface) != 0) return no_interface;
    store(out, 0, object);
    method<ComReference>(object, 4)(object);
    return 0;
}

// 100659F5..10065A1A. Return an owned device reference.
Int __stdcall get_dxg_render_to_surface_device_100659f5(void* object, void** out) {
    if (!out) return invalid_call;
    const auto* const self = static_cast<const RenderToSurface*>(object);
    store(out, 0, self->device);
    auto* const device = self->device;
    method<ComReference>(device, 4)(device);
    return 0;
}

// 10065A1B..10065A3E. The native copy writes five dwords in increasing order.
Int __stdcall get_dxg_render_to_surface_description_10065a1b(void* object, void* out) {
    if (!out) return invalid_call;
    const auto* const self = static_cast<const RenderToSurface*>(object);
    for (unsigned offset = 0; offset < sizeof self->description; offset += sizeof(Word)) {
        store(out, offset, load<Word>(&self->description, offset));
    }
    return 0;
}

// 10065DA7..10065DAB. Render targets are created lazily, not on reset.
Int __stdcall reset_dxg_render_to_surface_device_10065da7(void*) { return 0; }

// 1009B4B8..1009B4DB. The two scene slots retain their own native method identities.
const RenderToSurfaceTable dxg_render_to_surface_table_1009b4b8{
    query_dxg_render_to_surface_interface_10065dce, add_ref_dxg_d3dx_object_10076a21,
    release_dxg_render_to_surface_10065e3c, get_dxg_render_to_surface_device_100659f5,
    get_dxg_render_to_surface_description_10065a1b, begin_dxg_render_to_surface_scene_10065a3f,
    end_dxg_render_to_surface_scene_10065c79, lose_dxg_render_to_surface_device_10065d31,
    reset_dxg_render_to_surface_device_10065da7,
};

void initialize_texture_record(void* record) {
    store(record, 0x24, std::uint16_t{1});
    store(record, 0x26, std::uint16_t{1});
    store(record, 4, Word{1});
    for (unsigned offset = 8; offset <= 0x18; offset += 4) store(record, offset, Word{0});
    store(record, 0x28, Word{0});
    store(record, 0x30, Word{0});
    store(record, 0x34, Byte{0});
    store(record, 0x35, Word{0});
    store(record, 0x3d, Word{0});
    store(record, 0x41, Byte{0});
    store(record, 0, &dxg_texture_record_table_10097010);
}

void* texture_from_slot(Int index) {
    // Slot -1 overlaps the startup ratio in the native layout.
    const Word raw = index == -1 ? __builtin_bit_cast(Word, dxg_startup_ratio_100b7c24)
                                 : dxg_d3d_textures_100b7c28[index];
    return reinterpret_cast<void*>(raw);
}
} // namespace

// 100652A0..1006531B. Only the success path writes the caller's output.
Int __stdcall create_dxg_render_to_surface_100652a0(void* device, Word width, Word height, Word format,
                                                   Int depth_stencil, Word depth_stencil_format, void** out) {
    if (!device || !out) return invalid_call;
    void* const storage = allocate_dxg_object_10001020(sizeof(RenderToSurface));
    if (!storage) return out_of_memory;

    auto* const self = construct_dxg_render_to_surface_10065e15(storage);
    const Int result = initialize_dxg_render_to_surface_100659a6(
        self, device, width, height, format, depth_stencil, depth_stencil_format);
    if (result < 0) {
        delete_dxg_render_to_surface_10065220(self, 1);
        return result;
    }
    store(out, 0, static_cast<void*>(self));
    return 0;
}

// 10065A3F..10065C78. Keep the existing targets until the device accepts new ones.
Int __stdcall begin_dxg_render_to_surface_scene_10065a3f(void* object, void* surface, const void* viewport) {
    if (!surface) return invalid_call;
    auto& self = *static_cast<RenderToSurface*>(object);
    if (self.destination) return failed;

    SurfaceDescription description;
    method<Int (__stdcall*)(void*, SurfaceDescription*)>(surface, 0x20)(surface, &description);
    const auto width = self.description.width;
    const auto height = self.description.height;
    if (description.format != self.description.format || description.width != width ||
        description.height != height) return failed;

    const Word is_render_target = description.usage & 1;
    self.destination_is_render_target = is_render_target;
    if (viewport) {
        auto& bounds = self.viewport;
        for (unsigned offset = 0; offset < sizeof bounds; offset += sizeof(Word)) {
            store(&bounds, offset, load<Word>(viewport, offset));
        }
        if (bounds.x + bounds.width > width || bounds.y + bounds.height > self.description.height) {
            return invalid_call;
        }
    } else {
        self.viewport.x = 0;
        self.viewport.min_z = 0.0f;
        self.viewport.y = 0;
        self.viewport.width = width;
        self.viewport.max_z = 1.0f;
        self.viewport.height = height;
    }

    using DeviceCall = Int (__stdcall*)(void*);
    using CreateTarget = Int (__stdcall*)(void*, Word, Word, Word, Word, Int, void**);
    using CreateDepth = Int (__stdcall*)(void*, Word, Word, Word, Word, void**);
    using Viewport = Int (__stdcall*)(void*, const SurfaceViewport*);
    using BlockOutput = Int (__stdcall*)(void*, Word*);
    using StateBlock = Int (__stdcall*)(void*, Word);
    using ReadTarget = Int (__stdcall*)(void*, void**);
    using BindTargets = Int (__stdcall*)(void*, void*, void*);

    if (!self.scratch_render_target && !is_render_target) {
        auto* device = self.device;
        const Int status = method<CreateTarget>(device, 0x64)(device, width, self.description.height,
            self.description.format, 0, 1, &self.scratch_render_target);
        if (status < 0) return status;
    }
    if (!self.depth_stencil && self.description.depth_stencil) {
        auto* device = self.device;
        const Int status = method<CreateDepth>(device, 0x68)(device, self.description.width,
            self.description.height, self.description.depth_stencil_format, 0, &self.depth_stencil);
        if (status < 0) return status;
    }
    if (!self.state_block) {
        auto* device = self.device;
        method<DeviceCall>(device, 0xd0)(device);
        device = self.device;
        method<Viewport>(device, 0xa0)(device, &self.viewport);
        device = self.device;
        method<BlockOutput>(device, 0xd4)(device, &self.state_block);
    }

    release_and_clear(self.saved_render_target);
    release_and_clear(self.saved_depth_stencil);
    auto* device = self.device;
    method<StateBlock>(device, 0xdc)(device, self.state_block);
    device = self.device;
    method<ReadTarget>(device, 0x80)(device, &self.saved_render_target);
    device = self.device;
    method<ReadTarget>(device, 0x84)(device, &self.saved_depth_stencil);

    auto* target = self.destination_is_render_target ? surface : self.scratch_render_target;
    device = self.device;
    const Int bind = method<BindTargets>(device, 0x7c)(device, target, self.depth_stencil);
    if (bind < 0) return bind;

    device = self.device;
    const Int view = method<Viewport>(device, 0xa0)(device, &self.viewport);
    Int begin = 0;
    if (view >= 0) {
        device = self.device;
        begin = method<DeviceCall>(device, 0x88)(device);
        if (begin >= 0) {
            self.destination = surface;
            method<ComReference>(surface, 4)(surface);
            return 0;
        }
    }

    device = self.device;
    method<BindTargets>(device, 0x7c)(device, self.saved_render_target, self.saved_depth_stencil);
    if (view >= 0) {
        device = self.device;
        method<StateBlock>(device, 0xd8)(device, self.state_block);
    }
    release_and_clear(self.saved_render_target);
    release_and_clear(self.saved_depth_stencil);
    return view < 0 ? view : begin;
}

// 10065C79..10065D30. EndScene and CopyRects do not supply the return code.
Int __stdcall end_dxg_render_to_surface_scene_10065c79(void* object) {
    auto& self = *static_cast<RenderToSurface*>(object);
    if (!self.destination) return failed;
    auto* device = self.device;
    method<Int (__stdcall*)(void*)>(device, 0x8c)(device);
    if (!self.destination_is_render_target) {
        const auto& view = self.viewport;
        const Word rect[4] = {view.x, view.y, view.x + view.width, view.y + view.height};
        device = self.device;
        using Copy = Int (__stdcall*)(void*, void*, const Word*, Word, void*, const Word*);
        method<Copy>(device, 0x70)(device, self.scratch_render_target, rect, 1, self.destination, rect);
    }
    device = self.device;
    method<Int (__stdcall*)(void*, void*, void*)>(device, 0x7c)(device,
        self.saved_render_target, self.saved_depth_stencil);
    device = self.device;
    method<Int (__stdcall*)(void*, Word)>(device, 0xd8)(device, self.state_block);
    release_and_clear(self.saved_render_target);
    release_and_clear(self.saved_depth_stencil);
    release_and_clear(self.destination);
    return 0;
}

// 100090D0..1000913D. The two COM calls write the surface and describe it in place.
void __fastcall setup_dxg_reset_child_surface_100090d0(void* child) {
    const auto* const texture_record = load<const void*>(child, child_texture);
    if (!texture_record) return;

    auto* const bytes = static_cast<Byte*>(child);
    auto* const texture = texture_from_slot(load<Int>(texture_record, 0x8e));
    if (!texture) return;
    using GetSurfaceLevel = Int (__stdcall*)(void*, Word, void**);
    if (method<GetSurfaceLevel>(texture, 0x3c)(texture, 0, reinterpret_cast<void**>(bytes + child_surface)) < 0)
        return;

    auto* const surface = load<void*>(child, child_surface);
    if (!surface) return;
    SurfaceDescription description;
    using GetDescription = Int (__stdcall*)(void*, SurfaceDescription*);
    if (method<GetDescription>(surface, 0x20)(surface, &description) < 0) return;

    const auto* const context = load<const DxgRenderContext*>(dxg_active_renderer_100b5aa0, 0x96a4);
    auto* const device = context ? load<void*>(context, 0x32) : nullptr;
    if (!device) return;
    create_dxg_render_to_surface_100652a0(device, description.width, description.height, description.format,
                                        0, 0, reinterpret_cast<void**>(bytes + child_render_to_surface));
}

// 10008F80..100090BC. Always set up the surface after the texture attempt.
void __fastcall rebuild_dxg_reset_child_10008f80(void* child) {
    void* record;
    if (::_memAlloc(&record, 0x42) && record) {
        initialize_texture_record(record);
        auto* renderer = dxg_active_renderer_100b5aa0;
        PixelSurface* bitmap;
        // Native passes the allocator output to the builder without checking status.
        allocate_dxg_bitmap_10001290(&bitmap, 6, load<Int>(renderer, 0x9dab), load<Int>(renderer, 0x9daf));

        const auto* const previous_format = dxg_generated_texture_name_format_100a9df4;
        dxg_generated_texture_name_format_100a9df4 = "**dynlight %d**";
        if (populate_dxg_generated_texture_10018180(record, nullptr, bitmap, 1, 1, 0, 1, 3.0f, 0) == 1) {
            void* reference = nullptr;
            const auto* const config = reinterpret_cast<const volatile Byte*>(&dxg_texture_config_100b5c14);
            if (config[0x37]) dxg_texture_pool_100ab098 = 0;
            renderer = dxg_active_renderer_100b5aa0;
            using Bind = Word (__thiscall*)(DxgRenderer*, void**, const void*, Byte);
            method<Bind>(renderer, 0xf4)(renderer, &reference, record, 1);
            dxg_texture_pool_100ab098 = 1;
            store(child, child_texture, reference ? static_cast<Byte*>(reference) - 0x34 : nullptr);
        }
        dxg_generated_texture_name_format_100a9df4 = previous_format;
        free_dxg_bitmap_10001f90(bitmap);

        const Word remaining = load<Word>(record, 4) - 1;
        store(record, 4, remaining);
        if (static_cast<Int>(remaining) <= 0) {
            using Delete = void* (__thiscall*)(void*, Word);
            method<Delete>(record, 0)(record, 1);
        }
    }
    setup_dxg_reset_child_surface_100090d0(child);
}

// 10009140..1000916C. Release the helper before releasing its target surface.
void __fastcall release_dxg_reset_child_surfaces_10009140(void* child) {
    using Release = Word (__stdcall*)(void*);
    if (auto* helper = load<void*>(child, child_render_to_surface)) {
        method<Release>(helper, 8)(helper);
        store(child, child_render_to_surface, static_cast<void*>(nullptr));
    }
    if (auto* surface = load<void*>(child, child_surface)) {
        method<Release>(surface, 8)(surface);
        store(child, child_surface, static_cast<void*>(nullptr));
    }
}

// 10009170..10009190. Release the retained texture through its embedded view.
void __fastcall release_dxg_reset_child_10009170(void* child) {
    release_dxg_reset_child_surfaces_10009140(child);
    if (auto* texture = load<Byte*>(child, child_texture)) {
        auto* const view = texture + 8;
        using Release = void (__thiscall*)(void*);
        method<Release>(view, 4)(view);
        store(child, child_texture, static_cast<void*>(nullptr));
    }
}

// 1000CDDA..1000CDFE and 1000CDFF..1000CE23. The renderer field is unaligned.
void __fastcall resume_dxg_reset_child_1000cdda(DxgRenderer* renderer) {
    if (auto* child = load<void*>(renderer, reset_child_field)) rebuild_dxg_reset_child_10008f80(child);
}

void __fastcall suspend_dxg_reset_child_1000cdff(DxgRenderer* renderer) {
    if (auto* child = load<void*>(renderer, reset_child_field)) release_dxg_reset_child_10009170(child);
}

} // namespace nr::graphics
