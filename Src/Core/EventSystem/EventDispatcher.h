// EventDispatcher.h - 事件分发器
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// 前向声明
class SWidget;
class FInputEvent;
class FPointerEvent;
class FKeyEvent;

// ============================================================================
// 事件路由策略
// ============================================================================
enum class EEventRoute
{
    Tunnel,   // 隧道阶段：父控件 -> 子控件
    Bubble    // 冒泡阶段：子控件 -> 父控件
};

// ============================================================================
// 事件分发器
// ============================================================================
class FEventDispatcher
{
public:
    FEventDispatcher();

    // 事件分发
    void RouteEvent(TSharedPtr<FInputEvent> Event, SWidget* Target);
    void RoutePointerEvent(TSharedPtr<FPointerEvent> Event, SWidget* Target);
    void RouteKeyEvent(TSharedPtr<FKeyEvent> Event, SWidget* Target);

    // 事件捕获
    void SetMouseCapture(SWidget* Widget);
    void ReleaseMouseCapture();
    SWidget* GetMouseCapture() const { return m_pMouseCapture; }

    void SetKeyboardCapture(SWidget* Widget);
    void ReleaseKeyboardCapture();
    SWidget* GetKeyboardCapture() const { return m_pKeyboardCapture; }

    // 路由阶段
    void ExecuteTunnel(SWidget* Root, TSharedPtr<FInputEvent> Event);
    void ExecuteBubble(SWidget* Source, TSharedPtr<FInputEvent> Event);

private:
    SWidget* m_pMouseCapture;
    SWidget* m_pKeyboardCapture;
};

} // namespace ImWidgetV2
