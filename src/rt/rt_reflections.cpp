#include "rt_reflections.h"
#include "as_manager.h"
#include "../core/vulkan_context.h"
#include "../core/vulkan_extensions.h"
#include <stdexcept>
#include <fstream>

RTReflections::RTReflections(const VulkanContext& ctx, ASManager& asManager)
    : m_ctx(ctx), m_asManager(asManager) {
    createReflectionImage(1920 / 2, 1080 / 2);
}

RTReflections::~RTReflections() {
    if (m_pipeline != VK_NULL_HANDLE) {
        vkDestroyPipeline(m_ctx.getDevice(), m_pipeline, nullptr);
    }
    if (m_pipelineLayout != VK_NULL_HANDLE) {
        vkDestroyPipelineLayout(m_ctx.getDevice(), m_pipelineLayout, nullptr);
    }
    if (m_descLayout != VK_NULL_HANDLE) {
        vkDestroyDescriptorSetLayout(m_ctx.getDevice(), m_descLayout, nullptr);
    }
    if (m_rgenModule != VK_NULL_HANDLE) {
        vkDestroyShaderModule(m_ctx.getDevice(), m_rgenModule, nullptr);
    }
    if (m_missModule != VK_NULL_HANDLE) {
        vkDestroyShaderModule(m_ctx.getDevice(), m_missModule, nullptr);
    }
    if (m_chitModule != VK_NULL_HANDLE) {
        vkDestroyShaderModule(m_ctx.getDevice(), m_chitModule, nullptr);
    }
    if (m_reflectionView != VK_NULL_HANDLE) {
        vkDestroyImageView(m_ctx.getDevice(), m_reflectionView, nullptr);
    }
    if (m_reflectionImage != VK_NULL_HANDLE) {
        vkDestroyImage(m_ctx.getDevice(), m_reflectionImage, nullptr);
    }
    if (m_reflectionMemory != VK_NULL_HANDLE) {
        vkFreeMemory(m_ctx.getDevice(), m_reflectionMemory, nullptr);
    }
    if (m_cameraBuffer != VK_NULL_HANDLE) {
        vkDestroyBuffer(m_ctx.getDevice(), m_cameraBuffer, nullptr);
    }
    if (m_cameraMemory != VK_NULL_HANDLE) {
        vkFreeMemory(m_ctx.getDevice(), m_cameraMemory, nullptr);
    }
}

void RTReflections::createReflectionImage(uint32_t width, uint32_t height) {
    m_width = width;
    m_height = height;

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

    if (vkCreateImage(m_ctx.getDevice(), &imageInfo, nullptr, &m_reflectionImage) != VK_SUCCESS) {
        throw std::runtime_error("failed to create reflection image!");
    }

    VkMemoryRequirements memReqs;
    vkGetImageMemoryRequirements(m_ctx.getDevice(), m_reflectionImage, &memReqs);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memReqs.size;
    allocInfo.memoryTypeIndex = m_ctx.findMemoryType(memReqs.memoryTypeBits,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    vkAllocateMemory(m_ctx.getDevice(), &allocInfo, nullptr, &m_reflectionMemory);
    vkBindImageMemory(m_ctx.getDevice(), m_reflectionImage, m_reflectionMemory, 0);

    VkImageViewCreateInfo viewInfo{};
    viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    viewInfo.image = m_reflectionImage;
    viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
    viewInfo.format = VK_FORMAT_R16G16B16A16_SFLOAT;
    viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
    viewInfo.subresourceRange.baseMipLevel = 0;
    viewInfo.subresourceRange.levelCount = 1;
    viewInfo.subresourceRange.baseArrayLayer = 0;
    viewInfo.subresourceRange.layerCount = 1;

    if (vkCreateImageView(m_ctx.getDevice(), &viewInfo, nullptr, &m_reflectionView) != VK_SUCCESS) {
        throw std::runtime_error("failed to create reflection image view!");
    }
}

VkShaderModule RTReflections::loadShader(const std::string& path) {
    return VK_NULL_HANDLE;
}

void RTReflections::setCameraData(const void* data, size_t size) {
    if (m_cameraBuffer == VK_NULL_HANDLE) {
        VkBufferCreateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = size;
        bufferInfo.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
        vkCreateBuffer(m_ctx.getDevice(), &bufferInfo, nullptr, &m_cameraBuffer);

        VkMemoryRequirements memReqs;
        vkGetBufferMemoryRequirements(m_ctx.getDevice(), m_cameraBuffer, &memReqs);

        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = memReqs.size;
        allocInfo.memoryTypeIndex = m_ctx.findMemoryType(memReqs.memoryTypeBits,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        vkAllocateMemory(m_ctx.getDevice(), &allocInfo, nullptr, &m_cameraMemory);
        vkBindBufferMemory(m_ctx.getDevice(), m_cameraBuffer, m_cameraMemory, 0);
    }

    void* mapped;
    vkMapMemory(m_ctx.getDevice(), m_cameraMemory, 0, size, 0, &mapped);
    memcpy(mapped, data, size);
    vkUnmapMemory(m_ctx.getDevice(), m_cameraMemory);
}

void RTReflections::render(VkCommandBuffer cmd, uint32_t width, uint32_t height) {
    if (width != m_width || height != m_height) {
        vkDestroyImageView(m_ctx.getDevice(), m_reflectionView, nullptr);
        vkDestroyImage(m_ctx.getDevice(), m_reflectionImage, nullptr);
        vkFreeMemory(m_ctx.getDevice(), m_reflectionMemory, nullptr);
        createReflectionImage(width, height);
    }

    if (m_pipeline == VK_NULL_HANDLE) return;

    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_RAY_TRACING_KHR, m_pipeline);

    VkStridedDeviceAddressRegionKHR raygenRegion{};
    VkStridedDeviceAddressRegionKHR missRegion{};
    VkStridedDeviceAddressRegionKHR hitRegion{};
    VkStridedDeviceAddressRegionKHR callableRegion{};

    vkext::vkCmdTraceRaysKHR(cmd, &raygenRegion, &missRegion, &hitRegion, &callableRegion,
                     m_width, m_height, 1);
}
