// FSnapshotSettings.h - 快照配置
#pragma once

#include "EImageFormat.h"
#include "../Style/FSlateColor.h"
#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 快照设置
// ============================================================================
struct FSnapshotSettings
{
    // 输出设置
    FString OutputDirectory = "./Snapshots";
    EImageFormat Format = EImageFormat::PNG;
    int32 CompressionLevel = 6;  // PNG 压缩级别 0-9

    // 质量设置
    ESnapshotQuality Quality = ESnapshotQuality::High;
    float ScaleFactor = 1.0f;   // 输出缩放

    // 命名设置
    bool bIncludeTimestamp = true;
    bool bIncludeIndex = true;
    FString NamePrefix = "";

    // 差异设置
    FLinearColor DiffHighlightColor = FLinearColor::Red();
    float DiffThreshold = 0.01f;  // 差异阈值

    // 自动评审设置
    bool bEnableAgentReview = false;
    FString AgentEndpoint = "http://localhost:8080/review";
    int32 ReviewTimeoutMs = 30000;

    // 获取质量对应的缩放因子
    float GetQualityScale() const
    {
        switch (Quality)
        {
        case ESnapshotQuality::Low:    return 1.0f;
        case ESnapshotQuality::Medium: return 1.5f;
        case ESnapshotQuality::High:   return 2.0f;
        case ESnapshotQuality::Ultra:  return 4.0f;
        default:                       return 1.0f;
        }
    }

    // 获取文件扩展名
    FString GetExtension() const
    {
        switch (Format)
        {
        case EImageFormat::PNG:  return ".png";
        case EImageFormat::BMP:  return ".bmp";
        case EImageFormat::JPEG: return ".jpg";
        case EImageFormat::TIFF: return ".tiff";
        default:                 return ".png";
        }
    }
};

} // namespace ImWidgetV2
