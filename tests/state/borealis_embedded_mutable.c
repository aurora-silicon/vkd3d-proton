#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "enums.h"

typedef uint32_t VkDescriptorType;
typedef uint32_t VkStructureType;
typedef void *VkDevice;
typedef uintptr_t vkd3d_cpu_descriptor_va_t;

#define VKD3D_EXPECT_TRUE(x) (x)
#define vkd3d_memcpy_aligned_cached memcpy
#define vkd3d_memcpy_aligned_non_temporal memcpy

#define VK_CALL(call) (vk_procs->call)
#define INFO(...) do { } while (0)
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#define max(a, b) ((a) > (b) ? (a) : (b))

#define VKD3D_MIN_VIEW_DESCRIPTOR_COUNT 1000000u
#define VKD3D_MAX_MUTABLE_DESCRIPTOR_TYPES 6u
#define VKD3D_MAX_DESCRIPTOR_SIZE 256u

#define VKD3D_VENDOR_ID_INTEL 0x8086u
#define VKD3D_VENDOR_ID_NVIDIA 0x10deu
#define VKD3D_VENDOR_ID_QUALCOMM 0x5143u

#define VK_STRUCTURE_TYPE_DESCRIPTOR_GET_INFO_EXT 1000316004u

#define VK_DESCRIPTOR_TYPE_SAMPLER 0u
#define VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE 2u
#define VK_DESCRIPTOR_TYPE_STORAGE_IMAGE 3u
#define VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER 4u
#define VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER 5u
#define VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER 6u
#define VK_DESCRIPTOR_TYPE_STORAGE_BUFFER 7u

enum vkd3d_bindless_set_flag
{
    VKD3D_BINDLESS_SET_MUTABLE_RAW   = (1u << 8),
    VKD3D_BINDLESS_SET_MUTABLE_TYPED = (1u << 9),
};

static bool stub_config_mutable_single_set = false;
static bool stub_config_force_raw_va_cbv = false;
static bool stub_descriptor_qa_active = false;
static bool stub_profiling_active = false;

#define VKD3D_ENABLE_PROFILING 1
static bool vkd3d_uses_profiling(void)
{
    return stub_profiling_active;
}

#define VKD3D_CONFIG_FLAG_IS_SET(flag) stub_config_is_set_##flag()
static inline bool stub_config_is_set_MUTABLE_SINGLE_SET(void) { return stub_config_mutable_single_set; }
static inline bool stub_config_is_set_FORCE_RAW_VA_CBV(void) { return stub_config_force_raw_va_cbv; }

static inline bool vkd3d_descriptor_debug_active_descriptor_qa_checks(void)
{
    return stub_descriptor_qa_active;
}

static inline size_t align(size_t addr, size_t alignment)
{
    assert(alignment > 0 && (alignment & (alignment - 1)) == 0);
    return (addr + (alignment - 1)) & ~(alignment - 1);
}

struct vkd3d_descriptor_metadata_view
{
    uint64_t words[2];
};

typedef struct VkPhysicalDeviceDescriptorBufferPropertiesEXT
{
    bool bufferlessPushDescriptors;
    uint32_t descriptorBufferOffsetAlignment;
    uint32_t samplerDescriptorSize;
    uint32_t sampledImageDescriptorSize;
    uint32_t storageImageDescriptorSize;
    uint32_t robustUniformTexelBufferDescriptorSize;
    uint32_t robustStorageTexelBufferDescriptorSize;
    uint32_t robustUniformBufferDescriptorSize;
    uint32_t robustStorageBufferDescriptorSize;
} VkPhysicalDeviceDescriptorBufferPropertiesEXT;

typedef struct VkDescriptorGetInfoEXT
{
    VkStructureType sType;
    const void *pNext;
    VkDescriptorType type;
    union
    {
        const void *pAny;
    } data;
} VkDescriptorGetInfoEXT;

struct vkd3d_bindless_state
{
    uint32_t flags;
    uint32_t cbv_srv_uav_size;
    unsigned int packed_raw_buffer_offset;
    unsigned int packed_metadata_offset;
    struct
    {
        uint8_t null_descriptor_payloads[6][VKD3D_MAX_DESCRIPTOR_SIZE];
    } legacy;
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
    VkPhysicalDeviceDescriptorBufferPropertiesEXT descriptor_buffer_properties;
    struct
    {
        bool deviceGeneratedCommands;
    } device_generated_commands_features;
};

struct vkd3d_vulkan_info
{
    bool KHR_push_descriptor;
    bool EXT_mutable_descriptor_type;
    bool NVX_image_view_handle;
};

