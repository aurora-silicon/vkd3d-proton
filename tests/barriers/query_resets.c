#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint32_t UINT;
typedef uint64_t VkQueryPool;

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define vkd3d_realloc realloc
#define vkd3d_free free

static bool fail_alloc;
#define vkd3d_malloc(size) (fail_alloc ? NULL : malloc(size))

#include "query_types.h"

struct d3d12_command_list
{
    struct vkd3d_query_ranges query_ranges;
    struct
    {
        uint64_t vk_query_reset_commands;
    } cmd;
};

typedef struct d3d12_command_list ID3D12CommandList;
#define d3d12_command_list_from_iface(list) (list)

#include "functions.h"

/* Check every earlier access against every later GPU reset, without sorting. */
static bool reference_hazard(unsigned int count, ID3D12CommandList **lists)
{
    unsigned int i, j;
    size_t a, b;

    for (i = 1; i < count; i++)
    {
        if (!lists[i]->cmd.vk_query_reset_commands)
            continue;
        for (b = 0; b < lists[i]->query_ranges.count; b++)
        {
            const struct vkd3d_query_range *reset = &lists[i]->query_ranges.ranges[b];

            if (!(reset->flags & VKD3D_QUERY_RANGE_GPU_RESET))
                continue;
            for (j = 0; j < i; j++)
            {
                for (a = 0; a < lists[j]->query_ranges.count; a++)
                {
                    const struct vkd3d_query_range *access = &lists[j]->query_ranges.ranges[a];

                    if (access->vk_pool == reset->vk_pool &&
                            (uint64_t)access->index + access->count > reset->index &&
                            (uint64_t)reset->index + reset->count > access->index)
                        return true;
                }
            }
        }
    }
    return false;
}

int main(void)
{
    struct d3d12_command_list commands[9] = {0};
    ID3D12CommandList *lists[ARRAY_SIZE(commands)];
    unsigned int i, j, pass, count;
    uint32_t seed = 1;

    for (i = 0; i < ARRAY_SIZE(commands); i++)
    {
        lists[i] = &commands[i];
        assert(vkd3d_array_reserve((void **)&lists[i]->query_ranges.ranges,
                &lists[i]->query_ranges.size, 1, sizeof(struct vkd3d_query_range)));
    }

    /* Lists 0 and 2 interleave. The last read may overlap both, but a reset
     * after that read must stay in order. Exercise both the mask and the merge. */
    assert(!vkd3d_submission_has_query_reset_hazard(0, NULL));
    for (i = 0; i < 256; i++)
    {
        struct d3d12_command_list *list = lists[(i & 1) * 2];

        list->cmd.vk_query_reset_commands = 1;
        assert(d3d12_command_list_reset_query(list, 1, i));
        assert(!vkd3d_submission_has_query_reset_hazard(3, lists));
    }
    fail_alloc = true;
    assert(vkd3d_submission_has_query_reset_hazard(3, lists));
    fail_alloc = false;
    d3d12_command_list_read_query_range(lists[3], 1, 0, 512);
    assert(!vkd3d_submission_has_query_reset_hazard(4, lists));
    lists[4]->cmd.vk_query_reset_commands = 1;
    assert(d3d12_command_list_reset_query(lists[4], 2, 300));
    assert(d3d12_command_list_reset_query(lists[4], 1, 512));
    assert(!vkd3d_submission_has_query_reset_hazard(5, lists));
    assert(d3d12_command_list_reset_query(lists[4], 1, 511));
    assert(vkd3d_submission_has_query_reset_hazard(5, lists));

    /* A reset may cover the beginning of an earlier access, even if the
     * first reset index precedes all reads. Only the reset command moves. */
    lists[0]->query_ranges.count = lists[1]->query_ranges.count = 0;
    d3d12_command_list_read_query_range(lists[0], 1, 400, 4);
    for (i = 0; i < 32; i++)
        assert(d3d12_command_list_reset_query(lists[1], 1, 2 * i));
    assert(d3d12_command_list_reset_query(lists[1], 1, 399));
    lists[1]->cmd.vk_query_reset_commands = 1;
    assert(!vkd3d_submission_has_query_reset_hazard(2, lists));
    assert(d3d12_command_list_reset_query(lists[1], 1, 400));
    assert(vkd3d_submission_has_query_reset_hazard(2, lists));
    lists[1]->cmd.vk_query_reset_commands = 0;
    assert(!vkd3d_submission_has_query_reset_hazard(2, lists));

    /* Folded indices may collide across pools or wrap around a word. */
    lists[0]->query_ranges.count = lists[1]->query_ranges.count = 0;
    lists[1]->cmd.vk_query_reset_commands = 1;
    d3d12_command_list_read_query_range(lists[0], 1, 63, 3);
    assert(d3d12_command_list_reset_query(lists[1], 1, 0));
    assert(d3d12_command_list_reset_query(lists[1], 2, 64));
    assert(!vkd3d_submission_has_query_reset_hazard(2, lists));
    assert(d3d12_command_list_reset_query(lists[1], 1, 64));
    assert(vkd3d_submission_has_query_reset_hazard(2, lists));

    /* Mix empty lists, pools, adjacent resets, nested reads and duplicate
     * resets. Derive the sorted input using the recording code itself. */
    for (pass = 0; pass < 2048; pass++)
    {
        count = 1 + pass % ARRAY_SIZE(commands);
        for (i = 0; i < count; i++)
        {
            struct d3d12_command_list *list = lists[i];

            list->query_ranges.count = 0;
            list->cmd.vk_query_reset_commands = 0;
            for (j = 0; j < (i + pass) % 11; j++)
            {
                uint32_t pool, index;

                seed = 1664525u * seed + 1013904223u;
                pool = 1 + (seed >> 24) % 3;
                index = (seed >> 8) % 128;
                if (seed & (1u << 29))
                    d3d12_command_list_read_query_range(list, pool, index, 1 + (seed >> 16) % 13);
                else if (d3d12_command_list_reset_query(list, pool, index))
                    list->cmd.vk_query_reset_commands = 1;
            }
        }
        assert(vkd3d_submission_has_query_reset_hazard(count, lists) == reference_hazard(count, lists));
    }
    for (i = 0; i < ARRAY_SIZE(commands); i++)
        free(lists[i]->query_ranges.ranges);
    return 0;
}
