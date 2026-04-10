// PerformanceProfiler.h - 性能分析器
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 性能度量
// ============================================================================
struct FPerformanceMetric
{
    FString Name;
    float Value = 0.0f;
    float MinValue = 0.0f;
    float MaxValue = 0.0f;
    float AverageValue = 0.0f;
    int32 SampleCount = 0;
};

// ============================================================================
// 性能分析器
// ============================================================================
class FPerformanceProfiler
{
public:
    // 单例
    static FPerformanceProfiler& Get();

    // 开始/结束帧
    void BeginFrame();
    void EndFrame();

    // 记录度量
    void RecordMetric(const FString& Name, float Value);

    // 获取帧时间
    float GetFrameTime() const { return m_FrameTime; }
    float GetFPS() const { return m_FPS; }

    // 获取所有度量
    TArray<FPerformanceMetric> GetAllMetrics() const;

    // 清除所有度量
    void Clear();

    // 是否启用
    void SetEnabled(bool bEnabled) { m_bEnabled = bEnabled; }
    bool IsEnabled() const { return m_bEnabled; }

    // 是否可见
    void SetVisible(bool bVisible) { m_bIsVisible = bVisible; }
    bool IsVisible() const { return m_bIsVisible; }

private:
    FPerformanceProfiler() = default;

    struct FMetricData
    {
        float Sum = 0.0f;
        float Min = 0.0f;
        float Max = 0.0f;
        int32 Count = 0;
    };

    float m_FrameTime = 0.0f;
    float m_FPS = 0.0f;
    float m_LastFrameTime = 0.0f;

    TMap<FString, FMetricData> m_Metrics;

    bool m_bEnabled = false;
    bool m_bIsVisible = false;
};

} // namespace ImWidgetV2