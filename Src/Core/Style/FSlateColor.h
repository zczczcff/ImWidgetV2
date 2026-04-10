// FSlateColor.h - 颜色类型
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 颜色类型
// ============================================================================
class FSlateColor
{
public:
    enum class EType
    {
        Specific,
        UseColor,
        UseColor_Softly,
        UseColor_VerySoftly
    };

    FSlateColor()
        : m_Type(EType::Specific)
        , m_SpecifiedColor(FLinearColor::White())
    {}

    explicit FSlateColor(const FLinearColor& Color)
        : m_Type(EType::Specific)
        , m_SpecifiedColor(Color)
    {}

    static FSlateColor MakeWhite() { return FSlateColor(FLinearColor::White()); }
    static FSlateColor MakeBlack() { return FSlateColor(FLinearColor::Black()); }
    static FSlateColor MakeTransparent() { return FSlateColor(FLinearColor::Transparent()); }
    static FSlateColor Make(float R, float G, float B, float A = 1.0f)
    {
        return FSlateColor(FLinearColor(R, G, B, A));
    }

    const FLinearColor& GetColor() const { return m_SpecifiedColor; }
    EType GetType() const { return m_Type; }

private:
    EType m_Type;
    FLinearColor m_SpecifiedColor;
};

} // namespace ImWidgetV2
