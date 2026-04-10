// SCanvas.inl - SCanvas 内联实现
#pragma once

inline ImWidgetV2::SCanvas::SCanvas()
{
}

inline ImWidgetV2::SCanvas::~SCanvas()
{
    ClearSlots();
}

inline ImWidgetV2::FVector2 ImWidgetV2::SCanvas::ComputeDesiredSize(float WidthConstraint) const
{
    float MaxX = 0;
    float MaxY = 0;

    for (const auto& Slot : m_Slots)
    {
        if (Slot.m_Size.X > 0)
            MaxX = std::max(MaxX, Slot.m_Position.X + Slot.m_Size.X);
        if (Slot.m_Size.Y > 0)
            MaxY = std::max(MaxY, Slot.m_Position.Y + Slot.m_Size.Y);
    }

    return FVector2(MaxX, MaxY);
}

inline void ImWidgetV2::SCanvas::OnArrangeChildren(const FArrangedChildren& Children, const FGeometry& AllottedGeometry) const
{
    for (size_t i = 0; i < Children.Num() && i < m_Slots.size(); ++i)
    {
        const FArrangedWidget& Arranged = Children[i];
        const SCanvasSlot& Slot = m_Slots[i];

        FVector2 FinalPosition = Slot.m_Position;
        FVector2 FinalSize = Slot.m_Size;

        if (FinalSize.X < 0)
        {
            FinalSize.X = Arranged.m_pWidget->ComputeDesiredSize(-1).X;
        }
        if (FinalSize.Y < 0)
        {
            FinalSize.Y = Arranged.m_pWidget->ComputeDesiredSize(-1).Y;
        }

        const_cast<FArrangedChildren&>(Children)[i].m_Geometry.m_Position =
            FVector2(AllottedGeometry.GetLeft() + FinalPosition.X,
                     AllottedGeometry.GetTop() + FinalPosition.Y);
        const_cast<FArrangedChildren&>(Children)[i].m_Geometry.m_Size = FinalSize;
        const_cast<FArrangedChildren&>(Children)[i].m_Geometry.m_ZOrder = Slot.m_ZOrder;
    }
}

inline ImWidgetV2::SCanvasSlot* ImWidgetV2::SCanvas::AddSlot()
{
    m_Slots.push_back(SCanvasSlot());
    return &m_Slots.back();
}

inline void ImWidgetV2::SCanvas::RemoveSlot(SWidget* Widget)
{
    auto It = std::find_if(m_Slots.begin(), m_Slots.end(),
        [Widget](const SCanvasSlot& Slot) { return Slot.m_pContent == Widget; });
    if (It != m_Slots.end())
    {
        m_Slots.erase(It);
    }
}

inline ImWidgetV2::SCanvasSlot* ImWidgetV2::SCanvas::FindSlot(SWidget* Widget) const
{
    for (auto& Slot : m_Slots)
    {
        if (Slot.m_pContent == Widget)
            return const_cast<SCanvasSlot*>(&Slot);
    }
    return nullptr;
}

inline void ImWidgetV2::SCanvas::ClearSlots()
{
    m_Slots.clear();
    ClearChildren();
}
