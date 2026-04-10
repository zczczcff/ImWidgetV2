// UISnapshotTest.cpp - UI 快照系统测试
#include <gtest/gtest.h>
#include "Core/UISnapshot/FUISnapshotManager.h"
#include "Core/UISnapshot/FImage.h"
#include "Core/UISnapshot/FSnapshotSettings.h"
#include "Core/UISnapshot/EImageFormat.h"

using namespace ImWidgetV2;

TEST(FImage, Construction)
{
    FImage Image;
    EXPECT_EQ(Image.Width, 0);
    EXPECT_EQ(Image.Height, 0);
    EXPECT_EQ(Image.Channels, 4);
    EXPECT_FALSE(Image.IsValid());
}

TEST(FImage, CreateWithSize)
{
    FImage Image(100, 200, 4);
    EXPECT_EQ(Image.Width, 100);
    EXPECT_EQ(Image.Height, 200);
    EXPECT_EQ(Image.Channels, 4);
    EXPECT_TRUE(Image.IsValid());
    EXPECT_EQ(Image.GetPixelCount(), 100 * 200);
    EXPECT_EQ(Image.GetDataSize(), 100 * 200 * 4);
}

TEST(FImage, GetSetPixel)
{
    FImage Image(10, 10, 4);

    // 设置像素
    FLinearColor Red(1, 0, 0, 1);
    Image.SetPixelColor(5, 5, Red);

    // 获取像素
    FLinearColor Retrieved = Image.GetPixelColor(5, 5);
    EXPECT_FLOAT_EQ(Retrieved.R, 1.0f);
    EXPECT_FLOAT_EQ(Retrieved.G, 0.0f);
    EXPECT_FLOAT_EQ(Retrieved.B, 0.0f);
    EXPECT_FLOAT_EQ(Retrieved.A, 1.0f);
}

TEST(FImage, GetPixelOutOfBounds)
{
    FImage Image(10, 10, 4);
    // 应该不会崩溃
    const uint8* Pixel = Image.GetPixel(100, 100);
    EXPECT_NE(Pixel, nullptr); // 指针仍然有效
}

TEST(FImage, PixelDataAccess)
{
    FImage Image(2, 2, 4);

    // 访问像素数据 (X=列, Y=行)
    uint8* Pixel00 = Image.GetPixel(0, 0);  // X=0, Y=0
    uint8* Pixel01 = Image.GetPixel(1, 0);  // X=1, Y=0
    uint8* Pixel10 = Image.GetPixel(0, 1);  // X=0, Y=1

    // Pixel(0,0) 应该在索引 0
    EXPECT_EQ(Pixel00 - Image.GetPixel(0, 0), 0);
    // Pixel(1,0) 应该在索引 4 ((Y * Width + X) * Channels = (0*2+1)*4 = 4)
    EXPECT_EQ(Pixel01 - Image.GetPixel(0, 0), 4);
    // Pixel(0,1) 应该在索引 8 ((Y * Width + X) * Channels = (1*2+0)*4 = 8)
    EXPECT_EQ(Pixel10 - Image.GetPixel(0, 0), 8);
}

TEST(FSnapshotSettings, DefaultValues)
{
    FSnapshotSettings Settings;

    EXPECT_EQ(Settings.OutputDirectory, "./Snapshots");
    EXPECT_EQ(Settings.Format, EImageFormat::PNG);
    EXPECT_EQ(Settings.CompressionLevel, 6);
    EXPECT_EQ(Settings.Quality, ESnapshotQuality::High);
    EXPECT_EQ(Settings.ScaleFactor, 1.0f);
    EXPECT_TRUE(Settings.bIncludeTimestamp);
    EXPECT_TRUE(Settings.bIncludeIndex);
    EXPECT_EQ(Settings.NamePrefix, "");
    EXPECT_FALSE(Settings.bEnableAgentReview);
}

TEST(FSnapshotSettings, GetQualityScale)
{
    FSnapshotSettings Settings;

    Settings.Quality = ESnapshotQuality::Low;
    EXPECT_FLOAT_EQ(Settings.GetQualityScale(), 1.0f);

    Settings.Quality = ESnapshotQuality::Medium;
    EXPECT_FLOAT_EQ(Settings.GetQualityScale(), 1.5f);

    Settings.Quality = ESnapshotQuality::High;
    EXPECT_FLOAT_EQ(Settings.GetQualityScale(), 2.0f);

    Settings.Quality = ESnapshotQuality::Ultra;
    EXPECT_FLOAT_EQ(Settings.GetQualityScale(), 4.0f);
}

