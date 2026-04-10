// FSlateBrush.h - 画刷定义
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 画刷绘制选项
// ============================================================================
enum class ESlateBrushDrawType
{
    NoDraw,           // 不绘制
    Box,              // 矩形
    Border,           // 边框
    Image,            // 纹理图片
    NinePatch         // 九宫格
};

// ============================================================================
// 画刷拉伸模式
// ============================================================================
enum class ESlateBrushStretch
{
    None,           // 不拉伸
    Fill,           // 填充
    ScaleToFit,     // 适应尺寸
    ScaleByCenter,  // 中心缩放
    Tile,           // 平铺
    Repeat          // 重复
};

// ============================================================================
// 画刷资源
// ============================================================================
struct FSlateBrush
{
    // 绘制类型
    ESlateBrushDrawType m_DrawType = ESlateBrushDrawType::Box;
    ESlateBrushStretch m_Stretch = ESlateBrushStretch::Fill;

    // 颜色
    FLinearColor m_Tint = FLinearColor::White();

    // 纹理（通过资源句柄引用）
    uint32_t m_TextureID = 0;
    FIntSize m_ImageSize = FIntSize(0, 0);

    // 边距（九宫格）
    float m_MarginLeft = 0;
    float m_MarginTop = 0;
    float m_MarginRight = 0;
    float m_MarginBottom = 0;

    // 圆角
    float m_CornerRadius = 0;

    FSlateBrush() = default;

    FSlateBrush(const FLinearColor& Tint)
        : m_Tint(Tint)
    {}

    static FSlateBrush MakeSolid(const FLinearColor& Tint)
    {
        FSlateBrush Brush;
        Brush.m_DrawType = ESlateBrushDrawType::Box;
        Brush.m_Tint = Tint;
        return Brush;
    }

    static FSlateBrush MakeBorder(const FLinearColor& Tint, float Margin = 1.0f)
    {
        FSlateBrush Brush;
        Brush.m_DrawType = ESlateBrushDrawType::Border;
        Brush.m_Tint = Tint;
        Brush.m_MarginLeft = Brush.m_MarginTop = Brush.m_MarginRight = Brush.m_MarginBottom = Margin;
        return Brush;
    }
};

} // namespace ImWidgetV2
