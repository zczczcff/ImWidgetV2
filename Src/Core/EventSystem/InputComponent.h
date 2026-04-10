// InputComponent.h - 输入处理组件
#pragma once

#include "Event.h"
#include "Delegate.h"
#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 输入处理组件
// ============================================================================
class SWidget;

class FInputComponent
{
public:
    FInputComponent(SWidget* Owner);

    // 事件绑定
    void OnPointerPressed(TDelegate_OneParam<FPointerEvent&> Handler);
    void OnPointerReleased(TDelegate_OneParam<FPointerEvent&> Handler);
    void OnPointerMoved(TDelegate_OneParam<FPointerEvent&> Handler);
    void OnKeyPressed(TDelegate_OneParam<FKeyEvent&> Handler);
    void OnKeyReleased(TDelegate_OneParam<FKeyEvent&> Handler);
    void OnCharInput(TDelegate_OneParam<FCharEvent&> Handler);

    // 事件处理
    bool HandlePointerEvent(FPointerEvent& Event);
    bool HandleKeyEvent(FKeyEvent& Event);
    bool HandleCharEvent(FCharEvent& Event);

    // 启用/禁用
    void SetEnabled(bool bEnabled) { m_bEnabled = bEnabled; }
    bool IsEnabled() const { return m_bEnabled; }

    // 优先级
    void SetPriority(int32 Priority) { m_Priority = Priority; }
    int32 GetPriority() const { return m_Priority; }

private:
    SWidget* m_pOwner;
    bool m_bEnabled;
    int32 m_Priority;

    // 事件处理器
    TDelegate_OneParam<FPointerEvent&> m_OnPointerPressed;
    TDelegate_OneParam<FPointerEvent&> m_OnPointerReleased;
    TDelegate_OneParam<FPointerEvent&> m_OnPointerMoved;
    TDelegate_OneParam<FKeyEvent&> m_OnKeyPressed;
    TDelegate_OneParam<FKeyEvent&> m_OnKeyReleased;
    TDelegate_OneParam<FCharEvent&> m_OnCharInput;
};

} // namespace ImWidgetV2
