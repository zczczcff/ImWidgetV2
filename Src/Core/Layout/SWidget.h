// SWidget.h - 控件基类
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"
#include "FGeometry.h"
#include "FArrangedWidget.h"
#include "../EventSystem/Delegate.h"
#include "../EventSystem/Event.h"
#include "../EventSystem/InputComponent.h"
#include "../Style/EWidgetState.h"

namespace ImWidgetV2
{

// 前向声明
class FStyleSet;

// ============================================================================
// 控件基类
// ============================================================================
class SWidget
{
public:
    SWidget();
    virtual ~SWidget();

    // ========================================================================
    // 标识
    // ========================================================================
    void SetName(const FString& Name) { m_Name = Name; }
    FString GetName() const { return m_Name; }

    virtual FString GetTypeName() const = 0;

    // ========================================================================
    // 父子关系
    // ========================================================================
    SWidget* GetParent() const { return m_pParent; }
    void SetParent(SWidget* Parent) { m_pParent = Parent; }

    const TArray<TSharedPtr<SWidget>>& GetChildren() const { return m_Children; }

    void AddChild(TSharedPtr<SWidget> Child);
    void RemoveChild(SWidget* Child);
    void ClearChildren();

    // ========================================================================
    // 可见性
    // ========================================================================
    void SetVisibility(bool bVisible) { m_bIsVisible = bVisible; }
    bool IsVisible() const { return m_bIsVisible; }

    // ========================================================================
    // 回复结构
    // ========================================================================
    struct FReply
    {
        bool m_bHandled = false;

        static FReply Handled() { FReply R; R.m_bHandled = true; return R; }
        static FReply Unhandled() { return FReply(); }
    };

    // ========================================================================
    // 测量-排列
    // ========================================================================
    virtual FVector2 ComputeDesiredSize(float WidthConstraint = -1.0f) const;
    virtual void OnArrangeChildren(const FArrangedChildren& Children, const FGeometry& AllottedGeometry) const;

    // ========================================================================
    // 事件处理
    // ========================================================================
    virtual FReply OnPointerPressed(FPointerEvent& Event);
    virtual FReply OnPointerReleased(FPointerEvent& Event);
    virtual FReply OnPointerMoved(FPointerEvent& Event);
    virtual FReply OnKeyPressed(FKeyEvent& Event);
    virtual FReply OnKeyReleased(FKeyEvent& Event);
    virtual FReply OnCharInput(FCharEvent& Event);

    // ========================================================================
    // 样式
    // ========================================================================
    void SetStyle(const FStyleSet* Style) { m_pStyle = Style; }
    const FStyleSet* GetStyle() const { return m_pStyle; }

    EWidgetState GetWidgetState() const { return m_WidgetState; }
    void SetWidgetState(EWidgetState State) { m_WidgetState = State; }

    // ========================================================================
    // 几何信息
    // ========================================================================
    const FGeometry& GetGeometry() const { return m_Geometry; }
    void SetGeometry(const FGeometry& Geometry) { m_Geometry = Geometry; }

    FGeometry MakeGeometry(float Width, float Height) const
    {
        FGeometry G = m_Geometry;
        G.m_LocalSize = FVector2(Width, Height);
        G.m_Size = FVector2(Width, Height);
        return G;
    }

protected:
    FString m_Name;
    SWidget* m_pParent;
    TArray<TSharedPtr<SWidget>> m_Children;

    FGeometry m_Geometry;
    const FStyleSet* m_pStyle;
    EWidgetState m_WidgetState;
    bool m_bIsVisible = true;

    TUniquePtr<FInputComponent> m_InputComponent;
};

} // namespace ImWidgetV2
