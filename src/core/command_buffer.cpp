#include "command_buffer.h"
#include "vulkan_context.h"
#include <stdexcept>
#include <vector>

CommandBuffer::CommandBuffer(const VulkanContext& ctx, uint32_t count) : m_ctx(ctx) {
    VkCommandPoolCreateInfo poolInfo{};
    poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    poolInfo.queueFamilyIndex = ctx.getGraphicsQueueFamily();

    if (vkCreateCommandPool(ctx.getDevice(), &poolInfo, nullptr, &m_pool) != VK_SUCCESS) {
        throw std::runtime_error("failed to create command pool!");
    }

    m_buffers.resize(count);
    VkCommandBufferAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.commandPool = m_pool;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandBufferCount = count;

    if (vkAllocateCommandBuffers(ctx.getDevice(), &allocInfo, m_buffers.data()) != VK_SUCCESS) {
        throw std::runtime_error("failed to allocate command buffers!");
    }
}

CommandBuffer::~CommandBuffer() {
    vkDestroyCommandPool(m_ctx.getDevice(), m_pool, nullptr);
}

void CommandBuffer::beginFrame() {
    m_currentFrame = (m_currentFrame + 1) % static_cast<uint32_t>(m_buffers.size());
}
