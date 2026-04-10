// IRenderBackend.h - 渲染后端接口
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 渲染后端接口
// ============================================================================
class IRenderBackend
{
public:
    virtual ~IRenderBackend() = default;

    // 初始化
    virtual bool Initialize(void* WindowHandle) = 0;
    virtual void Shutdown() = 0;

    // 帧管理
    virtual void NewFrame() = 0;
    virtual void RenderDrawData(void* DrawData) = 0;

    // 窗口 resize
    virtual void SetViewport(int32 Width, int32 Height) = 0;

    // 属性
    virtual int32 GetWidth() const = 0;
    virtual int32 GetHeight() const = 0;
    virtual bool IsInitialized() const = 0;
};

// 渲染后端类型
enum class ERenderBackendType
{
    OpenGL,
    D3D11,
    Vulkan
};

// 创建后端工厂函数
IRenderBackend* CreateOpenGLBackend();
IRenderBackend* CreateD3D11Backend();
IRenderBackend* CreateVulkanBackend();

} // namespace ImWidgetV2