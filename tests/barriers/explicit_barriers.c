#include <assert.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define VK_TRUE 1
#define VK_FALSE 0
#define VK_NULL_HANDLE 0
#define VK_WHOLE_SIZE (~0ULL)
#define VK_QUEUE_FAMILY_IGNORED (~0U)
#define VK_REMAINING_MIP_LEVELS (~0U)
#define VK_REMAINING_ARRAY_LAYERS (~0U)
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#define min(a, b) ((a) < (b) ? (a) : (b))

#define FIXME(...) do { } while (0)
#define ERR(...) do { } while (0)
#define WARN(...) do { } while (0)
#define TRACE(...) do { } while (0)

#define VK_CALL(call) (vk_procs->call)

typedef uint32_t UINT;
typedef uint32_t UINT32;
typedef uint64_t UINT64;
typedef uint32_t VkBool32;
typedef uint32_t VkFlags;
typedef uint64_t VkFlags64;
typedef uint64_t VkDeviceSize;
typedef VkFlags VkQueueFlags;
typedef VkFlags VkImageAspectFlags;
typedef VkFlags VkDependencyFlags;
typedef VkFlags64 VkPipelineStageFlags2;
typedef VkFlags64 VkAccessFlags2;
typedef uint64_t VkBuffer;
typedef uint64_t VkImage;
typedef uint64_t VkImageView;
typedef uint64_t VkDeviceMemory;
typedef uint64_t VkCommandBuffer;

typedef enum VkStructureType
{
    VK_STRUCTURE_TYPE_MEMORY_BARRIER_2 = 1000314000,
    VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2 = 1000314001,
    VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2 = 1000314002,
    VK_STRUCTURE_TYPE_DEPENDENCY_INFO = 1000314003,
} VkStructureType;

enum
{
    VK_QUEUE_GRAPHICS_BIT = 0x01,
    VK_QUEUE_COMPUTE_BIT = 0x02,
    VK_QUEUE_TRANSFER_BIT = 0x04,
};

enum
{
    VK_DEPENDENCY_BY_REGION_BIT = 0x01,
};

enum
{
    VK_IMAGE_ASPECT_COLOR_BIT = 0x01,
    VK_IMAGE_ASPECT_DEPTH_BIT = 0x02,
    VK_IMAGE_ASPECT_STENCIL_BIT = 0x04,
};

typedef enum VkResolveModeFlagBits
{
    VK_RESOLVE_MODE_NONE = 0,
    VK_RESOLVE_MODE_SAMPLE_ZERO_BIT = 1,
} VkResolveModeFlagBits;

typedef enum VkAttachmentStoreOp
{
    VK_ATTACHMENT_STORE_OP_STORE = 0,
    VK_ATTACHMENT_STORE_OP_DONT_CARE = 1,
    VK_ATTACHMENT_STORE_OP_NONE = 1000301000,
} VkAttachmentStoreOp;

typedef enum VkImageLayout
{
    VK_IMAGE_LAYOUT_UNDEFINED = 0,
    VK_IMAGE_LAYOUT_GENERAL = 1,
    VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL = 2,
    VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL = 3,
    VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL = 4,
    VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL = 5,
    VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL = 6,
    VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL = 7,
    VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_OPTIMAL = 8,
    VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL = 9,
    VK_IMAGE_LAYOUT_STENCIL_ATTACHMENT_OPTIMAL = 10,
    VK_IMAGE_LAYOUT_STENCIL_READ_ONLY_OPTIMAL = 11,
    VK_IMAGE_LAYOUT_READ_ONLY_OPTIMAL = 12,
    VK_IMAGE_LAYOUT_ATTACHMENT_OPTIMAL = 13,
} VkImageLayout;

enum
{
    VK_PIPELINE_STAGE_2_NONE = 0ULL,
    VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT = 1ULL << 0,
    VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT = 1ULL << 1,
    VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT = 1ULL << 2,
    VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT = 1ULL << 3,
    VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT = 1ULL << 7,
    VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT = 1ULL << 8,
    VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT = 1ULL << 9,
    VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT = 1ULL << 10,
    VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT = 1ULL << 11,
    VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT = 1ULL << 12,
    VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT = 1ULL << 13,
    VK_PIPELINE_STAGE_2_HOST_BIT = 1ULL << 14,
    VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT = 1ULL << 15,
    VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT = 1ULL << 16,
    VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_EXT = 1ULL << 17,
    VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT = 1ULL << 18,
    VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR = 1ULL << 21,
    VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR = 1ULL << 22,
    VK_PIPELINE_STAGE_2_TRANSFORM_FEEDBACK_BIT_EXT = 1ULL << 24,
    VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR = 1ULL << 25,
    VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR = 1ULL << 28,
    VK_PIPELINE_STAGE_2_COPY_BIT = 1ULL << 32,
    VK_PIPELINE_STAGE_2_RESOLVE_BIT = 1ULL << 33,
    VK_PIPELINE_STAGE_2_BLIT_BIT = 1ULL << 34,
    VK_PIPELINE_STAGE_2_CLEAR_BIT = 1ULL << 35,
    VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT = 1ULL << 36,
    VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT = 1ULL << 37,
    VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT = 1ULL << 38,
};

enum
{
    VK_ACCESS_2_NONE = 0ULL,
    VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT = 1ULL << 0,
    VK_ACCESS_2_INDEX_READ_BIT = 1ULL << 1,
    VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT = 1ULL << 2,
    VK_ACCESS_2_UNIFORM_READ_BIT = 1ULL << 3,
    VK_ACCESS_2_INPUT_ATTACHMENT_READ_BIT = 1ULL << 4,
    VK_ACCESS_2_SHADER_READ_BIT = 1ULL << 5,
    VK_ACCESS_2_SHADER_WRITE_BIT = 1ULL << 6,
    VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT = 1ULL << 7,
    VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT = 1ULL << 8,
    VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT = 1ULL << 9,
    VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT = 1ULL << 10,
    VK_ACCESS_2_TRANSFER_READ_BIT = 1ULL << 11,
    VK_ACCESS_2_TRANSFER_WRITE_BIT = 1ULL << 12,
    VK_ACCESS_2_HOST_READ_BIT = 1ULL << 13,
    VK_ACCESS_2_HOST_WRITE_BIT = 1ULL << 14,
    VK_ACCESS_2_MEMORY_READ_BIT = 1ULL << 15,
    VK_ACCESS_2_MEMORY_WRITE_BIT = 1ULL << 16,
    VK_ACCESS_2_COMMAND_PREPROCESS_READ_BIT_EXT = 1ULL << 17,
    VK_ACCESS_2_COMMAND_PREPROCESS_WRITE_BIT_EXT = 1ULL << 18,
    VK_ACCESS_2_CONDITIONAL_RENDERING_READ_BIT_EXT = 1ULL << 20,
    VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR = 1ULL << 21,
    VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR = 1ULL << 22,
    VK_ACCESS_2_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR = 1ULL << 23,
    VK_ACCESS_2_FRAGMENT_DENSITY_MAP_READ_BIT_EXT = 1ULL << 24,
    VK_ACCESS_2_TRANSFORM_FEEDBACK_WRITE_BIT_EXT = 1ULL << 25,
    VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_READ_BIT_EXT = 1ULL << 26,
    VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT = 1ULL << 27,
    VK_ACCESS_2_SHADER_SAMPLED_READ_BIT = 1ULL << 32,
    VK_ACCESS_2_SHADER_STORAGE_READ_BIT = 1ULL << 33,
    VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT = 1ULL << 34,
    VK_ACCESS_2_SHADER_BINDING_TABLE_READ_BIT_KHR = 1ULL << 39,
    VK_ACCESS_2_DESCRIPTOR_BUFFER_READ_BIT_EXT = 1ULL << 41,
};

typedef enum D3D12_COMMAND_LIST_TYPE
{
    D3D12_COMMAND_LIST_TYPE_DIRECT = 0,
    D3D12_COMMAND_LIST_TYPE_COMPUTE = 2,
    D3D12_COMMAND_LIST_TYPE_COPY = 3,
} D3D12_COMMAND_LIST_TYPE;

typedef enum D3D12_RESOURCE_DIMENSION
{
    D3D12_RESOURCE_DIMENSION_BUFFER = 1,
    D3D12_RESOURCE_DIMENSION_TEXTURE2D = 3,
    D3D12_RESOURCE_DIMENSION_TEXTURE3D = 4,
} D3D12_RESOURCE_DIMENSION;

enum
{
    D3D12_RESOURCE_FLAG_NONE = 0,
    D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET = 0x1,
    D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL = 0x2,
    D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS = 0x4,
    D3D12_RESOURCE_FLAG_DENY_SHADER_RESOURCE = 0x8,
    D3D12_RESOURCE_FLAG_RAYTRACING_ACCELERATION_STRUCTURE = 0x400,
};

enum
{
    D3D12_RESOURCE_STATE_COMMON = 0,
    D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER = 0x1,
    D3D12_RESOURCE_STATE_INDEX_BUFFER = 0x2,
    D3D12_RESOURCE_STATE_RENDER_TARGET = 0x4,
    D3D12_RESOURCE_STATE_UNORDERED_ACCESS = 0x8,
    D3D12_RESOURCE_STATE_DEPTH_WRITE = 0x10,
    D3D12_RESOURCE_STATE_DEPTH_READ = 0x20,
    D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE = 0x40,
    D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE = 0x80,
    D3D12_RESOURCE_STATE_STREAM_OUT = 0x100,
    D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT = 0x200,
    D3D12_RESOURCE_STATE_COPY_DEST = 0x400,
    D3D12_RESOURCE_STATE_COPY_SOURCE = 0x800,
    D3D12_RESOURCE_STATE_RESOLVE_DEST = 0x1000,
    D3D12_RESOURCE_STATE_RESOLVE_SOURCE = 0x2000,
    D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE = 0x400000,
    D3D12_RESOURCE_STATE_SHADING_RATE_SOURCE = 0x1000000,
    D3D12_RESOURCE_STATE_GENERIC_READ = 0x1 | 0x2 | 0x40 | 0x80 | 0x200 | 0x800,
};

typedef uint32_t D3D12_BARRIER_SYNC;
enum
{
    D3D12_BARRIER_SYNC_NONE = 0x0,
    D3D12_BARRIER_SYNC_ALL = 0x1,
    D3D12_BARRIER_SYNC_DRAW = 0x2,
    D3D12_BARRIER_SYNC_INDEX_INPUT = 0x4,
    D3D12_BARRIER_SYNC_VERTEX_SHADING = 0x8,
    D3D12_BARRIER_SYNC_PIXEL_SHADING = 0x10,
    D3D12_BARRIER_SYNC_DEPTH_STENCIL = 0x20,
    D3D12_BARRIER_SYNC_RENDER_TARGET = 0x40,
    D3D12_BARRIER_SYNC_COMPUTE_SHADING = 0x80,
    D3D12_BARRIER_SYNC_RAYTRACING = 0x100,
    D3D12_BARRIER_SYNC_COPY = 0x200,
    D3D12_BARRIER_SYNC_RESOLVE = 0x400,
    D3D12_BARRIER_SYNC_EXECUTE_INDIRECT = 0x800,
    D3D12_BARRIER_SYNC_ALL_SHADING = 0x1000,
    D3D12_BARRIER_SYNC_NON_PIXEL_SHADING = 0x2000,
    D3D12_BARRIER_SYNC_EMIT_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO = 0x4000,
    D3D12_BARRIER_SYNC_CLEAR_UNORDERED_ACCESS_VIEW = 0x8000,
    D3D12_BARRIER_SYNC_VIDEO_DECODE = 0x100000,
    D3D12_BARRIER_SYNC_BUILD_RAYTRACING_ACCELERATION_STRUCTURE = 0x800000,
    D3D12_BARRIER_SYNC_COPY_RAYTRACING_ACCELERATION_STRUCTURE = 0x1000000,
    D3D12_BARRIER_SYNC_SPLIT = 0x80000000U,
};

typedef uint32_t D3D12_BARRIER_ACCESS;
enum
{
    D3D12_BARRIER_ACCESS_COMMON = 0,
    D3D12_BARRIER_ACCESS_VERTEX_BUFFER = 0x1,
    D3D12_BARRIER_ACCESS_CONSTANT_BUFFER = 0x2,
    D3D12_BARRIER_ACCESS_INDEX_BUFFER = 0x4,
    D3D12_BARRIER_ACCESS_RENDER_TARGET = 0x8,
    D3D12_BARRIER_ACCESS_UNORDERED_ACCESS = 0x10,
    D3D12_BARRIER_ACCESS_DEPTH_STENCIL_WRITE = 0x20,
    D3D12_BARRIER_ACCESS_DEPTH_STENCIL_READ = 0x40,
    D3D12_BARRIER_ACCESS_SHADER_RESOURCE = 0x80,
    D3D12_BARRIER_ACCESS_STREAM_OUTPUT = 0x100,
    D3D12_BARRIER_ACCESS_INDIRECT_ARGUMENT = 0x200,
    D3D12_BARRIER_ACCESS_COPY_DEST = 0x400,
    D3D12_BARRIER_ACCESS_COPY_SOURCE = 0x800,
    D3D12_BARRIER_ACCESS_RESOLVE_DEST = 0x1000,
    D3D12_BARRIER_ACCESS_RESOLVE_SOURCE = 0x2000,
    D3D12_BARRIER_ACCESS_RAYTRACING_ACCELERATION_STRUCTURE_READ = 0x4000,
    D3D12_BARRIER_ACCESS_RAYTRACING_ACCELERATION_STRUCTURE_WRITE = 0x8000,
    D3D12_BARRIER_ACCESS_SHADING_RATE_SOURCE = 0x10000,
    D3D12_BARRIER_ACCESS_NO_ACCESS = 0x80000000U,
};

typedef enum D3D12_BARRIER_TYPE
{
    D3D12_BARRIER_TYPE_GLOBAL = 0,
    D3D12_BARRIER_TYPE_TEXTURE = 1,
    D3D12_BARRIER_TYPE_BUFFER = 2,
} D3D12_BARRIER_TYPE;

typedef struct D3D12_GLOBAL_BARRIER
{
    D3D12_BARRIER_SYNC SyncBefore;
    D3D12_BARRIER_SYNC SyncAfter;
    D3D12_BARRIER_ACCESS AccessBefore;
    D3D12_BARRIER_ACCESS AccessAfter;
} D3D12_GLOBAL_BARRIER;

typedef struct D3D12_BUFFER_BARRIER
{
    D3D12_BARRIER_SYNC SyncBefore;
    D3D12_BARRIER_SYNC SyncAfter;
    D3D12_BARRIER_ACCESS AccessBefore;
    D3D12_BARRIER_ACCESS AccessAfter;
    void *pResource;
    UINT64 Offset;
    UINT64 Size;
} D3D12_BUFFER_BARRIER;

typedef struct D3D12_TEXTURE_BARRIER
{
    D3D12_BARRIER_SYNC SyncBefore;
    D3D12_BARRIER_SYNC SyncAfter;
    D3D12_BARRIER_ACCESS AccessBefore;
    D3D12_BARRIER_ACCESS AccessAfter;
    uint32_t LayoutBefore;
    uint32_t LayoutAfter;
    void *pResource;
} D3D12_TEXTURE_BARRIER;

typedef struct D3D12_BARRIER_GROUP
{
    D3D12_BARRIER_TYPE Type;
    UINT32 NumBarriers;
    union
    {
        const D3D12_GLOBAL_BARRIER *pGlobalBarriers;
        const D3D12_TEXTURE_BARRIER *pTextureBarriers;
        const D3D12_BUFFER_BARRIER *pBufferBarriers;
    };
} D3D12_BARRIER_GROUP;

typedef struct VkImageSubresourceRange
{
    VkImageAspectFlags aspectMask;
    uint32_t baseMipLevel;
    uint32_t levelCount;
    uint32_t baseArrayLayer;
    uint32_t layerCount;
} VkImageSubresourceRange;

typedef struct VkMemoryBarrier2
{
    VkStructureType sType;
    const void *pNext;
    VkPipelineStageFlags2 srcStageMask;
    VkAccessFlags2 srcAccessMask;
    VkPipelineStageFlags2 dstStageMask;
    VkAccessFlags2 dstAccessMask;
} VkMemoryBarrier2;

typedef struct VkBufferMemoryBarrier2
{
    VkStructureType sType;
    const void *pNext;
    VkPipelineStageFlags2 srcStageMask;
    VkAccessFlags2 srcAccessMask;
    VkPipelineStageFlags2 dstStageMask;
    VkAccessFlags2 dstAccessMask;
    uint32_t srcQueueFamilyIndex;
    uint32_t dstQueueFamilyIndex;
    VkBuffer buffer;
    VkDeviceSize offset;
    VkDeviceSize size;
} VkBufferMemoryBarrier2;

typedef struct VkImageMemoryBarrier2
{
    VkStructureType sType;
    const void *pNext;
    VkPipelineStageFlags2 srcStageMask;
    VkAccessFlags2 srcAccessMask;
    VkPipelineStageFlags2 dstStageMask;
    VkAccessFlags2 dstAccessMask;
    VkImageLayout oldLayout;
    VkImageLayout newLayout;
    uint32_t srcQueueFamilyIndex;
    uint32_t dstQueueFamilyIndex;
    VkImage image;
    VkImageSubresourceRange subresourceRange;
} VkImageMemoryBarrier2;

typedef struct VkDependencyInfo
{
    VkStructureType sType;
    const void *pNext;
    VkDependencyFlags dependencyFlags;
    uint32_t memoryBarrierCount;
    const VkMemoryBarrier2 *pMemoryBarriers;
    uint32_t bufferMemoryBarrierCount;
    const VkBufferMemoryBarrier2 *pBufferMemoryBarriers;
    uint32_t imageMemoryBarrierCount;
    const VkImageMemoryBarrier2 *pImageMemoryBarriers;
} VkDependencyInfo;

typedef struct VkRenderingAttachmentInfo
{
    VkImageView imageView;
    VkImageLayout imageLayout;
    VkResolveModeFlagBits resolveMode;
    VkAttachmentStoreOp storeOp;
} VkRenderingAttachmentInfo;

typedef struct VkRenderingInfo
{
    uint32_t colorAttachmentCount;
    const VkRenderingAttachmentInfo *pColorAttachments;
    const VkRenderingAttachmentInfo *pDepthAttachment;
    const VkRenderingAttachmentInfo *pStencilAttachment;
} VkRenderingInfo;

enum
{
    VKD3D_BINDLESS_CBV_AS_SSBO = 1u << 0,
    VKD3D_RAW_VA_ROOT_DESCRIPTOR_CBV = 1u << 1,
    VKD3D_RENDERING_ACTIVE = 1u << 0,
    VKD3D_DEPTH_PLANE_OPTIMAL = 1u << 0,
    VKD3D_STENCIL_PLANE_OPTIMAL = 1u << 1,
    VKD3D_RESOURCE_COMMITTED = 1u << 0,
    VKD3D_RESOURCE_PLACED = 1u << 1,
    VKD3D_RESOURCE_RESERVED = 1u << 2,
    VKD3D_RESOURCE_EXTERNAL = 1u << 5,
    VKD3D_RESOURCE_GENERAL_LAYOUT = 1u << 9,
    VKD3D_RESOURCE_ACCELERATION_STRUCTURE = 1u << 10,
};

