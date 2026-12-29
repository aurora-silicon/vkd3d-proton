#include <assert.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STDMETHODCALLTYPE
#define VKD3D_UNUSED __attribute__((unused))
#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))

#define TRACE(...) do { } while (0)
#define WARN(...) do { } while (0)
#define ERR(...) do { } while (0)
#define FIXME(...) do { } while (0)
#define FIXME_ONCE(...) do { } while (0)

#define VKD3D_BREADCRUMB_AUX32(v) ((void)(v))
#define VKD3D_BREADCRUMB_AUX64(v) ((void)(v))
#define VKD3D_BREADCRUMB_COOKIE(v) ((void)(v))
#define VKD3D_BREADCRUMB_COMMAND_STATE(x) do { } while (0)

#define VK_NULL_HANDLE 0ull
#define VK_WHOLE_SIZE (~0ull)
#define VKD3D_NULL_BUFFER_SIZE 0x100u

#define D3D12_MAX_ROOT_COST 64
#define D3D12_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE 16
#define D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT 32
#define VKD3D_MAX_HOISTED_DESCRIPTORS 16

typedef uint32_t UINT;
typedef uint64_t UINT64;
typedef float FLOAT;
typedef int32_t LONG;
typedef uint64_t D3D12_GPU_VIRTUAL_ADDRESS;
typedef uint64_t VkDeviceAddress;
typedef uint64_t VkDeviceSize;
typedef uint64_t VkBuffer;
typedef uint64_t VkBufferView;
typedef uint64_t VkDevice;
typedef uint64_t VkDescriptorSet;
typedef uint64_t VkDescriptorSetLayout;

typedef struct { uint64_t ptr; } D3D12_GPU_DESCRIPTOR_HANDLE;

typedef struct
{
    FLOAT TopLeftX;
    FLOAT TopLeftY;
    FLOAT Width;
    FLOAT Height;
    FLOAT MinDepth;
    FLOAT MaxDepth;
} D3D12_VIEWPORT;

typedef struct
{
    LONG left;
    LONG top;
    LONG right;
    LONG bottom;
} D3D12_RECT;

typedef enum
{
    DXGI_FORMAT_UNKNOWN = 0,
    DXGI_FORMAT_R32_UINT = 42,
    DXGI_FORMAT_R16_UINT = 57,
} DXGI_FORMAT;

typedef struct
{
    D3D12_GPU_VIRTUAL_ADDRESS BufferLocation;
    UINT SizeInBytes;
    DXGI_FORMAT Format;
} D3D12_INDEX_BUFFER_VIEW;

typedef struct
{
    D3D12_GPU_VIRTUAL_ADDRESS BufferLocation;
    UINT SizeInBytes;
    UINT StrideInBytes;
} D3D12_VERTEX_BUFFER_VIEW;

typedef struct
{
    float x;
    float y;
    float width;
    float height;
    float minDepth;
    float maxDepth;
} VkViewport;

typedef struct
{
    int32_t x;
    int32_t y;
} VkOffset2D;

typedef struct
{
    uint32_t width;
    uint32_t height;
} VkExtent2D;

typedef struct
{
    VkOffset2D offset;
    VkExtent2D extent;
} VkRect2D;

enum VkIndexType
{
    VK_INDEX_TYPE_UINT16 = 0,
    VK_INDEX_TYPE_UINT32 = 1,
};

typedef enum
{
    VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER = 4,
    VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER = 5,
    VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER = 6,
    VK_DESCRIPTOR_TYPE_STORAGE_BUFFER = 7,
    VK_DESCRIPTOR_TYPE_MAX_ENUM = 0x7fffffff,
} VkDescriptorType;

typedef struct
{
    VkBuffer buffer;
    VkDeviceSize offset;
    VkDeviceSize range;
} VkDescriptorBufferInfo;

enum D3D12_ROOT_PARAMETER_TYPE
{
    D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE = 0,
    D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS = 1,
    D3D12_ROOT_PARAMETER_TYPE_CBV = 2,
    D3D12_ROOT_PARAMETER_TYPE_SRV = 3,
    D3D12_ROOT_PARAMETER_TYPE_UAV = 4,
};

enum D3D12_DESCRIPTOR_HEAP_TYPE
{
    D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV = 0,
    D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER = 1,
};

enum vkd3d_pipeline_dirty_flag
{
    VKD3D_PIPELINE_DIRTY_STATIC_SAMPLER_SET       = 0x00000001u,
    VKD3D_PIPELINE_DIRTY_HOISTED_DESCRIPTORS      = 0x00000004u,
    VKD3D_PIPELINE_DIRTY_INLINE_REDZONE           = 0x00000008u,
};

enum vkd3d_dynamic_state_flag
{
    VKD3D_DYNAMIC_STATE_VIEWPORT             = (1u << 0),
    VKD3D_DYNAMIC_STATE_SCISSOR              = (1u << 1),
    VKD3D_DYNAMIC_STATE_VERTEX_BUFFER_STRIDE = (1u << 6),
};

enum vkd3d_root_signature_heap_redzone_style
{
    VKD3D_ROOT_SIGNATURE_HEAP_REDZONE_STYLE_NONE = 0,
    VKD3D_ROOT_SIGNATURE_HEAP_REDZONE_STYLE_INLINE,
    VKD3D_ROOT_SIGNATURE_HEAP_REDZONE_STYLE_DESCRIPTOR,
};

#define VKD3D_DESCRIPTOR_FLAG_BUFFER_VA_RANGE (1u << 0)

static const VkViewport degenerate_viewport = { -1, -1, 1, 1, 0, 1 };

static bool g_qa_checks = false;
static bool g_clear_table_offsets_on_rebind = false;
static bool g_use_ssbo_root_descriptors = true;
static bool g_create_buffer_view_ok = true;
static bool g_add_buffer_view_ok = true;

static unsigned int g_va_map_deref_calls = 0;
static unsigned int g_update_global_heap_calls = 0;
static unsigned int g_invalidate_pipeline_calls = 0;
static unsigned int g_create_buffer_view_calls = 0;
static unsigned int g_destroy_buffer_view_calls = 0;
static VkBufferView g_next_buffer_view = 0x5000ull;

#define VKD3D_CONFIG_FLAG_IS_SET(flag) (g_clear_table_offsets_on_rebind)

struct vkd3d_descriptor_hoist_desc
{
    uint32_t table_index;
    uint32_t table_offset;
    uint32_t parameter_index;
};

struct vkd3d_descriptor_hoist_info
{
    struct vkd3d_descriptor_hoist_desc desc[VKD3D_MAX_HOISTED_DESCRIPTORS];
    uint64_t table_mask;
    unsigned int num_desc;
};

struct vkd3d_shader_root_constant
{
    uint32_t constant_index;
    uint32_t constant_count;
};

struct vkd3d_shader_descriptor_table
{
    uint32_t table_index;
};

