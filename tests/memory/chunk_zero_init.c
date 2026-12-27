#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define max(a, b) ((a) > (b) ? (a) : (b))

#define TRACE(...) do { } while (0)
#define ERR(...) do { } while (0)

#define S_OK 0
#define E_OUTOFMEMORY (-1)
#define FAILED(hr) ((hr) < 0)
#define SUCCEEDED(hr) ((hr) >= 0)

#define VKD3D_CONFIG_FLAG_IS_SET(x) (0)
#define VK_OBJECT_TYPE_DEVICE_MEMORY 1

#define VKD3D_VA_BLOCK_SIZE (2ull * 1024ull * 1024ull)
#define VKD3D_MEMORY_CHUNK_SIZE (16ull * 1024ull * 1024ull)
#define VKD3D_MEMORY_LARGE_CHUNK_SIZE (32ull * 1024ull * 1024ull)

#define D3D12_HEAP_TYPE_DEFAULT 1
#define D3D12_HEAP_TYPE_UPLOAD 2
#define D3D12_HEAP_TYPE_READBACK 3
#define D3D12_HEAP_TYPE_CUSTOM 4

#define D3D12_HEAP_FLAG_NONE 0u
#define D3D12_HEAP_FLAG_DENY_BUFFERS (1u << 2)
#define D3D12_HEAP_FLAG_ALLOW_DISPLAY (1u << 3)
#define D3D12_HEAP_FLAG_ALLOW_SHADER_ATOMICS (1u << 10)
#define D3D12_HEAP_FLAG_CREATE_NOT_RESIDENT (1u << 11)
#define D3D12_HEAP_FLAG_CREATE_NOT_ZEROED (1u << 12)

#define D3D12_RESOURCE_HEAP_TIER_2 2
#define D3D12_RESIDENCY_PRIORITY_NORMAL 0x78000000u

#define VKD3D_ALLOCATION_FLAG_GLOBAL_BUFFER (1u << 0)
#define VKD3D_ALLOCATION_FLAG_NO_FALLBACK (1u << 1)
#define VKD3D_ALLOCATION_FLAG_SYNTHETIC_GPU_ADDRESS (1u << 2)

typedef int32_t HRESULT;
typedef uint32_t D3D12_HEAP_TYPE;
typedef uint32_t D3D12_HEAP_FLAGS;
typedef uint32_t VkMemoryPropertyFlags;
typedef uint64_t VkBufferUsageFlags2KHR;
typedef uint64_t VkDeviceSize;
typedef uint64_t VkDeviceMemory;
typedef uint64_t VkBuffer;
typedef uint64_t VkDeviceAddress;

typedef struct D3D12_HEAP_PROPERTIES
{
    D3D12_HEAP_TYPE Type;
} D3D12_HEAP_PROPERTIES;

typedef struct VkMemoryRequirements
{
    VkDeviceSize size;
    VkDeviceSize alignment;
    uint32_t memoryTypeBits;
} VkMemoryRequirements;

struct vkd3d_cookie
{
    uint32_t index;
};

struct vkd3d_device_memory_allocation
{
    VkDeviceMemory vk_memory;
    uint32_t vk_memory_type;
};

struct vkd3d_memory_chunk;

struct vkd3d_memory_allocation
{
    struct
    {
        struct vkd3d_cookie cookie;
        VkBuffer vk_buffer;
        VkDeviceAddress va;
        VkDeviceSize size;
    } resource;

    struct vkd3d_device_memory_allocation device_allocation;
    VkDeviceSize offset;
    void *cpu_address;
    D3D12_HEAP_TYPE heap_type;
    uint32_t flags;
    VkBufferUsageFlags2KHR explicit_global_buffer_usage;
    uint64_t clear_semaphore_value;
    uint32_t realignment_offset;
    struct vkd3d_memory_chunk *chunk;
};

struct vkd3d_memory_free_range
{
    VkDeviceSize offset;
    VkDeviceSize length;
};

struct vkd3d_memory_chunk
{
    struct vkd3d_memory_allocation allocation;
    struct vkd3d_memory_free_range *free_ranges;
    size_t free_ranges_size;
    size_t free_ranges_count;
    VkDeviceSize dirty_high_water;
};

