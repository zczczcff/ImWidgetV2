// SSlider.h - 滑动条控件
#pragma once

#include "../Layout/SWidget.h"

namespace ImWidgetV2
{

// ============================================================================
// 滑动条控件
// ============================================================================
class SSlider : public SWidget
{
public:
    SSlider();
    virtual ~SSlider();

    // 范围
    void SetRange(float Min, float Max);
    float GetMin() const { return m_Min; }
    float GetMax() const { return m_Max; }

    // 当前值
    void SetValue(float Value);
    float GetValue() const { return m_Value; }

    // 步进
    void SetStep(float Step) { m_Step = Step; }
    float GetStep() const { return m_Step; }

    // SWidget
    virtual FString GetTypeName() const override { return "Slider"; }
    virtual SWidget::FReply OnPointerPressed(FPointerEvent& Event) override;
    virtual SWidget::FReply OnPointerReleased(FPointerEvent& Event) override;
    virtual SWidget::FReply OnPointerMoved(FPointerEvent& Event) override;
    virtual FVector2 ComputeDesiredSize(float WidthConstraint) const override;

    // 值变化事件
    using FOnValueChanged = TDelegate_OneParam<float>;
    void SetOnValueChanged(FOnValueChanged Handler);

protected:
    float m_Min = 0.0f;
    float m_Max = 1.0f;
    float m_Value = 0.5f;
    float m_Step = 0.0f;  // 0 表示连续

    bool m_bIsDragging = false;

    FOnValueChanged m_OnValueChangedHandler;

    float ValueToPosition() const;
    float PositionToValue(float Position) const;
};

} // namespace ImWidgetV2