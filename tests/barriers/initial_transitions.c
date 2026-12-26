#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Exercise the real hash table with controllable allocation failures. */
static unsigned int allocations_left;
#define __VKD3D_MEMORY_H
#define vkd3d_calloc(n, size) (allocations_left ? (--allocations_left, calloc(n, size)) : NULL)
#define vkd3d_free free
#define vkd3d_realloc realloc
#define void_ptr_offset(p, n) ((void *)((char *)(p) + (n)))
#include "hashmap.h"

#define TRACE(...) ((void)0)
#define ERR(...) ((void)0)
#define max(a, b) ((a) > (b) ? (a) : (b))
#define vkd3d_atomic_uint32_load_explicit(p, order) (*(p))

struct d3d12_resource { uint32_t initial_layout_transition; };
struct d3d12_query_heap { uint32_t initialized; };
struct d3d12_command_list
{
    struct hash_map init_transition_lut;
    struct vkd3d_initial_transition *init_transitions;
    size_t init_transitions_size;
    size_t init_transitions_count;
};

#include "functions.h"

static void test_first_use(unsigned int allocations)
{
    struct d3d12_command_list list = {0};
    struct d3d12_resource resources[512];
    struct d3d12_query_heap heaps[16] = {0};
    unsigned int pass, i, j;

    hash_map_init(&list.init_transition_lut, vkd3d_initial_transition_hash,
            vkd3d_initial_transition_compare, sizeof(struct vkd3d_initial_transition_entry));

    for (pass = 0; pass < 2; ++pass)
    {
        allocations_left = pass ? UINT32_MAX : allocations;
        for (i = 0; i < 512; ++i)
        {
            resources[i].initial_layout_transition = 1;
            d3d12_command_list_track_resource_usage(&list, &resources[i], (i ^ pass) & 1);
            d3d12_command_list_track_resource_usage(&list, &resources[i], !((i ^ pass) & 1));
            d3d12_command_list_track_query_heap(&list, &heaps[i % 16]);
        }

        /* Revisit entries in both the indexed prefix and any linear suffix. */
        for (i = 0; i < 512; ++i)
        {
            j = (i * 37) % 512;
            d3d12_command_list_track_resource_usage(&list, &resources[j], !((j ^ pass) & 1));
        }

        assert(list.init_transitions_count == 528);
        for (i = 0; i < 512; ++i)
        {
            j = i < 16 ? i * 2 : i + 16;
            assert(list.init_transitions[j].type == VKD3D_INITIAL_TRANSITION_TYPE_RESOURCE);
            assert(list.init_transitions[j].resource.resource == &resources[i]);
            assert(list.init_transitions[j].resource.perform_initial_transition == ((i ^ pass) & 1));
            if (i < 16)
            {
                assert(list.init_transitions[j + 1].type == VKD3D_INITIAL_TRANSITION_TYPE_QUERY_HEAP);
                assert(list.init_transitions[j + 1].query_heap == &heaps[i]);
            }
        }

        if (!pass && allocations <= 1)
            assert(list.init_transition_lut.used_count < list.init_transitions_count / 2);
        else
            assert(list.init_transition_lut.used_count >= list.init_transitions_count - 1);
        hash_map_free(&list.init_transition_lut);
        list.init_transitions_count = 0;
    }

    free(list.init_transitions);
}

int main(void)
{
    test_first_use(0);
    test_first_use(1);
    test_first_use(UINT32_MAX);
    return 0;
}
