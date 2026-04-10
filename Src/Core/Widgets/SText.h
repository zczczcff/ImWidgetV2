// SText.h - 文本控件
#pragma once

#include "../Layout/SWidget.h"

namespace ImWidgetV2
{

// ============================================================================
// 文本控件
// ============================================================================
class SText : public SWidget
{
public:
    SText();
    virtual ~SText();

    // 文本内容
    void SetText(const FString& Text);
    FString GetText() const { return m_Text; }

    // 颜色
    void SetColor(const FLinearColor& Color);
    FLinearColor GetColor() const { return m_Color; }

    // 对齐方式
    enum class EAlignment
    {
        Left,
        Center,
        Right
    };
    void SetAlignment(EAlignment Alignment) { m_Alignment = Alignment; }
    EAlignment GetAlignment() const { return m_Alignment; }

    // SWidget
    virtual FString GetTypeName() const override { return "Text"; }
    virtual FVector2 ComputeDesiredSize(float WidthConstraint) const override;

protected:
    FString m_Text;
    FLinearColor m_Color;
    EAlignment m_Alignment = EAlignment::Left;
};

} // namespace ImWidgetV2