struct vkd3d_shader_root_parameter
{
    enum D3D12_ROOT_PARAMETER_TYPE parameter_type;
    struct vkd3d_shader_root_constant constant;
    struct vkd3d_shader_descriptor_table descriptor_table;
};

struct vkd3d_unique_resource
{
    VkBuffer vk_buffer;
    VkDeviceAddress va;
    VkDeviceSize size;
    struct { uint32_t index; } cookie;
};

#define MAX_VA_ENTRIES 16
struct vkd3d_va_map
{
    struct vkd3d_unique_resource entries[MAX_VA_ENTRIES];
    unsigned int count;
};

typedef uint64_t VkPipelineLayout;
typedef uint32_t VkShaderStageFlags;
#define VK_STRUCTURE_TYPE_PUSH_DATA_INFO_EXT 1

typedef struct
{
    unsigned int sType;
    const void *pNext;
    uint32_t offset;
    struct { const void *address; size_t size; } data;
} VkPushDataInfoEXT;

union vkd3d_root_parameter_data
{
    uint32_t root_constants[D3D12_MAX_ROOT_COST];
    VkDeviceAddress root_descriptor_vas[D3D12_MAX_ROOT_COST / 2];
};

struct vkd3d_vk_device_procs
{
    void (*vkCmdPushConstants)(int, VkPipelineLayout, VkShaderStageFlags, uint32_t, uint32_t, const void *);
    void (*vkCmdPushDataEXT)(int, const VkPushDataInfoEXT *);
    void (*vkDestroyBufferView)(VkDevice device, VkBufferView view, const void *alloc);
};

#define VK_CALL(call) (vk_procs->call)

struct vkd3d_vulkan_info
{
    struct
    {
        VkDeviceSize maxUniformBufferRange;
        VkDeviceSize maxStorageBufferRange;
    } device_limits;
};

struct d3d12_device
{
    VkDevice vk_device;
    struct vkd3d_vk_device_procs vk_procs;
    struct vkd3d_vulkan_info vk_info;
    struct
    {
        struct
        {
            unsigned int set_count;
        } legacy;
    } bindless_state;
    struct
    {
        struct vkd3d_va_map va_map;
    } memory_allocator;
};

struct d3d12_root_signature
{
    struct d3d12_device *device;
    VkDescriptorSetLayout vk_sampler_descriptor_layout;
    unsigned int descriptor_table_count;
    unsigned int descriptor_table_offset;
    uint64_t descriptor_table_mask;
    uint64_t root_descriptor_raw_va_mask;
    uint64_t root_descriptor_push_mask;
    uint64_t root_constant_mask;
    struct vkd3d_descriptor_hoist_info hoist_info;
    struct
    {
        enum vkd3d_root_signature_heap_redzone_style redzone_style;
    } heap;
    struct vkd3d_shader_root_parameter parameters[D3D12_MAX_ROOT_COST];
};

union vkd3d_descriptor_info
{
    VkDescriptorBufferInfo buffer;
    VkBufferView buffer_view;
    VkDeviceAddress va;
};

struct vkd3d_root_descriptor_info
{
    VkDescriptorType vk_descriptor_type;
    union vkd3d_descriptor_info info;
};

struct vkd3d_pipeline_bindings
{
    const struct d3d12_root_signature *root_signature;
    VkDescriptorSet static_sampler_set;
    uint32_t dirty_flags;

    uint32_t descriptor_tables[D3D12_MAX_ROOT_COST];
    uint64_t descriptor_table_dirty_mask;
    uint64_t hoisted_descriptor_dirty_tables;
    uint64_t legacy_descriptor_set_dirty_mask;

    struct vkd3d_root_descriptor_info root_descriptors[D3D12_MAX_ROOT_COST];
    uint64_t root_descriptor_dirty_mask;
    uint64_t root_descriptor_active_mask;

    uint32_t root_constants[D3D12_MAX_ROOT_COST];
    uint64_t root_constant_dirty_mask;
};

struct vkd3d_descriptor_metadata_view
{
    struct
    {
        struct
        {
            uint32_t flags;
            VkDeviceAddress va;
            VkDeviceSize range;
        } buffer;
    } info;
};

struct d3d12_descriptor_heap
{
    struct
    {
        enum D3D12_DESCRIPTOR_HEAP_TYPE Type;
    } desc;
    struct
    {
        VkDeviceAddress va;
        VkDeviceSize size;
        VkDeviceSize reserved_offset;
    } descriptor_buffer;
};

typedef struct d3d12_descriptor_heap ID3D12DescriptorHeap;

struct vkd3d_dynamic_state
{
    uint32_t active_flags;
    uint32_t dirty_flags;
    uint32_t dirty_vbos;

    uint32_t viewport_count;
    uint32_t scissor_count;
    VkViewport viewports[D3D12_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE];
    VkRect2D scissors[D3D12_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE];

    VkBuffer vertex_buffers[D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT];
    VkDeviceSize vertex_offsets[D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT];
    VkDeviceSize vertex_sizes[D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT];
    VkDeviceSize vertex_strides[D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT];
};

struct d3d12_command_allocator
{
    int dummy;
};

struct d3d12_command_list
{
    struct d3d12_device *device;
    struct d3d12_command_allocator *allocator;
    struct vkd3d_pipeline_bindings graphics_bindings;
    struct vkd3d_pipeline_bindings compute_bindings;
    struct vkd3d_dynamic_state dynamic_state;
    const struct vkd3d_descriptor_metadata_view *cbv_srv_uav_descriptors_view;

    struct
    {
        struct
        {
            struct
            {
                VkDeviceAddress va;
                VkDeviceSize size;
                VkDeviceSize reserved_offset;
                struct d3d12_descriptor_heap *heap;
            } resource, sampler;
            bool global_heap_dirty;
        } buffers;
    } descriptor_heap;

    struct
    {
        VkBuffer buffer;
        VkDeviceSize offset;
        VkDeviceSize size;
        enum VkIndexType vk_type;
        DXGI_FORMAT dxgi_format;
        bool is_dirty;
    } index_buffer;

    struct
    {
        int vk_command_buffer;
        struct
        {
            bool mapped;
        } view_versions;
    } cmd;
};

typedef struct d3d12_command_list d3d12_command_list_iface;

static struct d3d12_command_list *impl_from_ID3D12GraphicsCommandList(d3d12_command_list_iface *iface)
{
    return iface;
}

static struct d3d12_descriptor_heap *impl_from_ID3D12DescriptorHeap(ID3D12DescriptorHeap *iface)
{
    return iface;
}

static bool vkd3d_descriptor_debug_active_instruction_qa_checks(void)
{
    return g_qa_checks;
}

static bool d3d12_device_use_ssbo_root_descriptors(const struct d3d12_device *device)
{
    (void)device;
    return g_use_ssbo_root_descriptors;
}

static const struct vkd3d_shader_root_constant *root_signature_get_32bit_constants(
        const struct d3d12_root_signature *rs, unsigned int index)
{
    return &rs->parameters[index].constant;
}

