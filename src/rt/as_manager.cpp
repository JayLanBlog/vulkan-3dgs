#include "as_manager.h"
#include "../core/vulkan_context.h"
#include "../core/vulkan_extensions.h"
#include "../scene/mesh_loader.h"
#include <stdexcept>
#include <vector>

ASManager::ASManager(const VulkanContext& ctx) : m_ctx(ctx) {}

ASManager::~ASManager() {
    for (auto& blas : m_blas) {
        if (blas.buffer != VK_NULL_HANDLE) {
            vkDestroyBuffer(m_ctx.getDevice(), blas.buffer, nullptr);
        }
        if (blas.as != VK_NULL_HANDLE) {
            vkext::vkDestroyAccelerationStructureKHR(m_ctx.getDevice(), blas.as, nullptr);
        }
        if (blas.memory != VK_NULL_HANDLE) {
            vkFreeMemory(m_ctx.getDevice(), blas.memory, nullptr);
        }
    }
    if (m_tlas.buffer != VK_NULL_HANDLE) {
        vkDestroyBuffer(m_ctx.getDevice(), m_tlas.buffer, nullptr);
    }
    if (m_tlas.as != VK_NULL_HANDLE) {
        vkext::vkDestroyAccelerationStructureKHR(m_ctx.getDevice(), m_tlas.as, nullptr);
    }
    if (m_tlas.memory != VK_NULL_HANDLE) {
        vkFreeMemory(m_ctx.getDevice(), m_tlas.memory, nullptr);
    }
}

