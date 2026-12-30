/* End-to-end verification that vkd3d_shader_compile_dxbc preserves DXIL [loop] and [branch]
 * metadata in emitted SPIR-V while keeping VKD3D_SHADER_QUIRK_FORCE_LOOP intact. */
#define VKD3D_DBG_CHANNEL VKD3D_DBG_CHANNEL_SHADER

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "vkd3d_common.h"
#include "vkd3d_shader.h"
#include "spirv/unified1/spirv.h"

#include "../shaders/sm_advanced/headers/cs_multisample_uav.h"
#include "../shaders/sm_advanced/headers/cs_quad_vote.h"

struct spirv_control_counts
{
    unsigned int loop_merges;
    unsigned int dont_unroll;
    unsigned int unroll;
    unsigned int selection_merges;
    unsigned int dont_flatten;
    unsigned int flatten;
};

static struct spirv_control_counts count_spirv_controls(const struct vkd3d_shader_code *spirv)
{
    struct spirv_control_counts counts;
    const uint32_t *words = spirv->code;
    size_t word_count = spirv->size / sizeof(uint32_t);
    size_t i;

    memset(&counts, 0, sizeof(counts));
    assert(spirv->size >= 5 * sizeof(uint32_t));
    assert((spirv->size % sizeof(uint32_t)) == 0);
    assert(words[0] == SpvMagicNumber);

    for (i = 5; i < word_count; )
    {
        uint32_t wc = words[i] >> 16;
        uint32_t op = words[i] & 0xffffu;

        assert(wc >= 1 && i + wc <= word_count);
        if (op == SpvOpLoopMerge)
        {
            uint32_t mask;

            assert(wc >= 4);
            mask = words[i + 3];
            counts.loop_merges++;
            if (mask & SpvLoopControlDontUnrollMask)
                counts.dont_unroll++;
            if (mask & SpvLoopControlUnrollMask)
                counts.unroll++;
        }
        else if (op == SpvOpSelectionMerge)
        {
            uint32_t mask;

            assert(wc >= 3);
            mask = words[i + 2];
            counts.selection_merges++;
            if (mask & SpvSelectionControlDontFlattenMask)
                counts.dont_flatten++;
            if (mask & SpvSelectionControlFlattenMask)
                counts.flatten++;
        }

        i += wc;
    }

    return counts;
}

static struct spirv_control_counts compile_compute_dxil(const void *code, size_t size,
        const struct vkd3d_shader_resource_binding *bindings, unsigned int binding_count,
        vkd3d_shader_quirks_t default_quirks)
{
    static const enum vkd3d_shader_target_extension target_extensions[] =
    {
        VKD3D_SHADER_TARGET_EXTENSION_READ_STORAGE_IMAGE_WITHOUT_FORMAT,
        VKD3D_SHADER_TARGET_EXTENSION_SCALAR_BLOCK_LAYOUT,
    };
    struct vkd3d_shader_quirk_info quirk_info;
    struct vkd3d_shader_compile_arguments compile_args;
    struct vkd3d_shader_interface_info iface;
    struct vkd3d_shader_code dxbc, spirv;
    struct spirv_control_counts counts;
    int ret;

    memset(&quirk_info, 0, sizeof(quirk_info));
    quirk_info.default_quirks = default_quirks;

    memset(&compile_args, 0, sizeof(compile_args));
    compile_args.target = VKD3D_SHADER_TARGET_SPIRV_VULKAN_1_0;
    compile_args.target_extensions = target_extensions;
    compile_args.target_extension_count = ARRAY_SIZE(target_extensions);
    compile_args.min_subgroup_size = 32;
    compile_args.max_subgroup_size = 32;
    compile_args.quirks = &quirk_info;
    compile_args.nv_shader_extn_uav_slot = UINT32_MAX;

    memset(&iface, 0, sizeof(iface));
    iface.min_ssbo_alignment = 16;
    iface.bindings = bindings;
    iface.binding_count = binding_count;
    iface.stage = VK_SHADER_STAGE_COMPUTE_BIT;
    iface.descriptor_size_cbv_srv_uav = 32;
    iface.descriptor_size_sampler = 32;

    memset(&dxbc, 0, sizeof(dxbc));
    dxbc.code = code;
    dxbc.size = size;

    memset(&spirv, 0, sizeof(spirv));
    ret = vkd3d_shader_compile_dxbc(&dxbc, &spirv, NULL, 0, &iface, &compile_args);
    assert(ret == VKD3D_OK);

    counts = count_spirv_controls(&spirv);
    vkd3d_shader_free_shader_code(&spirv);
    return counts;
}

