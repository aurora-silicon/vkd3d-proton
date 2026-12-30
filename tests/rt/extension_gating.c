#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define VK_TRUE 1
#define VK_FALSE 0
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#define INFO(...) do { } while (0)

#define VKD3D_VENDOR_ID_NVIDIA 0x10DE
#define VKD3D_VENDOR_ID_APPLE 0x106B
#define VKD3D_VENDOR_ID_AMD 0x1002

#define VK_KHR_RAY_TRACING_POSITION_FETCH_EXTENSION_NAME "VK_KHR_ray_tracing_position_fetch"
#define VK_EXT_RAY_TRACING_INVOCATION_REORDER_EXTENSION_NAME "VK_EXT_ray_tracing_invocation_reorder"

typedef uint32_t VkBool32;
typedef uint32_t VkFlags;
typedef VkFlags VkSubgroupFeatureFlags;
typedef VkFlags VkShaderStageFlags;
typedef VkFlags VkBuildAccelerationStructureFlagsKHR;

typedef enum VkStructureType
{
    VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2 = 1000059000,
    VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES = 49,
    VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES = 51,
    VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_POSITION_FETCH_FEATURES_KHR = 1000481000,
    VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_FEATURES_EXT = 1000581000,
} VkStructureType;

typedef enum VkDriverId
{
    VK_DRIVER_ID_NVIDIA_PROPRIETARY = 4,
    VK_DRIVER_ID_MESA_RADV = 3,
    VK_DRIVER_ID_MESA_HONEYKRISP = 26,
    VK_DRIVER_ID_AURORA_BOREALIS = 35,
} VkDriverId;

#define VKD3D_DRIVER_ID_AURORA_BOREALIS ((uint32_t)VK_DRIVER_ID_AURORA_BOREALIS)

typedef enum VkShaderFloatControlsIndependence
{
    VK_SHADER_FLOAT_CONTROLS_INDEPENDENCE_32_BIT_ONLY = 0,
    VK_SHADER_FLOAT_CONTROLS_INDEPENDENCE_ALL = 1,
    VK_SHADER_FLOAT_CONTROLS_INDEPENDENCE_NONE = 2,
} VkShaderFloatControlsIndependence;

typedef enum VkShaderStageFlagBits
{
    VK_SHADER_STAGE_FRAGMENT_BIT = 0x10,
    VK_SHADER_STAGE_COMPUTE_BIT = 0x20,
} VkShaderStageFlagBits;

enum
{
    VK_SUBGROUP_FEATURE_BASIC_BIT = 0x01,
    VK_SUBGROUP_FEATURE_VOTE_BIT = 0x02,
    VK_SUBGROUP_FEATURE_ARITHMETIC_BIT = 0x04,
    VK_SUBGROUP_FEATURE_BALLOT_BIT = 0x08,
    VK_SUBGROUP_FEATURE_SHUFFLE_BIT = 0x10,
    VK_SUBGROUP_FEATURE_QUAD_BIT = 0x80,
};

enum
{
    VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_UPDATE_BIT_KHR = 0x01,
    VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_COMPACTION_BIT_KHR = 0x02,
    VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR = 0x04,
    VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR = 0x08,
    VK_BUILD_ACCELERATION_STRUCTURE_LOW_MEMORY_BIT_KHR = 0x10,
    VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_OPACITY_MICROMAP_UPDATE_BIT_KHR = 0x40,
    VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DISABLE_OPACITY_MICROMAPS_BIT_KHR = 0x80,
    VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DATA_ACCESS_BIT_KHR = 0x800,
};

typedef uint32_t D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAGS;
enum
{
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_UPDATE = 0x1,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_COMPACTION = 0x2,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_TRACE = 0x4,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PREFER_FAST_BUILD = 0x8,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_MINIMIZE_MEMORY = 0x10,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_OMM_LINKAGE_UPDATE = 0x40,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DISABLE_OMMS = 0x80,
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DATA_ACCESS_SM_6_10_PREVIEW = 0x100,
};

