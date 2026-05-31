# Vulkan 3D Gaussian Splatting Renderer

基于 Vulkan 的实时 3D Gaussian Splatting (3DGS) 渲染器，支持加载标准 PLY 格式的 3DGS 文件进行交互式实时渲染。

## 特性

- **Vulkan 渲染管线** - 使用 Vulkan API 实现高性能 GPU 光栅化
- **3D Gaussian Splatting** - 完整支持 SH degree 3 的球谐函数色彩编码
- **多线程预处理** - 协方差矩阵计算 / View-space 投影 / 排序均使用多线程加速
- **Counting Sort** - 基于 depth 的快速排序，支持 back-to-front alpha blending
- **ImGui 控制面板** - 实时调整 FOV、相机速度、渲染模式等参数
- **自动截图** - `--capture` 参数支持 12 角度自动截图

## 依赖

- CMake 3.20+
- Vulkan SDK 1.3+
- GLFW 3.3+
- GLM
- ImGui (已内置)

## 编译

```bash
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

或直接运行 `compile.bat`

## 使用

```bash
# 交互式渲染
vulkan_rt_renderer.exe path/to/point_cloud.ply

# 自动截图模式
vulkan_rt_renderer.exe path/to/point_cloud.ply --capture

# 原始模式（单线程）
vulkan_rt_renderer.exe path/to/point_cloud.ply --original
```

## 操作

| 操作 | 按键 |
|------|------|
| 旋转视角 | 鼠标拖拽 |
| 缩放 | 滚轮 |
| 移动 | WASD |
| 调整 FOV | 控制面板 |
| 退出 | 关闭窗口 |

## 文件结构

```
├── CMakeLists.txt
├── compile.bat
├── cube.ply                    # 测试用简单立方体
└── src/
    ├── main.cpp                # 主程序入口、ImGui UI
    ├── gaussian_renderer.cpp   # 3DGS 核心渲染逻辑
    ├── gaussian_renderer.h     # 高斯渲染器头文件
    ├── core/                   # Vulkan 基础设施
    │   ├── vulkan_context.cpp
    │   ├── swapchain.cpp
    │   ├── command_buffer.cpp
    │   └── vulkan_extensions.cpp
    ├── scene/
    │   └── mesh_loader.cpp     # PLY 文件解析
    ├── rt/                     # 光线追踪模块（开发中）
    ├── postfx/                 # 后处理模块（开发中）
    └── shaders/
        └── shaders.h           # SPIR-V 内嵌着色器
```
