# UI 快照系统 (UISnapshot)

## 模块概述

> 🔗 导航：[根目录](../../CLAUDE.md) | [核心层](../CLAUDE.md)

自动化导出 UI 界面为图片，供 AI Agent 自动评审 UI 效果。

## 架构设计

### 核心功能

| 功能 | 描述 |
|------|------|
| 全窗口截图 | 导出整个窗口为 PNG/BMP 图片 |
| 区域截图 | 导出指定控件区域 |
| 序列帧导出 | 按时间间隔导出多帧图片 |
| 差异高亮 | 对比两张图片并高亮差异区域 |

### 自动化评审流程

```mermaid
graph LR
    A[UI 渲染] --> B[快照导出]
    B --> C[差异对比]
    C --> D[生成评审报告]
    D --> E[Agent 分析]
    E --> F[反馈建议]
```

### 关键类

| 类名 | 职责 |
|------|------|
| `FUISnapshotManager` | 快照管理器，协调导出流程 |
| `FSnapshotCapture` | 捕获 ImDrawData 并渲染到纹理 |
| `FImageExporter` | 将纹理导出为图片文件 |
| `FImageDiffer` | 对比两张图片，输出差异图 |
| `FSnapshotConfig` | 快照导出配置 |

### 导出格式

| 格式 | 扩展名 | 用途 |
|------|--------|------|
| PNG | `.png` | 无损压缩，适合 UI 评审 |
| BMP | `.bmp` | 无压缩，适合像素级对比 |
| JPEG | `.jpg` | 有损压缩，适合快速预览 |

### 差异高亮算法

```cpp
// 像素级差异检测
struct FDiffResult {
    int32 DifferentPixels;
    float SimilarityPercent;  // 相似度百分比
    FLinearColor HighlightColor;  // 高亮颜色
};

// 对比两张图片
FDiffResult Compare(const FImage& A, const FImage& B);
FImage GenerateDiffImage(const FImage& A, const FImage& B, const FDiffResult& Diff);
```

### 文件命名规则

```
{snapshot_type}_{window_name}_{timestamp}_{index}.png

示例：
  full_main_20260411_001428_00.png
  diff_login_dialog_20260411_001500_00.png
```

### Agent 集成接口

```cpp
// 触发快照并通知 Agent
void FUISnapshotManager::CaptureAndNotify(SWidget* Target, const FString& ReviewContext)
{
    FImage Snapshot = Capture(Target);
    FString Path = Save(Snapshot);

    // 调用 Agent 评审接口
    NotifyAgent(Path, ReviewContext);
}

// 批量评审
void FUISnapshotManager::CaptureForReview(
    const TArray<SWidget*>& Widgets,
    const FString& ReviewContext,
    ESnapshotQuality Quality = ESnapshotQuality::High)
{
    for (auto* Widget : Widgets)
    {
        CaptureAndNotify(Widget, ReviewContext);
    }
}
```

### 触发条件

| 条件类型 | 配置方式 | 用途 |
|----------|----------|------|
| 手动触发 | `Ctrl+Shift+S` | 开发者即时评审 |
| 自动定时 | 每 N 帧导出 | 动画流畅度评审 |
| 状态变化 | 控件状态改变时 | 状态样式评审 |
| CI/CD | 构建时自动导出 | 回归测试 |

### 配置选项

```cpp
struct FSnapshotSettings
{
    // 输出设置
    FString OutputDirectory = "./Snapshots";
    EImageFormat Format = EImageFormat::PNG;
    int CompressionLevel = 6;  // PNG 压缩级别 0-9

    // 质量设置
    ESnapshotQuality Quality = ESnapshotQuality::High;
    float ScaleFactor = 1.0f;  // 输出缩放

    // 命名设置
    bool bIncludeTimestamp = true;
    bool bIncludeIndex = true;

    // 差异设置
    FLinearColor DiffHighlightColor = FLinearColor::Red();
    float DiffThreshold = 0.01f;  // 差异阈值
};
```

## 关键文件

| 文件 | 职责 |
|------|------|
| `FUISnapshotManager.h` | 快照管理器 |
| `FSnapshotCapture.h` | 捕获逻辑 |
| `FImageExporter.h` | 图片导出 |
| `FImageDiffer.h` | 差异对比 |
| `EImageFormat.h` | 图片格式枚举 |
| `FSnapshotSettings.h` | 配置结构 |

## 与其他子系统集成

| 依赖 | 说明 |
|------|------|
| `Core/Rendering` | 获取 ImDrawData 进行捕获 |
| `Core/Layout` | 获取控件几何信息 |
| `Core/Resource` | 管理临时纹理资源 |
| `Platform/RenderBackend` | 读取帧缓冲区数据 |

## 使用示例

```cpp
// 手动截取窗口
FUISnapshotManager::Get().CaptureWindow(MainWindow, "manual_review");

// 导出序列帧
FUISnapshotManager::Get().CaptureSequence(AnimationTarget, 60, "animation_test");

// 对比差异
FUISnapshotManager::Get().CompareAndExport(
    ExpectedImage, ActualImage, "diff_output");

// Agent 评审模式
FUISnapshotManager::Get().EnableAgentReview();
```

## 待实现功能

- [ ] `FSnapshotCapture` - ImDrawData 捕获实现
- [ ] `FImageExporter` - PNG/BMP/JPEG 编码器
- [ ] `FImageDiffer` - 像素差异算法
- [ ] Agent 通知回调机制
- [ ] 序列帧录制功能
