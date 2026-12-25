/*
 * Copyright 2016-2017 Józef Kucia for CodeWeavers
 * Copyright 2020-2021 Philip Rebohle for Valve Corporation
 * Copyright 2020-2021 Joshua Ashton for Valve Corporation
 * Copyright 2020-2021 Hans-Kristian Arntzen for Valve Corporation
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA
 */

#define VKD3D_DBG_CHANNEL VKD3D_DBG_CHANNEL_API
#include "d3d12_crosstest.h"

void test_queue_wait(void)
{
    D3D12_TEXTURE_COPY_LOCATION dst_location, src_location;
    ID3D12GraphicsCommandList *command_list;
    ID3D12Resource *readback_buffer, *cb;
    ID3D12CommandQueue *queue, *queue2;
    D3D12_RESOURCE_DESC resource_desc;
    uint64_t row_pitch, buffer_size;
    struct test_context_desc desc;
    struct resource_readback rb;
    ID3D12Fence *fence, *fence2;
    struct test_context context;
    ID3D12Device *device;
    unsigned int ret;
    uint64_t value;
    float color[4];
    HANDLE event;
    HRESULT hr;

    static const float blue[] = {0.0f, 0.0f, 1.0f, 1.0f};
    static const float green[] = {0.0f, 1.0f, 0.0f, 1.0f};
    static const float white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    static const DWORD ps_code[] =
    {
#if 0
        float4 color;

        float4 main(float4 position : SV_POSITION) : SV_Target
        {
            return color;
        }
#endif
        0x43425844, 0xd18ead43, 0x8b8264c1, 0x9c0a062d, 0xfc843226, 0x00000001, 0x000000e0, 0x00000003,
        0x0000002c, 0x00000060, 0x00000094, 0x4e475349, 0x0000002c, 0x00000001, 0x00000008, 0x00000020,
        0x00000000, 0x00000001, 0x00000003, 0x00000000, 0x0000000f, 0x505f5653, 0x5449534f, 0x004e4f49,
        0x4e47534f, 0x0000002c, 0x00000001, 0x00000008, 0x00000020, 0x00000000, 0x00000000, 0x00000003,
        0x00000000, 0x0000000f, 0x545f5653, 0x65677261, 0xabab0074, 0x58454853, 0x00000044, 0x00000050,
        0x00000011, 0x0100086a, 0x04000059, 0x00208e46, 0x00000000, 0x00000001, 0x03000065, 0x001020f2,
        0x00000000, 0x06000036, 0x001020f2, 0x00000000, 0x00208e46, 0x00000000, 0x00000000, 0x0100003e,
    };
    static const D3D12_SHADER_BYTECODE ps = {ps_code, sizeof(ps_code)};

    memset(&desc, 0, sizeof(desc));
    desc.no_root_signature = true;
    if (!init_test_context(&context, &desc))
        return;
    device = context.device;
    command_list = context.list;
    queue = context.queue;

    queue2 = create_command_queue(device, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_QUEUE_PRIORITY_NORMAL);

    event = create_event();
    ok(event, "Failed to create event.\n");

    hr = ID3D12Device_CreateFence(device, 1, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void **)&fence);
    ok(hr == S_OK, "Failed to create fence, hr %#x.\n", (int)hr);
    hr = ID3D12Device_CreateFence(device, 0, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void **)&fence2);
    ok(hr == S_OK, "Failed to create fence, hr %#x.\n", (int)hr);

    context.root_signature = create_cb_root_signature(context.device,
            0, D3D12_SHADER_VISIBILITY_PIXEL, D3D12_ROOT_SIGNATURE_FLAG_NONE);
    context.pipeline_state = create_pipeline_state(context.device,
            context.root_signature, context.render_target_desc.Format, NULL, &ps, NULL);

    cb = create_upload_buffer(device, sizeof(color), NULL);

    resource_desc = ID3D12Resource_GetDesc(context.render_target);

    row_pitch = align(resource_desc.Width * format_size(resource_desc.Format), D3D12_TEXTURE_DATA_PITCH_ALIGNMENT);
    buffer_size = row_pitch * resource_desc.Height;
    readback_buffer = create_readback_buffer(device, buffer_size);

    ID3D12GraphicsCommandList_ClearRenderTargetView(command_list, context.rtv, white, 0, NULL);
    ID3D12GraphicsCommandList_OMSetRenderTargets(command_list, 1, &context.rtv, false, NULL);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(command_list, context.root_signature);
    ID3D12GraphicsCommandList_SetPipelineState(command_list, context.pipeline_state);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(command_list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D12GraphicsCommandList_RSSetViewports(command_list, 1, &context.viewport);
    ID3D12GraphicsCommandList_RSSetScissorRects(command_list, 1, &context.scissor_rect);
    ID3D12GraphicsCommandList_SetGraphicsRootConstantBufferView(command_list, 0,
            ID3D12Resource_GetGPUVirtualAddress(cb));
    ID3D12GraphicsCommandList_DrawInstanced(command_list, 3, 1, 0, 0);

    transition_resource_state(command_list, context.render_target,
            D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);

    dst_location.pResource = readback_buffer;
    dst_location.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
    dst_location.PlacedFootprint.Offset = 0;
    dst_location.PlacedFootprint.Footprint.Format = resource_desc.Format;
    dst_location.PlacedFootprint.Footprint.Width = resource_desc.Width;
    dst_location.PlacedFootprint.Footprint.Height = resource_desc.Height;
    dst_location.PlacedFootprint.Footprint.Depth = 1;
    dst_location.PlacedFootprint.Footprint.RowPitch = row_pitch;
    src_location.pResource = context.render_target;
    src_location.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
    src_location.SubresourceIndex = 0;
    ID3D12GraphicsCommandList_CopyTextureRegion(command_list, &dst_location, 0, 0, 0, &src_location, NULL);

    transition_resource_state(command_list, context.render_target,
            D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);

    hr = ID3D12GraphicsCommandList_Close(command_list);
    ok(hr == S_OK, "Failed to close command list, hr %#x.\n", (int)hr);

    /* Wait() with signaled fence */
    update_buffer_data(cb, 0, sizeof(green), &green);
    queue_wait(queue, fence, 1);
    exec_command_list(queue, command_list);
    wait_queue_idle(device, queue);
    init_readback(&rb, readback_buffer, buffer_size, resource_desc.Width, resource_desc.Height, 1, row_pitch);
    check_readback_data_uint(&rb, NULL, 0xff00ff00, 0);
    release_resource_readback(&rb);

    /* Wait() before CPU signal */
    update_buffer_data(cb, 0, sizeof(blue), &blue);
    queue_wait(queue, fence, 2);
    exec_command_list(queue, command_list);
    queue_signal(queue, fence2, 1);
    hr = ID3D12Fence_SetEventOnCompletion(fence2, 1, event);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);
    ret = wait_event(event, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    init_readback(&rb, readback_buffer, buffer_size, resource_desc.Width, resource_desc.Height, 1, row_pitch);
    check_readback_data_uint(&rb, NULL, 0xff00ff00, 0);
    release_resource_readback(&rb);
    value = ID3D12Fence_GetCompletedValue(fence2);
    ok(value == 0, "Got unexpected value %"PRIu64".\n", value);

    hr = ID3D12Fence_Signal(fence, 2);
    ok(hr == S_OK, "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event, INFINITE);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    init_readback(&rb, readback_buffer, buffer_size, resource_desc.Width, resource_desc.Height, 1, row_pitch);
    check_readback_data_uint(&rb, NULL, 0xffff0000, 0);
    release_resource_readback(&rb);
    value = ID3D12Fence_GetCompletedValue(fence2);
    ok(value == 1, "Got unexpected value %"PRIu64".\n", value);

    /* Wait() before GPU signal */
    update_buffer_data(cb, 0, sizeof(green), &green);
    queue_wait(queue, fence, 3);
    exec_command_list(queue, command_list);
    queue_signal(queue, fence2, 2);
    hr = ID3D12Fence_SetEventOnCompletion(fence2, 2, event);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);
    ret = wait_event(event, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    init_readback(&rb, readback_buffer, buffer_size, resource_desc.Width, resource_desc.Height, 1, row_pitch);
    check_readback_data_uint(&rb, NULL, 0xffff0000, 0);
    release_resource_readback(&rb);
    value = ID3D12Fence_GetCompletedValue(fence2);
    ok(value == 1, "Got unexpected value %"PRIu64".\n", value);

    queue_signal(queue2, fence, 3);
    ret = wait_event(event, INFINITE);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    init_readback(&rb, readback_buffer, buffer_size, resource_desc.Width, resource_desc.Height, 1, row_pitch);
    check_readback_data_uint(&rb, NULL, 0xff00ff00, 0);
    release_resource_readback(&rb);
    value = ID3D12Fence_GetCompletedValue(fence2);
    ok(value == 2, "Got unexpected value %"PRIu64".\n", value);

    /* update constant buffer after Wait() */
    queue_wait(queue, fence, 5);
    exec_command_list(queue, command_list);
    hr = ID3D12Fence_Signal(fence, 4);
    ok(hr == S_OK, "Failed to signal fence, hr %#x.\n", (int)hr);
    update_buffer_data(cb, 0, sizeof(blue), &blue);
    hr = ID3D12Fence_Signal(fence, 5);
    ok(hr == S_OK, "Failed to signal fence, hr %#x.\n", (int)hr);
    wait_queue_idle(device, queue);
    init_readback(&rb, readback_buffer, buffer_size, resource_desc.Width, resource_desc.Height, 1, row_pitch);
    check_readback_data_uint(&rb, NULL, 0xffff0000, 0);
    release_resource_readback(&rb);

    hr = ID3D12Fence_Signal(fence, 6);
    ok(hr == S_OK, "Failed to signal fence, hr %#x.\n", (int)hr);
    update_buffer_data(cb, 0, sizeof(green), &green);
    exec_command_list(queue, command_list);
    wait_queue_idle(device, queue);
    init_readback(&rb, readback_buffer, buffer_size, resource_desc.Width, resource_desc.Height, 1, row_pitch);
    check_readback_data_uint(&rb, NULL, 0xff00ff00, 0);
    release_resource_readback(&rb);

    /* Signal() and Wait() in the same command queue */
    update_buffer_data(cb, 0, sizeof(blue), &blue);
    queue_signal(queue, fence, 7);
    queue_wait(queue, fence, 7);
    exec_command_list(queue, command_list);
    wait_queue_idle(device, queue);
    init_readback(&rb, readback_buffer, buffer_size, resource_desc.Width, resource_desc.Height, 1, row_pitch);
    check_readback_data_uint(&rb, NULL, 0xffff0000, 0);
    release_resource_readback(&rb);

    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == 7, "Got unexpected value %"PRIu64".\n", value);

    destroy_event(event);
    ID3D12Fence_Release(fence);
    ID3D12Fence_Release(fence2);
    ID3D12Resource_Release(cb);
    ID3D12CommandQueue_Release(queue2);
    ID3D12Resource_Release(readback_buffer);
    destroy_test_context(&context);
}

