#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#include "records.h"

#define VKD3D_DESCRIPTOR_FLAG_IMAGE_VIEW 1
#define VKD3D_DESCRIPTOR_FLAG_BUFFER_VA_RANGE 8
#define VKD3D_DESCRIPTOR_FLAG_NON_NULL 16
#define VKD3D_RESOURCE_LINEAR_STAGING_COPY 1
#define D3D12_HEAP_FLAG_SHARED 1
#define D3D12_HEAP_FLAG_DENY_BUFFERS 4
#define D3D12_HEAP_FLAG_SHARED_CROSS_ADAPTER 32
#define VKD3D_MIN_VIEW_DESCRIPTOR_COUNT 512
#define VKD3D_VIEW_TYPE_IMAGE 2
struct d3d12_descriptor_heap
{
    struct
    {
        unsigned NumDescriptors;
    } desc;
};
struct vkd3d_unique_resource
{
    uint64_t size, va;
    bool sparse;
};
struct vkd3d_va_map
{
    const struct vkd3d_unique_resource *entries[8];
    unsigned count;
};
struct d3d12_device
{
    struct
    {
        struct vkd3d_va_map va_map;
    } memory_allocator;
};
static const struct vkd3d_unique_resource *vkd3d_va_map_deref(struct vkd3d_va_map *map, uint64_t va)
{
    for (unsigned i = 0; i < map->count; i++)
        if (va >= map->entries[i]->va && va - map->entries[i]->va < map->entries[i]->size)
            return map->entries[i];
    return NULL;
}
struct allocation
{
    struct vkd3d_unique_resource resource;
    struct
    {
        uint64_t vk_memory;
    } device_allocation;
    uint64_t offset;
};
struct d3d12_resource
{
    uint32_t buffer_binding_pending;
    struct d3d12_device *device;
    struct allocation mem;
    unsigned flags, heap_flags, buffer;
    struct
    {
        uint64_t Width;
    } desc;
    struct
    {
        uint64_t va;
    } res;
    struct heap
    {
        struct allocation allocation;
        uint32_t global_buffer_ready;
    } *heap;
};
#define vkd3d_memory_order_acquire __ATOMIC_ACQUIRE
static uint32_t vkd3d_atomic_uint32_load_explicit(const uint32_t *target, int order)
{
    return __atomic_load_n(target, order);
}
#define d3d12_resource_is_buffer(x) ((x)->buffer)
struct view
{
    int type;
    struct d3d12_resource *cp_reflection_resource;
};
struct vkd3d_descriptor_metadata_view
{
    struct
    {
        unsigned flags;
        struct
        {
            struct view *view;
        } image;
        struct
        {
            uint64_t va, range;
        } buffer;
    } info;
};
struct d3d12_root_signature
{
    uint64_t pso_compatibility_hash, descriptor_table_mask;
    unsigned root_descriptor_raw_va_mask, root_descriptor_push_mask;
    struct
    {
        unsigned num_desc;
    } hoist_info;
    struct
    {
        unsigned table_index;
    } tables[7];
};
struct vkd3d_pipeline_bindings
{
    struct d3d12_root_signature *root_signature;
    uint32_t descriptor_tables[7];
};
struct d3d12_command_list
{
    struct vkd3d_pipeline_bindings graphics_bindings, compute_bindings;
    struct vkd3d_pipeline_bindings *state;
    struct
    {
        struct
        {
            struct
            {
                struct d3d12_descriptor_heap *heap;
            } resource;
        } buffers;
    } descriptor_heap;
    struct vkd3d_descriptor_metadata_view *cbv_srv_uav_descriptors_view;
    struct
    {
        struct cp_reflection_record reflections;
        struct
        {
            struct d3d12_descriptor_heap *heap;
            uint64_t src;
        } view_versions;
        struct
        {
            struct
            {
                bool vk_fixup_cmd_buffer;
            } suspend, resume;
        } suspend_resume;
        struct
        {
            unsigned vk_command_buffer, fallback, vk_post_indirect_barrier_commands;
        } iterations[4];
    } cmd;
};
typedef struct
{
    unsigned commandBuffer;
} VkCommandBufferSubmitInfo;

