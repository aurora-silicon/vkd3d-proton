#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "enums.h"

typedef uint32_t UINT;
typedef uint64_t UINT64;
typedef uint32_t VkBool32;
typedef uint64_t VkDeviceSize;
typedef uint64_t VkDeviceAddress;
typedef void *VkDevice;
typedef void *VkBuffer;
typedef void *VkBufferView;
typedef uint32_t VkFormat;
typedef uint32_t VkDescriptorType;
typedef uint32_t VkStructureType;
typedef uint32_t DXGI_FORMAT;
typedef uint32_t vkd3d_descriptor_qa_flags;
typedef uintptr_t vkd3d_cpu_descriptor_va_t;

#define VKD3D_UNUSED __attribute__((unused))
#define VK_NULL_HANDLE NULL
#define VK_WHOLE_SIZE (~0ull)
#define VK_CALL(call) (vk_procs->call)
#define INFO(...) do { } while (0)
#define FIXME(...) do { } while (0)

#define VKD3D_MIN_VIEW_DESCRIPTOR_COUNT 1000000u
#define VKD3D_VENDOR_ID_INTEL 0x8086u
#define VKD3D_VENDOR_ID_NVIDIA 0x10deu
#define VKD3D_VENDOR_ID_QUALCOMM 0x5143u

#define VK_STRUCTURE_TYPE_DESCRIPTOR_GET_INFO_EXT 1000316004u
#define VK_STRUCTURE_TYPE_DESCRIPTOR_ADDRESS_INFO_EXT 1000316003u

#define VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER 5u
#define VK_DESCRIPTOR_TYPE_STORAGE_BUFFER 7u

#define VK_FORMAT_UNDEFINED 0u
#define VK_FORMAT_R32_UINT 98u
#define VK_FORMAT_R32G32_UINT 101u
#define VK_FORMAT_R32G32B32A32_UINT 107u

#define DXGI_FORMAT_UNKNOWN 0u
#define DXGI_FORMAT_R32G32B32A32_UINT 3u
#define DXGI_FORMAT_R32G32_UINT 17u
#define DXGI_FORMAT_R32_UINT 42u

#define D3D12_BUFFER_UAV_FLAG_RAW 1u

typedef enum D3D12_DESCRIPTOR_RANGE_TYPE
{
    D3D12_DESCRIPTOR_RANGE_TYPE_SRV = 0,
    D3D12_DESCRIPTOR_RANGE_TYPE_UAV = 1,
} D3D12_DESCRIPTOR_RANGE_TYPE;

typedef enum D3D12_UAV_DIMENSION
{
    D3D12_UAV_DIMENSION_BUFFER = 1,
    D3D12_UAV_DIMENSION_BUFFER_BYTE_OFFSET = 9,
} D3D12_UAV_DIMENSION;

typedef struct D3D12_BUFFER_UAV
{
    UINT64 FirstElement;
    UINT NumElements;
    UINT StructureByteStride;
    UINT64 CounterOffsetInBytes;
    UINT Flags;
} D3D12_BUFFER_UAV;

typedef struct D3D12_BUFFER_BYTE_OFFSET_UAV
{
    UINT64 Offset;
    UINT64 Size;
    UINT StructureByteStride;
    UINT64 CounterOffsetInBytes;
    UINT Flags;
} D3D12_BUFFER_BYTE_OFFSET_UAV;

typedef struct D3D12_UNORDERED_ACCESS_VIEW_DESC
{
    DXGI_FORMAT Format;
    D3D12_UAV_DIMENSION ViewDimension;
    union
    {
        D3D12_BUFFER_UAV Buffer;
        D3D12_BUFFER_BYTE_OFFSET_UAV BufferByteOffset;
    };
} D3D12_UNORDERED_ACCESS_VIEW_DESC;

enum vkd3d_bindless_set_flag
{
    VKD3D_BINDLESS_SET_SRV = (1u << 0),
    VKD3D_BINDLESS_SET_UAV = (1u << 1),
    VKD3D_BINDLESS_SET_BUFFER = (1u << 2),
    VKD3D_BINDLESS_SET_IMAGE = (1u << 3),
    VKD3D_BINDLESS_SET_RAW_SSBO = (1u << 4),
};

enum vkd3d_shader_binding_flag
{
    VKD3D_SHADER_BINDING_FLAG_IMAGE = (1u << 0),
    VKD3D_SHADER_BINDING_FLAG_BUFFER = (1u << 1),
    VKD3D_SHADER_BINDING_FLAG_BINDLESS = (1u << 2),
    VKD3D_SHADER_BINDING_FLAG_RAW_SSBO = (1u << 3),
    VKD3D_SHADER_BINDING_FLAG_AUX_BUFFER = (1u << 4),
    VKD3D_SHADER_BINDING_FLAG_RAW_VA = (1u << 5),
};

#define VKD3D_DESCRIPTOR_FLAG_RAW_VA_AUX_BUFFER (1u << 0)
#define VKD3D_DESCRIPTOR_FLAG_BUFFER_OFFSET (1u << 1)
#define VKD3D_DESCRIPTOR_FLAG_SINGLE_DESCRIPTOR (1u << 2)

