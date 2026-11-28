#include "runtime/rts.h"
#include "dxg_crt_stream.h"

#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <malloc.h>
#include <new>
#include <string_view>
#include <utility>

namespace nr::graphics {

struct TextureConfig;
extern volatile TextureConfig dxg_texture_config_100b5c14;
extern void* volatile dxg_device_buffers_100b6ac4[4];
extern volatile std::int32_t dxg_device_resource_refs_100b6ad4;
extern volatile std::uint32_t dxg_main_vertex_shader_100b5894;
extern volatile std::uint32_t dxg_main_pixel_shader_100b5898;
extern volatile std::uint32_t dxg_aux_vertex_shader_100b6aec;

extern const char dxg_effect_source_10097e58[0x958];
extern const char dxg_effect_source_100987b8[0x85a];
extern const char dxg_effect_source_10099018[0x5eb];
extern const char dxg_effect_source_10099608[0x589];
extern const char dxg_shader_source_10095538[0x1816];
extern const char dxg_shader_source_10096d50[0x1e0];
extern const char dxg_shader_source_10099bb0[0x296];

HRESULT __fastcall compile_dxg_effect_1006b151(void* state, void*, void* device,
    const void* data, std::uint32_t size, const char* source_name, void* volatile* effect, void** errors);
HRESULT __stdcall assemble_dxg_shader_1006523c(const char* data, std::uint32_t size,
    std::uint32_t flags, void** constants, void** code, void** errors);
void __fastcall prepare_dxg_shader_lexer_10066d74(void*);
int __fastcall classify_dxg_shader_token_100660c9(void*);
int __cdecl parse_dxg_shader_10067e10();
void __cdecl report_dxg_shader_error_10065f93(void*, const char*, ...);
char* __cdecl dxg_crt_set_locale_1008755b(int, const char*);
std::int32_t __cdecl dxg_crt_compare_case_10087be0(const char*, const char*);
std::int32_t __cdecl dxg_crt_lower_10087cb0(std::int32_t);
void* __cdecl dxg_crt_allocate_10088075(std::uint32_t);
void __cdecl dxg_crt_free_10087447(void*);
int __cdecl dxg_crt_sscanf_100860fe(const char*, const char*, ...);
int __cdecl parse_dxg_effect_1006ab79();
std::uint32_t __fastcall serialize_dxg_effect_1006894b(void*, void*, const void*, void*);
void* __fastcall construct_dxg_effect_100772f4(void*);
HRESULT __fastcall initialize_dxg_effect_100766cf(void*, void*, void*, void*, void*);
int __cdecl parse_dxg_vertex_declaration_100760a7();

const char* volatile dxg_dyn_light_technique_100aaa90 = "DynLight";
volatile std::uint32_t dxg_env_map_technique_100aaab0 = 2;
volatile std::uint32_t dxg_bump_env_map_technique_100aaab4 = 2;
volatile std::uint32_t dxg_shiny_technique_100aaab8 = 2;
volatile float dxg_inv_viewport_u_100aaabc = -1.0f;
volatile float dxg_inv_viewport_v_100aaac0 = -1.0f;
void* volatile dxg_effect_compiler_100c70c8;
void* volatile dxg_shader_compiler_100c64e8;
void* volatile dxg_vertex_declaration_compiler_100c7cc0;

namespace {

using Word = std::uint32_t;
using Int = std::int32_t;

struct EffectNode {
    Word kind, value_count;
    Word* values;
    Word child_count;
    EffectNode** children;
    EffectNode* next;
};
static_assert(sizeof(EffectNode) == 0x18);
static_assert(offsetof(EffectNode, values) == 8 && offsetof(EffectNode, children) == 0x10 &&
              offsetof(EffectNode, next) == 0x14);

struct EffectCompiler {
    EffectNode* roots[5]{};
    Word has_error{};
    Word line{1};
    char source_name[0x100];
    const char* input[4]{};
    char token[0x100];
    const char* asm_source{};
    Word asm_size{};
    char asm_filename[0x100];
    Word asm_line{};
    Word scratch_size{};
    char* scratch{};
};
static_assert(sizeof(EffectCompiler) == 0x340 && offsetof(EffectCompiler, has_error) == 0x14 &&
              offsetof(EffectCompiler, input) == 0x11c && offsetof(EffectCompiler, token) == 0x12c &&
              offsetof(EffectCompiler, asm_source) == 0x22c && offsetof(EffectCompiler, asm_line) == 0x334 &&
              offsetof(EffectCompiler, scratch_size) == 0x338 && offsetof(EffectCompiler, scratch) == 0x33c);

// 100687A2 and 10068802. The node owns its children and the next node.
void free_effect_node(EffectNode* node) {
    if (auto* values = node->values) ::_memFree(values);
    if (node->children) {
        for (Word i = 0; i < node->child_count; ++i) {
            if (auto* child = node->children[i]) free_effect_node(child);
        }
        ::_memFree(node->children);
    }
    if (auto* next = node->next) free_effect_node(next);
    ::_memFree(node);
}

template<class T>
T load(const void* object, unsigned offset = 0) {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof(value));
    return value;
}

template<class Result, class... Args>
auto com_method(void* object, unsigned offset) {
    using Fn = Result (WINAPI*)(void*, Args...);
    return load<Fn>(load<const void*>(object), offset);
}

template<class Result, class... Args>
Result com(void* object, unsigned offset, Args... args) {
    return com_method<Result, Args...>(object, offset)(object, args...);
}

void* allocate_dxg_resource(Word size) {
    auto* storage = reinterpret_cast<void*>(size);
    return ::_memAlloc(&storage, size) ? storage : nullptr;
}

void free_dxg_resource(void* storage) {
    if (storage) ::_memFree(storage);
}

// 1006878C and 1006881E. Value words are left uninitialized. Each child
// slot starts empty so the node can be freed after a partial allocation.
EffectNode* allocate_effect_node(Word kind, Word value_count, Word child_count) {
    auto* const storage = allocate_dxg_resource(sizeof(EffectNode));
    if (!storage) return nullptr;

    auto* const node = ::new (storage) EffectNode{kind, value_count, nullptr, child_count, nullptr, nullptr};
    if (value_count) {
        node->values = static_cast<Word*>(allocate_dxg_resource(value_count * sizeof(Word)));
        if (!node->values) {
            free_effect_node(node);
            return nullptr;
        }
    }
    if (child_count) {
        const Word bytes = child_count * sizeof(EffectNode*);
        node->children = static_cast<EffectNode**>(allocate_dxg_resource(bytes));
        if (!node->children) {
            free_effect_node(node);
            return nullptr;
        }
        std::memset(node->children, 0, bytes);
    }
    return node;
}

// 100689FC and 10075341. Diagnostics are linked newest first.
void append_compiler_message(EffectNode*& messages, const char* text, std::size_t length) {
    const auto words = static_cast<Word>((length + 4) / 4);
    auto* const node = allocate_effect_node(0, words, 0);
    if (!node) return;
    auto* const data = reinterpret_cast<char*>(node->values);
    std::memcpy(data, text, length);
    data[length] = '\0';
    node->next = messages;
    messages = node;
}

void __fastcall append_dxg_effect_message_100689fc(EffectCompiler* compiler, void*, const char* text) {
    auto length = std::strlen(text);
    if (length && text[length - 1] == '\n') --length;
    if (length) append_compiler_message(compiler->roots[1], text, length);
}

struct EffectNamedWord {
    const char* name;
    Word value;
};

constexpr EffectNamedWord effect_types_100ac460[]{
    {"DWORD", 0}, {"FLOAT", 1}, {"VECTOR", 2}, {"MATRIX", 3}, {"TEXTURE", 4}, {"VERTEXSHADER", 5},
    {"PIXELSHADER", 6}, {"STRING", 8},
    {},
};
constexpr EffectNamedWord null_symbol[]{
    {"NULL", 0},
    {},
};
constexpr EffectNamedWord bool_symbols[]{
    {"FALSE", 0}, {"TRUE", 1},
    {},
};
constexpr EffectNamedWord shade_symbols[]{
    {"FLAT", 1}, {"GOURAUD", 2}, {"PHONG", 3},
    {},
};
constexpr EffectNamedWord fill_symbols[]{
    {"POINT", 1}, {"WIREFRAME", 2}, {"SOLID", 3},
    {},
};
constexpr EffectNamedWord blend_symbols[]{
    {"ZERO", 1}, {"ONE", 2}, {"SRCCOLOR", 3}, {"INVSRCCOLOR", 4}, {"SRCALPHA", 5}, {"INVSRCALPHA", 6},
    {"DESTALPHA", 7}, {"INVDESTALPHA", 8}, {"DESTCOLOR", 9}, {"INVDESTCOLOR", 0xa}, {"SRCALPHASAT", 0xb},
    {"BOTHSRCALPHA", 0xc}, {"BOTHINVSRCALPHA", 0xd},
    {},
};
constexpr EffectNamedWord address_symbols[]{
    {"WRAP", 1}, {"MIRROR", 2}, {"CLAMP", 3}, {"BORDER", 4}, {"MIRRORONCE", 5},
    {},
};
constexpr EffectNamedWord cull_symbols[]{
    {"NONE", 1}, {"CW", 2}, {"CCW", 3},
    {},
};
constexpr EffectNamedWord compare_symbols[]{
    {"NEVER", 1}, {"LESS", 2}, {"EQUAL", 3}, {"LESSEQUAL", 4}, {"GREATER", 5}, {"NOTEQUAL", 6},
    {"GREATEREQUAL", 7}, {"ALWAYS", 8},
    {},
};
constexpr EffectNamedWord stencil_symbols[]{
    {"KEEP", 1}, {"ZERO", 2}, {"REPLACE", 3}, {"INCRSAT", 4}, {"DECRSAT", 5}, {"INVERT", 6}, {"INCR", 7},
    {"DECR", 8},
    {},
};
constexpr EffectNamedWord fog_symbols[]{
    {"NONE", 0}, {"EXP", 1}, {"EXP2", 2}, {"LINEAR", 3},
    {},
};
constexpr EffectNamedWord depth_symbols[]{
    {"TRUE", 1}, {"FALSE", 0}, {"USEW", 2},
    {},
};
constexpr EffectNamedWord material_symbols[]{
    {"MATERIAL", 0}, {"COLOR1", 1}, {"COLOR2", 2},
    {},
};
constexpr EffectNamedWord wrap_symbols[]{
    {"U", 1}, {"V", 2}, {"W", 4}, {"COORD0", 1}, {"COORD1", 2}, {"COORD2", 4}, {"COORD3", 8},
    {},
};
constexpr EffectNamedWord color_write_symbols[]{
    {"RED", 1}, {"GREEN", 2}, {"BLUE", 4}, {"ALPHA", 8},
    {},
};
constexpr EffectNamedWord vertex_blend_symbols[]{
    {"DISABLE", 0}, {"0WEIGHTS", 0x100}, {"1WEIGHTS", 1}, {"2WEIGHTS", 2}, {"3WEIGHTS", 3},
    {},
};
constexpr EffectNamedWord clip_plane_symbols[]{
    {"CLIPPLANE0", 1}, {"CLIPPLANE1", 2}, {"CLIPPLANE2", 4}, {"CLIPPLANE3", 8}, {"CLIPPLANE4", 0x10},
    {"CLIPPLANE5", 0x20},
    {},
};
constexpr EffectNamedWord blend_op_symbols[]{
    {"ADD", 1}, {"SUBTRACT", 2}, {"REVSUBTRACT", 3}, {"MIN", 4}, {"MAX", 5},
    {},
};
constexpr EffectNamedWord tex_coord_symbols[]{
    {"PASSTHRU", 0}, {"CAMERASPACENORMAL", 0x10000}, {"CAMERASPACEPOSITION", 0x20000},
    {"CAMERASPACEREFLECTIONVECTOR", 0x30000},
    {},
};
constexpr EffectNamedWord texture_op_symbols[]{
    {"DISABLE", 1}, {"SELECTARG1", 2}, {"SELECTARG2", 3}, {"MODULATE", 4}, {"MODULATE2X", 5},
    {"MODULATE4X", 6}, {"ADD", 7}, {"ADDSIGNED", 8}, {"ADDSIGNED2X", 9}, {"SUBTRACT", 0xa}, {"ADDSMOOTH", 0xb},
    {"BLENDDIFFUSEALPHA", 0xc}, {"BLENDTEXTUREALPHA", 0xd}, {"BLENDFACTORALPHA", 0xe},
    {"BLENDTEXTUREALPHAPM", 0xf}, {"BLENDCURRENTALPHA", 0x10}, {"PREMODULATE", 0x11},
    {"MODULATEALPHA_ADDCOLOR", 0x12}, {"MODULATECOLOR_ADDALPHA", 0x13}, {"MODULATEINVALPHA_ADDCOLOR", 0x14},
    {"MODULATEINVCOLOR_ADDALPHA", 0x15}, {"BUMPENVMAP", 0x16}, {"BUMPENVMAPLUMINANCE", 0x17},
    {"DOTPRODUCT3", 0x18}, {"MULTIPLYADD", 0x19}, {"LERP", 0x1a},
    {},
};
constexpr EffectNamedWord texture_arg_symbols[]{
    {"SELECTMASK", 0xf}, {"DIFFUSE", 0}, {"CURRENT", 1}, {"TEXTURE", 2}, {"TFACTOR", 3}, {"SPECULAR", 4},
    {"TEMP", 5}, {"COMPLEMENT", 0x10}, {"ALPHAREPLICATE", 0x20},
    {},
};
constexpr EffectNamedWord filter_symbols[]{
    {"NONE", 0}, {"POINT", 1}, {"LINEAR", 2}, {"ANISOTROPIC", 3}, {"FLATCUBIC", 4}, {"GAUSSIANCUBIC", 5},
    {},
};
constexpr EffectNamedWord transform_symbols[]{
    {"FALSE", 0}, {"DISABLE", 0}, {"COUNT1", 1}, {"COUNT2", 2}, {"COUNT3", 3}, {"COUNT4", 4},
    {"PROJECTED", 0x100},
    {},
};
constexpr EffectNamedWord light_symbols[]{
    {"POINT", 1}, {"SPOT", 2}, {"DIRECTIONAL", 3},
    {},
};
constexpr EffectNamedWord fvf_symbols[]{
    {"XYZ", 2}, {"XYZRHW", 4}, {"XYZB1", 6}, {"XYZB2", 8}, {"XYZB3", 0xa}, {"XYZB4", 0xc}, {"XYZB5", 0xe},
    {"LASTBETA_UBYTE4", 0x1000}, {"NORMAL", 0x10}, {"PSIZE", 0x20}, {"DIFFUSE", 0x40}, {"SPECULAR", 0x80},
    {"TEX0", 0}, {"TEX1", 0x100}, {"TEX2", 0x200}, {"TEX3", 0x300}, {"TEX4", 0x400}, {"TEX5", 0x500},
    {"TEX6", 0x600}, {"TEX7", 0x700}, {"TEX8", 0x800}, {"TEXCOORDSIZE1_0", 0x30000},
    {"TEXCOORDSIZE1_1", 0xc0000}, {"TEXCOORDSIZE1_2", 0x300000}, {"TEXCOORDSIZE1_3", 0xc00000},
    {"TEXCOORDSIZE1_4", 0x3000000}, {"TEXCOORDSIZE1_5", 0xc000000}, {"TEXCOORDSIZE1_6", 0x30000000},
    {"TEXCOORDSIZE1_7", 0xc0000000}, {"TEXCOORDSIZE2_0", 0}, {"TEXCOORDSIZE2_1", 0}, {"TEXCOORDSIZE2_2", 0},
    {"TEXCOORDSIZE2_3", 0}, {"TEXCOORDSIZE2_4", 0}, {"TEXCOORDSIZE2_5", 0}, {"TEXCOORDSIZE2_6", 0},
    {"TEXCOORDSIZE2_7", 0}, {"TEXCOORDSIZE3_0", 0x10000}, {"TEXCOORDSIZE3_1", 0x40000},
    {"TEXCOORDSIZE3_2", 0x100000}, {"TEXCOORDSIZE3_3", 0x400000}, {"TEXCOORDSIZE3_4", 0x1000000},
    {"TEXCOORDSIZE3_5", 0x4000000}, {"TEXCOORDSIZE3_6", 0x10000000}, {"TEXCOORDSIZE3_7", 0x40000000},
    {"TEXCOORDSIZE4_0", 0x20000}, {"TEXCOORDSIZE4_1", 0x80000}, {"TEXCOORDSIZE4_2", 0x200000},
    {"TEXCOORDSIZE4_3", 0x800000}, {"TEXCOORDSIZE4_4", 0x2000000}, {"TEXCOORDSIZE4_5", 0x8000000},
    {"TEXCOORDSIZE4_6", 0x20000000}, {"TEXCOORDSIZE4_7", 0x80000000},
    {},
};

struct EffectStateDefinition {
    const char* name;
    Word type, limit, id;
    const EffectNamedWord* symbols;
};

constexpr EffectStateDefinition effect_states_100acb98[]{
    {"ZENABLE", 0, 1, 0x1000007, depth_symbols},
    {"FILLMODE", 0, 1, 0x1000008, fill_symbols},
    {"SHADEMODE", 0, 1, 0x1000009, shade_symbols},
    {"LINEPATTERN", 0, 1, 0x100000a, nullptr},
    {"ZWRITEENABLE", 0, 1, 0x100000e, bool_symbols},
    {"ALPHATESTENABLE", 0, 1, 0x100000f, bool_symbols},
    {"LASTPIXEL", 0, 1, 0x1000010, bool_symbols},
    {"SRCBLEND", 0, 1, 0x1000013, blend_symbols},
    {"DESTBLEND", 0, 1, 0x1000014, blend_symbols},
    {"CULLMODE", 0, 1, 0x1000016, cull_symbols},
    {"ZFUNC", 0, 1, 0x1000017, compare_symbols},
    {"ALPHAREF", 0, 1, 0x1000018, nullptr},
    {"ALPHAFUNC", 0, 1, 0x1000019, compare_symbols},
    {"DITHERENABLE", 0, 1, 0x100001a, bool_symbols},
    {"ALPHABLENDENABLE", 0, 1, 0x100001b, bool_symbols},
    {"FOGENABLE", 0, 1, 0x100001c, bool_symbols},
    {"SPECULARENABLE", 0, 1, 0x100001d, bool_symbols},
    {"ZVISIBLE", 0, 1, 0x100001e, bool_symbols},
    {"FOGCOLOR", 0, 1, 0x1000022, nullptr},
    {"FOGTABLEMODE", 0, 1, 0x1000023, fog_symbols},
    {"FOGSTART", 1, 1, 0x1000024, nullptr},
    {"FOGEND", 1, 1, 0x1000025, nullptr},
    {"FOGDENSITY", 1, 1, 0x1000026, nullptr},
    {"EDGEANTIALIAS", 0, 1, 0x1000028, bool_symbols},
    {"ZBIAS", 0, 1, 0x100002f, nullptr},
    {"RANGEFOGENABLE", 0, 1, 0x1000030, nullptr},
    {"STENCILENABLE", 0, 1, 0x1000034, bool_symbols},
    {"STENCILFAIL", 0, 1, 0x1000035, stencil_symbols},
    {"STENCILZFAIL", 0, 1, 0x1000036, stencil_symbols},
    {"STENCILPASS", 0, 1, 0x1000037, stencil_symbols},
    {"STENCILFUNC", 0, 1, 0x1000038, compare_symbols},
    {"STENCILREF", 0, 1, 0x1000039, nullptr},
    {"STENCILMASK", 0, 1, 0x100003a, nullptr},
    {"STENCILWRITEMASK", 0, 1, 0x100003b, nullptr},
    {"TEXTUREFACTOR", 0, 1, 0x100003c, nullptr},
    {"WRAP0", 0, 1, 0x1000080, wrap_symbols},
    {"WRAP1", 0, 1, 0x1000081, wrap_symbols},
    {"WRAP2", 0, 1, 0x1000082, wrap_symbols},
    {"WRAP3", 0, 1, 0x1000083, wrap_symbols},
    {"WRAP4", 0, 1, 0x1000084, wrap_symbols},
    {"WRAP5", 0, 1, 0x1000085, wrap_symbols},
    {"WRAP6", 0, 1, 0x1000086, wrap_symbols},
    {"WRAP7", 0, 1, 0x1000087, wrap_symbols},
    {"CLIPPING", 0, 1, 0x1000088, bool_symbols},
    {"LIGHTING", 0, 1, 0x1000089, bool_symbols},
    {"AMBIENT", 0, 1, 0x100008b, nullptr},
    {"FOGVERTEXMODE", 0, 1, 0x100008c, fog_symbols},
    {"COLORVERTEX", 0, 1, 0x100008d, bool_symbols},
    {"LOCALVIEWER", 0, 1, 0x100008e, bool_symbols},
    {"NORMALIZENORMALS", 0, 1, 0x100008f, bool_symbols},
    {"DIFFUSEMATERIALSOURCE", 0, 1, 0x1000091, material_symbols},
    {"SPECULARMATERIALSOURCE", 0, 1, 0x1000092, material_symbols},
    {"AMBIENTMATERIALSOURCE", 0, 1, 0x1000093, material_symbols},
    {"EMISSIVEMATERIALSOURCE", 0, 1, 0x1000094, material_symbols},
    {"VERTEXBLEND", 0, 1, 0x1000097, vertex_blend_symbols},
    {"CLIPPLANEENABLE", 0, 1, 0x1000098, clip_plane_symbols},
    {"POINTSIZE", 1, 1, 0x100009a, nullptr},
    {"POINTSIZE_MIN", 1, 1, 0x100009b, nullptr},
    {"POINTSIZE_MAX", 1, 1, 0x10000a6, nullptr},
    {"POINTSPRITEENABLE", 0, 1, 0x100009c, bool_symbols},
    {"POINTSCALEENABLE", 0, 1, 0x100009d, bool_symbols},
    {"POINTSCALE_A", 1, 1, 0x100009e, nullptr},
    {"POINTSCALE_B", 1, 1, 0x100009f, nullptr},
    {"POINTSCALE_C", 1, 1, 0x10000a0, nullptr},
    {"MULTISAMPLEANTIALIAS", 0, 1, 0x10000a1, bool_symbols},
    {"MULTISAMPLEMASK", 0, 1, 0x10000a2, nullptr},
    {"PATCHSEGMENTS", 0, 1, 0x10000a4, nullptr},
    {"INDEXEDVERTEXBLENDENABLE", 0, 1, 0x10000a7, bool_symbols},
    {"COLORWRITEENABLE", 0, 1, 0x10000a8, color_write_symbols},
    {"TWEENFACTOR", 1, 1, 0x10000aa, nullptr},
    {"BLENDOP", 0, 1, 0x10000ab, blend_op_symbols},
    {"COLOROP", 0, 8, 0x2000001, texture_op_symbols},
    {"COLORARG0", 0, 8, 0x200001a, texture_arg_symbols},
    {"COLORARG1", 0, 8, 0x2000002, texture_arg_symbols},
    {"COLORARG2", 0, 8, 0x2000003, texture_arg_symbols},
    {"ALPHAOP", 0, 8, 0x2000004, texture_op_symbols},
    {"ALPHAARG0", 0, 8, 0x200001b, texture_arg_symbols},
    {"ALPHAARG1", 0, 8, 0x2000005, texture_arg_symbols},
    {"ALPHAARG2", 0, 8, 0x2000006, texture_arg_symbols},
    {"RESULTARG", 0, 8, 0x200001c, texture_arg_symbols},
    {"BUMPENVMAT00", 0, 8, 0x2000007, nullptr},
    {"BUMPENVMAT01", 0, 8, 0x2000008, nullptr},
    {"BUMPENVMAT10", 0, 8, 0x2000009, nullptr},
    {"BUMPENVMAT11", 0, 8, 0x200000a, nullptr},
    {"TEXCOORDINDEX", 0, 8, 0x200000b, tex_coord_symbols},
    {"ADDRESSU", 0, 8, 0x200000d, address_symbols},
    {"ADDRESSV", 0, 8, 0x200000e, address_symbols},
    {"ADDRESSW", 0, 8, 0x2000019, address_symbols},
    {"BORDERCOLOR", 0, 8, 0x200000f, nullptr},
    {"MAGFILTER", 0, 8, 0x2000010, filter_symbols},
    {"MINFILTER", 0, 8, 0x2000011, filter_symbols},
    {"MIPFILTER", 0, 8, 0x2000012, filter_symbols},
    {"MIPMAPLODBIAS", 0, 8, 0x2000013, nullptr},
    {"MAXMIPLEVEL", 0, 8, 0x2000014, nullptr},
    {"MAXANISOTROPY", 0, 8, 0x2000015, nullptr},
    {"BUMPENVLSCALE", 1, 8, 0x2000016, nullptr},
    {"BUMPENVLOFFSET", 1, 8, 0x2000017, nullptr},
    {"TEXTURETRANSFORMFLAGS", 0, 8, 0x2000018, transform_symbols},
    {"LIGHTTYPE", 0, 0xffffffff, 0x3000000, light_symbols},
    {"LIGHTDIFFUSE", 2, 0xffffffff, 0x3000001, nullptr},
    {"LIGHTSPECULAR", 2, 0xffffffff, 0x3000002, nullptr},
    {"LIGHTAMBIENT", 2, 0xffffffff, 0x3000003, nullptr},
    {"LIGHTPOSITION", 2, 0xffffffff, 0x3000004, nullptr},
    {"LIGHTDIRECTION", 2, 0xffffffff, 0x3000005, nullptr},
    {"LIGHTRANGE", 1, 0xffffffff, 0x3000006, nullptr},
    {"LIGHTFALLOFF", 1, 0xffffffff, 0x3000007, nullptr},
    {"LIGHTATTENUATION0", 1, 0xffffffff, 0x3000008, nullptr},
    {"LIGHTATTENUATION1", 1, 0xffffffff, 0x3000009, nullptr},
    {"LIGHTATTENUATION2", 1, 0xffffffff, 0x300000a, nullptr},
    {"LIGHTTHETA", 1, 0xffffffff, 0x300000b, nullptr},
    {"LIGHTPHI", 1, 0xffffffff, 0x300000c, nullptr},
    {"LIGHTENABLE", 0, 0xffffffff, 0x300000d, bool_symbols},
    {"MATERIALDIFFUSE", 2, 1, 0x4000000, nullptr},
    {"MATERIALAMBIENT", 2, 1, 0x4000001, nullptr},
    {"MATERIALSPECULAR", 2, 1, 0x4000002, nullptr},
    {"MATERIALEMISSIVE", 2, 1, 0x4000003, nullptr},
    {"MATERIALPOWER", 1, 1, 0x4000004, nullptr},
    {"VERTEXSHADER", 5, 1, 0x6000000, fvf_symbols},
    {"PIXELSHADER", 6, 1, 0x6000001, null_symbol},
    {"VERTEXSHADERCONSTANT", 7, 0xffffffff, 0x6000002, nullptr},
    {"VERTEXSHADERCONSTANT1", 7, 0xffffffff, 0x6000102, nullptr},
    {"VERTEXSHADERCONSTANT2", 7, 0xffffffff, 0x6000202, nullptr},
    {"VERTEXSHADERCONSTANT3", 7, 0xffffffff, 0x6000302, nullptr},
    {"VERTEXSHADERCONSTANT4", 7, 0xffffffff, 0x6000402, nullptr},
    {"PIXELSHADERCONSTANT", 7, 0xffffffff, 0x6000003, nullptr},
    {"PIXELSHADERCONSTANT1", 7, 0xffffffff, 0x6000103, nullptr},
    {"PIXELSHADERCONSTANT2", 7, 0xffffffff, 0x6000203, nullptr},
    {"PIXELSHADERCONSTANT3", 7, 0xffffffff, 0x6000303, nullptr},
    {"PIXELSHADERCONSTANT4", 7, 0xffffffff, 0x6000403, nullptr},
    {"TEXTURE", 4, 8, 0x5000000, null_symbol},
    {"PROJECTIONTRANSFORM", 3, 1, 0x7000000, nullptr},
    {"VIEWTRANSFORM", 3, 1, 0x7000001, nullptr},
    {"WORLDTRANSFORM", 3, 0x100, 0x7000002, nullptr},
    {"TEXTURETRANSFORM", 3, 8, 0x7000003, nullptr},
    {},
};

constexpr const char* effect_type_names_100ad624[]{
    "DWORD", "FLOAT", "VECTOR", "MATRIX", "TEXTURE", "VERTEXSHADER", "PIXELSHADER", "CONSTANT", "STRING",
};

constexpr bool effect_assignments_1009cbb0[9][9]{
    {true, true, true, false, false, false, false, false, false},
    {true, true, false, false, false, false, false, false, false},
    {true, true, true, false, false, false, false, false, false},
    {false, false, false, true, false, false, false, false, false},
    {true, false, false, false, true, false, false, false, false},
    {true, false, false, false, false, true, false, false, false},
    {true, false, false, false, false, false, true, false, false},
    {true, true, true, true, false, false, false, false, false},
    {false, false, false, false, false, false, false, false, true},
};

struct ShaderBuffer;
struct ShaderBufferMethods {
    HRESULT (WINAPI* query)(ShaderBuffer*, const GUID&, void**);
    ULONG (WINAPI* retain)(ShaderBuffer*);
    ULONG (WINAPI* release)(ShaderBuffer*);
    void* (WINAPI* pointer)(ShaderBuffer*);
    Word (WINAPI* size)(ShaderBuffer*);
    void* (__fastcall* destroy)(ShaderBuffer*, void*, Word);
    HRESULT (__fastcall* allocate)(ShaderBuffer*, void*, Word);
};
struct ShaderBuffer {
    const ShaderBufferMethods* methods;
    Word refs;
    Word bytes;
    void* storage;
};
static_assert(sizeof(ShaderBuffer) == 0x10);

HRESULT WINAPI query_shader_buffer_10075235(ShaderBuffer* buffer, const GUID& id, void** output) {
    constexpr GUID unknown{0, 0, 0, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};
    constexpr GUID buffer_id{0x932e6a7e, 0xc68e, 0x45dd, {0xa7, 0xbf, 0x53, 0xd1, 0x9c, 0x86, 0xdb, 0x1f}};
    *output = nullptr;
    if (std::memcmp(&id, &unknown, sizeof id) && std::memcmp(&id, &buffer_id, sizeof id)) return E_NOINTERFACE;
    *output = buffer;
    buffer->methods->retain(buffer);
    return S_OK;
}

ULONG WINAPI retain_shader_buffer_10076a21(ShaderBuffer* buffer) { return ++buffer->refs; }

ULONG WINAPI release_shader_buffer_100751e5(ShaderBuffer* buffer) {
    const Word refs = --buffer->refs;
    if (!refs) buffer->methods->destroy(buffer, nullptr, 1);
    return refs;
}

void* WINAPI shader_buffer_pointer_10075205(ShaderBuffer* buffer) { return buffer->storage; }
Word WINAPI shader_buffer_size_1007520f(ShaderBuffer* buffer) { return buffer->bytes; }

void* __fastcall delete_shader_buffer_10075219(ShaderBuffer*, void*, Word);
HRESULT __fastcall resize_shader_buffer_100751bf(ShaderBuffer*, void*, Word);
const ShaderBufferMethods shader_buffer_methods_1009d370{
    query_shader_buffer_10075235, retain_shader_buffer_10076a21, release_shader_buffer_100751e5,
    shader_buffer_pointer_10075205, shader_buffer_size_1007520f, delete_shader_buffer_10075219, resize_shader_buffer_100751bf,
};

void* __fastcall delete_shader_buffer_10075219(ShaderBuffer* buffer, void*, Word flags) {
    buffer->methods = &shader_buffer_methods_1009d370;
    free_dxg_resource(buffer->storage);
    if (flags & 1) ::_memFree(buffer);
    return buffer;
}

HRESULT __fastcall resize_shader_buffer_100751bf(ShaderBuffer* buffer, void*, Word bytes) {
    buffer->bytes = bytes;
    buffer->storage = allocate_dxg_resource(bytes);
    return buffer->storage ? S_OK : E_OUTOFMEMORY;
}

struct ShaderAssemblerState {
    struct Block {
        Word* data;
        Word count, capacity;
        HRESULT error;
    };
    struct Diagnostics {
        char** lines;
        Word count, capacity;
        HRESULT error;
        Word bytes;
    };
    enum BlockSlot { lexeme_lines, integers, floats, registers, instructions, constants, bytecode };
    Diagnostics lexemes{};
    Block blocks[7]{};
    Diagnostics diagnostics{};
    Word failed{}, constant_bytes{}, code_bytes{}, messages{};
    Word reserved, pixel, debug, version;
    const char* input[4];
    char token[256];
    Word opcode, modifier;
    Word line;
    char source_name[0x100];
    Word mapped_line;
    char mapped_name[0x100];
    Word validation_state[4];
};
static_assert(sizeof(ShaderAssemblerState) == 0x3e8 &&
    offsetof(ShaderAssemblerState, blocks) == 0x14 && offsetof(ShaderAssemblerState, diagnostics) == 0x84 &&
    offsetof(ShaderAssemblerState, failed) == 0x98 && offsetof(ShaderAssemblerState, input) == 0xb8 &&
    offsetof(ShaderAssemblerState, token) == 0xc8 && offsetof(ShaderAssemblerState, opcode) == 0x1c8 &&
    offsetof(ShaderAssemblerState, source_name) == 0x1d4 && offsetof(ShaderAssemblerState, validation_state) == 0x3d8);

void free_shader_strings(ShaderAssemblerState::Diagnostics& diagnostics) {
    if (!diagnostics.lines) return;
    for (Word i = 0; i < diagnostics.count; ++i) free_dxg_resource(diagnostics.lines[i]);
    ::_memFree(diagnostics.lines);
}

template<class T>
bool grow_shader_table(T*& data, Word count, Word& capacity, HRESULT& error) {
    if (count != capacity) return true;
    auto* const replacement = static_cast<T*>(allocate_dxg_resource((capacity + 16) * sizeof(T)));
    if (!replacement) {
        error = E_OUTOFMEMORY;
        return false;
    }
    if (data) {
        std::memcpy(replacement, data, count * sizeof(T));
        ::_memFree(data);
    }
    capacity += 16;
    data = replacement;
    return true;
}

// 10074FD3. Both the lexeme stack and diagnostic list own their strings.
HRESULT append_shader_string(ShaderAssemblerState::Diagnostics& diagnostics, const char* message) {
    if (!grow_shader_table(diagnostics.lines, diagnostics.count, diagnostics.capacity, diagnostics.error))
        return diagnostics.error;
    char* copy = nullptr;
    if (message) {
        const auto length = std::strlen(message);
        copy = static_cast<char*>(allocate_dxg_resource(length + 1));
        if (!copy) return diagnostics.error = E_OUTOFMEMORY;
        std::memcpy(copy, message, length + 1);
        diagnostics.bytes += length;
    }
    diagnostics.lines[diagnostics.count++] = copy;
    return S_OK;
}

// 10074F21.
void push_shader_token(ShaderAssemblerState::Block& block, Word token) {
    if (grow_shader_table(block.data, block.count, block.capacity, block.error))
        block.data[block.count++] = token;
}

// 10075086. Both native stacks store one DWORD per entry.
template<class T>
T pop_shader_value(T* data, Word& count, HRESULT& error) {
    if (count) return data[--count];
    error = E_FAIL;
    return {};
}

Word pop_shader_token(ShaderAssemblerState::Block& block) {
    return pop_shader_value(block.data, block.count, block.error);
}

char* pop_shader_lexeme(ShaderAssemblerState& state) {
    auto& lexemes = state.lexemes;
    auto* const text = pop_shader_value(lexemes.lines, lexemes.count, lexemes.error);
    state.validation_state[3] = pop_shader_token(state.blocks[ShaderAssemblerState::lexeme_lines]);
    state.validation_state[2] = 1;
    return text;
}

void append_shader_comment(ShaderAssemblerState& state, Word tag, const char* input, Word length) {
    auto& block = state.blocks[ShaderAssemblerState::bytecode];
    const auto comment = ((((length + 3) << 14) & 0xffff0000u) + 0x10000u) & 0x7fff0000u;
    push_shader_token(block, comment | 0xfffeu);
    push_shader_token(block, tag);
    state.code_bytes += 8;
    while (length >= 4) {
        push_shader_token(block, load<Word>(input));
        state.code_bytes += 4;
        length -= 4;
        input += 4;
    }
    if (length) {
        Word tail = 0;
        std::memcpy(&tail, input, length);
        push_shader_token(block, tail);
        state.code_bytes += 4;
    }
}

// 10066E4A. Keep the diagnostic line even when debug comments are disabled.
void mark_shader_instruction(ShaderAssemblerState& state) {
    state.validation_state[1] = state.line;
    if (!state.debug) {
        state.mapped_line = state.line;
        return;
    }
    if (std::strcmp(state.mapped_name, state.source_name)) {
        const auto length = std::strlen(state.source_name) + 1;
        append_shader_comment(state, 0x454c4946u, state.source_name, length); // FILE
        std::memcpy(state.mapped_name, state.source_name, length);
    }
    if (state.mapped_line != state.line) {
        auto& block = state.blocks[ShaderAssemblerState::bytecode];
        push_shader_token(block, 0x2fffe);
        push_shader_token(block, 0x454e494cu); // LINE
        push_shader_token(block, state.line);
        state.code_bytes += 12;
        state.mapped_line = state.line;
    }
}

int shader_component(char ch) {
    switch (ch) {
    case 'x': case 'r': return 0;
    case 'y': case 'g': return 1;
    case 'z': case 'b': return 2;
    case 'w': case 'a': return 3;
    default: return -1;
    }
}

// 100667E0. Destination components must be in increasing order.
Word shader_write_mask(ShaderAssemblerState& state, const char* text) {
    if (!text || !*text) return 0x000f0000;
    int previous = -1;
    Word mask = 0;
    for (auto* cursor = text; *cursor; ++cursor) {
        const auto component = shader_component(*cursor);
        if (component <= previous) {
            report_dxg_shader_error_10065f93(&state, "invalid mask '%s'", text);
            return 0;
        }
        mask |= 0x10000u << component;
        previous = component;
    }
    return mask;
}

// 10066889. A short source swizzle repeats its last component.
Word shader_swizzle(ShaderAssemblerState& state, const char* text) {
    if (!text || !*text) return 0x00e40000;
    auto* cursor = text;
    Word result = 0;
    int component = 0;
    for (int shift = 16; shift != 24; shift += 2) {
        if (*cursor) {
            component = shader_component(*cursor++);
            if (component < 0) break;
        }
        result |= static_cast<Word>(component) << shift;
    }
    if (component >= 0 && !*cursor) return result;
    report_dxg_shader_error_10065f93(&state, "invalid swizzle '%s'", text);
    return 0;
}

// 1006692A. The caller owns this spelling and frees it after encoding.
Word shader_register(ShaderAssemblerState& state, char* text, Word index, bool indexed) {
    auto* digits = text;
    constexpr int letter = C1_ALPHA | C1_UPPER | C1_LOWER;
    while (*digits && dxg_crt_has_class(static_cast<signed char>(*digits), letter)) ++digits;
    auto* suffix = digits;
    while (*suffix && dxg_crt_has_class(static_cast<signed char>(*suffix), C1_DIGIT)) ++suffix;

    Word modifier = 0;
    if (state.pixel && *suffix == '_') {
        static constexpr struct { const char* text; Word length, encoding; } suffixes[]{
            {"_bias", 5, 0x02000000}, {"_bx2", 4, 0x04000000}, {"_x2", 3, 0x07000000},
            {"_dz", 3, 0x09000000}, {"_db", 3, 0x09000000}, {"_dw", 3, 0x0a000000},
            {"_da", 3, 0x0a000000},
        };
        for (const auto& candidate : suffixes) {
            if (std::strcmp(suffix, candidate.text)) continue;
            modifier = candidate.encoding;
            suffix += candidate.length;
            break;
        }
    }

    const bool has_number = *digits != '\0';
    const auto number = has_number ? static_cast<Word>(dxg_crt_parse_decimal_100873b1(digits)) : 0;
    if (!*suffix && !(number & 0xffffe000u)) {
        if (indexed) {
            if (!has_number && !std::strcmp(text, "c")) return 0x20000000u | modifier | index;
        } else {
            const char first = *digits;
            *digits = '\0';
            if (has_number) {
                if (!std::strcmp(text, "v")) return 0x10000000u | modifier | number;
                if (!std::strcmp(text, "r")) return modifier | number;
                if (!std::strcmp(text, "c")) return 0x20000000u | modifier | number;
                if (state.pixel) {
                    if (!std::strcmp(text, "t")) return 0x30000000u | modifier | number;
                } else {
                    if (!std::strcmp(text, "a")) return 0x30000000u | number;
                    if (!std::strcmp(text, "oD")) return 0x50000000u | number;
                    if (!std::strcmp(text, "oT")) return 0x60000000u | number;
                }
            } else if (!state.pixel) {
                if (!std::strcmp(text, "oPos")) return 0x40000000u;
                if (!std::strcmp(text, "oFog")) return 0x40000001u;
                if (!std::strcmp(text, "oPts")) return 0x40000002u;
            }
            *digits = first;
        }
    }

    if (!indexed) report_dxg_shader_error_10065f93(&state, "invalid register '%s'", text);
    else report_dxg_shader_error_10065f93(&state,
        index & 0x2000 ? "invalid register '%s[a0.x + %d]'" : "invalid register '%s[%d]'",
        text, static_cast<int>(index & 0x1fff));
    return 0;
}

// 10066CCB. Vertex and pixel shaders publish different constant records.
void define_shader_constant(ShaderAssemblerState& state, Word target, const Word (&values)[4]) {
    if ((target & 0x70000000u) != 0x20000000u || (target & 0x2000)) {
        report_dxg_shader_error_10065f93(&state, "invalid constant");
        return;
    }
    auto& constants = state.blocks[ShaderAssemblerState::constants];
    if (state.pixel) {
        state.constant_bytes += 24;
        push_shader_token(constants, 0x51);
        target |= 0x000f0000u;
    } else {
        state.constant_bytes += 20;
        target = 0x82000000u | (target & 0x1fff);
    }
    push_shader_token(constants, target);
    for (const auto value : values) push_shader_token(constants, value);
}

HMODULE shader_validator_module() {
    HKEY key;
    if (RegOpenKeyA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Direct3D", &key) == ERROR_SUCCESS) {
        DWORD type, enabled, size = sizeof enabled;
        const bool debug = RegQueryValueExA(key, "LoadDebugRuntime", nullptr, &type,
            reinterpret_cast<BYTE*>(&enabled), &size) == ERROR_SUCCESS &&
            type == REG_DWORD && size == sizeof enabled && enabled != 0;
        RegCloseKey(key);
        if (debug) {
            auto module = GetModuleHandleA("d3d8d.dll");
            if (module || (module = LoadLibraryA("d3d8d.dll"))) return module;
        }
    }
    auto module = GetModuleHandleA("d3d8.dll");
    return module ? module : LoadLibraryA("d3d8.dll");
}

void validate_shader_tokens(ShaderAssemblerState& state, void* bytecode, bool report_errors) {
    const auto module = shader_validator_module();
    if (!module) return;
    char* message = nullptr;
    HRESULT result = S_OK;
    if (state.pixel) {
        using Validate = HRESULT (WINAPI*)(const Word*, const void*, BOOL, char**);
        const auto proc = GetProcAddress(module, "ValidatePixelShader");
        if (proc) result = reinterpret_cast<Validate>(proc)(com<Word*>(bytecode, 0x0c), nullptr,
            report_errors, report_errors ? &message : nullptr);
    } else {
        using Validate = HRESULT (WINAPI*)(const Word*, const Word*, const void*, BOOL, char**);
        const auto proc = GetProcAddress(module, "ValidateVertexShader");
        if (proc) result = reinterpret_cast<Validate>(proc)(com<Word*>(bytecode, 0x0c), nullptr, nullptr,
            report_errors, report_errors ? &message : nullptr);
    }
    if (result < 0) state.failed = 1;
    if (message) {
        append_shader_string(state.diagnostics, message);
        ++state.messages;
        HeapFree(GetProcessHeap(), 0, message);
    }
}

// 10087530. The saved locale belongs to the renderer's private CRT heap.
char* copy_effect_locale(const char* locale) {
    if (!locale) return nullptr;
    const auto length = std::strlen(locale) + 1;
    auto* const copy = static_cast<char*>(dxg_crt_allocate_10088075(static_cast<Word>(length)));
    if (copy) std::memcpy(copy, locale, length);
    return copy;
}

Int texture_cap(unsigned offset) {
#pragma pack(push, 1)
    struct PackedInt { Int value; };
#pragma pack(pop)
    const auto* bytes = reinterpret_cast<const volatile std::byte*>(&dxg_texture_config_100b5c14);
    return reinterpret_cast<const volatile PackedInt*>(bytes + offset)->value;
}

// D3D8 vertex declarations use token type 1 for streams and 2 for registers.
constexpr Word stream_zero = 1u << 29;
constexpr Word end_declaration = 0xffffffffu;
enum class Element : Word { float2 = 1, float3 = 2, color = 4 };
constexpr Word vertex_register(Word index, Element type) {
    return (2u << 29) | (static_cast<Word>(type) << 16) | index;
}

constexpr Word main_declaration[]{
    stream_zero,
    vertex_register(0, Element::float3),
    vertex_register(3, Element::float3),
    vertex_register(5, Element::color),
    vertex_register(7, Element::float2),
    vertex_register(8, Element::float2),
    vertex_register(9, Element::float2),
    vertex_register(10, Element::float2),
    end_declaration,
};
constexpr Word aux_declaration[]{
    stream_zero,
    vertex_register(0, Element::float3),
    vertex_register(3, Element::float3),
    vertex_register(5, Element::color),
    end_declaration,
};

HRESULT create_vertex_shader(void* device, const Word* declaration, void*& code, volatile Word* handle) {
    auto create = com_method<HRESULT, const Word*, const Word*, volatile Word*, Word>(device, 0x12c);
    const auto* tokens = static_cast<const Word*>(com<void*>(code, 0x0c));
    const auto result = create(device, declaration, tokens, handle, 0);
    com<ULONG>(code, 0x08);
    return result;
}

// 10006430. A failed pixel shader stage removes the new vertex shader.
void create_main_shaders(void* device) {
    if (texture_cap(0x15) < 0x101 || texture_cap(0x0c) < 4) return;

    void* code = nullptr;
    if (assemble_dxg_shader_1006523c(dxg_shader_source_10095538, sizeof(dxg_shader_source_10095538),
                                     0, nullptr, &code, nullptr) < 0) return;
    if (create_vertex_shader(device, main_declaration, code, &dxg_main_vertex_shader_100b5894) < 0)
        return;

    if (assemble_dxg_shader_1006523c(dxg_shader_source_10096d50, sizeof(dxg_shader_source_10096d50),
                                     0, nullptr, &code, nullptr) >= 0) {
        auto create = com_method<HRESULT, const Word*, volatile Word*>(device, 0x15c);
        const auto* tokens = static_cast<const Word*>(com<void*>(code, 0x0c));
        const auto result = create(device, tokens, &dxg_main_pixel_shader_100b5898);
        com<ULONG>(code, 0x08);
        if (result >= 0) return;
    }
    com<HRESULT>(device, 0x138, dxg_main_vertex_shader_100b5894);
    dxg_main_vertex_shader_100b5894 = 0;
}

// 10029630. The auxiliary shader runs even if main shader setup fails.
void create_aux_shader(void* device) {
    void* code = nullptr;
    if (assemble_dxg_shader_1006523c(dxg_shader_source_10099bb0, sizeof(dxg_shader_source_10099bb0),
                                     0, nullptr, &code, nullptr) >= 0)
        create_vertex_shader(device, aux_declaration, code, &dxg_aux_vertex_shader_100b6aec);
}

} // namespace

