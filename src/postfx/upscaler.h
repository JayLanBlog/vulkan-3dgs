#pragma once
#include <vulkan/vulkan.h>
#include <string>

class VulkanContext;

class Upscaler {
public:
    enum class Backend {
        None,
        FSR,
        DLSS,
        TAA
    };

    Upscaler(const VulkanContext& ctx);
    ~Upscaler();

    void init(Backend backend, uint32_t renderWidth, uint32_t renderHeight,
              uint32_t displayWidth, uint32_t displayHeight);
    void setInputs(VkImageView color, VkImageView depth, VkImageView motionVectors);
    void upscale(VkCommandBuffer cmd, VkImageView output);
    bool generateFrame(VkCommandBuffer cmd, VkImageView output);

    Backend getBackend() const { return m_backend; }
    bool supportsFrameGeneration() const;

private:
    void createFSRContext();
    void createTAAContext();

    const VulkanContext& m_ctx;
    Backend m_backend = Backend::None;

    uint32_t m_renderWidth = 0;
    uint32_t m_renderHeight = 0;
    uint32_t m_displayWidth = 0;
    uint32_t m_displayHeight = 0;

    VkImageView m_colorView = VK_NULL_HANDLE;
    VkImageView m_depthView = VK_NULL_HANDLE;
    VkImageView m_motionVectorsView = VK_NULL_HANDLE;

    VkImage m_historyImage = VK_NULL_HANDLE;
    VkImageView m_historyView = VK_NULL_HANDLE;
    VkDeviceMemory m_historyMemory = VK_NULL_HANDLE;
};
