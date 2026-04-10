// SSlider.cpp - 滑动条控件实现
#include "SSlider.h"
#include "../EventSystem/Event.h"

namespace ImWidgetV2
{

// ============================================================================
// SSlider 实现
// ============================================================================
SSlider::SSlider()
{
}

SSlider::~SSlider()
{
}

void SSlider::SetRange(float Min, float Max)
{
    m_Min = Min;
    m_Max = Max;
    m_Value = std::max(m_Min, std::min(m_Max, m_Value));
}

void SSlider::SetValue(float Value)
{
    float NewValue = std::max(m_Min, std::min(m_Max, Value));

    if (m_Step > 0.0f)
    {
        NewValue = std::round(NewValue / m_Step) * m_Step;
    }

    if (NewValue != m_Value)
    {
        m_Value = NewValue;
        if (m_OnValueChangedHandler.IsBound())
        {
            m_OnValueChangedHandler.Execute(m_Value);
        }
    }
}

SWidget::FReply SSlider::OnPointerPressed(FPointerEvent& Event)
{
    FGeometry Geometry = GetGeometry();
    FVector2 MousePos = Event.m_Position;

    if (Geometry.Contains(MousePos))
    {
        m_bIsDragging = true;
        float NewValue = PositionToValue(MousePos.X - Geometry.GetLeft());
        SetValue(NewValue);
        return SWidget::FReply::Handled();
    }

    return SWidget::FReply::Unhandled();
}

SWidget::FReply SSlider::OnPointerReleased(FPointerEvent& Event)
{
    m_bIsDragging = false;
    return SWidget::FReply::Handled();
}

SWidget::FReply SSlider::OnPointerMoved(FPointerEvent& Event)
{
    if (m_bIsDragging)
    {
        FGeometry Geometry = GetGeometry();
        FVector2 MousePos = Event.m_Position;
        float NewValue = PositionToValue(MousePos.X - Geometry.GetLeft());
        SetValue(NewValue);
        return SWidget::FReply::Handled();
    }

    return SWidget::FReply::Unhandled();
}

FVector2 SSlider::ComputeDesiredSize(float WidthConstraint) const
{
    float Height = 24.0f;
    float Width = (WidthConstraint > 0) ? WidthConstraint : 150.0f;
    return FVector2(Width, Height);
}

void SSlider::SetOnValueChanged(FOnValueChanged Handler)
{
    m_OnValueChangedHandler = Handler;
}

float SSlider::ValueToPosition() const
{
    float Range = m_Max - m_Min;
    if (Range <= 0.0f) return 0.0f;

    FGeometry Geometry = GetGeometry();
    float Ratio = (m_Value - m_Min) / Range;
    return Ratio * Geometry.GetWidth();
}

float SSlider::PositionToValue(float Position) const
{
    FGeometry Geometry = GetGeometry();
    float Ratio = Position / Geometry.GetWidth();
    return m_Min + Ratio * (m_Max - m_Min);
}

} // namespace ImWidgetV2