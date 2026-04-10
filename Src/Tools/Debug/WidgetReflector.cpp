// WidgetReflector.cpp - Widget 检查器实现
#include "WidgetReflector.h"

namespace ImWidgetV2
{

// ============================================================================
// FWidgetReflector 实现
// ============================================================================
FWidgetReflector& FWidgetReflector::Get()
{
    static FWidgetReflector Instance;
    return Instance;
}

FWidgetInfo FWidgetReflector::CollectWidgetInfo(const SWidget* Widget)
{
    FWidgetInfo Info;

    if (!Widget)
    {
        return Info;
    }

    Info.Name = Widget->GetName();
    Info.TypeName = Widget->GetTypeName();
    Info.bIsVisible = Widget->IsVisible();
    Info.WidgetState = Widget->GetWidgetState();

    // 几何信息
    const FGeometry& Geometry = Widget->GetGeometry();
    Info.Position = Geometry.m_Position;
    Info.Size = Geometry.m_Size;
    Info.DesiredSize = Widget->ComputeDesiredSize();

    // 子控件
    Info.ChildCount = static_cast<int32>(Widget->GetChildren().size());

    // 父控件
    SWidget* Parent = Widget->GetParent();
    Info.ParentName = Parent ? Parent->GetName() : "";

    return Info;
}

TArray<FWidgetInfo> FWidgetReflector::CollectTreeInfo(const SWidget* RootWidget)
{
    TArray<FWidgetInfo> AllWidgets;

    if (!RootWidget)
    {
        return AllWidgets;
    }

    // 递归收集
    std::function<void(const SWidget*, FString)> CollectRecursive;
    CollectRecursive = [&](const SWidget* Widget, FString ParentPath)
    {
        if (!Widget)
        {
            return;
        }

        FWidgetInfo Info = CollectWidgetInfo(Widget);

        if (ParentPath.empty())
        {
            Info.Path = Info.Name.empty() ? Info.TypeName : Info.Name;
        }
        else
        {
            Info.Path = ParentPath + " > " + (Info.Name.empty() ? Info.TypeName : Info.Name);
        }

        AllWidgets.push_back(Info);

        // 递归子控件
        for (const auto& Child : Widget->GetChildren())
        {
            CollectRecursive(Child.get(), Info.Path);
        }
    };

    CollectRecursive(RootWidget, "");

    return AllWidgets;
}

void FWidgetReflector::SetSelectedWidget(const SWidget* Widget)
{
    m_pSelectedWidget = Widget;
}

} // namespace ImWidgetV2