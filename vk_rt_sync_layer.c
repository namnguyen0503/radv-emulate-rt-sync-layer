#define _GNU_SOURCE
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>

/* Minimal Khronos Vulkan 1.3 ABI definitions (x86_64 LP64) */
typedef uint32_t VkFlags;
typedef uint64_t VkFlags64;
typedef uint32_t VkBool32;
typedef uint64_t VkDeviceSize;
typedef uint64_t VkDeviceAddress;
typedef int32_t  VkResult;

#define VK_SUCCESS 0
#define VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO 47
#define VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO   48
#define VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_PROPERTIES 54
#define VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_SIZE_CONTROL_PROPERTIES 1000225000
#define VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_REQUIRED_SUBGROUP_SIZE_CREATE_INFO 1000225001
#define VK_STRUCTURE_TYPE_MEMORY_BARRIER_2            1000314000
#define VK_STRUCTURE_TYPE_DEPENDENCY_INFO             1000314004
#define VK_LAYER_LINK_INFO                            0

#define VK_SHADER_STAGE_COMPUTE_BIT                           0x00000020U
#define VK_PIPELINE_SHADER_STAGE_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT 0x00000001U
#define VK_PIPELINE_SHADER_STAGE_CREATE_REQUIRE_FULL_SUBGROUPS_BIT      0x00000002U

#define VK_PIPELINE_STAGE_2_TRANSFER_BIT                      0x00001000ULL
#define VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT               0x00000080ULL
#define VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT       0x00000400ULL
#define VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT                0x00000800ULL
#define VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT                  0x00008000ULL
#define VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT                  0x00010000ULL
#define VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR        0x00200000ULL
#define VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR 0x02000000ULL

#define VK_ACCESS_2_SHADER_READ_BIT                           0x00000020ULL
#define VK_ACCESS_2_SHADER_WRITE_BIT                          0x00000040ULL
#define VK_ACCESS_2_MEMORY_READ_BIT                           0x00008000ULL
#define VK_ACCESS_2_MEMORY_WRITE_BIT                          0x00010000ULL

typedef struct VkInstance_T*       VkInstance;
typedef struct VkPhysicalDevice_T* VkPhysicalDevice;
typedef struct VkDevice_T*         VkDevice;
typedef struct VkCommandBuffer_T*  VkCommandBuffer;
typedef struct VkQueue_T*          VkQueue;
typedef struct VkAllocationCallbacks VkAllocationCallbacks;

typedef void (*PFN_vkVoidFunction)(void);
typedef PFN_vkVoidFunction (*PFN_vkGetInstanceProcAddr)(VkInstance, const char*);
typedef PFN_vkVoidFunction (*PFN_vkGetDeviceProcAddr)(VkDevice, const char*);

typedef struct VkBaseInStructure {
    uint32_t sType;
    const struct VkBaseInStructure* pNext;
} VkBaseInStructure;

typedef struct VkBaseOutStructure {
    uint32_t sType;
    struct VkBaseOutStructure* pNext;
} VkBaseOutStructure;

typedef struct VkPhysicalDeviceSubgroupSizeControlProperties {
    uint32_t sType;
    void*    pNext;
    uint32_t minSubgroupSize;
    uint32_t maxSubgroupSize;
    uint32_t maxComputeWorkgroupSubgroups;
    VkFlags  requiredSubgroupSizeStages;
} VkPhysicalDeviceSubgroupSizeControlProperties;

typedef struct VkPipelineShaderStageRequiredSubgroupSizeCreateInfo {
    uint32_t    sType;
    const void* pNext;
    uint32_t    requiredSubgroupSize;
} VkPipelineShaderStageRequiredSubgroupSizeCreateInfo;

typedef struct VkPipelineShaderStageCreateInfo {
    uint32_t    sType;
    const void* pNext;
    VkFlags     flags;
    uint32_t    stage;
    uint64_t    module;
    const char* pName;
    const void* pSpecializationInfo;
} VkPipelineShaderStageCreateInfo;

typedef struct VkComputePipelineCreateInfo {
    uint32_t                        sType;
    const void*                     pNext;
    VkFlags                         flags;
    VkPipelineShaderStageCreateInfo stage;
    uint64_t                        layout;
    uint64_t                        basePipelineHandle;
    int32_t                         basePipelineIndex;
} VkComputePipelineCreateInfo;

typedef struct VkInstanceCreateInfo {
    uint32_t sType;
    const void* pNext;
    VkFlags flags;
    const void* pApplicationInfo;
    uint32_t enabledLayerCount;
    const char* const* ppEnabledLayerNames;
    uint32_t enabledExtensionCount;
    const char* const* ppEnabledExtensionNames;
} VkInstanceCreateInfo;

typedef struct VkDeviceCreateInfo {
    uint32_t sType;
    const void* pNext;
    VkFlags flags;
    uint32_t queueCreateInfoCount;
    const void* pQueueCreateInfos;
    uint32_t enabledLayerCount;
    const char* const* ppEnabledLayerNames;
    uint32_t enabledExtensionCount;
    const char* const* ppEnabledExtensionNames;
    const void* pEnabledFeatures;
} VkDeviceCreateInfo;

typedef struct VkLayerInstanceLink {
    struct VkLayerInstanceLink* pNext;
    PFN_vkGetInstanceProcAddr pfnNextGetInstanceProcAddr;
    PFN_vkVoidFunction pfnNextGetPhysicalDeviceProcAddr;
} VkLayerInstanceLink;

typedef struct VkLayerInstanceCreateInfo {
    uint32_t sType;
    const void* pNext;
    uint32_t function;
    union {
        VkLayerInstanceLink* pLayerInfo;
        void* pfnSetInstanceLoaderData;
        struct {
            void* pfnLayerCreateDevice;
            void* pfnLayerDestroyDevice;
        } layerDevice;
        uint32_t loaderFeatures;
    } u;
} VkLayerInstanceCreateInfo;

typedef struct VkLayerDeviceLink {
    struct VkLayerDeviceLink* pNext;
    PFN_vkGetInstanceProcAddr pfnNextGetInstanceProcAddr;
    PFN_vkGetDeviceProcAddr pfnNextGetDeviceProcAddr;
} VkLayerDeviceLink;

typedef struct VkLayerDeviceCreateInfo {
    uint32_t sType;
    const void* pNext;
    uint32_t function;
    union {
        VkLayerDeviceLink* pLayerInfo;
        void* pfnSetDeviceLoaderData;
    } u;
} VkLayerDeviceCreateInfo;

typedef struct VkMemoryBarrier2 {
    uint32_t sType;
    const void* pNext;
    VkFlags64 srcStageMask;
    VkFlags64 srcAccessMask;
    VkFlags64 dstStageMask;
    VkFlags64 dstAccessMask;
} VkMemoryBarrier2;

