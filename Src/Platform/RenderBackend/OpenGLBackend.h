// OpenGLBackend.h - OpenGL 渲染后端实现
#pragma once

#include "IRenderBackend.h"

namespace ImWidgetV2
{

// ============================================================================
// OpenGL 渲染后端 (基于 imgui_impl_opengl3)
// ============================================================================
class FOpenGLBackend : public IRenderBackend
{
public:
    FOpenGLBackend();
    virtual ~FOpenGLBackend();

    // IRenderBackend 接口
    virtual bool Initialize(void* WindowHandle) override;
    virtual void Shutdown() override;

    virtual void NewFrame() override;
    virtual void RenderDrawData(void* DrawData) override;

    virtual void SetViewport(int32 Width, int32 Height) override;

    virtual int32 GetWidth() const override { return m_Width; }
    virtual int32 GetHeight() const override { return m_Height; }
    virtual bool IsInitialized() const override { return m_bInitialized; }

private:
    bool m_bInitialized = false;
    int32 m_Width = 0;
    int32 m_Height = 0;
    void* m_WindowHandle = nullptr;
};

// 工厂函数实现
IRenderBackend* CreateOpenGLBackend()
{
    return new FOpenGLBackend();
}

} // namespace ImWidgetV2