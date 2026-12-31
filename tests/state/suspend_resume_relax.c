#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define STDMETHODCALLTYPE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))

#define WARN(...) do {} while (0)
#define TRACE(...) do {} while (0)
#define VKD3D_BREADCRUMB_COOKIE(x) ((void)(x))
#define VKD3D_BREADCRUMB_AUX32(x) ((void)(x))
#define VKD3D_BREADCRUMB_TAG(x) ((void)(x))

typedef uint32_t UINT;
typedef uint32_t VkFormat;
typedef uint32_t VkImageAspectFlags;
typedef uint32_t VkResolveModeFlagBits;
typedef uint32_t VkAttachmentLoadOp;
typedef uint32_t VkAttachmentStoreOp;
typedef uint32_t D3D12_RENDER_PASS_FLAGS;

enum
{
    VK_FORMAT_UNDEFINED = 0,
    VK_IMAGE_ASPECT_COLOR_BIT = 0x1,
    VK_IMAGE_ASPECT_DEPTH_BIT = 0x2,
    VK_IMAGE_ASPECT_STENCIL_BIT = 0x4,
    VK_RESOLVE_MODE_NONE = 0,
    VK_ATTACHMENT_LOAD_OP_LOAD = 0,
    VK_ATTACHMENT_LOAD_OP_CLEAR = 1,
    VK_ATTACHMENT_LOAD_OP_DONT_CARE = 2,
    VK_ATTACHMENT_STORE_OP_STORE = 0,
    VK_ATTACHMENT_STORE_OP_DONT_CARE = 1,
    VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT = 0x8000,
};

struct d3d12_device
{
    struct
    {
        bool tiler_suspend_resume_relax_load_store_op;
    } workarounds;
};

/* Minimal D3D12 / command-list stubs for d3d12_command_list_BeginRenderPass(). */
enum
{
    D3D12_RENDER_PASS_FLAG_NONE = 0,
    D3D12_RENDER_PASS_FLAG_SUSPENDING_PASS = 0x2,
    D3D12_RENDER_PASS_FLAG_RESUMING_PASS = 0x4,
};

enum
{
    D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_DISCARD = 0,
    D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_PRESERVE = 1,
    D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_CLEAR = 2,
    D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_NO_ACCESS = 3,
};

enum
{
    D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_DISCARD = 0,
    D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_PRESERVE = 1,
    D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_RESOLVE = 2,
    D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_NO_ACCESS = 3,
};

typedef struct D3D12_CPU_DESCRIPTOR_HANDLE
{
    uintptr_t ptr;
} D3D12_CPU_DESCRIPTOR_HANDLE;

typedef struct D3D12_CLEAR_VALUE
{
    uint32_t Format;
    union
    {
        float Color[4];
        struct
        {
            float Depth;
            uint8_t Stencil;
        } DepthStencil;
    };
} D3D12_CLEAR_VALUE;

typedef struct D3D12_RENDER_PASS_BEGINNING_ACCESS
{
    uint32_t Type;
    struct
    {
        D3D12_CLEAR_VALUE ClearValue;
    } Clear;
} D3D12_RENDER_PASS_BEGINNING_ACCESS;

typedef struct D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS
{
    uint32_t ResolveMode;
} D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS;

typedef struct D3D12_RENDER_PASS_ENDING_ACCESS
{
    uint32_t Type;
    D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS Resolve;
} D3D12_RENDER_PASS_ENDING_ACCESS;

typedef struct D3D12_RENDER_PASS_RENDER_TARGET_DESC
{
    D3D12_CPU_DESCRIPTOR_HANDLE cpuDescriptor;
    D3D12_RENDER_PASS_BEGINNING_ACCESS BeginningAccess;
    D3D12_RENDER_PASS_ENDING_ACCESS EndingAccess;
} D3D12_RENDER_PASS_RENDER_TARGET_DESC;

