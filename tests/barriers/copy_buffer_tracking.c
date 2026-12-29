#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

typedef uint64_t VkBuffer;
typedef uint64_t VkDeviceSize;
typedef uint64_t VkPipelineStageFlags2;

#define VK_NULL_HANDLE 0ull
#define VKD3D_TILE_SIZE (64u * 1024u)
#define VKD3D_TRACKED_BUFFER_COPY_COUNT 128
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))

#define VK_PIPELINE_STAGE_2_COPY_BIT  (1ull << 0)
#define VK_PIPELINE_STAGE_2_CLEAR_BIT (1ull << 1)

struct d3d12_tracked_buffer_copy
{
    VkBuffer vk_buffer;
    VkDeviceSize hazard_begin;
    VkDeviceSize hazard_end;
};

struct barrier_record
{
    VkPipelineStageFlags2 src_stages;
    VkPipelineStageFlags2 dst_stages;
};

struct d3d12_transfer_batch_state
{
    struct d3d12_tracked_buffer_copy tracked_copy_buffers[VKD3D_TRACKED_BUFFER_COPY_COUNT];
    unsigned int tracked_copy_buffer_count;
    VkPipelineStageFlags2 vk_stages;
};

struct d3d12_command_list
{
    struct d3d12_transfer_batch_state transfer_batch;
    unsigned int barrier_count;
    struct barrier_record last_barrier;
};

static void d3d12_command_list_resolve_transfer_waw(struct d3d12_command_list *list,
        VkPipelineStageFlags2 dst_stages)
{
    if (list->transfer_batch.tracked_copy_buffer_count)
    {
        assert(list->transfer_batch.vk_stages != 0);
        list->barrier_count++;
        list->last_barrier.src_stages = list->transfer_batch.vk_stages;
        list->last_barrier.dst_stages = list->transfer_batch.vk_stages | dst_stages;
        list->transfer_batch.tracked_copy_buffer_count = 0;
        list->transfer_batch.vk_stages = 0;
    }
}

#include "copy_buffer_funcs.h"

/* Original O(N) unsorted reference implementation for differential verification. */
static bool ref_check_hazard(const struct d3d12_command_list *list,
        VkBuffer vk_buffer, VkDeviceSize offset, VkDeviceSize size, bool sparse)
{
    unsigned int i;

    if (!size || !list->transfer_batch.tracked_copy_buffer_count)
        return false;

    if (sparse)
    {
        vk_buffer = VK_NULL_HANDLE;
        offset %= VKD3D_TILE_SIZE;
    }

    for (i = 0; i < list->transfer_batch.tracked_copy_buffer_count; i++)
    {
        const struct d3d12_tracked_buffer_copy *tracked =
                &list->transfer_batch.tracked_copy_buffers[i];

        if (vkd3d_tracked_buffer_ranges_may_alias(vk_buffer, offset, size,
                tracked->vk_buffer, tracked->hazard_begin,
                tracked->hazard_end - tracked->hazard_begin))
            return true;
    }

    return false;
}

static void ref_check_and_resolve(struct d3d12_command_list *list,
        VkBuffer vk_buffer, VkDeviceSize offset, VkDeviceSize size, bool sparse)
{
    if (ref_check_hazard(list, vk_buffer, offset, size, sparse))
        d3d12_command_list_resolve_transfer_waw(list, VK_PIPELINE_STAGE_2_COPY_BIT);
}

static void ref_mark_write_stage(struct d3d12_command_list *list, VkBuffer vk_buffer,
        VkDeviceSize offset, VkDeviceSize size, bool sparse, VkPipelineStageFlags2 vk_stage)
{
    struct d3d12_tracked_buffer_copy *tracked;
    VkDeviceSize new_begin, new_end;
    unsigned int i;

    if (!size)
        return;

    if (sparse)
    {
        vk_buffer = VK_NULL_HANDLE;
        offset %= VKD3D_TILE_SIZE;
    }

    if (ref_check_hazard(list, vk_buffer, offset, size, false))
    {
        d3d12_command_list_resolve_transfer_waw(list, vk_stage);
        tracked = &list->transfer_batch.tracked_copy_buffers[0];
        tracked->vk_buffer = vk_buffer;
        tracked->hazard_begin = offset;
        tracked->hazard_end = offset + size;
        list->transfer_batch.tracked_copy_buffer_count = 1;
        list->transfer_batch.vk_stages |= vk_stage;
        return;
    }

    new_begin = offset;
    new_end = offset + size;

    if (vk_buffer != VK_NULL_HANDLE)
    {
        for (i = 0; i < list->transfer_batch.tracked_copy_buffer_count; )
        {
            tracked = &list->transfer_batch.tracked_copy_buffers[i];
            if (tracked->vk_buffer == vk_buffer &&
                    (tracked->hazard_end == new_begin || tracked->hazard_begin == new_end))
            {
                new_begin = min(new_begin, tracked->hazard_begin);
                new_end = max(new_end, tracked->hazard_end);
                list->transfer_batch.tracked_copy_buffers[i] =
                        list->transfer_batch.tracked_copy_buffers[--list->transfer_batch.tracked_copy_buffer_count];
                continue;
            }
            i++;
        }
    }

    if (list->transfer_batch.tracked_copy_buffer_count == ARRAY_SIZE(list->transfer_batch.tracked_copy_buffers))
        d3d12_command_list_resolve_transfer_waw(list, vk_stage);

    tracked = &list->transfer_batch.tracked_copy_buffers[list->transfer_batch.tracked_copy_buffer_count++];
    tracked->vk_buffer = vk_buffer;
    tracked->hazard_begin = new_begin;
    tracked->hazard_end = new_end;
    list->transfer_batch.vk_stages |= vk_stage;
}

