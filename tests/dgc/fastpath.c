#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint32_t UINT;
typedef uint64_t UINT64;
typedef uint32_t VkBool32;
typedef uint32_t VkFlags;
typedef uint64_t VkDeviceSize;
typedef uint64_t VkDeviceAddress;
typedef int32_t HRESULT;
typedef void *VkDevice;
typedef void *VkCommandBuffer;
typedef void *VkPipeline;
typedef void *VkPipelineLayout;
typedef void *VkBuffer;
typedef void *VkIndirectCommandsLayoutEXT;
typedef uint32_t VkShaderStageFlags;
typedef uint32_t VkPrimitiveTopology;
typedef uint64_t VkPipelineStageFlags2;
typedef uint64_t VkAccessFlags2;

#define VK_NULL_HANDLE NULL
#define VK_FALSE 0u
#define VK_TRUE 1u
#define S_OK 0
#define E_OUTOFMEMORY (-2147024882)
#define E_NOTIMPL (-2147467263)
#define SUCCEEDED(hr) ((hr) >= 0)
#define FAILED(hr) ((hr) < 0)
#define max(a, b) ((a) > (b) ? (a) : (b))

#define D3D12_MAX_ROOT_COST 64
#define D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT 32

#define VKD3D_DYNAMIC_STATE_VERTEX_BUFFER_STRIDE (1u << 0)
#define VKD3D_DYNAMIC_STATE_VIEWPORT (1u << 1)
#define VKD3D_PIPELINE_DIRTY_STATIC_SAMPLER_SET (1u << 1)
#define VKD3D_PIPELINE_DIRTY_HOISTED_DESCRIPTORS (1u << 2)
#define VKD3D_PIPELINE_DIRTY_INLINE_REDZONE (1u << 3)
#define VKD3D_RENDERING_ACTIVE (1u << 0)
#define VKD3D_ROOT_SIGNATURE_HEAP_REDZONE_STYLE_INLINE 1u

#define VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2 1
#define VK_STRUCTURE_TYPE_GENERATED_COMMANDS_PIPELINE_INFO_EXT 2
#define VK_STRUCTURE_TYPE_GENERATED_COMMANDS_MEMORY_REQUIREMENTS_INFO_EXT 3
#define VK_STRUCTURE_TYPE_GENERATED_COMMANDS_INFO_EXT 4
#define VK_STRUCTURE_TYPE_DEPENDENCY_INFO 5
#define VK_STRUCTURE_TYPE_MEMORY_BARRIER_2 6

#define VK_SHADER_STAGE_VERTEX_BIT (1u << 0)
#define VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT (1u << 1)
#define VK_SHADER_STAGE_FRAGMENT_BIT (1u << 4)
#define VK_SHADER_STAGE_COMPUTE_BIT (1u << 5)
#define VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST 3u
#define VK_PRIMITIVE_TOPOLOGY_PATCH_LIST 10u

#define VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT (1ull << 11)
#define VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT (1ull << 1)
#define VK_ACCESS_2_SHADER_WRITE_BIT (1ull << 6)
#define VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT (1ull << 0)

#define WARN(...) do { } while (0)
#define FIXME(...) do { } while (0)
#define VK_CALL(x) (vk_procs->x)

enum vkd3d_pipeline_type
{
    VKD3D_PIPELINE_TYPE_NONE = 0,
    VKD3D_PIPELINE_TYPE_GRAPHICS,
    VKD3D_PIPELINE_TYPE_MESH_GRAPHICS,
    VKD3D_PIPELINE_TYPE_COMPUTE,
};

enum vkd3d_scratch_pool_kind
{
    VKD3D_SCRATCH_POOL_KIND_DEVICE_STORAGE = 0,
    VKD3D_SCRATCH_POOL_KIND_INDIRECT_PREPROCESS,
};

enum vkd3d_predicate_command_type
{
    VKD3D_PREDICATE_COMMAND_DRAW_INDIRECT = 0,
    VKD3D_PREDICATE_COMMAND_DRAW_INDIRECT_COUNT,
};

typedef enum D3D12_INDIRECT_ARGUMENT_TYPE
{
    D3D12_INDIRECT_ARGUMENT_TYPE_DRAW = 0,
    D3D12_INDIRECT_ARGUMENT_TYPE_DRAW_INDEXED,
    D3D12_INDIRECT_ARGUMENT_TYPE_DISPATCH,
    D3D12_INDIRECT_ARGUMENT_TYPE_VERTEX_BUFFER_VIEW,
    D3D12_INDIRECT_ARGUMENT_TYPE_INDEX_BUFFER_VIEW,
    D3D12_INDIRECT_ARGUMENT_TYPE_CONSTANT,
    D3D12_INDIRECT_ARGUMENT_TYPE_CONSTANT_BUFFER_VIEW,
    D3D12_INDIRECT_ARGUMENT_TYPE_SHADER_RESOURCE_VIEW,
    D3D12_INDIRECT_ARGUMENT_TYPE_UNORDERED_ACCESS_VIEW,
    D3D12_INDIRECT_ARGUMENT_TYPE_DISPATCH_MESH,
    D3D12_INDIRECT_ARGUMENT_TYPE_INCREMENTING_CONSTANT,
} D3D12_INDIRECT_ARGUMENT_TYPE;

typedef struct D3D12_INDIRECT_ARGUMENT_DESC
{
    D3D12_INDIRECT_ARGUMENT_TYPE Type;
    union
    {
        struct { UINT Slot; } VertexBuffer;
        struct { UINT RootParameterIndex; UINT DestOffsetIn32BitValues; UINT Num32BitValuesToSet; } Constant;
        struct { UINT RootParameterIndex; UINT DestOffsetIn32BitValues; } IncrementingConstant;
        struct { UINT RootParameterIndex; } ConstantBufferView;
        struct { UINT RootParameterIndex; } ShaderResourceView;
        struct { UINT RootParameterIndex; } UnorderedAccessView;
    };
} D3D12_INDIRECT_ARGUMENT_DESC;