typedef struct D3D12_RENDER_PASS_DEPTH_STENCIL_DESC
{
    D3D12_CPU_DESCRIPTOR_HANDLE cpuDescriptor;
    D3D12_RENDER_PASS_BEGINNING_ACCESS DepthBeginningAccess;
    D3D12_RENDER_PASS_BEGINNING_ACCESS StencilBeginningAccess;
    D3D12_RENDER_PASS_ENDING_ACCESS DepthEndingAccess;
    D3D12_RENDER_PASS_ENDING_ACCESS StencilEndingAccess;
} D3D12_RENDER_PASS_DEPTH_STENCIL_DESC;

typedef union VkClearColorValue
{
    float float32[4];
} VkClearColorValue;

typedef struct VkClearDepthStencilValue
{
    float depth;
    uint32_t stencil;
} VkClearDepthStencilValue;

typedef union VkClearValue
{
    VkClearColorValue color;
    VkClearDepthStencilValue depthStencil;
} VkClearValue;

typedef struct VkRenderingAttachmentInfo
{
    VkAttachmentLoadOp loadOp;
    VkAttachmentStoreOp storeOp;
    VkResolveModeFlagBits resolveMode;
    VkClearValue clearValue;
} VkRenderingAttachmentInfo;

struct vkd3d_format
{
    VkFormat vk_format;
    VkImageAspectFlags vk_aspect_mask;
};

struct vkd3d_view
{
    struct
    {
        uint32_t index;
    } cookie;
};

struct d3d12_rtv_desc
{
    void *resource;
    struct vkd3d_view *view;
    const struct vkd3d_format *format;
};

struct d3d12_command_list
{
    struct d3d12_device *device;
    bool is_inside_render_pass;
    D3D12_RENDER_PASS_FLAGS render_pass_flags;
    struct d3d12_rtv_desc rtvs[8];
    struct d3d12_rtv_desc dsv;
    struct
    {
        struct
        {
            bool block_resume;
        } suspend_resume;
    } cmd;
    struct
    {
        struct
        {
            uint32_t colorAttachmentCount;
        } info;
        VkRenderingAttachmentInfo rtv[8];
        VkRenderingAttachmentInfo depth;
        VkRenderingAttachmentInfo stencil;
        bool has_pending_render_pass_load_store_work;
    } rendering_info;
};

typedef struct d3d12_command_list d3d12_command_list_iface;

static struct d3d12_command_list *impl_from_ID3D12GraphicsCommandList(d3d12_command_list_iface *iface)
{
    return iface;
}

static void cp_view_other(struct d3d12_command_list *list) { (void)list; }
static void d3d12_command_list_flush_dgc_batch(struct d3d12_command_list *list) { (void)list; }
static void d3d12_command_list_check_render_pass_validation(struct d3d12_command_list *list,
        const char *msg, bool clear) { (void)list; (void)msg; (void)clear; }
static void d3d12_command_list_end_current_render_pass(struct d3d12_command_list *list, bool keep)
{ (void)list; (void)keep; }
static void d3d12_command_list_flush_pending_uav_dst_barrier(struct d3d12_command_list *list, uint32_t stage)
{ (void)list; (void)stage; }
static void d3d12_command_list_debug_mark_begin_region(struct d3d12_command_list *list, const char *name)
{ (void)list; (void)name; }
static void d3d12_command_list_debug_mark_end_region(struct d3d12_command_list *list) { (void)list; }
static void d3d12_command_list_recompute_fb_size(struct d3d12_command_list *list) { (void)list; }
static void d3d12_command_list_invalidate_ds_state(struct d3d12_command_list *list, VkFormat prev)
{ (void)list; (void)prev; }

static bool d3d12_render_pass_beginning_access_binds_to_rasterizer(uint32_t type,
        D3D12_RENDER_PASS_FLAGS flags, VkImageAspectFlags aspect)
{
    (void)flags;
    (void)aspect;
    return type != D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_NO_ACCESS;
}

static bool d3d12_render_pass_ending_access_discards(const D3D12_RENDER_PASS_ENDING_ACCESS *access)
{
    return access->Type == D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_DISCARD;
}

static struct d3d12_rtv_desc *d3d12_rtv_desc_from_cpu_handle(D3D12_CPU_DESCRIPTOR_HANDLE h)
{
    return (struct d3d12_rtv_desc *)h.ptr;
}

