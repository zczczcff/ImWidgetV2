# 核心层 (Core)

> 🔗 导航：[根目录](../../CLAUDE.md)

核心子系统模块，包含 UI 框架的核心逻辑层。

## 模块列表

| 模块 | 路径 | 描述 |
|------|------|------|
| **EventSystem** | [EventSystem/](EventSystem/CLAUDE.md) | 事件分发、隧道/冒泡路由 |
| **Rendering** | [Rendering/](Rendering/CLAUDE.md) | ImDrawList 封装、绘图 API |
| **Style** | [Style/](Style/CLAUDE.md) | FStyleSet 样式集、状态样式 |
| **Layout** | [Layout/](Layout/CLAUDE.md) | 测量-排列两阶段布局 |
| **Animation** | [Animation/](Animation/CLAUDE.md) | 可动画属性、插值器 |
| **Resource** | [Resource/](Resource/CLAUDE.md) | 纹理/字体句柄、资源缓存 |
| **Input** | [Input/](Input/CLAUDE.md) | ImGuiIO 封装、输入捕获 |
| **UISnapshot** | [UISnapshot/](UISnapshot/CLAUDE.md) | UI 快照导出、Agent 评审支持 |

## 模块依赖图

```mermaid
graph LR
    Input --> EventSystem
    EventSystem --> Layout
    Style --> Layout
    Layout --> Rendering
    Resource --> Rendering
    Resource --> Style
    Animation --> Style
    Animation --> Layout
    Rendering --> UISnapshot
    UISnapshot --> Agent[Agent 评审]
```

## 设计原则

1. **单一职责**：每个子系统专注单一职责
2. **依赖抽象**：子系统间通过接口通信
3. **静态编译**：无运行时动态库依赖
