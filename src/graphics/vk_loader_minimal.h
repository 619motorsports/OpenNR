#pragma once

// Self-contained minimal Vulkan 1.2 + WSI (VK_KHR_surface, VK_KHR_win32_surface /
// SDL3 Vulkan surface / MoltenVK portability, VK_KHR_swapchain) C ABI declarations
// and dynamic loader (LoadLibraryA on Windows, dlopen on Linux / macOS).
//
// Zero external Vulkan SDK installation is required at compile time so CI builds
// succeed out of the box on Windows, Linux, and macOS.

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#include <cstdlib>
#endif
#include <cstddef>
#include <cstdint>

#ifndef VKAPI_CALL
#if defined(_WIN32)
#define VKAPI_CALL __stdcall
#define VKAPI_PTR  __stdcall
#else
#define VKAPI_CALL
#define VKAPI_PTR
#endif
#endif

// ---------------------------------------------------------------------------
// Fundamental Vulkan types & handles
// ---------------------------------------------------------------------------
using VkFlags      = std::uint32_t;
using VkBool32     = std::uint32_t;
using VkDeviceSize = std::uint64_t;
using VkSampleMask = std::uint32_t;

constexpr VkBool32 VK_FALSE = 0u;
constexpr VkBool32 VK_TRUE  = 1u;

constexpr std::uint32_t VK_MAKE_API_VERSION(std::uint32_t variant, std::uint32_t major,
                                            std::uint32_t minor, std::uint32_t patch) {
    return (variant << 29) | (major << 22) | (minor << 12) | patch;
}
constexpr std::uint32_t VK_API_VERSION_1_0 = VK_MAKE_API_VERSION(0, 1, 0, 0);
constexpr std::uint32_t VK_API_VERSION_1_1 = VK_MAKE_API_VERSION(0, 1, 1, 0);
constexpr std::uint32_t VK_API_VERSION_1_2 = VK_MAKE_API_VERSION(0, 1, 2, 0);

constexpr std::uint32_t VK_MAX_PHYSICAL_DEVICE_NAME_SIZE = 256u;
constexpr std::uint32_t VK_UUID_SIZE                     = 16u;
constexpr std::uint32_t VK_MAX_EXTENSION_NAME_SIZE       = 256u;
constexpr std::uint32_t VK_MAX_MEMORY_TYPES              = 32u;
constexpr std::uint32_t VK_MAX_MEMORY_HEAPS              = 16u;
constexpr std::uint32_t VK_QUEUE_FAMILY_IGNORED          = ~0u;
constexpr std::uint32_t VK_SUBPASS_EXTERNAL              = ~0u;
constexpr VkDeviceSize  VK_WHOLE_SIZE                    = ~0ULL;
constexpr std::uint32_t VK_REMAINING_MIP_LEVELS          = ~0u;
constexpr std::uint32_t VK_REMAINING_ARRAY_LAYERS        = ~0u;
constexpr float         VK_LOD_CLAMP_NONE                = 1000.0f;

// MoltenVK / Vulkan Portability & Metal WSI constants
#ifndef VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME
#define VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME "VK_KHR_portability_enumeration"
#endif
#ifndef VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME
#define VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME "VK_KHR_portability_subset"
#endif
#ifndef VK_EXT_METAL_SURFACE_EXTENSION_NAME
#define VK_EXT_METAL_SURFACE_EXTENSION_NAME "VK_EXT_metal_surface"
#endif
constexpr VkFlags VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR = 0x00000001u;

// Dispatchable handles (always pointers)
struct VkInstance_T;       using VkInstance       = VkInstance_T*;
struct VkPhysicalDevice_T; using VkPhysicalDevice = VkPhysicalDevice_T*;
struct VkDevice_T;         using VkDevice         = VkDevice_T*;
struct VkQueue_T;          using VkQueue          = VkQueue_T*;
struct VkCommandBuffer_T;  using VkCommandBuffer  = VkCommandBuffer_T*;

// Non-dispatchable handles (ALWAYS 64-bit, even on 32-bit x86!)
using VkDeviceMemory        = std::uint64_t;
using VkBuffer              = std::uint64_t;
using VkImage               = std::uint64_t;
using VkImageView           = std::uint64_t;
using VkSampler             = std::uint64_t;
using VkShaderModule        = std::uint64_t;
using VkPipelineCache       = std::uint64_t;
using VkPipelineLayout      = std::uint64_t;
using VkPipeline            = std::uint64_t;
using VkRenderPass          = std::uint64_t;
using VkFramebuffer         = std::uint64_t;
using VkDescriptorSetLayout = std::uint64_t;
using VkDescriptorPool      = std::uint64_t;
using VkDescriptorSet       = std::uint64_t;
using VkCommandPool         = std::uint64_t;
using VkSemaphore           = std::uint64_t;
using VkFence               = std::uint64_t;
using VkSurfaceKHR          = std::uint64_t;
using VkSwapchainKHR        = std::uint64_t;

constexpr std::uint64_t VK_NULL_U64 = 0ULL;

// ---------------------------------------------------------------------------
// Enums (exact Vulkan 1.2 specification values)
// ---------------------------------------------------------------------------
enum VkResult : std::int32_t {
    VK_SUCCESS                      = 0,
    VK_NOT_READY                    = 1,
    VK_TIMEOUT                      = 2,
    VK_EVENT_SET                    = 3,
    VK_EVENT_RESET                  = 4,
    VK_INCOMPLETE                   = 5,
    VK_ERROR_OUT_OF_HOST_MEMORY     = -1,
    VK_ERROR_OUT_OF_DEVICE_MEMORY   = -2,
    VK_ERROR_INITIALIZATION_FAILED  = -3,
    VK_ERROR_DEVICE_LOST            = -4,
    VK_ERROR_MEMORY_MAP_FAILED      = -5,
    VK_ERROR_LAYER_NOT_PRESENT      = -6,
    VK_ERROR_EXTENSION_NOT_PRESENT  = -7,
    VK_ERROR_FEATURE_NOT_PRESENT    = -8,
    VK_ERROR_INCOMPATIBLE_DRIVER    = -9,
    VK_ERROR_TOO_MANY_OBJECTS       = -10,
    VK_ERROR_FORMAT_NOT_SUPPORTED   = -11,
    VK_ERROR_SURFACE_LOST_KHR       = -1000000000,
    VK_SUBOPTIMAL_KHR               = 1000001003,
    VK_ERROR_OUT_OF_DATE_KHR        = -1000001004,
};

enum VkStructureType : std::uint32_t {
    VK_STRUCTURE_TYPE_APPLICATION_INFO                         = 0,
    VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO                     = 1,
    VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO                 = 2,
    VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO                       = 3,
    VK_STRUCTURE_TYPE_SUBMIT_INFO                              = 4,
    VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO                     = 5,
    VK_STRUCTURE_TYPE_MAPPED_MEMORY_RANGE                      = 6,
    VK_STRUCTURE_TYPE_FENCE_CREATE_INFO                        = 8,
    VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO                    = 9,
    VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO                       = 12,
    VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO                        = 14,
    VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO                   = 15,
    VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO                = 16,
    VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO               = 17,
    VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO        = 18,
    VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO  = 19,
    VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO = 20,
    VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO      = 22,
    VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO = 23,
    VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO   = 24,
    VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO = 25,
    VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO   = 26,
    VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO       = 27,
    VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO            = 28,
    VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO              = 30,
    VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO                      = 31,
    VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO        = 32,
    VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO              = 33,
    VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO             = 34,
    VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET                     = 35,
    VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO                  = 37,
    VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO                  = 38,
    VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO                 = 39,
    VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO             = 40,
    VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO                = 42,
    VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO                   = 43,
    VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER                    = 44,
    VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER                     = 45,
    VK_STRUCTURE_TYPE_MEMORY_BARRIER                           = 46,
    VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR                = 1000001000,
    VK_STRUCTURE_TYPE_PRESENT_INFO_KHR                         = 1000001001,
    VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR            = 1000009000,
    VK_STRUCTURE_TYPE_METAL_SURFACE_CREATE_INFO_EXT            = 1000217000,
};

enum VkPhysicalDeviceType : std::uint32_t {
    VK_PHYSICAL_DEVICE_TYPE_OTHER          = 0,
    VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU = 1,
    VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU   = 2,
    VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU    = 3,
    VK_PHYSICAL_DEVICE_TYPE_CPU            = 4,
};

enum VkFormat : std::uint32_t {
    VK_FORMAT_UNDEFINED                = 0,
    VK_FORMAT_R4G4B4A4_UNORM_PACK16    = 4,
    VK_FORMAT_B4G4R4A4_UNORM_PACK16    = 5,
    VK_FORMAT_R5G6B5_UNORM_PACK16      = 6,
    VK_FORMAT_B5G6R5_UNORM_PACK16      = 7,
    VK_FORMAT_A1R5G5B5_UNORM_PACK16    = 10,
    VK_FORMAT_R8_UNORM                 = 9,
    VK_FORMAT_R8G8_UNORM               = 16,
    VK_FORMAT_R8G8_SNORM               = 17,
    VK_FORMAT_R8G8B8A8_UNORM           = 37,
    VK_FORMAT_R8G8B8A8_SNORM           = 38,
    VK_FORMAT_R8G8B8A8_UINT            = 41,
    VK_FORMAT_R8G8B8A8_SRGB            = 43,
    VK_FORMAT_B8G8R8A8_UNORM           = 44,
    VK_FORMAT_B8G8R8A8_SRGB            = 50,
    VK_FORMAT_R16G16_SINT              = 81,
    VK_FORMAT_R16G16B16A16_SINT        = 95,
    VK_FORMAT_R32_SFLOAT               = 100,
    VK_FORMAT_R32G32_SFLOAT            = 103,
    VK_FORMAT_R32G32B32_SFLOAT         = 106,
    VK_FORMAT_R32G32B32A32_SFLOAT      = 109,
    VK_FORMAT_D16_UNORM                = 124,
    VK_FORMAT_X8_D24_UNORM_PACK32      = 125,
    VK_FORMAT_D32_SFLOAT               = 126,
    VK_FORMAT_D24_UNORM_S8_UINT        = 129,
    VK_FORMAT_D32_SFLOAT_S8_UINT       = 130,
    VK_FORMAT_BC1_RGB_UNORM_BLOCK      = 131,
    VK_FORMAT_BC1_RGBA_UNORM_BLOCK     = 133,
    VK_FORMAT_BC2_UNORM_BLOCK          = 135,
    VK_FORMAT_BC3_UNORM_BLOCK          = 137,
};

enum VkColorSpaceKHR : std::uint32_t {
    VK_COLOR_SPACE_SRGB_NONLINEAR_KHR = 0,
};

enum VkPresentModeKHR : std::uint32_t {
    VK_PRESENT_MODE_IMMEDIATE_KHR    = 0,
    VK_PRESENT_MODE_MAILBOX_KHR      = 1,
    VK_PRESENT_MODE_FIFO_KHR         = 2,
    VK_PRESENT_MODE_FIFO_RELAXED_KHR = 3,
};

enum VkImageType : std::uint32_t {
    VK_IMAGE_TYPE_1D = 0,
    VK_IMAGE_TYPE_2D = 1,
    VK_IMAGE_TYPE_3D = 2,
};

enum VkImageViewType : std::uint32_t {
    VK_IMAGE_VIEW_TYPE_1D = 0,
    VK_IMAGE_VIEW_TYPE_2D = 1,
    VK_IMAGE_VIEW_TYPE_3D = 2,
};

enum VkImageTiling : std::uint32_t {
    VK_IMAGE_TILING_OPTIMAL = 0,
    VK_IMAGE_TILING_LINEAR  = 1,
};

