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
#include "hashmap.h"

void test_get_cached_blob(void)
{
    D3D12_COMPUTE_PIPELINE_STATE_DESC compute_desc;
    D3D12_GRAPHICS_PIPELINE_STATE_DESC graphics_desc;
    D3D12_ROOT_SIGNATURE_DESC root_signature_desc;
    ID3D12RootSignature *root_signature_alt;
    ID3D12RootSignature *root_signature;
    struct test_context context;
    ID3D12PipelineState *state;
    ID3D12Device *device;
    ID3DBlob *blob2;
    ID3DBlob *blob;
    HRESULT hr;

#if 0
    float4 main() : SV_POSITION {
            return float4(0.0f, 0.0f, 0.0f, 0.0f);
    }
#endif
    static const DWORD vs_dxbc[] =
    {
        0x43425844, 0xae39b246, 0xddd05b5a, 0x5057a6a2, 0x034461ee, 0x00000001, 0x000000b8, 0x00000003,
        0x0000002c, 0x0000003c, 0x00000070, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f,
        0x0000002c, 0x00000001, 0x00000008, 0x00000020, 0x00000000, 0x00000001, 0x00000003, 0x00000000,
        0x0000000f, 0x505f5653, 0x5449534f, 0x004e4f49, 0x58454853, 0x00000040, 0x00010050, 0x00000010,
        0x0100086a, 0x04000067, 0x001020f2, 0x00000000, 0x00000001, 0x08000036, 0x001020f2, 0x00000000,
        0x00004002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x0100003e,
    };

#if 0
    float4 main() : SV_TARGET {
            return float4(1.0f, 1.0f, 1.0f, 1.0f);
    }
#endif
    static const DWORD ps_dxbc[] =
    {
        0x43425844, 0x29b14cf3, 0xb991cf90, 0x9e455ffc, 0x4675b046, 0x00000001, 0x000000b4, 0x00000003,
        0x0000002c, 0x0000003c, 0x00000070, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f,
        0x0000002c, 0x00000001, 0x00000008, 0x00000020, 0x00000000, 0x00000000, 0x00000003, 0x00000000,
        0x0000000f, 0x545f5653, 0x45475241, 0xabab0054, 0x58454853, 0x0000003c, 0x00000050, 0x0000000f,
        0x0100086a, 0x03000065, 0x001020f2, 0x00000000, 0x08000036, 0x001020f2, 0x00000000, 0x00004002,
        0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x0100003e,
    };

#if 0
    [numthreads(1,1,1)]
    void main() { }
#endif
    static const DWORD cs_dxbc[] =
    {
        0x43425844, 0x1acc3ad0, 0x71c7b057, 0xc72c4306, 0xf432cb57, 0x00000001, 0x00000074, 0x00000003, 
        0x0000002c, 0x0000003c, 0x0000004c, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f, 
        0x00000008, 0x00000000, 0x00000008, 0x58454853, 0x00000020, 0x00050050, 0x00000008, 0x0100086a, 
        0x0400009b, 0x00000001, 0x00000001, 0x00000001, 0x0100003e,
    };

#if 0
    [numthreads(2,1,1)]
    void main() { }
#endif
    static const DWORD cs_dxbc_2[] =
    {
        0x43425844, 0xcdd3f1fb, 0x7e892d91, 0xe5a2ea15, 0xab4fc56d, 0x00000001, 0x00000074, 0x00000003,
        0x0000002c, 0x0000003c, 0x0000004c, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f,
        0x00000008, 0x00000000, 0x00000008, 0x58454853, 0x00000020, 0x00050050, 0x00000008, 0x0100086a,
        0x0400009b, 0x00000002, 0x00000001, 0x00000001, 0x0100003e,
    };

    if (!init_test_context(&context, NULL))
        return;

    device = context.device;

    memset(&root_signature_desc, 0, sizeof(root_signature_desc));
    hr = create_root_signature(device, &root_signature_desc, &root_signature);
    ok(hr == S_OK, "Failed to create root signature, hr %#x.\n", (int)hr);

    root_signature_desc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;
    hr = create_root_signature(device, &root_signature_desc, &root_signature_alt);
    ok(hr == S_OK, "Failed to create root signature, hr %#x.\n", (int)hr);

    memset(&compute_desc, 0, sizeof(compute_desc));
    compute_desc.pRootSignature = root_signature;
    compute_desc.CS.pShaderBytecode = cs_dxbc;
    compute_desc.CS.BytecodeLength = sizeof(cs_dxbc);

    hr = ID3D12Device_CreateComputePipelineState(device,
            &compute_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == S_OK, "Failed to create compute pipeline, hr %#x.\n", (int)hr);

    hr = ID3D12PipelineState_GetCachedBlob(state, &blob);
    ok(hr == S_OK, "Failed to get cached blob, hr %#x.\n", (int)hr);
    ok(ID3D10Blob_GetBufferSize(blob) > 0, "Cached blob is empty.\n");

    ID3D12PipelineState_Release(state);

    compute_desc.CachedPSO.pCachedBlob = ID3D10Blob_GetBufferPointer(blob);
    compute_desc.CachedPSO.CachedBlobSizeInBytes = ID3D10Blob_GetBufferSize(blob);

    hr = ID3D12Device_CreateComputePipelineState(device,
            &compute_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == S_OK, "Failed to create compute pipeline, hr %#x.\n", (int)hr);

    /* GetCachedBlob on a cache-restored PSO must still serialize the pipeline cache, not a 112-byte dummy blob. */
    hr = ID3D12PipelineState_GetCachedBlob(state, &blob2);
    ok(hr == S_OK, "Failed to get cached blob from restored compute PSO, hr %#x.\n", (int)hr);
    if (ID3D10Blob_GetBufferSize(blob) > 112)
        ok(ID3D10Blob_GetBufferSize(blob2) > 112,
                "Restored compute PSO cached blob looks like a metadata-only dummy (%zu bytes).\n",
                ID3D10Blob_GetBufferSize(blob2));
    ID3D12PipelineState_Release(state);

    compute_desc.CachedPSO.pCachedBlob = ID3D10Blob_GetBufferPointer(blob2);
    compute_desc.CachedPSO.CachedBlobSizeInBytes = ID3D10Blob_GetBufferSize(blob2);
    hr = ID3D12Device_CreateComputePipelineState(device,
            &compute_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == S_OK, "Failed to create compute pipeline from re-exported blob, hr %#x.\n", (int)hr);
    ID3D12PipelineState_Release(state);
    ID3D10Blob_Release(blob2);

    compute_desc.CachedPSO.pCachedBlob = ID3D10Blob_GetBufferPointer(blob);
    compute_desc.CachedPSO.CachedBlobSizeInBytes = ID3D10Blob_GetBufferSize(blob);

    /* Using mismatched shader code must fail. */
    compute_desc.CS.pShaderBytecode = cs_dxbc_2;
    compute_desc.CS.BytecodeLength = sizeof(cs_dxbc_2);
    hr = ID3D12Device_CreateComputePipelineState(device,
            &compute_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == E_INVALIDARG, "Unexpected hr %#x.\n", (int)hr);

    /* Using mismatched root signature must fail. */
    compute_desc.CS.pShaderBytecode = cs_dxbc;
    compute_desc.CS.BytecodeLength = sizeof(cs_dxbc);
    compute_desc.pRootSignature = root_signature_alt;
    hr = ID3D12Device_CreateComputePipelineState(device,
            &compute_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == E_INVALIDARG, "Unexpected hr %#x.\n", (int)hr);

    ID3D10Blob_Release(blob);

    /* Repeat the GetCachedBlob -> restore -> GetCachedBlob -> restore round-trip for a graphics PSO. */
    memset(&graphics_desc, 0, sizeof(graphics_desc));
    graphics_desc.pRootSignature = root_signature;
    graphics_desc.VS.pShaderBytecode = vs_dxbc;
    graphics_desc.VS.BytecodeLength = sizeof(vs_dxbc);
    graphics_desc.PS.pShaderBytecode = ps_dxbc;
    graphics_desc.PS.BytecodeLength = sizeof(ps_dxbc);
    graphics_desc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
    graphics_desc.RasterizerState.CullMode = D3D12_CULL_MODE_BACK;
    graphics_desc.RasterizerState.FrontCounterClockwise = true;
    graphics_desc.SampleMask = 0x1;
    graphics_desc.SampleDesc.Count = 1;
    graphics_desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    graphics_desc.NumRenderTargets = 1;
    graphics_desc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;

    hr = ID3D12Device_CreateGraphicsPipelineState(device,
            &graphics_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == S_OK, "Failed to create graphics pipeline, hr %#x.\n", (int)hr);
    hr = ID3D12PipelineState_GetCachedBlob(state, &blob);
    ok(hr == S_OK, "Failed to get graphics cached blob, hr %#x.\n", (int)hr);
    ok(ID3D10Blob_GetBufferSize(blob) > 0, "Graphics cached blob is empty.\n");
    ID3D12PipelineState_Release(state);

    graphics_desc.CachedPSO.pCachedBlob = ID3D10Blob_GetBufferPointer(blob);
    graphics_desc.CachedPSO.CachedBlobSizeInBytes = ID3D10Blob_GetBufferSize(blob);
    hr = ID3D12Device_CreateGraphicsPipelineState(device,
            &graphics_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == S_OK, "Failed to restore graphics pipeline from cached blob, hr %#x.\n", (int)hr);

    hr = ID3D12PipelineState_GetCachedBlob(state, &blob2);
    ok(hr == S_OK, "Failed to get cached blob from restored graphics PSO, hr %#x.\n", (int)hr);
    if (ID3D10Blob_GetBufferSize(blob) > 112)
        ok(ID3D10Blob_GetBufferSize(blob2) > 112,
                "Restored graphics PSO cached blob looks like a metadata-only dummy (%zu bytes).\n",
                ID3D10Blob_GetBufferSize(blob2));
    ID3D12PipelineState_Release(state);

    graphics_desc.CachedPSO.pCachedBlob = ID3D10Blob_GetBufferPointer(blob2);
    graphics_desc.CachedPSO.CachedBlobSizeInBytes = ID3D10Blob_GetBufferSize(blob2);
    hr = ID3D12Device_CreateGraphicsPipelineState(device,
            &graphics_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == S_OK, "Failed to restore graphics pipeline from re-exported blob, hr %#x.\n", (int)hr);
    ID3D12PipelineState_Release(state);

    ID3D10Blob_Release(blob2);
    ID3D10Blob_Release(blob);

    ID3D12RootSignature_Release(root_signature);
    ID3D12RootSignature_Release(root_signature_alt);
    destroy_test_context(&context);
}

