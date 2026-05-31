#pragma once
#include <vulkan/vulkan.h>

class VulkanContext;

class AsyncCompute {
public:
    AsyncCompute(const VulkanContext& ctx);
    ~AsyncCompute();

    VkQueue getComputeQueue() const { return m_computeQueue; }
    uint32_t getComputeQueueFamily() const { return m_computeQueueFamily; }
    bool isSupported() const { return m_supported; }
    void waitIdle();

private:
    void checkSupport();
    void createComputeQueue();

    const VulkanContext& m_ctx;
    VkQueue m_computeQueue = VK_NULL_HANDLE;
    uint32_t m_computeQueueFamily = 0;
    bool m_supported = false;
};
