#define _GNU_SOURCE
#include <assert.h>
#include <pthread.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FORCEINLINE static inline __attribute__((always_inline))
#define VKD3D_EXPECT_TRUE(x) __builtin_expect(!!(x), 1)
#define VKD3D_EXPECT_FALSE(x) __builtin_expect(!!(x), 0)
#define STDMETHODCALLTYPE
#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
#define min(a, b) ((a) < (b) ? (a) : (b))

#define TRACE(...) do { } while (0)
#define WARN(...) do { } while (0)
#define FIXME(...) do { } while (0)
#define ERR(...) do { fprintf(stderr, __VA_ARGS__); } while (0)

#define vkd3d_malloc malloc
#define vkd3d_free free

#include "copy_utils.h"

typedef uint32_t UINT;
typedef uint64_t UINT64;
typedef int32_t HRESULT;
#define S_OK ((HRESULT)0)
#define E_OUTOFMEMORY ((HRESULT)0x8007000e)

typedef uint64_t VkDeviceAddress;
typedef uint64_t VkDeviceSize;
typedef uint64_t VkBuffer;
typedef VkDeviceAddress D3D12_GPU_VIRTUAL_ADDRESS;

typedef struct { size_t ptr; } D3D12_CPU_DESCRIPTOR_HANDLE;

#define D3D12_MAX_ROOT_COST 64
#define VKD3D_MAX_DESCRIPTOR_SIZE 256u
#define VKD3D_SYNTHETIC_VA_BASE (UINT64_C(1) << 47)
#define VKD3D_SCRATCH_POOL_KIND_COUNT 2
#define VKD3D_MAX_SCRATCH_BUFFER_COUNT 32

typedef enum
{
    VK_DESCRIPTOR_TYPE_SAMPLER = 0,
    VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE = 2,
    VK_DESCRIPTOR_TYPE_STORAGE_IMAGE = 3,
    VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER = 4,
    VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER = 5,
    VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER = 6,
    VK_DESCRIPTOR_TYPE_STORAGE_BUFFER = 7,
} VkDescriptorType;

enum vkd3d_bindless_flags
{
    VKD3D_BINDLESS_MUTABLE_TYPE_SPLIT_RAW_TYPED = (1u << 0),
    VKD3D_SSBO_OFFSET_BUFFER                    = (1u << 1),
    VKD3D_TYPED_OFFSET_BUFFER                   = (1u << 2),
    VKD3D_BINDLESS_MUTABLE_EMBEDDED             = (1u << 3),
    VKD3D_BINDLESS_MUTABLE_TYPE_RAW_SSBO        = (1u << 4),
};

enum vkd3d_bindless_state_info_index
{
    VKD3D_BINDLESS_STATE_INFO_INDEX_SAMPLER = 0,
    VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_TYPED = 1,
    VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_RAW = 2,
};

enum vkd3d_scratch_pool_kind
{
    VKD3D_SCRATCH_POOL_KIND_UPLOAD = 0,
    VKD3D_SCRATCH_POOL_KIND_INDIRECT = 1,
};

static inline unsigned int vkd3d_bitmask_iter64(uint64_t *mask)
{
    unsigned int i = (unsigned int)__builtin_ctzll(*mask);
    *mask &= *mask - 1;
    return i;
}

#include "vkd3d_spinlock.h"

struct vkd3d_bindless_set_info
{
    size_t host_mapping_descriptor_size;
};

struct vkd3d_bindless_state
{
    uint32_t flags;
    struct
    {
        struct vkd3d_bindless_set_info set_info[4];
        _Alignas(16) uint8_t null_descriptor_payloads[6][VKD3D_MAX_DESCRIPTOR_SIZE];
    } legacy;
};

static inline uint8_t *vkd3d_bindless_state_get_null_descriptor_payload(
        struct vkd3d_bindless_state *bindless_state, VkDescriptorType type)
{
    int index = (int)type;
    assert(index >= 2 && index < 8);
    return bindless_state->legacy.null_descriptor_payloads[index - 2];
}

struct d3d12_desc_split_types
{
    uint32_t set_info_mask;
    uint32_t tag;
};

struct vkd3d_descriptor_metadata_view
{
    uint64_t a;
    uint64_t b;
};

struct d3d12_descriptor_heap
{
    void *fast_pointer_bank[3];
    struct d3d12_desc_split_types *types;
    struct vkd3d_descriptor_metadata_view *views;
    uint32_t count;
};

struct d3d12_desc_split
{
    struct d3d12_descriptor_heap *heap;
    struct d3d12_desc_split_types *types;
    struct vkd3d_descriptor_metadata_view *view;
    uint32_t offset;
};

/* Pack (heap_idx << 32) | offset into CPU descriptor handle ptr for test decode. */
static struct d3d12_descriptor_heap *g_heaps[8];

static inline D3D12_CPU_DESCRIPTOR_HANDLE make_handle(uint32_t heap_idx, uint32_t offset)
{
    D3D12_CPU_DESCRIPTOR_HANDLE h;
    h.ptr = ((size_t)heap_idx << 32) | offset;
    return h;
}