void test_graphics_compute_queue_synchronization(void)
{
    ID3D12GraphicsCommandList *graphics_lists[2], *compute_lists[2];
    D3D12_ROOT_SIGNATURE_DESC root_signature_desc;
    ID3D12PipelineState *compute_pipeline_state;
    D3D12_UNORDERED_ACCESS_VIEW_DESC uav_desc;
    ID3D12CommandQueue *queue, *compute_queue;
    ID3D12DescriptorHeap *cpu_heap, *gpu_heap;
    ID3D12GraphicsCommandList *command_list;
    D3D12_ROOT_PARAMETER root_parameters[2];
    ID3D12CommandAllocator *allocators[3];
    struct test_context_desc desc;
    struct resource_readback rb;
    struct test_context context;
    ID3D12Fence *fence, *fence2;
    ID3D12Resource *buffer;
    ID3D12Device *device;
    uint32_t value;
    unsigned int i;
    HRESULT hr;

    unsigned int clear_value[4] = {0};
    static const DWORD cs_code[] =
    {
#if 0
        uint expected_value;
        RWByteAddressBuffer u : register(u1);

        [numthreads(64, 1, 1)]
        void main(void)
        {
            u.InterlockedCompareStore(0, expected_value, expected_value + 10);
        }
#endif
        0x43425844, 0x7909aab0, 0xf8576455, 0x58f9dd61, 0x3e7e64f0, 0x00000001, 0x000000e0, 0x00000003,
        0x0000002c, 0x0000003c, 0x0000004c, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f,
        0x00000008, 0x00000000, 0x00000008, 0x58454853, 0x0000008c, 0x00050050, 0x00000023, 0x0100086a,
        0x04000059, 0x00208e46, 0x00000000, 0x00000001, 0x0300009d, 0x0011e000, 0x00000001, 0x02000068,
        0x00000001, 0x0400009b, 0x00000040, 0x00000001, 0x00000001, 0x0800001e, 0x00100012, 0x00000000,
        0x0020800a, 0x00000000, 0x00000000, 0x00004001, 0x0000000a, 0x0a0000ac, 0x0011e000, 0x00000001,
        0x00004001, 0x00000000, 0x0020800a, 0x00000000, 0x00000000, 0x0010000a, 0x00000000, 0x0100003e,
    };
    static const DWORD ps_code[] =
    {
#if 0
        uint expected_value;
        RWByteAddressBuffer u;

        float4 main(void) : SV_Target
        {
            u.InterlockedCompareStore(0, expected_value, expected_value + 2);
            return float4(0, 1, 0, 1);
        }
#endif
        0x43425844, 0x82fbce04, 0xa014204c, 0xc4d46d91, 0x1081c7a7, 0x00000001, 0x00000120, 0x00000003,
        0x0000002c, 0x0000003c, 0x00000070, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f,
        0x0000002c, 0x00000001, 0x00000008, 0x00000020, 0x00000000, 0x00000000, 0x00000003, 0x00000000,
        0x0000000f, 0x545f5653, 0x65677261, 0xabab0074, 0x58454853, 0x000000a8, 0x00000050, 0x0000002a,
        0x0100086a, 0x04000059, 0x00208e46, 0x00000000, 0x00000001, 0x0300009d, 0x0011e000, 0x00000001,
        0x03000065, 0x001020f2, 0x00000000, 0x02000068, 0x00000001, 0x0800001e, 0x00100012, 0x00000000,
        0x0020800a, 0x00000000, 0x00000000, 0x00004001, 0x00000002, 0x0a0000ac, 0x0011e000, 0x00000001,
        0x00004001, 0x00000000, 0x0020800a, 0x00000000, 0x00000000, 0x0010000a, 0x00000000, 0x08000036,
        0x001020f2, 0x00000000, 0x00004002, 0x00000000, 0x3f800000, 0x00000000, 0x3f800000, 0x0100003e,
    };
    static const D3D12_SHADER_BYTECODE ps = {ps_code, sizeof(ps_code)};

    memset(&desc, 0, sizeof(desc));
    desc.no_root_signature = true;
    if (!init_test_context(&context, &desc))
        return;
    device = context.device;
    queue = context.queue;

    root_parameters[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_UAV;
    root_parameters[0].Descriptor.ShaderRegister = 1;
    root_parameters[0].Descriptor.RegisterSpace = 0;
    root_parameters[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
    root_parameters[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
    root_parameters[1].Constants.ShaderRegister = 0;
    root_parameters[1].Constants.RegisterSpace = 0;
    root_parameters[1].Constants.Num32BitValues = 1;
    root_parameters[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
    root_signature_desc.NumParameters = ARRAY_SIZE(root_parameters);
    root_signature_desc.pParameters = root_parameters;
    root_signature_desc.NumStaticSamplers = 0;
    root_signature_desc.pStaticSamplers = NULL;
    root_signature_desc.Flags = D3D12_ROOT_SIGNATURE_FLAG_NONE;
    hr = create_root_signature(device, &root_signature_desc, &context.root_signature);
    ok(hr == S_OK, "Failed to create root signature, hr %#x.\n", (int)hr);

    compute_pipeline_state = create_compute_pipeline_state(device, context.root_signature,
            shader_bytecode(cs_code, sizeof(cs_code)));
    context.pipeline_state = create_pipeline_state(context.device,
            context.root_signature, context.render_target_desc.Format, NULL, &ps, NULL);

    compute_queue = create_command_queue(device, D3D12_COMMAND_LIST_TYPE_COMPUTE, D3D12_COMMAND_QUEUE_PRIORITY_NORMAL);
    hr = ID3D12Device_CreateFence(device, 0, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void **)&fence);
    ok(hr == S_OK, "Failed to create fence, hr %#x.\n", (int)hr);
    hr = ID3D12Device_CreateFence(device, 0, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void **)&fence2);
    ok(hr == S_OK, "Failed to create fence, hr %#x.\n", (int)hr);

    buffer = create_default_buffer(device, 1024,
            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);

    hr = ID3D12Device_CreateCommandAllocator(device, D3D12_COMMAND_LIST_TYPE_DIRECT,
            &IID_ID3D12CommandAllocator, (void **)&allocators[0]);
    ok(hr == S_OK, "Failed to create command allocator, hr %#x.\n", (int)hr);
    hr = ID3D12Device_CreateCommandList(device, 0, D3D12_COMMAND_LIST_TYPE_DIRECT,
            allocators[0], NULL, &IID_ID3D12GraphicsCommandList, (void **)&graphics_lists[0]);
    ok(hr == S_OK, "Failed to create command list, hr %#x.\n", (int)hr);

    graphics_lists[1] = context.list;
    ID3D12GraphicsCommandList_AddRef(graphics_lists[1]);

    for (i = 0; i < ARRAY_SIZE(compute_lists); ++i)
    {
        hr = ID3D12Device_CreateCommandAllocator(device, D3D12_COMMAND_LIST_TYPE_COMPUTE,
                &IID_ID3D12CommandAllocator, (void **)&allocators[i + 1]);
        ok(hr == S_OK, "Failed to create command allocator, hr %#x.\n", (int)hr);
        hr = ID3D12Device_CreateCommandList(device, 0, D3D12_COMMAND_LIST_TYPE_COMPUTE,
                allocators[i + 1], NULL, &IID_ID3D12GraphicsCommandList, (void **)&compute_lists[i]);
        ok(hr == S_OK, "Failed to create command list, hr %#x.\n", (int)hr);
    }

    cpu_heap = create_cpu_descriptor_heap(device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, 1);
    gpu_heap = create_gpu_descriptor_heap(device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, 1);

    memset(&uav_desc, 0, sizeof(uav_desc));
    uav_desc.Format = DXGI_FORMAT_R32_UINT;
    uav_desc.ViewDimension = D3D12_UAV_DIMENSION_BUFFER;
    uav_desc.Buffer.NumElements = 1024 / sizeof(uint32_t);
    ID3D12Device_CreateUnorderedAccessView(device, buffer, NULL, &uav_desc,
            get_cpu_descriptor_handle(&context, cpu_heap, 0));
    ID3D12Device_CreateUnorderedAccessView(device, buffer, NULL, &uav_desc,
            get_cpu_descriptor_handle(&context, gpu_heap, 0));

    ID3D12GraphicsCommandList_ClearUnorderedAccessViewUint(compute_lists[0],
            get_gpu_descriptor_handle(&context, gpu_heap, 0),
            get_cpu_descriptor_handle(&context, cpu_heap, 0),
            buffer, clear_value, 0, NULL);
    uav_barrier(compute_lists[0], buffer);

    value = 0;
    for (i = 0; i < ARRAY_SIZE(compute_lists); ++i)
    {
        command_list = compute_lists[i];

        ID3D12GraphicsCommandList_SetComputeRootSignature(command_list, context.root_signature);
        ID3D12GraphicsCommandList_SetPipelineState(command_list, compute_pipeline_state);
        ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(command_list,
                0, ID3D12Resource_GetGPUVirtualAddress(buffer));
        ID3D12GraphicsCommandList_SetComputeRoot32BitConstants(command_list, 1, 1, &value, 0);
        ID3D12GraphicsCommandList_Dispatch(command_list, 1, 1, 1);
        hr = ID3D12GraphicsCommandList_Close(command_list);
        ok(hr == S_OK, "Failed to close command list, hr %#x.\n", (int)hr);

        value += 10;

        command_list = graphics_lists[i];

        ID3D12GraphicsCommandList_SetGraphicsRootSignature(command_list, context.root_signature);
        ID3D12GraphicsCommandList_SetPipelineState(command_list, context.pipeline_state);
        ID3D12GraphicsCommandList_IASetPrimitiveTopology(command_list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ID3D12GraphicsCommandList_RSSetViewports(command_list, 1, &context.viewport);
        ID3D12GraphicsCommandList_RSSetScissorRects(command_list, 1, &context.scissor_rect);
        ID3D12GraphicsCommandList_OMSetRenderTargets(command_list, 1, &context.rtv, false, NULL);
        ID3D12GraphicsCommandList_SetGraphicsRootUnorderedAccessView(command_list,
                0, ID3D12Resource_GetGPUVirtualAddress(buffer));
        ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstants(command_list, 1, 1, &value, 0);
        ID3D12GraphicsCommandList_DrawInstanced(command_list, 3, 1, 0, 0);
        hr = ID3D12GraphicsCommandList_Close(command_list);
        ok(hr == S_OK, "Failed to close command list, hr %#x.\n", (int)hr);

        value += 2;
    }

    exec_command_list(compute_queue, compute_lists[0]);
    queue_signal(compute_queue, fence, 1);

    queue_wait(queue, fence, 1);
    exec_command_list(queue, graphics_lists[0]);
    queue_signal(queue, fence2, 1);

    queue_wait(compute_queue, fence2, 1);
    exec_command_list(compute_queue, compute_lists[1]);
    queue_signal(compute_queue, fence, 2);

    queue_wait(queue, fence, 2);
    exec_command_list(queue, graphics_lists[1]);

    hr = wait_for_fence(fence2, 1);
    ok(hr == S_OK, "Failed to wait for fence, hr %#x.\n", (int)hr);
    reset_command_list(graphics_lists[0], allocators[0]);
    command_list = graphics_lists[0];

    transition_resource_state(command_list, buffer,
            D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE);
    get_buffer_readback_with_command_list(buffer, DXGI_FORMAT_R32_UINT, &rb, queue, command_list);
    value = get_readback_uint(&rb, 0, 0, 0);
    ok(value == 24, "Got unexpected value %u.\n", value);
    release_resource_readback(&rb);

    ID3D12DescriptorHeap_Release(cpu_heap);
    ID3D12DescriptorHeap_Release(gpu_heap);
    for (i = 0; i < ARRAY_SIZE(graphics_lists); ++i)
        ID3D12GraphicsCommandList_Release(graphics_lists[i]);
    for (i = 0; i < ARRAY_SIZE(compute_lists); ++i)
        ID3D12GraphicsCommandList_Release(compute_lists[i]);
    for (i = 0; i < ARRAY_SIZE(allocators); ++i)
        ID3D12CommandAllocator_Release(allocators[i]);
    ID3D12Fence_Release(fence);
    ID3D12Fence_Release(fence2);
    ID3D12Resource_Release(buffer);
    ID3D12CommandQueue_Release(compute_queue);
    ID3D12PipelineState_Release(compute_pipeline_state);
    destroy_test_context(&context);
}

void test_fence_values(void)
{
    uint64_t value, next_value;
    ID3D12CommandQueue *queue;
    unsigned int refcount;
    ID3D12Device *device;
    ID3D12Fence *fence;
    unsigned int i;
    HRESULT hr;

    if (!(device = create_device()))
    {
        skip("Failed to create device.\n");
        return;
    }

    queue = create_command_queue(device, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_QUEUE_PRIORITY_NORMAL);

    next_value = (uint64_t)1 << 60;
    hr = ID3D12Device_CreateFence(device, next_value, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void **)&fence);
    ok(hr == S_OK, "Failed to create fence, hr %#x.\n", (int)hr);

    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == next_value, "Got value %#"PRIx64", expected %#"PRIx64".\n", value, next_value);

    for (i = 0; i < 100; ++i)
    {
        ++next_value;
        queue_signal(queue, fence, next_value);
        /* Sprinke in some tests for no event path. */
        wait_queue_idle_no_event(device, queue);
        value = ID3D12Fence_GetCompletedValue(fence);
        ok(value == next_value, "Got value %#"PRIx64", expected %#"PRIx64".\n", value, next_value);
    }

    for (i = 0; i < 100; ++i)
    {
        next_value += 10000;
        hr = ID3D12Fence_Signal(fence, next_value);
        ok(hr == S_OK, "Failed to signal fence, hr %#x.\n", (int)hr);
        value = ID3D12Fence_GetCompletedValue(fence);
        ok(value == next_value, "Got value %#"PRIx64", expected %#"PRIx64".\n", value, next_value);
    }

    ID3D12Fence_Release(fence);

    hr = ID3D12Device_CreateFence(device, 0, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void **)&fence);
    ok(hr == S_OK, "Failed to create fence, hr %#x.\n", (int)hr);
    next_value = (uint64_t)1 << 60;
    hr = ID3D12Fence_Signal(fence, next_value);
    ok(hr == S_OK, "Failed to signal fence, hr %#x.\n", (int)hr);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == next_value, "Got value %#"PRIx64", expected %#"PRIx64".\n", value, next_value);
    next_value = 0;
    hr = ID3D12Fence_Signal(fence, next_value);
    ok(hr == S_OK, "Failed to signal fence, hr %#x.\n", (int)hr);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == next_value, "Got value %#"PRIx64", expected %#"PRIx64".\n", value, next_value);
    ID3D12Fence_Release(fence);

    hr = ID3D12Device_CreateFence(device, 0, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void **)&fence);
    ok(hr == S_OK, "Failed to create fence, hr %#x.\n", (int)hr);
    next_value = (uint64_t)1 << 60;
    queue_signal(queue, fence, next_value);
    wait_queue_idle_no_event(device, queue);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == next_value, "Got value %#"PRIx64", expected %#"PRIx64".\n", value, next_value);
    next_value = 0;
    queue_signal(queue, fence, next_value);
    wait_queue_idle(device, queue);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == next_value, "Got value %#"PRIx64", expected %#"PRIx64".\n", value, next_value);
    ID3D12Fence_Release(fence);

    ID3D12CommandQueue_Release(queue);
    refcount = ID3D12Device_Release(device);
    ok(!refcount, "ID3D12Device has %u references left.\n", refcount);
}

void test_cpu_signal_fence(void)
{
    HANDLE event1, event2;
    unsigned int refcount;
    ID3D12Device *device;
    unsigned int i, ret;
    ID3D12Fence *fence;
    uint64_t value;
    HRESULT hr;

    if (!(device = create_device()))
    {
        skip("Failed to create device.\n");
        return;
    }

    hr = ID3D12Device_CreateFence(device, 0, D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&fence);
    ok(SUCCEEDED(hr), "Failed to create fence, hr %#x.\n", (int)hr);

    hr = ID3D12Fence_Signal(fence, 1);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == 1, "Got unexpected value %"PRIu64".\n", value);

    hr = ID3D12Fence_Signal(fence, 10);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == 10, "Got unexpected value %"PRIu64".\n", value);

    hr = ID3D12Fence_Signal(fence, 5);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == 5, "Got unexpected value %"PRIu64".\n", value);

    hr = ID3D12Fence_Signal(fence, 0);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == 0, "Got unexpected value %"PRIu64".\n", value);

    /* Basic tests with single event. */
    event1 = create_event();
    ok(event1, "Failed to create event.\n");
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_SetEventOnCompletion(fence, 5, event1);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    hr = ID3D12Fence_Signal(fence, 5);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_SetEventOnCompletion(fence, 6, event1);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    hr = ID3D12Fence_Signal(fence, 7);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_Signal(fence, 10);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    /* Event is signaled immediately when value <= GetCompletedValue(). */
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    for (i = 0; i <= ID3D12Fence_GetCompletedValue(fence); ++i)
    {
        hr = ID3D12Fence_SetEventOnCompletion(fence, i, event1);
        ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
        ret = wait_event(event1, 0);
        ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x for %u.\n", ret, i);
        ret = wait_event(event1, 0);
        ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x for %u.\n", ret, i);
    }
    hr = ID3D12Fence_SetEventOnCompletion(fence, i, event1);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    hr = ID3D12Fence_Signal(fence, i);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    /* Attach event to multiple values. */
    hr = ID3D12Fence_Signal(fence, 0);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_SetEventOnCompletion(fence, 3, event1);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 5, event1);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 9, event1);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 12, event1);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 12, event1);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    for (i = 1; i < 13; ++i)
    {
        hr = ID3D12Fence_Signal(fence, i);
        ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
        if (i == 3 || i == 5 || i == 9 || i == 12)
        {
            ret = wait_event(event1, 0);
            ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x for %u.\n", ret, i);
        }
        ret = wait_event(event1, 0);
        ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x for %u.\n", ret, i);
    }

    /* Tests with 2 events. */
    hr = ID3D12Fence_Signal(fence, 0);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == 0, "Got unexpected value %"PRIu64".\n", value);

    event2 = create_event();
    ok(event2, "Failed to create event.\n");

    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 100, event1);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
    hr = ID3D12Fence_SetEventOnCompletion(fence, ~(uint64_t)0, event2);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);

    hr = ID3D12Fence_Signal(fence, 50);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_Signal(fence, 99);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_Signal(fence, 100);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_Signal(fence, 101);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_Signal(fence, 0);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_Signal(fence, 100);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_Signal(fence, ~(uint64_t)0);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_Signal(fence, ~(uint64_t)0);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    hr = ID3D12Fence_Signal(fence, 0);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    /* Attach two events to the same value. */
    hr = ID3D12Fence_Signal(fence, 0);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_SetEventOnCompletion(fence, 1, event1);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 1, event2);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    hr = ID3D12Fence_Signal(fence, 3);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    /* Test passing signaled event. */
    hr = ID3D12Fence_Signal(fence, 20);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == 20, "Got unexpected value %"PRIu64".\n", value);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    signal_event(event1);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 30, event1);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_Signal(fence, 30);
    ok(SUCCEEDED(hr), "Failed to signal fence, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    destroy_event(event1);
    destroy_event(event2);

    ID3D12Fence_Release(fence);
    refcount = ID3D12Device_Release(device);
    ok(!refcount, "ID3D12Device has %u references left.\n", refcount);
}

void test_gpu_signal_fence(void)
{
    ID3D12CommandQueue *queue;
    HANDLE event1, event2;
    unsigned int refcount;
    ID3D12Device *device;
    unsigned int i, ret;
    ID3D12Fence *fence;
    uint64_t value;
    HRESULT hr;

    if (!(device = create_device()))
    {
        skip("Failed to create device.\n");
        return;
    }

    queue = create_command_queue(device, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_QUEUE_PRIORITY_NORMAL);

    hr = ID3D12Device_CreateFence(device, 0, D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&fence);
    ok(hr == S_OK, "Failed to create fence, hr %#x.\n", (int)hr);

    /* XXX: It seems that when a queue is idle a fence is signalled immediately
     * in D3D12. Vulkan implementations don't signal a fence immediately so
     * libvkd3d doesn't as well. In order to make this test reliable
     * wait_queue_idle() is inserted after every ID3D12CommandQueue_Signal(). */
    queue_signal(queue, fence, 10);
    wait_queue_idle(device, queue);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == 10, "Got unexpected value %"PRIu64".\n", value);

    queue_signal(queue, fence, 0);
    wait_queue_idle(device, queue);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == 0, "Got unexpected value %"PRIu64".\n", value);

    /* Basic tests with single event. */
    event1 = create_event();
    ok(event1, "Failed to create event.\n");
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_SetEventOnCompletion(fence, 5, event1);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    queue_signal(queue, fence, 5);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_SetEventOnCompletion(fence, 6, event1);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    queue_signal(queue, fence, 7);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    queue_signal(queue, fence, 10);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    /* Attach one event to multiple values. */
    queue_signal(queue, fence, 0);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_SetEventOnCompletion(fence, 3, event1);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 5, event1);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 9, event1);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 12, event1);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 12, event1);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    for (i = 1; i < 13; ++i)
    {
        queue_signal(queue, fence, i);
        wait_queue_idle(device, queue);
        if (i == 3 || i == 5 || i == 9 || i == 12)
        {
            ret = wait_event(event1, 0);
            ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x for %u.\n", ret, i);
        }
        ret = wait_event(event1, 0);
        ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x for %u.\n", ret, i);
    }

    /* Tests with 2 events. */
    queue_signal(queue, fence, 0);
    wait_queue_idle(device, queue);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == 0, "Got unexpected value %"PRIu64".\n", value);

    event2 = create_event();
    ok(event2, "Failed to create event.\n");

    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 100, event1);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);
    hr = ID3D12Fence_SetEventOnCompletion(fence, ~(uint64_t)0, event2);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);

    queue_signal(queue, fence, 50);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    queue_signal(queue, fence, 99);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    queue_signal(queue, fence, 100);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    queue_signal(queue, fence, 101);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    queue_signal(queue, fence, 0);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    queue_signal(queue, fence, 100);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    queue_signal(queue, fence, ~(uint64_t)0);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    queue_signal(queue, fence, ~(uint64_t)0);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    queue_signal(queue, fence, 0);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    /* Attach two events to the same value. */
    queue_signal(queue, fence, 0);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    hr = ID3D12Fence_SetEventOnCompletion(fence, 1, event1);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);
    hr = ID3D12Fence_SetEventOnCompletion(fence, 1, event2);
    ok(hr == S_OK, "Failed to set event on completion, hr %#x.\n", (int)hr);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    queue_signal(queue, fence, 3);
    wait_queue_idle(device, queue);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event1, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);
    ret = wait_event(event2, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %#x.\n", ret);

    wait_queue_idle(device, queue);

    destroy_event(event1);
    destroy_event(event2);

    ID3D12Fence_Release(fence);
    ID3D12CommandQueue_Release(queue);
    refcount = ID3D12Device_Release(device);
    ok(!refcount, "ID3D12Device has %u references left.\n", refcount);
}

struct multithread_fence_wait_data
{
    HANDLE event;
    ID3D12Fence *fence;
    uint64_t value;
    HANDLE wait_event;
};

static void fence_event_wait_main(void *untyped_data)
{
    struct multithread_fence_wait_data *data = untyped_data;
    unsigned int ret;
    HANDLE event;
    HRESULT hr;

    event = data->wait_event ? data->wait_event : create_event();
    ok(event, "Failed to create event.\n");

    hr = ID3D12Fence_SetEventOnCompletion(data->fence, data->value, event);
    ok(SUCCEEDED(hr), "Failed to set event on completion, hr %#x.\n", (int)hr);

    signal_event(data->event);

    ret = wait_event(event, INFINITE);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %#x.\n", ret);

    if (event != data->wait_event)
        destroy_event(event);
}

static void fence_busy_wait_main(void *untyped_data)
{
    struct multithread_fence_wait_data *data = untyped_data;

    signal_event(data->event);

    while (ID3D12Fence_GetCompletedValue(data->fence) < data->value)
        ;
}