TEST(FSnapshotSettings, GetExtension)
{
    FSnapshotSettings Settings;

    Settings.Format = EImageFormat::PNG;
    EXPECT_EQ(Settings.GetExtension(), ".png");

    Settings.Format = EImageFormat::BMP;
    EXPECT_EQ(Settings.GetExtension(), ".bmp");

    Settings.Format = EImageFormat::JPEG;
    EXPECT_EQ(Settings.GetExtension(), ".jpg");

    Settings.Format = EImageFormat::TIFF;
    EXPECT_EQ(Settings.GetExtension(), ".tiff");
}

TEST(FDiffResult, HasSignificantDiff)
{
    FDiffResult Diff;

    Diff.SimilarityPercent = 100.0f;
    EXPECT_FALSE(Diff.HasSignificantDiff());

    Diff.SimilarityPercent = 90.0f;
    EXPECT_FALSE(Diff.HasSignificantDiff(0.1f));

    Diff.SimilarityPercent = 90.0f;
    EXPECT_TRUE(Diff.HasSignificantDiff(0.05f));

    Diff.SimilarityPercent = 50.0f;
    EXPECT_TRUE(Diff.HasSignificantDiff());
}

TEST(FUISnapshotManager, Singleton)
{
    FUISnapshotManager& Mgr1 = FUISnapshotManager::Get();
    FUISnapshotManager& Mgr2 = FUISnapshotManager::Get();
    EXPECT_EQ(&Mgr1, &Mgr2);
}

TEST(FUISnapshotManager, Settings)
{
    FUISnapshotManager& Mgr = FUISnapshotManager::Get();

    FSnapshotSettings Settings;
    Settings.OutputDirectory = "/test/path";
    Settings.Format = EImageFormat::JPEG;

    Mgr.ApplySettings(Settings);

    const FSnapshotSettings& Retrieved = Mgr.GetSettings();
    EXPECT_EQ(Retrieved.OutputDirectory, "/test/path");
    EXPECT_EQ(Retrieved.Format, EImageFormat::JPEG);
}

TEST(FUISnapshotManager, GenerateFileName)
{
    FUISnapshotManager& Mgr = FUISnapshotManager::Get();

    FSnapshotSettings Settings;
    Settings.bIncludeTimestamp = false;
    Settings.bIncludeIndex = false;
    Settings.Format = EImageFormat::PNG;
    Mgr.ApplySettings(Settings);

    FString FileName = Mgr.GenerateFileName("test");
    EXPECT_EQ(FileName, "test.png");

    Settings.bIncludeTimestamp = true;
    Mgr.ApplySettings(Settings);
    FileName = Mgr.GenerateFileName("capture");
    EXPECT_NE(FileName.find("capture"), std::string::npos);
}

TEST(FUISnapshotManager, GenerateFileNameWithIndex)
{
    FUISnapshotManager& Mgr = FUISnapshotManager::Get();

    FSnapshotSettings Settings;
    Settings.bIncludeTimestamp = false;
    Settings.bIncludeIndex = true;
    Settings.Format = EImageFormat::PNG;
    Mgr.ApplySettings(Settings);

    FString FileName = Mgr.GenerateFileName("frame", 5);
    EXPECT_NE(FileName.find("frame"), std::string::npos);
    EXPECT_NE(FileName.find("_5"), std::string::npos);
}

TEST(EImageFormat, EnumValues)
{
    EXPECT_EQ(static_cast<int>(EImageFormat::PNG), 0);
    EXPECT_EQ(static_cast<int>(EImageFormat::BMP), 1);
    EXPECT_EQ(static_cast<int>(EImageFormat::JPEG), 2);
    EXPECT_EQ(static_cast<int>(EImageFormat::TIFF), 3);
}

TEST(ESnapshotQuality, EnumValues)
{
    EXPECT_EQ(static_cast<int>(ESnapshotQuality::Low), 0);
    EXPECT_EQ(static_cast<int>(ESnapshotQuality::Medium), 1);
    EXPECT_EQ(static_cast<int>(ESnapshotQuality::High), 2);
    EXPECT_EQ(static_cast<int>(ESnapshotQuality::Ultra), 3);
}

TEST(EDiffMode, EnumValues)
{
    EXPECT_EQ(static_cast<int>(EDiffMode::PixelDiff), 0);
    EXPECT_EQ(static_cast<int>(EDiffMode::StructuralDiff), 1);
    EXPECT_EQ(static_cast<int>(EDiffMode::HeatMap), 2);
}

TEST(FSnapshotMeta, DefaultValues)
{
    FSnapshotMeta Meta;

    EXPECT_EQ(Meta.Width, 0);
    EXPECT_EQ(Meta.Height, 0);
    EXPECT_EQ(Meta.Timestamp, 0);
    EXPECT_EQ(Meta.FilePath, "");
}