enum vkd3d_memory_order
{
    vkd3d_memory_order_acquire,
    vkd3d_memory_order_release,
    vkd3d_memory_order_seq_cst,
};

static inline uint32_t vkd3d_atomic_uint32_load_explicit(const uint32_t *ptr, enum vkd3d_memory_order order)
{
    (void)order;
    return *ptr;
}

static inline void vkd3d_atomic_uint32_store_explicit(uint32_t *ptr, uint32_t val, enum vkd3d_memory_order order)
{
    (void)order;
    *ptr = val;
}

static inline uint32_t vkd3d_atomic_uint32_increment(uint32_t *ptr, enum vkd3d_memory_order order)
{
    (void)order;
    return ++(*ptr);
}

static inline uint32_t vkd3d_atomic_uint32_decrement(uint32_t *ptr, enum vkd3d_memory_order order)
{
    (void)order;
    assert(*ptr > 0);
    return --(*ptr);
}

#define MAX_BATCHED_IMAGE_BARRIERS 32
#define MAX_BATCHED_BUFFER_BARRIERS 256
#define MAX_BATCHED_MEMORY_BARRIERS 4

struct recorded_barrier_call
{
    VkCommandBuffer cmd;
    VkDependencyFlags flags;
    uint32_t mem_count;
    VkMemoryBarrier2 mem[8];
    uint32_t buf_count;
    VkBufferMemoryBarrier2 buf[MAX_BATCHED_BUFFER_BARRIERS];
    uint32_t img_count;
    VkImageMemoryBarrier2 img[32];
};

static struct recorded_barrier_call g_calls[16];
static uint32_t g_call_count;

static void reset_recorded_calls(void)
{
    memset(g_calls, 0, sizeof(g_calls));
    g_call_count = 0;
}

static void mock_vkCmdPipelineBarrier2(VkCommandBuffer cmd, const VkDependencyInfo *dep)
{
    assert(g_call_count < ARRAY_SIZE(g_calls));
    struct recorded_barrier_call *c = &g_calls[g_call_count++];
    c->cmd = cmd;
    c->flags = dep->dependencyFlags;
    c->mem_count = dep->memoryBarrierCount;
    assert(c->mem_count <= ARRAY_SIZE(c->mem));
    if (c->mem_count)
        memcpy(c->mem, dep->pMemoryBarriers, c->mem_count * sizeof(VkMemoryBarrier2));
    c->buf_count = dep->bufferMemoryBarrierCount;
    assert(c->buf_count <= ARRAY_SIZE(c->buf));
    if (c->buf_count)
        memcpy(c->buf, dep->pBufferMemoryBarriers, c->buf_count * sizeof(VkBufferMemoryBarrier2));
    c->img_count = dep->imageMemoryBarrierCount;
    assert(c->img_count <= ARRAY_SIZE(c->img));
    if (c->img_count)
        memcpy(c->img, dep->pImageMemoryBarriers, c->img_count * sizeof(VkImageMemoryBarrier2));
}

struct vkd3d_vk_device_procs
{
    void (*vkCmdPipelineBarrier2)(VkCommandBuffer, const VkDependencyInfo *);
};

struct d3d12_device
{
    struct vkd3d_vk_device_procs vk_procs;
    struct
    {
        struct { VkBool32 deviceGeneratedCommands; } device_generated_commands_features;
        struct { VkBool32 rayTracingPipeline; } ray_tracing_pipeline_features;
        struct { VkBool32 rayTracingMaintenance1; } ray_tracing_maintenance1_features;
        struct { VkBool32 rayQuery; } ray_query_features;
        struct { VkBool32 attachmentFragmentShadingRate; } fragment_shading_rate_features;
    } device_info;
    struct
    {
        bool EXT_transform_feedback;
    } vk_info;
    struct
    {
        uint32_t flags;
    } bindless_state;
    struct
    {
        bool tiler_renderpass_barriers;
    } workarounds;
    bool supports_rt_tier_1_0;
    bool supports_unified_layouts;
    bool prefers_render_pass_resolves;
    uint32_t device_has_dgc_templates;
    uint32_t device_uses_indirect_compute_patch;
    uint32_t device_has_rt_pipelines;
    uint32_t device_has_rtas;
    uint32_t device_has_stream_output;
    uint32_t live_omitted_dgc_preprocess_cls;
    uint32_t live_omitted_indirect_compute_patch_cls;
    uint32_t live_omitted_rt_pipeline_cls;
    uint32_t live_omitted_rtas_cls;
    uint32_t live_omitted_stream_output_cls;
};

struct vkd3d_format
{
    VkImageAspectFlags vk_aspect_mask;
};

enum
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_SAMPLER_FEEDBACK_MIN_MIP_OPAQUE = 189,
    DXGI_FORMAT_SAMPLER_FEEDBACK_MIP_REGION_USED_OPAQUE = 190,
};

typedef struct D3D12_RESOURCE_DESC1
{
    D3D12_RESOURCE_DIMENSION Dimension;
    uint64_t Width;
    uint16_t DepthOrArraySize;
    uint16_t MipLevels;
    uint32_t Format;
    uint32_t Flags;
} D3D12_RESOURCE_DESC1;

static inline bool d3d12_resource_desc_is_sampler_feedback(const D3D12_RESOURCE_DESC1 *desc)
{
    return desc->Format == DXGI_FORMAT_SAMPLER_FEEDBACK_MIN_MIP_OPAQUE ||
            desc->Format == DXGI_FORMAT_SAMPLER_FEEDBACK_MIP_REGION_USED_OPAQUE;
}

struct d3d12_resource
{
    uint32_t buffer_binding_pending;
    D3D12_RESOURCE_DESC1 desc;
    struct
    {
        VkBuffer vk_buffer;
        VkImage vk_image;
    } res;
    struct
    {
        struct
        {
            VkDeviceMemory vk_memory;
        } device_allocation;
        struct
        {
            VkDeviceSize size;
        } resource;
        VkDeviceSize offset;
    } mem;
    const struct vkd3d_format *format;
    VkImageLayout common_layout;
    VkImageView vrs_view;
    uint32_t flags;
    VkImageLayout mock_dsv_layout;
};

struct vkd3d_view
{
    const struct vkd3d_format *format;
    VkImageSubresourceRange subresource_range;
};

struct d3d12_command_list_clear_uav_tracking
{
    unsigned int num_pending_clears;
    bool has_clear_command;
    bool has_shader_command;
    bool has_global_barrier;
    bool has_visible_clear_stage;
};

#define VKD3D_BARRIER_CHAIN_SCOPE_BUFFER (1u << 0)
#define VKD3D_BARRIER_CHAIN_SCOPE_IMAGE  (1u << 1)
#define VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL \
        (VKD3D_BARRIER_CHAIN_SCOPE_BUFFER | VKD3D_BARRIER_CHAIN_SCOPE_IMAGE)
#define VKD3D_MAX_BARRIER_CHAIN_TARGETS 64
#define VKD3D_MAX_PENDING_TILER_SYNC_IMAGES 16

struct d3d12_pending_tiler_sync_image
{
    VkImage vk_image;
    VkDeviceMemory vk_memory;
    VkDeviceSize mem_offset;
    VkDeviceSize mem_size;
    VkPipelineStageFlags2 stages;
    VkImageAspectFlags aspects;
    bool single_subresource;
    bool is_placed;
};

struct d3d12_barrier_chain_target
{
    VkPipelineStageFlags2 dst_stages;
    uint64_t handle;
    uint8_t scope_mask;
    bool uav_compatible;
};

struct d3d12_command_list_sequence
{
    VkCommandBuffer vk_command_buffer;
    VkPipelineStageFlags2 uav_active_stages;
    VkPipelineStageFlags2 srv_active_stages;
    VkPipelineStageFlags2 srv_compute_chained_stages;
    VkPipelineStageFlags2 shader_active_stages;
    VkPipelineStageFlags2 shader_compute_chained_stages;
    VkPipelineStageFlags2 rtas_trace_active_stages;
    VkPipelineStageFlags2 pending_uav_dst_stages;
    VkPipelineStageFlags2 pending_uav_dst_unemitted_stages;
    VkAccessFlags2 pending_uav_src_access;
    VkAccessFlags2 pending_uav_dst_access;
    VkAccessFlags2 pending_uav_dst_rtas_src_access;
    VkAccessFlags2 pending_uav_dst_rtas_access;
    VkPipelineStageFlags2 pending_rtas_war_src_stages;
    struct d3d12_pending_tiler_sync_image pending_tiler_sync_images[VKD3D_MAX_PENDING_TILER_SYNC_IMAGES];
    uint32_t pending_tiler_sync_image_count;
    VkPipelineStageFlags2 pending_tiler_sync_global_stages;
    struct d3d12_barrier_chain_target barrier_chains[VKD3D_MAX_BARRIER_CHAIN_TARGETS];
    VkPipelineStageFlags2 barrier_chain_overflow_stages[2];
    VkPipelineStageFlags2 barrier_chain_overflow_uav_stages[2];
    uint32_t barrier_chain_count;
    bool omitted_dgc_preprocess;
    bool omitted_indirect_compute_patch;
    bool omitted_rt_pipeline_stage;
    bool omitted_rtas_stage;
    bool omitted_stream_output_stage;
    bool synced_deferred_dgc_preprocess;
    bool synced_deferred_indirect_compute_patch;
    bool synced_deferred_rt_pipeline;
    bool synced_deferred_rtas;
    bool synced_deferred_stream_output;
    bool executed_indirect_compute_patch;
    bool executed_rt_pipeline;
    bool executed_rtas;
    bool executed_stream_output;
    struct d3d12_command_list_clear_uav_tracking clear_uav;
};

struct d3d12_command_list
{
    struct d3d12_device *device;
    D3D12_COMMAND_LIST_TYPE type;
    VkQueueFlags vk_queue_flags;
    VkImageLayout dsv_layout;
    struct d3d12_command_list_sequence cmd;
    struct
    {
        uint32_t state_flags;
    } rendering_info;
};

struct d3d12_command_list_barrier_batch
{
    VkImageMemoryBarrier2 vk_image_barriers[MAX_BATCHED_IMAGE_BARRIERS];
    VkBufferMemoryBarrier2 vk_buffer_barriers[MAX_BATCHED_BUFFER_BARRIERS];
    VkMemoryBarrier2 vk_memory_barriers[MAX_BATCHED_MEMORY_BARRIERS];
    VkPipelineStageFlags2 cleared_uav_stages;
    VkPipelineStageFlags2 cleared_srv_stages;
    VkPipelineStageFlags2 cleared_shader_stages;
    VkPipelineStageFlags2 flushed_empty_dst_src_stages;
    VkAccessFlags2 flushed_empty_dst_src_access;
    VkPipelineStageFlags2 deferred_uav_flush_dst;
    uint32_t image_barrier_count;
    uint32_t buffer_barrier_count;
    uint32_t memory_barrier_count;
};

static inline bool d3d12_resource_is_buffer(const struct d3d12_resource *resource)
{
    return resource->desc.Dimension == D3D12_RESOURCE_DIMENSION_BUFFER;
}

static inline bool d3d12_resource_is_texture(const struct d3d12_resource *resource)
{
    return resource->desc.Dimension != D3D12_RESOURCE_DIMENSION_BUFFER;
}

static inline bool d3d12_resource_is_acceleration_structure(const struct d3d12_resource *resource)
{
    return !!(resource->flags & VKD3D_RESOURCE_ACCELERATION_STRUCTURE);
}

static inline unsigned int d3d12_resource_get_sub_resource_count(const struct d3d12_resource *resource)
{
    unsigned int layers = resource->desc.Dimension == D3D12_RESOURCE_DIMENSION_TEXTURE3D
            ? 1u : (resource->desc.DepthOrArraySize ? resource->desc.DepthOrArraySize : 1u);
    unsigned int mips = resource->desc.MipLevels ? resource->desc.MipLevels : 1u;
    unsigned int planes = 0;
    VkImageAspectFlags aspects = resource->format ? resource->format->vk_aspect_mask : VK_IMAGE_ASPECT_COLOR_BIT;

    while (aspects)
    {
        aspects &= aspects - 1;
        planes++;
    }
    return layers * mips * (planes ? planes : 1u);
}

static inline bool d3d12_device_supports_ray_tracing_tier_1_0(const struct d3d12_device *device)
{
    return device->supports_rt_tier_1_0;
}

static inline bool d3d12_device_supports_unified_layouts(const struct d3d12_device *device)
{
    return device->supports_unified_layouts;
}

static inline bool d3d12_device_prefers_render_pass_resolves(const struct d3d12_device *device)
{
    return device->prefers_render_pass_resolves;
}

static inline VkImageLayout d3d12_resource_pick_layout(const struct d3d12_resource *resource, VkImageLayout optimal)
{
    return resource->common_layout == VK_IMAGE_LAYOUT_GENERAL ? VK_IMAGE_LAYOUT_GENERAL : optimal;
}

static inline VkImageLayout d3d12_command_list_get_depth_stencil_resource_layout(
        const struct d3d12_command_list *list, const struct d3d12_resource *resource, uint32_t *mask)
{
    (void)list;
    if (mask)
        *mask = 0;
    return resource->mock_dsv_layout ? resource->mock_dsv_layout : VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
}

static inline VkImageLayout dsv_plane_optimal_mask_to_layout(uint32_t mask, VkImageAspectFlags aspect_mask)
{
    (void)aspect_mask;
    if (mask == (VKD3D_DEPTH_PLANE_OPTIMAL | VKD3D_STENCIL_PLANE_OPTIMAL))
        return VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    if (mask == VKD3D_DEPTH_PLANE_OPTIMAL)
        return VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL;
    if (mask == VKD3D_STENCIL_PLANE_OPTIMAL)
        return VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL;
    return VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
}

static inline VkImageSubresourceRange vk_subresource_range_from_view(const struct vkd3d_view *view)
{
    return view->subresource_range;
}

static void d3d12_command_list_check_end_of_command_list_cleanup(struct d3d12_command_list *list)
{
    (void)list;
}

static void d3d12_command_list_check_render_pass_validation(struct d3d12_command_list *list, void *p, bool b)
{
    (void)list;
    (void)p;
    (void)b;
}

static void d3d12_command_list_debug_mark_label(struct d3d12_command_list *list, const char *s,
        float r, float g, float b, float a)
{
    (void)list;
    (void)s;
    (void)r;
    (void)g;
    (void)b;
    (void)a;
}

static void d3d12_command_list_discard_attachment(struct d3d12_command_list *list,
        struct d3d12_resource *resource, const VkImageSubresourceRange *subresources)
{
    (void)list;
    (void)resource;
    (void)subresources;
}

/* Forward declarations matching command.c ordering */
VkPipelineStageFlags2 vk_command_list_queue_shader_stages(struct d3d12_command_list *list, VkQueueFlags vk_queue_flags);
static VkAccessFlags2 vk_access_flags_strip_reads(VkAccessFlags2 access);
static void d3d12_command_list_barrier_batch_add_layout_transition(
        struct d3d12_command_list *list,
        struct d3d12_command_list_barrier_batch *batch,
        const VkImageMemoryBarrier2 *image_barrier);
static void d3d12_command_list_barrier_batch_add_global_transition(
        struct d3d12_command_list *list,
        struct d3d12_command_list_barrier_batch *batch,
        VkPipelineStageFlags2 srcStageMask, VkAccessFlags2 srcAccessMask,
        VkPipelineStageFlags2 dstStageMask, VkAccessFlags2 dstAccessMask);

#include "functions.h"

static struct d3d12_device make_full_device(void)
{
    struct d3d12_device dev;
    memset(&dev, 0, sizeof(dev));
    dev.vk_procs.vkCmdPipelineBarrier2 = mock_vkCmdPipelineBarrier2;
    dev.device_info.device_generated_commands_features.deviceGeneratedCommands = VK_TRUE;
    dev.device_info.ray_tracing_pipeline_features.rayTracingPipeline = VK_TRUE;
    dev.device_info.ray_tracing_maintenance1_features.rayTracingMaintenance1 = VK_TRUE;
    dev.device_info.ray_query_features.rayQuery = VK_TRUE;
    dev.device_info.fragment_shading_rate_features.attachmentFragmentShadingRate = VK_TRUE;
    dev.vk_info.EXT_transform_feedback = true;
    dev.supports_rt_tier_1_0 = true;
    dev.supports_unified_layouts = true;
    dev.workarounds.tiler_renderpass_barriers = true;
    return dev;
}

static struct d3d12_command_list make_cl(struct d3d12_device *dev, D3D12_COMMAND_LIST_TYPE type,
        VkQueueFlags qflags, VkCommandBuffer cmd)
{
    struct d3d12_command_list cl;
    memset(&cl, 0, sizeof(cl));
    cl.device = dev;
    cl.type = type;
    cl.vk_queue_flags = qflags;
    cl.cmd.vk_command_buffer = cmd;
    return cl;
}

static void test_lazy_feature_gating(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl1 = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x1001);
    struct d3d12_command_list cl2 = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x1002);
    struct d3d12_command_list cl_gfx = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT, 0x1003);
    VkPipelineStageFlags2 stages;

    /* Before any DGC/RT/RTAS/SO object exists, all 4 stages are lazily omitted and refcounted. */
    assert(!d3d12_command_list_uses_dgc_preprocess(&cl1));
    assert(!d3d12_command_list_uses_dgc_preprocess(&cl1)); /* idempotent on same CL */
    assert(dev.live_omitted_dgc_preprocess_cls == 1);
    assert(!d3d12_command_list_uses_dgc_preprocess(&cl2));
    assert(dev.live_omitted_dgc_preprocess_cls == 2);

    stages = vk_command_list_queue_shader_stages(&cl1, cl1.vk_queue_flags);
    assert(stages == (VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(!(stages & VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR));
    assert(dev.live_omitted_rt_pipeline_cls == 1);

    /* Graphics-only queue never marks RT omission. */
    stages = vk_command_list_queue_shader_stages(&cl_gfx, cl_gfx.vk_queue_flags);
    assert(stages == (VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT));
    assert(dev.live_omitted_rt_pipeline_cls == 1);

    stages = vk_command_list_all_uav_stages(&cl1);
    assert(!(stages & VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR));
    assert(!(stages & VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR));
    assert(dev.live_omitted_rtas_cls == 1);

    assert(!d3d12_command_list_uses_stream_output(&cl1));
    assert(dev.live_omitted_stream_output_cls == 1);

    /* Cross-CL sync on cl2 sees live_omitted_*_cls > 0 and emits one-shot VUID-clean barriers. */
    reset_recorded_calls();
    d3d12_command_list_sync_deferred_dgc_preprocess_cmd(&cl2, cl2.cmd.vk_command_buffer);
    assert(g_call_count == 1);
    assert(g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_EXT);
    assert(g_calls[0].mem[0].dstAccessMask == VK_ACCESS_2_COMMAND_PREPROCESS_READ_BIT_EXT);
    /* Second call on same CL is a no-op. */
    d3d12_command_list_sync_deferred_dgc_preprocess_cmd(&cl2, cl2.cmd.vk_command_buffer);
    assert(g_call_count == 1);

    reset_recorded_calls();
    d3d12_command_list_sync_deferred_rt_pipeline(&cl2);
    assert(dev.device_has_rt_pipelines == 1);
    assert(g_call_count == 1);
    assert(g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR);
    d3d12_command_list_sync_deferred_rt_pipeline(&cl2);
    assert(g_call_count == 1);

    /* RTAS sync splits AS_BUILD (with SHADER_READ) and AS_COPY (without SHADER_READ, VUID-03909). */
    reset_recorded_calls();
    d3d12_command_list_sync_deferred_rtas(&cl2);
    assert(dev.device_has_rtas == 1);
    assert(g_call_count == 1);
    assert(g_calls[0].mem_count == 2);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
    assert(g_calls[0].mem[0].dstAccessMask == (VK_ACCESS_2_SHADER_READ_BIT |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR | VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR));
    assert(g_calls[0].mem[1].dstStageMask == VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR);
    assert(g_calls[0].mem[1].dstAccessMask == (VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR));
    assert(!(g_calls[0].mem[1].dstAccessMask & VK_ACCESS_2_SHADER_READ_BIT));

    reset_recorded_calls();
    d3d12_command_list_sync_deferred_stream_output(&cl2);
    assert(dev.device_has_stream_output == 1);
    assert(g_call_count == 1);
    assert(g_calls[0].mem_count == 2);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_TRANSFORM_FEEDBACK_BIT_EXT);
    assert(g_calls[0].mem[1].dstStageMask == VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);

    /* Once pre-toggle CLs release, live_omitted_*_cls drops to 0 and fresh CLs emit 0 sync overhead. */
    d3d12_command_list_release_omitted_feature_stages(&cl1);
    d3d12_command_list_release_omitted_feature_stages(&cl2);
    assert(dev.live_omitted_dgc_preprocess_cls == 0);
    assert(dev.live_omitted_rt_pipeline_cls == 0);
    assert(dev.live_omitted_rtas_cls == 0);
    assert(dev.live_omitted_stream_output_cls == 0);

    dev.device_has_dgc_templates = 1;
    struct d3d12_command_list cl3 = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x1004);
    assert(d3d12_command_list_uses_dgc_preprocess(&cl3));
    assert(d3d12_command_list_uses_rt_pipelines(&cl3));
    assert(d3d12_command_list_uses_rtas(&cl3));
    assert(d3d12_command_list_uses_stream_output(&cl3));
    stages = vk_command_list_queue_shader_stages(&cl3, cl3.vk_queue_flags);
    assert(stages & VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR);
    stages = vk_command_list_all_uav_stages(&cl3);
    assert(stages & VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
    assert(stages & VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR);

    reset_recorded_calls();
    d3d12_command_list_sync_deferred_dgc_preprocess_cmd(&cl3, cl3.cmd.vk_command_buffer);
    d3d12_command_list_sync_deferred_rt_pipeline(&cl3);
    d3d12_command_list_sync_deferred_rtas(&cl3);
    d3d12_command_list_sync_deferred_stream_output(&cl3);
    assert(g_call_count == 0);
}

