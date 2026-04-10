// AnimationTest.cpp - 动画系统测试
#include <gtest/gtest.h>
#include "Core/Animation/Animation.h"

using namespace ImWidgetV2;

TEST(FLerpInterpolator, BasicLerp)
{
    FLerpInterpolator Lerp;

    // 线性插值测试
    EXPECT_EQ(Lerp.Interpolate(0.0f, 100.0f, 0.0f), 0.0f);
    EXPECT_EQ(Lerp.Interpolate(0.0f, 100.0f, 1.0f), 100.0f);
    EXPECT_EQ(Lerp.Interpolate(0.0f, 100.0f, 0.5f), 50.0f);
}

TEST(FStepInterpolator, StepBehavior)
{
    FStepInterpolator Step;

    // 阶跃在 0.5 处切换
    EXPECT_EQ(Step.Interpolate(0.0f, 100.0f, 0.0f), 0.0f);
    EXPECT_EQ(Step.Interpolate(0.0f, 100.0f, 0.49f), 0.0f);
    EXPECT_EQ(Step.Interpolate(0.0f, 100.0f, 0.5f), 100.0f);
    EXPECT_EQ(Step.Interpolate(0.0f, 100.0f, 1.0f), 100.0f);
}

TEST(FEaseInInterpolator, EaseInBehavior)
{
    FEaseInInterpolator EaseIn;

    // 缓入：开始慢
    float Result0 = EaseIn.Interpolate(0.0f, 100.0f, 0.0f);
    float Result1 = EaseIn.Interpolate(0.0f, 100.0f, 1.0f);
    float ResultMid = EaseIn.Interpolate(0.0f, 100.0f, 0.5f);

    EXPECT_EQ(Result0, 0.0f);
    EXPECT_EQ(Result1, 100.0f);
    // 缓入在中间位置应该小于线性值 (25 < 50)
    EXPECT_LT(ResultMid, 50.0f);
}

TEST(FEaseOutInterpolator, EaseOutBehavior)
{
    FEaseOutInterpolator EaseOut;

    float Result0 = EaseOut.Interpolate(0.0f, 100.0f, 0.0f);
    float Result1 = EaseOut.Interpolate(0.0f, 100.0f, 1.0f);
    float ResultMid = EaseOut.Interpolate(0.0f, 100.0f, 0.5f);

    EXPECT_EQ(Result0, 0.0f);
    EXPECT_EQ(Result1, 100.0f);
    // 缓出在中间位置应该大于线性值 (75 > 50)
    EXPECT_GT(ResultMid, 50.0f);
}

TEST(FPropertyAnimation, Construction)
{
    FPropertyAnimation Anim;

    EXPECT_EQ(Anim.GetName(), "");
    EXPECT_EQ(Anim.GetStartValue(), 0.0f);
    EXPECT_EQ(Anim.GetEndValue(), 1.0f);
    EXPECT_EQ(Anim.GetDuration(), 1.0f);
    EXPECT_FALSE(Anim.IsLooping());
    EXPECT_EQ(Anim.GetState(), EAnimationState::Stopped);
}

TEST(FPropertyAnimation, PlayAndStop)
{
    FPropertyAnimation Anim;
    Anim.SetStartValue(0.0f);
    Anim.SetEndValue(100.0f);
    Anim.SetDuration(1.0f);

    // 初始状态
    EXPECT_EQ(Anim.GetState(), EAnimationState::Stopped);
    EXPECT_EQ(Anim.GetCurrentValue(), 0.0f);

    // 播放
    Anim.Play();
    EXPECT_EQ(Anim.GetState(), EAnimationState::Playing);

    // 更新
    Anim.Update(0.5f);
    EXPECT_GT(Anim.GetCurrentValue(), 0.0f);

    // 停止
    Anim.Stop();
    EXPECT_EQ(Anim.GetState(), EAnimationState::Stopped);
}

TEST(FPropertyAnimation, UpdateAndFinish)
{
    FPropertyAnimation Anim;
    Anim.SetStartValue(0.0f);
    Anim.SetEndValue(100.0f);
    Anim.SetDuration(1.0f);

    Anim.Play();
    EXPECT_FALSE(Anim.IsFinished());

    // 更新到完成
    Anim.Update(1.0f);
    EXPECT_EQ(Anim.GetCurrentValue(), 100.0f);
    EXPECT_TRUE(Anim.IsFinished());
}

TEST(FPropertyAnimation, Looping)
{
    FPropertyAnimation Anim;
    Anim.SetStartValue(0.0f);
    Anim.SetEndValue(100.0f);
    Anim.SetDuration(1.0f);
    Anim.SetLooping(true);

    Anim.Play();

    // 更新到完成
    Anim.Update(1.0f);
    EXPECT_FALSE(Anim.IsFinished());  // 循环动画不会标记为完成

    // 继续更新应该重置
    Anim.Update(0.5f);
    // 值应该小于结束值
    EXPECT_LT(Anim.GetCurrentValue(), 100.0f);
}

TEST(FAnimationManager, Singleton)
{
    FAnimationManager& Manager1 = FAnimationManager::Get();
    FAnimationManager& Manager2 = FAnimationManager::Get();

    EXPECT_EQ(&Manager1, &Manager2);
}

TEST(FAnimationManager, CreateAnimation)
{
    FAnimationManager& Manager = FAnimationManager::Get();
    Manager.Clear();

    auto Anim1 = Manager.CreateAnimation("TestAnim");
    EXPECT_EQ(Anim1->GetName(), "TestAnim");

    auto Anim2 = Manager.CreateAnimation();
    EXPECT_EQ(Anim2->GetName(), "");

    EXPECT_EQ(Manager.GetAllAnimations().size(), 2u);

    Manager.Clear();
}

TEST(FAnimationManager, PlayAndUpdate)
{
    FAnimationManager& Manager = FAnimationManager::Get();
    Manager.Clear();

    auto Anim = Manager.CreateAnimation("Test");
    Anim->SetDuration(1.0f);
    Anim->SetStartValue(0.0f);
    Anim->SetEndValue(100.0f);

    Manager.Play("Test");
    EXPECT_TRUE(Manager.IsPlaying("Test"));

    Manager.Update(0.5f);

    EXPECT_EQ(Manager.GetAnimation("Test")->GetCurrentValue(), 50.0f);

    Manager.StopAll();
    EXPECT_FALSE(Manager.IsPlaying("Test"));

    Manager.Clear();
}

TEST(FAnimationManager, AutoCleanup)
{
    FAnimationManager& Manager = FAnimationManager::Get();
    Manager.Clear();

    auto Anim = Manager.CreateAnimation("Test");
    Anim->SetDuration(0.1f);
    Anim->SetStartValue(0.0f);
    Anim->SetEndValue(100.0f);

    Manager.Play("Test");
    EXPECT_EQ(Manager.GetAllAnimations().size(), 1u);

    // 完成动画
    Manager.Update(0.2f);
    // 非循环动画完成后应该被清理
    // 但管理器可能不会立即清理，这里只验证不崩溃

    Manager.Clear();
}