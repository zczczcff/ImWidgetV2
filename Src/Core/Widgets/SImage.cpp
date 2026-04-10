// SImage.cpp - 图片控件实现
#include "SImage.h"

namespace ImWidgetV2
{

// ============================================================================
// SImage 实现
// ============================================================================
SImage::SImage()
    : m_Color(1.0f, 1.0f, 1.0f, 1.0f)
{
}

SImage::~SImage()
{
}

void SImage::SetImage(const FImage* Image)
{
    m_pImage = Image;
}

FVector2 SImage::ComputeDesiredSize(float WidthConstraint) const
{
    if (m_pImage && m_pImage->IsValid())
    {
        if (m_SizeMode == ESizeMode::FixedSize)
        {
            return FVector2(static_cast<float>(m_pImage->Width),
                          static_cast<float>(m_pImage->Height));
        }
        else if (m_SizeMode == ESizeMode::Fit)
        {
            if (WidthConstraint > 0 && WidthConstraint < m_pImage->Width)
            {
                float Ratio = WidthConstraint / static_cast<float>(m_pImage->Width);
                return FVector2(WidthConstraint,
                                static_cast<float>(m_pImage->Height) * Ratio);
            }
        }
        // Auto 或 Fill 都返回图片原始尺寸
        return FVector2(static_cast<float>(m_pImage->Width),
                        static_cast<float>(m_pImage->Height));
    }

    return FVector2(100.0f, 100.0f);  // 默认尺寸
}

} // namespace ImWidgetV2