enum VkImageLayout : std::uint32_t {
    VK_IMAGE_LAYOUT_UNDEFINED                        = 0,
    VK_IMAGE_LAYOUT_GENERAL                          = 1,
    VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL         = 2,
    VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL = 3,
    VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL         = 5,
    VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL             = 6,
    VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL             = 7,
    VK_IMAGE_LAYOUT_PRESENT_SRC_KHR                  = 1000001002,
};

enum VkSharingMode : std::uint32_t {
    VK_SHARING_MODE_EXCLUSIVE  = 0,
    VK_SHARING_MODE_CONCURRENT = 1,
};

enum VkSampleCountFlagBits : std::uint32_t {
    VK_SAMPLE_COUNT_1_BIT = 0x00000001u,
};

enum VkComponentSwizzle : std::uint32_t {
    VK_COMPONENT_SWIZZLE_IDENTITY = 0,
    VK_COMPONENT_SWIZZLE_ZERO     = 1,
    VK_COMPONENT_SWIZZLE_ONE      = 2,
    VK_COMPONENT_SWIZZLE_R        = 3,
    VK_COMPONENT_SWIZZLE_G        = 4,
    VK_COMPONENT_SWIZZLE_B        = 5,
    VK_COMPONENT_SWIZZLE_A        = 6,
};

enum VkFilter : std::uint32_t {
    VK_FILTER_NEAREST = 0,
    VK_FILTER_LINEAR  = 1,
};

enum VkSamplerMipmapMode : std::uint32_t {
    VK_SAMPLER_MIPMAP_MODE_NEAREST = 0,
    VK_SAMPLER_MIPMAP_MODE_LINEAR  = 1,
};

enum VkSamplerAddressMode : std::uint32_t {
    VK_SAMPLER_ADDRESS_MODE_REPEAT               = 0,
    VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT      = 1,
    VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE        = 2,
    VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER      = 3,
    VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE = 4,
};

enum VkBorderColor : std::uint32_t {
    VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK = 0,
    VK_BORDER_COLOR_INT_TRANSPARENT_BLACK   = 1,
    VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK      = 2,
    VK_BORDER_COLOR_INT_OPAQUE_BLACK        = 3,
    VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE      = 4,
    VK_BORDER_COLOR_INT_OPAQUE_WHITE        = 5,
};

enum VkCompareOp : std::uint32_t {
    VK_COMPARE_OP_NEVER            = 0,
    VK_COMPARE_OP_LESS             = 1,
    VK_COMPARE_OP_EQUAL            = 2,
    VK_COMPARE_OP_LESS_OR_EQUAL    = 3,
    VK_COMPARE_OP_GREATER          = 4,
    VK_COMPARE_OP_NOT_EQUAL        = 5,
    VK_COMPARE_OP_GREATER_OR_EQUAL = 6,
    VK_COMPARE_OP_ALWAYS           = 7,
};

enum VkStencilOp : std::uint32_t {
    VK_STENCIL_OP_KEEP                = 0,
    VK_STENCIL_OP_ZERO                = 1,
    VK_STENCIL_OP_REPLACE             = 2,
    VK_STENCIL_OP_INCREMENT_AND_CLAMP = 3,
    VK_STENCIL_OP_DECREMENT_AND_CLAMP = 4,
    VK_STENCIL_OP_INVERT              = 5,
    VK_STENCIL_OP_INCREMENT_AND_WRAP  = 6,
    VK_STENCIL_OP_DECREMENT_AND_WRAP  = 7,
};

enum VkBlendFactor : std::uint32_t {
    VK_BLEND_FACTOR_ZERO                     = 0,
    VK_BLEND_FACTOR_ONE                      = 1,
    VK_BLEND_FACTOR_SRC_COLOR                = 2,
    VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR      = 3,
    VK_BLEND_FACTOR_DST_COLOR                = 4,
    VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR      = 5,
    VK_BLEND_FACTOR_SRC_ALPHA                = 6,
    VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA      = 7,
    VK_BLEND_FACTOR_DST_ALPHA                = 8,
    VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA      = 9,
    VK_BLEND_FACTOR_CONSTANT_COLOR           = 10,
    VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR = 11,
    VK_BLEND_FACTOR_CONSTANT_ALPHA           = 12,
    VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA = 13,
    VK_BLEND_FACTOR_SRC_ALPHA_SATURATE       = 14,
};

enum VkBlendOp : std::uint32_t {
    VK_BLEND_OP_ADD              = 0,
    VK_BLEND_OP_SUBTRACT         = 1,
    VK_BLEND_OP_REVERSE_SUBTRACT = 2,
    VK_BLEND_OP_MIN              = 3,
    VK_BLEND_OP_MAX              = 4,
};

enum VkLogicOp : std::uint32_t {
    VK_LOGIC_OP_COPY = 3,
};

enum VkPrimitiveTopology : std::uint32_t {
    VK_PRIMITIVE_TOPOLOGY_POINT_LIST     = 0,
    VK_PRIMITIVE_TOPOLOGY_LINE_LIST      = 1,
    VK_PRIMITIVE_TOPOLOGY_LINE_STRIP     = 2,
    VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST  = 3,
    VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP = 4,
    VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN   = 5,
};

enum VkPolygonMode : std::uint32_t {
    VK_POLYGON_MODE_FILL  = 0,
    VK_POLYGON_MODE_LINE  = 1,
    VK_POLYGON_MODE_POINT = 2,
};

enum VkFrontFace : std::uint32_t {
    VK_FRONT_FACE_COUNTER_CLOCKWISE = 0,
    VK_FRONT_FACE_CLOCKWISE         = 1,
};

enum VkVertexInputRate : std::uint32_t {
    VK_VERTEX_INPUT_RATE_VERTEX   = 0,
    VK_VERTEX_INPUT_RATE_INSTANCE = 1,
};

enum VkDynamicState : std::uint32_t {
    VK_DYNAMIC_STATE_VIEWPORT          = 0,
    VK_DYNAMIC_STATE_SCISSOR           = 1,
    VK_DYNAMIC_STATE_DEPTH_BIAS        = 3,
    VK_DYNAMIC_STATE_BLEND_CONSTANTS   = 4,
    VK_DYNAMIC_STATE_STENCIL_REFERENCE = 8,
};

enum VkDescriptorType : std::uint32_t {
    VK_DESCRIPTOR_TYPE_SAMPLER        = 0,
    VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE  = 2,
    VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER = 6,
};

enum VkAttachmentLoadOp : std::uint32_t {
    VK_ATTACHMENT_LOAD_OP_LOAD      = 0,
    VK_ATTACHMENT_LOAD_OP_CLEAR     = 1,
    VK_ATTACHMENT_LOAD_OP_DONT_CARE = 2,
};

enum VkAttachmentStoreOp : std::uint32_t {
    VK_ATTACHMENT_STORE_OP_STORE     = 0,
    VK_ATTACHMENT_STORE_OP_DONT_CARE = 1,
};

enum VkPipelineBindPoint : std::uint32_t {
    VK_PIPELINE_BIND_POINT_GRAPHICS = 0,
};

enum VkCommandBufferLevel : std::uint32_t {
    VK_COMMAND_BUFFER_LEVEL_PRIMARY   = 0,
    VK_COMMAND_BUFFER_LEVEL_SECONDARY = 1,
};

enum VkSubpassContents : std::uint32_t {
    VK_SUBPASS_CONTENTS_INLINE = 0,
};

enum VkIndexType : std::uint32_t {
    VK_INDEX_TYPE_UINT16 = 0,
    VK_INDEX_TYPE_UINT32 = 1,
};

enum VkCompositeAlphaFlagBitsKHR : std::uint32_t {
    VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR = 0x00000001u,
};

enum VkSurfaceTransformFlagBitsKHR : std::uint32_t {
    VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR = 0x00000001u,
};

// Bitmask constants
constexpr VkFlags VK_QUEUE_GRAPHICS_BIT                      = 0x00000001u;
constexpr VkFlags VK_QUEUE_TRANSFER_BIT                      = 0x00000004u;

constexpr VkFlags VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT        = 0x00000001u;
constexpr VkFlags VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT        = 0x00000002u;
constexpr VkFlags VK_MEMORY_PROPERTY_HOST_COHERENT_BIT       = 0x00000004u;
constexpr VkFlags VK_MEMORY_HEAP_DEVICE_LOCAL_BIT            = 0x00000001u;

constexpr VkFlags VK_BUFFER_USAGE_TRANSFER_SRC_BIT           = 0x00000001u;
constexpr VkFlags VK_BUFFER_USAGE_TRANSFER_DST_BIT           = 0x00000002u;
constexpr VkFlags VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT         = 0x00000010u;
constexpr VkFlags VK_BUFFER_USAGE_INDEX_BUFFER_BIT           = 0x00000040u;
constexpr VkFlags VK_BUFFER_USAGE_VERTEX_BUFFER_BIT          = 0x00000080u;

constexpr VkFlags VK_IMAGE_USAGE_TRANSFER_SRC_BIT            = 0x00000001u;
constexpr VkFlags VK_IMAGE_USAGE_TRANSFER_DST_BIT            = 0x00000002u;
constexpr VkFlags VK_IMAGE_USAGE_SAMPLED_BIT                 = 0x00000004u;
constexpr VkFlags VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT        = 0x00000010u;
constexpr VkFlags VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT = 0x00000020u;

constexpr VkFlags VK_IMAGE_ASPECT_COLOR_BIT                  = 0x00000001u;
constexpr VkFlags VK_IMAGE_ASPECT_DEPTH_BIT                  = 0x00000002u;
constexpr VkFlags VK_IMAGE_ASPECT_STENCIL_BIT                = 0x00000004u;

constexpr VkFlags VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT              = 0x00000001u;
constexpr VkFlags VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT           = 0x00000080u;
constexpr VkFlags VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT   = 0x00000200u;

constexpr VkFlags VK_SHADER_STAGE_VERTEX_BIT                 = 0x00000001u;
constexpr VkFlags VK_SHADER_STAGE_FRAGMENT_BIT               = 0x00000010u;

constexpr VkFlags VK_CULL_MODE_NONE                          = 0x00000000u;
constexpr VkFlags VK_CULL_MODE_FRONT_BIT                     = 0x00000001u;
constexpr VkFlags VK_CULL_MODE_BACK_BIT                      = 0x00000002u;

constexpr VkFlags VK_COLOR_COMPONENT_R_BIT                   = 0x00000001u;
constexpr VkFlags VK_COLOR_COMPONENT_G_BIT                   = 0x00000002u;
constexpr VkFlags VK_COLOR_COMPONENT_B_BIT                   = 0x00000004u;
constexpr VkFlags VK_COLOR_COMPONENT_A_BIT                   = 0x00000008u;
constexpr VkFlags VK_COLOR_COMPONENT_ALL_BITS                = 0x0000000Fu;

constexpr VkFlags VK_STENCIL_FACE_FRONT_AND_BACK             = 0x00000003u;

constexpr VkFlags VK_FENCE_CREATE_SIGNALED_BIT               = 0x00000001u;
constexpr VkFlags VK_COMMAND_POOL_CREATE_TRANSIENT_BIT       = 0x00000001u;
constexpr VkFlags VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT = 0x00000002u;
constexpr VkFlags VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT = 0x00000001u;

