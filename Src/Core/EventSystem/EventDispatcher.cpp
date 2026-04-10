// EventDispatcher.cpp - 事件分发器实现
#include "EventDispatcher.h"
#include "Event.h"
#include "../Layout/SWidget.h"

namespace ImWidgetV2
{

// ============================================================================
// FEventDispatcher
// ============================================================================
FEventDispatcher::FEventDispatcher()
    : m_pMouseCapture(nullptr)
    , m_pKeyboardCapture(nullptr)
{
}

void FEventDispatcher::SetMouseCapture(SWidget* Widget)
{
    m_pMouseCapture = Widget;
}

void FEventDispatcher::ReleaseMouseCapture()
{
    m_pMouseCapture = nullptr;
}

void FEventDispatcher::SetKeyboardCapture(SWidget* Widget)
{
    m_pKeyboardCapture = Widget;
}

void FEventDispatcher::ReleaseKeyboardCapture()
{
    m_pKeyboardCapture = nullptr;
}

void FEventDispatcher::RouteEvent(TSharedPtr<FInputEvent> Event, SWidget* Target)
{
    if (!Target) return;

    if (Event->IsHandled()) return;

    if (Event->IsPointerEvent())
    {
        RoutePointerEvent(std::static_pointer_cast<FPointerEvent>(Event), Target);
    }
    else if (Event->IsKeyEvent())
    {
        RouteKeyEvent(std::static_pointer_cast<FKeyEvent>(Event), Target);
    }
}

void FEventDispatcher::RoutePointerEvent(TSharedPtr<FPointerEvent> Event, SWidget* Target)
{
    if (!Target) return;
    if (Event->IsHandled()) return;

    ExecuteTunnel(Target, Event);
}

void FEventDispatcher::RouteKeyEvent(TSharedPtr<FKeyEvent> Event, SWidget* Target)
{
    if (!Target) return;
    if (Event->IsHandled()) return;

    ExecuteBubble(Target, Event);
}

void FEventDispatcher::ExecuteTunnel(SWidget* Root, TSharedPtr<FInputEvent> Event)
{
    if (!Root || Event->IsHandled()) return;

    // 递归遍历子控件（简化实现）
    // 实际实现需要构建控件树并按深度排序
}

void FEventDispatcher::ExecuteBubble(SWidget* Source, TSharedPtr<FInputEvent> Event)
{
    if (!Source || Event->IsHandled()) return;

    // 冒泡到父控件
    // 实际实现需要遍历父控件链
}

} // namespace ImWidgetV2