// 100773AE. Neither failure path writes the output pointer.
HRESULT __stdcall create_dxg_shader_buffer_100773ae(Word size, void** output) {
    auto* const storage = allocate_dxg_resource(sizeof(ShaderBuffer));
    if (!storage) return E_OUTOFMEMORY;
    auto* const buffer = ::new (storage) ShaderBuffer{&shader_buffer_methods_1009d370, 1, 0, nullptr};
    const auto status = buffer->methods->allocate(buffer, nullptr, size);
    if (status < 0) buffer->methods->destroy(buffer, nullptr, 1);
    else *output = buffer;
    return status;
}

// 10066D74. The debug comment carries source bytes in little-endian words.
void __fastcall prepare_dxg_shader_lexer_10066d74(void* self) {
    auto& state = *static_cast<ShaderAssemblerState*>(self);
    if (!state.debug) return;
    append_shader_comment(state, 0x54584554u, state.input[0], state.input[3] - state.input[0]); // TEXT
}

// 10065F93. The parser uses the current line when no source mapping is active.
void __cdecl report_dxg_shader_error_10065f93(void* self, const char* format, ...) {
    auto& state = *static_cast<ShaderAssemblerState*>(self);
    char detail[256];
    std::va_list args;
    va_start(args, format);
    dxg_crt_vsnprintf_10087361(detail, sizeof detail, format, args);
    va_end(args);
    detail[sizeof detail - 1] = '\0';

    char text[256];
    const char* const source = state.source_name;
    if (state.validation_state[0] && !std::strcmp(detail, "syntax error")) {
        const auto line = state.validation_state[1];
        if (!line)
            dxg_crt_snprintf_10086da3(text, sizeof text, "%s(%d) : (Assembly Error) shader version expected", source, state.line);
        else if (state.code_bytes && !std::memcmp(state.token, "def", 4))
            dxg_crt_snprintf_10086da3(text, sizeof text, "%s(%d) : (Assembly Error) constant definition in shader body", source, state.line);
        else
            dxg_crt_snprintf_10086da3(text, sizeof text, "%s(%d) : (Assembly Error) statement incomplete", source, line);
    } else {
        const auto line = state.validation_state[2] ? state.validation_state[3] : state.line;
        dxg_crt_snprintf_10086da3(text, sizeof text, "%s(%d) : (Assembly Error) %s", source, line ? line : 1, detail);
    }
    text[sizeof text - 1] = '\0';
    append_shader_string(state.diagnostics, text);
    ++state.messages;
    state.failed = 1;
}