struct vkd3d_allocate_memory_info
{
    VkMemoryRequirements memory_requirements;
    D3D12_HEAP_PROPERTIES heap_properties;
    D3D12_HEAP_FLAGS heap_flags;
    uint32_t flags;
    VkMemoryPropertyFlags optional_memory_properties;
    float vk_memory_priority;
    VkBufferUsageFlags2KHR explicit_global_buffer_usage;
};

struct vkd3d_memory_allocator
{
    struct vkd3d_memory_chunk **chunks;
    size_t chunks_size;
    size_t chunks_count;
};

struct d3d12_device
{
    struct
    {
        struct
        {
            uint32_t ResourceHeapTier;
        } options;
    } d3d12_caps;
};

static inline uint64_t align64(uint64_t addr, uint64_t alignment)
{
    assert(alignment > 0 && (alignment & (alignment - 1)) == 0);
    return (addr + (alignment - 1)) & ~(alignment - 1);
}

static inline void *vkd3d_malloc(size_t size)
{
    return malloc(size);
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

static inline void *void_ptr_offset(void *ptr, ptrdiff_t offset)
{
    return (uint8_t *)ptr + offset;
}

static inline void vkd3d_memory_allocation_slice(struct vkd3d_memory_allocation *dst,
        const struct vkd3d_memory_allocation *src, VkDeviceSize offset, VkDeviceSize size)
{
    offset += src->realignment_offset;
    *dst = *src;
    dst->realignment_offset = 0;
    dst->offset += offset;
    dst->resource.size = size;
    dst->resource.va += offset;

    if (dst->cpu_address)
        dst->cpu_address = void_ptr_offset(dst->cpu_address, offset);
}

static inline D3D12_HEAP_TYPE vkd3d_normalize_heap_type(const D3D12_HEAP_PROPERTIES *props)
{
    return props->Type;
}

static inline float vkd3d_convert_to_vk_prio(uint32_t prio)
{
    (void)prio;
    return 0.5f;
}

static inline void vkd3d_set_vk_object_name(struct d3d12_device *device, uint64_t handle,
        int type, const char *name)
{
    (void)device;
    (void)handle;
    (void)type;
    (void)name;
}

/* Mock chunk backing allocation recorder */
struct mock_alloc_record
{
    uint32_t chunk_alloc_count;
    D3D12_HEAP_FLAGS last_chunk_heap_flags;
    VkDeviceSize last_chunk_size;
    uint32_t next_memory_type;
};

static struct mock_alloc_record g_mock;

static HRESULT vkd3d_memory_allocation_init(struct vkd3d_memory_allocation *allocation,
        struct d3d12_device *device, struct vkd3d_memory_allocator *allocator,
        const struct vkd3d_allocate_memory_info *info)
{
    (void)device;
    (void)allocator;
    memset(allocation, 0, sizeof(*allocation));
    g_mock.chunk_alloc_count++;
    g_mock.last_chunk_heap_flags = info->heap_flags;
    g_mock.last_chunk_size = info->memory_requirements.size;

    allocation->resource.size = info->memory_requirements.size;
    allocation->resource.va = 0x100000000ull * g_mock.chunk_alloc_count;
    allocation->resource.vk_buffer = (VkBuffer)g_mock.chunk_alloc_count;
    allocation->device_allocation.vk_memory = (VkDeviceMemory)g_mock.chunk_alloc_count;
    allocation->device_allocation.vk_memory_type = g_mock.next_memory_type;
    allocation->heap_type = vkd3d_normalize_heap_type(&info->heap_properties);
    allocation->flags = info->flags;
    allocation->explicit_global_buffer_usage = info->explicit_global_buffer_usage;
    return S_OK;
}

#include "functions.h"

static void cleanup_allocator(struct vkd3d_memory_allocator *alloc)
{
    size_t i;
    for (i = 0; i < alloc->chunks_count; i++)
    {
        vkd3d_free(alloc->chunks[i]->free_ranges);
        vkd3d_free(alloc->chunks[i]);
    }
    vkd3d_free(alloc->chunks);
    memset(alloc, 0, sizeof(*alloc));
}

/* Test 1: Zero-initialized chunk virgin tail, alignment gaps, transient reuse,
 * exhaustion fallback without extra chunk, and CREATE_NOT_ZEROED safety. */
static void test_zero_init_chunk_lifecycle(void)
{
    struct d3d12_device dev = { .d3d12_caps.options.ResourceHeapTier = D3D12_RESOURCE_HEAP_TIER_2 };
    struct vkd3d_memory_allocator alloc;
    D3D12_HEAP_PROPERTIES default_heap = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    VkMemoryRequirements req;
    struct vkd3d_memory_allocation pinned, a, b, gap_alloc, not_zeroed, fallback;
    bool is_zeroed = false;
    uint32_t i;

    memset(&alloc, 0, sizeof(alloc));
    memset(&g_mock, 0, sizeof(g_mock));

    /* First zeroed suballocation creates a zero-initialized 16 MiB chunk
     * (CREATE_NOT_ZEROED omitted) and starts at offset 0 with is_zeroed == true. */
    req.size = 64u * 1024u;
    req.alignment = 64u * 1024u;
    req.memoryTypeBits = 1u;
    assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
            &default_heap, D3D12_HEAP_FLAG_NONE, 0, false, true, &pinned, &is_zeroed)));
    assert(g_mock.chunk_alloc_count == 1);
    assert((g_mock.last_chunk_heap_flags & D3D12_HEAP_FLAG_CREATE_NOT_ZEROED) == 0);
    assert(is_zeroed);
    assert(pinned.offset == 0);
    assert(alloc.chunks[0]->dirty_high_water == 64u * 1024u);

    /* Alignment gap test: 128 KiB aligned alloc at [128 KiB, 256 KiB) leaves
     * [64 KiB, 128 KiB) as an alignment gap below dirty_high_water (256 KiB). */
    req.size = 128u * 1024u;
    req.alignment = 128u * 1024u;
    assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
            &default_heap, D3D12_HEAP_FLAG_NONE, 0, false, true, &a, &is_zeroed)));
    assert(is_zeroed);
    assert(a.offset == 128u * 1024u);
    assert(alloc.chunks[0]->dirty_high_water == 256u * 1024u);

    /* Transient allocate+free loop: Pass 1 walks cleanly through the virgin tail
     * with is_zeroed == true and coalesces the dirty range back cleanly on free. */
    req.size = 64u * 1024u;
    req.alignment = 64u * 1024u;
    for (i = 0; i < 16; i++)
    {
        assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
                &default_heap, D3D12_HEAP_FLAG_NONE, 0, false, true, &b, &is_zeroed)));
        assert(is_zeroed);
        assert(b.offset == (256u + i * 64u) * 1024u);
        assert(alloc.chunks[0]->dirty_high_water == (320u + i * 64u) * 1024u);
        vkd3d_memory_chunk_free_range(b.chunk, &b);
    }
    assert(g_mock.chunk_alloc_count == 1);
    /* Only 2 free ranges: [64 KiB, 128 KiB) and [256 KiB, 16 MiB) — zero fragmentation! */
    assert(alloc.chunks[0]->free_ranges_count == 2);

    /* CREATE_NOT_ZEROED allocation (prefer_zeroed_chunk == false):
     * Exact-fit 64 KiB takes the [64 KiB, 128 KiB) gap, preserving the virgin tail! */
    assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
            &default_heap, D3D12_HEAP_FLAG_CREATE_NOT_ZEROED, 0, false, false, &not_zeroed, &is_zeroed)));
    assert(not_zeroed.offset == 64u * 1024u);
    assert(!is_zeroed);
    assert(alloc.chunks[0]->dirty_high_water == (256u + 16u * 64u) * 1024u);
    vkd3d_memory_chunk_free_range(not_zeroed.chunk, &not_zeroed);

    /* Exhaust the entire virgin tail in one chunk, verifying dirty_high_water == 16 MiB. */
    req.size = VKD3D_MEMORY_CHUNK_SIZE - alloc.chunks[0]->dirty_high_water;
    req.alignment = 64u * 1024u;
    assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
            &default_heap, D3D12_HEAP_FLAG_NONE, 0, false, true, &b, &is_zeroed)));
    assert(is_zeroed);
    assert(alloc.chunks[0]->dirty_high_water == VKD3D_MEMORY_CHUNK_SIZE);

    /* Now virgin tail is exhausted: next zeroed allocation MUST reuse the existing
     * dirty range (NOT allocate a second chunk!) and report is_zeroed == false. */
    req.size = 64u * 1024u;
    req.alignment = 64u * 1024u;
    assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
            &default_heap, D3D12_HEAP_FLAG_NONE, 0, false, true, &gap_alloc, &is_zeroed)));
    assert(g_mock.chunk_alloc_count == 1);
    assert(!is_zeroed);
    assert(gap_alloc.offset == 64u * 1024u);

    /* Straddling dirty/virgin boundary on a second chunk:
     * Force a second chunk by filling chunk 0's remaining free range. */
    req.size = 1024u * 1024u;
    req.alignment = 64u * 1024u;
    assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
            &default_heap, D3D12_HEAP_FLAG_NONE, 0, false, true, &fallback, &is_zeroed)));
    assert(g_mock.chunk_alloc_count == 1);
    assert(!is_zeroed);
    assert(fallback.offset == 256u * 1024u);

    vkd3d_memory_chunk_free_range(fallback.chunk, &fallback);
    vkd3d_memory_chunk_free_range(gap_alloc.chunk, &gap_alloc);
    vkd3d_memory_chunk_free_range(b.chunk, &b);
    vkd3d_memory_chunk_free_range(a.chunk, &a);
    vkd3d_memory_chunk_free_range(pinned.chunk, &pinned);
    assert(vkd3d_memory_chunk_is_free(alloc.chunks[0]));

    cleanup_allocator(&alloc);
}

