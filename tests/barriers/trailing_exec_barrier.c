/* Unit tests for stage-narrowed ExecuteCommandLists trailing barrier selection. */

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef uint32_t VkBool32;
typedef uint32_t VkFlags;
typedef uint64_t VkFlags64;
typedef VkFlags VkQueueFlags;
typedef VkFlags64 VkPipelineStageFlags2;
typedef uintptr_t VkCommandBuffer;

#define VK_NULL_HANDLE ((VkCommandBuffer)0)

#define VK_QUEUE_GRAPHICS_BIT (1u << 0)
#define VK_QUEUE_COMPUTE_BIT (1u << 1)
#define VK_QUEUE_TRANSFER_BIT (1u << 2)

#define VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT (1ull << 1)
#define VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT (1ull << 2)
#define VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT (1ull << 3)
#define VK_PIPELINE_STAGE_2_TESSELLATION_CONTROL_SHADER_BIT (1ull << 4)
#define VK_PIPELINE_STAGE_2_TESSELLATION_EVALUATION_SHADER_BIT (1ull << 5)
#define VK_PIPELINE_STAGE_2_GEOMETRY_SHADER_BIT (1ull << 6)
#define VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT (1ull << 7)
#define VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT (1ull << 8)
#define VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT (1ull << 9)
#define VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT (1ull << 10)
#define VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT (1ull << 11)
#define VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT (1ull << 12)
#define VK_PIPELINE_STAGE_2_HOST_BIT (1ull << 14)
#define VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT (1ull << 15)
#define VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT (1ull << 16)
#define VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_EXT (1ull << 17)
#define VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT (1ull << 18)
#define VK_PIPELINE_STAGE_2_TASK_SHADER_BIT_EXT (1ull << 19)
#define VK_PIPELINE_STAGE_2_MESH_SHADER_BIT_EXT (1ull << 20)
#define VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR (1ull << 21)
#define VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR (1ull << 22)
#define VK_PIPELINE_STAGE_2_TRANSFORM_FEEDBACK_BIT_EXT (1ull << 24)
#define VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR (1ull << 25)
#define VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR (1ull << 28)
#define VK_PIPELINE_STAGE_2_COPY_BIT (1ull << 32)
#define VK_PIPELINE_STAGE_2_RESOLVE_BIT (1ull << 33)
#define VK_PIPELINE_STAGE_2_BLIT_BIT (1ull << 34)
#define VK_PIPELINE_STAGE_2_CLEAR_BIT (1ull << 35)
#define VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT (1ull << 36)
#define VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT (1ull << 37)
#define VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT (1ull << 38)

typedef enum D3D12_HEAP_TYPE
{
    D3D12_HEAP_TYPE_DEFAULT = 1,
    D3D12_HEAP_TYPE_UPLOAD = 2,
    D3D12_HEAP_TYPE_READBACK = 3,
    D3D12_HEAP_TYPE_CUSTOM = 4,
    D3D12_HEAP_TYPE_GPU_UPLOAD = 5,
} D3D12_HEAP_TYPE;

typedef enum D3D12_CPU_PAGE_PROPERTY
{
    D3D12_CPU_PAGE_PROPERTY_UNKNOWN = 0,
    D3D12_CPU_PAGE_PROPERTY_NOT_AVAILABLE = 1,
    D3D12_CPU_PAGE_PROPERTY_WRITE_COMBINE = 2,
    D3D12_CPU_PAGE_PROPERTY_WRITE_BACK = 3,
} D3D12_CPU_PAGE_PROPERTY;

typedef struct D3D12_HEAP_PROPERTIES
{
    D3D12_HEAP_TYPE Type;
    D3D12_CPU_PAGE_PROPERTY CPUPageProperty;
} D3D12_HEAP_PROPERTIES;

#define D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS (1u << 4)
#define VKD3D_RESOURCE_ALLOCATION (1u << 1)

enum vkd3d_memory_order
{
    vkd3d_memory_order_acquire = 0,
};