// 10068A94. The effect compiler records its current line, not the mapped line.
void __cdecl report_dxg_effect_error_10068a94(void* self, const char* format, ...) {
    auto& compiler = *static_cast<EffectCompiler*>(self);
    char detail[256];
    std::va_list args;
    va_start(args, format);
    dxg_crt_vsnprintf_10087361(detail, sizeof detail, format, args);
    va_end(args);
    detail[sizeof detail - 1] = '\0';

    char text[256];
    dxg_crt_snprintf_10086da3(text, sizeof text, "%s(%d) : %s", compiler.source_name, compiler.line, detail);
    text[sizeof text - 1] = '\0';
    append_dxg_effect_message_100689fc(&compiler, nullptr, text);
    compiler.has_error = 1;
}

namespace {

enum EffectRootSlot { effect_stack, effect_messages, effect_parameters, effect_techniques, effect_passes };
enum EffectNodeKind : Word {
    fx_header_node = 0x31385846,
    definitions_node = 0x6e666564,
    parameter_node = 0x4d524150,
    technique_node = 0x48434554,
    passes_node = 0x73736170,
    pass_node = 0x53534150,
    assignments_node = 0x6e677361,
    assignment_node = 0x4e475341,
    state_node = 0x6c61766c,
    reference_node = 0x45464552,
    value_node = 0x554c4156,
    identifier_node = 0x6469,
    assembly_node = 0x6d7361,
};

constexpr char effect_internal_error[] = "internal compiler error! %d";

HRESULT __fastcall make_effect_node_10068b02(EffectCompiler* compiler, void*, Word kind,
                                             Word values, Word children, EffectNode** output) {
    if (auto* const node = allocate_effect_node(kind, values, children)) {
        *output = node;
        return S_OK;
    }
    report_dxg_effect_error_10068a94(compiler, "Out of memory!");
    return E_OUTOFMEMORY;
}

void __fastcall push_effect_node_10069e33(EffectCompiler* compiler, void*, EffectNode* node) {
    if (!node || node->next) {
        report_dxg_effect_error_10068a94(compiler, effect_internal_error, 0x737);
        return;
    }
    node->next = compiler->roots[effect_stack];
    compiler->roots[effect_stack] = node;
}

EffectNode* __fastcall pop_effect_node_10069e60(EffectCompiler* compiler) {
    auto*& head = compiler->roots[effect_stack];
    auto* const node = head;
    if (!node) {
        report_dxg_effect_error_10068a94(compiler, effect_internal_error, 0x746);
        return nullptr;
    }
    head = node->next;
    node->next = nullptr;
    return node;
}

const char* effect_node_text(const EffectNode* node) {
    return reinterpret_cast<const char*>(node->values);
}

void copy_effect_values(Word* destination, const EffectNode* source) {
    const Word bytes = source->value_count * sizeof(Word);
    if (bytes) std::memcpy(destination, source->values, bytes);
}

Word pack_effect_color_component(Word bits) {
    static const float color_one = 1.0f, color_zero_bound = 0.0f, color_scale = 255.0f, color_bias = 0.5f;
    std::uint16_t control, truncation;
    std::int64_t rounded;
    Word result;
    __asm {
        fld dword ptr [bits]
        fcom dword ptr [color_one]
        fnstsw ax
        test ah, 1
        jz color_full
        fcom dword ptr [color_zero_bound]
        fnstsw ax
        test ah, 0x41
        jnp color_zero
        fmul dword ptr [color_scale]
        fadd dword ptr [color_bias]
        fstcw word ptr [control]
        fwait
        mov ax, word ptr [control]
        or ah, 0xc
        mov word ptr [truncation], ax
        fldcw word ptr [truncation]
        fistp qword ptr [rounded]
        fldcw word ptr [control]
        mov eax, dword ptr [rounded]
        jmp color_done
    color_full:
        fstp st(0)
        mov eax, 255
        jmp color_done
    color_zero:
        fstp st(0)
        xor eax, eax
    color_done:
        mov dword ptr [result], eax
    }
    return result;
}

HRESULT __fastcall fold_effect_dword_10068b64(EffectCompiler* compiler, void*, Word state_id,
                                              EffectNode** expression) {
    const auto* term = *expression;
    if (term->kind == value_node && !term->child_count) return S_OK;

    const auto* state = effect_states_100acb98;
    while (state->name && state->id != state_id) ++state;
    if (!state->name) {
        report_dxg_effect_error_10068a94(compiler, effect_internal_error, 0x7e6);
        return E_FAIL;
    }

    Word bits = 0;
    do {
        if (term->kind == value_node) {
            if (term->values[0] == 0) {
                bits |= term->values[1];
            } else if (term->values[0] == 2) {
                const Word red = pack_effect_color_component(term->values[1]);
                const Word green = pack_effect_color_component(term->values[2]);
                const Word blue = pack_effect_color_component(term->values[3]);
                const Word alpha = pack_effect_color_component(term->values[4]);
                bits |= (alpha << 24) | (red << 16) | (green << 8) | blue;
            } else {
                report_dxg_effect_error_10068a94(compiler, "invalid type in DWORD expression");
                return E_FAIL;
            }
        } else if (auto* symbol = state->symbols) {
            const auto* const text = effect_node_text(term);
            while (symbol->name && dxg_crt_compare_case_10087be0(symbol->name, text)) ++symbol;
            if (!symbol->name) {
                report_dxg_effect_error_10068a94(compiler, "unknown value in DWORD expression: '%s'", text);
                return E_FAIL;
            }
            bits |= symbol->value;
        }
        term = term->child_count ? term->children[0] : nullptr;
    } while (term);

    EffectNode* replacement;
    const auto status = make_effect_node_10068b02(compiler, nullptr, value_node, 2, 0, &replacement);
    if (status < 0) return status;
    replacement->values[0] = 0;
    replacement->values[1] = bits;
    if (*expression) free_effect_node(*expression);
    *expression = replacement;
    return S_OK;
}

HRESULT __fastcall check_effect_assignment_10068ddb(EffectCompiler* compiler, void*, Word target, Word source) {
    if (effect_assignments_1009cbb0[target][source]) return S_OK;
    report_dxg_effect_error_10068a94(compiler, "invalid assignment: %s = %s",
                                    effect_type_names_100ad624[target], effect_type_names_100ad624[source]);
    return E_FAIL;
}

HRESULT __fastcall register_effect_parameter_10068e20(EffectCompiler* compiler, void*,
                                                      const EffectNode* identifier, Word type) {
    const auto* const name = effect_node_text(identifier);
    auto** slot = &compiler->roots[effect_parameters];
    while (auto* existing = *slot) {
        if (std::strcmp(name, effect_node_text(existing) + sizeof(Word)) == 0) {
            report_dxg_effect_error_10068a94(compiler, "duplicate parameter: '%s'", name);
            return E_FAIL;
        }
        slot = &existing->next;
    }
    const auto status = make_effect_node_10068b02(compiler, nullptr, parameter_node,
                                                  1 + identifier->value_count, 0, slot);
    if (status < 0) return status;
    (*slot)->values[0] = type;
    copy_effect_values((*slot)->values + 1, identifier);
    return S_OK;
}

HRESULT register_effect_named_node(EffectCompiler* compiler, EffectNode** slot, const EffectNode* identifier,
                                  Word kind, const char* duplicate) {
    while (auto* existing = *slot) {
        if (identifier && std::strcmp(effect_node_text(identifier), effect_node_text(existing)) == 0) {
            report_dxg_effect_error_10068a94(compiler, duplicate, effect_node_text(identifier));
            return E_FAIL;
        }
        slot = &existing->next;
    }
    const auto status = make_effect_node_10068b02(compiler, nullptr, kind,
                                                  identifier ? identifier->value_count : 1, 0, slot);
    if (status < 0) return status;
    if (identifier) copy_effect_values((*slot)->values, identifier);
    else (*slot)->values[0] = 0;
    return S_OK;
}

HRESULT __fastcall register_effect_technique_10068ede(EffectCompiler* compiler, void*, const EffectNode* identifier) {
    return register_effect_named_node(compiler, &compiler->roots[effect_techniques], identifier,
                                      technique_node, "duplicate technique: '%s'");
}

HRESULT __fastcall register_effect_pass_10068fa7(EffectCompiler* compiler, void*, const EffectNode* identifier) {
    return register_effect_named_node(compiler, &compiler->roots[effect_passes], identifier,
                                      pass_node, "duplicate pass: '%s'");
}

HRESULT __fastcall find_effect_type_10069070(EffectCompiler* compiler, void*, const EffectNode* identifier, Word* type) {
    const auto* const name = effect_node_text(identifier);
    for (const auto* entry = effect_types_100ac460; entry->name; ++entry) {
        if (dxg_crt_compare_case_10087be0(name, entry->name)) continue;
        if (type) *type = entry->value;
        return S_OK;
    }
    report_dxg_effect_error_10068a94(compiler, "unknown type in parameter declaration: '%s'", name);
    return E_FAIL;
}

HRESULT __fastcall find_effect_state_100690cb(EffectCompiler* compiler, void*, const EffectNode* identifier, Word index,
                                              Word* type, Word* state_id) {
    const auto* const name = effect_node_text(identifier);
    for (const auto* entry = effect_states_100acb98; entry->name; ++entry) {
        if (dxg_crt_compare_case_10087be0(name, entry->name)) continue;
        if (index >= entry->limit) {
            report_dxg_effect_error_10068a94(compiler, "invalid index: '%s[%d]' (must be < %d)", name,
                                            static_cast<Int>(index), static_cast<Int>(entry->limit));
            return E_FAIL;
        }
        if (type) *type = entry->type;
        if (state_id) *state_id = entry->id;
        return S_OK;
    }
    report_dxg_effect_error_10068a94(compiler, "unknown state '%s'", name);
    return E_FAIL;
}

HRESULT __fastcall find_effect_parameter_10069151(EffectCompiler* compiler, void*, const EffectNode* identifier,
                                                  Word* type, Word* index) {
    const auto* const name = effect_node_text(identifier);
    Word ordinal = 0;
    for (const auto* entry = compiler->roots[effect_parameters]; entry; entry = entry->next, ++ordinal) {
        if (std::strcmp(effect_node_text(entry) + sizeof(Word), name)) continue;
        *type = entry->values[0];
        *index = ordinal;
        return S_OK;
    }
    report_dxg_effect_error_10068a94(compiler, "undeclared parameter: '%s'", name);
    return E_FAIL;
}

bool shader_space(char ch) {
    return dxg_crt_has_class(static_cast<signed char>(ch), C1_SPACE);
}

bool apply_line_directive(Word& line, char (&source_name)[256], const char* start, const char* end) {
    if (end - start <= 5 || std::memcmp(start, "#line", 5)) return false;
    auto* cursor = start + 5;
    while (cursor < end && !shader_space(*cursor)) ++cursor;
    while (cursor < end && shader_space(*cursor)) ++cursor;
    const auto* const number = cursor;
    while (cursor < end && !shader_space(*cursor)) ++cursor;
    if (const auto length = static_cast<Word>(cursor - number)) {
        char text[256];
        const auto count = length < sizeof text ? length : sizeof text - 1;
        std::memcpy(text, number, count);
        text[count] = '\0';
        line = static_cast<Word>(dxg_crt_parse_decimal_100873b1(text)) - 1;
    }
    while (cursor < end && *cursor != '"') ++cursor;
    if (cursor == end) return true;
    const auto* const filename = ++cursor;
    while (cursor < end && *cursor != '"') ++cursor;
    if (cursor == filename) return true;
    auto* out = source_name;
    const auto* const limit = out + sizeof source_name - 1;
    for (auto* ch = filename; ch < cursor && out < limit; ++ch) {
        *out++ = *ch;
        if (*ch == '\\' && ch + 1 < cursor && ch[1] == '\\') ++ch;
    }
    *out = '\0';
    return true;
}

void copy_lexeme(char (&token)[256], const char* begin, const char* end) {
    const auto length = static_cast<Word>(end - begin);
    const auto count = length < 256 ? length : 255;
    std::memcpy(token, begin, count);
    token[count] = '\0';
}

bool lexer_digit(char ch) {
    return dxg_crt_has_class(static_cast<signed char>(ch), C1_DIGIT);
}

bool lexer_hex_digit(char ch) {
    return dxg_crt_has_class(static_cast<signed char>(ch), C1_XDIGIT);
}

int hex_digit_value(char ch) {
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
    if (ch >= 'A' && ch <= 'F') return ch - 'A' + 10;
    return 0;
}

// The native decoder advances once after each escape, including numeric escapes.
unsigned char effect_escape(const char*& cursor, const char* end) {
    const char ch = *cursor;
    switch (ch) {
    case 'a': return '\a';
    case 'b': return '\b';
    case 'f': return '\f';
    case 'n': return '\n';
    case 'r': return '\r';
    case 't': return '\t';
    case 'v': return '\v';
    case 'x':
        if (end - cursor > 1 && lexer_hex_digit(cursor[1])) {
            unsigned char value = 0;
            do {
                value = static_cast<unsigned char>((value << 4) | hex_digit_value(*++cursor));
            } while (end - cursor > 1 && lexer_hex_digit(cursor[1]));
            ++cursor;
            return value;
        }
        return 'x';
    default:
        if (ch >= '0' && ch <= '7') {
            unsigned char value = 0;
            for (int i = 0; i < 3 && cursor < end && *cursor >= '0' && *cursor <= '7'; ++i, ++cursor)
                value = static_cast<unsigned char>((value << 3) | (*cursor - '0'));
            return value;
        }
        return static_cast<unsigned char>(ch);
    }
}

void lex_effect_string(EffectCompiler& state) {
    free_dxg_resource(state.scratch);
    state.scratch = nullptr;
    state.scratch_size = 0;
    auto*& cursor = state.input[2];
    const auto* const end = state.input[3];
    const auto* text = cursor;
    while (cursor < end && *cursor != '"' && *cursor != '\n') {
        if (*cursor++ == '\\' && cursor < end) ++cursor;
    }
    if (cursor == end || *cursor == '\n') {
        report_dxg_effect_error_10068a94(&state, "newline in string constant");
        return;
    }
    state.scratch = static_cast<char*>(allocate_dxg_resource(static_cast<Word>(cursor - text) + 1));
    if (!state.scratch) {
        report_dxg_effect_error_10068a94(&state, "out of memory!");
        return;
    }
    while (text < cursor) {
        const auto value = *text == '\\' ? effect_escape(++text, cursor) : static_cast<unsigned char>(*text);
        state.scratch[state.scratch_size++] = static_cast<char>(value);
        if (text < cursor) ++text;
    }
    state.scratch[state.scratch_size] = '\0';
    ++cursor;
}

// 1006952A. These tokens are private to the FX grammar at 100ABB48.
enum EffectToken {
    effect_end = 257, effect_integer, effect_hex, effect_float, effect_identifier,
    effect_declaration, effect_assembly, effect_string, effect_technique, effect_pass,
};

int effect_keyword(const char* text) {
    static constexpr struct { const char* text; EffectToken token; } keywords[]{
        {"technique", effect_technique}, {"pass", effect_pass},
        {"asm", effect_assembly}, {"decl", effect_declaration},
    };
    for (const auto& keyword : keywords)
        if (!dxg_crt_compare_case_10087be0(text, keyword.text)) return keyword.token;
    return effect_identifier;
}

} // namespace

