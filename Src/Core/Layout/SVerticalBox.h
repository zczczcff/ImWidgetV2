// SVerticalBox.h - 垂直布局容器
#pragma once

#include "SWidget.h"
#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 垂直框条目
// ============================================================================
class SVerticalBoxSlot
{
public:
    SVerticalBoxSlot* SetSize(float Size) { m_Size = Size; return this; }
    SVerticalBoxSlot* SetPadding(float Padding) { m_Padding = Padding; return this; }
    SVerticalBoxSlot* SetHorizontalAlignment(float Alignment) { m_HorizontalAlignment = Alignment; return this; }
    SVerticalBoxSlot* SetVerticalAlignment(float Alignment) { m_VerticalAlignment = Alignment; return this; }

    float m_Size = 1.0f;         // 权重
    float m_Padding = 0.0f;       // 内边距
    float m_HorizontalAlignment = 0.0f;  // 左对齐
    float m_VerticalAlignment = 0.0f;    // 上对齐

private:
    SWidget* m_pContent;
    int32 m_Index;

    friend class SVerticalBox;
};

// ============================================================================
// 垂直布局容器
// ============================================================================
class SVerticalBox : public SWidget
{
public:
    SVerticalBox();
    virtual ~SVerticalBox() override;

    // SWidget
    virtual FString GetTypeName() const override { return "VerticalBox"; }
    virtual FVector2 ComputeDesiredSize(float WidthConstraint = -1.0f) const override;
    virtual void OnArrangeChildren(const FArrangedChildren& Children, const FGeometry& AllottedGeometry) const override;

    // 子控件添加
    SVerticalBoxSlot* AddSlot();
    SVerticalBoxSlot* InsertSlot(int32 Index);

    // 槽位操作
    int32 NumSlots() const { return static_cast<int32>(m_Slots.size()); }
    void ClearSlots();

    // 属性
    float GetSlotPadding() const { return m_SlotPadding; }
    void SetSlotPadding(float Padding) { m_SlotPadding = Padding; }

private:
    TArray<SVerticalBoxSlot> m_Slots;
    float m_SlotPadding;
};

} // namespace ImWidgetV2
