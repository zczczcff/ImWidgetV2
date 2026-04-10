// OpenGLBackend.cpp - OpenGL 渲染后端实现
#include "OpenGLBackend.h"
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <stdio.h>

namespace ImWidgetV2
{

// ============================================================================
// FOpenGLBackend 实现
// ============================================================================
FOpenGLBackend::FOpenGLBackend()
{
}

FOpenGLBackend::~FOpenGLBackend()
{
    Shutdown();
}

bool FOpenGLBackend::Initialize(void* WindowHandle)
{
    if (m_bInitialized)
    {
        return true;
    }

    m_WindowHandle = WindowHandle;

    // 设置当前 OpenGL context
    GLFWwindow* Window = static_cast<GLFWwindow*>(WindowHandle);
    glfwMakeContextCurrent(Window);

    // 启用混合
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_SCISSOR_TEST);

    // 启用多边形填充
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    m_bInitialized = true;
    return true;
}

void FOpenGLBackend::Shutdown()
{
    if (!m_bInitialized)
    {
        return;
    }

    m_bInitialized = false;
}

void FOpenGLBackend::NewFrame()
{
    // ImGui_ImplOpenGL3_NewFrame() 会在外部调用
}

void FOpenGLBackend::RenderDrawData(void* DrawData)
{
    if (!m_bInitialized || DrawData == nullptr)
    {
        return;
    }

    ImDrawData* ImDrawDataPtr = static_cast<ImDrawData*>(DrawData);
    if (ImDrawDataPtr->CmdListsCount == 0)
    {
        return;
    }

    // 渲染由 imgui_impl_opengl3.cpp 完成
    // 这里仅提供接口
    (void)ImDrawDataPtr;
}

void FOpenGLBackend::SetViewport(int32 Width, int32 Height)
{
    m_Width = Width;
    m_Height = Height;
    glViewport(0, 0, Width, Height);
}

} // namespace ImWidgetV2