static void test_multisample_uav_loop_metadata(void)
{
    static const struct vkd3d_shader_resource_binding bindings[] =
    {
        {
            .type = VKD3D_SHADER_DESCRIPTOR_TYPE_UAV,
            .register_space = 0,
            .register_index = 0,
            .register_count = 3,
            .shader_visibility = VKD3D_SHADER_VISIBILITY_ALL,
            .flags = VKD3D_SHADER_BINDING_FLAG_IMAGE | VKD3D_SHADER_BINDING_FLAG_BUFFER,
            .binding = { 0, 0 },
        },
    };
    struct spirv_control_counts c;

    /* Default compilation preserves HLSL [loop] (!llvm.loop.unroll.disable). */
    c = compile_compute_dxil(cs_multisample_uav_code_dxil, sizeof(cs_multisample_uav_code_dxil),
            bindings, ARRAY_SIZE(bindings), 0);
    assert(c.loop_merges >= 1);
    assert(c.dont_unroll >= 1);
    assert(c.unroll == 0);

    /* FORCE_LOOP also preserves DontUnroll on loops. */
    c = compile_compute_dxil(cs_multisample_uav_code_dxil, sizeof(cs_multisample_uav_code_dxil),
            bindings, ARRAY_SIZE(bindings), VKD3D_SHADER_QUIRK_FORCE_LOOP);
    assert(c.loop_merges >= 1);
    assert(c.dont_unroll == c.loop_merges);
    assert(c.unroll == 0);
}

static void test_quad_vote_branch_metadata(void)
{
    static const struct vkd3d_shader_resource_binding bindings[] =
    {
        {
            .type = VKD3D_SHADER_DESCRIPTOR_TYPE_SRV,
            .register_space = 0,
            .register_index = 0,
            .register_count = 1,
            .shader_visibility = VKD3D_SHADER_VISIBILITY_ALL,
            .flags = VKD3D_SHADER_BINDING_FLAG_BUFFER,
            .binding = { 0, 0 },
        },
        {
            .type = VKD3D_SHADER_DESCRIPTOR_TYPE_UAV,
            .register_space = 0,
            .register_index = 0,
            .register_count = 1,
            .shader_visibility = VKD3D_SHADER_VISIBILITY_ALL,
            .flags = VKD3D_SHADER_BINDING_FLAG_BUFFER,
            .binding = { 0, 1 },
        },
    };
    struct spirv_control_counts c;

    /* Default compilation preserves HLSL [branch] (!dx.controlflow.hints = 1). */
    c = compile_compute_dxil(cs_quad_vote_code_dxil, sizeof(cs_quad_vote_code_dxil),
            bindings, ARRAY_SIZE(bindings), 0);
    assert(c.selection_merges >= 1);
    assert(c.dont_flatten >= 1);
    assert(c.flatten == 0);

    /* With FORCE_LOOP, use_shader_metadata stays off so llvm.loop.unroll.full cannot override FORCE_LOOP. */
    c = compile_compute_dxil(cs_quad_vote_code_dxil, sizeof(cs_quad_vote_code_dxil),
            bindings, ARRAY_SIZE(bindings), VKD3D_SHADER_QUIRK_FORCE_LOOP);
    assert(c.selection_merges >= 1);
    assert(c.dont_flatten == 0);
    assert(c.flatten == 0);
}

int main(void)
{
    test_multisample_uav_loop_metadata();
    test_quad_vote_branch_metadata();
    return 0;
}
