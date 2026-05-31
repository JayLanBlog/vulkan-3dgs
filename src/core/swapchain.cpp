#include "swapchain.h"
#include "vulkan_context.h"
#include <stdexcept>
#include <vector>

Swapchain::Swapchain(const VulkanContext& ctx) : m_ctx(ctx) {
    create();
}

Swapchain::~Swapchain() {
    cleanup();
}

void Swapchain::create() {
    VkSurfaceCapabilitiesKHR capabilities;
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(m_ctx.getPhysicalDevice(), m_ctx.getSurface(), &capabilities);

    uint32_t formatCount;
    vkGetPhysicalDeviceSurfaceFormatsKHR(m_ctx.getPhysicalDevice(), m_ctx.getSurface(), &formatCount, nullptr);
    std::vector<VkSurfaceFormatKHR> formats(formatCount);
    vkGetPhysicalDeviceSurfaceFormatsKHR(m_ctx.getPhysicalDevice(), m_ctx.getSurface(), &formatCount, formats.data());

    m_format = formats[0].format;
    m_extent = capabilities.currentExtent;

    VkSwapchainCreateInfoKHR createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    createInfo.surface = m_ctx.getSurface();
    createInfo.minImageCount = capabilities.minImageCount + 1;
    createInfo.imageFormat = m_format;
    createInfo.imageColorSpace = formats[0].colorSpace;
    createInfo.imageExtent = m_extent;
    createInfo.imageArrayLayers = 1;
    createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    createInfo.preTransform = capabilities.currentTransform;
    createInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    createInfo.presentMode = VK_PRESENT_MODE_FIFO_KHR;
    createInfo.clipped = VK_TRUE;

    if (vkCreateSwapchainKHR(m_ctx.getDevice(), &createInfo, nullptr, &m_swapchain) != VK_SUCCESS) {
        throw std::runtime_error("failed to create swapchain!");
    }

    uint32_t imageCount;
    vkGetSwapchainImagesKHR(m_ctx.getDevice(), m_swapchain, &imageCount, nullptr);
    m_images.resize(imageCount);
    vkGetSwapchainImagesKHR(m_ctx.getDevice(), m_swapchain, &imageCount, m_images.data());

    m_imageViews.resize(imageCount);
    for (uint32_t i = 0; i < imageCount; i++) {
        VkImageViewCreateInfo viewInfo{};
        viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        viewInfo.image = m_images[i];
        viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        viewInfo.format = m_format;
        viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        viewInfo.subresourceRange.baseMipLevel = 0;
        viewInfo.subresourceRange.levelCount = 1;
        viewInfo.subresourceRange.baseArrayLayer = 0;
        viewInfo.subresourceRange.layerCount = 1;

        vkCreateImageView(m_ctx.getDevice(), &viewInfo, nullptr, &m_imageViews[i]);
    }
}

void Swapchain::cleanup() {
    for (auto view : m_imageViews) {
        vkDestroyImageView(m_ctx.getDevice(), view, nullptr);
    }
    if (m_swapchain != VK_NULL_HANDLE) {
        vkDestroySwapchainKHR(m_ctx.getDevice(), m_swapchain, nullptr);
    }
}

void Swapchain::recreate() {
    cleanup();
    create();
}