struct vkd3d_vk_device_procs
{
    void (*vkGetDescriptorEXT)(VkDevice device, const VkDescriptorGetInfoEXT *info,
            size_t data_size, void *descriptor);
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
};

static uint8_t sentinel_byte_for_type(VkDescriptorType type)
{
    switch (type)
    {
        case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE: return 0x22u;
        case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE: return 0x33u;
        case VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER: return 0x44u;
        case VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER: return 0x55u;
        case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER: return 0x66u;
        case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER: return 0x77u;
        default: assert(0 && "Unexpected descriptor type"); return 0xffu;
    }
}

static void stub_vkGetDescriptorEXT(VkDevice device, const VkDescriptorGetInfoEXT *info,
        size_t data_size, void *descriptor)
{
    assert(info->sType == VK_STRUCTURE_TYPE_DESCRIPTOR_GET_INFO_EXT);
    assert(!info->pNext && !info->data.pAny);
    memset(descriptor, sentinel_byte_for_type(info->type), data_size);
}

static bool d3d12_device_uses_descriptor_buffers(const struct d3d12_device *device)
{
    return device->stub_uses_descriptor_buffers;
}

static bool d3d12_device_uses_borealis_queue_policy(const struct d3d12_device *device)
{
    return device->stub_uses_borealis_queue_policy;
}

static bool vkd3d_bindless_supports_mutable_type(const struct d3d12_device *device, uint32_t flags)
{
    return device->stub_supports_mutable_type;
}

#include "functions.h"

static void init_borealis_agx3_device(struct d3d12_device *dev)
{
    memset(dev, 0, sizeof(*dev));
    dev->vk_procs.vkGetDescriptorEXT = stub_vkGetDescriptorEXT;
    dev->device_info.vulkan_1_2_properties.maxPerStageDescriptorUpdateAfterBindUniformBuffers =
            VKD3D_MIN_VIEW_DESCRIPTOR_COUNT;
    dev->device_info.vulkan_1_2_features.descriptorBindingUniformBufferUpdateAfterBind = true;
    dev->device_info.vulkan_1_2_features.shaderUniformBufferArrayNonUniformIndexing = true;
    dev->device_info.properties2.properties.limits.minStorageBufferOffsetAlignment = 4;
    dev->device_info.properties2.properties.vendorID = 0x106bu;
    dev->device_info.push_descriptor_properties.maxPushDescriptors = 32;
    dev->vk_info.KHR_push_descriptor = true;
    dev->vk_info.EXT_mutable_descriptor_type = true;

    /* Mesa HK AGX3 (G17P / M5) descriptor buffer properties:
     * 96B texel buffer + 32B storage buffer = 128B embedded mutable stride. */
    dev->device_info.descriptor_buffer_properties.bufferlessPushDescriptors = true;
    dev->device_info.descriptor_buffer_properties.descriptorBufferOffsetAlignment = 32;
    dev->device_info.descriptor_buffer_properties.samplerDescriptorSize = 128;
    dev->device_info.descriptor_buffer_properties.sampledImageDescriptorSize = 128;
    dev->device_info.descriptor_buffer_properties.storageImageDescriptorSize = 128;
    dev->device_info.descriptor_buffer_properties.robustUniformTexelBufferDescriptorSize = 96;
    dev->device_info.descriptor_buffer_properties.robustStorageTexelBufferDescriptorSize = 96;
    dev->device_info.descriptor_buffer_properties.robustUniformBufferDescriptorSize = 16;
    dev->device_info.descriptor_buffer_properties.robustStorageBufferDescriptorSize = 32;

    dev->stub_uses_descriptor_buffers = true;
    dev->stub_uses_borealis_queue_policy = true;
    dev->stub_supports_mutable_type = true;
}

static void init_borealis_agx2_device(struct d3d12_device *dev)
{
    init_borealis_agx3_device(dev);
    /* Mesa HK AGX2 (M1-M3): 64B images/texel buffers, 64B offset alignment. */
    dev->device_info.descriptor_buffer_properties.descriptorBufferOffsetAlignment = 64;
    dev->device_info.descriptor_buffer_properties.samplerDescriptorSize = 64;
    dev->device_info.descriptor_buffer_properties.sampledImageDescriptorSize = 64;
    dev->device_info.descriptor_buffer_properties.storageImageDescriptorSize = 64;
    dev->device_info.descriptor_buffer_properties.robustUniformTexelBufferDescriptorSize = 64;
    dev->device_info.descriptor_buffer_properties.robustStorageTexelBufferDescriptorSize = 64;
}