static const struct vkd3d_shader_root_parameter *root_signature_get_root_descriptor(
        const struct d3d12_root_signature *rs, unsigned int index)
{
    return &rs->parameters[index];
}

static const struct vkd3d_unique_resource *vkd3d_va_map_deref(
        const struct vkd3d_va_map *va_map, VkDeviceAddress va)
{
    unsigned int i;
    g_va_map_deref_calls++;
    for (i = 0; i < va_map->count; i++)
    {
        const struct vkd3d_unique_resource *r = &va_map->entries[i];
        if (va >= r->va && va < r->va + r->size)
            return r;
    }
    return NULL;
}

static uint32_t d3d12_desc_heap_offset_from_embedded_gpu_handle(
        D3D12_GPU_DESCRIPTOR_HANDLE h, unsigned int cbv_log2, unsigned int smp_log2)
{
    (void)smp_log2;
    return (uint32_t)(h.ptr >> cbv_log2);
}

static uint32_t d3d12_desc_heap_offset_from_gpu_handle(D3D12_GPU_DESCRIPTOR_HANDLE h)
{
    return (uint32_t)(h.ptr & 0xffffffffu);
}

static void d3d12_command_list_update_global_descriptor_heap(struct d3d12_command_list *list)
{
    g_update_global_heap_calls++;
    list->descriptor_heap.buffers.global_heap_dirty = false;
}

static VKD3D_UNUSED void d3d12_command_list_invalidate_current_pipeline(
        struct d3d12_command_list *list, bool meta_shader)
{
    (void)list;
    (void)meta_shader;
    g_invalidate_pipeline_calls++;
}

static bool vkd3d_create_raw_buffer_view(struct d3d12_device *device,
        D3D12_GPU_VIRTUAL_ADDRESS va, VkBufferView *view)
{
    (void)device;
    (void)va;
    g_create_buffer_view_calls++;
    if (!g_create_buffer_view_ok)
        return false;
    *view = g_next_buffer_view++;
    return true;
}

static bool d3d12_command_allocator_add_buffer_view(struct d3d12_command_allocator *allocator,
        VkBufferView view)
{
    (void)allocator;
    (void)view;
    return g_add_buffer_view_ok;
}

static void mock_destroy_buffer_view(VkDevice device, VkBufferView view, const void *alloc)
{
    (void)device;
    (void)view;
    (void)alloc;
    g_destroy_buffer_view_calls++;
}

static bool use_heap;
static unsigned int push_count, push_offset, push_size;
static uint32_t pushed[D3D12_MAX_ROOT_COST];

static void record_push(uint32_t offset, uint32_t size, const void *data)
{
    assert(size && offset <= sizeof(pushed) && size <= sizeof(pushed) - offset);
    push_count++;
    push_offset = offset;
    push_size = size;
    memcpy((uint8_t *)pushed + offset, data, size);
}

static void mock_push_constants(int cmd, VkPipelineLayout layout, VkShaderStageFlags stages,
        uint32_t offset, uint32_t size, const void *data)
{
    assert(!use_heap && cmd == 1 && layout == 2 && stages == 3);
    record_push(offset, size, data);
}

static void mock_push_data(int cmd, const VkPushDataInfoEXT *info)
{
    assert(use_heap && cmd == 1 && info->sType == VK_STRUCTURE_TYPE_PUSH_DATA_INFO_EXT && !info->pNext);
    record_push(info->offset, info->data.size, info->data.address);
}

static bool d3d12_device_use_descriptor_heap(const struct d3d12_device *device)
{
    return use_heap;
}

static unsigned int vkd3d_log2i(unsigned int value)
{
    return 31 - __builtin_clz(value);
}

static unsigned int vkd3d_bitmask_tzcnt64(uint64_t mask)
{
    return __builtin_ctzll(mask);
}

static unsigned int vkd3d_bitmask_iter64(uint64_t *mask)
{
    unsigned int i = __builtin_ctzll(*mask);
    *mask &= *mask - 1;
    return i;
}

static const struct vkd3d_shader_descriptor_table *root_signature_get_descriptor_table(
        const struct d3d12_root_signature *rs, unsigned int index)
{
    return &rs->parameters[index].descriptor_table;
}

static uint32_t cp_view_table(struct d3d12_command_list *list, struct vkd3d_pipeline_bindings *bindings,
        const struct vkd3d_shader_descriptor_table *table, uint32_t start)
{
    return list->cmd.view_versions.mapped ? start + 100 : start;
}

#include "functions.h"

static void init_list(struct d3d12_command_list *list, struct d3d12_device *device,
        struct d3d12_command_allocator *allocator)
{
    unsigned int i;

    memset(list, 0, sizeof(*list));
    memset(device, 0, sizeof(*device));
    memset(allocator, 0, sizeof(*allocator));

    device->vk_device = 1;
    device->vk_procs.vkDestroyBufferView = mock_destroy_buffer_view;
    device->vk_info.device_limits.maxUniformBufferRange = 65536;
    device->vk_info.device_limits.maxStorageBufferRange = 1u << 27;
    device->bindless_state.legacy.set_count = 3;

    list->device = device;
    list->allocator = allocator;
    list->index_buffer.is_dirty = true;
    for (i = 0; i < ARRAY_SIZE(list->dynamic_state.viewports); i++)
        list->dynamic_state.viewports[i] = degenerate_viewport;

    g_qa_checks = false;
    g_clear_table_offsets_on_rebind = false;
    g_use_ssbo_root_descriptors = true;
    g_create_buffer_view_ok = true;
    g_add_buffer_view_ok = true;
    g_va_map_deref_calls = 0;
    g_update_global_heap_calls = 0;
    g_invalidate_pipeline_calls = 0;
    g_create_buffer_view_calls = 0;
    g_destroy_buffer_view_calls = 0;
}

static void add_va_resource(struct d3d12_device *device, VkBuffer buf, VkDeviceAddress va, VkDeviceSize size)
{
    struct vkd3d_unique_resource *r = &device->memory_allocator.va_map.entries[device->memory_allocator.va_map.count++];
    assert(device->memory_allocator.va_map.count <= MAX_VA_ENTRIES);
    r->vk_buffer = buf;
    r->va = va;
    r->size = size;
    r->cookie.index = device->memory_allocator.va_map.count;
}