#define VKD3D_DESCRIPTOR_QA_TYPE_STORAGE_BUFFER_BIT (1u << 0)
#define VKD3D_DESCRIPTOR_QA_TYPE_STORAGE_TEXEL_BUFFER_BIT (1u << 1)
#define VKD3D_DESCRIPTOR_QA_TYPE_RAW_VA_BIT (1u << 2)

#define VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_TYPED 0u
#define VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_RAW 1u

static bool stub_config_mutable_single_set = false;
static bool stub_config_force_raw_va_cbv = false;
#define VKD3D_CONFIG_FLAG_IS_SET(flag) stub_config_is_set_##flag()
static inline bool stub_config_is_set_MUTABLE_SINGLE_SET(void) { return stub_config_mutable_single_set; }
static inline bool stub_config_is_set_FORCE_RAW_VA_CBV(void) { return stub_config_force_raw_va_cbv; }

struct vkd3d_shader_descriptor_binding
{
    uint32_t set;
    uint32_t binding;
};

struct vkd3d_shader_resource_binding
{
    uint32_t flags;
    struct vkd3d_shader_descriptor_binding binding;
};

struct vkd3d_descriptor_binding
{
    uint32_t set;
    uint32_t binding;
};

struct vkd3d_bound_buffer_range
{
    uint32_t offset;
    uint32_t range;
    uint32_t pad0;
    uint32_t pad1;
};

typedef struct VkDescriptorBufferInfo
{
    VkBuffer buffer;
    VkDeviceSize offset;
    VkDeviceSize range;
} VkDescriptorBufferInfo;

union vkd3d_descriptor_info
{
    VkDescriptorBufferInfo buffer;
    VkBufferView buffer_view;
};

typedef struct VkWriteDescriptorSet
{
    uint32_t set;
    uint32_t binding;
    VkDescriptorType type;
    union vkd3d_descriptor_info info;
} VkWriteDescriptorSet;

typedef struct VkDescriptorAddressInfoEXT
{
    VkStructureType sType;
    const void *pNext;
    VkDeviceAddress address;
    VkDeviceSize range;
    VkFormat format;
} VkDescriptorAddressInfoEXT;

typedef struct VkDescriptorGetInfoEXT
{
    VkStructureType sType;
    const void *pNext;
    VkDescriptorType type;
    union
    {
        const VkDescriptorAddressInfoEXT *pStorageBuffer;
        const VkDescriptorAddressInfoEXT *pStorageTexelBuffer;
    } data;
} VkDescriptorGetInfoEXT;

struct vkd3d_view
{
    VkBufferView vk_buffer_view;
};

struct vkd3d_format
{
    uint32_t byte_count;
};

struct vkd3d_descriptor_metadata_buffer_view
{
    VkDeviceAddress va;
    VkDeviceSize range;
    DXGI_FORMAT dxgi_format;
    uint32_t flags;
};

struct vkd3d_descriptor_metadata_view
{
    union
    {
        struct vkd3d_descriptor_metadata_buffer_view buffer;
    } info;
    uint64_t qa_cookie;
};

struct d3d12_desc_split_types
{
    uint32_t set_info_mask;
    struct vkd3d_descriptor_binding single_binding;
};

struct vkd3d_host_visible_buffer_range
{
    void *host_ptr;
};

struct d3d12_descriptor_heap
{
    struct vkd3d_host_visible_buffer_range buffer_ranges;
    struct vkd3d_host_visible_buffer_range raw_va_aux_buffer;
    struct vkd3d_host_visible_buffer_range descriptor_heap_info;
    uint64_t cookie;
    uint8_t payloads[2][64];
};

struct d3d12_desc_split
{
    struct d3d12_descriptor_heap *heap;
    struct d3d12_desc_split_types *types;
    struct vkd3d_descriptor_metadata_view *view;
    uint32_t offset;
};

struct d3d12_resource
{
    struct
    {
        VkDeviceAddress va;
        VkDeviceSize size;
        uint64_t cookie;
    } res;
    bool is_buffer;
};

struct vkd3d_bindless_state
{
    uint32_t flags;
    uint32_t packed_raw_buffer_offset;
};

struct vkd3d_physical_device_info
{
    struct
    {
        uint32_t maxPerStageDescriptorUpdateAfterBindUniformBuffers;
    } vulkan_1_2_properties;
    struct
    {
        bool descriptorBindingUniformBufferUpdateAfterBind;
        bool shaderUniformBufferArrayNonUniformIndexing;
    } vulkan_1_2_features;
    struct
    {
        struct
        {
            struct
            {
                uint32_t minStorageBufferOffsetAlignment;
            } limits;
            uint32_t vendorID;
        } properties;
    } properties2;
    struct
    {
        uint32_t maxPushDescriptors;
    } push_descriptor_properties;
    struct
    {
        bool bufferlessPushDescriptors;
        size_t robustStorageBufferDescriptorSize;
        size_t robustStorageTexelBufferDescriptorSize;
    } descriptor_buffer_properties;
    struct
    {
        bool deviceGeneratedCommands;
    } device_generated_commands_features;
};

struct vkd3d_vulkan_info
{
    bool KHR_push_descriptor;
    bool EXT_mutable_descriptor_type;
};

struct vkd3d_vk_device_procs
{
    void (*vkGetDescriptorEXT)(VkDevice device, const VkDescriptorGetInfoEXT *info,
            size_t data_size, void *descriptor);
    void (*vkUpdateDescriptorSets)(VkDevice device, uint32_t write_count,
            const VkWriteDescriptorSet *writes, uint32_t copy_count, const void *copies);
};

