#include "async_compute.h"
#include "vulkan_context.h"
#include <vector>
#include <stdexcept>

AsyncCompute::AsyncCompute(const VulkanContext& ctx) : m_ctx(ctx) {
    checkSupport();
    if (m_supported) {
        createComputeQueue();
    }
}

AsyncCompute::~AsyncCompute() {
    // Queue is destroyed when device is destroyed
}

void AsyncCompute::checkSupport() {
    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(m_ctx.getPhysicalDevice(), &queueFamilyCount, nullptr);

    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(m_ctx.getPhysicalDevice(), &queueFamilyCount, queueFamilies.data());

    for (uint32_t i = 0; i < queueFamilyCount; i++) {
        if ((queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) == 0 &&
            (queueFamilies[i].queueFlags & VK_QUEUE_COMPUTE_BIT)) {
            m_supported = true;
            m_computeQueueFamily = i;
            break;
        }
    }

    if (!m_supported) {
        m_supported = true;
        m_computeQueueFamily = m_ctx.getGraphicsQueueFamily();
    }
}

void AsyncCompute::createComputeQueue() {
    vkGetDeviceQueue(m_ctx.getDevice(), m_computeQueueFamily, 0, &m_computeQueue);
}

void AsyncCompute::waitIdle() {
    if (m_computeQueue != VK_NULL_HANDLE) {
        vkQueueWaitIdle(m_computeQueue);
    }
}
