// StyleTest.cpp - 样式系统测试
#include <gtest/gtest.h>
#include "Core/Style/Style.h"
#include "Core/Style/FStyleSet.h"
#include "Core/Style/FSlateBrush.h"
#include "Core/Style/FSlateColor.h"
#include "Core/Style/FSlateFontInfo.h"

using namespace ImWidgetV2;

TEST(EWidgetState, Values)
{
    EXPECT_EQ(static_cast<int>(EWidgetState::Normal), 0);
    EXPECT_EQ(static_cast<int>(EWidgetState::Hovered), 1);
    EXPECT_EQ(static_cast<int>(EWidgetState::Pressed), 2);
    EXPECT_EQ(static_cast<int>(EWidgetState::Disabled), 3);
    EXPECT_EQ(static_cast<int>(EWidgetState::Focused), 4);
}

TEST(FSlateBrush, MakeSolid)
{
    FSlateBrush Brush = FSlateBrush::MakeSolid(FLinearColor::Red());

    EXPECT_EQ(Brush.m_DrawType, ESlateBrushDrawType::Box);
    EXPECT_EQ(Brush.m_Tint.R, 1.0f);
    EXPECT_EQ(Brush.m_Tint.G, 0.0f);
    EXPECT_EQ(Brush.m_Tint.B, 0.0f);
    EXPECT_EQ(Brush.m_Tint.A, 1.0f);
}

TEST(FSlateBrush, MakeBorder)
{
    FSlateBrush Brush = FSlateBrush::MakeBorder(FLinearColor::Blue(), 2.0f);

    EXPECT_EQ(Brush.m_DrawType, ESlateBrushDrawType::Border);
    EXPECT_EQ(Brush.m_MarginLeft, 2.0f);
    EXPECT_EQ(Brush.m_MarginTop, 2.0f);
    EXPECT_EQ(Brush.m_MarginRight, 2.0f);
    EXPECT_EQ(Brush.m_MarginBottom, 2.0f);
}

TEST(FLinearColor, StaticColors)
{
    FLinearColor White = FLinearColor::White();
    EXPECT_EQ(White.R, 1.0f);
    EXPECT_EQ(White.G, 1.0f);
    EXPECT_EQ(White.B, 1.0f);
    EXPECT_EQ(White.A, 1.0f);

    FLinearColor Black = FLinearColor::Black();
    EXPECT_EQ(Black.R, 0.0f);
    EXPECT_EQ(Black.G, 0.0f);
    EXPECT_EQ(Black.B, 0.0f);
    EXPECT_EQ(Black.A, 1.0f);

    FLinearColor Red = FLinearColor::Red();
    EXPECT_EQ(Red.R, 1.0f);
    EXPECT_EQ(Red.G, 0.0f);
    EXPECT_EQ(Red.B, 0.0f);

    FLinearColor Green = FLinearColor::Green();
    EXPECT_EQ(Green.R, 0.0f);
    EXPECT_EQ(Green.G, 1.0f);
    EXPECT_EQ(Green.B, 0.0f);

    FLinearColor Blue = FLinearColor::Blue();
    EXPECT_EQ(Blue.R, 0.0f);
    EXPECT_EQ(Blue.G, 0.0f);
    EXPECT_EQ(Blue.B, 1.0f);
}

TEST(FLinearColor, Operations)
{
    FLinearColor Color(0.5f, 0.5f, 0.5f, 1.0f);

    // Multiply by scalar
    FLinearColor Scaled = Color * 2.0f;
    EXPECT_EQ(Scaled.R, 1.0f);
    EXPECT_EQ(Scaled.G, 1.0f);
    EXPECT_EQ(Scaled.B, 1.0f);
    EXPECT_EQ(Scaled.A, 1.0f);

    // Add colors
    FLinearColor Red(1, 0, 0, 1);
    FLinearColor Green(0, 1, 0, 1);
    FLinearColor Yellow = Red + Green;
    EXPECT_EQ(Yellow.R, 1.0f);
    EXPECT_EQ(Yellow.G, 1.0f);
    EXPECT_EQ(Yellow.B, 0.0f);
}

TEST(FSlateColor, Make)
{
    FSlateColor Color = FSlateColor::Make(0.5f, 0.3f, 0.7f, 0.9f);
    EXPECT_EQ(Color.GetType(), FSlateColor::EType::Specific);

    const FLinearColor& Specified = Color.GetColor();
    EXPECT_EQ(Specified.R, 0.5f);
    EXPECT_EQ(Specified.G, 0.3f);
    EXPECT_EQ(Specified.B, 0.7f);
    EXPECT_EQ(Specified.A, 0.9f);
}

TEST(FSlateColor, StaticFactories)
{
    FSlateColor White = FSlateColor::MakeWhite();
    EXPECT_EQ(White.GetColor(), FLinearColor::White());

    FSlateColor Black = FSlateColor::MakeBlack();
    EXPECT_EQ(Black.GetColor(), FLinearColor::Black());

    FSlateColor Transparent = FSlateColor::MakeTransparent();
    EXPECT_EQ(Transparent.GetColor(), FLinearColor::Transparent());
}

TEST(FSlateFontInfo, Construction)
{
    FSlateFontInfo Font;
    EXPECT_EQ(Font.m_FontHandle, 0u);
    EXPECT_EQ(Font.m_Size, 14.0f);
    EXPECT_EQ(Font.m_Weight, 400);
    EXPECT_EQ(Font.m_LineHeight, 0.0f);
}

