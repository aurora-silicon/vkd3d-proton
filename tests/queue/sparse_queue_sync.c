#define _GNU_SOURCE
#include <assert.h>
#include <errno.h>
#include <inttypes.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
#define max(a, b) ((a) > (b) ? (a) : (b))

#define TRACE(...) do { } while (0)
#define WARN(...) do { } while (0)
#define ERR(...) do { } while (0)

#define VK_NULL_HANDLE 0ull
#define VK_SUCCESS 0
#define VK_ERROR_OUT_OF_HOST_MEMORY (-1)
#define VK_ERROR_DEVICE_LOST (-4)
#define VK_CALL(x) (vk_procs->x)
#define VKD3D_DEVICE_REPORT_FAULT_AND_BREADCRUMB_IF(d, cond, vr) do { (void)(d); (void)(cond); (void)(vr); } while (0)
#define FAILED(hr) ((hr) < 0)

#define VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO 1
#define VK_STRUCTURE_TYPE_SUBMIT_INFO_2 2
#define VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO 3
#define VK_STRUCTURE_TYPE_BIND_SPARSE_INFO 4

#define VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT (1ull << 16)

#define VK_QUEUE_GRAPHICS_BIT (1u << 0)
#define VK_QUEUE_COMPUTE_BIT (1u << 1)
#define VK_QUEUE_TRANSFER_BIT (1u << 2)
#define VK_QUEUE_SPARSE_BINDING_BIT (1u << 3)

typedef int32_t VkResult;
typedef int32_t HRESULT;
typedef uint32_t VkQueueFlags;
typedef uint64_t VkPipelineStageFlags2;
typedef uint64_t VkDevice;
typedef uint64_t VkQueue;
typedef uint64_t VkSemaphore;
typedef uint64_t VkFence;
typedef uint64_t VkBuffer;
typedef uint64_t VkImage;
typedef uint64_t VkCommandPool;
typedef uint64_t VkCommandBuffer;
typedef uint64_t UINT64;

typedef struct mock_d3d12_fence
{
    bool is_shared;
} d3d12_fence_iface;

static inline bool is_shared_ID3D12Fence1(d3d12_fence_iface *fence)
{
    return fence->is_shared;
}

enum vkd3d_queue_family_type
{
    VKD3D_QUEUE_FAMILY_GRAPHICS = 0,
    VKD3D_QUEUE_FAMILY_COMPUTE,
    VKD3D_QUEUE_FAMILY_TRANSFER,
    VKD3D_QUEUE_FAMILY_SPARSE_BINDING,
    VKD3D_QUEUE_FAMILY_INTERNAL_COMPUTE,
    VKD3D_QUEUE_FAMILY_COUNT,
};

enum vkd3d_wait_semaphore_flags
{
    VKD3D_WAIT_SEMAPHORES_EXTERNAL    = (1u << 0),
    VKD3D_WAIT_SEMAPHORES_SERIALIZING = (1u << 1),
};

typedef struct VkSemaphoreSubmitInfo
{
    uint32_t sType;
    const void *pNext;
    VkSemaphore semaphore;
    uint64_t value;
    VkPipelineStageFlags2 stageMask;
    uint32_t deviceIndex;
} VkSemaphoreSubmitInfo;

typedef struct VkSubmitInfo2
{
    uint32_t sType;
    const void *pNext;
    uint32_t flags;
    uint32_t waitSemaphoreInfoCount;
    const VkSemaphoreSubmitInfo *pWaitSemaphoreInfos;
    uint32_t commandBufferInfoCount;
    const void *pCommandBufferInfos;
    uint32_t signalSemaphoreInfoCount;
    const VkSemaphoreSubmitInfo *pSignalSemaphoreInfos;
} VkSubmitInfo2;

typedef struct VkTimelineSemaphoreSubmitInfo
{
    uint32_t sType;
    const void *pNext;
    uint32_t waitSemaphoreValueCount;
    const uint64_t *pWaitSemaphoreValues;
    uint32_t signalSemaphoreValueCount;
    const uint64_t *pSignalSemaphoreValues;
} VkTimelineSemaphoreSubmitInfo;

typedef struct VkSparseBufferMemoryBindInfo
{
    VkBuffer buffer;
    uint32_t bindCount;
    const void *pBinds;
} VkSparseBufferMemoryBindInfo;

typedef struct VkSparseImageOpaqueMemoryBindInfo
{
    VkImage image;
    uint32_t bindCount;
    const void *pBinds;
} VkSparseImageOpaqueMemoryBindInfo;

typedef struct VkSparseImageMemoryBindInfo
{
    VkImage image;
    uint32_t bindCount;
    const void *pBinds;
} VkSparseImageMemoryBindInfo;

typedef struct VkBindSparseInfo
{
    uint32_t sType;
    const void *pNext;
    uint32_t waitSemaphoreCount;
    const VkSemaphore *pWaitSemaphores;
    uint32_t bufferBindCount;
    const VkSparseBufferMemoryBindInfo *pBufferBinds;
    uint32_t imageOpaqueBindCount;
    const VkSparseImageOpaqueMemoryBindInfo *pImageOpaqueBinds;
    uint32_t imageBindCount;
    const VkSparseImageMemoryBindInfo *pImageBinds;
    uint32_t signalSemaphoreCount;
    const VkSemaphore *pSignalSemaphores;
} VkBindSparseInfo;

static inline void *vkd3d_malloc(size_t size)
{
    return malloc(size);
}

static inline void *vkd3d_calloc(size_t count, size_t size)
{
    return calloc(count, size);
}

static inline void vkd3d_free(void *ptr)
{
    free(ptr);
}

static bool vkd3d_array_reserve(void **elements, size_t *capacity, size_t element_count, size_t element_size)
{
    size_t new_cap;
    void *new_ptr;

    if (element_count <= *capacity)
        return true;

    new_cap = *capacity ? *capacity : 4;
    while (new_cap < element_count)
        new_cap *= 2;

    if (!(new_ptr = realloc(*elements, new_cap * element_size)))
        return false;

    *elements = new_ptr;
    *capacity = new_cap;
    return true;
}

static inline uint32_t vkd3d_bitmask_iter32(uint32_t *mask)
{
    uint32_t idx = (uint32_t)__builtin_ctz(*mask);
    *mask &= ~(1u << idx);
    return idx;
}

struct d3d12_device;
struct d3d12_command_queue;
struct d3d12_resource
{
    _Atomic int refcount;
};

static inline void d3d12_resource_incref(struct d3d12_resource *r)
{
    atomic_fetch_add(&r->refcount, 1);
}