typedef enum D3D_SHADER_MODEL
{
    D3D_SHADER_MODEL_5_1 = 0x51,
    D3D_SHADER_MODEL_6_0 = 0x60,
    D3D_SHADER_MODEL_6_1 = 0x61,
    D3D_SHADER_MODEL_6_2 = 0x62,
    D3D_SHADER_MODEL_6_3 = 0x63,
    D3D_SHADER_MODEL_6_4 = 0x64,
    D3D_SHADER_MODEL_6_5 = 0x65,
    D3D_SHADER_MODEL_6_6 = 0x66,
    D3D_SHADER_MODEL_6_7 = 0x67,
    D3D_SHADER_MODEL_6_8 = 0x68,
    D3D_SHADER_MODEL_6_9 = 0x69,
} D3D_SHADER_MODEL;

typedef struct VkBaseOutStructure
{
    VkStructureType sType;
    struct VkBaseOutStructure *pNext;
} VkBaseOutStructure;

typedef struct VkBaseInStructure
{
    VkStructureType sType;
    const struct VkBaseInStructure *pNext;
} VkBaseInStructure;

typedef struct VkPhysicalDeviceProperties
{
    uint32_t vendorID;
} VkPhysicalDeviceProperties;

typedef struct VkPhysicalDeviceProperties2
{
    VkStructureType sType;
    void *pNext;
    VkPhysicalDeviceProperties properties;
} VkPhysicalDeviceProperties2;

typedef struct VkPhysicalDeviceFeatures
{
    VkBool32 shaderInt16;
} VkPhysicalDeviceFeatures;

typedef struct VkPhysicalDeviceFeatures2
{
    VkStructureType sType;
    void *pNext;
    VkPhysicalDeviceFeatures features;
} VkPhysicalDeviceFeatures2;

typedef struct VkPhysicalDeviceVulkan11Features
{
    VkStructureType sType;
    void *pNext;
} VkPhysicalDeviceVulkan11Features;

typedef struct VkPhysicalDeviceVulkan11Properties
{
    uint32_t subgroupSize;
    VkShaderStageFlags subgroupSupportedStages;
    VkSubgroupFeatureFlags subgroupSupportedOperations;
} VkPhysicalDeviceVulkan11Properties;

typedef struct VkPhysicalDeviceVulkan12Features
{
    VkStructureType sType;
    void *pNext;
    VkBool32 scalarBlockLayout;
    VkBool32 uniformBufferStandardLayout;
    VkBool32 shaderBufferInt64Atomics;
    VkBool32 shaderInt8;
} VkPhysicalDeviceVulkan12Features;

typedef struct VkPhysicalDeviceVulkan12Properties
{
    VkDriverId driverID;
    char driverName[256];
    VkShaderFloatControlsIndependence denormBehaviorIndependence;
    VkBool32 shaderDenormFlushToZeroFloat32;
    VkBool32 shaderDenormPreserveFloat32;
} VkPhysicalDeviceVulkan12Properties;

typedef struct VkPhysicalDeviceVulkan13Properties
{
    uint32_t minSubgroupSize;
    uint32_t maxSubgroupSize;
    VkShaderStageFlags requiredSubgroupSizeStages;
} VkPhysicalDeviceVulkan13Properties;

typedef struct VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR
{
    VkBool32 computeDerivativeGroupLinear;
} VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR;

typedef struct VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR
{
    VkBool32 shaderMaximalReconvergence;
} VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR;

typedef struct VkPhysicalDeviceShaderQuadControlFeaturesKHR
{
    VkBool32 shaderQuadControl;
} VkPhysicalDeviceShaderQuadControlFeaturesKHR;

typedef struct VkPhysicalDeviceOpacityMicromapFeaturesEXT
{
    VkBool32 micromap;
} VkPhysicalDeviceOpacityMicromapFeaturesEXT;

typedef struct VkPhysicalDeviceMaintenance9FeaturesKHR
{
    VkBool32 maintenance9;
} VkPhysicalDeviceMaintenance9FeaturesKHR;

typedef struct VkPhysicalDeviceShaderLongVectorFeaturesEXT
{
    VkBool32 longVector;
} VkPhysicalDeviceShaderLongVectorFeaturesEXT;

typedef struct VkPhysicalDeviceShaderLongVectorPropertiesEXT
{
    uint32_t maxVectorComponents;
} VkPhysicalDeviceShaderLongVectorPropertiesEXT;

typedef struct VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR
{
    VkStructureType sType;
    void *pNext;
    VkBool32 rayTracingPositionFetch;
} VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR;

typedef struct VkPhysicalDeviceRayTracingInvocationReorderFeaturesEXT
{
    VkStructureType sType;
    void *pNext;
    VkBool32 rayTracingInvocationReorder;
} VkPhysicalDeviceRayTracingInvocationReorderFeaturesEXT;

