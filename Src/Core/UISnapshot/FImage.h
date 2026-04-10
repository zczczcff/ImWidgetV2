// FImage.h - 图片数据结构
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 图片数据
// ============================================================================
struct FImage
{
    // 像素数据 (RGBA)
    TArray<uint8> PixelData;

    // 图片尺寸
    int32 Width = 0;
    int32 Height = 0;
    int32 Channels = 4;  // RGBA = 4

    // 元数据
    FString FilePath;
    int64 Timestamp = 0;

public:
    // 创建空图片
    FImage() = default;

    // 创建指定尺寸的图片
    FImage(int32 InWidth, int32 InHeight, int32 InChannels = 4)
        : Width(InWidth)
        , Height(InHeight)
        , Channels(InChannels)
    {
        PixelData.resize(Width * Height * Channels);
    }

    // 获取像素指针
    uint8* GetPixel(int32 X, int32 Y)
    {
        int32 Index = (Y * Width + X) * Channels;
        return PixelData.data() + Index;
    }

    const uint8* GetPixel(int32 X, int32 Y) const
    {
        int32 Index = (Y * Width + X) * Channels;
        return PixelData.data() + Index;
    }

    // 获取线性颜色
    FLinearColor GetPixelColor(int32 X, int32 Y) const
    {
        const uint8* P = GetPixel(X, Y);
        return FLinearColor(
            P[0] / 255.0f,
            P[1] / 255.0f,
            P[2] / 255.0f,
            P[3] / 255.0f
        );
    }

    // 设置像素颜色
    void SetPixelColor(int32 X, int32 Y, const FLinearColor& Color)
    {
        uint8* P = GetPixel(X, Y);
        P[0] = static_cast<uint8>(Color.R * 255);
        P[1] = static_cast<uint8>(Color.G * 255);
        P[2] = static_cast<uint8>(Color.B * 255);
        P[3] = static_cast<uint8>(Color.A * 255);
    }

    // 是否有效
    bool IsValid() const { return Width > 0 && Height > 0 && !PixelData.empty(); }

    // 获取总像素数
    int32 GetPixelCount() const { return Width * Height; }

    // 获取数据大小
    size_t GetDataSize() const { return PixelData.size(); }
};

// ============================================================================
// 差异结果
// ============================================================================
struct FDiffResult
{
    int32 DifferentPixels = 0;
    int32 TotalPixels = 0;
    float SimilarityPercent = 100.0f;  // 相似度百分比

    // 差异区域的边界框
    int32 MinX = 0, MinY = 0;
    int32 MaxX = 0, MaxY = 0;

    // 是否有显著差异
    bool HasSignificantDiff(float Threshold = 0.01f) const
    {
        float DiffPercent = 1.0f - SimilarityPercent / 100.0f;
        return DiffPercent > Threshold + 0.0001f;  // 添加 epsilon 避免浮点精度问题
    }
};

// ============================================================================
// 快照元信息
// ============================================================================
struct FSnapshotMeta
{
    FString Name;
    FString Description;
    FString ReviewContext;   // 评审上下文
    FString WindowName;      // 窗口名称
    int32 Width = 0;
    int32 Height = 0;
    int64 Timestamp = 0;
    FString FilePath;        // 保存后的文件路径
};

} // namespace ImWidgetV2
