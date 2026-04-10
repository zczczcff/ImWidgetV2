// FArrangedWidget.h - 排列后的控件
#pragma once

#include "FGeometry.h"
#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// 前向声明
class SWidget;

// ============================================================================
// 排列后的控件（控件 + 几何信息）
// ============================================================================
struct FArrangedWidget
{
    SWidget* m_pWidget;
    FGeometry m_Geometry;

    FArrangedWidget()
        : m_pWidget(nullptr)
    {}

    FArrangedWidget(SWidget* Widget, const FGeometry& Geometry)
        : m_pWidget(Widget)
        , m_Geometry(Geometry)
    {}

    bool IsValid() const { return m_pWidget != nullptr; }
};

// ============================================================================
// 排列后的子控件数组
// ============================================================================
class FArrangedChildren
{
public:
    void Add(const FArrangedWidget& Widget)
    {
        m_Widgets.push_back(Widget);
    }

    void Clear()
    {
        m_Widgets.clear();
    }

    size_t Num() const { return m_Widgets.size(); }
    bool IsEmpty() const { return m_Widgets.empty(); }

    FArrangedWidget& operator[](size_t Index) { return m_Widgets[Index]; }
    const FArrangedWidget& operator[](size_t Index) const { return m_Widgets[Index]; }

    // 按 ZOrder 排序
    void SortByZOrder();

    // 查找特定控件
    FArrangedWidget* Find(SWidget* Widget);

private:
    TArray<FArrangedWidget> m_Widgets;
};

} // namespace ImWidgetV2
