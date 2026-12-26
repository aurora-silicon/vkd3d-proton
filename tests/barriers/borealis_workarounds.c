#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define INFO(...) ((void)0)
#define WARN(...) ((void)0)

typedef uint32_t VkBool32;
#define VK_FALSE 0u
#define VK_TRUE 1u

#define VK_MAKE_VERSION(major, minor, patch) ((((uint32_t)(major)) << 22) | (((uint32_t)(minor)) << 12) | ((uint32_t)(patch)))

enum
{
    VK_DRIVER_ID_IMAGINATION_PROPRIETARY = 1,
    VK_DRIVER_ID_QUALCOMM_PROPRIETARY = 2,
    VK_DRIVER_ID_ARM_PROPRIETARY = 3,
    VK_DRIVER_ID_BROADCOM_PROPRIETARY = 4,
    VK_DRIVER_ID_MESA_TURNIP = 5,
    VK_DRIVER_ID_MESA_V3DV = 6,
    VK_DRIVER_ID_MESA_PANVK = 7,
    VK_DRIVER_ID_IMAGINATION_OPEN_SOURCE_MESA = 8,
    VK_DRIVER_ID_MESA_HONEYKRISP = 9,
    VK_DRIVER_ID_SAMSUNG_PROPRIETARY = 10,
    VK_DRIVER_ID_MOLTENVK = 11,
    VK_DRIVER_ID_JUICE_PROPRIETARY = 12,
    VK_DRIVER_ID_MESA_VENUS = 13,
    VK_DRIVER_ID_MESA_DOZEN = 14,
    VK_DRIVER_ID_VULKAN_SC_EMULATION_ON_VULKAN = 15,
    VK_DRIVER_ID_MESA_RADV = 16,
    VK_DRIVER_ID_MESA_NVK = 17,
    VK_DRIVER_ID_INTEL_OPEN_SOURCE_MESA = 18,
    VK_DRIVER_ID_NVIDIA_PROPRIETARY = 19,
};

#define VKD3D_DRIVER_ID_AURORA_BOREALIS 35u

enum
{
    VKD3D_CONFIG_FLAG_SKIP_DRIVER_WORKAROUNDS = 1u << 0,
    VKD3D_CONFIG_FLAG_ROV_SAMPLE_INTERLOCK = 1u << 1,
};

static uint64_t g_config_flags;
#define VKD3D_CONFIG_FLAG_IS_SET(flag) (!!(g_config_flags & VKD3D_CONFIG_FLAG_##flag))

enum
{
    VKD3D_SHADER_QUIRK_IGNORE_PRIMITIVE_SHADING_RATE = 1u << 0,
    VKD3D_SHADER_QUIRK_LEGACY_MEMORY_MODEL_COHERENT_IMAGES = 1u << 1,
    VKD3D_SHADER_QUIRK_ROV_SAMPLE_INTERLOCK = 1u << 2,
};

enum
{
    VKD3D_DEBUG_CONTROL_BEHAVIOR_ENABLE_TILER_SYNC = 1u << 0,
    VKD3D_DEBUG_CONTROL_BEHAVIOR_DISABLE_TILER_SYNC = 1u << 1,
    VKD3D_DEBUG_CONTROL_BEHAVIOR_ENABLE_SUSPEND_RESUME = 1u << 2,
    VKD3D_DEBUG_CONTROL_BEHAVIOR_DISABLE_SUSPEND_RESUME = 1u << 3,
};

static uint64_t g_debug_behavior_flags;

static uint64_t vkd3d_debug_control_get_behavior_flags(void)
{
    return g_debug_behavior_flags;
}

static bool vkd3d_debug_control_is_test_suite(void)
{
    return false;
}

static bool vkd3d_get_linux_kernel_version(uint32_t *major, uint32_t *minor, uint32_t *patch)
{
    *major = 6;
    *minor = 18;
    *patch = 0;
    return true;
}

struct vkd3d_shader_quirk_info
{
    uint64_t global_quirks;
};

static const struct vkd3d_shader_quirk_info vkd3d_shader_quirk_info_template = { 0 };

struct d3d12_device
{
    struct
    {
        struct
        {
            uint32_t driverID;
            char driverName[256];
        } vulkan_1_2_properties;
        struct
        {
            struct
            {
                uint32_t vendorID;
                uint32_t driverVersion;
                struct
                {
                    uint32_t maxImageDimension1D;
                } limits;
            } properties;
        } properties2;
        struct
        {
            VkBool32 fragmentShaderSampleInterlock;
            VkBool32 fragmentShaderPixelInterlock;
        } fragment_shader_interlock_features;
        struct
        {
            VkBool32 computeDerivativeGroupQuads;
        } compute_shader_derivatives_features_khr;
        bool tile_based_renderer;
    } device_info;
    struct
    {
        struct vkd3d_shader_quirk_info quirks;
        bool tiler_renderpass_barriers;
        bool tiler_suspend_resume;
        bool tiler_suspend_resume_relax_load_store_op;
        bool borealis_uav_compression;
        bool amdgpu_broken_clearvram;
        bool amdgpu_broken_null_tile_mapping;
    } workarounds;
};

static bool d3d12_device_allow_emulated_vrs_tier_2(const struct d3d12_device *device)
{
    (void)device;
    return false;
}

static bool d3d12_device_supports_variable_shading_rate_tier_1(const struct d3d12_device *device)
{
    (void)device;
    return false;
}

#include "functions.h"