// 1006952A. Embedded shader text is a source span, not a copy.
int __fastcall lex_dxg_effect_1006952a(void* self) {
    auto& state = *static_cast<EffectCompiler*>(self);
    constexpr int letter = C1_ALPHA | C1_UPPER | C1_LOWER;
    auto*& cursor = state.input[2];
    const auto* const end = state.input[3];
    const char* block = nullptr;
    int mode = 0;
    const auto newline = [&] {
        ++state.line;
        state.input[1] = cursor;
    };
    const auto skip_line = [&] {
        while (cursor < end && *cursor != '\n') ++cursor;
    };
    const auto finish_block = [&](const char* stop) {
        state.asm_source = block;
        state.asm_size = block ? static_cast<Word>(stop - block) : 0;
        return mode;
    };

    while (cursor < end) {
        const auto* const begin = cursor;
        const auto ch = static_cast<signed char>(*cursor++);
        if (ch == '\n') {
            newline();
        } else if (shader_space(static_cast<char>(ch))) {
            continue;
        } else if (ch == '#' && begin == state.input[1]) {
            skip_line();
            if (!apply_line_directive(state.line, state.source_name, begin, cursor))
                report_dxg_effect_error_10068a94(self, "preprocessor directives are not supported.");
        } else if ((ch == '/' && cursor < end && *cursor == '/') || (ch == ';' && mode == effect_assembly)) {
            skip_line();
        } else if (ch == '/' && cursor < end && *cursor == '*') {
            ++cursor;
            while (cursor < end) {
                if (*cursor == '*' && end - cursor > 1 && cursor[1] == '/') break;
                if (*cursor++ == '\n') newline();
            }
            if (cursor == end) report_dxg_effect_error_10068a94(self, "comment extends past end-of-file");
            else cursor += 2;
        } else if (mode) {
            if (ch == '{') {
                block = cursor;
                const auto* stop = static_cast<const char*>(std::memchr(state.source_name, '\0', sizeof state.source_name));
                const auto count = stop ? static_cast<std::size_t>(stop - state.source_name) : sizeof state.source_name - 1;
                std::memcpy(state.asm_filename, state.source_name, count);
                state.asm_filename[count] = '\0';
                state.asm_line = state.line;
            } else if (ch == '}') {
                return finish_block(begin);
            } else if (!block) {
                cursor = begin;
                return finish_block(begin);
            }
        } else if (ch == '_' || dxg_crt_has_class(ch, letter)) {
            while (cursor < end && (*cursor == '_' || dxg_crt_has_class(static_cast<signed char>(*cursor), letter | C1_DIGIT)))
                ++cursor;
            copy_lexeme(state.token, begin, cursor);
            const auto keyword = effect_keyword(state.token);
            if (keyword != effect_assembly && keyword != effect_declaration) return keyword;
            mode = keyword;
        } else if (ch == '0' && cursor < end && *cursor == 'x') {
            const auto* const digits = ++cursor;
            while (cursor < end) {
                if (!lexer_digit(*cursor)) {
                    const int lower = dxg_crt_lower_10087cb0(static_cast<signed char>(*cursor));
                    if (lower < 'a' || lower > 'f') break;
                }
                ++cursor;
            }
            copy_lexeme(state.token, digits, cursor);
            return effect_hex;
        } else if (lexer_digit(static_cast<char>(ch)) || (ch == '.' && cursor < end && lexer_digit(*cursor))) {
            int token = effect_integer;
            while (cursor < end) {
                if (!lexer_digit(*cursor)) {
                    if (*cursor != '.') break;
                    token = effect_float;
                }
                ++cursor;
            }
            copy_lexeme(state.token, begin, cursor);
            if (cursor < end && *cursor == 'f') {
                ++cursor;
                token = effect_float;
            }
            return token;
        } else if (ch == '"') {
            lex_effect_string(state);
            return effect_string;
        } else {
            return ch;
        }
    }
    if (cursor != end) return -1;
    cursor = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(end) + 1);
    return effect_end;
}

