// SWindow.cpp - 窗口封装实现
#include "SWindow.h"
#include "../RenderBackend/OpenGLBackend.h"
#include <GLFW/glfw3.h>

namespace ImWidgetV2
{

// ============================================================================
// SWindow 实现
// ============================================================================
SWindow::SWindow()
    : m_pRenderBackend(nullptr)
{
}

SWindow::~SWindow()
{
    Close();
}

bool SWindow::Create(int32 Width, int32 Height, const FString& Title)
{
    // 初始化 GLFW
    static bool bGLFWInitialized = false;
    if (!bGLFWInitialized)
    {
        if (!glfwInit())
        {
            return false;
        }
        bGLFWInitialized = true;
    }

    // 配置 OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 创建窗口
    m_Window = glfwCreateWindow(Width, Height, Title.c_str(), nullptr, nullptr);
    if (!m_Window)
    {
        return false;
    }

    // 设置用户指针
    glfwSetWindowUserPointer(m_Window, this);

    // 设置回调
    glfwSetWindowPosCallback(m_Window, GLFWWindowPosCallback);
    glfwSetWindowSizeCallback(m_Window, GLFWWindowSizeCallback);
    glfwSetWindowCloseCallback(m_Window, GLFWWindowCloseCallback);
    glfwSetWindowFocusCallback(m_Window, GLFWWindowFocusCallback);

    // 初始化渲染后端
    m_pRenderBackend = CreateOpenGLBackend();
    if (!m_pRenderBackend)
    {
        glfwDestroyWindow(m_Window);
        m_Window = nullptr;
        return false;
    }

    // 设置当前 context 并初始化后端
    glfwMakeContextCurrent(m_Window);
    m_pRenderBackend->Initialize(m_Window);
    m_pRenderBackend->SetViewport(Width, Height);

    // 启用 VSync
    glfwSwapInterval(1);

    return true;
}

void SWindow::Show()
{
    if (m_Window)
    {
        glfwShowWindow(m_Window);
        m_bIsVisible = true;
    }
}

void SWindow::Hide()
{
    if (m_Window)
    {
        glfwHideWindow(m_Window);
        m_bIsVisible = false;
    }
}

void SWindow::Minimize()
{
    if (m_Window)
    {
        glfwIconifyWindow(m_Window);
    }
}

void SWindow::Maximize()
{
    if (m_Window)
    {
        glfwMaximizeWindow(m_Window);
    }
}

void SWindow::Restore()
{
    if (m_Window)
    {
        glfwRestoreWindow(m_Window);
    }
}

void SWindow::Close()
{
    if (m_pRenderBackend)
    {
        m_pRenderBackend->Shutdown();
        delete m_pRenderBackend;
        m_pRenderBackend = nullptr;
    }

    if (m_Window)
    {
        glfwDestroyWindow(m_Window);
        m_Window = nullptr;
    }
}

bool SWindow::IsVisible() const
{
    return m_bIsVisible && m_Window && glfwGetWindowAttrib(m_Window, GLFW_VISIBLE);
}

bool SWindow::IsFocused() const
{
    return m_Window && glfwGetWindowAttrib(m_Window, GLFW_FOCUSED);
}

bool SWindow::IsMinimized() const
{
    return m_Window && glfwGetWindowAttrib(m_Window, GLFW_ICONIFIED);
}

bool SWindow::IsMaximized() const
{
    return m_Window && glfwGetWindowAttrib(m_Window, GLFW_MAXIMIZED);
}

int32 SWindow::GetWidth() const
{
    if (!m_Window)
        return 0;
    int Width, Height;
    glfwGetWindowSize(m_Window, &Width, &Height);
    return Width;
}

int32 SWindow::GetHeight() const
{
    if (!m_Window)
        return 0;
    int Width, Height;
    glfwGetWindowSize(m_Window, &Width, &Height);
    return Height;
}

FVector2 SWindow::GetPosition() const
{
    if (!m_Window)
        return FVector2(0, 0);
    int X, Y;
    glfwGetWindowPos(m_Window, &X, &Y);
    return FVector2(static_cast<float>(X), static_cast<float>(Y));
}

void SWindow::SetSize(int32 Width, int32 Height)
{
    if (m_Window)
    {
        glfwSetWindowSize(m_Window, Width, Height);
        if (m_pRenderBackend)
        {
            m_pRenderBackend->SetViewport(Width, Height);
        }
    }
}

void SWindow::SetPosition(int32 X, int32 Y)
{
    if (m_Window)
    {
        glfwSetWindowPos(m_Window, X, Y);
    }
}

FString SWindow::GetTitle() const
{
    if (!m_Window)
        return "";
    return FString(glfwGetWindowTitle(m_Window));
}

void SWindow::SetTitle(const FString& Title)
{
    if (m_Window)
    {
        glfwSetWindowTitle(m_Window, Title.c_str());
    }
}

void* SWindow::GetNativeHandle() const
{
    return m_Window;
}

bool SWindow::ShouldClose() const
{
    return m_Window && glfwWindowShouldClose(m_Window);
}

void SWindow::PollEvents()
{
    glfwPollEvents();
}

void SWindow::OnWindowEvent(FWindowEventCallback Callback)
{
    m_WindowEventCallback = Callback;
}

// 静态回调函数
void SWindow::GLFWWindowPosCallback(GLFWwindow* Window, int X, int Y)
{
    SWindow* This = static_cast<SWindow*>(glfwGetWindowUserPointer(Window));
    if (This && This->m_WindowEventCallback.IsBound())
    {
        FWindowEvent Event(FWindowEvent::EType::Moved, X, Y);
        This->m_WindowEventCallback.Execute(Event);
    }
}

void SWindow::GLFWWindowSizeCallback(GLFWwindow* Window, int Width, int Height)
{
    SWindow* This = static_cast<SWindow*>(glfwGetWindowUserPointer(Window));
    if (This)
    {
        if (This->m_pRenderBackend)
        {
            This->m_pRenderBackend->SetViewport(Width, Height);
        }
        if (This->m_WindowEventCallback.IsBound())
        {
            FWindowEvent Event(FWindowEvent::EType::Resized, Width, Height);
            This->m_WindowEventCallback.Execute(Event);
        }
    }
}

void SWindow::GLFWWindowCloseCallback(GLFWwindow* Window)
{
    SWindow* This = static_cast<SWindow*>(glfwGetWindowUserPointer(Window));
    if (This && This->m_WindowEventCallback.IsBound())
    {
        FWindowEvent Event(FWindowEvent::EType::Closed);
        This->m_WindowEventCallback.Execute(Event);
    }
}

void SWindow::GLFWWindowFocusCallback(GLFWwindow* Window, int Focused)
{
    SWindow* This = static_cast<SWindow*>(glfwGetWindowUserPointer(Window));
    if (This && This->m_WindowEventCallback.IsBound())
    {
        FWindowEvent Event(Focused ? FWindowEvent::EType::Focused : FWindowEvent::EType::LostFocus);
        This->m_WindowEventCallback.Execute(Event);
    }
}

} // namespace ImWidgetV2