static void test_hoisted_cbv_and_table_dedup(void)
{
    struct d3d12_command_list list;
    struct d3d12_device device;
    struct d3d12_command_allocator allocator;
    struct d3d12_root_signature rs;
    struct vkd3d_descriptor_metadata_view views[16];
    struct vkd3d_pipeline_bindings *b = &list.graphics_bindings;

    init_list(&list, &device, &allocator);
    memset(&rs, 0, sizeof(rs));
    memset(views, 0, sizeof(views));

    add_va_resource(&device, 0x1001, 0x10000, 4096);
    add_va_resource(&device, 0x1002, 0x20000, 4096);
    add_va_resource(&device, 0x1003, 0x30000, 4096);

    /* Table 0 (hoisted, param 4) -> view[0] (buf 0x1001 + 256, range 512)
     * Table 1 (SRV/UAV, not hoisted)
     * Table 2 (hoisted, param 5) -> view[4] (buf 0x1002 + 0, range 1024)
     * Table 3 (sampler, not hoisted) */
    rs.device = &device;
    rs.descriptor_table_count = 4;
    rs.descriptor_table_mask = 0xfull;
    rs.root_descriptor_push_mask = (1ull << 4) | (1ull << 5);
    rs.hoist_info.num_desc = 2;
    rs.hoist_info.table_mask = (1ull << 0) | (1ull << 2);
    rs.hoist_info.desc[0] = (struct vkd3d_descriptor_hoist_desc){ .table_index = 0, .table_offset = 0, .parameter_index = 4 };
    rs.hoist_info.desc[1] = (struct vkd3d_descriptor_hoist_desc){ .table_index = 2, .table_offset = 1, .parameter_index = 5 };

    views[0].info.buffer.flags = VKD3D_DESCRIPTOR_FLAG_BUFFER_VA_RANGE;
    views[0].info.buffer.va = 0x10100;
    views[0].info.buffer.range = 512;
    /* Duplicate CBV descriptor at view[2] pointing to identical buffer/offset/range. */
    views[2] = views[0];

    views[5].info.buffer.flags = VKD3D_DESCRIPTOR_FLAG_BUFFER_VA_RANGE;
    views[5].info.buffer.va = 0x20000;
    views[5].info.buffer.range = 1024;

    list.cbv_srv_uav_descriptors_view = views;
    b->root_signature = &rs;

    /* Initial invalidation marks all hoisted tables dirty. */
    d3d12_command_list_invalidate_root_parameters(&list, b, true, NULL);
    assert(b->dirty_flags & VKD3D_PIPELINE_DIRTY_HOISTED_DESCRIPTORS);
    assert(b->hoisted_descriptor_dirty_tables == ((1ull << 0) | (1ull << 2)));

    b->descriptor_tables[0] = 0;
    b->descriptor_tables[2] = 4;
    b->root_descriptor_dirty_mask = 0;
    g_va_map_deref_calls = 0;

    d3d12_command_list_update_hoisted_descriptors(&list, b);
    assert(g_va_map_deref_calls == 2);
    assert(b->root_descriptor_dirty_mask == ((1ull << 4) | (1ull << 5)));
    assert(b->root_descriptor_active_mask == ((1ull << 4) | (1ull << 5)));
    assert(b->root_descriptors[4].info.buffer.buffer == 0x1001);
    assert(b->root_descriptors[4].info.buffer.offset == 256);
    assert(b->root_descriptors[4].info.buffer.range == 512);
    assert(b->root_descriptors[5].info.buffer.buffer == 0x1002);
    assert(b->hoisted_descriptor_dirty_tables == 0);
    assert(!(b->dirty_flags & VKD3D_PIPELINE_DIRTY_HOISTED_DESCRIPTORS));

    /* Simulate draw consuming dirty state. */
    b->dirty_flags = 0;
    b->descriptor_table_dirty_mask = 0;
    b->root_descriptor_dirty_mask = 0;
    g_va_map_deref_calls = 0;

    /* Rebinding NON-hoisted table 1 must NOT dirty hoisted descriptors. */
    d3d12_command_list_set_descriptor_table(&list, b, 1, (D3D12_GPU_DESCRIPTOR_HANDLE){ 7 });
    assert(!b->dirty_flags && b->descriptor_table_dirty_mask == (1ull << 1));
    assert(b->hoisted_descriptor_dirty_tables == 0);

    /* Rebinding NON-hoisted table 1 with the SAME offset must NOT dirty table offsets. */
    b->dirty_flags = 0;
    b->descriptor_table_dirty_mask = 0;
    d3d12_command_list_set_descriptor_table(&list, b, 1, (D3D12_GPU_DESCRIPTOR_HANDLE){ 7 });
    assert(!b->dirty_flags && !b->descriptor_table_dirty_mask);

    /* When view_versions.mapped is active, even identical table offset must dirty offsets. */
    list.cmd.view_versions.mapped = true;
    d3d12_command_list_set_descriptor_table(&list, b, 1, (D3D12_GPU_DESCRIPTOR_HANDLE){ 7 });
    assert(!b->dirty_flags && b->descriptor_table_dirty_mask == rs.descriptor_table_mask);
    list.cmd.view_versions.mapped = false;
    b->dirty_flags = 0;
    b->descriptor_table_dirty_mask = 0;

    /* Embedded variant: corrupt MSB handle is ignored; identical offset is deduped. */
    d3d12_command_list_set_descriptor_table_embedded(&list, b, 1,
            (D3D12_GPU_DESCRIPTOR_HANDLE){ (1ull << 63) | (99ull << 6) }, 6, 4);
    assert(b->descriptor_tables[1] == 7);
    assert(!b->dirty_flags && !b->descriptor_table_dirty_mask);
    d3d12_command_list_set_descriptor_table_embedded(&list, b, 1,
            (D3D12_GPU_DESCRIPTOR_HANDLE){ 7ull << 6 }, 6, 4);
    assert(!b->dirty_flags && !b->descriptor_table_dirty_mask);

    /* Rebinding hoisted table 0 to view[2] (different table offset, IDENTICAL resolved CBV):
     * - Marks ONLY table 0 dirty in hoisted_descriptor_dirty_tables.
     * - update_hoisted_descriptors performs ONLY 1 VA deref (skips table 2!).
     * - Resolved (VkBuffer, offset, range) matches -> root_descriptor_dirty_mask stays 0! */
    d3d12_command_list_set_descriptor_table(&list, b, 0, (D3D12_GPU_DESCRIPTOR_HANDLE){ 2 });
    assert(b->dirty_flags == VKD3D_PIPELINE_DIRTY_HOISTED_DESCRIPTORS && b->descriptor_table_dirty_mask == 1);
    assert(b->hoisted_descriptor_dirty_tables == (1ull << 0));

    g_va_map_deref_calls = 0;
    d3d12_command_list_update_hoisted_descriptors(&list, b);
    assert(g_va_map_deref_calls == 1);
    assert(b->root_descriptor_dirty_mask == 0);
    assert(b->hoisted_descriptor_dirty_tables == 0);

    /* In-place descriptor update at view[2] + rebind of SAME offset 2:
     * Table 0 is hoisted so hoisted_descriptor_dirty_tables still gets bit 0,
     * update_hoisted_descriptors resolves the new buffer 0x1003 and dirties ONLY param 4! */
    views[2].info.buffer.va = 0x30200;
    views[2].info.buffer.range = 256;
    b->dirty_flags = 0;
    b->descriptor_table_dirty_mask = 0;
    d3d12_command_list_set_descriptor_table(&list, b, 0, (D3D12_GPU_DESCRIPTOR_HANDLE){ 2 });
    assert(b->dirty_flags == VKD3D_PIPELINE_DIRTY_HOISTED_DESCRIPTORS);
    assert(b->hoisted_descriptor_dirty_tables == (1ull << 0));

    g_va_map_deref_calls = 0;
    d3d12_command_list_update_hoisted_descriptors(&list, b);
    assert(g_va_map_deref_calls == 1);
    assert(b->root_descriptor_dirty_mask == (1ull << 4));
    assert(b->root_descriptors[4].info.buffer.buffer == 0x1003);
    assert(b->root_descriptors[4].info.buffer.offset == 512);
    assert(b->root_descriptors[4].info.buffer.range == 256);

    /* Legacy set invalidation forces all hoisted tables to be re-checked. */
    b->root_descriptor_dirty_mask = 0;
    vkd3d_pipeline_bindings_set_dirty_sets(b, 0x3ull);
    assert(b->dirty_flags & VKD3D_PIPELINE_DIRTY_HOISTED_DESCRIPTORS);
    assert(b->hoisted_descriptor_dirty_tables == UINT64_MAX);
    g_va_map_deref_calls = 0;
    d3d12_command_list_update_hoisted_descriptors(&list, b);
    assert(g_va_map_deref_calls == 2);
    assert(b->root_descriptor_dirty_mask == 0);
}