typedef struct VkDependencyInfo {
    uint32_t sType;
    const void* pNext;
    VkFlags dependencyFlags;
    uint32_t memoryBarrierCount;
    const VkMemoryBarrier2* pMemoryBarriers;
    uint32_t bufferMemoryBarrierCount;
    const void* pBufferMemoryBarriers;
    uint32_t imageMemoryBarrierCount;
    const void* pImageMemoryBarriers;
} VkDependencyInfo;

typedef struct VkStridedDeviceAddressRegionKHR {
    VkDeviceAddress deviceAddress;
    VkDeviceSize stride;
    VkDeviceSize size;
} VkStridedDeviceAddressRegionKHR;

/* Function pointer typedefs */
typedef VkResult (*PFN_vkCreateInstance)(const VkInstanceCreateInfo*, const VkAllocationCallbacks*, VkInstance*);
typedef void     (*PFN_vkDestroyInstance)(VkInstance, const VkAllocationCallbacks*);
typedef VkResult (*PFN_vkCreateDevice)(VkPhysicalDevice, const VkDeviceCreateInfo*, const VkAllocationCallbacks*, VkDevice*);
typedef void     (*PFN_vkDestroyDevice)(VkDevice, const VkAllocationCallbacks*);
typedef void     (*PFN_vkGetPhysicalDeviceProperties2)(VkPhysicalDevice, void*);
typedef VkResult (*PFN_vkCreateComputePipelines)(VkDevice, uint64_t, uint32_t, const VkComputePipelineCreateInfo*, const VkAllocationCallbacks*, uint64_t*);

typedef void (*PFN_vkCmdPipelineBarrier)(VkCommandBuffer, VkFlags, VkFlags, VkFlags, uint32_t, const void*, uint32_t, const void*, uint32_t, const void*);
typedef void (*PFN_vkCmdPipelineBarrier2)(VkCommandBuffer, const VkDependencyInfo*);
typedef void (*PFN_vkCmdDispatch)(VkCommandBuffer, uint32_t, uint32_t, uint32_t);
typedef void (*PFN_vkCmdDispatchIndirect)(VkCommandBuffer, uint64_t, VkDeviceSize);
typedef void (*PFN_vkCmdDispatchBase)(VkCommandBuffer, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
typedef void (*PFN_vkCmdTraceRaysKHR)(VkCommandBuffer, const VkStridedDeviceAddressRegionKHR*, const VkStridedDeviceAddressRegionKHR*, const VkStridedDeviceAddressRegionKHR*, const VkStridedDeviceAddressRegionKHR*, uint32_t, uint32_t, uint32_t);
typedef void (*PFN_vkCmdTraceRaysIndirectKHR)(VkCommandBuffer, const VkStridedDeviceAddressRegionKHR*, const VkStridedDeviceAddressRegionKHR*, const VkStridedDeviceAddressRegionKHR*, const VkStridedDeviceAddressRegionKHR*, VkDeviceAddress);
typedef void (*PFN_vkCmdTraceRaysIndirect2KHR)(VkCommandBuffer, VkDeviceAddress);
typedef void (*PFN_vkCmdBuildAccelerationStructuresKHR)(VkCommandBuffer, uint32_t, const void*, const void* const*);
typedef void (*PFN_vkCmdBuildAccelerationStructuresIndirectKHR)(VkCommandBuffer, uint32_t, const void*, const VkDeviceAddress*, const uint32_t*, const uint32_t* const*);
typedef void (*PFN_vkCmdExecuteGeneratedCommandsEXT)(VkCommandBuffer, VkBool32, const void*);
typedef void (*PFN_vkCmdEndRenderPass)(VkCommandBuffer);
typedef void (*PFN_vkCmdEndRenderPass2)(VkCommandBuffer, const void*);
typedef void (*PFN_vkCmdEndRendering)(VkCommandBuffer);
typedef void (*PFN_vkCmdCopyImage)(VkCommandBuffer, uint64_t, uint32_t, uint64_t, uint32_t, uint32_t, const void*);
typedef void (*PFN_vkCmdCopyImage2)(VkCommandBuffer, const void*);
typedef void (*PFN_vkCmdBlitImage)(VkCommandBuffer, uint64_t, uint32_t, uint64_t, uint32_t, uint32_t, const void*, uint32_t);
typedef void (*PFN_vkCmdBlitImage2)(VkCommandBuffer, const void*);
typedef void (*PFN_vkCmdResolveImage)(VkCommandBuffer, uint64_t, uint32_t, uint64_t, uint32_t, uint32_t, const void*);
typedef void (*PFN_vkCmdResolveImage2)(VkCommandBuffer, const void*);
typedef void (*PFN_vkCmdClearColorImage)(VkCommandBuffer, uint64_t, uint32_t, const void*, uint32_t, const void*);

/* Sync flags controlled by RT_SYNC_MODE env var:
 *   rt          : post-sync TraceRays + BuildAS
 *   compute     : post-sync Dispatch/Indirect/Base + TraceRays + BuildAS + DGC
 *   xfer        : pre/post sync CopyImage / BlitImage / ResolveImage / ClearColorImage
 *   rp          : post-sync EndRenderPass + EndRendering
 *   pre         : also emit pre-barrier before compute/rt/bvh/xfer
 *   mem         : add MEMORY_WRITE -> MEMORY_READ|WRITE access masks
 */
enum {
    SYNC_RT         = 1 << 0,
    SYNC_BVH        = 1 << 1,
    SYNC_DISPATCH   = 1 << 2,
    SYNC_DGC        = 1 << 3,
    SYNC_RENDERPASS = 1 << 4,
    SYNC_PRE        = 1 << 5,
    SYNC_MEM        = 1 << 6,
    SYNC_STATS      = 1 << 7,
    SYNC_XFER       = 1 << 8,
    SYNC_WAVE32     = 1 << 9,
};

static uint32_t g_sync_flags = SYNC_RT | SYNC_BVH;
static int g_cfg_init = 0;

static void init_config(void) {
    if (g_cfg_init) return;
    g_cfg_init = 1;
    const char* env = getenv("RT_SYNC_MODE");
    if (!env || !*env) {
        g_sync_flags = SYNC_RT | SYNC_BVH | SYNC_STATS;
        return;
    }
    g_sync_flags = 0;
    if (strstr(env, "rt"))         g_sync_flags |= SYNC_RT | SYNC_BVH;
    if (strstr(env, "bvh"))        g_sync_flags |= SYNC_BVH;
    if (strstr(env, "dispatch"))   g_sync_flags |= SYNC_DISPATCH;
    if (strstr(env, "compute"))    g_sync_flags |= SYNC_RT | SYNC_BVH | SYNC_DISPATCH | SYNC_DGC;
    if (strstr(env, "dgc"))        g_sync_flags |= SYNC_DGC;
    if (strstr(env, "rp"))         g_sync_flags |= SYNC_RENDERPASS;
    if (strstr(env, "pre"))        g_sync_flags |= SYNC_PRE;
    if (strstr(env, "mem"))        g_sync_flags |= SYNC_MEM;
    if (strstr(env, "stats"))      g_sync_flags |= SYNC_STATS;
    if (strstr(env, "xfer"))       g_sync_flags |= SYNC_XFER;
    if (strstr(env, "wave32"))     g_sync_flags |= SYNC_WAVE32;
    if (g_sync_flags & SYNC_STATS) {
        FILE* f = fopen("/tmp/vk_rt_sync_stats.log", "a");
        if (f) {
            fprintf(f, "[init] RT_SYNC_MODE='%s' flags=0x%x\n", env, g_sync_flags);
            fclose(f);
        }
    }
}

typedef struct InstanceEntry {
    void* key;
    VkInstance handle;
    PFN_vkGetInstanceProcAddr gipa;
    PFN_vkDestroyInstance DestroyInstance;
    PFN_vkCreateDevice CreateDevice;
    PFN_vkGetPhysicalDeviceProperties2 GetPhysicalDeviceProperties2;
    PFN_vkGetPhysicalDeviceProperties2 GetPhysicalDeviceProperties2KHR;
} InstanceEntry;

typedef struct DeviceEntry {
    void* key;
    PFN_vkGetDeviceProcAddr gdpa;
    PFN_vkDestroyDevice DestroyDevice;
    PFN_vkCreateComputePipelines CreateComputePipelines;
    PFN_vkCmdPipelineBarrier CmdPipelineBarrier;
    PFN_vkCmdPipelineBarrier2 CmdPipelineBarrier2;
    PFN_vkCmdDispatch CmdDispatch;
    PFN_vkCmdDispatchIndirect CmdDispatchIndirect;
    PFN_vkCmdDispatchBase CmdDispatchBase;
    PFN_vkCmdTraceRaysKHR CmdTraceRaysKHR;
    PFN_vkCmdTraceRaysIndirectKHR CmdTraceRaysIndirectKHR;
    PFN_vkCmdTraceRaysIndirect2KHR CmdTraceRaysIndirect2KHR;
    PFN_vkCmdBuildAccelerationStructuresKHR CmdBuildAccelerationStructuresKHR;
    PFN_vkCmdBuildAccelerationStructuresIndirectKHR CmdBuildAccelerationStructuresIndirectKHR;
    PFN_vkCmdExecuteGeneratedCommandsEXT CmdExecuteGeneratedCommandsEXT;
    PFN_vkCmdEndRenderPass CmdEndRenderPass;
    PFN_vkCmdEndRenderPass2 CmdEndRenderPass2;
    PFN_vkCmdEndRenderPass2 CmdEndRenderPass2KHR;
    PFN_vkCmdEndRendering CmdEndRendering;
    PFN_vkCmdEndRendering CmdEndRenderingKHR;
    PFN_vkCmdCopyImage CmdCopyImage;
    PFN_vkCmdCopyImage2 CmdCopyImage2;
    PFN_vkCmdCopyImage2 CmdCopyImage2KHR;
    PFN_vkCmdBlitImage CmdBlitImage;
    PFN_vkCmdBlitImage2 CmdBlitImage2;
    PFN_vkCmdBlitImage2 CmdBlitImage2KHR;
    PFN_vkCmdResolveImage CmdResolveImage;
    PFN_vkCmdResolveImage2 CmdResolveImage2;
    PFN_vkCmdResolveImage2 CmdResolveImage2KHR;
    PFN_vkCmdClearColorImage CmdClearColorImage;
} DeviceEntry;

#define MAX_ENTRIES 64
static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static InstanceEntry g_instances[MAX_ENTRIES];
static DeviceEntry   g_devices[MAX_ENTRIES];

static volatile uint64_t g_cnt_dispatch = 0;
static volatile uint64_t g_cnt_dispatch_ind = 0;
static volatile uint64_t g_cnt_trace = 0;
static volatile uint64_t g_cnt_trace_ind = 0;
static volatile uint64_t g_cnt_bvh = 0;
static volatile uint64_t g_cnt_dgc = 0;
static volatile uint64_t g_cnt_rp = 0;
static volatile uint64_t g_cnt_barriers = 0;
static volatile uint64_t g_cnt_wave32_stripped = 0;

static inline void* dispatch_key(void* obj) {
    return *(void**)obj;
}

static InstanceEntry* find_instance(void* obj) {
    void* k = dispatch_key(obj);
    pthread_mutex_lock(&g_lock);
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (g_instances[i].key == k) {
            pthread_mutex_unlock(&g_lock);
            return &g_instances[i];
        }
    }
    pthread_mutex_unlock(&g_lock);
    return NULL;
}

