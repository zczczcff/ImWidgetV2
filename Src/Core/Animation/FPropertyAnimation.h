// FPropertyAnimation.h - 属性动画
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"
#include "../EventSystem/Delegate.h"
#include "Interpolator.h"

namespace ImWidgetV2
{

// ============================================================================
// 动画状态
// ============================================================================
enum class EAnimationState
{
    Stopped,
    Playing,
    Paused,
    Finished
};

// ============================================================================
// 属性动画
// ============================================================================
class FPropertyAnimation
{
public:
    FPropertyAnimation();

    // 名称
    void SetName(const FString& Name) { m_Name = Name; }
    FString GetName() const { return m_Name; }

    // 值范围
    void SetStartValue(float Value) { m_StartValue = Value; }
    void SetEndValue(float Value) { m_EndValue = Value; }
    float GetStartValue() const { return m_StartValue; }
    float GetEndValue() const { return m_EndValue; }

    // 持续时间
    void SetDuration(float Seconds) { m_Duration = Seconds; }
    float GetDuration() const { return m_Duration; }

    // 循环
    void SetLooping(bool Looping) { m_bLooping = Looping; }
    bool IsLooping() const { return m_bLooping; }

    // 插值器
    void SetInterpolator(const IInterpolator* Interpolator);
    const IInterpolator* GetInterpolator() const { return m_pInterpolator; }

    // 状态
    EAnimationState GetState() const { return m_State; }

    // 控制
    void Play();
    void Pause();
    void Stop();
    void Reset();

    // 更新 (由 AnimationManager 调用)
    void Update(float DeltaTime);

    // 获取当前值
    float GetCurrentValue() const { return m_CurrentValue; }

    // 是否完成
    bool IsFinished() const { return m_State == EAnimationState::Finished; }

    // 完成回调
    using FOnFinished = FDelegate;
    void SetOnFinished(FOnFinished Handler);

private:
    FString m_Name;
    float m_StartValue = 0.0f;
    float m_EndValue = 1.0f;
    float m_Duration = 1.0f;  // 秒
    bool m_bLooping = false;

    const IInterpolator* m_pInterpolator = nullptr;

    EAnimationState m_State = EAnimationState::Stopped;
    float m_ElapsedTime = 0.0f;
    float m_CurrentValue = 0.0f;

    FOnFinished m_OnFinishedHandler;
};

} // namespace ImWidgetV2