static inline void d3d12_resource_decref(struct d3d12_resource *r)
{
    int prev = atomic_fetch_sub(&r->refcount, 1);
    assert(prev > 0);
}

struct vkd3d_vk_device_procs
{
    VkResult (*vkQueueSubmit2)(VkQueue queue, uint32_t submitCount, const VkSubmitInfo2 *pSubmits, VkFence fence);
    VkResult (*vkQueueWaitIdle)(VkQueue queue);
    VkResult (*vkQueueBindSparse)(VkQueue queue, uint32_t bindInfoCount, const VkBindSparseInfo *pBindInfo, VkFence fence);
    VkResult (*vkGetSemaphoreCounterValue)(VkDevice device, VkSemaphore semaphore, uint64_t *pValue);
};

struct vkd3d_queue_timeline_trace
{
    int dummy;
};

struct vkd3d_queue_timeline_trace_cookie
{
    uint64_t id;
};

struct vkd3d_fence_worker
{
    int dummy;
};

struct vkd3d_waiting_fence_sparse_bind_info
{
    size_t num_resources;
    struct d3d12_resource **resources;
};

struct vkd3d_fence_wait_info
{
    VkSemaphore vk_semaphore;
    uint64_t vk_semaphore_value;
    struct vkd3d_waiting_fence_sparse_bind_info callback_data;
};

struct vkd3d_queue
{
    pthread_mutex_t mutex;

    VkQueue vk_queue;
    struct d3d12_device *device;

    VkCommandPool barrier_pool;
    VkCommandBuffer barrier_command_buffer;
    VkCommandBuffer host_barrier_command_buffer;
    VkSemaphore submission_timeline;
    uint64_t submission_timeline_count;

    uint32_t vk_family_index;
    uint32_t vk_queue_index;
    VkQueueFlags vk_queue_flags;
    uint32_t timestamp_bits;
    uint32_t virtual_queue_count;
    uint32_t sparse_queue_count;

    pthread_mutex_t command_queue_mutex;
    struct d3d12_command_queue **command_queues;
    size_t command_queue_size;
    size_t command_queue_count;

    pthread_mutex_t wait_mutex;
    VkSemaphoreSubmitInfo *wait_semaphores;
    size_t wait_semaphores_size;
    uint32_t wait_count;

    UINT64 cpu_observed_timeline_value;
};

struct vkd3d_queue_family_info
{
    uint32_t vk_family_index;
    VkQueueFlags vk_queue_flags;
    struct vkd3d_queue **queues;
    uint32_t queue_count;
};

struct d3d12_device
{
    VkDevice vk_device;
    struct vkd3d_vk_device_procs vk_procs;
    struct vkd3d_queue_family_info *queue_families[VKD3D_QUEUE_FAMILY_COUNT];
    uint32_t unique_queue_mask;
    struct vkd3d_queue *internal_sparse_queue;
    VkSemaphore sparse_init_timeline;
    struct vkd3d_queue_timeline_trace queue_timeline_trace;
};

struct d3d12_command_queue
{
    struct vkd3d_queue *vkd3d_queue;
    struct vkd3d_queue *sparse_vkd3d_queue;
    struct d3d12_device *device;
    struct vkd3d_fence_worker fence_worker;

    uint64_t last_submission_timeline_value;

    VkSemaphore serializing_semaphore;
    bool serializing_semaphore_signaled;

    size_t wait_fence_count;

    VkSemaphoreSubmitInfo *wait_semaphores;
    size_t wait_semaphores_size;
    size_t wait_semaphore_count;

    uint32_t pushed_fence_waits_count;
    uint32_t reset_fence_waits_count;

    struct
    {
        VkSparseBufferMemoryBindInfo *buffer_binds;
        size_t buffer_binds_size;
        uint32_t buffer_binds_count;
        VkSparseImageMemoryBindInfo *image_binds;
        size_t image_binds_size;
        uint32_t image_binds_count;
        VkSparseImageOpaqueMemoryBindInfo *image_opaque_binds;
        size_t image_opaque_binds_size;
        uint32_t image_opaque_binds_count;
        struct
        {
            struct d3d12_resource *resource;
            uint32_t *tile_mask;
        } *tracked;
        size_t tracked_size;
        uint32_t tracked_count;
        uint32_t total_tiles;
        uint64_t init_timeline_value;
    } sparse;
};

/* Stubs for timeline trace / fence worker helpers called by flush_waiters & flush_bind_sparse. */
static void d3d12_command_queue_push_fence_waits_to_worker(struct d3d12_command_queue *cq)
{
    cq->pushed_fence_waits_count += (uint32_t)cq->wait_fence_count;
}

static void d3d12_command_queue_reset_fence_waits(struct d3d12_command_queue *cq)
{
    cq->reset_fence_waits_count++;
    cq->wait_fence_count = 0;
}

static struct vkd3d_queue_timeline_trace_cookie vkd3d_queue_timeline_trace_register_generic_region(
        struct vkd3d_queue_timeline_trace *t, const char *name)
{
    struct vkd3d_queue_timeline_trace_cookie c = { 0 };
    (void)t;
    (void)name;
    return c;
}

static struct vkd3d_queue_timeline_trace_cookie vkd3d_queue_timeline_trace_register_sparse(
        struct vkd3d_queue_timeline_trace *t, uint32_t tiles)
{
    struct vkd3d_queue_timeline_trace_cookie c = { tiles };
    (void)t;
    return c;
}

static void vkd3d_queue_timeline_trace_complete_execute(
        struct vkd3d_queue_timeline_trace *t, struct vkd3d_fence_worker *w,
        struct vkd3d_queue_timeline_trace_cookie c)
{
    (void)t;
    (void)w;
    (void)c;
}

static void vkd3d_waiting_fence_release_sparse_resources(void *userdata)
{
    (void)userdata;
}

static void *vkd3d_waiting_fence_set_callback(struct vkd3d_fence_wait_info *info,
        void (*cb)(void *), size_t size)
{
    assert(size == sizeof(info->callback_data));
    (void)cb;
    return &info->callback_data;
}

static HRESULT vkd3d_enqueue_timeline_semaphore(struct vkd3d_fence_worker *w,
        const struct vkd3d_fence_wait_info *info, const struct vkd3d_queue_timeline_trace_cookie *c)
{
    size_t i;
    (void)w;
    (void)c;
    for (i = 0; i < info->callback_data.num_resources; i++)
        d3d12_resource_decref(info->callback_data.resources[i]);
    vkd3d_free(info->callback_data.resources);
    return 0;
}