static void test_root_constants_dedup(void)
{
    struct d3d12_command_list list;
    struct d3d12_device device;
    struct d3d12_command_allocator allocator;
    struct d3d12_root_signature rs;
    struct vkd3d_pipeline_bindings *b = &list.graphics_bindings;
    uint32_t vals[4] = { 0, 0, 0, 0 };
    uint32_t updated[2] = { 10, 20 };

    init_list(&list, &device, &allocator);
    memset(&rs, 0, sizeof(rs));
    rs.device = &device;
    rs.root_constant_mask = (1ull << 0) | (1ull << 1);
    rs.parameters[0].parameter_type = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
    rs.parameters[0].constant.constant_index = 0;
    rs.parameters[0].constant.constant_count = 4;
    rs.parameters[1].parameter_type = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
    rs.parameters[1].constant.constant_index = 4;
    rs.parameters[1].constant.constant_count = 2;

    b->root_signature = &rs;
    d3d12_command_list_invalidate_root_parameters(&list, b, true, NULL);
    assert(b->root_constant_dirty_mask == rs.root_constant_mask);

    /* Writing zeroes after invalidation preserves existing dirty bit. */
    d3d12_command_list_set_root_constants(&list, b, 0, 0, 4, vals);
    assert(b->root_constant_dirty_mask == rs.root_constant_mask);

    /* After draw clears dirty mask, identical write is a no-op. */
    b->root_constant_dirty_mask = 0;
    d3d12_command_list_set_root_constants(&list, b, 0, 0, 4, vals);
    assert(b->root_constant_dirty_mask == 0);

    /* Zero-count write with NULL pointer must not UB or dirty. */
    d3d12_command_list_set_root_constants(&list, b, 0, 0, 0, NULL);
    assert(b->root_constant_dirty_mask == 0);

    /* Sub-range change sets only that parameter bit. */
    d3d12_command_list_set_root_constants(&list, b, 0, 2, 2, updated);
    assert(b->root_constant_dirty_mask == (1ull << 0));
    assert(b->root_constants[2] == 10 && b->root_constants[3] == 20);

    /* Repeating same sub-range write does not re-dirty. */
    b->root_constant_dirty_mask = 0;
    d3d12_command_list_set_root_constants(&list, b, 0, 2, 2, updated);
    assert(b->root_constant_dirty_mask == 0);
}