struct d3d12_device
{
    VkDevice vk_device;
    struct vkd3d_vk_device_procs vk_procs;
    struct vkd3d_bindless_state bindless_state;
    struct vkd3d_physical_device_info device_info;
    struct vkd3d_vulkan_info vk_info;
    bool stub_uses_descriptor_buffers;
    bool stub_uses_borealis_queue_policy;
    bool stub_supports_mutable_type;
    bool stub_supports_embedded_mutable_type;
    bool stub_supports_embedded_packed_metadata;
};

struct d3d12_root_signature
{
    struct d3d12_device *device;
    struct vkd3d_shader_descriptor_binding raw_va_aux_buffer_binding;
};

struct vkd3d_descriptor_set_context
{
    int unused;
};

/* Recorded calls from vkGetDescriptorEXT / null descriptor / QA hooks. */
struct recorded_descriptor
{
    bool written;
    bool via_cached_null;
    VkDescriptorType type;
    VkDeviceAddress address;
    VkDeviceSize range;
    VkFormat format;
    size_t data_size;
};

static _Alignas(32) uint8_t embedded_slot[128];
static struct recorded_descriptor recorded_set0;
static struct recorded_descriptor recorded_set1;
static struct d3d12_desc_split active_desc_split;
static bool recorded_null_template_called;
static VkDescriptorType recorded_null_template_type;
static vkd3d_descriptor_qa_flags recorded_qa_flags;
static uint32_t recorded_update_count;

static void stub_vkGetDescriptorEXT(VkDevice device, const VkDescriptorGetInfoEXT *info,
        size_t data_size, void *descriptor)
{
    struct recorded_descriptor *dst = NULL;
    const VkDescriptorAddressInfoEXT *addr = NULL;

    assert(info->sType == VK_STRUCTURE_TYPE_DESCRIPTOR_GET_INFO_EXT);
    assert(!info->pNext);
    if (descriptor == embedded_slot || descriptor == embedded_slot + 96)
    {
        bool raw = descriptor == embedded_slot + 96;
        assert(data_size == (raw ? 32u : 96u));
        dst = raw ? &recorded_set1 : &recorded_set0;
        memset(descriptor, raw ? 0x77 : 0x55, data_size);
    }
    else if (active_desc_split.heap && descriptor == active_desc_split.heap->payloads[0])
        dst = &recorded_set0;
    else if (active_desc_split.heap && descriptor == active_desc_split.heap->payloads[1])
        dst = &recorded_set1;
    assert(dst != NULL);

    if (info->type == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER)
        addr = info->data.pStorageBuffer;
    else if (info->type == VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER)
        addr = info->data.pStorageTexelBuffer;
    assert(addr != NULL);
    assert(addr->sType == VK_STRUCTURE_TYPE_DESCRIPTOR_ADDRESS_INFO_EXT);
    assert(!addr->pNext);

    dst->written = true;
    dst->via_cached_null = false;
    dst->type = info->type;
    dst->address = addr->address;
    dst->range = addr->range;
    dst->format = addr->format;
    dst->data_size = data_size;
}

static void d3d12_desc_write_cached_null_payload(struct d3d12_device *device,
        VkDescriptorType type, size_t size, void *descriptor)
{
    struct recorded_descriptor *dst = NULL;

    (void)device;
    if (descriptor == active_desc_split.heap->payloads[0])
        dst = &recorded_set0;
    else if (descriptor == active_desc_split.heap->payloads[1])
        dst = &recorded_set1;
    assert(dst != NULL);

    dst->written = true;
    dst->via_cached_null = true;
    dst->type = type;
    dst->address = 0;
    dst->range = VK_WHOLE_SIZE;
    dst->format = VK_FORMAT_UNDEFINED;
    dst->data_size = size;
}

static void stub_vkUpdateDescriptorSets(VkDevice device, uint32_t write_count,
        const VkWriteDescriptorSet *writes, uint32_t copy_count, const void *copies)
{
    recorded_update_count += write_count;
}

static bool d3d12_device_uses_descriptor_buffers(const struct d3d12_device *device)
{
    return device->stub_uses_descriptor_buffers;
}

static bool d3d12_device_use_descriptor_heap(const struct d3d12_device *device)
{
    return (device->bindless_state.flags & VKD3D_BINDLESS_HEAP) != 0;
}

static bool d3d12_device_use_ssbo_raw_buffer(const struct d3d12_device *device)
{
    return (device->bindless_state.flags & VKD3D_BINDLESS_RAW_SSBO) != 0;
}

static bool d3d12_device_uses_borealis_queue_policy(const struct d3d12_device *device)
{
    return device->stub_uses_borealis_queue_policy;
}

static bool vkd3d_bindless_supports_mutable_type(const struct d3d12_device *device, uint32_t flags)
{
    return device->stub_supports_mutable_type;
}

static bool vkd3d_bindless_supports_embedded_mutable_type(const struct d3d12_device *device, uint32_t flags)
{
    return device->stub_supports_embedded_mutable_type;
}

static bool vkd3d_bindless_supports_embedded_packed_metadata(const struct d3d12_device *device)
{
    return device->stub_supports_embedded_packed_metadata;
}