struct vkd3d_vulkan_info
{
    bool KHR_ray_tracing_position_fetch;
    bool EXT_ray_tracing_invocation_reorder;
};

struct vkd3d_physical_device_info
{
    VkPhysicalDeviceProperties2 properties2;
    VkPhysicalDeviceFeatures2 features2;
    VkPhysicalDeviceVulkan11Features vulkan_1_1_features;
    VkPhysicalDeviceVulkan11Properties vulkan_1_1_properties;
    VkPhysicalDeviceVulkan12Features vulkan_1_2_features;
    VkPhysicalDeviceVulkan12Properties vulkan_1_2_properties;
    VkPhysicalDeviceVulkan13Properties vulkan_1_3_properties;
    VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR compute_shader_derivatives_features_khr;
    VkPhysicalDeviceShaderMaximalReconvergenceFeaturesKHR shader_maximal_reconvergence_features;
    VkPhysicalDeviceShaderQuadControlFeaturesKHR shader_quad_control_features;
    VkPhysicalDeviceOpacityMicromapFeaturesEXT opacity_micromap_features;
    VkPhysicalDeviceMaintenance9FeaturesKHR maintenance_9_features;
    VkPhysicalDeviceShaderLongVectorFeaturesEXT long_vector_features;
    VkPhysicalDeviceShaderLongVectorPropertiesEXT long_vector_properties;
    VkPhysicalDeviceRayTracingPositionFetchFeaturesKHR ray_tracing_position_fetch_features;
    VkPhysicalDeviceRayTracingInvocationReorderFeaturesEXT invocation_reorder_features;
};

struct vkd3d_device_create_info
{
    const char * const *device_extensions;
    uint32_t device_extension_count;
    const char * const *optional_device_extensions;
    uint32_t optional_device_extension_count;
};

struct d3d12_device
{
    struct vkd3d_physical_device_info device_info;
    struct vkd3d_vulkan_info vk_info;
};

#include "functions.h"

static bool pnext_contains(const void *header, VkStructureType sType)
{
    const VkBaseInStructure *node = header;

    for (node = node->pNext; node; node = node->pNext)
    {
        if (node->sType == sType)
            return true;
    }

    return false;
}

static void init_sm68_device(struct d3d12_device *dev, uint32_t vendor_id, VkDriverId driver_id)
{
    memset(dev, 0, sizeof(*dev));

    dev->device_info.properties2.properties.vendorID = vendor_id;
    dev->device_info.features2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
    dev->device_info.features2.features.shaderInt16 = VK_TRUE;

    dev->device_info.vulkan_1_1_features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES;
    dev->device_info.vulkan_1_1_properties.subgroupSize = 32;
    dev->device_info.vulkan_1_1_properties.subgroupSupportedOperations =
            VK_SUBGROUP_FEATURE_ARITHMETIC_BIT |
            VK_SUBGROUP_FEATURE_BASIC_BIT |
            VK_SUBGROUP_FEATURE_BALLOT_BIT |
            VK_SUBGROUP_FEATURE_SHUFFLE_BIT |
            VK_SUBGROUP_FEATURE_QUAD_BIT |
            VK_SUBGROUP_FEATURE_VOTE_BIT;
    dev->device_info.vulkan_1_1_properties.subgroupSupportedStages =
            VK_SHADER_STAGE_COMPUTE_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;

    dev->device_info.vulkan_1_2_features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
    dev->device_info.vulkan_1_2_features.scalarBlockLayout = VK_TRUE;
    dev->device_info.vulkan_1_2_features.shaderBufferInt64Atomics = VK_TRUE;
    dev->device_info.vulkan_1_2_features.shaderInt8 = VK_TRUE;
    dev->device_info.vulkan_1_2_properties.driverID = driver_id;
    dev->device_info.vulkan_1_2_properties.denormBehaviorIndependence =
            VK_SHADER_FLOAT_CONTROLS_INDEPENDENCE_ALL;
    dev->device_info.vulkan_1_2_properties.shaderDenormFlushToZeroFloat32 = VK_TRUE;
    dev->device_info.vulkan_1_2_properties.shaderDenormPreserveFloat32 = VK_TRUE;

    dev->device_info.vulkan_1_3_properties.minSubgroupSize = 32;
    dev->device_info.vulkan_1_3_properties.maxSubgroupSize = 32;

    dev->device_info.compute_shader_derivatives_features_khr.computeDerivativeGroupLinear = VK_TRUE;
    dev->device_info.shader_maximal_reconvergence_features.shaderMaximalReconvergence = VK_TRUE;
    dev->device_info.shader_quad_control_features.shaderQuadControl = VK_TRUE;
    dev->device_info.maintenance_9_features.maintenance9 = VK_TRUE;

    dev->vk_info.KHR_ray_tracing_position_fetch = true;
    dev->device_info.ray_tracing_position_fetch_features.sType =
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_POSITION_FETCH_FEATURES_KHR;
    dev->device_info.ray_tracing_position_fetch_features.rayTracingPositionFetch = VK_TRUE;

    dev->vk_info.EXT_ray_tracing_invocation_reorder = true;
    dev->device_info.invocation_reorder_features.sType =
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_FEATURES_EXT;
    dev->device_info.invocation_reorder_features.rayTracingInvocationReorder = VK_TRUE;

    vk_prepend_struct(&dev->device_info.features2, &dev->device_info.vulkan_1_1_features);
    vk_prepend_struct(&dev->device_info.features2, &dev->device_info.ray_tracing_position_fetch_features);
    vk_prepend_struct(&dev->device_info.features2, &dev->device_info.vulkan_1_2_features);
    vk_prepend_struct(&dev->device_info.features2, &dev->device_info.invocation_reorder_features);
}