static void test_buffer_barrier_batching_and_chaining(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x2001);
    struct d3d12_command_list_barrier_batch batch;
    struct d3d12_resource committed_buf, placed_a, placed_b, placed_overlap, tex, null_buf;
    uint32_t i;

    memset(&committed_buf, 0, sizeof(committed_buf));
    committed_buf.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    committed_buf.desc.Width = 4096;
    committed_buf.res.vk_buffer = 0xAA01;
    committed_buf.mem.offset = 0;

    memset(&placed_a, 0, sizeof(placed_a));
    placed_a.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    placed_a.desc.Width = 1024;
    placed_a.res.vk_buffer = 0xBB01;
    placed_a.mem.offset = 4096;

    memset(&placed_b, 0, sizeof(placed_b));
    placed_b.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    placed_b.desc.Width = 1024;
    placed_b.res.vk_buffer = 0xBB01;
    placed_b.mem.offset = 5120; /* adjacent, non-overlapping on same heap VkBuffer */

    memset(&placed_overlap, 0, sizeof(placed_overlap));
    placed_overlap.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    placed_overlap.desc.Width = 1024;
    placed_overlap.res.vk_buffer = 0xBB01;
    placed_overlap.mem.offset = 4608; /* overlaps placed_a [4096, 5120) */

    memset(&tex, 0, sizeof(tex));
    tex.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    tex.desc.Width = 256;

    memset(&null_buf, 0, sizeof(null_buf));
    null_buf.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    null_buf.desc.Width = 1024;
    null_buf.res.vk_buffer = VK_NULL_HANDLE;

    /* Basic committed + placed subrange + clamping + read stripping. */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &committed_buf,
            0, VK_WHOLE_SIZE,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
            VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
            VK_ACCESS_2_SHADER_READ_BIT));
    assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &placed_a,
            0, VK_WHOLE_SIZE,
            VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &placed_b,
            256, 2048, /* clamped to remaining 768 bytes */
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT, VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT));
    d3d12_command_list_barrier_batch_end(&cl, &batch);

    assert(g_call_count == 1);
    assert(g_calls[0].mem_count == 0);
    assert(g_calls[0].buf_count == 3);
    assert(g_calls[0].buf[0].buffer == 0xAA01 && g_calls[0].buf[0].offset == 0 && g_calls[0].buf[0].size == 4096);
    assert(g_calls[0].buf[0].srcAccessMask == VK_ACCESS_2_SHADER_WRITE_BIT);
    assert(g_calls[0].buf[1].buffer == 0xBB01 && g_calls[0].buf[1].offset == 4096 && g_calls[0].buf[1].size == 1024);
    assert(g_calls[0].buf[2].buffer == 0xBB01 && g_calls[0].buf[2].offset == 5376 && g_calls[0].buf[2].size == 768);
    /* Non-overlapping placed_b must NOT chain from placed_a! */
    assert(!(g_calls[0].buf[2].srcStageMask & VK_PIPELINE_STAGE_2_COPY_BIT));
    assert(!(g_calls[0].buf[2].srcAccessMask & VK_ACCESS_2_TRANSFER_WRITE_BIT));

    /* Bidirectional chaining: Memory -> Buffer, overlapping Buffer -> Buffer, Buffer -> Memory. */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT);
    assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &placed_a,
            0, VK_WHOLE_SIZE,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &placed_overlap,
            0, VK_WHOLE_SIZE,
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, 0,
            VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_READ_BIT));
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COPY_BIT, 0,
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT);
    d3d12_command_list_barrier_batch_end(&cl, &batch);

    assert(g_call_count == 1);
    assert(g_calls[0].buf_count == 2);
    /* placed_a chained from global COPY -> COMPUTE. */
    assert(g_calls[0].buf[0].srcStageMask == (VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_COPY_BIT));
    assert(g_calls[0].buf[0].srcAccessMask == (VK_ACCESS_2_SHADER_WRITE_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT));
    assert(g_calls[0].buf[0].dstAccessMask == (VK_ACCESS_2_SHADER_SAMPLED_READ_BIT |
            VK_ACCESS_2_SHADER_STORAGE_READ_BIT));
    /* placed_overlap overlapped placed_a and chained via graphics pipeline (PRE_RAST -> FRAG). */
    assert(g_calls[0].buf[1].srcStageMask & VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(g_calls[0].buf[1].srcStageMask & VK_PIPELINE_STAGE_2_COPY_BIT);
    assert(g_calls[0].buf[1].srcAccessMask & VK_ACCESS_2_SHADER_WRITE_BIT);
    /* Final global barrier chained from placed_overlap's COPY dst. */
    assert(g_calls[0].mem_count == 2);
    assert(g_calls[0].mem[1].srcStageMask & VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(g_calls[0].mem[1].srcAccessMask & VK_ACCESS_2_SHADER_WRITE_BIT);

    /* Coalescing on identical (buffer, offset, size). */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &committed_buf,
            0, 1024,
            VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &committed_buf,
            0, 1024,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].buf_count == 1 && g_calls[0].mem_count == 0);
    assert(g_calls[0].buf[0].srcStageMask == (VK_PIPELINE_STAGE_2_COPY_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));

    /* A deferred placement has no usable direct binding until publication. */
    d3d12_command_list_barrier_batch_init(&batch);
    placed_a.buffer_binding_pending = 1;
    assert(!d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &placed_a, 0, VK_WHOLE_SIZE,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(!batch.buffer_barrier_count && batch.memory_barrier_count == 1);
    placed_a.buffer_binding_pending = 0;

    /* Fallbacks to global memory barrier on invalid/image-only/chaining-image-access/overflow. */
    d3d12_command_list_barrier_batch_init(&batch);
    assert(!d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, NULL, 0, VK_WHOLE_SIZE,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(!d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &tex, 0, VK_WHOLE_SIZE,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(!d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &null_buf, 0, VK_WHOLE_SIZE,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(!d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &committed_buf, 4096, 64,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(!d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &committed_buf, 0, 0,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(!d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &committed_buf, 0, VK_WHOLE_SIZE,
            VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(batch.buffer_barrier_count == 0 && batch.memory_barrier_count > 0);

    /* Inherited image-only write access via chaining falls back to global. */
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT);
    assert(!d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &committed_buf, 0, VK_WHOLE_SIZE,
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(batch.buffer_barrier_count == 0 && batch.memory_barrier_count == 2);

    /* Overflow past MAX_BATCHED_BUFFER_BARRIERS distinct buffer barriers flushes
     * the full chunk as VkBufferMemoryBarrier2 rather than promoting to a global
     * VkMemoryBarrier2. */
    {
        struct d3d12_resource large_buf;

        memset(&large_buf, 0, sizeof(large_buf));
        large_buf.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
        large_buf.desc.Width = (MAX_BATCHED_BUFFER_BARRIERS + 16) * 64ULL;
        large_buf.res.vk_buffer = 0xCC01;

        reset_recorded_calls();
        d3d12_command_list_barrier_batch_init(&batch);
        for (i = 0; i < MAX_BATCHED_BUFFER_BARRIERS + 5; i++)
        {
            assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &large_buf,
                    i * 64ULL, 64,
                    VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
                    VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
        }
        d3d12_command_list_barrier_batch_end(&cl, &batch);
        assert(g_call_count == 2);
        assert(g_calls[0].buf_count == MAX_BATCHED_BUFFER_BARRIERS);
        assert(g_calls[0].mem_count == 0);
        assert(g_calls[0].buf[0].offset == 0 && g_calls[0].buf[0].size == 64);
        assert(g_calls[0].buf[MAX_BATCHED_BUFFER_BARRIERS - 1].offset ==
                (MAX_BATCHED_BUFFER_BARRIERS - 1) * 64ULL);
        assert(g_calls[1].buf_count == 5);
        assert(g_calls[1].mem_count == 0);
        assert(g_calls[1].buf[0].offset == MAX_BATCHED_BUFFER_BARRIERS * 64ULL);
        assert(g_calls[1].buf[4].offset == (MAX_BATCHED_BUFFER_BARRIERS + 4) * 64ULL);

        /* An empty-dst barrier flushed before overflow must still chain into
         * subsequent empty-src buffer and global barriers in the next chunk. */
        reset_recorded_calls();
        d3d12_command_list_barrier_batch_init(&batch);
        assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &large_buf,
                0, 64,
                VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT,
                0, 0));
        d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
                VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
                0, 0);
        for (i = 1; i < MAX_BATCHED_BUFFER_BARRIERS; i++)
        {
            assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &large_buf,
                    i * 64ULL, 64,
                    VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
                    VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
        }
        /* Overflow into chunk 2 with a regular buffer barrier, then verify subsequent
         * empty-src buffer and global barriers in chunk 2 chain from chunk 1's empty-dst sources. */
        assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &large_buf,
                MAX_BATCHED_BUFFER_BARRIERS * 64ULL, 64,
                VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
                VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
        assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch, &large_buf,
                0, 64,
                0, 0,
                VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
        d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
                0, 0,
                VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT);
        d3d12_command_list_barrier_batch_end(&cl, &batch);
        assert(g_call_count == 2);
        assert(g_calls[0].buf_count == MAX_BATCHED_BUFFER_BARRIERS);
        assert(g_calls[0].mem_count == 1);
        assert(g_calls[1].buf_count == 2);
        assert(g_calls[1].buf[1].offset == 0 && g_calls[1].buf[1].size == 64);
        assert(g_calls[1].buf[1].srcStageMask ==
                (VK_PIPELINE_STAGE_2_COPY_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
        assert(g_calls[1].buf[1].srcAccessMask ==
                (VK_ACCESS_2_TRANSFER_WRITE_BIT | VK_ACCESS_2_SHADER_WRITE_BIT));
        assert(g_calls[1].mem_count == 1);
        assert(g_calls[1].mem[0].srcStageMask ==
                (VK_PIPELINE_STAGE_2_COPY_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
        assert(g_calls[1].mem[0].srcAccessMask ==
                (VK_ACCESS_2_TRANSFER_WRITE_BIT | VK_ACCESS_2_SHADER_WRITE_BIT));
    }
}

static void test_shader_read_barrier_scopes(void)
{
    const VkPipelineStageFlags2 graphics = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    const VkAccessFlags2 views = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_READ_BIT;
    const VkAccessFlags2 uav = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    const struct
    {
        VkPipelineStageFlags2 stages;
        VkAccessFlags2 access;
    }
    unchanged[] =
    {
        {VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, uav},
        {graphics, VK_ACCESS_2_UNIFORM_READ_BIT},
        {graphics, VK_ACCESS_2_UNIFORM_READ_BIT | uav},
        {graphics, VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT},
        {graphics | VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT, uav},
        {graphics | VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT, uav},
        {graphics | VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, VK_ACCESS_2_SHADER_READ_BIT},
        {graphics | VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_EXT, VK_ACCESS_2_SHADER_READ_BIT},
        {graphics | VK_PIPELINE_STAGE_2_TRANSFORM_FEEDBACK_BIT_EXT, VK_ACCESS_2_SHADER_READ_BIT},
        {graphics | VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_SHADER_READ_BIT},
        {graphics | VK_PIPELINE_STAGE_2_COPY_BIT | VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT |
                VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT | VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT,
         VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_UNIFORM_READ_BIT | VK_ACCESS_2_TRANSFER_READ_BIT |
                VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT | VK_ACCESS_2_INDEX_READ_BIT |
                VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT},
    };
    const struct
    {
        VkPipelineStageFlags2 stages;
        VkAccessFlags2 access;
        VkAccessFlags2 expected;
    }
    mixed_narrowed[] =
    {
        {graphics | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_COPY_BIT,
         VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_TRANSFER_READ_BIT,
         views | VK_ACCESS_2_TRANSFER_READ_BIT},
        {graphics | VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
         VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT |
                VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
         views | VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT},
        {graphics | VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT,
         VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT,
         views | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT},
        {graphics | VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT |
                VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT,
         VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_INDEX_READ_BIT |
                VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT | VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT,
         views | VK_ACCESS_2_INDEX_READ_BIT | VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT |
                VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT},
        {graphics | VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT,
         VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_CONDITIONAL_RENDERING_READ_BIT_EXT,
         views | VK_ACCESS_2_CONDITIONAL_RENDERING_READ_BIT_EXT},
    };
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT, 0x2002);
    struct d3d12_command_list_barrier_batch batch;
    unsigned int i;

    /* A COPY -> SRV dependency merged across shader stages still needs both
     * sampled texel buffers and storage buffer reads, but no constant buffers. */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT,
            graphics, VK_ACCESS_2_SHADER_READ_BIT);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcAccessMask == VK_ACCESS_2_TRANSFER_WRITE_BIT);
    assert(g_calls[0].mem[0].dstStageMask == (graphics | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(g_calls[0].mem[0].dstAccessMask == views);

    /* Narrow the graphics half of a deferred UAV dependency without losing
     * visibility for a later ray dispatch or the write-after-write scope. */
    cl.cmd.pending_uav_dst_stages = graphics | VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR;
    cl.cmd.pending_uav_src_access = VK_ACCESS_2_SHADER_WRITE_BIT;
    cl.cmd.pending_uav_dst_access = uav;
    reset_recorded_calls();
    d3d12_command_list_flush_pending_uav_dst_barrier(&cl, graphics);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcAccessMask == VK_ACCESS_2_SHADER_WRITE_BIT);
    assert(g_calls[0].mem[0].dstStageMask == graphics);
    assert(g_calls[0].mem[0].dstAccessMask == (views | VK_ACCESS_2_SHADER_WRITE_BIT));
    assert(cl.cmd.pending_uav_dst_access == uav);
    d3d12_command_list_flush_pending_uav_dst_barrier(&cl, ~0ULL);
    assert(g_call_count == 2 && g_calls[1].mem_count == 1);
    assert(g_calls[1].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR);
    assert(g_calls[1].mem[0].dstAccessMask == uav);

    /* The same producer can also be merged with a shader table consumer. */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            graphics, VK_ACCESS_2_SHADER_READ_BIT);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR, VK_ACCESS_2_SHADER_READ_BIT);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == (graphics | VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR));
    assert(g_calls[0].mem[0].dstAccessMask == VK_ACCESS_2_SHADER_READ_BIT);

    for (i = 0; i < ARRAY_SIZE(unchanged); ++i)
    {
        reset_recorded_calls();
        d3d12_command_list_barrier_batch_init(&batch);
        d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
                VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
                unchanged[i].stages, unchanged[i].access);
        d3d12_command_list_barrier_batch_end(&cl, &batch);
        assert(g_call_count == 1 && g_calls[0].mem_count == 1);
        assert(g_calls[0].mem[0].dstStageMask == unchanged[i].stages);
        assert(g_calls[0].mem[0].dstAccessMask == unchanged[i].access);
    }

    for (i = 0; i < ARRAY_SIZE(mixed_narrowed); ++i)
    {
        reset_recorded_calls();
        d3d12_command_list_barrier_batch_init(&batch);
        d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
                VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
                mixed_narrowed[i].stages, mixed_narrowed[i].access);
        d3d12_command_list_barrier_batch_end(&cl, &batch);
        assert(g_call_count == 1 && g_calls[0].mem_count == 1);
        assert(g_calls[0].mem[0].dstStageMask == mixed_narrowed[i].stages);
        assert(g_calls[0].mem[0].dstAccessMask == mixed_narrowed[i].expected);
    }
}

static void test_legacy_resource_state_filtering(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x3001);
    struct d3d12_resource tex, buf;
    VkPipelineStageFlags2 stages;
    VkAccessFlags2 access;

    memset(&tex, 0, sizeof(tex));
    tex.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    tex.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

    memset(&buf, 0, sizeof(buf));
    buf.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    buf.desc.Width = 4096;

    /* GENERIC_READ on texture strips all buffer-only stages & accesses (including COMMAND_PREPROCESS & DRAW_INDIRECT). */
    stages = 0;
    access = 0;
    vk_access_and_stage_flags_from_d3d12_resource_state(&cl, &tex,
            D3D12_RESOURCE_STATE_GENERIC_READ, cl.vk_queue_flags, &stages, &access);
    assert(stages == (VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT |
            VK_PIPELINE_STAGE_2_COPY_BIT));
    assert(access == (VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_TRANSFER_READ_BIT));

    /* GENERIC_READ on buffer keeps VB/IB/DRAW_INDIRECT but lazily omits COMMAND_PREPROCESS/RT/AS_BUILD. */
    stages = 0;
    access = 0;
    vk_access_and_stage_flags_from_d3d12_resource_state(&cl, &buf,
            D3D12_RESOURCE_STATE_GENERIC_READ, cl.vk_queue_flags, &stages, &access);
    assert(stages & VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT);
    assert(stages & VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT);
    assert(stages & VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);
    assert(!(stages & VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_EXT));
    assert(!(stages & VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR));
    assert(!(stages & VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR));
    assert(!(access & VK_ACCESS_2_COMMAND_PREPROCESS_READ_BIT_EXT));

    /* Texture-only states on a buffer emit nothing. */
    stages = 0;
    access = 0;
    vk_access_and_stage_flags_from_d3d12_resource_state(&cl, &buf,
            D3D12_RESOURCE_STATE_RENDER_TARGET | D3D12_RESOURCE_STATE_DEPTH_WRITE |
            D3D12_RESOURCE_STATE_RESOLVE_DEST | D3D12_RESOURCE_STATE_SHADING_RATE_SOURCE,
            cl.vk_queue_flags, &stages, &access);
    assert(stages == 0 && access == 0);

    /* NULL resource with COPY_DEST and DEPTH_WRITE never dereferences NULL. */
    stages = 0;
    access = 0;
    vk_access_and_stage_flags_from_d3d12_resource_state(&cl, NULL,
            D3D12_RESOURCE_STATE_COPY_DEST | D3D12_RESOURCE_STATE_DEPTH_WRITE,
            cl.vk_queue_flags, &stages, &access);
    assert(stages & VK_PIPELINE_STAGE_2_COPY_BIT);
    assert(stages & VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT);
    assert(access & VK_ACCESS_2_TRANSFER_WRITE_BIT);
    assert(access & VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT);

    d3d12_command_list_release_omitted_feature_stages(&cl);
}

