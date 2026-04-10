# 性能分析系统 (Performance)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [工具层](../CLAUDE.md)

集成 ImGui 内置性能度量工具，展示帧耗时、绘制调用次数等。

## 架构设计

### 性能指标

| 指标 | 描述 | 单位 |
|------|------|------|
| Frame Time | 帧总耗时 | ms |
| Draw Calls | 绘制调用次数 | count |
| Vertices | 顶点数量 | count |
| Indices | 索引数量 | count |
| Texture Memory | 纹理内存占用 | MB |

### FPerformanceProfiler

```cpp
class FPerformanceProfiler {
    // 帧统计
    float m_FrameTimes[60];    // 最近 60 帧
    float m_AverageFrameTime;
    float m_MaxFrameTime;

    // 绘制统计
    int32_t m_DrawCalls;
    int32_t m_VertexCount;
    int32_t m_IndexCount;

    // ImGui 度量
    ImGuiMetricsConfig m_ImGuiMetrics;

public:
    void BeginFrame();
    void EndFrame();
    void CollectImGuiMetrics();
    void DrawPanel();
};
```

### 性能面板

```
┌─────────────────────────────────────┐
│ Performance                          │
├─────────────────────────────────────┤
│ Frame Time:    12.34 ms (81 FPS)     │
│ Draw Calls:   256                    │
│ Vertices:     16,384                 │
│                                     │
│ [=========== ] 60 Frame History      │
└─────────────────────────────────────┘
```

## 关键文件

| 文件 | 职责 |
|------|------|
| `FPerformanceProfiler.h` | 性能采集器 |
| `ImGuiMetrics.h` | ImGui 度量封装 |
| `PerformancePanel.h` | 性能面板 UI |

## 依赖关系

- 依赖：`Core/Rendering`（获取绘制统计）、`Platform/RenderBackend`（获取纹理内存）
- 被依赖：`Application`（开发模式启用）
