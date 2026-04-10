// WidgetReflector.h - Widget 检查器调试工具
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"
#include "../../Core/Layout/SWidget.h"
#include "../../Core/Style/EWidgetState.h"

namespace ImWidgetV2
{

// ============================================================================
// Widget 信息快照
// ============================================================================
struct FWidgetInfo
{
    FString Name;
    FString TypeName;
    FString Path;           // 在树中的路径
    bool bIsVisible = false;
    EWidgetState WidgetState = EWidgetState::Normal;

    // 几何信息
    FVector2 Position;
    FVector2 Size;
    FVector2 DesiredSize;

    // 子控件数量
    int32 ChildCount = 0;

    // 父控件名称
    FString ParentName;
};

// ============================================================================
// Widget 树检查器
// ============================================================================
class FWidgetReflector
{
public:
    // 单例
    static FWidgetReflector& Get();

    // 收集 Widget 信息
    FWidgetInfo CollectWidgetInfo(const SWidget* Widget);
    TArray<FWidgetInfo> CollectTreeInfo(const SWidget* RootWidget);

    // 获取选中的 Widget
    void SetSelectedWidget(const SWidget* Widget);
    const SWidget* GetSelectedWidget() const { return m_pSelectedWidget; }

    // 是否启用
    void SetEnabled(bool bEnabled) { m_bEnabled = bEnabled; }
    bool IsEnabled() const { return m_bEnabled; }

    // 是否可见
    void SetVisible(bool bVisible) { m_bIsVisible = bVisible; }
    bool IsVisible() const { return m_bIsVisible; }

private:
    FWidgetReflector() = default;

    const SWidget* m_pSelectedWidget = nullptr;
    bool m_bEnabled = false;
    bool m_bIsVisible = false;
};

} // namespace ImWidgetV2