/* Exercise live CBV/SRV/UAV descriptor heap cap and CP_VIEW_COUNT reservation
 * logic extracted from device.c, device_workarounds.c, and state.c. */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "records.h"

#define min(a, b) (((a) <= (b)) ? (a) : (b))
#define max(a, b) (((a) >= (b)) ? (a) : (b))

#define VKD3D_MIN_VIEW_DESCRIPTOR_COUNT 1000000u
#define VKD3D_MIN_SAMPLER_DESCRIPTOR_COUNT 2048u
#define VKD3D_DESCRIPTOR_HEAP_META_DESCRIPTOR_COUNT 64u
#define VKD3D_APPLICATION_FEATURE_VIEW_VERSIONS (1u << 0)
#define VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER 6
#define VK_DESCRIPTOR_TYPE_STORAGE_BUFFER 7
#define WARN(...) ((void)0)

typedef uint64_t VkDeviceSize;
typedef uint32_t VkDescriptorType;

typedef enum
{
    D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV = 0,
    D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER = 1,
    D3D12_DESCRIPTOR_HEAP_TYPE_RTV = 2,
} D3D12_DESCRIPTOR_HEAP_TYPE;

typedef struct
{
    VkDeviceSize maxResourceDescriptorBufferRange;
    uint32_t robustUniformBufferDescriptorSize;
} VkPhysicalDeviceDescriptorBufferPropertiesEXT;

typedef struct
{
    uint32_t maxDescriptorSetUpdateAfterBindUniformBuffers;
    uint32_t maxDescriptorSetUpdateAfterBindStorageBuffers;
    uint32_t maxDescriptorSetUpdateAfterBindSampledImages;
    uint32_t maxDescriptorSetUpdateAfterBindStorageImages;
    uint32_t maxPerStageDescriptorUpdateAfterBindUniformBuffers;
    uint32_t maxPerStageDescriptorUpdateAfterBindStorageBuffers;
    uint32_t maxPerStageDescriptorUpdateAfterBindSampledImages;
    uint32_t maxPerStageDescriptorUpdateAfterBindStorageImages;
    uint32_t maxPerStageUpdateAfterBindResources;
} VkPhysicalDeviceVulkan12Properties;

struct vkd3d_bindless_state
{
    VkDescriptorType cbv_descriptor_type;
    struct
    {
        VkDeviceSize redzone_size;
    } heap;
    uint32_t cbv_srv_uav_size;
    uint32_t cbv_srv_uav_size_log2;
    uint32_t sampler_size_log2;
};

struct d3d12_device
{
    struct
    {
        VkPhysicalDeviceDescriptorBufferPropertiesEXT descriptor_buffer_properties;
        VkPhysicalDeviceVulkan12Properties vulkan_1_2_properties;
        struct
        {
            VkDeviceSize maxResourceHeapSize;
            VkDeviceSize minResourceHeapReservedRange;
            VkDeviceSize maxSamplerHeapSize;
            VkDeviceSize minSamplerHeapReservedRangeWithEmbedded;
        } descriptor_heap_properties;
        struct
        {
            bool mutableDescriptorType;
        } mutable_descriptor_features;
    } device_info;
    struct
    {
        bool has_gpu_upload_heap;
    } memory_info;
    struct vkd3d_bindless_state bindless_state;
    bool borealis_queue_policy;
    bool uses_descriptor_buffers;
    bool use_descriptor_heap;
    bool use_embedded_mutable;
    bool require_padding_descriptors;
    uint32_t mutable_descriptor_size;
};

static uint32_t vkd3d_application_feature_override;
static bool descriptor_qa_active;

static bool d3d12_device_uses_borealis_queue_policy(const struct d3d12_device *device)
{
    return device->borealis_queue_policy;
}

static bool d3d12_device_uses_descriptor_buffers(const struct d3d12_device *device)
{
    return device->uses_descriptor_buffers;
}

static bool d3d12_device_use_descriptor_heap(const struct d3d12_device *device)
{
    return device->use_descriptor_heap;
}

static bool d3d12_device_use_embedded_mutable_descriptors(const struct d3d12_device *device)
{
    return device->use_embedded_mutable;
}

static bool d3d12_descriptor_heap_require_padding_descriptors(const struct d3d12_device *device)
{
    return device->require_padding_descriptors;
}

static VkDescriptorType vkd3d_bindless_state_get_cbv_descriptor_type(const struct vkd3d_bindless_state *state)
{
    return state->cbv_descriptor_type;
}

static uint32_t vkd3d_bindless_get_mutable_descriptor_type_size(const struct d3d12_device *device)
{
    return device->mutable_descriptor_size;
}

static bool vkd3d_descriptor_debug_active_descriptor_qa_checks(void)
{
    return descriptor_qa_active;
}

#include "functions.h"

