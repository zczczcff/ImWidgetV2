# 动画系统 (Animation)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [核心层](../CLAUDE.md)

支持控件属性平滑过渡，提升 UI 动效体验。

## 架构设计

### 可动画属性模板

```cpp
template<typename T>
class TAnimatable {
    T m_CurrentValue;      // 当前值
    T m_TargetValue;       // 目标值
    float m_Duration;      // 动画时长
    IInterpolator<T>* m_Interpolator;  // 插值器

public:
    void SetTarget(const T& Target, float Duration);
    T GetValue() const;    // 基于进度计算当前值
    bool IsPlaying() const;
};
```

### 内置插值器

| 插值器 | 曲线特征 |
|--------|----------|
| `FLinearInterpolator` | 匀速过渡 |
| `FEaseInInterpolator` | 慢启动 |
| `FEaseOutInterpolator` | 慢停止 |
| `FEaseInOutInterpolator` | 慢启动慢停止 |
| `FCubicInterpolator` | 三次贝塞尔曲线 |

### 动画驱动

```cpp
// 在主循环 Tick 中调用
void FAnimationManager::Tick(float DeltaTime) {
    for (auto& Anim : m_Animations) {
        Anim.Update(DeltaTime);
        if (Anim.IsFinished()) {
            Anim.NotifyFinished();
        }
    }
}
```

## 关键文件

| 文件 | 职责 |
|------|------|
| `TAnimatable.h` | 可动画属性模板 |
| `IInterpolator.h` | 插值器接口 |
| `FAnimationManager.h` | 全局动画管理器 |
| `Interpolators.h` | 内置插值器实现 |

## 依赖关系

- 依赖：`Core/Input`（获取 DeltaTime）
- 被依赖：`Core/Style`（颜色/位置动画）、`Core/Layout`（尺寸动画）