#include "functions.h"

/* ---------------- Mock Vulkan state ---------------- */

#define MAX_SEMAPHORES 64
#define MAX_RECORDED_WAITS 32

struct mock_vk_state
{
    pthread_mutex_t lock;
    uint64_t sem_values[MAX_SEMAPHORES];
    bool auto_complete_bind_sparse;

    uint32_t submit_count;
    VkQueue last_submit_queue;
    uint32_t last_submit_wait_count;
    VkSemaphoreSubmitInfo last_submit_waits[MAX_RECORDED_WAITS];
    VkSemaphore last_submit_signal_sem;
    uint64_t last_submit_signal_val;

    uint32_t bind_sparse_count;
    VkQueue last_bind_sparse_queue;
    uint32_t last_bind_wait_count;
    VkSemaphore last_bind_wait_sems[MAX_RECORDED_WAITS];
    uint64_t last_bind_wait_vals[MAX_RECORDED_WAITS];
    VkSemaphore last_bind_signal_sem;
    uint64_t last_bind_signal_val;

    uint32_t wait_idle_count;
};

static struct mock_vk_state g_vk;

static void mock_vk_reset(void)
{
    pthread_mutex_lock(&g_vk.lock);
    memset(g_vk.sem_values, 0, sizeof(g_vk.sem_values));
    g_vk.auto_complete_bind_sparse = true;
    g_vk.submit_count = 0;
    g_vk.last_submit_queue = VK_NULL_HANDLE;
    g_vk.last_submit_wait_count = 0;
    memset(g_vk.last_submit_waits, 0, sizeof(g_vk.last_submit_waits));
    g_vk.last_submit_signal_sem = VK_NULL_HANDLE;
    g_vk.last_submit_signal_val = 0;
    g_vk.bind_sparse_count = 0;
    g_vk.last_bind_sparse_queue = VK_NULL_HANDLE;
    g_vk.last_bind_wait_count = 0;
    memset(g_vk.last_bind_wait_sems, 0, sizeof(g_vk.last_bind_wait_sems));
    memset(g_vk.last_bind_wait_vals, 0, sizeof(g_vk.last_bind_wait_vals));
    g_vk.last_bind_signal_sem = VK_NULL_HANDLE;
    g_vk.last_bind_signal_val = 0;
    g_vk.wait_idle_count = 0;
    pthread_mutex_unlock(&g_vk.lock);
}

static void mock_set_sem(VkSemaphore sem, uint64_t val)
{
    assert(sem > 0 && sem < MAX_SEMAPHORES);
    pthread_mutex_lock(&g_vk.lock);
    g_vk.sem_values[sem] = val;
    pthread_mutex_unlock(&g_vk.lock);
}

static VkResult mock_vkGetSemaphoreCounterValue(VkDevice dev, VkSemaphore sem, uint64_t *pValue)
{
    (void)dev;
    assert(sem > 0 && sem < MAX_SEMAPHORES);
    pthread_mutex_lock(&g_vk.lock);
    *pValue = g_vk.sem_values[sem];
    pthread_mutex_unlock(&g_vk.lock);
    return VK_SUCCESS;
}

static VkResult mock_vkQueueSubmit2(VkQueue queue, uint32_t submitCount, const VkSubmitInfo2 *pSubmits, VkFence fence)
{
    uint32_t i;
    (void)fence;
    assert(submitCount == 1);
    pthread_mutex_lock(&g_vk.lock);
    g_vk.submit_count++;
    g_vk.last_submit_queue = queue;
    g_vk.last_submit_wait_count = pSubmits[0].waitSemaphoreInfoCount;
    assert(g_vk.last_submit_wait_count <= ARRAY_SIZE(g_vk.last_submit_waits));
    for (i = 0; i < g_vk.last_submit_wait_count; i++)
        g_vk.last_submit_waits[i] = pSubmits[0].pWaitSemaphoreInfos[i];
    if (pSubmits[0].signalSemaphoreInfoCount > 0)
    {
        g_vk.last_submit_signal_sem = pSubmits[0].pSignalSemaphoreInfos[0].semaphore;
        g_vk.last_submit_signal_val = pSubmits[0].pSignalSemaphoreInfos[0].value;
    }
    pthread_mutex_unlock(&g_vk.lock);
    return VK_SUCCESS;
}

static VkResult mock_vkQueueWaitIdle(VkQueue queue)
{
    (void)queue;
    pthread_mutex_lock(&g_vk.lock);
    g_vk.wait_idle_count++;
    pthread_mutex_unlock(&g_vk.lock);
    return VK_SUCCESS;
}

static VkResult mock_vkQueueBindSparse(VkQueue queue, uint32_t bindInfoCount, const VkBindSparseInfo *pBindInfo, VkFence fence)
{
    const VkTimelineSemaphoreSubmitInfo *tl;
    uint32_t i, j;
    (void)fence;
    assert(bindInfoCount == 1);
    tl = pBindInfo[0].pNext;
    assert(tl != NULL && tl->sType == VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO);
    /* Validate Vulkan timeline semaphore VUIDs */
    assert(tl->waitSemaphoreValueCount == pBindInfo[0].waitSemaphoreCount);
    assert(tl->signalSemaphoreValueCount == pBindInfo[0].signalSemaphoreCount);
    assert(pBindInfo[0].signalSemaphoreCount == 1);
    if (pBindInfo[0].waitSemaphoreCount == 0)
    {
        assert(pBindInfo[0].pWaitSemaphores == NULL);
        assert(tl->pWaitSemaphoreValues == NULL);
    }
    else
    {
        assert(pBindInfo[0].pWaitSemaphores != NULL);
        assert(tl->pWaitSemaphoreValues != NULL);
    }
    /* Ensure no duplicate wait semaphores in a single VkBindSparseInfo */
    for (i = 0; i < pBindInfo[0].waitSemaphoreCount; i++)
        for (j = i + 1; j < pBindInfo[0].waitSemaphoreCount; j++)
            assert(pBindInfo[0].pWaitSemaphores[i] != pBindInfo[0].pWaitSemaphores[j]);

    pthread_mutex_lock(&g_vk.lock);
    g_vk.bind_sparse_count++;
    g_vk.last_bind_sparse_queue = queue;
    g_vk.last_bind_wait_count = pBindInfo[0].waitSemaphoreCount;
    assert(g_vk.last_bind_wait_count <= ARRAY_SIZE(g_vk.last_bind_wait_sems));
    for (i = 0; i < g_vk.last_bind_wait_count; i++)
    {
        g_vk.last_bind_wait_sems[i] = pBindInfo[0].pWaitSemaphores[i];
        g_vk.last_bind_wait_vals[i] = tl->pWaitSemaphoreValues[i];
    }
    g_vk.last_bind_signal_sem = pBindInfo[0].pSignalSemaphores[0];
    g_vk.last_bind_signal_val = tl->pSignalSemaphoreValues[0];
    if (g_vk.auto_complete_bind_sparse &&
            g_vk.last_bind_signal_sem > 0 && g_vk.last_bind_signal_sem < MAX_SEMAPHORES)
        g_vk.sem_values[g_vk.last_bind_signal_sem] = g_vk.last_bind_signal_val;
    pthread_mutex_unlock(&g_vk.lock);
    return VK_SUCCESS;
}

