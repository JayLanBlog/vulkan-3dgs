#include "rt_shadows.h"
#include "as_manager.h"
#include "../core/vulkan_context.h"
#include <stdexcept>

RTShadows::RTShadows(const VulkanContext& ctx, ASManager& asManager)
    : m_ctx(ctx), m_asManager(asManager) {
    createDescriptors();
    createShadowMaskImage(1920 / 2, 1080 / 2);
    createPipeline();
}

RTShadows::~RTShadows() {
    if (m_pipeline != VK_NULL_HANDLE) {
        vkDestroyPipeline(m_ctx.getDevice(), m_pipeline, nullptr);
    }
    if (m_pipelineLayout != VK_NULL_HANDLE) {
        vkDestroyPipelineLayout(m_ctx.getDevice(), m_pipelineLayout, nullptr);
    }
    if (m_descLayout != VK_NULL_HANDLE) {
        vkDestroyDescriptorSetLayout(m_ctx.getDevice(), m_descLayout, nullptr);
    }
    if (m_shadowMaskView != VK_NULL_HANDLE) {
        vkDestroyImageView(m_ctx.getDevice(), m_shadowMaskView, nullptr);
    }
    if (m_shadowMaskImage != VK_NULL_HANDLE) {
        vkDestroyImage(m_ctx.getDevice(), m_shadowMaskImage, nullptr);
    }
    if (m_shadowMaskMemory != VK_NULL_HANDLE) {
        vkFreeMemory(m_ctx.getDevice(), m_shadowMaskMemory, nullptr);
    }
}

void RTShadows::createDescriptors() {
    VkDescriptorSetLayoutBinding bindings[] = {
        {0, VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
        {1, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
        {2, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, VK_SHADER_STAGE_COMPUTE_BIT, nullptr},
    };

    VkDescriptorSetLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layoutInfo.bindingCount = 3;
    layoutInfo.pBindings = bindings;

    if (vkCreateDescriptorSetLayout(m_ctx.getDevice(), &layoutInfo, nullptr, &m_descLayout) != VK_SUCCESS) {
        throw std::runtime_error("failed to create descriptor set layout!");
    }
}

void RTShadows::createShadowMaskImage(uint32_t width, uint32_t height) {
    m_width = width;
    m_height = height;

    VkImageCreateInfo imageInfo{};
    imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageInfo.imageType = VK_IMAGE_TYPE_2D;
    imageInfo.format = VK_FORMAT_R8_UNORM;
    imageInfo.extent = {width, height, 1};
    imageInfo.mipLevels = 1;
    imageInfo.arrayLayers = 1;
    imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    imageInfo.usage = VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

    if (vkCreateImage(m_ctx.getDevice(), &imageInfo, nullptr, &m_shadowMaskImage) != VK_SUCCESS) {
        throw std::runtime_error("failed to create shadow mask image!");
    }

    VkMemoryRequirements memReqs;
    vkGetImageMemoryRequirements(m_ctx.getDevice(), m_shadowMaskImage, &memReqs);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memReqs.size;
    allocInfo.memoryTypeIndex = m_ctx.findMemoryType(memReqs.memoryTypeBits,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    vkAllocateMemory(m_ctx.getDevice(), &allocInfo, nullptr, &m_shadowMaskMemory);
    vkBindImageMemory(m_ctx.getDevice(), m_shadowMaskImage, m_shadowMaskMemory, 0);

    VkImageViewCreateInfo viewInfo{};
    viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    viewInfo.image = m_shadowMaskImage;
    viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    viewInfo.format = VK_FORMAT_R8_UNORM;
    viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    viewInfo.subresourceRange.baseMipLevel = 0;
    viewInfo.subresourceRange.levelCount = 1;
    viewInfo.subresourceRange.baseArrayLayer = 0;
    viewInfo.subresourceRange.layerCount = 1;

    if (vkCreateImageView(m_ctx.getDevice(), &viewInfo, nullptr, &m_shadowMaskView) != VK_SUCCESS) {
        throw std::runtime_error("failed to create shadow mask image view!");
    }
}

void RTShadows::createPipeline() {
    VkPipelineLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    layoutInfo.setLayoutCount = 1;
    layoutInfo.pSetLayouts = &m_descLayout;

    if (vkCreatePipelineLayout(m_ctx.getDevice(), &layoutInfo, nullptr, &m_pipelineLayout) != VK_SUCCESS) {
        throw std::runtime_error("failed to create pipeline layout!");
    }
}

void RTShadows::render(VkCommandBuffer cmd, uint32_t width, uint32_t height) {
    if (width != m_width || height != m_height) {
        vkDestroyImageView(m_ctx.getDevice(), m_shadowMaskView, nullptr);
        vkDestroyImage(m_ctx.getDevice(), m_shadowMaskImage, nullptr);
        vkFreeMemory(m_ctx.getDevice(), m_shadowMaskMemory, nullptr);
        createShadowMaskImage(width, height);
    }

    if (m_pipeline == VK_NULL_HANDLE) return;

    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, m_pipeline);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, m_pipelineLayout,
                           0, 1, &m_descSet, 0, nullptr);

    vkCmdDispatch(cmd, (m_width + 15) / 16, (m_height + 15) / 16, 1);
}

void RTShadows::renderCheckerboard(VkCommandBuffer cmd, uint32_t width, uint32_t height) {
    bool processEvenRows = (m_frameCounter % 2) == 0;
    m_frameCounter++;
    render(cmd, width, height);
}