static DeviceEntry* find_device(void* obj) {
    void* k = dispatch_key(obj);
    /* Fast lock-free scan (slots rarely recycled, small table) */
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (g_devices[i].key == k) return &g_devices[i];
    }
    return NULL;
}

static void maybe_log_stats(void) {
    if (!(g_sync_flags & SYNC_STATS)) return;
    uint64_t b = __atomic_load_n(&g_cnt_barriers, __ATOMIC_RELAXED);
    if (b > 0 && (b % 50000 == 0 || b == 1000)) {
        FILE* f = fopen("/tmp/vk_rt_sync_stats.log", "a");
        if (f) {
            fprintf(f, "flags=0x%x barriers=%lu dispatch=%lu dispatch_ind=%lu trace=%lu trace_ind=%lu bvh=%lu dgc=%lu rp=%lu\n",
                    g_sync_flags,
                    (unsigned long)b,
                    (unsigned long)g_cnt_dispatch,
                    (unsigned long)g_cnt_dispatch_ind,
                    (unsigned long)g_cnt_trace,
                    (unsigned long)g_cnt_trace_ind,
                    (unsigned long)g_cnt_bvh,
                    (unsigned long)g_cnt_dgc,
                    (unsigned long)g_cnt_rp);
            fclose(f);
        }
    }
}

static inline void emit_sync(DeviceEntry* dev, VkCommandBuffer cmd, VkFlags64 srcStage, VkFlags64 dstStage) {
    if (dev->CmdPipelineBarrier2) {
        VkMemoryBarrier2 mb;
        memset(&mb, 0, sizeof(mb));
        mb.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2;
        mb.srcStageMask = srcStage;
        mb.dstStageMask = dstStage;
        if (g_sync_flags & SYNC_MEM) {
            mb.srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT;
            mb.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
        }
        VkDependencyInfo dep;
        memset(&dep, 0, sizeof(dep));
        dep.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
        dep.memoryBarrierCount = 1;
        dep.pMemoryBarriers = &mb;
        dev->CmdPipelineBarrier2(cmd, &dep);
    } else if (dev->CmdPipelineBarrier) {
        /* Fallback to legacy barrier with ALL_COMMANDS */
        dev->CmdPipelineBarrier(cmd, 0x00010000U, 0x00010000U, 0, 0, NULL, 0, NULL, 0, NULL);
    }
    __atomic_add_fetch(&g_cnt_barriers, 1, __ATOMIC_RELAXED);
    maybe_log_stats();
}