static bool mock_bind_has_wait(VkSemaphore sem, uint64_t val)
{
    uint32_t i;
    for (i = 0; i < g_vk.last_bind_wait_count; i++)
        if (g_vk.last_bind_wait_sems[i] == sem && g_vk.last_bind_wait_vals[i] == val)
            return true;
    return false;
}

static void queue_dummy_sparse_bind(struct d3d12_command_queue *cq, struct d3d12_resource *res, uint64_t init_tl)
{
    d3d12_resource_incref(res);
    vkd3d_array_reserve((void **)&cq->sparse.buffer_binds, &cq->sparse.buffer_binds_size,
            cq->sparse.buffer_binds_count + 1, sizeof(*cq->sparse.buffer_binds));
    memset(&cq->sparse.buffer_binds[cq->sparse.buffer_binds_count++], 0, sizeof(*cq->sparse.buffer_binds));
    vkd3d_array_reserve((void **)&cq->sparse.tracked, &cq->sparse.tracked_size,
            cq->sparse.tracked_count + 1, sizeof(*cq->sparse.tracked));
    cq->sparse.tracked[cq->sparse.tracked_count].resource = res;
    cq->sparse.tracked[cq->sparse.tracked_count].tile_mask = NULL;
    cq->sparse.tracked_count++;
    cq->sparse.init_timeline_value = max(cq->sparse.init_timeline_value, init_tl);
}

static struct vkd3d_queue *make_queue(struct d3d12_device *dev, uint32_t fam, uint32_t idx,
        VkQueueFlags flags, VkQueue handle, VkSemaphore timeline_sem)
{
    struct vkd3d_queue *q = vkd3d_calloc(1, sizeof(*q));
    assert(q != NULL);
    pthread_mutex_init(&q->mutex, NULL);
    pthread_mutex_init(&q->command_queue_mutex, NULL);
    pthread_mutex_init(&q->wait_mutex, NULL);
    q->device = dev;
    q->vk_family_index = fam;
    q->vk_queue_index = idx;
    q->vk_queue_flags = flags;
    q->vk_queue = handle;
    q->submission_timeline = timeline_sem;
    return q;
}

static void free_queue(struct vkd3d_queue *q)
{
    pthread_mutex_destroy(&q->wait_mutex);
    pthread_mutex_destroy(&q->command_queue_mutex);
    pthread_mutex_destroy(&q->mutex);
    vkd3d_free(q->command_queues);
    vkd3d_free(q->wait_semaphores);
    vkd3d_free(q);
}

static struct vkd3d_queue_family_info *make_family(struct d3d12_device *dev, uint32_t fam_idx,
        VkQueueFlags flags, uint32_t count, VkQueue base_handle, VkSemaphore base_sem)
{
    struct vkd3d_queue_family_info *f = vkd3d_calloc(1, sizeof(*f));
    uint32_t i;
    f->vk_family_index = fam_idx;
    f->vk_queue_flags = flags;
    f->queue_count = count;
    f->queues = vkd3d_calloc(count, sizeof(*f->queues));
    for (i = 0; i < count; i++)
        f->queues[i] = make_queue(dev, fam_idx, i, flags, base_handle + i, base_sem + i);
    return f;
}

static void free_family(struct vkd3d_queue_family_info *f)
{
    uint32_t i;
    for (i = 0; i < f->queue_count; i++)
        free_queue(f->queues[i]);
    vkd3d_free(f->queues);
    vkd3d_free(f);
}

static void init_device_procs(struct d3d12_device *dev)
{
    memset(dev, 0, sizeof(*dev));
    dev->vk_device = 1;
    dev->vk_procs.vkQueueSubmit2 = mock_vkQueueSubmit2;
    dev->vk_procs.vkQueueWaitIdle = mock_vkQueueWaitIdle;
    dev->vk_procs.vkQueueBindSparse = mock_vkQueueBindSparse;
    dev->vk_procs.vkGetSemaphoreCounterValue = mock_vkGetSemaphoreCounterValue;
}

static void init_cq(struct d3d12_command_queue *cq, struct d3d12_device *dev,
        struct vkd3d_queue_family_info *fam)
{
    memset(cq, 0, sizeof(*cq));
    cq->device = dev;
    cq->vkd3d_queue = d3d12_device_allocate_vkd3d_queue(fam, cq);
    if (!(cq->vkd3d_queue->vk_queue_flags & VK_QUEUE_SPARSE_BINDING_BIT))
        cq->sparse_vkd3d_queue = d3d12_device_allocate_sparse_vkd3d_queue(dev);
}

static void destroy_cq(struct d3d12_command_queue *cq)
{
    if (cq->sparse_vkd3d_queue)
        d3d12_device_unmap_sparse_vkd3d_queue(cq->sparse_vkd3d_queue);
    d3d12_device_unmap_vkd3d_queue(cq->vkd3d_queue, cq);
    vkd3d_free(cq->wait_semaphores);
    vkd3d_free(cq->sparse.buffer_binds);
    vkd3d_free(cq->sparse.image_binds);
    vkd3d_free(cq->sparse.image_opaque_binds);
    vkd3d_free(cq->sparse.tracked);
}

