#include <assert.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VK_TRUE 1
#define VK_FALSE 0
#define VK_NULL_HANDLE 0
#define VK_WHOLE_SIZE (~0ULL)
#define VK_QUEUE_FAMILY_IGNORED (~0U)
#define VK_REMAINING_MIP_LEVELS (~0U)
#define VK_REMAINING_ARRAY_LAYERS (~0U)
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0]))
#define min(a, b) ((a) < (b) ? (a) : (b))

#define FIXME(...) do { } while (0)
#define ERR(...) do { } while (0)
#define WARN(...) do { } while (0)
#define TRACE(...) do { } while (0)
#define VKD3D_BREADCRUMB_TAG(tag) do { (void)(tag); } while (0)
#define VKD3D_BREADCRUMB_COMMAND(cmd) do { } while (0)
#define VK_CALL(call) (vk_procs->call)

static void *vkd3d_calloc(size_t count, size_t size)
{
    return calloc(count, size);
}

static void vkd3d_free(void *ptr)
{
    free(ptr);
}

typedef uint32_t UINT;
typedef uint32_t UINT32;
typedef uint64_t UINT64;
typedef uint32_t VkBool32;
typedef uint32_t VkFlags;
typedef uint64_t VkFlags64;
typedef uint64_t VkDeviceSize;
typedef VkFlags VkQueueFlags;
typedef VkFlags VkImageAspectFlags;
typedef VkFlags VkDependencyFlags;
typedef VkFlags VkShaderStageFlags;
typedef VkFlags64 VkPipelineStageFlags2;
typedef VkFlags64 VkAccessFlags2;
typedef uint64_t VkBuffer;
typedef uint64_t VkImage;
typedef uint64_t VkCommandBuffer;
typedef uint64_t vkd3d_shader_hash_t;
typedef uint64_t vkd3d_shader_meta_flags_t;

#define VKD3D_SHADER_META_FLAG_USES_SHADER_VIEWPORT_INDEX_LAYER (1ull << 0)
#define VKD3D_SHADER_META_FLAG_USES_SPARSE_RESIDENCY (1ull << 1)
#define VKD3D_SHADER_META_FLAG_USES_FRAGMENT_FULLY_COVERED (1ull << 2)
#define VKD3D_SHADER_META_FLAG_USES_INT64 (1ull << 3)
#define VKD3D_SHADER_META_FLAG_USES_STENCIL_EXPORT (1ull << 4)
#define VKD3D_SHADER_META_FLAG_USES_FP64 (1ull << 5)
#define VKD3D_SHADER_META_FLAG_USES_NATIVE_16BIT_OPERATIONS (1ull << 6)
#define VKD3D_SHADER_META_FLAG_USES_INT64_ATOMICS (1ull << 7)
#define VKD3D_SHADER_META_FLAG_USES_INT64_ATOMICS_IMAGE (1ull << 8)
#define VKD3D_SHADER_META_FLAG_USES_FRAGMENT_BARYCENTRIC (1ull << 9)
#define VKD3D_SHADER_META_FLAG_USES_SAMPLE_RATE_SHADING (1ull << 10)
#define VKD3D_SHADER_META_FLAG_USES_RASTERIZER_ORDERED_VIEWS (1ull << 11)
#define VKD3D_SHADER_META_FLAG_USES_SUBGROUP_OPERATIONS (1ull << 12)
#define VKD3D_SHADER_META_FLAG_EXPORTS_SAMPLE_MASK (1ull << 13)
#define VKD3D_SHADER_META_FLAG_EMITS_LINES (1ull << 14)
#define VKD3D_SHADER_META_FLAG_EMITS_TRIANGLES (1ull << 15)
#define VKD3D_SHADER_META_FLAG_USES_DEPTH_STENCIL_WRITE (1ull << 21)
#define VKD3D_SHADER_META_FLAG_POINT_MODE_TESSELLATION (1ull << 23)
#define VKD3D_SHADER_META_FLAG_USES_COOPERATIVE_MATRIX (1ull << 24)
#define VKD3D_SHADER_META_FLAG_USES_COOPERATIVE_MATRIX_FP8 (1ull << 25)
#define VKD3D_SHADER_META_FLAG_FORCE_GRAPHICS_BARRIER_BEFORE_RENDER_PASS (1ull << 26)
#define VKD3D_SHADER_META_FLAG_EXPORTS_VIEWPORT_INDEX (1ull << 30)
#define VKD3D_SHADER_META_FLAG_REPLACED (1ull << 31)
#define VKD3D_SHADER_META_FLAG_USES_RAY_QUERY (1ull << 32)
#define VKD3D_SHADER_META_FLAG_NO_UAV_WRITES (1ull << 33)
#define VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS (1ull << 34)
#define VKD3D_SHADER_META_FLAG_NO_SRV_ACCESS (1ull << 35)

/* Minimal SPIR-V definitions matching Khronos unified1/spirv.h. */
enum { SpvMagicNumber = 0x07230203u };

typedef enum SpvExecutionModel
{
    SpvExecutionModelVertex = 0,
    SpvExecutionModelGeometry = 3,
    SpvExecutionModelFragment = 4,
    SpvExecutionModelGLCompute = 5,
    SpvExecutionModelMeshEXT = 5365,
    SpvExecutionModelMax = 0x7fffffff,
} SpvExecutionModel;

typedef enum SpvExecutionMode
{
    SpvExecutionModeTriangles = 7,
    SpvExecutionModeQuads = 8,
    SpvExecutionModeIsolines = 9,
    SpvExecutionModePointMode = 10,
    SpvExecutionModeDepthReplacing = 12,
    SpvExecutionModeDepthGreater = 14,
    SpvExecutionModeDepthLess = 15,
    SpvExecutionModeDepthUnchanged = 16,
    SpvExecutionModeInputPoints = 19,
    SpvExecutionModeInputLines = 20,
    SpvExecutionModeInputLinesAdjacency = 21,
    SpvExecutionModeInputTrianglesAdjacency = 23,
    SpvExecutionModeOutputLineStrip = 27,
    SpvExecutionModeOutputTriangleStrip = 28,
    SpvExecutionModeStencilRefReplacingEXT = 5027,
    SpvExecutionModeOutputLinesEXT = 5269,
    SpvExecutionModeOutputTrianglesEXT = 5298,
} SpvExecutionMode;

typedef enum SpvStorageClass
{
    SpvStorageClassUniformConstant = 0,
    SpvStorageClassInput = 1,
    SpvStorageClassUniform = 2,
    SpvStorageClassOutput = 3,
    SpvStorageClassWorkgroup = 4,
    SpvStorageClassCrossWorkgroup = 5,
    SpvStorageClassPrivate = 6,
    SpvStorageClassFunction = 7,
    SpvStorageClassGeneric = 8,
    SpvStorageClassPushConstant = 9,
    SpvStorageClassAtomicCounter = 10,
    SpvStorageClassImage = 11,
    SpvStorageClassStorageBuffer = 12,
    SpvStorageClassPhysicalStorageBuffer = 5349,
    SpvStorageClassTaskPayloadWorkgroupEXT = 5402,
} SpvStorageClass;

typedef enum SpvDecoration
{
    SpvDecorationBuiltIn = 11,
    SpvDecorationExplicitInterpAMD = 4999,
} SpvDecoration;

typedef enum SpvBuiltIn
{
    SpvBuiltInViewportIndex = 5,
    SpvBuiltInSampleMask = 20,
    SpvBuiltInBaryCoordSmoothAMD = 4993,
    SpvBuiltInBaryCoordNoPerspAMD = 4996,
} SpvBuiltIn;

typedef enum SpvCapability
{
    SpvCapabilityShader = 1,
    SpvCapabilityLinkage = 5,
    SpvCapabilityKernel = 6,
    SpvCapabilityFloat64 = 10,
    SpvCapabilityInt64 = 11,
    SpvCapabilityInt64Atomics = 12,
    SpvCapabilityFloat16 = 9,
    SpvCapabilitySampleRateShading = 35,
    SpvCapabilitySparseResidency = 53,
    SpvCapabilityGroupNonUniform = 61,
    SpvCapabilityGroupNonUniformVote = 62,
    SpvCapabilityGroupNonUniformArithmetic = 63,
    SpvCapabilityGroupNonUniformBallot = 64,
    SpvCapabilityGroupNonUniformShuffle = 65,
    SpvCapabilityGroupNonUniformShuffleRelative = 66,
    SpvCapabilityGroupNonUniformClustered = 67,
    SpvCapabilityGroupNonUniformQuad = 68,
    SpvCapabilityStorageBuffer16BitAccess = 4433,
    SpvCapabilityStorageUniformBufferBlock16 = 4433,
    SpvCapabilityStorageUniform16 = 4434,
    SpvCapabilityStorageInputOutput16 = 4436,
    SpvCapabilityRayQueryKHR = 4472,
    SpvCapabilityStencilExportEXT = 5013,
    SpvCapabilityInt64ImageEXT = 5016,
    SpvCapabilityShaderViewportIndexLayerEXT = 5254,
    SpvCapabilityFragmentFullyCoveredEXT = 5265,
    SpvCapabilityFragmentBarycentricKHR = 5284,
    SpvCapabilityFragmentShaderSampleInterlockEXT = 5372,
    SpvCapabilityFragmentShaderPixelInterlockEXT = 5378,
    SpvCapabilityCooperativeMatrixKHR = 6022,
    SpvCapabilityFloat8CooperativeMatrixEXT = 6090,
} SpvCapability;

