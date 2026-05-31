#pragma once
#include <vulkan/vulkan.h>
#include <vector>

struct MeshData;
class VulkanContext;

struct BLASHandle {
    VkAccelerationStructureKHR as = VK_NULL_HANDLE;
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    uint64_t deviceAddress = 0;
};

struct TLASHandle {
    VkAccelerationStructureKHR as = VK_NULL_HANDLE;
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    uint64_t deviceAddress = 0;
};

class ASManager {
public:
    ASManager(const VulkanContext& ctx);
    ~ASManager();

    uint32_t buildBLAS(const std::vector<MeshData>& meshes);
    void updateBLAS(uint32_t blasIndex, const MeshData& mesh);
    void buildTLAS(uint32_t instanceCount, const std::vector<VkAccelerationStructureInstanceKHR>& instances);

    const TLASHandle& getTLAS() const { return m_tlas; }
    const BLASHandle& getBLAS(uint32_t index) const { return m_blas[index]; }
    uint32_t getBLASCount() const { return static_cast<uint32_t>(m_blas.size()); }

private:
    void createAccelerationStructure(VkAccelerationStructureTypeKHR type,
                                     VkAccelerationStructureBuildSizesInfoKHR& sizeInfo,
                                     VkBuffer& buffer, VkDeviceMemory& memory,
                                     VkAccelerationStructureKHR& as);

    const VulkanContext& m_ctx;
    std::vector<BLASHandle> m_blas;
    TLASHandle m_tlas;
};