/* Test 2: CREATE_NOT_ZEROED advances dirty_high_water unconditionally and creates
 * non-zeroed chunks (dirty_high_water == size) so future zeroed allocs always clear. */
static void test_not_zeroed_chunk_and_watermark_safety(void)
{
    struct d3d12_device dev = { .d3d12_caps.options.ResourceHeapTier = D3D12_RESOURCE_HEAP_TIER_2 };
    struct vkd3d_memory_allocator alloc;
    D3D12_HEAP_PROPERTIES default_heap = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    VkMemoryRequirements req;
    struct vkd3d_memory_allocation a, b, c;
    bool is_zeroed = true;

    memset(&alloc, 0, sizeof(alloc));
    memset(&g_mock, 0, sizeof(g_mock));

    /* First allocation has prefer_zeroed_chunk == false -> chunk is created WITH
     * D3D12_HEAP_FLAG_CREATE_NOT_ZEROED and dirty_high_water == chunk size! */
    req.size = 64u * 1024u;
    req.alignment = 64u * 1024u;
    req.memoryTypeBits = 1u;
    assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
            &default_heap, D3D12_HEAP_FLAG_CREATE_NOT_ZEROED, 0, false, false, &a, &is_zeroed)));
    assert(g_mock.chunk_alloc_count == 1);
    assert((g_mock.last_chunk_heap_flags & D3D12_HEAP_FLAG_CREATE_NOT_ZEROED) != 0);
    assert(!is_zeroed);
    assert(alloc.chunks[0]->dirty_high_water == VKD3D_MEMORY_CHUNK_SIZE);

    /* Subsequent zeroed allocation in that non-zeroed chunk MUST report is_zeroed == false! */
    assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
            &default_heap, D3D12_HEAP_FLAG_NONE, 0, false, true, &b, &is_zeroed)));
    assert(g_mock.chunk_alloc_count == 1);
    assert(!is_zeroed);

    cleanup_allocator(&alloc);

    /* Second sub-test: Zeroed chunk where a CREATE_NOT_ZEROED allocation carves
     * into the virgin region, then frees it -> a subsequent zeroed alloc MUST NOT
     * consider that freed range zeroed! */
    memset(&g_mock, 0, sizeof(g_mock));
    req.size = 64u * 1024u;
    req.alignment = 64u * 1024u;
    assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
            &default_heap, D3D12_HEAP_FLAG_NONE, 0, false, true, &a, &is_zeroed)));
    assert(is_zeroed);
    assert(alloc.chunks[0]->dirty_high_water == 64u * 1024u);

    /* CREATE_NOT_ZEROED takes [64 KiB, 192 KiB) -> MUST advance dirty_high_water to 192 KiB! */
    req.size = 128u * 1024u;
    assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
            &default_heap, D3D12_HEAP_FLAG_CREATE_NOT_ZEROED, 0, false, false, &b, &is_zeroed)));
    assert(b.offset == 64u * 1024u);
    assert(alloc.chunks[0]->dirty_high_water == 192u * 1024u);
    vkd3d_memory_chunk_free_range(b.chunk, &b);

    /* Force Pass 2 via ALLOC_ANY on [64 KiB, 16 MiB) (straddling dirty_high_water=192 KiB):
     * Must report is_zeroed == false and advance dirty_high_water! */
    req.size = 256u * 1024u;
    assert(SUCCEEDED(vkd3d_memory_chunk_allocate_range(alloc.chunks[0], &req,
            VKD3D_MEMORY_CHUNK_ALLOC_ANY, &c, &is_zeroed)));
    assert(c.offset == 64u * 1024u);
    assert(!is_zeroed);
    assert(alloc.chunks[0]->dirty_high_water == 320u * 1024u);

    cleanup_allocator(&alloc);
}