typedef enum SpvOp
{
    SpvOpNop = 0,
    SpvOpExtInstImport = 11,
    SpvOpExtInst = 12,
    SpvOpMemoryModel = 14,
    SpvOpEntryPoint = 15,
    SpvOpExecutionMode = 16,
    SpvOpCapability = 17,
    SpvOpTypeVoid = 19,
    SpvOpTypeInt = 21,
    SpvOpTypeFloat = 22,
    SpvOpTypePointer = 32,
    SpvOpTypeFunction = 33,
    SpvOpConstant = 43,
    SpvOpFunction = 54,
    SpvOpFunctionParameter = 55,
    SpvOpFunctionEnd = 56,
    SpvOpFunctionCall = 57,
    SpvOpVariable = 59,
    SpvOpImageTexelPointer = 60,
    SpvOpLoad = 61,
    SpvOpStore = 62,
    SpvOpCopyMemory = 63,
    SpvOpCopyMemorySized = 64,
    SpvOpAccessChain = 65,
    SpvOpInBoundsAccessChain = 66,
    SpvOpPtrAccessChain = 67,
    SpvOpInBoundsPtrAccessChain = 70,
    SpvOpDecorate = 71,
    SpvOpMemberDecorate = 72,
    SpvOpCopyObject = 83,
    SpvOpImageWrite = 99,
    SpvOpConvertUToPtr = 120,
    SpvOpBitcast = 124,
    SpvOpSelect = 169,
    SpvOpAtomicLoad = 227,
    SpvOpAtomicStore = 228,
    SpvOpAtomicExchange = 229,
    SpvOpAtomicCompareExchange = 230,
    SpvOpAtomicCompareExchangeWeak = 231,
    SpvOpAtomicIIncrement = 232,
    SpvOpAtomicIDecrement = 233,
    SpvOpAtomicIAdd = 234,
    SpvOpAtomicISub = 235,
    SpvOpAtomicSMin = 236,
    SpvOpAtomicUMin = 237,
    SpvOpAtomicSMax = 238,
    SpvOpAtomicUMax = 239,
    SpvOpAtomicAnd = 240,
    SpvOpAtomicOr = 241,
    SpvOpAtomicXor = 242,
    SpvOpPhi = 245,
    SpvOpLabel = 248,
    SpvOpReturn = 253,
    SpvOpGroupAsyncCopy = 265,
    SpvOpReadPipe = 274,
    SpvOpWritePipe = 275,
    SpvOpBuildNDRange = 303,
    SpvOpAtomicFlagTestAndSet = 318,
    SpvOpAtomicFlagClear = 319,
    SpvOpTerminateInvocation = 4416,
    SpvOpTypeUntypedPointerKHR = 4417,
    SpvOpUntypedVariableKHR = 4418,
    SpvOpUntypedAccessChainKHR = 4419,
    SpvOpUntypedInBoundsAccessChainKHR = 4420,
    SpvOpUntypedPtrAccessChainKHR = 4423,
    SpvOpUntypedInBoundsPtrAccessChainKHR = 4424,
    SpvOpUntypedArrayLengthKHR = 4425,
    SpvOpUntypedPrefetchKHR = 4426,
    SpvOpGroupNonUniformRotateKHR = 4431,
    SpvOpExtInstWithForwardRefsKHR = 4433,
    SpvOpTraceRayKHR = 4445,
    SpvOpConvertUToAccelerationStructureKHR = 4447,
    SpvOpSDotKHR = 4450,
    SpvOpUDotKHR = 4451,
    SpvOpSUDotKHR = 4452,
    SpvOpSDotAccSatKHR = 4453,
    SpvOpUDotAccSatKHR = 4454,
    SpvOpSUDotAccSatKHR = 4455,
    SpvOpCooperativeMatrixLoadKHR = 4457,
    SpvOpCooperativeMatrixStoreKHR = 4458,
    SpvOpCooperativeMatrixMulAddKHR = 4459,
    SpvOpCooperativeMatrixLengthKHR = 4460,
    SpvOpRayQueryInitializeKHR = 4473,
    SpvOpRayQueryTerminateKHR = 4474,
    SpvOpRayQueryGenerateIntersectionKHR = 4475,
    SpvOpRayQueryConfirmIntersectionKHR = 4476,
    SpvOpRayQueryProceedKHR = 4477,
    SpvOpRayQueryGetIntersectionTypeKHR = 4479,
    SpvOpReadClockKHR = 5056,
    SpvOpGroupNonUniformQuadAllKHR = 5110,
    SpvOpGroupNonUniformQuadAnyKHR = 5111,
    SpvOpBufferPointerEXT = 5119,
    SpvOpUntypedImageTexelPointerEXT = 5126,
    SpvOpCooperativeMatrixConvertNV = 5293,
    SpvOpEmitMeshTasksEXT = 5294,
    SpvOpSetMeshOutputsEXT = 5295,
    SpvOpGroupNonUniformPartitionNV = 5296,
    SpvOpRayQueryGetIntersectionTriangleVertexPositionsKHR = 5340,
    SpvOpBeginInvocationInterlockEXT = 5364,
    SpvOpDemoteToHelperInvocation = 5380,
    SpvOpIsHelperInvocationEXT = 5381,
    SpvOpRawAccessChainNV = 5398,
    SpvOpAtomicFMinEXT = 5614,
    SpvOpAtomicFMaxEXT = 5615,
    SpvOpAssumeTrueKHR = 5630,
    SpvOpExpectKHR = 5631,
    SpvOpRayQueryGetRayTMinKHR = 6016,
    SpvOpRayQueryGetRayFlagsKHR = 6017,
    SpvOpRayQueryGetIntersectionTKHR = 6018,
    SpvOpRayQueryGetIntersectionInstanceCustomIndexKHR = 6019,
    SpvOpRayQueryGetIntersectionInstanceIdKHR = 6020,
    SpvOpRayQueryGetIntersectionInstanceShaderBindingTableRecordOffsetKHR = 6021,
    SpvOpRayQueryGetIntersectionGeometryIndexKHR = 6022,
    SpvOpRayQueryGetIntersectionPrimitiveIndexKHR = 6023,
    SpvOpRayQueryGetIntersectionBarycentricsKHR = 6024,
    SpvOpRayQueryGetIntersectionFrontFaceKHR = 6025,
    SpvOpRayQueryGetIntersectionCandidateAABBOpaqueKHR = 6026,
    SpvOpRayQueryGetIntersectionObjectRayDirectionKHR = 6027,
    SpvOpRayQueryGetIntersectionObjectRayOriginKHR = 6028,
    SpvOpRayQueryGetWorldRayDirectionKHR = 6029,
    SpvOpRayQueryGetWorldRayOriginKHR = 6030,
    SpvOpRayQueryGetIntersectionObjectToWorldKHR = 6031,
    SpvOpRayQueryGetIntersectionWorldToObjectKHR = 6032,
    SpvOpAtomicFAddEXT = 6035,
    SpvOpFDot2MixAcc32VALVE = 6916,
} SpvOp;

typedef enum VkPrimitiveTopology
{
    VK_PRIMITIVE_TOPOLOGY_POINT_LIST = 0,
    VK_PRIMITIVE_TOPOLOGY_LINE_LIST = 1,
    VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST = 3,
    VK_PRIMITIVE_TOPOLOGY_LINE_LIST_WITH_ADJACENCY = 6,
    VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST_WITH_ADJACENCY = 8,
} VkPrimitiveTopology;

struct vkd3d_shader_meta
{
    vkd3d_shader_hash_t hash;
    vkd3d_shader_meta_flags_t flags;
    uint16_t cs_workgroup_size[3];
    uint16_t padding;
    uint32_t patch_vertex_count;
    uint8_t cs_wave_size_min;
    uint8_t cs_wave_size_max;
    uint8_t cs_wave_size_preferred;
    union
    {
        uint8_t gs_input_topology;
        uint8_t patch_location_offset;
    };
};

struct vkd3d_shader_code
{
    const void *code;
    size_t size;
    struct vkd3d_shader_meta meta;
};

/* Minimal Vulkan/D3D12 definitions for state.c and command.c helpers. */
typedef enum VkStructureType
{
    VK_STRUCTURE_TYPE_MEMORY_BARRIER_2 = 1000314000,
    VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2 = 1000314001,
    VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2 = 1000314002,
    VK_STRUCTURE_TYPE_DEPENDENCY_INFO = 1000314003,
} VkStructureType;

enum
{
    VK_QUEUE_GRAPHICS_BIT = 0x01,
    VK_QUEUE_COMPUTE_BIT = 0x02,
    VK_QUEUE_TRANSFER_BIT = 0x04,
};

enum
{
    VK_IMAGE_ASPECT_COLOR_BIT = 0x01,
};

typedef enum VkImageLayout
{
    VK_IMAGE_LAYOUT_UNDEFINED = 0,
    VK_IMAGE_LAYOUT_GENERAL = 1,
} VkImageLayout;

typedef enum VkShaderStageFlagBits
{
    VK_SHADER_STAGE_VERTEX_BIT = 0x00000001,
    VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT = 0x00000002,
    VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT = 0x00000004,
    VK_SHADER_STAGE_GEOMETRY_BIT = 0x00000008,
    VK_SHADER_STAGE_FRAGMENT_BIT = 0x00000010,
    VK_SHADER_STAGE_TASK_BIT_EXT = 0x00000040,
    VK_SHADER_STAGE_MESH_BIT_EXT = 0x00000080,
} VkShaderStageFlagBits;

enum
{
    VK_PIPELINE_STAGE_NONE = 0,
    VK_PIPELINE_STAGE_2_NONE = 0ULL,
    VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT = 1ULL << 1,
    VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT = 1ULL << 3,
    VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT = 1ULL << 7,
    VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT = 1ULL << 8,
    VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT = 1ULL << 9,
    VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT = 1ULL << 2,
    VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT = 1ULL << 10,
    VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT = 1ULL << 11,
    VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT = 1ULL << 12,
    VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT = 1ULL << 13,
    VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT = 1ULL << 15,
    VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT = 1ULL << 16,
    VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT = 1ULL << 18,
    VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR = 1ULL << 21,
    VK_PIPELINE_STAGE_2_FRAGMENT_SHADING_RATE_ATTACHMENT_BIT_KHR = 1ULL << 22,
    VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR = 1ULL << 25,
    VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR = 1ULL << 28,
    VK_PIPELINE_STAGE_2_COPY_BIT = 1ULL << 32,
    VK_PIPELINE_STAGE_2_RESOLVE_BIT = 1ULL << 33,
    VK_PIPELINE_STAGE_2_BLIT_BIT = 1ULL << 34,
    VK_PIPELINE_STAGE_2_CLEAR_BIT = 1ULL << 35,
    VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT = 1ULL << 36,
    VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT = 1ULL << 37,
    VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT = 1ULL << 38,
};

enum
{
    VK_ACCESS_2_NONE = 0ULL,
    VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT = 1ULL << 0,
    VK_ACCESS_2_INDEX_READ_BIT = 1ULL << 1,
    VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT = 1ULL << 2,
    VK_ACCESS_2_UNIFORM_READ_BIT = 1ULL << 3,
    VK_ACCESS_2_INPUT_ATTACHMENT_READ_BIT = 1ULL << 4,
    VK_ACCESS_2_SHADER_READ_BIT = 1ULL << 5,
    VK_ACCESS_2_SHADER_WRITE_BIT = 1ULL << 6,
    VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT = 1ULL << 7,
    VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT = 1ULL << 8,
    VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT = 1ULL << 9,
    VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT = 1ULL << 10,
    VK_ACCESS_2_TRANSFER_READ_BIT = 1ULL << 11,
    VK_ACCESS_2_TRANSFER_WRITE_BIT = 1ULL << 12,
    VK_ACCESS_2_HOST_READ_BIT = 1ULL << 13,
    VK_ACCESS_2_HOST_WRITE_BIT = 1ULL << 14,
    VK_ACCESS_2_MEMORY_READ_BIT = 1ULL << 15,
    VK_ACCESS_2_MEMORY_WRITE_BIT = 1ULL << 16,
    VK_ACCESS_2_COMMAND_PREPROCESS_READ_BIT_EXT = 1ULL << 17,
    VK_ACCESS_2_COMMAND_PREPROCESS_WRITE_BIT_EXT = 1ULL << 18,
    VK_ACCESS_2_CONDITIONAL_RENDERING_READ_BIT_EXT = 1ULL << 20,
    VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR = 1ULL << 21,
    VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR = 1ULL << 22,
    VK_ACCESS_2_FRAGMENT_SHADING_RATE_ATTACHMENT_READ_BIT_KHR = 1ULL << 23,
    VK_ACCESS_2_FRAGMENT_DENSITY_MAP_READ_BIT_EXT = 1ULL << 24,
    VK_ACCESS_2_TRANSFORM_FEEDBACK_WRITE_BIT_EXT = 1ULL << 25,
    VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_READ_BIT_EXT = 1ULL << 26,
    VK_ACCESS_2_TRANSFORM_FEEDBACK_COUNTER_WRITE_BIT_EXT = 1ULL << 27,
    VK_ACCESS_2_SHADER_SAMPLED_READ_BIT = 1ULL << 32,
    VK_ACCESS_2_SHADER_STORAGE_READ_BIT = 1ULL << 33,
    VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT = 1ULL << 34,
    VK_ACCESS_2_SHADER_BINDING_TABLE_READ_BIT_KHR = 1ULL << 39,
    VK_ACCESS_2_DESCRIPTOR_BUFFER_READ_BIT_EXT = 1ULL << 41,
};

typedef struct VkImageSubresourceRange
{
    VkImageAspectFlags aspectMask;
    uint32_t baseMipLevel;
    uint32_t levelCount;
    uint32_t baseArrayLayer;
    uint32_t layerCount;
} VkImageSubresourceRange;

typedef struct VkMemoryBarrier2
{
    VkStructureType sType;
    const void *pNext;
    VkPipelineStageFlags2 srcStageMask;
    VkAccessFlags2 srcAccessMask;
    VkPipelineStageFlags2 dstStageMask;
    VkAccessFlags2 dstAccessMask;
} VkMemoryBarrier2;

typedef struct VkBufferMemoryBarrier2
{
    VkStructureType sType;
    const void *pNext;
    VkPipelineStageFlags2 srcStageMask;
    VkAccessFlags2 srcAccessMask;
    VkPipelineStageFlags2 dstStageMask;
    VkAccessFlags2 dstAccessMask;
    uint32_t srcQueueFamilyIndex;
    uint32_t dstQueueFamilyIndex;
    VkBuffer buffer;
    VkDeviceSize offset;
    VkDeviceSize size;
} VkBufferMemoryBarrier2;

typedef struct VkImageMemoryBarrier2
{
    VkStructureType sType;
    const void *pNext;
    VkPipelineStageFlags2 srcStageMask;
    VkAccessFlags2 srcAccessMask;
    VkPipelineStageFlags2 dstStageMask;
    VkAccessFlags2 dstAccessMask;
    VkImageLayout oldLayout;
    VkImageLayout newLayout;
    uint32_t srcQueueFamilyIndex;
    uint32_t dstQueueFamilyIndex;
    VkImage image;
    VkImageSubresourceRange subresourceRange;
} VkImageMemoryBarrier2;

typedef struct VkDependencyInfo
{
    VkStructureType sType;
    const void *pNext;
    VkDependencyFlags dependencyFlags;
    uint32_t memoryBarrierCount;
    const VkMemoryBarrier2 *pMemoryBarriers;
    uint32_t bufferMemoryBarrierCount;
    const VkBufferMemoryBarrier2 *pBufferMemoryBarriers;
    uint32_t imageMemoryBarrierCount;
    const VkImageMemoryBarrier2 *pImageMemoryBarriers;
} VkDependencyInfo;

typedef struct VkPipelineShaderStageCreateInfo
{
    VkShaderStageFlagBits stage;
} VkPipelineShaderStageCreateInfo;