static void d3d12_command_list_load_render_pass_rtv(struct d3d12_command_list *list,
        const struct d3d12_rtv_desc *desc, const D3D12_RENDER_PASS_RENDER_TARGET_DESC *rt)
{ (void)list; (void)desc; (void)rt; }

static void d3d12_command_list_load_render_pass_dsv(struct d3d12_command_list *list,
        const struct d3d12_rtv_desc *desc, const D3D12_RENDER_PASS_DEPTH_STENCIL_DESC *dsv)
{ (void)list; (void)desc; (void)dsv; }

static void vk_clear_color_value_from_d3d12(VkClearColorValue *dst, const D3D12_CLEAR_VALUE *src)
{
    memcpy(dst->float32, src->Color, sizeof(dst->float32));
}

static void vk_clear_depth_stencil_value_from_d3d12(VkClearDepthStencilValue *dst,
        const D3D12_CLEAR_VALUE *depth, const D3D12_CLEAR_VALUE *stencil)
{
    dst->depth = depth->DepthStencil.Depth;
    dst->stencil = stencil->DepthStencil.Stencil;
}

static bool d3d12_command_list_add_render_pass_resolve(struct d3d12_command_list *list,
        const struct d3d12_rtv_desc *desc, const D3D12_RENDER_PASS_BEGINNING_ACCESS *begin,
        const D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS *resolve,
        VkImageAspectFlags aspect, D3D12_RENDER_PASS_FLAGS flags, bool indep_none, bool indep)
{
    (void)list; (void)desc; (void)begin; (void)resolve;
    (void)aspect; (void)flags; (void)indep_none; (void)indep;
    return false;
}

static void d3d12_command_list_setup_render_pass_attachment_resolve(struct d3d12_command_list *list,
        VkRenderingAttachmentInfo *att,
        const D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS *resolve,
        VkImageAspectFlags aspect)
{ (void)list; (void)att; (void)resolve; (void)aspect; }

#include "extracted_sr.h"