void ASManager::createAccelerationStructure(VkAccelerationStructureTypeKHR type,
                                             VkAccelerationStructureBuildSizesInfoKHR& sizeInfo,
                                             VkBuffer& buffer, VkDeviceMemory& memory,
                                             VkAccelerationStructureKHR& as) {
    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = sizeInfo.accelerationStructureSize;
    bufferInfo.usage = VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR |
                       VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT_KHR;
    vkCreateBuffer(m_ctx.getDevice(), &bufferInfo, nullptr, &buffer);

    VkMemoryRequirements memRequirements;
    vkGetBufferMemoryRequirements(m_ctx.getDevice(), buffer, &memRequirements);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memRequirements.size;
    allocInfo.memoryTypeIndex = m_ctx.findMemoryType(memRequirements.memoryTypeBits,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    vkAllocateMemory(m_ctx.getDevice(), &allocInfo, nullptr, &memory);
    vkBindBufferMemory(m_ctx.getDevice(), buffer, memory, 0);

    VkAccelerationStructureCreateInfoKHR createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR;
    createInfo.buffer = buffer;
    createInfo.size = sizeInfo.accelerationStructureSize;
    createInfo.type = type;
    vkext::vkCreateAccelerationStructureKHR(m_ctx.getDevice(), &createInfo, nullptr, &as);
}

uint32_t ASManager::buildBLAS(const std::vector<MeshData>& meshes) {
    uint32_t blasIndex = static_cast<uint32_t>(m_blas.size());

    size_t totalVertices = 0;
    size_t totalIndices = 0;
    for (const auto& mesh : meshes) {
        totalVertices += mesh.positions.size();
        totalIndices += mesh.indices.size();
    }

    std::vector<float> vertices;
    vertices.reserve(totalVertices * 3);
    for (const auto& mesh : meshes) {
        for (const auto& pos : mesh.positions) {
            vertices.push_back(pos.x);
            vertices.push_back(pos.y);
            vertices.push_back(pos.z);
        }
    }

    VkBufferCreateInfo vbInfo{};
    vbInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    vbInfo.size = vertices.size() * sizeof(float);
    vbInfo.usage = VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR |
                   VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT_KHR;
    VkBuffer vertexBuffer;
    vkCreateBuffer(m_ctx.getDevice(), &vbInfo, nullptr, &vertexBuffer);

    VkMemoryRequirements memReqs;
    vkGetBufferMemoryRequirements(m_ctx.getDevice(), vertexBuffer, &memReqs);
    VkDeviceMemory vertexMemory;
    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memReqs.size;
    allocInfo.memoryTypeIndex = m_ctx.findMemoryType(memReqs.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    vkAllocateMemory(m_ctx.getDevice(), &allocInfo, nullptr, &vertexMemory);
    vkBindBufferMemory(m_ctx.getDevice(), vertexBuffer, vertexMemory, 0);

    void* data;
    vkMapMemory(m_ctx.getDevice(), vertexMemory, 0, vbInfo.size, 0, &data);
    memcpy(data, vertices.data(), vbInfo.size);
    vkUnmapMemory(m_ctx.getDevice(), vertexMemory);

    VkAccelerationStructureGeometryTrianglesDataKHR triangles{};
    triangles.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR;
    triangles.vertexFormat = VK_FORMAT_R32G32B32_SFLOAT;
    triangles.vertexData.deviceAddress = 0;
    triangles.maxVertex = static_cast<uint32_t>(totalVertices);

    VkAccelerationStructureGeometryKHR geometry{};
    geometry.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR;
    geometry.geometryType = VK_GEOMETRY_TYPE_TRIANGLES_KHR;
    geometry.geometry.triangles = triangles;
    geometry.flags = VK_GEOMETRY_OPAQUE_BIT_KHR;

    VkAccelerationStructureBuildGeometryInfoKHR buildInfo{};
    buildInfo.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR;
    buildInfo.type = VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;
    buildInfo.flags = VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR;
    buildInfo.geometryCount = 1;
    buildInfo.pGeometries = &geometry;

    VkAccelerationStructureBuildSizesInfoKHR sizeInfo{};
    sizeInfo.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR;
    vkext::vkGetAccelerationStructureBuildSizesKHR(m_ctx.getDevice(),
        VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,
        &buildInfo, nullptr, &sizeInfo);

    BLASHandle blas;
    createAccelerationStructure(VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR,
                               sizeInfo, blas.buffer, blas.memory, blas.as);

    m_blas.push_back(blas);
    return blasIndex;
}

void ASManager::updateBLAS(uint32_t blasIndex, const MeshData& mesh) {
    // Refit mode update
}

void ASManager::buildTLAS(uint32_t instanceCount,
                          const std::vector<VkAccelerationStructureInstanceKHR>& instances) {
    if (instances.empty()) return;

    VkBufferCreateInfo ibInfo{};
    ibInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    ibInfo.size = instances.size() * sizeof(VkAccelerationStructureInstanceKHR);
    ibInfo.usage = VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR |
                   VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT_KHR;
    VkBuffer instanceBuffer;
    vkCreateBuffer(m_ctx.getDevice(), &ibInfo, nullptr, &instanceBuffer);

    VkMemoryRequirements memReqs;
    vkGetBufferMemoryRequirements(m_ctx.getDevice(), instanceBuffer, &memReqs);

    VkMemoryAllocateInfo allocInfo{};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.allocationSize = memReqs.size;
    allocInfo.memoryTypeIndex = m_ctx.findMemoryType(memReqs.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    VkDeviceMemory instanceMemory;
    vkAllocateMemory(m_ctx.getDevice(), &allocInfo, nullptr, &instanceMemory);
    vkBindBufferMemory(m_ctx.getDevice(), instanceBuffer, instanceMemory, 0);

    void* data;
    vkMapMemory(m_ctx.getDevice(), instanceMemory, 0, ibInfo.size, 0, &data);
    memcpy(data, instances.data(), ibInfo.size);
    vkUnmapMemory(m_ctx.getDevice(), instanceMemory);

    VkBufferDeviceAddressInfo addrInfo{};
    addrInfo.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
    addrInfo.buffer = instanceBuffer;
    uint64_t instanceAddress = vkGetBufferDeviceAddress(m_ctx.getDevice(), &addrInfo);

    VkAccelerationStructureGeometryInstancesDataKHR instancesData{};
    instancesData.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR;
    instancesData.data.deviceAddress = instanceAddress;

    VkAccelerationStructureGeometryKHR geometry{};
    geometry.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR;
    geometry.geometryType = VK_GEOMETRY_TYPE_INSTANCES_KHR;
    geometry.geometry.instances = instancesData;
    geometry.flags = VK_GEOMETRY_OPAQUE_BIT_KHR;

    VkAccelerationStructureBuildGeometryInfoKHR buildInfo{};
    buildInfo.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR;
    buildInfo.type = VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;
    buildInfo.flags = VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR;
    buildInfo.geometryCount = 1;
    buildInfo.pGeometries = &geometry;

    VkAccelerationStructureBuildSizesInfoKHR sizeInfo{};
    sizeInfo.sType = VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR;
    vkext::vkGetAccelerationStructureBuildSizesKHR(m_ctx.getDevice(),
        VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,
        &buildInfo, nullptr, &sizeInfo);

    createAccelerationStructure(VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR,
                               sizeInfo, m_tlas.buffer, m_tlas.memory, m_tlas.as);

    VkBufferDeviceAddressInfo tlasAddrInfo{};
    tlasAddrInfo.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
    tlasAddrInfo.buffer = m_tlas.buffer;
    m_tlas.deviceAddress = vkGetBufferDeviceAddress(m_ctx.getDevice(), &tlasAddrInfo);
}
