#pragma once
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>
#include <vector>

class VulkanContext;

class Swapchain {
public:
    Swapchain(const VulkanContext& ctx);
    ~Swapchain();

    VkSwapchainKHR get() const { return m_swapchain; }
    VkFormat getFormat() const { return m_format; }
    VkExtent2D getExtent() const { return m_extent; }
    uint32_t getImageCount() const { return static_cast<uint32_t>(m_images.size()); }
    const std::vector<VkImageView>& getImageViews() const { return m_imageViews; }
    const std::vector<VkImage>& getImages() const { return m_images; }

    void recreate();

private:
    void create();
    void cleanup();

    const VulkanContext& m_ctx;
    VkSwapchainKHR m_swapchain = VK_NULL_HANDLE;
    VkFormat m_format;
    VkExtent2D m_extent;
    std::vector<VkImage> m_images;
    std::vector<VkImageView> m_imageViews;
};
