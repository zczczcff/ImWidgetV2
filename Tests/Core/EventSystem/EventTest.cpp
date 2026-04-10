// EventTest.cpp - 事件系统测试
#include <gtest/gtest.h>
#include "Core/EventSystem/Event.h"

using namespace ImWidgetV2;

TEST(FInputEvent, DefaultState)
{
    FInputEvent Event;
    EXPECT_FALSE(Event.m_bIsHandled);
    EXPECT_FALSE(Event.IsAltDown());
    EXPECT_FALSE(Event.IsCtrlDown());
    EXPECT_FALSE(Event.IsShiftDown());
    EXPECT_FALSE(Event.IsMetaDown());
}

TEST(FInputEvent, SetHandled)
{
    FInputEvent Event;
    Event.SetHandled();
    EXPECT_TRUE(Event.IsHandled());

    Event.SetHandled(false);
    EXPECT_FALSE(Event.IsHandled());
}

TEST(FInputEvent, ModifierKeys)
{
    FInputEvent Event;
    Event.m_bAlt = true;
    Event.m_bCtrl = true;
    Event.m_bShift = true;
    Event.m_bMeta = true;

    EXPECT_TRUE(Event.IsAltDown());
    EXPECT_TRUE(Event.IsCtrlDown());
    EXPECT_TRUE(Event.IsShiftDown());
    EXPECT_TRUE(Event.IsMetaDown());
}

TEST(FPointerEvent, PositionAndDelta)
{
    FPointerEvent Event;
    Event.m_Position = FVector2(100, 200);
    Event.m_Delta = FVector2(10, 20);

    EXPECT_EQ(Event.m_Position.X, 100);
    EXPECT_EQ(Event.m_Position.Y, 200);
    EXPECT_EQ(Event.m_Delta.X, 10);
    EXPECT_EQ(Event.m_Delta.Y, 20);
}

TEST(FPointerEvent, ButtonState)
{
    FPointerEvent Event;

    Event.m_Button = 0;
    EXPECT_TRUE(Event.IsLeftButtonPressed());
    EXPECT_FALSE(Event.IsRightButtonPressed());
    EXPECT_FALSE(Event.IsMiddleButtonPressed());

    Event.m_Button = 1;
    EXPECT_FALSE(Event.IsLeftButtonPressed());
    EXPECT_TRUE(Event.IsRightButtonPressed());

    Event.m_Button = 2;
    EXPECT_TRUE(Event.IsMiddleButtonPressed());
}

TEST(FPointerEvent, ClickCount)
{
    FPointerEvent Event;
    Event.m_ClickCount = 2;
    EXPECT_EQ(Event.m_ClickCount, 2);
}

TEST(FKeyEvent, KeyCode)
{
    FKeyEvent Event;
    Event.m_KeyCode = 65; // 'A'
    Event.m_ScanCode = 30;
    Event.m_bIsRepeat = false;

    EXPECT_EQ(Event.m_KeyCode, 65);
    EXPECT_EQ(Event.m_ScanCode, 30);
    EXPECT_TRUE(Event.IsKeyPressed());
    EXPECT_FALSE(Event.IsRepeat());
}

TEST(FKeyEvent, KeyRepeat)
{
    FKeyEvent Event;
    Event.m_bIsRepeat = true;

    EXPECT_TRUE(Event.IsRepeat());
    EXPECT_FALSE(Event.IsKeyPressed());
}

TEST(FCharEvent, CharInput)
{
    FCharEvent Event;
    Event.m_Char = 'A';

    EXPECT_EQ(Event.m_Char, 65u); // 'A' = 65
}

TEST(FGeometryChangedEvent, SizeChange)
{
    FGeometryChangedEvent Event(FVector2(100, 100), FVector2(200, 150));

    EXPECT_EQ(Event.m_OldSize.X, 100);
    EXPECT_EQ(Event.m_OldSize.Y, 100);
    EXPECT_EQ(Event.m_NewSize.X, 200);
    EXPECT_EQ(Event.m_NewSize.Y, 150);
    EXPECT_EQ(Event.GetWidthChange(), 100);
    EXPECT_EQ(Event.GetHeightChange(), 50);
}
