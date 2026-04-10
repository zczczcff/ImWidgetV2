// Interpolator.cpp - 插值器实现
#include "Interpolator.h"
#include <cmath>

namespace ImWidgetV2
{

// ============================================================================
// 线性插值器
// ============================================================================
float FLerpInterpolator::Interpolate(float A, float B, float Alpha) const
{
    return A + (B - A) * Alpha;
}

// ============================================================================
// 阶跃插值器
// ============================================================================
float FStepInterpolator::Interpolate(float A, float B, float Alpha) const
{
    return Alpha < 0.5f ? A : B;
}

// ============================================================================
// 缓入插值器 (使用二次缓动)
// ============================================================================
float FEaseInInterpolator::Interpolate(float A, float B, float Alpha) const
{
    float T = Alpha * Alpha;
    return A + (B - A) * T;
}

// ============================================================================
// 缓出插值器 (使用二次缓出)
// ============================================================================
float FEaseOutInterpolator::Interpolate(float A, float B, float Alpha) const
{
    float T = Alpha * (2.0f - Alpha);
    return A + (B - A) * T;
}

// ============================================================================
// 缓入缓出插值器 (使用二次缓入缓出)
// ============================================================================
float FEaseInOutInterpolator::Interpolate(float A, float B, float Alpha) const
{
    float T;
    if (Alpha < 0.5f)
    {
        T = 2.0f * Alpha * Alpha;
    }
    else
    {
        T = -1.0f + (4.0f * Alpha - 2.0f) * Alpha;
    }
    return A + (B - A) * T;
}

} // namespace ImWidgetV2