static void init_device(struct d3d12_device *dev, uint32_t driver_id, const char *driver_name)
{
    memset(dev, 0, sizeof(*dev));
    dev->device_info.vulkan_1_2_properties.driverID = driver_id;
    snprintf(dev->device_info.vulkan_1_2_properties.driverName,
            sizeof(dev->device_info.vulkan_1_2_properties.driverName), "%s", driver_name);
    dev->device_info.fragment_shader_interlock_features.fragmentShaderSampleInterlock = VK_TRUE;
    dev->device_info.fragment_shader_interlock_features.fragmentShaderPixelInterlock = VK_FALSE;
}

int main(void)
{
    struct d3d12_device dev;

    /* Borealis under native VKD3D_DRIVER_ID_AURORA_BOREALIS: tiler architecture kept,
     * per-render-pass attachment barriers and suspend/resume disabled. */
    g_config_flags = 0;
    g_debug_behavior_flags = 0;
    init_device(&dev, VKD3D_DRIVER_ID_AURORA_BOREALIS, "Borealis");
    d3d12_device_init_workarounds(&dev);
    assert(dev.device_info.tile_based_renderer);
    assert(!dev.workarounds.tiler_renderpass_barriers);
    assert(!dev.workarounds.tiler_suspend_resume);
    assert(dev.workarounds.borealis_uav_compression);
    assert(dev.workarounds.quirks.global_quirks & VKD3D_SHADER_QUIRK_ROV_SAMPLE_INTERLOCK);

    /* Borealis reporting VK_DRIVER_ID_MESA_HONEYKRISP also disables tiler_renderpass_barriers
     * and tiler_suspend_resume while preserving tile_based_renderer. */
    init_device(&dev, VK_DRIVER_ID_MESA_HONEYKRISP, "Borealis");
    d3d12_device_init_workarounds(&dev);
    assert(dev.device_info.tile_based_renderer);
    assert(!dev.workarounds.tiler_renderpass_barriers);
    assert(!dev.workarounds.tiler_suspend_resume);
    assert(dev.workarounds.borealis_uav_compression);

    /* Borealis under any unrecognized future driver ID still marks tile_based_renderer. */
    init_device(&dev, 999u, "Borealis");
    d3d12_device_init_workarounds(&dev);
    assert(dev.device_info.tile_based_renderer);
    assert(!dev.workarounds.tiler_renderpass_barriers);
    assert(!dev.workarounds.tiler_suspend_resume);
    assert(dev.workarounds.borealis_uav_compression);

    /* Upstream Honeykrisp is unaffected: keeps tiler_renderpass_barriers and tiler_suspend_resume. */
    init_device(&dev, VK_DRIVER_ID_MESA_HONEYKRISP, "Honeykrisp");
    d3d12_device_init_workarounds(&dev);
    assert(dev.device_info.tile_based_renderer);
    assert(dev.workarounds.tiler_renderpass_barriers);
    assert(dev.workarounds.tiler_suspend_resume);
    assert(!dev.workarounds.borealis_uav_compression);
    assert(!(dev.workarounds.quirks.global_quirks & VKD3D_SHADER_QUIRK_ROV_SAMPLE_INTERLOCK));

    /* Turnip is unaffected: keeps tiler_renderpass_barriers, suspend/resume, and relaxed load/store ops. */
    init_device(&dev, VK_DRIVER_ID_MESA_TURNIP, "turnip Mesa driver");
    d3d12_device_init_workarounds(&dev);
    assert(dev.device_info.tile_based_renderer);
    assert(dev.workarounds.tiler_renderpass_barriers);
    assert(dev.workarounds.tiler_suspend_resume);
    assert(dev.workarounds.tiler_suspend_resume_relax_load_store_op);
    assert(!dev.workarounds.borealis_uav_compression);

    /* Debug control overrides still override Borealis and Honeykrisp cleanly. */
    g_debug_behavior_flags = VKD3D_DEBUG_CONTROL_BEHAVIOR_ENABLE_TILER_SYNC;
    init_device(&dev, VKD3D_DRIVER_ID_AURORA_BOREALIS, "Borealis");
    d3d12_device_init_workarounds(&dev);
    assert(dev.device_info.tile_based_renderer);
    assert(dev.workarounds.tiler_renderpass_barriers);
    assert(!dev.workarounds.tiler_suspend_resume);

    g_debug_behavior_flags = VKD3D_DEBUG_CONTROL_BEHAVIOR_DISABLE_TILER_SYNC |
            VKD3D_DEBUG_CONTROL_BEHAVIOR_DISABLE_SUSPEND_RESUME;
    init_device(&dev, VK_DRIVER_ID_MESA_HONEYKRISP, "Honeykrisp");
    d3d12_device_init_workarounds(&dev);
    assert(dev.device_info.tile_based_renderer);
    assert(!dev.workarounds.tiler_renderpass_barriers);
    assert(!dev.workarounds.tiler_suspend_resume);

    /* SKIP_DRIVER_WORKAROUNDS disables Borealis queue policy while preserving tile_based_renderer. */
    g_debug_behavior_flags = 0;
    g_config_flags = VKD3D_CONFIG_FLAG_SKIP_DRIVER_WORKAROUNDS;
    init_device(&dev, VKD3D_DRIVER_ID_AURORA_BOREALIS, "Borealis");
    d3d12_device_init_workarounds(&dev);
    assert(dev.device_info.tile_based_renderer);
    assert(!dev.workarounds.tiler_renderpass_barriers);
    assert(!dev.workarounds.borealis_uav_compression);

    init_device(&dev, VK_DRIVER_ID_MESA_HONEYKRISP, "Borealis");
    d3d12_device_init_workarounds(&dev);
    assert(dev.device_info.tile_based_renderer);
    assert(dev.workarounds.tiler_renderpass_barriers);
    assert(dev.workarounds.tiler_suspend_resume);
    assert(!dev.workarounds.borealis_uav_compression);

    printf("All Borealis tiler workaround tests passed.\n");
    return 0;
}
