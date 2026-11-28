#include "ogl_depth_atlas.h"
#include "ogl_compiled_state.h"
#include "ogl_renderer_module.h"
#include "ogl_texture_interface.h"

#include <intrin.h>

namespace nr::graphics {
const char* __cdecl ogl_compiled_name_10016ea0();
bool __fastcall test_ogl_resource_instance_child_10022c20(void*);
void __fastcall forward_ogl_geometry_words_1002dbe0(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);

// The frame at 1004D440 installs 1004C7A0 here at 1004DFDC and clears it at 1004E152.
void (__cdecl* volatile ogl_material_ref_hook_1016d96c)() = nullptr;
// Shared with the original geometry's material selector at 1002DEA0.
volatile std::int32_t ogl_material_ref_stage_1016d970 = 0;

// rend_ogl.dll 1004C7A0: environment pass callback.
void __cdecl reset_ogl_material_ref_pass_1004c7a0() {
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);
    ogl_frame_field<std::int32_t>(ogl_material_draw_view_10071aa0, 0) = -1;
    ogl_frame_field<void*>(ogl_configuration_masks_1016d960, 8) = nullptr;
}

// rend_ogl.dll 10015522, 20 bytes.
float __fastcall read_ogl_renderer_projection_10015522(void* object) {
    return ogl_frame_field<float>(object, 0x6F3);
}
// rend_ogl.dll 100157D0, 10 bytes.
std::uint32_t __fastcall set_ogl_renderer_atlas_100157d0(void* object, void*, std::uint32_t value) {
    ogl_frame_field<std::uint32_t>(object, 0x6F) = value;
    return value;
}
// rend_ogl.dll 10015BE0, 10 bytes.
void* __fastcall read_ogl_instance_bounds_10015be0(void* object) {
    return static_cast<std::uint8_t*>(ogl_frame_field<void*>(object, 0x474)) + 0x44;
}
// rend_ogl.dll 10015BF0, 3 bytes.
float __fastcall read_ogl_instance_x_10015bf0(void* object) { return ogl_frame_field<float>(object, 0); }
// rend_ogl.dll 10015C00, 4 bytes.
float __fastcall read_ogl_instance_y_10015c00(void* object) { return ogl_frame_field<float>(object, 4); }
// rend_ogl.dll 10015C10, 4 bytes.
float __fastcall read_ogl_instance_z_10015c10(void* object) { return ogl_frame_field<float>(object, 8); }
// rend_ogl.dll 10015C20, 4 bytes.
float __fastcall read_ogl_instance_height_10015c20(void* object) { return ogl_frame_field<float>(object, 0x14); }
// rend_ogl.dll 10015C30, 4 bytes.
void* __fastcall read_ogl_instance_matrix_10015c30(void* object) { return static_cast<std::uint8_t*>(object) + 0x60; }
// rend_ogl.dll 10015C40, 13 bytes.
void* __fastcall read_ogl_instance_geometry_bounds_10015c40(void* object) {
    auto* state = ogl_frame_field<void*>(object, 0x474);
    return static_cast<std::uint8_t*>(ogl_frame_field<void*>(state, 0x40)) + 0x10;
}
// rend_ogl.dll 10015C50, 7 bytes.
void* __fastcall read_ogl_instance_state_10015c50(void* object) { return ogl_frame_field<void*>(object, 0x474); }

