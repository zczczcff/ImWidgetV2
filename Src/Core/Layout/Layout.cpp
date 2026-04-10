// Layout.cpp - 布局系统实现
#include "Layout.h"

namespace ImWidgetV2
{

// ============================================================================
// FArrangedChildren
// ============================================================================
void FArrangedChildren::SortByZOrder()
{
    std::sort(m_Widgets.begin(), m_Widgets.end(),
        [](const FArrangedWidget& A, const FArrangedWidget& B)
        {
            return A.m_Geometry.m_ZOrder < B.m_Geometry.m_ZOrder;
        });
}

FArrangedWidget* FArrangedChildren::Find(SWidget* Widget)
{
    for (auto& Arranged : m_Widgets)
    {
        if (Arranged.m_pWidget == Widget)
            return &Arranged;
    }
    return nullptr;
}

} // namespace ImWidgetV2