static void test_enhanced_barrier_access_common_and_filtering(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x4001);
    struct d3d12_command_list cl_comp = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_COMPUTE,
            VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x4002);
    struct d3d12_resource tex_plain, tex_rt_ds, tex_vrs, buf_uav, buf_rtas;
    VkPipelineStageFlags2 st;
    VkAccessFlags2 ac;

    memset(&tex_plain, 0, sizeof(tex_plain));
    tex_plain.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    tex_plain.desc.Flags = D3D12_RESOURCE_FLAG_NONE;

    memset(&tex_rt_ds, 0, sizeof(tex_rt_ds));
    tex_rt_ds.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    tex_rt_ds.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET | D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

    memset(&tex_vrs, 0, sizeof(tex_vrs));
    tex_vrs.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    tex_vrs.vrs_view = 0x7777;

    memset(&buf_uav, 0, sizeof(buf_uav));
    buf_uav.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    buf_uav.desc.Width = 4096;
    buf_uav.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;

    memset(&buf_rtas, 0, sizeof(buf_rtas));
    buf_rtas.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    buf_rtas.desc.Width = 4096;
    buf_rtas.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS |
            D3D12_RESOURCE_FLAG_RAYTRACING_ACCELERATION_STRUCTURE;
    buf_rtas.flags = VKD3D_RESOURCE_ACCELERATION_STRUCTURE;

    /* COMPUTE_SHADING + ACCESS_COMMON on UAV buffer: exact shader access, ZERO MEMORY_READ|WRITE. */
    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_COMPUTE_SHADING,
            D3D12_BARRIER_ACCESS_COMMON, &buf_uav);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_COMPUTE_SHADING,
            D3D12_BARRIER_ACCESS_COMMON, &buf_uav);
    assert(st == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(ac == (VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT | VK_ACCESS_2_UNIFORM_READ_BIT));
    assert(!(ac & (VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT)));

    /* COMPUTE_SHADING + ACCESS_COMMON on non-UAV texture: SHADER_READ only (no SHADER_WRITE, no UNIFORM_READ). */
    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_COMPUTE_SHADING,
            D3D12_BARRIER_ACCESS_COMMON, &tex_plain);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_COMPUTE_SHADING,
            D3D12_BARRIER_ACCESS_COMMON, &tex_plain);
    assert(st == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(ac == VK_ACCESS_2_SHADER_READ_BIT);

    /* PIXEL_SHADING + ACCESS_COMMON on non-VRS texture omits VRS stage & access; VRS texture keeps both. */
    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_PIXEL_SHADING,
            D3D12_BARRIER_ACCESS_COMMON, &tex_plain);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_PIXEL_SHADING,
            D3D12_BARRIER_ACCESS_COMMON, &tex_plain);
    assert(st == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    assert(ac == VK_ACCESS_2_SHADER_READ_BIT);
    assert(!(st & VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR));
    assert(!(ac & VK_ACCESS_2_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR));

    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_PIXEL_SHADING,
            D3D12_BARRIER_ACCESS_COMMON, &tex_vrs);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_PIXEL_SHADING,
            D3D12_BARRIER_ACCESS_COMMON, &tex_vrs);
    assert(st == (VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR));
    assert(ac == (VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR));

    /* DRAW + ACCESS_COMMON on plain texture omits RT, DS, INDEX, VB, TF, DRAW_INDIRECT, SHADER_WRITE. */
    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_DRAW,
            D3D12_BARRIER_ACCESS_COMMON, &tex_plain);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_DRAW,
            D3D12_BARRIER_ACCESS_COMMON, &tex_plain);
    assert(st == (VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT));
    assert(ac == VK_ACCESS_2_SHADER_READ_BIT);

    /* DRAW + ACCESS_COMMON on RT+DS texture keeps COLOR_ATTACHMENT_OUTPUT and EARLY/LATE_FRAGMENT_TESTS. */
    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_DRAW,
            D3D12_BARRIER_ACCESS_COMMON, &tex_rt_ds);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_DRAW,
            D3D12_BARRIER_ACCESS_COMMON, &tex_rt_ds);
    assert(st & VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT);
    assert(st & VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT);
    assert(st & VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT);
    assert(ac & VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);
    assert(ac & VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT);
    assert(!(st & (VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT)));

    /* VERTEX_SHADING + ACCESS_COMMON on buffer omits TRANSFORM_FEEDBACK/DRAW_INDIRECT when SO unused. */
    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_VERTEX_SHADING,
            D3D12_BARRIER_ACCESS_COMMON, &buf_uav);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_VERTEX_SHADING,
            D3D12_BARRIER_ACCESS_COMMON, &buf_uav);
    assert(!(st & (VK_PIPELINE_STAGE_2_TRANSFORM_FEEDBACK_BIT_EXT | VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT)));
    assert(!(ac & VK_ACCESS_2_TRANSFORM_FEEDBACK_WRITE_BIT_EXT));

    /* Explicit ACCESS_STREAM_OUTPUT ALWAYS emits TRANSFORM_FEEDBACK even before device_has_stream_output. */
    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_VERTEX_SHADING,
            D3D12_BARRIER_ACCESS_STREAM_OUTPUT, &buf_uav);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_VERTEX_SHADING,
            D3D12_BARRIER_ACCESS_STREAM_OUTPUT, &buf_uav);
    assert(st & VK_PIPELINE_STAGE_2_TRANSFORM_FEEDBACK_BIT_EXT);
    assert(st & VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);
    assert(ac & VK_ACCESS_2_TRANSFORM_FEEDBACK_WRITE_BIT_EXT);

    /* EXECUTE_INDIRECT lazily omits both COMMAND_PREPROCESS and COMPUTE_SHADER/SHADER_READ
     * until DGC templates or compute-patch indirect commands are actually used. */
    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_EXECUTE_INDIRECT,
            D3D12_BARRIER_ACCESS_INDIRECT_ARGUMENT, &buf_uav);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_EXECUTE_INDIRECT,
            D3D12_BARRIER_ACCESS_INDIRECT_ARGUMENT, &buf_uav);
    assert(st == VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);
    assert(ac == VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT);

    dev.device_uses_indirect_compute_patch = 1;
    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_EXECUTE_INDIRECT,
            D3D12_BARRIER_ACCESS_INDIRECT_ARGUMENT, &buf_uav);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_EXECUTE_INDIRECT,
            D3D12_BARRIER_ACCESS_INDIRECT_ARGUMENT, &buf_uav);
    assert(st == (VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(ac == (VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT | VK_ACCESS_2_SHADER_READ_BIT));

    dev.device_has_dgc_templates = 1;
    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_EXECUTE_INDIRECT,
            D3D12_BARRIER_ACCESS_INDIRECT_ARGUMENT, &buf_uav);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_EXECUTE_INDIRECT,
            D3D12_BARRIER_ACCESS_INDIRECT_ARGUMENT, &buf_uav);
    assert(st & VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_EXT);
    assert(ac & VK_ACCESS_2_COMMAND_PREPROCESS_READ_BIT_EXT);

    /* BUILD_RTAS + COMMON emits SHADER_READ | AS_READ | AS_WRITE (NO SHADER_WRITE), and
     * vk_sanitize_stage_flags_for_access does NOT drag in PRE_RAST/FRAG/COMPUTE. */
    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_BUILD_RAYTRACING_ACCELERATION_STRUCTURE,
            D3D12_BARRIER_ACCESS_COMMON, &buf_uav);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_BUILD_RAYTRACING_ACCELERATION_STRUCTURE,
            D3D12_BARRIER_ACCESS_COMMON, &buf_uav);
    assert(st == VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
    assert(ac == (VK_ACCESS_2_SHADER_READ_BIT |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR));
    assert(!(ac & VK_ACCESS_2_SHADER_WRITE_BIT));
    assert(vk_sanitize_stage_flags_for_access(&cl, st, ac) ==
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);

    /* COPY_RTAS + COMMON emits AS_READ | AS_WRITE only (NO SHADER_READ -> VUID-03909). */
    st = vk_stage_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_COPY_RAYTRACING_ACCELERATION_STRUCTURE,
            D3D12_BARRIER_ACCESS_COMMON, &buf_rtas);
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_COPY_RAYTRACING_ACCELERATION_STRUCTURE,
            D3D12_BARRIER_ACCESS_COMMON, &buf_rtas);
    assert(st == VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR);
    assert(ac == (VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR));
    assert(!(ac & VK_ACCESS_2_SHADER_READ_BIT));

    /* Tier 1.0 (rayQuery == FALSE, rayTracingPipeline == TRUE): COMPUTE_SHADING + COMMON must NOT emit AS_READ,
     * while RAYTRACING + COMMON DOES emit AS_READ. */
    dev.device_has_rtas = 1;
    dev.device_info.ray_query_features.rayQuery = VK_FALSE;
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_COMPUTE_SHADING,
            D3D12_BARRIER_ACCESS_COMMON, &buf_rtas);
    assert(!(ac & VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR));
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_RAYTRACING,
            D3D12_BARRIER_ACCESS_COMMON, &buf_rtas);
    assert(ac & VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR);

    dev.device_info.ray_query_features.rayQuery = VK_TRUE;
    ac = vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_COMPUTE_SHADING,
            D3D12_BARRIER_ACCESS_COMMON, &buf_rtas);
    assert(ac & VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR);

    /* Compute-only queue never emits graphics stages or graphics accesses (VUID-03856). */
    st = vk_stage_flags_from_d3d12_barrier(&cl_comp, D3D12_BARRIER_SYNC_DRAW,
            D3D12_BARRIER_ACCESS_COMMON, &tex_rt_ds);
    ac = vk_access_flags_from_d3d12_barrier(&cl_comp, D3D12_BARRIER_SYNC_DRAW,
            D3D12_BARRIER_ACCESS_COMMON, &tex_rt_ds);
    assert(st == 0 && ac == 0);

    /* Fallback cases for ACCESS_COMMON. */
    assert(vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_NONE,
            D3D12_BARRIER_ACCESS_COMMON, NULL) == VK_ACCESS_2_NONE);
    assert(vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_ALL,
            D3D12_BARRIER_ACCESS_COMMON, NULL) == (VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT));
    assert(vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_SPLIT,
            D3D12_BARRIER_ACCESS_COMMON, NULL) == (VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT));
    assert(vk_access_flags_from_d3d12_barrier(&cl,
            D3D12_BARRIER_SYNC_EMIT_RAYTRACING_ACCELERATION_STRUCTURE_POSTBUILD_INFO,
            D3D12_BARRIER_ACCESS_COMMON, NULL) == (VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT));
    assert(vk_access_flags_from_d3d12_barrier(&cl, D3D12_BARRIER_SYNC_VIDEO_DECODE,
            D3D12_BARRIER_ACCESS_COMMON, NULL) == (VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT));

    d3d12_command_list_release_omitted_feature_stages(&cl);
    d3d12_command_list_release_omitted_feature_stages(&cl_comp);
}