static void enable_sm69_prereqs(struct d3d12_device *dev)
{
    dev->device_info.opacity_micromap_features.micromap = VK_TRUE;
    dev->device_info.maintenance_9_features.maintenance9 = VK_TRUE;
    dev->device_info.long_vector_features.longVector = VK_TRUE;
    dev->device_info.long_vector_properties.maxVectorComponents = 1024;
}

static void test_non_nvidia_without_sm69_prunes_both(void)
{
    struct d3d12_device dev;
    struct vkd3d_device_create_info create_info = { 0 };
    VkBuildAccelerationStructureFlagsKHR vk_flags;

    init_sm68_device(&dev, VKD3D_VENDOR_ID_AMD, VK_DRIVER_ID_MESA_RADV);
    assert(vkd3d_physical_device_max_shader_model(&dev.device_info, false) == D3D_SHADER_MODEL_6_8);

    vkd3d_prune_unused_rt_extensions(&dev.device_info, &dev.vk_info, &create_info, NULL, false, (D3D_SHADER_MODEL)0);

    assert(!dev.vk_info.KHR_ray_tracing_position_fetch);
    assert(!dev.device_info.ray_tracing_position_fetch_features.rayTracingPositionFetch);
    assert(!pnext_contains(&dev.device_info.features2,
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_POSITION_FETCH_FEATURES_KHR));

    assert(!dev.vk_info.EXT_ray_tracing_invocation_reorder);
    assert(!dev.device_info.invocation_reorder_features.rayTracingInvocationReorder);
    assert(!pnext_contains(&dev.device_info.features2,
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_FEATURES_EXT));

    /* Surrounding structs in features2.pNext must remain intact. */
    assert(pnext_contains(&dev.device_info.features2, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES));
    assert(pnext_contains(&dev.device_info.features2, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES));

    vk_flags = d3d12_build_flags_to_vk(&dev,
            D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_UPDATE |
            D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DATA_ACCESS_SM_6_10_PREVIEW);
    assert((vk_flags & VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_UPDATE_BIT_KHR) != 0);
    assert((vk_flags & VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DATA_ACCESS_BIT_KHR) == 0);
}