constexpr VkFlags VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT              = 0x00000001u;
constexpr VkFlags VK_PIPELINE_STAGE_VERTEX_INPUT_BIT             = 0x00000004u;
constexpr VkFlags VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT          = 0x00000080u;
constexpr VkFlags VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT     = 0x00000100u;
constexpr VkFlags VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT      = 0x00000200u;
constexpr VkFlags VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT  = 0x00000400u;
constexpr VkFlags VK_PIPELINE_STAGE_TRANSFER_BIT                 = 0x00001000u;
constexpr VkFlags VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT           = 0x00002000u;
constexpr VkFlags VK_PIPELINE_STAGE_ALL_COMMANDS_BIT             = 0x00010000u;

constexpr VkFlags VK_ACCESS_SHADER_READ_BIT                      = 0x00000020u;
constexpr VkFlags VK_ACCESS_COLOR_ATTACHMENT_READ_BIT            = 0x00000080u;
constexpr VkFlags VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT           = 0x00000100u;
constexpr VkFlags VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT    = 0x00000200u;
constexpr VkFlags VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT   = 0x00000400u;
constexpr VkFlags VK_ACCESS_TRANSFER_READ_BIT                    = 0x00000800u;
constexpr VkFlags VK_ACCESS_TRANSFER_WRITE_BIT                   = 0x00001000u;

// ---------------------------------------------------------------------------
// Structs (exact Vulkan 1.2 C ABI layout)
// ---------------------------------------------------------------------------
struct VkAllocationCallbacks;

struct VkOffset2D { std::int32_t x, y; };
struct VkOffset3D { std::int32_t x, y, z; };
struct VkExtent2D { std::uint32_t width, height; };
struct VkExtent3D { std::uint32_t width, height, depth; };
struct VkRect2D   { VkOffset2D offset; VkExtent2D extent; };

struct VkViewport {
    float x, y, width, height, minDepth, maxDepth;
};

struct VkApplicationInfo {
    VkStructureType sType;
    const void*     pNext;
    const char*     pApplicationName;
    std::uint32_t   applicationVersion;
    const char*     pEngineName;
    std::uint32_t   engineVersion;
    std::uint32_t   apiVersion;
};

struct VkInstanceCreateInfo {
    VkStructureType          sType;
    const void*              pNext;
    VkFlags                  flags;
    const VkApplicationInfo* pApplicationInfo;
    std::uint32_t            enabledLayerCount;
    const char* const*       ppEnabledLayerNames;
    std::uint32_t            enabledExtensionCount;
    const char* const*       ppEnabledExtensionNames;
};

struct VkExtensionProperties {
    char          extensionName[VK_MAX_EXTENSION_NAME_SIZE];
    std::uint32_t specVersion;
};

struct VkPhysicalDeviceLimits {
    std::uint32_t maxImageDimension1D;
    std::uint32_t maxImageDimension2D;
    std::uint32_t maxImageDimension3D;
    std::uint32_t maxImageDimensionCube;
    std::uint32_t maxImageArrayLayers;
    std::uint32_t maxTexelBufferElements;
    std::uint32_t maxUniformBufferRange;
    std::uint32_t maxStorageBufferRange;
    std::uint32_t maxPushConstantsSize;
    std::uint32_t maxMemoryAllocationCount;
    std::uint32_t maxSamplerAllocationCount;
    VkDeviceSize  bufferImageGranularity;
    VkDeviceSize  sparseAddressSpaceSize;
    std::uint32_t maxBoundDescriptorSets;
    std::uint32_t maxPerStageDescriptorSamplers;
    std::uint32_t maxPerStageDescriptorUniformBuffers;
    std::uint32_t maxPerStageDescriptorStorageBuffers;
    std::uint32_t maxPerStageDescriptorSampledImages;
    std::uint32_t maxPerStageDescriptorStorageImages;
    std::uint32_t maxPerStageDescriptorInputAttachments;
    std::uint32_t maxPerStageResources;
    std::uint32_t maxDescriptorSetSamplers;
    std::uint32_t maxDescriptorSetUniformBuffers;
    std::uint32_t maxDescriptorSetUniformBuffersDynamic;
    std::uint32_t maxDescriptorSetStorageBuffers;
    std::uint32_t maxDescriptorSetStorageBuffersDynamic;
    std::uint32_t maxDescriptorSetSampledImages;
    std::uint32_t maxDescriptorSetStorageImages;
    std::uint32_t maxDescriptorSetInputAttachments;
    std::uint32_t maxVertexInputAttributes;
    std::uint32_t maxVertexInputBindings;
    std::uint32_t maxVertexInputAttributeOffset;
    std::uint32_t maxVertexInputBindingStride;
    std::uint32_t maxVertexOutputComponents;
    std::uint32_t maxTessellationGenerationLevel;
    std::uint32_t maxTessellationPatchSize;
    std::uint32_t maxTessellationControlPerVertexInputComponents;
    std::uint32_t maxTessellationControlPerVertexOutputComponents;
    std::uint32_t maxTessellationControlPerPatchOutputComponents;
    std::uint32_t maxTessellationControlTotalOutputComponents;
    std::uint32_t maxTessellationEvaluationInputComponents;
    std::uint32_t maxTessellationEvaluationOutputComponents;
    std::uint32_t maxGeometryShaderInvocations;
    std::uint32_t maxGeometryInputComponents;
    std::uint32_t maxGeometryOutputComponents;
    std::uint32_t maxGeometryOutputVertices;
    std::uint32_t maxGeometryTotalOutputComponents;
    std::uint32_t maxFragmentInputComponents;
    std::uint32_t maxFragmentOutputAttachments;
    std::uint32_t maxFragmentDualSrcAttachments;
    std::uint32_t maxFragmentCombinedOutputResources;
    std::uint32_t maxComputeSharedMemorySize;
    std::uint32_t maxComputeWorkGroupCount[3];
    std::uint32_t maxComputeWorkGroupInvocations;
    std::uint32_t maxComputeWorkGroupSize[3];
    std::uint32_t subPixelPrecisionBits;
    std::uint32_t subTexelPrecisionBits;
    std::uint32_t mipmapPrecisionBits;
    std::uint32_t maxDrawIndexedIndexValue;
    std::uint32_t maxDrawIndirectCount;
    float         maxSamplerLodBias;
    float         maxSamplerAnisotropy;
    std::uint32_t maxViewports;
    std::uint32_t maxViewportDimensions[2];
    float         viewportBoundsRange[2];
    std::uint32_t viewportSubPixelBits;
    std::size_t   minMemoryMapAlignment;
    VkDeviceSize  minTexelBufferOffsetAlignment;
    VkDeviceSize  minUniformBufferOffsetAlignment;
    VkDeviceSize  minStorageBufferOffsetAlignment;
    std::int32_t  minTexelOffset;
    std::uint32_t maxTexelOffset;
    std::int32_t  minTexelGatherOffset;
    std::uint32_t maxTexelGatherOffset;
    float         minInterpolationOffset;
    float         maxInterpolationOffset;
    std::uint32_t subPixelInterpolationOffsetBits;
    std::uint32_t maxFramebufferWidth;
    std::uint32_t maxFramebufferHeight;
    std::uint32_t maxFramebufferLayers;
    VkFlags       framebufferColorSampleCounts;
    VkFlags       framebufferDepthSampleCounts;
    VkFlags       framebufferStencilSampleCounts;
    VkFlags       framebufferNoAttachmentsSampleCounts;
    std::uint32_t maxColorAttachments;
    VkFlags       sampledImageColorSampleCounts;
    VkFlags       sampledImageIntegerSampleCounts;
    VkFlags       sampledImageDepthSampleCounts;
    VkFlags       sampledImageStencilSampleCounts;
    VkFlags       storageImageSampleCounts;
    std::uint32_t maxSampleMaskWords;
    VkBool32      timestampComputeAndGraphics;
    float         timestampPeriod;
    std::uint32_t maxClipDistances;
    std::uint32_t maxCullDistances;
    std::uint32_t maxCombinedClipAndCullDistances;
    std::uint32_t discreteQueuePriorities;
    float         pointSizeRange[2];
    float         lineWidthRange[2];
    float         pointSizeGranularity;
    float         lineWidthGranularity;
    VkBool32      strictLines;
    VkBool32      standardSampleLocations;
    VkDeviceSize  optimalBufferCopyOffsetAlignment;
    VkDeviceSize  optimalBufferCopyRowPitchAlignment;
    VkDeviceSize  nonCoherentAtomSize;
};

struct VkPhysicalDeviceSparseProperties {
    VkBool32 residencyStandard2DBlockShape;
    VkBool32 residencyStandard2DMultisampleBlockShape;
    VkBool32 residencyStandard3DBlockShape;
    VkBool32 residencyAlignedMipSize;
    VkBool32 residencyNonResidentStrict;
};

struct VkPhysicalDeviceProperties {
    std::uint32_t                    apiVersion;
    std::uint32_t                    driverVersion;
    std::uint32_t                    vendorID;
    std::uint32_t                    deviceID;
    VkPhysicalDeviceType             deviceType;
    char                             deviceName[VK_MAX_PHYSICAL_DEVICE_NAME_SIZE];
    std::uint8_t                     pipelineCacheUUID[VK_UUID_SIZE];
    VkPhysicalDeviceLimits           limits;
    VkPhysicalDeviceSparseProperties sparseProperties;
};

struct VkPhysicalDeviceFeatures {
    VkBool32 robustBufferAccess;
    VkBool32 fullDrawIndexUint32;
    VkBool32 imageCubeArray;
    VkBool32 independentBlend;
    VkBool32 geometryShader;
    VkBool32 tessellationShader;
    VkBool32 sampleRateShading;
    VkBool32 dualSrcBlend;
    VkBool32 logicOp;
    VkBool32 multiDrawIndirect;
    VkBool32 drawIndirectFirstInstance;
    VkBool32 depthClamp;
    VkBool32 depthBiasClamp;
    VkBool32 fillModeNonSolid;
    VkBool32 depthBounds;
    VkBool32 wideLines;
    VkBool32 largePoints;
    VkBool32 alphaToOne;
    VkBool32 multiViewport;
    VkBool32 samplerAnisotropy;
    VkBool32 textureCompressionETC2;
    VkBool32 textureCompressionASTC_LDR;
    VkBool32 textureCompressionBC;
    VkBool32 occlusionQueryPrecise;
    VkBool32 pipelineStatisticsQuery;
    VkBool32 vertexPipelineStoresAndAtomics;
    VkBool32 fragmentStoresAndAtomics;
    VkBool32 shaderTessellationAndGeometryPointSize;
    VkBool32 shaderImageGatherExtended;
    VkBool32 shaderStorageImageExtendedFormats;
    VkBool32 shaderStorageImageMultisample;
    VkBool32 shaderStorageImageReadWithoutFormat;
    VkBool32 shaderStorageImageWriteWithoutFormat;
    VkBool32 shaderUniformBufferArrayDynamicIndexing;
    VkBool32 shaderSampledImageArrayDynamicIndexing;
    VkBool32 shaderStorageBufferArrayDynamicIndexing;
    VkBool32 shaderStorageImageArrayDynamicIndexing;
    VkBool32 shaderClipDistance;
    VkBool32 shaderCullDistance;
    VkBool32 shaderFloat64;
    VkBool32 shaderInt64;
    VkBool32 shaderInt16;
    VkBool32 shaderResourceResidency;
    VkBool32 shaderResourceMinLod;
    VkBool32 sparseBinding;
    VkBool32 sparseResidencyBuffer;
    VkBool32 sparseResidencyImage2D;
    VkBool32 sparseResidencyImage3D;
    VkBool32 sparseResidency2Samples;
    VkBool32 sparseResidency4Samples;
    VkBool32 sparseResidency8Samples;
    VkBool32 sparseResidency16Samples;
    VkBool32 sparseResidencyAliased;
    VkBool32 variableMultisampleRate;
    VkBool32 inheritedQueries;
};