static void assert_bytes(const uint8_t *buf, size_t offset, size_t len, uint8_t expected)
{
    size_t i;
    for (i = 0; i < len; i++)
        assert(buf[offset + i] == expected);
}

static void test_borealis_agx3_unlocks_embedded_mutable(void)
{
    struct d3d12_device dev;
    uint32_t flags;

    stub_config_force_raw_va_cbv = false;
    stub_descriptor_qa_active = false;
    init_borealis_agx3_device(&dev);

    assert(vkd3d_bindless_get_mutable_descriptor_type_size(&dev) == 128u);
    assert(vkd3d_bindless_embedded_mutable_raw_buffer_offset(&dev) == 96u);

    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((flags & VKD3D_BINDLESS_MUTABLE_TYPE) != 0);
    assert((flags & VKD3D_BINDLESS_MUTABLE_EMBEDDED) != 0);
    assert((flags & VKD3D_BINDLESS_MUTABLE_EMBEDDED_PACKED_METADATA) == 0);
    assert((flags & VKD3D_HOIST_STATIC_TABLE_CBV) == 0);
    assert((flags & VKD3D_RAW_VA_ROOT_DESCRIPTOR_CBV) == 0);
    assert((flags & VKD3D_BINDLESS_TYPED_UAV_COUNTER) != 0);
}

static void test_borealis_agx2_keeps_static_table_cbv_hoisting(void)
{
    struct d3d12_device dev;
    uint32_t flags;

    stub_config_force_raw_va_cbv = false;
    stub_descriptor_qa_active = false;
    init_borealis_agx2_device(&dev);

    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((flags & VKD3D_BINDLESS_MUTABLE_TYPE) != 0);
    assert((flags & VKD3D_BINDLESS_MUTABLE_EMBEDDED) == 0);
    assert((flags & VKD3D_HOIST_STATIC_TABLE_CBV) != 0);
    assert((flags & VKD3D_RAW_VA_ROOT_DESCRIPTOR_CBV) == 0);
}

static void test_borealis_fallbacks_preserve_hoisting(void)
{
    struct d3d12_device dev;
    uint32_t flags;

    /* Descriptor QA disables embedded mutable -> static-table CBV hoisting stays active. */
    stub_config_force_raw_va_cbv = false;
    stub_descriptor_qa_active = true;
    init_borealis_agx3_device(&dev);
    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((flags & VKD3D_BINDLESS_MUTABLE_EMBEDDED) == 0);
    assert((flags & VKD3D_HOIST_STATIC_TABLE_CBV) != 0);
    stub_descriptor_qa_active = false;

    stub_profiling_active = true;
    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert(!(flags & VKD3D_BINDLESS_MUTABLE_EMBEDDED));
    assert(flags & VKD3D_HOIST_STATIC_TABLE_CBV);
    stub_profiling_active = false;

    dev.stub_supports_mutable_type = false;
    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert(!(flags & (VKD3D_BINDLESS_MUTABLE_TYPE | VKD3D_BINDLESS_MUTABLE_EMBEDDED)));
    assert(flags & VKD3D_HOIST_STATIC_TABLE_CBV);

    /* Without VK_EXT_descriptor_buffer -> static-table CBV hoisting stays active. */
    init_borealis_agx3_device(&dev);
    dev.stub_uses_descriptor_buffers = false;
    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((flags & VKD3D_BINDLESS_MUTABLE_EMBEDDED) == 0);
    assert((flags & VKD3D_HOIST_STATIC_TABLE_CBV) != 0);

    /* With FORCE_RAW_VA_CBV -> root CBV push descriptors off, hoisting off, embedded on. */
    stub_config_force_raw_va_cbv = true;
    init_borealis_agx3_device(&dev);
    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((flags & VKD3D_RAW_VA_ROOT_DESCRIPTOR_CBV) != 0);
    assert((flags & VKD3D_HOIST_STATIC_TABLE_CBV) == 0);
    assert((flags & VKD3D_BINDLESS_MUTABLE_EMBEDDED) != 0);
    stub_config_force_raw_va_cbv = false;
}

static void test_nvidia_precedence_unchanged(void)
{
    struct d3d12_device dev;
    uint32_t flags;

    stub_config_force_raw_va_cbv = false;
    stub_descriptor_qa_active = false;
    init_borealis_agx3_device(&dev);
    dev.stub_uses_borealis_queue_policy = false;
    dev.device_info.properties2.properties.vendorID = VKD3D_VENDOR_ID_NVIDIA;

    flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((flags & VKD3D_HOIST_STATIC_TABLE_CBV) != 0);
    assert((flags & VKD3D_BINDLESS_MUTABLE_EMBEDDED) == 0);
}