static void test_pending_uav_flush_and_renderpass_hygiene(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x5001);
    struct d3d12_command_list cl_copy = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_COPY,
            VK_QUEUE_TRANSFER_BIT, 0x5002);
    struct vkd3d_format ds_fmt = { VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT };
    struct d3d12_resource dsv;
    struct vkd3d_view dsv_view;
    struct d3d12_command_list_barrier_batch batch;
    VkImageMemoryBarrier2 img_barrier;
    VkRenderingInfo rp_info;
    VkRenderingAttachmentInfo color_att;

    /* flush_pending_uav_dst_barrier splits AS_BUILD (SHADER_READ|AS_READ|AS_WRITE) and AS_COPY (AS_READ|AS_WRITE). */
    cl.cmd.pending_uav_dst_stages = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    cl.cmd.pending_uav_src_access = VK_ACCESS_2_SHADER_WRITE_BIT;
    cl.cmd.pending_uav_dst_access = VK_ACCESS_2_SHADER_READ_BIT;
    cl.cmd.pending_uav_dst_rtas_src_access = VK_ACCESS_2_SHADER_WRITE_BIT;
    cl.cmd.pending_uav_dst_rtas_access = VK_ACCESS_2_SHADER_READ_BIT |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR;

    reset_recorded_calls();
    d3d12_command_list_flush_pending_uav_dst_barrier(&cl, ~0ULL);
    assert(g_call_count == 1);
    assert(g_calls[0].mem_count == 3);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    assert(g_calls[0].mem[1].dstStageMask == VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
    assert(g_calls[0].mem[1].dstAccessMask == (VK_ACCESS_2_SHADER_READ_BIT |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR | VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR));
    assert(g_calls[0].mem[2].dstStageMask == VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR);
    assert(g_calls[0].mem[2].dstAccessMask == (VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR));
    assert(!(g_calls[0].mem[2].dstAccessMask & VK_ACCESS_2_SHADER_READ_BIT));

    /* Without rayTracingMaintenance1, AS_COPY stage must never be emitted (VUID-07316). */
    dev.device_info.ray_tracing_maintenance1_features.rayTracingMaintenance1 = VK_FALSE;
    cl.cmd.pending_uav_dst_rtas_src_access = VK_ACCESS_2_SHADER_WRITE_BIT;
    cl.cmd.pending_uav_dst_rtas_access = VK_ACCESS_2_SHADER_READ_BIT |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR;
    reset_recorded_calls();
    d3d12_command_list_flush_pending_uav_dst_barrier(&cl, ~0ULL);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);

    {
        struct d3d12_resource rtas_buf;
        memset(&rtas_buf, 0, sizeof(rtas_buf));
        rtas_buf.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
        rtas_buf.desc.Flags = D3D12_RESOURCE_FLAG_RAYTRACING_ACCELERATION_STRUCTURE;
        assert(vk_stage_flags_from_d3d12_barrier(&cl,
                D3D12_BARRIER_SYNC_COPY_RAYTRACING_ACCELERATION_STRUCTURE,
                D3D12_BARRIER_ACCESS_RAYTRACING_ACCELERATION_STRUCTURE_READ, &rtas_buf) ==
                VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
        assert(!(vk_sanitize_stage_flags_for_access(&cl, 0,
                VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR) &
                VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR));
    }

    /* Queue capability gating: COMPUTE-only / COPY-only CLs must never emit graphics-only or compute-only stages. */
    {
        struct d3d12_device qdev = make_full_device();
        struct d3d12_command_list compute_cl = make_cl(&qdev, D3D12_COMMAND_LIST_TYPE_COMPUTE,
                VK_QUEUE_COMPUTE_BIT, 0xCC01);
        struct d3d12_command_list copy_cl = make_cl(&qdev, D3D12_COMMAND_LIST_TYPE_COPY,
                VK_QUEUE_TRANSFER_BIT, 0xCC02);

        qdev.device_info.ray_tracing_maintenance1_features.rayTracingMaintenance1 = VK_FALSE;
        assert(!d3d12_command_list_uses_stream_output(&compute_cl));
        assert(qdev.live_omitted_stream_output_cls == 0);
        reset_recorded_calls();
        d3d12_command_list_sync_deferred_stream_output(&compute_cl);
        assert(g_call_count == 0);

        assert(!d3d12_command_list_uses_dgc_preprocess(&copy_cl));
        assert(!d3d12_command_list_uses_rt_pipelines(&copy_cl));
        assert(!d3d12_command_list_uses_rtas(&copy_cl));
        assert(!d3d12_command_list_uses_stream_output(&copy_cl));
        assert(qdev.live_omitted_dgc_preprocess_cls == 0);
        assert(qdev.live_omitted_rt_pipeline_cls == 0);
        assert(qdev.live_omitted_rtas_cls == 0);
        assert(qdev.live_omitted_stream_output_cls == 0);

        assert(!d3d12_command_list_uses_rtas(&compute_cl));
        assert(qdev.live_omitted_rtas_cls == 1);
        reset_recorded_calls();
        d3d12_command_list_sync_deferred_rtas(&compute_cl);
        assert(g_call_count == 1 && g_calls[0].mem_count == 1);
        assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
        d3d12_command_list_release_omitted_feature_stages(&compute_cl);
        assert(qdev.live_omitted_rtas_cls == 0);
    }
    dev.device_info.ray_tracing_maintenance1_features.rayTracingMaintenance1 = VK_TRUE;

    /* sync_tiler_renderpass_writes defers attachment sync until flush_tiler_renderpass_writes
     * (so intervening compute/image barriers see zero phantom CO/DS barrier), skips empty
     * 0-attachment passes, coalesces color+DS, is idempotent on flush, and subsumes on
     * explicit global attachment barriers. */
    memset(&rp_info, 0, sizeof(rp_info));
    reset_recorded_calls();
    d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &rp_info, NULL, 0, NULL);
    assert(cl.cmd.pending_tiler_sync_global_stages == 0);
    assert(cl.cmd.pending_tiler_sync_image_count == 0);
    d3d12_command_list_flush_tiler_renderpass_writes(&cl);
    assert(g_call_count == 0);

    memset(&color_att, 0, sizeof(color_att));
    color_att.imageView = 0x101;
    color_att.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    color_att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    rp_info.colorAttachmentCount = 1;
    rp_info.pColorAttachments = &color_att;
    d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &rp_info, NULL, 0, NULL);
    assert(g_call_count == 0);
    assert(cl.cmd.pending_tiler_sync_global_stages == VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT);

    /* Coalescing with a subsequent depth pass records both into one deferred barrier. */
    {
        VkRenderingAttachmentInfo depth_att;
        VkRenderingInfo ds_rp_info;
        memset(&depth_att, 0, sizeof(depth_att));
        depth_att.imageView = 0x102;
        depth_att.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        depth_att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        memset(&ds_rp_info, 0, sizeof(ds_rp_info));
        ds_rp_info.pDepthAttachment = &depth_att;
        d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &ds_rp_info, NULL, 0, NULL);
        assert(g_call_count == 0);
        assert(cl.cmd.pending_tiler_sync_global_stages ==
                (VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT |
                 VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
                 VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT));
    }

    /* Flush emits a single BY_REGION barrier covering both color and DS, then clears state. */
    d3d12_command_list_flush_tiler_renderpass_writes(&cl);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask ==
            (VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT |
             VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
             VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT));
    assert(g_calls[0].mem[0].dstStageMask == g_calls[0].mem[0].srcStageMask);
    assert(g_calls[0].mem[0].srcAccessMask ==
            (VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT));
    assert(g_calls[0].mem[0].dstAccessMask ==
            (VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT |
             VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT));
    assert(cl.cmd.pending_tiler_sync_global_stages == 0);
    assert(cl.cmd.pending_tiler_sync_image_count == 0);
    d3d12_command_list_flush_tiler_renderpass_writes(&cl);
    assert(g_call_count == 1);

    /* An explicit global color barrier subsumes pending color sync without touching pending DS sync. */
    {
        VkRenderingAttachmentInfo depth_att;
        memset(&depth_att, 0, sizeof(depth_att));
        depth_att.imageView = 0x102;
        depth_att.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        depth_att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        rp_info.pDepthAttachment = &depth_att;
        reset_recorded_calls();
        d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &rp_info, NULL, 0, NULL);
        d3d12_command_list_barrier_batch_init(&batch);
        d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
                VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
                VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);
        d3d12_command_list_barrier_batch_end(&cl, &batch);
        assert(g_call_count == 1);
        assert(cl.cmd.pending_tiler_sync_global_stages ==
                (VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
                 VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT));
        /* Non-covering compute barrier leaves DS pending intact. */
        d3d12_command_list_subsume_tiler_renderpass_writes(&cl,
                VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
                VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT);
        assert(cl.cmd.pending_tiler_sync_global_stages ==
                (VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
                 VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT));
        /* Full ALL_COMMANDS memory barrier subsumes remaining DS sync. */
        d3d12_command_list_subsume_tiler_renderpass_writes(&cl,
                VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_MEMORY_WRITE_BIT,
                VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT);
        assert(cl.cmd.pending_tiler_sync_global_stages == 0);
        rp_info.pDepthAttachment = NULL;
    }

    /* decay_optimal_dsv_resource never uses ALL_COMMANDS_BIT. */
    memset(&dsv, 0, sizeof(dsv));
    dsv.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    dsv.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;
    dsv.format = &ds_fmt;
    dsv.common_layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
    dsv.mock_dsv_layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
    dsv.res.vk_image = 0xDD01;

    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_decay_optimal_dsv_resource(&cl, &dsv,
            VKD3D_DEPTH_PLANE_OPTIMAL | VKD3D_STENCIL_PLANE_OPTIMAL, &batch);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].img_count == 1);
    assert(!(g_calls[0].img[0].dstStageMask & VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT));
    assert(g_calls[0].img[0].dstStageMask == (VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
            VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT));
    assert(g_calls[0].img[0].dstAccessMask == VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT);

    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_decay_optimal_dsv_resource(&cl, &dsv, VKD3D_DEPTH_PLANE_OPTIMAL, &batch);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].img_count == 1);
    assert(!(g_calls[0].img[0].dstStageMask & VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT));
    assert(!(g_calls[0].img[0].dstStageMask & VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR));
    assert(g_calls[0].img[0].dstStageMask == (VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
            VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT |
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));

    /* vk_render_pass_barrier_from_view BEGIN/END emit ZERO ALL_GRAPHICS/ALL_COMMANDS, END strips src reads. */
    memset(&dsv_view, 0, sizeof(dsv_view));
    dsv_view.format = &ds_fmt;
    dsv_view.subresource_range.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT;
    dsv_view.subresource_range.levelCount = 1;
    dsv_view.subresource_range.layerCount = 1;

    assert(vk_render_pass_barrier_from_view(&cl, &dsv_view, &dsv,
            VKD3D_RENDER_PASS_TRANSITION_MODE_BEGIN,
            VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL, &img_barrier));
    assert(!(img_barrier.srcStageMask & VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT));
    assert(!(img_barrier.dstStageMask & VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT));
    assert(img_barrier.dstStageMask & VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT);
    assert(img_barrier.dstStageMask & VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    assert(vk_render_pass_barrier_from_view(&cl, &dsv_view, &dsv,
            VKD3D_RENDER_PASS_TRANSITION_MODE_END,
            VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL, &img_barrier));
    assert(!(img_barrier.dstStageMask & VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT));
    assert(img_barrier.srcAccessMask == VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT);
    assert(img_barrier.dstStageMask & VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(!(img_barrier.dstStageMask & VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR));

    /* discard_attachment_barrier strips read bits from srcAccessMask. */
    reset_recorded_calls();
    d3d12_command_list_discard_attachment_barrier(&cl, &dsv, &dsv_view.subresource_range, false);
    assert(g_call_count == 1 && g_calls[0].img_count == 1);
    assert(g_calls[0].img[0].srcAccessMask == VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT);
    assert(g_calls[0].img[0].dstAccessMask == (VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT |
            VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT));

    /* d3d12_command_list_barrier_is_noop handles split-begin texture barriers cleanly. */
    D3D12_TEXTURE_BARRIER split_tex = { D3D12_BARRIER_SYNC_RENDER_TARGET, D3D12_BARRIER_SYNC_SPLIT, 0, 0, 0, 0, NULL };
    D3D12_TEXTURE_BARRIER real_tex = { D3D12_BARRIER_SYNC_RENDER_TARGET, D3D12_BARRIER_SYNC_PIXEL_SHADING, 0, 0, 0, 0, NULL };
    D3D12_GLOBAL_BARRIER noop_global = { D3D12_BARRIER_SYNC_NONE, D3D12_BARRIER_SYNC_COMPUTE_SHADING, 0, 0 };
    D3D12_BUFFER_BARRIER real_buf = { D3D12_BARRIER_SYNC_COMPUTE_SHADING, D3D12_BARRIER_SYNC_DRAW, 0, 0, NULL, 0, VK_WHOLE_SIZE };

    D3D12_BARRIER_GROUP g_split_tex = { .Type = D3D12_BARRIER_TYPE_TEXTURE, .NumBarriers = 1, .pTextureBarriers = &split_tex };
    D3D12_BARRIER_GROUP g_real_tex = { .Type = D3D12_BARRIER_TYPE_TEXTURE, .NumBarriers = 1, .pTextureBarriers = &real_tex };
    D3D12_BARRIER_GROUP g_noop_glob = { .Type = D3D12_BARRIER_TYPE_GLOBAL, .NumBarriers = 1, .pGlobalBarriers = &noop_global };
    D3D12_BARRIER_GROUP g_real_buf = { .Type = D3D12_BARRIER_TYPE_BUFFER, .NumBarriers = 1, .pBufferBarriers = &real_buf };

    assert(d3d12_command_list_barrier_is_noop(&cl, 1, &g_split_tex));
    assert(!d3d12_command_list_barrier_is_noop(&cl_copy, 1, &g_split_tex));
    assert(!d3d12_command_list_barrier_is_noop(&cl, 1, &g_real_tex));
    assert(d3d12_command_list_barrier_is_noop(&cl, 1, &g_noop_glob));
    assert(!d3d12_command_list_barrier_is_noop(&cl, 1, &g_real_buf));

    d3d12_command_list_release_omitted_feature_stages(&cl);
}

static void test_deferred_post_execution_and_rtas_uav_gating(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list pre_cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x6001);
    struct d3d12_command_list exec_cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x6002);
    struct d3d12_command_list compute_cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_COMPUTE,
            VK_QUEUE_COMPUTE_BIT, 0x6003);
    VkPipelineStageFlags2 stages;
    VkAccessFlags2 access;

    /* UAV(NULL) uses RAYTRACING_ACCELERATION_STRUCTURE | UNORDERED_ACCESS: before any RTAS
     * executes on the device, AS_BUILD and AS_READ|AS_WRITE must be lazily omitted. */
    stages = 0;
    access = 0;
    vk_access_and_stage_flags_from_d3d12_resource_state(&pre_cl, NULL,
            D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE |
            D3D12_RESOURCE_STATE_UNORDERED_ACCESS,
            pre_cl.vk_queue_flags, &stages, &access);
    assert(!(stages & VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR));
    assert(!(stages & VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR));
    assert(!(access & (VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR)));
    assert(dev.live_omitted_rtas_cls == 1);
    assert(dev.live_omitted_rt_pipeline_cls == 1);

    /* Also omit stream output on pre_cl so all 3 post-execution paths are armed. */
    assert(!d3d12_command_list_uses_stream_output(&pre_cl));
    assert(dev.live_omitted_stream_output_cls == 1);

    /* exec_cl executes RT, RTAS, and stream output while pre_cl is still live: Close()
     * must publish writes from all 3 stages to ALL_COMMANDS(MEMORY_READ | MEMORY_WRITE). */
    exec_cl.cmd.executed_rt_pipeline = true;
    exec_cl.cmd.executed_rtas = true;
    exec_cl.cmd.executed_stream_output = true;
    reset_recorded_calls();
    d3d12_command_list_sync_deferred_post_execution(&exec_cl);
    assert(g_call_count == 1 && g_calls[0].mem_count == 3);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR);
    assert(g_calls[0].mem[0].srcAccessMask == VK_ACCESS_2_SHADER_WRITE_BIT);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    assert(g_calls[0].mem[0].dstAccessMask == (VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT));
    assert(g_calls[0].mem[1].srcStageMask == (VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR |
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR));
    assert(g_calls[0].mem[1].srcAccessMask == VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR);
    assert(g_calls[0].mem[2].srcStageMask == VK_PIPELINE_STAGE_2_TRANSFORM_FEEDBACK_BIT_EXT);
    assert(g_calls[0].mem[2].srcAccessMask == (VK_ACCESS_2_TRANSFORM_FEEDBACK_WRITE_BIT_EXT |
            VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT));

    /* Without rayTracingMaintenance1, AS_COPY must be omitted (VUID-07316).
     * Compute-only queue must also omit TRANSFORM_FEEDBACK even if flagged. */
    dev.device_info.ray_tracing_maintenance1_features.rayTracingMaintenance1 = VK_FALSE;
    compute_cl.cmd.executed_rtas = true;
    compute_cl.cmd.executed_stream_output = true;
    reset_recorded_calls();
    d3d12_command_list_sync_deferred_post_execution(&compute_cl);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
    assert(g_calls[0].mem[0].srcAccessMask == VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR);
    dev.device_info.ray_tracing_maintenance1_features.rayTracingMaintenance1 = VK_TRUE;

    /* Once RTAS and RT pipelines activate, UAV(NULL) emits both stages and accesses. */
    d3d12_command_list_sync_deferred_rtas(&exec_cl);
    d3d12_command_list_sync_deferred_rt_pipeline(&exec_cl);
    assert(dev.device_has_rtas == 1 && dev.device_has_rt_pipelines == 1);

    stages = 0;
    access = 0;
    vk_access_and_stage_flags_from_d3d12_resource_state(&exec_cl, NULL,
            D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE |
            D3D12_RESOURCE_STATE_UNORDERED_ACCESS,
            exec_cl.vk_queue_flags, &stages, &access);
    assert(stages & VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
    assert(stages & VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR);
    assert(access & VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR);
    assert(access & VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR);

    /* Once pre_cl resets, live_omitted_*_cls drops to 0 and post-execution sync emits 0 barriers. */
    d3d12_command_list_release_omitted_feature_stages(&pre_cl);
    assert(dev.live_omitted_rt_pipeline_cls == 0);
    assert(dev.live_omitted_rtas_cls == 0);
    assert(dev.live_omitted_stream_output_cls == 0);

    reset_recorded_calls();
    d3d12_command_list_sync_deferred_post_execution(&exec_cl);
    assert(g_call_count == 0);
}

static void test_aliasing_and_clear_uav_barriers(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x7001);
    struct d3d12_command_list compute_cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_COMPUTE,
            VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x7002);
    struct d3d12_command_list copy_cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_COPY,
            VK_QUEUE_TRANSFER_BIT, 0x7003);
    struct d3d12_command_list_barrier_batch batch;
    struct d3d12_resource tex, tex_ds, tex_plain, tex_rt_uav, tex_uav, tex_sf, buf;
    VkPipelineStageFlags2 gfx_xfer = VK_PIPELINE_STAGE_2_COPY_BIT |
            VK_PIPELINE_STAGE_2_CLEAR_BIT |
            VK_PIPELINE_STAGE_2_RESOLVE_BIT |
            VK_PIPELINE_STAGE_2_BLIT_BIT;
    VkMemoryBarrier2 mem;

    memset(&tex, 0, sizeof(tex));
    tex.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    tex.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

    tex_ds = tex;
    tex_ds.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

    tex_plain = tex;
    tex_plain.desc.Flags = D3D12_RESOURCE_FLAG_NONE;

    tex_rt_uav = tex;
    tex_rt_uav.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET |
            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;

    tex_uav = tex;
    tex_uav.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;

    tex_sf = tex;
    tex_sf.desc.Flags = D3D12_RESOURCE_FLAG_NONE;
    tex_sf.desc.Format = DXGI_FORMAT_SAMPLER_FEEDBACK_MIN_MIP_OPAQUE;

    memset(&buf, 0, sizeof(buf));
    buf.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    buf.desc.Width = 4096;

    /* Empty ClearUAV tracking must NOT poison dstAccessMask with SHADER_READ|SHADER_WRITE. */
    memset(&mem, 0, sizeof(mem));
    mem.srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    mem.srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT;
    mem.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    mem.dstAccessMask = 0;
    d3d12_command_list_consume_clear_uav_global_barrier(&cl.cmd.clear_uav, &mem, 0);
    assert(mem.srcStageMask == VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    assert(mem.srcAccessMask == VK_ACCESS_2_MEMORY_WRITE_BIT);
    assert(mem.dstStageMask == VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    assert(mem.dstAccessMask == 0);

    /* Non-empty ClearUAV tracking still emits CLEAR_BIT / COMPUTE_SHADER_BIT and resets state. */
    cl.cmd.clear_uav.has_clear_command = true;
    cl.cmd.clear_uav.has_shader_command = true;
    cl.cmd.clear_uav.has_global_barrier = true;
    d3d12_command_list_consume_clear_uav_global_barrier(&cl.cmd.clear_uav, &mem,
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    assert(mem.srcStageMask & VK_PIPELINE_STAGE_2_CLEAR_BIT);
    assert(mem.srcStageMask & VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(mem.srcAccessMask & VK_ACCESS_2_TRANSFER_WRITE_BIT);
    assert(mem.srcAccessMask & VK_ACCESS_2_SHADER_WRITE_BIT);
    assert(mem.dstStageMask & VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    assert(mem.dstAccessMask == (VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT));
    assert(!cl.cmd.clear_uav.has_clear_command && !cl.cmd.clear_uav.has_shader_command &&
            !cl.cmd.clear_uav.has_global_barrier);

    /* Pure RT texture aliasing narrows dstStageMask to transfer + COLOR_ATTACHMENT_OUTPUT,
     * keeps dstAccessMask == 0, and preserves unrelated pending ClearUAV / deferred UAV. */
    cl.cmd.clear_uav.has_clear_command = true;
    cl.cmd.clear_uav.num_pending_clears = 1;
    cl.cmd.clear_uav.has_visible_clear_stage = true;
    cl.cmd.pending_uav_dst_stages = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    cl.cmd.pending_uav_src_access = VK_ACCESS_2_SHADER_WRITE_BIT;
    cl.cmd.pending_uav_dst_access = VK_ACCESS_2_SHADER_READ_BIT;

    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&cl, &batch, &tex);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    assert(g_calls[0].mem[0].srcAccessMask == VK_ACCESS_2_MEMORY_WRITE_BIT);
    assert(g_calls[0].mem[0].dstStageMask == (gfx_xfer | VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT));
    assert(g_calls[0].mem[0].dstAccessMask == 0);
    assert(cl.cmd.clear_uav.has_clear_command);
    assert(cl.cmd.clear_uav.num_pending_clears == 1);
    assert(!cl.cmd.clear_uav.has_visible_clear_stage);
    assert(cl.cmd.pending_uav_dst_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    /* Pure DS texture aliasing targets transfer + EARLY/LATE_FRAGMENT_TESTS only. */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&cl, &batch, &tex_ds);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    assert(g_calls[0].mem[0].srcAccessMask == VK_ACCESS_2_MEMORY_WRITE_BIT);
    assert(g_calls[0].mem[0].dstStageMask == (gfx_xfer |
            VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
            VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT));
    assert(g_calls[0].mem[0].dstAccessMask == 0);

    /* Plain SRV/COPY texture aliasing targets transfer stages only (no RT/DS/shader stages). */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&cl, &batch, &tex_plain);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == gfx_xfer);
    assert(g_calls[0].mem[0].dstAccessMask == 0);

    /* RT|UAV texture aliasing keeps COLOR_ATTACHMENT_OUTPUT + FS + CS (lazily omitting RT
     * until RT pipelines exist) while omitting PRE_RASTERIZATION_SHADERS so vertex/tiling can overlap. */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&cl, &batch, &tex_rt_uav);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == (gfx_xfer |
            VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(!(g_calls[0].mem[0].dstStageMask & VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT));
    assert(cl.cmd.omitted_rt_pipeline_stage);
    assert(g_calls[0].mem[0].dstAccessMask == 0);

    /* Once RT pipelines exist on the device, UAV texture aliasing includes RAY_TRACING_SHADER_BIT_KHR. */
    dev.device_has_rt_pipelines = 1;
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&cl, &batch, &tex_rt_uav);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == (gfx_xfer |
            VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT |
            VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR));
    assert(!(g_calls[0].mem[0].dstStageMask & VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT));
    assert(g_calls[0].mem[0].dstAccessMask == 0);

    /* Pure UAV texture (no RT/DS) includes full queue shader stages on DIRECT and
     * stays compute+transfer only on COMPUTE queues. */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&cl, &batch, &tex_uav);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == (gfx_xfer |
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT |
            VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR));
    assert(g_calls[0].mem[0].dstAccessMask == 0);

    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&compute_cl, &batch, &tex_uav);
    d3d12_command_list_barrier_batch_end(&compute_cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == (VK_PIPELINE_STAGE_2_COPY_BIT |
            VK_PIPELINE_STAGE_2_CLEAR_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT |
            VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR));
    assert(g_calls[0].mem[0].dstAccessMask == 0);

    /* Sampler feedback texture without ALLOW_UNORDERED_ACCESS still includes COMPUTE_SHADER_BIT. */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&cl, &batch, &tex_sf);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == (gfx_xfer | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(g_calls[0].mem[0].dstAccessMask == 0);

    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&compute_cl, &batch, &tex_sf);
    d3d12_command_list_barrier_batch_end(&compute_cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == (VK_PIPELINE_STAGE_2_COPY_BIT |
            VK_PIPELINE_STAGE_2_CLEAR_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(g_calls[0].mem[0].dstAccessMask == 0);

    /* COPY-only queue emits COPY_BIT only (no CLEAR/RESOLVE/BLIT/shader bits). */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&copy_cl, &batch, &tex_rt_uav);
    d3d12_command_list_barrier_batch_end(&copy_cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_COPY_BIT);
    assert(g_calls[0].mem[0].dstAccessMask == 0);

    /* Multiple texture aliasing barriers in one batch coalesce their narrowed dstStageMasks. */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&cl, &batch, &tex);
    d3d12_command_list_add_aliasing_barrier(&cl, &batch, &tex_ds);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == (gfx_xfer |
            VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT |
            VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
            VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT));
    assert(g_calls[0].mem[0].dstAccessMask == 0);

    /* Buffer / NULL aliasing emits MEMORY_READ | MEMORY_WRITE (without redundant SHADER_READ|WRITE
     * or CLEAR_BIT) and subsumes both deferred UAV and pending ClearUAV tracking. */
    cl.cmd.clear_uav.has_shader_command = true;
    cl.cmd.clear_uav.has_global_barrier = true;
    cl.cmd.clear_uav.has_visible_clear_stage = true;
    cl.cmd.pending_uav_dst_rtas_src_access = VK_ACCESS_2_SHADER_WRITE_BIT;
    cl.cmd.pending_uav_dst_rtas_access = VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR;

    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&cl, &batch, &buf);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    assert(g_calls[0].mem[0].srcAccessMask == VK_ACCESS_2_MEMORY_WRITE_BIT);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    assert(g_calls[0].mem[0].dstAccessMask == (VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT));
    assert(!cl.cmd.clear_uav.has_clear_command && !cl.cmd.clear_uav.has_shader_command &&
            !cl.cmd.clear_uav.has_global_barrier && !cl.cmd.clear_uav.num_pending_clears &&
            !cl.cmd.clear_uav.has_visible_clear_stage);
    assert(!cl.cmd.pending_uav_dst_stages && !cl.cmd.pending_uav_dst_rtas_access);

    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_add_aliasing_barrier(&cl, &batch, NULL);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstAccessMask == (VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT));
}