static enum vkd3d_bindless_set_flag vkd3d_bindless_set_flag_from_descriptor_range_type(
        D3D12_DESCRIPTOR_RANGE_TYPE range_type)
{
    return range_type == D3D12_DESCRIPTOR_RANGE_TYPE_UAV ? VKD3D_BINDLESS_SET_UAV : VKD3D_BINDLESS_SET_SRV;
}

static bool vkd3d_bindless_state_find_binding(const struct vkd3d_bindless_state *bindless_state,
        uint32_t flags, struct vkd3d_shader_descriptor_binding *binding)
{
    if (flags & VKD3D_BINDLESS_SET_BUFFER)
    {
        binding->set = 0;
        binding->binding = 0;
        return true;
    }
    if (flags & VKD3D_BINDLESS_SET_RAW_SSBO)
    {
        if (!(bindless_state->flags & VKD3D_BINDLESS_RAW_SSBO))
            return false;
        binding->set = 1;
        binding->binding = 0;
        return true;
    }
    if (flags & VKD3D_BINDLESS_SET_IMAGE)
    {
        binding->set = 0;
        binding->binding = 1;
        return true;
    }
    return false;
}

static void d3d12_descriptor_heap_write_null_descriptor_template(vkd3d_cpu_descriptor_va_t desc_va,
        VkDescriptorType type)
{
    recorded_null_template_called = true;
    recorded_null_template_type = type;
}

static struct d3d12_desc_split d3d12_desc_decode_va(vkd3d_cpu_descriptor_va_t desc_va)
{
    return active_desc_split;
}

static void vkd3d_get_metadata_buffer_view_for_resource_legacy(struct d3d12_device *device,
        struct d3d12_resource *resource, DXGI_FORMAT format, uint64_t first_element,
        uint32_t num_elements, uint32_t stride, struct vkd3d_descriptor_metadata_buffer_view *view)
{
    uint64_t elem_size = stride ? stride : 4u;
    memset(view, 0, sizeof(*view));
    view->va = resource->res.va + first_element * elem_size;
    view->range = (uint64_t)num_elements * elem_size;
    view->dxgi_format = format;
}

static void vkd3d_get_metadata_buffer_view_for_resource_legacy_byte_offset(struct d3d12_device *device,
        struct d3d12_resource *resource, DXGI_FORMAT format, uint64_t offset,
        uint64_t size, uint32_t stride, struct vkd3d_descriptor_metadata_buffer_view *view)
{
    memset(view, 0, sizeof(*view));
    view->va = resource->res.va + offset;
    view->range = size;
    view->dxgi_format = format;
}

static uint32_t vkd3d_bindless_state_find_set_info_index_fast(struct d3d12_device *device,
        uint32_t fast_index, uint32_t flags)
{
    return fast_index;
}

static struct vkd3d_descriptor_binding vkd3d_bindless_state_binding_from_info_index(
        struct vkd3d_bindless_state *bindless_state, uint32_t info_index)
{
    struct vkd3d_descriptor_binding b;
    b.set = info_index;
    b.binding = 0;
    return b;
}

static void *d3d12_descriptor_heap_get_mapped_payload(struct d3d12_descriptor_heap *heap,
        uint32_t set, uint32_t offset)
{
    assert(set < 2);
    return heap->payloads[set];
}

static const struct vkd3d_format *vkd3d_get_format(struct d3d12_device *device,
        DXGI_FORMAT dxgi_format, bool depth_stencil)
{
    static const struct vkd3d_format f4 = { 4 };
    return &f4;
}

static void vkd3d_buffer_view_get_bound_range_ssbo(struct d3d12_device *device,
        struct d3d12_resource *resource, uint64_t offset, uint64_t size,
        VkDescriptorBufferInfo *buffer_info, struct vkd3d_bound_buffer_range *bound_range)
{
    memset(buffer_info, 0, sizeof(*buffer_info));
    buffer_info->offset = offset;
    buffer_info->range = size;
    bound_range->offset = (uint32_t)offset;
    bound_range->range = (uint32_t)size;
}

static void vkd3d_init_write_descriptor_set(VkWriteDescriptorSet *write, struct d3d12_desc_split *d,
        struct vkd3d_descriptor_binding binding, VkDescriptorType type,
        union vkd3d_descriptor_info *info)
{
    write->set = binding.set;
    write->binding = binding.binding;
    write->type = type;
    write->info = *info;
}

static bool d3d12_resource_is_buffer(const struct d3d12_resource *resource)
{
    return resource && resource->is_buffer;
}

static VkFormat vkd3d_internal_get_vk_format(struct d3d12_device *device, DXGI_FORMAT format)
{
    switch (format)
    {
        case DXGI_FORMAT_R32_UINT: return VK_FORMAT_R32_UINT;
        case DXGI_FORMAT_R32G32_UINT: return VK_FORMAT_R32G32_UINT;
        case DXGI_FORMAT_R32G32B32A32_UINT: return VK_FORMAT_R32G32B32A32_UINT;
        default: return VK_FORMAT_UNDEFINED;
    }
}

static DXGI_FORMAT vkd3d_structured_uav_to_texel_buffer_dxgi_format(uint32_t stride)
{
    switch (stride)
    {
        case 4: return DXGI_FORMAT_R32_UINT;
        case 8: return DXGI_FORMAT_R32G32_UINT;
        case 16: return DXGI_FORMAT_R32G32B32A32_UINT;
        default: return DXGI_FORMAT_UNKNOWN;
    }
}

