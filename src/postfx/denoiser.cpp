#include "denoiser.h"
#include "../core/vulkan_context.h"
#include <stdexcept>

Denoiser::Denoiser(const VulkanContext& ctx) : m_ctx(ctx) {}

Denoiser::~Denoiser() {
    if (m_denoisedReflectionView != VK_NULL_HANDLE) {
        vkDestroyImageView(m_ctx.getDevice(), m_denoisedReflectionView, nullptr);
    }
    if (m_denoisedReflectionImage != VK_NULL_HANDLE) {
        vkDestroyImage(m_ctx.getDevice(), m_denoisedReflectionImage, nullptr);
    }
    if (m_denoisedReflectionMemory != VK_NULL_HANDLE) {
        vkFreeMemory(m_ctx.getDevice(), m_denoisedReflectionMemory, nullptr);
    }
    if (m_denoisedShadowView != VK_NULL_HANDLE) {
        vkDestroyImageView(m_ctx.getDevice(), m_denoisedShadowView, nullptr);
    }
    if (m_denoisedShadowImage != VK_NULL_HANDLE) {
        vkDestroyImage(m_ctx.getDevice(), m_denoisedShadowImage, nullptr);
    }
    if (m_denoisedShadowMemory != VK_NULL_HANDLE) {
        vkFreeMemory(m_ctx.getDevice(), m_denoisedShadowMemory, nullptr);
    }
    if (m_descLayout != VK_NULL_HANDLE) {
        vkDestroyDescriptorSetLayout(m_ctx.getDevice(), m_descLayout, nullptr);
    }
}

void Denoiser::init(uint32_t width, uint32_t height) {
    m_width = width;
    m_height = height;
    createOutputImages(width, height);
    createDescriptorSets();
    m_initialized = true;
}

void Denoiser::createOutputImages(uint32_t width, uint32_t height) {
    VkImageCreateInfo imageInfo{};
    imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageInfo.imageType = VK_IMAGE_TYPE_2D;
    imageInfo.format = VK_FORMAT_R16G16B16A16_SFLOAT;
    imageInfo.extent = {width, height, 1};
    imageInfo.mipLevels = 1;
    imageInfo.arrayLayers = 1;
    imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    imageInfo.usage = VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;

    if (vkCreateImage(m_ctx.getDevice(), &imageInfo, nullptr, &m_denoisedReflectionImage) != VK_SUCCESS) {
        throw std::runtime_error("failed to create denoised reflection image!");
    }

    VkMemoryRequirements memReqs;
    vkGetImageMemoryRequirements(m_ctx.getDevice(), m_denoisedReflectionImage, &memReqs);
    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memReqs.size;
    allocInfo.memoryTypeIndex = m_ctx.findMemoryType(memReqs.memoryTypeBits,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    vkAllocateMemory(m_ctx.getDevice(), &allocInfo, nullptr, &m_denoisedReflectionMemory);
    vkBindImageMemory(m_ctx.getDevice(), m_denoisedReflectionImage, m_denoisedReflectionMemory, 0);

    VkImageViewCreateInfo viewInfo{};
    viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    viewInfo.format = VK_FORMAT_R16G16B16A16_SFLOAT;
    viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    viewInfo.subresourceRange.baseMipLevel = 0;
    viewInfo.subresourceRange.levelCount = 1;
    viewInfo.subresourceRange.baseArrayLayer = 0;
    viewInfo.subresourceRange.layerCount = 1;
    viewInfo.image = m_denoisedReflectionImage;
    vkCreateImageView(m_ctx.getDevice(), &viewInfo, nullptr, &m_denoisedReflectionView);

    imageInfo.format = VK_FORMAT_R8_UNORM;
    if (vkCreateImage(m_ctx.getDevice(), &imageInfo, nullptr, &m_denoisedShadowImage) != VK_SUCCESS) {
        throw std::runtime_error("failed to create denoised shadow image!");
    }
    vkGetImageMemoryRequirements(m_ctx.getDevice(), m_denoisedShadowImage, &memReqs);
    allocInfo.allocationSize = memReqs.size;
    allocInfo.memoryTypeIndex = m_ctx.findMemoryType(memReqs.memoryTypeBits,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    vkAllocateMemory(m_ctx.getDevice(), &allocInfo, nullptr, &m_denoisedShadowMemory);
    vkBindImageMemory(m_ctx.getDevice(), m_denoisedShadowImage, m_denoisedShadowMemory, 0);

    viewInfo.format = VK_FORMAT_R8_UNORM;
    viewInfo.image = m_denoisedShadowImage;
    vkCreateImageView(m_ctx.getDevice(), &viewInfo, nullptr, &m_denoisedShadowView);
}

void Denoiser::createDescriptorSets() {
    VkDescriptorSetLayoutBinding bindings[] = {
        {0, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1, VK_SHADER_STAGE_ALL, nullptr},
        {1, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1, VK_SHADER_STAGE_ALL, nullptr},
        {2, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1, VK_SHADER_STAGE_ALL, nullptr},
        {3, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1, VK_SHADER_STAGE_ALL, nullptr},
        {4, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1, VK_SHADER_STAGE_ALL, nullptr},
        {5, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1, VK_SHADER_STAGE_ALL, nullptr},
        {6, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_ALL, nullptr},
        {7, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_ALL, nullptr},
    };

    VkDescriptorSetLayoutCreateInfo layoutInfo{};
    layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layoutInfo.bindingCount = 8;
    layoutInfo.pBindings = bindings;
    vkCreateDescriptorSetLayout(m_ctx.getDevice(), &layoutInfo, nullptr, &m_descLayout);
}

void Denoiser::setGBuffer(VkImageView normal, VkImageView roughnessMetallic,
                          VkImageView depth, VkImageView motionVectors) {
    m_normalView = normal;
    m_roughnessMetallicView = roughnessMetallic;
    m_depthView = depth;
    m_motionVectorsView = motionVectors;
}

void Denoiser::setReflectionInput(VkImageView color, VkImageView hitDist) {
    m_reflectionInputView = color;
}

void Denoiser::setShadowInput(VkImageView shadowMask) {
    m_shadowInputView = shadowMask;
}

void Denoiser::denoise(VkCommandBuffer cmd, float frameTime) {
    if (!m_initialized) return;
    if (m_reflectionInputView == VK_NULL_HANDLE && m_shadowInputView == VK_NULL_HANDLE) {
        return;
    }
}
