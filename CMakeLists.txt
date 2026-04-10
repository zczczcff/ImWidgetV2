cmake_minimum_required(VERSION 3.20)
project(ImWidgetV2 VERSION 0.1.0 LANGUAGES CXX)

# ============================================================================
# 全局配置
# ============================================================================
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 静态编译
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# 输出配置
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# ============================================================================
# FetchContent - 第三方库
# ============================================================================
include(FetchContent)

# Dear ImGui
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.8
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

# GLFW
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(glfw)

# ============================================================================
# ImWidgetV2 库
# ============================================================================
set(IMWIDGETV2_SOURCES
    Src/Core/EventSystem/Event.cpp
    Src/Core/EventSystem/EventDispatcher.cpp
    Src/Core/EventSystem/Delegate.cpp
    Src/Core/Rendering/Render.cpp
    Src/Core/Style/Style.cpp
    Src/Core/Style/SlateBrush.cpp
    Src/Core/Layout/Layout.cpp
    Src/Core/Layout/SWidget.cpp
    Src/Core/Layout/SVerticalBox.cpp
    Src/Core/Layout/SHorizontalBox.cpp
    Src/Core/Layout/SCanvas.cpp
    Src/Core/Animation/Animation.cpp
    Src/Core/UISnapshot/UISnapshot.cpp
    Src/Core/Resource/ResourceManager.cpp
    Src/Core/Input/InputManager.cpp
    Src/Platform/Window/Window.cpp
    Src/Platform/Window/WindowManager.cpp
    Src/Platform/Viewport/Viewport.cpp
    Src/Platform/RenderBackend/RenderBackend.cpp
    Src/Platform/RenderBackend/OpenGL3RenderBackend.cpp
    Src/Tools/Debug/WidgetReflector.cpp
    Src/Tools/Debug/StyleEditor.cpp
    Src/Tools/Performance/PerformanceProfiler.cpp
)

set(IMWIDGETV2_HEADERS
    Include/ImWidgetV2/ImWidgetV2.h
    Include/ImWidgetV2/Types.h
    Include/ImWidgetV2/Config.h
    Src/Core/EventSystem/Event.h
    Src/Core/EventSystem/EventDispatcher.h
    Src/Core/EventSystem/Delegate.h
    Src/Core/EventSystem/InputComponent.h
    Src/Core/Rendering/Render.h
    Src/Core/Rendering/IRenderer.h
    Src/Core/Rendering/ShapeRenderer.h
    Src/Core/Rendering/ClipRect.h
    Src/Core/Rendering/Layer.h
    Src/Core/Style/Style.h
    Src/Core/Style/FStyleSet.h
    Src/Core/Style/FSlateBrush.h
    Src/Core/Style/FSlateColor.h
    Src/Core/Style/FSlateFontInfo.h
    Src/Core/Style/EWidgetState.h
    Src/Core/Layout/Layout.h
    Src/Core/Layout/FGeometry.h
    Src/Core/Layout/FArrangedWidget.h
    Src/Core/Layout/SWidget.h
    Src/Core/Layout/SVerticalBox.h
    Src/Core/Layout/SHorizontalBox.h
    Src/Core/Layout/SCanvas.h
    Src/Core/Layout/SOverlay.h
    Src/Core/Layout/SBorder.h
    Src/Core/Animation/Animation.h
    Src/Core/Animation/TAnimatable.h
    Src/Core/Animation/IInterpolator.h
    Src/Core/Animation/FAnimationManager.h
    Src/Core/Animation/Interpolators.h
    Src/Core/UISnapshot/FUISnapshotManager.h
    Src/Core/UISnapshot/FImage.h
    Src/Core/UISnapshot/FSnapshotSettings.h
    Src/Core/UISnapshot/EImageFormat.h
    Src/Core/Resource/ResourceManager.h
    Src/Core/Resource/FTextureHandle.h
    Src/Core/Resource/FFontHandle.h
    Src/Core/Resource/FTextureCache.h
    Src/Core/Input/InputManager.h
    Src/Core/Input/FInputState.h
    Src/Core/Input/EKeyCode.h
    Src/Core/Input/EMouseButton.h
    Src/Platform/Window/Window.h
    Src/Platform/Window/SWindow.h
    Src/Platform/Window/EWindowFlags.h
    Src/Platform/Window/WindowManager.h
    Src/Platform/Viewport/Viewport.h
    Src/Platform/Viewport/SViewport.h
    Src/Platform/Viewport/FRenderTexture.h
    Src/Platform/Viewport/CoordinateConverter.h
    Src/Platform/RenderBackend/IRenderBackend.h
    Src/Platform/RenderBackend/OpenGL3RenderBackend.h
    Src/Platform/RenderBackend/D3D11RenderBackend.h
    Src/Platform/RenderBackend/FTextureBridge.h
    Src/Platform/RenderBackend/FTextureDesc.h
    Src/Tools/Debug/WidgetReflector.h
    Src/Tools/Debug/StyleEditor.h
    Src/Tools/Debug/FWidgetInfo.h
    Src/Tools/Debug/DebugDraw.h
    Src/Tools/Performance/PerformanceProfiler.h
    Src/Tools/Performance/ImGuiMetrics.h
    Src/Tools/Performance/PerformancePanel.h
)

add_library(ImWidgetV2 STATIC ${IMWIDGETV2_SOURCES} ${IMWIDGETV2_HEADERS})
target_include_directories(ImWidgetV2 PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/Src
    ${imgui_SOURCE_DIR}
    ${glfw_SOURCE_DIR}/include
)
target_link_libraries(ImWidgetV2 PUBLIC
    imgui
    glfw
)

# ============================================================================
# Google Test
# ============================================================================
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(googletest)

# 启用测试
include(GoogleTest)
enable_testing()

# ============================================================================
# 测试程序
# ============================================================================
set(IMWIDGETV2_TESTS
    Tests/Core/EventSystem/EventTest.cpp
    Tests/Core/Layout/LayoutTest.cpp
    Tests/Core/Style/StyleTest.cpp
)

add_executable(ImWidgetV2Tests ${IMWIDGETV2_TESTS})
target_include_directories(ImWidgetV2Tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/Src
    ${imgui_SOURCE_DIR}
    ${glfw_SOURCE_DIR}/include
    ${googletest_SOURCE_DIR}/googletest/include
    ${googletest_SOURCE_DIR}/googlemock/include
)
target_link_libraries(ImWidgetV2Tests PRIVATE
    ImWidgetV2
    gtest
    gtest_main
)

# Windows lib 依赖
if(WIN32)
    target_link_libraries(ImWidgetV2Tests PRIVATE
        opengl32.lib
        gdi32.lib
        user32.lib
    )
endif()

gtest_discover_tests(ImWidgetV2Tests)

# ============================================================================
# 示例程序
# ============================================================================
add_executable(ImWidgetV2Demo
    Examples/Demo/main.cpp
)
target_link_libraries(ImWidgetV2Demo PRIVATE ImWidgetV2)