namespace {
template<class Method> Method method_at(void* object, std::size_t slot) {
    auto* table = ogl_frame_field<const std::uint8_t*>(object, 0);
    return *reinterpret_cast<Method const volatile*>(table + slot);
}
inline void push_instance_transform(void* object) {
    auto* bytes = static_cast<std::uint8_t*>(object);
    push_ogl_frustum_frame_1004c020(ogl_frustum_plane_manager_1017a914, nullptr, bytes + 0x44, bytes + 0x60);
    glPushMatrix();
    const auto z = ogl_frame_field<std::uint32_t>(object, 0x4C);
    const auto y = ogl_frame_field<std::uint32_t>(object, 0x48);
    const auto x = ogl_frame_field<std::uint32_t>(object, 0x44);
    // Pass raw float words without an extra x87 load/store.
    using Translate = void (__stdcall*)(std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Translate>(&glTranslatef)(x, y, z);
    const auto rz = ogl_frame_field<std::uint32_t>(object, 0x5C);
    const auto ry = ogl_frame_field<std::uint32_t>(object, 0x58);
    const auto rx = ogl_frame_field<std::uint32_t>(object, 0x54);
    const auto angle = ogl_frame_field<std::uint32_t>(object, 0x50);
    using Rotate = void (__stdcall*)(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Rotate>(&glRotatef)(angle, rx, ry, rz);
}
inline void pop_instance_transform() {
    glPopMatrix();
    pop_ogl_frustum_frame_1004c070(ogl_frustum_plane_manager_1017a914);
}
}
// rend_ogl.dll 1001FFA0, 107 bytes.
void __fastcall draw_ogl_compiled_pass8_1001ffa0(void* object) {
    if (!(ogl_frame_field<std::uint32_t>(object, 0xC) & 8)) return;
    push_instance_transform(object);
    auto* resource = ogl_frame_field<void*>(object, 0x40);
    method_at<void (__thiscall*)(void*)>(resource, 0x10)(resource);
    pop_instance_transform();
}
// rend_ogl.dll 100201C0, 107 bytes.
void __fastcall draw_ogl_compiled_pass16_100201c0(void* object) {
    if (!(ogl_frame_field<std::uint32_t>(object, 0xC) & 0x10)) return;
    push_instance_transform(object);
    auto* resource = ogl_frame_field<void*>(object, 0x40);
    method_at<void (__thiscall*)(void*)>(resource, 0xC)(resource);
    pop_instance_transform();
}
// rend_ogl.dll 10020010, 102 bytes.
bool __fastcall draw_ogl_compiled_instance_10020010(void* object) {
    push_instance_transform(object);
    auto* resource = ogl_frame_field<void*>(object, 0x40);
    const auto result = method_at<bool (__thiscall*)(void*)>(resource, 0x14)(resource);
    pop_instance_transform();
    return result;
}
// rend_ogl.dll 100224B0, 27 bytes. The hook can replace the state pointer.
bool __fastcall draw_ogl_instance_100224b0(void* object) {
    auto* hook = ogl_frame_field<void*>(object, 0x470);
    method_at<void (__thiscall*)(void*, void*)>(hook, 8)(hook, object);
    auto* state = ogl_frame_field<void*>(object, 0x474);
    return method_at<bool (__thiscall*)(void*)>(state, 0x14)(state);
}
// rend_ogl.dll 100224D0, 65 bytes. Keep the checked rectangle across the hook.
void __fastcall capture_ogl_instance_100224d0(void* object, void*, void* rectangle) {
    auto* state = ogl_frame_field<void*>(object, 0x474);
    if (!state) return;
    auto* hook = ogl_frame_field<void*>(object, 0x470);
    if (!hook || !rectangle) return;
    if (!(ogl_frame_field<std::uint32_t>(state, 0xC) & 0x80)) return;
    method_at<void (__thiscall*)(void*, void*)>(hook, 8)(hook, object);
    state = ogl_frame_field<void*>(object, 0x474);
    method_at<void (__thiscall*)(void*, void*)>(state, 0x18)(state, rectangle);
}
// rend_ogl.dll 100220F0, 55 bytes.
std::uint32_t __fastcall select_ogl_instance_samples_100220f0(
    void* object, void*, void* selector, std::uint32_t before, std::uint32_t after, void* output) {
    if (!selector) return 0;
    auto* state = ogl_frame_field<void*>(object, 0x474);
    if (!state) return 0;
    return select_ogl_atlas_samples_100425e0(selector, nullptr, reinterpret_cast<std::uintptr_t>(state), before, after, static_cast<std::uint8_t*>(object) + 0x54, static_cast<void**>(output));
}
// rend_ogl.dll 1001E3C0, 58 bytes. Scalar callbacks can replace the list and its count.
void __fastcall reset_ogl_instance_scalars_1001e3c0(void* object) {
    if (!ogl_frame_field<void*>(object, 0x3C)) return;
    if (ogl_frame_field<std::int32_t>(object, 0x40) <= 0) return;
    std::uint32_t index = 0;
    std::uint32_t offset = 0;
    do {
        auto* rows = ogl_frame_field<void*>(object, 0x3C);
        auto* scalar = ogl_frame_field<void*>(rows, offset);
        if (scalar) method_at<void (__thiscall*)(void*, std::uint32_t)>(scalar, 0)(scalar, 0);
        const auto count = ogl_frame_field<std::int32_t>(object, 0x40);
        ++index;
        offset += 12;
        if (static_cast<std::int32_t>(index) >= count) break;
    } while (true);
}
// rend_ogl.dll 1001E330, 130 bytes. Keep the unrounded x87 product and native IDIV.
__declspec(noinline) void __fastcall update_ogl_instance_scalars_1001e330(void* object, void*, const double* volatile timer) {
    if (!timer || !ogl_frame_field<void*>(object, 0x3C)) return;
    if (ogl_frame_field<std::int32_t>(object, 0x40) <= 0) return;
    std::uint32_t index = 0;
    std::uint32_t offset = 0;
    do {
        auto* row = static_cast<std::uint8_t*>(ogl_frame_field<void*>(object, 0x3C)) + offset;
        auto* scalar = ogl_frame_field<void*>(row, 0);
        if (scalar) {
            const auto setter = method_at<void (__thiscall*)(void*, std::uint32_t)>(scalar, 0);
            const auto stamp = timer;
            std::int32_t remainder;
            __asm {
                mov esi, row
                mov edx, stamp
                fld dword ptr [esi + 8]
                fmul qword ptr [edx]
                call truncate_ogl_x87_10059614
                cdq
                idiv dword ptr [esi + 4]
                mov remainder, edx
                push ecx
                mov ecx, scalar
                fild remainder
                fstp dword ptr [esp]
                call setter
            }
        }
        const auto count = ogl_frame_field<std::int32_t>(object, 0x40);
        ++index;
        offset += 12;
        if (static_cast<std::int32_t>(index) >= count) break;
    } while (true);
}

namespace {
using Word = std::uint32_t;
using Draw = void (__thiscall*)(void*);
using SetMaterial = void (__thiscall*)(void*, Word);
using ThreeWords = void (__thiscall*)(void*, Word, Word, Word);
using Table = const void* const*;

std::uint8_t* bytes_at(void* object, std::size_t offset) {
    return static_cast<std::uint8_t*>(object) + offset;
}

void* material_bank(void* material) { return ogl_frame_field<void*>(material, 0x5C); }
void* material_for_stage(void* bank, std::int32_t stage) {
    return ogl_frame_field<void*>(bank, 8u + 4u * static_cast<Word>(stage));
}

void* stage_record(void* bank, std::int32_t stage) {
    return bytes_at(bank, 0x24u + 0x1Cu * static_cast<Word>(stage));
}

bool visible_material_ref(void* self) {
    return test_ogl_atlas_bounds_1004b670(ogl_frustum_plane_manager_1017a914, nullptr, bytes_at(self, 0x10));
}

template<std::size_t Slot> void draw_original(void* self) {
    auto* original = ogl_frame_field<void*>(self, 0x30);
    method_at<Draw>(original, Slot)(original);
}

// The single-stage branch retains the initial material pointer, but samples the
// bank and selected-stage global again after each virtual material setter.
bool select_material_ref_stage(void* material, void* bank, std::int32_t stage, std::int32_t count) {
    if (stage >= count) return false;
    auto* row = stage_record(bank, stage);
    const auto flags = ogl_frame_field<Word>(row, 0);
    const auto mask = ogl_frame_field<Word>(ogl_configuration_masks_1016d960, 0);
    ogl_frame_field<void*>(ogl_depth_atlas_view_1016d974, 0) = row;
    if (flags & mask) return false;

    auto* const current = material_for_stage(material_bank(material), stage);
    if (ogl_frame_field<void*>(ogl_configuration_masks_1016d960, 8) != current) {
        for (std::int32_t i = 0; i <= stage; ++i) {
            auto* item = material_for_stage(material_bank(material), i);
            // SETNE AL leaves the upper three bytes of the stage word intact.
            const auto argument = (static_cast<Word>(stage) & ~0xFFu) | static_cast<Word>(i != stage);
            method_at<SetMaterial>(item, 0xC)(item, argument);
            stage = ogl_frame_field<std::int32_t>(ogl_material_draw_view_10071aa0, 0);
        }
        ogl_frame_field<void*>(ogl_configuration_masks_1016d960, 8) =
            material_for_stage(material_bank(material), stage);
    }
    if (const auto hook = ogl_material_ref_hook_1016d96c) hook();
    return true;
}

// In the all-stage branches, either callback can change the current stage.
std::int32_t bind_material_ref_stage(void* bank, std::int32_t stage) {
    auto* row = stage_record(bank, stage);
    auto* item = material_for_stage(bank, stage);
    ogl_frame_field<void*>(ogl_depth_atlas_view_1016d974, 0) = row;
    if (ogl_frame_field<void*>(ogl_configuration_masks_1016d960, 8) != item) {
        method_at<SetMaterial>(item, 0xC)(item, 0);
        stage = ogl_material_ref_stage_1016d970;
        ogl_frame_field<void*>(ogl_configuration_masks_1016d960, 8) = item;
    }
    if (const auto hook = ogl_material_ref_hook_1016d96c) {
        hook();
        stage = ogl_material_ref_stage_1016d970;
    }
    return stage;
}

Word material_ref_stage_flags() {
    return ogl_frame_field<Word>(ogl_frame_field<void*>(ogl_depth_atlas_view_1016d974, 0), 0);
}

// rend_ogl.dll 10026380: material-ref pass 8.
void __fastcall draw_material_ref_pass8_10026380(void* self) {
    if (!(ogl_frame_field<Word>(self, 0xC) & 8u) || !visible_material_ref(self)) return;
    auto* material = ogl_frame_field<void*>(self, 0x2C);
    auto stage = ogl_frame_field<std::int32_t>(ogl_material_draw_view_10071aa0, 0);
    ogl_material_ref_stage_1016d970 = stage;
    auto* bank = material_bank(material);
    const auto count = ogl_frame_field<std::int32_t>(bank, 0x1C);
    if (stage != -1) {
        if (select_material_ref_stage(material, bank, stage, count)) draw_original<0x10>(self);
        return;
    }
    auto mask = ogl_frame_field<Word>(ogl_configuration_masks_1016d960, 0);
    ogl_material_ref_stage_1016d970 = stage = 0;
    while (stage < count) {
        stage = bind_material_ref_stage(material_bank(ogl_frame_field<void*>(self, 0x2C)), stage);
        const auto flags = material_ref_stage_flags();
        if (!(mask & flags)) {
            if (flags & 4u) mask |= 8u;
            draw_original<0x10>(self);
            stage = ogl_material_ref_stage_1016d970;
        }
        ogl_material_ref_stage_1016d970 = ++stage;
    }
}

void set_material_ref_combiner(void* self) {
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, 0x8570);
    // Native tint layout stores alpha before the three colors.
    auto* tint = ogl_frame_field<void*>(self, 0x34);
    const Word rgba[]{ogl_frame_field<Word>(tint, 4), ogl_frame_field<Word>(tint, 8),
                      ogl_frame_field<Word>(tint, 0xC), ogl_frame_field<Word>(tint, 0)};
    glTexEnvfv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_COLOR, reinterpret_cast<const GLfloat*>(rgba));
    glTexEnvf(GL_TEXTURE_ENV, 0x8571, 8448.0f);
    glTexEnvf(GL_TEXTURE_ENV, 0x8580, 5890.0f);
    glTexEnvf(GL_TEXTURE_ENV, 0x8590, 768.0f);
    glTexEnvf(GL_TEXTURE_ENV, 0x8581, 34167.0f);
    glTexEnvf(GL_TEXTURE_ENV, 0x8591, 768.0f);
    glTexEnvf(GL_TEXTURE_ENV, 0x8572, 8448.0f);
    glTexEnvf(GL_TEXTURE_ENV, 0x0D1C, 2.0f);
    glTexEnvf(GL_TEXTURE_ENV, 0x8588, 5890.0f);
    glTexEnvf(GL_TEXTURE_ENV, 0x8598, 770.0f);
    glTexEnvf(GL_TEXTURE_ENV, 0x8589, 34166.0f);
    glTexEnvf(GL_TEXTURE_ENV, 0x8599, 770.0f);
}

// rend_ogl.dll 100264E0: material-ref pass 16 and optional stage-zero combiner.
void __fastcall draw_material_ref_pass16_100264e0(void* self) {
    if (!(ogl_frame_field<Word>(self, 0xC) & 0x10u) || !visible_material_ref(self)) return;
    auto* material = ogl_frame_field<void*>(self, 0x2C);
    auto stage = ogl_frame_field<std::int32_t>(ogl_material_draw_view_10071aa0, 0);
    ogl_material_ref_stage_1016d970 = stage;
    auto* bank = material_bank(material);
    const auto count = ogl_frame_field<std::int32_t>(bank, 0x1C);
    if (stage != -1) {
        if (select_material_ref_stage(material, bank, stage, count)) draw_original<0xC>(self);
        return;
    }
    auto mask = ogl_frame_field<Word>(ogl_configuration_masks_1016d960, 0);
    ogl_material_ref_stage_1016d970 = stage = 0;
    while (stage < count) {
        stage = bind_material_ref_stage(material_bank(ogl_frame_field<void*>(self, 0x2C)), stage);
        if (stage == 0 && ogl_frame_field<void*>(self, 0x34) && ogl_frame_field<Word>(self, 0x38)) {
            if (!ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, 0x14))
                ogl_frame_field<Word>(self, 0x38) = 0;
            if (ogl_frame_field<std::uint8_t>(self, 0x38) & 1u) {
                set_material_ref_combiner(self);
                stage = ogl_material_ref_stage_1016d970;
            }
        }
        const auto flags = material_ref_stage_flags();
        if (!(mask & flags)) {
            if (flags & 4u) mask |= 8u;
            draw_original<0xC>(self);
            stage = ogl_material_ref_stage_1016d970;
            if (stage == 0 && ogl_frame_field<void*>(self, 0x34) && (ogl_frame_field<Word>(self, 0x38) & 1u)) {
                glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
                const GLfloat white[]{1.0f, 1.0f, 1.0f, 1.0f};
                glTexEnvfv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_COLOR, white);
                glTexEnvf(GL_TEXTURE_ENV, 0x0D1C, 1.0f);
                stage = ogl_material_ref_stage_1016d970;
            }
        }
        ogl_material_ref_stage_1016d970 = ++stage;
    }
}

