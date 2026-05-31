#pragma once
#include "core/vulkan_context.h"
#include <vector>
#include <cstdint>
#include <thread>
#include <atomic>
#include <glm/glm.hpp>

class GaussianRenderer {
public:
    struct RawGaussian { float pos[3],opacity,scale[3],rot[4],sh_dc[3],sh_rest[45]; };
    static_assert(sizeof(RawGaussian)==236);
    struct GPoint { float pos[3],color[4],conic[3],sigma; };
    static_assert(sizeof(GPoint)==44);
    struct Precomputed { float cov3D[6]; };

    GaussianRenderer(VulkanContext& ctx,uint32_t w,uint32_t h);
    ~GaussianRenderer();
    void loadRaw(const std::vector<RawGaussian>& raw);
    void setUseStdSort(bool v){ mUseStdSort=v; }
    void setUseOriginal(bool v){ mUseOriginal=v; }
    void render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                const float* cam,VkCommandBuffer cmd,VkRenderPass rp);

private:
    void createPipeline(VkRenderPass rp);

    VulkanContext& mCtx; uint32_t mW,mH,mN=0;
    std::vector<RawGaussian> mRaw;
    std::vector<Precomputed>  mPre;

    VkPipeline mPipe=VK_NULL_HANDLE;
    VkPipelineLayout mLayout=VK_NULL_HANDLE;
    VkDescriptorSetLayout mDSL=VK_NULL_HANDLE;
    VkDescriptorSet mDS=VK_NULL_HANDLE;
    VkDescriptorPool mDP=VK_NULL_HANDLE;
    VkBuffer mUbo=VK_NULL_HANDLE; VkDeviceMemory mUboMem=VK_NULL_HANDLE;
    VkBuffer mVtx=VK_NULL_HANDLE; VkDeviceMemory mVtxMem=VK_NULL_HANDLE;

    // Persistent mapped
    void* mVtxPtr=nullptr; void* mUboPtr=nullptr;

    std::vector<GPoint>   mGp,mCompactVtx;
    std::vector<uint16_t> mKeys;
    std::vector<uint32_t> mKi,mSortBuf;

    // Thread pool: frame-counter protocol
    int mNumThreads=0;
    std::atomic<int> mFrameCounter{0};
    std::vector<std::thread> mPool;
    std::atomic<int>* mWorkerDone=nullptr;  // raw array, allocated in loadRaw
    std::atomic<bool> mQuit{false};
    // Per-frame params for workers
    const float* mFVM=nullptr,*mFCam=nullptr;
    float mFFx=0,mFFy=0,mFTx=0,mFTy=0;
    glm::mat4 mFVP;
    int mFN=0;
    bool mUseStdSort=false;  // reference mode: use std::sort instead of counting sort
    bool mUseOriginal=false; // original mode: main-thread compute, no thread pool
};