static void test_borealis_without_sm69_keeps_posfetch_prunes_ser(void)
{
    struct d3d12_device dev;
    struct vkd3d_device_create_info create_info = { 0 };
    VkBuildAccelerationStructureFlagsKHR vk_flags;

    init_sm68_device(&dev, VKD3D_VENDOR_ID_APPLE, VK_DRIVER_ID_AURORA_BOREALIS);
    assert(vkd3d_physical_device_max_shader_model(&dev.device_info, false) == D3D_SHADER_MODEL_6_8);

    vkd3d_prune_unused_rt_extensions(&dev.device_info, &dev.vk_info, &create_info, NULL, false, (D3D_SHADER_MODEL)0);

    assert(dev.vk_info.KHR_ray_tracing_position_fetch);
    assert(dev.device_info.ray_tracing_position_fetch_features.rayTracingPositionFetch == VK_TRUE);
    assert(pnext_contains(&dev.device_info.features2,
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_POSITION_FETCH_FEATURES_KHR));

    assert(!dev.vk_info.EXT_ray_tracing_invocation_reorder);
    assert(!dev.device_info.invocation_reorder_features.rayTracingInvocationReorder);
    assert(!pnext_contains(&dev.device_info.features2,
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_FEATURES_EXT));

    /* Surrounding structs in features2.pNext must remain intact. */
    assert(pnext_contains(&dev.device_info.features2, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES));
    assert(pnext_contains(&dev.device_info.features2, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES));

    vk_flags = d3d12_build_flags_to_vk(&dev,
            D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_UPDATE |
            D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DATA_ACCESS_SM_6_10_PREVIEW);
    assert((vk_flags & VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_UPDATE_BIT_KHR) != 0);
    assert((vk_flags & VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DATA_ACCESS_BIT_KHR) != 0);

    /* Borealis reporting VK_DRIVER_ID_MESA_HONEYKRISP with driverName="Borealis" also keeps posfetch. */
    init_sm68_device(&dev, VKD3D_VENDOR_ID_APPLE, VK_DRIVER_ID_MESA_HONEYKRISP);
    strcpy(dev.device_info.vulkan_1_2_properties.driverName, "Borealis");
    vkd3d_prune_unused_rt_extensions(&dev.device_info, &dev.vk_info, &create_info, NULL, false, (D3D_SHADER_MODEL)0);
    assert(dev.vk_info.KHR_ray_tracing_position_fetch);
    assert(!dev.vk_info.EXT_ray_tracing_invocation_reorder);
}

static void test_nvidia_with_sm69_keeps_both(void)
{
    struct d3d12_device dev;
    struct vkd3d_device_create_info create_info = { 0 };
    VkBuildAccelerationStructureFlagsKHR vk_flags;

    init_sm68_device(&dev, VKD3D_VENDOR_ID_NVIDIA, VK_DRIVER_ID_NVIDIA_PROPRIETARY);
    enable_sm69_prereqs(&dev);
    assert(vkd3d_physical_device_max_shader_model(&dev.device_info, false) == D3D_SHADER_MODEL_6_9);

    vkd3d_prune_unused_rt_extensions(&dev.device_info, &dev.vk_info, &create_info, NULL, false, (D3D_SHADER_MODEL)0);

    assert(dev.vk_info.KHR_ray_tracing_position_fetch);
    assert(dev.device_info.ray_tracing_position_fetch_features.rayTracingPositionFetch == VK_TRUE);
    assert(pnext_contains(&dev.device_info.features2,
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_POSITION_FETCH_FEATURES_KHR));

    assert(dev.vk_info.EXT_ray_tracing_invocation_reorder);
    assert(dev.device_info.invocation_reorder_features.rayTracingInvocationReorder == VK_TRUE);
    assert(pnext_contains(&dev.device_info.features2,
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_FEATURES_EXT));

    vk_flags = d3d12_build_flags_to_vk(&dev,
            D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_DATA_ACCESS_SM_6_10_PREVIEW);
    assert((vk_flags & VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_DATA_ACCESS_BIT_KHR) != 0);
}

static void test_nvidia_without_sm69_keeps_posfetch_prunes_ser(void)
{
    struct d3d12_device dev;
    struct vkd3d_device_create_info create_info = { 0 };

    init_sm68_device(&dev, VKD3D_VENDOR_ID_NVIDIA, VK_DRIVER_ID_NVIDIA_PROPRIETARY);
    dev.device_info.opacity_micromap_features.micromap = VK_TRUE;
    dev.device_info.long_vector_features.longVector = VK_TRUE;
    dev.device_info.long_vector_properties.maxVectorComponents = 1023;

    vkd3d_prune_unused_rt_extensions(&dev.device_info, &dev.vk_info, &create_info, NULL, false, (D3D_SHADER_MODEL)0);

    assert(dev.vk_info.KHR_ray_tracing_position_fetch);
    assert(dev.device_info.ray_tracing_position_fetch_features.rayTracingPositionFetch == VK_TRUE);
    assert(!dev.vk_info.EXT_ray_tracing_invocation_reorder);
    assert(!dev.device_info.invocation_reorder_features.rayTracingInvocationReorder);
    assert(!pnext_contains(&dev.device_info.features2,
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_FEATURES_EXT));
}