static inline struct d3d12_desc_split d3d12_desc_decode_va(size_t ptr)
{
    struct d3d12_desc_split s;
    uint32_t heap_idx = (uint32_t)(ptr >> 32);
    uint32_t offset = (uint32_t)(ptr & 0xffffffffu);
    s.heap = g_heaps[heap_idx];
    s.offset = offset;
    s.types = &s.heap->types[offset];
    s.view = &s.heap->views[offset];
    return s;
}

struct vkd3d_unique_resource
{
    VkDeviceAddress va;
    VkDeviceSize size;
    VkBuffer vk_buffer;
    struct { uint32_t index; } cookie;
};

struct vkd3d_va_block_entry
{
    VkDeviceAddress va;
    struct vkd3d_unique_resource *resource;
};

struct vkd3d_va_block
{
    struct vkd3d_va_block_entry l;
    struct vkd3d_va_block_entry r;
};

struct vkd3d_va_map
{
    pthread_mutex_t mutex;
    spinlock_t small_entries_lock;
    uint32_t small_entries_count_atomic;
    struct vkd3d_va_block block;
    struct vkd3d_unique_resource *small_entries[4];
    size_t small_entries_count;
};

static unsigned int g_small_entry_lookups;

static struct vkd3d_va_block *vkd3d_va_map_find_block(struct vkd3d_va_map *va_map, VkDeviceAddress va)
{
    if (va >= 0x100000ull && va < 0x200000ull)
        return &va_map->block;
    return NULL;
}

static struct vkd3d_unique_resource *vkd3d_va_map_find_small_entry(struct vkd3d_va_map *va_map,
        VkDeviceAddress va, size_t *index)
{
    size_t i;
    (void)index;
    g_small_entry_lookups++;
    for (i = 0; i < va_map->small_entries_count; ++i)
    {
        struct vkd3d_unique_resource *r = va_map->small_entries[i];
        if (va >= r->va && va - r->va < r->size)
            return r;
    }
    return NULL;
}

struct vkd3d_scratch_buffer
{
    struct
    {
        struct { uint32_t vk_memory_type; } device_allocation;
        struct { VkDeviceSize size; } resource;
        uint64_t id;
    } allocation;
    VkDeviceSize offset;
};

struct d3d12_device_scratch_pool
{
    spinlock_t lock;
    struct vkd3d_scratch_buffer scratch_buffers[VKD3D_MAX_SCRATCH_BUFFER_COUNT];
    size_t scratch_buffer_count;
    size_t scratch_buffer_size;
    size_t high_water_mark;
    VkDeviceSize block_size;
};

struct d3d12_device
{
    struct vkd3d_bindless_state bindless_state;
    bool uses_descriptor_buffers;
    bool removed;
    struct { struct vkd3d_va_map va_map; } memory_allocator;
    struct d3d12_device_scratch_pool scratch_pools[VKD3D_SCRATCH_POOL_KIND_COUNT];
};

static inline bool d3d12_device_uses_descriptor_buffers(const struct d3d12_device *device)
{
    return device->uses_descriptor_buffers;
}

static inline bool d3d12_device_removed_unblocks_fences(const struct d3d12_device *device)
{
    return __atomic_load_n(&device->removed, __ATOMIC_ACQUIRE);
}

static uint64_t g_scratch_created;
static uint64_t g_scratch_destroyed;

static HRESULT d3d12_device_create_scratch_buffer(struct d3d12_device *device,
        enum vkd3d_scratch_pool_kind kind, VkDeviceSize size, uint32_t memory_types,
        struct vkd3d_scratch_buffer *scratch)
{
    (void)device;
    (void)kind;
    memset(scratch, 0, sizeof(*scratch));
    scratch->allocation.device_allocation.vk_memory_type = (uint32_t)__builtin_ctz(memory_types);
    scratch->allocation.resource.size = size;
    scratch->allocation.id = __atomic_add_fetch(&g_scratch_created, 1u, __ATOMIC_RELAXED);
    scratch->offset = 0;
    return S_OK;
}

static void d3d12_device_destroy_scratch_buffer(struct d3d12_device *device,
        const struct vkd3d_scratch_buffer *scratch)
{
    (void)device;
    (void)scratch;
    __atomic_add_fetch(&g_scratch_destroyed, 1u, __ATOMIC_RELAXED);
}

struct d3d12_root_signature
{
    uint64_t root_descriptor_raw_va_mask;
};

struct vkd3d_root_descriptor_info
{
    uint32_t vk_descriptor_type;
    union
    {
        VkDeviceAddress va;
        uint64_t pad[4];
    } info;
};

union vkd3d_root_parameter_data
{
    uint32_t root_constants[D3D12_MAX_ROOT_COST];
    VkDeviceAddress root_descriptor_vas[D3D12_MAX_ROOT_COST / 2];
};

