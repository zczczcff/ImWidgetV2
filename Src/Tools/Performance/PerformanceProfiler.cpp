// PerformanceProfiler.cpp - 性能分析器实现
#include "PerformanceProfiler.h"
#include <algorithm>

namespace ImWidgetV2
{

// ============================================================================
// FPerformanceProfiler 实现
// ============================================================================
FPerformanceProfiler& FPerformanceProfiler::Get()
{
    static FPerformanceProfiler Instance;
    return Instance;
}

void FPerformanceProfiler::BeginFrame()
{
    // 简化实现，实际应该使用高精度计时器
    m_LastFrameTime = 0.0f;
}

void FPerformanceProfiler::EndFrame()
{
    // 简化实现，实际应该计算实际经过的时间
    static float StaticTime = 0.0f;
    StaticTime += 0.016f;  // 假设 60 FPS

    // 更新 FPS
    if (m_FrameTime > 0.0f)
    {
        m_FPS = 1.0f / m_FrameTime;
    }
}

void FPerformanceProfiler::RecordMetric(const FString& Name, float Value)
{
    if (!m_bEnabled)
    {
        return;
    }

    auto& Data = m_Metrics[Name];

    Data.Sum += Value;
    Data.Count++;

    if (Data.Count == 1)
    {
        Data.Min = Value;
        Data.Max = Value;
    }
    else
    {
        Data.Min = std::min(Data.Min, Value);
        Data.Max = std::max(Data.Max, Value);
    }
}

TArray<FPerformanceMetric> FPerformanceProfiler::GetAllMetrics() const
{
    TArray<FPerformanceMetric> Results;

    for (const auto& Pair : m_Metrics)
    {
        FPerformanceMetric Metric;
        Metric.Name = Pair.first;
        Metric.Value = Pair.second.Count > 0 ? Pair.second.Sum / Pair.second.Count : 0.0f;
        Metric.MinValue = Pair.second.Min;
        Metric.MaxValue = Pair.second.Max;
        Metric.AverageValue = Metric.Value;
        Metric.SampleCount = Pair.second.Count;

        Results.push_back(Metric);
    }

    return Results;
}

void FPerformanceProfiler::Clear()
{
    m_Metrics.clear();
    m_FrameTime = 0.0f;
    m_FPS = 0.0f;
}

} // namespace ImWidgetV2