typedef struct D3D12_COMMAND_SIGNATURE_DESC
{
    UINT ByteStride;
    UINT NumArgumentDescs;
    const D3D12_INDIRECT_ARGUMENT_DESC *pArgumentDescs;
} D3D12_COMMAND_SIGNATURE_DESC;

typedef struct VkMemoryRequirements
{
    VkDeviceSize size;
    VkDeviceSize alignment;
    uint32_t memoryTypeBits;
} VkMemoryRequirements;

typedef struct VkMemoryRequirements2
{
    uint32_t sType;
    void *pNext;
    VkMemoryRequirements memoryRequirements;
} VkMemoryRequirements2;

typedef struct VkGeneratedCommandsPipelineInfoEXT
{
    uint32_t sType;
    void *pNext;
    VkPipeline pipeline;
} VkGeneratedCommandsPipelineInfoEXT;

typedef struct VkGeneratedCommandsMemoryRequirementsInfoEXT
{
    uint32_t sType;
    const void *pNext;
    VkIndirectCommandsLayoutEXT indirectCommandsLayout;
    uint32_t maxSequenceCount;
} VkGeneratedCommandsMemoryRequirementsInfoEXT;

typedef struct VkGeneratedCommandsInfoEXT
{
    uint32_t sType;
    const void *pNext;
    VkShaderStageFlags shaderStages;
    VkIndirectCommandsLayoutEXT indirectCommandsLayout;
    VkDeviceAddress indirectAddress;
    VkDeviceSize indirectAddressSize;
    VkDeviceAddress preprocessAddress;
    VkDeviceSize preprocessSize;
    uint32_t maxSequenceCount;
    VkDeviceAddress sequenceCountAddress;
} VkGeneratedCommandsInfoEXT;

typedef struct VkMemoryBarrier2
{
    uint32_t sType;
    const void *pNext;
    VkPipelineStageFlags2 srcStageMask;
    VkAccessFlags2 srcAccessMask;
    VkPipelineStageFlags2 dstStageMask;
    VkAccessFlags2 dstAccessMask;
} VkMemoryBarrier2;

typedef struct VkDependencyInfo
{
    uint32_t sType;
    const void *pNext;
    VkFlags dependencyFlags;
    uint32_t memoryBarrierCount;
    const VkMemoryBarrier2 *pMemoryBarriers;
} VkDependencyInfo;

struct vkd3d_scratch_allocation
{
    VkBuffer buffer;
    VkDeviceSize offset;
    VkDeviceAddress va;
};

union vkd3d_predicate_command_direct_args
{
    uint32_t draw_count;
};

struct vkd3d_execute_indirect_args
{
    VkDeviceAddress template_va;
    VkDeviceAddress api_buffer_va;
    VkDeviceAddress device_generated_commands_va;
    VkDeviceAddress indirect_count_va;
    VkDeviceAddress dst_indirect_count_va;
    uint32_t api_buffer_word_stride;
    uint32_t device_generated_commands_word_stride;
    uint32_t debug_tag;
    uint32_t implicit_instance;
};

struct d3d12_root_signature
{
    uint64_t descriptor_table_mask;
    uint64_t root_descriptor_raw_va_mask;
    uint64_t root_descriptor_push_mask;
    uint64_t root_constant_mask;
    struct
    {
        uint32_t redzone_style;
    } heap;
};

struct vkd3d_pipeline_bindings
{
    const struct d3d12_root_signature *root_signature;
    uint32_t dirty_flags;
    uint64_t root_descriptor_dirty_mask;
    uint64_t root_constant_dirty_mask;
    uint64_t descriptor_table_dirty_mask;
    uint64_t legacy_descriptor_set_dirty_mask;
};

struct vkd3d_dynamic_state
{
    uint32_t active_flags;
    uint32_t dirty_flags;
    uint32_t dirty_vbos;
    uint32_t view_mask;
    VkPrimitiveTopology vk_primitive_topology;
    VkBuffer vertex_buffers[D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT];
    VkDeviceSize vertex_strides[D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT];
    VkDeviceSize vertex_offsets[D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT];
    VkDeviceSize vertex_sizes[D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT];
};

struct vkd3d_index_buffer
{
    VkBuffer buffer;
    bool is_dirty;
};

struct d3d12_pipeline_state
{
    enum vkd3d_pipeline_type pipeline_type;
    struct
    {
        VkPipeline vk_pipeline;
    } compute;
    struct
    {
        VkShaderStageFlags stage_flags;
        struct
        {
            bool dynamic_mask;
        } multiview;
    } graphics;
};

struct d3d12_resource
{
    struct
    {
        VkDeviceAddress va;
    } res;
};

struct d3d12_command_signature
{
    D3D12_COMMAND_SIGNATURE_DESC desc;
    enum vkd3d_pipeline_type pipeline_type;
    struct
    {
        struct
        {
            VkDeviceAddress buffer_va;
            VkIndirectCommandsLayoutEXT layout_implicit;
            VkIndirectCommandsLayoutEXT layout_preprocess;
            uint32_t stride;
            struct
            {
                VkPipeline vk_pipeline;
                VkPipelineLayout vk_pipeline_layout;
            } pipeline;
        } dgc;
    } state_template;
};

