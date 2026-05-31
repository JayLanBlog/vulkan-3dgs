#pragma once
#include <vulkan/vulkan.h>
#include <vector>

class VulkanContext;

class CommandBuffer {
public:
    CommandBuffer(const VulkanContext& ctx, uint32_t count = 2);
    ~CommandBuffer();

    VkCommandBuffer getBuffer(uint32_t index) const { return m_buffers[index]; }
    VkCommandBuffer getCurrent() const { return m_buffers[m_currentFrame]; }
    VkCommandPool getPool() const { return m_pool; }
    void beginFrame();
    uint32_t getCurrentFrame() const { return m_currentFrame; }

private:
    const VulkanContext& m_ctx;
    VkCommandPool m_pool = VK_NULL_HANDLE;
    std::vector<VkCommandBuffer> m_buffers;
    uint32_t m_currentFrame = 0;
};