static unsigned int vkd3d_view_flags_from_d3d12_buffer_uav_flags(UINT flags)
{
    return flags;
}

static bool vkd3d_buffer_view_get_aligned_view(struct d3d12_device *device,
        struct d3d12_resource *resource, DXGI_FORMAT format, unsigned int flags,
        uint64_t first_element, uint32_t num_elements, uint32_t stride,
        struct vkd3d_bound_buffer_range *bound_range, struct vkd3d_view **view)
{
    static struct vkd3d_view dummy_view;
    *view = &dummy_view;
    return true;
}

static void vkd3d_descriptor_metadata_view_set_qa_cookie(struct vkd3d_descriptor_metadata_view *view,
        uint64_t cookie)
{
    view->qa_cookie = cookie;
}

static uint64_t vkd3d_null_cookie(void)
{
    return 0;
}

static void vkd3d_descriptor_debug_write_descriptor(void *heap_info, uint64_t heap_cookie,
        uint32_t offset, vkd3d_descriptor_qa_flags flags, uint64_t view_cookie)
{
    recorded_qa_flags = flags;
}

/* The shader-visible slot has no CPU metadata. */
struct d3d12_desc_split_metadata
{
    struct vkd3d_descriptor_metadata_view *view;
};

static struct d3d12_desc_split_metadata d3d12_desc_decode_metadata(
        struct d3d12_device *device, vkd3d_cpu_descriptor_va_t va)
{
    assert(va == (uintptr_t)embedded_slot);
    return (struct d3d12_desc_split_metadata){NULL};
}

static void d3d12_descriptor_heap_write_null_descriptor_template_embedded(
        struct d3d12_device *device, vkd3d_cpu_descriptor_va_t va, VkDescriptorType type)
{
    assert(0 && "Unexpected NULL resource");
}

#include "functions.h"

static void init_base_device(struct d3d12_device *dev)
{
    memset(dev, 0, sizeof(*dev));
    dev->vk_procs.vkGetDescriptorEXT = stub_vkGetDescriptorEXT;
    dev->vk_procs.vkUpdateDescriptorSets = stub_vkUpdateDescriptorSets;
    dev->device_info.vulkan_1_2_properties.maxPerStageDescriptorUpdateAfterBindUniformBuffers =
            VKD3D_MIN_VIEW_DESCRIPTOR_COUNT;
    dev->device_info.vulkan_1_2_features.descriptorBindingUniformBufferUpdateAfterBind = true;
    dev->device_info.vulkan_1_2_features.shaderUniformBufferArrayNonUniformIndexing = true;
    dev->device_info.properties2.properties.limits.minStorageBufferOffsetAlignment = 16;
    dev->device_info.descriptor_buffer_properties.robustStorageBufferDescriptorSize = 16;
    dev->device_info.descriptor_buffer_properties.robustStorageTexelBufferDescriptorSize = 16;
}

static void test_bindless_flags_selection(void)
{
    struct d3d12_device dev;
    uint32_t flags;

    /* 1. Non-embedded mutable split descriptor buffers (e.g. Borealis / NV no_descriptor_heap) */
    init_base_device(&dev);
    dev.stub_uses_descriptor_buffers = true;
    dev.stub_supports_mutable_type = true;
    dev.stub_supports_embedded_mutable_type = false;
    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((flags & VKD3D_BINDLESS_MUTABLE_TYPE_SPLIT_RAW_TYPED) != 0);
    assert((flags & VKD3D_BINDLESS_MUTABLE_EMBEDDED) == 0);
    assert((flags & VKD3D_BINDLESS_TYPED_UAV_COUNTER) != 0);

    /* 2. Embedded mutable descriptor buffers (e.g. RADV no_descriptor_heap) */
    init_base_device(&dev);
    dev.stub_uses_descriptor_buffers = true;
    dev.stub_supports_mutable_type = true;
    dev.stub_supports_embedded_mutable_type = true;
    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((flags & VKD3D_BINDLESS_MUTABLE_EMBEDDED) != 0);
    assert((flags & VKD3D_BINDLESS_TYPED_UAV_COUNTER) != 0);

    /* 3. Non-mutable descriptor buffers with separate raw SSBO and storage texel sets */
    init_base_device(&dev);
    dev.stub_uses_descriptor_buffers = true;
    dev.stub_supports_mutable_type = false;
    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((flags & VKD3D_BINDLESS_RAW_SSBO) != 0);
    assert((flags & VKD3D_BINDLESS_TYPED_UAV_COUNTER) != 0);

    /* 4. Descriptor buffers without RAW_SSBO (minStorageBufferOffsetAlignment > 16): must stay OFF */
    init_base_device(&dev);
    dev.stub_uses_descriptor_buffers = true;
    dev.stub_supports_mutable_type = true;
    dev.device_info.properties2.properties.limits.minStorageBufferOffsetAlignment = 64;
    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((flags & VKD3D_BINDLESS_RAW_SSBO) == 0);
    assert((flags & VKD3D_BINDLESS_TYPED_UAV_COUNTER) == 0);

    /* 5. Legacy vkUpdateDescriptorSets (TYPED_OFFSET_BUFFER set): must stay OFF */
    init_base_device(&dev);
    dev.stub_uses_descriptor_buffers = false;
    dev.stub_supports_mutable_type = true;
    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((flags & VKD3D_TYPED_OFFSET_BUFFER) != 0);
    assert((flags & VKD3D_BINDLESS_TYPED_UAV_COUNTER) == 0);

    /* 6. Legacy Intel single-set mutable: must stay OFF */
    init_base_device(&dev);
    dev.stub_uses_descriptor_buffers = false;
    dev.stub_supports_mutable_type = true;
    dev.device_info.properties2.properties.vendorID = VKD3D_VENDOR_ID_INTEL;
    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((flags & VKD3D_BINDLESS_MUTABLE_TYPE_RAW_SSBO) != 0);
    assert((flags & VKD3D_BINDLESS_TYPED_UAV_COUNTER) == 0);
}

