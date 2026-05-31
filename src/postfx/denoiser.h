#pragma once
#include <vulkan/vulkan.h>

class VulkanContext;

class Denoiser {
public:
    Denoiser(const VulkanContext& ctx);
    ~Denoiser();

    void init(uint32_t width, uint32_t height);
    void setGBuffer(VkImageView normal, VkImageView roughnessMetallic,
                   VkImageView depth, VkImageView motionVectors);
    void setReflectionInput(VkImageView color, VkImageView hitDist);
    void setShadowInput(VkImageView shadowMask);
    void denoise(VkCommandBuffer cmd, float frameTime);

    VkImageView getDenoisedReflection() const { return m_denoisedReflectionView; }
    VkImageView getDenoisedShadow() const { return m_denoisedShadowView; }
    bool isInitialized() const { return m_initialized; }

private:
    void createOutputImages(uint32_t width, uint32_t height);
    void createDescriptorSets();

    const VulkanContext& m_ctx;

    uint32_t m_width = 0;
    uint32_t m_height = 0;
    bool m_initialized = false;

    VkImageView m_normalView = VK_NULL_HANDLE;
    VkImageView m_roughnessMetallicView = VK_NULL_HANDLE;
    VkImageView m_depthView = VK_NULL_HANDLE;
    VkImageView m_motionVectorsView = VK_NULL_HANDLE;
    VkImageView m_reflectionInputView = VK_NULL_HANDLE;
    VkImageView m_shadowInputView = VK_NULL_HANDLE;

    VkImage m_denoisedReflectionImage = VK_NULL_HANDLE;
    VkImageView m_denoisedReflectionView = VK_NULL_HANDLE;
    VkDeviceMemory m_denoisedReflectionMemory = VK_NULL_HANDLE;

    VkImage m_denoisedShadowImage = VK_NULL_HANDLE;
    VkImageView m_denoisedShadowView = VK_NULL_HANDLE;
    VkDeviceMemory m_denoisedShadowMemory = VK_NULL_HANDLE;

    VkDescriptorSetLayout m_descLayout = VK_NULL_HANDLE;
    VkDescriptorSet m_descSet = VK_NULL_HANDLE;
};