/* Test 1: Shared graphics+sparse family (N=4) in BOTH creation orders and overflow */
static void test_sparse_queue_allocation_shared_family(void)
{
    struct d3d12_device dev;
    struct vkd3d_queue_family_info *fam0, *fam1;
    struct d3d12_command_queue direct, copy_a, copy_b, copy_c, copy_d;

    /* Order 1: DIRECT, then COPY_A, COPY_B, COPY_C, COPY_D */
    init_device_procs(&dev);
    fam0 = make_family(&dev, 0, VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT |
            VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT, 4, 100, 1);
    fam1 = make_family(&dev, 1, VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 4, 200, 5);
    dev.queue_families[VKD3D_QUEUE_FAMILY_GRAPHICS] = fam0;
    dev.queue_families[VKD3D_QUEUE_FAMILY_SPARSE_BINDING] = fam0;
    dev.queue_families[VKD3D_QUEUE_FAMILY_COMPUTE] = fam1;
    dev.queue_families[VKD3D_QUEUE_FAMILY_TRANSFER] = fam1;
    dev.unique_queue_mask = (1u << VKD3D_QUEUE_FAMILY_GRAPHICS) | (1u << VKD3D_QUEUE_FAMILY_COMPUTE);
    dev.internal_sparse_queue = d3d12_device_allocate_vkd3d_queue(fam0, NULL);
    assert(dev.internal_sparse_queue == fam0->queues[0]);

    init_cq(&direct, &dev, fam0);
    init_cq(&copy_a, &dev, fam1);
    init_cq(&copy_b, &dev, fam1);
    init_cq(&copy_c, &dev, fam1);
    init_cq(&copy_d, &dev, fam1);

    assert(direct.vkd3d_queue == fam0->queues[1]);
    assert(direct.sparse_vkd3d_queue == NULL);
    assert(copy_a.sparse_vkd3d_queue == fam0->queues[2]);
    assert(copy_b.sparse_vkd3d_queue == fam0->queues[3]);
    assert(copy_c.sparse_vkd3d_queue == fam0->queues[0]);
    assert(copy_d.sparse_vkd3d_queue == fam0->queues[2]);
    assert(copy_a.sparse_vkd3d_queue != direct.vkd3d_queue);
    assert(copy_b.sparse_vkd3d_queue != direct.vkd3d_queue);
    assert(copy_c.sparse_vkd3d_queue != direct.vkd3d_queue);
    assert(copy_d.sparse_vkd3d_queue != direct.vkd3d_queue);

    destroy_cq(&copy_d);
    destroy_cq(&copy_c);
    destroy_cq(&copy_b);
    destroy_cq(&copy_a);
    destroy_cq(&direct);
    d3d12_device_unmap_vkd3d_queue(dev.internal_sparse_queue, NULL);
    assert(fam0->queues[0]->sparse_queue_count == 0);
    assert(fam0->queues[1]->sparse_queue_count == 0);
    assert(fam0->queues[2]->sparse_queue_count == 0);
    assert(fam0->queues[3]->sparse_queue_count == 0);
    free_family(fam1);
    free_family(fam0);

    /* Order 2: COPY_A, COPY_B, COPY_C BEFORE DIRECT */
    init_device_procs(&dev);
    fam0 = make_family(&dev, 0, VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT |
            VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT, 4, 100, 1);
    fam1 = make_family(&dev, 1, VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 4, 200, 5);
    dev.queue_families[VKD3D_QUEUE_FAMILY_GRAPHICS] = fam0;
    dev.queue_families[VKD3D_QUEUE_FAMILY_SPARSE_BINDING] = fam0;
    dev.queue_families[VKD3D_QUEUE_FAMILY_COMPUTE] = fam1;
    dev.queue_families[VKD3D_QUEUE_FAMILY_TRANSFER] = fam1;
    dev.internal_sparse_queue = d3d12_device_allocate_vkd3d_queue(fam0, NULL);

    init_cq(&copy_a, &dev, fam1);
    init_cq(&copy_b, &dev, fam1);
    init_cq(&copy_c, &dev, fam1);
    init_cq(&direct, &dev, fam0);

    assert(direct.vkd3d_queue == fam0->queues[1]);
    assert(copy_a.sparse_vkd3d_queue == fam0->queues[2]);
    assert(copy_b.sparse_vkd3d_queue == fam0->queues[3]);
    assert(copy_c.sparse_vkd3d_queue == fam0->queues[0]);
    assert(direct.vkd3d_queue->sparse_queue_count == 0);

    destroy_cq(&direct);
    init_cq(&copy_d, &dev, fam1);
    assert(copy_d.sparse_vkd3d_queue != fam0->queues[1]);
    init_cq(&direct, &dev, fam0);
    assert(direct.vkd3d_queue == fam0->queues[1]);
    assert(direct.vkd3d_queue->sparse_queue_count == 0);

    destroy_cq(&direct);
    destroy_cq(&copy_d);
    destroy_cq(&copy_c);
    destroy_cq(&copy_b);
    destroy_cq(&copy_a);
    d3d12_device_unmap_vkd3d_queue(dev.internal_sparse_queue, NULL);
    free_family(fam1);
    free_family(fam0);
}