static void assert_invariants(const struct d3d12_command_list *list)
{
    const struct d3d12_tracked_buffer_copy *entries = list->transfer_batch.tracked_copy_buffers;
    unsigned int count = list->transfer_batch.tracked_copy_buffer_count;
    bool seen_non_sparse = false;
    unsigned int i;

    assert(count <= VKD3D_TRACKED_BUFFER_COPY_COUNT);

    for (i = 0; i < count; i++)
    {
        assert(entries[i].hazard_end > entries[i].hazard_begin);

        if (entries[i].vk_buffer == VK_NULL_HANDLE)
        {
            /* All sparse entries must form a prefix before any non-sparse entry. */
            assert(!seen_non_sparse);
        }
        else
        {
            if (seen_non_sparse)
            {
                const struct d3d12_tracked_buffer_copy *prev = &entries[i - 1];
                assert(prev->vk_buffer <= entries[i].vk_buffer);
                if (prev->vk_buffer == entries[i].vk_buffer)
                {
                    /* Strictly separated: no overlap and no uncoalesced adjacency. */
                    assert(prev->hazard_end < entries[i].hazard_begin);
                }
            }
            seen_non_sparse = true;
        }
    }
}

static void assert_states_match(const struct d3d12_command_list *opt, const struct d3d12_command_list *ref)
{
    assert_invariants(opt);
    assert(opt->barrier_count == ref->barrier_count);
    assert(opt->last_barrier.src_stages == ref->last_barrier.src_stages);
    assert(opt->last_barrier.dst_stages == ref->last_barrier.dst_stages);
    assert(opt->transfer_batch.tracked_copy_buffer_count == ref->transfer_batch.tracked_copy_buffer_count);
    assert(opt->transfer_batch.vk_stages == ref->transfer_batch.vk_stages);
}

