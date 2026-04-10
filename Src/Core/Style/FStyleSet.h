// FStyleSet.h - 样式集定义
#pragma once

#include "FSlateBrush.h"
#include "FSlateColor.h"
#include "FSlateFontInfo.h"
#include "EWidgetState.h"
#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 样式集
// ============================================================================
class FStyleSet
{
public:
    FStyleSet(const FString& InName) : m_Name(InName) {}

    // ========================================================================
    // 颜色
    // ========================================================================
    void SetColor(const FName& Name, const FLinearColor& Color)
    {
        m_Colors[Name] = Color;
    }

    FLinearColor GetColor(const FName& Name) const
    {
        auto It = m_Colors.find(Name);
        return It != m_Colors.end() ? It->second : FLinearColor::White();
    }

    // ========================================================================
    // 画刷
    // ========================================================================
    void SetBrush(const FName& Name, const FSlateBrush& Brush)
    {
        m_Brushes[Name] = Brush;
    }

    const FSlateBrush* GetBrush(const FName& Name) const
    {
        auto It = m_Brushes.find(Name);
        return It != m_Brushes.end() ? &It->second : nullptr;
    }

    // ========================================================================
    // 状态画刷
    // ========================================================================
    void SetStateBrush(const FName& Name, EWidgetState State, const FSlateBrush& Brush)
    {
        m_StateBrushes[Name][State] = Brush;
    }

    const FSlateBrush* GetStateBrush(const FName& Name, EWidgetState State) const
    {
        auto SetIt = m_StateBrushes.find(Name);
        if (SetIt == m_StateBrushes.end()) return nullptr;

        auto StateIt = SetIt->second.find(State);
        if (StateIt == SetIt->second.end()) return nullptr;

        return &StateIt->second;
    }

    // ========================================================================
    // 字体
    // ========================================================================
    void SetFont(const FName& Name, const FSlateFontInfo& Font)
    {
        m_Fonts[Name] = Font;
    }

    const FSlateFontInfo* GetFont(const FName& Name) const
    {
        auto It = m_Fonts.find(Name);
        return It != m_Fonts.end() ? &It->second : nullptr;
    }

    // ========================================================================
    // 名称
    // ========================================================================
    FString GetName() const { return m_Name; }

    // ========================================================================
    // 默认样式集
    // ========================================================================
    static const FStyleSet& GetDefault();

private:
    FString m_Name;

    TMap<FName, FLinearColor> m_Colors;
    TMap<FName, FSlateBrush> m_Brushes;
    TMap<FName, TMap<EWidgetState, FSlateBrush>> m_StateBrushes;
    TMap<FName, FSlateFontInfo> m_Fonts;
};

} // namespace ImWidgetV2
