# 绘图系统 (Rendering)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [核心层](../CLAUDE.md)

基于 ImGui 绘图 API 实现控件绘制，管理绘制状态与层通道。

## 架构设计

### 高层封装

| 封装类 | 底层 ImGui API |
|--------|----------------|
| `FCanvas` | `ImDrawList` Path API |
| `FShapeRenderer` | `AddLine`, `AddRectFilled`, `AddCircleFilled` |

### 层与通道管理

```cpp
// 使用 ChannelsSplit 管理多绘制通道
ImDrawList::ChannelsSplit(4);  // 分割为 4 个通道
ImDrawList::ChannelsSetCurrent(0);  // 切换到通道 0

// 每个通道可设置独立裁剪矩形和纹理
```

### 绘制列表分配策略

- 顶层窗口：独立 `ImDrawList`
- 控件组：共享 `ImDrawList` + 通道隔离
- 离屏渲染：独立 `ImDrawList` + 帧缓冲区

## 关键文件

| 文件 | 职责 |
|------|------|
| `DrawList.h` | ImDrawList 封装 |
| `ShapeRenderer.h` | 基础图形绘制 |
| `ClipRect.h` | 裁剪矩形管理 |
| `Layer.h` | 绘制层管理 |

## 关键接口

```cpp
class IRenderer {
public:
    virtual void AddLine(const FVector2& P0, const FVector2& P1, const FColor& Color) = 0;
    virtual void AddRectFilled(const FGeometry& Geometry, const FColor& Color) = 0;
    virtual void AddText(const FVector2& Position, const FColor& Color, const char* Text) = 0;
    virtual void PushClipRect(const FRect& Rect) = 0;
    virtual void PopClipRect() = 0;
};
```

## 依赖关系

- 依赖：`Core/Style`（获取颜色、画刷）、`Core/Resource`（获取纹理）
- 被依赖：`Core/Layout`（使用绘制系统渲染控件）