static void test_compute_burst_uav_image_and_layout_split(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x8001);
    struct d3d12_command_list_barrier_batch batch;
    struct vkd3d_format color_fmt = { VK_IMAGE_ASPECT_COLOR_BIT };
    struct vkd3d_format ds_fmt = { VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT };
    struct d3d12_resource tex_single, tex_mip_opt, tex_mip_gen, tex_non_uav, tex_ds, buf;
    VkImageMemoryBarrier2 transition;

    memset(&tex_single, 0, sizeof(tex_single));
    tex_single.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    tex_single.desc.DepthOrArraySize = 1;
    tex_single.desc.MipLevels = 1;
    tex_single.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;
    tex_single.res.vk_image = 0xE001;
    tex_single.format = &color_fmt;

    tex_mip_opt = tex_single;
    tex_mip_opt.desc.MipLevels = 4;
    tex_mip_opt.res.vk_image = 0xE002;

    tex_mip_gen = tex_mip_opt;
    tex_mip_gen.flags = VKD3D_RESOURCE_GENERAL_LAYOUT;
    tex_mip_gen.res.vk_image = 0xE003;

    tex_non_uav = tex_single;
    tex_non_uav.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;
    tex_non_uav.res.vk_image = 0xE004;

    tex_ds = tex_single;
    tex_ds.format = &ds_fmt;
    tex_ds.res.vk_image = 0xE005;

    memset(&buf, 0, sizeof(buf));
    buf.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    buf.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;

    /* Single-subresource UAV color texture and GENERAL-layout multi-mip UAV texture emit image barriers. */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    assert(d3d12_command_list_barrier_batch_add_uav_image_transition(&cl, &batch, &tex_single,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
            VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT));
    assert(d3d12_command_list_barrier_batch_add_uav_image_transition(&cl, &batch, &tex_mip_gen,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
            VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT));
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 0 && g_calls[0].img_count == 2);
    assert(g_calls[0].img[0].image == 0xE001);
    assert(g_calls[0].img[0].oldLayout == VK_IMAGE_LAYOUT_GENERAL &&
            g_calls[0].img[0].newLayout == VK_IMAGE_LAYOUT_GENERAL);
    assert(g_calls[0].img[0].srcStageMask == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(g_calls[0].img[0].srcAccessMask == VK_ACCESS_2_SHADER_WRITE_BIT);
    assert(g_calls[0].img[0].dstStageMask == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(g_calls[0].img[0].dstAccessMask == (VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT));
    assert(g_calls[0].img[1].image == 0xE003);

    /* Multi-mip non-GENERAL texture, non-UAV texture, DS texture, buffer, and NULL reject image scoping. */
    d3d12_command_list_barrier_batch_init(&batch);
    assert(!d3d12_command_list_barrier_batch_add_uav_image_transition(&cl, &batch, &tex_mip_opt,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(!d3d12_command_list_barrier_batch_add_uav_image_transition(&cl, &batch, &tex_non_uav,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(!d3d12_command_list_barrier_batch_add_uav_image_transition(&cl, &batch, &tex_ds,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(!d3d12_command_list_barrier_batch_add_uav_image_transition(&cl, &batch, &buf,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(!d3d12_command_list_barrier_batch_add_uav_image_transition(&cl, &batch, NULL,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(batch.image_barrier_count == 0);

    /* Overlapping SHADER_READ_ONLY -> GENERAL followed by GENERAL -> GENERAL MUST split the batch. */
    memset(&transition, 0, sizeof(transition));
    transition.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
    transition.srcStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    transition.srcAccessMask = 0;
    transition.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    transition.dstAccessMask = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    transition.oldLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    transition.newLayout = VK_IMAGE_LAYOUT_GENERAL;
    transition.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    transition.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    transition.image = tex_single.res.vk_image;
    transition.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    transition.subresourceRange.levelCount = VK_REMAINING_MIP_LEVELS;
    transition.subresourceRange.layerCount = VK_REMAINING_ARRAY_LAYERS;

    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_layout_transition(&cl, &batch, &transition);
    assert(d3d12_command_list_barrier_batch_add_uav_image_transition(&cl, &batch, &tex_single,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
            VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT));
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 2);
    assert(g_calls[0].img_count == 1 &&
            g_calls[0].img[0].oldLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL &&
            g_calls[0].img[0].newLayout == VK_IMAGE_LAYOUT_GENERAL);
    assert(g_calls[1].img_count == 1 &&
            g_calls[1].img[0].oldLayout == VK_IMAGE_LAYOUT_GENERAL &&
            g_calls[1].img[0].newLayout == VK_IMAGE_LAYOUT_GENERAL);

    /* Duplicate GENERAL -> GENERAL UAV image barriers coalesce cleanly in one batch. */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    assert(d3d12_command_list_barrier_batch_add_uav_image_transition(&cl, &batch, &tex_single,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT));
    assert(d3d12_command_list_barrier_batch_add_uav_image_transition(&cl, &batch, &tex_single,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT));
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].img_count == 1);
    assert(g_calls[0].img[0].dstAccessMask == (VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT));
}

static void test_read_stage_clearing_and_pending_rtas_war(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x9001);
    struct d3d12_command_list_barrier_batch batch;
    struct d3d12_resource buf, tex;
    struct vkd3d_format color_fmt = { VK_IMAGE_ASPECT_COLOR_BIT };
    VkImageMemoryBarrier2 img_b;
    const VkPipelineStageFlags2 all_gfx_reads =
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
            VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT;

    memset(&buf, 0, sizeof(buf));
    buf.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    buf.desc.Width = 4096;
    buf.res.vk_buffer = 0xF001;

    memset(&tex, 0, sizeof(tex));
    tex.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    tex.desc.DepthOrArraySize = 1;
    tex.desc.MipLevels = 1;
    tex.res.vk_image = 0xF002;
    tex.format = &color_fmt;

    /* 1. VkMemoryBarrier2(FRAG -> COMPUTE) clears FRAG from srv/shader_active_stages and
     * sets COMPUTE as the Vulkan §7.1.2 chain anchor; PRE_RAST and VTX_INPUT stay active. */
    cl.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    cl.cmd.shader_active_stages = all_gfx_reads;
    cl.cmd.rtas_trace_active_stages = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;

    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, 0,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, 0);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1);
    assert(cl.cmd.srv_active_stages ==
            (VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(cl.cmd.shader_active_stages ==
            (VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
             VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT |
             VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    /* COMPUTE dst does NOT satisfy RTAS AS_BUILD|AS_COPY WAR. */
    assert(cl.cmd.rtas_trace_active_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    /* 2. Same-QF VkBufferMemoryBarrier2(PRE_RAST -> COMPUTE) clears PRE_RAST AND VTX_INPUT! */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch,
            &buf, 0, VK_WHOLE_SIZE,
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT, 0,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, 0));
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1);
    assert(cl.cmd.srv_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(cl.cmd.shader_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* 3. Cross-QF VkBufferMemoryBarrier2 must NOT clear read stages. */
    cl.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    assert(d3d12_command_list_barrier_batch_add_buffer_transition(&cl, &batch,
            &buf, 0, VK_WHOLE_SIZE,
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, 0,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, 0));
    batch.vk_buffer_barriers[0].srcQueueFamilyIndex = 0;
    batch.vk_buffer_barriers[0].dstQueueFamilyIndex = 1;
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.srv_active_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    assert(cl.cmd.shader_active_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    /* 4. VkImageMemoryBarrier2 (even ALL_COMMANDS -> ALL_COMMANDS) must NEVER clear read stages
     * because downstream drivers may narrow image-scoped barriers per image. */
    cl.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    cl.cmd.shader_active_stages = all_gfx_reads;
    cl.cmd.rtas_trace_active_stages = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    memset(&img_b, 0, sizeof(img_b));
    img_b.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
    img_b.srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    img_b.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    img_b.oldLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    img_b.newLayout = VK_IMAGE_LAYOUT_GENERAL;
    img_b.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    img_b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    img_b.image = tex.res.vk_image;
    img_b.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    img_b.subresourceRange.levelCount = 1;
    img_b.subresourceRange.layerCount = 1;
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_layout_transition(&cl, &batch, &img_b);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.srv_active_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    assert(cl.cmd.shader_active_stages == all_gfx_reads);
    assert(cl.cmd.rtas_trace_active_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    /* 5. Non-compute dst (e.g. narrowed texture aliasing barrier -> COLOR_ATTACHMENT | COPY)
     * must NOT clear read stages; ALL_COMMANDS -> ALL_COMMANDS clears all read + RTAS trace stages
     * cleanly without re-setting COMPUTE. */
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_MEMORY_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_2_COPY_BIT, 0);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.srv_active_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    assert(cl.cmd.shader_active_stages == all_gfx_reads);
    assert(cl.cmd.rtas_trace_active_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, 0,
            VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, 0);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.srv_active_stages == 0);
    assert(cl.cmd.shader_active_stages == 0);
    assert(cl.cmd.rtas_trace_active_stages == 0);

    /* 6. pending_rtas_war_src_stages overlap, flush, deduplication, and subsumption. */
    cl.cmd.pending_rtas_war_src_stages = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    assert(!d3d12_command_list_has_pending_uav_dst_overlap(&cl, VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(!d3d12_command_list_has_pending_uav_dst_overlap(&cl, VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT));
    assert(d3d12_command_list_has_pending_uav_dst_overlap(&cl, VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR));
    assert(d3d12_command_list_has_pending_uav_dst_overlap(&cl, VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR));
    assert(d3d12_command_list_has_pending_uav_dst_overlap(&cl, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT));
    assert(d3d12_command_list_has_pending_uav_dst_overlap(&cl, ~0ull));

    /* Flushing graphics stages leaves pending_rtas_war_src_stages untouched. */
    reset_recorded_calls();
    d3d12_command_list_flush_pending_uav_dst_barrier(&cl,
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    assert(g_call_count == 0);
    assert(cl.cmd.pending_rtas_war_src_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    /* Flushing AS_BUILD emits FRAGMENT -> AS_BUILD | AS_COPY and clears pending_rtas_war_src_stages. */
    reset_recorded_calls();
    d3d12_command_list_flush_pending_uav_dst_barrier(&cl,
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    assert(g_calls[0].mem[0].srcAccessMask == 0);
    assert(g_calls[0].mem[0].dstStageMask == (VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR |
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR));
    assert(g_calls[0].mem[0].dstAccessMask == 0);
    assert(cl.cmd.pending_rtas_war_src_stages == 0);

    /* Without rayTracingMaintenance1, AS_COPY is omitted (VUID-07316). */
    dev.device_info.ray_tracing_maintenance1_features.rayTracingMaintenance1 = VK_FALSE;
    cl.cmd.pending_rtas_war_src_stages = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    reset_recorded_calls();
    d3d12_command_list_flush_pending_uav_dst_barrier(&cl, ~0ull);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
    dev.device_info.ray_tracing_maintenance1_features.rayTracingMaintenance1 = VK_TRUE;

    /* Deduplication: when flush_rtas + flush_rtas_copy already cover COMPUTE -> AS_BUILD|AS_COPY,
     * COMPUTE is stripped from pending_rtas_war_src_stages (no duplicate 3rd barrier). */
    cl.cmd.pending_uav_dst_rtas_src_access = VK_ACCESS_2_SHADER_WRITE_BIT;
    cl.cmd.pending_uav_dst_rtas_access = VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR;
    cl.cmd.pending_rtas_war_src_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    reset_recorded_calls();
    d3d12_command_list_flush_pending_uav_dst_barrier(&cl,
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
    assert(g_call_count == 1 && g_calls[0].mem_count == 2);
    assert(cl.cmd.pending_rtas_war_src_stages == 0);

    /* Subsumption: FRAG -> AS_BUILD alone does NOT subsume when rayTracingMaintenance1 is on;
     * FRAG -> AS_BUILD | AS_COPY subsumes even without COMPUTE in src_stages. */
    cl.cmd.pending_rtas_war_src_stages = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    d3d12_command_list_subsume_pending_uav_dst_barrier(&cl,
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, 0,
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR, 0);
    assert(cl.cmd.pending_rtas_war_src_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    d3d12_command_list_subsume_pending_uav_dst_barrier(&cl,
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, 0,
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR |
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR, 0);
    assert(cl.cmd.pending_rtas_war_src_stages == 0);

    /* Batch flush path handles pending_rtas_war_src_stages identically. */
    cl.cmd.pending_rtas_war_src_stages = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT;
    reset_recorded_calls();
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_flush_pending_uav_dst_to_batch(&cl, &batch,
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT);
    assert(g_calls[0].mem[0].dstStageMask == (VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR |
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR));
    assert(cl.cmd.pending_rtas_war_src_stages == 0);
}

static void test_barrier_dst_chain_tracking(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x9001);
    struct d3d12_command_list_barrier_batch batch;
    const VkPipelineStageFlags2 all_shader_stages =
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    VkPipelineStageFlags2 src_s, dst_s;
    VkAccessFlags2 src_a, dst_a;

    /* 1. Strict-subset global dst stage (COPY -> CS) records a chain target WITHOUT
     *    poisoning shader_active_stages or uav_active_stages, and forces CS retention
     *    when only graphics ran (so COPY -> CS -> COPY stays intact) while allowing
     *    compute-only bursts to stay compute-only. */
    cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    cl.cmd.uav_active_stages = 0;
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.shader_active_stages ==
            (VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
             VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT));
    assert(cl.cmd.uav_active_stages == 0);
    assert(cl.cmd.barrier_chain_count == 1);
    assert(cl.cmd.barrier_chains[0].dst_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    src_s = all_shader_stages;
    src_a = 0;
    dst_s = VK_PIPELINE_STAGE_2_COPY_BIT;
    dst_a = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, false, false, false, false, false, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a);
    assert(src_s == all_shader_stages);

    /* Full global barrier from CS -> all queue shader stages drains the chain anchor. */
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            all_shader_stages, VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.barrier_chain_count == 0);

    /* 2. Full queue shader dst set (CO -> PR|FS|CS) records ZERO chain anchors. */
    cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    cl.cmd.uav_active_stages = 0;
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
            all_shader_stages, VK_ACCESS_2_SHADER_READ_BIT);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.barrier_chain_count == 0);
    assert(cl.cmd.uav_active_stages == 0);

    /* 3. Self-scoped CS -> CS UAV barrier records ZERO chain anchors. */
    cl.cmd.shader_active_stages = 0;
    cl.cmd.uav_active_stages = 0;
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
            VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.barrier_chain_count == 0);
    assert(cl.cmd.shader_active_stages == 0);
    assert(cl.cmd.uav_active_stages == 0);

    /* 4. Split UAV / non-RTAS buffer barrier (S -> AS_BUILD paired with S -> all queue
     *    shader stages in the same batch) MUST NOT poison uav_active_stages, shader_active_stages,
     *    or barrier_chains with AS_BUILD! */
    cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x9002);
    cl.cmd.executed_rtas = true;
    cl.cmd.executed_rt_pipeline = true;
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
            VK_ACCESS_2_SHADER_WRITE_BIT | VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
            VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR |
                    VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
            VK_ACCESS_2_SHADER_WRITE_BIT | VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
            all_shader_stages | VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR,
            VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.uav_active_stages == 0);
    assert(cl.cmd.shader_active_stages == 0);
    assert(cl.cmd.barrier_chain_count == 0);

    /* Subsequent compute-burst UAV transition narrows cleanly to CS + pending_uav_dst. */
    cl.cmd.uav_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    cl.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_s = all_shader_stages | VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR |
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT | VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR;
    dst_s = all_shader_stages | VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR |
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, true, true, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0x1111,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(src_a == VK_ACCESS_2_SHADER_WRITE_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* 5. Standalone (non-split) COPY -> AS_BUILD barrier STILL preserves AS_BUILD anchor! */
    cl.cmd.pending_uav_dst_stages = 0;
    cl.cmd.pending_uav_dst_rtas_access = 0;
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
            VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.uav_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(cl.cmd.barrier_chain_count == 1);
    src_s = all_shader_stages | VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT | VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR;
    dst_s = VK_PIPELINE_STAGE_2_COPY_BIT;
    dst_a = VK_ACCESS_2_TRANSFER_READ_BIT;
    d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, false, false, false, true, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0x1111,
            &src_s, &src_a, &dst_s, &dst_a);
    assert(src_s == (VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT |
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR));
    assert(src_a == (VK_ACCESS_2_SHADER_WRITE_BIT |
            VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR));

    /* 6. Narrowed texture aliasing barrier (ALL_COMMANDS -> COPY|CLEAR|CO|FS|CS, dstAccess=0)
     *    MUST NOT poison uav_active_stages or shader_active_stages; compute bursts stay CS-only
     *    (CS intersects {FS, CS}), graphics stays PR|FS, and VS-only reconnects via FS (not CS!). */
    cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x9003);
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
            VK_ACCESS_2_MEMORY_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COPY_BIT | VK_PIPELINE_STAGE_2_CLEAR_BIT |
                    VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT |
                    VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
                    VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
            0);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.uav_active_stages == 0);
    assert(cl.cmd.shader_active_stages == 0);
    assert(cl.cmd.barrier_chain_count == 1);
    assert(cl.cmd.barrier_chains[0].dst_stages ==
            (VK_PIPELINE_STAGE_2_COPY_BIT |
             VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
             VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));

    /* Compute burst after aliasing barrier keeps ONLY COMPUTE_SHADER_BIT. */
    cl.cmd.uav_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    cl.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_s = all_shader_stages;
    src_a = 0;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, false, false, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0x2222,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* VS-only active after aliasing barrier reconnects via FRAGMENT_SHADER (no COMPUTE pull-in). */
    cl.cmd.uav_active_stages = 0;
    cl.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT;
    cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT;
    src_s = all_shader_stages;
    src_a = 0;
    dst_s = VK_PIPELINE_STAGE_2_COPY_BIT;
    dst_a = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, false, false, false, false, false, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a);
    assert(src_s == (VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT));

    /* 7. Image CO -> FRAGMENT_SHADER (img1) MUST NOT poison buffer barriers or unrelated
     *    image (img2) barriers, while preserving chains on img1 itself and global barriers,
     *    and draining cleanly when img1 transitions away. */
    cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x9004);
    {
        VkImageMemoryBarrier2 img_b;
        memset(&img_b, 0, sizeof(img_b));
        img_b.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
        img_b.srcStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        img_b.srcAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
        img_b.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
        img_b.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
        img_b.oldLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        img_b.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        img_b.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        img_b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        img_b.image = (VkImage)0x3001;
        img_b.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        img_b.subresourceRange.levelCount = VK_REMAINING_MIP_LEVELS;
        img_b.subresourceRange.layerCount = VK_REMAINING_ARRAY_LAYERS;

        d3d12_command_list_barrier_batch_init(&batch);
        d3d12_command_list_barrier_batch_add_layout_transition(&cl, &batch, &img_b);
        d3d12_command_list_barrier_batch_end(&cl, &batch);
        assert(cl.cmd.uav_active_stages == 0);
        assert(cl.cmd.shader_active_stages == 0);
        assert(cl.cmd.barrier_chain_count == 1);

        cl.cmd.uav_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
        cl.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
        cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;

        /* Unrelated buffer SRV -> UAV narrows cleanly to COMPUTE_SHADER_BIT! */
        src_s = all_shader_stages;
        src_a = 0;
        dst_s = all_shader_stages;
        dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
        assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
                false, true, true, true, false, false, VKD3D_BARRIER_SRC_SRV_ONLY,
                VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0x4001,
                &src_s, &src_a, &dst_s, &dst_a));
        assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

        /* Unrelated image img2 UAV -> SRV narrows cleanly to COMPUTE_SHADER_BIT! */
        src_s = all_shader_stages;
        src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
        dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
        dst_a = VK_ACCESS_2_SHADER_READ_BIT;
        d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
                false, false, false, false, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
                VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0x3002,
                &src_s, &src_a, &dst_s, &dst_a);
        assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

        /* Same image img1 ALL_SHADING -> COPY preserves FRAGMENT_SHADER_BIT! */
        src_s = all_shader_stages;
        src_a = 0;
        dst_s = VK_PIPELINE_STAGE_2_COPY_BIT;
        dst_a = VK_ACCESS_2_TRANSFER_READ_BIT;
        d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
                false, false, false, false, false, false, VKD3D_BARRIER_SRC_OTHER,
                VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0x3001,
                &src_s, &src_a, &dst_s, &dst_a);
        assert(src_s == (VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
                VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));

        /* Global Enhanced UAV barrier (AccessBefore == UNORDERED_ACCESS) ignores read-only
         * CO -> FS SRV anchor and keeps compute-burst CS -> CS narrowing intact! */
        src_s = all_shader_stages;
        src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
        dst_s = all_shader_stages;
        dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
        assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
                false, true, true, true, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
                VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
                &src_s, &src_a, &dst_s, &dst_a));
        assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
        assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

        /* Global Enhanced Barrier ALL_SHADING -> COPY also preserves FRAGMENT_SHADER_BIT! */
        src_s = all_shader_stages;
        src_a = 0;
        dst_s = VK_PIPELINE_STAGE_2_COPY_BIT;
        dst_a = VK_ACCESS_2_TRANSFER_READ_BIT;
        d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
                false, false, false, false, false, false, VKD3D_BARRIER_SRC_OTHER,
                VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
                &src_s, &src_a, &dst_s, &dst_a);
        assert(src_s == (VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
                VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));

        /* Full-range layout transition of img1 away from SHADER_READ_ONLY drains its anchor. */
        img_b.srcStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
        img_b.srcAccessMask = 0;
        img_b.dstStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        img_b.dstAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
        img_b.oldLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        img_b.newLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        d3d12_command_list_barrier_batch_init(&batch);
        d3d12_command_list_barrier_batch_add_layout_transition(&cl, &batch, &img_b);
        d3d12_command_list_barrier_batch_end(&cl, &batch);
        assert(cl.cmd.barrier_chain_count == 0);
    }

    /* 8. Deferred pending_uav_dst flush (CS -> PRE_RAST | FRAG via flush_pending_uav_dst_to_batch)
     *    already has CS chained from the earlier CS -> CS barrier and records ZERO stale anchors! */
    cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0x9005);
    cl.cmd.pending_uav_dst_stages =
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    cl.cmd.pending_uav_src_access = VK_ACCESS_2_SHADER_WRITE_BIT;
    cl.cmd.pending_uav_dst_access = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_flush_pending_uav_dst_to_batch(&cl, &batch,
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.barrier_chain_count == 0);
}