/* Test 3: Multi-chunk Pass 1 selects a compatible chunk with virgin space over
 * an earlier chunk whose dirty_high_water is already exhausted. */
static void test_multi_chunk_virgin_preference(void)
{
    struct d3d12_device dev = { .d3d12_caps.options.ResourceHeapTier = D3D12_RESOURCE_HEAP_TIER_2 };
    struct vkd3d_memory_allocator alloc;
    D3D12_HEAP_PROPERTIES default_heap = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    VkMemoryRequirements req;
    struct vkd3d_memory_allocation c0[16], c1_a, c1_b;
    bool is_zeroed = false;
    uint32_t i;

    memset(&alloc, 0, sizeof(alloc));
    memset(&g_mock, 0, sizeof(g_mock));

    /* Fill chunk 0 (16 MiB) completely with sixteen 1 MiB allocations
     * (exhausting dirty_high_water == 16 MiB). */
    req.size = 1024u * 1024u;
    req.alignment = 64u * 1024u;
    req.memoryTypeBits = 1u;
    for (i = 0; i < 16; i++)
    {
        assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
                &default_heap, D3D12_HEAP_FLAG_NONE, 0, false, true, &c0[i], &is_zeroed)));
        assert(is_zeroed);
    }
    assert(g_mock.chunk_alloc_count == 1);
    assert(alloc.chunks[0]->allocation.resource.size == VKD3D_MEMORY_CHUNK_SIZE);
    assert(alloc.chunks[0]->dirty_high_water == VKD3D_MEMORY_CHUNK_SIZE);

    /* Allocate a 1 MiB zeroed slice -> creates chunk 1 (zeroed, 15 MiB virgin remaining). */
    assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
            &default_heap, D3D12_HEAP_FLAG_NONE, 0, false, true, &c1_a, &is_zeroed)));
    assert(g_mock.chunk_alloc_count == 2);
    assert(is_zeroed);
    assert(c1_a.chunk == alloc.chunks[1]);

    /* Free half of chunk 0 so chunk 0 now has 8 MiB of DIRTY free space ahead of chunk 1. */
    for (i = 8; i < 16; i++)
        vkd3d_memory_chunk_free_range(c0[i].chunk, &c0[i]);
    assert(alloc.chunks[0]->dirty_high_water == VKD3D_MEMORY_CHUNK_SIZE);

    /* Next zeroed allocation MUST prefer chunk 1's virgin tail (is_zeroed == true)
     * rather than chunk 0's dirty free range! */
    req.size = 512u * 1024u;
    assert(SUCCEEDED(vkd3d_memory_allocator_try_suballocate_memory(&alloc, &dev, &req, 1u, 0,
            &default_heap, D3D12_HEAP_FLAG_NONE, 0, false, true, &c1_b, &is_zeroed)));
    assert(g_mock.chunk_alloc_count == 2);
    assert(is_zeroed);
    assert(c1_b.chunk == alloc.chunks[1]);
    assert(c1_b.offset == 1024u * 1024u);

    cleanup_allocator(&alloc);
}

int main(void)
{
    test_zero_init_chunk_lifecycle();
    test_not_zeroed_chunk_and_watermark_safety();
    test_multi_chunk_virgin_preference();
    printf("PASS: zero-initialized chunk suballocation and virgin watermark tracking\n");
    return 0;
}