struct vkd3d_dgc_batch_draw
{
    struct d3d12_pipeline_state *state;
    struct d3d12_command_signature *signature;
    struct d3d12_resource *arg_buffer;
    UINT64 arg_buffer_offset;
    struct d3d12_resource *count_buffer;
    UINT64 count_buffer_offset;
    uint32_t max_command_count;
    struct vkd3d_dynamic_state dynamic_state;
    struct vkd3d_pipeline_bindings graphics_bindings;
    struct vkd3d_index_buffer index_buffer;
    VkDeviceAddress preprocess_va;
    VkDeviceSize preprocess_size;
};

struct d3d12_command_list;
struct d3d12_command_allocator
{
    int dummy;
};

struct vkd3d_vk_device_procs
{
    void (*vkGetGeneratedCommandsMemoryRequirementsEXT)(VkDevice, const VkGeneratedCommandsMemoryRequirementsInfoEXT *, VkMemoryRequirements2 *);
    void (*vkCmdPreprocessGeneratedCommandsEXT)(VkCommandBuffer, const VkGeneratedCommandsInfoEXT *, VkCommandBuffer);
    void (*vkCmdExecuteGeneratedCommandsEXT)(VkCommandBuffer, VkBool32, const VkGeneratedCommandsInfoEXT *);
    void (*vkCmdBindPipeline)(VkCommandBuffer, uint32_t, VkPipeline);
    void (*vkCmdDispatch)(VkCommandBuffer, uint32_t, uint32_t, uint32_t);
    void (*vkCmdPipelineBarrier2)(VkCommandBuffer, const VkDependencyInfo *);
};

#define VK_PIPELINE_BIND_POINT_COMPUTE 1u

struct d3d12_device
{
    VkDevice vk_device;
    struct vkd3d_vk_device_procs vk_procs;
    struct
    {
        struct
        {
            bool deviceGeneratedCommands;
        } device_generated_commands_features;
        struct
        {
            uint32_t maxIndirectSequenceCount;
        } device_generated_commands_properties;
        bool tile_based_renderer;
    } device_info;
    uint32_t live_omitted_dgc_preprocess_cls;
    struct
    {
        bool tiler_suspend_resume;
        bool tiler_renderpass_barriers;
    } workarounds;
};

struct vkd3d_indirect_meta
{
    bool need_compute_to_indirect_barrier;
    bool need_preprocess_barrier;
};

struct d3d12_command_list
{
    struct d3d12_device *device;
    struct d3d12_command_allocator *allocator;
    struct d3d12_pipeline_state *state;
    VkPipeline current_pipeline;
    VkPipeline command_buffer_pipeline;
    struct vkd3d_dynamic_state dynamic_state;
    struct vkd3d_index_buffer index_buffer;
    struct vkd3d_pipeline_bindings graphics_bindings;
    struct vkd3d_pipeline_bindings compute_bindings;
    struct
    {
        struct
        {
            struct
            {
                void *heap;
            } resource;
        } buffers;
    } descriptor_heap;
    struct
    {
        void *format;
    } dsv;
    struct
    {
        VkDeviceAddress va;
        bool enabled_on_command_buffer;
    } predication;
    struct
    {
        uint32_t state_flags;
    } rendering_info;
    struct
    {
        VkCommandBuffer vk_command_buffer;
        VkCommandBuffer vk_post_indirect_barrier_commands;
        struct vkd3d_indirect_meta *indirect_meta;
        struct
        {
            bool block_resume;
        } suspend_resume;
        bool omitted_dgc_preprocess;
        bool synced_deferred_dgc_preprocess;
    } cmd;
    struct
    {
        struct vkd3d_dgc_batch_draw *draws;
        size_t draws_size;
        size_t draws_count;
    } dgc_batch;
};

/* Spy counters and fake driver state */
static struct
{
    VkDeviceSize preprocess_size_explicit;
    VkDeviceSize preprocess_size_implicit;
    VkPipeline fake_gfx_pipeline;
    uint32_t query_req_calls;
    uint32_t preprocess_calls;
    uint32_t execute_calls;
    VkBool32 last_is_preprocessed;
    VkGeneratedCommandsInfoEXT last_exec_info;
    uint32_t consider_new_sequence_calls;
    uint32_t alloc_post_indirect_cb_calls;
    uint32_t alloc_scratch_calls;
    uint32_t invalidate_pipeline_calls;
    bool last_invalidate_pipeline_meta;
    uint32_t set_root_descriptor_calls;
    uint32_t set_root_constants_calls;
    bool qa_checks;
} spy;

static VkCommandBuffer fake_main_cb = (VkCommandBuffer)(uintptr_t)0x1001;
static VkCommandBuffer fake_post_cb = (VkCommandBuffer)(uintptr_t)0x1002;
static VkIndirectCommandsLayoutEXT fake_layout_implicit = (VkIndirectCommandsLayoutEXT)(uintptr_t)0x2001;
static VkIndirectCommandsLayoutEXT fake_layout_preprocess = (VkIndirectCommandsLayoutEXT)(uintptr_t)0x2002;
static VkPipeline fake_gfx_pso_handle = (VkPipeline)(uintptr_t)0x3001;
static VkPipeline fake_cs_pso_handle = (VkPipeline)(uintptr_t)0x3002;

static bool vkd3d_descriptor_debug_active_instruction_qa_checks(void)
{
    return spy.qa_checks;
}

static bool vkd3d_array_reserve(void **elements, size_t *capacity, size_t element_count, size_t element_size)
{
    if (*capacity >= element_count)
        return true;
    size_t new_cap = *capacity ? *capacity * 2 : 8;
    while (new_cap < element_count)
        new_cap *= 2;
    void *p = realloc(*elements, new_cap * element_size);
    assert(p);
    *elements = p;
    *capacity = new_cap;
    return true;
}

static uint32_t vkd3d_atomic_uint32_load_explicit(uint32_t *target, int order)
{
    (void)order;
    return *target;
}