void test_pipeline_library(void)
{
    D3D12_GRAPHICS_PIPELINE_STATE_DESC graphics_desc;
    D3D12_COMPUTE_PIPELINE_STATE_DESC compute_desc;
    D3D12_ROOT_SIGNATURE_DESC root_signature_desc;
    ID3D12PipelineLibrary *pipeline_library;
    ID3D12RootSignature *root_signature;
    unsigned int reference_refcount;
    struct test_context context;
    ID3D12PipelineState *state3;
    ID3D12PipelineState *state2;
    ID3D12PipelineState *state;
    size_t serialized_size;
    ID3D12Device1 *device1;
    void *serialized_data;
    ID3D12Device *device;
    ID3D12Fence *fence;
    HRESULT hr;

#if 0
    [numthreads(1,1,1)]
    void main() { }
#endif
    static const DWORD cs_dxbc[] =
    {
        0x43425844, 0x1acc3ad0, 0x71c7b057, 0xc72c4306, 0xf432cb57, 0x00000001, 0x00000074, 0x00000003, 
        0x0000002c, 0x0000003c, 0x0000004c, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f, 
        0x00000008, 0x00000000, 0x00000008, 0x58454853, 0x00000020, 0x00050050, 0x00000008, 0x0100086a, 
        0x0400009b, 0x00000001, 0x00000001, 0x00000001, 0x0100003e,
    };

#if 0
    float4 main() : SV_POSITION {
            return float4(0.0f, 0.0f, 0.0f, 0.0f);
    }
#endif
    static const DWORD vs_dxbc[] =
    {
        0x43425844, 0xae39b246, 0xddd05b5a, 0x5057a6a2, 0x034461ee, 0x00000001, 0x000000b8, 0x00000003, 
        0x0000002c, 0x0000003c, 0x00000070, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f, 
        0x0000002c, 0x00000001, 0x00000008, 0x00000020, 0x00000000, 0x00000001, 0x00000003, 0x00000000, 
        0x0000000f, 0x505f5653, 0x5449534f, 0x004e4f49, 0x58454853, 0x00000040, 0x00010050, 0x00000010, 
        0x0100086a, 0x04000067, 0x001020f2, 0x00000000, 0x00000001, 0x08000036, 0x001020f2, 0x00000000, 
        0x00004002, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x0100003e,
    };

#if 0
    float4 main() : SV_TARGET {
            return float4(1.0f, 1.0f, 1.0f, 1.0f);
    }
#endif
    static const DWORD ps_dxbc[] =
    {
        0x43425844, 0x29b14cf3, 0xb991cf90, 0x9e455ffc, 0x4675b046, 0x00000001, 0x000000b4, 0x00000003, 
        0x0000002c, 0x0000003c, 0x00000070, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f, 
        0x0000002c, 0x00000001, 0x00000008, 0x00000020, 0x00000000, 0x00000000, 0x00000003, 0x00000000, 
        0x0000000f, 0x545f5653, 0x45475241, 0xabab0054, 0x58454853, 0x0000003c, 0x00000050, 0x0000000f, 
        0x0100086a, 0x03000065, 0x001020f2, 0x00000000, 0x08000036, 0x001020f2, 0x00000000, 0x00004002, 
        0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x0100003e,
    };

    const WCHAR *graphics_name = u"GRAPHICS";
    const WCHAR *compute_name  = u"COMPUTE";

    if (!init_test_context(&context, NULL))
        return;

    device = context.device;

    if (FAILED(hr = ID3D12Device_QueryInterface(device, &IID_ID3D12Device1, (void**)&device1)))
    {
        skip("ID3D12Device1 not available.\n");
        return;
    }

    /* Test adding pipelines to an empty pipeline library */
    hr = ID3D12Device1_CreatePipelineLibrary(device1, NULL, 0, &IID_ID3D12PipelineLibrary, (void**)&pipeline_library);
    ok(hr == S_OK, "Failed to create pipeline library, hr %#x.\n", (int)hr);

    /* ppData == NULL means a query */
    hr = ID3D12Device1_CreatePipelineLibrary(device1, NULL, 0, NULL, NULL);
    ok(hr == S_FALSE, "Failed to query pipeline library, hr %#x.\n", (int)hr);

    memset(&root_signature_desc, 0, sizeof(root_signature_desc));
    hr = create_root_signature(device, &root_signature_desc, &root_signature);
    ok(hr == S_OK, "Failed to create root signature, hr %#x.\n", (int)hr);

    memset(&compute_desc, 0, sizeof(compute_desc));
    compute_desc.pRootSignature = root_signature;
    compute_desc.CS.pShaderBytecode = cs_dxbc;
    compute_desc.CS.BytecodeLength = sizeof(cs_dxbc);

    hr = ID3D12PipelineLibrary_LoadComputePipeline(pipeline_library,
            compute_name, &compute_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == E_INVALIDARG, "Unexpected hr %#x.\n", (int)hr);

    hr = ID3D12Device_CreateComputePipelineState(device,
            &compute_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == S_OK, "Failed to create compute pipeline, hr %#x.\n", (int)hr);

    hr = ID3D12PipelineLibrary_StorePipeline(pipeline_library, compute_name, state);
    ok(hr == S_OK, "Failed to store compute pipeline, hr %x.\n", (int)hr);

    ID3D12PipelineState_Release(state);

    memset(&graphics_desc, 0, sizeof(graphics_desc));
    graphics_desc.pRootSignature = root_signature;
    graphics_desc.VS.pShaderBytecode = vs_dxbc;
    graphics_desc.VS.BytecodeLength = sizeof(vs_dxbc);
    graphics_desc.PS.pShaderBytecode = ps_dxbc;
    graphics_desc.PS.BytecodeLength = sizeof(ps_dxbc);
    graphics_desc.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
    graphics_desc.RasterizerState.CullMode = D3D12_CULL_MODE_BACK;
    graphics_desc.RasterizerState.FrontCounterClockwise = true;
    graphics_desc.SampleMask = 0x1;
    graphics_desc.SampleDesc.Count = 1;
    graphics_desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    graphics_desc.NumRenderTargets = 1;
    graphics_desc.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM;

    hr = ID3D12PipelineLibrary_LoadGraphicsPipeline(pipeline_library,
            graphics_name, &graphics_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == E_INVALIDARG, "Unexpected hr %#x.\n", (int)hr);

    hr = ID3D12Device_CreateGraphicsPipelineState(device,
            &graphics_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == S_OK, "Failed to create graphics pipeline, hr %#x.\n", (int)hr);

    hr = ID3D12PipelineLibrary_StorePipeline(pipeline_library, graphics_name, state);
    ok(hr == S_OK, "Failed to store graphics pipeline, hr %x.\n", (int)hr);

    /* Try to load PSO after a Store. Verify that we have a ref-count. */
    hr = ID3D12PipelineLibrary_LoadGraphicsPipeline(pipeline_library, graphics_name, &graphics_desc,
            &IID_ID3D12PipelineState, (void**)&state2);
    ok(hr == S_OK, "Failed to load graphics pipeline, hr %x.\n", (int)hr);
    ok(state == state2, "Resulting PSOs must point to same object.\n");
    ok(get_refcount(state2) == 2, "Refcount %u != 2.\n", get_refcount(state2));

    hr = ID3D12PipelineLibrary_StorePipeline(pipeline_library, compute_name, state);
    ok(hr == E_INVALIDARG, "Storing pipeline with already existing name succeeded, hr %x.\n", (int)hr);

    ID3D12PipelineState_Release(state);
    ID3D12PipelineState_Release(state2);

    /* Test looking up pipelines in a new pipeline library */
    hr = ID3D12PipelineLibrary_LoadComputePipeline(pipeline_library,
            compute_name, &compute_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == S_OK, "Failed to load compute pipeline from pipeline library, hr %#x.\n", (int)hr);
    ID3D12PipelineState_Release(state);

    hr = ID3D12PipelineLibrary_LoadGraphicsPipeline(pipeline_library,
            graphics_name, &graphics_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == S_OK, "Failed to load graphics pipeline from pipeline library, hr %#x.\n", (int)hr);
    ID3D12PipelineState_Release(state);

    /* Verify that modifying a PSO description must be invalidated by runtime. */
    graphics_desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_LINE;
    hr = ID3D12PipelineLibrary_LoadGraphicsPipeline(pipeline_library,
            graphics_name, &graphics_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == E_INVALIDARG, "Unexpected result, hr %#x.\n", (int)hr);
    graphics_desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;

    serialized_size = ID3D12PipelineLibrary_GetSerializedSize(pipeline_library);
    ok(serialized_size > 0, "Serialized size for pipeline library is 0.\n");

    serialized_data = malloc(serialized_size);
    hr = ID3D12PipelineLibrary_Serialize(pipeline_library, serialized_data, serialized_size - 1);
    ok(hr == E_INVALIDARG, "Unexpected hr %#x.\n", (int)hr);

    hr = ID3D12PipelineLibrary_Serialize(pipeline_library, serialized_data, serialized_size);
    ok(hr == S_OK, "Failed to serialize pipeline library, hr %#x.\n", (int)hr);

    ID3D12PipelineLibrary_Release(pipeline_library);

    /* Test deserializing a pipeline library */
    hr = ID3D12Device1_CreatePipelineLibrary(device1, serialized_data,
            serialized_size, &IID_ID3D12PipelineLibrary, (void**)&pipeline_library);
    ok(hr == S_OK, "Failed to create pipeline library, hr %#x.\n", (int)hr);

    /* Verify that PSO library must internally ref-count a unique PSO. */
    hr = ID3D12PipelineLibrary_LoadGraphicsPipeline(pipeline_library,
            graphics_name, &graphics_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == S_OK, "Failed to load graphics pipeline from pipeline library, hr %#x.\n", (int)hr);
    hr = ID3D12PipelineLibrary_LoadGraphicsPipeline(pipeline_library,
            graphics_name, &graphics_desc, &IID_ID3D12PipelineState, (void**)&state2);
    ok(hr == S_OK, "Failed to load graphics pipeline from pipeline library, hr %#x.\n", (int)hr);
    hr = ID3D12PipelineLibrary_LoadGraphicsPipeline(pipeline_library,
            graphics_name, &graphics_desc, &IID_ID3D12PipelineState, (void**)&state3);
    ok(hr == S_OK, "Failed to load graphics pipeline from pipeline library, hr %#x.\n", (int)hr);

    ok(state == state2 && state == state3, "Resulting PSOs must point to same object.\n");
    ok(get_refcount(state) == 3, "Refcount %u != 3.\n", get_refcount(state));
    ok(get_refcount(state2) == 3, "Refcount %u != 3.\n", get_refcount(state2));
    ok(get_refcount(state3) == 3, "Refcount %u != 3.\n", get_refcount(state3));
    ID3D12PipelineState_Release(state);
    ID3D12PipelineState_Release(state2);
    ID3D12PipelineState_Release(state3);

    reference_refcount = get_refcount(context.device);

    /* Verify that PSO library must internally ref-count a unique PSO. */
    hr = ID3D12PipelineLibrary_LoadComputePipeline(pipeline_library,
            compute_name, &compute_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == S_OK, "Failed to load compute pipeline from pipeline library, hr %#x.\n", (int)hr);
    hr = ID3D12PipelineLibrary_LoadComputePipeline(pipeline_library,
            compute_name, &compute_desc, &IID_ID3D12PipelineState, (void**)&state2);
    ok(hr == S_OK, "Failed to load compute pipeline from pipeline library, hr %#x.\n", (int)hr);
    hr = ID3D12PipelineLibrary_LoadComputePipeline(pipeline_library,
            compute_name, &compute_desc, &IID_ID3D12PipelineState, (void**)&state3);
    ok(hr == S_OK, "Failed to load compute pipeline from pipeline library, hr %#x.\n", (int)hr);

    ok(get_refcount(context.device) == reference_refcount + 1, "Refcount %u != %u\n", get_refcount(context.device), reference_refcount + 1);
    ID3D12Device_CreateFence(context.device, 0, D3D12_FENCE_FLAG_NONE, &IID_ID3D12Fence, (void**)&fence);
    ok(get_refcount(context.device) == reference_refcount + 2, "Refcount %u != %u\n", get_refcount(context.device), reference_refcount + 2);

    ID3D12PipelineState_SetPrivateDataInterface(state, &IID_ID3D12Fence, (const IUnknown *)fence);
    ok(get_refcount(fence) == 2, "Refcount %u != 2.\n", get_refcount(fence));

    ok(state == state2 && state == state3, "Resulting PSOs must point to same object.\n");
    ok(state && get_refcount(state) == 3, "Refcount %u != 3.\n", get_refcount(state));
    ok(state2 && get_refcount(state2) == 3, "Refcount %u != 3.\n", get_refcount(state2));
    ok(state3 && get_refcount(state3) == 3, "Refcount %u != 3.\n", get_refcount(state3));
    ID3D12PipelineState_Release(state);
    ID3D12PipelineState_Release(state2);
    ok(get_refcount(fence) == 2, "Refcount %u != 2.\n", get_refcount(fence));
    ok(get_refcount(context.device) == reference_refcount + 2, "Refcount %u != %u\n",
            get_refcount(context.device), reference_refcount + 2);
    ok(ID3D12PipelineState_Release(state3) == 0, "Refcount did not hit 0.\n");
    /* Releasing the last public reference does not release private data. */
    ok(get_refcount(fence) == 2, "Refcount %u != 2.\n", get_refcount(fence));
    /* Device ref count does release however ... */
    ok(get_refcount(context.device) == reference_refcount + 1, "Refcount %u != %u\n",
            get_refcount(context.device), reference_refcount + 1);

    hr = ID3D12PipelineLibrary_LoadComputePipeline(pipeline_library,
        compute_name, &compute_desc, &IID_ID3D12PipelineState, (void**)&state2);
    /* Device ref count increases here again. */
    ok(get_refcount(context.device) == reference_refcount + 2, "Refcount %u != %u\n",
            get_refcount(context.device), reference_refcount + 2);
    ok(hr == S_OK, "Failed to load compute pipeline from pipeline library, hr %#x.\n", (int)hr);
    ok(state == state2, "Reloading dead PSO must point to same object.\n");
    ID3D12PipelineState_Release(state2);

    hr = ID3D12PipelineLibrary_LoadComputePipeline(pipeline_library,
            graphics_name, &compute_desc, &IID_ID3D12PipelineState, (void**)&state);
    ok(hr == E_INVALIDARG, "Unexpected hr %#x.\n", (int)hr);

    if (SUCCEEDED(hr))
        ID3D12PipelineState_Release(state);

    ID3D12PipelineLibrary_Release(pipeline_library);
    /* This should release the fence reference. */
    ok(get_refcount(fence) == 1, "Refcount %u != 1.\n", get_refcount(fence));
    ID3D12Fence_Release(fence);

    free(serialized_data);
    ID3D12RootSignature_Release(root_signature);
    ID3D12Device1_Release(device1);
    destroy_test_context(&context);
}