static inline uint32_t vkd3d_atomic_uint32_load_explicit(const uint32_t *ptr, enum vkd3d_memory_order order)
{
    (void)order;
    return *ptr;
}

static inline bool is_cpu_accessible_heap(const D3D12_HEAP_PROPERTIES *properties)
{
    if (properties->Type == D3D12_HEAP_TYPE_CUSTOM)
        return properties->CPUPageProperty != D3D12_CPU_PAGE_PROPERTY_NOT_AVAILABLE;
    return properties->Type == D3D12_HEAP_TYPE_UPLOAD ||
            properties->Type == D3D12_HEAP_TYPE_READBACK ||
            properties->Type == D3D12_HEAP_TYPE_GPU_UPLOAD;
}

#include "trailing_types.h"

struct d3d12_device
{
    struct
    {
        struct { VkBool32 rayTracingPipeline; } ray_tracing_pipeline_features;
        struct { VkBool32 accelerationStructure; } acceleration_structure_features;
        struct { VkBool32 rayTracingMaintenance1; } ray_tracing_maintenance1_features;
    } device_info;
    struct
    {
        bool tiler_renderpass_barriers;
    } workarounds;
    struct
    {
        bool active;
    } debug_ring;
    uint32_t has_cpu_accessible_gpu_writable_heap;
};

struct vkd3d_queue
{
    VkQueueFlags vk_queue_flags;
    VkCommandBuffer barrier_command_buffer;
    VkCommandBuffer host_barrier_command_buffer;
    VkCommandBuffer stage_barrier_command_buffers[2][2][VKD3D_TRAILING_BARRIER_MASK_COUNT];
};

struct d3d12_resource
{
    D3D12_HEAP_PROPERTIES heap_properties;
    struct
    {
        uint32_t Flags;
    } desc;
    uint32_t flags;
};

struct d3d12_command_list_sequence
{
    bool wrote_host_readable;
    bool wrote_bindless_writable;
    bool has_graphics_exec_barrier;
    uint8_t trailing_barrier_stages;
};

struct d3d12_command_list
{
    struct d3d12_device *device;
    struct d3d12_command_list_sequence cmd;
};

#include "functions.h"

static VkCommandBuffer make_cb_handle(unsigned int host_idx, unsigned int exec_idx, unsigned int mask)
{
    return (VkCommandBuffer)(0x1000u + (host_idx << 8) + (exec_idx << 4) + mask);
}

static void init_borealis_queue(struct vkd3d_queue *q, VkQueueFlags flags)
{
    uint8_t supported = vkd3d_queue_supported_trailing_barrier_stages(flags);
    unsigned int host_idx, exec_idx, mask;

    memset(q, 0, sizeof(*q));
    q->vk_queue_flags = flags;

    for (host_idx = 0; host_idx < 2; host_idx++)
    {
        for (exec_idx = 0; exec_idx < 2; exec_idx++)
        {
            if (exec_idx && !(supported & VKD3D_TRAILING_BARRIER_GRAPHICS))
                continue;
            for (mask = 0; mask < VKD3D_TRAILING_BARRIER_MASK_COUNT; mask++)
            {
                if (!mask && (!exec_idx || host_idx))
                    continue;
                if (exec_idx && (mask & VKD3D_TRAILING_BARRIER_GRAPHICS))
                    continue;
                if ((mask & supported) != mask)
                    continue;
                q->stage_barrier_command_buffers[host_idx][exec_idx][mask] =
                        make_cb_handle(host_idx, exec_idx, mask);
            }
        }
    }

    for (host_idx = 0; host_idx < 2; host_idx++)
    {
        for (exec_idx = 0; exec_idx < 2; exec_idx++)
        {
            for (mask = 1; mask < VKD3D_TRAILING_BARRIER_MASK_COUNT; mask++)
            {
                uint8_t eff_mask = (uint8_t)(mask & supported);
                unsigned int eff_exec = (exec_idx && (supported & VKD3D_TRAILING_BARRIER_GRAPHICS) &&
                        !(eff_mask & VKD3D_TRAILING_BARRIER_GRAPHICS)) ? 1u : 0u;
                if (!q->stage_barrier_command_buffers[host_idx][exec_idx][mask])
                    q->stage_barrier_command_buffers[host_idx][exec_idx][mask] =
                            q->stage_barrier_command_buffers[host_idx][eff_exec][eff_mask];
            }
        }
    }

    q->barrier_command_buffer = q->stage_barrier_command_buffers[0][0][supported];
    q->host_barrier_command_buffer = q->stage_barrier_command_buffers[1][0][supported];
}

