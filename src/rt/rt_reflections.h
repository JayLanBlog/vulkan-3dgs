#pragma once
#include <vulkan/vulkan.h>
#include <string>

class ASManager;
class VulkanContext;

class RTReflections {
public:
    RTReflections(const VulkanContext& ctx, ASManager& asManager);
    ~RTReflections();

    void render(VkCommandBuffer cmd, uint32_t width, uint32_t height);

    VkImageView getReflectionView() const { return m_reflectionView; }
    void setCameraData(const void* data, size_t size);

private:
    void createShaderModules();
    void createPipeline();
    void createReflectionImage(uint32_t width, uint32_t height);
    VkShaderModule loadShader(const std::string& path);

    const VulkanContext& m_ctx;
    ASManager& m_asManager;

    VkShaderModule m_rgenModule = VK_NULL_HANDLE;
    VkShaderModule m_missModule = VK_NULL_HANDLE;
    VkShaderModule m_chitModule = VK_NULL_HANDLE;
    VkShaderModule m_ahitModule = VK_NULL_HANDLE;

    VkPipeline m_pipeline = VK_NULL_HANDLE;
    VkPipelineLayout m_pipelineLayout = VK_NULL_HANDLE;
    VkDescriptorSetLayout m_descLayout = VK_NULL_HANDLE;

    VkImage m_reflectionImage = VK_NULL_HANDLE;
    VkImageView m_reflectionView = VK_NULL_HANDLE;
    VkDeviceMemory m_reflectionMemory = VK_NULL_HANDLE;

    VkBuffer m_cameraBuffer = VK_NULL_HANDLE;
    VkDeviceMemory m_cameraMemory = VK_NULL_HANDLE;

    uint32_t m_width = 0;
    uint32_t m_height = 0;
};