// 100660C9, mnemonic and modifier strings at 1009B5B4.
int __fastcall classify_dxg_shader_token_100660c9(void* self) {
    auto& state = *static_cast<ShaderAssemblerState*>(self);
    struct Mnemonic { std::string_view text; WORD opcode; unsigned char token; };
    static constexpr Mnemonic shared[]{
        {"nop", 0, 4}, {"mov", 1, 6}, {"add", 2, 7}, {"sub", 3, 7}, {"mad", 4, 8},
        {"mul", 5, 7}, {"dp3", 8, 7}, {"dp4", 9, 7}, {"frc", 19, 6},
    };
    static constexpr Mnemonic pixel[]{
        {"lrp", 18, 8}, {"cnd", 80, 8}, {"cmp", 88, 8},
    };
    static constexpr Mnemonic pixel_early[]{
        {"texcoord", 64, 5}, {"texkill", 65, 5}, {"tex", 66, 5}, {"texbem", 67, 6},
        {"texbeml", 68, 6}, {"texreg2ar", 69, 6}, {"texreg2gb", 70, 6}, {"texm3x2pad", 71, 6},
        {"texm3x2tex", 72, 6}, {"texm3x3pad", 73, 6}, {"texm3x3tex", 74, 6}, {"texm3x3spec", 76, 7},
        {"texm3x3vspec", 77, 6}, {"texm3x2depth", 84, 6}, {"texdp3", 85, 6}, {"texreg2rgb", 82, 6},
        {"texm3x3", 86, 6}, {"texdp3tex", 83, 6},
    };
    static constexpr Mnemonic pixel_late[]{
        {"phase", 0xfffd, 4}, {"texcrd", 64, 6}, {"texkill", 65, 5},
        {"texdepth", 87, 5}, {"texld", 66, 6}, {"bem", 89, 7},
    };
    static constexpr Mnemonic vertex[]{
        {"rcp", 6, 6}, {"rsq", 7, 6}, {"min", 10, 7}, {"max", 11, 7}, {"slt", 12, 7},
        {"sge", 13, 7}, {"exp", 14, 6}, {"log", 15, 6}, {"lit", 16, 6}, {"dst", 17, 7},
        {"m4x4", 20, 7}, {"m4x3", 21, 7}, {"m3x4", 22, 7}, {"m3x3", 23, 7}, {"m3x2", 24, 7},
        {"expp", 78, 6}, {"logp", 79, 6},
    };
    const auto* separator = std::strchr(state.token, '_');
    const auto length = separator ? static_cast<std::size_t>(separator - state.token) : std::strlen(state.token);
    if (length > 15) return 265;
    const std::string_view name{state.token, length};
    const auto find = [&](const auto& entries) -> const Mnemonic* {
        for (const auto& entry : entries)
            if (name == entry.text) return &entry;
        return nullptr;
    };
    const auto* mnemonic = find(shared);
    if (!mnemonic) {
        if (state.pixel) {
            mnemonic = find(pixel);
            if (!mnemonic) mnemonic = state.version < 0xffff0104 ? find(pixel_early) : find(pixel_late);
        } else mnemonic = find(vertex);
    }
    if (!mnemonic) return 265;

    Word modifier = 0;
    if (separator) {
        if (!state.pixel) return 265;
        const char* scale = separator + 1;
        const auto* last = std::strchr(scale, '_');
        const auto scale_length = last ? static_cast<std::size_t>(last - scale) : std::strlen(scale);
        if (scale_length == 2) {
            if (scale[0] == 'x' && scale[1] == '8') modifier = 3;
            else if (scale[0] == 'x' && scale[1] == '4') modifier = 2;
            else if (scale[0] == 'x' && scale[1] == '2') modifier = 1;
            else if (scale[0] == 'd' && scale[1] == '2') modifier = 15;
            else if (scale[0] == 'd' && scale[1] == '4') modifier = 14;
            else if (scale[0] == 'd' && scale[1] == '8') modifier = 13;
        }
        const char* const saturate = !modifier ? scale : last ? last + 1 : nullptr;
        if (saturate) {
            if ((!modifier && last) || std::strcmp(saturate, "sat")) return 265;
            modifier |= 0x10;
        }
    }
    state.opcode = mnemonic->opcode;
    state.modifier = modifier << 24;
    return 256 + mnemonic->token;
}

// 10066FC1. EOF is a token once; further reads return -1.
int __fastcall lex_dxg_shader_10066fc1(void* self) {
    auto& state = *static_cast<ShaderAssemblerState*>(self);
    constexpr int letter = C1_ALPHA | C1_UPPER | C1_LOWER;
    auto*& cursor = state.input[2];
    const auto* const end = state.input[3];
    const auto next_line = [&] {
        ++state.line;
        state.input[1] = cursor + 1;
    };
    state.validation_state[0] = 0;

    while (cursor < end) {
        const auto* const begin = cursor;
        const int ch = static_cast<signed char>(*cursor++);
        if (ch == '\n') {
            ++state.line;
            state.input[1] = cursor;
        } else if (shader_space(static_cast<char>(ch))) {
            continue;
        } else if (ch == '#' && begin == state.input[1]) {
            while (cursor < end && *cursor != '\n') ++cursor;
            if (!apply_line_directive(state.line, state.source_name, begin, cursor))
                report_dxg_shader_error_10065f93(self, "preprocessor directives are not supported");
        } else if (ch == ';' || (ch == '/' && cursor < end && *cursor == '/')) {
            while (cursor < end && *cursor != '\n') ++cursor;
        } else if (ch == '/' && cursor < end && *cursor == '*') {
            ++cursor;
            while (cursor < end) {
                if (*cursor == '*' && end - cursor > 1 && cursor[1] == '/') break;
                if (*cursor == '\n') next_line();
                ++cursor;
            }
            if (cursor == end) report_dxg_shader_error_10065f93(self, "comment extends past end-of-file");
            else cursor += 2;
        } else if (dxg_crt_has_class(ch, letter)) {
            while (cursor < end && (*cursor == '_' || dxg_crt_has_class(static_cast<signed char>(*cursor), letter | C1_DIGIT)))
                ++cursor;
            copy_lexeme(state.token, begin, cursor);
            state.validation_state[0] = 1;
            if (!std::strcmp(state.token, "vs")) return 257;
            if (!std::strcmp(state.token, "ps")) return 258;
            if (!std::strcmp(state.token, "def")) return 259;
            const auto token = classify_dxg_shader_token_100660c9(self);
            if (token == 265) state.validation_state[0] = 0;
            return token;
        } else if (dxg_crt_has_class(ch, C1_DIGIT)) {
            int token = 266;
            while (cursor < end) {
                if (!dxg_crt_has_class(static_cast<signed char>(*cursor), C1_DIGIT)) {
                    const char next = *cursor;
                    if (!(state.version && (next == '.' || next == 'e')) &&
                        !((next == '+' || next == '-') && cursor[-1] == 'e')) break;
                    token = 267;
                }
                ++cursor;
            }
            copy_lexeme(state.token, begin, cursor);
            if (state.version && cursor < end && *cursor == 'f') {
                ++cursor;
                token = 267;
            }
            return token;
        } else {
            if (ch == '+') state.validation_state[0] = 1;
            return ch;
        }
    }
    if (cursor != end) return -1;
    cursor = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(end) + 1);
    state.validation_state[0] = 1;
    return 268;
}