TEST(FSlateFontInfo, WithParams)
{
    FSlateFontInfo Font(123, 16.0f);
    EXPECT_EQ(Font.m_FontHandle, 123u);
    EXPECT_EQ(Font.m_Size, 16.0f);
}

TEST(FStyleSet, Name)
{
    FStyleSet Style("TestStyle");
    EXPECT_EQ(Style.GetName(), "TestStyle");
}

TEST(FStyleSet, SetAndGetColor)
{
    FStyleSet Style("Test");
    FName ColorName("TestColor");
    FLinearColor Color(0.1f, 0.2f, 0.3f, 0.4f);

    Style.SetColor(ColorName, Color);
    FLinearColor Retrieved = Style.GetColor(ColorName);

    EXPECT_EQ(Retrieved.R, 0.1f);
    EXPECT_EQ(Retrieved.G, 0.2f);
    EXPECT_EQ(Retrieved.B, 0.3f);
    EXPECT_EQ(Retrieved.A, 0.4f);
}

TEST(FStyleSet, GetNonExistentColor)
{
    FStyleSet Style("Test");
    FLinearColor Retrieved = Style.GetColor(FName("NonExistent"));
    EXPECT_EQ(Retrieved, FLinearColor::White()); // Default
}

TEST(FStyleSet, SetAndGetBrush)
{
    FStyleSet Style("Test");
    FName BrushName("TestBrush");
    FSlateBrush Brush = FSlateBrush::MakeSolid(FLinearColor::Blue());

    Style.SetBrush(BrushName, Brush);
    const FSlateBrush* Retrieved = Style.GetBrush(BrushName);

    ASSERT_NE(Retrieved, nullptr);
    EXPECT_EQ(Retrieved->m_DrawType, ESlateBrushDrawType::Box);
}

TEST(FStyleSet, GetNonExistentBrush)
{
    FStyleSet Style("Test");
    const FSlateBrush* Retrieved = Style.GetBrush(FName("NonExistent"));
    EXPECT_EQ(Retrieved, nullptr);
}

TEST(FStyleSet, SetAndGetStateBrush)
{
    FStyleSet Style("Test");
    FName BrushName("Button");
    FSlateBrush NormalBrush = FSlateBrush::MakeSolid(FLinearColor::Gray());
    FSlateBrush HoveredBrush = FSlateBrush::MakeSolid(FLinearColor::White());

    Style.SetStateBrush(BrushName, EWidgetState::Normal, NormalBrush);
    Style.SetStateBrush(BrushName, EWidgetState::Hovered, HoveredBrush);

    const FSlateBrush* Normal = Style.GetStateBrush(BrushName, EWidgetState::Normal);
    const FSlateBrush* Hovered = Style.GetStateBrush(BrushName, EWidgetState::Hovered);

    ASSERT_NE(Normal, nullptr);
    ASSERT_NE(Hovered, nullptr);
    EXPECT_EQ(Normal->m_Tint, FLinearColor::Gray());
    EXPECT_EQ(Hovered->m_Tint, FLinearColor::White());
}

TEST(FStyleSet, GetNonExistentStateBrush)
{
    FStyleSet Style("Test");
    const FSlateBrush* Retrieved = Style.GetStateBrush(FName("NonExistent"), EWidgetState::Normal);
    EXPECT_EQ(Retrieved, nullptr);
}

TEST(FStyleSet, DefaultStyle)
{
    const FStyleSet& Default = FStyleSet::GetDefault();

    // Check that default colors exist
    FLinearColor White = Default.GetColor(FName("White"));
    EXPECT_EQ(White, FLinearColor::White());

    // Check that button brushes exist
    const FSlateBrush* ButtonNormal = Default.GetBrush(FName("Button.Normal"));
    EXPECT_NE(ButtonNormal, nullptr);
}

TEST(FStyleManager, Singleton)
{
    FStyleManager& Mgr1 = FStyleManager::Get();
    FStyleManager& Mgr2 = FStyleManager::Get();
    EXPECT_EQ(&Mgr1, &Mgr2);
}

TEST(FStyleManager, RegisterAndGet)
{
    FStyleManager& Mgr = FStyleManager::Get();
    FStyleSet Style("RegisteredStyle");
    Style.SetColor(FName("Test"), FLinearColor::Cyan());

    Mgr.RegisterStyle(Style);
    const FStyleSet* Retrieved = Mgr.GetStyle("RegisteredStyle");

    EXPECT_NE(Retrieved, nullptr);
    EXPECT_EQ(Retrieved->GetName(), "RegisteredStyle");
}

TEST(FStyleManager, Unregister)
{
    FStyleManager& Mgr = FStyleManager::Get();
    FStyleSet Style("ToRemove");
    Mgr.RegisterStyle(Style);

    Mgr.UnregisterStyle("ToRemove");
    const FStyleSet* Retrieved = Mgr.GetStyle("ToRemove");
    EXPECT_EQ(Retrieved, nullptr);
}

TEST(FStyleManager, SetActiveStyle)
{
    FStyleManager& Mgr = FStyleManager::Get();
    FStyleSet Style("ActiveStyle");
    Mgr.RegisterStyle(Style);

    Mgr.SetActiveStyle("ActiveStyle");
    EXPECT_EQ(Mgr.GetActiveStyle()->GetName(), "ActiveStyle");
}
