// SWidget.inl - SWidget 内联实现
#pragma once

inline ImWidgetV2::SWidget::SWidget()
    : m_pParent(nullptr)
    , m_WidgetState(EWidgetState::Normal)
    , m_bIsVisible(true)
{
}

inline ImWidgetV2::SWidget::~SWidget()
{
    ClearChildren();
}

inline void ImWidgetV2::SWidget::AddChild(TSharedPtr<SWidget> Child)
{
    if (Child)
    {
        Child->SetParent(this);
        m_Children.push_back(Child);
    }
}

inline void ImWidgetV2::SWidget::RemoveChild(SWidget* Child)
{
    m_Children.erase(
        std::remove_if(m_Children.begin(), m_Children.end(),
            [Child](const TSharedPtr<SWidget>& Ptr) { return Ptr.get() == Child; }),
        m_Children.end()
    );
}

inline void ImWidgetV2::SWidget::ClearChildren()
{
    m_Children.clear();
}

inline ImWidgetV2::FVector2 ImWidgetV2::SWidget::ComputeDesiredSize(float WidthConstraint) const
{
    FVector2 DesiredSize(0, 0);

    for (const auto& Child : m_Children)
    {
        if (Child->IsVisible())
        {
            FVector2 ChildSize = Child->ComputeDesiredSize(WidthConstraint);
            DesiredSize.X = std::max(DesiredSize.X, ChildSize.X);
            DesiredSize.Y += ChildSize.Y;
        }
    }

    return DesiredSize;
}

inline void ImWidgetV2::SWidget::OnArrangeChildren(const FArrangedChildren& Children, const FGeometry& AllottedGeometry) const
{
    // 默认实现：子控件按顺序排列
    float CurrentY = 0;
    for (size_t i = 0; i < Children.Num(); ++i)
    {
        FArrangedWidget& Arranged = const_cast<FArrangedChildren&>(Children)[i];
        Arranged.m_Geometry.m_Position = FVector2(AllottedGeometry.m_Position.X, CurrentY);
        CurrentY += Arranged.m_Geometry.m_Size.Y;
    }
}

inline ImWidgetV2::SWidget::FReply ImWidgetV2::SWidget::OnPointerPressed(FPointerEvent& Event)
{
    return FReply::Unhandled();
}

inline ImWidgetV2::SWidget::FReply ImWidgetV2::SWidget::OnPointerReleased(FPointerEvent& Event)
{
    return FReply::Unhandled();
}

inline ImWidgetV2::SWidget::FReply ImWidgetV2::SWidget::OnPointerMoved(FPointerEvent& Event)
{
    return FReply::Unhandled();
}

inline ImWidgetV2::SWidget::FReply ImWidgetV2::SWidget::OnKeyPressed(FKeyEvent& Event)
{
    return FReply::Unhandled();
}

inline ImWidgetV2::SWidget::FReply ImWidgetV2::SWidget::OnKeyReleased(FKeyEvent& Event)
{
    return FReply::Unhandled();
}

inline ImWidgetV2::SWidget::FReply ImWidgetV2::SWidget::OnCharInput(FCharEvent& Event)
{
    return FReply::Unhandled();
}