static void test_embedded_null_descriptor_payload_layout(void)
{
    struct d3d12_device dev;
    const uint8_t *payload;

    stub_config_force_raw_va_cbv = false;
    stub_descriptor_qa_active = false;
    init_borealis_agx3_device(&dev);

    dev.bindless_state.flags = vkd3d_bindless_state_get_bindless_flags(&dev);
    assert((dev.bindless_state.flags & VKD3D_BINDLESS_MUTABLE_EMBEDDED) != 0);

    dev.bindless_state.packed_raw_buffer_offset =
            vkd3d_bindless_embedded_mutable_raw_buffer_offset(&dev);
    dev.bindless_state.packed_metadata_offset =
            vkd3d_bindless_embedded_mutable_packed_metadata_offset(&dev);
    vkd3d_bindless_state_init_null_descriptor_payloads(&dev.bindless_state, &dev);

    assert(dev.bindless_state.cbv_srv_uav_size == 128u);
    assert(dev.bindless_state.packed_metadata_offset == 128u);

    /* UBO null template: 96B null uniform texel buffer at [0..96), 16B null UBO at [96..112). */
    payload = vkd3d_bindless_state_get_null_descriptor_payload(
            &dev.bindless_state, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER);
    assert_bytes(payload, 0, 96, 0x44u);
    assert_bytes(payload, 96, 16, 0x66u);
    assert_bytes(payload, 112, 16, 0x00u);

    /* Uniform texel null template: 96B null uniform texel at [0..96), 32B null SSBO at [96..128). */
    payload = vkd3d_bindless_state_get_null_descriptor_payload(
            &dev.bindless_state, VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER);
    assert_bytes(payload, 0, 96, 0x44u);
    assert_bytes(payload, 96, 32, 0x77u);

    /* Storage texel null template: 96B null storage texel at [0..96), 32B null SSBO at [96..128). */
    payload = vkd3d_bindless_state_get_null_descriptor_payload(
            &dev.bindless_state, VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER);
    assert_bytes(payload, 0, 96, 0x55u);
    assert_bytes(payload, 96, 32, 0x77u);

    /* Image null templates occupy the full 128B slot without sibling SSBO overwrite. */
    payload = vkd3d_bindless_state_get_null_descriptor_payload(
            &dev.bindless_state, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE);
    assert_bytes(payload, 0, 128, 0x22u);

    payload = vkd3d_bindless_state_get_null_descriptor_payload(
            &dev.bindless_state, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE);
    assert_bytes(payload, 0, 128, 0x33u);
}

static void test_embedded_planar_copy(void)
{
    /* Copy two slots starting at index 1. The low five bits of each CPU
     * handle encode log2 of the distance to its separate metadata plane. */
    _Alignas(32) uint8_t src[1024], cpu[1024], visible[512];
    const uintptr_t src_va = (uintptr_t)(src + 128) | 9u;
    const uintptr_t cpu_va = (uintptr_t)(cpu + 128) | 9u;
    size_t i;

    memset(src, 0, sizeof(src));
    memset(cpu, 0xcc, sizeof(cpu));
    memset(visible, 0xdd, sizeof(visible));
    for (i = 0; i < 256; ++i)
    {
        src[128 + i] = (uint8_t)i;
        src[512 + 128 + i] = (uint8_t)(255 - i);
    }

    d3d12_desc_copy_embedded_resource(cpu_va, src_va, 2 * 128);
    for (i = 0; i < sizeof(cpu); i += 512)
    {
        assert_bytes(cpu, i, 128, 0xcc);
        assert(!memcmp(cpu + i + 128, src + i + 128, 256));
        assert_bytes(cpu, i + 384, 128, 0xcc);
    }

    /* Shader-visible descriptors contain the typed and raw payload only. */
    d3d12_desc_copy_embedded_resource((uintptr_t)(visible + 128), cpu_va, 2 * 128);
    assert_bytes(visible, 0, 128, 0xdd);
    assert(!memcmp(visible + 128, src + 128, 256));
    assert_bytes(visible, 384, 128, 0xdd);
}

int main(void)
{
    test_borealis_agx3_unlocks_embedded_mutable();
    test_borealis_agx2_keeps_static_table_cbv_hoisting();
    test_borealis_fallbacks_preserve_hoisting();
    test_nvidia_precedence_unchanged();
    test_embedded_null_descriptor_payload_layout();
    test_embedded_planar_copy();
    puts("borealis_embedded_mutable: PASS");
    return 0;
}