/* Test 2: N=2 shared graphics+sparse, N=1 fallback, and dedicated sparse-only family */
static void test_sparse_queue_allocation_edge_topologies(void)
{
    struct d3d12_device dev;
    struct vkd3d_queue_family_info *fam0, *fam1, *fam_sparse;
    struct d3d12_command_queue direct, copy_a, copy_b, copy_c, copy_d;

    /* N=2 shared graphics+sparse: COPY created before DIRECT must NOT steal q1. */
    init_device_procs(&dev);
    fam0 = make_family(&dev, 0, VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_SPARSE_BINDING_BIT, 2, 100, 1);
    fam1 = make_family(&dev, 1, VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 2, 200, 5);
    dev.queue_families[VKD3D_QUEUE_FAMILY_GRAPHICS] = fam0;
    dev.queue_families[VKD3D_QUEUE_FAMILY_SPARSE_BINDING] = fam0;
    dev.internal_sparse_queue = d3d12_device_allocate_vkd3d_queue(fam0, NULL);

    init_cq(&copy_a, &dev, fam1);
    init_cq(&direct, &dev, fam0);
    assert(copy_a.sparse_vkd3d_queue == fam0->queues[0]);
    assert(direct.vkd3d_queue == fam0->queues[1]);
    assert(direct.vkd3d_queue->sparse_queue_count == 0);
    destroy_cq(&direct);
    destroy_cq(&copy_a);
    d3d12_device_unmap_vkd3d_queue(dev.internal_sparse_queue, NULL);
    free_family(fam1);
    free_family(fam0);

    /* N=1 sparse family fallback */
    init_device_procs(&dev);
    fam0 = make_family(&dev, 0, VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_SPARSE_BINDING_BIT, 1, 100, 1);
    fam1 = make_family(&dev, 1, VK_QUEUE_TRANSFER_BIT, 1, 200, 5);
    dev.queue_families[VKD3D_QUEUE_FAMILY_GRAPHICS] = fam0;
    dev.queue_families[VKD3D_QUEUE_FAMILY_SPARSE_BINDING] = fam0;
    dev.internal_sparse_queue = d3d12_device_allocate_vkd3d_queue(fam0, NULL);

    init_cq(&copy_a, &dev, fam1);
    assert(copy_a.sparse_vkd3d_queue == fam0->queues[0]);
    destroy_cq(&copy_a);
    assert(fam0->queues[0]->sparse_queue_count == 0);
    d3d12_device_unmap_vkd3d_queue(dev.internal_sparse_queue, NULL);
    free_family(fam1);
    free_family(fam0);

    /* Dedicated sparse-only family (N=4): all 4 queues used with no graphics reservation. */
    init_device_procs(&dev);
    fam0 = make_family(&dev, 0, VK_QUEUE_GRAPHICS_BIT, 2, 100, 1);
    fam1 = make_family(&dev, 1, VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 4, 200, 5);
    fam_sparse = make_family(&dev, 2, VK_QUEUE_SPARSE_BINDING_BIT, 4, 300, 10);
    dev.queue_families[VKD3D_QUEUE_FAMILY_GRAPHICS] = fam0;
    dev.queue_families[VKD3D_QUEUE_FAMILY_SPARSE_BINDING] = fam_sparse;
    dev.internal_sparse_queue = d3d12_device_allocate_vkd3d_queue(fam_sparse, NULL);

    init_cq(&copy_a, &dev, fam1);
    init_cq(&copy_b, &dev, fam1);
    init_cq(&copy_c, &dev, fam1);
    init_cq(&copy_d, &dev, fam1);
    assert(copy_a.sparse_vkd3d_queue == fam_sparse->queues[1]);
    assert(copy_b.sparse_vkd3d_queue == fam_sparse->queues[2]);
    assert(copy_c.sparse_vkd3d_queue == fam_sparse->queues[3]);
    assert(copy_d.sparse_vkd3d_queue == fam_sparse->queues[0]);

    destroy_cq(&copy_d);
    destroy_cq(&copy_c);
    destroy_cq(&copy_b);
    destroy_cq(&copy_a);
    d3d12_device_unmap_vkd3d_queue(dev.internal_sparse_queue, NULL);
    free_family(fam_sparse);
    free_family(fam1);
    free_family(fam0);
}

/* Test 3: Direct VkBindSparseInfo waits, per-resource sparse_init_timeline,
 * non-shared SIGNAL waiter elision, >16 wait heap fallback, and wait preservation. */
