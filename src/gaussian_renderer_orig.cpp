// Original version// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "ga// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,V// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SH// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=find// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.282094791// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.488// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.546274215296039// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.457045799464465// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_d// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vk// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(m// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUbo// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}
// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto&// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-q// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vk// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mk// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,m// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.get// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr}// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptor// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.p// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptor// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mU// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vk// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreate// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShader// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    Vk// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipeline// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;v// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipeline// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipeline// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreate// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.color// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    Vk// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreate// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphics// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[(size_t)i];
        float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
        float cv// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[(size_t)i];
        float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
        float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
        float ct=VP[0][// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[(size_t)i];
        float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
        float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
        float ct=VP[0][1]*px+VP[1][1]*py+VP[2][1]*pz+VP[3][1];
        float dw// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[(size_t)i];
        float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
        float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
        float ct=VP[0][1]*px+VP[1][1]*py+VP[2][1]*pz+VP[3][1];
        float dw=VP[0][3]*px+VP[1][3]*py+VP[2][3]*pz+VP[3][3];
        if(dw<0.2f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[(size_t)i];
        float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
        float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
        float ct=VP[0][1]*px+VP[1][1]*py+VP[2][1]*pz+VP[3][1];
        float dw=VP[0][3]*px+VP[1][3]*py+VP[2][3]*pz+VP[3][3];
        if(dw<0.2f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float ndcX=cv/dw,ndcY=ct/dw;
        if(ndcX<-1.3// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[(size_t)i];
        float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
        float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
        float ct=VP[0][1]*px+VP[1][1]*py+VP[2][1]*pz+VP[3][1];
        float dw=VP[0][3]*px+VP[1][3]*py+VP[2][3]*pz+VP[3][3];
        if(dw<0.2f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float ndcX=cv/dw,ndcY=ct/dw;
        if(ndcX<-1.3f||ndcX>1.3f// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[(size_t)i];
        float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
        float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
        float ct=VP[0][1]*px+VP[1][1]*py+VP[2][1]*pz+VP[3][1];
        float dw=VP[0][3]*px+VP[1][3]*py+VP[2][3]*pz+VP[3][3];
        if(dw<0.2f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float ndcX=cv/dw,ndcY=ct/dw;
        if(ndcX<-1.3f||ndcX>1.3f||ndcY<-1.3f||ndcY>1.3f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[(size_t)i];
        float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
        float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
        float ct=VP[0][1]*px+VP[1][1]*py+VP[2][1]*pz+VP[3][1];
        float dw=VP[0][3]*px+VP[1][3]*py+VP[2][3]*pz+VP[3][3];
        if(dw<0.2f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float ndcX=cv/dw,ndcY=ct/dw;
        if(ndcX<-1.3f||ndcX>1.3f||ndcY<-1.3f||ndcY>1.3f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float dx=cam[0]-px,dy=cam[1]-py,dz=cam[2]-pz;
        float inv// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[(size_t)i];
        float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
        float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
        float ct=VP[0][1]*px+VP[1][1]*py+VP[2][1]*pz+VP[3][1];
        float dw=VP[0][3]*px+VP[1][3]*py+VP[2][3]*pz+VP[3][3];
        if(dw<0.2f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float ndcX=cv/dw,ndcY=ct/dw;
        if(ndcX<-1.3f||ndcX>1.3f||ndcY<-1.3f||ndcY>1.3f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float dx=cam[0]-px,dy=cam[1]-py,dz=cam[2]-pz;
        float inv=1.f/sqrtf(dx*dx+dy*dy+dz*dz);dx*=inv;dy*=inv;dz*=inv;
        float cr,cg,cb;evalSH(dx,dy,dz,r.sh_dc,r// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[(size_t)i];
        float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
        float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
        float ct=VP[0][1]*px+VP[1][1]*py+VP[2][1]*pz+VP[3][1];
        float dw=VP[0][3]*px+VP[1][3]*py+VP[2][3]*pz+VP[3][3];
        if(dw<0.2f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float ndcX=cv/dw,ndcY=ct/dw;
        if(ndcX<-1.3f||ndcX>1.3f||ndcY<-1.3f||ndcY>1.3f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float dx=cam[0]-px,dy=cam[1]-py,dz=cam[2]-pz;
        float inv=1.f/sqrtf(dx*dx+dy*dy+dz*dz);dx*=inv;dy*=inv;dz*=inv;
        float cr,cg,cb;evalSH(dx,dy,dz,r.sh_dc,r.sh_rest,cr,cg,cb);
        float alpha=1.f/(1.f+// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[(size_t)i];
        float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
        float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
        float ct=VP[0][1]*px+VP[1][1]*py+VP[2][1]*pz+VP[3][1];
        float dw=VP[0][3]*px+VP[1][3]*py+VP[2][3]*pz+VP[3][3];
        if(dw<0.2f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float ndcX=cv/dw,ndcY=ct/dw;
        if(ndcX<-1.3f||ndcX>1.3f||ndcY<-1.3f||ndcY>1.3f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float dx=cam[0]-px,dy=cam[1]-py,dz=cam[2]-pz;
        float inv=1.f/sqrtf(dx*dx+dy*dy+dz*dz);dx*=inv;dy*=inv;dz*=inv;
        float cr,cg,cb;evalSH(dx,dy,dz,r.sh_dc,r.sh_rest,cr,cg,cb);
        float alpha=1.f/(1.f+expf(-r.opacity));
        float vx// Original version before Stage 1 optimizations (36 FPS, correct rendering)
// This version uses single-threaded processing and std::sort

#include "gaussian_renderer.h"
#include "shaders/shaders.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>

namespace {
static constexpr uint32_t HV=VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT|VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

uint32_t findMT(VulkanContext& c,uint32_t bits,VkMemoryPropertyFlags p){
    VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(c.getPhysicalDevice(),&mp);
    for(uint32_t i=0;i<mp.memoryTypeCount;i++)if((bits&(1<<i))&&((mp.memoryTypes[i].propertyFlags&p)==p))return i;
    return 0;}
void mkBuf(VulkanContext& c,VkDeviceSize sz,VkBufferUsageFlags u,VkBuffer& b,VkDeviceMemory& m){
    auto d=c.getDevice();VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bi.size=sz;bi.usage=u;bi.sharingMode=VK_SHARING_MODE_EXCLUSIVE;vkCreateBuffer(d,&bi,nullptr,&b);
    VkMemoryRequirements mr;vkGetBufferMemoryRequirements(d,b,&mr);VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};ai.allocationSize=mr.size;ai.memoryTypeIndex=findMT(c,mr.memoryTypeBits,HV);vkAllocateMemory(d,&ai,nullptr,&m);vkBindBufferMemory(d,b,m,0);}

// Scalar SH evaluation
static constexpr float C0=0.28209479177387814f,C1=0.4886025119029199f,S1=1.0925484305920792f,S2=0.9461746957575601f,S3=0.5462742152960396f;
static constexpr float T3=0.5900435899266435f,T4=2.890611442640554f,T5=0.4570457994644658f,T6=0.3731763325901154f,T7=1.445305721320277f;

inline void evalSH(float dx,float dy,float dz,const float* dc,const float* sh,float& cr,float& cg,float& cb){
    float xx=dx*dx,yy=dy*dy,zz=dz*dz,xy=dx*dy,yz=dy*dz,xz=dx*dz;
    cr=C0*dc[0];cg=C0*dc[1];cb=C0*dc[2];
    float c1y=C1*dy,c1z=C1*dz,c1x=C1*dx;
    cr+=-c1y*sh[0]+c1z*sh[3]-c1x*sh[6];cg+=-c1y*sh[1]+c1z*sh[4]-c1x*sh[7];cb+=-c1y*sh[2]+c1z*sh[5]-c1x*sh[8];
    float s2_xy=S1*xy,s2_yz=S1*yz,s2_zz=S2*(2.f*zz-xx-yy),s2_xz=S1*xz,s2_xxyy=S3*(xx-yy);
    cr+= s2_xy*sh[ 9]-s2_yz*sh[12]+s2_zz*sh[15]-s2_xz*sh[18]+s2_xxyy*sh[21];cg+= s2_xy*sh[10]-s2_yz*sh[13]+s2_zz*sh[16]-s2_xz*sh[19]+s2_xxyy*sh[22];cb+= s2_xy*sh[11]-s2_yz*sh[14]+s2_zz*sh[17]-s2_xz*sh[20]+s2_xxyy*sh[23];
    float t3_dy=T3*dy,t4_xy=T4*xy,t5_dy=T5*dy,t6_dz=T6*dz,t5_dx=T5*dx,t7_dz=T7*dz,t3_dx=T3*dx;
    float d3m3=t3_dy*(3.f*xx-yy),d3m2=t4_xy*dz,d3m1=t5_dy*(4.f*zz-xx-yy),d30=t6_dz*(2.f*zz-3.f*xx-3.f*yy),d3p1=t5_dx*(4.f*zz-xx-yy),d3p2=t7_dz*(xx-yy),d3p3=t3_dx*(xx-3.f*yy);
    cr+=-d3m3*sh[24]+d3m2*sh[27]-d3m1*sh[30]+d30*sh[33]-d3p1*sh[36]+d3p2*sh[39]-d3p3*sh[42];cg+=-d3m3*sh[25]+d3m2*sh[28]-d3m1*sh[31]+d30*sh[34]-d3p1*sh[37]+d3p2*sh[40]-d3p3*sh[43];cb+=-d3m3*sh[26]+d3m2*sh[29]-d3m1*sh[32]+d30*sh[35]-d3p1*sh[38]+d3p2*sh[41]-d3p3*sh[44];
    cr+=0.5f;if(cr<0.f)cr=0.f;cg+=0.5f;if(cg<0.f)cg=0.f;cb+=0.5f;if(cb<0.f)cb=0.f;
}
} // anonymous

GaussianRenderer::GaussianRenderer(VulkanContext& c,uint32_t w,uint32_t h):mCtx(c),mW(w),mH(h){}
GaussianRenderer::~GaussianRenderer(){
    auto d=mCtx.getDevice();vkDeviceWaitIdle(d);
    if(mVtxPtr)vkUnmapMemory(d,mVtxMem);
    if(mUboPtr)vkUnmapMemory(d,mUboMem);
    if(mPipe)vkDestroyPipeline(d,mPipe,nullptr);if(mLayout)vkDestroyPipelineLayout(d,mLayout,nullptr);
    if(mDSL)vkDestroyDescriptorSetLayout(d,mDSL,nullptr);if(mDP)vkDestroyDescriptorPool(d,mDP,nullptr);
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);}
}

void GaussianRenderer::loadRaw(const std::vector<RawGaussian>& raw){
    mN=(uint32_t)std::min(raw.size(),(size_t)300000);mRaw=raw;
    auto d=mCtx.getDevice();

    // Precompute cov3D
    mPre.resize(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[i];float qw=r.rot[0],qx=r.rot[1],qy=r.rot[2],qz=r.rot[3];
        float R00=1.f-2.f*(qy*qy+qz*qz),R01=2.f*(qx*qy-qw*qz),R02=2.f*(qx*qz+qw*qy);
        float R10=2.f*(qx*qy+qw*qz),R11=1.f-2.f*(qx*qx+qz*qz),R12=2.f*(qy*qz-qw*qx);
        float R20=2.f*(qx*qz-qw*qy),R21=2.f*(qy*qz+qw*qx),R22=1.f-2.f*(qx*qx+qy*qy);
        float s0=r.scale[0],s1=r.scale[1],s2=r.scale[2];
        float m00=s0*R00,m10=s0*R01,m20=s0*R02,m01=s1*R10,m11=s1*R11,m21=s1*R12,m02=s2*R20,m12=s2*R21,m22=s2*R22;
        auto& p=mPre[i];p.cov3D[0]=m00*m00+m10*m10+m20*m20;p.cov3D[1]=m00*m01+m10*m11+m20*m21;p.cov3D[2]=m00*m02+m10*m12+m20*m22;
        p.cov3D[3]=m01*m01+m11*m11+m21*m21;p.cov3D[4]=m01*m02+m11*m12+m21*m22;p.cov3D[5]=m02*m02+m12*m12+m22*m22;
    }

    // Buffers
    if(mVtxPtr){vkUnmapMemory(d,mVtxMem);mVtxPtr=nullptr;}if(mUboPtr){vkUnmapMemory(d,mUboMem);mUboPtr=nullptr;}
    if(mVtx){vkDestroyBuffer(d,mVtx,nullptr);vkFreeMemory(d,mVtxMem,nullptr);mVtx=VK_NULL_HANDLE;}
    if(mIdx){vkDestroyBuffer(d,mIdx,nullptr);vkFreeMemory(d,mIdxMem,nullptr);mIdx=VK_NULL_HANDLE;}
    if(mUbo){vkDestroyBuffer(d,mUbo,nullptr);vkFreeMemory(d,mUboMem,nullptr);mUbo=VK_NULL_HANDLE;}

    mkBuf(mCtx,mN*sizeof(GPoint),VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,mVtx,mVtxMem);
    mkBuf(mCtx,mN*sizeof(uint32_t),VK_BUFFER_USAGE_INDEX_BUFFER_BIT,mIdx,mIdxMem);
    mkBuf(mCtx,64,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,mUbo,mUboMem);
    vkMapMemory(d,mVtxMem,0,mN*sizeof(GPoint),0,&mVtxPtr);
    vkMapMemory(d,mUboMem,0,64,0,&mUboPtr);

    // Scratch
    mGp.resize(mN);
    mIndices.resize(mN);
}

void GaussianRenderer::createPipeline(VkRenderPass rp){
    auto d=mCtx.getDevice();
    VkDescriptorSetLayoutBinding lb{0,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_VERTEX_BIT,nullptr};
    VkDescriptorSetLayoutCreateInfo dlci{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};dlci.bindingCount=1;dlci.pBindings=&lb;vkCreateDescriptorSetLayout(d,&dlci,nullptr,&mDSL);
    VkDescriptorPoolSize dps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1};VkDescriptorPoolCreateInfo dpci{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};dpci.maxSets=1;dpci.poolSizeCount=1;dpci.pPoolSizes=&dps;vkCreateDescriptorPool(d,&dpci,nullptr,&mDP);
    VkDescriptorSetAllocateInfo dai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};dai.descriptorPool=mDP;dai.descriptorSetCount=1;dai.pSetLayouts=&mDSL;vkAllocateDescriptorSets(d,&dai,&mDS);
    VkDescriptorBufferInfo ubi{mUbo,0,VK_WHOLE_SIZE};VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};w.dstSet=mDS;w.dstBinding=0;w.descriptorCount=1;w.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;w.pBufferInfo=&ubi;vkUpdateDescriptorSets(d,1,&w,0,nullptr);
    VkPipelineLayoutCreateInfo plci{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};plci.setLayoutCount=1;plci.pSetLayouts=&mDSL;vkCreatePipelineLayout(d,&plci,nullptr,&mLayout);
    auto mkSM=[&](const uint32_t*cd,size_t sz){VkShaderModuleCreateInfo ci{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};ci.codeSize=sz;ci.pCode=cd;VkShaderModule sm;vkCreateShaderModule(d,&ci,nullptr,&sm);return sm;};
    auto vs=mkSM(point_cloud_vert_spv,point_cloud_vert_spv_size),fs=mkSM(point_cloud_frag_spv,point_cloud_frag_spv_size);
    VkPipelineShaderStageCreateInfo ss[]={{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_VERTEX_BIT,vs,"main",nullptr},{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_FRAGMENT_BIT,fs,"main",nullptr}};
    VkVertexInputBindingDescription vb{0,sizeof(GPoint),VK_VERTEX_INPUT_RATE_VERTEX};
    VkVertexInputAttributeDescription va[]={{0,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,pos)},{1,0,VK_FORMAT_R32G32B32A32_SFLOAT,offsetof(GPoint,color)},{2,0,VK_FORMAT_R32G32B32_SFLOAT,offsetof(GPoint,conic)},{3,0,VK_FORMAT_R32_SFLOAT,offsetof(GPoint,sigma)}};
    VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};vi.vertexBindingDescriptionCount=1;vi.pVertexBindingDescriptions=&vb;vi.vertexAttributeDescriptionCount=4;vi.pVertexAttributeDescriptions=va;
    VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};ia.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    VkViewport vp2{0,0,(float)mW,(float)mH,0,1};VkRect2D sc2{{0,0},{mW,mH}};
    VkPipelineViewportStateCreateInfo vps{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};vps.viewportCount=1;vps.pViewports=&vp2;vps.scissorCount=1;vps.pScissors=&sc2;
    VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};rs.polygonMode=VK_POLYGON_MODE_FILL;rs.cullMode=VK_CULL_MODE_NONE;rs.lineWidth=1;
    VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};ms.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo ds{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};ds.depthTestEnable=VK_FALSE;ds.depthWriteEnable=VK_FALSE;
    VkPipelineColorBlendAttachmentState cb{};cb.blendEnable=VK_TRUE;cb.srcColorBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstColorBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.colorBlendOp=VK_BLEND_OP_ADD;cb.srcAlphaBlendFactor=VK_BLEND_FACTOR_ONE;cb.dstAlphaBlendFactor=VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;cb.alphaBlendOp=VK_BLEND_OP_ADD;cb.colorWriteMask=0xF;
    VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};cbs.attachmentCount=1;cbs.pAttachments=&cb;
    VkDynamicState dyn[]={VK_DYNAMIC_STATE_VIEWPORT,VK_DYNAMIC_STATE_SCISSOR};VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};dsi.dynamicStateCount=2;dsi.pDynamicStates=dyn;
    VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};pi.stageCount=2;pi.pStages=ss;pi.pVertexInputState=&vi;pi.pInputAssemblyState=&ia;pi.pViewportState=&vps;pi.pRasterizationState=&rs;pi.pMultisampleState=&ms;pi.pDepthStencilState=&ds;pi.pColorBlendState=&cbs;pi.pDynamicState=&dsi;pi.layout=mLayout;pi.renderPass=rp;pi.subpass=0;
    vkCreateGraphicsPipelines(d,VK_NULL_HANDLE,1,&pi,nullptr,&mPipe);vkDestroyShaderModule(d,vs,nullptr);vkDestroyShaderModule(d,fs,nullptr);
}

void GaussianRenderer::render(const float* vm,const float* pm,float fx,float fy,float tx,float ty,
                               const float* cam,VkCommandBuffer cmd,VkRenderPass rp){
    if(mN==0)return;if(!mPipe)createPipeline(rp);

    // VP matrix
    glm::mat4 V,P;
    for(int c=0;c<4;c++){for(int r=0;r<4;r++){V[c][r]=vm[c*4+r];P[c][r]=pm[c*4+r];}}
    glm::mat4 VP=P*V;

    // Single-threaded processing (original version)
    std::vector<uint16_t> keys(mN);
    for(uint32_t i=0;i<mN;i++){
        auto& r=mRaw[(size_t)i];
        float px=r.pos[0],py=r.pos[1],pz=r.pos[2];
        float cv=VP[0][0]*px+VP[1][0]*py+VP[2][0]*pz+VP[3][0];
        float ct=VP[0][1]*px+VP[1][1]*py+VP[2][1]*pz+VP[3][1];
        float dw=VP[0][3]*px+VP[1][3]*py+VP[2][3]*pz+VP[3][3];
        if(dw<0.2f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float ndcX=cv/dw,ndcY=ct/dw;
        if(ndcX<-1.3f||ndcX>1.3f||ndcY<-1.3f||ndcY>1.3f){mGp[(size_t)i].sigma=0.f;keys[i]=0;continue;}
        float dx=cam[0]-px,dy=cam[1]-py,dz=cam[2]-pz;
        float inv=1.f/sqrtf(dx*dx+dy*dy+dz*dz);dx*=inv;dy*=inv;dz*=inv;
        float cr,cg,cb;evalSH(dx,dy,dz,r.sh_dc,r.sh_rest,cr,cg,cb);
        float alpha=1.f/(1.f+expf(-r.opacity));
        float vx=vm[0]*px+vm[4]*py+vm[8]*pz+vm[12];
        float vy=vm[