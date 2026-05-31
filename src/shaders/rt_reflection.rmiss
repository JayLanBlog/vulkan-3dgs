#version 460
#extension GL_NV_ray_tracing : require

layout(binding = 1, rgba16f) uniform writeonly image2D reflectionImage;

void main() {
    // 输出天空颜色
    vec3 skyColor = vec3(0.5, 0.7, 1.0);
    imageStore(reflectionImage, ivec2(gl_LaunchIDNV.xy), vec4(skyColor, 1.0));
}