static uint32_t vkd3d_atomic_uint32_increment(uint32_t *target, int order)
{
    (void)order;
    return ++(*target);
}
#define vkd3d_memory_order_relaxed 0
#define vkd3d_memory_order_acquire 1

static void d3d12_command_list_sync_deferred_dgc_preprocess_cmd(struct d3d12_command_list *list,
        VkCommandBuffer cmd_buffer)
{
    (void)cmd_buffer;
    list->cmd.synced_deferred_dgc_preprocess = true;
}

static void d3d12_command_list_invalidate_current_pipeline(struct d3d12_command_list *list, bool meta_shader)
{
    spy.invalidate_pipeline_calls++;
    spy.last_invalidate_pipeline_meta = meta_shader;
    list->current_pipeline = VK_NULL_HANDLE;
    if (meta_shader)
    {
        list->dynamic_state.active_flags = 0;
        list->command_buffer_pipeline = VK_NULL_HANDLE;
    }
}

static void d3d12_command_list_set_root_descriptor(struct d3d12_command_list *list,
        struct vkd3d_pipeline_bindings *bindings, uint32_t index, VkDeviceAddress va)
{
    (void)list; (void)va;
    spy.set_root_descriptor_calls++;
    bindings->root_descriptor_dirty_mask |= 1ull << index;
}

static void d3d12_command_list_set_root_constants(struct d3d12_command_list *list,
        struct vkd3d_pipeline_bindings *bindings, uint32_t index, uint32_t offset, uint32_t count, const uint32_t *values)
{
    (void)list; (void)offset; (void)count; (void)values;
    spy.set_root_constants_calls++;
    bindings->root_constant_dirty_mask |= 1ull << index;
}

static VkPipeline d3d12_pipeline_state_get_pipeline(struct d3d12_pipeline_state *state,
        const struct vkd3d_dynamic_state *dyn, void *dsv_format, uint32_t *active_flags)
{
    (void)state; (void)dyn; (void)dsv_format;
    *active_flags = VKD3D_DYNAMIC_STATE_VERTEX_BUFFER_STRIDE | VKD3D_DYNAMIC_STATE_VIEWPORT;
    return spy.fake_gfx_pipeline;
}

static VkPipeline d3d12_pipeline_state_get_or_create_pipeline(struct d3d12_pipeline_state *state,
        const struct vkd3d_dynamic_state *dyn, void *dsv_format, uint32_t *active_flags)
{
    return d3d12_pipeline_state_get_pipeline(state, dyn, dsv_format, active_flags);
}

static void d3d12_command_list_consider_new_sequence(struct d3d12_command_list *list)
{
    (void)list;
    spy.consider_new_sequence_calls++;
}

static void d3d12_command_list_flush_dgc_batch(struct d3d12_command_list *list)
{
    (void)list;
}

static bool d3d12_command_list_update_compute_pipeline(struct d3d12_command_list *list)
{
    list->current_pipeline = list->state->compute.vk_pipeline;
    list->command_buffer_pipeline = list->current_pipeline;
    return true;
}

static void d3d12_command_list_promote_dsv_layout(struct d3d12_command_list *list)
{
    (void)list;
}

static bool d3d12_command_list_update_graphics_pipeline(struct d3d12_command_list *list, enum vkd3d_pipeline_type type)
{
    (void)type;
    list->current_pipeline = spy.fake_gfx_pipeline;
    list->command_buffer_pipeline = spy.fake_gfx_pipeline;
    return true;
}

static bool d3d12_command_list_begin_render_pass(struct d3d12_command_list *list, enum vkd3d_pipeline_type type)
{
    (void)type;
    list->rendering_info.state_flags |= VKD3D_RENDERING_ACTIVE;
    return true;
}

static void d3d12_command_list_end_current_render_pass(struct d3d12_command_list *list, bool suspend)
{
    (void)suspend;
    list->rendering_info.state_flags &= ~VKD3D_RENDERING_ACTIVE;
}

static void d3d12_command_list_update_dynamic_state(struct d3d12_command_list *list) { (void)list; }
static void d3d12_command_list_update_descriptors(struct d3d12_command_list *list) { (void)list; }
static bool d3d12_command_list_update_compute_state(struct d3d12_command_list *list) { (void)list; return true; }
static bool d3d12_command_list_update_index_buffer(struct d3d12_command_list *list) { (void)list; return true; }
static void d3d12_command_list_update_conditional_rendering_state(struct d3d12_command_list *list, bool pause) { (void)list; (void)pause; }
static void d3d12_command_list_emit_predicated_command(struct d3d12_command_list *list,
        enum vkd3d_predicate_command_type type, VkDeviceAddress count_va,
        const union vkd3d_predicate_command_direct_args *args, struct vkd3d_scratch_allocation *alloc)
{
    (void)list; (void)type; (void)count_va; (void)args;
    memset(alloc, 0, sizeof(*alloc));
}
static void d3d12_command_list_meta_push_data(struct d3d12_command_list *list,
        VkCommandBuffer cb, VkPipelineLayout layout, VkShaderStageFlags stages, uint32_t size, const void *data)
{
    (void)list; (void)cb; (void)layout; (void)stages; (void)size; (void)data;
}
static void d3d12_command_list_debug_mark_begin_region(struct d3d12_command_list *list, const char *name) { (void)list; (void)name; }
static void d3d12_command_list_debug_mark_end_region(struct d3d12_command_list *list) { (void)list; }

static void d3d12_command_allocator_allocate_init_post_indirect_command_buffer(
        struct d3d12_command_allocator *allocator, struct d3d12_command_list *list)
{
    (void)allocator;
    spy.alloc_post_indirect_cb_calls++;
    if (!list->cmd.vk_post_indirect_barrier_commands)
        list->cmd.vk_post_indirect_barrier_commands = fake_post_cb;
}