static void set_all_uab_limits(struct d3d12_device *device, uint32_t limit)
{
    VkPhysicalDeviceVulkan12Properties *limits = &device->device_info.vulkan_1_2_properties;
    limits->maxDescriptorSetUpdateAfterBindUniformBuffers = limit;
    limits->maxDescriptorSetUpdateAfterBindStorageBuffers = limit;
    limits->maxDescriptorSetUpdateAfterBindSampledImages = limit;
    limits->maxDescriptorSetUpdateAfterBindStorageImages = limit;
    limits->maxPerStageDescriptorUpdateAfterBindUniformBuffers = limit;
    limits->maxPerStageDescriptorUpdateAfterBindStorageBuffers = limit;
    limits->maxPerStageDescriptorUpdateAfterBindSampledImages = limit;
    limits->maxPerStageDescriptorUpdateAfterBindStorageImages = limit;
    limits->maxPerStageUpdateAfterBindResources = limit;
}

static struct d3d12_device make_borealis_device(void)
{
    struct d3d12_device device = {0};
    device.device_info.descriptor_buffer_properties.maxResourceDescriptorBufferRange = UINT64_C(1) << 30;
    device.device_info.descriptor_buffer_properties.robustUniformBufferDescriptorSize = 16;
    device.device_info.mutable_descriptor_features.mutableDescriptorType = true;
    set_all_uab_limits(&device, 1u << 20); /* HK_MAX_DESCRIPTORS = 1,048,576 */
    device.memory_info.has_gpu_upload_heap = true;
    device.bindless_state.cbv_descriptor_type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
    device.borealis_queue_policy = true;
    device.uses_descriptor_buffers = true;
    device.mutable_descriptor_size = 128;
    return device;
}

