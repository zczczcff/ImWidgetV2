// FGeometry.h - 几何信息结构
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 裁剪模式
// ============================================================================
enum class EClippingPolicy
{
    None,           // 不裁剪
    ClipToBounds,   // 裁剪到边界
    ClipToBoundsOdd // 奇数次裁剪（用于嵌套）
};

// ============================================================================
// 几何信息
// ============================================================================
struct FGeometry
{
    // 绝对位置和大小（屏幕坐标）
    FVector2 m_Position;      // 左上角位置
    FVector2 m_Size;           // 宽高

    // 局部位置（相对于父控件）
    FVector2 m_LocalPosition;
    FVector2 m_LocalSize;

    // 裁剪矩形
    FRect m_ClipRect;
    EClippingPolicy m_ClippingPolicy;

    // 层级深度
    int32 m_ZOrder;

    // 可见性
    bool m_bIsVisible;

    FGeometry()
        : m_Position(0, 0)
        , m_Size(0, 0)
        , m_LocalPosition(0, 0)
        , m_LocalSize(0, 0)
        , m_ClipRect(0, 0, 0, 0)
        , m_ClippingPolicy(EClippingPolicy::ClipToBounds)
        , m_ZOrder(0)
        , m_bIsVisible(true)
    {}

    // 便捷方法
    float GetLeft() const { return m_Position.X; }
    float GetTop() const { return m_Position.Y; }
    float GetRight() const { return m_Position.X + m_Size.X; }
    float GetBottom() const { return m_Position.Y + m_Size.Y; }
    float GetWidth() const { return m_Size.X; }
    float GetHeight() const { return m_Size.Y; }

    bool Contains(const FVector2& Point) const
    {
        return Point.X >= GetLeft() && Point.X <= GetRight() &&
               Point.Y >= GetTop() && Point.Y <= GetBottom();
    }

    FVector2 GetCenter() const
    {
        return FVector2(m_Position.X + m_Size.X * 0.5f, m_Position.Y + m_Size.Y * 0.5f);
    }

    FRect ToRect() const
    {
        return FRect(GetLeft(), GetTop(), GetRight(), GetBottom());
    }
};

} // namespace ImWidgetV2
