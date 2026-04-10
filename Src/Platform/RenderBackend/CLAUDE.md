# 渲染后端适配层 (RenderBackend)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [平台层](../CLAUDE.md)

作为库与图形 API（OpenGL、DirectX、Vulkan 等）的桥梁，将 ImGui 的绘制数据（ImDrawData）转换为 API 调用。

## 架构设计

### IRenderBackend 接口

```cpp
class IRenderBackend {
public:
    virtual ~IRenderBackend() = default;

    // 初始化与销毁
    virtual bool Initialize(void* WindowHandle) = 0;
    virtual void Shutdown() = 0;

    // 渲染
    virtual void Render(ImDrawData* DrawData) = 0;

    // 纹理管理
    virtual uint32_t CreateTexture(const FTextureDesc& Desc, const uint8_t* PixelData) = 0;
    virtual void DestroyTexture(uint32_t TextureID) = 0;
    virtual void UpdateTexture(uint32_t TextureID, const FTextureDesc& Desc, const uint8_t* PixelData) = 0;

    // 状态管理
    virtual void SetViewport(const FViewport& Viewport) = 0;
    virtual void SetBlendState(EBlendMode Mode) = 0;
};
```

### 具体实现

| 后端 | 文件 | 描述 |
|------|------|------|
| OpenGL 3.x | `OpenGL3RenderBackend.h` | 基于 OpenGL 3.3+ Core |
| DirectX 11 | `D3D11RenderBackend.h` | 基于 Direct3D 11 |
| Vulkan | `VulkanRenderBackend.h` | 基于 Vulkan 1.0+ |

### 纹理桥接机制

```cpp
// 库内句柄 → 后端纹理 ID
class FTextureBridge {
    TMap<FTextureHandle, uint32_t> m_HandleToBackendID;

public:
    uint32_t GetBackendID(FTextureHandle Handle);
    FTextureHandle GetHandle(uint32_t BackendID);
    void Register(FTextureHandle Handle, uint32_t BackendID);
    void Unregister(FTextureHandle Handle);
};
```

## 关键文件

| 文件 | 职责 |
|------|------|
| `IRenderBackend.h` | 后端接口定义 |
| `OpenGL3RenderBackend.h` | OpenGL 3.x 实现 |
| `D3D11RenderBackend.h` | DirectX 11 实现 |
| `FTextureBridge.h` | 句柄-后端 ID 映射 |
| `FTextureDesc.h` | 纹理描述结构 |

## 依赖关系

- 依赖：无（纯抽象接口）
- 被依赖：`Core/Rendering`、`Core/Resource`（创建纹理）