// 100674D9. Action numbers come from the parser's native rule dispatch.
void __fastcall reduce_dxg_shader_100674d9(void* self, void*, int action) {
    auto& state = *static_cast<ShaderAssemblerState*>(self);
    using Slot = ShaderAssemblerState::BlockSlot;
    auto& integers = state.blocks[Slot::integers];
    auto& floats = state.blocks[Slot::floats];
    auto& registers = state.blocks[Slot::registers];
    auto& instructions = state.blocks[Slot::instructions];
    auto& code = state.blocks[Slot::bytecode];
    constexpr Word register_type = 0x70000000;
    constexpr Word constant_register = 0x20000000;
    constexpr Word source_modifier = 0x0f000000;
    constexpr Word relative_address = 0x2000;
    constexpr Word register_number = 0x1fff;
    constexpr Word ps_1_4 = 0xffff0104;
    constexpr char constant_modifiers[] = "constant modifiers not supported in ps.1.4";
    constexpr char illegal_index_register[] = "illegal register in index expression";
    constexpr char illegal_register_number[] = "illegal register number";

    switch (action) {
    case 4:
    case 5: {
        const auto minor = pop_shader_token(integers);
        const auto major = pop_shader_token(integers);
        if ((major | minor) & 0xffffff00u) {
            report_dxg_shader_error_10065f93(self, "invalid version");
        } else {
            state.pixel = action == 5;
            state.version = (state.pixel ? 0xffff0000u : 0xfffe0000u) | (major << 8) | minor;
            state.validation_state[1] = state.line;
        }
        break;
    }
    case 10: {
        const auto target = pop_shader_token(registers);
        Word values[4];
        for (int i = 3; i >= 0; --i) values[i] = pop_shader_token(floats);
        define_shader_constant(state, target, values);
        break;
    }
    case 13:
    case 14:
    case 15:
    case 16:
    case 17: {
        const int count = action - 13;
        Word operands[4];
        for (int i = count - 1; i >= 0; --i) operands[i] = pop_shader_token(registers);
        const auto modifier = pop_shader_token(instructions);
        auto opcode = pop_shader_token(instructions);
        if (count) operands[0] |= modifier;
        if (action == 16 && !state.pixel && (opcode & 0xffff) == 3) {
            opcode = (opcode & 0xffff0002u) | 2;
            operands[2] ^= 0x01000000u;
        }
        push_shader_token(code, opcode);
        for (int i = 0; i < count; ++i) push_shader_token(code, operands[i]);
        state.code_bytes += 4 * (count + 1);
        break;
    }
    case 18: {
        const auto target = pop_shader_token(registers);
        push_shader_token(registers, target | 0x000f0000u);
        break;
    }
    case 19:
    case 24: {
        auto* const text = pop_shader_lexeme(state);
        const auto token = pop_shader_token(registers);
        const auto result = action == 19
            ? (token & 0xfff0ffffu) | shader_write_mask(state, text)
            : (token & 0xff00ffffu) | shader_swizzle(state, text);
        push_shader_token(registers, result);
        free_dxg_resource(text);
        state.validation_state[2] = 0;
        break;
    }
    case 20: {
        const auto token = pop_shader_token(registers);
        push_shader_token(registers, token);
        if (state.version == ps_1_4 && (token & register_type) == constant_register &&
            (token & source_modifier))
            report_dxg_shader_error_10065f93(self, constant_modifiers);
        break;
    }
    case 21: {
        auto token = pop_shader_token(registers);
        if (state.version == ps_1_4 && (token & register_type) == constant_register) {
            report_dxg_shader_error_10065f93(self, constant_modifiers);
        } else {
            switch (token & source_modifier) {
            case 0: token |= 0x01000000u; break;
            case 0x02000000: token = (token & 0xf3ffffffu) | 0x03000000u; break;
            case 0x04000000: token = (token & 0xf5ffffffu) | 0x05000000u; break;
            case 0x07000000: token = (token & 0xf8ffffffu) | 0x08000000u; break;
            case 0x09000000:
            case 0x0a000000:
                report_dxg_shader_error_10065f93(self, "negate and divide modifiers cannot be combined");
                break;
            }
        }
        push_shader_token(registers, token);
        break;
    }
    case 22: {
        pop_shader_token(integers);
        const auto token = pop_shader_token(registers);
        if (!state.pixel)
            report_dxg_shader_error_10065f93(self, "complement not supported in vertex shaders");
        else if (state.version == ps_1_4 && (token & register_type) == constant_register)
            report_dxg_shader_error_10065f93(self, constant_modifiers);
        else if (token & source_modifier)
            report_dxg_shader_error_10065f93(self, "complement cannot be used with other modifiers");
        push_shader_token(registers, (token & 0xf6ffffffu) | 0x06000000u);
        break;
    }
    case 23: {
        const auto token = pop_shader_token(registers);
        push_shader_token(registers, (token & 0xffe4ffffu) | 0x00e40000u);
        break;
    }
    case 25:
    case 26: {
        auto* const text = pop_shader_lexeme(state);
        const bool indexed = action == 26;
        const auto index = indexed ? pop_shader_token(registers) : 0;
        push_shader_token(registers, shader_register(state, text, index, indexed) | 0x80000000u);
        free_dxg_resource(text);
        state.validation_state[2] = 0;
        break;
    }
    case 27: {
        const auto token = pop_shader_token(registers);
        if (state.pixel) report_dxg_shader_error_10065f93(self, "syntax error");
        else if (token != 0xb0000000u) report_dxg_shader_error_10065f93(self, illegal_index_register);
        push_shader_token(registers, relative_address);
        break;
    }
    case 28: {
        const auto index = pop_shader_token(integers);
        if (index & ~register_number)
            report_dxg_shader_error_10065f93(self, illegal_register_number);
        push_shader_token(registers, index);
        break;
    }
    case 29: {
        const auto index = pop_shader_token(registers);
        const auto token = pop_shader_token(registers);
        if (state.pixel) report_dxg_shader_error_10065f93(self, "syntax error");
        else if (token != 0xb0000000u) report_dxg_shader_error_10065f93(self, illegal_index_register);
        else if (index & relative_address)
            report_dxg_shader_error_10065f93(self, "a0.x can only appear once in an index expression");
        push_shader_token(registers, index | relative_address);
        break;
    }
    case 30: {
        const auto addend = pop_shader_token(integers);
        const auto index = pop_shader_token(registers);
        const auto sum = (index & register_number) + addend;
        if (sum & ~register_number)
            report_dxg_shader_error_10065f93(self, illegal_register_number);
        push_shader_token(registers, (index & ~register_number) | (sum & register_number));
        break;
    }
    case 31:
        state.validation_state[1] = state.line;
        break;
    case 32: case 33: case 34: case 35: case 36:
    case 37: case 38: case 39: case 40: case 41: {
        const bool coissue = (action & 1) != 0;
        if (coissue && !state.pixel)
            report_dxg_shader_error_10065f93(self, "coissue not supported in vertex shaders");
        push_shader_token(instructions, state.opcode | (coissue ? 0x40000000u : 0));
        push_shader_token(instructions, state.modifier);
        mark_shader_instruction(state);
        break;
    }
    case 42:
    case 43:
    case 44: {
        const auto number = pop_shader_token(integers);
        const auto exact = static_cast<double>(number);
        const auto value = static_cast<float>(action == 44 ? -exact : exact);
        push_shader_token(floats, load<Word>(&value));
        break;
    }
    case 47: {
        const auto bits = pop_shader_token(floats);
        push_shader_token(floats, bits ^ 0x80000000u);
        break;
    }
    case 48:
        append_shader_string(state.lexemes, state.token);
        push_shader_token(state.blocks[Slot::lexeme_lines], state.line);
        break;
    case 49:
        push_shader_token(integers, dxg_crt_parse_decimal_100873b1(state.token));
        break;
    case 50: {
        // A float lexeme always starts with a digit accepted by the same CRT.
        float value;
        dxg_crt_sscanf_100860fe(state.token, "%f", &value);
        push_shader_token(floats, load<Word>(&value));
        break;
    }
    default:
        // The native table routes these actions straight to the stack error checks.
        break;
    }

    // 100750BA clears each error it reads. Stop at the first failure.
    const auto failed = [](auto& stack) { return std::exchange(stack.error, S_OK) < 0; };
    if (failed(state.lexemes) || failed(state.blocks[Slot::lexeme_lines]) || failed(integers) ||
        failed(registers) || failed(code) || failed(floats))
        report_dxg_shader_error_10065f93(self, "Internal assembler error! %d", 955);
}

// 100750C2. Blank diagnostic entries occupy space but are not copied.
HRESULT pack_shader_diagnostics(const ShaderAssemblerState::Diagnostics& diagnostics, void** output) {
    *output = nullptr;
    if (!diagnostics.bytes) return S_OK;
    const auto result = create_dxg_shader_buffer_100773ae(diagnostics.count + diagnostics.bytes + 1, output);
    if (result < 0) return result;
    auto* text = com<char*>(*output, 0x0c);
    for (Word i = 0; i < diagnostics.count; ++i) {
        const auto* const line = diagnostics.lines[i];
        if (!line) continue;
        const auto length = std::strlen(line);
        std::memcpy(text, line, length);
        text += length;
        *text++ = '\n';
    }
    *text = '\0';
    return S_OK;
}

// 100682C9. The parser supplies token stacks; the wrapper owns their published buffers.
HRESULT __fastcall assemble_dxg_shader_body_100682c9(void* self, void*, const char* data, Word size,
        const char* source_name, Word line, Word flags, void** constants, void** code, void** errors) {
    if (constants) *constants = nullptr;
    if (code) *code = nullptr;
    if (errors) *errors = nullptr;
    if (!data || !size) return static_cast<HRESULT>(0x8876086cu);

    auto& state = *static_cast<ShaderAssemblerState*>(self);
    state.input[0] = state.input[1] = state.input[2] = data;
    state.input[3] = data + size;
    state.line = line ? line : 1;
    state.debug = flags & 1;
    for (auto& value : state.validation_state) value = 0;
    state.pixel = state.version = 0;
    if (source_name) std::memcpy(state.source_name, source_name, std::strlen(source_name) + 1);
    else {
        state.source_name[0] = '\0';
        prepare_dxg_shader_lexer_10066d74(self);
    }
    state.mapped_name[0] = '\0';
    state.mapped_line = 0;

    constexpr int numeric_locale = 4;
    auto* const locale = copy_effect_locale(dxg_crt_set_locale_1008755b(numeric_locale, nullptr));
    const bool change_locale = !locale || std::strcmp(locale, "C");
    if (change_locale) dxg_crt_set_locale_1008755b(numeric_locale, "C");
    if (parse_dxg_shader_10067e10()) state.failed = 1;
    if (locale) {
        if (change_locale) dxg_crt_set_locale_1008755b(numeric_locale, locale);
        dxg_crt_free_10087447(locale);
    }

    auto* validation_buffer = const_cast<void*>(static_cast<const void*>(source_name));
    if (!state.failed && constants && !state.pixel) {
        if (create_dxg_shader_buffer_100773ae(state.constant_bytes, constants) < 0) return E_OUTOFMEMORY;
        auto* storage = com<Word*>(*constants, 0x0c);
        while (state.constant_bytes) {
            state.constant_bytes -= 4;
            storage[state.constant_bytes / 4] = pop_shader_token(state.blocks[ShaderAssemblerState::constants]);
        }
    }
    if (!state.failed && code) {
        static constexpr char signature[] = "D3DX8 Shader Assembler Version 0.91";
        static_assert(sizeof signature == 36);
        const auto bytes = state.code_bytes + 0x30 + (state.pixel ? state.constant_bytes : 0);
        if (create_dxg_shader_buffer_100773ae(bytes, code) < 0) return E_OUTOFMEMORY;
        auto* const storage = com<Word*>(*code, 0x0c);
        storage[0] = state.version;
        storage[1] = 0x9fffe;
        std::memcpy(storage + 2, signature, sizeof signature);
        auto* tail = storage + bytes / 4 - 1;
        *tail-- = 0xffff;
        for (Word remaining = state.code_bytes; remaining; remaining -= 4)
            *tail-- = pop_shader_token(state.blocks[ShaderAssemblerState::bytecode]);
        if (state.pixel) {
            for (; state.constant_bytes; state.constant_bytes -= 4)
                *tail-- = pop_shader_token(state.blocks[ShaderAssemblerState::constants]);
        }
        validation_buffer = *code;
    }
    if (!state.failed && !(flags & 2)) {
        if (!state.code_bytes) report_dxg_shader_error_10065f93(self, "statement expected");
        else validate_shader_tokens(state, validation_buffer, errors != nullptr);
    }
    if (errors && state.messages) {
        const auto result = pack_shader_diagnostics(state.diagnostics, errors);
        if (result < 0) return result;
    }
    return state.failed ? static_cast<HRESULT>(0x88760b59u) : S_OK;
}

// 1006523C. Construct the parser before touching any caller-owned outputs.
HRESULT __stdcall assemble_dxg_shader_1006523c(const char* data, Word size, Word flags,
                                                void** constants, void** code, void** errors) {
    ShaderAssemblerState state;
    dxg_shader_compiler_100c64e8 = &state;

    if (constants) *constants = nullptr;
    if (code) *code = nullptr;
    if (errors) *errors = nullptr;
    const auto result = assemble_dxg_shader_body_100682c9(&state, nullptr, data, size, nullptr, 1, flags,
                                                         constants, code, errors);
    free_shader_strings(state.diagnostics);
    for (int i = ShaderAssemblerState::bytecode; i >= 0; --i) free_dxg_resource(state.blocks[i].data);
    free_shader_strings(state.lexemes);
    return result < 0 ? result : S_OK;
}

namespace {

void pack_effect_messages(EffectNode* messages, void** output) {
    *output = nullptr;
    Word bytes = 1;
    for (auto* node = messages; node; node = node->next)
        bytes += static_cast<Word>(std::strlen(effect_node_text(node))) + 1;
    if (create_dxg_shader_buffer_100773ae(bytes, output) < 0) return;

    auto* end = com<char*>(*output, 0x0c) + bytes - 1;
    *end = '\0';
    for (auto* node = messages; node; node = node->next) {
        const auto* const text = effect_node_text(node);
        const auto size = std::strlen(text) + 1;
        end -= size;
        std::memcpy(end, text, size);
        end[size - 1] = '\n';
    }
}

struct EffectDeclarationCompiler {
    EffectNode* root{};
    EffectNode* messages{};
    Word failed{};
    Word line{1};
    char source_name[0x100];
    const char* input[4]{};
    char token[0x100];
};
static_assert(sizeof(EffectDeclarationCompiler) == 0x220 &&
              offsetof(EffectDeclarationCompiler, input) == 0x110 &&
              offsetof(EffectDeclarationCompiler, token) == 0x120);

} // namespace

// 10075400.
void __cdecl report_dxg_vertex_declaration_error_10075400(void* object, const char* format, ...) {
    auto& state = *static_cast<EffectDeclarationCompiler*>(object);
    char detail[256];
    std::va_list args;
    va_start(args, format);
    dxg_crt_vsnprintf_10087361(detail, sizeof detail, format, args);
    va_end(args);
    detail[sizeof detail - 1] = '\0';
    char message[256];
    dxg_crt_snprintf_10086da3(message, sizeof message, "%s(%d) : %s", state.source_name, state.line, detail);
    message[sizeof message - 1] = '\0';
    append_compiler_message(state.messages, message, std::strlen(message));
    state.failed = 1;
}

// 10075618.
int __fastcall lex_dxg_vertex_declaration_10075618(void* object) {
    auto& state = *static_cast<EffectDeclarationCompiler*>(object);
    auto*& cursor = state.input[2];
    const auto* const end = state.input[3];
    const auto newline = [&] {
        ++state.line;
        state.input[1] = ++cursor;
    };
    const auto alpha = [](char ch) {
        return dxg_crt_has_class(static_cast<signed char>(ch), C1_ALPHA | C1_UPPER | C1_LOWER);
    };
    while (cursor < end) {
        const auto* const start = cursor;
        const auto ch = *cursor++;
        if (ch == '\n') {
            --cursor;
            newline();
        } else if (shader_space(ch)) {
            continue;
        } else if (ch == '#' && start == state.input[1]) {
            while (cursor < end && *cursor != '\n') ++cursor;
            if (!apply_line_directive(state.line, state.source_name, start, cursor))
                report_dxg_vertex_declaration_error_10075400(&state, "preprocessor directives are not supported.");
        } else if (ch == '/' && cursor < end && *cursor == '/') {
            while (cursor < end && *cursor != '\n') ++cursor;
        } else if (ch == '/' && cursor < end && *cursor == '*') {
            ++cursor;
            while (cursor < end && !(*cursor == '*' && cursor + 1 < end && cursor[1] == '/')) {
                if (*cursor == '\n') newline();
                else ++cursor;
            }
            if (cursor == end)
                report_dxg_vertex_declaration_error_10075400(&state, "comment extends past end-of-file");
            else
                cursor += 2;
        } else if (alpha(ch)) {
            while (cursor < end && (alpha(*cursor) || lexer_digit(*cursor) || *cursor == '_')) ++cursor;
            copy_lexeme(state.token, start, cursor);
            constexpr const char* keywords[] = {"stream", "skip", "fvf", "ubyte", "short", "float", "d3dcolor"};
            for (int i = 0; i != 7; ++i) {
                if (!dxg_crt_compare_case_10087be0(state.token, keywords[i])) return 257 + i;
            }
            return 266;
        } else if (ch == '0' && cursor < end && *cursor == 'x') {
            const auto* const digits = ++cursor;
            while (cursor < end && lexer_hex_digit(*cursor)) ++cursor;
            copy_lexeme(state.token, digits, cursor);
            return 265;
        } else if (lexer_digit(ch)) {
            while (cursor < end && lexer_digit(*cursor)) ++cursor;
            copy_lexeme(state.token, start, cursor);
            return 264;
        } else {
            return static_cast<signed char>(ch);
        }
    }
    if (cursor != end) return -1;
    ++cursor;
    return 267;
}