static void test_direct_sparse_waits_and_signal_elision(void)
{
    const VkSemaphore SEM_MEM_XFER = 20;
    const VkSemaphore SEM_SPARSE_INIT = 21;
    const VkSemaphore SEM_USER_FENCE = 22;
    struct d3d12_device dev;
    struct vkd3d_queue_family_info *fam0, *fam1;
    struct d3d12_command_queue direct, copy_a, copy_b;
    struct d3d12_resource res;
    d3d12_fence_iface normal_fence = { .is_shared = false };
    d3d12_fence_iface shared_fence = { .is_shared = true };
    VkSemaphoreSubmitInfo user_wait;
    uint32_t i;

    mock_vk_reset();
    init_device_procs(&dev);
    fam0 = make_family(&dev, 0, VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT |
            VK_QUEUE_TRANSFER_BIT | VK_QUEUE_SPARSE_BINDING_BIT, 4, 100, 1);
    fam1 = make_family(&dev, 1, VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 4, 200, 5);
    dev.queue_families[VKD3D_QUEUE_FAMILY_GRAPHICS] = fam0;
    dev.queue_families[VKD3D_QUEUE_FAMILY_SPARSE_BINDING] = fam0;
    dev.queue_families[VKD3D_QUEUE_FAMILY_COMPUTE] = fam1;
    dev.queue_families[VKD3D_QUEUE_FAMILY_TRANSFER] = fam1;
    dev.unique_queue_mask = (1u << VKD3D_QUEUE_FAMILY_GRAPHICS) | (1u << VKD3D_QUEUE_FAMILY_COMPUTE);
    dev.sparse_init_timeline = SEM_SPARSE_INIT;
    dev.internal_sparse_queue = d3d12_device_allocate_vkd3d_queue(fam0, NULL);

    init_cq(&direct, &dev, fam0);
    init_cq(&copy_a, &dev, fam1);
    init_cq(&copy_b, &dev, fam1);
    atomic_init(&res.refcount, 1);

    /* Case A: Idle queue with pending memory_transfers (42) and unrelated
     * global sparse_init_timeline (10) on vkd3d_queue->wait_semaphores.
     * Binding a resource with init_timeline_value == 0 must emit ZERO
     * vkQueueSubmit2 calls, wait on 0 semaphores in VkBindSparseInfo, and
     * preserve both global waits on vkd3d_queue->wait_semaphores for EXECUTE. */
    mock_set_sem(SEM_MEM_XFER, 41);
    mock_set_sem(SEM_SPARSE_INIT, 4);
    vkd3d_add_wait_to_all_queues(&dev, SEM_MEM_XFER, 42);
    vkd3d_add_wait_to_all_queues(&dev, SEM_SPARSE_INIT, 10);
    assert(copy_b.vkd3d_queue->wait_count == 2);

    queue_dummy_sparse_bind(&copy_b, &res, 0);
    d3d12_command_queue_flush_bind_sparse(&copy_b);
    assert(g_vk.submit_count == 0);
    assert(g_vk.bind_sparse_count == 1);
    assert(g_vk.last_bind_sparse_queue == copy_b.sparse_vkd3d_queue->vk_queue);
    assert(g_vk.last_bind_wait_count == 0);
    assert(g_vk.last_bind_signal_sem == copy_b.vkd3d_queue->submission_timeline);
    assert(g_vk.last_bind_signal_val == 1);
    assert(copy_b.last_submission_timeline_value == 1);
    assert(copy_b.wait_semaphore_count == 1);
    assert(copy_b.wait_semaphores[0].semaphore == copy_b.vkd3d_queue->submission_timeline);
    assert(copy_b.wait_semaphores[0].value == 1);
    assert(copy_b.vkd3d_queue->wait_count == 2);

    /* Case B: Non-shared SIGNAL right after flush_bind_sparse must NOT need
     * flush_waiters (0 wait-only vkQueueSubmit2!), while shared SIGNAL MUST. */
    assert(!d3d12_command_queue_signal_needs_flush_waiters(&copy_b, &normal_fence));
    assert(d3d12_command_queue_signal_needs_flush_waiters(&copy_b, &shared_fence));

    /* Case C: Pending D3D12 Wait() (SEM_USER_FENCE == 9, wait_fence_count == 1)
     * plus in-flight prior bind (auto_complete_bind_sparse = false) plus
     * per-resource init_timeline_value == 5:
     * - Non-shared SIGNAL now NEEDS flush_waiters because wait_fence_count > 0.
     * - flush_bind_sparse waits directly on ALL THREE (submission_timeline=1
     *   deduplicated, SEM_USER_FENCE=9, SEM_SPARSE_INIT=5), emits ZERO
     *   vkQueueSubmit2, pushes wait_fences to fence_worker, resets
     *   sparse.init_timeline_value to 0, and leaves global SEM_MEM_XFER=42 &
     *   SEM_SPARSE_INIT=10 intact on vkd3d_queue->wait_semaphores! */
    g_vk.auto_complete_bind_sparse = false;
    mock_set_sem(copy_b.vkd3d_queue->submission_timeline, 0);
    mock_set_sem(SEM_USER_FENCE, 8);
    memset(&user_wait, 0, sizeof(user_wait));
    user_wait.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
    user_wait.semaphore = SEM_USER_FENCE;
    user_wait.value = 9;
    user_wait.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    d3d12_command_queue_add_wait_semaphores(&copy_b, 1, &user_wait);
    copy_b.wait_fence_count = 1;
    assert(d3d12_command_queue_signal_needs_flush_waiters(&copy_b, &normal_fence));

    queue_dummy_sparse_bind(&copy_b, &res, 5);
    d3d12_command_queue_flush_bind_sparse(&copy_b);
    assert(g_vk.submit_count == 0);
    assert(g_vk.bind_sparse_count == 2);
    assert(g_vk.last_bind_wait_count == 3);
    assert(mock_bind_has_wait(copy_b.vkd3d_queue->submission_timeline, 1));
    assert(mock_bind_has_wait(SEM_USER_FENCE, 9));
    assert(mock_bind_has_wait(SEM_SPARSE_INIT, 5));
    assert(g_vk.last_bind_signal_val == 2);
    assert(copy_b.last_submission_timeline_value == 2);
    assert(copy_b.pushed_fence_waits_count == 1);
    assert(copy_b.wait_fence_count == 0);
    assert(copy_b.sparse.init_timeline_value == 0);
    assert(copy_b.wait_semaphore_count == 1);
    assert(copy_b.wait_semaphores[0].semaphore == copy_b.vkd3d_queue->submission_timeline);
    assert(copy_b.wait_semaphores[0].value == 2);
    assert(!d3d12_command_queue_signal_needs_flush_waiters(&copy_b, &normal_fence));
    assert(copy_b.vkd3d_queue->wait_count == 2);

    /* Case D: Back-to-back flush_bind_sparse after bind #2 completes on GPU:
     * completed (submission_timeline, 2) is eliminated -> waitSemaphoreCount == 0! */
    g_vk.auto_complete_bind_sparse = true;
    mock_set_sem(copy_b.vkd3d_queue->submission_timeline, 2);
    queue_dummy_sparse_bind(&copy_b, &res, 0);
    d3d12_command_queue_flush_bind_sparse(&copy_b);
    assert(g_vk.submit_count == 0);
    assert(g_vk.bind_sparse_count == 3);
    assert(g_vk.last_bind_wait_count == 0);
    assert(g_vk.last_bind_signal_val == 3);

    /* Case E: Even when wait_semaphores contains only submission_timeline with
     * value <= last_submission_timeline_value, a non-zero wait_fence_count MUST
     * still force signal flush so signal-order callbacks reach fence_worker! */
    copy_b.wait_fence_count = 1;
    assert(d3d12_command_queue_signal_needs_flush_waiters(&copy_b, &normal_fence));
    copy_b.wait_fence_count = 0;

    /* Case F: Subsequent EXECUTE / DRAIN (VKD3D_WAIT_SEMAPHORES_EXTERNAL) gathers
     * the preserved memory_transfers (42) and sparse_init_timeline (10) waits and
     * drains wait_count to 0! */
    d3d12_command_queue_flush_waiters(&copy_b, VKD3D_WAIT_SEMAPHORES_EXTERNAL);
    assert(g_vk.submit_count == 1);
    assert(g_vk.last_submit_wait_count == 2);
    assert(copy_b.vkd3d_queue->wait_count == 0);
    /* Post-EXECUTE with empty wait_semaphores: non-shared SIGNAL skips flush_waiters. */
    assert(!d3d12_command_queue_signal_needs_flush_waiters(&copy_b, &normal_fence));

    /* Case G: Heap-fallback path (>16 simultaneous incomplete waits) in flush_bind_sparse! */
    g_vk.auto_complete_bind_sparse = false;
    mock_set_sem(copy_a.vkd3d_queue->submission_timeline, 0);
    for (i = 0; i < 20; i++)
    {
        VkSemaphore sem = 30 + i;
        mock_set_sem(sem, 0);
        memset(&user_wait, 0, sizeof(user_wait));
        user_wait.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
        user_wait.semaphore = sem;
        user_wait.value = 100 + i;
        user_wait.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
        d3d12_command_queue_add_wait_semaphores(&copy_a, 1, &user_wait);
    }
    queue_dummy_sparse_bind(&copy_a, &res, 0);
    d3d12_command_queue_flush_bind_sparse(&copy_a);
    assert(g_vk.bind_sparse_count == 4);
    assert(g_vk.last_bind_sparse_queue == copy_a.sparse_vkd3d_queue->vk_queue);
    assert(g_vk.last_bind_sparse_queue != copy_b.sparse_vkd3d_queue->vk_queue);
    assert(g_vk.last_bind_wait_count == 20);
    for (i = 0; i < 20; i++)
        assert(mock_bind_has_wait(30 + i, 100 + i));

    /* Case H: vkd3d_queue_drain drains wait_semaphores safely under wait_mutex without leaking. */
    vkd3d_add_wait_to_all_queues(&dev, SEM_MEM_XFER, 50);
    vkd3d_queue_drain(copy_b.vkd3d_queue, &dev);
    assert(copy_b.vkd3d_queue->wait_count == 0);
    assert(copy_b.vkd3d_queue->wait_semaphores == NULL);
    assert(g_vk.wait_idle_count == 1);

    assert(atomic_load(&res.refcount) == 1);
    destroy_cq(&copy_b);
    destroy_cq(&copy_a);
    destroy_cq(&direct);
    d3d12_device_unmap_vkd3d_queue(dev.internal_sparse_queue, NULL);
    free_family(fam1);
    free_family(fam0);
}

