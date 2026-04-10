// SButton.h - 按钮控件
#pragma once

#include "../Layout/SWidget.h"
#include "../Style/EWidgetState.h"
#include "../EventSystem/Event.h"

namespace ImWidgetV2
{

// ============================================================================
// 按钮控件
// ============================================================================
class SButton : public SWidget
{
public:
    SButton();
    virtual ~SButton();

    // 属性
    void SetText(const FString& Text);
    FString GetText() const { return m_Text; }

    void SetButtonStyle(const FStyleSet* Style);
    const FStyleSet* GetButtonStyle() const { return m_pButtonStyle; }

    // 点击状态
    bool IsPressed() const { return m_bIsPressed; }
    void SetPressed(bool Pressed);

    // SWidget
    virtual FString GetTypeName() const override { return "Button"; }
    virtual SWidget::FReply OnPointerPressed(FPointerEvent& Event) override;
    virtual SWidget::FReply OnPointerReleased(FPointerEvent& Event) override;

    // 测量
    virtual FVector2 ComputeDesiredSize(float WidthConstraint) const override;

    // 点击事件 (使用无参数委托)
    using FOnClicked = FDelegate;
    void SetOnClicked(FOnClicked Handler);

protected:
    FString m_Text;
    const FStyleSet* m_pButtonStyle = nullptr;
    bool m_bIsPressed = false;

    FOnClicked m_OnClickedHandler;
};

} // namespace ImWidgetV2