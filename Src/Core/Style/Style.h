// Style.h - 样式系统主头文件
#pragma once

#include "FStyleSet.h"
#include "FSlateBrush.h"
#include "FSlateColor.h"
#include "FSlateFontInfo.h"
#include "EWidgetState.h"

namespace ImWidgetV2
{

// ============================================================================
// 全局样式管理器
// ============================================================================
class FStyleManager
{
public:
    static FStyleManager& Get();

    // 样式集管理
    void RegisterStyle(const FStyleSet& Style);
    void UnregisterStyle(const FString& Name);
    const FStyleSet* GetStyle(const FString& Name) const;
    const FStyleSet* GetActiveStyle() const { return m_pActiveStyle; }
    void SetActiveStyle(const FString& Name);

    // 创建默认样式集
    void CreateDefaultStyle();

private:
    FStyleManager() = default;

    TMap<FString, TUniquePtr<FStyleSet>> m_Styles;
    const FStyleSet* m_pActiveStyle = nullptr;
};

// 便捷函数
inline const FStyleSet& GetDefaultStyle()
{
    return FStyleManager::Get().GetActiveStyle() ? *FStyleManager::Get().GetActiveStyle() : FStyleSet::GetDefault();
}

} // namespace ImWidgetV2