namespace {

constexpr Word declaration_word_node = 0x78787878;
constexpr Word declaration_end = UINT32_MAX, declaration_stream = 0x20000000;
constexpr HRESULT invalid_declaration = static_cast<HRESULT>(0x8876086cu);

EffectNode* make_declaration_node(EffectDeclarationCompiler& state, Word words, Word children = 0) {
    auto* const node = allocate_effect_node(declaration_word_node, words, children);
    if (!node) report_dxg_vertex_declaration_error_10075400(&state, "Out of memory!");
    return node;
}

// 100754ED.
HRESULT encode_declaration_register(EffectDeclarationCompiler& state, Word type, const char* name,
                                    Word dimension, Word& token) {
    Word format;
    if (type == 0 && dimension == 4) format = 5;
    else if (type == 1 && dimension == 2) format = 6;
    else if (type == 1 && dimension == 4) format = 7;
    else if (type == 2 && dimension >= 1 && dimension <= 4) format = dimension - 1;
    else if (type == 3 && dimension == 1) format = 4;
    else {
        report_dxg_vertex_declaration_error_10075400(&state, "Invalid dimension");
        return E_FAIL;
    }
    auto* digit = name + 1;
    if (*name == 'v') {
        while (lexer_digit(*digit)) ++digit;
        if (!*digit) {
            token = 0x40000000 | (format << 16) | static_cast<Word>(dxg_crt_parse_decimal_100873b1(name + 1));
            return S_OK;
        }
    }
    report_dxg_vertex_declaration_error_10075400(&state, "Vertex register expected (v#)");
    return E_FAIL;
}

// 100755C9 and the name table at 100AEEA0.
bool add_fvf_mask(EffectDeclarationCompiler& state, const char* name, Word& mask) {
    constexpr EffectNamedWord fields[] = {
        {"XYZ", 2}, {"XYZRHW", 4}, {"XYZB1", 6}, {"XYZB2", 8}, {"XYZB3", 10},
        {"XYZB4", 12}, {"XYZB5", 14}, {"LASTBETA_UBYTE4", 0x1000}, {"NORMAL", 0x10},
        {"PSIZE", 0x20}, {"DIFFUSE", 0x40}, {"SPECULAR", 0x80},
        {"TEX0", 0}, {"TEX1", 0x100}, {"TEX2", 0x200}, {"TEX3", 0x300}, {"TEX4", 0x400},
        {"TEX5", 0x500}, {"TEX6", 0x600}, {"TEX7", 0x700}, {"TEX8", 0x800},
    };
    for (const auto& field : fields) {
        if (!dxg_crt_compare_case_10087be0(name, field.name)) {
            mask |= field.value;
            return true;
        }
    }
    constexpr Word size_encoding[] = {3, 0, 1, 2};
    char coordinate[] = "TEXCOORDSIZE1_0";
    for (Word size = 0; size != 4; ++size) {
        coordinate[12] = static_cast<char>('1' + size);
        for (Word stage = 0; stage != 8; ++stage) {
            coordinate[14] = static_cast<char>('0' + stage);
            if (!dxg_crt_compare_case_10087be0(name, coordinate)) {
                mask |= size_encoding[size] << (16 + 2 * stage);
                return true;
            }
        }
    }
    report_dxg_vertex_declaration_error_10075400(&state, "Unknown identifier in FVF experssion");
    return false;
}

// 10077401, 100774C9 and 100774ED.
HRESULT write_fvf_declaration(Word fvf, Word* output) {
    const Word textures = (fvf >> 8) & 15;
    if ((fvf & 0xe001) || textures > 8) return invalid_declaration;
    const Word position = fvf & 14;
    const Word weights = position >= 6 ? position / 2 - 2 : 0;
    *output++ = declaration_stream;
    if (position) *output++ = position == 4 ? 0x40030000 : 0x40020000;
    if (weights) {
        if (fvf & 0x1000) {
            if (weights > 1) *output++ = 0x40000001 | ((weights - 2) << 16);
            *output++ = 0x40050002;
        } else {
            if (weights == 5) return invalid_declaration;
            *output++ = 0x40000001 | ((weights - 1) << 16);
        }
    }
    bool has_prefix = position != 0;
    if (fvf & 0x10) {
        if (has_prefix) *output++ = 0x40020003;
        has_prefix = true;
    }
    if (fvf & 0x20) {
        *output++ = 0x40000004;
        has_prefix = true;
    }
    if (fvf & 0x40) {
        if (has_prefix) *output++ = 0x40040005;
        has_prefix = true;
    }
    if ((fvf & 0x80) && has_prefix) *output++ = 0x40040006;
    constexpr Word texture_dimension[] = {2, 3, 4, 1};
    for (Word stage = 0; stage < textures; ++stage) {
        const auto format = texture_dimension[(fvf >> (16 + 2 * stage)) & 3] - 1;
        *output++ = 0x40000000 | (format << 16) | (stage + 7);
    }
    *output = declaration_end;
    return S_OK;
}

} // namespace

// 10075BEE. Statement nodes own the rest of the declaration through child zero.
void __fastcall reduce_dxg_vertex_declaration_10075bee(void* object, void*, int action, int count) {
    auto& state = *static_cast<EffectDeclarationCompiler*>(object);
    if (state.failed) return;
    EffectNode* arguments[3]{};
    for (int i = count; i > 0; --i) {
        auto* const node = state.root;
        if (!node) {
            report_dxg_vertex_declaration_error_10075400(&state, "Internal compiler error! %d", 0x2d2);
            continue;
        }
        arguments[i - 1] = node;
        state.root = node->next;
        node->next = nullptr;
    }
    auto take = [](EffectNode*& node) {
        auto* const owned = node;
        node = nullptr;
        return owned;
    };
    EffectNode* result = nullptr;
    if (!state.failed) {
        switch (action) {
        case 0:
            result = make_declaration_node(state, 1);
            if (result) result->values[0] = declaration_end;
            break;
        case 1: {
            if ((arguments[0]->values[0] & 0xe0000000) != declaration_stream) {
                auto* const stream = make_declaration_node(state, 1, 1);
                if (!stream) break;
                stream->values[0] = declaration_stream;
                stream->children[0] = arguments[0];
                arguments[0] = stream;
            }
            auto* tail = arguments[0];
            while (tail->children[0]) tail = tail->children[0];
            auto* const end = make_declaration_node(state, 1);
            if (!end) break;
            end->values[0] = declaration_end;
            tail->children[0] = end;
            result = take(arguments[0]);
            break;
        }
        case 2:
        case 3:
            result = take(arguments[0]);
            if (action == 3) result->children[0] = take(arguments[1]);
            break;
        case 4:
        case 5:
            result = make_declaration_node(state, 1, 1);
            if (result) {
                const auto number = arguments[0]->values[0];
                result->values[0] = action == 4 ? number | declaration_stream : (number | 0x5000) << 16;
            }
            break;
        case 6: {
            Word words[24];
            if (write_fvf_declaration(arguments[0]->values[0], words) < 0) break;
            Word size = 0;
            while (words[size] != declaration_end) ++size;
            // The native node also emits an unwritten word after its end token.
            result = make_declaration_node(state, size, 1);
            if (result) std::memcpy(result->values, words + 1, size * sizeof(Word));
            break;
        }
        case 7:
        case 8:
            result = make_declaration_node(state, 1, 1);
            if (result && encode_declaration_register(state, arguments[0]->values[0],
                    effect_node_text(arguments[1]), action == 7 ? 1 : arguments[2]->values[0],
                    result->values[0]) < 0) {
                free_effect_node(result);
                result = nullptr;
            }
            break;
        case 9: case 10: case 11: case 12:
            result = make_declaration_node(state, 1);
            if (result) result->values[0] = action - 9;
            break;
        case 13:
        case 14:
            result = action == 13 ? make_declaration_node(state, 1) : take(arguments[1]);
            if (result) {
                if (action == 13) result->values[0] = 0;
                if (!add_fvf_mask(state, effect_node_text(arguments[0]), result->values[0])) {
                    free_effect_node(result);
                    result = nullptr;
                }
            }
            break;
        case 15:
        case 16:
            result = make_declaration_node(state, 1);
            if (result) {
                const auto parsed = action == 15
                    ? dxg_crt_sscanf_100860fe(state.token, "%d", reinterpret_cast<Int*>(result->values))
                    // 10075F8F advanced past the only allocated word.
                    : dxg_crt_sscanf_100860fe(state.token, "%x", result->values);
                if (parsed != 1) {
                    report_dxg_vertex_declaration_error_10075400(&state, "syntax error");
                    free_effect_node(result);
                    result = nullptr;
                }
            }
            break;
        case 17: {
            const auto length = std::strlen(state.token) + 1;
            result = make_declaration_node(state, static_cast<Word>((length + 3) / 4));
            if (result) {
                std::memset(result->values, 0, result->value_count * sizeof(Word));
                std::memcpy(result->values, state.token, length);
            }
            break;
        }
        }
        if (!state.failed) {
            if (!result)
                report_dxg_vertex_declaration_error_10075400(&state, "Internal compiler error! %d", 0x2ad);
            else {
                result->next = state.root;
                state.root = result;
            }
        }
    }
    for (auto* node : arguments) if (node) free_effect_node(node);
}

