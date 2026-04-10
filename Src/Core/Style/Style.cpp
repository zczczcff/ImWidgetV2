// Style.cpp - 样式系统实现
#include "Style.h"

namespace ImWidgetV2
{

// ============================================================================
// FStyleSet 默认样式集
// ============================================================================
const FStyleSet& FStyleSet::GetDefault()
{
    static FStyleSet DefaultStyle("Default");

    // 基础颜色
    DefaultStyle.SetColor("White", FLinearColor::White());
    DefaultStyle.SetColor("Black", FLinearColor::Black());
    DefaultStyle.SetColor("Gray", FLinearColor(0.5f, 0.5f, 0.5f, 1.0f));
    DefaultStyle.SetColor("Red", FLinearColor::Red());
    DefaultStyle.SetColor("Green", FLinearColor::Green());
    DefaultStyle.SetColor("Blue", FLinearColor::Blue());

    // 按钮画刷
    FSlateBrush ButtonNormal;
    ButtonNormal.m_DrawType = ESlateBrushDrawType::Box;
    ButtonNormal.m_Tint = FLinearColor(0.2f, 0.2f, 0.2f, 1.0f);
    ButtonNormal.m_CornerRadius = 4.0f;
    DefaultStyle.SetBrush("Button.Normal", ButtonNormal);

    FSlateBrush ButtonHovered;
    ButtonHovered.m_DrawType = ESlateBrushDrawType::Box;
    ButtonHovered.m_Tint = FLinearColor(0.3f, 0.3f, 0.3f, 1.0f);
    ButtonHovered.m_CornerRadius = 4.0f;
    DefaultStyle.SetBrush("Button.Hovered", ButtonHovered);

    FSlateBrush ButtonPressed;
    ButtonPressed.m_DrawType = ESlateBrushDrawType::Box;
    ButtonPressed.m_Tint = FLinearColor(0.1f, 0.1f, 0.1f, 1.0f);
    ButtonPressed.m_CornerRadius = 4.0f;
    DefaultStyle.SetBrush("Button.Pressed", ButtonPressed);

    // 边框
    FSlateBrush Border;
    Border.m_DrawType = ESlateBrushDrawType::Border;
    Border.m_Tint = FLinearColor(0.3f, 0.3f, 0.3f, 1.0f);
    DefaultStyle.SetBrush("Border", Border);

    return DefaultStyle;
}

// ============================================================================
// FStyleManager
// ============================================================================
FStyleManager& FStyleManager::Get()
{
    static FStyleManager Instance;
    return Instance;
}

void FStyleManager::RegisterStyle(const FStyleSet& Style)
{
    m_Styles[Style.GetName()] = TUniquePtr<FStyleSet>(new FStyleSet(Style));
}

void FStyleManager::UnregisterStyle(const FString& Name)
{
    m_Styles.erase(Name);
}

const FStyleSet* FStyleManager::GetStyle(const FString& Name) const
{
    auto It = m_Styles.find(Name);
    return It != m_Styles.end() ? It->second.get() : nullptr;
}

void FStyleManager::SetActiveStyle(const FString& Name)
{
    m_pActiveStyle = GetStyle(Name);
}

void FStyleManager::CreateDefaultStyle()
{
    static bool bCreated = false;
    if (!bCreated)
    {
        RegisterStyle(FStyleSet::GetDefault());
        SetActiveStyle("Default");
        bCreated = true;
    }
}

} // namespace ImWidgetV2