static void test_pure_compute_to_gfx_indirect_deferral_and_vuid_partial_flush(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0xA001);
    struct d3d12_command_list_barrier_batch batch;
    const VkPipelineStageFlags2 all_shader_stages =
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    VkPipelineStageFlags2 src_s, dst_s;
    VkAccessFlags2 src_a, dst_a;

    cl.cmd.uav_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    cl.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    d3d12_command_list_barrier_batch_init(&batch);

    /* 1. Pure COMPUTE -> DRAW_INDIRECT (UAV -> INDIRECT_ARGUMENT) defers completely (0 mid-burst barriers). */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
    dst_a = VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0x5001,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == 0 && src_a == 0 && dst_s == 0 && dst_a == 0);
    assert(cl.cmd.pending_uav_dst_stages == VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);
    assert(cl.cmd.pending_uav_dst_unemitted_stages == VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);
    assert(cl.cmd.pending_uav_dst_access == VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT);

    /* 2. Coalesce pure COMPUTE -> FRAGMENT_SHADER (same-layout texture UAV -> PIXEL_SRV) and
     *    COMPUTE -> INDEX_INPUT | VERTEX_ATTRIBUTE_INPUT into the same pending state (still 0 barriers!). */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, false, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0x5002,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == 0 && dst_s == 0);

    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT;
    dst_a = VK_ACCESS_2_INDEX_READ_BIT | VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0x5003,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == 0 && dst_s == 0);

    /* 3. Cross-layout texture barrier (allow_full_dst_deferral == false) with dst = FRAGMENT_SHADER
     *    only (no COMPUTE) MUST NOT defer or invent a fake COMPUTE dst! */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, false, false, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0x5004,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    /* 4. Adversarial §7.1.2 Case B WAR-after-unemitted deferral:
     *    a) When candidate_src contains COMPUTE, stripping FRAGMENT promotes src_access with
     *       SHADER_WRITE so compute writes are made available WITHOUT flushing pending graphics! */
    src_s = all_shader_stages;
    src_a = 0;
    dst_s = VK_PIPELINE_STAGE_2_COPY_BIT;
    dst_a = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, false, false, false, false, false, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0x5002,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(src_a == VK_ACCESS_2_SHADER_WRITE_BIT);
    assert(cl.cmd.pending_uav_dst_stages & VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    /*    b) When candidate_src lacks COMPUTE (orig_src = PRE_RAST | FRAG, only PRE_RAST active),
     *       FRAGMENT MUST be retained in src_stages so has_pending_uav_dst_overlap flushes it! */
    cl.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT;
    src_s = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    src_a = 0;
    dst_s = VK_PIPELINE_STAGE_2_COPY_BIT;
    dst_a = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, false, false, false, false, false, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0x5002,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT));
    assert(d3d12_command_list_has_pending_uav_dst_overlap(&cl, src_s));

    /* 5. VUID-clean partial flush: flush ONLY DRAW_INDIRECT (e.g. compute ExecuteIndirect).
     *    Must emit ONLY INDIRECT_COMMAND_READ_BIT (no SHADER_READ / INDEX_READ / VERTEX_ATTRIBUTE_READ)
     *    and prune INDIRECT_COMMAND_READ_BIT from remaining pending_uav_dst_access! */
    reset_recorded_calls();
    d3d12_command_list_flush_pending_uav_dst_barrier(&cl, VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(g_calls[0].mem[0].srcAccessMask == VK_ACCESS_2_SHADER_WRITE_BIT);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);
    assert(g_calls[0].mem[0].dstAccessMask == VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT);
    assert(!(cl.cmd.pending_uav_dst_stages & VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT));
    assert(!(cl.cmd.pending_uav_dst_unemitted_stages & VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT));
    assert(!(cl.cmd.pending_uav_dst_access & VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT));

    /* 6. Partial subsumption: global CS -> FRAG(SHADER_READ) subsumes FRAGMENT_SHADER_BIT and
     *    prunes SHADER_READ_BIT while leaving INDEX_INPUT | VERTEX_ATTRIBUTE_INPUT intact! */
    d3d12_command_list_subsume_pending_uav_dst_barrier(&cl,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, VK_ACCESS_2_SHADER_READ_BIT);
    assert(cl.cmd.pending_uav_dst_stages ==
            (VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT));
    assert(cl.cmd.pending_uav_dst_unemitted_stages ==
            (VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT));
    assert(cl.cmd.pending_uav_dst_access ==
            (VK_ACCESS_2_INDEX_READ_BIT | VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT));

    /* 7. ALL_GRAPHICS flush (e.g. begin_render_pass) expands to INDEX_INPUT | VERTEX_ATTRIBUTE_INPUT
     *    and emits one coalesced VUID-clean barrier, emptying all pending state. */
    reset_recorded_calls();
    d3d12_command_list_flush_pending_uav_dst_barrier(&cl, VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask ==
            (VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT));
    assert(g_calls[0].mem[0].dstAccessMask ==
            (VK_ACCESS_2_INDEX_READ_BIT | VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT));
    assert(cl.cmd.pending_uav_dst_stages == 0);
    assert(cl.cmd.pending_uav_dst_unemitted_stages == 0);
    assert(cl.cmd.pending_uav_dst_access == 0);
}

static void test_lazy_indirect_compute_patch_gating(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl1 = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0xB001);
    struct d3d12_command_list cl2 = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0xB002);
    struct d3d12_command_list cl_copy = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_COPY,
            VK_QUEUE_TRANSFER_BIT, 0xB003);
    struct d3d12_resource buf;
    VkPipelineStageFlags2 st;
    VkAccessFlags2 ac;

    memset(&buf, 0, sizeof(buf));
    buf.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    buf.desc.Width = 4096;
    buf.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;

    /* Before any compute-patch indirect command runs, legacy INDIRECT_ARGUMENT and enhanced
     * SYNC_EXECUTE_INDIRECT omit COMPUTE_SHADER_BIT / SHADER_READ_BIT and refcount live CLs. */
    st = 0;
    ac = 0;
    vk_access_and_stage_flags_from_d3d12_resource_state(&cl1, &buf,
            D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT, cl1.vk_queue_flags, &st, &ac);
    assert(st == VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);
    assert(ac == VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT);
    assert(dev.live_omitted_indirect_compute_patch_cls == 1);

    /* Enhanced EXECUTE_INDIRECT + ACCESS_COMMON also omits SHADER_READ_BIT until used. */
    st = vk_stage_flags_from_d3d12_barrier(&cl1, D3D12_BARRIER_SYNC_EXECUTE_INDIRECT,
            D3D12_BARRIER_ACCESS_COMMON, &buf);
    ac = vk_access_flags_from_d3d12_barrier(&cl1, D3D12_BARRIER_SYNC_EXECUTE_INDIRECT,
            D3D12_BARRIER_ACCESS_COMMON, &buf);
    assert(st == VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);
    assert(ac == VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT);
    assert(dev.live_omitted_indirect_compute_patch_cls == 1);

    /* Copy-only queue never increments live_omitted_indirect_compute_patch_cls. */
    assert(!d3d12_command_list_uses_indirect_compute_patch(&cl_copy));
    assert(dev.live_omitted_indirect_compute_patch_cls == 1);

    /* First compute-patch indirect execution on cl2 flips device_uses_indirect_compute_patch
     * and emits a one-shot ALL_COMMANDS(MEMORY_WRITE) -> COMPUTE(SHADER_READ) sync barrier. */
    reset_recorded_calls();
    d3d12_command_list_sync_deferred_indirect_compute_patch_cmd(&cl2, cl2.cmd.vk_command_buffer);
    assert(dev.device_uses_indirect_compute_patch == 1);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    assert(g_calls[0].mem[0].srcAccessMask == VK_ACCESS_2_MEMORY_WRITE_BIT);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(g_calls[0].mem[0].dstAccessMask == VK_ACCESS_2_SHADER_READ_BIT);
    /* Second call on same CL is a no-op. */
    d3d12_command_list_sync_deferred_indirect_compute_patch_cmd(&cl2, cl2.cmd.vk_command_buffer);
    assert(g_call_count == 1);

    /* Post-execution WAR drain emits COMPUTE(0) -> ALL_COMMANDS(0) while pre-toggle cl1 is live. */
    cl2.cmd.executed_indirect_compute_patch = true;
    reset_recorded_calls();
    d3d12_command_list_sync_deferred_post_execution(&cl2);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(g_calls[0].mem[0].srcAccessMask == 0);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    assert(g_calls[0].mem[0].dstAccessMask == 0);

    /* After cl1 releases, live_omitted_indirect_compute_patch_cls == 0 and fresh CLs emit 0 syncs
     * while including COMPUTE_SHADER_BIT + SHADER_READ_BIT in INDIRECT_ARGUMENT barriers. */
    d3d12_command_list_release_omitted_feature_stages(&cl1);
    assert(dev.live_omitted_indirect_compute_patch_cls == 0);

    struct d3d12_command_list cl3 = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0xB004);
    st = 0;
    ac = 0;
    vk_access_and_stage_flags_from_d3d12_resource_state(&cl3, &buf,
            D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT, cl3.vk_queue_flags, &st, &ac);
    assert(st == (VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(ac == (VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT | VK_ACCESS_2_SHADER_READ_BIT));

    reset_recorded_calls();
    d3d12_command_list_sync_deferred_indirect_compute_patch_cmd(&cl3, cl3.cmd.vk_command_buffer);
    cl3.cmd.executed_indirect_compute_patch = true;
    d3d12_command_list_sync_deferred_post_execution(&cl3);
    assert(g_call_count == 0);
}

static void test_write_and_attachment_aware_tiler_sync(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0xC001);
    struct d3d12_command_list_barrier_batch batch;
    struct d3d12_resource rt_a, rt_b, dsv_a, dsv_b, rt_reserved, rt_mip;
    struct d3d12_resource placed_a, placed_disjoint, placed_overlap;
    VkRenderingAttachmentInfo color_att, depth_att, stencil_att;
    VkRenderingInfo rp_info;
    VkImageMemoryBarrier2 img_b;
    const struct d3d12_resource *color_arr[1];
    uint32_t i;

    memset(&rt_a, 0, sizeof(rt_a));
    rt_a.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    rt_a.desc.MipLevels = 1;
    rt_a.desc.DepthOrArraySize = 1;
    rt_a.res.vk_image = 0x7001;
    rt_a.flags = VKD3D_RESOURCE_COMMITTED;

    memset(&rt_b, 0, sizeof(rt_b));
    rt_b.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    rt_b.desc.MipLevels = 1;
    rt_b.desc.DepthOrArraySize = 1;
    rt_b.res.vk_image = 0x7002;
    rt_b.flags = VKD3D_RESOURCE_COMMITTED;

    memset(&dsv_a, 0, sizeof(dsv_a));
    dsv_a.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    dsv_a.desc.MipLevels = 1;
    dsv_a.desc.DepthOrArraySize = 1;
    dsv_a.res.vk_image = 0x7003;
    dsv_a.flags = VKD3D_RESOURCE_COMMITTED;

    memset(&dsv_b, 0, sizeof(dsv_b));
    dsv_b.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    dsv_b.desc.MipLevels = 1;
    dsv_b.desc.DepthOrArraySize = 1;
    dsv_b.res.vk_image = 0x7004;
    dsv_b.flags = VKD3D_RESOURCE_COMMITTED;

    memset(&rt_reserved, 0, sizeof(rt_reserved));
    rt_reserved.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    rt_reserved.desc.MipLevels = 1;
    rt_reserved.desc.DepthOrArraySize = 1;
    rt_reserved.res.vk_image = 0x7005;
    rt_reserved.flags = VKD3D_RESOURCE_RESERVED;

    memset(&rt_mip, 0, sizeof(rt_mip));
    rt_mip.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    rt_mip.desc.MipLevels = 4;
    rt_mip.desc.DepthOrArraySize = 1;
    rt_mip.res.vk_image = 0x7006;
    rt_mip.flags = VKD3D_RESOURCE_COMMITTED;

    /* Placed transient frame-graph render targets on the same VkDeviceMemory heap. */
    memset(&placed_a, 0, sizeof(placed_a));
    placed_a.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    placed_a.desc.MipLevels = 1;
    placed_a.desc.DepthOrArraySize = 1;
    placed_a.res.vk_image = 0x7010;
    placed_a.flags = VKD3D_RESOURCE_PLACED;
    placed_a.mem.device_allocation.vk_memory = 0x9900;
    placed_a.mem.offset = 0;
    placed_a.mem.resource.size = 4096;

    memset(&placed_disjoint, 0, sizeof(placed_disjoint));
    placed_disjoint.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    placed_disjoint.desc.MipLevels = 1;
    placed_disjoint.desc.DepthOrArraySize = 1;
    placed_disjoint.res.vk_image = 0x7011;
    placed_disjoint.flags = VKD3D_RESOURCE_PLACED;
    placed_disjoint.mem.device_allocation.vk_memory = 0x9900;
    placed_disjoint.mem.offset = 4096;
    placed_disjoint.mem.resource.size = 4096;

    memset(&placed_overlap, 0, sizeof(placed_overlap));
    placed_overlap.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    placed_overlap.desc.MipLevels = 1;
    placed_overlap.desc.DepthOrArraySize = 1;
    placed_overlap.res.vk_image = 0x7012;
    placed_overlap.flags = VKD3D_RESOURCE_PLACED;
    placed_overlap.mem.device_allocation.vk_memory = 0x9900;
    placed_overlap.mem.offset = 2048;
    placed_overlap.mem.resource.size = 4096;

    /* 1. Write-aware: NULL imageView, STORE_OP_NONE, and read-only DSV layouts record ZERO writes! */
    memset(&color_att, 0, sizeof(color_att));
    memset(&depth_att, 0, sizeof(depth_att));
    memset(&stencil_att, 0, sizeof(stencil_att));
    memset(&rp_info, 0, sizeof(rp_info));
    color_att.imageView = VK_NULL_HANDLE;
    color_att.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    color_att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    depth_att.imageView = 0x201;
    depth_att.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
    depth_att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    stencil_att.imageView = 0x202;
    stencil_att.imageLayout = VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_OPTIMAL;
    stencil_att.storeOp = VK_ATTACHMENT_STORE_OP_NONE;
    rp_info.colorAttachmentCount = 1;
    rp_info.pColorAttachments = &color_att;
    rp_info.pDepthAttachment = &depth_att;
    rp_info.pStencilAttachment = &stencil_att;
    color_arr[0] = &rt_a;
    d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &rp_info, color_arr, 1, &dsv_a);
    assert(cl.cmd.pending_tiler_sync_image_count == 0);
    assert(cl.cmd.pending_tiler_sync_global_stages == 0);

    /* STORE_OP_NONE on color attachment (without resolve) also records zero writes. */
    color_att.imageView = 0x200;
    color_att.storeOp = VK_ATTACHMENT_STORE_OP_NONE;
    rp_info.pDepthAttachment = NULL;
    rp_info.pStencilAttachment = NULL;
    d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &rp_info, color_arr, 1, NULL);
    assert(cl.cmd.pending_tiler_sync_image_count == 0);
    assert(cl.cmd.pending_tiler_sync_global_stages == 0);

    /* STORE_OP_DONT_CARE on writable attachment conservatively records a write. */
    color_att.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &rp_info, color_arr, 1, NULL);
    assert(cl.cmd.pending_tiler_sync_image_count == 1);
    assert(cl.cmd.pending_tiler_sync_images[0].vk_image == rt_a.res.vk_image);

    /* 2. Disjoint render pass (rt_b + dsv_b) emits ZERO SyncTilerWrites! */
    reset_recorded_calls();
    color_arr[0] = &rt_b;
    d3d12_command_list_flush_tiler_renderpass_writes_for_resources(&cl, color_arr, 1, &dsv_b);
    assert(g_call_count == 0);
    assert(cl.cmd.pending_tiler_sync_image_count == 1);

    /* 3. Overlapping render pass (rt_a) flushes ONLY COLOR_ATTACHMENT_OUTPUT and clears rt_a! */
    color_arr[0] = &rt_a;
    d3d12_command_list_flush_tiler_renderpass_writes_for_resources(&cl, color_arr, 1, &dsv_b);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT);
    assert(cl.cmd.pending_tiler_sync_image_count == 0);

    /* 4. Per-image subsumption via VkImageMemoryBarrier2:
     *    Record rt_a (color) + dsv_a (depth+stencil) + rt_mip (4 mips). */
    color_att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    depth_att.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    depth_att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    stencil_att.imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    stencil_att.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    rp_info.pDepthAttachment = &depth_att;
    rp_info.pStencilAttachment = &stencil_att;
    color_arr[0] = &rt_a;
    d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &rp_info, color_arr, 1, &dsv_a);
    color_arr[0] = &rt_mip;
    rp_info.pDepthAttachment = NULL;
    rp_info.pStencilAttachment = NULL;
    d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &rp_info, color_arr, 1, NULL);
    assert(cl.cmd.pending_tiler_sync_image_count == 3);

    /* 4a. rt_a transitions COLOR_ATTACHMENT_OPTIMAL -> SHADER_READ_ONLY_OPTIMAL (levelCount=1 on
     *     single-mip image): subsumes rt_a cleanly! */
    memset(&img_b, 0, sizeof(img_b));
    img_b.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
    img_b.srcStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
    img_b.srcAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
    img_b.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    img_b.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
    img_b.oldLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    img_b.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    img_b.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    img_b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    img_b.image = rt_a.res.vk_image;
    img_b.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    img_b.subresourceRange.levelCount = 1;
    img_b.subresourceRange.layerCount = 1;

    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_layout_transition(&cl, &batch, &img_b);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.pending_tiler_sync_image_count == 2);

    /* 4b. Partial mip barrier (levelCount=1 on 4-mip rt_mip) and transition to GENERAL
     *     MUST NOT subsume rt_mip! */
    img_b.image = rt_mip.res.vk_image;
    d3d12_command_list_subsume_tiler_renderpass_image_write(&cl, &img_b);
    assert(cl.cmd.pending_tiler_sync_image_count == 2);
    img_b.subresourceRange.levelCount = VK_REMAINING_MIP_LEVELS;
    img_b.subresourceRange.layerCount = VK_REMAINING_ARRAY_LAYERS;
    img_b.newLayout = VK_IMAGE_LAYOUT_GENERAL;
    d3d12_command_list_subsume_tiler_renderpass_image_write(&cl, &img_b);
    assert(cl.cmd.pending_tiler_sync_image_count == 2);
    img_b.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    d3d12_command_list_subsume_tiler_renderpass_image_write(&cl, &img_b);
    assert(cl.cmd.pending_tiler_sync_image_count == 1);

    /* 4c. Separate D24S8 aspects: depth-only barrier clears DEPTH but keeps dsv_a pending for STENCIL;
     *     stencil barrier then clears dsv_a completely! */
    img_b.image = dsv_a.res.vk_image;
    img_b.srcStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
            VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    img_b.srcAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    img_b.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    img_b.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
    img_b.oldLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    img_b.newLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
    img_b.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
    d3d12_command_list_subsume_tiler_renderpass_image_write(&cl, &img_b);
    assert(cl.cmd.pending_tiler_sync_image_count == 1);
    assert(cl.cmd.pending_tiler_sync_images[0].aspects == VK_IMAGE_ASPECT_STENCIL_BIT);
    img_b.subresourceRange.aspectMask = VK_IMAGE_ASPECT_STENCIL_BIT;
    d3d12_command_list_subsume_tiler_renderpass_image_write(&cl, &img_b);
    assert(cl.cmd.pending_tiler_sync_image_count == 0);

    /* 5. Placed resources: disjoint offsets in the same heap emit ZERO SyncTilerWrites,
     *    while physically overlapping placed offsets DO flush conservatively! */
    color_arr[0] = &placed_a;
    d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &rp_info, color_arr, 1, NULL);
    assert(cl.cmd.pending_tiler_sync_image_count == 1);
    assert(cl.cmd.pending_tiler_sync_global_stages == 0);
    reset_recorded_calls();
    color_arr[0] = &placed_disjoint;
    d3d12_command_list_flush_tiler_renderpass_writes_for_resources(&cl, color_arr, 1, NULL);
    assert(g_call_count == 0);
    assert(cl.cmd.pending_tiler_sync_image_count == 1);

    color_arr[0] = &placed_overlap;
    d3d12_command_list_flush_tiler_renderpass_writes_for_resources(&cl, color_arr, 1, NULL);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT);
    assert(cl.cmd.pending_tiler_sync_image_count == 0);

    /* 6. Reserved (sparse) resource and incoming reserved attachment fall back conservatively. */
    color_arr[0] = &rt_a;
    d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &rp_info, color_arr, 1, NULL);
    assert(cl.cmd.pending_tiler_sync_image_count == 1);
    reset_recorded_calls();
    color_arr[0] = &rt_reserved;
    d3d12_command_list_flush_tiler_renderpass_writes_for_resources(&cl, color_arr, 1, NULL);
    assert(g_call_count == 1);
    assert(cl.cmd.pending_tiler_sync_image_count == 0);

    d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &rp_info, color_arr, 1, NULL);
    assert(cl.cmd.pending_tiler_sync_global_stages == VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT);
    reset_recorded_calls();
    d3d12_command_list_flush_tiler_renderpass_writes(&cl);
    assert(g_call_count == 1);
    assert(cl.cmd.pending_tiler_sync_global_stages == 0);

    /* 7. Overflow past VKD3D_MAX_PENDING_TILER_SYNC_IMAGES falls back to global conservatively. */
    for (i = 0; i <= VKD3D_MAX_PENDING_TILER_SYNC_IMAGES; i++)
    {
        struct d3d12_resource tmp_rt;
        memset(&tmp_rt, 0, sizeof(tmp_rt));
        tmp_rt.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
        tmp_rt.desc.MipLevels = 1;
        tmp_rt.desc.DepthOrArraySize = 1;
        tmp_rt.res.vk_image = 0x8000 + i;
        tmp_rt.flags = VKD3D_RESOURCE_COMMITTED;
        color_arr[0] = &tmp_rt;
        d3d12_command_list_sync_tiler_renderpass_writes_ex(&cl, &rp_info, color_arr, 1, NULL);
    }
    assert(cl.cmd.pending_tiler_sync_image_count == VKD3D_MAX_PENDING_TILER_SYNC_IMAGES);
    assert(cl.cmd.pending_tiler_sync_global_stages == VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT);
    reset_recorded_calls();
    d3d12_command_list_flush_tiler_renderpass_writes(&cl);
    assert(g_call_count == 1);
    assert(cl.cmd.pending_tiler_sync_image_count == 0);
    assert(cl.cmd.pending_tiler_sync_global_stages == 0);
}

