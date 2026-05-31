#pragma once
#include <vulkan/vulkan.h>

class ASManager;
class VulkanContext;

class RTShadows {
public:
    RTShadows(const VulkanContext& ctx, ASManager& asManager);
    ~RTShadows();

    void render(VkCommandBuffer cmd, uint32_t width, uint32_t height);
    void renderCheckerboard(VkCommandBuffer cmd, uint32_t width, uint32_t height);

    VkImageView getShadowMaskView() const { return m_shadowMaskView; }

private:
    void createPipeline();
    void createDescriptors();
    void createShadowMaskImage(uint32_t width, uint32_t height);

    const VulkanContext& m_ctx;
    ASManager& m_asManager;

    VkPipeline m_pipeline = VK_NULL_HANDLE;
    VkPipelineLayout m_pipelineLayout = VK_NULL_HANDLE;
    VkDescriptorSetLayout m_descLayout = VK_NULL_HANDLE;
    VkDescriptorSet m_descSet = VK_NULL_HANDLE;

    VkImage m_shadowMaskImage = VK_NULL_HANDLE;
    VkImageView m_shadowMaskView = VK_NULL_HANDLE;
    VkDeviceMemory m_shadowMaskMemory = VK_NULL_HANDLE;

    uint32_t m_width = 0;
    uint32_t m_height = 0;
    uint32_t m_frameCounter = 0;
};