// rend_ogl.dll 10026820: OR each eligible original draw's raw AL result.
std::uint8_t __fastcall draw_material_ref_10026820(void* self) {
    if (!visible_material_ref(self)) return 0;
    auto* bank = material_bank(ogl_frame_field<void*>(self, 0x2C));
    const auto mask = ogl_frame_field<Word>(ogl_configuration_masks_1016d960, 0);
    std::int32_t stage = 0;
    ogl_material_ref_stage_1016d970 = 0;
    const auto count = ogl_frame_field<std::int32_t>(bank, 0x1C);
    std::uint8_t result = 0;
    while (stage < count) {
        bank = material_bank(ogl_frame_field<void*>(self, 0x2C));
        auto* row = stage_record(bank, stage);
        ogl_frame_field<void*>(ogl_depth_atlas_view_1016d974, 0) = row;
        const auto flags = ogl_frame_field<Word>(row, 0);
        if (!(mask & flags) && (flags & 0x31u)) {
            auto* original = ogl_frame_field<void*>(self, 0x30);
            result |= method_at<std::uint8_t (__thiscall*)(void*)>(original, 0x14)(original);
            stage = ogl_material_ref_stage_1016d970;
        }
        ogl_material_ref_stage_1016d970 = ++stage;
    }
    return result;
}

