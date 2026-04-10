// SButton.cpp - 按钮控件实现
#include "SButton.h"
#include "../Style/Style.h"
#include "../EventSystem/Event.h"

namespace ImWidgetV2
{

// ============================================================================
// SButton 实现
// ============================================================================
SButton::SButton()
{
    m_pButtonStyle = &GetDefaultStyle();
}

SButton::~SButton()
{
}

void SButton::SetText(const FString& Text)
{
    m_Text = Text;
}

void SButton::SetButtonStyle(const FStyleSet* Style)
{
    m_pButtonStyle = Style;
    if (Style)
    {
        SetStyle(Style);
    }
}

void SButton::SetPressed(bool Pressed)
{
    if (m_bIsPressed != Pressed)
    {
        m_bIsPressed = Pressed;
        SetWidgetState(Pressed ? EWidgetState::Pressed : EWidgetState::Normal);
    }
}

SWidget::FReply SButton::OnPointerPressed(FPointerEvent& Event)
{
    SetPressed(true);
    return SWidget::FReply::Handled();
}

SWidget::FReply SButton::OnPointerReleased(FPointerEvent& Event)
{
    if (IsPressed())
    {
        SetPressed(false);

        // 检查鼠标是否在按钮内
        FGeometry Geometry = GetGeometry();
        FVector2 MousePos = Event.m_Position;

        if (Geometry.Contains(MousePos))
        {
            // 触发点击回调
            if (m_OnClickedHandler.IsBound())
            {
                m_OnClickedHandler.Execute();
            }
            return SWidget::FReply::Handled();
        }
    }

    SetPressed(false);
    return SWidget::FReply::Unhandled();
}

FVector2 SButton::ComputeDesiredSize(float WidthConstraint) const
{
    // 简单的尺寸计算：文本宽度 + padding
    float Width = static_cast<float>(m_Text.length()) * 8.0f + 20.0f;
    float Height = 24.0f;
    return FVector2(Width, Height);
}

void SButton::SetOnClicked(FOnClicked Handler)
{
    m_OnClickedHandler = Handler;
}

} // namespace ImWidgetV2