static void test_deterministic_edge_cases(void)
{
    struct d3d12_command_list opt, ref;
    unsigned int i;

    memset(&opt, 0, sizeof(opt));
    memset(&ref, 0, sizeof(ref));

    /* Zero-size operations are no-ops. */
    assert(!d3d12_command_list_check_copy_buffer_hazard(&opt, 0x100, 0, 0, false));
    d3d12_command_list_mark_copy_buffer_write(&opt, 0x100, 0, 0, false);
    assert(opt.transfer_batch.tracked_copy_buffer_count == 0);

    /* Monotonic append + coalesce on same buffer. */
    for (i = 0; i < 16; i++)
    {
        d3d12_command_list_mark_copy_buffer_write(&opt, 0x200, i * 64, 64, false);
        ref_mark_write_stage(&ref, 0x200, i * 64, 64, false, VK_PIPELINE_STAGE_2_COPY_BIT);
        assert_states_match(&opt, &ref);
    }
    assert(opt.transfer_batch.tracked_copy_buffer_count == 1);
    assert(opt.transfer_batch.tracked_copy_buffers[0].hazard_begin == 0);
    assert(opt.transfer_batch.tracked_copy_buffers[0].hazard_end == 16 * 64);
    assert(opt.barrier_count == 0);

    /* Reverse coalesce and bridge merge (left + right). */
    memset(&opt, 0, sizeof(opt));
    memset(&ref, 0, sizeof(ref));
    d3d12_command_list_mark_copy_buffer_write(&opt, 0x300, 128, 64, false);
    ref_mark_write_stage(&ref, 0x300, 128, 64, false, VK_PIPELINE_STAGE_2_COPY_BIT);
    d3d12_command_list_mark_copy_buffer_write(&opt, 0x300, 0, 64, false);
    ref_mark_write_stage(&ref, 0x300, 0, 64, false, VK_PIPELINE_STAGE_2_COPY_BIT);
    assert_states_match(&opt, &ref);
    assert(opt.transfer_batch.tracked_copy_buffer_count == 2);

    /* Bridge [64, 128) merges both entries into [0, 192). */
    d3d12_command_list_mark_copy_buffer_write(&opt, 0x300, 64, 64, false);
    ref_mark_write_stage(&ref, 0x300, 64, 64, false, VK_PIPELINE_STAGE_2_COPY_BIT);
    assert_states_match(&opt, &ref);
    assert(opt.transfer_batch.tracked_copy_buffer_count == 1);
    assert(opt.transfer_batch.tracked_copy_buffers[0].hazard_begin == 0);
    assert(opt.transfer_batch.tracked_copy_buffers[0].hazard_end == 192);
    assert(opt.barrier_count == 0);

    /* Fill to exact capacity (128 disjoint intervals), then verify bridge merge does not flush. */
    memset(&opt, 0, sizeof(opt));
    memset(&ref, 0, sizeof(ref));
    for (i = 0; i < VKD3D_TRACKED_BUFFER_COPY_COUNT; i++)
    {
        d3d12_command_list_mark_copy_buffer_write(&opt, 0x400, i * 16, 8, false);
        ref_mark_write_stage(&ref, 0x400, i * 16, 8, false, VK_PIPELINE_STAGE_2_COPY_BIT);
    }
    assert_states_match(&opt, &ref);
    assert(opt.transfer_batch.tracked_copy_buffer_count == VKD3D_TRACKED_BUFFER_COPY_COUNT);
    assert(opt.barrier_count == 0);

    /* Bridge the gap [8, 16) at full capacity: count drops 128 -> 127 without a barrier. */
    d3d12_command_list_mark_copy_buffer_write(&opt, 0x400, 8, 8, false);
    ref_mark_write_stage(&ref, 0x400, 8, 8, false, VK_PIPELINE_STAGE_2_COPY_BIT);
    assert_states_match(&opt, &ref);
    assert(opt.transfer_batch.tracked_copy_buffer_count == VKD3D_TRACKED_BUFFER_COPY_COUNT - 1);
    assert(opt.barrier_count == 0);

    /* Fill back to 128 and extend left/right without flushing. */
    d3d12_command_list_mark_copy_buffer_write(&opt, 0x400, 10000, 8, false);
    ref_mark_write_stage(&ref, 0x400, 10000, 8, false, VK_PIPELINE_STAGE_2_COPY_BIT);
    assert(opt.transfer_batch.tracked_copy_buffer_count == VKD3D_TRACKED_BUFFER_COPY_COUNT);
    d3d12_command_list_mark_copy_buffer_write(&opt, 0x400, 10008, 8, false);
    ref_mark_write_stage(&ref, 0x400, 10008, 8, false, VK_PIPELINE_STAGE_2_COPY_BIT);
    assert_states_match(&opt, &ref);
    assert(opt.barrier_count == 0);

    /* One more disjoint write at capacity=128 MUST flush. */
    d3d12_command_list_mark_copy_buffer_write(&opt, 0x400, 20000, 8, false);
    ref_mark_write_stage(&ref, 0x400, 20000, 8, false, VK_PIPELINE_STAGE_2_COPY_BIT);
    assert_states_match(&opt, &ref);
    assert(opt.barrier_count == 1);
    assert(opt.transfer_batch.tracked_copy_buffer_count == 1);

    /* Sparse + non-sparse + WBI CLEAR_BIT <-> COPY_BIT interaction. */
    memset(&opt, 0, sizeof(opt));
    memset(&ref, 0, sizeof(ref));
    d3d12_command_list_mark_copy_buffer_write_stage(&opt, 0x500, 0, 4, true, VK_PIPELINE_STAGE_2_CLEAR_BIT);
    ref_mark_write_stage(&ref, 0x500, 0, 4, true, VK_PIPELINE_STAGE_2_CLEAR_BIT);
    /* Disjoint offset modulo tile size on a non-sparse buffer must not alias. */
    d3d12_command_list_mark_copy_buffer_write_stage(&opt, 0x600, VKD3D_TILE_SIZE + 12, 4, false, VK_PIPELINE_STAGE_2_COPY_BIT);
    ref_mark_write_stage(&ref, 0x600, VKD3D_TILE_SIZE + 12, 4, false, VK_PIPELINE_STAGE_2_COPY_BIT);
    assert_states_match(&opt, &ref);
    assert(opt.barrier_count == 0);
    /* Overlapping offset modulo tile size on a non-sparse buffer MUST trigger barrier with CLEAR | COPY. */
    d3d12_command_list_mark_copy_buffer_write_stage(&opt, 0x700, 2 * VKD3D_TILE_SIZE, 4, false, VK_PIPELINE_STAGE_2_COPY_BIT);
    ref_mark_write_stage(&ref, 0x700, 2 * VKD3D_TILE_SIZE, 4, false, VK_PIPELINE_STAGE_2_COPY_BIT);
    assert_states_match(&opt, &ref);
    assert(opt.barrier_count == 1);
    assert(opt.last_barrier.src_stages == (VK_PIPELINE_STAGE_2_CLEAR_BIT | VK_PIPELINE_STAGE_2_COPY_BIT));
    assert(opt.last_barrier.dst_stages == (VK_PIPELINE_STAGE_2_CLEAR_BIT | VK_PIPELINE_STAGE_2_COPY_BIT));

    /* RAW hazard check via check_and_resolve_copy_buffer_hazard. */
    assert(d3d12_command_list_check_copy_buffer_hazard(&opt, 0x700, 2 * VKD3D_TILE_SIZE + 2, 16, false));
    assert(!d3d12_command_list_check_copy_buffer_hazard(&opt, 0x700, 2 * VKD3D_TILE_SIZE + 4, 16, false));
    assert(!d3d12_command_list_check_copy_buffer_hazard(&opt, 0x100, 0, 1024, false));
    assert(!d3d12_command_list_check_copy_buffer_hazard(&opt, 0x900, 0, 1024, false));
    d3d12_command_list_check_and_resolve_copy_buffer_hazard(&opt, 0x700, 2 * VKD3D_TILE_SIZE, 4, false);
    ref_check_and_resolve(&ref, 0x700, 2 * VKD3D_TILE_SIZE, 4, false);
    assert_states_match(&opt, &ref);
    assert(opt.barrier_count == 2);
}

