# 调试工具 (Debug)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [工具层](../CLAUDE.md)

提供控件层级查看、样式实时编辑等调试功能。

## 架构设计

### Widget Reflector

类似 UE 的控件层级检查器，可视化运行时控件树。

```cpp
class FWidgetReflector {
    TArray<FWidgetInfo> m_WidgetStack;  // 控件栈

public:
    // 捕获当前控件树
    void CaptureWidgetTree(SWidget* Root);

    // 显示窗口
    void ShowWindow();

    // 查询接口
    SWidget* GetWidgetAt(const FVector2& Position);
    FWidgetInfo* GetWidgetInfo(SWidget* Widget);
};
```

### 控件信息结构

```cpp
struct FWidgetInfo {
    FString TypeName;          // 控件类型名
    FString Name;              // 控件名称
    FGeometry Geometry;        // 几何信息
    TArray<FWidgetInfo*> Children;  // 子控件
    FStyleInfo Style;          // 当前样式
};
```

### 样式编辑器

```cpp
class FStyleEditor {
    TMap<FName, FLinearColor> m_ColorOverrides;   // 颜色覆盖
    TMap<FName, FSlateBrush> m_BrushOverrides;    // 画刷覆盖

public:
    void DrawPanel();
    void ApplyChanges();
    void ResetToDefault();
};
```

## 关键文件

| 文件 | 职责 |
|------|------|
| `FWidgetReflector.h` | 控件树检查器 |
| `FStyleEditor.h` | 样式编辑器面板 |
| `FWidgetInfo.h` | 控件信息结构 |
| `DebugDraw.h` | 调试绘制辅助 |

## 依赖关系

- 依赖：`Core/Layout`（遍历控件树）、`Core/Style`（编辑样式）
- 被依赖：`Application`（开发模式启用）
