cmake_minimum_required(VERSION 3.20)
project(vulkan_rt_renderer LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(OpenMP)
if(OpenMP_CXX_FOUND)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")
endif()
set(THIRD_PARTY_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party)

if(DEFINED ENV{VULKAN_SDK})
    set(VULKAN_SDK_DIR $ENV{VULKAN_SDK})
    set(VULKAN_INCLUDE_DIR "${VULKAN_SDK_DIR}/Include")
    set(VULKAN_LIB "${VULKAN_SDK_DIR}/Lib/vulkan-1.lib")
endif()

set(GLFW_INCLUDE_DIR ${THIRD_PARTY_DIR}/glfw/include)
set(GLFW_LIBRARY ${THIRD_PARTY_DIR}/glfw/lib-vc2022/glfw3.lib)
if(NOT EXISTS ${GLFW_LIBRARY})
    file(GLOB GLFW_LIBS ${THIRD_PARTY_DIR}/glfw/lib*/*.lib)
    if(GLFW_LIBS)
        list(GET GLFW_LIBS 0 GLFW_LIBRARY)
    endif()
endif()
set(GLM_INCLUDE_DIR ${THIRD_PARTY_DIR}/glm)

set(IMGUI_DIR ${THIRD_PARTY_DIR}/imgui)
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_vulkan.cpp
)

set(SOURCES
    src/main.cpp
    src/core/vulkan_context.cpp
    src/core/vulkan_extensions.cpp
    src/core/swapchain.cpp
    src/core/command_buffer.cpp
    src/scene/mesh_loader.cpp
    src/gaussian_renderer.cpp
    ${IMGUI_SOURCES}
)

add_executable(vulkan_rt_renderer ${SOURCES})
target_include_directories(vulkan_rt_renderer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/shaders
    ${VULKAN_INCLUDE_DIR}
    ${GLFW_INCLUDE_DIR}
    ${GLM_INCLUDE_DIR}
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)
target_link_libraries(vulkan_rt_renderer ${GLFW_LIBRARY})
target_link_options(vulkan_rt_renderer PRIVATE "${VULKAN_SDK_DIR}/Lib/vulkan-1.lib")
if(WIN32)
    target_link_libraries(vulkan_rt_renderer user32 gdi32 shell32 comdlg32)
endif()
