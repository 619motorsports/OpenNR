#include "../platform/msvc_alias.h"
#include "ogl_material_factory.h"
#include <cstring>
namespace nr::graphics {
namespace {
using ComVCall = void(__thiscall*)(void*);

template<class To, class From>
inline To bit_copy(const From& src) {
    NR_ASSERT_LAYOUT_32((sizeof(To) == sizeof(From)), "");
    To dst{};
    std::memcpy(&dst, &src, sizeof(To));
    return dst;
}

void com_add_ref(void* obj) {
    (*reinterpret_cast<ComVCall* const*>(obj))[0](obj);
}

void com_release(void* obj) {
    (*reinterpret_cast<ComVCall* const*>(obj))[1](obj);
}

bool has_effect_material_capabilities() {
    return *reinterpret_cast<const std::int32_t*>(ogl_capabilities_10075d60 + 25) > 1 &&
           *reinterpret_cast<const std::uint32_t*>(ogl_capabilities_10075d60 + 127) != 0 &&
           *reinterpret_cast<const std::int32_t*>(ogl_capabilities_10075d60 + 63) >= 0 &&
           *reinterpret_cast<const std::int32_t*>(ogl_capabilities_10075d60 + 67) >= 0;
}

std::uint8_t* next_cache_node(std::uint8_t* node) {
    auto* right = *reinterpret_cast<std::uint8_t**>(node + 0x0c);
    if (right != nullptr) {
        auto* cur = right;
        while (auto* left = *reinterpret_cast<std::uint8_t**>(cur + 0x08)) {
            cur = left;
        }
        return cur;
    }
    auto* parent = *reinterpret_cast<std::uint8_t**>(node + 0x04);
    auto* cur = node;
    while (cur == *reinterpret_cast<std::uint8_t**>(parent + 0x0c)) {
        cur = parent;
        parent = *reinterpret_cast<std::uint8_t**>(parent + 0x04);
    }
    return parent;
}
}

// rend_ogl.dll 100282E0..1002890C.
void* __cdecl create_ogl_material_100282e0(void* desc_ptr, std::uint32_t reader_arg, std::uint32_t flags_arg) {
    const auto* const desc = static_cast<const std::uint8_t*>(desc_ptr);
    double specular_power = *reinterpret_cast<const double*>(desc + 0x70);
    if ((desc[0x88] & 0x02u) != 0 &&
        *reinterpret_cast<const std::uint32_t*>(desc + 0x1c) == 0 &&
        specular_power != bit_copy<double>(ogl_budget_zero_10065720)) {
        specular_power = 0.0;
    }

    void* raw_material = nullptr;
    if (ogl_mem_allocate_10057d0e(&raw_material, 0x61) == 0 || raw_material == nullptr) {
        return nullptr;
    }
    void* const material_ptr = construct_ogl_material_1002dca0(raw_material, nullptr);
    if (material_ptr == nullptr) {
        return nullptr;
    }
    auto* const mat = static_cast<std::uint8_t*>(material_ptr);

    auto fail = [&]() -> void* {
        release_ogl_object_100060a0(material_ptr);
        return nullptr;
    };

    void* raw_aux = nullptr;
    if (ogl_mem_allocate_10057d0e(&raw_aux, 0xff) == 0 || raw_aux == nullptr) {
        return fail();
    }
    auto* aux = static_cast<std::uint8_t*>(raw_aux);
    *reinterpret_cast<std::uint32_t*>(aux + 0x00) = reinterpret_cast<std::uint32_t>(ogl_material_aux_table_10066730);
    *reinterpret_cast<std::uint32_t*>(aux + 0x04) = 1;
    std::memset(aux + 0x08, 0, 20);
    *reinterpret_cast<std::uint32_t*>(aux + 0x1c) = 0;
    *reinterpret_cast<std::uint32_t*>(aux + 0x20) = 0;
    *reinterpret_cast<std::uint32_t*>(aux + 0xe8) = 0;
    *reinterpret_cast<std::uint32_t*>(aux + 0xec) = 0;
    *reinterpret_cast<std::uint32_t*>(aux + 0xf0) = 0xffffffffu;
    *reinterpret_cast<float*>(aux + 0xf4) = 1.0f;
    *reinterpret_cast<float*>(aux + 0xf8) = 1.0f;
    *reinterpret_cast<void**>(mat + 0x5c) = aux;

    const auto* shader_name = *reinterpret_cast<const char* const*>(desc + 0x08);
    if (shader_name != nullptr && find_ogl_shader_100213e0(shader_name, mat + 0x2c) != 1) {
        return fail();
    }

    aux = *reinterpret_cast<std::uint8_t**>(mat + 0x5c);
    *reinterpret_cast<std::uint32_t*>(aux + 0xe8) = *reinterpret_cast<const std::uint32_t*>(desc + 0x88);
    *reinterpret_cast<float*>(aux + 0xe4) = static_cast<float>(
        specular_power * bit_copy<double>(ogl_material_scale_10066728[0]) +
        bit_copy<double>(ogl_budget_one_10065728));
    const float alpha = static_cast<float>(*reinterpret_cast<const double*>(desc + 0x80));
    *reinterpret_cast<float*>(aux + 0xe0) = alpha;

    *reinterpret_cast<float*>(aux + 0xb0) = static_cast<float>(*reinterpret_cast<const double*>(desc + 0x28));
    *reinterpret_cast<float*>(aux + 0xb4) = static_cast<float>(*reinterpret_cast<const double*>(desc + 0x30));
    *reinterpret_cast<float*>(aux + 0xb8) = static_cast<float>(*reinterpret_cast<const double*>(desc + 0x38));
    *reinterpret_cast<float*>(aux + 0xbc) = alpha;

    *reinterpret_cast<float*>(aux + 0xc0) = static_cast<float>(*reinterpret_cast<const double*>(desc + 0x40));
    *reinterpret_cast<float*>(aux + 0xc4) = static_cast<float>(*reinterpret_cast<const double*>(desc + 0x48));
    *reinterpret_cast<float*>(aux + 0xc8) = static_cast<float>(*reinterpret_cast<const double*>(desc + 0x50));
    *reinterpret_cast<float*>(aux + 0xcc) = alpha;

    *reinterpret_cast<float*>(aux + 0xd0) = static_cast<float>(*reinterpret_cast<const double*>(desc + 0x58));
    *reinterpret_cast<float*>(aux + 0xd4) = static_cast<float>(*reinterpret_cast<const double*>(desc + 0x60));
    *reinterpret_cast<float*>(aux + 0xd8) = static_cast<float>(*reinterpret_cast<const double*>(desc + 0x68));
    *reinterpret_cast<float*>(aux + 0xdc) = 1.0f;

    *reinterpret_cast<std::uint32_t*>(aux + 0xf0) = *reinterpret_cast<const std::uint32_t*>(desc + 0x8c);
    *reinterpret_cast<std::uint32_t*>(aux + 0xf4) = *reinterpret_cast<const std::uint32_t*>(desc + 0x94);
    *reinterpret_cast<std::uint32_t*>(aux + 0xf8) = *reinterpret_cast<const std::uint32_t*>(desc + 0x98);

    bool ok = true;
    constexpr struct {
        std::size_t desc_off;
        std::size_t mat_off;
    } kResourceSlots[] = {
        {0x0c, 0x40},
        {0x10, 0x44},
        {0x14, 0x48},
        {0x18, 0x38},
        {0x1c, 0x50},
        {0x20, 0x4c},
        {0x24, 0x54},
    };
    for (const auto& slot : kResourceSlots) {
        void* const src = *reinterpret_cast<void* const*>(desc + slot.desc_off);
        if (src != nullptr && ok) {
            void* const acquired = acquire_ogl_resource_reader_10005f70(src, reader_arg, 0);
            *reinterpret_cast<void**>(mat + slot.mat_off) = acquired;
            if (acquired == nullptr) {
                ok = false;
            }
        }
    }
    if (!ok) {
        return fail();
    }

    aux = *reinterpret_cast<std::uint8_t**>(mat + 0x5c);
    std::uint32_t slot_mask = 0;
    for (unsigned i = 0; i < 9; ++i) {
        if (*reinterpret_cast<const std::uint32_t*>(mat + 0x38 + i * 4) != 0) {
            slot_mask |= (1u << (i + 1));
        }
    }
    *reinterpret_cast<std::uint32_t*>(aux + 0x20) = slot_mask;

    const auto desc_flags = *reinterpret_cast<const std::uint32_t*>(desc + 0x88);
    *reinterpret_cast<std::uint32_t*>(aux + 0x1c) = 0;
    *reinterpret_cast<std::uint32_t*>(aux + 0xec) = 0;
    if ((desc_flags & 0x01u) == 0) {
        const auto* base_tex = *reinterpret_cast<const std::uint8_t* const*>(mat + 0x40);
        if (base_tex != nullptr) {
            if (base_tex[0x85] != 0) {
                *reinterpret_cast<std::uint32_t*>(aux + 0xec) = 1;
            } else {
                *reinterpret_cast<std::uint32_t*>(aux + 0xec) = base_tex[0x84] != 0 ? 2u : 0u;
            }
        }
        if (*reinterpret_cast<const float*>(aux + 0xe0) < ogl_upload_one_100653d0) {
            *reinterpret_cast<std::uint32_t*>(aux + 0xec) = 2;
        }
    }

    auto& mat_flags = *reinterpret_cast<std::uint32_t*>(mat + 0x0c);
    mat_flags |= (*reinterpret_cast<const std::uint32_t*>(aux + 0xec) == 2) ? 0x10u : 0x08u;
    if ((desc_flags & 0x02u) != 0) {
        mat_flags |= 0x02u;
        if ((desc_flags & 0x10u) != 0) {
            mat_flags |= 0x04u;
        }
    }
    if (*reinterpret_cast<const std::uint32_t*>(desc + 0x14) != 0) {
        mat_flags |= 0x40u;
    }
    if ((flags_arg & 0xffu) != 0) {
        mat_flags |= 0x80u;
    }

    std::uint32_t build_ok = 1;
    void* aux_key = aux;
    bool found_cached = false;
    if (*reinterpret_cast<const std::uint32_t*>(ogl_material_cache_100dc384) != 0) {
        const auto* root = *reinterpret_cast<const std::uint8_t* const*>(ogl_material_cache_100dc384 + 12);
        void* lookup_pair[2] = {aux, *reinterpret_cast<void* const*>(root + 0x14)};
        void* found_slot = nullptr;
        auto* const node = *find_ogl_material_cache_1002e460(
            ogl_material_cache_100dc384, nullptr, &found_slot, lookup_pair);
        if (node != ogl_material_cache_100dc384 + 4) {
            com_release(*reinterpret_cast<void**>(mat + 0x5c));
            void* const cached_aux = *reinterpret_cast<void**>(static_cast<std::uint8_t*>(node) + 0x14);
            *reinterpret_cast<void**>(mat + 0x5c) = nullptr;
            com_add_ref(cached_aux);
            *reinterpret_cast<void**>(mat + 0x5c) = cached_aux;
            found_cached = true;
        }
    }

    if (!found_cached) {
        const auto spec_bits = bit_copy<std::uint64_t>(specular_power);
        const auto spec_lo = static_cast<std::uint32_t>(spec_bits & 0xffffffffu);
        const auto spec_hi = static_cast<std::uint32_t>(spec_bits >> 32);

        bool insert_into_cache = true;
        if ((desc_flags & 0x04u) != 0) {
            const std::uint32_t enable_effect =
                (*reinterpret_cast<void* const*>(mat + 0x38) != nullptr && has_effect_material_capabilities()) ? 1u : 0u;
            build_ogl_material_passes_10029010(material_ptr, nullptr, spec_lo, spec_hi, enable_effect);
        } else {
            if (*reinterpret_cast<const std::int32_t*>(ogl_capabilities_10075d60 + 25) > 1 &&
                (desc_flags & 0x08u) == 0) {
                build_ok = build_ogl_multi_unit_material_10029280(material_ptr, nullptr, spec_lo, spec_hi);
            } else {
                build_ok = build_ogl_single_unit_material_100290b0(material_ptr, nullptr, spec_lo, spec_hi);
            }
            if (build_ok == 1 &&
                *reinterpret_cast<void* const*>(mat + 0x38) != nullptr &&
                has_effect_material_capabilities()) {
                build_ok = build_ogl_effect_material_10029490(material_ptr, nullptr);
            }
            insert_into_cache = (build_ok != 0);
        }

        if (insert_into_cache) {
            void* insert_pair[2] = {aux_key, *reinterpret_cast<void**>(mat + 0x5c)};
            void* inserted_slot = nullptr;
            auto* const inserted = *insert_ogl_material_cache_1002e4c0(
                ogl_material_cache_100dc384, nullptr, &inserted_slot, insert_pair);
            if (inserted == ogl_material_cache_100dc384 + 4) {
                build_ok = 0;
            }

            if ((desc[0x88] & 0x08u) != 0) {
                auto* const sentinel = ogl_material_cache_100dc384 + 4;
                auto* node = *reinterpret_cast<std::uint8_t**>(ogl_material_cache_100dc384 + 12);
                if (node != nullptr) {
                    while (auto* left = *reinterpret_cast<std::uint8_t**>(node + 0x08)) {
                        node = left;
                    }
                } else {
                    node = sentinel;
                }
                while (node != sentinel) {
                    auto* const next = next_cache_node(node);
                    void* existing_aux = *reinterpret_cast<void**>(node + 0x14);
                    if (existing_aux != *reinterpret_cast<void**>(mat + 0x5c) &&
                        (equal_ogl_materials_10028b70(&aux_key, nullptr, &existing_aux) & 0xffu) != 0) {
                        auto* const cur_aux = *reinterpret_cast<std::uint8_t**>(mat + 0x5c);
                        com_release(*reinterpret_cast<void**>(cur_aux + 0x08));
                        void* const shared_ref = *reinterpret_cast<void**>(static_cast<std::uint8_t*>(existing_aux) + 0x08);
                        *reinterpret_cast<void**>(cur_aux + 0x08) = shared_ref;
                        com_add_ref(shared_ref);
                    }
                    node = next;
                }
            }
        }

        if (build_ok != 1) {
            return fail();
        }
    }

    if (consume_ogl_error_100143b3(ogl_material_create_path_10071c48, 0xc6au, 1)) {
        return fail();
    }
    return material_ptr;
}

// rend_ogl.dll 100213E0..10021442.
std::uint32_t __stdcall find_ogl_shader_100213e0(const char* name, void* out_shader) {
    char temp_name[32];
    ogl_strncpy_10059c00(temp_name, name, 32);

    struct ShaderLookupKey {
        char name[32];
        void* out_shader;
    } key;
    ogl_strncpy_10059c00(key.name, temp_name, 32);
    key.out_shader = out_shader;

    void* const registry = *reinterpret_cast<void* const*>(ogl_shader_registry_1007a660);
    void* out_node = nullptr;
    void** const result = insert_ogl_shader_cache_100231c0(registry, nullptr, &out_node, &key);
    auto* const end_sentinel = *reinterpret_cast<std::uint8_t* const*>(ogl_shader_registry_1007a660) + 4;
    return (*result != end_sentinel) ? 1u : 0u;
}
}
