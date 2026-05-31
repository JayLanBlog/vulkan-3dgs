#pragma once
#include <vulkan/vulkan.h>

// Vulkan extension function pointers
namespace vkext {
    // Ray tracing extensions
    extern PFN_vkCreateAccelerationStructureKHR vkCreateAccelerationStructureKHR;
    extern PFN_vkDestroyAccelerationStructureKHR vkDestroyAccelerationStructureKHR;
    extern PFN_vkGetAccelerationStructureBuildSizesKHR vkGetAccelerationStructureBuildSizesKHR;
    extern PFN_vkBuildAccelerationStructuresKHR vkBuildAccelerationStructuresKHR;
    extern PFN_vkCmdBuildAccelerationStructuresKHR vkCmdBuildAccelerationStructuresKHR;
    extern PFN_vkGetBufferDeviceAddressKHR vkGetBufferDeviceAddressKHR;
    extern PFN_vkCmdTraceRaysKHR vkCmdTraceRaysKHR;
    extern PFN_vkGetAccelerationStructureDeviceAddressKHR vkGetAccelerationStructureDeviceAddressKHR;

    // Load all extension functions
    void loadExtensions(VkDevice device);
}