static bool d3d12_command_allocator_allocate_scratch_memory(struct d3d12_command_allocator *allocator,
        enum vkd3d_scratch_pool_kind kind, VkDeviceSize size, VkDeviceSize alignment,
        uint32_t memory_types, struct vkd3d_scratch_allocation *allocation)
{
    (void)allocator; (void)kind; (void)alignment; (void)memory_types;
    spy.alloc_scratch_calls++;
    allocation->buffer = (VkBuffer)(uintptr_t)0x9001;
    allocation->offset = 0;
    allocation->va = size ? 0x100000ull : 0x200000ull;
    return true;
}

static HRESULT d3d12_command_signature_allocate_stream_memory_for_list(
        struct d3d12_command_list *list, struct d3d12_command_signature *signature,
        uint32_t max_command_count, struct vkd3d_scratch_allocation *allocation)
{
    (void)list; (void)signature; (void)max_command_count;
    allocation->buffer = (VkBuffer)(uintptr_t)0x9002;
    allocation->offset = 0;
    allocation->va = 0x300000ull;
    return S_OK;
}

static void fake_get_mem_req(VkDevice dev, const VkGeneratedCommandsMemoryRequirementsInfoEXT *info, VkMemoryRequirements2 *req)
{
    (void)dev;
    spy.query_req_calls++;
    req->memoryRequirements.alignment = 16;
    req->memoryRequirements.memoryTypeBits = 1;
    req->memoryRequirements.size = info->indirectCommandsLayout == fake_layout_preprocess
            ? spy.preprocess_size_explicit
            : spy.preprocess_size_implicit;
}

static void fake_preprocess(VkCommandBuffer cb, const VkGeneratedCommandsInfoEXT *info, VkCommandBuffer state_cb)
{
    (void)cb; (void)info; (void)state_cb;
    spy.preprocess_calls++;
}

static void fake_execute(VkCommandBuffer cb, VkBool32 is_preprocessed, const VkGeneratedCommandsInfoEXT *info)
{
    (void)cb;
    spy.execute_calls++;
    spy.last_is_preprocessed = is_preprocessed;
    spy.last_exec_info = *info;
}

static void fake_bind_pipeline(VkCommandBuffer cb, uint32_t bp, VkPipeline p) { (void)cb; (void)bp; (void)p; }
static void fake_dispatch(VkCommandBuffer cb, uint32_t x, uint32_t y, uint32_t z) { (void)cb; (void)x; (void)y; (void)z; }
static void fake_barrier(VkCommandBuffer cb, const VkDependencyInfo *dep) { (void)cb; (void)dep; }

#include "functions.h"

static void init_fixture(struct d3d12_device *dev, struct d3d12_command_allocator *alloc,
        struct vkd3d_indirect_meta *meta, struct d3d12_command_list *list,
        struct d3d12_pipeline_state *pso, struct d3d12_root_signature *gfx_rs,
        struct d3d12_root_signature *cs_rs)
{
    memset(&spy, 0, sizeof(spy));
    memset(dev, 0, sizeof(*dev));
    memset(alloc, 0, sizeof(*alloc));
    memset(meta, 0, sizeof(*meta));
    memset(list, 0, sizeof(*list));
    memset(pso, 0, sizeof(*pso));
    memset(gfx_rs, 0, sizeof(*gfx_rs));
    memset(cs_rs, 0, sizeof(*cs_rs));

    spy.fake_gfx_pipeline = fake_gfx_pso_handle;

    dev->device_info.device_generated_commands_properties.maxIndirectSequenceCount = 65536;
    dev->vk_procs.vkGetGeneratedCommandsMemoryRequirementsEXT = fake_get_mem_req;
    dev->vk_procs.vkCmdPreprocessGeneratedCommandsEXT = fake_preprocess;
    dev->vk_procs.vkCmdExecuteGeneratedCommandsEXT = fake_execute;
    dev->vk_procs.vkCmdBindPipeline = fake_bind_pipeline;
    dev->vk_procs.vkCmdDispatch = fake_dispatch;
    dev->vk_procs.vkCmdPipelineBarrier2 = fake_barrier;

    gfx_rs->descriptor_table_mask = 0x30ull;
    gfx_rs->root_descriptor_raw_va_mask = 0x4ull;
    gfx_rs->root_descriptor_push_mask = 0x8ull;
    gfx_rs->root_constant_mask = 0x3ull;
    gfx_rs->heap.redzone_style = VKD3D_ROOT_SIGNATURE_HEAP_REDZONE_STYLE_INLINE;

    cs_rs->descriptor_table_mask = 0x2ull;
    cs_rs->root_descriptor_raw_va_mask = 0x10ull;
    cs_rs->root_descriptor_push_mask = 0x20ull;
    cs_rs->root_constant_mask = 0x1ull;
    cs_rs->heap.redzone_style = VKD3D_ROOT_SIGNATURE_HEAP_REDZONE_STYLE_INLINE;

    pso->pipeline_type = VKD3D_PIPELINE_TYPE_GRAPHICS;
    pso->graphics.stage_flags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pso->compute.vk_pipeline = fake_cs_pso_handle;

    list->device = dev;
    list->allocator = alloc;
    list->state = pso;
    list->cmd.vk_command_buffer = fake_main_cb;
    list->cmd.vk_post_indirect_barrier_commands = VK_NULL_HANDLE;
    list->cmd.indirect_meta = meta;
    list->dynamic_state.active_flags = VKD3D_DYNAMIC_STATE_VERTEX_BUFFER_STRIDE | VKD3D_DYNAMIC_STATE_VIEWPORT;
    list->dynamic_state.vk_primitive_topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    list->graphics_bindings.root_signature = gfx_rs;
    list->compute_bindings.root_signature = cs_rs;
    list->descriptor_heap.buffers.resource.heap = (void *)(uintptr_t)0x5555;
}