static void test_root_push_ranges(bool heap)
{
    struct d3d12_command_list list;
    struct d3d12_device device;
    struct d3d12_command_allocator allocator;
    struct vkd3d_pipeline_bindings *b = &list.graphics_bindings;
    struct d3d12_root_signature rs = {0};
    union vkd3d_root_parameter_data block;
    uint32_t expected[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    unsigned int i;

    init_list(&list, &device, &allocator);
    device.vk_procs.vkCmdPushConstants = mock_push_constants;
    device.vk_procs.vkCmdPushDataEXT = mock_push_data;
    use_heap = heap;
    list.cmd.vk_command_buffer = 1;
    b->root_signature = &rs;
    rs.root_descriptor_raw_va_mask = 1ull << 2;
    rs.root_descriptor_push_mask = 1ull << 6;
    rs.root_constant_mask = (1ull << 0) | (1ull << 3) | (1ull << 5);
    rs.parameters[0].constant = (struct vkd3d_shader_root_constant){2, 1};
    rs.parameters[3].constant = (struct vkd3d_shader_root_constant){3, 2};
    rs.parameters[5].constant = (struct vkd3d_shader_root_constant){5, 2};
    rs.descriptor_table_offset = 7 * sizeof(uint32_t);
    rs.descriptor_table_count = 2;
    rs.descriptor_table_mask = (1ull << 1) | (1ull << 4);
    rs.parameters[4].descriptor_table.table_index = 1;
    b->descriptor_tables[1] = 8;
    b->descriptor_tables[4] = 9;
    memcpy(&b->root_descriptors[2].info.va, expected, sizeof(VkDeviceAddress));
    b->root_descriptor_active_mask = rs.root_descriptor_raw_va_mask;
    memcpy(&b->root_constants[2], &expected[2], 5 * sizeof(uint32_t));

    /* All combinations of the raw VA, three constant blocks and the tables.
     * Poison even the unchanged words to check what goes into any holes. */
    for (i = 0; i < 32; i++)
    {
        unsigned int first = i & 1 ? 0 : i & 2 ? 2 : i & 4 ? 3 : i & 8 ? 5 : 7;
        unsigned int end = i & 16 ? 9 : i & 8 ? 7 : i & 4 ? 5 : i & 2 ? 3 : 2;

        b->root_descriptor_dirty_mask = rs.root_descriptor_push_mask | (i & 1 ? rs.root_descriptor_raw_va_mask : 0);
        b->root_constant_dirty_mask = (i & 2 ? 1ull << 0 : 0) | (i & 4 ? 1ull << 3 : 0) | (i & 8 ? 1ull << 5 : 0);
        b->descriptor_table_dirty_mask = i & 16 ? rs.descriptor_table_mask : 0;
        memset(pushed, 0xff, sizeof(pushed));
        push_count = 0;
        d3d12_command_list_update_push_constants(&list, b, 2, 3);
        assert(b->root_descriptor_dirty_mask == rs.root_descriptor_push_mask);
        assert(!b->root_constant_dirty_mask && !b->descriptor_table_dirty_mask);
        assert(push_count == (i != 0));
        if (!i)
            continue;
        assert(push_offset == first * sizeof(uint32_t) && push_size == (end - first) * sizeof(uint32_t));
        assert(!memcmp(pushed + first, expected + first, push_size));
    }

    /* A late table alone, then an earlier constant and only the first table. */
    push_count = 0;
    b->descriptor_table_dirty_mask = 1ull << 4;
    d3d12_command_list_update_push_constants(&list, b, 2, 3);
    assert(push_count == 1 && push_offset == 32 && push_size == 4 && pushed[8] == 9);
    b->root_constant_dirty_mask = 1ull << 3;
    b->descriptor_table_dirty_mask = 1ull << 1;
    d3d12_command_list_update_push_constants(&list, b, 2, 3);
    assert(push_count == 2 && push_offset == 12 && push_size == 20);
    assert(!memcmp(pushed + 3, expected + 3, push_size));

    list.cmd.view_versions.mapped = true;
    d3d12_command_list_invalidate_push_constants(b);
    d3d12_command_list_fetch_root_parameter_data(&list, b, &block);
    assert(block.root_constants[7] == 108 && block.root_constants[8] == 109);
    assert(!memcmp(block.root_constants, expected, 7 * sizeof(uint32_t)));
    push_count = 0;
    d3d12_command_list_update_push_constants(&list, b, 2, 3);
    assert(push_count == 1 && push_offset == 0 && push_size == sizeof(expected));
    assert(!memcmp(pushed, &block, sizeof(expected)));
    assert(b->descriptor_tables[1] == 8 && b->descriptor_tables[4] == 9);

    /* Full-width constant masks and the last dword must both work. */
    memset(&rs, 0, sizeof(rs));
    for (i = 0; i < D3D12_MAX_ROOT_COST; ++i)
    {
        rs.parameters[i].constant = (struct vkd3d_shader_root_constant){i, 1};
        b->root_constants[i] = 64 - i;
    }
    rs.root_constant_mask = UINT64_MAX;
    rs.descriptor_table_offset = sizeof(pushed);
    d3d12_command_list_invalidate_push_constants(b);
    push_count = 0;
    d3d12_command_list_update_push_constants(&list, b, 2, 3);
    assert(push_count == 1 && !push_offset && push_size == sizeof(pushed));
    assert(!memcmp(pushed, b->root_constants, sizeof(pushed)));
    b->root_constant_dirty_mask = 1ull << 63;
    d3d12_command_list_update_push_constants(&list, b, 2, 3);
    assert(push_count == 2 && push_offset == 252 && push_size == 4);
    b->root_constant_dirty_mask = 1;
    d3d12_command_list_update_push_constants(&list, b, 2, 0);
    assert(push_count == 2 && !b->root_constant_dirty_mask);

    /* Include the intermediate clean table when the changed range ends at bit 63. */
    list.cmd.view_versions.mapped = false;
    rs.root_constant_mask = 0;
    rs.descriptor_table_offset = 0;
    rs.descriptor_table_mask = UINT64_MAX;
    rs.descriptor_table_count = D3D12_MAX_ROOT_COST;
    for (i = 0; i < D3D12_MAX_ROOT_COST; ++i)
    {
        rs.parameters[i].descriptor_table.table_index = i;
        b->descriptor_tables[i] = i;
    }
    b->descriptor_table_dirty_mask = (1ull << 61) | (1ull << 63);
    d3d12_command_list_update_push_constants(&list, b, 2, 3);
    assert(push_count == 3 && push_offset == 244 && push_size == 12);
    assert(pushed[61] == 61 && pushed[62] == 62 && pushed[63] == 63);
}

static void test_root_descriptors_dedup(void)
{
    struct d3d12_command_list list;
    struct d3d12_device device;
    struct d3d12_command_allocator allocator;
    struct d3d12_root_signature rs;
    struct vkd3d_pipeline_bindings *b = &list.graphics_bindings;

    init_list(&list, &device, &allocator);
    memset(&rs, 0, sizeof(rs));
    add_va_resource(&device, 0x2001, 0x100000, 8192);
    add_va_resource(&device, 0x2002, 0x200000, 8192);

    rs.device = &device;
    rs.root_descriptor_raw_va_mask = (1ull << 0);
    rs.root_descriptor_push_mask = (1ull << 1) | (1ull << 2);
    rs.parameters[0].parameter_type = D3D12_ROOT_PARAMETER_TYPE_SRV;
    rs.parameters[1].parameter_type = D3D12_ROOT_PARAMETER_TYPE_CBV;
    rs.parameters[2].parameter_type = D3D12_ROOT_PARAMETER_TYPE_UAV;
    b->root_signature = &rs;

    /* Raw-VA root descriptor: first bind dirties, identical rebind dedups, new VA dirties. */
    d3d12_command_list_set_root_descriptor(&list, b, 0, 0x100100);
    assert(b->root_descriptor_dirty_mask == (1ull << 0));
    assert(b->root_descriptor_active_mask == (1ull << 0));
    b->root_descriptor_dirty_mask = 0;

    d3d12_command_list_set_root_descriptor(&list, b, 0, 0x100100);
    assert(b->root_descriptor_dirty_mask == 0);

    d3d12_command_list_set_root_descriptor(&list, b, 0, 0x100200);
    assert(b->root_descriptor_dirty_mask == (1ull << 0));
    b->root_descriptor_dirty_mask = 0;

    /* Push-descriptor CBV (Borealis path): identical resolved buffer dedups. */
    d3d12_command_list_set_root_descriptor(&list, b, 1, 0x100000);
    assert(b->root_descriptor_dirty_mask == (1ull << 1));
    assert(b->root_descriptors[1].info.buffer.buffer == 0x2001);
    assert(b->root_descriptors[1].info.buffer.offset == 0);
    b->root_descriptor_dirty_mask = 0;

    d3d12_command_list_set_root_descriptor(&list, b, 1, 0x100000);
    assert(b->root_descriptor_dirty_mask == 0);

    /* VA reuse with a different underlying VkBuffer is detected because VA map is re-derefed! */
    device.memory_allocator.va_map.entries[0].vk_buffer = 0x2999;
    d3d12_command_list_set_root_descriptor(&list, b, 1, 0x100000);
    assert(b->root_descriptor_dirty_mask == (1ull << 1));
    assert(b->root_descriptors[1].info.buffer.buffer == 0x2999);
    b->root_descriptor_dirty_mask = 0;

    /* Transition to NULL -> dirties once; repeated NULL -> deduped. */
    d3d12_command_list_set_root_descriptor(&list, b, 1, 0);
    assert(b->root_descriptor_dirty_mask == (1ull << 1));
    assert(b->root_descriptors[1].info.buffer.buffer == VK_NULL_HANDLE);
    b->root_descriptor_dirty_mask = 0;

    d3d12_command_list_set_root_descriptor(&list, b, 1, 0);
    assert(b->root_descriptor_dirty_mask == 0);

    /* Non-SSBO texel buffer path: NULL dedups, non-NULL creates view and dirties. */
    g_use_ssbo_root_descriptors = false;
    d3d12_command_list_set_root_descriptor(&list, b, 2, 0);
    assert(b->root_descriptor_dirty_mask == (1ull << 2));
    b->root_descriptor_dirty_mask = 0;

    d3d12_command_list_set_root_descriptor(&list, b, 2, 0);
    assert(b->root_descriptor_dirty_mask == 0);

    d3d12_command_list_set_root_descriptor(&list, b, 2, 0x200000);
    assert(g_create_buffer_view_calls == 1);
    assert(b->root_descriptor_dirty_mask == (1ull << 2));

    /* Failed allocator add destroys created view without leaking. */
    g_add_buffer_view_ok = false;
    d3d12_command_list_set_root_descriptor(&list, b, 2, 0x200000);
    assert(g_destroy_buffer_view_calls == 1);
    g_add_buffer_view_ok = true;
}

static void test_ibo_and_vbo_dedup(void)
{
    struct d3d12_command_list list;
    struct d3d12_device device;
    struct d3d12_command_allocator allocator;
    D3D12_INDEX_BUFFER_VIEW ibv;
    D3D12_VERTEX_BUFFER_VIEW vbvs[D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT];
    unsigned int i;

    init_list(&list, &device, &allocator);
    add_va_resource(&device, 0x3001, 0x400000, 65536);
    add_va_resource(&device, 0x3002, 0x500000, 65536);

    /* IBO dedup */
    list.index_buffer.is_dirty = false;
    /* Repeated NULL IBO when already NULL does not dirty. */
    d3d12_command_list_IASetIndexBuffer(&list, NULL);
    assert(!list.index_buffer.is_dirty);

    ibv.BufferLocation = 0x400100;
    ibv.SizeInBytes = 1024;
    ibv.Format = DXGI_FORMAT_R16_UINT;
    d3d12_command_list_IASetIndexBuffer(&list, &ibv);
    assert(list.index_buffer.is_dirty);
    assert(list.index_buffer.buffer == 0x3001);
    assert(list.index_buffer.offset == 0x100);
    assert(list.index_buffer.size == 1024);
    assert(list.index_buffer.vk_type == VK_INDEX_TYPE_UINT16);

    list.index_buffer.is_dirty = false;
    d3d12_command_list_IASetIndexBuffer(&list, &ibv);
    assert(!list.index_buffer.is_dirty);

    /* Format change dirties. */
    ibv.Format = DXGI_FORMAT_R32_UINT;
    d3d12_command_list_IASetIndexBuffer(&list, &ibv);
    assert(list.index_buffer.is_dirty);
    assert(list.index_buffer.vk_type == VK_INDEX_TYPE_UINT32);
    list.index_buffer.is_dirty = false;

    /* Non-null -> NULL transition dirties once, second NULL is no-op. */
    d3d12_command_list_IASetIndexBuffer(&list, NULL);
    assert(list.index_buffer.is_dirty);
    assert(list.index_buffer.buffer == VK_NULL_HANDLE);
    list.index_buffer.is_dirty = false;
    d3d12_command_list_IASetIndexBuffer(&list, NULL);
    assert(!list.index_buffer.is_dirty);

    /* VBO per-slot dedup + zero pipeline invalidation on stride change. */
    memset(vbvs, 0, sizeof(vbvs));
    for (i = 0; i < 4; i++)
    {
        vbvs[i].BufferLocation = 0x400000 + i * 256;
        vbvs[i].SizeInBytes = 256;
        vbvs[i].StrideInBytes = 32;
    }

    d3d12_command_list_IASetVertexBuffers(&list, 0, 4, vbvs);
    assert(list.dynamic_state.dirty_vbos == 0xfu);
    assert(list.dynamic_state.dirty_flags == VKD3D_DYNAMIC_STATE_VERTEX_BUFFER_STRIDE);
    assert(g_invalidate_pipeline_calls == 0);

    /* Identical rebind is a complete no-op. */
    list.dynamic_state.dirty_vbos = 0;
    list.dynamic_state.dirty_flags = 0;
    d3d12_command_list_IASetVertexBuffers(&list, 0, 4, vbvs);
    assert(list.dynamic_state.dirty_vbos == 0);
    assert(list.dynamic_state.dirty_flags == 0);
    assert(g_invalidate_pipeline_calls == 0);

    /* Stride-only change on slot 2 dirties ONLY slot 2 and NEVER invalidates pipeline. */
    vbvs[2].StrideInBytes = 48;
    d3d12_command_list_IASetVertexBuffers(&list, 0, 4, vbvs);
    assert(list.dynamic_state.dirty_vbos == (1u << 2));
    assert(list.dynamic_state.dirty_flags == VKD3D_DYNAMIC_STATE_VERTEX_BUFFER_STRIDE);
    assert(list.dynamic_state.vertex_strides[2] == 48);
    assert(g_invalidate_pipeline_calls == 0);

    /* Full 32-slot bind exercises slot 31 bit shift with zero UBSan overflow. */
    list.dynamic_state.dirty_vbos = 0;
    list.dynamic_state.dirty_flags = 0;
    for (i = 0; i < D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT; i++)
    {
        vbvs[i].BufferLocation = 0x500000 + i * 64;
        vbvs[i].SizeInBytes = 64;
        vbvs[i].StrideInBytes = 16;
    }
    d3d12_command_list_IASetVertexBuffers(&list, 0, D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT, vbvs);
    assert(list.dynamic_state.dirty_vbos == 0xffffffffu);
    assert(g_invalidate_pipeline_calls == 0);
}

static void test_viewport_and_scissor_dedup(void)
{
    struct d3d12_command_list list;
    struct d3d12_device device;
    struct d3d12_command_allocator allocator;
    D3D12_VIEWPORT vps[2] = {
        { 0.0f, 0.0f, 1920.0f, 1080.0f, 0.0f, 1.0f },
        { 10.0f, 20.0f, 0.0f, 100.0f, 0.0f, 1.0f },
    };
    D3D12_RECT rects[2] = {
        { 0, 0, 1920, 1080 },
        { -5, -10, 100, 200 },
    };

    init_list(&list, &device, &allocator);

    /* Viewports */
    d3d12_command_list_RSSetViewports(&list, 2, vps);
    assert(list.dynamic_state.dirty_flags == (VKD3D_DYNAMIC_STATE_VIEWPORT | VKD3D_DYNAMIC_STATE_SCISSOR));
    assert(list.dynamic_state.viewport_count == 2);

    list.dynamic_state.dirty_flags = 0;
    d3d12_command_list_RSSetViewports(&list, 2, vps);
    assert(list.dynamic_state.dirty_flags == 0);

    /* Clamped width <= 0 produces identical VkViewport -> no-op. */
    vps[1].Width = -4.0f;
    d3d12_command_list_RSSetViewports(&list, 2, vps);
    assert(list.dynamic_state.dirty_flags == 0);

    /* Shrinking viewport_count resets tail to degenerate_viewport and dirties. */
    d3d12_command_list_RSSetViewports(&list, 1, vps);
    assert(list.dynamic_state.dirty_flags == (VKD3D_DYNAMIC_STATE_VIEWPORT | VKD3D_DYNAMIC_STATE_SCISSOR));
    assert(list.dynamic_state.viewport_count == 1);
    assert(memcmp(&list.dynamic_state.viewports[1], &degenerate_viewport, sizeof(degenerate_viewport)) == 0);

    /* Scissors */
    list.dynamic_state.dirty_flags = 0;
    d3d12_command_list_RSSetScissorRects(&list, 2, rects);
    assert(list.dynamic_state.dirty_flags == VKD3D_DYNAMIC_STATE_SCISSOR);
    assert(list.dynamic_state.scissor_count == 2);

    list.dynamic_state.dirty_flags = 0;
    d3d12_command_list_RSSetScissorRects(&list, 2, rects);
    assert(list.dynamic_state.dirty_flags == 0);

    /* Negative left/top clamping to same (0, 0) produces identical VkRect2D -> no-op. */
    rects[1].left = -99;
    rects[1].top = -42;
    d3d12_command_list_RSSetScissorRects(&list, 2, rects);
    assert(list.dynamic_state.dirty_flags == 0);

    /* Shrinking scissor_count zeroes tail and dirties. */
    d3d12_command_list_RSSetScissorRects(&list, 1, rects);
    assert(list.dynamic_state.dirty_flags == VKD3D_DYNAMIC_STATE_SCISSOR);
    assert(list.dynamic_state.scissor_count == 1);
    assert(list.dynamic_state.scissors[1].extent.width == 0 && list.dynamic_state.scissors[1].extent.height == 0);
}

static void test_set_descriptor_heaps_noop_early_out(void)
{
    struct d3d12_command_list list;
    struct d3d12_device device;
    struct d3d12_command_allocator allocator;
    struct d3d12_root_signature rs;
    struct d3d12_descriptor_heap res1, res2, smp1, smp2;
    ID3D12DescriptorHeap *heaps[2];

    init_list(&list, &device, &allocator);
    memset(&rs, 0, sizeof(rs));
    rs.device = &device;
    rs.descriptor_table_count = 2;
    rs.descriptor_table_mask = 0x18ull;
    rs.root_constant_mask = 0x3ull;
    rs.root_descriptor_raw_va_mask = 0x4ull;
    rs.heap.redzone_style = VKD3D_ROOT_SIGNATURE_HEAP_REDZONE_STYLE_INLINE;

    list.graphics_bindings.root_signature = &rs;
    list.compute_bindings.root_signature = &rs;

    res1.desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
    res1.descriptor_buffer.va = 0x800000;
    res1.descriptor_buffer.size = 65536;
    res1.descriptor_buffer.reserved_offset = 4096;

    res2.desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
    res2.descriptor_buffer.va = 0x900000;
    res2.descriptor_buffer.size = 65536;
    res2.descriptor_buffer.reserved_offset = 4096;

    smp1.desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER;
    smp1.descriptor_buffer.va = 0xa00000;
    smp1.descriptor_buffer.size = 4096;
    smp1.descriptor_buffer.reserved_offset = 0;

    smp2.desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER;
    smp2.descriptor_buffer.va = 0xb00000;
    smp2.descriptor_buffer.size = 4096;
    smp2.descriptor_buffer.reserved_offset = 0;

    /* Initial SetDescriptorHeaps binds global heap and invalidates root parameters. */
    heaps[0] = &res1;
    heaps[1] = &smp1;
    d3d12_command_list_set_descriptor_heaps(&list, 2, heaps);
    assert(g_update_global_heap_calls == 1);
    assert(list.graphics_bindings.dirty_flags & VKD3D_PIPELINE_DIRTY_INLINE_REDZONE);
    assert(list.graphics_bindings.root_constant_dirty_mask == rs.root_constant_mask);
    assert(list.graphics_bindings.descriptor_table_dirty_mask == rs.descriptor_table_mask);
    assert(list.compute_bindings.dirty_flags & VKD3D_PIPELINE_DIRTY_INLINE_REDZONE);

    /* Clear dirty state (simulating draws/dispatches). */
    list.graphics_bindings.dirty_flags = 0;
    list.graphics_bindings.root_constant_dirty_mask = 0;
    list.graphics_bindings.descriptor_table_dirty_mask = 0;
    list.graphics_bindings.root_descriptor_dirty_mask = 0;
    list.compute_bindings.dirty_flags = 0;
    list.compute_bindings.root_constant_dirty_mask = 0;
    list.compute_bindings.descriptor_table_dirty_mask = 0;
    list.compute_bindings.root_descriptor_dirty_mask = 0;

    /* Redundant SetDescriptorHeaps with identical heaps must NOT invalidate root params! */
    d3d12_command_list_set_descriptor_heaps(&list, 2, heaps);
    assert(g_update_global_heap_calls == 1);
    assert(list.graphics_bindings.dirty_flags == 0);
    assert(list.graphics_bindings.root_constant_dirty_mask == 0);
    assert(list.graphics_bindings.descriptor_table_dirty_mask == 0);
    assert(list.graphics_bindings.root_descriptor_dirty_mask == 0);
    assert(list.compute_bindings.dirty_flags == 0);
    assert(list.compute_bindings.root_constant_dirty_mask == 0);
    assert(list.compute_bindings.descriptor_table_dirty_mask == 0);
    assert(list.compute_bindings.root_descriptor_dirty_mask == 0);

    /* Changing resource heap DOES update global heap and invalidate root parameters. */
    heaps[0] = &res2;
    d3d12_command_list_set_descriptor_heaps(&list, 2, heaps);
    assert(g_update_global_heap_calls == 2);
    assert(list.graphics_bindings.dirty_flags & VKD3D_PIPELINE_DIRTY_INLINE_REDZONE);
    assert(list.graphics_bindings.root_constant_dirty_mask == rs.root_constant_mask);
    assert(list.graphics_bindings.descriptor_table_dirty_mask == rs.descriptor_table_mask);
    assert(list.compute_bindings.dirty_flags & VKD3D_PIPELINE_DIRTY_INLINE_REDZONE);

    /* Changing sampler heap updates global heap and invalidates root parameters when resource heap is set. */
    list.graphics_bindings.dirty_flags = 0;
    heaps[1] = &smp2;
    d3d12_command_list_set_descriptor_heaps(&list, 2, heaps);
    assert(g_update_global_heap_calls == 3);
    assert(list.graphics_bindings.dirty_flags & VKD3D_PIPELINE_DIRTY_INLINE_REDZONE);
}

int main(void)
{
    test_hoisted_cbv_and_table_dedup();
    test_root_constants_dedup();
    test_root_push_ranges(false);
    test_root_push_ranges(true);
    test_root_descriptors_dedup();
    test_ibo_and_vbo_dedup();
    test_viewport_and_scissor_dedup();
    test_set_descriptor_heaps_noop_early_out();
    printf("All draw state deduplication & hoisted CBV tests passed\n");
    return 0;
}