// rend_ogl.dll 100268B0: shadow/atlas capture setup and delegation.
void __fastcall capture_material_ref_100268b0(void* self, void*, void* rectangle) {
    if (!rectangle || !(ogl_frame_field<Word>(self, 0xC) & 0x80u) || !visible_material_ref(self)) return;
    if (ogl_frame_field<std::uint8_t>(rectangle, 0x59) && !(ogl_frame_field<std::uint8_t>(self, 0x38) & 1u)) {
        auto* material = ogl_frame_field<void*>(self, 0x2C);
        if (!material || ogl_frame_field<Word>(material_bank(material), 0xEC)) return;
    }
    const GLfloat white[]{1.0f, 1.0f, 1.0f, 1.0f};
    glFogfv(GL_FOG_COLOR, white);
    glDisable(GL_ALPHA_TEST);
    glDepthMask(GL_FALSE);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_BLEND);
    glBlendFunc(GL_DST_COLOR, GL_ZERO);
    const GLfloat black[]{0.0f, 0.0f, 0.0f, 0.0f};
    glTexEnvfv(GL_TEXTURE_ENV, GL_TEXTURE_ENV_COLOR, black);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_ADD);
    disable_ogl_lighting_1004c7d0();
    auto* original = ogl_frame_field<void*>(self, 0x30);
    method_at<void (__thiscall*)(void*, void*)>(original, 0x18)(original, rectangle);
}

