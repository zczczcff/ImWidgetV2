# 输入系统 (Input)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [核心层](../CLAUDE.md)

封装 ImGui 的底层 IO 状态（ImGuiIO），提供高级、可配置的输入处理。

## 架构设计

### ImGuiIO 封装

```cpp
class FInputState {
    ImGuiIO& m_IO;

public:
    // 鼠标状态
    FVector2 GetMousePos() const;
    FVector2 GetMouseDelta() const;
    EMouseButton GetPressedButton() const;
    float GetMouseWheel() const;

    // 键盘状态
    bool IsKeyDown(EKeyCode Key) const;
    bool IsKeyPressed(EKeyCode Key) const;  // 本帧按下
    bool IsKeyReleased(EKeyCode Key) const;

    // 修饰键
    bool IsAltDown() const;
    bool IsCtrlDown() const;
    bool IsShiftDown() const;

    // 时间
    float GetDeltaTime() const;
    float GetTime() const;
};
```

### 输入捕获协调

| 状态 | 含义 |
|------|------|
| `WantCaptureKeyboard` | ImGui 想要接收键盘输入 |
| `WantCaptureMouse` | ImGui 想要接收鼠标输入 |
| `WantTextInput` | 需要显示屏幕键盘 |

### 平台后端适配

```cpp
// GLFW 事件转换
void FInputManager::OnGLFWKeyEvent(int Key, int ScanCode, int Action, int Mods);
void FInputManager::OnGLFWMouseButtonEvent(int Button, int Action, int Mods);
void FInputManager::OnGLFWCursorPosEvent(double X, double Y);

// SDL 事件转换
void FInputManager::OnSDLKeyEvent(const SDL_KeyboardEvent& Event);
void FInputManager::OnSDLMouseButtonEvent(const SDL_MouseButtonEvent& Event);
```

## 关键文件

| 文件 | 职责 |
|------|------|
| `FInputState.h` | 输入状态封装 |
| `FInputManager.h` | 全局输入管理器 |
| `EKeyCode.h` | 按键码枚举 |
| `EMouseButton.h` | 鼠标按钮枚举 |

## 依赖关系

- 依赖：`Platform/Window`（获取窗口消息）
- 被依赖：`Core/EventSystem`（生成事件）、`Core/Animation`（提供 DeltaTime）