struct VkMemoryType {
    VkFlags       propertyFlags;
    std::uint32_t heapIndex;
};

struct VkMemoryHeap {
    VkDeviceSize size;
    VkFlags      flags;
};

struct VkPhysicalDeviceMemoryProperties {
    std::uint32_t memoryTypeCount;
    VkMemoryType  memoryTypes[VK_MAX_MEMORY_TYPES];
    std::uint32_t memoryHeapCount;
    VkMemoryHeap  memoryHeaps[VK_MAX_MEMORY_HEAPS];
};

struct VkQueueFamilyProperties {
    VkFlags       queueFlags;
    std::uint32_t queueCount;
    std::uint32_t timestampValidBits;
    VkExtent3D    minImageTransferGranularity;
};

struct VkFormatProperties {
    VkFlags linearTilingFeatures;
    VkFlags optimalTilingFeatures;
    VkFlags bufferFeatures;
};

struct VkDeviceQueueCreateInfo {
    VkStructureType sType;
    const void*     pNext;
    VkFlags         flags;
    std::uint32_t   queueFamilyIndex;
    std::uint32_t   queueCount;
    const float*    pQueuePriorities;
};

struct VkDeviceCreateInfo {
    VkStructureType                 sType;
    const void*                     pNext;
    VkFlags                         flags;
    std::uint32_t                   queueCreateInfoCount;
    const VkDeviceQueueCreateInfo*  pQueueCreateInfos;
    std::uint32_t                   enabledLayerCount;
    const char* const*              ppEnabledLayerNames;
    std::uint32_t                   enabledExtensionCount;
    const char* const*              ppEnabledExtensionNames;
    const VkPhysicalDeviceFeatures* pEnabledFeatures;
};

#ifdef _WIN32
struct VkWin32SurfaceCreateInfoKHR {
    VkStructureType sType;
    const void*     pNext;
    VkFlags         flags;
    HINSTANCE       hinstance;
    HWND            hwnd;
};
#endif

struct VkMetalSurfaceCreateInfoEXT {
    VkStructureType sType;
    const void*     pNext;
    VkFlags         flags;
    const void*     pLayer;
};

struct VkSurfaceCapabilitiesKHR {
    std::uint32_t                 minImageCount;
    std::uint32_t                 maxImageCount;
    VkExtent2D                    currentExtent;
    VkExtent2D                    minImageExtent;
    VkExtent2D                    maxImageExtent;
    std::uint32_t                 maxImageArrayLayers;
    VkFlags                       supportedTransforms;
    VkSurfaceTransformFlagBitsKHR currentTransform;
    VkFlags                       supportedCompositeAlpha;
    VkFlags                       supportedUsageFlags;
};

struct VkSurfaceFormatKHR {
    VkFormat        format;
    VkColorSpaceKHR colorSpace;
};

struct VkSwapchainCreateInfoKHR {
    VkStructureType               sType;
    const void*                   pNext;
    VkFlags                       flags;
    VkSurfaceKHR                  surface;
    std::uint32_t                 minImageCount;
    VkFormat                      imageFormat;
    VkColorSpaceKHR               imageColorSpace;
    VkExtent2D                    imageExtent;
    std::uint32_t                 imageArrayLayers;
    VkFlags                       imageUsage;
    VkSharingMode                 imageSharingMode;
    std::uint32_t                 queueFamilyIndexCount;
    const std::uint32_t*          pQueueFamilyIndices;
    VkSurfaceTransformFlagBitsKHR preTransform;
    VkCompositeAlphaFlagBitsKHR   compositeAlpha;
    VkPresentModeKHR              presentMode;
    VkBool32                      clipped;
    VkSwapchainKHR                oldSwapchain;
};

struct VkPresentInfoKHR {
    VkStructureType       sType;
    const void*           pNext;
    std::uint32_t         waitSemaphoreCount;
    const VkSemaphore*    pWaitSemaphores;
    std::uint32_t         swapchainCount;
    const VkSwapchainKHR* pSwapchains;
    const std::uint32_t*  pImageIndices;
    VkResult*             pResults;
};

struct VkMemoryRequirements {
    VkDeviceSize  size;
    VkDeviceSize  alignment;
    std::uint32_t memoryTypeBits;
};

struct VkMemoryAllocateInfo {
    VkStructureType sType;
    const void*     pNext;
    VkDeviceSize    allocationSize;
    std::uint32_t   memoryTypeIndex;
};

struct VkBufferCreateInfo {
    VkStructureType      sType;
    const void*          pNext;
    VkFlags              flags;
    VkDeviceSize         size;
    VkFlags              usage;
    VkSharingMode        sharingMode;
    std::uint32_t        queueFamilyIndexCount;
    const std::uint32_t* pQueueFamilyIndices;
};

struct VkImageCreateInfo {
    VkStructureType       sType;
    const void*           pNext;
    VkFlags               flags;
    VkImageType           imageType;
    VkFormat              format;
    VkExtent3D            extent;
    std::uint32_t         mipLevels;
    std::uint32_t         arrayLayers;
    VkSampleCountFlagBits samples;
    VkImageTiling         tiling;
    VkFlags               usage;
    VkSharingMode         sharingMode;
    std::uint32_t         queueFamilyIndexCount;
    const std::uint32_t*  pQueueFamilyIndices;
    VkImageLayout         initialLayout;
};

struct VkComponentMapping {
    VkComponentSwizzle r, g, b, a;
};

struct VkImageSubresourceRange {
    VkFlags       aspectMask;
    std::uint32_t baseMipLevel;
    std::uint32_t levelCount;
    std::uint32_t baseArrayLayer;
    std::uint32_t layerCount;
};

struct VkImageSubresourceLayers {
    VkFlags       aspectMask;
    std::uint32_t mipLevel;
    std::uint32_t baseArrayLayer;
    std::uint32_t layerCount;
};

struct VkImageViewCreateInfo {
    VkStructureType         sType;
    const void*             pNext;
    VkFlags                 flags;
    VkImage                 image;
    VkImageViewType         viewType;
    VkFormat                format;
    VkComponentMapping      components;
    VkImageSubresourceRange subresourceRange;
};

struct VkSamplerCreateInfo {
    VkStructureType      sType;
    const void*          pNext;
    VkFlags              flags;
    VkFilter             magFilter;
    VkFilter             minFilter;
    VkSamplerMipmapMode  mipmapMode;
    VkSamplerAddressMode addressModeU;
    VkSamplerAddressMode addressModeV;
    VkSamplerAddressMode addressModeW;
    float                mipLodBias;
    VkBool32             anisotropyEnable;
    float                maxAnisotropy;
    VkBool32             compareEnable;
    VkCompareOp          compareOp;
    float                minLod;
    float                maxLod;
    VkBorderColor        borderColor;
    VkBool32             unnormalizedCoordinates;
};

struct VkDescriptorSetLayoutBinding {
    std::uint32_t    binding;
    VkDescriptorType descriptorType;
    std::uint32_t    descriptorCount;
    VkFlags          stageFlags;
    const VkSampler* pImmutableSamplers;
};

struct VkDescriptorSetLayoutCreateInfo {
    VkStructureType                     sType;
    const void*                         pNext;
    VkFlags                             flags;
    std::uint32_t                       bindingCount;
    const VkDescriptorSetLayoutBinding* pBindings;
};

struct VkDescriptorPoolSize {
    VkDescriptorType type;
    std::uint32_t    descriptorCount;
};

struct VkDescriptorPoolCreateInfo {
    VkStructureType             sType;
    const void*                 pNext;
    VkFlags                     flags;
    std::uint32_t               maxSets;
    std::uint32_t               poolSizeCount;
    const VkDescriptorPoolSize* pPoolSizes;
};

struct VkDescriptorSetAllocateInfo {
    VkStructureType              sType;
    const void*                  pNext;
    VkDescriptorPool             descriptorPool;
    std::uint32_t                descriptorSetCount;
    const VkDescriptorSetLayout* pSetLayouts;
};

struct VkDescriptorImageInfo {
    VkSampler     sampler;
    VkImageView   imageView;
    VkImageLayout imageLayout;
};

struct VkDescriptorBufferInfo {
    VkBuffer     buffer;
    VkDeviceSize offset;
    VkDeviceSize range;
};

struct VkWriteDescriptorSet {
    VkStructureType               sType;
    const void*                   pNext;
    VkDescriptorSet               dstSet;
    std::uint32_t                 dstBinding;
    std::uint32_t                 dstArrayElement;
    std::uint32_t                 descriptorCount;
    VkDescriptorType              descriptorType;
    const VkDescriptorImageInfo*  pImageInfo;
    const VkDescriptorBufferInfo* pBufferInfo;
    const std::uint64_t*          pTexelBufferView;
};

struct VkPushConstantRange {
    VkFlags       stageFlags;
    std::uint32_t offset;
    std::uint32_t size;
};

struct VkPipelineLayoutCreateInfo {
    VkStructureType              sType;
    const void*                  pNext;
    VkFlags                      flags;
    std::uint32_t                setLayoutCount;
    const VkDescriptorSetLayout* pSetLayouts;
    std::uint32_t                pushConstantRangeCount;
    const VkPushConstantRange*   pPushConstantRanges;
};

struct VkShaderModuleCreateInfo {
    VkStructureType      sType;
    const void*          pNext;
    VkFlags              flags;
    std::size_t          codeSize;
    const std::uint32_t* pCode;
};

struct VkAttachmentDescription {
    VkFlags               flags;
    VkFormat              format;
    VkSampleCountFlagBits samples;
    VkAttachmentLoadOp    loadOp;
    VkAttachmentStoreOp   storeOp;
    VkAttachmentLoadOp    stencilLoadOp;
    VkAttachmentStoreOp   stencilStoreOp;
    VkImageLayout         initialLayout;
    VkImageLayout         finalLayout;
};

struct VkAttachmentReference {
    std::uint32_t attachment;
    VkImageLayout layout;
};

struct VkSubpassDescription {
    VkFlags                      flags;
    VkPipelineBindPoint          pipelineBindPoint;
    std::uint32_t                inputAttachmentCount;
    const VkAttachmentReference* pInputAttachments;
    std::uint32_t                colorAttachmentCount;
    const VkAttachmentReference* pColorAttachments;
    const VkAttachmentReference* pResolveAttachments;
    const VkAttachmentReference* pDepthStencilAttachment;
    std::uint32_t                preserveAttachmentCount;
    const std::uint32_t*         pPreserveAttachments;
};

struct VkSubpassDependency {
    std::uint32_t srcSubpass;
    std::uint32_t dstSubpass;
    VkFlags       srcStageMask;
    VkFlags       dstStageMask;
    VkFlags       srcAccessMask;
    VkFlags       dstAccessMask;
    VkFlags       dependencyFlags;
};

struct VkRenderPassCreateInfo {
    VkStructureType                sType;
    const void*                    pNext;
    VkFlags                        flags;
    std::uint32_t                  attachmentCount;
    const VkAttachmentDescription* pAttachments;
    std::uint32_t                  subpassCount;
    const VkSubpassDescription*    pSubpasses;
    std::uint32_t                  dependencyCount;
    const VkSubpassDependency*     pDependencies;
};

struct VkFramebufferCreateInfo {
    VkStructureType    sType;
    const void*        pNext;
    VkFlags            flags;
    VkRenderPass       renderPass;
    std::uint32_t      attachmentCount;
    const VkImageView* pAttachments;
    std::uint32_t      width;
    std::uint32_t      height;
    std::uint32_t      layers;
};