enum vkd3d_pipeline_type
{
    VKD3D_PIPELINE_TYPE_NONE = 0,
    VKD3D_PIPELINE_TYPE_GRAPHICS = 1,
    VKD3D_PIPELINE_TYPE_MESH_GRAPHICS = 2,
    VKD3D_PIPELINE_TYPE_COMPUTE = 3,
};

#define VKD3D_MAX_SHADER_STAGES 5

struct d3d12_graphics_pipeline_state
{
    VkPipelineShaderStageCreateInfo stages[VKD3D_MAX_SHADER_STAGES];
    struct vkd3d_shader_code code[VKD3D_MAX_SHADER_STAGES];
    VkShaderStageFlags stage_flags;
    VkPipelineStageFlags2 present_stages;
    VkPipelineStageFlags2 uav_access_stages;
    VkPipelineStageFlags2 srv_access_stages;
    VkPipelineStageFlags2 rtas_trace_stages;
    size_t stage_count;
};

typedef uint32_t D3D12_RESOURCE_STATES;
enum
{
    D3D12_RESOURCE_STATE_COMMON = 0,
    D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER = 0x1,
    D3D12_RESOURCE_STATE_UNORDERED_ACCESS = 0x8,
    D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE = 0x40,
    D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE = 0x80,
    D3D12_RESOURCE_STATE_GENERIC_READ = 0x1 | 0x2 | 0x40 | 0x80 | 0x200 | 0x800,
};

typedef uint32_t D3D12_BARRIER_ACCESS;
enum
{
    D3D12_BARRIER_ACCESS_COMMON = 0,
    D3D12_BARRIER_ACCESS_UNORDERED_ACCESS = 0x10,
    D3D12_BARRIER_ACCESS_SHADER_RESOURCE = 0x80,
    D3D12_BARRIER_ACCESS_RAYTRACING_ACCELERATION_STRUCTURE_READ = 0x4000,
};

struct d3d12_compute_pipeline_state
{
    struct vkd3d_shader_code code;
};

struct d3d12_pipeline_state
{
    struct d3d12_graphics_pipeline_state graphics;
    struct d3d12_compute_pipeline_state compute;
    enum vkd3d_pipeline_type pipeline_type;
};

static inline bool d3d12_pipeline_state_is_graphics(const struct d3d12_pipeline_state *state)
{
    return state && state->pipeline_type != VKD3D_PIPELINE_TYPE_COMPUTE;
}

typedef enum D3D12_RESOURCE_DIMENSION
{
    D3D12_RESOURCE_DIMENSION_BUFFER = 1,
    D3D12_RESOURCE_DIMENSION_TEXTURE2D = 3,
} D3D12_RESOURCE_DIMENSION;

typedef struct D3D12_RESOURCE_DESC1
{
    D3D12_RESOURCE_DIMENSION Dimension;
    UINT64 Width;
} D3D12_RESOURCE_DESC1;

struct d3d12_resource
{
    D3D12_RESOURCE_DESC1 desc;
    uint32_t buffer_binding_pending;
    struct
    {
        VkBuffer vk_buffer;
        VkImage vk_image;
    } res;
    struct
    {
        VkDeviceSize offset;
    } mem;
};

static inline bool d3d12_resource_is_buffer(const struct d3d12_resource *resource)
{
    return resource->desc.Dimension == D3D12_RESOURCE_DIMENSION_BUFFER;
}

static inline bool d3d12_resource_is_texture(const struct d3d12_resource *resource)
{
    return resource->desc.Dimension != D3D12_RESOURCE_DIMENSION_BUFFER;
}

#define vkd3d_memory_order_acquire 0
static inline uint32_t vkd3d_atomic_uint32_load_explicit(const uint32_t *ptr, int order)
{
    (void)order;
    return *ptr;
}

#define VKD3D_CLEAR_UAV_TRACKING_MAX_CLEARS 8

struct d3d12_command_list_clear_uav_tracking
{
    struct
    {
        struct d3d12_resource *resource;
        bool clear_command;
        bool shader_command;
    } pending_clears[VKD3D_CLEAR_UAV_TRACKING_MAX_CLEARS];

    uint32_t num_pending_clears;
    bool has_clear_command;
    bool has_shader_command;
    bool has_global_barrier;
    bool has_visible_clear_stage;
};

struct d3d12_command_list_barrier_batch
{
    VkMemoryBarrier2 memory_barriers[16];
    VkBufferMemoryBarrier2 buffer_barriers[16];
    VkImageMemoryBarrier2 image_barriers[16];
    uint32_t memory_barrier_count;
    uint32_t buffer_barrier_count;
    uint32_t image_barrier_count;
    VkPipelineStageFlags2 cleared_uav_stages;
    VkPipelineStageFlags2 cleared_srv_stages;
    VkPipelineStageFlags2 cleared_shader_stages;
};

struct vkd3d_vk_device_procs
{
    void (*vkCmdPipelineBarrier2)(VkCommandBuffer cmd, const VkDependencyInfo *dep_info);
};

struct d3d12_device
{
    struct vkd3d_vk_device_procs vk_procs;
    struct
    {
        struct { VkBool32 rayTracingMaintenance1; } ray_tracing_maintenance1_features;
    } device_info;
};

#define VKD3D_BARRIER_CHAIN_SCOPE_BUFFER (1u << 0)
#define VKD3D_BARRIER_CHAIN_SCOPE_IMAGE  (1u << 1)
#define VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL \
        (VKD3D_BARRIER_CHAIN_SCOPE_BUFFER | VKD3D_BARRIER_CHAIN_SCOPE_IMAGE)
#define VKD3D_MAX_BARRIER_CHAIN_TARGETS 64

struct d3d12_barrier_chain_target
{
    VkPipelineStageFlags2 dst_stages;
    uint64_t handle;
    uint8_t scope_mask;
    bool uav_compatible;
};

struct d3d12_command_list
{
    struct d3d12_device *device;
    VkQueueFlags vk_queue_flags;
    bool uses_rt_pipelines;
    bool uses_rtas;
    vkd3d_shader_meta_flags_t current_meta_flags;
    struct
    {
        VkCommandBuffer vk_command_buffer;
        VkPipelineStageFlags2 uav_active_stages;
        VkPipelineStageFlags2 srv_active_stages;
        VkPipelineStageFlags2 srv_compute_chained_stages;
        VkPipelineStageFlags2 shader_active_stages;
        VkPipelineStageFlags2 shader_compute_chained_stages;
        VkPipelineStageFlags2 uav_active_rtas_build_stages;
        VkPipelineStageFlags2 rtas_trace_active_stages;
        bool uav_active_rtas_read;
        VkPipelineStageFlags2 pending_uav_dst_stages;
        VkPipelineStageFlags2 pending_uav_dst_unemitted_stages;
        VkAccessFlags2 pending_uav_src_access;
        VkAccessFlags2 pending_uav_dst_rtas_src_access;
        VkAccessFlags2 pending_uav_dst_rtas_access;
        VkPipelineStageFlags2 pending_rtas_war_src_stages;
        VkPipelineStageFlags2 deferred_uav_dst_stages;
        VkAccessFlags2 deferred_uav_dst_access;
        VkPipelineStageFlags2 flushed_uav_dst_stages;
        struct d3d12_barrier_chain_target barrier_chains[VKD3D_MAX_BARRIER_CHAIN_TARGETS];
        VkPipelineStageFlags2 barrier_chain_overflow_stages[2];
        VkPipelineStageFlags2 barrier_chain_overflow_uav_stages[2];
        uint32_t barrier_chain_count;
        struct d3d12_command_list_clear_uav_tracking clear_uav;
    } cmd;
    struct
    {
        VkPipelineStageFlags2 read_after_write_hazard_stages;
        VkPipelineStageFlags2 write_after_read_hazard_stages;
        VkPipelineStageFlags2 shader_resource_execution_stages_are_idle;
    } transfer_batch;
};

struct recorded_barrier
{
    VkMemoryBarrier2 mem[8];
    uint32_t mem_count;
    VkBufferMemoryBarrier2 buf[8];
    uint32_t buf_count;
    VkImageMemoryBarrier2 img[8];
    uint32_t img_count;
};

static struct recorded_barrier g_barriers[32];
static uint32_t g_barrier_count;
static uint32_t g_end_rp_count;

static void mock_reset(void)
{
    memset(g_barriers, 0, sizeof(g_barriers));
    g_barrier_count = 0;
    g_end_rp_count = 0;
}

static void mock_cmd_pipeline_barrier2(VkCommandBuffer cmd, const VkDependencyInfo *dep_info)
{
    struct recorded_barrier *rec;
    (void)cmd;
    assert(g_barrier_count < ARRAY_SIZE(g_barriers));
    rec = &g_barriers[g_barrier_count++];
    rec->mem_count = dep_info->memoryBarrierCount;
    assert(rec->mem_count <= ARRAY_SIZE(rec->mem));
    if (rec->mem_count)
        memcpy(rec->mem, dep_info->pMemoryBarriers, rec->mem_count * sizeof(*rec->mem));
    rec->buf_count = dep_info->bufferMemoryBarrierCount;
    assert(rec->buf_count <= ARRAY_SIZE(rec->buf));
    if (rec->buf_count)
        memcpy(rec->buf, dep_info->pBufferMemoryBarriers, rec->buf_count * sizeof(*rec->buf));
    rec->img_count = dep_info->imageMemoryBarrierCount;
    assert(rec->img_count <= ARRAY_SIZE(rec->img));
    if (rec->img_count)
        memcpy(rec->img, dep_info->pImageMemoryBarriers, rec->img_count * sizeof(*rec->img));
}

static void d3d12_command_list_check_end_of_command_list_cleanup(struct d3d12_command_list *list)
{
    (void)list;
}

static void d3d12_command_list_end_current_render_pass(struct d3d12_command_list *list, bool suspend)
{
    (void)list;
    (void)suspend;
    g_end_rp_count++;
}

static void d3d12_command_list_debug_mark_label(struct d3d12_command_list *list,
        const char *label, float r, float g, float b, float a)
{
    (void)list;
    (void)label;
    (void)r;
    (void)g;
    (void)b;
    (void)a;
}

static VkPipelineStageFlags2 vk_command_list_queue_shader_stages(struct d3d12_command_list *list,
        VkQueueFlags queue_flags)
{
    VkPipelineStageFlags2 stages = 0;
    if (queue_flags & VK_QUEUE_GRAPHICS_BIT)
        stages |= VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    if (queue_flags & VK_QUEUE_COMPUTE_BIT)
    {
        stages |= VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
        if (list->uses_rt_pipelines)
            stages |= VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR;
    }
    return stages;
}

static void d3d12_command_list_defer_uav_dst_stages(struct d3d12_command_list *list,
        VkAccessFlags2 src_access, VkPipelineStageFlags2 dst_stages,
        VkAccessFlags2 dst_access, bool include_rtas)
{
    (void)src_access;
    (void)include_rtas;
    list->cmd.deferred_uav_dst_stages |= dst_stages;
    list->cmd.deferred_uav_dst_access |= dst_access;
}

static void d3d12_command_list_flush_pending_uav_dst_to_batch(struct d3d12_command_list *list,
        struct d3d12_command_list_barrier_batch *batch, VkPipelineStageFlags2 needed_dst_stages)
{
    VkPipelineStageFlags2 flushed = list->cmd.deferred_uav_dst_stages & needed_dst_stages;
    (void)batch;
    if (flushed)
    {
        list->cmd.flushed_uav_dst_stages |= flushed;
        list->cmd.deferred_uav_dst_stages &= ~flushed;
    }
}

static void d3d12_command_list_barrier_batch_add_global_transition(
        struct d3d12_command_list *list,
        struct d3d12_command_list_barrier_batch *batch,
        VkPipelineStageFlags2 srcStageMask, VkAccessFlags2 srcAccessMask,
        VkPipelineStageFlags2 dstStageMask, VkAccessFlags2 dstAccessMask)
{
    VkMemoryBarrier2 *b;
    (void)list;
    assert(batch->memory_barrier_count < ARRAY_SIZE(batch->memory_barriers));
    b = &batch->memory_barriers[batch->memory_barrier_count++];
    memset(b, 0, sizeof(*b));
    b->sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2;
    b->srcStageMask = srcStageMask;
    b->srcAccessMask = srcAccessMask;
    b->dstStageMask = dstStageMask;
    b->dstAccessMask = dstAccessMask;
}

