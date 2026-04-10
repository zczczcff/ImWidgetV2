// FAnimationManager.h - 动画管理器
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"
#include "FPropertyAnimation.h"

namespace ImWidgetV2
{

// ============================================================================
// 动画管理器 (单例)
// ============================================================================
class FAnimationManager
{
public:
    // 单例访问
    static FAnimationManager& Get();

    // 禁用拷贝
    FAnimationManager(const FAnimationManager&) = delete;
    FAnimationManager& operator=(const FAnimationManager&) = delete;

    // 创建动画
    TSharedPtr<FPropertyAnimation> CreateAnimation();
    TSharedPtr<FPropertyAnimation> CreateAnimation(const FString& Name);

    // 播放动画
    void Play(TSharedPtr<FPropertyAnimation> Animation);
    void Play(const FString& AnimationName);

    // 暂停动画
    void Pause(TSharedPtr<FPropertyAnimation> Animation);
    void Pause(const FString& AnimationName);

    // 停止动画
    void Stop(TSharedPtr<FPropertyAnimation> Animation);
    void Stop(const FString& AnimationName);
    void StopAll();

    // 更新所有动画
    void Update(float DeltaTime);

    // 获取动画
    TSharedPtr<FPropertyAnimation> GetAnimation(const FString& Name);
    TArray<TSharedPtr<FPropertyAnimation>> GetAllAnimations() const;

    // 清除所有动画
    void Clear();

    // 是否正在播放
    bool IsPlaying(const FString& AnimationName) const;

private:
    FAnimationManager() = default;

    TArray<TSharedPtr<FPropertyAnimation>> m_Animations;
};

} // namespace ImWidgetV2