void test_multithread_fence_wait(void)
{
    struct multithread_fence_wait_data thread_data;
    ID3D12CommandQueue *queue;
    unsigned int refcount;
    ID3D12Device *device;
    unsigned int ret;
    HANDLE thread;
    HRESULT hr;

    if (!(device = create_device()))
    {
        skip("Failed to create device.\n");
        return;
    }

    queue = create_command_queue(device, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_QUEUE_PRIORITY_NORMAL);

    memset(&thread_data, 0, sizeof(thread_data));
    thread_data.event = create_event();
    thread_data.value = 0;
    ok(thread_data.event, "Failed to create event.\n");
    hr = ID3D12Device_CreateFence(device, thread_data.value, D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&thread_data.fence);
    ok(hr == S_OK, "Failed to create fence, hr %#x.\n", (int)hr);

    /* Signal fence on host. */
    ++thread_data.value;
    thread = create_thread(fence_event_wait_main, &thread_data);
    ok(thread, "Failed to create thread.\n");
    ret = wait_event(thread_data.event, INFINITE);
    ok(ret == WAIT_OBJECT_0, "Failed to wait for thread start, return value %#x.\n", ret);

    hr = ID3D12Fence_Signal(thread_data.fence, thread_data.value);
    ok(hr == S_OK, "Failed to signal fence, hr %#x.\n", (int)hr);

    ok(join_thread(thread), "Failed to join thread.\n");

    ++thread_data.value;
    thread = create_thread(fence_busy_wait_main, &thread_data);
    ok(thread, "Failed to create thread.\n");
    ret = wait_event(thread_data.event, INFINITE);
    ok(ret == WAIT_OBJECT_0, "Failed to wait for thread start, return value %#x.\n", ret);

    hr = ID3D12Fence_Signal(thread_data.fence, thread_data.value);
    ok(hr == S_OK, "Failed to signal fence, hr %#x.\n", (int)hr);

    ok(join_thread(thread), "Failed to join thread.\n");

    /* Signal fence on device. */
    ++thread_data.value;
    thread = create_thread(fence_event_wait_main, &thread_data);
    ok(thread, "Failed to create thread.\n");
    ret = wait_event(thread_data.event, INFINITE);
    ok(ret == WAIT_OBJECT_0, "Failed to wait for thread start, return value %#x.\n", ret);

    queue_signal(queue, thread_data.fence, thread_data.value);

    ok(join_thread(thread), "Failed to join thread.\n");

    ++thread_data.value;
    thread = create_thread(fence_busy_wait_main, &thread_data);
    ok(thread, "Failed to create thread.\n");
    ret = wait_event(thread_data.event, INFINITE);
    ok(ret == WAIT_OBJECT_0, "Failed to wait for thread start, return value %#x.\n", ret);

    queue_signal(queue, thread_data.fence, thread_data.value);

    ok(join_thread(thread), "Failed to join thread.\n");

    destroy_event(thread_data.event);
    ID3D12Fence_Release(thread_data.fence);
    ID3D12CommandQueue_Release(queue);
    refcount = ID3D12Device_Release(device);
    ok(!refcount, "ID3D12Device has %u references left.\n", refcount);
}

void test_multithread_fence_wait_duplicate_handle(void)
{
    struct multithread_fence_wait_data thread_data[2];
    ID3D12CommandQueue *queue;
    HANDLE wait_event_handle;
    unsigned int refcount;
    ID3D12Device *device;
    unsigned int ret;
    HANDLE thread[2];
    unsigned int i;
    HRESULT hr;

    memset(&thread_data, 0, sizeof(thread_data));

    if (!(device = create_device()))
    {
        skip("Failed to create device.\n");
        return;
    }

    queue = create_command_queue(device, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_QUEUE_PRIORITY_NORMAL);

    /* To make the test passable on Linux. Use EFD_SEMAPHORE to get auto-reset wakeup semantics
     * for concurrent waiters. */
    wait_event_handle = create_event_semaphore_semantics();

    for (i = 0; i < ARRAY_SIZE(thread); i++)
    {
        thread_data[i].event = create_event();
        thread_data[i].value = 0;
        thread_data[i].wait_event = wait_event_handle;
        ok(thread_data[i].event, "Failed to create event.\n");
    }

    hr = ID3D12Device_CreateFence(device, thread_data[0].value, D3D12_FENCE_FLAG_NONE,
        &IID_ID3D12Fence, (void **)&thread_data[0].fence);
    ok(hr == S_OK, "Failed to create fence, hr %#x.\n", (int)hr);
    thread_data[1].fence = thread_data[0].fence;

    /* Signal fence on device. */
    for (i = 0; i < ARRAY_SIZE(thread); i++)
    {
        ++thread_data[i].value;
        thread[i] = create_thread(fence_event_wait_main, &thread_data[i]);
        ok(thread[i], "Failed to create thread.\n");

        /* Wait until the event wait has been registered. */
        ret = wait_event(thread_data[i].event, INFINITE);
        ok(ret == WAIT_OBJECT_0, "Failed to wait for thread start, return value %#x.\n", ret);
    }

    /* Just nudge to make reasonably sure both threads are actually blocking in wait_event() on same event HANDLE. */
    vkd3d_sleep(10);

    /* Signal once, both threads need to wake up as a result. */
    queue_signal(queue, thread_data[0].fence, thread_data[0].value);

    for (i = 0; i < ARRAY_SIZE(thread); i++)
    {
        ok(join_thread(thread[i]), "Failed to join thread.\n");
        destroy_event(thread_data[i].event);
    }

    destroy_event(wait_event_handle);
    ID3D12Fence_Release(thread_data[0].fence);
    ID3D12CommandQueue_Release(queue);
    refcount = ID3D12Device_Release(device);
    ok(!refcount, "ID3D12Device has %u references left.\n", refcount);
}

void test_create_fence(void)
{
    ID3D12Device *device, *tmp_device;
    unsigned int refcount;
    ID3D12Fence *fence;
    uint64_t value;
    HRESULT hr;

    if (!(device = create_device()))
    {
        skip("Failed to create device.\n");
        return;
    }

    hr = ID3D12Device_CreateFence(device, 0, D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&fence);
    ok(SUCCEEDED(hr), "Failed to create fence, hr %#x.\n", (int)hr);

    refcount = get_refcount(device);
    ok(refcount == 2, "Got unexpected refcount %u.\n", refcount);
    hr = ID3D12Fence_GetDevice(fence, &IID_ID3D12Device, (void **)&tmp_device);
    ok(SUCCEEDED(hr), "Failed to get device, hr %#x.\n", (int)hr);
    refcount = get_refcount(device);
    ok(refcount == 3, "Got unexpected refcount %u.\n", refcount);
    refcount = ID3D12Device_Release(tmp_device);
    ok(refcount == 2, "Got unexpected refcount %u.\n", refcount);

    check_interface(fence, &IID_ID3D12Object, true);
    check_interface(fence, &IID_ID3D12DeviceChild, true);
    check_interface(fence, &IID_ID3D12Pageable, true);
    check_interface(fence, &IID_ID3D12Fence, true);

    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == 0, "Got unexpected value %"PRIu64".\n", value);

    refcount = ID3D12Fence_Release(fence);
    ok(!refcount, "ID3D12Fence has %u references left.\n", refcount);

    hr = ID3D12Device_CreateFence(device, 99, D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&fence);
    ok(SUCCEEDED(hr), "Failed to create fence, hr %#x.\n", (int)hr);
    value = ID3D12Fence_GetCompletedValue(fence);
    ok(value == 99, "Got unexpected value %"PRIu64".\n", value);
    refcount = ID3D12Fence_Release(fence);
    ok(!refcount, "ID3D12Fence has %u references left.\n", refcount);

    refcount = ID3D12Device_Release(device);
    ok(!refcount, "ID3D12Device has %u references left.\n", refcount);
}

void test_fence_wait_robustness_inner(bool shared_handles)
{
    VKD3D_UNUSED HANDLE shared_signal = NULL;
    VKD3D_UNUSED HANDLE shared_drain = NULL;
    VKD3D_UNUSED HANDLE shared_wait = NULL;
    ID3D12CommandAllocator *allocator[2];
    ID3D12Fence *signal_fence_dup = NULL;
    D3D12_COMMAND_QUEUE_DESC queue_desc;
    ID3D12Fence *drain_fence_dup = NULL;
    ID3D12Fence *wait_fence_dup = NULL;
    ID3D12GraphicsCommandList *list[2];
    ID3D12CommandQueue *compute_queue;
    struct test_context context;
    ID3D12Fence *signal_fence;
    ID3D12Fence *drain_fence;
    ID3D12Fence *wait_fence;
    ID3D12Resource *src;
    ID3D12Resource *dst;
    bool is_integrated;
    unsigned int i;
    HANDLE event;
    UINT value;
    HRESULT hr;

    if (!init_compute_test_context(&context))
        return;

    hr = ID3D12Device_CreateFence(context.device, 0,
            shared_handles ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void**)&signal_fence);
    todo_if(shared_handles) ok(SUCCEEDED(hr), "Failed to create fence, hr #%x.\n", (int)hr);

    if (FAILED(hr))
    {
        skip("Failed to create fence, skipping test ...\n");
        destroy_test_context(&context);
        return;
    }

    hr = ID3D12Device_CreateFence(context.device, 0,
            shared_handles ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void**)&wait_fence);
    ok(SUCCEEDED(hr), "Failed to create fence, hr #%x.\n", (int)hr);

    if (FAILED(hr))
    {
        skip("Failed to create fence, skipping test ...\n");
        ID3D12Fence_Release(signal_fence);
        destroy_test_context(&context);
        return;
    }

    hr = ID3D12Device_CreateFence(context.device, 0,
            shared_handles ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void**)&drain_fence);
    ok(SUCCEEDED(hr), "Failed to create fence, hr #%x.\n", (int)hr);

    if (FAILED(hr))
    {
        skip("Failed to create fence, skipping test ...\n");
        ID3D12Fence_Release(signal_fence);
        ID3D12Fence_Release(wait_fence);
        destroy_test_context(&context);
        return;
    }

#ifdef _WIN32
    if (shared_handles)
    {
        hr = ID3D12Device_CreateSharedHandle(context.device, (ID3D12DeviceChild*)signal_fence,
                NULL, GENERIC_ALL, NULL, &shared_signal);
        ok(SUCCEEDED(hr), "Failed to create shared handle, hr #%x.\n", (int)hr);
        hr = ID3D12Device_CreateSharedHandle(context.device, (ID3D12DeviceChild*)wait_fence,
                NULL, GENERIC_ALL, NULL, &shared_wait);
        ok(SUCCEEDED(hr), "Failed to create shared handle, hr #%x.\n", (int)hr);
        hr = ID3D12Device_CreateSharedHandle(context.device, (ID3D12DeviceChild*)drain_fence,
                NULL, GENERIC_ALL, NULL, &shared_drain);
        ok(SUCCEEDED(hr), "Failed to create shared handle, hr #%x.\n", (int)hr);

        ID3D12Fence_Release(signal_fence);
        ID3D12Fence_Release(wait_fence);
        ID3D12Fence_Release(drain_fence);

        hr = ID3D12Device_OpenSharedHandle(context.device, shared_signal, &IID_ID3D12Fence, (void**)&signal_fence);
        ok(SUCCEEDED(hr), "Failed to open shared handle, hr #%x.\n", (int)hr);
        hr = ID3D12Device_OpenSharedHandle(context.device, shared_wait, &IID_ID3D12Fence, (void**)&wait_fence);
        ok(SUCCEEDED(hr), "Failed to open shared handle, hr #%x.\n", (int)hr);
        hr = ID3D12Device_OpenSharedHandle(context.device, shared_drain, &IID_ID3D12Fence, (void**)&drain_fence);
        ok(SUCCEEDED(hr), "Failed to open shared handle, hr #%x.\n", (int)hr);

        /* OpenSharedHandle takes a kernel level reference on the HANDLE. */
        hr = ID3D12Device_OpenSharedHandle(context.device, shared_signal, &IID_ID3D12Fence, (void**)&signal_fence_dup);
        ok(SUCCEEDED(hr), "Failed to open shared handle, hr #%x.\n", (int)hr);
        hr = ID3D12Device_OpenSharedHandle(context.device, shared_wait, &IID_ID3D12Fence, (void**)&wait_fence_dup);
        ok(SUCCEEDED(hr), "Failed to open shared handle, hr #%x.\n", (int)hr);
        hr = ID3D12Device_OpenSharedHandle(context.device, shared_drain, &IID_ID3D12Fence, (void**)&drain_fence_dup);
        ok(SUCCEEDED(hr), "Failed to open shared handle, hr #%x.\n", (int)hr);

        /* Observed behavior: Closing the last reference to the kernel HANDLE object unblocks all waiters.
         * This isn't really implementable in Wine as it stands since applications are free to share
         * the HANDLE and Dupe it arbitrarily.
         * For now, assume this is not a thing, we can report TDR-like situations if this comes up in practice. */
        if (shared_signal)
            CloseHandle(shared_signal);
        if (shared_wait)
            CloseHandle(shared_wait);
        if (shared_drain)
            CloseHandle(shared_drain);
    }
#endif

    memset(&queue_desc, 0, sizeof(queue_desc));
    queue_desc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
    queue_desc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL;
    queue_desc.Type = D3D12_COMMAND_LIST_TYPE_COMPUTE;

    src = create_default_buffer(context.device, 256 * 1024 * 1024, D3D12_RESOURCE_FLAG_NONE, D3D12_RESOURCE_STATE_COPY_SOURCE);
    dst = create_default_buffer(context.device, 256 * 1024 * 1024, D3D12_RESOURCE_FLAG_NONE, D3D12_RESOURCE_STATE_COPY_DEST);

    ID3D12Device_CreateCommandQueue(context.device, &queue_desc, &IID_ID3D12CommandQueue, (void**)&compute_queue);

    for (i = 0; i < 2; i++)
    {
        ID3D12Device_CreateCommandAllocator(context.device, D3D12_COMMAND_LIST_TYPE_COMPUTE,
                &IID_ID3D12CommandAllocator, (void**)&allocator[i]);
        ID3D12Device_CreateCommandList(context.device, 0, D3D12_COMMAND_LIST_TYPE_COMPUTE, allocator[i], NULL,
                &IID_ID3D12GraphicsCommandList, (void**)&list[i]);
    }

    /* Heavy copy action. Don't hammer integrated so hard, since it risks timeouts. */
    is_integrated = is_integrated_vulkan_device(context.device);

    for (i = 0; i < (is_integrated ? 16 : 128); i++)
    {
        ID3D12GraphicsCommandList_CopyResource(list[0], dst, src);
        ID3D12GraphicsCommandList_CopyResource(list[1], src, dst);
    }

    ID3D12GraphicsCommandList_Close(list[0]);
    ID3D12GraphicsCommandList_Close(list[1]);

    /* Note on ref-count checks: The debug layers can take transient public ref-counts it seems. */

    ID3D12CommandQueue_ExecuteCommandLists(context.queue, 1, (ID3D12CommandList * const *)&list[0]);
    ID3D12CommandQueue_Signal(context.queue, signal_fence, 1);
    /* Validate that signal/wait does not take public ref-counts. */
    value = get_refcount(signal_fence);
    ok(value == 1, "Unexpected ref-count %u\n", value);

    /* The GPU copy is 32 GB worth of BW. There is literally zero chance it would have completed in this amount of time. */
    value = (UINT)ID3D12Fence_GetCompletedValue(signal_fence);
    ok(value == 0, "Unexpected signal event %u.\n", value);

    /* Try waiting for a signal that never comes. We'll be able to unblock this wait
     * when we fully release the fence. */
    ID3D12CommandQueue_Wait(compute_queue, signal_fence, UINT64_MAX);
    value = get_refcount(signal_fence);
    ok(value == 1, "Unexpected ref-count %u\n", value);

    ID3D12CommandQueue_Signal(compute_queue, wait_fence, 1);
    value = get_refcount(wait_fence);
    ok(value == 1, "Unexpected ref-count %u\n", value);

    /* The GPU copy is 32 GB worth of BW. There is literally zero chance it would have completed in this amount of time. */
    value = (UINT)ID3D12Fence_GetCompletedValue(wait_fence);
    ok(value == 0, "Unexpected signal event %u.\n", value);
    value = (UINT)ID3D12Fence_GetCompletedValue(signal_fence);
    ok(value == 0, "Unexpected signal event %u.\n", value);

    ID3D12CommandQueue_Wait(compute_queue, wait_fence, 1);
    value = get_refcount(wait_fence);
    ok(value == 1, "Unexpected ref-count %u\n", value);

    /* Check that we can queue up event completion.
     * Again, verify that releasing the fence unblocks all waiters ... */
    event = create_event();
    ID3D12Fence_SetEventOnCompletion(signal_fence, UINT64_MAX, event);

    if (signal_fence_dup)
        ID3D12Fence_Release(signal_fence_dup);
    if (wait_fence_dup)
        ID3D12Fence_Release(wait_fence_dup);

    /* The GPU copy is 32 GB worth of BW. There is literally zero chance it would have completed in this amount of time.
     * Makes sure that the fences aren't signalled when we try to free them.
     * (Sure, there is a theoretical race condition if GPU completes between this check and the release, but seriously ...). */
    value = (UINT)ID3D12Fence_GetCompletedValue(signal_fence);
    ok(value == 0, "Unexpected signal event %u.\n", value);
    value = (UINT)ID3D12Fence_GetCompletedValue(wait_fence);
    ok(value == 0, "Unexpected signal event %u.\n", value);

    /* Test that it's valid to release fence while it's in flight.
     * If we don't cause device lost and drain_fence is waited on successfully we pass the test. */
    value = ID3D12Fence_Release(signal_fence);
    ok(value == 0, "Unexpected fence ref-count %u.\n", value);
    value = ID3D12Fence_Release(wait_fence);
    ok(value == 0, "Unexpected fence ref-count %u.\n", value);

    ID3D12CommandQueue_ExecuteCommandLists(compute_queue, 1, (ID3D12CommandList * const *)&list[1]);
    ID3D12CommandQueue_Signal(compute_queue, drain_fence, 1);

    wait_event(event, INFINITE);
    destroy_event(event);
    ID3D12Fence_SetEventOnCompletion(drain_fence, 1, NULL);
    value = (UINT)ID3D12Fence_GetCompletedValue(drain_fence);
    ok(value == 1, "Expected fence wait value 1, but got %u.\n", value);

    if (drain_fence_dup)
    {
        /* Check we observe the counter in sibling fences as well. */
        value = (UINT)ID3D12Fence_GetCompletedValue(drain_fence_dup);
        ok(value == 1, "Expected fence wait value 1, but got %u.\n", value);
        ID3D12Fence_Release(drain_fence_dup);
    }

    value = ID3D12Fence_Release(drain_fence);
    ok(value == 0, "Unexpected fence ref-count %u.\n", value);

    /* Early freeing of fences might signal the drain fence too early, causing GPU hang. */
    wait_queue_idle(context.device, context.queue);
    wait_queue_idle(context.device, compute_queue);

    ID3D12CommandQueue_Release(compute_queue);
    for (i = 0; i < 2; i++)
    {
        ID3D12CommandAllocator_Release(allocator[i]);
        ID3D12GraphicsCommandList_Release(list[i]);
    }
    ID3D12Resource_Release(dst);
    ID3D12Resource_Release(src);

    destroy_test_context(&context);
}

void test_fence_wait_robustness(void)
{
    test_fence_wait_robustness_inner(false);
}

void test_fence_wait_robustness_shared(void)
{
#ifdef _WIN32
    test_fence_wait_robustness_inner(true);
#else
    skip("Shared fences not supported on native Linux build.\n");
#endif
}

