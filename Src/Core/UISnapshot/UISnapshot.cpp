// UISnapshot.cpp - UI 快照系统实现
#include "FUISnapshotManager.h"
#include "../Layout/SWidget.h"

namespace ImWidgetV2
{

// ============================================================================
// FUISnapshotManager 实现
// ============================================================================
FUISnapshotManager& FUISnapshotManager::Get()
{
    static FUISnapshotManager Instance;
    return Instance;
}

void FUISnapshotManager::ApplySettings(const FSnapshotSettings& Settings)
{
    m_Settings = Settings;
}

FImage FUISnapshotManager::Capture(SWidget* Target, const FString& Name)
{
    // TODO: 实现 ImDrawData 捕获
    FImage Image;
    IMWIDGETV2_LOG(Warning, "UISnapshot::Capture not fully implemented");
    return Image;
}

FImage FUISnapshotManager::CaptureRegion(SWidget* Target, const FRect& Region, const FString& Name)
{
    // TODO: 实现区域捕获
    FImage Image;
    IMWIDGETV2_LOG(Warning, "UISnapshot::CaptureRegion not fully implemented");
    return Image;
}

FString FUISnapshotManager::CaptureAndSave(SWidget* Target, const FString& Name)
{
    FImage Image = Capture(Target, Name);
    if (Image.IsValid())
    {
        return SaveImage(Image, Name);
    }
    return "";
}

void FUISnapshotManager::BeginSequenceCapture(const FString& SequenceName, int32 FrameCount, float Interval)
{
    m_bSequenceCapturing = true;
    m_SequenceName = SequenceName;
    m_SequenceFrames.clear();
    IMWIDGETV2_LOG(Info, "UISnapshot: Sequence capture started: %s", SequenceName.c_str());
}

TArray<FString> FUISnapshotManager::EndSequenceCapture()
{
    m_bSequenceCapturing = false;
    TArray<FString> SavedPaths;

    for (size_t i = 0; i < m_SequenceFrames.size(); ++i)
    {
        FString Path = SaveImage(m_SequenceFrames[i], m_SequenceName + "_frame_" + std::to_string(i));
        SavedPaths.push_back(Path);
    }

    m_SequenceFrames.clear();
    IMWIDGETV2_LOG(Info, "UISnapshot: Sequence capture ended. Saved %d frames", SavedPaths.size());
    return SavedPaths;
}

FDiffResult FUISnapshotManager::Compare(const FImage& A, const FImage& B)
{
    FDiffResult Result;
    Result.TotalPixels = A.GetPixelCount();

    if (A.Width != B.Width || A.Height != B.Height)
    {
        IMWIDGETV2_LOG(Warning, "UISnapshot::Compare: Image dimensions mismatch");
        Result.SimilarityPercent = 0.0f;
        return Result;
    }

    int32 DiffCount = 0;
    int32 MinX = A.Width, MinY = A.Height;
    int32 MaxX = 0, MaxY = 0;

    for (int32 Y = 0; Y < A.Height; ++Y)
    {
        for (int32 X = 0; X < A.Width; ++X)
        {
            FLinearColor ColorA = A.GetPixelColor(X, Y);
            FLinearColor ColorB = B.GetPixelColor(X, Y);

            float DiffR = ColorA.R - ColorB.R;
            float DiffG = ColorA.G - ColorB.G;
            float DiffB = ColorA.B - ColorB.B;
            float DiffA = ColorA.A - ColorB.A;

            float TotalDiff = std::abs(DiffR) + std::abs(DiffG) + std::abs(DiffB) + std::abs(DiffA);

            if (TotalDiff > m_Settings.DiffThreshold)
            {
                DiffCount++;
                MinX = std::min(MinX, X);
                MinY = std::min(MinY, Y);
                MaxX = std::max(MaxX, X);
                MaxY = std::max(MaxY, Y);
            }
        }
    }

    Result.DifferentPixels = DiffCount;
    Result.MinX = MinX;
    Result.MinY = MinY;
    Result.MaxX = MaxX;
    Result.MaxY = MaxY;
    Result.SimilarityPercent = (1.0f - static_cast<float>(DiffCount) / static_cast<float>(Result.TotalPixels)) * 100.0f;
    Result.SimilarityPercent = std::max(0.0f, std::min(100.0f, Result.SimilarityPercent));

    m_TotalCompares++;
    return Result;
}

FString FUISnapshotManager::CompareAndExport(const FString& PathA, const FString& PathB, const FString& OutputName)
{
    FImage ImageA, ImageB;
    if (!LoadImage(PathA, ImageA) || !LoadImage(PathB, ImageB))
    {
        return "";
    }

    FDiffResult Diff = Compare(ImageA, ImageB);
    FImage DiffImage = GenerateDiffImage(ImageA, ImageB, Diff);

    return SaveImage(DiffImage, OutputName);
}

FImage FUISnapshotManager::GenerateDiffImage(const FImage& A, const FImage& B, const FDiffResult& Diff)
{
    FImage Result(A.Width, A.Height, 4);

    for (int32 Y = 0; Y < A.Height; ++Y)
    {
        for (int32 X = 0; X < A.Width; ++X)
        {
            FLinearColor ColorA = A.GetPixelColor(X, Y);
            FLinearColor ColorB = B.GetPixelColor(X, Y);

            FLinearColor DiffColor = ColorA - ColorB;
            float TotalDiff = std::abs(DiffColor.R) + std::abs(DiffColor.G) +
                              std::abs(DiffColor.B) + std::abs(DiffColor.A);

            if (TotalDiff > m_Settings.DiffThreshold)
            {
                // 高亮差异区域
                Result.SetPixelColor(X, Y, m_Settings.DiffHighlightColor);
            }
            else
            {
                // 灰色显示相同区域
                float Gray = (ColorA.R + ColorA.G + ColorA.B) / 3.0f;
                Result.SetPixelColor(X, Y, FLinearColor(Gray, Gray, Gray, 1.0f));
            }
        }
    }

    return Result;
}

void FUISnapshotManager::SetAgentNotifier(TUniquePtr<IAgentNotifier> Notifier)
{
    m_pAgentNotifier = std::move(Notifier);
}

void FUISnapshotManager::CaptureAndNotify(SWidget* Target, const FString& ReviewContext)
{
    FImage Image = Capture(Target, "agent_review");
    if (!Image.IsValid()) return;

    FSnapshotMeta Meta;
    Meta.ReviewContext = ReviewContext;
    Meta.Timestamp = GetTime();

    FString Path = SaveImage(Image, "agent_review_" + std::to_string(Meta.Timestamp));

    if (m_pAgentNotifier)
    {
        Meta.FilePath = Path;
        m_pAgentNotifier->OnSnapshotReady(Path, Meta);
        m_pAgentNotifier->OnReviewRequested(Path, ReviewContext);
    }

    // 触发回调
    for (const auto& Callback : m_SnapshotCallbacks)
    {
        Callback(Image, Meta);
    }
}

void FUISnapshotManager::CaptureForReview(const TArray<SWidget*>& Widgets, const FString& ReviewContext)
{
    for (auto* Widget : Widgets)
    {
        CaptureAndNotify(Widget, ReviewContext);
    }
}

FString FUISnapshotManager::SaveImage(const FImage& Image, const FString& Name)
{
    if (!Image.IsValid())
    {
        return "";
    }

    FString FileName = GenerateFileName(Name);
    FString FullPath = m_Settings.OutputDirectory + "/" + FileName;

    // TODO: 实现 PNG/BMP/JPEG 编码
    IMWIDGETV2_LOG(Info, "UISnapshot: SaveImage not fully implemented: %s", FullPath.c_str());

    m_TotalCaptures++;
    return FullPath;
}

bool FUISnapshotManager::LoadImage(const FString& Path, FImage& OutImage)
{
    // TODO: 实现图片加载
    IMWIDGETV2_LOG(Warning, "UISnapshot::LoadImage not fully implemented");
    return false;
}

FString FUISnapshotManager::GenerateFileName(const FString& Name, int32 Index) const
{
    FString FileName = m_Settings.NamePrefix + Name;

    if (m_Settings.bIncludeTimestamp)
    {
        // 获取当前时间戳
        time_t Now = time(nullptr);
        struct tm Tm;
        localtime_s(&Tm, &Now);
        char TimeBuffer[32];
        strftime(TimeBuffer, sizeof(TimeBuffer), "%Y%m%d_%H%M%S", &Tm);
        FileName += "_" + FString(TimeBuffer);
    }

    if (Index >= 0 && m_Settings.bIncludeIndex)
    {
        FileName += "_" + std::to_string(Index);
    }

    FileName += m_Settings.GetExtension();
    return FileName;
}

FString FUISnapshotManager::CaptureFullScreen(const FString& Name)
{
    // TODO: 实现全屏捕获
    IMWIDGETV2_LOG(Warning, "UISnapshot::CaptureFullScreen not fully implemented");
    return "";
}

FDiffResult FUISnapshotManager::CompareWithBaseline(const FString& BaselinePath, const FImage& Current)
{
    FImage Baseline;
    if (!LoadImage(BaselinePath, Baseline))
    {
        FDiffResult Empty;
        return Empty;
    }
    return Compare(Baseline, Current);
}

void FUISnapshotManager::AddSnapshotCallback(FSnapshotCallback Callback)
{
    m_SnapshotCallbacks.push_back(Callback);
}

void FUISnapshotManager::AddReviewCallback(FReviewCallback Callback)
{
    m_ReviewCallbacks.push_back(Callback);
}

} // namespace ImWidgetV2
