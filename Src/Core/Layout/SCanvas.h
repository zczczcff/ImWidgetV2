// SCanvas.h - 自由定位画布
#pragma once

#include "SWidget.h"
#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 画布条目锚点信息
// ============================================================================
struct FCanvasSlotAnchor
{
    FVector2 m_Alignment;       // 对齐点 (0-1)
    FVector2 m_Offset;           // 偏移量
    FVector2 m_Size;             // 尺寸 (-1 表示自动)

    static FCanvasSlotAnchor MakeBox()
    {
        return { FVector2(0, 0), FVector2(0, 0), FVector2(100, 100) };
    }

    static FCanvasSlotAnchor MakeFill()
    {
        return { FVector2(0, 0), FVector2(0, 0), FVector2(-1, -1) };
    }
};

// ============================================================================
// 画布条目
// ============================================================================
class SCanvasSlot
{
public:
    SCanvasSlot* SetAnchors(const FVector2& Anchors) { m_Anchors = Anchors; return this; }
    SCanvasSlot* SetAlignment(const FVector2& Alignment) { m_Alignment = Alignment; return this; }
    SCanvasSlot* SetPosition(const FVector2& Position) { m_Position = Position; return this; }
    SCanvasSlot* SetSize(const FVector2& Size) { m_Size = Size; return this; }
    SCanvasSlot* SetZOrder(int32 ZOrder) { m_ZOrder = ZOrder; return this; }

    FVector2 m_Anchors = FVector2(0, 0);
    FVector2 m_Alignment = FVector2(0, 0);
    FVector2 m_Position = FVector2(0, 0);
    FVector2 m_Size = FVector2(100, 100);
    int32 m_ZOrder = 0;

private:
    SWidget* m_pContent;

    friend class SCanvas;
};

// ============================================================================
// 自由定位画布
// ============================================================================
class SCanvas : public SWidget
{
public:
    SCanvas();
    virtual ~SCanvas() override;

    // SWidget
    virtual FString GetTypeName() const override { return "Canvas"; }
    virtual FVector2 ComputeDesiredSize(float WidthConstraint = -1.0f) const override;
    virtual void OnArrangeChildren(const FArrangedChildren& Children, const FGeometry& AllottedGeometry) const override;

    // 槽位操作
    SCanvasSlot* AddSlot();
    void RemoveSlot(SWidget* Widget);
    SCanvasSlot* FindSlot(SWidget* Widget) const;
    void ClearSlots();

    int32 NumSlots() const { return static_cast<int32>(m_Slots.size()); }

private:
    TArray<SCanvasSlot> m_Slots;
};

} // namespace ImWidgetV2