static bool d3d12_command_list_barrier_batch_add_buffer_transition(
        struct d3d12_command_list *list,
        struct d3d12_command_list_barrier_batch *batch,
        const struct d3d12_resource *resource,
        VkDeviceSize offset, VkDeviceSize size,
        VkPipelineStageFlags2 srcStageMask, VkAccessFlags2 srcAccessMask,
        VkPipelineStageFlags2 dstStageMask, VkAccessFlags2 dstAccessMask)
{
    VkBufferMemoryBarrier2 *b;
    (void)list;
    if (!resource || !d3d12_resource_is_buffer(resource) ||
            resource->buffer_binding_pending || resource->res.vk_buffer == VK_NULL_HANDLE)
    {
        d3d12_command_list_barrier_batch_add_global_transition(list, batch,
                srcStageMask, srcAccessMask, dstStageMask, dstAccessMask);
        return false;
    }
    assert(batch->buffer_barrier_count < ARRAY_SIZE(batch->buffer_barriers));
    b = &batch->buffer_barriers[batch->buffer_barrier_count++];
    memset(b, 0, sizeof(*b));
    b->sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2;
    b->srcStageMask = srcStageMask;
    b->srcAccessMask = srcAccessMask;
    b->dstStageMask = dstStageMask;
    b->dstAccessMask = dstAccessMask;
    b->buffer = resource->res.vk_buffer;
    b->offset = resource->mem.offset + offset;
    b->size = size == VK_WHOLE_SIZE ? resource->desc.Width : size;
    return true;
}

static void d3d12_command_list_check_render_pass_validation(struct d3d12_command_list *list,
        const char *message, bool is_action)
{
    (void)list;
    (void)message;
    (void)is_action;
}

static bool d3d12_command_list_uses_rtas(const struct d3d12_command_list *list)
{
    return list->uses_rtas;
}

static void d3d12_command_list_barrier_batch_add_layout_transition(
        struct d3d12_command_list *list,
        struct d3d12_command_list_barrier_batch *batch,
        const VkImageMemoryBarrier2 *barrier)
{
    (void)list;
    assert(batch->image_barrier_count < ARRAY_SIZE(batch->image_barriers));
    batch->image_barriers[batch->image_barrier_count++] = *barrier;
}

#include "functions.h"

/* Helper for building synthetic SPIR-V modules. */
struct spv_builder
{
    uint32_t words[256];
    size_t count;
};

static void spv_init(struct spv_builder *b, uint32_t bound)
{
    memset(b, 0, sizeof(*b));
    b->words[0] = SpvMagicNumber;
    b->words[1] = 0x00010500u;
    b->words[2] = 0;
    b->words[3] = bound;
    b->words[4] = 0;
    b->count = 5;
}

static void spv_op(struct spv_builder *b, SpvOp op, uint32_t arg_count, const uint32_t *args)
{
    uint32_t word_count = 1 + arg_count;
    assert(b->count + word_count <= ARRAY_SIZE(b->words));
    b->words[b->count++] = (word_count << 16) | ((uint32_t)op & 0xffffu);
    if (arg_count)
    {
        memcpy(&b->words[b->count], args, arg_count * sizeof(uint32_t));
        b->count += arg_count;
    }
}

static void spv_ext_import(struct spv_builder *b, uint32_t id, const char *name)
{
    uint32_t args[16];
    size_t len = strlen(name) + 1;
    size_t str_words = (len + 3) / 4;
    assert(1 + str_words <= ARRAY_SIZE(args));
    memset(args, 0, sizeof(args));
    args[0] = id;
    memcpy(&args[1], name, len);
    spv_op(b, SpvOpExtInstImport, (uint32_t)(1 + str_words), args);
}

static vkd3d_shader_meta_flags_t run_meta(const struct spv_builder *b)
{
    struct vkd3d_shader_code code;
    memset(&code, 0, sizeof(code));
    code.code = b->words;
    code.size = b->count * sizeof(uint32_t);
    vkd3d_shader_extract_feature_meta(&code);
    return code.meta.flags;
}

/* Build a valid module header with common types:
 * %1 = void, %2 = fn()void, %3 = u32, %4 = f32, %5 = const 0u
 * %10 = ptr Function u32, %11 = ptr Output u32, %12 = ptr Private u32,
 * %13 = ptr Workgroup u32, %14 = ptr TaskPayloadWorkgroupEXT u32,
 * %15 = ptr StorageBuffer u32, %16 = ptr PhysicalStorageBuffer u32,
 * %17 = ptr Uniform u32, %18 = ptr Function (%15), %19 = untyped ptr Function,
 * %20 = untyped ptr StorageBuffer
 * %30 = var %11 Output, %31 = var %12 Private, %32 = var %13 Workgroup,
 * %33 = var %14 TaskPayloadWorkgroupEXT, %34 = var %15 StorageBuffer,
 * %35 = var %17 Uniform, %36 = var %20 StorageBuffer (untyped)
 * %40 = GLSL.std.450, %41 = NonSemantic.Shader.DebugInfo.100, %42 = Custom.Unknown.Ext
 */
static void spv_add_common_header(struct spv_builder *b, uint32_t bound)
{
    spv_init(b, bound);
    spv_op(b, SpvOpCapability, 1, (uint32_t[]){ SpvCapabilityShader });
    spv_ext_import(b, 40, "GLSL.std.450");
    spv_ext_import(b, 41, "NonSemantic.Shader.DebugInfo.100");
    spv_ext_import(b, 42, "Custom.Unknown.Ext");
    spv_op(b, SpvOpTypeVoid, 1, (uint32_t[]){ 1 });
    spv_op(b, SpvOpTypeFunction, 2, (uint32_t[]){ 2, 1 });
    spv_op(b, SpvOpTypeInt, 3, (uint32_t[]){ 3, 32, 0 });
    spv_op(b, SpvOpTypeFloat, 2, (uint32_t[]){ 4, 32 });
    spv_op(b, SpvOpConstant, 3, (uint32_t[]){ 3, 5, 0 });
    spv_op(b, SpvOpTypePointer, 3, (uint32_t[]){ 10, SpvStorageClassFunction, 3 });
    spv_op(b, SpvOpTypePointer, 3, (uint32_t[]){ 11, SpvStorageClassOutput, 3 });
    spv_op(b, SpvOpTypePointer, 3, (uint32_t[]){ 12, SpvStorageClassPrivate, 3 });
    spv_op(b, SpvOpTypePointer, 3, (uint32_t[]){ 13, SpvStorageClassWorkgroup, 3 });
    spv_op(b, SpvOpTypePointer, 3, (uint32_t[]){ 14, SpvStorageClassTaskPayloadWorkgroupEXT, 3 });
    spv_op(b, SpvOpTypePointer, 3, (uint32_t[]){ 15, SpvStorageClassStorageBuffer, 3 });
    spv_op(b, SpvOpTypePointer, 3, (uint32_t[]){ 16, SpvStorageClassPhysicalStorageBuffer, 3 });
    spv_op(b, SpvOpTypePointer, 3, (uint32_t[]){ 17, SpvStorageClassUniform, 3 });
    spv_op(b, SpvOpTypePointer, 3, (uint32_t[]){ 18, SpvStorageClassFunction, 15 });
    spv_op(b, SpvOpTypeUntypedPointerKHR, 2, (uint32_t[]){ 19, SpvStorageClassFunction });
    spv_op(b, SpvOpTypeUntypedPointerKHR, 2, (uint32_t[]){ 20, SpvStorageClassStorageBuffer });
    spv_op(b, SpvOpVariable, 3, (uint32_t[]){ 11, 30, SpvStorageClassOutput });
    spv_op(b, SpvOpVariable, 3, (uint32_t[]){ 12, 31, SpvStorageClassPrivate });
    spv_op(b, SpvOpVariable, 3, (uint32_t[]){ 13, 32, SpvStorageClassWorkgroup });
    spv_op(b, SpvOpVariable, 3, (uint32_t[]){ 14, 33, SpvStorageClassTaskPayloadWorkgroupEXT });
    spv_op(b, SpvOpVariable, 3, (uint32_t[]){ 15, 34, SpvStorageClassStorageBuffer });
    spv_op(b, SpvOpVariable, 3, (uint32_t[]){ 17, 35, SpvStorageClassUniform });
    spv_op(b, SpvOpUntypedVariableKHR, 3, (uint32_t[]){ 20, 36, SpvStorageClassStorageBuffer });
}

static void spv_begin_fn(struct spv_builder *b)
{
    spv_op(b, SpvOpFunction, 4, (uint32_t[]){ 1, 50, 0, 2 });
    spv_op(b, SpvOpLabel, 1, (uint32_t[]){ 51 });
    spv_op(b, SpvOpVariable, 3, (uint32_t[]){ 10, 52, SpvStorageClassFunction });
    spv_op(b, SpvOpVariable, 3, (uint32_t[]){ 18, 53, SpvStorageClassFunction });
    spv_op(b, SpvOpUntypedVariableKHR, 3, (uint32_t[]){ 19, 54, SpvStorageClassFunction });
}

static void spv_end_fn(struct spv_builder *b)
{
    spv_op(b, SpvOpReturn, 0, NULL);
    spv_op(b, SpvOpFunctionEnd, 0, NULL);
}

static void test_spirv_pure_graphics_no_uav_writes(void)
{
    struct spv_builder b;

    /* Pure graphics/mesh shader: writes local/output/workgroup/task payload,
     * reads SRV/CBV/BDA/untyped StorageBuffer, uses GLSL.std.450 + NonSemantic +
     * Demote + Terminate + RayQuery + Workgroup atomic -> NO_UAV_WRITES must be set. */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    /* Local/output/private/workgroup/task stores + untyped local access chain */
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 52, 5 });
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 30, 5 });
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 31, 5 });
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 32, 5 });
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 33, 5 });
    spv_op(&b, SpvOpUntypedAccessChainKHR, 4, (uint32_t[]){ 19, 60, 3, 54 });
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 60, 5 });
    spv_op(&b, SpvOpCopyObject, 3, (uint32_t[]){ 10, 61, 52 });
    spv_op(&b, SpvOpCopyMemory, 2, (uint32_t[]){ 61, 52 });
    /* Read-only loads from StorageBuffer, PhysicalStorageBuffer (BufferPointerEXT), Untyped StorageBuffer */
    spv_op(&b, SpvOpLoad, 3, (uint32_t[]){ 3, 62, 34 });
    spv_op(&b, SpvOpAtomicLoad, 5, (uint32_t[]){ 3, 63, 34, 5, 5 });
    spv_op(&b, SpvOpBufferPointerEXT, 3, (uint32_t[]){ 16, 64, 5 });
    spv_op(&b, SpvOpLoad, 3, (uint32_t[]){ 3, 65, 64 });
    spv_op(&b, SpvOpUntypedAccessChainKHR, 4, (uint32_t[]){ 20, 66, 3, 36 });
    spv_op(&b, SpvOpLoad, 3, (uint32_t[]){ 3, 67, 66 });
    /* Storing an SSBO pointer INTO a Function-local variable (not dereferencing it!) is safe */
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 53, 34 });
    /* Workgroup atomic is purely local to the workgroup */
    spv_op(&b, SpvOpAtomicIAdd, 6, (uint32_t[]){ 3, 68, 32, 5, 5, 5 });
    spv_op(&b, SpvOpAtomicStore, 4, (uint32_t[]){ 32, 5, 5, 5 });
    /* GLSL.std.450 math + Modf writing into Function pointer + NonSemantic debug op */
    spv_op(&b, SpvOpExtInst, 5, (uint32_t[]){ 4, 69, 40, 13, 5 });
    spv_op(&b, SpvOpExtInst, 6, (uint32_t[]){ 4, 70, 40, 35, 5, 52 });
    spv_op(&b, SpvOpExtInst, 5, (uint32_t[]){ 1, 71, 41, 100, 5 });
    /* Read-only / graphics extension ops */
    spv_op(&b, SpvOpDemoteToHelperInvocation, 0, NULL);
    spv_op(&b, SpvOpRayQueryProceedKHR, 3, (uint32_t[]){ 3, 72, 5 });
    spv_op(&b, SpvOpSetMeshOutputsEXT, 2, (uint32_t[]){ 5, 5 });
    spv_op(&b, SpvOpEmitMeshTasksEXT, 3, (uint32_t[]){ 5, 5, 5 });
    spv_op(&b, SpvOpTerminateInvocation, 0, NULL);
    spv_end_fn(&b);

    assert(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES);

    /* Large ID bound (> 4096 stack fast-path) exercises heap allocation cleanly under ASan. */
    spv_add_common_header(&b, 8192);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 30, 5 });
    spv_end_fn(&b);
    assert(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES);
}