static void test_non_nvidia_with_sm69_keeps_ser_prunes_posfetch(void)
{
    struct d3d12_device dev;
    struct vkd3d_device_create_info create_info = { 0 };

    init_sm68_device(&dev, VKD3D_VENDOR_ID_AMD, VK_DRIVER_ID_MESA_RADV);
    enable_sm69_prereqs(&dev);

    vkd3d_prune_unused_rt_extensions(&dev.device_info, &dev.vk_info, &create_info, NULL, false, (D3D_SHADER_MODEL)0);

    assert(!dev.vk_info.KHR_ray_tracing_position_fetch);
    assert(!dev.device_info.ray_tracing_position_fetch_features.rayTracingPositionFetch);
    assert(dev.vk_info.EXT_ray_tracing_invocation_reorder);
    assert(dev.device_info.invocation_reorder_features.rayTracingInvocationReorder == VK_TRUE);
    assert(pnext_contains(&dev.device_info.features2,
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_FEATURES_EXT));
}

static void test_shader_model_overrides(void)
{
    struct d3d12_device dev;
    struct vkd3d_device_create_info create_info = { 0 };

    assert(vkd3d_parse_shader_model_override("6_9") == D3D_SHADER_MODEL_6_9);
    assert(vkd3d_parse_shader_model_override("6_8") == D3D_SHADER_MODEL_6_8);
    assert(vkd3d_parse_shader_model_override("5_1") == D3D_SHADER_MODEL_5_1);
    assert(vkd3d_parse_shader_model_override("invalid") == (D3D_SHADER_MODEL)0);

    /* VKD3D_SHADER_MODEL=6_9 preserves EXT_ray_tracing_invocation_reorder even without OMM/long_vector. */
    init_sm68_device(&dev, VKD3D_VENDOR_ID_AMD, VK_DRIVER_ID_MESA_RADV);
    vkd3d_prune_unused_rt_extensions(&dev.device_info, &dev.vk_info, &create_info, NULL, false, D3D_SHADER_MODEL_6_9);
    assert(!dev.vk_info.KHR_ray_tracing_position_fetch);
    assert(dev.vk_info.EXT_ray_tracing_invocation_reorder);
    assert(dev.device_info.invocation_reorder_features.rayTracingInvocationReorder == VK_TRUE);

    init_sm68_device(&dev, VKD3D_VENDOR_ID_APPLE, VK_DRIVER_ID_AURORA_BOREALIS);
    vkd3d_prune_unused_rt_extensions(&dev.device_info, &dev.vk_info, &create_info, NULL, false, D3D_SHADER_MODEL_6_9);
    assert(dev.vk_info.KHR_ray_tracing_position_fetch);
    assert(dev.vk_info.EXT_ray_tracing_invocation_reorder);
    assert(dev.device_info.invocation_reorder_features.rayTracingInvocationReorder == VK_TRUE);

    /* VKD3D_SHADER_MODEL=6_8 prunes EXT_ray_tracing_invocation_reorder even when all SM 6.9 prereqs exist. */
    init_sm68_device(&dev, VKD3D_VENDOR_ID_NVIDIA, VK_DRIVER_ID_NVIDIA_PROPRIETARY);
    enable_sm69_prereqs(&dev);
    vkd3d_prune_unused_rt_extensions(&dev.device_info, &dev.vk_info, &create_info, NULL, false, D3D_SHADER_MODEL_6_8);
    assert(dev.vk_info.KHR_ray_tracing_position_fetch);
    assert(!dev.vk_info.EXT_ray_tracing_invocation_reorder);
    assert(!dev.device_info.invocation_reorder_features.rayTracingInvocationReorder);
}

static void test_unsupported_feature_bit_pruned_even_on_nvidia(void)
{
    struct d3d12_device dev;
    struct vkd3d_device_create_info create_info = { 0 };

    init_sm68_device(&dev, VKD3D_VENDOR_ID_NVIDIA, VK_DRIVER_ID_NVIDIA_PROPRIETARY);
    enable_sm69_prereqs(&dev);
    dev.device_info.ray_tracing_position_fetch_features.rayTracingPositionFetch = VK_FALSE;
    dev.device_info.invocation_reorder_features.rayTracingInvocationReorder = VK_FALSE;

    vkd3d_prune_unused_rt_extensions(&dev.device_info, &dev.vk_info, &create_info, NULL, false, D3D_SHADER_MODEL_6_9);

    assert(!dev.vk_info.KHR_ray_tracing_position_fetch);
    assert(!dev.vk_info.EXT_ray_tracing_invocation_reorder);
    assert(!pnext_contains(&dev.device_info.features2,
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_POSITION_FETCH_FEATURES_KHR));
    assert(!pnext_contains(&dev.device_info.features2,
            VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_INVOCATION_REORDER_FEATURES_EXT));
}