struct VkPipelineShaderStageCreateInfo {
    VkStructureType sType;
    const void*     pNext;
    VkFlags         flags;
    VkFlags         stage;
    VkShaderModule  module;
    const char*     pName;
    const void*     pSpecializationInfo;
};

struct VkVertexInputBindingDescription {
    std::uint32_t     binding;
    std::uint32_t     stride;
    VkVertexInputRate inputRate;
};

struct VkVertexInputAttributeDescription {
    std::uint32_t location;
    std::uint32_t binding;
    VkFormat      format;
    std::uint32_t offset;
};

struct VkPipelineVertexInputStateCreateInfo {
    VkStructureType                          sType;
    const void*                              pNext;
    VkFlags                                  flags;
    std::uint32_t                            vertexBindingDescriptionCount;
    const VkVertexInputBindingDescription*   pVertexBindingDescriptions;
    std::uint32_t                            vertexAttributeDescriptionCount;
    const VkVertexInputAttributeDescription* pVertexAttributeDescriptions;
};

struct VkPipelineInputAssemblyStateCreateInfo {
    VkStructureType     sType;
    const void*         pNext;
    VkFlags             flags;
    VkPrimitiveTopology topology;
    VkBool32            primitiveRestartEnable;
};

struct VkPipelineViewportStateCreateInfo {
    VkStructureType   sType;
    const void*       pNext;
    VkFlags           flags;
    std::uint32_t     viewportCount;
    const VkViewport* pViewports;
    std::uint32_t     scissorCount;
    const VkRect2D*   pScissors;
};

struct VkPipelineRasterizationStateCreateInfo {
    VkStructureType sType;
    const void*     pNext;
    VkFlags         flags;
    VkBool32        depthClampEnable;
    VkBool32        rasterizerDiscardEnable;
    VkPolygonMode   polygonMode;
    VkFlags         cullMode;
    VkFrontFace     frontFace;
    VkBool32        depthBiasEnable;
    float           depthBiasConstantFactor;
    float           depthBiasClamp;
    float           depthBiasSlopeFactor;
    float           lineWidth;
};

struct VkPipelineMultisampleStateCreateInfo {
    VkStructureType       sType;
    const void*           pNext;
    VkFlags               flags;
    VkSampleCountFlagBits rasterizationSamples;
    VkBool32              sampleShadingEnable;
    float                 minSampleShading;
    const VkSampleMask*   pSampleMask;
    VkBool32              alphaToCoverageEnable;
    VkBool32              alphaToOneEnable;
};

struct VkStencilOpState {
    VkStencilOp   failOp;
    VkStencilOp   passOp;
    VkStencilOp   depthFailOp;
    VkCompareOp   compareOp;
    std::uint32_t compareMask;
    std::uint32_t writeMask;
    std::uint32_t reference;
};

struct VkPipelineDepthStencilStateCreateInfo {
    VkStructureType  sType;
    const void*      pNext;
    VkFlags          flags;
    VkBool32         depthTestEnable;
    VkBool32         depthWriteEnable;
    VkCompareOp      depthCompareOp;
    VkBool32         depthBoundsTestEnable;
    VkBool32         stencilTestEnable;
    VkStencilOpState front;
    VkStencilOpState back;
    float            minDepthBounds;
    float            maxDepthBounds;
};

struct VkPipelineColorBlendAttachmentState {
    VkBool32      blendEnable;
    VkBlendFactor srcColorBlendFactor;
    VkBlendFactor dstColorBlendFactor;
    VkBlendOp     colorBlendOp;
    VkBlendFactor srcAlphaBlendFactor;
    VkBlendFactor dstAlphaBlendFactor;
    VkBlendOp     alphaBlendOp;
    VkFlags       colorWriteMask;
};

struct VkPipelineColorBlendStateCreateInfo {
    VkStructureType                            sType;
    const void*                                pNext;
    VkFlags                                    flags;
    VkBool32                                   logicOpEnable;
    VkLogicOp                                  logicOp;
    std::uint32_t                              attachmentCount;
    const VkPipelineColorBlendAttachmentState* pAttachments;
    float                                      blendConstants[4];
};

struct VkPipelineDynamicStateCreateInfo {
    VkStructureType       sType;
    const void*           pNext;
    VkFlags               flags;
    std::uint32_t         dynamicStateCount;
    const VkDynamicState* pDynamicStates;
};

struct VkGraphicsPipelineCreateInfo {
    VkStructureType                               sType;
    const void*                                   pNext;
    VkFlags                                       flags;
    std::uint32_t                                 stageCount;
    const VkPipelineShaderStageCreateInfo*        pStages;
    const VkPipelineVertexInputStateCreateInfo*   pVertexInputState;
    const VkPipelineInputAssemblyStateCreateInfo* pInputAssemblyState;
    const void*                                   pTessellationState;
    const VkPipelineViewportStateCreateInfo*      pViewportState;
    const VkPipelineRasterizationStateCreateInfo* pRasterizationState;
    const VkPipelineMultisampleStateCreateInfo*   pMultisampleState;
    const VkPipelineDepthStencilStateCreateInfo*  pDepthStencilState;
    const VkPipelineColorBlendStateCreateInfo*    pColorBlendState;
    const VkPipelineDynamicStateCreateInfo*       pDynamicState;
    VkPipelineLayout                              layout;
    VkRenderPass                                  renderPass;
    std::uint32_t                                 subpass;
    VkPipeline                                    basePipelineHandle;
    std::int32_t                                  basePipelineIndex;
};

struct VkCommandPoolCreateInfo {
    VkStructureType sType;
    const void*     pNext;
    VkFlags         flags;
    std::uint32_t   queueFamilyIndex;
};

struct VkCommandBufferAllocateInfo {
    VkStructureType      sType;
    const void*          pNext;
    VkCommandPool        commandPool;
    VkCommandBufferLevel level;
    std::uint32_t        commandBufferCount;
};

struct VkCommandBufferBeginInfo {
    VkStructureType sType;
    const void*     pNext;
    VkFlags         flags;
    const void*     pInheritanceInfo;
};

struct VkSemaphoreCreateInfo {
    VkStructureType sType;
    const void*     pNext;
    VkFlags         flags;
};

struct VkFenceCreateInfo {
    VkStructureType sType;
    const void*     pNext;
    VkFlags         flags;
};

struct VkSubmitInfo {
    VkStructureType        sType;
    const void*            pNext;
    std::uint32_t          waitSemaphoreCount;
    const VkSemaphore*     pWaitSemaphores;
    const VkFlags*         pWaitDstStageMask;
    std::uint32_t          commandBufferCount;
    const VkCommandBuffer* pCommandBuffers;
    std::uint32_t          signalSemaphoreCount;
    const VkSemaphore*     pSignalSemaphores;
};

union VkClearColorValue {
    float         float32[4];
    std::int32_t  int32[4];
    std::uint32_t uint32[4];
};

struct VkClearDepthStencilValue {
    float         depth;
    std::uint32_t stencil;
};

union VkClearValue {
    VkClearColorValue        color;
    VkClearDepthStencilValue depthStencil;
};

struct VkClearAttachment {
    VkFlags       aspectMask;
    std::uint32_t colorAttachment;
    VkClearValue  clearValue;
};

struct VkClearRect {
    VkRect2D      rect;
    std::uint32_t baseArrayLayer;
    std::uint32_t layerCount;
};

struct VkRenderPassBeginInfo {
    VkStructureType     sType;
    const void*         pNext;
    VkRenderPass        renderPass;
    VkFramebuffer       framebuffer;
    VkRect2D            renderArea;
    std::uint32_t       clearValueCount;
    const VkClearValue* pClearValues;
};

struct VkImageMemoryBarrier {
    VkStructureType         sType;
    const void*             pNext;
    VkFlags                 srcAccessMask;
    VkFlags                 dstAccessMask;
    VkImageLayout           oldLayout;
    VkImageLayout           newLayout;
    std::uint32_t           srcQueueFamilyIndex;
    std::uint32_t           dstQueueFamilyIndex;
    VkImage                 image;
    VkImageSubresourceRange subresourceRange;
};

struct VkBufferCopy {
    VkDeviceSize srcOffset;
    VkDeviceSize dstOffset;
    VkDeviceSize size;
};

struct VkBufferImageCopy {
    VkDeviceSize             bufferOffset;
    std::uint32_t            bufferRowLength;
    std::uint32_t            bufferImageHeight;
    VkImageSubresourceLayers imageSubresource;
    VkOffset3D               imageOffset;
    VkExtent3D               imageExtent;
};

struct VkImageCopy {
    VkImageSubresourceLayers srcSubresource;
    VkOffset3D               srcOffset;
    VkImageSubresourceLayers dstSubresource;
    VkOffset3D               dstOffset;
    VkExtent3D               extent;
};

struct VkImageBlit {
    VkImageSubresourceLayers srcSubresource;
    VkOffset3D               srcOffsets[2];
    VkImageSubresourceLayers dstSubresource;
    VkOffset3D               dstOffsets[2];
};

// ---------------------------------------------------------------------------
// Function pointer typedefs
// ---------------------------------------------------------------------------
using PFN_vkVoidFunction         = void (VKAPI_PTR*)(void);
using PFN_vkGetInstanceProcAddr  = PFN_vkVoidFunction (VKAPI_PTR*)(VkInstance, const char*);
using PFN_vkGetDeviceProcAddr    = PFN_vkVoidFunction (VKAPI_PTR*)(VkDevice, const char*);

// Global
using PFN_vkCreateInstance                       = VkResult (VKAPI_PTR*)(const VkInstanceCreateInfo*, const VkAllocationCallbacks*, VkInstance*);
using PFN_vkEnumerateInstanceExtensionProperties = VkResult (VKAPI_PTR*)(const char*, std::uint32_t*, VkExtensionProperties*);
using PFN_vkEnumerateInstanceVersion             = VkResult (VKAPI_PTR*)(std::uint32_t*);

// Instance
using PFN_vkDestroyInstance                           = void (VKAPI_PTR*)(VkInstance, const VkAllocationCallbacks*);
using PFN_vkEnumeratePhysicalDevices                  = VkResult (VKAPI_PTR*)(VkInstance, std::uint32_t*, VkPhysicalDevice*);
using PFN_vkGetPhysicalDeviceProperties               = void (VKAPI_PTR*)(VkPhysicalDevice, VkPhysicalDeviceProperties*);
using PFN_vkGetPhysicalDeviceFeatures                 = void (VKAPI_PTR*)(VkPhysicalDevice, VkPhysicalDeviceFeatures*);
using PFN_vkGetPhysicalDeviceMemoryProperties         = void (VKAPI_PTR*)(VkPhysicalDevice, VkPhysicalDeviceMemoryProperties*);
using PFN_vkGetPhysicalDeviceQueueFamilyProperties    = void (VKAPI_PTR*)(VkPhysicalDevice, std::uint32_t*, VkQueueFamilyProperties*);
using PFN_vkGetPhysicalDeviceFormatProperties         = void (VKAPI_PTR*)(VkPhysicalDevice, VkFormat, VkFormatProperties*);
using PFN_vkEnumerateDeviceExtensionProperties        = VkResult (VKAPI_PTR*)(VkPhysicalDevice, const char*, std::uint32_t*, VkExtensionProperties*);
using PFN_vkCreateDevice                              = VkResult (VKAPI_PTR*)(VkPhysicalDevice, const VkDeviceCreateInfo*, const VkAllocationCallbacks*, VkDevice*);
#ifdef _WIN32
using PFN_vkCreateWin32SurfaceKHR                     = VkResult (VKAPI_PTR*)(VkInstance, const VkWin32SurfaceCreateInfoKHR*, const VkAllocationCallbacks*, VkSurfaceKHR*);
#endif
using PFN_vkDestroySurfaceKHR                         = void (VKAPI_PTR*)(VkInstance, VkSurfaceKHR, const VkAllocationCallbacks*);
using PFN_vkGetPhysicalDeviceSurfaceSupportKHR        = VkResult (VKAPI_PTR*)(VkPhysicalDevice, std::uint32_t, VkSurfaceKHR, VkBool32*);
using PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR   = VkResult (VKAPI_PTR*)(VkPhysicalDevice, VkSurfaceKHR, VkSurfaceCapabilitiesKHR*);
using PFN_vkGetPhysicalDeviceSurfaceFormatsKHR        = VkResult (VKAPI_PTR*)(VkPhysicalDevice, VkSurfaceKHR, std::uint32_t*, VkSurfaceFormatKHR*);
using PFN_vkGetPhysicalDeviceSurfacePresentModesKHR   = VkResult (VKAPI_PTR*)(VkPhysicalDevice, VkSurfaceKHR, std::uint32_t*, VkPresentModeKHR*);

