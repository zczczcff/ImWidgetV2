# 布局系统 (Layout)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [核心层](../CLAUDE.md)

实现 UE Slate 风格的保留模式布局算法，执行"测量-排列"两阶段流程。

## 架构设计

### 布局流程

```
测量阶段 (Measure)
┌─────────────────────────────────────┐
│ Parent.ComputeDesiredSize()         │
│   ↓ 调用子控件 Measure()            │
│ ChildA.Measure() → SizeA            │
│ ChildB.Measure() → SizeB            │
│   ↓ 汇总                             │
│ Parent.DesiredSize = f(Children)    │
└─────────────────────────────────────┘

排列阶段 (Arrange)
┌─────────────────────────────────────┐
│ Parent.OnArrangeChildren(Allotted)  │
│   ↓ 计算子控件几何信息               │
│ ChildA.Geometry = Arrange(A)        │
│ ChildB.Geometry = Arrange(B)        │
└─────────────────────────────────────┘
```

### 核心数据结构

| 结构 | 描述 |
|------|------|
| `FGeometry` | 位置、大小、裁剪、变换等几何信息 |
| `FArrangedWidget` | 控件及其几何信息的配对 |
| `FArrangedChildren` | 子控件数组的排列结果 |

### 布局容器

| 容器 | 布局策略 |
|------|----------|
| `SCanvas` | 自由定位，基于锚点 |
| `SVerticalBox` | 垂直堆叠，可设置权重 |
| `SHorizontalBox` | 水平堆叠，可设置权重 |
| `SOverlay` | 层叠覆盖 |
| `SBorder` | 单子控件带边框 |

## 关键文件

| 文件 | 职责 |
|------|------|
| `FGeometry.h` | 几何信息结构体 |
| `FArrangedWidget.h` | 排列后的控件 |
| `SWidget.h` | 控件基类，含布局接口 |
| `SVerticalBox.h` | 垂直布局容器 |
| `SHorizontalBox.h` | 水平布局容器 |
| `SCanvas.h` | 自由定位容器 |

## 布局接口

```cpp
class SWidget : public FInterface {
public:
    // 测量阶段
    virtual FVector2D ComputeDesiredSize(float WidthConstraint) const = 0;

    // 排列阶段
    virtual void OnArrangeChildren(const FArrangedChildren& Children) const = 0;

    // 事件处理
    virtual FReply OnPointerEvent(FPointerEvent& Event);
};
```

## 依赖关系

- 依赖：`Core/Style`（布局依赖样式信息）
- 被依赖：`Core/EventSystem`（控件响应事件）、`Core/Rendering`（使用布局信息渲染）