void test_fence_wait_multiple_inner(bool shared_handles)
{
    ID3D12CommandQueue *queue1, *queue2;
    struct test_context context;
    ID3D12Device1 *device1;
    ID3D12Fence *fences[4];
    UINT64 values[4];
    unsigned int i;
    HANDLE event;
    HRESULT hr;
    int ret;

    if (!init_compute_test_context(&context))
        return;

    if (ID3D12Device_QueryInterface(context.device, &IID_ID3D12Device1, (void**)&device1))
    {
        skip("Failed to query ID3D12Device1 interface, skipping test ...\n");
        destroy_test_context(&context);
        return;
    }

    memset(fences, 0, sizeof(fences));

    for (i = 0; i < ARRAY_SIZE(fences); i++)
    {
        hr = ID3D12Device1_CreateFence(device1, 0,
                shared_handles ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
                &IID_ID3D12Fence, (void**)&fences[i]);
        todo_if(shared_handles) ok(SUCCEEDED(hr), "Failed to create fence, hr #%x.\n", (int)hr);

        if (FAILED(hr))
            break;
    }

    if (FAILED(hr))
    {
        skip("Failed to create fence, skipping test ...\n");

        for (i = 0; i < ARRAY_SIZE(fences); i++)
        {
            if (fences[i])
                ID3D12Fence_Release(fences[i]);
        }

        ID3D12Device1_Release(device1);
        destroy_test_context(&context);
        return;
    }

    queue1 = create_command_queue(context.device, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_QUEUE_PRIORITY_NORMAL);
    queue2 = create_command_queue(context.device, D3D12_COMMAND_LIST_TYPE_COMPUTE, D3D12_COMMAND_QUEUE_PRIORITY_NORMAL);

    event = create_event();
    ret = wait_event(event, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %u.\n", ret);

    /* Test various invalid parameter combinations that should not crash */
    hr = ID3D12Device1_SetEventOnMultipleFenceCompletion(device1,
            NULL, NULL, 0, D3D12_MULTIPLE_FENCE_WAIT_FLAG_ALL, NULL);
    ok(hr == E_INVALIDARG, "Got unexpected result, hr %#x.\n", (int)hr);
    hr = ID3D12Device1_SetEventOnMultipleFenceCompletion(device1,
            fences, values, 0, D3D12_MULTIPLE_FENCE_WAIT_FLAG_ANY, event);
    ok(hr == E_INVALIDARG, "Got unexpected result, hr %#x.\n", (int)hr);
    hr = ID3D12Device1_SetEventOnMultipleFenceCompletion(device1,
            fences, values, 4, 0xFFFFFFFF, event);
    ok(hr == E_INVALIDARG, "Got unexpected result, hr %#x.\n", (int)hr);

    /* The D3D12 runtime will crash here
    hr = ID3D12Device1_SetEventOnMultipleFenceCompletion(device1,
            fences, NULL, 1, D3D12_MULTIPLE_FENCE_WAIT_FLAG_ALL, event);
    ok(hr == E_INVALIDARG, "Got unexpected result, hr %#x.\n", (int)hr);
    */

    /* Test simple single-wait scenario */
    values[0] = 1;

    hr = ID3D12Device1_SetEventOnMultipleFenceCompletion(device1,
            fences, values, 1, D3D12_MULTIPLE_FENCE_WAIT_FLAG_ALL, event);
    ok(hr == S_OK, "Failed to set event on multiple fence completion, hr %#x.\n", (int)hr);
    ret = wait_event(event, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %u.\n", ret);

    ID3D12Fence_Signal(fences[0], 1);
    ret = wait_event(event, INFINITE);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %u.\n", ret);
    ret = wait_event(event, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %u.\n", ret);

    /* Test complex multi-wait scenario with WAIT_ALL */
    values[0] = 2;
    values[1] = 1;
    values[2] = 53;
    values[3] = 11;

    hr = ID3D12Device1_SetEventOnMultipleFenceCompletion(device1,
            fences, values, 4, D3D12_MULTIPLE_FENCE_WAIT_FLAG_ALL, event);
    ok(hr == S_OK, "Failed to set event on multiple fence completion, hr %#x.\n", (int)hr);
    ret = wait_event(event, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %u.\n", ret);

    ID3D12Fence_Signal(fences[1], 4);

    ret = wait_event(event, 100);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %u.\n", ret);

    queue_signal(queue1, fences[0], 2);
    queue_signal(queue2, fences[3], 14);
    ID3D12Fence_Signal(fences[2], 53);

    ret = wait_event(event, INFINITE);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %u.\n", ret);
    ret = wait_event(event, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %u.\n", ret);

    hr = ID3D12Device1_SetEventOnMultipleFenceCompletion(device1,
            fences, values, 4, D3D12_MULTIPLE_FENCE_WAIT_FLAG_ALL, NULL);
    ok(hr == S_OK, "Failed to set event on multiple fence completion, hr %#x.\n", (int)hr);

    /* Test complex multi-wait with WAIT_ANY */
    values[0] = 100;
    values[1] = 200;
    values[2] = 300;
    values[3] = 400;

    hr = ID3D12Device1_SetEventOnMultipleFenceCompletion(device1,
            fences, values, 4, D3D12_MULTIPLE_FENCE_WAIT_FLAG_ANY, event);
    ok(hr == S_OK, "Failed to set event on multiple fence completion, hr %#x.\n", (int)hr);
    ret = wait_event(event, 0);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %u.\n", ret);

    queue_signal(queue1, fences[1], 200);
    queue_signal(queue2, fences[2], 300);
    ret = wait_event(event, INFINITE);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %u.\n", ret);

    ID3D12Fence_Signal(fences[0], 100);

    ret = wait_event(event, 100);
    ok(ret == WAIT_TIMEOUT, "Got unexpected return value %u.\n", ret);

    hr = ID3D12Device1_SetEventOnMultipleFenceCompletion(device1,
            fences, values, 4, D3D12_MULTIPLE_FENCE_WAIT_FLAG_ANY, NULL);
    ok(hr == S_OK, "Failed to set event on multiple fence completion, hr %#x.\n", (int)hr);

    hr = ID3D12Device1_SetEventOnMultipleFenceCompletion(device1,
            fences, values, 4, D3D12_MULTIPLE_FENCE_WAIT_FLAG_ANY, event);
    ok(hr == S_OK, "Failed to set event on multiple fence completion, hr %#x.\n", (int)hr);
    ret = wait_event(event, INFINITE);
    ok(ret == WAIT_OBJECT_0, "Got unexpected return value %u.\n", ret);

    for (i = 0; i < ARRAY_SIZE(fences); i++)
        ID3D12Fence_Release(fences[i]);

    destroy_event(event);

    ID3D12CommandQueue_Release(queue1);
    ID3D12CommandQueue_Release(queue2);
    ID3D12Device1_Release(device1);
    destroy_test_context(&context);
}

void test_fence_wait_multiple(void)
{
    test_fence_wait_multiple_inner(false);
}

void test_fence_wait_multiple_shared(void)
{
#ifdef _WIN32
    test_fence_wait_multiple_inner(true);
#else
    skip("Shared fences not supported on native Linux build.\n");
#endif
}

static void test_concurrent_signal_stress_inner(void)
{
    ID3D12CommandQueue *queue1, *queue2;
    struct test_context context;
    ID3D12Fence *fences[4];
    unsigned int iteration;
    UINT64 fence_values[4];
    ID3D12Device1 *device1;
    bool wait_success;
    unsigned int i;
    HANDLE event;
    HRESULT hr;

    event = create_event();

    if (!init_compute_test_context(&context))
        return;

    ID3D12Device_QueryInterface(context.device, &IID_ID3D12Device1, (void**)&device1);
    queue1 = create_command_queue(context.device, D3D12_COMMAND_LIST_TYPE_DIRECT, D3D12_COMMAND_QUEUE_PRIORITY_NORMAL);
    queue2 = create_command_queue(context.device, D3D12_COMMAND_LIST_TYPE_COMPUTE, D3D12_COMMAND_QUEUE_PRIORITY_NORMAL);

    for (i = 0; i < ARRAY_SIZE(fences); i++)
    {
        hr = ID3D12Device_CreateFence(context.device, 0, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void**)&fences[i]);
        ok(SUCCEEDED(hr), "Failed to create fence, hr #%x.\n", (int)hr);
        fence_values[i] = 0;
    }

    for (iteration = 0; iteration < 10; iteration++)
    {
        for (i = 0; i < 2; i++)
        {
            fence_values[0] += 3;
            queue_signal(queue1, fences[0], fence_values[0]);
            fence_values[0] += 4;
            queue_signal(queue1, fences[0], fence_values[0]);
            fence_values[1] += 5;
            queue_signal(queue2, fences[1], fence_values[1]);
            fence_values[2] += 6;
            queue_signal(queue1, fences[2], fence_values[2]);
            fence_values[3] += 7;
            queue_signal(queue2, fences[3], fence_values[3]);
        }

        hr = ID3D12Device1_SetEventOnMultipleFenceCompletion(device1,
                fences, fence_values, 4, D3D12_MULTIPLE_FENCE_WAIT_FLAG_ALL, event);
        ok(SUCCEEDED(hr), "Failed to set event hr #%x.\n", (int)hr);

        wait_success = wait_event(event, 1000) == WAIT_OBJECT_0;

        ok(wait_success, "Failed to wait for event. GPU likely hung.\n");
        if (!wait_success)
            goto err;
    }

    for (i = 0; i < ARRAY_SIZE(fences); i++)
        wait_for_fence(fences[i], fence_values[i]);

err:
    ID3D12CommandQueue_Release(queue1);
    ID3D12CommandQueue_Release(queue2);
    for (i = 0; i < ARRAY_SIZE(fences); i++)
        ID3D12Fence_Release(fences[i]);
    ID3D12Device1_Release(device1);
    destroy_event(event);
    destroy_test_context(&context);
}

void test_concurrent_signal_stress(void)
{
    unsigned int i;
    for (i = 0; i < 100; i++)
    {
        vkd3d_test_set_context("Test %u", i);
        test_concurrent_signal_stress_inner();
    }
    vkd3d_test_set_context(NULL);
}

static void test_fence_pending_signal_cpu_rewind(bool use_shared)
{
    D3D12_UNORDERED_ACCESS_VIEW_DESC uav_desc;
    ID3D12Resource *dummy_resources[256];
    D3D12_DESCRIPTOR_RANGE desc_range[2];
    D3D12_COMMAND_QUEUE_DESC queue_desc;
    D3D12_ROOT_SIGNATURE_DESC rs_desc;
    D3D12_ROOT_PARAMETER rs_param;
    struct test_context context;
    ID3D12DescriptorHeap *heap;
    ID3D12CommandQueue *queue;
    ID3D12Fence *fence_alt;
    ID3D12Fence *fence;
    unsigned int i, j;
    unsigned int iter;
    bool is_adreno;
    HANDLE event;
    UINT64 value;
    HRESULT hr;

#include "shaders/sync/headers/gpu_load.h"

#ifndef _WIN32
    if (use_shared)
    {
        skip("Skipping shared fence tests on Linux.\n");
        return;
    }
#endif

    if (!init_compute_test_context(&context))
        return;

    ID3D12Device_CreateFence(context.device, 8, use_shared ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&fence);
    ID3D12Device_CreateFence(context.device, 0, use_shared ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&fence_alt);
    ID3D12GraphicsCommandList_Close(context.list);

    memset(&queue_desc, 0, sizeof(queue_desc));
    queue_desc.Type = D3D12_COMMAND_LIST_TYPE_COMPUTE;
    hr = ID3D12Device_CreateCommandQueue(context.device, &queue_desc, &IID_ID3D12CommandQueue, (void **)&queue);
    ok(SUCCEEDED(hr), "Failed to create command queue, hr #%x\n", (int)hr);

    memset(&rs_desc, 0, sizeof(rs_desc));
    memset(&rs_param, 0, sizeof(rs_param));
    memset(&desc_range, 0, sizeof(desc_range));
    rs_desc.NumParameters = 1;
    rs_desc.pParameters = &rs_param;

    rs_param.ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    rs_param.ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
    rs_param.DescriptorTable.pDescriptorRanges = desc_range;
    rs_param.DescriptorTable.NumDescriptorRanges = ARRAY_SIZE(desc_range);

    desc_range[0].RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
    desc_range[0].NumDescriptors = 1000000;
    desc_range[1].RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_UAV;
    desc_range[1].NumDescriptors = 1000000;

    create_root_signature(context.device, &rs_desc, &context.root_signature);
    context.pipeline_state = create_compute_pipeline_state(
        context.device, context.root_signature, gpu_load_dxbc);

    heap = create_gpu_descriptor_heap(context.device,
        D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, 256 * ARRAY_SIZE(dummy_resources));

    for (i = 0; i < ARRAY_SIZE(dummy_resources); i++)
    {
        dummy_resources[i] = create_default_buffer(context.device, 2 * 1024 * 1024,
            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
        memset(&uav_desc, 0, sizeof(uav_desc));

        for (j = 0; j < 256; j++)
        {
            uav_desc.ViewDimension = D3D12_UAV_DIMENSION_BUFFER;
            uav_desc.Buffer.StructureByteStride = 4;
            uav_desc.Buffer.FirstElement = 64 * j;
            uav_desc.Buffer.NumElements = 64;
            ID3D12Device_CreateUnorderedAccessView(context.device, dummy_resources[i], NULL,
                &uav_desc, get_cpu_descriptor_handle(&context, heap, 256 * i + j));
        }
    }

    is_adreno = is_adreno_device(context.device);

    for (iter = 0; iter < 64; iter++)
    {
        ID3D12Fence_Signal(fence, 8);
        ID3D12Fence_Signal(fence_alt, 0);
        ID3D12CommandAllocator_Reset(context.allocator);

        for (i = 0; i < 2; i++)
        {
            ID3D12GraphicsCommandList_Reset(context.list, context.allocator, NULL);
            ID3D12GraphicsCommandList_SetDescriptorHeaps(context.list, 1, &heap);
            ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, context.root_signature);
            ID3D12GraphicsCommandList_SetPipelineState(context.list, context.pipeline_state);
            ID3D12GraphicsCommandList_SetComputeRootDescriptorTable(
                    context.list, 0, ID3D12DescriptorHeap_GetGPUDescriptorHandleForHeapStart(heap));
            /* Load up the GPU ... */

            if (i)
            {
                /* Avoids GPU timeout if we spam too much work. */
                ID3D12GraphicsCommandList_Dispatch(context.list,
                                                   is_adreno ? 256 : 4 * 1024,
                                                   256 * ARRAY_SIZE(dummy_resources) / (16 * 1024),
                                                   use_warp_device || is_adreno ? 1 : 4);
            }
            else
            {
                /* On first iteration before we signal 9, just load up some trivial work,
                 * but enough that driver cannot signal fence on CPU due to inactive queue. */
                ID3D12GraphicsCommandList_Dispatch(context.list, 1, 1, 1);
            }
            ID3D12GraphicsCommandList_Close(context.list);
            exec_command_list(context.queue, context.list);
            ID3D12CommandQueue_Signal(context.queue, fence, 9 + i);
        }

        /* Sleep until we've seen the GPU get active. */
        ID3D12Fence_SetEventOnCompletion(fence, 9, NULL);

        value = ID3D12Fence_GetCompletedValue(fence);
        if (value == 10)
        {
            skip("GPU is too fast? Fence is already signalled to 10.\n");
        }
        else
        {
            unsigned int wait_result;
            unsigned int wait_timeout = 2000;

            /* The heavy-GPU-load dispatch will take more time on weaker GPUs */
            if (is_adreno_device(context.device))
                wait_timeout = 8000;

            /* GPU is busy now. Reset the fence to 0 while there's a pending signal to 10.
             * Technically this is a bit racy. */
            value = ID3D12Fence_GetCompletedValue(fence);
            ok(value == 9, "Expected completed fence value of 9.\n");
            hr = ID3D12Fence_Signal(fence, 0);
            ok(SUCCEEDED(hr), "Failed to signal fence, hr #%x\n", (int)hr);
            value = ID3D12Fence_GetCompletedValue(fence);
            ok(value == 0, "Expected completed fence value of 0.\n");

            /* Make sure that GPU isn't using an older pending submit to unblock the second queue. */
            ID3D12CommandQueue_Wait(queue, fence, 9);
            ID3D12CommandQueue_Signal(queue, fence_alt, 1);

            event = create_event();
            hr = ID3D12Fence_SetEventOnCompletion(fence_alt, 1, event);
            ok(SUCCEEDED(hr), "Failed to queue event signal, hr #%x.\n", (int)hr);

            /* Add a timeout just in case to avoid a deadlock. */
            wait_result = wait_event(event, wait_timeout);
            ok(wait_result == WAIT_OBJECT_0, "Expected WAIT_OBJECT_0, got %u.\n", wait_result);

            value = ID3D12Fence_GetCompletedValue(fence);
            ok(value == 10, "Expected first queue to be fully complete before fence_alt get signaled.\n");
            destroy_event(event);
        }
    }

    for (i = 0; i < ARRAY_SIZE(dummy_resources); i++)
        ID3D12Resource_Release(dummy_resources[i]);

    /* Destroying fences unblock any waiters, so this should unstuck anything. */
    ID3D12Fence_Release(fence);
    ID3D12Fence_Release(fence_alt);
    ID3D12CommandQueue_Release(queue);
    ID3D12DescriptorHeap_Release(heap);
    destroy_test_context(&context);
}

static void test_fence_ping_pong_deadlock_stress(bool use_shared)
{
    D3D12_UNORDERED_ACCESS_VIEW_DESC uav_desc;
    ID3D12Resource *early_resources[256];
    D3D12_DESCRIPTOR_RANGE desc_range[2];
    D3D12_COMMAND_QUEUE_DESC queue_desc;
    D3D12_ROOT_SIGNATURE_DESC rs_desc;
    D3D12_ROOT_PARAMETER rs_param;
    struct test_context context;
    ID3D12DescriptorHeap *heap;
    ID3D12CommandQueue *queue;
    uint64_t last_observed_ts;
    ID3D12Fence *fence_alt;
    uint64_t last_observed;
    ID3D12Fence *fence;
    unsigned int i, j;
    HRESULT hr;

#include "shaders/sync/headers/gpu_load.h"

#ifndef _WIN32
    if (use_shared)
    {
        skip("Skipping shared fence tests on Linux.\n");
        return;
    }
#endif

    if (!init_compute_test_context(&context))
        return;

    ID3D12Device_CreateFence(context.device, 0, use_shared ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&fence);
    ID3D12Device_CreateFence(context.device, 0, use_shared ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&fence_alt);
    ID3D12GraphicsCommandList_Close(context.list);

    memset(&queue_desc, 0, sizeof(queue_desc));
    queue_desc.Type = D3D12_COMMAND_LIST_TYPE_COMPUTE;
    hr = ID3D12Device_CreateCommandQueue(context.device, &queue_desc, &IID_ID3D12CommandQueue, (void **)&queue);
    ok(SUCCEEDED(hr), "Failed to create command queue, hr #%x\n", (int)hr);

    memset(&rs_desc, 0, sizeof(rs_desc));
    memset(&rs_param, 0, sizeof(rs_param));
    memset(&desc_range, 0, sizeof(desc_range));
    rs_desc.NumParameters = 1;
    rs_desc.pParameters = &rs_param;

    rs_param.ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
    rs_param.ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
    rs_param.DescriptorTable.pDescriptorRanges = desc_range;
    rs_param.DescriptorTable.NumDescriptorRanges = ARRAY_SIZE(desc_range);

    desc_range[0].RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
    desc_range[0].NumDescriptors = 1000000;
    desc_range[1].RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_UAV;
    desc_range[1].NumDescriptors = 1000000;

    create_root_signature(context.device, &rs_desc, &context.root_signature);
    context.pipeline_state = create_compute_pipeline_state(
        context.device, context.root_signature, gpu_load_dxbc);

    heap = create_gpu_descriptor_heap(context.device,
        D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, 256 * ARRAY_SIZE(early_resources));

    for (i = 0; i < ARRAY_SIZE(early_resources); i++)
    {
        early_resources[i] = create_default_buffer(context.device, 2 * 1024 * 1024,
            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
        memset(&uav_desc, 0, sizeof(uav_desc));

        for (j = 0; j < 256; j++)
        {
            uav_desc.ViewDimension = D3D12_UAV_DIMENSION_BUFFER;
            uav_desc.Buffer.StructureByteStride = 4;
            uav_desc.Buffer.FirstElement = 64 * j;
            uav_desc.Buffer.NumElements = 64;
            ID3D12Device_CreateUnorderedAccessView(context.device, early_resources[i], NULL,
                &uav_desc, get_cpu_descriptor_handle(&context, heap, 256 * i + j));
        }
    }

    for (i = 0; i < 4096; i++)
    {
        ID3D12GraphicsCommandList_Reset(context.list, context.allocator, NULL);
        ID3D12GraphicsCommandList_SetDescriptorHeaps(context.list, 1, &heap);
        ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, context.root_signature);
        ID3D12GraphicsCommandList_SetPipelineState(context.list, context.pipeline_state);
        ID3D12GraphicsCommandList_SetComputeRootDescriptorTable(context.list, 0,
            ID3D12DescriptorHeap_GetGPUDescriptorHandleForHeapStart(heap));
        /* Load up the GPU ... */

        /* Load up some non-trivial work. */
        ID3D12GraphicsCommandList_Dispatch(context.list, 100, 1, 1);

        ID3D12GraphicsCommandList_Close(context.list);

        /* Long wait-before-idle chain. */
        if (i < 2048)
        {
            exec_command_list(context.queue, context.list);
            ID3D12CommandQueue_Wait(context.queue, fence, 2 * (i % 2048) + 1);
            ID3D12CommandQueue_Signal(context.queue, fence, 2 * (i % 2048) + 2);
            /* This signal is racy, but that's okay. */
            ID3D12CommandQueue_Signal(context.queue, fence_alt, 2 * (i % 2048) + 2);
        }
        else
        {
            ID3D12CommandQueue_Wait(queue, fence, 2 * (i % 2048));
            /* This signal is racy, but that's okay.
             * In the last iteration, we ensure that signal to 4095 is complete before we signal fence_alt to 4096. */
            ID3D12CommandQueue_Signal(queue, fence_alt, 2 * (i % 2048) + 1);
            ID3D12CommandQueue_Signal(queue, fence, 2 * (i % 2048) + 1);
        }
    }

    /* While GPU is busy, try really hard to cause a deadlock. */

    last_observed = ID3D12Fence_GetCompletedValue(fence_alt);
    last_observed_ts = vkd3d_get_current_time_ns();

    while (last_observed < 4096)
    {
        uint64_t next_observed = ID3D12Fence_GetCompletedValue(fence_alt);
        uint64_t ts = vkd3d_get_current_time_ns();
        if (last_observed != next_observed)
            last_observed_ts = ts;
        last_observed = next_observed;

        if (ts - last_observed_ts > 1000000000)
        {
            /* The threads have deadlocked. No progress observed for a second. */
            ok(false, "Threads deadlocked at fence value of %"PRIu64".\n", next_observed);

            /* Unstuck the threads and force them through. */
            last_observed_ts = ts;
            while (ID3D12Fence_GetCompletedValue(fence_alt) < 4096)
            {
                ts = vkd3d_get_current_time_ns();
                ID3D12Fence_Signal(fence, UINT64_MAX);
                if (ts - last_observed_ts > 1000000000)
                {
                    ok(false, "Have been trying to unstuck threads for a second, but it's not working ...\n");
                    break;
                }
            }

            ok(ID3D12Fence_GetCompletedValue(fence_alt) == 4096, "Failed to unstuck the threads.\n");
            break;
        }

        /* FIXME: This breaks Proton Experimental in shared fence path.
         * I believe there is a race condition where we don't reach the
         * vkWaitSemaphore path in time, meaning a value has pulsed up and down
         * before we have the chance to wait for it, but there is some evidence to suggest
         * that there is a bug in winevulkan as well. */
        hr = ID3D12Fence_Signal(fence, 0);
        ok(SUCCEEDED(hr), "Failed to rewind fence, hr #%x.\n", (int)hr);
    }

    for (i = 0; i < ARRAY_SIZE(early_resources); i++)
        ID3D12Resource_Release(early_resources[i]);

    /* Destroying fences unblock any waiters, so this should unstuck anything. */
    ID3D12Fence_Release(fence);
    ID3D12Fence_Release(fence_alt);
    ID3D12CommandQueue_Release(queue);
    ID3D12DescriptorHeap_Release(heap);
    destroy_test_context(&context);
}

static void test_fence_signal_order_deadlock_stress(bool use_shared)
{
    D3D12_COMMAND_QUEUE_DESC queue_desc;
    struct test_context context;
    ID3D12CommandQueue *queue_a;
    ID3D12CommandQueue *queue_b;
    ID3D12Fence *fence_alt;
    ID3D12Fence *fence;
    unsigned int iter;
    HRESULT hr;

#ifndef _WIN32
    if (use_shared)
    {
        skip("Skipping shared fence tests on Linux.\n");
        return;
    }
#endif

    if (!init_compute_test_context(&context))
        return;

    memset(&queue_desc, 0, sizeof(queue_desc));
    queue_desc.Type = D3D12_COMMAND_LIST_TYPE_COMPUTE;
    hr = ID3D12Device_CreateCommandQueue(context.device, &queue_desc, &IID_ID3D12CommandQueue, (void **)&queue_a);
    ok(SUCCEEDED(hr), "Failed to create command queue, hr #%x\n", (int)hr);
    hr = ID3D12Device_CreateCommandQueue(context.device, &queue_desc, &IID_ID3D12CommandQueue, (void **)&queue_b);
    ok(SUCCEEDED(hr), "Failed to create command queue, hr #%x\n", (int)hr);

    ID3D12Device_CreateFence(context.device, 0, use_shared ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&fence);
    ID3D12Device_CreateFence(context.device, 0, use_shared ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&fence_alt);

	/* For hardcore stress test, just run this test in a loop. */
    for (iter = 0; iter < 16 * 1024; iter++)
    {
        ID3D12Fence_Signal(fence, 0);

        /* Queue 1, set up wait-before-signal chain. */
        ID3D12CommandQueue_Wait(context.queue, fence, 1);
        ID3D12CommandQueue_Signal(context.queue, fence, 2);
        ID3D12CommandQueue_Wait(context.queue, fence, 3);
        ID3D12CommandQueue_Signal(context.queue, fence, 4);
        ID3D12CommandQueue_Wait(context.queue, fence, 5);
        ID3D12CommandQueue_Signal(context.queue, fence, 6);
        ID3D12CommandQueue_Wait(context.queue, fence, 7);
        ID3D12CommandQueue_Signal(context.queue, fence, 8);
        ID3D12CommandQueue_Wait(context.queue, fence, 9);
        ID3D12CommandQueue_Signal(context.queue, fence, 10);

        /* Set up duelling ping-pong between Queue 2 and 3. */
        ID3D12CommandQueue_Signal(queue_a, fence_alt, 1);
        ID3D12CommandQueue_Wait(queue_a, fence_alt, 2);

        ID3D12CommandQueue_Wait(queue_b, fence_alt, 1);
        ID3D12CommandQueue_Signal(queue_b, fence_alt, 2);

        /* Unblocks Queue 2, then starts ping-pong. */
        ID3D12CommandQueue_Signal(queue_a, fence, 1);
        ID3D12CommandQueue_Wait(queue_a, fence, 2);
        ID3D12CommandQueue_Signal(queue_a, fence, 3);
        ID3D12CommandQueue_Wait(queue_a, fence, 4);
        ID3D12CommandQueue_Signal(queue_a, fence, 5);
        ID3D12CommandQueue_Wait(queue_a, fence, 6);
        ID3D12CommandQueue_Signal(queue_a, fence, 7);
        ID3D12CommandQueue_Wait(queue_a, fence, 8);
        ID3D12CommandQueue_Signal(queue_a, fence, 9);
        ID3D12CommandQueue_Wait(queue_a, fence, 10);

        ID3D12CommandQueue_Signal(queue_a, fence_alt, 0);

        ID3D12Fence_SetEventOnCompletion(fence, 10, NULL);

        if (iter % 1024 == 0)
            skip("Done with iteration %u\n", iter);
    }

    ID3D12CommandQueue_Release(queue_a);
    ID3D12CommandQueue_Release(queue_b);
    ID3D12Fence_Release(fence);
    ID3D12Fence_Release(fence_alt);
    destroy_test_context(&context);
}

static void test_fence_signal_availability(bool use_shared)
{
    D3D12_COMMAND_QUEUE_DESC queue_desc;
    struct test_context context;
    ID3D12Fence *fence_progress;
    ID3D12CommandQueue *queue;
    unsigned int wait_result;
    ID3D12Fence *fence_alt;
    ID3D12Fence *fence;
    unsigned int iter;
    HANDLE event;
    HRESULT hr;

#ifndef _WIN32
    if (use_shared)
    {
        skip("Skipping shared fence tests on Linux.\n");
        return;
    }
#endif

    if (!init_compute_test_context(&context))
        return;

    memset(&queue_desc, 0, sizeof(queue_desc));
    queue_desc.Type = D3D12_COMMAND_LIST_TYPE_COMPUTE;
    hr = ID3D12Device_CreateCommandQueue(context.device, &queue_desc, &IID_ID3D12CommandQueue, (void **)&queue);
    ok(SUCCEEDED(hr), "Failed to create command queue, hr #%x\n", (int)hr);

    for (iter = 0; iter < 2; iter++)
    {
        ID3D12Device_CreateFence(context.device, 0, use_shared ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
                &IID_ID3D12Fence, (void **)&fence);
        ID3D12Device_CreateFence(context.device, 0, use_shared ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
                &IID_ID3D12Fence, (void **)&fence_alt);
        ID3D12Device_CreateFence(context.device, 0, use_shared ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
                &IID_ID3D12Fence, (void **)&fence_progress);

        ID3D12CommandQueue_Wait(context.queue, fence, 1);
        ID3D12CommandQueue_Wait(context.queue, fence, 2);
        ID3D12CommandQueue_Wait(context.queue, fence, 3);
        ID3D12CommandQueue_Wait(context.queue, fence, 4);
        ID3D12CommandQueue_Signal(context.queue, fence_progress, 1);
        ID3D12CommandQueue_Wait(context.queue, fence_alt, 1);
        ID3D12CommandQueue_Wait(context.queue, fence, 5);
        ID3D12CommandQueue_Wait(context.queue, fence, 6);
        ID3D12CommandQueue_Wait(context.queue, fence, 7);
        ID3D12CommandQueue_Wait(context.queue, fence, 8);
        ID3D12CommandQueue_Signal(context.queue, fence_progress, 2);

        /* Question now is which jobs do we actually unblock?
         * One interpretation is queued jobs enter a ticketing system where they are unblocked as signals come on.
         * Another interpretation is that only when jobs become submission candidates do they check if they have been satisfied.
         * I.e., waits enter one by one as they can be processed and only then being available for being signaled.
         * Test both GPU signal and CPU signal paths to see if there is a difference. */
        if (iter == 0)
            ID3D12CommandQueue_Signal(queue, fence, 8);
        else
            ID3D12Fence_Signal(fence, 8);

        /* This is guaranteed. The queue will be blocked on fence_alt. */
        ID3D12Fence_SetEventOnCompletion(fence_progress, 1, NULL);
        ID3D12Fence_Signal(fence, 0);

        /* Verify that the GPU queue has stalled. */
        {
            event = create_event();
            ID3D12Fence_SetEventOnCompletion(fence_progress, 2, event);
            wait_result = wait_event(event, 100);
            ok(wait_result == WAIT_TIMEOUT, "Expected %u, got %u\n", (int)WAIT_TIMEOUT, (int)wait_result);
        }

        ID3D12Fence_Signal(fence_alt, 1);

        /* Question now is the queue is supposed to remember that we signalled 8.
         * It seems like that is the case. */
        {
            event = create_event();
            ID3D12Fence_SetEventOnCompletion(fence_progress, 2, event);
            wait_result = wait_event(event, 100);

            /* In shared path we have no way to implement the ticketing system,
             * so this is unimplementable as-is. */
            todo_if(use_shared) ok(wait_result == WAIT_OBJECT_0, "Expected %u, got %u.\n", (int)WAIT_OBJECT_0, (int)wait_result);

            ID3D12Fence_Signal(fence, 8);
            ID3D12Fence_SetEventOnCompletion(fence_progress, 2, NULL);
            destroy_event(event);
        }

        ID3D12Fence_Release(fence);
        ID3D12Fence_Release(fence_alt);
        ID3D12Fence_Release(fence_progress);
    }

    ID3D12CommandQueue_Release(queue);
    destroy_test_context(&context);
}

void test_fence_pending_signal_cpu_rewind_plain(void)
{
    test_fence_pending_signal_cpu_rewind(false);
}

void test_fence_ping_pong_deadlock_stress_plain(void)
{
    test_fence_ping_pong_deadlock_stress(false);
}

void test_fence_signal_order_deadlock_stress_plain(void)
{
    test_fence_signal_order_deadlock_stress(false);
}

void test_fence_signal_availability_plain(void)
{
    test_fence_signal_availability(false);
}

void test_fence_pending_signal_cpu_rewind_shared(void)
{
    test_fence_pending_signal_cpu_rewind(true);
}

void test_fence_ping_pong_deadlock_stress_shared(void)
{
    test_fence_ping_pong_deadlock_stress(true);
}

void test_fence_signal_order_deadlock_stress_shared(void)
{
    test_fence_signal_order_deadlock_stress(true);
}

void test_fence_signal_availability_shared(void)
{
    test_fence_signal_availability(true);
}

static void test_fence_signal_order_raced_signal_inner(bool use_shared)
{
    ID3D12GraphicsCommandList *list_short;
    ID3D12GraphicsCommandList *list_long;
    D3D12_COMMAND_QUEUE_DESC queue_desc;
    ID3D12CommandAllocator *allocator;
    ID3D12Resource *resource_dst;
    ID3D12Resource *resource_src;
    struct test_context context;
    ID3D12CommandQueue *queue_a;
    ID3D12CommandQueue *queue_b;
    ID3D12Fence *fence_alt;
    ID3D12Fence *fence;
    unsigned int iter;
    bool valid = true;
    HRESULT hr;

#ifndef _WIN32
    if (use_shared)
    {
        skip("Skipping shared fence tests on Linux.\n");
        return;
    }
#endif

    if (!init_compute_test_context(&context))
        return;

    memset(&queue_desc, 0, sizeof(queue_desc));
    queue_desc.Type = D3D12_COMMAND_LIST_TYPE_COMPUTE;
    hr = ID3D12Device_CreateCommandQueue(context.device, &queue_desc, &IID_ID3D12CommandQueue, (void **)&queue_a);
    ok(SUCCEEDED(hr), "Failed to create command queue, hr #%x\n", (int)hr);
    hr = ID3D12Device_CreateCommandQueue(context.device, &queue_desc, &IID_ID3D12CommandQueue, (void **)&queue_b);
    ok(SUCCEEDED(hr), "Failed to create command queue, hr #%x\n", (int)hr);

    resource_dst = create_readback_buffer(context.device, 16 * 1024 * 1024);
    resource_src = create_default_buffer(context.device, 16 * 1024 * 1024, D3D12_RESOURCE_FLAG_NONE, D3D12_RESOURCE_STATE_COMMON);

    ID3D12Device_CreateCommandAllocator(context.device, D3D12_COMMAND_LIST_TYPE_COMPUTE,
            &IID_ID3D12CommandAllocator, (void **)&allocator);

    ID3D12Device_CreateCommandList(context.device, 0, D3D12_COMMAND_LIST_TYPE_COMPUTE,
            allocator, NULL, &IID_ID3D12GraphicsCommandList, (void **)&list_long);

    ID3D12Device_CreateFence(context.device, 0, use_shared ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&fence);
    ID3D12Device_CreateFence(context.device, 0, use_shared ? D3D12_FENCE_FLAG_SHARED : D3D12_FENCE_FLAG_NONE,
            &IID_ID3D12Fence, (void **)&fence_alt);

    /* Copy 1 GB. With readback, should take a while. */
    for (iter = 0; iter < 16; iter++)
        ID3D12GraphicsCommandList_CopyResource(list_long, resource_dst, resource_src);
    ID3D12GraphicsCommandList_Close(list_long);

    /* Trivial command buffer that should complete instantly. */
    ID3D12Device_CreateCommandList(context.device, 0, D3D12_COMMAND_LIST_TYPE_COMPUTE,
            allocator, NULL, &IID_ID3D12GraphicsCommandList, (void **)&list_short);
    ID3D12GraphicsCommandList_Close(list_short);

    for (iter = 0; iter < 16 && valid; iter++)
    {
        HANDLE event = create_event();

        ID3D12Fence_Signal(fence, 0);
        ID3D12Fence_Signal(fence_alt, 0);

        ID3D12Fence_SetEventOnCompletion(fence, 2, event);

        /* First, submit work to queue 0. */
        exec_command_list(queue_a, list_long);
        ID3D12CommandQueue_Signal(queue_a, fence_alt, 1);
        ID3D12CommandQueue_Signal(queue_a, fence, 2);

        if (is_vkd3d_proton_device(context.device))
        {
            /* Make it more likely that signal order for fence = 2 is lower than fence = 1.
             * We have submission threads, and to make the test more useful we
             * should make it more likely that submission thread submits in order too. */
            vkd3d_sleep(1);
        }

        /* Deliberately test racy signal.
         * We expect fence = 2 to be signaled after fence = 1 despite being submitted first.
         * However, if our signal ordering is broken, we will fast-forward through signal
         * ordering and update fence = 2 before the GPU is actually done executing in queue_a.
         */
        exec_command_list(queue_b, list_short);
        ID3D12CommandQueue_Signal(queue_b, fence, 1);

        ok(SUCCEEDED(wait_for_fence_no_event(fence, 1)), "Unexpected failure waiting for fence.\n");

        /* It's overwhelmingly likely that fence_alt is not signaled yet. */
        if (ID3D12Fence_GetCompletedValue(fence_alt) == 1)
        {
            skip("Unexpected fence_alt == 1 observed. Not impossible in a valid implementation. "
                 "If queues are truly async, this is extremely unlikely to actually happen.\n");
        }

        if (wait_event(event, 1000) == WAIT_OBJECT_0)
        {
            valid = ID3D12Fence_GetCompletedValue(fence_alt) == 1;
            /* We can assert now that if we observe fence == 2, we must be able to observe fence_alt == 1 as well.
             * The only queue that is able to signal value 2 is queue_a, and to signal that, we must
             * observe any previous signal.
             */
            ok(valid, "Expected fence_alt to be signaled.\n");
        }
        else
        {
            skip("Detected a timeout. Unexpected behavior, but theoretically possible in a valid implementation.\n");
        }

        /* Could theoretically happen if the race manifested in a rewind. Ensure the queues are fully idle
         * before we go ahead. */
        wait_queue_idle(context.device, queue_a);
        wait_queue_idle(context.device, queue_b);

        destroy_event(event);
    }

    ID3D12CommandQueue_Release(queue_a);
    ID3D12CommandQueue_Release(queue_b);
    ID3D12GraphicsCommandList_Release(list_long);
    ID3D12GraphicsCommandList_Release(list_short);
    ID3D12Resource_Release(resource_dst);
    ID3D12Resource_Release(resource_src);
    ID3D12CommandAllocator_Release(allocator);
    ID3D12Fence_Release(fence);
    ID3D12Fence_Release(fence_alt);
    destroy_test_context(&context);
}

void test_fence_signal_ordering_raced_signal(void)
{
    test_fence_signal_order_raced_signal_inner(false);
}

void test_fence_signal_ordering_raced_signal_shared(void)
{
    test_fence_signal_order_raced_signal_inner(true);
}

void test_uav_barrier_compute_burst_to_graphics(void)
{
    D3D12_RENDER_PASS_RENDER_TARGET_DESC rtv_pass_desc;
    D3D12_ROOT_SIGNATURE_DESC root_signature_desc;
    ID3D12GraphicsCommandList4 *list4_a, *list4_b;
    ID3D12PipelineState *compute_pipeline_state;
    D3D12_ROOT_PARAMETER root_parameters[2];
    ID3D12CommandAllocator *allocator_b;
    ID3D12GraphicsCommandList *list_b;
    ID3D12CommandList *lists[2];
    struct test_context_desc desc;
    struct resource_readback rb;
    struct test_context context;
    ID3D12Resource *buffer, *upload;
    uint32_t expected, value, zero = 0;
    unsigned int i;
    HRESULT hr;

    static const DWORD cs_code[] =
    {
        0x43425844, 0x7909aab0, 0xf8576455, 0x58f9dd61, 0x3e7e64f0, 0x00000001, 0x000000e0, 0x00000003,
        0x0000002c, 0x0000003c, 0x0000004c, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f,
        0x00000008, 0x00000000, 0x00000008, 0x58454853, 0x0000008c, 0x00050050, 0x00000023, 0x0100086a,
        0x04000059, 0x00208e46, 0x00000000, 0x00000001, 0x0300009d, 0x0011e000, 0x00000001, 0x02000068,
        0x00000001, 0x0400009b, 0x00000040, 0x00000001, 0x00000001, 0x0800001e, 0x00100012, 0x00000000,
        0x0020800a, 0x00000000, 0x00000000, 0x00004001, 0x0000000a, 0x0a0000ac, 0x0011e000, 0x00000001,
        0x00004001, 0x00000000, 0x0020800a, 0x00000000, 0x00000000, 0x0010000a, 0x00000000, 0x0100003e,
    };
    static const DWORD ps_code[] =
    {
        0x43425844, 0x82fbce04, 0xa014204c, 0xc4d46d91, 0x1081c7a7, 0x00000001, 0x00000120, 0x00000003,
        0x0000002c, 0x0000003c, 0x00000070, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f,
        0x0000002c, 0x00000001, 0x00000008, 0x00000020, 0x00000000, 0x00000000, 0x00000003, 0x00000000,
        0x0000000f, 0x545f5653, 0x65677261, 0xabab0074, 0x58454853, 0x000000a8, 0x00000050, 0x0000002a,
        0x0100086a, 0x04000059, 0x00208e46, 0x00000000, 0x00000001, 0x0300009d, 0x0011e000, 0x00000001,
        0x03000065, 0x001020f2, 0x00000000, 0x02000068, 0x00000001, 0x0800001e, 0x00100012, 0x00000000,
        0x0020800a, 0x00000000, 0x00000000, 0x00004001, 0x00000002, 0x0a0000ac, 0x0011e000, 0x00000001,
        0x00004001, 0x00000000, 0x0020800a, 0x00000000, 0x00000000, 0x0010000a, 0x00000000, 0x08000036,
        0x001020f2, 0x00000000, 0x00004002, 0x00000000, 0x3f800000, 0x00000000, 0x3f800000, 0x0100003e,
    };
    static const D3D12_SHADER_BYTECODE ps = { ps_code, sizeof(ps_code) };

    memset(&desc, 0, sizeof(desc));
    desc.no_root_signature = true;
    desc.no_pipeline = true;
    if (!init_test_context(&context, &desc))
        return;

    root_parameters[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_UAV;
    root_parameters[0].Descriptor.ShaderRegister = 1;
    root_parameters[0].Descriptor.RegisterSpace = 0;
    root_parameters[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
    root_parameters[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
    root_parameters[1].Constants.ShaderRegister = 0;
    root_parameters[1].Constants.RegisterSpace = 0;
    root_parameters[1].Constants.Num32BitValues = 1;
    root_parameters[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
    root_signature_desc.NumParameters = ARRAY_SIZE(root_parameters);
    root_signature_desc.pParameters = root_parameters;
    root_signature_desc.NumStaticSamplers = 0;
    root_signature_desc.pStaticSamplers = NULL;
    root_signature_desc.Flags = D3D12_ROOT_SIGNATURE_FLAG_NONE;
    hr = create_root_signature(context.device, &root_signature_desc, &context.root_signature);
    ok(hr == S_OK, "Failed to create root signature, hr %#x.\n", (int)hr);

    compute_pipeline_state = create_compute_pipeline_state(context.device, context.root_signature,
            shader_bytecode(cs_code, sizeof(cs_code)));
    context.pipeline_state = create_pipeline_state(context.device,
            context.root_signature, context.render_target_desc.Format, NULL, &ps, NULL);

    buffer = create_default_buffer(context.device, 256,
            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_DEST);
    upload = create_upload_buffer(context.device, sizeof(zero), &zero);

    ID3D12GraphicsCommandList_CopyBufferRegion(context.list, buffer, 0, upload, 0, sizeof(zero));
    transition_resource_state(context.list, buffer,
            D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);

    /* Part 1: Pure compute burst of 16 dispatches separated by legacy UAV barriers,
     * followed immediately by a graphics draw reading/updating the UAV. */
    ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, context.root_signature);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, compute_pipeline_state);
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(buffer));

    expected = 0;
    for (i = 0; i < 16; i++)
    {
        ID3D12GraphicsCommandList_SetComputeRoot32BitConstant(context.list, 1, expected, 0);
        ID3D12GraphicsCommandList_Dispatch(context.list, 1, 1, 1);
        uav_barrier(context.list, NULL);
        expected += 10;
    }

    ID3D12GraphicsCommandList_OMSetRenderTargets(context.list, 1, &context.rtv, false, NULL);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(context.list, context.root_signature);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, context.pipeline_state);
    ID3D12GraphicsCommandList_SetGraphicsRootUnorderedAccessView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(buffer));
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstant(context.list, 1, expected, 0);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(context.list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D12GraphicsCommandList_RSSetViewports(context.list, 1, &context.viewport);
    ID3D12GraphicsCommandList_RSSetScissorRects(context.list, 1, &context.scissor_rect);
    ID3D12GraphicsCommandList_DrawInstanced(context.list, 3, 1, 0, 0);
    expected += 2;

    transition_resource_state(context.list, buffer,
            D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE);
    get_buffer_readback_with_command_list(buffer, DXGI_FORMAT_R32_UINT, &rb, context.queue, context.list);
    value = get_readback_uint(&rb, 0, 0, 0);
    ok(value == expected, "Part 1: got UAV value %u, expected %u.\n", value, expected);
    release_resource_readback(&rb);

    /* Part 2: Compute UAV burst followed by a SUSPENDING render pass on list A and
     * a RESUMING render pass on list B that reads/updates the UAV. */
    hr = ID3D12GraphicsCommandList_QueryInterface(context.list, &IID_ID3D12GraphicsCommandList4, (void **)&list4_a);
    if (SUCCEEDED(hr))
    {
        reset_command_list(context.list, context.allocator);
        hr = ID3D12Device_CreateCommandAllocator(context.device, D3D12_COMMAND_LIST_TYPE_DIRECT,
                &IID_ID3D12CommandAllocator, (void **)&allocator_b);
        ok(hr == S_OK, "Failed to create second allocator, hr %#x.\n", (int)hr);
        hr = ID3D12Device_CreateCommandList(context.device, 0, D3D12_COMMAND_LIST_TYPE_DIRECT,
                allocator_b, NULL, &IID_ID3D12GraphicsCommandList, (void **)&list_b);
        ok(hr == S_OK, "Failed to create second command list, hr %#x.\n", (int)hr);
        hr = ID3D12GraphicsCommandList_QueryInterface(list_b, &IID_ID3D12GraphicsCommandList4, (void **)&list4_b);
        ok(hr == S_OK, "Failed to query gcl4 on list B, hr %#x.\n", (int)hr);

        transition_resource_state(context.list, buffer,
                D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
        ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, context.root_signature);
        ID3D12GraphicsCommandList_SetPipelineState(context.list, compute_pipeline_state);
        ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(context.list, 0,
                ID3D12Resource_GetGPUVirtualAddress(buffer));
        ID3D12GraphicsCommandList_SetComputeRoot32BitConstant(context.list, 1, expected, 0);
        ID3D12GraphicsCommandList_Dispatch(context.list, 1, 1, 1);
        uav_barrier(context.list, NULL);
        expected += 10;

        memset(&rtv_pass_desc, 0, sizeof(rtv_pass_desc));
        rtv_pass_desc.cpuDescriptor = context.rtv;
        rtv_pass_desc.BeginningAccess.Type = D3D12_RENDER_PASS_BEGINNING_ACCESS_TYPE_PRESERVE;
        rtv_pass_desc.EndingAccess.Type = D3D12_RENDER_PASS_ENDING_ACCESS_TYPE_PRESERVE;
        ID3D12GraphicsCommandList4_BeginRenderPass(list4_a, 1, &rtv_pass_desc, NULL,
                D3D12_RENDER_PASS_FLAG_SUSPENDING_PASS);
        ID3D12GraphicsCommandList4_EndRenderPass(list4_a);
        hr = ID3D12GraphicsCommandList_Close(context.list);
        ok(hr == S_OK, "Failed to close list A, hr %#x.\n", (int)hr);

        ID3D12GraphicsCommandList4_BeginRenderPass(list4_b, 1, &rtv_pass_desc, NULL,
                D3D12_RENDER_PASS_FLAG_RESUMING_PASS);
        ID3D12GraphicsCommandList_SetGraphicsRootSignature(list_b, context.root_signature);
        ID3D12GraphicsCommandList_SetPipelineState(list_b, context.pipeline_state);
        ID3D12GraphicsCommandList_SetGraphicsRootUnorderedAccessView(list_b, 0,
                ID3D12Resource_GetGPUVirtualAddress(buffer));
        ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstant(list_b, 1, expected, 0);
        ID3D12GraphicsCommandList_IASetPrimitiveTopology(list_b, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ID3D12GraphicsCommandList_RSSetViewports(list_b, 1, &context.viewport);
        ID3D12GraphicsCommandList_RSSetScissorRects(list_b, 1, &context.scissor_rect);
        ID3D12GraphicsCommandList_DrawInstanced(list_b, 3, 1, 0, 0);
        ID3D12GraphicsCommandList4_EndRenderPass(list4_b);
        expected += 2;
        transition_resource_state(list_b, buffer,
                D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE);
        hr = ID3D12GraphicsCommandList_Close(list_b);
        ok(hr == S_OK, "Failed to close list B, hr %#x.\n", (int)hr);

        lists[0] = (ID3D12CommandList *)context.list;
        lists[1] = (ID3D12CommandList *)list_b;
        ID3D12CommandQueue_ExecuteCommandLists(context.queue, ARRAY_SIZE(lists), lists);
        wait_queue_idle(context.device, context.queue);

        reset_command_list(context.list, context.allocator);
        get_buffer_readback_with_command_list(buffer, DXGI_FORMAT_R32_UINT, &rb, context.queue, context.list);
        value = get_readback_uint(&rb, 0, 0, 0);
        ok(value == expected, "Part 2 (suspend/resume): got UAV value %u, expected %u.\n", value, expected);
        release_resource_readback(&rb);

        ID3D12GraphicsCommandList4_Release(list4_b);
        ID3D12GraphicsCommandList_Release(list_b);
        ID3D12CommandAllocator_Release(allocator_b);
        ID3D12GraphicsCommandList4_Release(list4_a);
    }

    ID3D12Resource_Release(upload);
    ID3D12Resource_Release(buffer);
    ID3D12PipelineState_Release(compute_pipeline_state);
    destroy_test_context(&context);
}

void test_uav_barrier_rtas_after_texture_uav(void)
{
    D3D12_RAYTRACING_ACCELERATION_STRUCTURE_PREBUILD_INFO prebuild_info;
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_INPUTS inputs;
    D3D12_BUILD_RAYTRACING_ACCELERATION_STRUCTURE_DESC build_desc;
    D3D12_RAYTRACING_GEOMETRY_DESC geom_desc;
    D3D12_FEATURE_DATA_D3D12_OPTIONS5 options5;
    ID3D12Resource *vbo, *rtas, *scratch[2], *uav_tex;
    ID3D12GraphicsCommandList4 *list4;
    struct test_context_desc desc;
    struct test_context context;
    ID3D12Device5 *device5;
    uint64_t scratch_size;
    HRESULT hr;

    static const float triangle_verts[9] =
    {
        0.0f, 0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f,
    };

    memset(&desc, 0, sizeof(desc));
    desc.no_root_signature = true;
    desc.no_pipeline = true;
    desc.no_render_target = true;
    if (!init_test_context(&context, &desc))
        return;

    memset(&options5, 0, sizeof(options5));
    hr = ID3D12Device_CheckFeatureSupport(context.device, D3D12_FEATURE_D3D12_OPTIONS5,
            &options5, sizeof(options5));
    if (FAILED(hr) || options5.RaytracingTier < D3D12_RAYTRACING_TIER_1_0)
    {
        skip("Raytracing Tier 1.0 not supported.\n");
        destroy_test_context(&context);
        return;
    }

    hr = ID3D12Device_QueryInterface(context.device, &IID_ID3D12Device5, (void **)&device5);
    ok(hr == S_OK, "Failed to query ID3D12Device5, hr %#x.\n", (int)hr);
    hr = ID3D12GraphicsCommandList_QueryInterface(context.list, &IID_ID3D12GraphicsCommandList4, (void **)&list4);
    ok(hr == S_OK, "Failed to query ID3D12GraphicsCommandList4, hr %#x.\n", (int)hr);

    vbo = create_upload_buffer(context.device, sizeof(triangle_verts), triangle_verts);
    uav_tex = create_default_texture2d(context.device, 4, 4, 1, 1, DXGI_FORMAT_R32_UINT,
            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);

    memset(&geom_desc, 0, sizeof(geom_desc));
    geom_desc.Type = D3D12_RAYTRACING_GEOMETRY_TYPE_TRIANGLES;
    geom_desc.Flags = D3D12_RAYTRACING_GEOMETRY_FLAG_OPAQUE;
    geom_desc.Triangles.VertexBuffer.StartAddress = ID3D12Resource_GetGPUVirtualAddress(vbo);
    geom_desc.Triangles.VertexBuffer.StrideInBytes = 3 * sizeof(float);
    geom_desc.Triangles.VertexFormat = DXGI_FORMAT_R32G32B32_FLOAT;
    geom_desc.Triangles.VertexCount = 3;

    memset(&inputs, 0, sizeof(inputs));
    inputs.Type = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL;
    inputs.Flags = D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_ALLOW_UPDATE;
    inputs.NumDescs = 1;
    inputs.DescsLayout = D3D12_ELEMENTS_LAYOUT_ARRAY;
    inputs.pGeometryDescs = &geom_desc;

    memset(&prebuild_info, 0, sizeof(prebuild_info));
    ID3D12Device5_GetRaytracingAccelerationStructurePrebuildInfo(device5, &inputs, &prebuild_info);
    ok(prebuild_info.ResultDataMaxSizeInBytes > 0, "Expected non-zero RTAS size.\n");

    scratch_size = prebuild_info.ScratchDataSizeInBytes;
    if (prebuild_info.UpdateScratchDataSizeInBytes > scratch_size)
        scratch_size = prebuild_info.UpdateScratchDataSizeInBytes;
    if (scratch_size < 256)
        scratch_size = 256;

    scratch[0] = create_default_buffer(context.device, scratch_size,
            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    scratch[1] = create_default_buffer(context.device, scratch_size,
            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    rtas = create_default_buffer(context.device, prebuild_info.ResultDataMaxSizeInBytes,
            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,
            D3D12_RESOURCE_STATE_RAYTRACING_ACCELERATION_STRUCTURE);

    /* Case 1: Initial BLAS build -> AS UAV barrier -> in-place BLAS update. */
    memset(&build_desc, 0, sizeof(build_desc));
    build_desc.DestAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(rtas);
    build_desc.Inputs = inputs;
    build_desc.ScratchAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(scratch[0]);
    ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(list4, &build_desc, 0, NULL);
    uav_barrier(context.list, rtas);

    build_desc.SourceAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(rtas);
    build_desc.Inputs.Flags |= D3D12_RAYTRACING_ACCELERATION_STRUCTURE_BUILD_FLAG_PERFORM_UPDATE;
    build_desc.ScratchAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(scratch[1]);
    ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(list4, &build_desc, 0, NULL);
    uav_barrier(context.list, rtas);

    hr = ID3D12GraphicsCommandList_Close(context.list);
    ok(hr == S_OK, "Failed to close command list (case 1), hr %#x.\n", (int)hr);
    exec_command_list(context.queue, context.list);
    wait_queue_idle(context.device, context.queue);

    /* Case 2: Queued BLAS update -> texture UAV barrier (does not flush RTAS batch) ->
     * AS UAV barrier (flushes RTAS batch and must emit AS_BUILD barrier) -> BLAS update. */
    reset_command_list(context.list, context.allocator);
    build_desc.ScratchAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(scratch[0]);
    ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(list4, &build_desc, 0, NULL);
    uav_barrier(context.list, uav_tex);
    uav_barrier(context.list, rtas);

    build_desc.ScratchAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(scratch[1]);
    ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(list4, &build_desc, 0, NULL);
    uav_barrier(context.list, rtas);

    hr = ID3D12GraphicsCommandList_Close(context.list);
    ok(hr == S_OK, "Failed to close command list (case 2), hr %#x.\n", (int)hr);
    exec_command_list(context.queue, context.list);
    wait_queue_idle(context.device, context.queue);

    /* Case 3: Queued BLAS update -> texture UAV barrier (does not flush RTAS batch) ->
     * NULL UAV barrier (flushes RTAS batch and must emit AS_BUILD barrier) -> BLAS update. */
    reset_command_list(context.list, context.allocator);
    build_desc.ScratchAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(scratch[0]);
    ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(list4, &build_desc, 0, NULL);
    uav_barrier(context.list, uav_tex);
    uav_barrier(context.list, NULL);

    build_desc.ScratchAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(scratch[1]);
    ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(list4, &build_desc, 0, NULL);
    uav_barrier(context.list, rtas);

    hr = ID3D12GraphicsCommandList_Close(context.list);
    ok(hr == S_OK, "Failed to close command list (case 3), hr %#x.\n", (int)hr);
    exec_command_list(context.queue, context.list);
    wait_queue_idle(context.device, context.queue);

    /* Case 4: BLAS update -> plain-buffer scratch UAV barrier -> RTAS UAV barrier -> BLAS update.
     * Plain-buffer UAV barriers decouple RTAS read access from shaders, so the follow-up RTAS
     * UAV barrier must still emit AS_BUILD -> RTAS visibility. */
    reset_command_list(context.list, context.allocator);
    build_desc.ScratchAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(scratch[0]);
    ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(list4, &build_desc, 0, NULL);
    uav_barrier(context.list, scratch[0]);
    uav_barrier(context.list, rtas);

    build_desc.ScratchAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(scratch[0]);
    ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(list4, &build_desc, 0, NULL);
    uav_barrier(context.list, scratch[0]);
    uav_barrier(context.list, NULL);

    build_desc.ScratchAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(scratch[1]);
    ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(list4, &build_desc, 0, NULL);
    uav_barrier(context.list, rtas);

    hr = ID3D12GraphicsCommandList_Close(context.list);
    ok(hr == S_OK, "Failed to close command list (case 4), hr %#x.\n", (int)hr);
    exec_command_list(context.queue, context.list);
    wait_queue_idle(context.device, context.queue);

    /* Case 5: Texture UAV barrier followed by plain-buffer UAV barrier before BLAS update.
     * The texture UAV barrier omits AS_BUILD destination sync, so the follow-up buffer UAV
     * barrier must still synchronize prior shader work with AS_BUILD. */
    reset_command_list(context.list, context.allocator);
    uav_barrier(context.list, uav_tex);
    uav_barrier(context.list, scratch[0]);
    build_desc.ScratchAccelerationStructureData = ID3D12Resource_GetGPUVirtualAddress(scratch[0]);
    ID3D12GraphicsCommandList4_BuildRaytracingAccelerationStructure(list4, &build_desc, 0, NULL);
    uav_barrier(context.list, rtas);

    hr = ID3D12GraphicsCommandList_Close(context.list);
    ok(hr == S_OK, "Failed to close command list (case 5), hr %#x.\n", (int)hr);
    exec_command_list(context.queue, context.list);
    wait_queue_idle(context.device, context.queue);

    ID3D12Resource_Release(scratch[1]);
    ID3D12Resource_Release(scratch[0]);
    ID3D12Resource_Release(rtas);
    ID3D12Resource_Release(uav_tex);
    ID3D12Resource_Release(vbo);
    ID3D12GraphicsCommandList4_Release(list4);
    ID3D12Device5_Release(device5);
    destroy_test_context(&context);
}

void test_deferred_barrier_graphics_pso_and_war(void)
{
    ID3D12PipelineState *cs_uav_pso, *cs_store_pso, *no_uav_pso, *ps_uav_pso, *ps_cbv_pso;
    ID3D12Resource *uav_buf, *data_buf, *ib_buf, *copy_dst, *query_buf, *upload;
    ID3D12Resource *cb_red, *cb_blue, *cb_ib_valid, *cb_ib_zero;
    ID3D12RootSignature *uav_rs, *store_rs, *cbv_rs;
    D3D12_ROOT_SIGNATURE_DESC root_signature_desc;
    D3D12_ROOT_PARAMETER root_parameters[2];
    D3D12_QUERY_HEAP_DESC query_heap_desc;
    D3D12_RESOURCE_BARRIER split_barrier;
    D3D12_INDEX_BUFFER_VIEW ibv;
    ID3D12QueryHeap *query_heap;
    struct test_context_desc desc;
    struct resource_readback rb;
    struct test_context context;
    uint64_t ts0, ts1, ts2;
    uint32_t expected, value, zero = 0;
    unsigned int i;
    HRESULT hr;

    static const float white[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    static const struct
    {
        uint32_t pad[4];
        float color[4];
        uint32_t extra[56];
    }
    red_cb_data =
    {
        { 0, 0, 0, 0 },
        { 1.0f, 0.0f, 0.0f, 1.0f },
        { 0 },
    },
    blue_cb_data =
    {
        { 0, 0, 0, 0 },
        { 0.0f, 0.0f, 1.0f, 1.0f },
        { 0 },
    };
    static const struct
    {
        uint32_t pad[4];
        uint32_t data[60];
    }
    ib_valid_cb_data =
    {
        { 0, 0, 0, 0 },
        { 0x00010000u, 0x00000002u, 0, 0 },
    },
    ib_zero_cb_data =
    {
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    };

    static const DWORD cs_uav_code[] =
    {
        0x43425844, 0x7909aab0, 0xf8576455, 0x58f9dd61, 0x3e7e64f0, 0x00000001, 0x000000e0, 0x00000003,
        0x0000002c, 0x0000003c, 0x0000004c, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f,
        0x00000008, 0x00000000, 0x00000008, 0x58454853, 0x0000008c, 0x00050050, 0x00000023, 0x0100086a,
        0x04000059, 0x00208e46, 0x00000000, 0x00000001, 0x0300009d, 0x0011e000, 0x00000001, 0x02000068,
        0x00000001, 0x0400009b, 0x00000040, 0x00000001, 0x00000001, 0x0800001e, 0x00100012, 0x00000000,
        0x0020800a, 0x00000000, 0x00000000, 0x00004001, 0x0000000a, 0x0a0000ac, 0x0011e000, 0x00000001,
        0x00004001, 0x00000000, 0x0020800a, 0x00000000, 0x00000000, 0x0010000a, 0x00000000, 0x0100003e,
    };
    static const DWORD ps_uav_code[] =
    {
        0x43425844, 0x82fbce04, 0xa014204c, 0xc4d46d91, 0x1081c7a7, 0x00000001, 0x00000120, 0x00000003,
        0x0000002c, 0x0000003c, 0x00000070, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f,
        0x0000002c, 0x00000001, 0x00000008, 0x00000020, 0x00000000, 0x00000000, 0x00000003, 0x00000000,
        0x0000000f, 0x545f5653, 0x65677261, 0xabab0074, 0x58454853, 0x000000a8, 0x00000050, 0x0000002a,
        0x0100086a, 0x04000059, 0x00208e46, 0x00000000, 0x00000001, 0x0300009d, 0x0011e000, 0x00000001,
        0x03000065, 0x001020f2, 0x00000000, 0x02000068, 0x00000001, 0x0800001e, 0x00100012, 0x00000000,
        0x0020800a, 0x00000000, 0x00000000, 0x00004001, 0x00000002, 0x0a0000ac, 0x0011e000, 0x00000001,
        0x00004001, 0x00000000, 0x0020800a, 0x00000000, 0x00000000, 0x0010000a, 0x00000000, 0x08000036,
        0x001020f2, 0x00000000, 0x00004002, 0x00000000, 0x3f800000, 0x00000000, 0x3f800000, 0x0100003e,
    };
    static const DWORD cs_store_code[] =
    {
        0x43425844, 0x759a28a0, 0xdd34cd41, 0x73702692, 0x739a66ea, 0x00000001, 0x000000f0, 0x00000003,
        0x0000002c, 0x0000003c, 0x0000004c, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f,
        0x00000008, 0x00000000, 0x00000008, 0x58454853, 0x0000009c, 0x00050050, 0x00000027, 0x0100086a,
        0x04000859, 0x00208e46, 0x00000000, 0x00000005, 0x0300009d, 0x0011e000, 0x00000000, 0x0200005f,
        0x00022012, 0x02000068, 0x00000001, 0x0400009b, 0x00000004, 0x00000001, 0x00000001, 0x06000029,
        0x00100012, 0x00000000, 0x0002200a, 0x00004001, 0x00000004, 0x04000036, 0x00100022, 0x00000000,
        0x0002200a, 0x0a0000a6, 0x0011e0f2, 0x00000000, 0x0010000a, 0x00000000, 0x06208e46, 0x00000000,
        0x00000001, 0x0010001a, 0x00000000, 0x0100003e,
    };
    static const DWORD ps_cbv_code[] =
    {
        0x43425844, 0xd18ead43, 0x8b8264c1, 0x9c0a062d, 0xfc843226, 0x00000001, 0x000000e0, 0x00000003,
        0x0000002c, 0x00000060, 0x00000094, 0x4e475349, 0x0000002c, 0x00000001, 0x00000008, 0x00000020,
        0x00000000, 0x00000001, 0x00000003, 0x00000000, 0x0000000f, 0x505f5653, 0x5449534f, 0x004e4f49,
        0x4e47534f, 0x0000002c, 0x00000001, 0x00000008, 0x00000020, 0x00000000, 0x00000000, 0x00000003,
        0x00000000, 0x0000000f, 0x545f5653, 0x65677261, 0xabab0074, 0x58454853, 0x00000044, 0x00000050,
        0x00000011, 0x0100086a, 0x04000059, 0x00208e46, 0x00000000, 0x00000001, 0x03000065, 0x001020f2,
        0x00000000, 0x06000036, 0x001020f2, 0x00000000, 0x00208e46, 0x00000000, 0x00000000, 0x0100003e,
    };
    static const D3D12_SHADER_BYTECODE ps_uav = { ps_uav_code, sizeof(ps_uav_code) };
    static const D3D12_SHADER_BYTECODE ps_cbv = { ps_cbv_code, sizeof(ps_cbv_code) };

    memset(&desc, 0, sizeof(desc));
    desc.no_root_signature = true;
    desc.no_pipeline = true;
    if (!init_test_context(&context, &desc))
        return;

    /* Root signature for cs_uav / ps_uav: u1 + b0 (1 root constant). */
    root_parameters[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_UAV;
    root_parameters[0].Descriptor.ShaderRegister = 1;
    root_parameters[0].Descriptor.RegisterSpace = 0;
    root_parameters[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
    root_parameters[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
    root_parameters[1].Constants.ShaderRegister = 0;
    root_parameters[1].Constants.RegisterSpace = 0;
    root_parameters[1].Constants.Num32BitValues = 1;
    root_parameters[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
    memset(&root_signature_desc, 0, sizeof(root_signature_desc));
    root_signature_desc.NumParameters = ARRAY_SIZE(root_parameters);
    root_signature_desc.pParameters = root_parameters;
    hr = create_root_signature(context.device, &root_signature_desc, &uav_rs);
    ok(hr == S_OK, "Failed to create uav root signature, hr %#x.\n", (int)hr);

    /* Root signature for cs_store: b0 (CBV) + u0 (UAV). */
    root_parameters[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
    root_parameters[0].Descriptor.ShaderRegister = 0;
    root_parameters[0].Descriptor.RegisterSpace = 0;
    root_parameters[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
    root_parameters[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_UAV;
    root_parameters[1].Descriptor.ShaderRegister = 0;
    root_parameters[1].Descriptor.RegisterSpace = 0;
    root_parameters[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_ALL;
    hr = create_root_signature(context.device, &root_signature_desc, &store_rs);
    ok(hr == S_OK, "Failed to create store root signature, hr %#x.\n", (int)hr);

    cbv_rs = create_cb_root_signature(context.device, 0,
            D3D12_SHADER_VISIBILITY_PIXEL, D3D12_ROOT_SIGNATURE_FLAG_NONE);

    cs_uav_pso = create_compute_pipeline_state(context.device, uav_rs,
            shader_bytecode(cs_uav_code, sizeof(cs_uav_code)));
    cs_store_pso = create_compute_pipeline_state(context.device, store_rs,
            shader_bytecode(cs_store_code, sizeof(cs_store_code)));
    no_uav_pso = create_pipeline_state(context.device, uav_rs,
            context.render_target_desc.Format, NULL, NULL, NULL);
    ps_uav_pso = create_pipeline_state(context.device, uav_rs,
            context.render_target_desc.Format, NULL, &ps_uav, NULL);
    ps_cbv_pso = create_pipeline_state(context.device, cbv_rs,
            context.render_target_desc.Format, NULL, &ps_cbv, NULL);

    uav_buf = create_default_buffer(context.device, 256,
            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_DEST);
    data_buf = create_default_buffer(context.device, 256,
            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ib_buf = create_default_buffer(context.device, 256,
            D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    copy_dst = create_default_buffer(context.device, 256,
            D3D12_RESOURCE_FLAG_NONE, D3D12_RESOURCE_STATE_COPY_DEST);
    query_buf = create_default_buffer(context.device, 256,
            D3D12_RESOURCE_FLAG_NONE, D3D12_RESOURCE_STATE_COPY_DEST);
    upload = create_upload_buffer(context.device, sizeof(zero), &zero);
    cb_red = create_upload_buffer(context.device, sizeof(red_cb_data), &red_cb_data);
    cb_blue = create_upload_buffer(context.device, sizeof(blue_cb_data), &blue_cb_data);
    cb_ib_valid = create_upload_buffer(context.device, sizeof(ib_valid_cb_data), &ib_valid_cb_data);
    cb_ib_zero = create_upload_buffer(context.device, sizeof(ib_zero_cb_data), &ib_zero_cb_data);

    /* Part 1 & 2: Compute burst -> non-UAV graphics draw -> mid-RP switch to PS-UAV draw ->
     * pure-graphics PS-UAV -> UAV barrier -> PS-UAV -> UAV barrier -> compute dispatch. */
    ID3D12GraphicsCommandList_CopyBufferRegion(context.list, uav_buf, 0, upload, 0, sizeof(zero));
    transition_resource_state(context.list, uav_buf,
            D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);

    ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, uav_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, cs_uav_pso);
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(uav_buf));

    expected = 0;
    for (i = 0; i < 4; i++)
    {
        ID3D12GraphicsCommandList_SetComputeRoot32BitConstant(context.list, 1, expected, 0);
        ID3D12GraphicsCommandList_Dispatch(context.list, 1, 1, 1);
        uav_barrier(context.list, NULL);
        expected += 10;
    }

    ID3D12GraphicsCommandList_ClearRenderTargetView(context.list, context.rtv, white, 0, NULL);
    ID3D12GraphicsCommandList_OMSetRenderTargets(context.list, 1, &context.rtv, false, NULL);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(context.list, uav_rs);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(context.list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D12GraphicsCommandList_RSSetViewports(context.list, 1, &context.viewport);
    ID3D12GraphicsCommandList_RSSetScissorRects(context.list, 1, &context.scissor_rect);

    /* Non-UAV graphics PSO must not flush deferred UAV barrier prematurely. */
    ID3D12GraphicsCommandList_SetPipelineState(context.list, no_uav_pso);
    ID3D12GraphicsCommandList_DrawInstanced(context.list, 3, 1, 0, 0);

    /* Mid-render-pass switch to PS-UAV PSO must suspend, flush deferred FRAGMENT barrier, and resume. */
    ID3D12GraphicsCommandList_SetPipelineState(context.list, ps_uav_pso);
    ID3D12GraphicsCommandList_SetGraphicsRootUnorderedAccessView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(uav_buf));
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstant(context.list, 1, expected, 0);
    ID3D12GraphicsCommandList_DrawInstanced(context.list, 3, 1, 0, 0);
    expected += 2;

    /* Pure-graphics FRAGMENT -> FRAGMENT UAV barrier (defers COMPUTE) followed by another PS-UAV draw. */
    uav_barrier(context.list, NULL);
    ID3D12GraphicsCommandList_SetGraphicsRoot32BitConstant(context.list, 1, expected, 0);
    ID3D12GraphicsCommandList_DrawInstanced(context.list, 3, 1, 0, 0);
    expected += 2;

    /* Pure-graphics UAV barrier followed by compute dispatch reading final PS-UAV output. */
    uav_barrier(context.list, NULL);
    ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, uav_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, cs_uav_pso);
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(uav_buf));
    ID3D12GraphicsCommandList_SetComputeRoot32BitConstant(context.list, 1, expected, 0);
    ID3D12GraphicsCommandList_Dispatch(context.list, 1, 1, 1);
    expected += 10;

    transition_resource_state(context.list, uav_buf,
            D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_COPY_SOURCE);
    get_buffer_readback_with_command_list(uav_buf, DXGI_FORMAT_R32_UINT, &rb, context.queue, context.list);
    value = get_readback_uint(&rb, 0, 0, 0);
    ok(value == expected, "Parts 1-2: got UAV value %u, expected %u.\n", value, expected);
    release_resource_readback(&rb);

    /* Part 3a: Compute UAV -> GENERIC_READ (deferred non-UAV domain) -> unrelated compute ->
     * PS CBV draw -> GENERIC_READ -> UAV (WAR) -> compute overwrite. */
    reset_command_list(context.list, context.allocator);
    ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, store_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, cs_store_pso);
    ID3D12GraphicsCommandList_SetComputeRootConstantBufferView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(cb_red));
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(context.list, 1,
            ID3D12Resource_GetGPUVirtualAddress(data_buf));
    ID3D12GraphicsCommandList_Dispatch(context.list, 1, 1, 1);

    transition_resource_state(context.list, data_buf,
            D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_GENERIC_READ);

    /* Follow-up unrelated compute dispatch while data_buf's graphics barrier stays deferred. */
    transition_resource_state(context.list, uav_buf,
            D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, uav_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, cs_uav_pso);
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(uav_buf));
    ID3D12GraphicsCommandList_SetComputeRoot32BitConstant(context.list, 1, expected, 0);
    ID3D12GraphicsCommandList_Dispatch(context.list, 1, 1, 1);
    expected += 10;

    ID3D12GraphicsCommandList_ClearRenderTargetView(context.list, context.rtv, white, 0, NULL);
    ID3D12GraphicsCommandList_OMSetRenderTargets(context.list, 1, &context.rtv, false, NULL);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(context.list, cbv_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, ps_cbv_pso);
    ID3D12GraphicsCommandList_SetGraphicsRootConstantBufferView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(data_buf));
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(context.list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D12GraphicsCommandList_RSSetViewports(context.list, 1, &context.viewport);
    ID3D12GraphicsCommandList_RSSetScissorRects(context.list, 1, &context.scissor_rect);
    ID3D12GraphicsCommandList_DrawInstanced(context.list, 3, 1, 0, 0);

    /* WAR barrier back to UAV and immediate compute overwrite to blue. */
    transition_resource_state(context.list, data_buf,
            D3D12_RESOURCE_STATE_GENERIC_READ, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, store_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, cs_store_pso);
    ID3D12GraphicsCommandList_SetComputeRootConstantBufferView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(cb_blue));
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(context.list, 1,
            ID3D12Resource_GetGPUVirtualAddress(data_buf));
    ID3D12GraphicsCommandList_Dispatch(context.list, 1, 1, 1);

    /* Part 3b: UAV -> VERTEX_AND_CONSTANT_BUFFER -> PS CBV draw -> VERTEX_AND_CONSTANT_BUFFER -> UAV
     * (pure shader/vertex-input WAR without COPY_BIT) + CopyBufferRegion & DrawIndexedInstanced
     * on a no-resource PSO flushing INDEX_INPUT and COPY from deferred Domain B. */
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);
    check_sub_resource_uint(context.render_target, 0, context.queue, context.list, 0xff0000ff, 0);

    reset_command_list(context.list, context.allocator);
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);

    transition_resource_state(context.list, data_buf,
            D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);
    ID3D12GraphicsCommandList_ClearRenderTargetView(context.list, context.rtv, white, 0, NULL);
    ID3D12GraphicsCommandList_OMSetRenderTargets(context.list, 1, &context.rtv, false, NULL);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(context.list, cbv_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, ps_cbv_pso);
    ID3D12GraphicsCommandList_SetGraphicsRootConstantBufferView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(data_buf));
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(context.list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D12GraphicsCommandList_RSSetViewports(context.list, 1, &context.viewport);
    ID3D12GraphicsCommandList_RSSetScissorRects(context.list, 1, &context.scissor_rect);
    ID3D12GraphicsCommandList_DrawInstanced(context.list, 3, 1, 0, 0);

    transition_resource_state(context.list, data_buf,
            D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, store_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, cs_store_pso);
    ID3D12GraphicsCommandList_SetComputeRootConstantBufferView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(cb_red));
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(context.list, 1,
            ID3D12Resource_GetGPUVirtualAddress(data_buf));
    ID3D12GraphicsCommandList_Dispatch(context.list, 1, 1, 1);

    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);
    check_sub_resource_uint(context.render_target, 0, context.queue, context.list, 0xffff0000, 0);

    reset_command_list(context.list, context.allocator);
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);

    /* Compute writes index buffer {0, 1, 2} -> GENERIC_READ -> CopyBufferRegion + DrawIndexedInstanced
     * with no-resource PSO -> WAR overwrite with {0, 0, 0}. */
    ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, store_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, cs_store_pso);
    ID3D12GraphicsCommandList_SetComputeRootConstantBufferView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(cb_ib_valid));
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(context.list, 1,
            ID3D12Resource_GetGPUVirtualAddress(ib_buf));
    ID3D12GraphicsCommandList_Dispatch(context.list, 1, 1, 1);

    transition_resource_state(context.list, ib_buf,
            D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_GENERIC_READ);
    ID3D12GraphicsCommandList_CopyBufferRegion(context.list, copy_dst, 0, ib_buf, 0, 16);

    ibv.BufferLocation = ID3D12Resource_GetGPUVirtualAddress(ib_buf);
    ibv.SizeInBytes = 16;
    ibv.Format = DXGI_FORMAT_R16_UINT;
    ID3D12GraphicsCommandList_ClearRenderTargetView(context.list, context.rtv, white, 0, NULL);
    ID3D12GraphicsCommandList_OMSetRenderTargets(context.list, 1, &context.rtv, false, NULL);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(context.list, uav_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, no_uav_pso);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(context.list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D12GraphicsCommandList_IASetIndexBuffer(context.list, &ibv);
    ID3D12GraphicsCommandList_RSSetViewports(context.list, 1, &context.viewport);
    ID3D12GraphicsCommandList_RSSetScissorRects(context.list, 1, &context.scissor_rect);
    ID3D12GraphicsCommandList_DrawIndexedInstanced(context.list, 3, 1, 0, 0, 0);

    transition_resource_state(context.list, ib_buf,
            D3D12_RESOURCE_STATE_GENERIC_READ, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, store_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, cs_store_pso);
    ID3D12GraphicsCommandList_SetComputeRootConstantBufferView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(cb_ib_zero));
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(context.list, 1,
            ID3D12Resource_GetGPUVirtualAddress(ib_buf));
    ID3D12GraphicsCommandList_Dispatch(context.list, 1, 1, 1);

    transition_resource_state(context.list, copy_dst,
            D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_COPY_SOURCE);
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);
    check_sub_resource_uint(context.render_target, 0, context.queue, context.list, 0xff00ff00, 0);

    reset_command_list(context.list, context.allocator);
    get_buffer_readback_with_command_list(copy_dst, DXGI_FORMAT_R32_UINT, &rb, context.queue, context.list);
    ok(get_readback_uint(&rb, 0, 0, 0) == 0x00010000u,
            "Part 3b copy_dst[0]: got %#x, expected 0x00010000.\n", get_readback_uint(&rb, 0, 0, 0));
    ok(get_readback_uint(&rb, 1, 0, 0) == 0x00000002u,
            "Part 3b copy_dst[1]: got %#x, expected 0x00000002.\n", get_readback_uint(&rb, 1, 0, 0));
    release_resource_readback(&rb);

    /* Part 4: Legacy BEGIN_ONLY split barrier + mid-render-pass EndQuery(TIMESTAMP) +
     * deferred ResolveQueryData + slot reuse inside an active render pass. */
    memset(&query_heap_desc, 0, sizeof(query_heap_desc));
    query_heap_desc.Type = D3D12_QUERY_HEAP_TYPE_TIMESTAMP;
    query_heap_desc.Count = 2;
    hr = ID3D12Device_CreateQueryHeap(context.device, &query_heap_desc,
            &IID_ID3D12QueryHeap, (void **)&query_heap);
    ok(hr == S_OK, "Failed to create timestamp query heap, hr %#x.\n", (int)hr);

    reset_command_list(context.list, context.allocator);
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
    ID3D12GraphicsCommandList_ClearRenderTargetView(context.list, context.rtv, white, 0, NULL);
    ID3D12GraphicsCommandList_OMSetRenderTargets(context.list, 1, &context.rtv, false, NULL);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(context.list, uav_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, no_uav_pso);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(context.list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D12GraphicsCommandList_RSSetViewports(context.list, 1, &context.viewport);
    ID3D12GraphicsCommandList_RSSetScissorRects(context.list, 1, &context.scissor_rect);
    ID3D12GraphicsCommandList_DrawInstanced(context.list, 3, 1, 0, 0);

    /* Split BEGIN_ONLY barrier on unrelated resource inside active render pass. */
    memset(&split_barrier, 0, sizeof(split_barrier));
    split_barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    split_barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_BEGIN_ONLY;
    split_barrier.Transition.pResource = uav_buf;
    split_barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    split_barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_UNORDERED_ACCESS;
    split_barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_COPY_SOURCE;
    ID3D12GraphicsCommandList_ResourceBarrier(context.list, 1, &split_barrier);

    /* Mid-render-pass TIMESTAMP EndQuery + ResolveQueryData (deferred until RP ends). */
    ID3D12GraphicsCommandList_EndQuery(context.list, query_heap, D3D12_QUERY_TYPE_TIMESTAMP, 0);
    ID3D12GraphicsCommandList_ResolveQueryData(context.list, query_heap,
            D3D12_QUERY_TYPE_TIMESTAMP, 0, 1, query_buf, 0);

    ID3D12GraphicsCommandList_DrawInstanced(context.list, 3, 1, 0, 0);

    ID3D12GraphicsCommandList_EndQuery(context.list, query_heap, D3D12_QUERY_TYPE_TIMESTAMP, 1);
    ID3D12GraphicsCommandList_ResolveQueryData(context.list, query_heap,
            D3D12_QUERY_TYPE_TIMESTAMP, 1, 1, query_buf, sizeof(uint64_t));

    /* Reuse slot 0 while its resolve is pending: must flush pending resolve before overwriting slot 0. */
    ID3D12GraphicsCommandList_EndQuery(context.list, query_heap, D3D12_QUERY_TYPE_TIMESTAMP, 0);
    ID3D12GraphicsCommandList_ResolveQueryData(context.list, query_heap,
            D3D12_QUERY_TYPE_TIMESTAMP, 0, 1, query_buf, 2 * sizeof(uint64_t));

    split_barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_END_ONLY;
    ID3D12GraphicsCommandList_ResourceBarrier(context.list, 1, &split_barrier);
    transition_resource_state(context.list, query_buf,
            D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_COPY_SOURCE);
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);

    get_buffer_readback_with_command_list(query_buf, DXGI_FORMAT_UNKNOWN, &rb, context.queue, context.list);
    ts0 = get_readback_uint64(&rb, 0, 0);
    ts1 = get_readback_uint64(&rb, 1, 0);
    ts2 = get_readback_uint64(&rb, 2, 0);
    ok(ts0 != 0, "Part 4: ts0 is 0.\n");
    ok(ts1 != 0, "Part 4: ts1 is 0.\n");
    ok(ts2 != 0, "Part 4: ts2 is 0.\n");
    ok(ts1 >= ts0, "Part 4: ts1 %"PRIu64" < ts0 %"PRIu64".\n", ts1, ts0);
    ok(ts2 >= ts0, "Part 4: ts2 %"PRIu64" < ts0 %"PRIu64".\n", ts2, ts0);
    release_resource_readback(&rb);

    reset_command_list(context.list, context.allocator);
    check_sub_resource_uint(context.render_target, 0, context.queue, context.list, 0xff00ff00, 0);

    /* Part 4b: Deferred UAV -> GENERIC_READ (pending COPY_BIT in pending_res_dst_stages)
     * + in-render-pass TIMESTAMP ResolveQueryData + render-pass end. */
    reset_command_list(context.list, context.allocator);
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
    transition_resource_state(context.list, query_buf,
            D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_COPY_DEST);

    ID3D12GraphicsCommandList_SetComputeRootSignature(context.list, store_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, cs_store_pso);
    ID3D12GraphicsCommandList_SetComputeRootConstantBufferView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(cb_ib_valid));
    ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(context.list, 1,
            ID3D12Resource_GetGPUVirtualAddress(ib_buf));
    ID3D12GraphicsCommandList_Dispatch(context.list, 1, 1, 1);

    transition_resource_state(context.list, ib_buf,
            D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_GENERIC_READ);

    ID3D12GraphicsCommandList_ClearRenderTargetView(context.list, context.rtv, white, 0, NULL);
    ID3D12GraphicsCommandList_OMSetRenderTargets(context.list, 1, &context.rtv, false, NULL);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(context.list, uav_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, no_uav_pso);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(context.list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D12GraphicsCommandList_RSSetViewports(context.list, 1, &context.viewport);
    ID3D12GraphicsCommandList_RSSetScissorRects(context.list, 1, &context.scissor_rect);
    ID3D12GraphicsCommandList_DrawInstanced(context.list, 3, 1, 0, 0);

    ID3D12GraphicsCommandList_EndQuery(context.list, query_heap, D3D12_QUERY_TYPE_TIMESTAMP, 0);
    ID3D12GraphicsCommandList_ResolveQueryData(context.list, query_heap,
            D3D12_QUERY_TYPE_TIMESTAMP, 0, 1, query_buf, 0);

    transition_resource_state(context.list, query_buf,
            D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_COPY_SOURCE);
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);
    transition_resource_state(context.list, ib_buf,
            D3D12_RESOURCE_STATE_GENERIC_READ, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);

    get_buffer_readback_with_command_list(query_buf, DXGI_FORMAT_UNKNOWN, &rb, context.queue, context.list);
    ts0 = get_readback_uint64(&rb, 0, 0);
    ok(ts0 != 0, "Part 4b: ts0 is 0.\n");
    release_resource_readback(&rb);

    /* Part 4c: Deferred SRV -> COPY_DEST (pending write_after_read_hazard_stages)
     * + in-render-pass TIMESTAMP ResolveQueryData + render-pass end. */
    reset_command_list(context.list, context.allocator);
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
    transition_resource_state(context.list, query_buf,
            D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_COPY_DEST);
    transition_resource_state(context.list, data_buf,
            D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);

    ID3D12GraphicsCommandList_ClearRenderTargetView(context.list, context.rtv, white, 0, NULL);
    ID3D12GraphicsCommandList_OMSetRenderTargets(context.list, 1, &context.rtv, false, NULL);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(context.list, cbv_rs);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, ps_cbv_pso);
    ID3D12GraphicsCommandList_SetGraphicsRootConstantBufferView(context.list, 0,
            ID3D12Resource_GetGPUVirtualAddress(cb_blue));
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(context.list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D12GraphicsCommandList_RSSetViewports(context.list, 1, &context.viewport);
    ID3D12GraphicsCommandList_RSSetScissorRects(context.list, 1, &context.scissor_rect);
    ID3D12GraphicsCommandList_DrawInstanced(context.list, 3, 1, 0, 0);

    transition_resource_state(context.list, data_buf,
            D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_COPY_DEST);

    ID3D12GraphicsCommandList_EndQuery(context.list, query_heap, D3D12_QUERY_TYPE_TIMESTAMP, 0);
    ID3D12GraphicsCommandList_ResolveQueryData(context.list, query_heap,
            D3D12_QUERY_TYPE_TIMESTAMP, 0, 1, query_buf, 0);

    transition_resource_state(context.list, query_buf,
            D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_COPY_SOURCE);
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);

    get_buffer_readback_with_command_list(query_buf, DXGI_FORMAT_UNKNOWN, &rb, context.queue, context.list);
    ts0 = get_readback_uint64(&rb, 0, 0);
    ok(ts0 != 0, "Part 4c: ts0 is 0.\n");
    release_resource_readback(&rb);

    ID3D12QueryHeap_Release(query_heap);
    ID3D12Resource_Release(cb_ib_zero);
    ID3D12Resource_Release(cb_ib_valid);
    ID3D12Resource_Release(cb_blue);
    ID3D12Resource_Release(cb_red);
    ID3D12Resource_Release(upload);
    ID3D12Resource_Release(query_buf);
    ID3D12Resource_Release(copy_dst);
    ID3D12Resource_Release(ib_buf);
    ID3D12Resource_Release(data_buf);
    ID3D12Resource_Release(uav_buf);
    ID3D12PipelineState_Release(ps_cbv_pso);
    ID3D12PipelineState_Release(ps_uav_pso);
    ID3D12PipelineState_Release(no_uav_pso);
    ID3D12PipelineState_Release(cs_store_pso);
    ID3D12PipelineState_Release(cs_uav_pso);
    ID3D12RootSignature_Release(cbv_rs);
    ID3D12RootSignature_Release(store_rs);
    ID3D12RootSignature_Release(uav_rs);
    destroy_test_context(&context);
}