static void test_spirv_uav_writes_fail_closed(void)
{
    struct spv_builder b;

    /* 1. OpStore to StorageBuffer */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpAccessChain, 4, (uint32_t[]){ 15, 60, 34, 5 });
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 60, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 2. OpStore to PhysicalStorageBuffer via OpBufferPointerEXT */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpBufferPointerEXT, 3, (uint32_t[]){ 16, 60, 5 });
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 60, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 3. Pointer-to-pointer indirection: store SSBO ptr in Function var, load it back, store through it */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 53, 34 });
    spv_op(&b, SpvOpLoad, 3, (uint32_t[]){ 15, 60, 53 });
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 60, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 4. OpStore through OpConvertUToPtr */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpConvertUToPtr, 3, (uint32_t[]){ 16, 60, 5 });
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 60, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 5. OpStore to Uniform storage class */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 35, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 6. OpCopyMemory targeting StorageBuffer */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpCopyMemory, 2, (uint32_t[]){ 34, 52 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 7. OpImageWrite */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpImageWrite, 3, (uint32_t[]){ 5, 5, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 8. OpImageTexelPointer and OpUntypedImageTexelPointerEXT */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpImageTexelPointer, 5, (uint32_t[]){ 15, 60, 5, 5, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpUntypedImageTexelPointerEXT, 5, (uint32_t[]){ 20, 60, 5, 5, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 9. Atomics on StorageBuffer (int, float, store) */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpAtomicIAdd, 6, (uint32_t[]){ 3, 60, 34, 5, 5, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpAtomicFAddEXT, 6, (uint32_t[]){ 4, 60, 34, 5, 5, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpAtomicStore, 4, (uint32_t[]){ 34, 5, 5, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 10. OpCooperativeMatrixStoreKHR */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpCooperativeMatrixStoreKHR, 4, (uint32_t[]){ 34, 5, 5, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 11. GLSL.std.450 Modf writing through StorageBuffer pointer */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpExtInst, 6, (uint32_t[]){ 4, 60, 40, 35, 5, 34 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 12. Unknown ExtInst import */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpExtInst, 5, (uint32_t[]){ 3, 60, 42, 1, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 13. Unwhitelisted extension ops: TraceRayKHR, BeginInvocationInterlockEXT, unknown op >= 4096 */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpTraceRayKHR, 2, (uint32_t[]){ 5, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpBeginInvocationInterlockEXT, 0, NULL);
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, (SpvOp)65000, 0, NULL);
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 14. Linkage capability or Kernel/Pipe ops */
    spv_add_common_header(&b, 128);
    spv_op(&b, SpvOpCapability, 1, (uint32_t[]){ SpvCapabilityLinkage });
    spv_begin_fn(&b);
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_op(&b, SpvOpWritePipe, 5, (uint32_t[]){ 3, 60, 5, 5, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    /* 15. Second helper function storing to StorageBuffer FunctionParameter fails closed;
     * helper function storing to Function-local FunctionParameter stays safe. */
    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_end_fn(&b);
    spv_op(&b, SpvOpFunction, 4, (uint32_t[]){ 1, 80, 0, 2 });
    spv_op(&b, SpvOpFunctionParameter, 2, (uint32_t[]){ 15, 81 });
    spv_op(&b, SpvOpLabel, 1, (uint32_t[]){ 82 });
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 81, 5 });
    spv_end_fn(&b);
    assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

    spv_add_common_header(&b, 128);
    spv_begin_fn(&b);
    spv_end_fn(&b);
    spv_op(&b, SpvOpFunction, 4, (uint32_t[]){ 1, 80, 0, 2 });
    spv_op(&b, SpvOpFunctionParameter, 2, (uint32_t[]){ 10, 81 });
    spv_op(&b, SpvOpLabel, 1, (uint32_t[]){ 82 });
    spv_op(&b, SpvOpStore, 2, (uint32_t[]){ 81, 5 });
    spv_end_fn(&b);
    assert(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES);

    /* 16. Malformed / truncated / header-only / unaligned SPIR-V all fail closed cleanly */
    {
        struct vkd3d_shader_code code;
        uint32_t truncated[6] = { SpvMagicNumber, 0x00010500u, 0, 16, 0, (4u << 16) | SpvOpFunction };
        memset(&code, 0, sizeof(code));
        code.code = truncated;
        code.size = sizeof(truncated);
        vkd3d_shader_extract_feature_meta(&code);
        assert(!(code.meta.flags & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

        /* Unaligned byte size fails closed */
        spv_add_common_header(&b, 128);
        spv_begin_fn(&b);
        spv_end_fn(&b);
        memset(&code, 0, sizeof(code));
        code.code = b.words;
        code.size = b.count * sizeof(uint32_t) - 1;
        vkd3d_shader_extract_feature_meta(&code);
        assert(!(code.meta.flags & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));

        /* Header-only (no OpFunction) fails closed */
        spv_add_common_header(&b, 128);
        assert(!(run_meta(&b) & VKD3D_SHADER_META_FLAG_NO_UAV_WRITES));
    }
}

static void test_pso_uav_access_stages_and_compute_burst(void)
{
    struct d3d12_pipeline_state pso;
    struct d3d12_device device;
    struct d3d12_command_list list;
    struct d3d12_command_list_barrier_batch batch;
    const VkPipelineStageFlags2 gfx_stages =
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    const VkPipelineStageFlags2 all_shader_stages = gfx_stages | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    VkPipelineStageFlags2 src_s, dst_s;
    VkAccessFlags2 src_a, dst_a;

    /* 1. VS + PS both NO_UAV_ACCESS -> uav_access_stages == 0 */
    memset(&pso, 0, sizeof(pso));
    pso.pipeline_type = VKD3D_PIPELINE_TYPE_GRAPHICS;
    pso.graphics.stage_flags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pso.graphics.stage_count = 2;
    pso.graphics.stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    pso.graphics.code[0].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_WRITES | VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS;
    pso.graphics.stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    pso.graphics.code[1].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_WRITES | VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS;
    pso.graphics.present_stages = d3d12_pipeline_state_graphics_compute_present_stages(&pso.graphics);
    pso.graphics.uav_access_stages = d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics);
    pso.graphics.srv_access_stages = d3d12_pipeline_state_graphics_compute_srv_access_stages(&pso.graphics);
    pso.graphics.rtas_trace_stages = d3d12_pipeline_state_graphics_compute_rtas_trace_stages(&pso.graphics);
    assert(pso.graphics.present_stages == gfx_stages);
    assert(pso.graphics.uav_access_stages == 0);
    assert(pso.graphics.srv_access_stages == gfx_stages);
    assert(pso.graphics.rtas_trace_stages == 0);
    assert(d3d12_pipeline_state_graphics_uav_access_stages(&pso) == 0);

    /* 2. Non-UAV graphics draw preserves compute-burst narrowing on UAV-only (write) sources! */
    memset(&device, 0, sizeof(device));
    memset(&list, 0, sizeof(list));
    memset(&batch, 0, sizeof(batch));
    list.device = &device;
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    /* Simulate earlier UAV(NULL) having cleared masks, then compute dispatch + non-UAV draw. */
    d3d12_command_list_mark_uav_active_stages(&list, VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    d3d12_command_list_mark_graphics_pso_active_stages(&list, &pso);
    assert(list.cmd.uav_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.srv_active_stages == all_shader_stages);
    assert(list.cmd.shader_active_stages == (all_shader_stages | VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT));

    /* UAV -> SRV / UAV -> UAV (VKD3D_BARRIER_SRC_UAV_ONLY) STILL narrows to compute-only. */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, false, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.deferred_uav_dst_stages == gfx_stages);

    /* 3. Ordering case 1a: draw samples texture T (ALL_SHADER_RESOURCE -> UNORDERED_ACCESS),
     * VS reads NON_PIXEL_SHADER_RESOURCE -> UNORDERED_ACCESS, VB WAR -> UNORDERED_ACCESS, and
     * Enhanced Barrier COMMON -> UNORDERED_ACCESS MUST keep graphics stages in srcStageMask! */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, false, false, false, false, false, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == all_shader_stages);

    /* Vertex shader NON_PIXEL_SHADER_RESOURCE -> UNORDERED_ACCESS */
    src_s = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, false, false, false, false, false, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));

    /* VERTEX_AND_CONSTANT_BUFFER -> UNORDERED_ACCESS (allow_vertex_input_war == true) */
    src_s = all_shader_stages | VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT;
    src_a = VK_ACCESS_2_VERTEX_ATTRIBUTE_READ_BIT | VK_ACCESS_2_UNIFORM_READ_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, false, false, true, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (all_shader_stages | VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT));

    /* Enhanced Barrier AccessBefore == COMMON has SHADER_WRITE in src_access, but src_class == OTHER -> keep graphics! */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, false, false, true, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == all_shader_stages);

    /* Same-batch safety: UAV(NULL) cleared srv_active_stages into batch.cleared_srv_stages ->
     * parallel SRV -> UAV transition in the same batch MUST still keep graphics stages! */
    memset(&batch, 0, sizeof(batch));
    batch.cleared_srv_stages = gfx_stages;
    batch.cleared_shader_stages = gfx_stages;
    list.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    list.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, false, false, false, false, false, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == all_shader_stages);

    /* Pure compute burst (no draw since last full barrier) STILL narrows SRV -> UAV to compute-only. */
    memset(&batch, 0, sizeof(batch));
    list.cmd.uav_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    list.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    list.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, false, false, false, false, false, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a);
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* 4. Ordering case 1b: draw ONLY READS a UAV (NO_UAV_WRITES set, NO_UAV_ACCESS NOT set) ->
     * uav_access_stages MUST include that graphics stage and block narrowing of UNORDERED_ACCESS barriers! */
    pso.graphics.code[0].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_WRITES | VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS;
    pso.graphics.code[1].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_WRITES;
    pso.graphics.uav_access_stages = d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics);
    assert(pso.graphics.uav_access_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    memset(&batch, 0, sizeof(batch));
    list.cmd.uav_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    list.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    list.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    d3d12_command_list_mark_graphics_pso_active_stages(&list, &pso);
    assert(list.cmd.uav_active_stages ==
            (VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT));

    /* UAV -> UAV after PS-only UAV draw partially drops inactive PRE_RAST, keeping FRAG | COMPUTE! */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, false, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    /* Inactive PRE_RAST is stripped while active FRAGMENT + COMPUTE are both preserved. */
    assert(src_s == (VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));

    /* 5. VS NO_UAV_ACCESS, PS with RayQuery is tracked in rtas_trace_stages / srv_access_stages
     * rather than poisoning uav_access_stages; ROV and REPLACED still fail closed in uav_access_stages. */
    pso.graphics.code[1].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS | VKD3D_SHADER_META_FLAG_USES_RAY_QUERY;
    assert(d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics) == 0);
    assert(d3d12_pipeline_state_graphics_compute_srv_access_stages(&pso.graphics) == gfx_stages);
    assert(d3d12_pipeline_state_graphics_compute_rtas_trace_stages(&pso.graphics) ==
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    pso.graphics.code[1].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS |
            VKD3D_SHADER_META_FLAG_USES_RASTERIZER_ORDERED_VIEWS;
    assert(d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics) ==
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    pso.graphics.code[1].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS |
            VKD3D_SHADER_META_FLAG_NO_SRV_ACCESS |
            VKD3D_SHADER_META_FLAG_REPLACED;
    assert(d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics) ==
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    assert(d3d12_pipeline_state_graphics_compute_srv_access_stages(&pso.graphics) == gfx_stages);
    assert(d3d12_pipeline_state_graphics_compute_rtas_trace_stages(&pso.graphics) ==
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    pso.graphics.code[1].meta.flags = 0;
    pso.graphics.uav_access_stages = d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics);
    assert(pso.graphics.uav_access_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    /* 6. Depth-only VS-only PSO -> 0 if NO_UAV_ACCESS, PRE_RAST only otherwise */
    memset(&pso, 0, sizeof(pso));
    pso.pipeline_type = VKD3D_PIPELINE_TYPE_GRAPHICS;
    pso.graphics.stage_flags = VK_SHADER_STAGE_VERTEX_BIT;
    pso.graphics.stage_count = 1;
    pso.graphics.stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    pso.graphics.code[0].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_WRITES | VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS;
    assert(d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics) == 0);
    pso.graphics.code[0].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_WRITES;
    assert(d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics) ==
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT);
    pso.graphics.code[0].meta.flags = 0;
    assert(d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics) ==
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT);

    /* 7. Mesh + Task + PS PSO */
    memset(&pso, 0, sizeof(pso));
    pso.pipeline_type = VKD3D_PIPELINE_TYPE_MESH_GRAPHICS;
    pso.graphics.stage_flags = VK_SHADER_STAGE_TASK_BIT_EXT | VK_SHADER_STAGE_MESH_BIT_EXT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pso.graphics.stage_count = 3;
    pso.graphics.stages[0].stage = VK_SHADER_STAGE_TASK_BIT_EXT;
    pso.graphics.code[0].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS;
    pso.graphics.stages[1].stage = VK_SHADER_STAGE_MESH_BIT_EXT;
    pso.graphics.code[1].meta.flags = 0;
    pso.graphics.stages[2].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    pso.graphics.code[2].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS;
    assert(d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics) ==
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT);

    /* 8. Fail-closed: stage_count == 0 (cached/dynamic PSO), missing stage in stages[], NULL/compute PSO */
    memset(&pso, 0, sizeof(pso));
    pso.pipeline_type = VKD3D_PIPELINE_TYPE_GRAPHICS;
    pso.graphics.stage_flags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pso.graphics.stage_count = 0;
    assert(d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics) == gfx_stages);

    pso.graphics.stage_count = 1;
    pso.graphics.stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    pso.graphics.code[0].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS;
    /* FRAGMENT_BIT is in stage_flags but missing from stages[] -> fail closed for FRAGMENT */
    assert(d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics) ==
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    assert(d3d12_pipeline_state_graphics_uav_access_stages(NULL) == gfx_stages);
    pso.pipeline_type = VKD3D_PIPELINE_TYPE_COMPUTE;
    assert(d3d12_pipeline_state_graphics_uav_access_stages(&pso) == gfx_stages);

    /* 9. mark_uav_active_all initializes both masks conservatively (including VERTEX_ATTRIBUTE_INPUT,
     *    COPY, and DRAW_INDIRECT). */
    memset(&list, 0, sizeof(list));
    list.device = &device;
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    d3d12_command_list_mark_uav_active_all(&list);
    assert(list.cmd.uav_active_stages == all_shader_stages);
    assert(list.cmd.shader_active_stages == (all_shader_stages |
            VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT |
            VK_PIPELINE_STAGE_2_COPY_BIT |
            VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT));

    /* 10. Compute PSO metadata tracks UAV, SRV, and RayQuery active stages precisely. */
    memset(&list, 0, sizeof(list));
    memset(&pso, 0, sizeof(pso));
    list.device = &device;
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    pso.pipeline_type = VKD3D_PIPELINE_TYPE_COMPUTE;
    pso.compute.code.meta.hash = 0x1234;
    pso.compute.code.meta.flags = 0; /* UAV + SRV, no RayQuery */
    d3d12_command_list_mark_compute_pso_active_stages(&list, &pso);
    assert(list.cmd.shader_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.srv_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.uav_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.rtas_trace_active_stages == 0);

    /* Non-UAV, NO_SRV_ACCESS compute PSO marks only shader_active_stages. */
    memset(&list, 0, sizeof(list));
    list.device = &device;
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    pso.compute.code.meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS | VKD3D_SHADER_META_FLAG_NO_SRV_ACCESS;
    d3d12_command_list_mark_compute_pso_active_stages(&list, &pso);
    assert(list.cmd.shader_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.srv_active_stages == 0);
    assert(list.cmd.uav_active_stages == 0);
    assert(list.cmd.rtas_trace_active_stages == 0);

    /* RayQuery compute PSO marks rtas_trace_active_stages and srv_active_stages. */
    memset(&list, 0, sizeof(list));
    list.device = &device;
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    pso.compute.code.meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS |
            VKD3D_SHADER_META_FLAG_NO_SRV_ACCESS | VKD3D_SHADER_META_FLAG_USES_RAY_QUERY;
    d3d12_command_list_mark_compute_pso_active_stages(&list, &pso);
    assert(list.cmd.rtas_trace_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.srv_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.uav_active_stages == 0);

    /* Missing hash or replaced shader fails closed conservatively. */
    memset(&list, 0, sizeof(list));
    list.device = &device;
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    pso.compute.code.meta.hash = 0;
    pso.compute.code.meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS | VKD3D_SHADER_META_FLAG_NO_SRV_ACCESS;
    d3d12_command_list_mark_compute_pso_active_stages(&list, &pso);
    assert(list.cmd.uav_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.rtas_trace_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
}