static void test_root_signature_aux_bindings(void)
{
    struct d3d12_device dev;
    struct d3d12_root_signature rs;
    struct vkd3d_descriptor_set_context ctx = { 0 };
    struct vkd3d_shader_resource_binding binding;
    struct vkd3d_shader_resource_binding out[8];
    uint32_t count;

    /* A. Non-embedded descriptor buffers with TYPED_UAV_COUNTER:
     *    UAV AUX_BUFFER -> typed set 0 without RAW_VA; SRV RTAS AUX_BUFFER -> raw_va_aux_buffer with RAW_VA. */
    init_base_device(&dev);
    dev.bindless_state.flags = VKD3D_BINDLESS_RAW_SSBO | VKD3D_BINDLESS_MUTABLE_TYPE_SPLIT_RAW_TYPED |
            VKD3D_BINDLESS_TYPED_UAV_COUNTER;
    rs.device = &dev;
    rs.raw_va_aux_buffer_binding.set = 0;
    rs.raw_va_aux_buffer_binding.binding = 7;

    memset(&binding, 0, sizeof(binding));
    count = 0;
    d3d12_root_signature_init_srv_uav_binding(&rs, &ctx, D3D12_DESCRIPTOR_RANGE_TYPE_UAV, &binding, out, &count);
    assert(count == 4);
    assert(out[0].flags == (VKD3D_SHADER_BINDING_FLAG_BINDLESS | VKD3D_SHADER_BINDING_FLAG_AUX_BUFFER));
    assert((out[0].flags & VKD3D_SHADER_BINDING_FLAG_RAW_VA) == 0);
    assert(out[0].binding.set == 0 && out[0].binding.binding == 0);

    memset(&binding, 0, sizeof(binding));
    count = 0;
    d3d12_root_signature_init_srv_uav_binding(&rs, &ctx, D3D12_DESCRIPTOR_RANGE_TYPE_SRV, &binding, out, &count);
    assert(count == 4);
    assert(out[0].flags == (VKD3D_SHADER_BINDING_FLAG_BINDLESS |
            VKD3D_SHADER_BINDING_FLAG_AUX_BUFFER | VKD3D_SHADER_BINDING_FLAG_RAW_VA));
    assert(out[0].binding.set == 0 && out[0].binding.binding == 7);

    /* B. Descriptor heap with embedded raw UAV counter offset (TYPED_UAV_COUNTER NOT set):
     *    UAV AUX_BUFFER keeps RAW_VA; SRV skips AUX_BUFFER (native heap RTAS). */
    init_base_device(&dev);
    dev.bindless_state.flags = VKD3D_BINDLESS_RAW_SSBO | VKD3D_BINDLESS_MUTABLE_EMBEDDED | VKD3D_BINDLESS_HEAP;
    rs.device = &dev;
    rs.raw_va_aux_buffer_binding.set = 0;
    rs.raw_va_aux_buffer_binding.binding = 9;

    memset(&binding, 0, sizeof(binding));
    count = 0;
    d3d12_root_signature_init_srv_uav_binding(&rs, &ctx, D3D12_DESCRIPTOR_RANGE_TYPE_UAV, &binding, out, &count);
    assert(count == 4);
    assert((out[0].flags & VKD3D_SHADER_BINDING_FLAG_RAW_VA) != 0);
    assert(out[0].binding.binding == 9);

    memset(&binding, 0, sizeof(binding));
    count = 0;
    d3d12_root_signature_init_srv_uav_binding(&rs, &ctx, D3D12_DESCRIPTOR_RANGE_TYPE_SRV, &binding, out, &count);
    assert(count == 3);
    assert((out[0].flags & VKD3D_SHADER_BINDING_FLAG_AUX_BUFFER) == 0);

    /* C. Legacy path (TYPED_UAV_COUNTER NOT set): UAV AUX_BUFFER keeps RAW_VA. */
    init_base_device(&dev);
    dev.bindless_state.flags = VKD3D_BINDLESS_RAW_SSBO | VKD3D_TYPED_OFFSET_BUFFER;
    rs.device = &dev;
    rs.raw_va_aux_buffer_binding.set = 0;
    rs.raw_va_aux_buffer_binding.binding = 5;

    memset(&binding, 0, sizeof(binding));
    count = 0;
    d3d12_root_signature_init_srv_uav_binding(&rs, &ctx, D3D12_DESCRIPTOR_RANGE_TYPE_UAV, &binding, out, &count);
    assert(count == 4);
    assert((out[0].flags & VKD3D_SHADER_BINDING_FLAG_RAW_VA) != 0);
    assert(out[0].binding.binding == 5);
}

