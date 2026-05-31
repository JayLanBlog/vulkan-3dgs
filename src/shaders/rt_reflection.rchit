#version 460
#extension GL_NV_ray_tracing : require

struct Payload {
    vec3 color;
    float hitT;
};

void main() {
    // 简化实现：返回白色
    const vec3 hitColor = vec3(1.0, 1.0, 1.0);
    reportIntersectionNV(hitColor, 0);
}
