// FPropertyAnimation.cpp - 属性动画实现
#include "FPropertyAnimation.h"
#include "../EventSystem/Delegate.h"

namespace ImWidgetV2
{

// ============================================================================
// 默认插值器
// ============================================================================
static FLerpInterpolator DefaultInterpolator;

// ============================================================================
// FPropertyAnimation 实现
// ============================================================================
FPropertyAnimation::FPropertyAnimation()
    : m_pInterpolator(&DefaultInterpolator)
{
}

void FPropertyAnimation::SetInterpolator(const IInterpolator* Interpolator)
{
    m_pInterpolator = Interpolator ? Interpolator : &DefaultInterpolator;
}

void FPropertyAnimation::Play()
{
    if (m_State == EAnimationState::Stopped || m_State == EAnimationState::Finished)
    {
        Reset();
    }
    m_State = EAnimationState::Playing;
}

void FPropertyAnimation::Pause()
{
    if (m_State == EAnimationState::Playing)
    {
        m_State = EAnimationState::Paused;
    }
}

void FPropertyAnimation::Stop()
{
    m_State = EAnimationState::Stopped;
}

void FPropertyAnimation::Reset()
{
    m_ElapsedTime = 0.0f;
    m_CurrentValue = m_StartValue;
}

void FPropertyAnimation::Update(float DeltaTime)
{
    if (m_State != EAnimationState::Playing)
    {
        return;
    }

    m_ElapsedTime += DeltaTime;

    // 计算进度
    float Progress = 0.0f;
    if (m_Duration > 0.0f)
    {
        Progress = m_ElapsedTime / m_Duration;
    }

    if (Progress >= 1.0f)
    {
        Progress = 1.0f;
        m_CurrentValue = m_EndValue;

        if (m_bLooping)
        {
            m_ElapsedTime = 0.0f;
        }
        else
        {
            m_State = EAnimationState::Finished;
            if (m_OnFinishedHandler.IsBound())
            {
                m_OnFinishedHandler.Execute();
            }
        }
    }
    else
    {
        // 应用插值
        if (m_pInterpolator)
        {
            m_CurrentValue = m_pInterpolator->Interpolate(m_StartValue, m_EndValue, Progress);
        }
        else
        {
            m_CurrentValue = m_StartValue + (m_EndValue - m_StartValue) * Progress;
        }
    }
}

void FPropertyAnimation::SetOnFinished(FOnFinished Handler)
{
    m_OnFinishedHandler = Handler;
}

} // namespace ImWidgetV2