static void hook_CmdDispatch(VkCommandBuffer cmd, uint32_t x, uint32_t y, uint32_t z) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_dispatch, 1, __ATOMIC_RELAXED);
    if ((g_sync_flags & (SYNC_DISPATCH | SYNC_PRE)) == (SYNC_DISPATCH | SYNC_PRE)) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    }
    dev->CmdDispatch(cmd, x, y, z);
    if (g_sync_flags & SYNC_DISPATCH) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdDispatchIndirect(VkCommandBuffer cmd, uint64_t buf, VkDeviceSize off) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_dispatch_ind, 1, __ATOMIC_RELAXED);
    if ((g_sync_flags & (SYNC_DISPATCH | SYNC_PRE)) == (SYNC_DISPATCH | SYNC_PRE)) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    }
    dev->CmdDispatchIndirect(cmd, buf, off);
    if (g_sync_flags & SYNC_DISPATCH) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdDispatchBase(VkCommandBuffer cmd, uint32_t bx, uint32_t by, uint32_t bz, uint32_t x, uint32_t y, uint32_t z) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_dispatch, 1, __ATOMIC_RELAXED);
    if ((g_sync_flags & (SYNC_DISPATCH | SYNC_PRE)) == (SYNC_DISPATCH | SYNC_PRE)) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    }
    dev->CmdDispatchBase(cmd, bx, by, bz, x, y, z);
    if (g_sync_flags & SYNC_DISPATCH) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdTraceRaysKHR(VkCommandBuffer cmd,
    const VkStridedDeviceAddressRegionKHR* rgen,
    const VkStridedDeviceAddressRegionKHR* miss,
    const VkStridedDeviceAddressRegionKHR* hit,
    const VkStridedDeviceAddressRegionKHR* call,
    uint32_t w, uint32_t h, uint32_t d) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_trace, 1, __ATOMIC_RELAXED);
    if ((g_sync_flags & (SYNC_RT | SYNC_PRE)) == (SYNC_RT | SYNC_PRE)) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    }
    dev->CmdTraceRaysKHR(cmd, rgen, miss, hit, call, w, h, d);
    if (g_sync_flags & SYNC_RT) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdTraceRaysIndirectKHR(VkCommandBuffer cmd,
    const VkStridedDeviceAddressRegionKHR* rgen,
    const VkStridedDeviceAddressRegionKHR* miss,
    const VkStridedDeviceAddressRegionKHR* hit,
    const VkStridedDeviceAddressRegionKHR* call,
    VkDeviceAddress addr) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_trace_ind, 1, __ATOMIC_RELAXED);
    if ((g_sync_flags & (SYNC_RT | SYNC_PRE)) == (SYNC_RT | SYNC_PRE)) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    }
    dev->CmdTraceRaysIndirectKHR(cmd, rgen, miss, hit, call, addr);
    if (g_sync_flags & SYNC_RT) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdTraceRaysIndirect2KHR(VkCommandBuffer cmd, VkDeviceAddress addr) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_trace_ind, 1, __ATOMIC_RELAXED);
    if ((g_sync_flags & (SYNC_RT | SYNC_PRE)) == (SYNC_RT | SYNC_PRE)) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    }
    dev->CmdTraceRaysIndirect2KHR(cmd, addr);
    if (g_sync_flags & SYNC_RT) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_RAY_TRACING_SHADER_BIT_KHR | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdBuildAccelerationStructuresKHR(VkCommandBuffer cmd, uint32_t infoCount, const void* pInfos, const void* const* ppBuildRangeInfos) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_bvh, 1, __ATOMIC_RELAXED);
    if ((g_sync_flags & (SYNC_BVH | SYNC_PRE)) == (SYNC_BVH | SYNC_PRE)) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    }
    dev->CmdBuildAccelerationStructuresKHR(cmd, infoCount, pInfos, ppBuildRangeInfos);
    if (g_sync_flags & SYNC_BVH) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdBuildAccelerationStructuresIndirectKHR(VkCommandBuffer cmd, uint32_t infoCount, const void* pInfos, const VkDeviceAddress* pIndirectDeviceAddresses, const uint32_t* pIndirectStrides, const uint32_t* const* ppMaxPrimitiveCounts) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_bvh, 1, __ATOMIC_RELAXED);
    if ((g_sync_flags & (SYNC_BVH | SYNC_PRE)) == (SYNC_BVH | SYNC_PRE)) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT);
    }
    dev->CmdBuildAccelerationStructuresIndirectKHR(cmd, infoCount, pInfos, pIndirectDeviceAddresses, pIndirectStrides, ppMaxPrimitiveCounts);
    if (g_sync_flags & SYNC_BVH) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdExecuteGeneratedCommandsEXT(VkCommandBuffer cmd, VkBool32 isPreprocessed, const void* pInfo) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_dgc, 1, __ATOMIC_RELAXED);
    dev->CmdExecuteGeneratedCommandsEXT(cmd, isPreprocessed, pInfo);
    /* Note: DGC can be inside a renderpass for graphics, so only sync if explicitly enabled outside RP?
       To stay 100% spec-safe, skip barrier inside DGC unless we know it's compute. We still count it! */
}

static void hook_CmdEndRenderPass(VkCommandBuffer cmd) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_rp, 1, __ATOMIC_RELAXED);
    dev->CmdEndRenderPass(cmd);
    if (g_sync_flags & SYNC_RENDERPASS) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdEndRenderPass2(VkCommandBuffer cmd, const void* pEndInfo) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_rp, 1, __ATOMIC_RELAXED);
    dev->CmdEndRenderPass2(cmd, pEndInfo);
    if (g_sync_flags & SYNC_RENDERPASS) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdEndRenderPass2KHR(VkCommandBuffer cmd, const void* pEndInfo) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_rp, 1, __ATOMIC_RELAXED);
    dev->CmdEndRenderPass2KHR(cmd, pEndInfo);
    if (g_sync_flags & SYNC_RENDERPASS) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdEndRendering(VkCommandBuffer cmd) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_rp, 1, __ATOMIC_RELAXED);
    dev->CmdEndRendering(cmd);
    if (g_sync_flags & SYNC_RENDERPASS) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdEndRenderingKHR(VkCommandBuffer cmd) {
    DeviceEntry* dev = find_device(cmd);
    __atomic_add_fetch(&g_cnt_rp, 1, __ATOMIC_RELAXED);
    dev->CmdEndRenderingKHR(cmd);
    if (g_sync_flags & SYNC_RENDERPASS) {
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
    }
}

static void hook_CmdCopyImage(VkCommandBuffer cmd, uint64_t src, uint32_t sl, uint64_t dst, uint32_t dl, uint32_t rc, const void* r) {
    DeviceEntry* dev = find_device(cmd);
    if ((g_sync_flags & (SYNC_XFER | SYNC_PRE)) == (SYNC_XFER | SYNC_PRE))
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT);
    dev->CmdCopyImage(cmd, src, sl, dst, dl, rc, r);
    if (g_sync_flags & SYNC_XFER)
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
}

