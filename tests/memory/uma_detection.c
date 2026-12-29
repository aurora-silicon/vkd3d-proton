#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

typedef uint32_t VkFlags;
typedef uint64_t VkDeviceSize;
typedef VkFlags VkMemoryPropertyFlags;
typedef VkFlags VkMemoryHeapFlags;

enum
{
    VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT = 0x00000001,
    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT = 0x00000002,
    VK_MEMORY_PROPERTY_HOST_COHERENT_BIT = 0x00000004,
    VK_MEMORY_PROPERTY_HOST_CACHED_BIT = 0x00000008,
    VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT = 0x00000010,
    VK_MEMORY_PROPERTY_PROTECTED_BIT = 0x00000020,
};

enum
{
    VK_MEMORY_HEAP_DEVICE_LOCAL_BIT = 0x00000001,
};

typedef struct VkMemoryType
{
    VkMemoryPropertyFlags propertyFlags;
    uint32_t heapIndex;
} VkMemoryType;

typedef struct VkMemoryHeap
{
    VkDeviceSize size;
    VkMemoryHeapFlags flags;
} VkMemoryHeap;

typedef struct VkPhysicalDeviceMemoryProperties
{
    uint32_t memoryTypeCount;
    VkMemoryType memoryTypes[32];
    uint32_t memoryHeapCount;
    VkMemoryHeap memoryHeaps[16];
} VkPhysicalDeviceMemoryProperties;

struct d3d12_device
{
    VkPhysicalDeviceMemoryProperties memory_properties;
};

#include "uma_func.h"

static void check_case(const VkPhysicalDeviceMemoryProperties *props,
        bool expected_uma, bool expected_coherent)
{
    struct d3d12_device device;
    bool coherent = !expected_coherent;
    bool uma;

    memset(&device, 0, sizeof(device));
    device.memory_properties = *props;

    uma = d3d12_device_is_uma(&device, &coherent);
    assert(uma == expected_uma);
    assert(coherent == expected_coherent);

    /* NULL coherent pointer must also work identically. */
    assert(d3d12_device_is_uma(&device, NULL) == expected_uma);
}

int main(void)
{
    /* 1. Apple Silicon / Borealis with GPU-cached private DEVICE_LOCAL type on unified heap. */
    {
        const VkPhysicalDeviceMemoryProperties props = {
            .memoryHeapCount = 1,
            .memoryHeaps = {
                { 40ull << 30, VK_MEMORY_HEAP_DEVICE_LOCAL_BIT },
            },
            .memoryTypeCount = 3,
            .memoryTypes = {
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, 0 },
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 0 },
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT, 0 },
            },
        };
        check_case(&props, true, true);
    }

    /* 2. Classic cache-coherent UMA (all types HOST_VISIBLE | HOST_COHERENT). */
    {
        const VkPhysicalDeviceMemoryProperties props = {
            .memoryHeapCount = 1,
            .memoryHeaps = {
                { 16ull << 30, VK_MEMORY_HEAP_DEVICE_LOCAL_BIT },
            },
            .memoryTypeCount = 2,
            .memoryTypes = {
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 0 },
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT, 0 },
            },
        };
        check_case(&props, true, true);
    }

    /* 3. Non-coherent UMA (mobile GPU with non-coherent HOST_CACHED and LAZILY_ALLOCATED). */
    {
        const VkPhysicalDeviceMemoryProperties props = {
            .memoryHeapCount = 1,
            .memoryHeaps = {
                { 8ull << 30, VK_MEMORY_HEAP_DEVICE_LOCAL_BIT },
            },
            .memoryTypeCount = 3,
            .memoryTypes = {
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 0 },
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_CACHED_BIT, 0 },
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT, 0 },
            },
        };
        check_case(&props, true, false);
    }

    /* 4. Uncached-only UMA (no HOST_CACHED | HOST_COHERENT type -> CacheCoherentUMA is false). */
    {
        const VkPhysicalDeviceMemoryProperties props = {
            .memoryHeapCount = 1,
            .memoryHeaps = {
                { 8ull << 30, VK_MEMORY_HEAP_DEVICE_LOCAL_BIT },
            },
            .memoryTypeCount = 1,
            .memoryTypes = {
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 0 },
            },
        };
        check_case(&props, true, false);
    }

    /* 5. Discrete GPU with ReBAR (VRAM heap + SYSRAM heap; both heaps have HOST_VISIBLE types). */
    {
        const VkPhysicalDeviceMemoryProperties props = {
            .memoryHeapCount = 2,
            .memoryHeaps = {
                { 16ull << 30, VK_MEMORY_HEAP_DEVICE_LOCAL_BIT },
                { 32ull << 30, 0 },
            },
            .memoryTypeCount = 4,
            .memoryTypes = {
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, 0 },
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 0 },
                { VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 1 },
                { VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT |
                        VK_MEMORY_PROPERTY_HOST_CACHED_BIT, 1 },
            },
        };
        check_case(&props, false, false);
    }

    /* 6. Discrete GPU without ReBAR (VRAM + SYSRAM + 256 MiB BAR). */
    {
        const VkPhysicalDeviceMemoryProperties props = {
            .memoryHeapCount = 3,
            .memoryHeaps = {
                { 12ull << 30, VK_MEMORY_HEAP_DEVICE_LOCAL_BIT },
                { 32ull << 30, 0 },
                { 256ull << 20, VK_MEMORY_HEAP_DEVICE_LOCAL_BIT },
            },
            .memoryTypeCount = 4,
            .memoryTypes = {
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, 0 },
                { VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 1 },
                { VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT |
                        VK_MEMORY_PROPERTY_HOST_CACHED_BIT, 1 },
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 2 },
            },
        };
        check_case(&props, false, false);
    }

    /* 7. Two DEVICE_LOCAL heaps where heap 0 has no HOST_VISIBLE type -> NOT UMA. */
    {
        const VkPhysicalDeviceMemoryProperties props = {
            .memoryHeapCount = 2,
            .memoryHeaps = {
                { 8ull << 30, VK_MEMORY_HEAP_DEVICE_LOCAL_BIT },
                { 256ull << 20, VK_MEMORY_HEAP_DEVICE_LOCAL_BIT },
            },
            .memoryTypeCount = 2,
            .memoryTypes = {
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, 0 },
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT, 1 },
            },
        };
        check_case(&props, false, false);
    }

    /* 8. UMA with extra PROTECTED and LAZILY_ALLOCATED types/heaps. */
    {
        const VkPhysicalDeviceMemoryProperties props = {
            .memoryHeapCount = 2,
            .memoryHeaps = {
                { 32ull << 30, VK_MEMORY_HEAP_DEVICE_LOCAL_BIT },
                { 1ull << 30, 0 },
            },
            .memoryTypeCount = 5,
            .memoryTypes = {
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, 0 },
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT, 0 },
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT, 0 },
                { VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT | VK_MEMORY_PROPERTY_LAZILY_ALLOCATED_BIT, 0 },
                { VK_MEMORY_PROPERTY_PROTECTED_BIT, 1 },
            },
        };
        check_case(&props, true, true);
    }

    /* 9. Empty / malformed memory properties -> NOT UMA. */
    {
        const VkPhysicalDeviceMemoryProperties props = { 0 };
        check_case(&props, false, false);
    }

    return 0;
}