static void test_explicit_user_extension_requests_preserved(void)
{
    struct d3d12_device dev;
    const char *req_exts[] = { VK_KHR_RAY_TRACING_POSITION_FETCH_EXTENSION_NAME };
    const char *opt_exts[] = { VK_EXT_RAY_TRACING_INVOCATION_REORDER_EXTENSION_NAME };
    bool opt_supported_true[] = { true };
    bool opt_supported_false[] = { false };
    struct vkd3d_device_create_info create_info = {
        .device_extensions = req_exts,
        .device_extension_count = 1,
        .optional_device_extensions = opt_exts,
        .optional_device_extension_count = 1,
    };

    init_sm68_device(&dev, VKD3D_VENDOR_ID_AMD, VK_DRIVER_ID_MESA_RADV);
    vkd3d_prune_unused_rt_extensions(&dev.device_info, &dev.vk_info, &create_info,
            opt_supported_true, false, (D3D_SHADER_MODEL)0);
    assert(dev.vk_info.KHR_ray_tracing_position_fetch);
    assert(dev.vk_info.EXT_ray_tracing_invocation_reorder);

    init_sm68_device(&dev, VKD3D_VENDOR_ID_AMD, VK_DRIVER_ID_MESA_RADV);
    vkd3d_prune_unused_rt_extensions(&dev.device_info, &dev.vk_info, &create_info,
            opt_supported_false, false, (D3D_SHADER_MODEL)0);
    assert(dev.vk_info.KHR_ray_tracing_position_fetch);
    assert(!dev.vk_info.EXT_ray_tracing_invocation_reorder);
}

static void test_shader_model_tiers(void)
{
    struct d3d12_device dev;

    init_sm68_device(&dev, VKD3D_VENDOR_ID_APPLE, VK_DRIVER_ID_AURORA_BOREALIS);
    dev.device_info.features2.features.shaderInt16 = VK_FALSE;
    assert(vkd3d_physical_device_max_shader_model(&dev.device_info, false) == D3D_SHADER_MODEL_5_1);

    init_sm68_device(&dev, VKD3D_VENDOR_ID_APPLE, VK_DRIVER_ID_AURORA_BOREALIS);
    dev.device_info.vulkan_1_2_properties.shaderDenormPreserveFloat32 = VK_FALSE;
    assert(vkd3d_physical_device_max_shader_model(&dev.device_info, false) == D3D_SHADER_MODEL_6_0);

    init_sm68_device(&dev, VKD3D_VENDOR_ID_APPLE, VK_DRIVER_ID_AURORA_BOREALIS);
    dev.device_info.vulkan_1_2_features.shaderInt8 = VK_FALSE;
    assert(vkd3d_physical_device_max_shader_model(&dev.device_info, false) == D3D_SHADER_MODEL_6_5);

    init_sm68_device(&dev, VKD3D_VENDOR_ID_APPLE, VK_DRIVER_ID_AURORA_BOREALIS);
    dev.device_info.shader_quad_control_features.shaderQuadControl = VK_FALSE;
    assert(vkd3d_physical_device_max_shader_model(&dev.device_info, false) == D3D_SHADER_MODEL_6_6);
    assert(vkd3d_physical_device_max_shader_model(&dev.device_info, true) == D3D_SHADER_MODEL_6_8);
}

int main(void)
{
    test_non_nvidia_without_sm69_prunes_both();
    test_borealis_without_sm69_keeps_posfetch_prunes_ser();
    test_nvidia_with_sm69_keeps_both();
    test_nvidia_without_sm69_keeps_posfetch_prunes_ser();
    test_non_nvidia_with_sm69_keeps_ser_prunes_posfetch();
    test_shader_model_overrides();
    test_unsupported_feature_bit_pruned_even_on_nvidia();
    test_explicit_user_extension_requests_preserved();
    test_shader_model_tiers();
    printf("All RT extension gating tests passed.\n");
    return 0;
}