static uint64_t test_fnv1_bytes(const void *data, size_t size)
{
    const uint8_t *bytes = data;
    uint64_t h = hash_fnv1_init();
    size_t i;

    for (i = 0; i < size; i++)
        h = hash_fnv1_iterate_u8(h, bytes[i]);
    return h;
}

void test_cached_pso_stale_driver_mismatch(void)
{
    D3D12_COMPUTE_PIPELINE_STATE_DESC compute_desc;
    D3D12_ROOT_SIGNATURE_DESC root_signature_desc;
    const uint8_t *src_bytes, *chunk_ptr, *end_ptr;
    const uint8_t *cache_chunk = NULL, *compat_chunk = NULL;
    uint32_t cache_chunk_size = 0, compat_chunk_size = 0;
    ID3D12RootSignature *root_signature;
    struct test_context context;
    ID3D12PipelineState *state;
    uint8_t *stale_blob = NULL;
    size_t stale_size, off;
    DWORD cs_dxbc_stale[29];
    ID3D12Device *device;
    uint64_t shader_hash;
    uint32_t checksum;
    ID3DBlob *blob;
    uint64_t seed;
    HRESULT hr;

    static const DWORD cs_dxbc[] =
    {
        0x43425844, 0x1acc3ad0, 0x71c7b057, 0xc72c4306, 0xf432cb57, 0x00000001, 0x00000074, 0x00000003,
        0x0000002c, 0x0000003c, 0x0000004c, 0x4e475349, 0x00000008, 0x00000000, 0x00000008, 0x4e47534f,
        0x00000008, 0x00000000, 0x00000008, 0x58454853, 0x00000020, 0x00050050, 0x00000008, 0x0100086a,
        0x0400009b, 0x00000001, 0x00000001, 0x00000001, 0x0100003e,
    };

    if (!init_test_context(&context, NULL))
        return;

    device = context.device;

    memset(&root_signature_desc, 0, sizeof(root_signature_desc));
    hr = create_root_signature(device, &root_signature_desc, &root_signature);
    ok(hr == S_OK, "Failed to create root signature, hr %#x.\n", (int)hr);

    memset(&compute_desc, 0, sizeof(compute_desc));
    compute_desc.pRootSignature = root_signature;
    compute_desc.CS.pShaderBytecode = cs_dxbc;
    compute_desc.CS.BytecodeLength = sizeof(cs_dxbc);

    hr = ID3D12Device_CreateComputePipelineState(device,
            &compute_desc, &IID_ID3D12PipelineState, (void **)&state);
    ok(hr == S_OK, "Failed to create compute pipeline, hr %#x.\n", (int)hr);

    hr = ID3D12PipelineState_GetCachedBlob(state, &blob);
    ok(hr == S_OK, "Failed to get cached blob, hr %#x.\n", (int)hr);
    ID3D12PipelineState_Release(state);

    src_bytes = ID3D10Blob_GetBufferPointer(blob);
    if (ID3D10Blob_GetBufferSize(blob) < 48 || memcmp(src_bytes, "VKB\x05", 4) != 0)
    {
        skip("Cached PSO blob is not a vkd3d VKB5 blob.\n");
        ID3D10Blob_Release(blob);
        ID3D12RootSignature_Release(root_signature);
        destroy_test_context(&context);
        return;
    }

    chunk_ptr = src_bytes + 48;
    end_ptr = src_bytes + ID3D10Blob_GetBufferSize(blob);
    while (chunk_ptr + 8 <= end_ptr)
    {
        uint32_t ctype, csize;
        size_t aligned;

        memcpy(&ctype, chunk_ptr, sizeof(ctype));
        memcpy(&csize, chunk_ptr + 4, sizeof(csize));
        aligned = (8 + (size_t)csize + 7) & ~(size_t)7;
        if (chunk_ptr + aligned > end_ptr)
            break;

        if ((ctype & 0xffffu) == 0)
        {
            cache_chunk = chunk_ptr;
            cache_chunk_size = csize;
        }
        else if ((ctype & 0xffffu) == 5)
        {
            compat_chunk = chunk_ptr;
            compat_chunk_size = csize;
        }
        chunk_ptr += aligned;
    }

    if (!cache_chunk || cache_chunk_size <= 32 || !compat_chunk || compat_chunk_size < 24)
    {
        skip("Cached PSO blob lacks non-empty Vulkan pipeline cache or compat chunk (cache=%u, compat=%u).\n",
                cache_chunk_size, compat_chunk_size);
        ID3D10Blob_Release(blob);
        ID3D12RootSignature_Release(root_signature);
        destroy_test_context(&context);
        return;
    }

    /* Build a valid compute shader with a distinct threadgroup size that is not in the cached
     * VkPipelineCache payload (nor the driver disk cache) and retarget PSO_COMPAT to match it. */
    memcpy(cs_dxbc_stale, cs_dxbc, sizeof(cs_dxbc_stale));
    seed = (uint64_t)(uintptr_t)&context ^ (uint64_t)(uintptr_t)blob;
    cs_dxbc_stale[25] = 3 + (DWORD)(seed % 29);
    cs_dxbc_stale[26] = 3 + (DWORD)((seed / 29) % 29);
    cs_dxbc_stale[27] = 1;

    shader_hash = test_fnv1_bytes(cs_dxbc_stale, sizeof(cs_dxbc_stale));
    shader_hash = hash_fnv1_iterate_u8(shader_hash, 7); /* CS slot in code_list */

    stale_size = 48 + ((8 + (size_t)cache_chunk_size + 7) & ~(size_t)7)
            + ((8 + (size_t)compat_chunk_size + 7) & ~(size_t)7);
    stale_blob = calloc(1, stale_size);
    ok(stale_blob != NULL, "Failed to allocate stale blob.\n");

    memcpy(stale_blob, src_bytes, 48);
    off = 48;
    memcpy(stale_blob + off, cache_chunk, 8 + cache_chunk_size);
    off += (8 + (size_t)cache_chunk_size + 7) & ~(size_t)7;
    memcpy(stale_blob + off, compat_chunk, 8 + compat_chunk_size);
    /* Update compat.dxbc_blob_hashes[0] (offset 16 inside PSO_COMPAT chunk payload). */
    memcpy(stale_blob + off + 8 + 16, &shader_hash, sizeof(shader_hash));

    checksum = hash_uint64(test_fnv1_bytes(stale_blob + 48, stale_size - 48));
    memcpy(stale_blob + 12, &checksum, sizeof(checksum));

    /* Passing a stale CachedPSO whose Vulkan pipeline cache does not contain this shader must
     * return D3D12_ERROR_DRIVER_VERSION_MISMATCH instead of silently cold-compiling. */
    compute_desc.CS.pShaderBytecode = cs_dxbc_stale;
    compute_desc.CS.BytecodeLength = sizeof(cs_dxbc_stale);
    compute_desc.CachedPSO.pCachedBlob = stale_blob;
    compute_desc.CachedPSO.CachedBlobSizeInBytes = stale_size;
    state = NULL;
    hr = ID3D12Device_CreateComputePipelineState(device,
            &compute_desc, &IID_ID3D12PipelineState, (void **)&state);
    ok(hr == D3D12_ERROR_DRIVER_VERSION_MISMATCH,
            "Expected D3D12_ERROR_DRIVER_VERSION_MISMATCH for stale CachedPSO, got hr %#x.\n", (int)hr);
    if (SUCCEEDED(hr) && state)
        ID3D12PipelineState_Release(state);

    /* Unmodified blob for cs_dxbc must still succeed. */
    compute_desc.CS.pShaderBytecode = cs_dxbc;
    compute_desc.CS.BytecodeLength = sizeof(cs_dxbc);
    compute_desc.CachedPSO.pCachedBlob = ID3D10Blob_GetBufferPointer(blob);
    compute_desc.CachedPSO.CachedBlobSizeInBytes = ID3D10Blob_GetBufferSize(blob);
    hr = ID3D12Device_CreateComputePipelineState(device,
            &compute_desc, &IID_ID3D12PipelineState, (void **)&state);
    ok(hr == S_OK, "Failed to restore valid cached compute PSO, hr %#x.\n", (int)hr);
    if (SUCCEEDED(hr) && state)
        ID3D12PipelineState_Release(state);

    free(stale_blob);
    ID3D10Blob_Release(blob);
    ID3D12RootSignature_Release(root_signature);
    destroy_test_context(&context);
}


