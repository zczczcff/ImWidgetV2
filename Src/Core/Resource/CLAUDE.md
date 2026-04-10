# 资源管理系统 (Resource)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [核心层](../CLAUDE.md)

统一管理纹理、字体等资源，确保高效加载与释放。

## 架构设计

### 句柄系统

```cpp
// 纹理句柄
class FTextureHandle {
    uint32_t m_ID;           // 后端纹理 ID
    FIntPoint m_Size;        // 纹理尺寸
    ETextureFormat m_Format; // 格式

public:
    bool IsValid() const;
    void Invalidate();       // 释放句柄
};

// 字体句柄
class FFontHandle {
    ImFont* m_pFont;         // ImFont 指针
    float m_Size;            // 字体大小

public:
    bool IsValid() const;
};
```

### 生命周期管理

| 阶段 | 策略 |
|------|------|
| 加载 | 延迟加载 + 异步加载支持 |
| 缓存 | LRU 缓存，配置容量上限 |
| 销毁 | 引用计数为 0 时销毁 |

### 字体管理

```cpp
// 默认字体
ImFont* GetDefaultFont();

// 用户字体
FFontHandle LoadFont(const char* Path, float Size);
void UnloadFont(FFontHandle& Handle);

// 字体切换
void SetCurrentFont(FFontHandle Handle);
```

## 关键文件

| 文件 | 职责 |
|------|------|
| `FTextureHandle.h` | 纹理句柄 |
| `FFontHandle.h` | 字体句柄 |
| `FResourceManager.h` | 全局资源管理器 |
| `FTextureCache.h` | 纹理缓存实现 |

## 依赖关系

- 依赖：`Platform/RenderBackend`（创建后端纹理）
- 被依赖：`Core/Style`（样式资源）、`Core/Rendering`（绘制时获取纹理）
