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

# UTF-8 支持
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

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

# ImGui 源文件
set(IMGUI_SOURCES
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_demo.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
)

set(IMWIDGETV2_SOURCES
    # EventSystem
    Src/Core/EventSystem/EventDispatcher.cpp

    # Style
    Src/Core/Style/Style.cpp

    # Layout
    Src/Core/Layout/Layout.cpp

    # UISnapshot
    Src/Core/UISnapshot/UISnapshot.cpp

    # Animation
    Src/Core/Animation/Interpolator.cpp
    Src/Core/Animation/FPropertyAnimation.cpp
    Src/Core/Animation/FAnimationManager.cpp

    # Widgets
    Src/Core/Widgets/SButton.cpp
    Src/Core/Widgets/SText.cpp
    Src/Core/Widgets/SSlider.cpp
    Src/Core/Widgets/SImage.cpp

    # Tools - Debug
    Src/Tools/Debug/WidgetReflector.cpp
    Src/Tools/Performance/PerformanceProfiler.cpp

    # Platform - RenderBackend
    Src/Platform/RenderBackend/OpenGLBackend.cpp

    # Platform - Window
    Src/Platform/Window/SWindow.cpp

    # ImGui
    ${IMGUI_SOURCES}
)

set(IMWIDGETV2_HEADERS
    # Public headers
    Include/ImWidgetV2/ImWidgetV2.h
    Include/ImWidgetV2/Types.h
    Include/ImWidgetV2/Config.h

    # EventSystem
    Src/Core/EventSystem/Event.h
    Src/Core/EventSystem/EventDispatcher.h
    Src/Core/EventSystem/Delegate.h
    Src/Core/EventSystem/InputComponent.h

    # Style
    Src/Core/Style/Style.h
    Src/Core/Style/FStyleSet.h
    Src/Core/Style/FSlateBrush.h
    Src/Core/Style/FSlateColor.h
    Src/Core/Style/FSlateFontInfo.h
    Src/Core/Style/EWidgetState.h

    # Layout
    Src/Core/Layout/Layout.h
    Src/Core/Layout/FGeometry.h
    Src/Core/Layout/FArrangedWidget.h
    Src/Core/Layout/SWidget.h
    Src/Core/Layout/SWidget.inl
    Src/Core/Layout/SVerticalBox.h
    Src/Core/Layout/SVerticalBox.inl
    Src/Core/Layout/SHorizontalBox.h
    Src/Core/Layout/SHorizontalBox.inl
    Src/Core/Layout/SCanvas.h
    Src/Core/Layout/SCanvas.inl

    # UISnapshot
    Src/Core/UISnapshot/FUISnapshotManager.h
    Src/Core/UISnapshot/FImage.h
    Src/Core/UISnapshot/FSnapshotSettings.h
    Src/Core/UISnapshot/EImageFormat.h

    # Animation
    Src/Core/Animation/Animation.h
    Src/Core/Animation/Interpolator.h
    Src/Core/Animation/FPropertyAnimation.h
    Src/Core/Animation/FAnimationManager.h

    # Widgets
    Src/Core/Widgets/SButton.h
    Src/Core/Widgets/SText.h
    Src/Core/Widgets/SSlider.h
    Src/Core/Widgets/SImage.h

    # Tools
    Src/Tools/DebugTools.h
    Src/Tools/Debug/WidgetReflector.h
    Src/Tools/Performance/PerformanceProfiler.h

    # Platform - RenderBackend
    Src/Platform/RenderBackend/IRenderBackend.h
    Src/Platform/RenderBackend/OpenGLBackend.h

    # Platform - Window
    Src/Platform/Window/SWindow.h
)

add_library(ImWidgetV2 STATIC ${IMWIDGETV2_SOURCES} ${IMWIDGETV2_HEADERS})
target_include_directories(ImWidgetV2 PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/Src
    ${imgui_SOURCE_DIR}
    ${glfw_SOURCE_DIR}/include
)
target_link_libraries(ImWidgetV2 PUBLIC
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
    Tests/Core/UISnapshot/UISnapshotTest.cpp
    Tests/Core/Animation/AnimationTest.cpp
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
set(IMGUI_BACKEND_SOURCES
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

add_executable(ImWidgetV2Demo
    Examples/Demo/main.cpp
    ${IMGUI_BACKEND_SOURCES}
)
target_include_directories(ImWidgetV2Demo PRIVATE
    ${CMAKE_SOURCE_DIR}/Include
    ${CMAKE_SOURCE_DIR}/Src
    ${imgui_SOURCE_DIR}/backends
)
target_link_libraries(ImWidgetV2Demo PRIVATE
    ImWidgetV2
    glfw
    opengl32.lib
)
