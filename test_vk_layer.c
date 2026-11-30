#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <dlfcn.h>

typedef void* (*PFN_gipa)(void*, const char*);
typedef void* (*PFN_gdpa)(void*, const char*);

typedef struct {
    uint32_t sType; const void* pNext; const char* app; uint32_t appVer;
    const char* eng; uint32_t engVer; uint32_t apiVer;
} AppInfo;
typedef struct {
    uint32_t sType; const void* pNext; uint32_t flags; const void* pApp;
    uint32_t lCnt; const char* const* ppL; uint32_t eCnt; const char* const* ppE;
} InstCI;
typedef struct {
    uint32_t sType; const void* pNext; uint32_t flags;
    uint32_t qFamily; uint32_t qCount; const float* pPrio;
} DevQCI;
typedef struct {
    uint32_t sType; const void* pNext; uint32_t flags;
    uint32_t qCnt; const DevQCI* pQ;
    uint32_t lCnt; const char* const* ppL; uint32_t eCnt; const char* const* ppE;
    const void* pFeat;
} DevCI;
typedef struct {
    uint32_t sType; const void* pNext; uint32_t flags; uint32_t qFamily;
} PoolCI;
typedef struct {
    uint32_t sType; const void* pNext; uint64_t pool; uint32_t level; uint32_t count;
} AllocAI;
typedef struct {
    uint32_t sType; const void* pNext; uint32_t flags; const void* pInh;
} BeginBI;

int main(void) {
    void* lib = dlopen("libvulkan.so.1", RTLD_NOW);
    PFN_gipa gipa = (PFN_gipa)dlsym(lib, "vkGetInstanceProcAddr");
    int32_t (*createInst)(const InstCI*, const void*, void**) = gipa(NULL, "vkCreateInstance");
    AppInfo ai = {0, NULL, "test", 1, "test", 1, (1u<<22)|(3u<<12)};
    InstCI ici = {1, NULL, 0, &ai, 0, NULL, 0, NULL};
    void* inst = NULL;
    int32_t r = createInst(&ici, NULL, &inst);
    printf("vkCreateInstance = %d\n", r);
    if (r != 0) return 1;

    int32_t (*enumPhys)(void*, uint32_t*, void**) = gipa(inst, "vkEnumeratePhysicalDevices");
    uint32_t n = 4; void* gpus[4];
    r = enumPhys(inst, &n, gpus);
    printf("enumPhys = %d count=%u\n", r, n);

    int32_t (*createDev)(void*, const DevCI*, const void*, void**) = gipa(inst, "vkCreateDevice");
    PFN_gdpa gdpa = (PFN_gdpa)gipa(inst, "vkGetDeviceProcAddr");
    float prio = 1.0f;
    DevQCI qci = {2, NULL, 0, 0, 1, &prio};
    DevCI dci = {3, NULL, 0, 1, &qci, 0, NULL, 0, NULL, NULL};
    void* dev = NULL;
    r = createDev(gpus[0], &dci, NULL, &dev);
    printf("vkCreateDevice = %d\n", r);
    if (r != 0) return 2;

    int32_t (*createPool)(void*, const PoolCI*, const void*, uint64_t*) = gdpa(dev, "vkCreateCommandPool");
    int32_t (*allocCB)(void*, const AllocAI*, void**) = gdpa(dev, "vkAllocateCommandBuffers");
    int32_t (*beginCB)(void*, const BeginBI*) = gdpa(dev, "vkBeginCommandBuffer");
    void    (*cmdDisp)(void*, uint32_t, uint32_t, uint32_t) = gdpa(dev, "vkCmdDispatch");
    int32_t (*endCB)(void*) = gdpa(dev, "vkEndCommandBuffer");
    void    (*destroyPool)(void*, uint64_t, const void*) = gdpa(dev, "vkDestroyCommandPool");
    void    (*destroyDev)(void*, const void*) = gdpa(dev, "vkDestroyDevice");
    void    (*destroyInst)(void*, const void*) = gipa(inst, "vkDestroyInstance");

    uint64_t pool = 0;
    PoolCI pci = {39, NULL, 0, 0};
    r = createPool(dev, &pci, NULL, &pool);
    printf("vkCreateCommandPool = %d\n", r);

    void* cb = NULL;
    AllocAI aai = {40, NULL, pool, 0, 1};
    r = allocCB(dev, &aai, &cb);
    printf("vkAllocateCommandBuffers = %d\n", r);

    BeginBI bbi = {42, NULL, 0, NULL};
    r = beginCB(cb, &bbi);
    printf("vkBeginCommandBuffer = %d\n", r);

    typedef struct {
        uint32_t sType; const void* pNext; uint32_t flags;
        int32_t rx, ry; uint32_t rw, rh;
        uint32_t layerCount; uint32_t viewMask;
        uint32_t colorCount; const void* pColors;
        const void* pDepth; const void* pStencil;
    } RenderingInfo;
    typedef struct { uint32_t sType; const void* pNext; uint32_t syn2; } Sync2Feat;
    typedef struct { uint32_t sType; const void* pNext; uint32_t dynR; } DynRFeat;

    void (*cmdBeginR)(void*, const RenderingInfo*) = gdpa(dev, "vkCmdBeginRendering");
    void (*cmdEndR)(void*) = gdpa(dev, "vkCmdEndRendering");
    printf("cmdBeginR=%p cmdEndR=%p\n", (void*)cmdBeginR, (void*)cmdEndR);
    RenderingInfo ri = {1000044000, NULL, 0, 0, 0, 64, 64, 1, 0, 0, NULL, NULL, NULL};
    for (int i = 0; i < 1000; i++) {
        cmdBeginR(cb, &ri);
        cmdEndR(cb);
    }

    r = endCB(cb);
    printf("vkEndCommandBuffer = %d\n", r);

    destroyPool(dev, pool, NULL);
    destroyDev(dev, NULL);
    destroyInst(inst, NULL);
    printf("ALL OK!\n");
    return 0;
}