static void test_zero_active_uav_barrier_elision(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0xD001);
    struct d3d12_command_list_barrier_batch batch;
    const VkPipelineStageFlags2 gfx_stages =
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    const VkPipelineStageFlags2 all_shader_stages =
            gfx_stages | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    VkPipelineStageFlags2 src_s, dst_s;
    VkAccessFlags2 src_a, dst_a;

    cl.cmd.uav_active_stages = 0;
    cl.cmd.srv_active_stages = 0;
    cl.cmd.shader_active_stages = 0;
    d3d12_command_list_barrier_batch_init(&batch);

    /* 1. Redundant global UAV -> UAV barrier after uav_active_stages == 0 elides completely
     *    while deferring non-compute dst stages into pending_uav_dst_stages. */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == 0 && src_a == 0 && dst_s == 0 && dst_a == 0);
    assert(cl.cmd.pending_uav_dst_stages == gfx_stages);
    assert(cl.cmd.pending_uav_dst_unemitted_stages == gfx_stages);

    /* 2. Redundant UAV -> COMPUTE|DRAW_INDIRECT (SRV|INDIRECT_ARG) elides immediate COMPUTE
     *    barrier and defers DRAW_INDIRECT into pending_uav_dst_stages. */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == 0 && src_a == 0 && dst_s == 0 && dst_a == 0);
    assert(cl.cmd.pending_uav_dst_stages == (gfx_stages | VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT));
    assert(cl.cmd.pending_uav_dst_access & VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT);

    /* 3. UAV -> UNIFORM_READ on COMPUTE MUST NOT elide (prior global UAV barrier only made
     *    writes visible to SHADER_READ | SHADER_WRITE, not UNIFORM_READ). */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_UNIFORM_READ_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* 4. Cross-layout image transition (allow_full_dst_deferral == false) MUST NOT elide. */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, false, false, false, true, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0x6001,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* 5. Active barrier chain anchor (COPY -> COMPUTE) prevents elision so chain stays intact. */
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_ACCESS_2_SHADER_WRITE_BIT);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(cl.cmd.barrier_chain_count == 1);

    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
}

static void test_copy_dst_deferral_and_vuid_partial_flush(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0xD002);
    struct d3d12_command_list_barrier_batch batch;
    const VkPipelineStageFlags2 gfx_stages =
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    const VkPipelineStageFlags2 all_shader_stages =
            gfx_stages | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    VkPipelineStageFlags2 src_s, dst_s;
    VkAccessFlags2 src_a, dst_a;

    cl.cmd.uav_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    cl.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    d3d12_command_list_barrier_batch_init(&batch);

    /* 1. Cross-layout texture barrier ALL_SHADING/UAV -> COPY|ALL_SHADING (SRV|COPY_SOURCE)
     *    narrows immediate barrier to COMPUTE -> COMPUTE and defers PRE_RAST|FRAG|COPY. */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = all_shader_stages | VK_PIPELINE_STAGE_2_COPY_BIT;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_TRANSFER_READ_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, false, false, false, true, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0x6101,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(src_a == VK_ACCESS_2_SHADER_WRITE_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(dst_a == VK_ACCESS_2_SHADER_READ_BIT);
    assert(cl.cmd.pending_uav_dst_stages == (gfx_stages | VK_PIPELINE_STAGE_2_COPY_BIT));
    assert(cl.cmd.pending_uav_dst_access == (VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_TRANSFER_READ_BIT));

    /* 2. Pure COMPUTE -> COPY (COPY_DEST) with allow_full_dst_deferral == true defers completely. */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COPY_BIT;
    dst_a = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == 0 && src_a == 0 && dst_s == 0 && dst_a == 0);
    assert(cl.cmd.pending_uav_dst_unemitted_stages == VK_PIPELINE_STAGE_2_COPY_BIT);
    assert(cl.cmd.pending_uav_dst_access ==
            (VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_TRANSFER_READ_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT));

    /* 3. VUID-clean partial flush of COPY_BIT (via ALL_TRANSFER_BIT expansion) emits ONLY
     *    TRANSFER_READ | TRANSFER_WRITE and leaves PRE_RAST|FRAG intact without transfer bits. */
    assert(d3d12_command_list_has_pending_uav_dst_overlap(&cl, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT));
    reset_recorded_calls();
    d3d12_command_list_flush_pending_uav_dst_barrier(&cl, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(g_calls[0].mem[0].srcAccessMask == VK_ACCESS_2_SHADER_WRITE_BIT);
    assert(g_calls[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_COPY_BIT);
    assert(g_calls[0].mem[0].dstAccessMask ==
            (VK_ACCESS_2_TRANSFER_READ_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT));
    assert(cl.cmd.pending_uav_dst_stages == gfx_stages);
    assert(cl.cmd.pending_uav_dst_unemitted_stages == 0);
    assert(cl.cmd.pending_uav_dst_access == VK_ACCESS_2_SHADER_READ_BIT);

    /* 4. Remaining ALL_GRAPHICS flush emits ONLY shader read access (no transfer bits). */
    reset_recorded_calls();
    d3d12_command_list_flush_pending_uav_dst_barrier(&cl, VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT);
    assert(g_call_count == 1 && g_calls[0].mem_count == 1);
    assert(g_calls[0].mem[0].dstStageMask == gfx_stages);
    assert(!(g_calls[0].mem[0].dstAccessMask &
            (VK_ACCESS_2_TRANSFER_READ_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT)));
    assert(cl.cmd.pending_uav_dst_stages == 0);
}

static void test_copy_and_draw_indirect_war_narrowing(void)
{
    struct d3d12_device dev = make_full_device();
    struct d3d12_command_list cl = make_cl(&dev, D3D12_COMMAND_LIST_TYPE_DIRECT,
            VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 0xD003);
    struct d3d12_command_list_barrier_batch batch;
    const VkPipelineStageFlags2 gfx_stages =
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    const VkPipelineStageFlags2 all_shader_stages =
            gfx_stages | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    VkPipelineStageFlags2 src_s, dst_s;
    VkAccessFlags2 src_a, dst_a;

    /* 1. Global COPY -> ALL_COMMANDS drains COPY_BIT from shader_active_stages. */
    cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT |
            VK_PIPELINE_STAGE_2_COPY_BIT | VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_COPY_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT,
            VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
            VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(!(cl.cmd.shader_active_stages & VK_PIPELINE_STAGE_2_COPY_BIT));
    assert(cl.cmd.shader_active_stages & VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);

    /* 2. Cross-layout texture WAR COPY|ALL_SHADING -> ALL_SHADING (SRV|COPY_SOURCE -> UAV)
     *    strips inactive COPY_BIT and narrows to COMPUTE -> COMPUTE + deferred PRE_RAST|FRAG. */
    cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    cl.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    cl.cmd.uav_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_s = all_shader_stages | VK_PIPELINE_STAGE_2_COPY_BIT;
    src_a = 0;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, false, false, false, true, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0x6201,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(cl.cmd.pending_uav_dst_stages == gfx_stages);

    /* 3. When COPY_BIT IS active in shader_active_stages, COPY_BIT is retained. */
    cl.cmd.pending_uav_dst_stages = 0;
    cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_COPY_BIT;
    src_s = all_shader_stages | VK_PIPELINE_STAGE_2_COPY_BIT;
    src_a = 0;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, false, false, false, true, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0x6202,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_COPY_BIT));
    assert(dst_s == all_shader_stages);

    /* 4. Global DRAW_INDIRECT -> ALL_SHADING (INDIRECT_ARG -> UAV) when DRAW_INDIRECT is active
     *    narrows dst to COMPUTE and defers PRE_RAST|FRAG via allow_war_dst_chain. */
    cl.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
    src_s = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
    src_a = 0;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(cl.cmd.pending_uav_dst_stages == gfx_stages);

    /* 5. After DRAW_INDIRECT -> COMPUTE drains DRAW_INDIRECT into shader_compute_chained_stages,
     *    a later DRAW_INDIRECT -> COPY (omitting COMPUTE) still retains DRAW_INDIRECT. */
    d3d12_command_list_barrier_batch_init(&batch);
    d3d12_command_list_barrier_batch_add_global_transition(&cl, &batch,
            VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT, 0,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
            VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT);
    d3d12_command_list_barrier_batch_end(&cl, &batch);
    assert(!(cl.cmd.shader_active_stages & VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT));
    assert(cl.cmd.shader_compute_chained_stages & VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);

    src_s = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
    src_a = 0;
    dst_s = VK_PIPELINE_STAGE_2_COPY_BIT;
    dst_a = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a);
    assert(src_s == VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);

    /* 6. Once DRAW_INDIRECT is fully drained (neither active nor compute-chained, no pending
     *    DRAW_INDIRECT deferral, no chain anchor), DRAW_INDIRECT -> ALL_SHADING elides completely. */
    cl.cmd.shader_active_stages = 0;
    cl.cmd.shader_compute_chained_stages = 0;
    cl.cmd.srv_active_stages = 0;
    cl.cmd.srv_compute_chained_stages = 0;
    cl.cmd.uav_active_stages = 0;
    cl.cmd.pending_uav_dst_stages = 0;
    cl.cmd.barrier_chain_count = 0;
    src_s = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
    src_a = 0;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == 0 && src_a == 0 && dst_s == 0 && dst_a == 0);

    /* 7. If pending_uav_dst_stages holds DRAW_INDIRECT, it MUST NOT elide. */
    cl.cmd.pending_uav_dst_stages = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
    src_s = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
    src_a = 0;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    d3d12_command_list_narrow_compute_burst_barrier(&cl, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a);
    assert(src_s == VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT);

    /* 8. Emitted COPY deferral (not in pending_uav_dst_unemitted_stages) does NOT trigger a
     *    mid-burst flush when a subsequent barrier's srcStageMask already includes COMPUTE,
     *    whereas an unemitted COPY deferral or a COPY-only barrier (no COMPUTE) DOES flush. */
    cl.cmd.pending_uav_dst_stages = VK_PIPELINE_STAGE_2_COPY_BIT;
    cl.cmd.pending_uav_dst_unemitted_stages = 0;
    cl.cmd.pending_rtas_war_src_stages = 0;
    assert(d3d12_command_list_barrier_pending_uav_flush_stages(&cl,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_COPY_BIT) == 0);
    assert(d3d12_command_list_barrier_pending_uav_flush_stages(&cl,
            VK_PIPELINE_STAGE_2_COPY_BIT) == VK_PIPELINE_STAGE_2_COPY_BIT);

    cl.cmd.pending_uav_dst_unemitted_stages = VK_PIPELINE_STAGE_2_COPY_BIT;
    assert(d3d12_command_list_barrier_pending_uav_flush_stages(&cl,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_COPY_BIT) ==
            VK_PIPELINE_STAGE_2_COPY_BIT);
}

int main(void)
{
    test_lazy_feature_gating();
    test_buffer_barrier_batching_and_chaining();
    test_shader_read_barrier_scopes();
    test_legacy_resource_state_filtering();
    test_enhanced_barrier_access_common_and_filtering();
    test_pending_uav_flush_and_renderpass_hygiene();
    test_deferred_post_execution_and_rtas_uav_gating();
    test_aliasing_and_clear_uav_barriers();
    test_compute_burst_uav_image_and_layout_split();
    test_read_stage_clearing_and_pending_rtas_war();
    test_barrier_dst_chain_tracking();
    test_pure_compute_to_gfx_indirect_deferral_and_vuid_partial_flush();
    test_lazy_indirect_compute_patch_gating();
    test_write_and_attachment_aware_tiler_sync();
    test_zero_active_uav_barrier_elision();
    test_copy_dst_deferral_and_vuid_partial_flush();
    test_copy_and_draw_indirect_war_narrowing();
    printf("All explicit barrier tests passed.\n");
    return 0;
}