/* Test 4: wait_mutex non-blocking guarantee while queue->mutex is held + concurrent stress */
struct stress_ctx
{
    struct d3d12_device *dev;
    struct d3d12_command_queue *cq_a;
    struct d3d12_command_queue *cq_b;
    struct d3d12_resource *res;
};

static void *writer_thread(void *arg)
{
    struct stress_ctx *ctx = arg;
    uint64_t v;
    for (v = 1; v <= 5000; v++)
    {
        vkd3d_add_wait_to_all_queues(ctx->dev, 20, v);
        if ((v & 7u) == 0)
            vkd3d_add_wait_to_all_queues(ctx->dev, 21, v);
    }
    return NULL;
}

static void *flusher_thread(void *arg)
{
    struct stress_ctx *ctx = arg;
    struct d3d12_command_queue *cq = ctx->cq_a;
    int iter;
    for (iter = 0; iter < 4000; iter++)
    {
        if ((iter & 3) == 0)
        {
            d3d12_command_queue_flush_waiters(cq, VKD3D_WAIT_SEMAPHORES_EXTERNAL);
        }
        else
        {
            queue_dummy_sparse_bind(cq, ctx->res, (iter & 7) == 1 ? 10 : 0);
            d3d12_command_queue_flush_bind_sparse(cq);
        }
    }
    return NULL;
}

static void *flusher_thread_b(void *arg)
{
    struct stress_ctx *ctx = arg;
    struct d3d12_command_queue *cq = ctx->cq_b;
    int iter;
    for (iter = 0; iter < 4000; iter++)
    {
        if ((iter & 3) == 0)
        {
            d3d12_command_queue_flush_waiters(cq, VKD3D_WAIT_SEMAPHORES_EXTERNAL);
        }
        else
        {
            queue_dummy_sparse_bind(cq, ctx->res, 0);
            d3d12_command_queue_flush_bind_sparse(cq);
        }
    }
    return NULL;
}

static void test_wait_mutex_nonblocking_and_stress(void)
{
    struct d3d12_device dev;
    struct vkd3d_queue_family_info *fam0, *fam1;
    struct d3d12_command_queue direct, copy_a, copy_b;
    struct d3d12_resource res;
    struct stress_ctx ctx;
    pthread_t w1, w2, f1, f2;

    mock_vk_reset();
    init_device_procs(&dev);
    fam0 = make_family(&dev, 0, VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_SPARSE_BINDING_BIT, 4, 100, 1);
    fam1 = make_family(&dev, 1, VK_QUEUE_COMPUTE_BIT | VK_QUEUE_TRANSFER_BIT, 4, 200, 5);
    dev.queue_families[VKD3D_QUEUE_FAMILY_GRAPHICS] = fam0;
    dev.queue_families[VKD3D_QUEUE_FAMILY_SPARSE_BINDING] = fam0;
    dev.queue_families[VKD3D_QUEUE_FAMILY_COMPUTE] = fam1;
    dev.queue_families[VKD3D_QUEUE_FAMILY_TRANSFER] = fam1;
    dev.unique_queue_mask = (1u << VKD3D_QUEUE_FAMILY_GRAPHICS) | (1u << VKD3D_QUEUE_FAMILY_COMPUTE);
    dev.sparse_init_timeline = 21;
    dev.internal_sparse_queue = d3d12_device_allocate_vkd3d_queue(fam0, NULL);

    init_cq(&direct, &dev, fam0);
    init_cq(&copy_a, &dev, fam1);
    init_cq(&copy_b, &dev, fam1);
    atomic_init(&res.refcount, 1);

    /* Non-blocking proof: hold queue->mutex and sparse_vkd3d_queue->mutex on
     * the current thread and call vkd3d_add_wait_to_all_queues() from the same
     * thread; succeeds cleanly with wait_mutex. */
    vkd3d_queue_acquire(copy_a.vkd3d_queue);
    vkd3d_queue_acquire(copy_a.sparse_vkd3d_queue);
    vkd3d_add_wait_to_all_queues(&dev, 20, 100);
    vkd3d_queue_release(copy_a.sparse_vkd3d_queue);
    vkd3d_queue_release(copy_a.vkd3d_queue);

    assert(copy_a.vkd3d_queue->wait_count == 1);
    assert(copy_a.vkd3d_queue->wait_semaphores[0].value == 100);

    /* Multi-thread concurrent stress under ASan/UBSan/TSan */
    ctx.dev = &dev;
    ctx.cq_a = &copy_a;
    ctx.cq_b = &copy_b;
    ctx.res = &res;

    assert(pthread_create(&w1, NULL, writer_thread, &ctx) == 0);
    assert(pthread_create(&w2, NULL, writer_thread, &ctx) == 0);
    assert(pthread_create(&f1, NULL, flusher_thread, &ctx) == 0);
    assert(pthread_create(&f2, NULL, flusher_thread_b, &ctx) == 0);

    pthread_join(w1, NULL);
    pthread_join(w2, NULL);
    pthread_join(f1, NULL);
    pthread_join(f2, NULL);

    d3d12_command_queue_flush_waiters(&copy_a, VKD3D_WAIT_SEMAPHORES_EXTERNAL);
    d3d12_command_queue_flush_waiters(&copy_b, VKD3D_WAIT_SEMAPHORES_EXTERNAL);
    assert(copy_a.vkd3d_queue->wait_count == 0);
    assert(copy_b.vkd3d_queue->wait_count == 0);
    assert(atomic_load(&res.refcount) == 1);

    destroy_cq(&copy_b);
    destroy_cq(&copy_a);
    destroy_cq(&direct);
    d3d12_device_unmap_vkd3d_queue(dev.internal_sparse_queue, NULL);
    free_family(fam1);
    free_family(fam0);
}

int main(void)
{
    pthread_mutex_init(&g_vk.lock, NULL);

    test_sparse_queue_allocation_shared_family();
    test_sparse_queue_allocation_edge_topologies();
    test_direct_sparse_waits_and_signal_elision();
    test_wait_mutex_nonblocking_and_stress();

    pthread_mutex_destroy(&g_vk.lock);
    printf("PASS: sparse queue allocation, direct VkBindSparseInfo waits, signal elision, and wait_mutex concurrency\n");
    return 0;
}