static void test_zero_preprocess_fastpath_before_and_after_indirect_barrier(void)
{
    struct d3d12_device dev;
    struct d3d12_command_allocator alloc;
    struct vkd3d_indirect_meta meta;
    struct d3d12_command_list list;
    struct d3d12_pipeline_state pso;
    struct d3d12_root_signature gfx_rs, cs_rs;
    struct d3d12_command_signature sig;
    struct d3d12_resource arg_buf = { .res.va = 0x400000ull };
    D3D12_INDIRECT_ARGUMENT_DESC args[2] = {
        { .Type = D3D12_INDIRECT_ARGUMENT_TYPE_CONSTANT, .Constant = { 0, 0, 2 } },
        { .Type = D3D12_INDIRECT_ARGUMENT_TYPE_DRAW_INDEXED },
    };

    /* Case 1: Borealis-like zero preprocess BEFORE indirect barrier, current_pipeline == NULL. */
    init_fixture(&dev, &alloc, &meta, &list, &pso, &gfx_rs, &cs_rs);
    dev.workarounds.tiler_renderpass_barriers = true;
    dev.workarounds.tiler_suspend_resume = false;
    spy.preprocess_size_explicit = 0;
    spy.preprocess_size_implicit = 0;

    memset(&sig, 0, sizeof(sig));
    sig.pipeline_type = VKD3D_PIPELINE_TYPE_GRAPHICS;
    sig.desc.ByteStride = 28;
    sig.desc.NumArgumentDescs = 2;
    sig.desc.pArgumentDescs = args;
    sig.state_template.dgc.stride = 28;
    sig.state_template.dgc.layout_implicit = fake_layout_implicit;
    sig.state_template.dgc.layout_preprocess = fake_layout_preprocess;

    d3d12_command_list_execute_indirect_state_template_dgc(&list, &sig, 64,
            &arg_buf, 0, NULL, 0, VKD3D_DGC_MODE_APPLICATION_CALL, 0, 0);

    assert(spy.preprocess_calls == 0);
    assert(spy.consider_new_sequence_calls == 0);
    assert(spy.alloc_post_indirect_cb_calls == 0);
    assert(spy.alloc_scratch_calls == 0);
    assert(spy.query_req_calls == 2); /* explicit + implicit probe only, no redundant 3rd query */
    assert(!meta.need_preprocess_barrier);
    assert(list.dgc_batch.draws_count == 0);
    assert(spy.execute_calls == 1);
    assert(spy.last_is_preprocessed == VK_FALSE);
    assert(spy.last_exec_info.indirectCommandsLayout == fake_layout_implicit);
    assert(spy.last_exec_info.preprocessAddress == 0);
    assert(spy.last_exec_info.preprocessSize == 0);

    /* Token-scoped invalidation for CONSTANT + DRAW_INDEXED:
     * pipeline, dynamic state, IBO, static samplers, hoisted descriptors, legacy sets,
     * and clean push descriptors must all survive intact. */
    assert(list.current_pipeline == fake_gfx_pso_handle);
    assert(list.command_buffer_pipeline == fake_gfx_pso_handle);
    assert(list.dynamic_state.active_flags == (VKD3D_DYNAMIC_STATE_VERTEX_BUFFER_STRIDE | VKD3D_DYNAMIC_STATE_VIEWPORT));
    assert(list.dynamic_state.dirty_flags == 0);
    assert(list.dynamic_state.dirty_vbos == 0);
    assert(!list.index_buffer.is_dirty);
    assert(list.graphics_bindings.legacy_descriptor_set_dirty_mask == 0);
    assert((list.graphics_bindings.dirty_flags & (VKD3D_PIPELINE_DIRTY_STATIC_SAMPLER_SET | VKD3D_PIPELINE_DIRTY_HOISTED_DESCRIPTORS)) == 0);
    assert((list.graphics_bindings.root_descriptor_dirty_mask & gfx_rs.root_descriptor_push_mask) == 0);
    /* Push data (constants, raw VA descriptors, table offsets, inline redzone) must be invalidated on both domains. */
    assert(list.graphics_bindings.root_constant_dirty_mask == gfx_rs.root_constant_mask);
    assert((list.graphics_bindings.root_descriptor_dirty_mask & gfx_rs.root_descriptor_raw_va_mask) == gfx_rs.root_descriptor_raw_va_mask);
    assert(list.graphics_bindings.descriptor_table_dirty_mask == gfx_rs.descriptor_table_mask);
    assert(list.graphics_bindings.dirty_flags & VKD3D_PIPELINE_DIRTY_INLINE_REDZONE);
    assert(list.compute_bindings.root_constant_dirty_mask == cs_rs.root_constant_mask);
    assert((list.compute_bindings.root_descriptor_dirty_mask & cs_rs.root_descriptor_raw_va_mask) == cs_rs.root_descriptor_raw_va_mask);
    assert(list.compute_bindings.descriptor_table_dirty_mask == cs_rs.descriptor_table_mask);
    assert(list.compute_bindings.dirty_flags & VKD3D_PIPELINE_DIRTY_INLINE_REDZONE);
    assert((list.compute_bindings.root_descriptor_dirty_mask & cs_rs.root_descriptor_push_mask) == 0);

    /* Case 2: Zero preprocess AFTER indirect barrier (vk_command_buffer == vk_post_indirect_barrier_commands). */
    init_fixture(&dev, &alloc, &meta, &list, &pso, &gfx_rs, &cs_rs);
    dev.workarounds.tiler_renderpass_barriers = false; /* even on non-tilers, zero-preprocess must not batch */
    dev.workarounds.tiler_suspend_resume = false;
    list.cmd.vk_post_indirect_barrier_commands = list.cmd.vk_command_buffer;
    spy.preprocess_size_explicit = 0;
    spy.preprocess_size_implicit = 0;

    d3d12_command_list_execute_indirect_state_template_dgc(&list, &sig, 64,
            &arg_buf, 0, NULL, 0, VKD3D_DGC_MODE_APPLICATION_CALL, 0, 0);

    assert(spy.preprocess_calls == 0);
    assert(spy.consider_new_sequence_calls == 0);
    assert(spy.alloc_scratch_calls == 0);
    assert(list.dgc_batch.draws_count == 0);
    assert(spy.execute_calls == 1);
    assert(spy.last_is_preprocessed == VK_FALSE);
}

