// SVerticalBox.inl - SVerticalBox 内联实现
#pragma once

inline ImWidgetV2::SVerticalBox::SVerticalBox()
    : m_SlotPadding(4.0f)
{
}

inline ImWidgetV2::SVerticalBox::~SVerticalBox()
{
    ClearSlots();
}

inline ImWidgetV2::FVector2 ImWidgetV2::SVerticalBox::ComputeDesiredSize(float WidthConstraint) const
{
    float TotalHeight = 0;
    float MaxWidth = 0;
    float TotalWeight = 0;

    for (const auto& Slot : m_Slots)
    {
        TotalWeight += Slot.m_Size;
    }

    if (TotalWeight > 0 && WidthConstraint > 0)
    {
        float UsedHeight = (m_Slots.size() - 1) * m_SlotPadding;
        float AvailableHeight = WidthConstraint - UsedHeight;

        for (size_t i = 0; i < m_Children.size() && i < m_Slots.size(); ++i)
        {
            const auto& Child = m_Children[i];
            const auto& Slot = m_Slots[i];

            if (Child->IsVisible())
            {
                float SlotWidth = AvailableHeight * (Slot.m_Size / TotalWeight);
                FVector2 ChildSize = Child->ComputeDesiredSize(SlotWidth);
                MaxWidth = std::max(MaxWidth, ChildSize.X);
            }
        }
    }

    for (const auto& Child : m_Children)
    {
        if (Child->IsVisible())
        {
            FVector2 ChildSize = Child->ComputeDesiredSize(WidthConstraint);
            MaxWidth = std::max(MaxWidth, ChildSize.X);
            TotalHeight += ChildSize.Y + m_SlotPadding;
        }
    }

    if (TotalHeight > 0 && !m_Children.empty())
    {
        TotalHeight -= m_SlotPadding;
    }

    return FVector2(MaxWidth, TotalHeight);
}

inline void ImWidgetV2::SVerticalBox::OnArrangeChildren(const FArrangedChildren& Children, const FGeometry& AllottedGeometry) const
{
    float CurrentY = 0;
    float TotalWeight = 0;
    float TotalPadding = static_cast<float>(m_Slots.size() - 1) * m_SlotPadding;

    for (const auto& Slot : m_Slots)
    {
        TotalWeight += Slot.m_Size;
    }

    for (size_t i = 0; i < Children.Num() && i < m_Slots.size(); ++i)
    {
        const FArrangedWidget& Arranged = Children[i];
        const SVerticalBoxSlot& Slot = m_Slots[i];

        FVector2 ChildDesired = Arranged.m_pWidget->ComputeDesiredSize(AllottedGeometry.GetWidth());
        float SlotHeight = ChildDesired.Y;

        if (TotalWeight > 0)
        {
            float TotalHeightMinusPadding = AllottedGeometry.GetHeight() - TotalPadding;
            SlotHeight = TotalHeightMinusPadding * (Slot.m_Size / TotalWeight);
        }

        float SlotX = Slot.m_HorizontalAlignment * (AllottedGeometry.GetWidth() - ChildDesired.X);

        const_cast<FArrangedChildren&>(Children)[i].m_Geometry.m_Position =
            FVector2(AllottedGeometry.GetLeft() + SlotX, AllottedGeometry.GetTop() + CurrentY);
        const_cast<FArrangedChildren&>(Children)[i].m_Geometry.m_Size =
            FVector2(AllottedGeometry.GetWidth(), SlotHeight);

        CurrentY += SlotHeight + m_SlotPadding;
    }
}

inline ImWidgetV2::SVerticalBoxSlot* ImWidgetV2::SVerticalBox::AddSlot()
{
    m_Slots.push_back(SVerticalBoxSlot());
    return &m_Slots.back();
}

inline ImWidgetV2::SVerticalBoxSlot* ImWidgetV2::SVerticalBox::InsertSlot(int32 Index)
{
    Index = std::clamp(Index, 0, static_cast<int32>(m_Slots.size()));
    m_Slots.insert(m_Slots.begin() + Index, SVerticalBoxSlot());
    return &m_Slots[Index];
}

inline void ImWidgetV2::SVerticalBox::ClearSlots()
{
    m_Slots.clear();
    ClearChildren();
}
