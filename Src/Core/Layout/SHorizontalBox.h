// SHorizontalBox.h - 水平布局容器
#pragma once

#include "SWidget.h"
#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 水平框条目
// ============================================================================
class SHorizontalBoxSlot
{
public:
    SHorizontalBoxSlot* SetSize(float Size) { m_Size = Size; return this; }
    SHorizontalBoxSlot* SetPadding(float Padding) { m_Padding = Padding; return this; }
    SHorizontalBoxSlot* SetHorizontalAlignment(float Alignment) { m_HorizontalAlignment = Alignment; return this; }
    SHorizontalBoxSlot* SetVerticalAlignment(float Alignment) { m_VerticalAlignment = Alignment; return this; }

    float m_Size = 1.0f;
    float m_Padding = 0.0f;
    float m_HorizontalAlignment = 0.0f;
    float m_VerticalAlignment = 0.0f;

private:
    SWidget* m_pContent;
    int32 m_Index;

    friend class SHorizontalBox;
};

// ============================================================================
// 水平布局容器
// ============================================================================
class SHorizontalBox : public SWidget
{
public:
    SHorizontalBox();
    virtual ~SHorizontalBox() override;

    // SWidget
    virtual FString GetTypeName() const override { return "HorizontalBox"; }
    virtual FVector2 ComputeDesiredSize(float WidthConstraint = -1.0f) const override;
    virtual void OnArrangeChildren(const FArrangedChildren& Children, const FGeometry& AllottedGeometry) const override;

    // 子控件添加
    SHorizontalBoxSlot* AddSlot();
    SHorizontalBoxSlot* InsertSlot(int32 Index);

    // 槽位操作
    int32 NumSlots() const { return static_cast<int32>(m_Slots.size()); }
    void ClearSlots();

private:
    TArray<SHorizontalBoxSlot> m_Slots;
    float m_SlotPadding;
};

} // namespace ImWidgetV2
