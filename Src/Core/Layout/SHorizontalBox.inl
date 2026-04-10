// SHorizontalBox.inl - SHorizontalBox 内联实现
#pragma once

inline ImWidgetV2::SHorizontalBox::SHorizontalBox()
    : m_SlotPadding(4.0f)
{
}

inline ImWidgetV2::SHorizontalBox::~SHorizontalBox()
{
    ClearSlots();
}

inline ImWidgetV2::FVector2 ImWidgetV2::SHorizontalBox::ComputeDesiredSize(float WidthConstraint) const
{
    float TotalWidth = 0;
    float MaxHeight = 0;

    for (const auto& Child : m_Children)
    {
        if (Child->IsVisible())
        {
            FVector2 ChildSize = Child->ComputeDesiredSize(-1);
            TotalWidth += ChildSize.X + m_SlotPadding;
            MaxHeight = std::max(MaxHeight, ChildSize.Y);
        }
    }

    if (TotalWidth > 0 && !m_Children.empty())
    {
        TotalWidth -= m_SlotPadding;
    }

    return FVector2(TotalWidth, MaxHeight);
}

inline void ImWidgetV2::SHorizontalBox::OnArrangeChildren(const FArrangedChildren& Children, const FGeometry& AllottedGeometry) const
{
    float CurrentX = 0;

    for (size_t i = 0; i < Children.Num() && i < m_Slots.size(); ++i)
    {
        const FArrangedWidget& Arranged = Children[i];
        const SHorizontalBoxSlot& Slot = m_Slots[i];

        FVector2 ChildDesired = Arranged.m_pWidget->ComputeDesiredSize(-1);
        float SlotWidth = ChildDesired.X;
        float SlotHeight = Slot.m_VerticalAlignment * (AllottedGeometry.GetHeight() - ChildDesired.Y);

        const_cast<FArrangedChildren&>(Children)[i].m_Geometry.m_Position =
            FVector2(AllottedGeometry.GetLeft() + CurrentX, AllottedGeometry.GetTop() + SlotHeight);
        const_cast<FArrangedChildren&>(Children)[i].m_Geometry.m_Size =
            FVector2(SlotWidth, AllottedGeometry.GetHeight());

        CurrentX += SlotWidth + m_SlotPadding;
    }
}

inline ImWidgetV2::SHorizontalBoxSlot* ImWidgetV2::SHorizontalBox::AddSlot()
{
    m_Slots.push_back(SHorizontalBoxSlot());
    return &m_Slots.back();
}

inline ImWidgetV2::SHorizontalBoxSlot* ImWidgetV2::SHorizontalBox::InsertSlot(int32 Index)
{
    Index = std::clamp(Index, 0, static_cast<int32>(m_Slots.size()));
    m_Slots.insert(m_Slots.begin() + Index, SHorizontalBoxSlot());
    return &m_Slots[Index];
}

inline void ImWidgetV2::SHorizontalBox::ClearSlots()
{
    m_Slots.clear();
    ClearChildren();
}