namespace {

Word __fastcall serialize_effect_declaration_100752ce(EffectDeclarationCompiler* compiler, void*,
                                                      const EffectNode* node, Word* destination) {
    if (!node) return 0;
    if (destination) copy_effect_values(destination, node);
    Word words = node->value_count;
    for (Word i = 0; i < node->child_count; ++i)
        words += serialize_effect_declaration_100752ce(compiler, nullptr, node->children[i],
                                                       destination ? destination + words : nullptr);
    return words;
}

HRESULT __fastcall assemble_effect_declaration_1007644a(EffectDeclarationCompiler* state, void*,
        const char* text, Word size, const char* source_name, Word line, void** code, void** errors) {
    auto status = static_cast<HRESULT>(0x8876086cu);
    if (text) {
        state->line = line;
        state->input[0] = state->input[1] = state->input[2] = text;
        state->input[3] = text + size;
        state->failed = 0;
        dxg_crt_snprintf_10086da3(state->source_name, sizeof state->source_name,
                                 "%s", source_name ? source_name : "");

        constexpr int numeric_locale = 4;
        auto* const locale = copy_effect_locale(dxg_crt_set_locale_1008755b(numeric_locale, nullptr));
        const bool change_locale = !locale || std::strcmp(locale, "C");
        if (change_locale) dxg_crt_set_locale_1008755b(numeric_locale, "C");
        if (parse_dxg_vertex_declaration_100760a7()) state->failed = 1;
        if (locale) {
            if (change_locale) dxg_crt_set_locale_1008755b(numeric_locale, locale);
            dxg_crt_free_10087447(locale);
        }
        status = S_OK;
        if (state->failed) {
            if (state->root) free_effect_node(state->root);
            state->root = nullptr;
            status = E_FAIL;
        }
    }

    if (code) {
        const auto words = serialize_effect_declaration_100752ce(state, nullptr, state->root, nullptr);
        if (create_dxg_shader_buffer_100773ae(words * sizeof(Word), code) >= 0)
            serialize_effect_declaration_100752ce(state, nullptr, state->root, com<Word*>(*code, 0x0c));
    }
    if (errors) pack_effect_messages(state->messages, errors);
    return status;
}

HRESULT __fastcall make_effect_shader_100691e5(EffectCompiler* compiler, void*, const EffectNode* declaration_text,
                                               const EffectNode* assembly_text, EffectNode** output) {
    void* declaration = nullptr;
    void* constants = nullptr;
    void* code = nullptr;
    void* messages = nullptr;
    const auto report_messages = [&] {
        if (!messages) return;
        append_dxg_effect_message_100689fc(compiler, nullptr, com<const char*>(messages, 0x0c));
        com<ULONG>(messages, 8);
        messages = nullptr;
    };

    const auto assemble = [&]() -> HRESULT {
        if (declaration_text) {
            EffectDeclarationCompiler state;
            state.source_name[0] = state.token[0] = '\0';
            dxg_vertex_declaration_compiler_100c7cc0 = &state;
            const auto* const text = effect_node_text(declaration_text);
            const auto status = assemble_effect_declaration_1007644a(&state, nullptr, text,
                static_cast<Word>(std::strlen(text)), compiler->asm_filename, compiler->asm_line,
                &declaration, &messages);
            report_messages();
            if (status < 0) compiler->has_error = 1;
            if (state.root) free_effect_node(state.root);
            if (state.messages) free_effect_node(state.messages);
            if (status < 0) return status;
        }
        if (assembly_text) {
            ShaderAssemblerState state;
            dxg_shader_compiler_100c64e8 = &state;
            const auto* const text = effect_node_text(assembly_text);
            const auto status = assemble_dxg_shader_body_100682c9(&state, nullptr, text,
                static_cast<Word>(std::strlen(text)), compiler->asm_filename, compiler->asm_line, 3,
                &constants, &code, &messages);
            report_messages();
            if (status < 0) compiler->has_error = 1;
            free_shader_strings(state.diagnostics);
            for (int i = ShaderAssemblerState::bytecode; i >= 0; --i) free_dxg_resource(state.blocks[i].data);
            free_shader_strings(state.lexemes);
            if (status < 0) return status;
        }

        Word declaration_words = declaration ? com<Word>(declaration, 0x10) >> 2 : 0;
        const Word constant_words = constants ? com<Word>(constants, 0x10) >> 2 : 0;
        const Word code_words = code ? com<Word>(code, 0x10) >> 2 : 0;
        const auto* const declaration_data = declaration ? com<const Word*>(declaration, 0x0c) : nullptr;
        const auto* const constant_data = constants ? com<const Word*>(constants, 0x0c) : nullptr;
        const auto* const code_data = code ? com<const Word*>(code, 0x0c) : nullptr;
        const bool has_declaration = declaration_words + constant_words != 0;
        if (declaration_words) --declaration_words;

        const char* error = nullptr;
        if (code_words && (code_data[0] & 0xffff0000) != (declaration_text ? 0xfffe0000u : 0xffff0000u))
            error = declaration_text ? "vertex shader expected" : "pixel shader expected";
        else if (constant_words && !declaration_text)
            error = "constant definitions in pixel shaders currently unsupported.";
        if (error) {
            report_dxg_effect_error_10068a94(compiler, error);
            return E_FAIL;
        }

        const Word prefix_words = declaration_words + constant_words + has_declaration;
        EffectNode* node;
        const auto status = make_effect_node_10068b02(compiler, nullptr, value_node, 2 + prefix_words + code_words,
                                                      0, &node);
        if (status < 0) return status;
        node->values[0] = declaration_text ? 5 : 6;
        node->values[1] = prefix_words;
        if (declaration_words)
            std::memcpy(node->values + 2, declaration_data, declaration_words * sizeof(Word));
        if (constant_words)
            std::memcpy(node->values + 2 + declaration_words, constant_data, constant_words * sizeof(Word));
        if (has_declaration) node->values[1 + prefix_words] = 0xffffffff;
        if (code_words) std::memcpy(node->values + 2 + prefix_words, code_data, code_words * sizeof(Word));
        *output = node;
        return S_OK;
    };

    const auto status = assemble();
    if (declaration) com<ULONG>(declaration, 8);
    if (constants) com<ULONG>(constants, 8);
    if (code) com<ULONG>(code, 8);
    if (messages) com<ULONG>(messages, 8);
    return status;
}

void clear_effect_nodes(EffectNode*& root) {
    if (root) free_effect_node(root);
    root = nullptr;
}

void move_effect_children(EffectNode** destination, const EffectNode* source) {
    const Word bytes = source->child_count * sizeof(EffectNode*);
    if (!bytes) return;
    std::memcpy(destination, source->children, bytes);
    std::memset(source->children, 0, bytes);
}

EffectNode* run_effect_action(EffectCompiler* compiler, Word action, EffectNode** args) {
    EffectNode* result = nullptr;
    const auto make = [&](Word kind, Word values, Word children) {
        return make_effect_node_10068b02(compiler, nullptr, kind, values, children, &result) >= 0;
    };

    switch (action) {
    case 0:
        make(fx_header_node, 0, 0);
        break;
    case 1:
        result = std::exchange(args[0], nullptr);
        result->kind = fx_header_node;
        clear_effect_nodes(compiler->roots[effect_parameters]);
        clear_effect_nodes(compiler->roots[effect_techniques]);
        break;
    case 2:
    case 12:
    case 18:
        if (make(action == 2 ? definitions_node : action == 12 ? passes_node : assignments_node, 0, 1))
            result->children[0] = std::exchange(args[0], nullptr);
        break;
    case 3:
    case 13:
    case 19:
        if (make(action == 3 ? definitions_node : action == 13 ? passes_node : assignments_node,
                 0, 1 + args[1]->child_count)) {
            result->children[0] = std::exchange(args[0], nullptr);
            move_effect_children(result->children + 1, args[1]);
        }
        break;
    case 6:
    case 7:
        if (!make(parameter_node, 1 + args[1]->value_count, 1)) break;
        if (find_effect_type_10069070(compiler, nullptr, args[0], result->values) < 0 ||
            register_effect_parameter_10068e20(compiler, nullptr, args[1], result->values[0]) < 0) break;
        copy_effect_values(result->values + 1, args[1]);
        if (action == 7) {
            auto* const initializer = std::exchange(args[2], nullptr);
            result->children[0] = initializer;
            check_effect_assignment_10068ddb(compiler, nullptr, result->values[0], initializer->values[0]);
        }
        break;
    case 8:
    case 9:
    case 14:
    case 15: {
        const bool technique = action < 14;
        const bool named = action == 9 || action == 15;
        const auto* const name = named ? args[0] : nullptr;
        const auto* const body = args[named ? 1 : 0];
        const auto status = technique ? register_effect_technique_10068ede(compiler, nullptr, name)
                                      : register_effect_pass_10068fa7(compiler, nullptr, name);
        if (status < 0 || !make(technique ? technique_node : pass_node, named ? name->value_count : 1,
                                body->child_count)) break;
        if (named) copy_effect_values(result->values, name);
        else result->values[0] = 0;
        move_effect_children(result->children, body);
        if (technique) clear_effect_nodes(compiler->roots[effect_passes]);
        break;
    }
    case 10:
        make(passes_node, 0, 0);
        break;
    case 16:
        make(assignments_node, 0, 0);
        break;
    case 20:
    case 21:
        if (!make(assignment_node, 3, 1)) break;
        std::memcpy(result->values, args[0]->values, 3 * sizeof(Word));
        result->children[0] = std::exchange(args[1], nullptr);
        if (action == 20 && fold_effect_dword_10068b64(compiler, nullptr, result->values[1], result->children) < 0)
            break;
        check_effect_assignment_10068ddb(compiler, nullptr, result->values[0], result->children[0]->values[0]);
        break;
    case 22:
    case 23: {
        if (!make(state_node, 3, 0)) break;
        const Word index = action == 22 ? 0 : args[1]->values[1];
        if (find_effect_state_100690cb(compiler, nullptr, args[0], index, result->values, result->values + 1) >= 0)
            result->values[2] = index;
        break;
    }
    case 25:
        if (make(args[0]->kind, args[0]->value_count, 1)) {
            copy_effect_values(result->values, args[0]);
            result->children[0] = std::exchange(args[1], nullptr);
        }
        break;
    case 26:
        if (make(reference_node, 2, 0))
            find_effect_parameter_10069151(compiler, nullptr, args[0], result->values, result->values + 1);
        break;
    case 36:
    case 37:
    case 38:
    case 39: {
        if (!make(value_node, 2, 0)) break;
        result->values[0] = 0;
        auto& value = result->values[1];
        if (action < 38) dxg_crt_sscanf_100860fe(compiler->token, "%d", reinterpret_cast<Int*>(&value));
        else dxg_crt_sscanf_100860fe(compiler->token, "%x", &value);
        if (action & 1) value = 0u - value;
        break;
    }
    case 40:
    case 41:
        if (make(value_node, 2, 0)) {
            result->values[0] = 1;
            dxg_crt_sscanf_100860fe(compiler->token, "%f", reinterpret_cast<float*>(result->values + 1));
            if (action == 41) {
                auto* const value = result->values + 1;
                __asm {
                    mov eax, value
                    fld dword ptr [eax]
                    fchs
                    fstp dword ptr [eax]
                }
            }
        }
        break;
    case 42: {
        result = std::exchange(args[0], nullptr);
        result->values[0] = 1;
        auto* const value = result->values + 1;
        __asm {
            mov eax, value
            fild dword ptr [eax]
            fstp dword ptr [eax]
        }
        break;
    }
    case 44: case 45:
    case 46: case 47:
    case 48: case 49:
    case 50: case 51:
        if (make(value_node, 5, 0)) {
            const Word count = 1 + (action - 44) / 2;
            result->values[0] = 2;
            for (Word i = 0; i < count; ++i) result->values[i + 1] = args[i]->values[1];
            for (Word i = count; i < 3; ++i) result->values[i + 1] = 0;
            if (count < 4) result->values[4] = 0x3f800000;
        }
        break;
    case 52:
    case 53:
        if (make(value_node, 17, 0)) {
            result->values[0] = 3;
            for (Word i = 0; i < 16; ++i) result->values[i + 1] = args[i]->values[1];
        }
        break;
    case 54:
    case 55:
    case 56:
        make_effect_shader_100691e5(compiler, nullptr, action == 56 ? nullptr : args[0],
                                    action == 55 ? args[1] : action == 56 ? args[0] : nullptr, &result);
        break;
    case 57:
    case 58:
    case 59: {
        const bool identifier = action == 57;
        const auto* const text = identifier ? compiler->token : compiler->asm_source;
        const Word bytes = identifier ? static_cast<Word>(std::strlen(text)) + 1 : compiler->asm_size;
        const Word words = (bytes + (identifier ? 3 : 4)) >> 2;
        if (make(identifier ? identifier_node : assembly_node, words, 0)) {
            std::memset(result->values, 0, words * sizeof(Word));
            if (bytes) std::memcpy(result->values, text, bytes);
        }
        break;
    }
    case 61: {
        const auto* const left = effect_node_text(args[0]) + sizeof(Word);
        const auto* const right = effect_node_text(args[1]) + sizeof(Word);
        const auto left_size = std::strlen(left);
        const auto right_size = std::strlen(right) + 1;
        if (make(value_node, 1 + ((left_size + right_size + 3) >> 2), 0)) {
            result->values[0] = 8;
            auto* const text = reinterpret_cast<char*>(result->values + 1);
            std::memcpy(text, left, left_size);
            std::memcpy(text + left_size, right, right_size);
        }
        break;
    }
    case 62: {
        const Word bytes = compiler->scratch_size + 1;
        if (make(value_node, 1 + ((bytes + 3) >> 2), 0)) {
            result->values[0] = 8;
            std::memcpy(result->values + 1, compiler->scratch, bytes);
        }
        break;
    }
    case 4: case 5: case 11: case 17: case 24:
    case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35:
    case 43: case 60:
        result = std::exchange(args[0], nullptr);
        break;
    }
    return result;
}

} // namespace

void __fastcall reduce_dxg_effect_10069e86(void* self, void*, int action, int arguments) {
    auto* const compiler = static_cast<EffectCompiler*>(self);
    if (compiler->has_error) return;
    const Word count = static_cast<Word>(arguments);
    auto** const args = static_cast<EffectNode**>(_alloca(count * sizeof(EffectNode*)));
    for (Word i = count; i != 0; --i) args[i - 1] = pop_effect_node_10069e60(compiler);

    if (!compiler->has_error) {
        auto* const result = run_effect_action(compiler, static_cast<Word>(action), args);
        if (!compiler->has_error) {
            if (result) push_effect_node_10069e33(compiler, nullptr, result);
            else report_dxg_effect_error_10068a94(compiler, effect_internal_error, 0x721);
        }
    }
    // On error, native cleanup frees only the arguments that still own nodes.
    for (Word i = 0; i < count; ++i) {
        if (args[i]) free_effect_node(args[i]);
    }
}

// 1006894B. The third header word counts the words occupied by child nodes.
Word __fastcall serialize_dxg_effect_1006894b(void* compiler, void*, const void* root, void* destination) {
    if (!root) return 0;
    const auto& node = *static_cast<const EffectNode*>(root);
    auto* const output = static_cast<Word*>(destination);
    const Word header_words = 3 + node.value_count;
    if (output) {
        output[0] = node.kind;
        output[1] = node.value_count;
        output[2] = 0;
        if (node.value_count) std::memcpy(output + 3, node.values, node.value_count * sizeof(Word));
    }
    Word words = header_words;
    for (Word child = 0; child < node.child_count; ++child)
        words += serialize_dxg_effect_1006894b(compiler, nullptr, node.children[child], output ? output + words : nullptr);
    if (output) output[2] = words - header_words;
    return words;
}

// 1006B151. Binary input skips text parsing and goes straight to effect setup.
HRESULT __fastcall compile_dxg_effect_1006b151(void* state, void*, void* device,
        const void* data, Word size, const char* source_name, void* volatile* effect, void** errors) {
    constexpr HRESULT invalid_call = static_cast<HRESULT>(0x8876086cu);
    if (!data || !size || (effect && !device)) return invalid_call;
    auto& compiler = *static_cast<EffectCompiler*>(state);
    void* bytecode = nullptr;
    void* object = nullptr;
    const auto build = [&]() -> HRESULT {
        if (size >= 4 && load<Word>(data) == 0x31385846u) {
            if (!effect) return S_OK;
            const auto status = create_dxg_shader_buffer_100773ae(size, &bytecode);
            if (status < 0) return status;
            std::memcpy(com<void*>(bytecode, 0x0c), data, size);
        } else {
            const auto* const source = static_cast<const char*>(data);
            compiler.input[0] = compiler.input[1] = compiler.input[2] = source;
            compiler.has_error = 0;
            compiler.line = 1;
            compiler.input[3] = source + size;
            const auto* const name = source_name ? source_name : "";
            auto length = std::strlen(name);
            if (length >= sizeof compiler.source_name) length = sizeof compiler.source_name;
            else ++length;
            std::memcpy(compiler.source_name, name, length);

            constexpr int numeric_locale = 4;
            auto* const locale = copy_effect_locale(dxg_crt_set_locale_1008755b(numeric_locale, nullptr));
            if (!locale || std::strcmp(locale, "C")) dxg_crt_set_locale_1008755b(numeric_locale, "C");
            if (parse_dxg_effect_1006ab79()) compiler.has_error = 1;
            if (locale) {
                if (std::strcmp(locale, "C")) dxg_crt_set_locale_1008755b(numeric_locale, locale);
                dxg_crt_free_10087447(locale);
            }
            if (compiler.has_error) return E_FAIL;
            if (!effect) return S_OK;
            const auto words = serialize_dxg_effect_1006894b(state, nullptr, compiler.roots[0], nullptr);
            const auto status = create_dxg_shader_buffer_100773ae(words * 4, &bytecode);
            if (status < 0) return status;
            serialize_dxg_effect_1006894b(state, nullptr, compiler.roots[0], com<void*>(bytecode, 0x0c));
        }

        auto* const storage = allocate_dxg_resource(0x2c);
        object = storage ? construct_dxg_effect_100772f4(storage) : nullptr;
        if (!object) return E_OUTOFMEMORY;
        const auto result = initialize_dxg_effect_100766cf(object, nullptr, device, bytecode, nullptr);
        if (result < 0) return result;
        *effect = object;
        object = nullptr;
        return S_OK;
    };

    const auto result = build();
    if (errors) pack_effect_messages(compiler.roots[effect_messages], errors);
    if (object) com<ULONG>(object, 8);
    if (bytecode) com<ULONG>(bytecode, 8);
    return result;
}

// 1006531C, with the state initialization and cleanup at 1006889A and 100688F5.
HRESULT __stdcall create_dxg_effect_1006531c(void* device, const void* data, Word size,
                                             void* volatile* effect, void** errors) {
    EffectCompiler compiler;
    compiler.source_name[0] = '\0';
    compiler.token[0] = '\0';
    dxg_effect_compiler_100c70c8 = &compiler;
    if (effect) *effect = nullptr;
    if (errors) *errors = nullptr;
    const auto result = compile_dxg_effect_1006b151(&compiler, nullptr, device, data, size,
                                                    nullptr, effect, errors);
    if (compiler.scratch) ::_memFree(compiler.scratch);
    for (auto* node : compiler.roots) {
        if (node) free_effect_node(node);
    }
    return result < 0 ? result : S_OK;
}

// 10029330. A failed effect leaves earlier outputs in their native cells.
void __cdecl rebuild_dxg_device_resources_10029330(void* device) {
    if (dxg_device_resource_refs_100b6ad4 != 0) return;

    Word caps[0x35];
    // The native path tests the written version, not the GetDeviceCaps result.
    com<HRESULT>(device, 0x1c, caps);
    if (caps[0xc4 / sizeof(Word)] < 0xfffe0100u) return;

    auto build_effect = [device](const auto& source, unsigned index) {
        return create_dxg_effect_1006531c(device, source, sizeof(source),
                                         &dxg_device_buffers_100b6ac4[index], nullptr);
    };
    if (build_effect(dxg_effect_source_10097e58, 0) < 0 ||
        build_effect(dxg_effect_source_100987b8, 1) < 0 ||
        build_effect(dxg_effect_source_10099018, 2) < 0) return;

    if (com<HRESULT>(dxg_device_buffers_100b6ac4[2], 0x2c, dxg_dyn_light_technique_100aaa90) < 0)
        return;
    com<HRESULT>(dxg_device_buffers_100b6ac4[2], 0x3c, "beginFadeVal", 0.1f);
    com<HRESULT>(dxg_device_buffers_100b6ac4[2], 0x3c, "beginFadeValRecip", 10.0f);
    if (build_effect(dxg_effect_source_10099608, 3) < 0) return;

    const auto refs = static_cast<Word>(dxg_device_resource_refs_100b6ad4);
    dxg_device_resource_refs_100b6ad4 = static_cast<Int>(refs + 1u);
    dxg_env_map_technique_100aaab0 = 2;
    dxg_bump_env_map_technique_100aaab4 = 2;
    dxg_shiny_technique_100aaab8 = 2;
    dxg_inv_viewport_u_100aaabc = -1.0f;
    dxg_inv_viewport_v_100aaac0 = -1.0f;
    create_main_shaders(device);
    create_aux_shader(device);
}

} // namespace nr::graphics
