# 视口管理系统 (Viewport)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [平台层](../CLAUDE.md)

管理 3D 渲染纹理容器，处理 3D 到 2D 坐标转换。

## 架构设计

### SViewport 结构

```cpp
class SViewport : public SWidget {
    FTextureHandle m_RenderTexture;    // 渲染目标纹理
    FIntPoint m_DesiredSize;          // 期望的视口大小

public:
    // 纹理管理
    void SetRenderTexture(FTextureHandle Texture);
    FTextureHandle GetRenderTexture() const;

    // 坐标转换
    FVector2 ScreenToViewport(const FVector2& ScreenPos) const;
    FVector2 ViewportToScreen(const FVector2& ViewportPos) const;
};
```

### 离屏渲染流程

```
┌─────────────────────────────────────────────┐
│  3D 场景渲染                                 │
│    ↓                                        │
│  渲染到 FRenderTexture (FBO)                 │
│    ↓                                        │
│  SViewport 显示纹理                          │
│    ↓                                        │
│  坐标转换（屏幕 ↔ 视口）                     │
└─────────────────────────────────────────────┘
```

## 关键文件

| 文件 | 职责 |
|------|------|
| `SViewport.h` | 视口控件定义 |
| `FRenderTexture.h` | 渲染纹理结构 |
| `CoordinateConverter.h` | 坐标转换工具 |

## 依赖关系

- 依赖：`Core/Layout`、`Core/Resource`（纹理管理）
- 被依赖：`Application`（主循环）、`Platform/Window`（作为子控件）
