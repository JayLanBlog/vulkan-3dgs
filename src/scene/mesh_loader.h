#pragma once
#include <string>
#include <vector>
#include <limits>
#include <glm/glm.hpp>
#include "gaussian_renderer.h"

struct AABB {
    glm::vec3 min = glm::vec3(std::numeric_limits<float>::max());
    glm::vec3 max = glm::vec3(std::numeric_limits<float>::lowest());
};

struct MeshData {
    std::vector<glm::vec3> positions;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec2> texcoords;
    std::vector<glm::vec3> colors;
    std::vector<glm::vec2> offsets;
    std::vector<uint32_t> indices;
    AABB boundingBox;
    bool hasColors = false;
    bool isPointCloud = false;
    bool is3DGS = false;
    float pointSize = 0.01f;
};

class MeshLoader {
public:
    static MeshData loadPLY(const std::string& path);
    static std::vector<GaussianRenderer::RawGaussian> load3DGSRaw(const std::string& path);
};
