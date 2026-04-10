// SText.cpp - 文本控件实现
#include "SText.h"

namespace ImWidgetV2
{

// ============================================================================
// SText 实现
// ============================================================================
SText::SText()
    : m_Color(1.0f, 1.0f, 1.0f, 1.0f)
{
}

SText::~SText()
{
}

void SText::SetText(const FString& Text)
{
    m_Text = Text;
}

void SText::SetColor(const FLinearColor& Color)
{
    m_Color = Color;
}

FVector2 SText::ComputeDesiredSize(float WidthConstraint) const
{
    // 简单的尺寸计算：基于文本长度
    float CharWidth = 8.0f;
    float Height = 16.0f;

    if (WidthConstraint > 0 && m_Text.length() > 0)
    {
        float TextWidth = static_cast<float>(m_Text.length()) * CharWidth;
        if (WidthConstraint > 0 && TextWidth > WidthConstraint)
        {
            // 估算换行后的高度
            int32 Lines = static_cast<int32>(TextWidth / WidthConstraint) + 1;
            return FVector2(WidthConstraint, Height * Lines);
        }
        return FVector2(TextWidth, Height);
    }

    return FVector2(static_cast<float>(m_Text.length()) * CharWidth, Height);
}

} // namespace ImWidgetV2