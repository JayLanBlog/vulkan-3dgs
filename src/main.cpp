#define NOMINMAX
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "core/vulkan_context.h"
#include "core/swapchain.h"
#include "core/command_buffer.h"
#include "scene/mesh_loader.h"
#include "gaussian_renderer.h"
#include "shaders/shaders.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_vulkan.h"

#include <iostream>
#include <memory>
#include <vector>
#include <chrono>
#include <string>
#include <cmath>
#include <cstring>
#include <windows.h>
#include <algorithm>
#include <fstream>
#include <cstdio>
// GDI+ needs min/max, but NOMINMAX blocks them. Temporarily provide them.
namespace gdiplus_fix { template<typename T> const T& gmin(const T&a,const T&b){return a<b?a:b;} template<typename T> const T& gmax(const T&a,const T&b){return a<b?b:a;} }
#define min gdiplus_fix::gmin
#define max gdiplus_fix::gmax
#include <gdiplus.h>
#undef min
#undef max
#pragma comment(lib, "gdiplus.lib")

// ─── Vulkan Screenshot Helper ────────────────────────────────────────
static ULONG_PTR gdiplusToken = 0;
static void initGDIPlus() {
    Gdiplus::GdiplusStartupInput si; Gdiplus::GdiplusStartup(&gdiplusToken, &si, nullptr);
}
static void shutdownGDIPlus() { if (gdiplusToken) Gdiplus::GdiplusShutdown(gdiplusToken); }

static VkBuffer gCapBuf = VK_NULL_HANDLE;
static VkDeviceMemory gCapMem = VK_NULL_HANDLE;
static VkCommandPool gCapPool = VK_NULL_HANDLE;

static void initVulkanCapture(VulkanContext& ctx, uint32_t w, uint32_t h) {
    auto d = ctx.getDevice();
    VkDeviceSize sz = w * h * 4;
    VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
    bi.size = sz; bi.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    vkCreateBuffer(d, &bi, nullptr, &gCapBuf);
    VkMemoryRequirements mr; vkGetBufferMemoryRequirements(d, gCapBuf, &mr);
    VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
    ai.allocationSize = mr.size;
    ai.memoryTypeIndex = ctx.findMemoryType(mr.memoryTypeBits,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
    vkAllocateMemory(d, &ai, nullptr, &gCapMem);
    vkBindBufferMemory(d, gCapBuf, gCapMem, 0);
    VkCommandPoolCreateInfo pi{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
    pi.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
    pi.queueFamilyIndex = ctx.getGraphicsQueueFamily();
    vkCreateCommandPool(d, &pi, nullptr, &gCapPool);
}

// Minimal BMP writer (no dependencies)
static void writeBMP(const char* filename, const uint8_t* rgba, uint32_t w, uint32_t h) {
    FILE* f = fopen(filename, "wb");
    if (!f) return;
    uint32_t rowSize = ((w * 3 + 3) / 4) * 4;
    uint32_t imgSize = rowSize * h;
    uint32_t fileSize = 54 + imgSize;
    uint8_t hdr[54] = {};
    hdr[0] = 'B'; hdr[1] = 'M';
    uint32_t fs = fileSize; memcpy(hdr + 2, &fs, 4);
    uint32_t off = 54; memcpy(hdr + 10, &off, 4);
    uint32_t hdrsz = 40; memcpy(hdr + 14, &hdrsz, 4);
    memcpy(hdr + 18, &w, 4);
    memcpy(hdr + 22, &h, 4);
    hdr[26] = 1; hdr[28] = 24;
    fwrite(hdr, 1, 54, f);
    std::vector<uint8_t> row(rowSize);
    for (uint32_t y = 0; y < h; y++) {
        const uint8_t* src = rgba + ((h - 1 - y) * w) * 4; // flip Y
        for (uint32_t x = 0; x < w; x++) {
            row[x * 3 + 0] = src[x * 4 + 2]; // B
            row[x * 3 + 1] = src[x * 4 + 1]; // G
            row[x * 3 + 2] = src[x * 4 + 0]; // R
        }
        fwrite(row.data(), 1, rowSize, f);
    }
    fclose(f);
}

static void saveCaptureToFile(const char* filename, VulkanContext& ctx, Swapchain& sc) {
    auto d = ctx.getDevice();
    auto ext = sc.getExtent();
    void* data;
    vkMapMemory(d, gCapMem, 0, ext.width * ext.height * 4, 0, &data);
    char bmpFile[512];
    snprintf(bmpFile, sizeof(bmpFile), "%s.bmp", filename);
    writeBMP(bmpFile, (const uint8_t*)data, ext.width, ext.height);
    vkUnmapMemory(d, gCapMem);
    // Convert BMP to PNG
    CLSID pngClsid;
    {
        UINT num = 0, size = 0;
        Gdiplus::GetImageEncodersSize(&num, &size);
        Gdiplus::ImageCodecInfo* info = (Gdiplus::ImageCodecInfo*)malloc(size);
        Gdiplus::GetImageEncoders(num, size, info);
        for (UINT i = 0; i < num; i++) {
            if (wcscmp(info[i].MimeType, L"image/png") == 0) { pngClsid = info[i].Clsid; break; }
        }
        free(info);
    }
    wchar_t wbmp[512], wpng[512];
    MultiByteToWideChar(CP_ACP, 0, bmpFile, -1, wbmp, 512);
    MultiByteToWideChar(CP_ACP, 0, filename, -1, wpng, 512);
    Gdiplus::Image img(wbmp);
    img.Save(wpng, &pngClsid, nullptr);
    DeleteFileA(bmpFile);
    std::printf("  [CAP] %s (%ux%u)\n", filename, ext.width, ext.height);
}

constexpr int FLIGHT = 2;

// ─── Vertex / UBO ────────────────────────────────────────────────────
struct Vertex {
    glm::vec3 pos, nrm, col;
    glm::vec2 offset;
    static VkVertexInputBindingDescription binding() {
        return {0, sizeof(Vertex), VK_VERTEX_INPUT_RATE_VERTEX};
    }
    static std::vector<VkVertexInputAttributeDescription> attrs() {
        return {
            {0, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, pos)},
            {1, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, nrm)},
            {2, 0, VK_FORMAT_R32G32B32_SFLOAT, offsetof(Vertex, col)},
            {3, 0, VK_FORMAT_R32G32_SFLOAT, offsetof(Vertex, offset)}
        };
    }
};