static void hook_CmdCopyImage2(VkCommandBuffer cmd, const void* info) {
    DeviceEntry* dev = find_device(cmd);
    if ((g_sync_flags & (SYNC_XFER | SYNC_PRE)) == (SYNC_XFER | SYNC_PRE))
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT);
    dev->CmdCopyImage2(cmd, info);
    if (g_sync_flags & SYNC_XFER)
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
}

static void hook_CmdCopyImage2KHR(VkCommandBuffer cmd, const void* info) {
    DeviceEntry* dev = find_device(cmd);
    if ((g_sync_flags & (SYNC_XFER | SYNC_PRE)) == (SYNC_XFER | SYNC_PRE))
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT);
    dev->CmdCopyImage2KHR(cmd, info);
    if (g_sync_flags & SYNC_XFER)
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
}

static void hook_CmdBlitImage(VkCommandBuffer cmd, uint64_t src, uint32_t sl, uint64_t dst, uint32_t dl, uint32_t rc, const void* r, uint32_t flt) {
    DeviceEntry* dev = find_device(cmd);
    if ((g_sync_flags & (SYNC_XFER | SYNC_PRE)) == (SYNC_XFER | SYNC_PRE))
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT);
    dev->CmdBlitImage(cmd, src, sl, dst, dl, rc, r, flt);
    if (g_sync_flags & SYNC_XFER)
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
}

static void hook_CmdBlitImage2(VkCommandBuffer cmd, const void* info) {
    DeviceEntry* dev = find_device(cmd);
    if ((g_sync_flags & (SYNC_XFER | SYNC_PRE)) == (SYNC_XFER | SYNC_PRE))
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT);
    dev->CmdBlitImage2(cmd, info);
    if (g_sync_flags & SYNC_XFER)
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
}

static void hook_CmdBlitImage2KHR(VkCommandBuffer cmd, const void* info) {
    DeviceEntry* dev = find_device(cmd);
    if ((g_sync_flags & (SYNC_XFER | SYNC_PRE)) == (SYNC_XFER | SYNC_PRE))
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT);
    dev->CmdBlitImage2KHR(cmd, info);
    if (g_sync_flags & SYNC_XFER)
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
}

static void hook_CmdResolveImage(VkCommandBuffer cmd, uint64_t src, uint32_t sl, uint64_t dst, uint32_t dl, uint32_t rc, const void* r) {
    DeviceEntry* dev = find_device(cmd);
    if ((g_sync_flags & (SYNC_XFER | SYNC_PRE)) == (SYNC_XFER | SYNC_PRE))
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT);
    dev->CmdResolveImage(cmd, src, sl, dst, dl, rc, r);
    if (g_sync_flags & SYNC_XFER)
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
}

static void hook_CmdResolveImage2(VkCommandBuffer cmd, const void* info) {
    DeviceEntry* dev = find_device(cmd);
    if ((g_sync_flags & (SYNC_XFER | SYNC_PRE)) == (SYNC_XFER | SYNC_PRE))
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT);
    dev->CmdResolveImage2(cmd, info);
    if (g_sync_flags & SYNC_XFER)
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
}

static void hook_CmdResolveImage2KHR(VkCommandBuffer cmd, const void* info) {
    DeviceEntry* dev = find_device(cmd);
    if ((g_sync_flags & (SYNC_XFER | SYNC_PRE)) == (SYNC_XFER | SYNC_PRE))
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT);
    dev->CmdResolveImage2KHR(cmd, info);
    if (g_sync_flags & SYNC_XFER)
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
}

static void hook_CmdClearColorImage(VkCommandBuffer cmd, uint64_t img, uint32_t layout, const void* color, uint32_t rc, const void* r) {
    DeviceEntry* dev = find_device(cmd);
    if ((g_sync_flags & (SYNC_XFER | SYNC_PRE)) == (SYNC_XFER | SYNC_PRE))
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT);
    dev->CmdClearColorImage(cmd, img, layout, color, rc, r);
    if (g_sync_flags & SYNC_XFER)
        emit_sync(dev, cmd, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
}

static void patch_subgroup_props(void* pProperties) {
    if (!(g_sync_flags & SYNC_WAVE32) || !pProperties) return;
    VkBaseOutStructure* node = (VkBaseOutStructure*)pProperties;
    while (node) {
        if (node->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_PROPERTIES ||
            node->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_SIZE_CONTROL_PROPERTIES) {
            VkPhysicalDeviceSubgroupSizeControlProperties* sp =
                (VkPhysicalDeviceSubgroupSizeControlProperties*)node;
            if (sp->minSubgroupSize == 64 && sp->maxSubgroupSize == 64) {
                sp->minSubgroupSize = 32;
                sp->requiredSubgroupSizeStages |= VK_SHADER_STAGE_COMPUTE_BIT;
            }
        }
        node = node->pNext;
    }
}

static void hook_GetPhysicalDeviceProperties2(VkPhysicalDevice gpu, void* pProperties) {
    InstanceEntry* inst = find_instance(gpu);
    if (inst && inst->GetPhysicalDeviceProperties2) {
        inst->GetPhysicalDeviceProperties2(gpu, pProperties);
        patch_subgroup_props(pProperties);
    }
}

static void hook_GetPhysicalDeviceProperties2KHR(VkPhysicalDevice gpu, void* pProperties) {
    InstanceEntry* inst = find_instance(gpu);
    if (inst && inst->GetPhysicalDeviceProperties2KHR) {
        inst->GetPhysicalDeviceProperties2KHR(gpu, pProperties);
        patch_subgroup_props(pProperties);
    }
}

typedef struct SavedLink {
    VkBaseOutStructure* prev;
    VkBaseOutStructure* removed;
} SavedLink;

