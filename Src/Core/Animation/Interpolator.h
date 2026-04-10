// Interpolator.h - 插值器接口
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 插值器基类
// ============================================================================
class IInterpolator
{
public:
    virtual ~IInterpolator() = default;

    // 在 [0, 1] 范围内插值
    virtual float Interpolate(float A, float B, float Alpha) const = 0;

    // 获取插值器名称
    virtual FString GetName() const = 0;
};

// ============================================================================
// 线性插值器
// ============================================================================
class FLerpInterpolator : public IInterpolator
{
public:
    virtual float Interpolate(float A, float B, float Alpha) const override;
    virtual FString GetName() const override { return "Lerp"; }
};

// ============================================================================
// 阶跃插值器
// ============================================================================
class FStepInterpolator : public IInterpolator
{
public:
    virtual float Interpolate(float A, float B, float Alpha) const override;
    virtual FString GetName() const override { return "Step"; }
};

// ============================================================================
// 缓入插值器 (Ease In)
// ============================================================================
class FEaseInInterpolator : public IInterpolator
{
public:
    virtual float Interpolate(float A, float B, float Alpha) const override;
    virtual FString GetName() const override { return "EaseIn"; }
};

// ============================================================================
// 缓出插值器 (Ease Out)
// ============================================================================
class FEaseOutInterpolator : public IInterpolator
{
public:
    virtual float Interpolate(float A, float B, float Alpha) const override;
    virtual FString GetName() const override { return "EaseOut"; }
};

// ============================================================================
// 缓入缓出插值器 (Ease In-Out)
// ============================================================================
class FEaseInOutInterpolator : public IInterpolator
{
public:
    virtual float Interpolate(float A, float B, float Alpha) const override;
    virtual FString GetName() const override { return "EaseInOut"; }
};

} // namespace ImWidgetV2