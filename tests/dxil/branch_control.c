/* Exercise DXIL branch-control option selection extracted from libs/vkd3d-shader/dxil.c. */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <dxil_spirv_c.h>

#include "records.h"

#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#define WARN(...) ((void)0)
#define ERR(...) ((void)0)

struct vkd3d_shader_interface_info
{
    unsigned int flags;
};

struct mock_converter
{
    unsigned int branch_control_calls;
    dxil_spv_option_branch_control branch_control;
    unsigned int invariant_position_calls;
    unsigned int subgroup_size_calls;
    unsigned int shader_quirk_calls;
    unsigned int descriptor_heap_robustness_calls;
    dxil_spv_option fail_option;
    bool fail_on_option;
};

dxil_spv_result dxil_spv_converter_add_option(dxil_spv_converter converter,
        const dxil_spv_option_base *option)
{
    struct mock_converter *mock = (struct mock_converter *)converter;

    if (mock->fail_on_option && option->type == mock->fail_option)
        return DXIL_SPV_ERROR_UNSUPPORTED_FEATURE;

    switch (option->type)
    {
        case DXIL_SPV_OPTION_BRANCH_CONTROL:
            mock->branch_control = *(const dxil_spv_option_branch_control *)option;
            mock->branch_control_calls++;
            break;
        case DXIL_SPV_OPTION_INVARIANT_POSITION:
            mock->invariant_position_calls++;
            break;
        case DXIL_SPV_OPTION_FORCE_SUBGROUP_SIZE:
            mock->subgroup_size_calls++;
            break;
        case DXIL_SPV_OPTION_SHADER_QUIRK:
            mock->shader_quirk_calls++;
            break;
        case DXIL_SPV_OPTION_DESCRIPTOR_HEAP_ROBUSTNESS:
            mock->descriptor_heap_robustness_calls++;
            break;
        default:
            break;
    }

    return DXIL_SPV_SUCCESS;
}

#include "functions.h"

static void test_default_preserves_shader_metadata(void)
{
    struct vkd3d_shader_interface_info iface = { 0 };
    struct mock_converter mock;

    memset(&mock, 0, sizeof(mock));
    assert(vkd3d_dxil_converter_set_quirks((dxil_spv_converter)&mock, &iface, 0));
    assert(mock.branch_control_calls == 1);
    assert(mock.branch_control.use_shader_metadata == DXIL_SPV_TRUE);
    assert(mock.branch_control.force_loop == DXIL_SPV_FALSE);
    assert(mock.branch_control.force_unroll == DXIL_SPV_FALSE);
    assert(mock.branch_control.force_flatten == DXIL_SPV_FALSE);
    assert(mock.branch_control.force_branch == DXIL_SPV_FALSE);
}

static void test_force_loop_does_not_enable_shader_metadata(void)
{
    struct vkd3d_shader_interface_info iface = { 0 };
    struct mock_converter mock;

    memset(&mock, 0, sizeof(mock));
    assert(vkd3d_dxil_converter_set_quirks((dxil_spv_converter)&mock, &iface,
            VKD3D_SHADER_QUIRK_FORCE_LOOP));
    assert(mock.branch_control_calls == 1);
    assert(mock.branch_control.force_loop == DXIL_SPV_TRUE);
    assert(mock.branch_control.use_shader_metadata == DXIL_SPV_FALSE);
    assert(mock.branch_control.force_unroll == DXIL_SPV_FALSE);
    assert(mock.branch_control.force_flatten == DXIL_SPV_FALSE);
    assert(mock.branch_control.force_branch == DXIL_SPV_FALSE);
}

static void test_other_quirks_keep_shader_metadata_enabled(void)
{
    struct vkd3d_shader_interface_info iface = { VKD3D_SHADER_INTERFACE_RAW_VA_ALIAS_DESCRIPTOR_BUFFER };
    struct mock_converter mock;
    vkd3d_shader_quirks_t quirks =
            VKD3D_SHADER_QUIRK_INVARIANT_POSITION |
            VKD3D_SHADER_QUIRK_FORCE_SUBGROUP_SIZE_1 |
            VKD3D_SHADER_QUIRK_FIXUP_RSQRT_INF_NAN |
            VKD3D_SHADER_QUIRK_DESCRIPTOR_HEAP_ROBUSTNESS;

    memset(&mock, 0, sizeof(mock));
    assert(vkd3d_dxil_converter_set_quirks((dxil_spv_converter)&mock, &iface, quirks));
    assert(mock.branch_control_calls == 1);
    assert(mock.branch_control.use_shader_metadata == DXIL_SPV_TRUE);
    assert(mock.branch_control.force_loop == DXIL_SPV_FALSE);
    assert(mock.invariant_position_calls == 1);
    assert(mock.subgroup_size_calls == 1);
    assert(mock.shader_quirk_calls == 1);
    assert(mock.descriptor_heap_robustness_calls == 1);
}

static void test_force_loop_with_other_quirks(void)
{
    struct vkd3d_shader_interface_info iface = { 0 };
    struct mock_converter mock;
    vkd3d_shader_quirks_t quirks =
            VKD3D_SHADER_QUIRK_FORCE_LOOP |
            VKD3D_SHADER_QUIRK_INVARIANT_POSITION;

    memset(&mock, 0, sizeof(mock));
    assert(vkd3d_dxil_converter_set_quirks((dxil_spv_converter)&mock, &iface, quirks));
    assert(mock.branch_control_calls == 1);
    assert(mock.branch_control.force_loop == DXIL_SPV_TRUE);
    assert(mock.branch_control.use_shader_metadata == DXIL_SPV_FALSE);
    assert(mock.invariant_position_calls == 1);
}

static void test_branch_control_option_error_propagates(void)
{
    struct vkd3d_shader_interface_info iface = { 0 };
    struct mock_converter mock;

    memset(&mock, 0, sizeof(mock));
    mock.fail_on_option = true;
    mock.fail_option = DXIL_SPV_OPTION_BRANCH_CONTROL;
    assert(!vkd3d_dxil_converter_set_quirks((dxil_spv_converter)&mock, &iface, 0));
    assert(mock.branch_control_calls == 0);
}

int main(void)
{
    test_default_preserves_shader_metadata();
    test_force_loop_does_not_enable_shader_metadata();
    test_other_quirks_keep_shader_metadata_enabled();
    test_force_loop_with_other_quirks();
    test_branch_control_option_error_propagates();
    return 0;
}