static VkResult hook_CreateComputePipelines(
    VkDevice device, uint64_t pipelineCache, uint32_t createInfoCount,
    const VkComputePipelineCreateInfo* pCreateInfos,
    const VkAllocationCallbacks* pAllocator, uint64_t* pPipelines) {
    DeviceEntry* dev = find_device(device);
    if (!(g_sync_flags & SYNC_WAVE32) || !pCreateInfos || createInfoCount == 0) {
        return dev->CreateComputePipelines(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
    }

    int any_patched = 0;
    for (uint32_t i = 0; i < createInfoCount; i++) {
        const VkBaseInStructure* cur = (const VkBaseInStructure*)pCreateInfos[i].stage.pNext;
        while (cur) {
            if (cur->sType == VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_REQUIRED_SUBGROUP_SIZE_CREATE_INFO) {
                const VkPipelineShaderStageRequiredSubgroupSizeCreateInfo* req =
                    (const VkPipelineShaderStageRequiredSubgroupSizeCreateInfo*)cur;
                if (req->requiredSubgroupSize < 64) {
                    any_patched = 1;
                    break;
                }
            }
            cur = cur->pNext;
        }
        if (any_patched) break;
    }

    if (!any_patched) {
        return dev->CreateComputePipelines(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
    }

    VkComputePipelineCreateInfo* copy = (VkComputePipelineCreateInfo*)malloc(sizeof(VkComputePipelineCreateInfo) * createInfoCount);
    SavedLink* saved = (SavedLink*)calloc(createInfoCount, sizeof(SavedLink));
    if (!copy || !saved) {
        free(copy);
        free(saved);
        return dev->CreateComputePipelines(device, pipelineCache, createInfoCount, pCreateInfos, pAllocator, pPipelines);
    }
    memcpy(copy, pCreateInfos, sizeof(VkComputePipelineCreateInfo) * createInfoCount);

    uint32_t n_saved = 0;
    for (uint32_t i = 0; i < createInfoCount; i++) {
        VkBaseOutStructure* prev = NULL;
        VkBaseOutStructure* cur = (VkBaseOutStructure*)copy[i].stage.pNext;
        while (cur) {
            if (cur->sType == VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_REQUIRED_SUBGROUP_SIZE_CREATE_INFO) {
                VkPipelineShaderStageRequiredSubgroupSizeCreateInfo* req =
                    (VkPipelineShaderStageRequiredSubgroupSizeCreateInfo*)cur;
                if (req->requiredSubgroupSize < 64) {
                    if (prev == NULL) {
                        copy[i].stage.pNext = cur->pNext;
                    } else {
                        saved[n_saved].prev = prev;
                        saved[n_saved].removed = cur;
                        n_saved++;
                        prev->pNext = cur->pNext;
                    }
                    copy[i].stage.flags &= ~(VK_PIPELINE_SHADER_STAGE_CREATE_REQUIRE_FULL_SUBGROUPS_BIT |
                                             VK_PIPELINE_SHADER_STAGE_CREATE_ALLOW_VARYING_SUBGROUP_SIZE_BIT);
                    uint64_t cnt = __atomic_add_fetch(&g_cnt_wave32_stripped, 1, __ATOMIC_RELAXED);
                    if (g_sync_flags & SYNC_STATS) {
                        FILE* f = fopen("/tmp/vk_rt_sync_stats.log", "a");
                        if (f) {
                            fprintf(f, "[wave32] relaxed requiredSubgroupSize=%u -> native wave64 (total=%lu)\n",
                                    req->requiredSubgroupSize, (unsigned long)cnt);
                            fclose(f);
                        }
                    }
                    break;
                }
            }
            prev = cur;
            cur = cur->pNext;
        }
    }

    VkResult res = dev->CreateComputePipelines(device, pipelineCache, createInfoCount, copy, pAllocator, pPipelines);

    for (uint32_t j = n_saved; j > 0; j--) {
        saved[j - 1].prev->pNext = saved[j - 1].removed;
    }
    free(saved);
    free(copy);
    return res;
}

static VkResult hook_CreateInstance(const VkInstanceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkInstance* pInstance) {
    init_config();
    VkLayerInstanceCreateInfo* chain = (VkLayerInstanceCreateInfo*)pCreateInfo->pNext;
    while (chain && !(chain->sType == VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO && chain->function == VK_LAYER_LINK_INFO)) {
        chain = (VkLayerInstanceCreateInfo*)chain->pNext;
    }
    if (!chain || !chain->u.pLayerInfo) return -3; /* VK_ERROR_INITIALIZATION_FAILED */

    PFN_vkGetInstanceProcAddr gipa = chain->u.pLayerInfo->pfnNextGetInstanceProcAddr;
    chain->u.pLayerInfo = chain->u.pLayerInfo->pNext;

    PFN_vkCreateInstance nextCreate = (PFN_vkCreateInstance)gipa(NULL, "vkCreateInstance");
    if (!nextCreate) return -3;

    VkResult res = nextCreate(pCreateInfo, pAllocator, pInstance);
    if (res != VK_SUCCESS) return res;

    pthread_mutex_lock(&g_lock);
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (g_instances[i].key == NULL) {
            g_instances[i].key = dispatch_key(*pInstance);
            g_instances[i].handle = *pInstance;
            g_instances[i].gipa = gipa;
            g_instances[i].DestroyInstance = (PFN_vkDestroyInstance)gipa(*pInstance, "vkDestroyInstance");
            g_instances[i].CreateDevice = (PFN_vkCreateDevice)gipa(*pInstance, "vkCreateDevice");
            g_instances[i].GetPhysicalDeviceProperties2 = (PFN_vkGetPhysicalDeviceProperties2)gipa(*pInstance, "vkGetPhysicalDeviceProperties2");
            g_instances[i].GetPhysicalDeviceProperties2KHR = (PFN_vkGetPhysicalDeviceProperties2)gipa(*pInstance, "vkGetPhysicalDeviceProperties2KHR");
            break;
        }
    }
    pthread_mutex_unlock(&g_lock);
    return VK_SUCCESS;
}

static void hook_DestroyInstance(VkInstance instance, const VkAllocationCallbacks* pAllocator) {
    if (!instance) return;
    void* k = dispatch_key(instance);
    PFN_vkDestroyInstance nextDestroy = NULL;
    pthread_mutex_lock(&g_lock);
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (g_instances[i].key == k) {
            nextDestroy = g_instances[i].DestroyInstance;
            memset(&g_instances[i], 0, sizeof(g_instances[i]));
            break;
        }
    }
    pthread_mutex_unlock(&g_lock);
    if (nextDestroy) nextDestroy(instance, pAllocator);
}