void* __fastcall reuse_material_ref_10016b40(void* self) { return self; }
void __fastcall draw_material_ref_front_100269f0(void* self) {
    if (visible_material_ref(self)) draw_original<0x20>(self);
}
void __fastcall draw_material_ref_back_10026a20(void* self) {
    if (visible_material_ref(self)) draw_original<0x24>(self);
}
template<std::size_t Slot>
void forward_material_ref_words(void* self, Word a, Word b, Word c) {
    if (auto* original = ogl_frame_field<void*>(self, 0x30))
        method_at<ThreeWords>(original, Slot)(original, a, b, c);
}
void __fastcall forward_material_ref_10016e20(void* self, void*, Word a, Word b, Word c) {
    forward_material_ref_words<0x28>(self, a, b, c);
}
void __fastcall set_material_ref_tint_10016e40(void* self, void*, void* tint, Word flags) {
    ogl_frame_field<void*>(self, 0x34) = tint;
    ogl_frame_field<Word>(self, 0x38) = flags;
}
template<std::size_t Slot>
void notify_material_ref(void* self) {
    if (auto* material = ogl_frame_field<void*>(self, 0x2C))
        method_at<Draw>(material, Slot)(material);
    if (auto* original = ogl_frame_field<void*>(self, 0x30))
        method_at<Draw>(original, Slot)(original);
}
void __fastcall notify_material_ref_10016e60(void* self) { notify_material_ref<0x34>(self); }
void __fastcall notify_material_ref_10016e80(void* self) { notify_material_ref<0x38>(self); }
void* __fastcall delete_material_ref_10016eb0(void*, void*, Word);

