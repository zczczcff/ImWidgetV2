// FAnimationManager.cpp - 动画管理器实现
#include "FAnimationManager.h"
#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// FAnimationManager 实现
// ============================================================================
FAnimationManager& FAnimationManager::Get()
{
    static FAnimationManager Instance;
    return Instance;
}

TSharedPtr<FPropertyAnimation> FAnimationManager::CreateAnimation()
{
    auto Animation = std::make_shared<FPropertyAnimation>();
    m_Animations.push_back(Animation);
    return Animation;
}

TSharedPtr<FPropertyAnimation> FAnimationManager::CreateAnimation(const FString& Name)
{
    auto Animation = CreateAnimation();
    Animation->SetName(Name);
    return Animation;
}

void FAnimationManager::Play(TSharedPtr<FPropertyAnimation> Animation)
{
    if (Animation)
    {
        Animation->Play();
    }
}

void FAnimationManager::Play(const FString& AnimationName)
{
    auto Animation = GetAnimation(AnimationName);
    Play(Animation);
}

void FAnimationManager::Pause(TSharedPtr<FPropertyAnimation> Animation)
{
    if (Animation)
    {
        Animation->Pause();
    }
}

void FAnimationManager::Pause(const FString& AnimationName)
{
    auto Animation = GetAnimation(AnimationName);
    Pause(Animation);
}

void FAnimationManager::Stop(TSharedPtr<FPropertyAnimation> Animation)
{
    if (Animation)
    {
        Animation->Stop();
    }
}

void FAnimationManager::Stop(const FString& AnimationName)
{
    auto Animation = GetAnimation(AnimationName);
    Stop(Animation);
}

void FAnimationManager::StopAll()
{
    for (auto& Animation : m_Animations)
    {
        Animation->Stop();
    }
}

void FAnimationManager::Update(float DeltaTime)
{
    for (auto& Animation : m_Animations)
    {
        Animation->Update(DeltaTime);
    }

    // 清理已完成的非循环动画
    m_Animations.erase(
        std::remove_if(m_Animations.begin(), m_Animations.end(),
            [](const TSharedPtr<FPropertyAnimation>& Anim)
            {
                return Anim->IsFinished() && !Anim->IsLooping();
            }),
        m_Animations.end()
    );
}

TSharedPtr<FPropertyAnimation> FAnimationManager::GetAnimation(const FString& Name)
{
    for (auto& Animation : m_Animations)
    {
        if (Animation->GetName() == Name)
        {
            return Animation;
        }
    }
    return nullptr;
}

TArray<TSharedPtr<FPropertyAnimation>> FAnimationManager::GetAllAnimations() const
{
    return m_Animations;
}

void FAnimationManager::Clear()
{
    m_Animations.clear();
}

bool FAnimationManager::IsPlaying(const FString& AnimationName) const
{
    for (auto& Animation : m_Animations)
    {
        if (Animation->GetName() == AnimationName)
        {
            return Animation->GetState() == EAnimationState::Playing;
        }
    }
    return false;
}

} // namespace ImWidgetV2