static VkResult hook_CreateDevice(VkPhysicalDevice gpu, const VkDeviceCreateInfo* pCreateInfo, const VkAllocationCallbacks* pAllocator, VkDevice* pDevice) {
    VkLayerDeviceCreateInfo* chain = (VkLayerDeviceCreateInfo*)pCreateInfo->pNext;
    while (chain && !(chain->sType == VK_STRUCTURE_TYPE_LOADER_DEVICE_CREATE_INFO && chain->function == VK_LAYER_LINK_INFO)) {
        chain = (VkLayerDeviceCreateInfo*)chain->pNext;
    }
    if (!chain || !chain->u.pLayerInfo) return -3;

    PFN_vkGetInstanceProcAddr gipa = chain->u.pLayerInfo->pfnNextGetInstanceProcAddr;
    PFN_vkGetDeviceProcAddr gdpa = chain->u.pLayerInfo->pfnNextGetDeviceProcAddr;
    chain->u.pLayerInfo = chain->u.pLayerInfo->pNext;

    InstanceEntry* inst = find_instance(gpu);
    PFN_vkCreateDevice nextCreate = inst ? (PFN_vkCreateDevice)gipa(inst->handle, "vkCreateDevice") : NULL;
    if (!nextCreate && inst) nextCreate = inst->CreateDevice;
    if (!nextCreate) return -3;

    VkResult res = nextCreate(gpu, pCreateInfo, pAllocator, pDevice);
    if (res != VK_SUCCESS) return res;

    VkDevice d = *pDevice;
    pthread_mutex_lock(&g_lock);
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (g_devices[i].key == NULL) {
            DeviceEntry* e = &g_devices[i];
            e->gdpa = gdpa;
            e->DestroyDevice = (PFN_vkDestroyDevice)gdpa(d, "vkDestroyDevice");
            e->CreateComputePipelines = (PFN_vkCreateComputePipelines)gdpa(d, "vkCreateComputePipelines");
            e->CmdPipelineBarrier = (PFN_vkCmdPipelineBarrier)gdpa(d, "vkCmdPipelineBarrier");
            e->CmdPipelineBarrier2 = (PFN_vkCmdPipelineBarrier2)gdpa(d, "vkCmdPipelineBarrier2");
            if (!e->CmdPipelineBarrier2)
                e->CmdPipelineBarrier2 = (PFN_vkCmdPipelineBarrier2)gdpa(d, "vkCmdPipelineBarrier2KHR");
            e->CmdDispatch = (PFN_vkCmdDispatch)gdpa(d, "vkCmdDispatch");
            e->CmdDispatchIndirect = (PFN_vkCmdDispatchIndirect)gdpa(d, "vkCmdDispatchIndirect");
            e->CmdDispatchBase = (PFN_vkCmdDispatchBase)gdpa(d, "vkCmdDispatchBase");
            e->CmdTraceRaysKHR = (PFN_vkCmdTraceRaysKHR)gdpa(d, "vkCmdTraceRaysKHR");
            e->CmdTraceRaysIndirectKHR = (PFN_vkCmdTraceRaysIndirectKHR)gdpa(d, "vkCmdTraceRaysIndirectKHR");
            e->CmdTraceRaysIndirect2KHR = (PFN_vkCmdTraceRaysIndirect2KHR)gdpa(d, "vkCmdTraceRaysIndirect2KHR");
            e->CmdBuildAccelerationStructuresKHR = (PFN_vkCmdBuildAccelerationStructuresKHR)gdpa(d, "vkCmdBuildAccelerationStructuresKHR");
            e->CmdBuildAccelerationStructuresIndirectKHR = (PFN_vkCmdBuildAccelerationStructuresIndirectKHR)gdpa(d, "vkCmdBuildAccelerationStructuresIndirectKHR");
            e->CmdExecuteGeneratedCommandsEXT = (PFN_vkCmdExecuteGeneratedCommandsEXT)gdpa(d, "vkCmdExecuteGeneratedCommandsEXT");
            e->CmdEndRenderPass = (PFN_vkCmdEndRenderPass)gdpa(d, "vkCmdEndRenderPass");
            e->CmdEndRenderPass2 = (PFN_vkCmdEndRenderPass2)gdpa(d, "vkCmdEndRenderPass2");
            e->CmdEndRenderPass2KHR = (PFN_vkCmdEndRenderPass2)gdpa(d, "vkCmdEndRenderPass2KHR");
            e->CmdEndRendering = (PFN_vkCmdEndRendering)gdpa(d, "vkCmdEndRendering");
            e->CmdEndRenderingKHR = (PFN_vkCmdEndRendering)gdpa(d, "vkCmdEndRenderingKHR");
            e->CmdCopyImage = (PFN_vkCmdCopyImage)gdpa(d, "vkCmdCopyImage");
            e->CmdCopyImage2 = (PFN_vkCmdCopyImage2)gdpa(d, "vkCmdCopyImage2");
            e->CmdCopyImage2KHR = (PFN_vkCmdCopyImage2)gdpa(d, "vkCmdCopyImage2KHR");
            e->CmdBlitImage = (PFN_vkCmdBlitImage)gdpa(d, "vkCmdBlitImage");
            e->CmdBlitImage2 = (PFN_vkCmdBlitImage2)gdpa(d, "vkCmdBlitImage2");
            e->CmdBlitImage2KHR = (PFN_vkCmdBlitImage2)gdpa(d, "vkCmdBlitImage2KHR");
            e->CmdResolveImage = (PFN_vkCmdResolveImage)gdpa(d, "vkCmdResolveImage");
            e->CmdResolveImage2 = (PFN_vkCmdResolveImage2)gdpa(d, "vkCmdResolveImage2");
            e->CmdResolveImage2KHR = (PFN_vkCmdResolveImage2)gdpa(d, "vkCmdResolveImage2KHR");
            e->CmdClearColorImage = (PFN_vkCmdClearColorImage)gdpa(d, "vkCmdClearColorImage");
            __atomic_store_n(&e->key, dispatch_key(d), __ATOMIC_RELEASE);
            break;
        }
    }
    pthread_mutex_unlock(&g_lock);
    return VK_SUCCESS;
}

static void hook_DestroyDevice(VkDevice device, const VkAllocationCallbacks* pAllocator) {
    if (!device) return;
    void* k = dispatch_key(device);
    PFN_vkDestroyDevice nextDestroy = NULL;
    pthread_mutex_lock(&g_lock);
    for (int i = 0; i < MAX_ENTRIES; i++) {
        if (g_devices[i].key == k) {
            nextDestroy = g_devices[i].DestroyDevice;
            __atomic_store_n(&g_devices[i].key, NULL, __ATOMIC_RELEASE);
            memset(&g_devices[i], 0, sizeof(g_devices[i]));
            break;
        }
    }
    pthread_mutex_unlock(&g_lock);
    if (nextDestroy) nextDestroy(device, pAllocator);
}