struct UBO {
    glm::mat4 model, view, proj;
    glm::vec4 baseColor;
    glm::vec4 material;
    glm::vec4 lightDir;
    glm::vec4 cameraPos;
    glm::vec4 lightColor;
    glm::vec4 fillLight;
    glm::vec4 rimLight;
    glm::vec4 options;
};

// ─── Material Preset ─────────────────────────────────────────────────
struct MaterialPreset {
    const char* name;
    float baseColor[3];
    float metallic;
    float roughness;
    float ao;
};

const MaterialPreset MATERIAL_PRESETS[] = {
    {"Custom", {0.2f, 0.7f, 0.9f}, 0.0f, 0.5f, 1.0f},
    {"Ceramic (Bunny)", {0.95f, 0.95f, 0.9f}, 0.0f, 0.3f, 1.0f},
    {"Metal (Dragon)", {0.72f, 0.73f, 0.72f}, 0.9f, 0.2f, 1.0f},
    {"Gold", {1.0f, 0.78f, 0.34f}, 1.0f, 0.15f, 1.0f},
    {"Copper", {0.95f, 0.64f, 0.54f}, 0.95f, 0.25f, 1.0f},
    {"Stone", {0.5f, 0.5f, 0.48f}, 0.0f, 0.9f, 1.0f},
    {"Plastic", {0.9f, 0.2f, 0.2f}, 0.0f, 0.1f, 1.0f},
    {"Matte Black", {0.05f, 0.05f, 0.05f}, 0.1f, 0.95f, 1.0f},
};
const int NUM_PRESETS = sizeof(MATERIAL_PRESETS) / sizeof(MATERIAL_PRESETS[0]);

// ─── Params ─────────────────────────────────────────────────────────
struct Params {
    float baseColor[3] = {0.2f, 0.7f, 0.9f};
    float metallic = 0.0f, roughness = 0.5f, ao = 1.0f;
    float lightDir[3] = {0.5f, 1.0f, 0.3f};
    float ambient = 0.15f;
    float fov = 45.0f, nearP = 0.01f, farP = 100.0f;
    char path[512] = "cube.ply";
    bool reload = false;
    bool showAABB = false;
    int materialPreset = 0;
    float lightIntensity = 1.0f;
    float fillIntensity = 0.3f;
    float rimIntensity = 0.5f;
    bool showGrid = true;
    float gridScale = 2.0f;
    bool showWireframe = false;
    int debugMode = 0;
};

// ─── Detect 3DGS ─────────────────────────────────────────────────────
static bool is3DGSFile(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    std::string line;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.find("f_dc_0") != std::string::npos) return true;
        if (line.find("end_header") != std::string::npos) break;
    }
    return false;
}

// ─── Mesh Renderer (for traditional meshes) ──────────────────────────
class MeshRenderer {
public:
    VulkanContext& ctx;
    VkPipeline p = VK_NULL_HANDLE;
    VkPipelineLayout pl = VK_NULL_HANDLE;
    VkDescriptorSetLayout dsl = VK_NULL_HANDLE;
    VkDescriptorSet ds = VK_NULL_HANDLE;
    VkDescriptorPool pool = VK_NULL_HANDLE;
    VkBuffer vb = VK_NULL_HANDLE, ib = VK_NULL_HANDLE, ub = VK_NULL_HANDLE;
    VkDeviceMemory vbm = VK_NULL_HANDLE, ibm = VK_NULL_HANDLE, ubm = VK_NULL_HANDLE;
    uint32_t ic = 0;
    MeshData m;
    glm::vec3 off{0}, pc{0, 0, 3};
    float s = 1, ry = 0, rx = 0;

    MeshRenderer(VulkanContext& c, const std::string& path, VkRenderPass rp) : ctx(c) { load(path, rp); }
    ~MeshRenderer() { clr(); }

    void load(const std::string& path, VkRenderPass rp) { clr();
        m = MeshLoader::loadPLY(path);
        std::cout << "  " << m.positions.size() << "v " << m.indices.size() / 3 << "t" << std::endl;
        if (m.normals.empty() || m.normals.size() < m.positions.size()) cn();
        cb(); cu(); cd(); cp(rp);
        auto c = (m.boundingBox.min + m.boundingBox.max) * 0.5f;
        auto sz = m.boundingBox.max - m.boundingBox.min;
        off = -c;
        float x = glm::max(glm::max(sz.x, sz.y), sz.z);
        s = x < 0.0001f ? 20000 : 2.0f / x;
    }

    void clr() {
        auto d = ctx.getDevice();
        if (p) vkDestroyPipeline(d, p, nullptr);
        if (pl) vkDestroyPipelineLayout(d, pl, nullptr);
        if (dsl) vkDestroyDescriptorSetLayout(d, dsl, nullptr);
        if (pool) vkDestroyDescriptorPool(d, pool, nullptr);
        if (vb) vkDestroyBuffer(d, vb, nullptr);
        if (ib) vkDestroyBuffer(d, ib, nullptr);
        if (ub) vkDestroyBuffer(d, ub, nullptr);
        if (vbm) vkFreeMemory(d, vbm, nullptr);
        if (ibm) vkFreeMemory(d, ibm, nullptr);
        if (ubm) vkFreeMemory(d, ubm, nullptr);
        p = VK_NULL_HANDLE; pl = VK_NULL_HANDLE; dsl = VK_NULL_HANDLE;
        ds = VK_NULL_HANDLE; pool = VK_NULL_HANDLE;
        vb = VK_NULL_HANDLE; ib = VK_NULL_HANDLE; ub = VK_NULL_HANDLE;
        vbm = VK_NULL_HANDLE; ibm = VK_NULL_HANDLE; ubm = VK_NULL_HANDLE;
        ic = 0;
    }

