// SWindow.h - 窗口封装
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"
#include "../../Core/Layout/SWidget.h"
#include "../RenderBackend/IRenderBackend.h"
#include <GLFW/glfw3.h>

namespace ImWidgetV2
{

// ============================================================================
// 窗口事件
// ============================================================================
class FWindowEvent
{
public:
    enum class EType
    {
        Resized,
        Moved,
        Closed,
        Focused,
        LostFocus
    };

    FWindowEvent(EType InType, int32 InData1 = 0, int32 InData2 = 0)
        : Type(InType), Data1(InData1), Data2(InData2) {}

    EType Type;
    int32 Data1;  // 例如: 宽度 或 X 坐标
    int32 Data2;  // 例如: 高度 或 Y 坐标
};

// ============================================================================
// 窗口接口
// ============================================================================
class IWindow
{
public:
    virtual ~IWindow() = default;

    // 窗口管理
    virtual void Show() = 0;
    virtual void Hide() = 0;
    virtual void Minimize() = 0;
    virtual void Maximize() = 0;
    virtual void Restore() = 0;
    virtual void Close() = 0;

    // 属性
    virtual bool IsVisible() const = 0;
    virtual bool IsFocused() const = 0;
    virtual bool IsMinimized() const = 0;
    virtual bool IsMaximized() const = 0;

    // 尺寸
    virtual int32 GetWidth() const = 0;
    virtual int32 GetHeight() const = 0;
    virtual FVector2 GetPosition() const = 0;
    virtual void SetSize(int32 Width, int32 Height) = 0;
    virtual void SetPosition(int32 X, int32 Y) = 0;

    // 标题
    virtual FString GetTitle() const = 0;
    virtual void SetTitle(const FString& Title) = 0;

    // 原生句柄
    virtual void* GetNativeHandle() const = 0;

    // 主循环
    virtual bool ShouldClose() const = 0;
    virtual void PollEvents() = 0;
};

// ============================================================================
// SWindow 实现 (基于 GLFW)
// ============================================================================
class SWindow : public IWindow, public SWidget
{
public:
    SWindow();
    virtual ~SWindow();

    // IWindow 接口
    virtual void Show() override;
    virtual void Hide() override;
    virtual void Minimize() override;
    virtual void Maximize() override;
    virtual void Restore() override;
    virtual void Close() override;

    virtual bool IsVisible() const override;
    virtual bool IsFocused() const override;
    virtual bool IsMinimized() const override;
    virtual bool IsMaximized() const override;

    virtual int32 GetWidth() const override;
    virtual int32 GetHeight() const override;
    virtual FVector2 GetPosition() const override;
    virtual void SetSize(int32 Width, int32 Height) override;
    virtual void SetPosition(int32 X, int32 Y) override;

    virtual FString GetTitle() const override;
    virtual void SetTitle(const FString& Title) override;

    virtual void* GetNativeHandle() const override;

    virtual bool ShouldClose() const override;
    virtual void PollEvents() override;

    // SWidget
    virtual FString GetTypeName() const override { return "Window"; }

    // 初始化窗口
    bool Create(int32 Width, int32 Height, const FString& Title);

    // 获取渲染后端
    IRenderBackend* GetRenderBackend() { return m_pRenderBackend; }

    // 设置窗口事件回调
    using FWindowEventCallback = TDelegate_OneParam<FWindowEvent>;
    void OnWindowEvent(FWindowEventCallback Callback);

private:
    GLFWwindow* m_Window = nullptr;
    IRenderBackend* m_pRenderBackend = nullptr;
    FWindowEventCallback m_WindowEventCallback;
    bool m_bIsVisible = true;

    static void GLFWWindowPosCallback(GLFWwindow* Window, int X, int Y);
    static void GLFWWindowSizeCallback(GLFWwindow* Window, int Width, int Height);
    static void GLFWWindowCloseCallback(GLFWwindow* Window);
    static void GLFWWindowFocusCallback(GLFWwindow* Window, int Focused);
};

} // namespace ImWidgetV2