static void test_multi_rt_relaxed_resume(void)
{
    struct d3d12_device dev;
    struct d3d12_command_list list;
    struct vkd3d_view views[4];
    struct d3d12_rtv_desc rtv_descs[4];
    int dummy_res = 1;

    memset(&dev, 0, sizeof(dev));
    dev.workarounds.tiler_suspend_resume_relax_load_store_op = true;

    for (unsigned int i = 0; i < 4; ++i)
    {
        views[i].cookie.index = i + 1;
        rtv_descs[i].resource = &dummy_res;
        rtv_descs[i].view = &views[i];
        rtv_descs[i].format = NULL;
    }

    /* 1. Exact-size 2-RT heap array: old rt[i] read render_targets[2] (OOB under ASan). */
    {
        D3D12_RENDER_PASS_RENDER_TARGET_DESC *rts = malloc(2 * sizeof(*rts));
        assert(rts != NULL);
        memset(rts, 0, 2 * sizeof(*rts));
        rts[0].cpuDescriptor.ptr = (uintptr_t)&rtv_descs[0];
        rts[0].BeginningAccess.Type = D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_PRESERVE;
        rts[0].EndingAccess.Type = D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_PRESERVE;
        rts[1].cpuDescriptor.ptr = (uintptr_t)&rtv_descs[1];
        rts[1].BeginningAccess.Type = D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_CLEAR;
        rts[1].BeginningAccess.Clear.ClearValue.Color[0] = 0.25f;
        rts[1].BeginningAccess.Clear.ClearValue.Color[1] = 0.50f;
        rts[1].BeginningAccess.Clear.ClearValue.Color[2] = 0.75f;
        rts[1].BeginningAccess.Clear.ClearValue.Color[3] = 1.00f;
        rts[1].EndingAccess.Type = D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_DISCARD;

        memset(&list, 0, sizeof(list));
        list.device = &dev;
        for (unsigned int i = 0; i < 2; ++i)
        {
            list.rendering_info.rtv[i].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
            list.rendering_info.rtv[i].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        }

        d3d12_command_list_BeginRenderPass(&list, 2, rts, NULL,
                D3D12_RENDER_PASS_FLAG_RESUMING_PASS);

        assert(list.rendering_info.info.colorAttachmentCount == 2);
        assert(list.rendering_info.rtv[0].loadOp == VK_ATTACHMENT_LOAD_OP_LOAD);
        assert(list.rendering_info.rtv[0].storeOp == VK_ATTACHMENT_STORE_OP_STORE);
        assert(list.rendering_info.rtv[1].loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR);
        assert(list.rendering_info.rtv[1].clearValue.color.float32[0] == 0.25f);
        assert(list.rendering_info.rtv[1].clearValue.color.float32[1] == 0.50f);
        assert(list.rendering_info.rtv[1].clearValue.color.float32[2] == 0.75f);
        assert(list.rendering_info.rtv[1].clearValue.color.float32[3] == 1.00f);
        assert(list.rendering_info.rtv[1].storeOp == VK_ATTACHMENT_STORE_OP_DONT_CARE);

        /* With relaxation disabled, loadOp and storeOp remain untouched on RESUMING. */
        dev.workarounds.tiler_suspend_resume_relax_load_store_op = false;
        memset(&list, 0, sizeof(list));
        list.device = &dev;
        for (unsigned int i = 0; i < 2; ++i)
        {
            list.rendering_info.rtv[i].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
            list.rendering_info.rtv[i].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        }
        d3d12_command_list_BeginRenderPass(&list, 2, rts, NULL,
                D3D12_RENDER_PASS_FLAG_RESUMING_PASS);
        for (unsigned int i = 0; i < 2; ++i)
        {
            assert(list.rendering_info.rtv[i].loadOp == VK_ATTACHMENT_LOAD_OP_LOAD);
            assert(list.rendering_info.rtv[i].storeOp == VK_ATTACHMENT_STORE_OP_STORE);
        }
        dev.workarounds.tiler_suspend_resume_relax_load_store_op = true;

        free(rts);
    }

    /* 2. Exact-size 4-RT heap array with distinct per-RT BeginningAccess and EndingAccess. */
    {
        D3D12_RENDER_PASS_RENDER_TARGET_DESC *rts = malloc(4 * sizeof(*rts));
        assert(rts != NULL);
        memset(rts, 0, 4 * sizeof(*rts));
        for (unsigned int i = 0; i < 4; ++i)
            rts[i].cpuDescriptor.ptr = (uintptr_t)&rtv_descs[i];
        rts[0].BeginningAccess.Type = D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_CLEAR;
        rts[0].BeginningAccess.Clear.ClearValue.Color[0] = 0.1f;
        rts[0].EndingAccess.Type = D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_PRESERVE;
        rts[1].BeginningAccess.Type = D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_DISCARD;
        rts[1].EndingAccess.Type = D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_DISCARD;
        rts[2].BeginningAccess.Type = D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_PRESERVE;
        rts[2].EndingAccess.Type = D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_PRESERVE;
        rts[3].BeginningAccess.Type = D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_CLEAR;
        rts[3].BeginningAccess.Clear.ClearValue.Color[0] = 0.9f;
        rts[3].EndingAccess.Type = D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_DISCARD;

        memset(&list, 0, sizeof(list));
        list.device = &dev;
        for (unsigned int i = 0; i < 4; ++i)
        {
            list.rendering_info.rtv[i].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
            list.rendering_info.rtv[i].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        }

        d3d12_command_list_BeginRenderPass(&list, 4, rts, NULL,
                D3D12_RENDER_PASS_FLAG_RESUMING_PASS);

        assert(list.rendering_info.info.colorAttachmentCount == 4);
        assert(list.rendering_info.rtv[0].loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR);
        assert(list.rendering_info.rtv[0].clearValue.color.float32[0] == 0.1f);
        assert(list.rendering_info.rtv[0].storeOp == VK_ATTACHMENT_STORE_OP_STORE);
        assert(list.rendering_info.rtv[1].loadOp == VK_ATTACHMENT_LOAD_OP_DONT_CARE);
        assert(list.rendering_info.rtv[1].storeOp == VK_ATTACHMENT_STORE_OP_DONT_CARE);
        assert(list.rendering_info.rtv[2].loadOp == VK_ATTACHMENT_LOAD_OP_LOAD);
        assert(list.rendering_info.rtv[2].storeOp == VK_ATTACHMENT_STORE_OP_STORE);
        assert(list.rendering_info.rtv[3].loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR);
        assert(list.rendering_info.rtv[3].clearValue.color.float32[0] == 0.9f);
        assert(list.rendering_info.rtv[3].storeOp == VK_ATTACHMENT_STORE_OP_DONT_CARE);

        /* block_resume = true leaves loadOp untouched while keeping storeOp discard. */
        memset(&list, 0, sizeof(list));
        list.device = &dev;
        list.cmd.suspend_resume.block_resume = true;
        for (unsigned int i = 0; i < 4; ++i)
        {
            list.rendering_info.rtv[i].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
            list.rendering_info.rtv[i].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        }
        d3d12_command_list_BeginRenderPass(&list, 4, rts, NULL,
                D3D12_RENDER_PASS_FLAG_RESUMING_PASS);
        for (unsigned int i = 0; i < 4; ++i)
            assert(list.rendering_info.rtv[i].loadOp == VK_ATTACHMENT_LOAD_OP_LOAD);
        assert(list.rendering_info.rtv[0].storeOp == VK_ATTACHMENT_STORE_OP_STORE);
        assert(list.rendering_info.rtv[1].storeOp == VK_ATTACHMENT_STORE_OP_DONT_CARE);
        assert(list.rendering_info.rtv[2].storeOp == VK_ATTACHMENT_STORE_OP_STORE);
        assert(list.rendering_info.rtv[3].storeOp == VK_ATTACHMENT_STORE_OP_DONT_CARE);

        free(rts);
    }

    /* 3. Exact-size 2-RT heap array where rts[0] is NO_ACCESS so rt_index != i. */
    {
        D3D12_RENDER_PASS_RENDER_TARGET_DESC *rts = malloc(2 * sizeof(*rts));
        assert(rts != NULL);
        memset(rts, 0, 2 * sizeof(*rts));
        rts[0].cpuDescriptor.ptr = (uintptr_t)&rtv_descs[0];
        rts[0].BeginningAccess.Type = D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_NO_ACCESS;
        rts[0].EndingAccess.Type = D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_NO_ACCESS;
        rts[1].cpuDescriptor.ptr = (uintptr_t)&rtv_descs[1];
        rts[1].BeginningAccess.Type = D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_CLEAR;
        rts[1].BeginningAccess.Clear.ClearValue.Color[0] = 0.6f;
        rts[1].BeginningAccess.Clear.ClearValue.Color[1] = 0.7f;
        rts[1].BeginningAccess.Clear.ClearValue.Color[2] = 0.8f;
        rts[1].BeginningAccess.Clear.ClearValue.Color[3] = 0.9f;
        rts[1].EndingAccess.Type = D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_DISCARD;

        memset(&list, 0, sizeof(list));
        list.device = &dev;
        list.rendering_info.rtv[0].loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        list.rendering_info.rtv[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;

        d3d12_command_list_BeginRenderPass(&list, 2, rts, NULL,
                D3D12_RENDER_PASS_FLAG_RESUMING_PASS);

        assert(list.rendering_info.info.colorAttachmentCount == 1);
        assert(list.rendering_info.rtv[0].loadOp == VK_ATTACHMENT_LOAD_OP_CLEAR);
        assert(list.rendering_info.rtv[0].clearValue.color.float32[0] == 0.6f);
        assert(list.rendering_info.rtv[0].clearValue.color.float32[1] == 0.7f);
        assert(list.rendering_info.rtv[0].clearValue.color.float32[2] == 0.8f);
        assert(list.rendering_info.rtv[0].clearValue.color.float32[3] == 0.9f);
        assert(list.rendering_info.rtv[0].storeOp == VK_ATTACHMENT_STORE_OP_DONT_CARE);

        free(rts);
    }
}

int main(void)
{
    test_multi_rt_relaxed_resume();
    return 0;
}
