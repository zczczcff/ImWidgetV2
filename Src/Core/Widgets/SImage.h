// SImage.h - 图片控件
#pragma once

#include "../Layout/SWidget.h"
#include "../UISnapshot/FImage.h"

namespace ImWidgetV2
{

// ============================================================================
// 图片控件
// ============================================================================
class SImage : public SWidget
{
public:
    SImage();
    virtual ~SImage();

    // 设置图片数据
    void SetImage(const FImage* Image);
    const FImage* GetImage() const { return m_pImage; }

    // 设置尺寸模式
    enum class ESizeMode
    {
        Auto,       // 自动适应
        FixedSize,  // 固定尺寸
        Fill,       // 填充
        Fit         // 适应（保持比例）
    };

    void SetSizeMode(ESizeMode Mode) { m_SizeMode = Mode; }
    ESizeMode GetSizeMode() const { return m_SizeMode; }

    // 颜色乘数
    void SetColor(const FLinearColor& Color) { m_Color = Color; }
    FLinearColor GetColor() const { return m_Color; }

    // SWidget
    virtual FString GetTypeName() const override { return "Image"; }
    virtual FVector2 ComputeDesiredSize(float WidthConstraint) const override;

protected:
    const FImage* m_pImage = nullptr;
    ESizeMode m_SizeMode = ESizeMode::Auto;
    FLinearColor m_Color;
};

} // namespace ImWidgetV2