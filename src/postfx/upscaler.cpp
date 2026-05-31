#include "upscaler.h"
#include "../core/vulkan_context.h"
#include <stdexcept>

Upscaler::Upscaler(const VulkanContext& ctx) : m_ctx(ctx) {}

Upscaler::~Upscaler() {
    if (m_historyView != VK_NULL_HANDLE) {
        vkDestroyImageView(m_ctx.getDevice(), m_historyView, nullptr);
    }
    if (m_historyImage != VK_NULL_HANDLE) {
        vkDestroyImage(m_ctx.getDevice(), m_historyImage, nullptr);
    }
    if (m_historyMemory != VK_NULL_HANDLE) {
        vkFreeMemory(m_ctx.getDevice(), m_historyMemory, nullptr);
    }
}

void Upscaler::init(Backend backend, uint32_t renderWidth, uint32_t renderHeight,
                    uint32_t displayWidth, uint32_t displayHeight) {
    m_backend = backend;
    m_renderWidth = renderWidth;
    m_renderHeight = renderHeight;
    m_displayWidth = displayWidth;
    m_displayHeight = displayHeight;

    VkImageCreateInfo imageInfo{};
    imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageInfo.imageType = VK_IMAGE_TYPE_2D;
    imageInfo.format = VK_FORMAT_R16G16B16A16_SFLOAT;
    imageInfo.extent = {displayWidth, displayHeight, 1};
    imageInfo.mipLevels = 1;
    imageInfo.arrayLayers = 1;
    imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    imageInfo.usage = VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

    if (vkCreateImage(m_ctx.getDevice(), &imageInfo, nullptr, &m_historyImage) != VK_SUCCESS) {
        throw std::runtime_error("failed to create history image!");
    }

    VkMemoryRequirements memReqs;
    vkGetImageMemoryRequirements(m_ctx.getDevice(), m_historyImage, &memReqs);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memReqs.size;
    allocInfo.memoryTypeIndex = m_ctx.findMemoryType(memReqs.memoryTypeBits,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    vkAllocateMemory(m_ctx.getDevice(), &allocInfo, nullptr, &m_historyMemory);
    vkBindImageMemory(m_ctx.getDevice(), m_historyImage, m_historyMemory, 0);

    VkImageViewCreateInfo viewInfo{};
    viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    viewInfo.image = m_historyImage;
    viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    viewInfo.format = VK_FORMAT_R16G16B16A16_SFLOAT;
    viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    viewInfo.subresourceRange.baseMipLevel = 0;
    viewInfo.subresourceRange.levelCount = 1;
    viewInfo.subresourceRange.baseArrayLayer = 0;
    viewInfo.subresourceRange.layerCount = 1;

    if (vkCreateImageView(m_ctx.getDevice(), &viewInfo, nullptr, &m_historyView) != VK_SUCCESS) {
        throw std::runtime_error("failed to create history image view!");
    }

    if (backend == Backend::FSR) {
        createFSRContext();
    } else if (backend == Backend::TAA) {
        createTAAContext();
    }
}

void Upscaler::createFSRContext() {
    // FSR 3 context initialization
}

void Upscaler::createTAAContext() {
    // TAA simplified implementation
}

void Upscaler::setInputs(VkImageView color, VkImageView depth, VkImageView motionVectors) {
    m_colorView = color;
    m_depthView = depth;
    m_motionVectorsView = motionVectors;
}

void Upscaler::upscale(VkCommandBuffer cmd, VkImageView output) {
    if (m_backend == Backend::None) return;

    if (m_backend == Backend::FSR) {
        // FSR upscale
    } else if (m_backend == Backend::TAA) {
        // TAA upscale
    }
}

bool Upscaler::generateFrame(VkCommandBuffer cmd, VkImageView output) {
    if (m_backend == Backend::DLSS || m_backend == Backend::FSR) {
        return true;
    }
    return false;
}

bool Upscaler::supportsFrameGeneration() const {
    return m_backend == Backend::DLSS || m_backend == Backend::FSR;
}