static void test_nonzero_preprocess_and_tiler_batch_guard(void)
{
    struct d3d12_device dev;
    struct d3d12_command_allocator alloc;
    struct vkd3d_indirect_meta meta;
    struct d3d12_command_list list;
    struct d3d12_pipeline_state pso;
    struct d3d12_root_signature gfx_rs, cs_rs;
    struct d3d12_command_signature sig;
    struct d3d12_resource arg_buf = { .res.va = 0x400000ull };
    D3D12_INDIRECT_ARGUMENT_DESC args[1] = {
        { .Type = D3D12_INDIRECT_ARGUMENT_TYPE_DRAW_INDEXED },
    };

    memset(&sig, 0, sizeof(sig));
    sig.pipeline_type = VKD3D_PIPELINE_TYPE_GRAPHICS;
    sig.desc.ByteStride = 20;
    sig.desc.NumArgumentDescs = 1;
    sig.desc.pArgumentDescs = args;
    sig.state_template.dgc.stride = 20;
    sig.state_template.dgc.layout_implicit = fake_layout_implicit;
    sig.state_template.dgc.layout_preprocess = fake_layout_preprocess;

    /* Case 1: Non-zero preprocess before indirect barrier -> explicit preprocess still runs. */
    init_fixture(&dev, &alloc, &meta, &list, &pso, &gfx_rs, &cs_rs);
    spy.preprocess_size_explicit = 4096;
    spy.preprocess_size_implicit = 4096;

    d3d12_command_list_execute_indirect_state_template_dgc(&list, &sig, 16,
            &arg_buf, 0, NULL, 0, VKD3D_DGC_MODE_APPLICATION_CALL, 0, 0);

    assert(spy.consider_new_sequence_calls == 1);
    assert(spy.alloc_post_indirect_cb_calls == 1);
    assert(spy.preprocess_calls == 1);
    assert(meta.need_preprocess_barrier);
    assert(spy.alloc_scratch_calls == 1);
    assert(spy.execute_calls == 1);
    assert(spy.last_is_preprocessed == VK_TRUE);
    assert(spy.last_exec_info.indirectCommandsLayout == fake_layout_preprocess);
    assert(spy.last_exec_info.preprocessSize == 4096);
    /* Pure DRAW_INDEXED (no push/VB/IB tokens): ZERO state invalidated! */
    assert(list.current_pipeline == fake_gfx_pso_handle);
    assert(list.graphics_bindings.dirty_flags == 0);
    assert(list.graphics_bindings.root_constant_dirty_mask == 0);
    assert(list.graphics_bindings.root_descriptor_dirty_mask == 0);
    assert(list.compute_bindings.dirty_flags == 0);
    assert(!list.index_buffer.is_dirty);
    assert(list.dynamic_state.dirty_vbos == 0);

    /* Case 2: Non-zero preprocess after indirect barrier on IMR -> enters dgc_batch. */
    init_fixture(&dev, &alloc, &meta, &list, &pso, &gfx_rs, &cs_rs);
    list.cmd.vk_post_indirect_barrier_commands = list.cmd.vk_command_buffer;
    spy.preprocess_size_explicit = 4096;
    spy.preprocess_size_implicit = 4096;

    d3d12_command_list_execute_indirect_state_template_dgc(&list, &sig, 16,
            &arg_buf, 0, NULL, 0, VKD3D_DGC_MODE_APPLICATION_CALL, 0, 0);

    assert(list.dgc_batch.draws_count == 1);
    assert(spy.execute_calls == 0);
    free(list.dgc_batch.draws);

    /* Case 3: Non-zero preprocess after indirect barrier on tiler_renderpass_barriers -> skips dgc_batch. */
    init_fixture(&dev, &alloc, &meta, &list, &pso, &gfx_rs, &cs_rs);
    dev.workarounds.tiler_renderpass_barriers = true;
    dev.workarounds.tiler_suspend_resume = false;
    list.cmd.vk_post_indirect_barrier_commands = list.cmd.vk_command_buffer;
    spy.preprocess_size_explicit = 4096;
    spy.preprocess_size_implicit = 4096;

    d3d12_command_list_execute_indirect_state_template_dgc(&list, &sig, 16,
            &arg_buf, 0, NULL, 0, VKD3D_DGC_MODE_APPLICATION_CALL, 0, 0);

    assert(list.dgc_batch.draws_count == 0);
    assert(spy.execute_calls == 1);
    assert(spy.last_is_preprocessed == VK_FALSE);

    /* Case 4: Non-zero preprocess after indirect barrier on tile_based_renderer with
     * tiler_renderpass_barriers == false (Borealis) -> still skips dgc_batch. */
    init_fixture(&dev, &alloc, &meta, &list, &pso, &gfx_rs, &cs_rs);
    dev.device_info.tile_based_renderer = true;
    dev.workarounds.tiler_renderpass_barriers = false;
    dev.workarounds.tiler_suspend_resume = false;
    list.cmd.vk_post_indirect_barrier_commands = list.cmd.vk_command_buffer;
    spy.preprocess_size_explicit = 4096;
    spy.preprocess_size_implicit = 4096;

    d3d12_command_list_execute_indirect_state_template_dgc(&list, &sig, 16,
            &arg_buf, 0, NULL, 0, VKD3D_DGC_MODE_APPLICATION_CALL, 0, 0);

    assert(list.dgc_batch.draws_count == 0);
    assert(spy.execute_calls == 1);
    assert(spy.last_is_preprocessed == VK_FALSE);
}