__attribute__((visibility("default")))
PFN_vkVoidFunction rt_sync_GetDeviceProcAddr(VkDevice device, const char* pName) {
    if (!pName) return NULL;
    if (strcmp(pName, "vkGetDeviceProcAddr") == 0) return (PFN_vkVoidFunction)rt_sync_GetDeviceProcAddr;
    if (strcmp(pName, "vkDestroyDevice") == 0)     return (PFN_vkVoidFunction)hook_DestroyDevice;

    DeviceEntry* dev = device ? find_device(device) : NULL;
    if (dev) {
        if (strcmp(pName, "vkCreateComputePipelines") == 0 && dev->CreateComputePipelines)
            return (PFN_vkVoidFunction)hook_CreateComputePipelines;
        if (strcmp(pName, "vkCmdDispatch") == 0 && dev->CmdDispatch)
            return (PFN_vkVoidFunction)hook_CmdDispatch;
        if (strcmp(pName, "vkCmdDispatchIndirect") == 0 && dev->CmdDispatchIndirect)
            return (PFN_vkVoidFunction)hook_CmdDispatchIndirect;
        if (strcmp(pName, "vkCmdDispatchBase") == 0 && dev->CmdDispatchBase)
            return (PFN_vkVoidFunction)hook_CmdDispatchBase;
        if (strcmp(pName, "vkCmdTraceRaysKHR") == 0 && dev->CmdTraceRaysKHR)
            return (PFN_vkVoidFunction)hook_CmdTraceRaysKHR;
        if (strcmp(pName, "vkCmdTraceRaysIndirectKHR") == 0 && dev->CmdTraceRaysIndirectKHR)
            return (PFN_vkVoidFunction)hook_CmdTraceRaysIndirectKHR;
        if (strcmp(pName, "vkCmdTraceRaysIndirect2KHR") == 0 && dev->CmdTraceRaysIndirect2KHR)
            return (PFN_vkVoidFunction)hook_CmdTraceRaysIndirect2KHR;
        if (strcmp(pName, "vkCmdBuildAccelerationStructuresKHR") == 0 && dev->CmdBuildAccelerationStructuresKHR)
            return (PFN_vkVoidFunction)hook_CmdBuildAccelerationStructuresKHR;
        if (strcmp(pName, "vkCmdBuildAccelerationStructuresIndirectKHR") == 0 && dev->CmdBuildAccelerationStructuresIndirectKHR)
            return (PFN_vkVoidFunction)hook_CmdBuildAccelerationStructuresIndirectKHR;
        if (strcmp(pName, "vkCmdExecuteGeneratedCommandsEXT") == 0 && dev->CmdExecuteGeneratedCommandsEXT)
            return (PFN_vkVoidFunction)hook_CmdExecuteGeneratedCommandsEXT;
        if (strcmp(pName, "vkCmdEndRenderPass") == 0 && dev->CmdEndRenderPass)
            return (PFN_vkVoidFunction)hook_CmdEndRenderPass;
        if (strcmp(pName, "vkCmdEndRenderPass2") == 0 && dev->CmdEndRenderPass2)
            return (PFN_vkVoidFunction)hook_CmdEndRenderPass2;
        if (strcmp(pName, "vkCmdEndRenderPass2KHR") == 0 && dev->CmdEndRenderPass2KHR)
            return (PFN_vkVoidFunction)hook_CmdEndRenderPass2KHR;
        if (strcmp(pName, "vkCmdEndRendering") == 0 && dev->CmdEndRendering)
            return (PFN_vkVoidFunction)hook_CmdEndRendering;
        if (strcmp(pName, "vkCmdEndRenderingKHR") == 0 && dev->CmdEndRenderingKHR)
            return (PFN_vkVoidFunction)hook_CmdEndRenderingKHR;
        if (strcmp(pName, "vkCmdCopyImage") == 0 && dev->CmdCopyImage)
            return (PFN_vkVoidFunction)hook_CmdCopyImage;
        if (strcmp(pName, "vkCmdCopyImage2") == 0 && dev->CmdCopyImage2)
            return (PFN_vkVoidFunction)hook_CmdCopyImage2;
        if (strcmp(pName, "vkCmdCopyImage2KHR") == 0 && dev->CmdCopyImage2KHR)
            return (PFN_vkVoidFunction)hook_CmdCopyImage2KHR;
        if (strcmp(pName, "vkCmdBlitImage") == 0 && dev->CmdBlitImage)
            return (PFN_vkVoidFunction)hook_CmdBlitImage;
        if (strcmp(pName, "vkCmdBlitImage2") == 0 && dev->CmdBlitImage2)
            return (PFN_vkVoidFunction)hook_CmdBlitImage2;
        if (strcmp(pName, "vkCmdBlitImage2KHR") == 0 && dev->CmdBlitImage2KHR)
            return (PFN_vkVoidFunction)hook_CmdBlitImage2KHR;
        if (strcmp(pName, "vkCmdResolveImage") == 0 && dev->CmdResolveImage)
            return (PFN_vkVoidFunction)hook_CmdResolveImage;
        if (strcmp(pName, "vkCmdResolveImage2") == 0 && dev->CmdResolveImage2)
            return (PFN_vkVoidFunction)hook_CmdResolveImage2;
        if (strcmp(pName, "vkCmdResolveImage2KHR") == 0 && dev->CmdResolveImage2KHR)
            return (PFN_vkVoidFunction)hook_CmdResolveImage2KHR;
        if (strcmp(pName, "vkCmdClearColorImage") == 0 && dev->CmdClearColorImage)
            return (PFN_vkVoidFunction)hook_CmdClearColorImage;
        return dev->gdpa(device, pName);
    }
    return NULL;
}

__attribute__((visibility("default")))
PFN_vkVoidFunction rt_sync_GetInstanceProcAddr(VkInstance instance, const char* pName) {
    if (!pName) return NULL;
    if (strcmp(pName, "vkGetInstanceProcAddr") == 0) return (PFN_vkVoidFunction)rt_sync_GetInstanceProcAddr;
    if (strcmp(pName, "vkGetDeviceProcAddr") == 0)   return (PFN_vkVoidFunction)rt_sync_GetDeviceProcAddr;
    if (strcmp(pName, "vkCreateInstance") == 0)      return (PFN_vkVoidFunction)hook_CreateInstance;
    if (strcmp(pName, "vkDestroyInstance") == 0)     return (PFN_vkVoidFunction)hook_DestroyInstance;
    if (strcmp(pName, "vkCreateDevice") == 0)        return (PFN_vkVoidFunction)hook_CreateDevice;
    if (strcmp(pName, "vkGetPhysicalDeviceProperties2") == 0)    return (PFN_vkVoidFunction)hook_GetPhysicalDeviceProperties2;
    if (strcmp(pName, "vkGetPhysicalDeviceProperties2KHR") == 0) return (PFN_vkVoidFunction)hook_GetPhysicalDeviceProperties2KHR;

    if (!instance) return NULL;
    InstanceEntry* inst = find_instance(instance);
    if (!inst) return NULL;
    return inst->gipa(instance, pName);
}

/* Standard Vulkan layer negotiation interface v2 */
typedef struct VkNegotiateLayerInterface {
    uint32_t sType;
    void* pNext;
    uint32_t loaderLayerInterfaceVersion;
    PFN_vkGetInstanceProcAddr pfnGetInstanceProcAddr;
    PFN_vkGetDeviceProcAddr pfnGetDeviceProcAddr;
    PFN_vkVoidFunction pfnGetPhysicalDeviceProcAddr;
} VkNegotiateLayerInterface;

__attribute__((visibility("default")))
VkResult vkNegotiateLoaderLayerInterfaceVersion(VkNegotiateLayerInterface* pVersionStruct) {
    if (!pVersionStruct) return -3;
    if (pVersionStruct->loaderLayerInterfaceVersion > 2)
        pVersionStruct->loaderLayerInterfaceVersion = 2;
    pVersionStruct->pfnGetInstanceProcAddr = rt_sync_GetInstanceProcAddr;
    pVersionStruct->pfnGetDeviceProcAddr = rt_sync_GetDeviceProcAddr;
    pVersionStruct->pfnGetPhysicalDeviceProcAddr = NULL;
    return VK_SUCCESS;
}