struct vkd3d_pipeline_bindings
{
    const struct d3d12_root_signature *root_signature;
    uint64_t static_sampler_set;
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

struct d3d12_command_list
{
    struct d3d12_device *device;
};

struct d3d12_fence
{
    struct d3d12_device *device;
    uint64_t virtual_value;
    pthread_mutex_t mutex;
};

typedef struct d3d12_fence d3d12_fence_iface;

static inline struct d3d12_fence *impl_from_ID3D12Fence1(d3d12_fence_iface *iface)
{
    return iface;
}

struct d3d12_command_queue_submission
{
    uint32_t type;
    uint64_t seq;
};

struct d3d12_command_queue
{
    pthread_mutex_t queue_lock;
    pthread_cond_t queue_cond;
    struct d3d12_command_queue_submission *submissions;
    size_t submissions_head;
    size_t submissions_count;
    size_t submissions_size;
    bool submission_worker_waiting;
    uint32_t inflight_submissions;
};

#include "extracted_fastpaths.h"

/* ---------------- Test 1: copy_utils.h bit-exact parity ---------------- */
static void test_copy_utils_parity(void)
{
    _Alignas(64) uint8_t src[4096];
    _Alignas(64) uint8_t dst[4096];
    size_t sizes[] = { 16, 32, 48, 64, 80, 96, 112, 128, 144, 192, 256, 512, 1024, 4096 };
    size_t i, s;

    for (i = 0; i < sizeof(src); ++i)
        src[i] = (uint8_t)((i * 73u + 19u) & 0xffu);

    memset(dst, 0xaa, sizeof(dst));
    vkd3d_memcpy_aligned_16_cached(dst, src);
    assert(memcmp(dst, src, 16) == 0 && dst[16] == 0xaa);

    memset(dst, 0xaa, sizeof(dst));
    vkd3d_memcpy_aligned_32_cached(dst, src);
    assert(memcmp(dst, src, 32) == 0 && dst[32] == 0xaa);

    memset(dst, 0xaa, sizeof(dst));
    vkd3d_memcpy_aligned_64_cached(dst, src);
    assert(memcmp(dst, src, 64) == 0 && dst[64] == 0xaa);

    memset(dst, 0xaa, sizeof(dst));
    vkd3d_memcpy_aligned_128_cached(dst, src);
    assert(memcmp(dst, src, 128) == 0 && dst[128] == 0xaa);

    memset(dst, 0xaa, sizeof(dst));
    vkd3d_memcpy_aligned_128_non_temporal(dst, src);
    vkd3d_memcpy_non_temporal_barrier();
    assert(memcmp(dst, src, 128) == 0 && dst[128] == 0xaa);

    for (s = 0; s < ARRAY_SIZE(sizes); ++s)
    {
        size_t sz = sizes[s];
        memset(dst, 0x55, sizeof(dst));
        vkd3d_memcpy_aligned_cached(dst, src, sz);
        assert(memcmp(dst, src, sz) == 0);
        if (sz < sizeof(dst))
            assert(dst[sz] == 0x55);

        memset(dst, 0x33, sizeof(dst));
        vkd3d_memcpy_aligned_non_temporal(dst, src, sz);
        vkd3d_memcpy_non_temporal_barrier();
        assert(memcmp(dst, src, sz) == 0);
        if (sz < sizeof(dst))
            assert(dst[sz] == 0x33);
    }
}

/* ---------------- Test 2: Borealis 128/16 & 128/32 CopyDescriptors + Gather ---------------- */
static void setup_split_heap(struct d3d12_descriptor_heap *h, uint32_t count, size_t raw_stride, uint8_t seed)
{
    uint32_t i;
    uint8_t *typed = aligned_alloc(64, (size_t)count * 128);
    uint8_t *raw = aligned_alloc(64, (size_t)count * raw_stride);
    VkDeviceAddress *vas = calloc(count, sizeof(*vas));
    assert(typed && raw && vas);

    h->fast_pointer_bank[0] = typed;
    h->fast_pointer_bank[1] = raw;
    h->fast_pointer_bank[2] = vas;
    h->types = calloc(count, sizeof(*h->types));
    h->views = calloc(count, sizeof(*h->views));
    h->count = count;

    for (i = 0; i < count; ++i)
    {
        memset(typed + (size_t)i * 128, (int)((seed + i * 3u) & 0xffu), 128);
        memset(raw + (size_t)i * raw_stride, (int)((seed + 0x80u + i * 5u) & 0xffu), raw_stride);
        vas[i] = ((uint64_t)seed << 40) | (i * 0x100ull);
        /* Exercise all 4 set_info_mask combinations: typed-only, raw-only, both, RTAS(0). */
        switch (i & 3u)
        {
            case 0: h->types[i].set_info_mask = (1u << VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_TYPED); break;
            case 1: h->types[i].set_info_mask = (1u << VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_RAW); break;
            case 2: h->types[i].set_info_mask = (1u << VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_TYPED) |
                            (1u << VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_RAW); break;
            case 3: h->types[i].set_info_mask = 0; break;
        }
        h->types[i].tag = seed * 1000u + i;
        h->views[i].a = ((uint64_t)seed << 32) | i;
        h->views[i].b = ~h->views[i].a;
    }
}

static void free_split_heap(struct d3d12_descriptor_heap *h)
{
    free(h->fast_pointer_bank[0]);
    free(h->fast_pointer_bank[1]);
    free(h->fast_pointer_bank[2]);
    free(h->types);
    free(h->views);
}

static void test_split_descriptors_for_stride(size_t raw_stride)
{
    struct d3d12_device dev;
    struct d3d12_descriptor_heap src0, src1, dst_fast, dst_ref;
    D3D12_CPU_DESCRIPTOR_HANDLE gather_srcs[16];
    uint32_t i;

    memset(&dev, 0, sizeof(dev));
    dev.uses_descriptor_buffers = true;
    dev.bindless_state.flags = VKD3D_BINDLESS_MUTABLE_TYPE_SPLIT_RAW_TYPED;
    dev.bindless_state.legacy.set_info[VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_TYPED].host_mapping_descriptor_size = 128;
    dev.bindless_state.legacy.set_info[VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_RAW].host_mapping_descriptor_size = raw_stride;

    assert(d3d12_desc_split_128_raw_stride(&dev) == raw_stride);

    setup_split_heap(&src0, 64, raw_stride, 0x10);
    setup_split_heap(&src1, 64, raw_stride, 0x40);
    setup_split_heap(&dst_fast, 64, raw_stride, 0xcc);
    setup_split_heap(&dst_ref, 64, raw_stride, 0xcc);
    g_heaps[0] = &src0;
    g_heaps[1] = &src1;
    g_heaps[2] = &dst_fast;
    g_heaps[3] = &dst_ref;

    /* 1. Gather across two source heaps into dst_fast[4..19] */
    for (i = 0; i < 16; ++i)
        gather_srcs[i] = make_handle(i & 1u, (i * 3u) % 64u);
    d3d12_desc_gather_split_128(make_handle(2, 4), gather_srcs, 16, raw_stride);

    for (i = 0; i < 16; ++i)
    {
        struct d3d12_descriptor_heap *sh = (i & 1u) ? &src1 : &src0;
        uint32_t so = (i * 3u) % 64u;
        uint32_t doff = 4 + i;
        uint32_t mask = sh->types[so].set_info_mask;
        if (mask & (1u << VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_TYPED))
            assert(memcmp((uint8_t *)dst_fast.fast_pointer_bank[0] + doff * 128,
                    (uint8_t *)sh->fast_pointer_bank[0] + so * 128, 128) == 0);
        else
            assert(memcmp((uint8_t *)dst_fast.fast_pointer_bank[0] + doff * 128,
                    (uint8_t *)dst_ref.fast_pointer_bank[0] + doff * 128, 128) == 0);
        if (mask & (1u << VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_RAW))
            assert(memcmp((uint8_t *)dst_fast.fast_pointer_bank[1] + doff * raw_stride,
                    (uint8_t *)sh->fast_pointer_bank[1] + so * raw_stride, raw_stride) == 0);
        else
            assert(memcmp((uint8_t *)dst_fast.fast_pointer_bank[1] + doff * raw_stride,
                    (uint8_t *)dst_ref.fast_pointer_bank[1] + doff * raw_stride, raw_stride) == 0);
        assert(((VkDeviceAddress *)dst_fast.fast_pointer_bank[2])[doff] ==
                ((VkDeviceAddress *)sh->fast_pointer_bank[2])[so]);
        assert(dst_fast.types[doff].tag == sh->types[so].tag);
        assert(dst_fast.views[doff].a == sh->views[so].a && dst_fast.views[doff].b == sh->views[so].b);
    }

    /* 2. Ragged mixed ranges (including zero-sized ranges, scatter, odd counts like 3 and 5). */
    {
        D3D12_CPU_DESCRIPTOR_HANDLE dst_offs[] = {
            make_handle(2, 22), make_handle(2, 0), make_handle(2, 25), make_handle(2, 32), make_handle(2, 40)
        };
        UINT dst_sizes[] = { 3, 0, 5, 1, 7 }; /* total = 16 */
        D3D12_CPU_DESCRIPTOR_HANDLE src_offs[] = {
            make_handle(0, 1), make_handle(1, 0), make_handle(1, 10), make_handle(0, 20), make_handle(1, 30)
        };
        UINT src_sizes[] = { 1, 0, 6, 4, 5 }; /* total = 16 */

        assert(d3d12_desc_copy_descriptors_split_128(&dev,
                ARRAY_SIZE(dst_offs), dst_offs, dst_sizes,
                ARRAY_SIZE(src_offs), src_offs, src_sizes));

        /* Reference simulation */
        unsigned int dr = 0, di = 0, sr = 0, si = 0;
        while (dr < ARRAY_SIZE(dst_offs) && sr < ARRAY_SIZE(src_offs))
        {
            if (!dst_sizes[dr]) { ++dr; continue; }
            if (!src_sizes[sr]) { ++sr; continue; }
            unsigned int cc = min(dst_sizes[dr] - di, src_sizes[sr] - si);
            struct d3d12_desc_split ds = d3d12_desc_decode_va(dst_offs[dr].ptr);
            struct d3d12_desc_split ss = d3d12_desc_decode_va(src_offs[sr].ptr);
            uint32_t rmask = 0;
            unsigned int k;
            for (k = 0; k < cc; ++k)
                rmask |= ss.types[si + k].set_info_mask;
            if (rmask & (1u << VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_TYPED))
                memcpy((uint8_t *)dst_ref.fast_pointer_bank[0] + (ds.offset + di) * 128,
                        (uint8_t *)ss.heap->fast_pointer_bank[0] + (ss.offset + si) * 128, cc * 128);
            if (rmask & (1u << VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_RAW))
                memcpy((uint8_t *)dst_ref.fast_pointer_bank[1] + (ds.offset + di) * raw_stride,
                        (uint8_t *)ss.heap->fast_pointer_bank[1] + (ss.offset + si) * raw_stride, cc * raw_stride);
            memcpy((VkDeviceAddress *)dst_ref.fast_pointer_bank[2] + ds.offset + di,
                    (VkDeviceAddress *)ss.heap->fast_pointer_bank[2] + ss.offset + si, cc * sizeof(VkDeviceAddress));
            memcpy(&dst_ref.types[ds.offset + di], &ss.types[si], cc * sizeof(*dst_ref.types));
            memcpy(&dst_ref.views[ds.offset + di], &ss.view[si], cc * sizeof(*dst_ref.views));
            di += cc; si += cc;
            if (di >= dst_sizes[dr]) { ++dr; di = 0; }
            if (si >= src_sizes[sr]) { ++sr; si = 0; }
        }

        /* Compare ranges written at [22..46] bit-for-bit! */
        assert(memcmp((uint8_t *)dst_fast.fast_pointer_bank[0] + 22 * 128,
                (uint8_t *)dst_ref.fast_pointer_bank[0] + 22 * 128, 25 * 128) == 0);
        assert(memcmp((uint8_t *)dst_fast.fast_pointer_bank[1] + 22 * raw_stride,
                (uint8_t *)dst_ref.fast_pointer_bank[1] + 22 * raw_stride, 25 * raw_stride) == 0);
        assert(memcmp((VkDeviceAddress *)dst_fast.fast_pointer_bank[2] + 22,
                (VkDeviceAddress *)dst_ref.fast_pointer_bank[2] + 22, 25 * sizeof(VkDeviceAddress)) == 0);
        assert(memcmp(&dst_fast.types[22], &dst_ref.types[22], 25 * sizeof(*dst_fast.types)) == 0);
        assert(memcmp(&dst_fast.views[22], &dst_ref.views[22], 25 * sizeof(*dst_fast.views)) == 0);
    }

    /* Unsupported raw stride (e.g. 24) must return false cleanly. */
    dev.bindless_state.legacy.set_info[VKD3D_BINDLESS_STATE_INFO_INDEX_MUTABLE_SPLIT_RAW].host_mapping_descriptor_size = 24;
    assert(d3d12_desc_split_128_raw_stride(&dev) == 0);
    assert(!d3d12_desc_copy_descriptors_split_128(&dev, 0, NULL, NULL, 0, NULL, NULL));

    free_split_heap(&src0);
    free_split_heap(&src1);
    free_split_heap(&dst_fast);
    free_split_heap(&dst_ref);
}

static void test_sampler_gather_and_cached_null_payload(void)
{
    struct d3d12_device dev;
    struct d3d12_descriptor_heap src, dst;
    D3D12_CPU_DESCRIPTOR_HANDLE srcs[8];
    _Alignas(16) uint8_t out_buf[128];
    size_t strides[2] = { 64, 128 };
    size_t s, i;

    memset(&dev, 0, sizeof(dev));
    dev.uses_descriptor_buffers = true;

    for (s = 0; s < 2; ++s)
    {
        size_t stride = strides[s];
        dev.bindless_state.legacy.set_info[VKD3D_BINDLESS_STATE_INFO_INDEX_SAMPLER].host_mapping_descriptor_size = stride;
        assert(d3d12_desc_sampler_buffer_stride(&dev) == stride);

        memset(&src, 0, sizeof(src));
        memset(&dst, 0, sizeof(dst));
        src.fast_pointer_bank[0] = aligned_alloc(64, 16 * stride);
        dst.fast_pointer_bank[0] = aligned_alloc(64, 16 * stride);
        src.types = calloc(16, sizeof(*src.types));
        dst.types = calloc(16, sizeof(*dst.types));
        src.views = calloc(16, sizeof(*src.views));
        dst.views = calloc(16, sizeof(*dst.views));
        memset(dst.fast_pointer_bank[0], 0xee, 16 * stride);

        for (i = 0; i < 16; ++i)
        {
            memset((uint8_t *)src.fast_pointer_bank[0] + i * stride, (int)(0x20 + i), stride);
            src.types[i].set_info_mask = (i & 1u) ? (1u << VKD3D_BINDLESS_STATE_INFO_INDEX_SAMPLER) : 0;
            src.types[i].tag = (uint32_t)(700 + i);
            src.views[i].a = i + 1;
        }

        g_heaps[0] = &src;
        g_heaps[1] = &dst;
        for (i = 0; i < 8; ++i)
            srcs[i] = make_handle(0, (uint32_t)(i * 2 + (i & 1)));
        d3d12_desc_gather_sampler_buffer(make_handle(1, 2), srcs, 8, stride);

        for (i = 0; i < 8; ++i)
        {
            uint32_t so = (uint32_t)(i * 2 + (i & 1));
            uint32_t doff = (uint32_t)(2 + i);
            if (src.types[so].set_info_mask)
                assert(memcmp((uint8_t *)dst.fast_pointer_bank[0] + doff * stride,
                        (uint8_t *)src.fast_pointer_bank[0] + so * stride, stride) == 0);
            else
                assert(((uint8_t *)dst.fast_pointer_bank[0])[doff * stride] == 0xee);
            assert(dst.types[doff].tag == src.types[so].tag);
        }

        free(src.fast_pointer_bank[0]); free(dst.fast_pointer_bank[0]);
        free(src.types); free(dst.types); free(src.views); free(dst.views);
    }

    /* Cached NULL payload write across 16/32/64/128/24 byte sizes (aligned & unaligned dst). */
    memset(vkd3d_bindless_state_get_null_descriptor_payload(&dev.bindless_state,
            VK_DESCRIPTOR_TYPE_STORAGE_BUFFER), 0xa5, 128);
    memset(vkd3d_bindless_state_get_null_descriptor_payload(&dev.bindless_state,
            VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER), 0x5a, 128);
    memset(vkd3d_bindless_state_get_null_descriptor_payload(&dev.bindless_state,
            VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER), 0x3c, 128);

    {
        size_t null_sizes[] = { 16, 24, 32, 64, 128 };
        for (i = 0; i < ARRAY_SIZE(null_sizes); ++i)
        {
            memset(out_buf, 0, sizeof(out_buf));
            d3d12_desc_write_cached_null_payload(&dev, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, null_sizes[i], out_buf);
            for (s = 0; s < null_sizes[i]; ++s)
                assert(out_buf[s] == 0xa5);
        }
        /* Unaligned 16B destination must not fault and must be bit-exact. */
        memset(out_buf, 0, sizeof(out_buf));
        d3d12_desc_write_cached_null_payload(&dev, VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, 16, out_buf + 8);
        for (s = 0; s < 16; ++s)
            assert(out_buf[8 + s] == 0x5a);
    }
}

/* ---------------- Test 3: pipeline_bindings_reset + active_mask safety ---------------- */
static void test_pipeline_bindings_reset_and_va_fetch(void)
{
    struct vkd3d_pipeline_bindings b;
    struct d3d12_root_signature rs;
    union vkd3d_root_parameter_data data;
    unsigned int words;

    /* Poison entire struct including all 64 root_descriptors slots. */
    memset(&b, 0xde, sizeof(b));
    vkd3d_pipeline_bindings_reset(&b);

    assert(b.root_signature == NULL);
    assert(b.static_sampler_set == 0);
    assert(b.dirty_flags == 0);
    assert(b.descriptor_tables[0] == 0 && b.descriptor_tables[63] == 0);
    assert(b.descriptor_table_dirty_mask == 0);
    assert(b.hoisted_descriptor_dirty_tables == 0);
    assert(b.legacy_descriptor_set_dirty_mask == 0);
    assert(b.root_descriptor_dirty_mask == 0);
    assert(b.root_descriptor_active_mask == 0);
    assert(b.root_constants[0] == 0 && b.root_constants[63] == 0);
    assert(b.root_constant_dirty_mask == 0);
    /* Confirm root_descriptors was intentionally NOT zeroed (dead 5.1 KiB memset skipped). */
    assert(b.root_descriptors[0].info.va == UINT64_C(0xdededededededede));

    /* Active mask must prevent poisoned inactive slots from leaking stale VAs. */
    rs.root_descriptor_raw_va_mask = (1ull << 0) | (1ull << 3) | (1ull << 7);
    b.root_signature = &rs;
    b.root_descriptors[3].info.va = UINT64_C(0x0000123400005678);
    b.root_descriptor_active_mask = (1ull << 3);

    memset(&data, 0xff, sizeof(data));
    words = d3d12_command_list_fetch_root_descriptor_vas(&b, &data);
    assert(words == 6);
    assert(data.root_descriptor_vas[0] == 0);
    assert(data.root_descriptor_vas[1] == UINT64_C(0x0000123400005678));
    assert(data.root_descriptor_vas[2] == 0);
}

/* ---------------- Test 4: VA map lock-free small-entries miss guard ---------------- */
struct va_lock_holder_ctx
{
    struct vkd3d_va_map *va_map;
    uint32_t locked;
    uint32_t release;
};

static void *va_lock_holder_thread(void *arg)
{
    struct va_lock_holder_ctx *ctx = arg;
    spinlock_acquire(&ctx->va_map->small_entries_lock);
    __atomic_store_n(&ctx->locked, 1u, __ATOMIC_RELEASE);
    while (!__atomic_load_n(&ctx->release, __ATOMIC_ACQUIRE))
        vkd3d_pause();
    spinlock_release(&ctx->va_map->small_entries_lock);
    return NULL;
}

static void test_va_map_lockfree_small_miss(void)
{
    struct vkd3d_va_map va_map;
    struct vkd3d_unique_resource block_res = { 0x100000ull, 0x8000, 0x1111, { 1 } };
    struct vkd3d_unique_resource small_res = { 0x300000ull, 0x1000, 0x2222, { 2 } };
    struct va_lock_holder_ctx ctx;
    pthread_t holder;

    memset(&va_map, 0, sizeof(va_map));
    pthread_mutex_init(&va_map.mutex, NULL);
    spinlock_init(&va_map.small_entries_lock);
    va_map.block.l.va = 0x108000ull;
    va_map.block.l.resource = &block_res;
    va_map.block.r.va = UINT64_MAX;
    va_map.small_entries_count = 0;
    va_map.small_entries_count_atomic = 0;

    /* Block hit returns resource directly. */
    assert(vkd3d_va_map_deref_mutable(&va_map, 0x101000ull) == &block_res);

    /* Hold va_map.small_entries_lock on another thread; miss with small_entries_count_atomic == 0
     * MUST return NULL lock-free without ever spinning on va_map.small_entries_lock! */
    ctx.va_map = &va_map;
    ctx.locked = 0;
    ctx.release = 0;
    assert(pthread_create(&holder, NULL, va_lock_holder_thread, &ctx) == 0);
    while (!__atomic_load_n(&ctx.locked, __ATOMIC_ACQUIRE))
        vkd3d_pause();

    g_small_entry_lookups = 0;
    assert(vkd3d_va_map_deref_mutable(&va_map, 0x300100ull) == NULL);
    assert(vkd3d_va_map_deref_mutable(&va_map, VKD3D_SYNTHETIC_VA_BASE + 0x100ull) == NULL);
    assert(g_small_entry_lookups == 0);

    __atomic_store_n(&ctx.release, 1u, __ATOMIC_RELEASE);
    pthread_join(holder, NULL);

    /* Once a small entry is inserted and atomic count published, lookup acquires lock and finds it. */
    pthread_mutex_lock(&va_map.mutex);
    va_map.small_entries[0] = &small_res;
    va_map.small_entries_count = 1;
    vkd3d_atomic_uint32_store_explicit(&va_map.small_entries_count_atomic, 1u, vkd3d_memory_order_release);
    pthread_mutex_unlock(&va_map.mutex);

    assert(vkd3d_va_map_deref_mutable(&va_map, 0x300100ull) == &small_res);
    assert(g_small_entry_lookups == 1);

    /* Removing the small entry restores lock-free miss behavior. */
    pthread_mutex_lock(&va_map.mutex);
    va_map.small_entries_count = 0;
    vkd3d_atomic_uint32_store_explicit(&va_map.small_entries_count_atomic, 0u, vkd3d_memory_order_release);
    pthread_mutex_unlock(&va_map.mutex);

    assert(vkd3d_va_map_deref_mutable(&va_map, 0x300100ull) == NULL);
    assert(g_small_entry_lookups == 1);

    pthread_mutex_destroy(&va_map.mutex);
}

/* ---------------- Test 5: Lock-free Fence GetCompletedValue concurrency ---------------- */
struct fence_stress_ctx
{
    struct d3d12_fence *fence;
    uint64_t target;
};

static void *fence_reader_thread(void *arg)
{
    struct fence_stress_ctx *ctx = arg;
    uint64_t prev = 0;
    for (;;)
    {
        uint64_t v = d3d12_fence_GetCompletedValue(ctx->fence);
        assert(v >= prev);
        prev = v;
        if (v >= ctx->target)
            break;
    }
    return NULL;
}

static void test_fence_lockfree_concurrency(void)
{
    struct d3d12_device dev;
    struct d3d12_fence fence;
    struct fence_stress_ctx ctx;
    pthread_t readers[3];
    uint64_t v;
    int i;

    memset(&dev, 0, sizeof(dev));
    memset(&fence, 0, sizeof(fence));
    fence.device = &dev;
    pthread_mutex_init(&fence.mutex, NULL);

    ctx.fence = &fence;
    ctx.target = 50000;
    for (i = 0; i < 3; ++i)
        assert(pthread_create(&readers[i], NULL, fence_reader_thread, &ctx) == 0);

    for (v = 1; v <= ctx.target; ++v)
    {
        pthread_mutex_lock(&fence.mutex);
        vkd3d_atomic_uint64_store_explicit(&fence.virtual_value, v, vkd3d_memory_order_release);
        pthread_mutex_unlock(&fence.mutex);
    }

    for (i = 0; i < 3; ++i)
        pthread_join(readers[i], NULL);

    /* Removed device must return UINT64_MAX lock-free. */
    __atomic_store_n(&dev.removed, true, __ATOMIC_RELEASE);
    assert(d3d12_fence_GetCompletedValue(&fence) == UINT64_MAX);
    pthread_mutex_destroy(&fence.mutex);
}

/* ---------------- Test 6: Submission ring buffer + worker_waiting + wrap/grow ---------------- */
struct ring_consumer_ctx
{
    struct d3d12_command_queue *q;
    uint64_t expected_total;
    uint64_t sum_seq;
};

static void *ring_consumer_thread(void *arg)
{
    struct ring_consumer_ctx *ctx = arg;
    struct d3d12_command_queue *q = ctx->q;
    uint64_t count = 0;

    while (count < ctx->expected_total)
    {
        struct d3d12_command_queue_submission sub;
        pthread_mutex_lock(&q->queue_lock);
        while (q->submissions_count == 0)
        {
            q->submission_worker_waiting = true;
            pthread_cond_wait(&q->queue_cond, &q->queue_lock);
        }
        q->submission_worker_waiting = false;
        sub = q->submissions[q->submissions_head];
        q->submissions_head = (q->submissions_head + 1) & (q->submissions_size - 1);
        q->submissions_count--;
        pthread_mutex_unlock(&q->queue_lock);

        ctx->sum_seq += sub.seq;
        vkd3d_atomic_uint32_decrement(&q->inflight_submissions, vkd3d_memory_order_release);
        count++;
    }
    return NULL;
}

static void test_submission_ring_and_wakeup(void)
{
    struct d3d12_command_queue q;
    struct ring_consumer_ctx ctx;
    pthread_t consumer;
    uint64_t i, expected_sum = 0;

    memset(&q, 0, sizeof(q));
    pthread_mutex_init(&q.queue_lock, NULL);
    pthread_cond_init(&q.queue_cond, NULL);

    /* 1. Single-threaded wraparound + multi-resize FIFO proof (16 -> 32 -> 64 -> 128). */
    for (i = 0; i < 12; ++i)
    {
        struct d3d12_command_queue_submission s = { 1, i };
        d3d12_command_queue_add_submission_locked(&q, &s);
    }
    assert(q.submissions_size == 16 && q.submissions_count == 12);
    /* Pop 8 so head = 8 (non-zero!). */
    for (i = 0; i < 8; ++i)
    {
        assert(q.submissions[q.submissions_head].seq == i);
        q.submissions_head = (q.submissions_head + 1) & (q.submissions_size - 1);
        q.submissions_count--;
    }
    assert(q.submissions_head == 8 && q.submissions_count == 4);
    /* Push 100 more across wraparound + 3 doublings (16->32->64->128). */
    for (i = 12; i < 112; ++i)
    {
        struct d3d12_command_queue_submission s = { 1, i };
        d3d12_command_queue_add_submission_locked(&q, &s);
    }
    assert(q.submissions_size == 128 && q.submissions_count == 104);
    for (i = 8; i < 112; ++i)
    {
        assert(q.submissions[q.submissions_head].seq == i);
        q.submissions_head = (q.submissions_head + 1) & (q.submissions_size - 1);
        q.submissions_count--;
    }
    assert(q.submissions_count == 0);
    q.inflight_submissions = 0;

    /* 2. Multi-threaded producer/consumer wakeup proof (zero lost wakeups across 40,000 items). */
    ctx.q = &q;
    ctx.expected_total = 40000;
    ctx.sum_seq = 0;
    assert(pthread_create(&consumer, NULL, ring_consumer_thread, &ctx) == 0);

    for (i = 1; i <= ctx.expected_total; ++i)
    {
        struct d3d12_command_queue_submission s = { 1, i };
        expected_sum += i;
        pthread_mutex_lock(&q.queue_lock);
        d3d12_command_queue_add_submission_locked(&q, &s);
        pthread_mutex_unlock(&q.queue_lock);
    }

    pthread_join(consumer, NULL);
    assert(ctx.sum_seq == expected_sum);
    assert(q.submissions_count == 0 && q.inflight_submissions == 0);

    free(q.submissions);
    pthread_cond_destroy(&q.queue_cond);
    pthread_mutex_destroy(&q.queue_lock);
}

/* ---------------- Test 7: Scratch pool per-pool spinlock concurrency ---------------- */
struct scratch_worker_ctx
{
    struct d3d12_device *dev;
    enum vkd3d_scratch_pool_kind kind;
};

static void *scratch_worker(void *arg)
{
    struct scratch_worker_ctx *ctx = arg;
    struct vkd3d_scratch_buffer b;
    unsigned int i;

    for (i = 0; i < 10000; ++i)
    {
        assert(d3d12_device_get_scratch_buffer(ctx->dev, ctx->kind, 4096, 1u << 0, &b) == S_OK);
        assert(b.offset == 0 && b.allocation.resource.size == 65536);
        b.offset = 1234;
        d3d12_device_return_scratch_buffer(ctx->dev, ctx->kind, &b);
    }
    return NULL;
}

static void test_scratch_pool_spinlock_concurrency(void)
{
    struct d3d12_device dev;
    struct scratch_worker_ctx ctx[4];
    pthread_t threads[4];
    int i;

    memset(&dev, 0, sizeof(dev));
    for (i = 0; i < VKD3D_SCRATCH_POOL_KIND_COUNT; ++i)
    {
        spinlock_init(&dev.scratch_pools[i].lock);
        dev.scratch_pools[i].block_size = 65536;
        dev.scratch_pools[i].scratch_buffer_size = VKD3D_MAX_SCRATCH_BUFFER_COUNT;
    }

    for (i = 0; i < 4; ++i)
    {
        ctx[i].dev = &dev;
        ctx[i].kind = (enum vkd3d_scratch_pool_kind)(i & 1);
        assert(pthread_create(&threads[i], NULL, scratch_worker, &ctx[i]) == 0);
    }
    for (i = 0; i < 4; ++i)
        pthread_join(threads[i], NULL);

    assert(dev.scratch_pools[0].scratch_buffer_count > 0);
    assert(dev.scratch_pools[1].scratch_buffer_count > 0);
    assert(g_scratch_destroyed == 0);
}

int main(void)
{
    test_copy_utils_parity();
    test_split_descriptors_for_stride(16);
    test_split_descriptors_for_stride(32);
    test_sampler_gather_and_cached_null_payload();
    test_pipeline_bindings_reset_and_va_fetch();
    test_va_map_lockfree_small_miss();
    test_fence_lockfree_concurrency();
    test_submission_ring_and_wakeup();
    test_scratch_pool_spinlock_concurrency();
    printf("All CPU Render fastpath validation tests passed (O2 + ASan/UBSan ready).\n");
    return 0;
}