// Device
using PFN_vkDestroyDevice                = void (VKAPI_PTR*)(VkDevice, const VkAllocationCallbacks*);
using PFN_vkGetDeviceQueue               = void (VKAPI_PTR*)(VkDevice, std::uint32_t, std::uint32_t, VkQueue*);
using PFN_vkDeviceWaitIdle               = VkResult (VKAPI_PTR*)(VkDevice);
using PFN_vkQueueSubmit                  = VkResult (VKAPI_PTR*)(VkQueue, std::uint32_t, const VkSubmitInfo*, VkFence);
using PFN_vkQueueWaitIdle                = VkResult (VKAPI_PTR*)(VkQueue);
using PFN_vkQueuePresentKHR              = VkResult (VKAPI_PTR*)(VkQueue, const VkPresentInfoKHR*);
using PFN_vkCreateSwapchainKHR           = VkResult (VKAPI_PTR*)(VkDevice, const VkSwapchainCreateInfoKHR*, const VkAllocationCallbacks*, VkSwapchainKHR*);
using PFN_vkDestroySwapchainKHR          = void (VKAPI_PTR*)(VkDevice, VkSwapchainKHR, const VkAllocationCallbacks*);
using PFN_vkGetSwapchainImagesKHR        = VkResult (VKAPI_PTR*)(VkDevice, VkSwapchainKHR, std::uint32_t*, VkImage*);
using PFN_vkAcquireNextImageKHR          = VkResult (VKAPI_PTR*)(VkDevice, VkSwapchainKHR, std::uint64_t, VkSemaphore, VkFence, std::uint32_t*);
using PFN_vkCreateCommandPool            = VkResult (VKAPI_PTR*)(VkDevice, const VkCommandPoolCreateInfo*, const VkAllocationCallbacks*, VkCommandPool*);
using PFN_vkDestroyCommandPool           = void (VKAPI_PTR*)(VkDevice, VkCommandPool, const VkAllocationCallbacks*);
using PFN_vkResetCommandPool             = VkResult (VKAPI_PTR*)(VkDevice, VkCommandPool, VkFlags);
using PFN_vkAllocateCommandBuffers       = VkResult (VKAPI_PTR*)(VkDevice, const VkCommandBufferAllocateInfo*, VkCommandBuffer*);
using PFN_vkFreeCommandBuffers           = void (VKAPI_PTR*)(VkDevice, VkCommandPool, std::uint32_t, const VkCommandBuffer*);
using PFN_vkBeginCommandBuffer           = VkResult (VKAPI_PTR*)(VkCommandBuffer, const VkCommandBufferBeginInfo*);
using PFN_vkEndCommandBuffer             = VkResult (VKAPI_PTR*)(VkCommandBuffer);
using PFN_vkResetCommandBuffer           = VkResult (VKAPI_PTR*)(VkCommandBuffer, VkFlags);
using PFN_vkCreateSemaphore              = VkResult (VKAPI_PTR*)(VkDevice, const VkSemaphoreCreateInfo*, const VkAllocationCallbacks*, VkSemaphore*);
using PFN_vkDestroySemaphore             = void (VKAPI_PTR*)(VkDevice, VkSemaphore, const VkAllocationCallbacks*);
using PFN_vkCreateFence                  = VkResult (VKAPI_PTR*)(VkDevice, const VkFenceCreateInfo*, const VkAllocationCallbacks*, VkFence*);
using PFN_vkDestroyFence                 = void (VKAPI_PTR*)(VkDevice, VkFence, const VkAllocationCallbacks*);
using PFN_vkWaitForFences                = VkResult (VKAPI_PTR*)(VkDevice, std::uint32_t, const VkFence*, VkBool32, std::uint64_t);
using PFN_vkResetFences                  = VkResult (VKAPI_PTR*)(VkDevice, std::uint32_t, const VkFence*);
using PFN_vkCreateBuffer                 = VkResult (VKAPI_PTR*)(VkDevice, const VkBufferCreateInfo*, const VkAllocationCallbacks*, VkBuffer*);
using PFN_vkDestroyBuffer                = void (VKAPI_PTR*)(VkDevice, VkBuffer, const VkAllocationCallbacks*);
using PFN_vkGetBufferMemoryRequirements  = void (VKAPI_PTR*)(VkDevice, VkBuffer, VkMemoryRequirements*);
using PFN_vkBindBufferMemory             = VkResult (VKAPI_PTR*)(VkDevice, VkBuffer, VkDeviceMemory, VkDeviceSize);
using PFN_vkCreateImage                  = VkResult (VKAPI_PTR*)(VkDevice, const VkImageCreateInfo*, const VkAllocationCallbacks*, VkImage*);
using PFN_vkDestroyImage                 = void (VKAPI_PTR*)(VkDevice, VkImage, const VkAllocationCallbacks*);
using PFN_vkGetImageMemoryRequirements   = void (VKAPI_PTR*)(VkDevice, VkImage, VkMemoryRequirements*);
using PFN_vkBindImageMemory              = VkResult (VKAPI_PTR*)(VkDevice, VkImage, VkDeviceMemory, VkDeviceSize);
using PFN_vkCreateImageView              = VkResult (VKAPI_PTR*)(VkDevice, const VkImageViewCreateInfo*, const VkAllocationCallbacks*, VkImageView*);
using PFN_vkDestroyImageView             = void (VKAPI_PTR*)(VkDevice, VkImageView, const VkAllocationCallbacks*);
using PFN_vkAllocateMemory               = VkResult (VKAPI_PTR*)(VkDevice, const VkMemoryAllocateInfo*, const VkAllocationCallbacks*, VkDeviceMemory*);
using PFN_vkFreeMemory                   = void (VKAPI_PTR*)(VkDevice, VkDeviceMemory, const VkAllocationCallbacks*);
using PFN_vkMapMemory                    = VkResult (VKAPI_PTR*)(VkDevice, VkDeviceMemory, VkDeviceSize, VkDeviceSize, VkFlags, void**);
using PFN_vkUnmapMemory                  = void (VKAPI_PTR*)(VkDevice, VkDeviceMemory);
using PFN_vkCreateSampler                = VkResult (VKAPI_PTR*)(VkDevice, const VkSamplerCreateInfo*, const VkAllocationCallbacks*, VkSampler*);
using PFN_vkDestroySampler               = void (VKAPI_PTR*)(VkDevice, VkSampler, const VkAllocationCallbacks*);
using PFN_vkCreateDescriptorSetLayout    = VkResult (VKAPI_PTR*)(VkDevice, const VkDescriptorSetLayoutCreateInfo*, const VkAllocationCallbacks*, VkDescriptorSetLayout*);
using PFN_vkDestroyDescriptorSetLayout   = void (VKAPI_PTR*)(VkDevice, VkDescriptorSetLayout, const VkAllocationCallbacks*);
using PFN_vkCreateDescriptorPool         = VkResult (VKAPI_PTR*)(VkDevice, const VkDescriptorPoolCreateInfo*, const VkAllocationCallbacks*, VkDescriptorPool*);
using PFN_vkDestroyDescriptorPool        = void (VKAPI_PTR*)(VkDevice, VkDescriptorPool, const VkAllocationCallbacks*);
using PFN_vkResetDescriptorPool          = VkResult (VKAPI_PTR*)(VkDevice, VkDescriptorPool, VkFlags);
using PFN_vkAllocateDescriptorSets       = VkResult (VKAPI_PTR*)(VkDevice, const VkDescriptorSetAllocateInfo*, VkDescriptorSet*);
using PFN_vkUpdateDescriptorSets         = void (VKAPI_PTR*)(VkDevice, std::uint32_t, const VkWriteDescriptorSet*, std::uint32_t, const void*);
using PFN_vkCreatePipelineLayout         = VkResult (VKAPI_PTR*)(VkDevice, const VkPipelineLayoutCreateInfo*, const VkAllocationCallbacks*, VkPipelineLayout*);
using PFN_vkDestroyPipelineLayout        = void (VKAPI_PTR*)(VkDevice, VkPipelineLayout, const VkAllocationCallbacks*);
using PFN_vkCreateRenderPass             = VkResult (VKAPI_PTR*)(VkDevice, const VkRenderPassCreateInfo*, const VkAllocationCallbacks*, VkRenderPass*);
using PFN_vkDestroyRenderPass            = void (VKAPI_PTR*)(VkDevice, VkRenderPass, const VkAllocationCallbacks*);
using PFN_vkCreateFramebuffer            = VkResult (VKAPI_PTR*)(VkDevice, const VkFramebufferCreateInfo*, const VkAllocationCallbacks*, VkFramebuffer*);
using PFN_vkDestroyFramebuffer           = void (VKAPI_PTR*)(VkDevice, VkFramebuffer, const VkAllocationCallbacks*);
using PFN_vkCreateShaderModule           = VkResult (VKAPI_PTR*)(VkDevice, const VkShaderModuleCreateInfo*, const VkAllocationCallbacks*, VkShaderModule*);
using PFN_vkDestroyShaderModule          = void (VKAPI_PTR*)(VkDevice, VkShaderModule, const VkAllocationCallbacks*);
using PFN_vkCreateGraphicsPipelines      = VkResult (VKAPI_PTR*)(VkDevice, VkPipelineCache, std::uint32_t, const VkGraphicsPipelineCreateInfo*, const VkAllocationCallbacks*, VkPipeline*);
using PFN_vkDestroyPipeline              = void (VKAPI_PTR*)(VkDevice, VkPipeline, const VkAllocationCallbacks*);
using PFN_vkCmdBeginRenderPass           = void (VKAPI_PTR*)(VkCommandBuffer, const VkRenderPassBeginInfo*, VkSubpassContents);
using PFN_vkCmdEndRenderPass             = void (VKAPI_PTR*)(VkCommandBuffer);
using PFN_vkCmdBindPipeline              = void (VKAPI_PTR*)(VkCommandBuffer, VkPipelineBindPoint, VkPipeline);
using PFN_vkCmdSetViewport               = void (VKAPI_PTR*)(VkCommandBuffer, std::uint32_t, std::uint32_t, const VkViewport*);
using PFN_vkCmdSetScissor                = void (VKAPI_PTR*)(VkCommandBuffer, std::uint32_t, std::uint32_t, const VkRect2D*);
using PFN_vkCmdSetDepthBias              = void (VKAPI_PTR*)(VkCommandBuffer, float, float, float);
using PFN_vkCmdSetBlendConstants         = void (VKAPI_PTR*)(VkCommandBuffer, const float[4]);
using PFN_vkCmdSetStencilReference       = void (VKAPI_PTR*)(VkCommandBuffer, VkFlags, std::uint32_t);
using PFN_vkCmdBindVertexBuffers         = void (VKAPI_PTR*)(VkCommandBuffer, std::uint32_t, std::uint32_t, const VkBuffer*, const VkDeviceSize*);
using PFN_vkCmdBindIndexBuffer           = void (VKAPI_PTR*)(VkCommandBuffer, VkBuffer, VkDeviceSize, VkIndexType);
using PFN_vkCmdBindDescriptorSets        = void (VKAPI_PTR*)(VkCommandBuffer, VkPipelineBindPoint, VkPipelineLayout, std::uint32_t, std::uint32_t, const VkDescriptorSet*, std::uint32_t, const std::uint32_t*);
using PFN_vkCmdDraw                      = void (VKAPI_PTR*)(VkCommandBuffer, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
using PFN_vkCmdDrawIndexed               = void (VKAPI_PTR*)(VkCommandBuffer, std::uint32_t, std::uint32_t, std::uint32_t, std::int32_t, std::uint32_t);
using PFN_vkCmdClearAttachments          = void (VKAPI_PTR*)(VkCommandBuffer, std::uint32_t, const VkClearAttachment*, std::uint32_t, const VkClearRect*);
using PFN_vkCmdPipelineBarrier           = void (VKAPI_PTR*)(VkCommandBuffer, VkFlags, VkFlags, VkFlags, std::uint32_t, const void*, std::uint32_t, const void*, std::uint32_t, const VkImageMemoryBarrier*);
using PFN_vkCmdCopyBuffer                = void (VKAPI_PTR*)(VkCommandBuffer, VkBuffer, VkBuffer, std::uint32_t, const VkBufferCopy*);
using PFN_vkCmdCopyBufferToImage         = void (VKAPI_PTR*)(VkCommandBuffer, VkBuffer, VkImage, VkImageLayout, std::uint32_t, const VkBufferImageCopy*);
using PFN_vkCmdCopyImageToBuffer         = void (VKAPI_PTR*)(VkCommandBuffer, VkImage, VkImageLayout, VkBuffer, std::uint32_t, const VkBufferImageCopy*);
using PFN_vkCmdCopyImage                 = void (VKAPI_PTR*)(VkCommandBuffer, VkImage, VkImageLayout, VkImage, VkImageLayout, std::uint32_t, const VkImageCopy*);
using PFN_vkCmdBlitImage                 = void (VKAPI_PTR*)(VkCommandBuffer, VkImage, VkImageLayout, VkImage, VkImageLayout, std::uint32_t, const VkImageBlit*, VkFilter);

// ---------------------------------------------------------------------------
// Dynamic loader (LoadLibraryA on Windows, dlopen on Linux / macOS + MoltenVK)
// ---------------------------------------------------------------------------
namespace nr::graphics {

struct VkInstanceDispatch {
#ifdef _WIN32
    HMODULE                                         dll = nullptr;
#else
    void*                                           dll = nullptr;
#endif
    const char*                                     loadedLibraryName = nullptr;
    PFN_vkGetInstanceProcAddr                       vkGetInstanceProcAddr = nullptr;
    PFN_vkCreateInstance                            vkCreateInstance = nullptr;
    PFN_vkEnumerateInstanceExtensionProperties      vkEnumerateInstanceExtensionProperties = nullptr;
    PFN_vkEnumerateInstanceVersion                  vkEnumerateInstanceVersion = nullptr;

    PFN_vkDestroyInstance                           vkDestroyInstance = nullptr;
    PFN_vkEnumeratePhysicalDevices                  vkEnumeratePhysicalDevices = nullptr;
    PFN_vkGetPhysicalDeviceProperties               vkGetPhysicalDeviceProperties = nullptr;
    PFN_vkGetPhysicalDeviceFeatures                 vkGetPhysicalDeviceFeatures = nullptr;
    PFN_vkGetPhysicalDeviceMemoryProperties         vkGetPhysicalDeviceMemoryProperties = nullptr;
    PFN_vkGetPhysicalDeviceQueueFamilyProperties    vkGetPhysicalDeviceQueueFamilyProperties = nullptr;
    PFN_vkGetPhysicalDeviceFormatProperties         vkGetPhysicalDeviceFormatProperties = nullptr;
    PFN_vkEnumerateDeviceExtensionProperties        vkEnumerateDeviceExtensionProperties = nullptr;
    PFN_vkCreateDevice                              vkCreateDevice = nullptr;
    PFN_vkGetDeviceProcAddr                         vkGetDeviceProcAddr = nullptr;
#ifdef _WIN32
    PFN_vkCreateWin32SurfaceKHR                     vkCreateWin32SurfaceKHR = nullptr;
#endif
    PFN_vkDestroySurfaceKHR                         vkDestroySurfaceKHR = nullptr;
    PFN_vkGetPhysicalDeviceSurfaceSupportKHR        vkGetPhysicalDeviceSurfaceSupportKHR = nullptr;
    PFN_vkGetPhysicalDeviceSurfaceCapabilitiesKHR   vkGetPhysicalDeviceSurfaceCapabilitiesKHR = nullptr;
    PFN_vkGetPhysicalDeviceSurfaceFormatsKHR        vkGetPhysicalDeviceSurfaceFormatsKHR = nullptr;
    PFN_vkGetPhysicalDeviceSurfacePresentModesKHR   vkGetPhysicalDeviceSurfacePresentModesKHR = nullptr;

    bool load_global() {
        if (dll) return vkCreateInstance != nullptr;
#ifdef _WIN32
        dll = LoadLibraryA("vulkan-1.dll");
        if (!dll) return false;
        loadedLibraryName = "vulkan-1.dll";
        vkGetInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(
            GetProcAddress(dll, "vkGetInstanceProcAddr"));
        if (!vkGetInstanceProcAddr) {
            FreeLibrary(dll);
            dll = nullptr;
            loadedLibraryName = nullptr;
            return false;
        }
#else
#ifdef __APPLE__
        const char* envPath = std::getenv("OPENNR_MOLTENVK_PATH");
        static const char* const kAppleCandidates[] = {
            "libMoltenVK.dylib",
            "@executable_path/libMoltenVK.dylib",
            "@loader_path/libMoltenVK.dylib",
            "libvulkan.1.dylib",
            "libvulkan.dylib",
            "MoltenVK.framework/MoltenVK",
        };
        if (envPath && envPath[0] != '\0') {
            dll = dlopen(envPath, RTLD_NOW | RTLD_LOCAL);
            if (dll) loadedLibraryName = envPath;
        }
        if (!dll) {
            for (const char* candidate : kAppleCandidates) {
                dll = dlopen(candidate, RTLD_NOW | RTLD_LOCAL);
                if (dll) {
                    loadedLibraryName = candidate;
                    break;
                }
            }
        }
#else
        static const char* const kLinuxCandidates[] = {
            "libvulkan.so.1",
            "libvulkan.so",
        };
        for (const char* candidate : kLinuxCandidates) {
            dll = dlopen(candidate, RTLD_NOW | RTLD_LOCAL);
            if (dll) {
                loadedLibraryName = candidate;
                break;
            }
        }
#endif
        if (!dll) return false;
        vkGetInstanceProcAddr = reinterpret_cast<PFN_vkGetInstanceProcAddr>(
            dlsym(dll, "vkGetInstanceProcAddr"));
        if (!vkGetInstanceProcAddr) {
            dlclose(dll);
            dll = nullptr;
            loadedLibraryName = nullptr;
            return false;
        }
#endif
        vkCreateInstance = reinterpret_cast<PFN_vkCreateInstance>(
            vkGetInstanceProcAddr(nullptr, "vkCreateInstance"));
        vkEnumerateInstanceExtensionProperties = reinterpret_cast<PFN_vkEnumerateInstanceExtensionProperties>(
            vkGetInstanceProcAddr(nullptr, "vkEnumerateInstanceExtensionProperties"));
        vkEnumerateInstanceVersion = reinterpret_cast<PFN_vkEnumerateInstanceVersion>(
            vkGetInstanceProcAddr(nullptr, "vkEnumerateInstanceVersion"));
        return vkCreateInstance != nullptr;
    }

    bool load_instance(VkInstance instance) {
        if (!vkGetInstanceProcAddr || !instance) return false;
#define NR_VK_LOAD_INST(fn) fn = reinterpret_cast<PFN_##fn>(vkGetInstanceProcAddr(instance, #fn))
        NR_VK_LOAD_INST(vkDestroyInstance);
        NR_VK_LOAD_INST(vkEnumeratePhysicalDevices);
        NR_VK_LOAD_INST(vkGetPhysicalDeviceProperties);
        NR_VK_LOAD_INST(vkGetPhysicalDeviceFeatures);
        NR_VK_LOAD_INST(vkGetPhysicalDeviceMemoryProperties);
        NR_VK_LOAD_INST(vkGetPhysicalDeviceQueueFamilyProperties);
        NR_VK_LOAD_INST(vkGetPhysicalDeviceFormatProperties);
        NR_VK_LOAD_INST(vkEnumerateDeviceExtensionProperties);
        NR_VK_LOAD_INST(vkCreateDevice);
        NR_VK_LOAD_INST(vkGetDeviceProcAddr);
#ifdef _WIN32
        NR_VK_LOAD_INST(vkCreateWin32SurfaceKHR);
#endif
        NR_VK_LOAD_INST(vkDestroySurfaceKHR);
        NR_VK_LOAD_INST(vkGetPhysicalDeviceSurfaceSupportKHR);
        NR_VK_LOAD_INST(vkGetPhysicalDeviceSurfaceCapabilitiesKHR);
        NR_VK_LOAD_INST(vkGetPhysicalDeviceSurfaceFormatsKHR);
        NR_VK_LOAD_INST(vkGetPhysicalDeviceSurfacePresentModesKHR);
#undef NR_VK_LOAD_INST
        return vkDestroyInstance && vkEnumeratePhysicalDevices && vkGetPhysicalDeviceProperties &&
               vkGetPhysicalDeviceMemoryProperties && vkGetPhysicalDeviceQueueFamilyProperties &&
               vkCreateDevice && vkGetDeviceProcAddr
#ifdef _WIN32
               && vkCreateWin32SurfaceKHR
#endif
               ;
    }

    void unload() {
        if (dll) {
#ifdef _WIN32
            FreeLibrary(dll);
#else
            dlclose(dll);
#endif
            dll = nullptr;
            loadedLibraryName = nullptr;
        }
    }
};

struct VkDeviceDispatch {
    PFN_vkDestroyDevice                vkDestroyDevice = nullptr;
    PFN_vkGetDeviceQueue               vkGetDeviceQueue = nullptr;
    PFN_vkDeviceWaitIdle               vkDeviceWaitIdle = nullptr;
    PFN_vkQueueSubmit                  vkQueueSubmit = nullptr;
    PFN_vkQueueWaitIdle                vkQueueWaitIdle = nullptr;
    PFN_vkQueuePresentKHR              vkQueuePresentKHR = nullptr;
    PFN_vkCreateSwapchainKHR           vkCreateSwapchainKHR = nullptr;
    PFN_vkDestroySwapchainKHR          vkDestroySwapchainKHR = nullptr;
    PFN_vkGetSwapchainImagesKHR        vkGetSwapchainImagesKHR = nullptr;
    PFN_vkAcquireNextImageKHR          vkAcquireNextImageKHR = nullptr;
    PFN_vkCreateCommandPool            vkCreateCommandPool = nullptr;
    PFN_vkDestroyCommandPool           vkDestroyCommandPool = nullptr;
    PFN_vkResetCommandPool             vkResetCommandPool = nullptr;
    PFN_vkAllocateCommandBuffers       vkAllocateCommandBuffers = nullptr;
    PFN_vkFreeCommandBuffers           vkFreeCommandBuffers = nullptr;
    PFN_vkBeginCommandBuffer           vkBeginCommandBuffer = nullptr;
    PFN_vkEndCommandBuffer             vkEndCommandBuffer = nullptr;
    PFN_vkResetCommandBuffer           vkResetCommandBuffer = nullptr;
    PFN_vkCreateSemaphore              vkCreateSemaphore = nullptr;
    PFN_vkDestroySemaphore             vkDestroySemaphore = nullptr;
    PFN_vkCreateFence                  vkCreateFence = nullptr;
    PFN_vkDestroyFence                 vkDestroyFence = nullptr;
    PFN_vkWaitForFences                vkWaitForFences = nullptr;
    PFN_vkResetFences                  vkResetFences = nullptr;
    PFN_vkCreateBuffer                 vkCreateBuffer = nullptr;
    PFN_vkDestroyBuffer                vkDestroyBuffer = nullptr;
    PFN_vkGetBufferMemoryRequirements  vkGetBufferMemoryRequirements = nullptr;
    PFN_vkBindBufferMemory             vkBindBufferMemory = nullptr;
    PFN_vkCreateImage                  vkCreateImage = nullptr;
    PFN_vkDestroyImage                 vkDestroyImage = nullptr;
    PFN_vkGetImageMemoryRequirements   vkGetImageMemoryRequirements = nullptr;
    PFN_vkBindImageMemory              vkBindImageMemory = nullptr;
    PFN_vkCreateImageView              vkCreateImageView = nullptr;
    PFN_vkDestroyImageView             vkDestroyImageView = nullptr;
    PFN_vkAllocateMemory               vkAllocateMemory = nullptr;
    PFN_vkFreeMemory                   vkFreeMemory = nullptr;
    PFN_vkMapMemory                    vkMapMemory = nullptr;
    PFN_vkUnmapMemory                  vkUnmapMemory = nullptr;
    PFN_vkCreateSampler                vkCreateSampler = nullptr;
    PFN_vkDestroySampler               vkDestroySampler = nullptr;
    PFN_vkCreateDescriptorSetLayout    vkCreateDescriptorSetLayout = nullptr;
    PFN_vkDestroyDescriptorSetLayout   vkDestroyDescriptorSetLayout = nullptr;
    PFN_vkCreateDescriptorPool         vkCreateDescriptorPool = nullptr;
    PFN_vkDestroyDescriptorPool        vkDestroyDescriptorPool = nullptr;
    PFN_vkResetDescriptorPool          vkResetDescriptorPool = nullptr;
    PFN_vkAllocateDescriptorSets       vkAllocateDescriptorSets = nullptr;
    PFN_vkUpdateDescriptorSets         vkUpdateDescriptorSets = nullptr;
    PFN_vkCreatePipelineLayout         vkCreatePipelineLayout = nullptr;
    PFN_vkDestroyPipelineLayout        vkDestroyPipelineLayout = nullptr;
    PFN_vkCreateRenderPass             vkCreateRenderPass = nullptr;
    PFN_vkDestroyRenderPass            vkDestroyRenderPass = nullptr;
    PFN_vkCreateFramebuffer            vkCreateFramebuffer = nullptr;
    PFN_vkDestroyFramebuffer           vkDestroyFramebuffer = nullptr;
    PFN_vkCreateShaderModule           vkCreateShaderModule = nullptr;
    PFN_vkDestroyShaderModule          vkDestroyShaderModule = nullptr;
    PFN_vkCreateGraphicsPipelines      vkCreateGraphicsPipelines = nullptr;
    PFN_vkDestroyPipeline              vkDestroyPipeline = nullptr;
    PFN_vkCmdBeginRenderPass           vkCmdBeginRenderPass = nullptr;
    PFN_vkCmdEndRenderPass             vkCmdEndRenderPass = nullptr;
    PFN_vkCmdBindPipeline              vkCmdBindPipeline = nullptr;
    PFN_vkCmdSetViewport               vkCmdSetViewport = nullptr;
    PFN_vkCmdSetScissor                vkCmdSetScissor = nullptr;
    PFN_vkCmdSetDepthBias              vkCmdSetDepthBias = nullptr;
    PFN_vkCmdSetBlendConstants         vkCmdSetBlendConstants = nullptr;
    PFN_vkCmdSetStencilReference       vkCmdSetStencilReference = nullptr;
    PFN_vkCmdBindVertexBuffers         vkCmdBindVertexBuffers = nullptr;
    PFN_vkCmdBindIndexBuffer           vkCmdBindIndexBuffer = nullptr;
    PFN_vkCmdBindDescriptorSets        vkCmdBindDescriptorSets = nullptr;
    PFN_vkCmdDraw                      vkCmdDraw = nullptr;
    PFN_vkCmdDrawIndexed               vkCmdDrawIndexed = nullptr;
    PFN_vkCmdClearAttachments          vkCmdClearAttachments = nullptr;
    PFN_vkCmdPipelineBarrier           vkCmdPipelineBarrier = nullptr;
    PFN_vkCmdCopyBuffer                vkCmdCopyBuffer = nullptr;
    PFN_vkCmdCopyBufferToImage         vkCmdCopyBufferToImage = nullptr;
    PFN_vkCmdCopyImageToBuffer         vkCmdCopyImageToBuffer = nullptr;
    PFN_vkCmdCopyImage                 vkCmdCopyImage = nullptr;
    PFN_vkCmdBlitImage                 vkCmdBlitImage = nullptr;

    bool load_device(PFN_vkGetDeviceProcAddr getDeviceProcAddr, VkDevice device) {
        if (!getDeviceProcAddr || !device) return false;
#define NR_VK_LOAD_DEV(fn) fn = reinterpret_cast<PFN_##fn>(getDeviceProcAddr(device, #fn))
        NR_VK_LOAD_DEV(vkDestroyDevice);
        NR_VK_LOAD_DEV(vkGetDeviceQueue);
        NR_VK_LOAD_DEV(vkDeviceWaitIdle);
        NR_VK_LOAD_DEV(vkQueueSubmit);
        NR_VK_LOAD_DEV(vkQueueWaitIdle);
        NR_VK_LOAD_DEV(vkQueuePresentKHR);
        NR_VK_LOAD_DEV(vkCreateSwapchainKHR);
        NR_VK_LOAD_DEV(vkDestroySwapchainKHR);
        NR_VK_LOAD_DEV(vkGetSwapchainImagesKHR);
        NR_VK_LOAD_DEV(vkAcquireNextImageKHR);
        NR_VK_LOAD_DEV(vkCreateCommandPool);
        NR_VK_LOAD_DEV(vkDestroyCommandPool);
        NR_VK_LOAD_DEV(vkResetCommandPool);
        NR_VK_LOAD_DEV(vkAllocateCommandBuffers);
        NR_VK_LOAD_DEV(vkFreeCommandBuffers);
        NR_VK_LOAD_DEV(vkBeginCommandBuffer);
        NR_VK_LOAD_DEV(vkEndCommandBuffer);
        NR_VK_LOAD_DEV(vkResetCommandBuffer);
        NR_VK_LOAD_DEV(vkCreateSemaphore);
        NR_VK_LOAD_DEV(vkDestroySemaphore);
        NR_VK_LOAD_DEV(vkCreateFence);
        NR_VK_LOAD_DEV(vkDestroyFence);
        NR_VK_LOAD_DEV(vkWaitForFences);
        NR_VK_LOAD_DEV(vkResetFences);
        NR_VK_LOAD_DEV(vkCreateBuffer);
        NR_VK_LOAD_DEV(vkDestroyBuffer);
        NR_VK_LOAD_DEV(vkGetBufferMemoryRequirements);
        NR_VK_LOAD_DEV(vkBindBufferMemory);
        NR_VK_LOAD_DEV(vkCreateImage);
        NR_VK_LOAD_DEV(vkDestroyImage);
        NR_VK_LOAD_DEV(vkGetImageMemoryRequirements);
        NR_VK_LOAD_DEV(vkBindImageMemory);
        NR_VK_LOAD_DEV(vkCreateImageView);
        NR_VK_LOAD_DEV(vkDestroyImageView);
        NR_VK_LOAD_DEV(vkAllocateMemory);
        NR_VK_LOAD_DEV(vkFreeMemory);
        NR_VK_LOAD_DEV(vkMapMemory);
        NR_VK_LOAD_DEV(vkUnmapMemory);
        NR_VK_LOAD_DEV(vkCreateSampler);
        NR_VK_LOAD_DEV(vkDestroySampler);
        NR_VK_LOAD_DEV(vkCreateDescriptorSetLayout);
        NR_VK_LOAD_DEV(vkDestroyDescriptorSetLayout);
        NR_VK_LOAD_DEV(vkCreateDescriptorPool);
        NR_VK_LOAD_DEV(vkDestroyDescriptorPool);
        NR_VK_LOAD_DEV(vkResetDescriptorPool);
        NR_VK_LOAD_DEV(vkAllocateDescriptorSets);
        NR_VK_LOAD_DEV(vkUpdateDescriptorSets);
        NR_VK_LOAD_DEV(vkCreatePipelineLayout);
        NR_VK_LOAD_DEV(vkDestroyPipelineLayout);
        NR_VK_LOAD_DEV(vkCreateRenderPass);
        NR_VK_LOAD_DEV(vkDestroyRenderPass);
        NR_VK_LOAD_DEV(vkCreateFramebuffer);
        NR_VK_LOAD_DEV(vkDestroyFramebuffer);
        NR_VK_LOAD_DEV(vkCreateShaderModule);
        NR_VK_LOAD_DEV(vkDestroyShaderModule);
        NR_VK_LOAD_DEV(vkCreateGraphicsPipelines);
        NR_VK_LOAD_DEV(vkDestroyPipeline);
        NR_VK_LOAD_DEV(vkCmdBeginRenderPass);
        NR_VK_LOAD_DEV(vkCmdEndRenderPass);
        NR_VK_LOAD_DEV(vkCmdBindPipeline);
        NR_VK_LOAD_DEV(vkCmdSetViewport);
        NR_VK_LOAD_DEV(vkCmdSetScissor);
        NR_VK_LOAD_DEV(vkCmdSetDepthBias);
        NR_VK_LOAD_DEV(vkCmdSetBlendConstants);
        NR_VK_LOAD_DEV(vkCmdSetStencilReference);
        NR_VK_LOAD_DEV(vkCmdBindVertexBuffers);
        NR_VK_LOAD_DEV(vkCmdBindIndexBuffer);
        NR_VK_LOAD_DEV(vkCmdBindDescriptorSets);
        NR_VK_LOAD_DEV(vkCmdDraw);
        NR_VK_LOAD_DEV(vkCmdDrawIndexed);
        NR_VK_LOAD_DEV(vkCmdClearAttachments);
        NR_VK_LOAD_DEV(vkCmdPipelineBarrier);
        NR_VK_LOAD_DEV(vkCmdCopyBuffer);
        NR_VK_LOAD_DEV(vkCmdCopyBufferToImage);
        NR_VK_LOAD_DEV(vkCmdCopyImageToBuffer);
        NR_VK_LOAD_DEV(vkCmdCopyImage);
        NR_VK_LOAD_DEV(vkCmdBlitImage);
#undef NR_VK_LOAD_DEV
        return vkDestroyDevice && vkGetDeviceQueue && vkQueueSubmit &&
               vkCreateSwapchainKHR && vkAcquireNextImageKHR && vkQueuePresentKHR &&
               vkCreateShaderModule && vkCreateGraphicsPipelines && vkCmdDraw;
    }
};

} // namespace nr::graphics