    void cn() {
        size_t n = m.positions.size();
        m.normals.assign(n, glm::vec3(0));
        for (size_t i = 0; i + 2 < m.indices.size(); i += 3) {
            uint32_t a = m.indices[i], b = m.indices[i + 1], c = m.indices[i + 2];
            if (a >= n || b >= n || c >= n) continue;
            auto e1 = m.positions[b] - m.positions[a], e2 = m.positions[c] - m.positions[a];
            if (glm::length(glm::cross(e1, e2)) < 1e-10f) continue;
            auto N = glm::normalize(glm::cross(e1, e2));
            m.normals[a] += N; m.normals[b] += N; m.normals[c] += N;
        }
        for (auto& nm : m.normals) {
            float l = glm::length(nm);
            nm = l > 0.0001f ? nm / l : glm::vec3(0, 0, 1);
        }
    }

    void cb() {
        size_t vn = m.positions.size();
        std::vector<Vertex> vs(vn);
        for (size_t i = 0; i < vn; ++i) {
            vs[i].pos = m.positions[i]; vs[i].nrm = m.normals[i];
            vs[i].col = m.hasColors && i < m.colors.size() ? m.colors[i] : glm::vec3(1.0f);
            vs[i].offset = i < m.offsets.size() ? m.offsets[i] : glm::vec2(0);
        }
        VkDeviceSize vsz = vs.size() * sizeof(Vertex), isz = m.indices.size() * 4;
        cbf(vsz, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, vb, vbm); up(vbm, vs.data(), vsz);
        if (isz > 0) { cbf(isz, VK_BUFFER_USAGE_INDEX_BUFFER_BIT, ib, ibm); up(ibm, m.indices.data(), isz); }
        ic = (uint32_t)m.indices.size();
    }
    void cu() { cbf(sizeof(UBO), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, ub, ubm); }
    void cd() {
        auto d = ctx.getDevice();
        VkDescriptorSetLayoutBinding lb{0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1,
            VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
        VkDescriptorSetLayoutCreateInfo li{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        li.bindingCount = 1; li.pBindings = &lb;
        vkCreateDescriptorSetLayout(d, &li, nullptr, &dsl);
        VkDescriptorPoolSize ps{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1};
        VkDescriptorPoolCreateInfo pi{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
        pi.maxSets = 1; pi.poolSizeCount = 1; pi.pPoolSizes = &ps;
        vkCreateDescriptorPool(d, &pi, nullptr, &pool);
        VkDescriptorSetAllocateInfo ai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
        ai.descriptorPool = pool; ai.descriptorSetCount = 1; ai.pSetLayouts = &dsl;
        vkAllocateDescriptorSets(d, &ai, &ds);
        VkDescriptorBufferInfo bi{ub, 0, sizeof(UBO)};
        VkWriteDescriptorSet w{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
        w.dstSet = ds; w.dstBinding = 0; w.descriptorCount = 1;
        w.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER; w.pBufferInfo = &bi;
        vkUpdateDescriptorSets(d, 1, &w, 0, nullptr);
    }
    void cp(VkRenderPass rp) {
        auto d = ctx.getDevice();
        VkShaderModule v = mks(vertex_spv, vertex_spv_size);
        VkShaderModule f = mks(fragment_spv, fragment_spv_size);
        VkPipelineShaderStageCreateInfo ss[] = {
            {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, nullptr, 0, VK_SHADER_STAGE_VERTEX_BIT, v, "main", nullptr},
            {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, nullptr, 0, VK_SHADER_STAGE_FRAGMENT_BIT, f, "main", nullptr}
        };
        auto b = Vertex::binding(); auto a = Vertex::attrs();
        VkPipelineVertexInputStateCreateInfo vi{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
        vi.vertexBindingDescriptionCount = 1; vi.pVertexBindingDescriptions = &b;
        vi.vertexAttributeDescriptionCount = (uint32_t)a.size(); vi.pVertexAttributeDescriptions = a.data();
        VkPipelineInputAssemblyStateCreateInfo ia{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
        ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        VkViewport vp{0, 0, 1280, 720, 0, 1};
        VkRect2D sc{{0, 0}, {1280, 720}};
        VkPipelineViewportStateCreateInfo vs2{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
        vs2.viewportCount = 1; vs2.pViewports = &vp; vs2.scissorCount = 1; vs2.pScissors = &sc;
        VkPipelineRasterizationStateCreateInfo rs{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
        rs.polygonMode = VK_POLYGON_MODE_FILL; rs.cullMode = VK_CULL_MODE_BACK_BIT;
        rs.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE; rs.lineWidth = 1;
        VkPipelineMultisampleStateCreateInfo ms{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
        ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        VkPipelineDepthStencilStateCreateInfo ds2{VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
        ds2.depthTestEnable = VK_TRUE; ds2.depthWriteEnable = VK_TRUE; ds2.depthCompareOp = VK_COMPARE_OP_LESS;
        VkPipelineColorBlendAttachmentState cb2{};
        cb2.colorWriteMask = 0xF;
        VkPipelineColorBlendStateCreateInfo cbs{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
        cbs.attachmentCount = 1; cbs.pAttachments = &cb2;
        VkDynamicState dyn[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
        VkPipelineDynamicStateCreateInfo dsi{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
        dsi.dynamicStateCount = 2; dsi.pDynamicStates = dyn;
        VkPipelineLayoutCreateInfo pl2{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        pl2.setLayoutCount = 1; pl2.pSetLayouts = &dsl;
        vkCreatePipelineLayout(d, &pl2, nullptr, &pl);
        VkGraphicsPipelineCreateInfo pi{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
        pi.stageCount = 2; pi.pStages = ss;
        pi.pVertexInputState = &vi; pi.pInputAssemblyState = &ia;
        pi.pViewportState = &vs2; pi.pRasterizationState = &rs;
        pi.pMultisampleState = &ms; pi.pDepthStencilState = &ds2;
        pi.pColorBlendState = &cbs; pi.pDynamicState = &dsi;
        pi.layout = pl; pi.renderPass = rp; pi.subpass = 0;
        vkCreateGraphicsPipelines(d, VK_NULL_HANDLE, 1, &pi, nullptr, &p);
        vkDestroyShaderModule(d, v, nullptr); vkDestroyShaderModule(d, f, nullptr);
    }
    void updateUBO(const glm::mat4& v, const glm::mat4& pr, const Params& pa, const glm::vec3& camPos) {
        UBO u;
        u.model = glm::translate(glm::mat4(1), off) * glm::scale(glm::mat4(1), glm::vec3(s));
        u.view = v; u.proj = pr;
        u.baseColor = glm::vec4(pa.baseColor[0], pa.baseColor[1], pa.baseColor[2], 1);
        u.material = glm::vec4(pa.metallic, pa.roughness, pa.ao, m.hasColors ? 1.0f : 0.0f);
        u.lightDir = glm::vec4(glm::normalize(glm::vec3(pa.lightDir[0], pa.lightDir[1], pa.lightDir[2])), pa.ambient);
        u.cameraPos = glm::vec4(camPos, 0);
        u.lightColor = glm::vec4(1.0f, 0.98f, 0.95f, pa.lightIntensity);
        u.fillLight = glm::vec4(-0.5f, 0.3f, -0.5f, pa.fillIntensity);
        u.rimLight = glm::vec4(-0.3f, 0.8f, 0.5f, pa.rimIntensity);
        u.options = glm::vec4(pa.showGrid ? 1.0f : 0.0f, pa.gridScale,
                              pa.showWireframe ? 1.0f : 0.0f, (float)pa.debugMode);
        up(ubm, &u, sizeof(UBO));
    }
    void record(VkCommandBuffer cb, VkExtent2D e) {
        if (!ic || !p || !vb || !ib) return;
        VkDeviceSize o = 0;
        vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, p);
        vkCmdBindVertexBuffers(cb, 0, 1, &vb, &o);
        vkCmdBindIndexBuffer(cb, ib, 0, VK_INDEX_TYPE_UINT32);
        vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, pl, 0, 1, &ds, 0, nullptr);
        VkViewport vp{0, (float)e.height, (float)e.width, -(float)e.height, 0, 1};
        VkRect2D sc{{0, 0}, e};
        vkCmdSetViewport(cb, 0, 1, &vp); vkCmdSetScissor(cb, 0, 1, &sc);
        vkCmdDrawIndexed(cb, ic, 1, 0, 0, 0);
    }
private:
    static constexpr VkMemoryPropertyFlags H = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
    void cbf(VkDeviceSize sz, VkBufferUsageFlags u, VkBuffer& b, VkDeviceMemory& m) {
        auto d = ctx.getDevice();
        VkBufferCreateInfo bi{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
        bi.size = sz; bi.usage = u;
        vkCreateBuffer(d, &bi, nullptr, &b);
        VkMemoryRequirements mr; vkGetBufferMemoryRequirements(d, b, &mr);
        VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        ai.allocationSize = mr.size; ai.memoryTypeIndex = ctx.findMemoryType(mr.memoryTypeBits, H);
        vkAllocateMemory(d, &ai, nullptr, &m); vkBindBufferMemory(d, b, m, 0);
    }
    void up(VkDeviceMemory m, const void* d, VkDeviceSize sz) {
        void* p; vkMapMemory(ctx.getDevice(), m, 0, sz, 0, &p);
        memcpy(p, d, (size_t)sz); vkUnmapMemory(ctx.getDevice(), m);
    }
    VkShaderModule mks(const uint32_t* c, size_t sz) {
        VkShaderModuleCreateInfo si{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
        si.codeSize = sz; si.pCode = c; VkShaderModule sm;
        vkCreateShaderModule(ctx.getDevice(), &si, nullptr, &sm); return sm;
    }
};



// ─── Frame ──────────────────────────────────────────────────────────
struct Frame {
    VkSemaphore imgAvail = VK_NULL_HANDLE, done = VK_NULL_HANDLE;
    VkFence fence = VK_NULL_HANDLE;
};

// ─── App ─────────────────────────────────────────────────────────────
class App {
public:
    Params pp;
    glm::vec3 cp2{0, 0, 3};
    float d = 3, t = 0, p2 = 0.5f;
    bool dr = false;
    double lx = 0, ly = 0;
    bool use3DGS = false;
    int gsNumGaussians = 0;

    App(GLFWwindow* w, const std::string& ppath) : mw(w) {
        mC = std::make_unique<VulkanContext>(w);
        mS = std::make_unique<Swapchain>(*mC);
        mB = std::make_unique<CommandBuffer>(*mC, FLIGHT);

        auto ext = mS->getExtent();
        mGS = std::make_unique<GaussianRenderer>(*mC, ext.width, ext.height);

        crp(); cdp(); cfb(); cfr();
        strcpy_s(pp.path, ppath.c_str());

        loadFile(ppath);

        initImGui();
        std::cout << " Ok " << ext.width << "x" << ext.height << std::endl;

        glfwSetWindowUserPointer(w, this);
        ImGui_ImplGlfw_InstallCallbacks(mw);
        glfwSetWindowUserPointer(mw, this);
        glfwSetCursorPosCallback(mw, ccb);
        glfwSetMouseButtonCallback(mw, mcb);
        glfwSetScrollCallback(mw, scb);
    }

    ~App() {
        if (!mC || !mC->getDevice()) return;
        vkDeviceWaitIdle(mC->getDevice());
        ImGui_ImplVulkan_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        if (mImguiPool) vkDestroyDescriptorPool(mC->getDevice(), mImguiPool, nullptr);
        mGS.reset();
        mM.reset();
        for (int i = 0; i < FLIGHT; ++i) dfr(i);
        if (mDV) vkDestroyImageView(mC->getDevice(), mDV, nullptr);
        if (mDI) vkDestroyImage(mC->getDevice(), mDI, nullptr);
        if (mDM) vkFreeMemory(mC->getDevice(), mDM, nullptr);
        for (auto fb : mFB) if (fb) vkDestroyFramebuffer(mC->getDevice(), fb, nullptr);
        if (mRP) vkDestroyRenderPass(mC->getDevice(), mRP, nullptr);
    }

    void loadFile(const std::string& path) {
        if (is3DGSFile(path)) {
            use3DGS = true;
            auto raw = MeshLoader::load3DGSRaw(path);
            gsNumGaussians = (int)raw.size();
            mGS->loadRaw(raw);
        } else {
            use3DGS = false;
            mM = std::make_unique<MeshRenderer>(*mC, path, mRP);
            autoDetectMaterial(path.c_str());
        }
    }

    void reloadFile() {
        vkDeviceWaitIdle(mC->getDevice());
        std::string path(pp.path);
        if (use3DGS) {
            auto raw = MeshLoader::load3DGSRaw(path);
            gsNumGaussians = (int)raw.size();
            mGS->loadRaw(raw);
        } else {
            mM.reset();
            mM = std::make_unique<MeshRenderer>(*mC, path, mRP);
            autoDetectMaterial(path.c_str());
        }
        std::cout << "  Reloaded OK" << std::endl;
    }

    void autoDetectMaterial(const char* path) {
        std::string name(path);
        std::transform(name.begin(), name.end(), name.begin(), ::tolower);
        if (name.find("bunny")    != std::string::npos ||
            name.find("buddha")   != std::string::npos) pp.materialPreset = 1;
        else if (name.find("dragon")   != std::string::npos ||
                 name.find("armadillo") != std::string::npos) pp.materialPreset = 2;
        else if (name.find("cube")    != std::string::npos ||
                 name.find("sphere")  != std::string::npos) pp.materialPreset = 6;
        else pp.materialPreset = 0;
        applyMaterialPreset();
    }

    void applyMaterialPreset() {
        if (pp.materialPreset >= 0 && pp.materialPreset < NUM_PRESETS) {
            const auto& preset = MATERIAL_PRESETS[pp.materialPreset];
            pp.baseColor[0] = preset.baseColor[0];
            pp.baseColor[1] = preset.baseColor[1];
            pp.baseColor[2] = preset.baseColor[2];
            pp.metallic = preset.metallic;
            pp.roughness = preset.roughness;
            pp.ao = preset.ao;
        }
    }

    void tick() {
        Frame& f = mFr[mCu];
        if (glfwWindowShouldClose(mw)) return;

        VkResult wr = vkWaitForFences(mC->getDevice(), 1, &f.fence, VK_TRUE, 5000000000ULL);
        if (wr == VK_TIMEOUT) { rcf(mCu); mCu = (mCu + 1) % FLIGHT; return; }
        if (wr != VK_SUCCESS) { mCu = (mCu + 1) % FLIGHT; return; }
        vkResetFences(mC->getDevice(), 1, &f.fence);

        uint32_t ii;
        VkResult r = vkAcquireNextImageKHR(mC->getDevice(), mS->get(), UINT64_MAX, f.imgAvail, VK_NULL_HANDLE, &ii);
        mLastII = ii;
        if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR) { rcf(mCu); mCu = (mCu + 1) % FLIGHT; return; }
        if (ii >= mFB.size()) { rcf(mCu); mCu = (mCu + 1) % FLIGHT; return; }

        if (pp.reload) { pp.reload = false; reloadFile(); }

        float asp = (float)mS->getExtent().width / (float)mS->getExtent().height;
        auto proj = glm::perspective(glm::radians(pp.fov), asp, pp.nearP, pp.farP);
        proj[1][1] *= -1;
        auto view = glm::lookAt(cp2, glm::vec3(0), glm::vec3(0, 1, 0));

        ImGui_ImplVulkan_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        buildGUI();

        VkCommandBuffer cb = mB->getBuffer(mCu);
        vkResetCommandBuffer(cb, 0);
        VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
        bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        vkBeginCommandBuffer(cb, &bi);

        VkRenderPassBeginInfo rp2{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO};
        rp2.renderPass = mRP;
        rp2.framebuffer = mFB[ii];
        rp2.renderArea.extent = mS->getExtent();
        VkClearValue cvs[] = {{0.15f, 0.15f, 0.18f, 1.0f}, {1.0f, 0}};
        rp2.clearValueCount = 2; rp2.pClearValues = cvs;
        vkCmdBeginRenderPass(cb, &rp2, VK_SUBPASS_CONTENTS_INLINE);

        if (use3DGS) {
            float fovRad = glm::radians(pp.fov);
            float tanFovY = tanf(fovRad * 0.5f);
            float tanFovX = tanFovY * (float)mS->getExtent().width / (float)mS->getExtent().height;
            float focalY = (float)mS->getExtent().height / (2.0f * tanFovY);
            float focalX = (float)mS->getExtent().width / (2.0f * tanFovX);

            float vm[16], pm[16], camArr[3];
            for(int c=0;c<4;c++) for(int r=0;r<4;r++){ vm[c*4+r]=view[c][r]; pm[c*4+r]=proj[c][r]; }
            camArr[0]=cp2.x; camArr[1]=cp2.y; camArr[2]=cp2.z;
            mGS->render(vm, pm, focalX, focalY, tanFovX, tanFovY, camArr, cb, mRP);
        } else {
            // Traditional mesh rendering
            if (mM) {
                mM->pc = cp2;
                mM->updateUBO(view, proj, pp, cp2);
                mM->record(cb, mS->getExtent());
            }
        }

        ImGui::Render();
        ImDrawData* drawData = ImGui::GetDrawData();
        if (drawData && drawData->DisplaySize.x > 0 && drawData->DisplaySize.y > 0) {
            ImGui_ImplVulkan_RenderDrawData(drawData, cb);
        }

        vkCmdEndRenderPass(cb);
        vkEndCommandBuffer(cb);

        VkPipelineStageFlags ws = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        VkSubmitInfo si{VK_STRUCTURE_TYPE_SUBMIT_INFO};
        si.waitSemaphoreCount = 1; si.pWaitSemaphores = &f.imgAvail;
        si.pWaitDstStageMask = &ws;
        si.commandBufferCount = 1; si.pCommandBuffers = &cb;
        si.signalSemaphoreCount = 1; si.pSignalSemaphores = &f.done;
        vkQueueSubmit(mC->getGraphicsQueue(), 1, &si, f.fence);

        // ── Capture: copy swapchain image before present ──
        if (mCaptureRequested && gCapBuf) {
            VkCommandBufferAllocateInfo cai{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
            cai.commandPool = gCapPool; cai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY; cai.commandBufferCount = 1;
            VkCommandBuffer ccb; vkAllocateCommandBuffers(mC->getDevice(), &cai, &ccb);
            VkCommandBufferBeginInfo cbi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
            cbi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
            vkBeginCommandBuffer(ccb, &cbi);
            // Image is in COLOR_ATTACHMENT_OPTIMAL after render pass
            VkImageMemoryBarrier mb{VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
            mb.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
            mb.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
            mb.oldLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
            mb.newLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
            mb.image = mS->getImages()[ii];
            mb.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
            vkCmdPipelineBarrier(ccb, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                                  VK_PIPELINE_STAGE_TRANSFER_BIT, 0, 0, nullptr, 0, nullptr, 1, &mb);
            VkBufferImageCopy cp{};
            cp.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            cp.imageExtent = {mS->getExtent().width, mS->getExtent().height, 1};
            vkCmdCopyImageToBuffer(ccb, mS->getImages()[ii],
                                    VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, gCapBuf, 1, &cp);
            // Transition back to PRESENT_SRC
            mb.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
            mb.newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
            mb.srcAccessMask = VK_ACCESS_TRANSFER_READ_BIT;
            mb.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT;
            vkCmdPipelineBarrier(ccb, VK_PIPELINE_STAGE_TRANSFER_BIT,
                                  VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, 0, 0, nullptr, 0, nullptr, 1, &mb);
            vkEndCommandBuffer(ccb);
            VkPipelineStageFlags cws = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
            VkSubmitInfo csi{VK_STRUCTURE_TYPE_SUBMIT_INFO};
            csi.waitSemaphoreCount = 1; csi.pWaitSemaphores = &f.done;
            csi.pWaitDstStageMask = &cws;
            csi.commandBufferCount = 1; csi.pCommandBuffers = &ccb;
            vkQueueSubmit(mC->getGraphicsQueue(), 1, &csi, VK_NULL_HANDLE);
            vkQueueWaitIdle(mC->getGraphicsQueue());
            vkFreeCommandBuffers(mC->getDevice(), gCapPool, 1, &ccb);
            mCaptureRequested = false;
            mCaptureDone = true;
        }

        VkSwapchainKHR sc = mS->get();
        VkPresentInfoKHR pi{VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
        pi.waitSemaphoreCount = 1; pi.pWaitSemaphores = &f.done;
        pi.swapchainCount = 1; pi.pSwapchains = &sc; pi.pImageIndices = &ii;
        vkQueuePresentKHR(mC->getGraphicsQueue(), &pi);
        mCu = (mCu + 1) % FLIGHT;
        mFC++;
    }

    uint64_t fc() { return mFC; }
    void resetFC() { mFC = 0; }
    uint32_t lastImageIndex() const { return mLastII; }

    static void ccb(GLFWwindow* w, double x, double y) {
        ImGui_ImplGlfw_CursorPosCallback(w, x, y);
        auto* a = (App*)glfwGetWindowUserPointer(w);
        if (!a || !a->dr) return;
        ImGuiIO& io = ImGui::GetIO();
        if (io.WantCaptureMouse) return;
        a->t += (float)(x - a->lx) * 0.005f;
        a->p2 += (float)(y - a->ly) * 0.005f;
        a->p2 = glm::clamp(a->p2, 0.05f, glm::pi<float>() - 0.05f);
        a->lx = x; a->ly = y;
    }
    static void mcb(GLFWwindow* w, int btn, int act, int mods) {
        ImGui_ImplGlfw_MouseButtonCallback(w, btn, act, mods);
        auto* a = (App*)glfwGetWindowUserPointer(w);
        if (!a) return;
        ImGuiIO& io = ImGui::GetIO();
        if (io.WantCaptureMouse) return;
        a->dr = (btn == GLFW_MOUSE_BUTTON_LEFT && act == GLFW_PRESS);
    }
    static void scb(GLFWwindow* w, double x, double y) {
        ImGui_ImplGlfw_ScrollCallback(w, x, y);
        auto* a = (App*)glfwGetWindowUserPointer(w);
        if (!a) return;
        ImGuiIO& io = ImGui::GetIO();
        if (io.WantCaptureMouse) return;
        a->d *= (float)pow(0.9, y);
        a->d = glm::clamp(a->d, 0.3f, 20.0f);
    }

    uint64_t mFC = 0;
    uint32_t mLastII = 0;
    bool mCaptureRequested = false;
    bool mCaptureDone = false;
    void requestCapture() { mCaptureDone = false; mCaptureRequested = true; }
    bool captureDone() const { return mCaptureDone; }

private:
    void initImGui() {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        ImGui::StyleColorsDark();

        ImGui_ImplGlfw_InitForVulkan(mw, false);
        VkDescriptorPoolSize poolSizes[] = {{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1}};
        VkDescriptorPoolCreateInfo poolInfo{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
        poolInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
        poolInfo.maxSets = 1; poolInfo.poolSizeCount = 1; poolInfo.pPoolSizes = poolSizes;
        vkCreateDescriptorPool(mC->getDevice(), &poolInfo, nullptr, &mImguiPool);

        ImGui_ImplVulkan_InitInfo initInfo{};
        initInfo.Instance = mC->getInstance(); initInfo.PhysicalDevice = mC->getPhysicalDevice();
        initInfo.Device = mC->getDevice(); initInfo.QueueFamily = mC->getGraphicsQueueFamily();
        initInfo.Queue = mC->getGraphicsQueue();
        initInfo.DescriptorPool = mImguiPool; initInfo.RenderPass = mRP; initInfo.Subpass = 0;
        initInfo.MinImageCount = 2; initInfo.ImageCount = mS->getImageCount();
        initInfo.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
        ImGui_ImplVulkan_Init(&initInfo);
        ImGui_ImplVulkan_CreateFontsTexture();
    }

    void buildGUI() {
        ImGui::SetNextWindowSize(ImVec2(340, 550), ImGuiCond_FirstUseEver);
        ImGui::Begin("Control Panel", nullptr, ImGuiWindowFlags_None);
        ImGui::Text("FPS: %.0f", ImGui::GetIO().Framerate);

        if (use3DGS) {
            ImGui::TextColored(ImVec4(0.2f, 1.0f, 0.2f, 1.0f), "[3D Gaussian Splatting]");
            ImGui::Text("Gaussians: %d", gsNumGaussians);
        } else {
            ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "[Traditional Mesh]");
        }
        ImGui::Separator();

        if (ImGui::CollapsingHeader("Model", ImGuiTreeNodeFlags_DefaultOpen) && !use3DGS) {
            ImGui::Text("File: %s", pp.path);
            if (ImGui::Button("Browse PLY...")) openFile();
            ImGui::SameLine();
            if (ImGui::Button("Reload")) pp.reload = true;
            if (mM) ImGui::Text("V: %zu  T: %zu", mM->m.positions.size(), mM->m.indices.size() / 3);
        }

        if (!use3DGS && ImGui::CollapsingHeader("Material", ImGuiTreeNodeFlags_DefaultOpen)) {
            const char* names[NUM_PRESETS];
            for (int i = 0; i < NUM_PRESETS; i++) names[i] = MATERIAL_PRESETS[i].name;
            if (ImGui::Combo("Preset", &pp.materialPreset, names, NUM_PRESETS)) applyMaterialPreset();
            ImGui::ColorEdit3("Base Color", pp.baseColor);
            ImGui::SliderFloat("Metallic", &pp.metallic, 0, 1, "%.2f");
            ImGui::SliderFloat("Roughness", &pp.roughness, 0, 1, "%.2f");
        }

        if (!use3DGS && ImGui::CollapsingHeader("Lighting", ImGuiTreeNodeFlags_DefaultOpen)) {
            ImGui::SliderFloat("Main Light", &pp.lightIntensity, 0, 2, "%.2f");
            ImGui::SliderFloat("Fill Light", &pp.fillIntensity, 0, 1, "%.2f");
            ImGui::SliderFloat("Rim Light", &pp.rimIntensity, 0, 1, "%.2f");
            ImGui::SliderFloat("Ambient", &pp.ambient, 0, 1, "%.2f");
        }

        if (use3DGS) {
            if (ImGui::CollapsingHeader("3DGS Controls", ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::Text("File: %s", pp.path);
                if (ImGui::Button("Browse PLY...")) openFile();
                ImGui::SameLine();
                if (ImGui::Button("Reload")) pp.reload = true;
            }
        }

        ImGui::End();
    }

    void openFile() {
        OPENFILENAMEA ofn = {sizeof(ofn)};
        ofn.lpstrFilter = "PLY\0*.ply\0All\0*.*\0";
        ofn.lpstrFile = pp.path; ofn.nMaxFile = sizeof(pp.path);
        ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
        if (GetOpenFileNameA(&ofn)) pp.reload = true;
    }

    void crp() {
        VkAttachmentDescription desc[2]{};
        desc[0].format = mS->getFormat();
        desc[0].samples = VK_SAMPLE_COUNT_1_BIT;
        desc[0].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        desc[0].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        desc[0].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        desc[0].finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        desc[1].format = VK_FORMAT_D32_SFLOAT;
        desc[1].samples = VK_SAMPLE_COUNT_1_BIT;
        desc[1].loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        desc[1].storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        desc[1].initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        desc[1].finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        VkAttachmentReference cr{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
        VkAttachmentReference dr2{1, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL};
        VkSubpassDescription sp{};
        sp.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        sp.colorAttachmentCount = 1; sp.pColorAttachments = &cr;
        sp.pDepthStencilAttachment = &dr2;
        VkRenderPassCreateInfo rp{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
        rp.attachmentCount = 2; rp.pAttachments = desc;
        rp.subpassCount = 1; rp.pSubpasses = &sp;
        vkCreateRenderPass(mC->getDevice(), &rp, nullptr, &mRP);
    }

    void cfb() {
        uint32_t n = mS->getImageCount(); mFB.resize(n);
        for (uint32_t i = 0; i < n; ++i) {
            VkImageView att[] = {mS->getImageViews()[i], mDV};
            VkFramebufferCreateInfo fb{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
            fb.renderPass = mRP; fb.attachmentCount = 2; fb.pAttachments = att;
            fb.width = mS->getExtent().width; fb.height = mS->getExtent().height; fb.layers = 1;
            vkCreateFramebuffer(mC->getDevice(), &fb, nullptr, &mFB[i]);
        }
    }

    void cdp() {
        auto d = mC->getDevice();
        VkImageCreateInfo ii{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        ii.imageType = VK_IMAGE_TYPE_2D; ii.format = VK_FORMAT_D32_SFLOAT;
        ii.extent = {mS->getExtent().width, mS->getExtent().height, 1};
        ii.mipLevels = 1; ii.arrayLayers = 1; ii.samples = VK_SAMPLE_COUNT_1_BIT;
        ii.tiling = VK_IMAGE_TILING_OPTIMAL;
        ii.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
        vkCreateImage(d, &ii, nullptr, &mDI);
        VkMemoryRequirements mr; vkGetImageMemoryRequirements(d, mDI, &mr);
        VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        ai.allocationSize = mr.size;
        ai.memoryTypeIndex = mC->findMemoryType(mr.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        vkAllocateMemory(d, &ai, nullptr, &mDM);
        vkBindImageMemory(d, mDI, mDM, 0);
        VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        vi.image = mDI; vi.viewType = VK_IMAGE_VIEW_TYPE_2D; vi.format = VK_FORMAT_D32_SFLOAT;
        vi.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        vi.subresourceRange.levelCount = 1; vi.subresourceRange.layerCount = 1;
        vkCreateImageView(d, &vi, nullptr, &mDV);
    }

    void cfr() {
        VkSemaphoreCreateInfo si{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
        VkFenceCreateInfo fi{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO, nullptr, VK_FENCE_CREATE_SIGNALED_BIT};
        for (int i = 0; i < FLIGHT; ++i) {
            vkCreateSemaphore(mC->getDevice(), &si, nullptr, &mFr[i].imgAvail);
            vkCreateSemaphore(mC->getDevice(), &si, nullptr, &mFr[i].done);
            vkCreateFence(mC->getDevice(), &fi, nullptr, &mFr[i].fence);
        }
    }
    void csf(VkFence& f) {
        VkFenceCreateInfo fi{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO, nullptr, VK_FENCE_CREATE_SIGNALED_BIT};
        vkCreateFence(mC->getDevice(), &fi, nullptr, &f);
    }
    void rcf(int s) {
        if (mFr[s].fence) vkDestroyFence(mC->getDevice(), mFr[s].fence, nullptr);
        csf(mFr[s].fence);
    }
    void dfr(int i) {
        if (mFr[i].imgAvail) vkDestroySemaphore(mC->getDevice(), mFr[i].imgAvail, nullptr);
        if (mFr[i].done) vkDestroySemaphore(mC->getDevice(), mFr[i].done, nullptr);
        if (mFr[i].fence) vkDestroyFence(mC->getDevice(), mFr[i].fence, nullptr);
    }

    GLFWwindow* mw;
    std::unique_ptr<VulkanContext> mC;
    std::unique_ptr<Swapchain> mS;
    std::unique_ptr<CommandBuffer> mB;
    std::unique_ptr<MeshRenderer> mM;
    std::unique_ptr<GaussianRenderer> mGS;
public:
    std::unique_ptr<GaussianRenderer>& gs() { return mGS; }
    VulkanContext& ctx() { return *mC; }
    Swapchain& swapchain() { return *mS; }
    VkRenderPass mRP = VK_NULL_HANDLE;
    std::vector<VkFramebuffer> mFB;
    VkImage mDI = VK_NULL_HANDLE;
    VkDeviceMemory mDM = VK_NULL_HANDLE;
    VkImageView mDV = VK_NULL_HANDLE;
    VkDescriptorPool mImguiPool = VK_NULL_HANDLE;
    Frame mFr[FLIGHT];
    uint32_t mCu = 0;
};

// ─── Main ────────────────────────────────────────────────────────────
int main(int argc, char* argv[]) {
    std::string p = "cube.ply";
    bool autoCapture = false;
    bool useStdSort = false;
    bool useOriginal = false;
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--capture") autoCapture = true;
        else if (arg == "--stdsort") useStdSort = true;
        else if (arg == "--original") useOriginal = true;
        else p = arg;
    }
    std::cout << "=== Vulkan Viewer (Mesh + 3DGS Compute) ===" << std::endl;
    std::cout << "File: " << p << std::endl;
    if (useOriginal) std::cout << "  [MODE] ORIGINAL (no thread pool, std::sort, no compact)" << std::endl;
    else if (useStdSort) std::cout << "  [MODE] std::sort reference" << std::endl;
    else std::cout << "  [MODE] counting sort (optimized)" << std::endl;

    glfwInit();
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    GLFWwindow* w = glfwCreateWindow(1280, 720, "Vulkan Viewer v2", nullptr, nullptr);
    if (!w) { glfwTerminate(); return -1; }

    try {
        App a(w, p);
        if (useStdSort) a.gs()->setUseStdSort(true);
        if (useOriginal) a.gs()->setUseOriginal(true);

        if (autoCapture) {
            initGDIPlus();
            initVulkanCapture(a.ctx(), a.swapchain().getExtent().width, a.swapchain().getExtent().height);
            // Preset camera angles: {theta, phi, distance}
            struct CamAngle { float t, p, d; const char* name; };
            CamAngle angles[] = {
                {0.0f,    1.2f,  3.0f,  "front"},
                {0.785f,  1.2f,  3.0f,  "front_right"},
                {1.571f,  1.2f,  3.0f,  "right"},
                {2.356f,  1.2f,  3.0f,  "back_right"},
                {3.142f,  1.2f,  3.0f,  "back"},
                {3.927f,  1.2f,  3.0f,  "back_left"},
                {4.712f,  1.2f,  3.0f,  "left"},
                {5.498f,  1.2f,  3.0f,  "front_left"},
                {0.0f,    0.5f,  2.0f,  "top_close"},
                {0.0f,    1.5f,  5.0f,  "far"},
                {0.785f,  0.8f,  1.5f,  "close_45"},
                {2.356f,  1.0f,  2.5f,  "mid_back_right"},
            };
            int numAngles = sizeof(angles) / sizeof(angles[0]);
            const char* modeName = useOriginal ? "original" : (useStdSort ? "stdsort" : "counting");

            for (int ai = 0; ai < numAngles; ai++) {
                auto& ang = angles[ai];
                a.t = ang.t; a.p2 = ang.p; a.d = ang.d;
                a.cp2.x = a.d * sinf(a.p2) * cosf(a.t);
                a.cp2.y = a.d * cosf(a.p2);
                a.cp2.z = a.d * sinf(a.p2) * sinf(a.t);

                // Render 5 frames to stabilize
                for (int f = 0; f < 5; f++) {
                    glfwPollEvents();
                    a.tick();
                }
                // Request capture on next frame
                a.requestCapture();
                a.tick();  // This frame will be captured before present
                vkDeviceWaitIdle(a.ctx().getDevice());

                char filename[256];
                snprintf(filename, sizeof(filename), "capture_%s_%02d_%s.png", modeName, ai, ang.name);
                saveCaptureToFile(filename, a.ctx(), a.swapchain());
            }
            shutdownGDIPlus();
            std::cout << "  [CAP] Done. " << numAngles << " screenshots saved." << std::endl;
            glfwSetWindowShouldClose(w, GLFW_TRUE);
        } else {
            auto t0 = std::chrono::steady_clock::now();
            while (!glfwWindowShouldClose(w)) {
                glfwPollEvents();
                if (glfwGetKey(w, GLFW_KEY_ESCAPE) == GLFW_PRESS) break;
                a.tick();
                a.cp2.x = a.d * sinf(a.p2) * cosf(a.t);
                a.cp2.y = a.d * cosf(a.p2);
                a.cp2.z = a.d * sinf(a.p2) * sinf(a.t);
                auto t1 = std::chrono::steady_clock::now();
                auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
                if (ms >= 2000 && a.fc() > 0) {
                    std::cout << a.fc() << "f " << (a.fc() * 1000.0 / ms) << "fps" << std::endl;
                    a.resetFC();
                    t0 = t1;
                }
            }
            std::cout << "Done " << a.fc() << " frames" << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "FATAL: " << e.what() << std::endl;
        glfwDestroyWindow(w); glfwTerminate(); return -1;
    }
    glfwDestroyWindow(w); glfwTerminate(); return 0;
}