static void reset_uav_fixture(struct d3d12_descriptor_heap *heap,
        struct d3d12_desc_split_types *types,
        struct vkd3d_descriptor_metadata_view *view,
        VkDeviceAddress *raw_vas)
{
    memset(heap, 0, sizeof(*heap));
    memset(types, 0, sizeof(*types));
    memset(view, 0, sizeof(*view));
    memset(&recorded_set0, 0, sizeof(recorded_set0));
    memset(&recorded_set1, 0, sizeof(recorded_set1));
    recorded_null_template_called = false;
    recorded_null_template_type = 0;
    recorded_qa_flags = 0;
    recorded_update_count = 0;
    raw_vas[3] = 0xdeadbeefull;
    heap->raw_va_aux_buffer.host_ptr = raw_vas;
    active_desc_split.heap = heap;
    active_desc_split.types = types;
    active_desc_split.view = view;
    active_desc_split.offset = 3;
}

static void test_create_buffer_uav_descriptors(void)
{
    struct d3d12_device dev;
    struct d3d12_descriptor_heap heap;
    struct d3d12_desc_split_types types;
    struct vkd3d_descriptor_metadata_view view;
    VkDeviceAddress raw_vas[8];
    struct d3d12_resource buf = { { 0x10000000ull, 0x4000, 11 }, true };
    struct d3d12_resource ctr = { { 0x20000000ull, 0x1000, 22 }, true };
    D3D12_UNORDERED_ACCESS_VIEW_DESC desc;

    /* 1. Typed UAV counter with StructuredBuffer + counter_resource:
     *    Set 1 gets SSBO data buffer, Set 0 gets 4-byte R32_UINT counter texel buffer,
     *    raw_va_aux_buffer[offset] is cleared to 0, QA keeps RAW_VA_BIT. */
    init_base_device(&dev);
    dev.stub_uses_descriptor_buffers = true;
    dev.bindless_state.flags = VKD3D_BINDLESS_RAW_SSBO | VKD3D_BINDLESS_MUTABLE_TYPE_SPLIT_RAW_TYPED |
            VKD3D_BINDLESS_TYPED_UAV_COUNTER;
    reset_uav_fixture(&heap, &types, &view, raw_vas);
    memset(&desc, 0, sizeof(desc));
    desc.Format = DXGI_FORMAT_UNKNOWN;
    desc.ViewDimension = D3D12_UAV_DIMENSION_BUFFER;
    desc.Buffer.FirstElement = 2;
    desc.Buffer.NumElements = 64;
    desc.Buffer.StructureByteStride = 16;
    desc.Buffer.CounterOffsetInBytes = 0x100;

    vkd3d_create_buffer_uav(0, &dev, &buf, &ctr, &desc);
    assert(recorded_set1.written && recorded_set1.type == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER);
    assert(recorded_set1.address == 0x10000020ull && recorded_set1.range == 1024);
    assert(recorded_set0.written && recorded_set0.type == VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER);
    assert(recorded_set0.address == 0x20000100ull);
    assert(recorded_set0.range == sizeof(uint32_t));
    assert(recorded_set0.format == VK_FORMAT_R32_UINT);
    assert(raw_vas[3] == 0);
    assert((recorded_qa_flags & VKD3D_DESCRIPTOR_QA_TYPE_RAW_VA_BIT) != 0);
    assert(recorded_update_count == 0);

    /* 2. Typed UAV counter via D3D12_UAV_DIMENSION_BUFFER_BYTE_OFFSET */
    reset_uav_fixture(&heap, &types, &view, raw_vas);
    memset(&desc, 0, sizeof(desc));
    desc.Format = DXGI_FORMAT_UNKNOWN;
    desc.ViewDimension = D3D12_UAV_DIMENSION_BUFFER_BYTE_OFFSET;
    desc.BufferByteOffset.Offset = 0x40;
    desc.BufferByteOffset.Size = 0x200;
    desc.BufferByteOffset.StructureByteStride = 32;
    desc.BufferByteOffset.CounterOffsetInBytes = 0x80;

    vkd3d_create_buffer_uav(0, &dev, &buf, &ctr, &desc);
    assert(recorded_set1.address == 0x10000040ull && recorded_set1.range == 0x200);
    assert(recorded_set0.written && recorded_set0.type == VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER);
    assert(recorded_set0.address == 0x20000080ull);
    assert(recorded_set0.range == sizeof(uint32_t));
    assert(recorded_set0.format == VK_FORMAT_R32_UINT);
    assert(raw_vas[3] == 0);

    /* 3. Typed UAV counter WITHOUT counter_resource (stride 16): preserves fallback aliased texel buffer */
    reset_uav_fixture(&heap, &types, &view, raw_vas);
    memset(&desc, 0, sizeof(desc));
    desc.Format = DXGI_FORMAT_UNKNOWN;
    desc.ViewDimension = D3D12_UAV_DIMENSION_BUFFER;
    desc.Buffer.FirstElement = 0;
    desc.Buffer.NumElements = 32;
    desc.Buffer.StructureByteStride = 16;

    vkd3d_create_buffer_uav(0, &dev, &buf, NULL, &desc);
    assert(recorded_set0.written && recorded_set0.type == VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER);
    assert(recorded_set0.address == 0x10000000ull && recorded_set0.range == 512);
    assert(recorded_set0.format == VK_FORMAT_R32G32B32A32_UINT);
    assert(raw_vas[3] == 0);

    /* 4. Typed UAV counter WITHOUT counter_resource (stride 24, non-texel stride):
     *    uses cached NULL STORAGE_TEXEL_BUFFER payload (zero vkGetDescriptorEXT call). */
    reset_uav_fixture(&heap, &types, &view, raw_vas);
    desc.Buffer.StructureByteStride = 24;
    vkd3d_create_buffer_uav(0, &dev, &buf, NULL, &desc);
    assert(recorded_set0.written && recorded_set0.via_cached_null);
    assert(recorded_set0.type == VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER);
    assert(recorded_set0.address == 0 && recorded_set0.range == VK_WHOLE_SIZE);
    assert(recorded_set0.format == VK_FORMAT_UNDEFINED);
    assert(raw_vas[3] == 0);

    /* 5. Typed UAV counter with NULL resource: writes null STORAGE_TEXEL_BUFFER template */
    reset_uav_fixture(&heap, &types, &view, raw_vas);
    vkd3d_create_buffer_uav(0, &dev, NULL, &ctr, &desc);
    assert(recorded_null_template_called);
    assert(recorded_null_template_type == VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER);
    assert(!recorded_set0.written && !recorded_set1.written);

    /* 6. Non-typed fallback (TYPED_UAV_COUNTER NOT set): writes raw VA into raw_va_aux_buffer */
    init_base_device(&dev);
    dev.stub_uses_descriptor_buffers = true;
    dev.bindless_state.flags = VKD3D_BINDLESS_RAW_SSBO | VKD3D_BINDLESS_MUTABLE_TYPE_SPLIT_RAW_TYPED;
    reset_uav_fixture(&heap, &types, &view, raw_vas);
    memset(&desc, 0, sizeof(desc));
    desc.Format = DXGI_FORMAT_UNKNOWN;
    desc.ViewDimension = D3D12_UAV_DIMENSION_BUFFER;
    desc.Buffer.FirstElement = 0;
    desc.Buffer.NumElements = 16;
    desc.Buffer.StructureByteStride = 16;
    desc.Buffer.CounterOffsetInBytes = 0x200;

    vkd3d_create_buffer_uav(0, &dev, &buf, &ctr, &desc);
    assert(raw_vas[3] == 0x20000200ull);
    assert(recorded_set0.written && recorded_set0.address == 0x10000000ull);
    assert(recorded_set0.format == VK_FORMAT_R32G32B32A32_UINT);
}