const void* const material_ref_secondary_10065fb4[]{
    reinterpret_cast<const void*>(add_reference_ogl_archive_10023040),
    reinterpret_cast<const void*>(release_ogl_archive_10023050),
    nullptr,
};
const void* const material_ref_primary_10065fc0[]{
    reinterpret_cast<const void*>(ogl_compiled_name_10016ea0),
    reinterpret_cast<const void*>(delete_material_ref_10016eb0),
    reinterpret_cast<const void*>(reuse_material_ref_10016b40),
    reinterpret_cast<const void*>(draw_material_ref_pass16_100264e0),
    reinterpret_cast<const void*>(draw_material_ref_pass8_10026380),
    reinterpret_cast<const void*>(draw_material_ref_10026820),
    reinterpret_cast<const void*>(capture_material_ref_100268b0),
    reinterpret_cast<const void*>(ogl_default_true_10005a30),
    reinterpret_cast<const void*>(draw_material_ref_front_100269f0),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(forward_material_ref_10016e20),
    reinterpret_cast<const void*>(forward_ogl_geometry_words_1002dbe0),
    reinterpret_cast<const void*>(set_material_ref_tint_10016e40),
    reinterpret_cast<const void*>(notify_material_ref_10016e60),
    reinterpret_cast<const void*>(notify_material_ref_10016e80),
    reinterpret_cast<const void*>(test_ogl_resource_instance_child_10022c20),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(draw_material_ref_back_10026a20),
};
static_assert(sizeof(material_ref_secondary_10065fb4) == 0xC && sizeof(material_ref_primary_10065fc0) == 0x48);