#define cp_reflection_safe(l) true
#define root_signature_get_descriptor_table(rs, p) (&(rs)->tables[p])
static unsigned vkd3d_bitmask_iter64(uint64_t *mask)
{
    unsigned bit = __builtin_ctzll(*mask);
    *mask &= *mask - 1;
    return bit;
}

#include "functions.h"

/* The descriptor set layout can stay identical while register mappings change. */
static void test_signatures(struct d3d12_command_list *l)
{
    for (unsigned k = 0; k < 4; ++k)
    {
        struct d3d12_root_signature bound = {
            .pso_compatibility_hash = k == 3 ? UINT64_C(0x21fab6429b53f9e6) : UINT64_C(0xe65c856cf2855673),
            .descriptor_table_mask = k == 3 ? 0x7f : 0x3f,
        };
        struct d3d12_root_signature pipeline = bound;
        struct vkd3d_pipeline_bindings *b = k == 3 ? &l->graphics_bindings : &l->compute_bindings;
        struct vkd3d_pipeline_bindings state = {.root_signature = &pipeline};
        l->state = &state;
        b->root_signature = &bound;
        for (unsigned j = 0; j < 7; ++j)
        {
            bound.tables[j].table_index = j + (k == 3 ? 18 : 0);
            b->descriptor_tables[j] = 128 * k + j * 16;
        }
        assert(cp_reflection_tables(l, k));
        bound.pso_compatibility_hash++;
        assert(!cp_reflection_tables(l, k));
        bound.pso_compatibility_hash--;
        pipeline.pso_compatibility_hash++;
        assert(!cp_reflection_tables(l, k));
        state.root_signature = NULL;
        assert(!cp_reflection_tables(l, k));
        state.root_signature = &bound;
        b->root_signature = NULL;
        assert(!cp_reflection_tables(l, k));
        l->state = NULL;
    }
}

static void check_original_order(struct d3d12_command_list *list)
{
    VkCommandBufferSubmitInfo buffers[4] = {{1}, {2}, {3}, {4}};
    uint32_t costs[4] = {11, 12, 13, 14};

    cp_reflection_submit(list, buffers, costs);
    for (unsigned i = 0; i < 4; ++i)
    {
        assert(buffers[i].commandBuffer == i + 1);
        assert(costs[i] == i + 11);
    }
}

/* A placed texture in a heap whose global buffer does not exist yet. */
static void test_unbuffered_heap(void)
{
    struct vkd3d_unique_resource committed = {.va = 0x500000, .size = 0x10000};
    struct vkd3d_unique_resource reserved = {.va = 0x800000, .size = 0x10000, .sparse = true};
    struct d3d12_device device = {.memory_allocator.va_map = {{&committed, &reserved}, 2}};
    struct vkd3d_va_map *map = &device.memory_allocator.va_map;
    struct heap heap = {0};
    struct d3d12_resource tex = {
        .device = &device,
        .heap = &heap,
        .mem = {.resource.size = 0x1000, .device_allocation.vk_memory = 1, .offset = 0x2000},
    };

    /* A buffer in other memory is separate, over its exact extent only. */
    assert(cp_reflection_buffer(&tex, 0x500000, 64));
    assert(cp_reflection_buffer(&tex, 0x500000, 0x10000));
    assert(cp_reflection_buffer(&tex, 0x50ffc0, 64));
    assert(!cp_reflection_buffer(&tex, 0x500000, 0x10001));
    assert(!cp_reflection_buffer(&tex, 0x50ffc0, 65));
    assert(!cp_reflection_buffer(&tex, 0x50ffc0, UINT64_MAX));

    /* A VA no live buffer owns is unknown memory. */
    assert(!cp_reflection_buffer(&tex, 0x4fffff, 1));
    assert(!cp_reflection_buffer(&tex, 0x510000, 64));

    /* A reserved buffer can be mapped to this heap, even after the check. */
    assert(!cp_reflection_buffer(&tex, 0x800000, 64));
    assert(!cp_reflection_buffer(&tex, 0x80ffc0, 64));

    /* Shared and imported heaps can have another owner. */
    tex.heap_flags = D3D12_HEAP_FLAG_SHARED;
    assert(!cp_reflection_buffer(&tex, 0x500000, 64));
    tex.heap_flags = D3D12_HEAP_FLAG_SHARED_CROSS_ADAPTER;
    assert(!cp_reflection_buffer(&tex, 0x500000, 64));
    tex.heap_flags = 0;

    /* Buffer creation in progress: the VA is mapped before the ready flag is
     * visible. Even a range outside the texture stays refused. */
    heap.allocation.resource.va = 0x100000;
    heap.allocation.resource.size = 0x100000;
    map->entries[map->count++] = &heap.allocation.resource;
    assert(!cp_reflection_buffer(&tex, 0x102000, 64));
    assert(!cp_reflection_buffer(&tex, 0x110000, 64));
    assert(cp_reflection_buffer(&tex, 0x500000, 64));

    /* Once the buffer exists, compare inside the heap as before. */
    heap.global_buffer_ready = 1;
    assert(!cp_reflection_buffer(&tex, 0x102000, 64));
    assert(!cp_reflection_buffer(&tex, 0x101ff0, 32));
    assert(!cp_reflection_buffer(&tex, 0x102fff, 1));
    assert(cp_reflection_buffer(&tex, 0x110000, 64));
    assert(cp_reflection_buffer(&tex, 0x500000, 64));
}

