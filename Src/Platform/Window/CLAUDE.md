# 窗口管理系统 (Window)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [平台层](../CLAUDE.md)

管理顶层窗口（可拖拽、调整大小、停靠），封装 ImGui 窗口标志。

## 架构设计

### SWindow 结构

```cpp
class SWindow : public SWidget {
    FString m_Title;              // 窗口标题
    FVector2 m_Position;          // 窗口位置
    FVector2 m_Size;              // 窗口大小
    EWindowFlags m_Flags;         // ImGui 窗口标志

    // 交互状态
    bool m_bIsMoving;
    bool m_bIsResizing;
    bool m_bCloseRequested;

public:
    // 窗口操作
    void SetTitle(const FString& Title);
    void SetPosition(const FVector2& Pos);
    void SetSize(const FVector2& Size);
    void SetFlags(EWindowFlags Flags);

    bool IsCloseRequested() const;
    void RequestClose();
};
```

### 窗口标志

| 标志 | ImGui 对应 | 描述 |
|------|-----------|------|
| `NoTitleBar` | `ImGuiWindowFlags_NoTitleBar` | 无标题栏 |
| `NoResize` | `ImGuiWindowFlags_NoResize` | 不可调整大小 |
| `NoMove` | `ImGuiWindowFlags_NoMove` | 不可移动 |
| `NoCollapse` | `ImGuiWindowFlags_NoCollapse` | 不可折叠 |
| `AlwaysAutoResize` | `ImGuiWindowFlags_AlwaysAutoResize` | 自动调整大小 |

## 关键文件

| 文件 | 职责 |
|------|------|
| `SWindow.h` | 窗口控件定义 |
| `EWindowFlags.h` | 窗口标志枚举 |
| `WindowManager.h` | 窗口管理器 |

## 依赖关系

- 依赖：`Core/Layout`、`Core/EventSystem`
- 被依赖：`Application`（主循环）、`Platform/Viewport`（视口容器）