static void test_supported_and_vk_stages(void)
{
    const VkQueueFlags direct = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT;
    const VkQueueFlags compute = VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT;
    const VkQueueFlags copy = VK_QUEUE_TRANSFER_BIT;
    struct d3d12_device dev;

    memset(&dev, 0, sizeof(dev));

    assert(vkd3d_queue_supported_trailing_barrier_stages(direct) == VKD3D_TRAILING_BARRIER_ALL);
    assert(vkd3d_queue_supported_trailing_barrier_stages(compute) ==
            (VKD3D_TRAILING_BARRIER_TRANSFER | VKD3D_TRAILING_BARRIER_COMPUTE));
    assert(vkd3d_queue_supported_trailing_barrier_stages(copy) == VKD3D_TRAILING_BARRIER_TRANSFER);

    /* Direct queue without RT/AS extensions. */
    assert(vkd3d_trailing_barrier_vk_src_stages(&dev, direct, 0) == 0);
    assert(vkd3d_trailing_barrier_vk_src_stages(&dev, direct, VKD3D_TRAILING_BARRIER_TRANSFER) ==
            VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT);
    assert(vkd3d_trailing_barrier_vk_src_stages(&dev, direct, VKD3D_TRAILING_BARRIER_COMPUTE) ==
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(vkd3d_trailing_barrier_vk_src_stages(&dev, direct, VKD3D_TRAILING_BARRIER_GRAPHICS) ==
            VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT);
    assert(vkd3d_trailing_barrier_vk_src_stages(&dev, direct,
            VKD3D_TRAILING_BARRIER_TRANSFER | VKD3D_TRAILING_BARRIER_COMPUTE) ==
            (VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(vkd3d_trailing_barrier_vk_src_stages(&dev, direct, VKD3D_TRAILING_BARRIER_ALL) ==
            VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);

    /* Direct queue with RT + AS + maint1 extensions. */
    dev.device_info.ray_tracing_pipeline_features.rayTracingPipeline = 1;
    dev.device_info.acceleration_structure_features.accelerationStructure = 1;
    dev.device_info.ray_tracing_maintenance1_features.rayTracingMaintenance1 = 1;
    assert(vkd3d_trailing_barrier_vk_src_stages(&dev, direct, VKD3D_TRAILING_BARRIER_COMPUTE) ==
            (VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT |
             VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR |
             VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR |
             VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR));

    /* Compute queue: TRANSFER | COMPUTE equals supported -> ALL_COMMANDS_BIT. */
    assert(vkd3d_trailing_barrier_vk_src_stages(&dev, compute, VKD3D_TRAILING_BARRIER_TRANSFER) ==
            VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT);
    assert(vkd3d_trailing_barrier_vk_src_stages(&dev, compute,
            VKD3D_TRAILING_BARRIER_TRANSFER | VKD3D_TRAILING_BARRIER_COMPUTE) ==
            VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    assert(vkd3d_trailing_barrier_vk_src_stages(&dev, compute, VKD3D_TRAILING_BARRIER_GRAPHICS) == 0);

    /* Copy queue: TRANSFER equals supported -> ALL_COMMANDS_BIT. */
    assert(vkd3d_trailing_barrier_vk_src_stages(&dev, copy, VKD3D_TRAILING_BARRIER_TRANSFER) ==
            VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    assert(vkd3d_trailing_barrier_vk_src_stages(&dev, copy, VKD3D_TRAILING_BARRIER_COMPUTE) == 0);
}

static void test_stages_from_vk(void)
{
    assert(vkd3d_trailing_barrier_stages_from_vk(0) == 0);
    assert(vkd3d_trailing_barrier_stages_from_vk(VK_PIPELINE_STAGE_2_COPY_BIT) ==
            VKD3D_TRAILING_BARRIER_TRANSFER);
    assert(vkd3d_trailing_barrier_stages_from_vk(VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT) ==
            VKD3D_TRAILING_BARRIER_COMPUTE);
    assert(vkd3d_trailing_barrier_stages_from_vk(VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR) ==
            VKD3D_TRAILING_BARRIER_COMPUTE);
    assert(vkd3d_trailing_barrier_stages_from_vk(VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT) ==
            VKD3D_TRAILING_BARRIER_GRAPHICS);
    assert(vkd3d_trailing_barrier_stages_from_vk(VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT) ==
            (VKD3D_TRAILING_BARRIER_COMPUTE | VKD3D_TRAILING_BARRIER_GRAPHICS));
    assert(vkd3d_trailing_barrier_stages_from_vk(VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT) ==
            (VKD3D_TRAILING_BARRIER_COMPUTE | VKD3D_TRAILING_BARRIER_GRAPHICS));
    assert(vkd3d_trailing_barrier_stages_from_vk(
            VK_PIPELINE_STAGE_2_COPY_BIT | VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT) ==
            (VKD3D_TRAILING_BARRIER_TRANSFER | VKD3D_TRAILING_BARRIER_GRAPHICS));
    /* Unknown / ALL_COMMANDS fails closed to VKD3D_TRAILING_BARRIER_ALL. */
    assert(vkd3d_trailing_barrier_stages_from_vk(VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT) ==
            VKD3D_TRAILING_BARRIER_ALL);
}

static void test_attachment_marking(void)
{
    struct d3d12_device dev;
    struct d3d12_command_list cl;
    struct d3d12_resource res;

    memset(&dev, 0, sizeof(dev));
    dev.workarounds.tiler_renderpass_barriers = true;
    memset(&cl, 0, sizeof(cl));
    cl.device = &dev;

    /* Committed non-simultaneous DEFAULT RT/DS with tiler sync needs no trailing write barrier. */
    memset(&res, 0, sizeof(res));
    res.heap_properties.Type = D3D12_HEAP_TYPE_DEFAULT;
    res.flags = VKD3D_RESOURCE_ALLOCATION;
    d3d12_command_list_mark_trailing_barrier_for_attachment(&cl, &res);
    assert(cl.cmd.trailing_barrier_stages == 0);
    assert(!cl.cmd.wrote_host_readable);

    /* Placed / reserved attachment may alias across ExecuteCommandLists -> GRAPHICS write barrier. */
    memset(&cl.cmd, 0, sizeof(cl.cmd));
    res.flags = 0;
    d3d12_command_list_mark_trailing_barrier_for_attachment(&cl, &res);
    assert(cl.cmd.trailing_barrier_stages == VKD3D_TRAILING_BARRIER_GRAPHICS);
    assert(!cl.cmd.wrote_host_readable);

    /* Simultaneous-access RT can decay -> GRAPHICS write barrier. */
    memset(&cl.cmd, 0, sizeof(cl.cmd));
    res.flags = VKD3D_RESOURCE_ALLOCATION;
    res.desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS;
    d3d12_command_list_mark_trailing_barrier_for_attachment(&cl, &res);
    assert(cl.cmd.trailing_barrier_stages == VKD3D_TRAILING_BARRIER_GRAPHICS);
    assert(!cl.cmd.wrote_host_readable);

    /* Disabled tiler_renderpass_barriers fails closed to GRAPHICS write barrier. */
    memset(&cl.cmd, 0, sizeof(cl.cmd));
    dev.workarounds.tiler_renderpass_barriers = false;
    res.desc.Flags = 0;
    d3d12_command_list_mark_trailing_barrier_for_attachment(&cl, &res);
    assert(cl.cmd.trailing_barrier_stages == VKD3D_TRAILING_BARRIER_GRAPHICS);
    assert(!cl.cmd.wrote_host_readable);

    /* CPU-accessible attachment marks GRAPHICS + wrote_host_readable. */
    memset(&cl.cmd, 0, sizeof(cl.cmd));
    dev.workarounds.tiler_renderpass_barriers = true;
    res.heap_properties.Type = D3D12_HEAP_TYPE_GPU_UPLOAD;
    d3d12_command_list_mark_trailing_barrier_for_attachment(&cl, &res);
    assert(cl.cmd.trailing_barrier_stages == VKD3D_TRAILING_BARRIER_GRAPHICS);
    assert(cl.cmd.wrote_host_readable);

    /* Explicit stage marking accumulates stages and bindless_writable monotonically. */
    memset(&cl.cmd, 0, sizeof(cl.cmd));
    d3d12_command_list_mark_trailing_barrier(&cl, VKD3D_TRAILING_BARRIER_TRANSFER, false);
    assert(cl.cmd.trailing_barrier_stages == VKD3D_TRAILING_BARRIER_TRANSFER);
    assert(!cl.cmd.wrote_bindless_writable);
    d3d12_command_list_mark_trailing_barrier(&cl, VKD3D_TRAILING_BARRIER_COMPUTE, true);
    assert(cl.cmd.trailing_barrier_stages ==
            (VKD3D_TRAILING_BARRIER_TRANSFER | VKD3D_TRAILING_BARRIER_COMPUTE));
    assert(cl.cmd.wrote_bindless_writable);
    d3d12_command_list_mark_trailing_barrier(&cl, VKD3D_TRAILING_BARRIER_GRAPHICS, false);
    assert(cl.cmd.trailing_barrier_stages == VKD3D_TRAILING_BARRIER_ALL);
    assert(cl.cmd.wrote_bindless_writable);
}

static void test_select_trailing_barrier_cb(void)
{
    const VkQueueFlags direct = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT;
    const VkQueueFlags compute = VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT;
    struct d3d12_device dev;
    struct vkd3d_queue q;

    memset(&dev, 0, sizeof(dev));
    init_borealis_queue(&q, direct);

    /* 1. Empty / barrier-only / committed-RT-clear-only submit: completely elided even with ReBAR heap. */
    dev.has_cpu_accessible_gpu_writable_heap = 1;
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q, 0, false, false, false, false) ==
            VK_NULL_HANDLE);

    /* 2. Pure graphics draw on committed DEFAULT RT (no UAV/XFB): execution-only ALL_GRAPHICS, ZERO HOST! */
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q, 0, true, false, false, false) ==
            make_cb_handle(0, 1, 0));

    /* 3. Graphics draw on placed/simultaneous DEFAULT RT (no UAV/XFB): GPU-only GRAPHICS, ZERO HOST! */
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q,
            VKD3D_TRAILING_BARRIER_GRAPHICS, true, false, false, false) ==
            make_cb_handle(0, 0, VKD3D_TRAILING_BARRIER_GRAPHICS));

    /* 4. DEFAULT-heap copy (no bindless write, no host write): GPU-only TRANSFER, ZERO HOST even with ReBAR! */
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q,
            VKD3D_TRAILING_BARRIER_TRANSFER, false, false, false, false) ==
            make_cb_handle(0, 0, VKD3D_TRAILING_BARRIER_TRANSFER));

    /* 5. READBACK copy: GPU+HOST TRANSFER only (does not stall/host-flush GFX or COMPUTE). */
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q,
            VKD3D_TRAILING_BARRIER_TRANSFER, false, true, false, false) ==
            make_cb_handle(1, 0, VKD3D_TRAILING_BARRIER_TRANSFER));

    /* 6. Mixed pure graphics draw + READBACK copy: HOST flush scoped to TRANSFER only + exec-only GRAPHICS! */
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q,
            VKD3D_TRAILING_BARRIER_TRANSFER, true, true, false, false) ==
            make_cb_handle(1, 1, VKD3D_TRAILING_BARRIER_TRANSFER));

    /* 7. Compute dispatch (bindless writable): GPU-only COMPUTE without ReBAR, GPU+HOST COMPUTE with ReBAR. */
    dev.has_cpu_accessible_gpu_writable_heap = 0;
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q,
            VKD3D_TRAILING_BARRIER_COMPUTE, false, false, true, false) ==
            make_cb_handle(0, 0, VKD3D_TRAILING_BARRIER_COMPUTE));
    dev.has_cpu_accessible_gpu_writable_heap = 1;
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q,
            VKD3D_TRAILING_BARRIER_COMPUTE, false, false, true, false) ==
            make_cb_handle(1, 0, VKD3D_TRAILING_BARRIER_COMPUTE));

    /* 8. Graphics UAV/XFB (bindless writable): GPU-only GRAPHICS without ReBAR, GPU+HOST GRAPHICS with ReBAR. */
    dev.has_cpu_accessible_gpu_writable_heap = 0;
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q,
            VKD3D_TRAILING_BARRIER_GRAPHICS, true, false, true, false) ==
            make_cb_handle(0, 0, VKD3D_TRAILING_BARRIER_GRAPHICS));
    dev.has_cpu_accessible_gpu_writable_heap = 1;
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q,
            VKD3D_TRAILING_BARRIER_GRAPHICS, true, false, true, false) ==
            make_cb_handle(1, 0, VKD3D_TRAILING_BARRIER_GRAPHICS));

    /* 9. Fallback queue CB always anchors submit with non-NULL full barrier CB. */
    dev.has_cpu_accessible_gpu_writable_heap = 0;
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q, 0, false, false, false, true) ==
            q.barrier_command_buffer);

    /* 10. wrote_host_readable with empty stage_mask fails closed to host_barrier_command_buffer. */
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q, 0, false, true, false, false) ==
            q.host_barrier_command_buffer);

    /* 11. Diagnostic ring forces full host barrier CB. */
    dev.debug_ring.active = true;
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q, 0, false, false, false, false) ==
            q.host_barrier_command_buffer);
    dev.debug_ring.active = false;

    /* 12. Compute queue ignores graphics exec bit and unsupported GRAPHICS mask. */
    init_borealis_queue(&q, compute);
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q, 0, true, false, false, false) ==
            VK_NULL_HANDLE);
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q,
            VKD3D_TRAILING_BARRIER_TRANSFER, true, false, false, false) ==
            make_cb_handle(0, 0, VKD3D_TRAILING_BARRIER_TRANSFER));

    /* 13. Non-Borealis queue (no split host CB) returns barrier_command_buffer unconditionally. */
    memset(&q, 0, sizeof(q));
    q.vk_queue_flags = direct;
    q.barrier_command_buffer = (VkCommandBuffer)0xCAFE;
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q, 0, false, false, false, false) ==
            (VkCommandBuffer)0xCAFE);

    /* 14. Implicitly-syncing driver (RADV/NV, barrier_command_buffer == NULL) returns VK_NULL_HANDLE. */
    q.barrier_command_buffer = VK_NULL_HANDLE;
    assert(d3d12_command_queue_select_trailing_barrier_cb(&dev, &q,
            VKD3D_TRAILING_BARRIER_ALL, true, true, true, true) == VK_NULL_HANDLE);
}

int main(void)
{
    test_supported_and_vk_stages();
    test_stages_from_vk();
    test_attachment_marking();
    test_select_trailing_barrier_cb();
    printf("trailing_exec_barrier: all tests passed\n");
    return 0;
}