static void test_placed_texture_va(void)
{
    struct d3d12_device device = {0};
    struct heap lazy = {0};
    struct heap mixed = {0};
    struct heap suballoc = {0};
    struct d3d12_resource tex = {0};
    struct d3d12_resource buf = {0};

    tex.device = &device;

    /* Regular placed texture: mem.resource.va is 0 after lazy global-buffer slicing. */
    tex.mem.device_allocation.vk_memory = 1;
    tex.mem.resource.size = 0x1000;
    tex.mem.offset = 0x2000;
    tex.mem.resource.va = 0;

    /* Committed texture cannot alias D3D buffer views. */
    assert(cp_reflection_buffer(&tex, 0x2000, 64));

    /* Placed texture on DENY_BUFFERS heap cannot alias buffer views even if unready. */
    tex.heap = &lazy;
    tex.heap_flags = D3D12_HEAP_FLAG_DENY_BUFFERS;
    assert(cp_reflection_buffer(&tex, 0x2000, 64));
    tex.heap_flags = 0;

    /* Lazy mixed heap without a materialized global buffer must fail closed
     * unless the VA is known to belong to another buffer. */
    assert(!cp_reflection_buffer(&tex, 0x900000, 64));
    lazy.allocation.resource.va = 0x100000;
    assert(!cp_reflection_buffer(&tex, 0x900000, 64));

    /* Materialized mixed heap with zero VA must fail closed. */
    mixed.global_buffer_ready = 1;
    tex.heap = &mixed;
    assert(!cp_reflection_buffer(&tex, 0x900000, 64));

    /* Materialized non-suballocated mixed heap: texture VA is [0x102000, 0x103000). */
    mixed.allocation.resource.va = 0x100000;
    assert(!cp_reflection_buffer(&tex, 0x102000, 64));
    assert(!cp_reflection_buffer(&tex, 0x101ff0, 32));
    assert(!cp_reflection_buffer(&tex, 0x102fff, 1));
    assert(cp_reflection_buffer(&tex, 0x101f00, 0x100));
    assert(cp_reflection_buffer(&tex, 0x103000, 64));
    assert(cp_reflection_buffer(&tex, 0x100, 64));

    /* Padded-BDA realignment shifts mem.offset while heap.allocation.offset stays 0. */
    tex.mem.offset = 0x21000;
    assert(!cp_reflection_buffer(&tex, 0x121000, 64));
    assert(cp_reflection_buffer(&tex, 0x120000, 0x1000));

    /* Suballocated mixed heap: heap.allocation.resource.va already includes
     * heap.allocation.offset, so relative offset is mem.offset - heap.allocation.offset. */
    suballoc.global_buffer_ready = 1;
    suballoc.allocation.offset = 0x40000;
    suballoc.allocation.resource.va = 0x2040000;
    tex.heap = &suballoc;
    tex.mem.offset = 0x42000;
    assert(!cp_reflection_buffer(&tex, 0x2042000, 64));
    assert(!cp_reflection_buffer(&tex, 0x2042fff, 1));
    assert(cp_reflection_buffer(&tex, 0x2041000, 0x1000));
    assert(cp_reflection_buffer(&tex, 0x2043000, 64));
    assert(cp_reflection_buffer(&tex, 0x2082000, 64));

    /* Offset underflow and VA addition overflow must fail closed. */
    tex.mem.offset = 0x3f000;
    assert(!cp_reflection_buffer(&tex, 0x900000, 64));
    suballoc.allocation.offset = 0;
    suballoc.allocation.resource.va = UINT64_MAX - 0x100;
    tex.mem.offset = 0x200;
    assert(!cp_reflection_buffer(&tex, 0x900000, 64));

    /* Invalid inputs / zero VA must fail closed. */
    tex.heap = &mixed;
    tex.mem.offset = 0x2000;
    assert(!cp_reflection_buffer(&tex, 0, 64));
    assert(!cp_reflection_buffer(&tex, 0x900000, 0));

    /* Placed/committed buffer still uses res.va and fails closed when res.va == 0. */
    buf.buffer = 1;
    buf.mem.device_allocation.vk_memory = 1;
    buf.mem.resource.size = 1024;
    buf.desc.Width = 1024;
    assert(!cp_reflection_buffer(&buf, 0x900000, 64));
    buf.res.va = 0x500000;
    buf.buffer_binding_pending = 1;
    assert(!cp_reflection_buffer(&buf, 0x500400, 64));
    buf.buffer_binding_pending = 0;
    assert(!cp_reflection_buffer(&buf, 0x500200, 64));
    assert(cp_reflection_buffer(&buf, 0x500400, 64));
}

