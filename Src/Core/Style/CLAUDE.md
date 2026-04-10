# 样式系统 (Style)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [核心层](../CLAUDE.md)

模仿 UE Slate 的样式集，集中管理视觉属性，支持全局与局部样式。

## 架构设计

### FStyleSet 结构

```cpp
class FStyleSet {
    // 颜色
    TMap<FName, FLinearColor> Colors;

    // 画刷（可包含纹理）
    TMap<FName, FSlateBrush> Brushes;

    // 字体
    TMap<FName, FSlateFontInfo> Fonts;

    // 状态样式映射
    TMap<FName, TMap<EWidgetState, FSlateBrush>> StateBrushes;
};
```

### 状态枚举

| 状态 | 描述 |
|------|------|
| `Normal` | 默认状态 |
| `Hovered` | 鼠标悬停 |
| `Pressed` | 鼠标按下 |
| `Disabled` | 禁用状态 |
| `Focused` | 获得焦点 |

### 资源定义示例

```cpp
// 按钮样式定义
FStyleSet::Define("Button")
    .SetColor("Background", FLinearColor(0.1f, 0.1f, 0.1f))
    .SetBrush("Normal", FSlateBrush(/* ... */))
    .SetBrush("Hovered", FSlateBrush(/* ... */))
    .SetBrush("Pressed", FSlateBrush(/* ... */));
```

## 关键文件

| 文件 | 职责 |
|------|------|
| `FStyleSet.h` | 样式集定义 |
| `FSlateBrush.h` | 画刷（纹理 + 拉伸模式） |
| `FSlateColor.h` | 颜色类型 |
| `FSlateFontInfo.h` | 字体信息 |
| `EWidgetState.h` | 控件状态枚举 |

## 依赖关系

- 被依赖：所有控件系统（`Core/Layout`、`Core/Rendering`）
- 依赖：`Core/Resource`（字体、纹理资源）