static void test_vbo_and_ibo_token_invalidation(void)
{
    struct d3d12_device dev;
    struct d3d12_command_allocator alloc;
    struct vkd3d_indirect_meta meta;
    struct d3d12_command_list list;
    struct d3d12_pipeline_state pso;
    struct d3d12_root_signature gfx_rs, cs_rs;
    struct d3d12_command_signature sig;
    struct d3d12_resource arg_buf = { .res.va = 0x400000ull };
    D3D12_INDIRECT_ARGUMENT_DESC vbo_args[2] = {
        { .Type = D3D12_INDIRECT_ARGUMENT_TYPE_VERTEX_BUFFER_VIEW, .VertexBuffer = { 2 } },
        { .Type = D3D12_INDIRECT_ARGUMENT_TYPE_DRAW },
    };
    D3D12_INDIRECT_ARGUMENT_DESC ibo_args[2] = {
        { .Type = D3D12_INDIRECT_ARGUMENT_TYPE_INDEX_BUFFER_VIEW },
        { .Type = D3D12_INDIRECT_ARGUMENT_TYPE_DRAW_INDEXED },
    };

    /* VBO token with dynamic stride active: clears slot 2, marks VBO dirty, keeps pipeline & push constants clean. */
    init_fixture(&dev, &alloc, &meta, &list, &pso, &gfx_rs, &cs_rs);
    list.dynamic_state.vertex_buffers[2] = (VkBuffer)(uintptr_t)0x7777;
    list.dynamic_state.vertex_strides[2] = 32;
    list.index_buffer.buffer = (VkBuffer)(uintptr_t)0x8888;
    spy.preprocess_size_explicit = 0;
    spy.preprocess_size_implicit = 0;

    memset(&sig, 0, sizeof(sig));
    sig.pipeline_type = VKD3D_PIPELINE_TYPE_GRAPHICS;
    sig.desc.ByteStride = 32;
    sig.desc.NumArgumentDescs = 2;
    sig.desc.pArgumentDescs = vbo_args;
    sig.state_template.dgc.stride = 32;
    sig.state_template.dgc.layout_implicit = fake_layout_implicit;
    sig.state_template.dgc.layout_preprocess = fake_layout_preprocess;

    d3d12_command_list_execute_indirect_state_template_dgc(&list, &sig, 4,
            &arg_buf, 0, NULL, 0, VKD3D_DGC_MODE_APPLICATION_CALL, 0, 0);

    assert(list.dynamic_state.vertex_buffers[2] == VK_NULL_HANDLE);
    assert(list.dynamic_state.vertex_strides[2] == 0);
    assert(list.dynamic_state.dirty_vbos == ~0u);
    assert(list.dynamic_state.dirty_flags == VKD3D_DYNAMIC_STATE_VERTEX_BUFFER_STRIDE);
    assert(list.current_pipeline == fake_gfx_pso_handle);
    assert(spy.invalidate_pipeline_calls == 0);
    assert(list.graphics_bindings.dirty_flags == 0);
    assert(list.graphics_bindings.root_constant_dirty_mask == 0);
    assert(!list.index_buffer.is_dirty);

    /* VBO token WITHOUT dynamic vertex stride: stride change invalidates current_pipeline (non-meta). */
    init_fixture(&dev, &alloc, &meta, &list, &pso, &gfx_rs, &cs_rs);
    list.dynamic_state.active_flags = VKD3D_DYNAMIC_STATE_VIEWPORT;
    list.dynamic_state.vertex_strides[2] = 32;
    d3d12_command_list_execute_indirect_state_template_dgc(&list, &sig, 4,
            &arg_buf, 0, NULL, 0, VKD3D_DGC_MODE_APPLICATION_CALL, 0, 0);
    assert(spy.invalidate_pipeline_calls == 1);
    assert(!spy.last_invalidate_pipeline_meta);
    assert(list.current_pipeline == VK_NULL_HANDLE);
    assert(list.command_buffer_pipeline == fake_gfx_pso_handle);

    /* IBO token: marks index_buffer dirty & NULL, keeps pipeline, VBOs, push constants clean. */
    init_fixture(&dev, &alloc, &meta, &list, &pso, &gfx_rs, &cs_rs);
    list.index_buffer.buffer = (VkBuffer)(uintptr_t)0x8888;
    sig.desc.pArgumentDescs = ibo_args;
    sig.desc.ByteStride = 36;
    sig.state_template.dgc.stride = 36;
    d3d12_command_list_execute_indirect_state_template_dgc(&list, &sig, 4,
            &arg_buf, 0, NULL, 0, VKD3D_DGC_MODE_APPLICATION_CALL, 0, 0);

    assert(list.index_buffer.buffer == VK_NULL_HANDLE);
    assert(list.index_buffer.is_dirty);
    assert(list.current_pipeline == fake_gfx_pso_handle);
    assert(list.dynamic_state.dirty_vbos == 0);
    assert(list.dynamic_state.dirty_flags == 0);
    assert(list.graphics_bindings.dirty_flags == 0);
}

int main(void)
{
    test_zero_preprocess_fastpath_before_and_after_indirect_barrier();
    test_nonzero_preprocess_and_tiler_batch_guard();
    test_vbo_and_ibo_token_invalidation();
    printf("All DGC fastpath & state invalidation tests passed.\n");
    return 0;
}
