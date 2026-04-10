# 事件分发系统 (EventSystem)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [核心层](../CLAUDE.md)

接管原始输入，封装为库内统一事件，按"隧道（从根到目标）->冒泡（从目标到根）"两阶段路由。

## 架构设计

### 事件类型体系

| 事件类 | 描述 | 关键成员 |
|--------|------|----------|
| `FInputEvent` | 基类，含修饰键状态 | `bAlt`, `bCtrl`, `bShift`, `bMeta` |
| `FPointerEvent` | 鼠标/触控事件 | `Position`, `Delta`, `Button`, `Wheel` |
| `FKeyEvent` | 键盘事件 | `KeyCode`, `ScanCode`, `bIsRepeat` |

### 路由策略

```
隧道阶段 (Preview)
RootWidget -> ... -> TargetWidget
    ↓ bIsHandled = true 时终止传播

冒泡阶段 (Standard)
TargetWidget -> ... -> RootWidget
    ↓ bIsHandled = true 时终止传播
```

### 委托机制 (UE Slate 风格)

```cpp
// 声明委托
DECLARE_DELEGATE(FOnClick)
DECLARE_DELEGATE_OneParam(FOnValueChanged, float)

// 绑定与触发
Button->OnClick.AddLambda([](){ /* ... */ });
Widget->OnClick.Execute();
```

## 关键文件

| 文件 | 职责 |
|------|------|
| `Event.h` | FInputEvent、FPointerEvent、FKeyEvent 定义 |
| `EventDispatcher.h` | 事件分发器，管理路由 |
| `Delegate.h` | UE 风格委托实现 |
| `InputComponent.h` | 事件处理组件 |

## 与 ImGui 集成

1. 在 `ImGui::NewFrame()` 前获取原始输入
2. 转换为库内事件并分发
3. 未处理事件转换为 ImGuiIO 数据

## 依赖关系

- 依赖：`Core/Input`（获取原始输入状态）
- 被依赖：`Core/Layout`（控件需响应事件）、`Platform/Window`（原始输入来源）