int main(void)
{
    struct d3d12_command_list l = {0};
    struct cp_reflection_record *h = &l.cmd.reflections;
    struct d3d12_descriptor_heap heap = {{512}};
    struct vkd3d_descriptor_metadata_view m[512] = {0};
    struct d3d12_resource r[13] = {0};
    struct view v[13] = {0};
    VkCommandBufferSubmitInfo b[4];
    uint32_t cost[4] = {11, 12, 13, 14};
    unsigned i, j;
    struct heap mixed = {0};
    mixed.allocation.resource.va = 64;
    mixed.global_buffer_ready = 1;
    struct vkd3d_unique_resource buffers = {.size = 1 << 20};
    struct d3d12_device device = {.memory_allocator.va_map = {{&buffers}, 1}};
    test_placed_texture_va();
    test_unbuffered_heap();
    h->heap = l.cmd.view_versions.heap = &heap;
    l.descriptor_heap.buffers.resource.heap = &heap;
    l.cbv_srv_uav_descriptors_view = m;
    h->views = m;
    test_signatures(&l);
    l.cmd.view_versions.src = 128;
    for (i = 0; i < 13; i++)
    {
        r[i].device = &device;
        r[i].mem.device_allocation.vk_memory = 1;
        r[i].mem.resource.size = 1024;
        r[i].mem.offset = i * 1024;
        /* Placed textures leave mem.resource.va zeroed. */
        r[i].mem.resource.va = 0;
        v[i].type = 2;
        v[i].cp_reflection_resource = &r[i];
    }
    for (i = 0; i < 6; i++)
        h->a[i] = r + i;
    h->half = r + 6;
    h->constants = r + 7;
    h->constants->buffer = 1;
    h->constants->res.va = 8192;
    h->constants->desc.Width = 1024;
    for (i = 0; i < 4; i++)
    {
        h->inputs[i] = r + 8 + i;
        l.cmd.iterations[i].vk_command_buffer = b[i].commandBuffer = i + 1;

        for (j = 0; j < 112; j++)
        {
            unsigned x = 128 * i + j;
            m[x].info.flags = 24;
            m[x].info.buffer.va = 65536;
            m[x].info.buffer.range = 32;
            if (i < 3 ? ((j >= 16 && j < 23 && j != 20) || j == 77 || j == 80 || j == 81)
                      : (j >= 80 && j <= 87))
            {
                m[x].info.flags = 17;
                m[x].info.image.view = &v[i != 3 && (j == 80 || j == 81) ? j - 77 : 12];
            }
        }
    }
    assert(cp_reflection_prove(&l));
    cp_reflection_submit(&l, b, cost);
    assert(cost[0] == 11 && cost[3] == 14 && b[0].commandBuffer == 1 && b[3].commandBuffer == 4 &&
           cost[1] == 13 && cost[2] == 12 && b[1].commandBuffer == 3 && b[2].commandBuffer == 2);
    assert(!cp_reflection_range(32, 16, 47, 1) && cp_reflection_range(32, 16, 48, 8));
    assert(cp_reflection_range(48, 8, 32, 16) && !cp_reflection_range(48, 8, 32, 17));
#define VETO(x, y)                                                                                           \
    do                                                                                                       \
    {                                                                                                        \
        x;                                                                                                   \
        assert(!cp_reflection_prove(&l));                                                                    \
        check_original_order(&l);                                                                            \
        y;                                                                                                   \
        assert(cp_reflection_prove(&l));                                                                     \
    } while (0)
    VETO(r[6].mem.offset--, r[6].mem.offset++);
    VETO(m[16].info.image.view = v + 6, m[16].info.image.view = v + 12);
    VETO(m[384 + 86].info.image.view = v + 3, m[384 + 86].info.image.view = v + 12);
    VETO(m[128 + 81].info.image.view = v + 3, m[128 + 81].info.image.view = v + 4);
    VETO(m[256 + 6].info.buffer.va = 8193, m[256 + 6].info.buffer.va = 65536);
    VETO(m[128 + 77].info.image.view = NULL, m[128 + 77].info.image.view = v + 12);
    VETO(h->table[3][6] = 512, h->table[3][6] = 480);
    VETO(r[4].flags = 1, r[4].flags = 0);
    r[4].heap = &mixed;
    VETO(l.cmd.view_versions.src = mixed.allocation.resource.va + r[4].mem.offset, l.cmd.view_versions.src = 128);
    VETO(mixed.allocation.resource.va = 0, mixed.allocation.resource.va = 64);

    /* Without a heap buffer, every buffer read must come from other memory. */
    mixed.global_buffer_ready = 0;
    assert(cp_reflection_prove(&l));
    b[1].commandBuffer = 2;
    b[2].commandBuffer = 3;
    cp_reflection_submit(&l, b, cost);
    assert(b[1].commandBuffer == 3 && b[2].commandBuffer == 2);
    VETO(buffers.sparse = true, buffers.sparse = false);
    VETO(device.memory_allocator.va_map.count = 0, device.memory_allocator.va_map.count = 1);
    VETO(r[4].heap_flags = D3D12_HEAP_FLAG_SHARED, r[4].heap_flags = 0);
    VETO(m[384 + 100].info.buffer.va = 2 << 20, m[384 + 100].info.buffer.va = 65536);
    mixed.global_buffer_ready = 1;

    /* A valid resource proof still needs four unmodified submit entries. */
    l.cmd.iterations[2].fallback = 1;
    check_original_order(&l);
    l.cmd.iterations[2].fallback = 0;
    l.cmd.iterations[2].vk_post_indirect_barrier_commands = 1;
    check_original_order(&l);
    l.cmd.iterations[2].vk_post_indirect_barrier_commands = 0;
    l.cmd.suspend_resume.resume.vk_fixup_cmd_buffer = true;
    check_original_order(&l);
    l.cmd.suspend_resume.resume.vk_fixup_cmd_buffer = false;
    l.cmd.suspend_resume.suspend.vk_fixup_cmd_buffer = true;
    check_original_order(&l);
    l.cmd.suspend_resume.suspend.vk_fixup_cmd_buffer = false;
    l.cmd.iterations[0].vk_command_buffer++;
    check_original_order(&l);
}
