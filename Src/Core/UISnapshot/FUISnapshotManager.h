// FUISnapshotManager.h - 快照管理器
#pragma once

#include "FSnapshotSettings.h"
#include "FImage.h"
#include "../../../Include/ImWidgetV2/Types.h"
#include <functional>

namespace ImWidgetV2
{

// 前向声明
class SWidget;

// ============================================================================
// 快照结果回调
// ============================================================================
using FSnapshotCallback = std::function<void(const FImage&, const FSnapshotMeta&)>;
using FReviewCallback = std::function<void(const FString& ReviewResult)>;

// ============================================================================
// Agent 通知接口
// ============================================================================
class IAgentNotifier
{
public:
    virtual ~IAgentNotifier() = default;
    virtual void OnSnapshotReady(const FString& ImagePath, const FSnapshotMeta& Meta) = 0;
    virtual void OnReviewRequested(const FString& ImagePath, const FString& Context) = 0;
    virtual void OnReviewComplete(const FString& ImagePath, const FString& Result) = 0;
};

// ============================================================================
// 快照管理器
// ============================================================================
class FUISnapshotManager
{
public:
    static FUISnapshotManager& Get();

    // ========================================================================
    // 配置
    // ========================================================================
    void ApplySettings(const FSnapshotSettings& Settings);
    FSnapshotSettings& GetSettings() { return m_Settings; }
    const FSnapshotSettings& GetSettings() const { return m_Settings; }

    // ========================================================================
    // 基础快照
    // ========================================================================
    // 捕获窗口/控件
    FImage Capture(SWidget* Target, const FString& Name = "capture");
    FImage CaptureRegion(SWidget* Target, const FRect& Region, const FString& Name = "region");

    // 捕获并保存
    FString CaptureAndSave(SWidget* Target, const FString& Name = "capture");

    // ========================================================================
    // 序列帧
    // ========================================================================
    // 开始序列帧录制
    void BeginSequenceCapture(const FString& SequenceName, int32 FrameCount, float Interval);

    // 结束录制并保存
    TArray<FString> EndSequenceCapture();

    // ========================================================================
    // 差异对比
    // ========================================================================
    // 对比两张图片
    FDiffResult Compare(const FImage& A, const FImage& B);

    // 对比并导出差异图
    FString CompareAndExport(const FString& PathA, const FString& PathB, const FString& OutputName);

    // 生成差异高亮图
    FImage GenerateDiffImage(const FImage& A, const FImage& B, const FDiffResult& Diff);

    // ========================================================================
    // Agent 集成
    // ========================================================================
    // 设置通知器
    void SetAgentNotifier(TUniquePtr<IAgentNotifier> Notifier);

    // 捕获并通知 Agent
    void CaptureAndNotify(SWidget* Target, const FString& ReviewContext);

    // 批量捕获并评审
    void CaptureForReview(const TArray<SWidget*>& Widgets, const FString& ReviewContext);

    // 启用/禁用自动评审
    void EnableAgentReview(bool bEnable) { m_Settings.bEnableAgentReview = bEnable; }

    // ========================================================================
    // 文件操作
    // ========================================================================
    // 保存图片
    FString SaveImage(const FImage& Image, const FString& Name);

    // 加载图片
    bool LoadImage(const FString& Path, FImage& OutImage);

    // 生成带时间戳的文件名
    FString GenerateFileName(const FString& Name, int32 Index = -1) const;

    // ========================================================================
    // 快捷方法
    // ========================================================================
    // 截取全屏
    FString CaptureFullScreen(const FString& Name = "fullscreen");

    // 与基准图对比
    FDiffResult CompareWithBaseline(const FString& BaselinePath, const FImage& Current);

    // ========================================================================
    // 回调管理
    // ========================================================================
    void AddSnapshotCallback(FSnapshotCallback Callback);
    void AddReviewCallback(FReviewCallback Callback);

private:
    FUISnapshotManager() = default;

    FSnapshotSettings m_Settings;
    TUniquePtr<IAgentNotifier> m_pAgentNotifier;

    TArray<FSnapshotCallback> m_SnapshotCallbacks;
    TArray<FReviewCallback> m_ReviewCallbacks;

    // 序列帧相关
    bool m_bSequenceCapturing = false;
    FString m_SequenceName;
    TArray<FImage> m_SequenceFrames;

    // 统计
    int32 m_TotalCaptures = 0;
    int32 m_TotalCompares = 0;
};

} // namespace ImWidgetV2