static void test_clear_uav_render_pass_compute_chain(void)
{
    struct d3d12_device device;
    struct d3d12_command_list list;
    struct d3d12_command_list_barrier_batch batch;
    struct d3d12_resource buf_b;
    const VkPipelineStageFlags2 gfx_stages =
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    const VkPipelineStageFlags2 all_shader_stages = gfx_stages | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    VkPipelineStageFlags2 src_s, dst_s;
    VkAccessFlags2 src_a, dst_a;
    bool had_clear_command;

    /* Ordering case 2: ClearUAV(B) -> non-UAV draw (doesn't touch B) -> B: UAV -> SRV -> compute reads B.
     * The render pass start consumes the pending clear; its barrier MUST include COMPUTE_SHADER_BIT
     * in dstStageMask so the subsequent compute-narrowed transition on B chains with the clear! */
    mock_reset();
    memset(&device, 0, sizeof(device));
    memset(&list, 0, sizeof(list));
    memset(&buf_b, 0, sizeof(buf_b));
    device.vk_procs.vkCmdPipelineBarrier2 = mock_cmd_pipeline_barrier2;
    list.device = &device;
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    buf_b.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    buf_b.desc.Width = 4096;
    buf_b.res.vk_buffer = 0x5001;

    /* Earlier UAV(NULL) cleared active masks; now ClearUAV(B) runs via vkCmdFillBuffer (CLEAR stage). */
    d3d12_command_list_register_clear_uav_pending(&list.cmd.clear_uav, &buf_b, true);
    assert(d3d12_command_list_clear_uav_pending(&list));

    /* Non-UAV draw starts a render pass and consumes pending ClearUAV. */
    d3d12_command_list_mark_graphics_draw_active_stages(&list, gfx_stages, 0, gfx_stages, 0, true);
    d3d12_command_list_check_render_pass_barrier(&list);
    assert(g_barrier_count == 1 && g_barriers[0].mem_count == 1);
    assert(g_barriers[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_CLEAR_BIT);
    assert(g_barriers[0].mem[0].srcAccessMask == VK_ACCESS_2_TRANSFER_WRITE_BIT);
    assert(g_barriers[0].mem[0].dstStageMask == all_shader_stages);
    assert(g_barriers[0].mem[0].dstAccessMask == (VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT));
    assert(!d3d12_command_list_clear_uav_pending(&list));
    assert(list.cmd.uav_active_rtas_build_stages & VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* Now B transitions UNORDERED_ACCESS -> ALL_SHADER_RESOURCE before a compute read.
     * Because check_render_pass_barrier() already emitted CLEAR -> all_shader_stages
     * (SHADER_READ | SHADER_WRITE) and no UAV shader ran since, the redundant COMPUTE -> COMPUTE
     * barrier is elided while non-compute dst stages defer into pending_uav_dst_stages
     * (which still chains via COMPUTE with g_barriers[0]). */
    memset(&batch, 0, sizeof(batch));
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT;
    had_clear_command = d3d12_command_list_consume_clear_uav_barrier_batch_ex(&list, &batch,
            &buf_b, NULL, &src_s, &src_a, true, true);
    assert(!had_clear_command);
    assert(d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            had_clear_command, true, true, true, true, true, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == 0 && src_a == 0 && dst_s == 0 && dst_a == 0);
    assert(list.cmd.deferred_uav_dst_stages == gfx_stages);
    assert((g_barriers[0].mem[0].dstStageMask & VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT) ==
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* When B instead transitions UNORDERED_ACCESS -> CONSTANT_BUFFER (UNIFORM_READ, not covered
     * by SHADER_READ | SHADER_WRITE), the COMPUTE -> COMPUTE barrier MUST still be emitted and
     * chain with CLEAR -> COMPUTE from check_render_pass_barrier(). */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_UNIFORM_READ_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, true, true, true, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert((g_barriers[0].mem[0].dstStageMask & src_s) == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* Verify RT-enabled queue also includes RAY_TRACING_SHADER_BIT_KHR in dstStageMask. */
    mock_reset();
    list.uses_rt_pipelines = true;
    d3d12_command_list_register_clear_uav_pending(&list.cmd.clear_uav, &buf_b, true);
    d3d12_command_list_check_render_pass_barrier(&list);
    assert(g_barrier_count == 1 && g_barriers[0].mem_count == 1);
    assert(g_barriers[0].mem[0].dstStageMask ==
            (all_shader_stages | VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR));
}

static void test_stage_scoped_transfer_hazards(void)
{
    struct d3d12_device device;
    struct d3d12_command_list list;
    const VkPipelineStageFlags2 gfx_stages =
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    const VkPipelineStageFlags2 all_shader_stages = gfx_stages | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;

    mock_reset();
    memset(&device, 0, sizeof(device));
    memset(&list, 0, sizeof(list));
    device.vk_procs.vkCmdPipelineBarrier2 = mock_cmd_pipeline_barrier2;
    list.device = &device;
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;

    /* Deferred COPY_DEST -> RESOURCE (PRE_RAST | FS | CS), all shader stages currently idle */
    list.transfer_batch.read_after_write_hazard_stages = all_shader_stages;
    list.transfer_batch.shader_resource_execution_stages_are_idle = all_shader_stages;

    /* 1. resolve_stages == 0 -> no barrier, masks untouched */
    d3d12_command_list_resolve_transfer_hazards(&list, 0);
    assert(g_barrier_count == 0);
    assert(g_end_rp_count == 0);
    assert(list.transfer_batch.read_after_write_hazard_stages == all_shader_stages);
    assert(list.transfer_batch.shader_resource_execution_stages_are_idle == all_shader_stages);

    /* 2. Dispatch (COMPUTE_SHADER_BIT) -> flushes ONLY COPY -> COMPUTE, leaves GFX pending & idle */
    d3d12_command_list_resolve_transfer_hazards(&list, VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(g_barrier_count == 1);
    assert(g_end_rp_count == 1);
    assert(g_barriers[0].mem_count == 1);
    assert(g_barriers[0].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_COPY_BIT);
    assert(g_barriers[0].mem[0].srcAccessMask == VK_ACCESS_2_TRANSFER_WRITE_BIT);
    assert(g_barriers[0].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(g_barriers[0].mem[0].dstAccessMask == VK_ACCESS_2_SHADER_READ_BIT);
    assert(list.transfer_batch.read_after_write_hazard_stages == gfx_stages);
    assert(list.transfer_batch.shader_resource_execution_stages_are_idle == gfx_stages);

    /* 3. Subsequent RESOURCE -> COPY_DEST transfer sees GFX still idle -> emits ONLY COMPUTE -> COPY! */
    list.transfer_batch.write_after_read_hazard_stages = all_shader_stages;
    d3d12_command_list_begin_transfer(&list);
    assert(g_barrier_count == 2);
    assert(g_barriers[1].mem_count == 1);
    assert(g_barriers[1].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(g_barriers[1].mem[0].dstStageMask == VK_PIPELINE_STAGE_2_COPY_BIT);
    assert(list.transfer_batch.shader_resource_execution_stages_are_idle == all_shader_stages);

    /* 4. Later begin_render_pass (PRE_RAST | FS) flushes remaining GFX RAW with narrowed access */
    d3d12_command_list_resolve_transfer_hazards(&list, gfx_stages);
    assert(g_barrier_count == 3);
    assert(g_barriers[2].mem_count == 1);
    assert(g_barriers[2].mem[0].srcStageMask == VK_PIPELINE_STAGE_2_COPY_BIT);
    assert(g_barriers[2].mem[0].dstStageMask == gfx_stages);
    assert(g_barriers[2].mem[0].dstAccessMask ==
            (VK_ACCESS_2_SHADER_SAMPLED_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_READ_BIT));
    assert(list.transfer_batch.read_after_write_hazard_stages == 0);
    assert(list.transfer_batch.shader_resource_execution_stages_are_idle == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* 5. ALL_COMMANDS_BIT (Close / decay / BuildRTAS) flushes everything and clears all idle flags */
    list.transfer_batch.read_after_write_hazard_stages =
            gfx_stages | VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR;
    list.transfer_batch.shader_resource_execution_stages_are_idle = all_shader_stages;
    d3d12_command_list_resolve_transfer_hazards(&list, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    assert(g_barrier_count == 4);
    assert(g_barriers[3].mem[0].dstStageMask ==
            (gfx_stages | VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR));
    assert(list.transfer_batch.read_after_write_hazard_stages == 0);
    assert(list.transfer_batch.shader_resource_execution_stages_are_idle == 0);
}

static void test_per_buffer_clear_uav_tracking(void)
{
    struct d3d12_device device;
    struct d3d12_command_list list;
    struct d3d12_command_list_barrier_batch batch;
    struct d3d12_resource buf_a, buf_b, buf_c, tex_a, unbound_buf;
    VkPipelineStageFlags2 src_s;
    VkAccessFlags2 src_a;
    VkImageMemoryBarrier2 img_b;
    unsigned int i;

    memset(&device, 0, sizeof(device));
    memset(&list, 0, sizeof(list));
    list.device = &device;
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;

    memset(&buf_a, 0, sizeof(buf_a));
    buf_a.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    buf_a.desc.Width = 4096;
    buf_a.res.vk_buffer = 0x1001;

    memset(&buf_b, 0, sizeof(buf_b));
    buf_b.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    buf_b.desc.Width = 8192;
    buf_b.res.vk_buffer = 0x1002;

    memset(&buf_c, 0, sizeof(buf_c));
    buf_c.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    buf_c.desc.Width = 1024;
    buf_c.res.vk_buffer = 0x1003;

    memset(&tex_a, 0, sizeof(tex_a));
    tex_a.desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    tex_a.res.vk_image = 0x2001;

    memset(&unbound_buf, 0, sizeof(unbound_buf));
    unbound_buf.desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    unbound_buf.desc.Width = 4096;
    unbound_buf.buffer_binding_pending = 1;
    unbound_buf.res.vk_buffer = 0x1004;

    /* 1. Register two cleared buffers + one cleared texture -> zero global decay! */
    d3d12_command_list_register_clear_uav_pending(&list.cmd.clear_uav, &buf_a, true);
    d3d12_command_list_register_clear_uav_pending(&list.cmd.clear_uav, &buf_b, true);
    d3d12_command_list_register_clear_uav_pending(&list.cmd.clear_uav, &tex_a, false);
    assert(!list.cmd.clear_uav.has_global_barrier);
    assert(list.cmd.clear_uav.num_pending_clears == 3);
    assert(list.cmd.clear_uav.has_clear_command);
    assert(list.cmd.clear_uav.has_shader_command);

    /* 2. Barrier on unrelated buf_c -> returns false, zero barriers emitted, pending intact */
    memset(&batch, 0, sizeof(batch));
    src_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(!d3d12_command_list_consume_clear_uav_barrier_batch_ex(&list, &batch,
            &buf_c, NULL, &src_s, &src_a, true, true));
    assert(batch.memory_barrier_count == 0 && batch.buffer_barrier_count == 0 && batch.image_barrier_count == 0);
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.clear_uav.num_pending_clears == 3);

    /* 3. Partial range or non-compute dst on buf_a -> folds CLEAR_BIT, keeps buf_a pending */
    src_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_consume_clear_uav_barrier_batch_ex(&list, &batch,
            &buf_a, NULL, &src_s, &src_a, false, true));
    assert(src_s == (VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_CLEAR_BIT));
    assert(src_a == (VK_ACCESS_2_SHADER_WRITE_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT));
    assert(batch.memory_barrier_count == 0 && batch.buffer_barrier_count == 0);
    assert(list.cmd.clear_uav.num_pending_clears == 3);

    src_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_consume_clear_uav_barrier_batch_ex(&list, &batch,
            &buf_a, NULL, &src_s, &src_a, true, false));
    assert(src_s == (VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_CLEAR_BIT));
    assert(list.cmd.clear_uav.num_pending_clears == 3);

    /* 4. Full barrier on buf_a -> folds CLEAR_BIT, removes ONLY buf_a, leaves buf_b & tex_a */
    src_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_consume_clear_uav_barrier_batch_ex(&list, &batch,
            &buf_a, NULL, &src_s, &src_a, true, true));
    assert(src_s == (VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_CLEAR_BIT));
    assert(batch.memory_barrier_count == 0 && batch.buffer_barrier_count == 0 && batch.image_barrier_count == 0);
    assert(list.cmd.clear_uav.num_pending_clears == 2);
    assert(list.cmd.clear_uav.has_clear_command);
    assert(list.cmd.clear_uav.has_shader_command);

    /* 5. Full barrier on buf_b -> removes buf_b; only tex_a (shader_command only) remains so has_clear_command clears! */
    src_s = 0;
    src_a = 0;
    assert(d3d12_command_list_consume_clear_uav_barrier_batch_ex(&list, &batch,
            &buf_b, NULL, &src_s, &src_a, true, true));
    assert(src_s == VK_PIPELINE_STAGE_2_CLEAR_BIT);
    assert(src_a == VK_ACCESS_2_TRANSFER_WRITE_BIT);
    assert(list.cmd.clear_uav.num_pending_clears == 1);
    assert(!list.cmd.clear_uav.has_clear_command);
    assert(list.cmd.clear_uav.has_shader_command);

    /* 6. Full barrier on tex_a -> folds COMPUTE|SHADER_WRITE into img_b, empties tracking completely */
    memset(&img_b, 0, sizeof(img_b));
    assert(!d3d12_command_list_consume_clear_uav_barrier_batch_ex(&list, &batch,
            &tex_a, &img_b, NULL, NULL, true, true));
    assert(img_b.srcStageMask == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(img_b.srcAccessMask == VK_ACCESS_2_SHADER_WRITE_BIT);
    assert(list.cmd.clear_uav.num_pending_clears == 0);
    assert(!list.cmd.clear_uav.has_clear_command);
    assert(!list.cmd.clear_uav.has_shader_command);
    assert(!list.cmd.clear_uav.has_global_barrier);

    /* 7. Global consume (resource == NULL, e.g. Enhanced Global Barrier or Close decay) emits
     * per-buffer and per-image barriers with ZERO global VkMemoryBarrier2! */
    d3d12_command_list_register_clear_uav_pending(&list.cmd.clear_uav, &buf_a, true);
    d3d12_command_list_register_clear_uav_pending(&list.cmd.clear_uav, &tex_a, true);
    memset(&batch, 0, sizeof(batch));
    assert(d3d12_command_list_consume_clear_uav_barrier_batch_ex(&list, &batch,
            NULL, NULL, NULL, NULL, true, true));
    assert(batch.memory_barrier_count == 0);
    assert(batch.buffer_barrier_count == 1);
    assert(batch.buffer_barriers[0].buffer == buf_a.res.vk_buffer);
    assert(batch.buffer_barriers[0].srcStageMask == VK_PIPELINE_STAGE_2_CLEAR_BIT);
    assert(batch.buffer_barriers[0].srcAccessMask == VK_ACCESS_2_TRANSFER_WRITE_BIT);
    assert(batch.image_barrier_count == 1);
    assert(batch.image_barriers[0].image == tex_a.res.vk_image);
    assert(batch.image_barriers[0].srcStageMask == VK_PIPELINE_STAGE_2_CLEAR_BIT);
    assert(list.cmd.clear_uav.num_pending_clears == 0);

    /* 8. Fail-closed: unbound buffer decays to has_global_barrier -> emits global VkMemoryBarrier2 */
    d3d12_command_list_register_clear_uav_pending(&list.cmd.clear_uav, &unbound_buf, true);
    assert(list.cmd.clear_uav.has_global_barrier);
    memset(&batch, 0, sizeof(batch));
    assert(d3d12_command_list_consume_clear_uav_barrier_batch_ex(&list, &batch,
            &unbound_buf, NULL, &src_s, &src_a, true, true));
    assert(batch.memory_barrier_count == 1);
    assert(batch.memory_barriers[0].srcStageMask == VK_PIPELINE_STAGE_2_CLEAR_BIT);
    assert(!list.cmd.clear_uav.has_global_barrier);

    /* 9. Fail-closed: > VKD3D_CLEAR_UAV_TRACKING_MAX_CLEARS decays to global barrier */
    {
        struct d3d12_resource many[VKD3D_CLEAR_UAV_TRACKING_MAX_CLEARS + 1];
        memset(many, 0, sizeof(many));
        for (i = 0; i < ARRAY_SIZE(many); i++)
        {
            many[i].desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
            many[i].desc.Width = 256;
            many[i].res.vk_buffer = 0x3000 + i;
            d3d12_command_list_register_clear_uav_pending(&list.cmd.clear_uav, &many[i], true);
        }
        assert(list.cmd.clear_uav.has_global_barrier);
        memset(&batch, 0, sizeof(batch));
        d3d12_command_list_consume_clear_uav_barrier_batch_ex(&list, &batch,
                &many[0], NULL, &src_s, &src_a, true, true);
        assert(batch.memory_barrier_count == 1);
        assert(list.cmd.clear_uav.num_pending_clears == 0);
        assert(!list.cmd.clear_uav.has_global_barrier);
    }
}

static void test_srv_uav_narrowing_rayquery_and_war_chaining(void)
{
    struct d3d12_pipeline_state pso;
    struct d3d12_device device;
    struct d3d12_command_list list;
    struct d3d12_command_list_barrier_batch batch;
    const VkPipelineStageFlags2 gfx_stages =
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    const VkPipelineStageFlags2 all_shader_stages = gfx_stages | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    VkPipelineStageFlags2 src_s, dst_s;
    VkAccessFlags2 src_a, dst_a;

    /* 0. Resource state & enhanced barrier access classification */
    assert(d3d12_resource_state_barrier_src_class(D3D12_RESOURCE_STATE_UNORDERED_ACCESS) ==
            VKD3D_BARRIER_SRC_UAV_ONLY);
    assert(d3d12_resource_state_barrier_src_class(D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE) ==
            VKD3D_BARRIER_SRC_SRV_ONLY);
    assert(d3d12_resource_state_barrier_src_class(D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE |
            D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE) == VKD3D_BARRIER_SRC_SRV_ONLY);
    assert(d3d12_resource_state_barrier_src_class(D3D12_RESOURCE_STATE_GENERIC_READ) ==
            VKD3D_BARRIER_SRC_OTHER);
    assert(d3d12_resource_state_barrier_src_class(D3D12_RESOURCE_STATE_COMMON) ==
            VKD3D_BARRIER_SRC_OTHER);
    assert(d3d12_barrier_access_src_class(D3D12_BARRIER_ACCESS_UNORDERED_ACCESS) ==
            VKD3D_BARRIER_SRC_UAV_ONLY);
    assert(d3d12_barrier_access_src_class(D3D12_BARRIER_ACCESS_SHADER_RESOURCE) ==
            VKD3D_BARRIER_SRC_SRV_ONLY);
    assert(d3d12_barrier_access_src_class(D3D12_BARRIER_ACCESS_RAYTRACING_ACCELERATION_STRUCTURE_READ) ==
            VKD3D_BARRIER_SRC_OTHER);
    assert(d3d12_barrier_access_src_class(D3D12_BARRIER_ACCESS_COMMON) ==
            VKD3D_BARRIER_SRC_OTHER);

    /* 1. VS(NO_UAV_ACCESS | NO_SRV_ACCESS) + PS(NO_UAV_ACCESS, reads SRV + RayQuery):
     * - uav_access_stages == 0 (RayQuery does NOT poison UAV tracking!)
     * - srv_access_stages == FRAGMENT_SHADER_BIT (VS has NO_SRV_ACCESS)
     * - rtas_trace_stages == FRAGMENT_SHADER_BIT */
    memset(&pso, 0, sizeof(pso));
    pso.pipeline_type = VKD3D_PIPELINE_TYPE_GRAPHICS;
    pso.graphics.stage_flags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pso.graphics.stage_count = 2;
    pso.graphics.stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    pso.graphics.code[0].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS | VKD3D_SHADER_META_FLAG_NO_SRV_ACCESS;
    pso.graphics.stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    pso.graphics.code[1].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS | VKD3D_SHADER_META_FLAG_USES_RAY_QUERY;
    pso.graphics.present_stages = d3d12_pipeline_state_graphics_compute_present_stages(&pso.graphics);
    pso.graphics.uav_access_stages = d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics);
    pso.graphics.srv_access_stages = d3d12_pipeline_state_graphics_compute_srv_access_stages(&pso.graphics);
    pso.graphics.rtas_trace_stages = d3d12_pipeline_state_graphics_compute_rtas_trace_stages(&pso.graphics);
    assert(pso.graphics.present_stages == gfx_stages);
    assert(pso.graphics.uav_access_stages == 0);
    assert(pso.graphics.srv_access_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    assert(pso.graphics.rtas_trace_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    memset(&device, 0, sizeof(device));
    device.device_info.ray_tracing_maintenance1_features.rayTracingMaintenance1 = VK_TRUE;
    memset(&list, 0, sizeof(list));
    memset(&batch, 0, sizeof(batch));
    list.device = &device;
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    d3d12_command_list_mark_uav_active_stages(&list, VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    d3d12_command_list_mark_graphics_pso_active_stages(&list, &pso);
    assert(list.cmd.uav_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.srv_active_stages ==
            (VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT));
    assert(list.cmd.rtas_trace_active_stages ==
            (VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT));

    /* 1a. After RayQuery PS draw, UAV -> SRV narrows cleanly to COMPUTE -> COMPUTE! */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* 1b. NON_PIXEL_SHADER_RESOURCE -> UAV narrows BOTH src and dst to COMPUTE because VS has NO_SRV_ACCESS! */
    src_s = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(src_a == 0);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* 1c. Buffer ALL_SHADER_RESOURCE -> UAV (allow_war_dst_chain == true):
     * - Drops inactive PRE_RAST from src (keeps FRAG | COMPUTE)
     * - Emitted pending_uav_dst (not in unemitted) does NOT flush mid-burst when src includes COMPUTE;
     *   unemitted pending_uav_dst for FRAGMENT DOES flush before deferring!
     * - Narrows dst to COMPUTE and defers PRE_RAST | FRAG into pending_uav_dst! */
    list.cmd.deferred_uav_dst_stages = gfx_stages;
    list.cmd.pending_uav_dst_unemitted_stages = 0;
    list.cmd.flushed_uav_dst_stages = 0;
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(src_a == 0);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.flushed_uav_dst_stages == 0);
    assert(list.cmd.deferred_uav_dst_stages == gfx_stages);

    list.cmd.pending_uav_dst_unemitted_stages = gfx_stages;
    list.cmd.flushed_uav_dst_stages = 0;
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(src_a == 0);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.flushed_uav_dst_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    assert(list.cmd.deferred_uav_dst_stages == gfx_stages);
    list.cmd.pending_uav_dst_unemitted_stages = 0;

    /* 1d. After barrier_batch_end clears FRAGMENT via Buf1(FRAG|CS -> CS), Buf2(ALL_SHADER_RESOURCE -> UAV)
     * narrows BOTH src and dst to COMPUTE! */
    d3d12_command_list_clear_active_read_stages_for_barrier(&list, src_s, dst_s);
    assert(list.cmd.srv_active_stages == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.srv_compute_chained_stages == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);

    /* 1d-2. Soundness: after FRAG was drained ONLY into COMPUTE (strict-subset dst = COMPUTE),
     * a later PRE_RAST-only draw followed by a non-COMPUTE barrier (PRE_RAST | FRAG -> COPY)
     * MUST NOT drop FRAG (cannot chain through COMPUTE), whereas a full all-shader barrier
     * draining COMPUTE clears srv_compute_chained_stages so PRE_RAST | FRAG -> COPY narrows to PRE_RAST. */
    list.cmd.srv_active_stages |= VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT;
    src_s = gfx_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COPY_BIT;
    dst_a = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, false, false, false, false, false, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == gfx_stages);

    d3d12_command_list_clear_active_read_stages_for_barrier(&list,
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, all_shader_stages);
    assert(list.cmd.srv_compute_chained_stages == 0);
    src_s = gfx_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COPY_BIT;
    dst_a = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, false, false, false, false, false, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0,
            &src_s, &src_a, &dst_s, &dst_a);
    assert(src_s == VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT);
    list.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;

    /* 1e. Image barrier (allow_war_dst_chain == false) MUST NOT WAR-dst-chain when FRAG stays in src! */
    d3d12_command_list_mark_graphics_pso_active_stages(&list, &pso);
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, false, false, false, false, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_IMAGE, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(dst_s == all_shader_stages);

    /* 1f. Write-source barrier (stripped_src_access != 0) with non-compute src MUST NOT WAR-dst-chain! */
    list.cmd.uav_active_stages = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(dst_s == all_shader_stages);

    /* 1g. Execution-only AS_BUILD dst (dst_access == 0) MUST NOT narrow dst and drop AS_BUILD! */
    list.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR;
    dst_a = 0;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, true, true, true, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(dst_s == (VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR));

    /* 1h. Active AS_BUILD in srv_active_stages blocks narrowing NON_PIXEL_SHADER_RESOURCE -> UAV! */
    d3d12_command_list_mark_uav_active_stages(&list, VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR);
    src_s = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT |
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, true, true, true, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT |
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR));

    /* 2. Depth-only VS-only PSO (no PS): present_stages == PRE_RAST, no FRAGMENT stall! */
    memset(&pso, 0, sizeof(pso));
    pso.pipeline_type = VKD3D_PIPELINE_TYPE_GRAPHICS;
    pso.graphics.stage_flags = VK_SHADER_STAGE_VERTEX_BIT;
    pso.graphics.stage_count = 1;
    pso.graphics.stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    pso.graphics.code[0].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS;
    pso.graphics.present_stages = d3d12_pipeline_state_graphics_compute_present_stages(&pso.graphics);
    pso.graphics.uav_access_stages = d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics);
    pso.graphics.srv_access_stages = d3d12_pipeline_state_graphics_compute_srv_access_stages(&pso.graphics);
    pso.graphics.rtas_trace_stages = d3d12_pipeline_state_graphics_compute_rtas_trace_stages(&pso.graphics);
    assert(pso.graphics.present_stages == VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT);
    assert(pso.graphics.srv_access_stages == VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT);

    memset(&list, 0, sizeof(list));
    list.device = &device;
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    d3d12_command_list_mark_graphics_pso_active_stages(&list, &pso);
    assert(!(list.cmd.srv_active_stages & VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT));
    assert(!(list.cmd.shader_active_stages & VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT));

    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a);
    assert(src_s == VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT);

    /* Buffer SRV -> UAV with compute idle still strips idle COMPUTE from src AND defers non-compute dst! */
    list.cmd.deferred_uav_dst_stages = 0;
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = all_shader_stages;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT);
    assert(src_a == 0);
    assert(dst_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(list.cmd.deferred_uav_dst_stages == gfx_stages);

    /* With compute also active alongside depth-only VS, both PRE_RAST and COMPUTE survive (still no FRAGMENT). */
    d3d12_command_list_mark_uav_active_stages(&list, VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_READ_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, true, false, true, VKD3D_BARRIER_SRC_SRV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a);
    assert(src_s == (VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));

    /* 3. Mesh PSO has_vertex_input == false -> VERTEX_ATTRIBUTE_INPUT_BIT is NOT marked! */
    memset(&pso, 0, sizeof(pso));
    pso.pipeline_type = VKD3D_PIPELINE_TYPE_MESH_GRAPHICS;
    pso.graphics.stage_flags = VK_SHADER_STAGE_MESH_BIT_EXT | VK_SHADER_STAGE_FRAGMENT_BIT;
    pso.graphics.stage_count = 2;
    pso.graphics.stages[0].stage = VK_SHADER_STAGE_MESH_BIT_EXT;
    pso.graphics.code[0].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS | VKD3D_SHADER_META_FLAG_NO_SRV_ACCESS;
    pso.graphics.stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    pso.graphics.code[1].meta.flags = VKD3D_SHADER_META_FLAG_NO_UAV_ACCESS | VKD3D_SHADER_META_FLAG_NO_SRV_ACCESS;
    pso.graphics.present_stages = d3d12_pipeline_state_graphics_compute_present_stages(&pso.graphics);
    pso.graphics.uav_access_stages = d3d12_pipeline_state_graphics_compute_uav_access_stages(&pso.graphics);
    pso.graphics.srv_access_stages = d3d12_pipeline_state_graphics_compute_srv_access_stages(&pso.graphics);
    pso.graphics.rtas_trace_stages = d3d12_pipeline_state_graphics_compute_rtas_trace_stages(&pso.graphics);
    assert(!d3d12_pipeline_state_graphics_has_vertex_input(&pso));
    assert(d3d12_pipeline_state_graphics_has_vertex_input(NULL));

    memset(&list, 0, sizeof(list));
    list.device = &device;
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;
    d3d12_command_list_mark_graphics_pso_active_stages(&list, &pso);
    assert(!(list.cmd.shader_active_stages & VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT));
    assert(list.cmd.srv_active_stages == 0);
}

static void test_general_stage_narrowing(void)
{
    struct d3d12_command_list_barrier_batch batch;
    struct d3d12_command_list list;
    const VkPipelineStageFlags2 all_shader_stages =
            VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    VkPipelineStageFlags2 src_s, dst_s;
    VkAccessFlags2 src_a, dst_a;

    memset(&list, 0, sizeof(list));
    list.vk_queue_flags = VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT;

    /* 1. Mixed CO + ALL_SHADING source with only COMPUTE UAV active strips inactive
     * PRE_RAST | FRAG while preserving COLOR_ATTACHMENT_OUTPUT and COMPUTE. */
    memset(&batch, 0, sizeof(batch));
    list.cmd.uav_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    list.cmd.srv_active_stages = all_shader_stages;
    list.cmd.shader_active_stages = all_shader_stages;
    src_s = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT | all_shader_stages;
    src_a = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, false, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(src_a == (VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_SHADER_WRITE_BIT));

    /* 2. Mixed COPY | DRAW_INDIRECT | ALL_SHADING with only COMPUTE UAV active strips
     * inactive graphics shader stages while preserving COPY and DRAW_INDIRECT. */
    src_s = VK_PIPELINE_STAGE_2_COPY_BIT | VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT | all_shader_stages;
    src_a = VK_ACCESS_2_TRANSFER_WRITE_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT | VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT;
    dst_a = VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT | VK_ACCESS_2_SHADER_READ_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, false, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_COPY_BIT | VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));

    /* 3. Graphics-only active (COMPUTE idle) strips COMPUTE_SHADER_BIT from ALL_SHADING -> CO,
     * eliminating false C->R serialization when only graphics ran. */
    list.cmd.uav_active_stages = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    list.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    list.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
    dst_a = VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, false, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT);

    /* Non-UAV-only read wait with graphics active preserves PRE_RAST | FRAG but strips idle COMPUTE. */
    src_s = all_shader_stages;
    src_a = 0;
    dst_s = VK_PIPELINE_STAGE_2_COPY_BIT;
    dst_a = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, false, false, false, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT |
            VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT));

    /* 4. Negative: active_stages == 0 with mixed CO | ALL_SHADING does NOT strip all shader
     * stages (preserves chain safety and SHADER_WRITE validity). */
    list.cmd.uav_active_stages = 0;
    list.cmd.srv_active_stages = 0;
    list.cmd.shader_active_stages = 0;
    src_s = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT | all_shader_stages;
    src_a = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, false, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT | all_shader_stages));

    /* 5. Negative: ALL_COMMANDS / ALL_GRAPHICS meta-stage masks are never stripped. */
    list.cmd.uav_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    list.cmd.srv_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    list.cmd.shader_active_stages = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    src_s = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT | all_shader_stages;
    src_a = VK_ACCESS_2_SHADER_WRITE_BIT;
    assert(!d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, true, true, false, false, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a));
    assert(src_s == (VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT | all_shader_stages));

    /* 6. AS_BUILD stripped + AS_WRITE cleared when AS_BUILD is inactive and AS_COPY is absent,
     * but AS_BUILD and AS_WRITE are preserved when AS_COPY is present. */
    src_s = VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | all_shader_stages;
    src_a = VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR | VK_ACCESS_2_SHADER_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_SHADER_READ_BIT;
    d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, false, false, false, true, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a);
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(src_a == VK_ACCESS_2_SHADER_WRITE_BIT);

    src_s = VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR |
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR | all_shader_stages;
    src_a = VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR | VK_ACCESS_2_SHADER_WRITE_BIT;
    d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, false, false, false, true, false, VKD3D_BARRIER_SRC_UAV_ONLY,
            VKD3D_BARRIER_CHAIN_SCOPE_BUFFER, 0,
            &src_s, &src_a, &dst_s, &dst_a);
    assert(src_s == (VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR |
            VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_COPY_BIT_KHR |
            VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT));
    assert(src_a == (VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR | VK_ACCESS_2_SHADER_WRITE_BIT));

    /* 7. Enhanced Barrier COMMON (MEMORY_WRITE) preserves MEMORY_WRITE even when narrowed to CS. */
    src_s = all_shader_stages;
    src_a = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
    dst_s = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    dst_a = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
    d3d12_command_list_narrow_compute_burst_barrier(&list, &batch,
            false, false, false, false, false, false, VKD3D_BARRIER_SRC_OTHER,
            VKD3D_BARRIER_CHAIN_SCOPE_GLOBAL, 0,
            &src_s, &src_a, &dst_s, &dst_a);
    assert(src_s == VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    assert(src_a & VK_ACCESS_2_MEMORY_WRITE_BIT);
}

int main(void)
{
    test_spirv_pure_graphics_no_uav_writes();
    test_spirv_uav_writes_fail_closed();
    test_pso_uav_access_stages_and_compute_burst();
    test_srv_uav_narrowing_rayquery_and_war_chaining();
    test_general_stage_narrowing();
    test_clear_uav_render_pass_compute_chain();
    test_stage_scoped_transfer_hazards();
    test_per_buffer_clear_uav_tracking();
    return 0;
}