void test_spirv_stage_cache(void)
{
    D3D12_GRAPHICS_PIPELINE_STATE_DESC graphics_desc;
    D3D12_ROOT_SIGNATURE_DESC root_signature_desc;
    ID3D12RootSignature *root_signature, *root_signature_alt;
    static const float clear_black[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    ID3D12PipelineState *psos[24], *alt_pso;
    struct test_context_desc desc;
    struct test_context context;
    uint32_t color_cold, color_cached;
    unsigned int i;
    HRESULT hr;

    memset(&desc, 0, sizeof(desc));
    desc.no_pipeline = true;
    desc.no_root_signature = true;
    if (!init_test_context(&context, &desc))
        return;

    memset(&root_signature_desc, 0, sizeof(root_signature_desc));
    hr = create_root_signature(context.device, &root_signature_desc, &root_signature);
    ok(hr == S_OK, "Failed to create root signature, hr %#x.\n", (int)hr);

    root_signature_desc.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;
    hr = create_root_signature(context.device, &root_signature_desc, &root_signature_alt);
    ok(hr == S_OK, "Failed to create alternate root signature, hr %#x.\n", (int)hr);

    /* Create 24 distinct DXIL graphics PSOs sharing the same VS and PS shaders with
     * distinct blend/rasterizer states so every PSO after the first hits the SPIR-V stage cache. */
    for (i = 0; i < ARRAY_SIZE(psos); i++)
    {
        init_pipeline_state_desc_dxil(&graphics_desc, root_signature,
                context.render_target_desc.Format, NULL, NULL, NULL);
        graphics_desc.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
        graphics_desc.RasterizerState.DepthBias = (INT)i;
        graphics_desc.BlendState.RenderTarget[0].BlendEnable = (i > 0 && i < ARRAY_SIZE(psos) - 1);
        graphics_desc.BlendState.RenderTarget[0].SrcBlend = D3D12_BLEND_ONE;
        graphics_desc.BlendState.RenderTarget[0].DestBlend = D3D12_BLEND_ZERO;
        graphics_desc.BlendState.RenderTarget[0].BlendOp = D3D12_BLEND_OP_ADD;
        graphics_desc.BlendState.RenderTarget[0].SrcBlendAlpha = D3D12_BLEND_ONE;
        graphics_desc.BlendState.RenderTarget[0].DestBlendAlpha = D3D12_BLEND_ZERO;
        graphics_desc.BlendState.RenderTarget[0].BlendOpAlpha = D3D12_BLEND_OP_ADD;

        hr = ID3D12Device_CreateGraphicsPipelineState(context.device, &graphics_desc,
                &IID_ID3D12PipelineState, (void **)&psos[i]);
        ok(hr == S_OK, "Failed to create DXIL graphics PSO %u, hr %#x.\n", i, (int)hr);
    }

    /* Also compile with a distinct root signature to verify stage-cache key separation. */
    init_pipeline_state_desc_dxil(&graphics_desc, root_signature_alt,
            context.render_target_desc.Format, NULL, NULL, NULL);
    graphics_desc.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
    hr = ID3D12Device_CreateGraphicsPipelineState(context.device, &graphics_desc,
            &IID_ID3D12PipelineState, (void **)&alt_pso);
    ok(hr == S_OK, "Failed to create alternate-RS DXIL graphics PSO, hr %#x.\n", (int)hr);

    /* Render with cold-translated PSO[0]. */
    ID3D12GraphicsCommandList_ClearRenderTargetView(context.list, context.rtv, clear_black, 0, NULL);
    ID3D12GraphicsCommandList_OMSetRenderTargets(context.list, 1, &context.rtv, false, NULL);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(context.list, root_signature);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, psos[0]);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(context.list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D12GraphicsCommandList_RSSetViewports(context.list, 1, &context.viewport);
    ID3D12GraphicsCommandList_RSSetScissorRects(context.list, 1, &context.scissor_rect);
    ID3D12GraphicsCommandList_DrawInstanced(context.list, 3, 1, 0, 0);
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);
    {
        struct resource_readback rb;
        get_texture_readback_with_command_list(context.render_target, 0, &rb, context.queue, context.list);
        color_cold = get_readback_uint(&rb, 16, 16, 0);
        release_resource_readback(&rb);
    }
    ok(color_cold != 0, "Cold DXIL PSO rendered black (0x%08x).\n", color_cold);

    /* Render with stage-cache-hit PSO[23] and verify identical pixel output. */
    reset_command_list(context.list, context.allocator);
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_RENDER_TARGET);
    ID3D12GraphicsCommandList_ClearRenderTargetView(context.list, context.rtv, clear_black, 0, NULL);
    ID3D12GraphicsCommandList_OMSetRenderTargets(context.list, 1, &context.rtv, false, NULL);
    ID3D12GraphicsCommandList_SetGraphicsRootSignature(context.list, root_signature);
    ID3D12GraphicsCommandList_SetPipelineState(context.list, psos[ARRAY_SIZE(psos) - 1]);
    ID3D12GraphicsCommandList_IASetPrimitiveTopology(context.list, D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ID3D12GraphicsCommandList_RSSetViewports(context.list, 1, &context.viewport);
    ID3D12GraphicsCommandList_RSSetScissorRects(context.list, 1, &context.scissor_rect);
    ID3D12GraphicsCommandList_DrawInstanced(context.list, 3, 1, 0, 0);
    transition_resource_state(context.list, context.render_target,
            D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE);
    {
        struct resource_readback rb;
        get_texture_readback_with_command_list(context.render_target, 0, &rb, context.queue, context.list);
        color_cached = get_readback_uint(&rb, 16, 16, 0);
        release_resource_readback(&rb);
    }
    ok(color_cached == color_cold,
            "Stage-cache-hit PSO rendered 0x%08x, expected 0x%08x.\n", color_cached, color_cold);

    ID3D12PipelineState_Release(alt_pso);
    for (i = 0; i < ARRAY_SIZE(psos); i++)
        ID3D12PipelineState_Release(psos[i]);
    ID3D12RootSignature_Release(root_signature_alt);
    ID3D12RootSignature_Release(root_signature);
    destroy_test_context(&context);
}