int main(void)
{
    const uint32_t extra_descriptors = VKD3D_BINDLESS_SET_MAX_EXTRA_BINDINGS * 64u;
    const uint32_t reserved_count = extra_descriptors + VKD3D_DESCRIPTOR_DEBUG_NUM_PAD_DESCRIPTORS;
    const uint32_t view_versions_needed = VKD3D_MIN_VIEW_DESCRIPTOR_COUNT + CP_VIEW_COUNT;
    const uint32_t hk_max_descriptors = 1u << 20;
    struct d3d12_device device;
    uint32_t count;

    /* Sanity check extracted constants match Borealis geometry. */
    assert(CP_VIEW_COUNT == 32768u);
    assert(reserved_count == 513u);
    assert(view_versions_needed == 1032768u);

    /* Borealis with ReBAR and VIEW_VERSIONS: max heap is 1,048,063 and bindless
     * layout MUST stay within HK_MAX_DESCRIPTORS (1,048,576), not 1,080,831. */
    vkd3d_application_feature_override = VKD3D_APPLICATION_FEATURE_VIEW_VERSIONS;
    descriptor_qa_active = false;
    device = make_borealis_device();
    assert(d3d12_device_get_view_descriptor_buffer_capacity(&device) == hk_max_descriptors - reserved_count);
    assert(d3d12_device_get_max_descriptor_heap_size(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) ==
           hk_max_descriptors - reserved_count);
    assert(d3d12_device_uses_view_versions(&device));
    count = d3d12_max_descriptor_count_from_heap_type(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    assert(count == hk_max_descriptors - reserved_count);
    assert(count >= view_versions_needed);
    assert(count + extra_descriptors <= hk_max_descriptors);

    /* With descriptor QA enabled, +1 pad descriptor still fits inside HK_MAX_DESCRIPTORS. */
    descriptor_qa_active = true;
    count = d3d12_max_descriptor_count_from_heap_type(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    assert(count == hk_max_descriptors - extra_descriptors);
    assert(count + extra_descriptors == hk_max_descriptors);
    descriptor_qa_active = false;

    /* Borealis without ReBAR: reported heap cap stays at D3D12 minimum (1,000,000),
     * while bindless layout still covers private view-version slots (1,032,768). */
    device.memory_info.has_gpu_upload_heap = false;
    assert(d3d12_device_get_max_descriptor_heap_size(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) ==
           VKD3D_MIN_VIEW_DESCRIPTOR_COUNT);
    assert(d3d12_device_uses_view_versions(&device));
    count = d3d12_max_descriptor_count_from_heap_type(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    assert(count == view_versions_needed);
    assert(count + reserved_count <= hk_max_descriptors);

    /* Exact limit boundary: fits at view_versions_needed + reserved_count, disables 1 short. */
    device = make_borealis_device();
    set_all_uab_limits(&device, view_versions_needed + reserved_count);
    assert(d3d12_device_uses_view_versions(&device));
    count = d3d12_max_descriptor_count_from_heap_type(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    assert(count == view_versions_needed);
    assert(count + extra_descriptors < view_versions_needed + reserved_count);

    set_all_uab_limits(&device, view_versions_needed + reserved_count - 1u);
    assert(!d3d12_device_uses_view_versions(&device));
    count = d3d12_max_descriptor_count_from_heap_type(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
    assert(count == view_versions_needed - 1u);
    assert(count + extra_descriptors < view_versions_needed + reserved_count - 1u);

    /* Verify each individual Vulkan 1.2 update-after-bind limit enforces the cap. */
    {
        uint32_t *limit_fields[9];
        device = make_borealis_device();
        limit_fields[0] = &device.device_info.vulkan_1_2_properties.maxDescriptorSetUpdateAfterBindUniformBuffers;
        limit_fields[1] = &device.device_info.vulkan_1_2_properties.maxDescriptorSetUpdateAfterBindStorageBuffers;
        limit_fields[2] = &device.device_info.vulkan_1_2_properties.maxDescriptorSetUpdateAfterBindSampledImages;
        limit_fields[3] = &device.device_info.vulkan_1_2_properties.maxDescriptorSetUpdateAfterBindStorageImages;
        limit_fields[4] = &device.device_info.vulkan_1_2_properties.maxPerStageDescriptorUpdateAfterBindUniformBuffers;
        limit_fields[5] = &device.device_info.vulkan_1_2_properties.maxPerStageDescriptorUpdateAfterBindStorageBuffers;
        limit_fields[6] = &device.device_info.vulkan_1_2_properties.maxPerStageDescriptorUpdateAfterBindSampledImages;
        limit_fields[7] = &device.device_info.vulkan_1_2_properties.maxPerStageDescriptorUpdateAfterBindStorageImages;
        limit_fields[8] = &device.device_info.vulkan_1_2_properties.maxPerStageUpdateAfterBindResources;
        for (unsigned i = 0; i < 9; ++i)
        {
            uint32_t tight = view_versions_needed + reserved_count - 1u;
            set_all_uab_limits(&device, hk_max_descriptors);
            *limit_fields[i] = tight;
            assert(!d3d12_device_uses_view_versions(&device));
            count = d3d12_max_descriptor_count_from_heap_type(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
            assert(count + reserved_count <= tight);
        }
    }

    /* Descriptor buffer range boundary (2 mutable descriptors per view). */
    device = make_borealis_device();
    device.device_info.descriptor_buffer_properties.maxResourceDescriptorBufferRange =
            UINT64_C(2) * device.mutable_descriptor_size * (view_versions_needed + reserved_count);
    assert(d3d12_device_uses_view_versions(&device));
    assert(d3d12_max_descriptor_count_from_heap_type(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) ==
           view_versions_needed);
    device.device_info.descriptor_buffer_properties.maxResourceDescriptorBufferRange -= 1;
    assert(!d3d12_device_uses_view_versions(&device));
    assert(d3d12_max_descriptor_count_from_heap_type(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) ==
           view_versions_needed - 1u);

    /* Degenerate zero mutable descriptor size and sub-reserved limits must not underflow/divide by zero. */
    device = make_borealis_device();
    device.mutable_descriptor_size = 0;
    assert(d3d12_device_get_view_descriptor_buffer_capacity(&device) == 0);
    assert(!d3d12_device_uses_view_versions(&device));
    assert(d3d12_device_get_max_descriptor_heap_size(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) ==
           VKD3D_MIN_VIEW_DESCRIPTOR_COUNT);

    device = make_borealis_device();
    set_all_uab_limits(&device, reserved_count);
    assert(d3d12_device_get_view_descriptor_buffer_capacity(&device) == 0);
    assert(!d3d12_device_uses_view_versions(&device));
    assert(d3d12_device_get_max_descriptor_heap_size(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) ==
           VKD3D_MIN_VIEW_DESCRIPTOR_COUNT);

    /* Large device limits stay clamped at 16,000,000 without adding CP_VIEW_COUNT on top. */
    device = make_borealis_device();
    device.device_info.descriptor_buffer_properties.maxResourceDescriptorBufferRange = UINT64_C(64) << 30;
    set_all_uab_limits(&device, 100000000u);
    assert(d3d12_device_uses_view_versions(&device));
    assert(d3d12_device_get_max_descriptor_heap_size(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) == 16000000u);
    assert(d3d12_max_descriptor_count_from_heap_type(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) == 16000000u);

    /* Sampler heap and disabled feature overrides are unaffected. */
    device = make_borealis_device();
    assert(d3d12_max_descriptor_count_from_heap_type(&device, D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER) ==
           VKD3D_MIN_SAMPLER_DESCRIPTOR_COUNT);
    vkd3d_application_feature_override = 0;
    device.memory_info.has_gpu_upload_heap = false;
    assert(!d3d12_device_uses_view_versions(&device));
    assert(d3d12_max_descriptor_count_from_heap_type(&device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV) ==
           VKD3D_MIN_VIEW_DESCRIPTOR_COUNT);

    return 0;
}