static uint64_t xorshift64(uint64_t *state)
{
    uint64_t x = *state;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    *state = x;
    return x;
}

static void test_randomized_differential(void)
{
    static const VkBuffer buffers[] = {
        0x1000, 0x2000, 0x3000, 0x4000, 0x5000, 0x6000, 0x7000, 0x8000,
    };
    struct d3d12_command_list opt, ref;
    uint64_t rng = 0x9e3779b97f4a7c15ull;
    unsigned int step;

    memset(&opt, 0, sizeof(opt));
    memset(&ref, 0, sizeof(ref));

    for (step = 0; step < 100000; step++)
    {
        uint64_t r = xorshift64(&rng);
        unsigned int op = (unsigned int)(r % 10);
        VkBuffer buf = buffers[(r >> 4) % ARRAY_SIZE(buffers)];
        bool sparse = ((r >> 12) % 25) == 0;
        VkDeviceSize offset;
        VkDeviceSize size;
        VkPipelineStageFlags2 stage = ((r >> 18) & 1)
                ? VK_PIPELINE_STAGE_2_COPY_BIT : VK_PIPELINE_STAGE_2_CLEAR_BIT;

        if ((r >> 20) & 1)
        {
            /* Tight small offsets to exercise frequent coalescing, bridging, and overlaps. */
            offset = ((r >> 24) % 64) * 16;
            size = (((r >> 32) % 4) + 1) * 16;
        }
        else
        {
            /* Tile-straddling and multi-tile offsets to exercise sparse wrapping. */
            offset = ((r >> 24) % (3 * VKD3D_TILE_SIZE));
            size = ((r >> 40) % 1024) + 1;
        }

        if (op < 3)
        {
            bool h_opt = d3d12_command_list_check_copy_buffer_hazard(&opt, buf, offset, size, sparse);
            bool h_ref = ref_check_hazard(&ref, buf, offset, size, sparse);
            assert(h_opt == h_ref);
        }
        else if (op == 3)
        {
            d3d12_command_list_check_and_resolve_copy_buffer_hazard(&opt, buf, offset, size, sparse);
            ref_check_and_resolve(&ref, buf, offset, size, sparse);
        }
        else
        {
            d3d12_command_list_mark_copy_buffer_write_stage(&opt, buf, offset, size, sparse, stage);
            ref_mark_write_stage(&ref, buf, offset, size, sparse, stage);
        }

        assert_states_match(&opt, &ref);
    }
}

int main(void)
{
    test_deterministic_edge_cases();
    test_randomized_differential();
    return 0;
}