static void test_embedded_buffer_uav_counter(void)
{
    struct d3d12_resource buf = { { 0x10000000ull, 0x4000, 11 }, true };
    struct d3d12_resource ctr = { { 0x20000000ull, 0x2000, 22 }, true };
    D3D12_UNORDERED_ACCESS_VIEW_DESC desc = {0};
    struct d3d12_device dev;
    size_t i;

    init_base_device(&dev);
    dev.stub_uses_descriptor_buffers = true;
    dev.device_info.descriptor_buffer_properties.robustStorageBufferDescriptorSize = 32;
    dev.device_info.descriptor_buffer_properties.robustStorageTexelBufferDescriptorSize = 96;
    dev.bindless_state.flags = VKD3D_BINDLESS_MUTABLE_TYPE | VKD3D_BINDLESS_MUTABLE_EMBEDDED |
            VKD3D_BINDLESS_RAW_SSBO |
            VKD3D_BINDLESS_TYPED_UAV_COUNTER | VKD3D_BINDLESS_MUTABLE_TYPE_SPLIT_RAW_TYPED;
    dev.bindless_state.packed_raw_buffer_offset = 96;
    desc.ViewDimension = D3D12_UAV_DIMENSION_BUFFER;
    desc.Buffer.FirstElement = 2;
    desc.Buffer.NumElements = 64;
    desc.Buffer.StructureByteStride = 16;
    desc.Buffer.CounterOffsetInBytes = 4096;

    memset(&recorded_set0, 0, sizeof(recorded_set0));
    memset(&recorded_set1, 0, sizeof(recorded_set1));
    memset(embedded_slot, 0xcc, sizeof(embedded_slot));
    vkd3d_create_buffer_uav_embedded((uintptr_t)embedded_slot, &dev, &buf, &ctr, &desc);
    assert(recorded_set0.written && recorded_set0.type == VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER);
    assert(recorded_set0.address == 0x20001000ull && recorded_set0.range == sizeof(uint32_t));
    assert(recorded_set0.format == VK_FORMAT_R32_UINT);
    assert(recorded_set1.written && recorded_set1.type == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER);
    assert(recorded_set1.address == 0x10000020ull && recorded_set1.range == 1024);
    assert(recorded_set1.format == VK_FORMAT_UNDEFINED);
    for (i = 0; i < sizeof(embedded_slot); ++i)
        assert(embedded_slot[i] == (i < 96 ? 0x55 : 0x77));
}

int main(void)
{
    test_bindless_flags_selection();
    test_root_signature_aux_bindings();
    test_embedded_buffer_uav_counter();
    test_create_buffer_uav_descriptors();
    printf("All typed UAV counter tests passed.\n");
    return 0;
}