// rend_ogl.dll 10016EB0 releases the transferred original first, then the material.
void* __fastcall delete_material_ref_10016eb0(void* self, void*, Word flags) {
    auto* original = ogl_frame_field<void*>(self, 0x30);
    ogl_frame_field<Table>(self, 0) = material_ref_primary_10065fc0;
    ogl_frame_field<Table>(self, 8) = material_ref_secondary_10065fb4;
    if (original) {
        auto* reference = bytes_at(original, 8);
        method_at<Draw>(reference, 4)(reference);
    }
    if (auto* material = ogl_frame_field<void*>(self, 0x2C)) {
        auto* reference = bytes_at(material, 8);
        method_at<Draw>(reference, 4)(reference);
    }
    ogl_frame_field<void*>(self, 0x30) = nullptr;
    ogl_frame_field<void*>(self, 0x2C) = nullptr;
    ogl_frame_field<const void*>(self, 0) = ogl_pool_table_100658bc;
    if (flags & 1u) ogl_mem_free_10057d08(self);
    return self;
}
}

// rend_ogl.dll 10016DD0 leaves the three bytes after +0x28 untouched.
void* __fastcall construct_material_ref_10016dd0(void* self) {
    ogl_frame_field<Word>(self, 4) = 1;
    ogl_frame_field<const void*>(self, 8) = ogl_pool_table_1006597c;
    for (std::size_t offset = 0xC; offset != 0x28; offset += 4)
        ogl_frame_field<Word>(self, offset) = 0;
    ogl_frame_field<std::uint8_t>(self, 0x28) = 0;
    for (std::size_t offset = 0x2C; offset != 0x3C; offset += 4)
        ogl_frame_field<Word>(self, offset) = 0;
    ogl_frame_field<Table>(self, 0) = material_ref_primary_10065fc0;
    ogl_frame_field<Table>(self, 8) = material_ref_secondary_10065fb4;
    return self;
}

namespace {
template<std::size_t MaterialOffset>
void* clone_material_ref(void* original) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, 0x3C) || !storage) return nullptr;
    auto* self = construct_material_ref_10016dd0(storage);
    ogl_frame_field<void*>(self, 0x30) = original;
    __movsd(reinterpret_cast<unsigned long*>(bytes_at(self, 0x10)),
             reinterpret_cast<const unsigned long*>(bytes_at(original, 0x10)), 7);
    const auto flags = ogl_frame_field<Word>(original, 0xC);
    auto* material = ogl_frame_field<void*>(original, MaterialOffset);
    ogl_frame_field<Word>(self, 0xC) = flags;
    ogl_frame_field<void*>(self, 0x2C) = material;
    auto* reference = bytes_at(material, 8);
    method_at<Draw>(reference, 0)(reference);
    return self;
}
}

void __fastcall forward_ogl_geometry_words_1002dbe0(void* self, void*, Word a, Word b, Word c) {
    forward_material_ref_words<0x2C>(self, a, b, c);
}

// 10016A80 and 10016AE0 differ only in their source material field.
void* __fastcall clone_ogl_shape_10016a80(void* original) {
    return clone_material_ref<0x2C>(original);
}

void* __fastcall clone_ogl_progressive_mesh_10016ae0(void* original) {
    return clone_material_ref<0x3C>(original);
}
}
