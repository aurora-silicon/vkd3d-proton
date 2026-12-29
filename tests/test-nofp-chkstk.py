#!/usr/bin/env python3
"""Host validation tests for ARM64EC NoFP hot-setter cleanups and chkstk elimination."""

import os
from pathlib import Path
import re
import shlex
import subprocess
import tempfile
import unittest

TESTS = Path(__file__).resolve().parent
REPO = TESTS.parent
COMMAND_C = REPO / "libs" / "vkd3d" / "command.c"
VA_MAP_C = REPO / "libs" / "vkd3d" / "va_map.c"
MESON_BUILD = REPO / "meson.build"


def extract(text, pattern):
    matches = [m.group() for m in re.finditer(pattern, text, re.MULTILINE | re.DOTALL)]
    if len(matches) != 1:
        raise ValueError(f"Expected one definition matching {pattern}, got {len(matches)}")
    return matches[0] + "\n"


HARNESS = r"""
#include <assert.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint32_t UINT;
typedef int32_t LONG;
typedef uint64_t UINT64;
typedef uint64_t VkDeviceAddress;
typedef uint64_t VkDeviceSize;
#include "vkd3d_atomic.h"
#include "vkd3d_spinlock.h"

#define VKD3D_NO_TRACE_MESSAGES 1
#define VKD3D_UNUSED __attribute__((unused))
#define VKD3D_EXPECT_FALSE(x) __builtin_expect(!!(x), 0)
#define VKD3D_EXPECT_TRUE(x) __builtin_expect(!!(x), 1)
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define TRACE(...) do {} while (0)
#define WARN(...) do {} while (0)
#define FIXME(...) do {} while (0)
#define FIXME_ONCE(...) do {} while (0)
#define ERR(...) do {} while (0)
#define VKD3D_BREADCRUMB_AUX32(x) do { (void)(x); } while (0)
#define VKD3D_BREADCRUMB_COMMAND_STATE(x) do {} while (0)
#define STDMETHODCALLTYPE

static size_t g_alloc_count;
static size_t g_free_count;

static void *vkd3d_malloc(size_t sz)
{
    g_alloc_count++;
    return malloc(sz);
}

static void vkd3d_free(void *ptr)
{
    if (ptr)
        g_free_count++;
    free(ptr);
}

typedef struct { LONG left, top, right, bottom; } D3D12_RECT;
typedef struct { int32_t x, y; } VkOffset2D;
typedef struct { uint32_t width, height; } VkExtent2D;
typedef struct { VkOffset2D offset; VkExtent2D extent; } VkRect2D;

#define VKD3D_DYNAMIC_STATE_SCISSOR (1u << 1)

struct d3d12_command_list_barrier_batch
{
    uint32_t image_barrier_count;
    uint32_t buffer_barrier_count;
    uint32_t memory_barrier_count;
    uint64_t cleared_uav_stages;
    uint8_t payload[27000];
};

static void d3d12_command_list_barrier_batch_init(struct d3d12_command_list_barrier_batch *batch)
{
    batch->image_barrier_count = 0;
    batch->buffer_barrier_count = 0;
    batch->memory_barrier_count = 0;
    batch->cleared_uav_stages = 0;
}

struct vkd3d_shader_root_constant
{
    uint32_t constant_index;
};

struct d3d12_root_signature
{
    struct vkd3d_shader_root_constant constants[8];
};

static const struct vkd3d_shader_root_constant *root_signature_get_32bit_constants(
        const struct d3d12_root_signature *rs, unsigned int index)
{
    return &rs->constants[index];
}

struct vkd3d_pipeline_bindings
{
    const struct d3d12_root_signature *root_signature;
    uint32_t root_constants[64];
    uint64_t root_constant_dirty_mask;
};

struct vkd3d_dynamic_state
{
    VkRect2D scissors[16];
    uint32_t scissor_count;
    uint32_t dirty_flags;
};

typedef struct d3d12_command_list d3d12_command_list_iface;

struct d3d12_command_list
{
    struct d3d12_command_list_barrier_batch *barrier_batch_scratch;
    bool barrier_batch_in_use;
    struct vkd3d_dynamic_state dynamic_state;
};

static struct d3d12_command_list *impl_from_ID3D12GraphicsCommandList(d3d12_command_list_iface *iface)
{
    return iface;
}

/* Minimal va_map stubs for testing small_entries spinlock insert/deref/remove */
#define VKD3D_VA_BLOCK_SIZE (2ull << 20)
#define VKD3D_VA_LO_MASK (VKD3D_VA_BLOCK_SIZE - 1)
#define VKD3D_SYNTHETIC_VA_BASE (1ull << 62)

struct vkd3d_unique_resource
{
    VkDeviceAddress va;
    VkDeviceSize size;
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
    struct vkd3d_unique_resource **small_entries;
    size_t small_entries_size;
    size_t small_entries_count;
};

static struct vkd3d_va_block *vkd3d_va_map_find_block(struct vkd3d_va_map *va_map, VkDeviceAddress va)
{
    (void)va_map;
    (void)va;
    return NULL;
}

static struct vkd3d_va_block *vkd3d_va_map_get_block(struct vkd3d_va_map *va_map, VkDeviceAddress va)
{
    (void)va_map;
    (void)va;
    abort();
}

#include "extracted_nofp.h"

static void test_barrier_batch_acquire_release(void)
{
    struct d3d12_command_list list;
    struct d3d12_command_list_barrier_batch *b1, *b2;

    memset(&list, 0, sizeof(list));
    list.barrier_batch_scratch = vkd3d_malloc(sizeof(*list.barrier_batch_scratch));
    assert(list.barrier_batch_scratch != NULL);

    g_alloc_count = 0;
    g_free_count = 0;

    /* Fast path reuses pre-allocated scratch with zero heap allocations. */
    list.barrier_batch_scratch->image_barrier_count = 77;
    b1 = d3d12_command_list_barrier_batch_acquire(&list);
    assert(b1 == list.barrier_batch_scratch);
    assert(list.barrier_batch_in_use);
    assert(b1->image_barrier_count == 0);
    assert(g_alloc_count == 0);

    /* Nested acquire falls back to heap allocation and preserves outer batch. */
    b1->image_barrier_count = 5;
    b2 = d3d12_command_list_barrier_batch_acquire(&list);
    assert(b2 != NULL && b2 != b1);
    assert(b2->image_barrier_count == 0);
    assert(b1->image_barrier_count == 5);
    assert(g_alloc_count == 1);

    /* Releasing nested frees fallback without clearing outer in-use flag. */
    d3d12_command_list_barrier_batch_release(&list, b2);
    assert(g_free_count == 1);
    assert(list.barrier_batch_in_use);

    /* Releasing outer returns scratch for reuse. */
    d3d12_command_list_barrier_batch_release(&list, b1);
    assert(g_free_count == 1);
    assert(!list.barrier_batch_in_use);

    /* Subsequent acquire reuses scratch cleanly. */
    b1 = d3d12_command_list_barrier_batch_acquire(&list);
    assert(b1 == list.barrier_batch_scratch);
    assert(b1->image_barrier_count == 0);
    assert(g_alloc_count == 1);
    d3d12_command_list_barrier_batch_release(&list, b1);

    vkd3d_free(list.barrier_batch_scratch);
}

static void test_root_constants_single_pass(void)
{
    struct d3d12_command_list list;
    struct d3d12_root_signature rs;
    struct vkd3d_pipeline_bindings bindings;
    uint8_t unaligned_buf[32];
    uint32_t vals[4] = { 0x11223344u, 0x55667788u, 0x99aabbccu, 0xddeeff00u };

    memset(&list, 0, sizeof(list));
    memset(&rs, 0, sizeof(rs));
    memset(&bindings, 0, sizeof(bindings));
    bindings.root_signature = &rs;
    rs.constants[2].constant_index = 4;

    /* Count 0 must not dirty anything. */
    d3d12_command_list_set_root_constants(&list, &bindings, 2, 0, 0, vals);
    assert(bindings.root_constant_dirty_mask == 0);

    /* Unaligned source copy sets values and marks index dirty. */
    memcpy(unaligned_buf + 1, vals, sizeof(vals));
    d3d12_command_list_set_root_constants(&list, &bindings, 2, 1, 4, unaligned_buf + 1);
    assert(bindings.root_constant_dirty_mask == (1ull << 2));
    assert(bindings.root_constants[5] == 0x11223344u);
    assert(bindings.root_constants[6] == 0x55667788u);
    assert(bindings.root_constants[7] == 0x99aabbccu);
    assert(bindings.root_constants[8] == 0xddeeff00u);

    /* Identical write must NOT re-dirty. */
    bindings.root_constant_dirty_mask = 0;
    d3d12_command_list_set_root_constants(&list, &bindings, 2, 1, 4, unaligned_buf + 1);
    assert(bindings.root_constant_dirty_mask == 0);

    /* Changing only the last word must update it and re-dirty. */
    vals[3] = 0xcafebabeu;
    memcpy(unaligned_buf + 3, vals, sizeof(vals));
    d3d12_command_list_set_root_constants(&list, &bindings, 2, 1, 4, unaligned_buf + 3);
    assert(bindings.root_constant_dirty_mask == (1ull << 2));
    assert(bindings.root_constants[8] == 0xcafebabeu);
}

static void test_scissor_rects_no_memset(void)
{
    struct d3d12_command_list list;
    D3D12_RECT rects[3] = {
        { -10, 5, 100, 50 },
        { 10, 20, 5, 15 },
        { 0, 0, 64, 32 },
    };

    memset(&list, 0, sizeof(list));
    d3d12_command_list_RSSetScissorRects(&list, 3, rects);
    assert(list.dynamic_state.scissor_count == 3);
    assert(list.dynamic_state.dirty_flags == VKD3D_DYNAMIC_STATE_SCISSOR);
    assert(list.dynamic_state.scissors[0].offset.x == 0);
    assert(list.dynamic_state.scissors[0].extent.width == 100);
    assert(list.dynamic_state.scissors[1].extent.width == 0);
    assert(list.dynamic_state.scissors[1].extent.height == 0);
    assert(list.dynamic_state.scissors[2].extent.width == 64);

    /* Identical call keeps dirty_flags clear. */
    list.dynamic_state.dirty_flags = 0;
    d3d12_command_list_RSSetScissorRects(&list, 3, rects);
    assert(list.dynamic_state.dirty_flags == 0);

    /* Shrinking scissor count zeroes trailing rects and marks dirty. */
    d3d12_command_list_RSSetScissorRects(&list, 1, rects);
    assert(list.dynamic_state.scissor_count == 1);
    assert(list.dynamic_state.dirty_flags == VKD3D_DYNAMIC_STATE_SCISSOR);
    assert(list.dynamic_state.scissors[1].offset.x == 0);
    assert(list.dynamic_state.scissors[1].offset.y == 0);
    assert(list.dynamic_state.scissors[2].extent.width == 0);
    assert(list.dynamic_state.scissors[2].extent.height == 0);
}

static void test_va_map_small_entries_spinlock(void)
{
    struct vkd3d_va_map va_map;
    struct vkd3d_unique_resource resources[40];
    unsigned int i;

    memset(&va_map, 0, sizeof(va_map));
    pthread_mutex_init(&va_map.mutex, NULL);
    spinlock_init(&va_map.small_entries_lock);

    /* Insert out of order across multiple array resizes (initial 16 -> 32 -> 64). */
    for (i = 0; i < ARRAY_SIZE(resources); ++i)
    {
        unsigned int slot = (i * 17u) % ARRAY_SIZE(resources);
        resources[slot].va = 0x10000ull + (VkDeviceAddress)slot * 0x1000ull;
        resources[slot].size = 0x800ull;
        vkd3d_va_map_insert(&va_map, &resources[slot]);
    }

    assert(va_map.small_entries_count == ARRAY_SIZE(resources));
    for (i = 0; i < ARRAY_SIZE(resources); ++i)
    {
        assert(vkd3d_va_map_deref(&va_map, resources[i].va) == &resources[i]);
        assert(vkd3d_va_map_deref(&va_map, resources[i].va + 0x7ffull) == &resources[i]);
        assert(vkd3d_va_map_deref(&va_map, resources[i].va + 0x800ull) == NULL);
    }

    /* Remove even entries and verify odd entries remain searchable. */
    for (i = 0; i < ARRAY_SIZE(resources); i += 2)
        vkd3d_va_map_remove(&va_map, &resources[i]);

    assert(va_map.small_entries_count == ARRAY_SIZE(resources) / 2);
    for (i = 0; i < ARRAY_SIZE(resources); ++i)
    {
        if (i % 2 == 0)
            assert(vkd3d_va_map_deref(&va_map, resources[i].va) == NULL);
        else
            assert(vkd3d_va_map_deref(&va_map, resources[i].va) == &resources[i]);
    }

    vkd3d_free(va_map.small_entries);
    pthread_mutex_destroy(&va_map.mutex);
}

int main(void)
{
    test_barrier_batch_acquire_release();
    test_root_constants_single_pass();
    test_scissor_rects_no_memset();
    test_va_map_small_entries_spinlock();
    printf("All NoFP & chkstk elimination host tests passed.\n");
    return 0;
}
"""


class NoFPAndChkstkTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.command_text = COMMAND_C.read_text()
        cls.va_map_text = VA_MAP_C.read_text()
        cls.meson_text = MESON_BUILD.read_text()

    def test_zero_stack_barrier_batch_locals(self):
        matches = re.findall(r"^\s+struct d3d12_command_list_barrier_batch\s+[a-zA-Z_]\w*\s*;", self.command_text, re.MULTILINE)
        self.assertEqual(matches, [], f"Found stack-allocated barrier_batch locals: {matches}")

    def test_ndebug_defined_for_release(self):
        self.assertIn("add_project_arguments('-DNDEBUG'", self.meson_text)

    def test_va_map_uses_small_entries_spinlock(self):
        fn = extract(self.va_map_text, r"^static inline struct vkd3d_unique_resource \*vkd3d_va_map_deref_mutable\(.*?^\}")
        self.assertIn("spinlock_acquire(&va_map->small_entries_lock)", fn)
        self.assertNotIn("pthread_mutex_lock", fn)

    def test_extracted_helpers_runtime(self):
        extracted = "".join([
            extract(self.command_text, r"^static inline struct d3d12_command_list_barrier_batch \*d3d12_command_list_barrier_batch_acquire\(.*?^\}"),
            extract(self.command_text, r"^static inline void d3d12_command_list_barrier_batch_release\(.*?^\}"),
            extract(self.command_text, r"^static void d3d12_command_list_set_root_constants\(.*?^\}"),
            extract(self.command_text, r"^static void STDMETHODCALLTYPE d3d12_command_list_RSSetScissorRects\(.*?^\}"),
            extract(self.va_map_text, r"^static struct vkd3d_unique_resource \*vkd3d_va_map_find_small_entry\(.*?^\}"),
            extract(self.va_map_text, r"^void vkd3d_va_map_insert\(.*?^\}"),
            extract(self.va_map_text, r"^void vkd3d_va_map_remove\(.*?^\}"),
            extract(self.va_map_text, r"^static inline struct vkd3d_unique_resource \*vkd3d_va_map_deref_mutable\(.*?^\}"),
            extract(self.va_map_text, r"^const struct vkd3d_unique_resource \*vkd3d_va_map_deref\(.*?^\}"),
        ])

        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "extracted_nofp.h").write_text(extracted)
            (out / "harness.c").write_text(HARNESS)

            cc = shlex.split(os.environ.get("CC", "cc"))

            exe_o2 = out / "test_nofp_o2"
            subprocess.run([
                *cc, "-O2", "-std=c11", "-pthread",
                "-Wall", "-Wextra", "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                "-I", directory,
                "-I", str(REPO / "include" / "private"),
                str(out / "harness.c"), "-o", str(exe_o2),
            ], check=True)
            subprocess.run([str(exe_o2)], cwd=out, check=True)

            exe_san = out / "test_nofp_san"
            san = subprocess.run([
                *cc, "-O1", "-g", "-std=c11", "-pthread",
                "-fsanitize=address,undefined", "-fno-omit-frame-pointer",
                "-Wall", "-Wextra", "-Wno-unused-parameter", "-Werror", "-UNDEBUG",
                "-I", directory,
                "-I", str(REPO / "include" / "private"),
                str(out / "harness.c"), "-o", str(exe_san),
            ], capture_output=True, text=True)
            if san.returncode == 0:
                subprocess.run([str(exe_san)], cwd=out, check=True)


if __name__ == "__main__":
    unittest.main()
