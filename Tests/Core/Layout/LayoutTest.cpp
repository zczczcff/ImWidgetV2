// LayoutTest.cpp - 布局系统测试
#include <gtest/gtest.h>
#include "Core/Layout/Layout.h"

using namespace ImWidgetV2;

// 测试用具体控件类
class STestWidget : public SWidget
{
public:
    STestWidget() = default;
    virtual ~STestWidget() = default;

    virtual FString GetTypeName() const override { return "TestWidget"; }
};

TEST(FGeometry, Construction)
{
    FGeometry Geom;
    EXPECT_EQ(Geom.m_Position.X, 0);
    EXPECT_EQ(Geom.m_Position.Y, 0);
    EXPECT_EQ(Geom.m_Size.X, 0);
    EXPECT_EQ(Geom.m_Size.Y, 0);
    EXPECT_TRUE(Geom.m_bIsVisible);
}

TEST(FGeometry, PositionAccessors)
{
    FGeometry Geom;
    Geom.m_Position = FVector2(100, 200);
    Geom.m_Size = FVector2(300, 400);

    EXPECT_EQ(Geom.GetLeft(), 100);
    EXPECT_EQ(Geom.GetTop(), 200);
    EXPECT_EQ(Geom.GetRight(), 400);
    EXPECT_EQ(Geom.GetBottom(), 600);
    EXPECT_EQ(Geom.GetWidth(), 300);
    EXPECT_EQ(Geom.GetHeight(), 400);
}

TEST(FGeometry, Contains)
{
    FGeometry Geom;
    Geom.m_Position = FVector2(100, 100);
    Geom.m_Size = FVector2(200, 200);

    // Inside
    EXPECT_TRUE(Geom.Contains(FVector2(150, 150)));

    // Outside
    EXPECT_FALSE(Geom.Contains(FVector2(50, 150)));
    EXPECT_FALSE(Geom.Contains(FVector2(350, 150)));
    EXPECT_FALSE(Geom.Contains(FVector2(150, 50)));
    EXPECT_FALSE(Geom.Contains(FVector2(150, 350)));

    // Edge cases
    EXPECT_TRUE(Geom.Contains(FVector2(100, 100))); // Top-left corner
    EXPECT_TRUE(Geom.Contains(FVector2(300, 300))); // Bottom-right corner
}

TEST(FGeometry, GetCenter)
{
    FGeometry Geom;
    Geom.m_Position = FVector2(100, 100);
    Geom.m_Size = FVector2(200, 200);

    FVector2 Center = Geom.GetCenter();
    EXPECT_EQ(Center.X, 200);
    EXPECT_EQ(Center.Y, 200);
}

TEST(FGeometry, ToRect)
{
    FGeometry Geom;
    Geom.m_Position = FVector2(100, 200);
    Geom.m_Size = FVector2(300, 400);

    FRect Rect = Geom.ToRect();
    EXPECT_EQ(Rect.Left, 100);
    EXPECT_EQ(Rect.Top, 200);
    EXPECT_EQ(Rect.Right, 400);
    EXPECT_EQ(Rect.Bottom, 600);
}

TEST(FRect, Construction)
{
    FRect Rect(10, 20, 30, 40);
    EXPECT_EQ(Rect.Left, 10);
    EXPECT_EQ(Rect.Top, 20);
    EXPECT_EQ(Rect.Right, 30);
    EXPECT_EQ(Rect.Bottom, 40);
}

TEST(FRect, GetWidthHeight)
{
    FRect Rect(10, 20, 30, 40);
    EXPECT_EQ(Rect.GetWidth(), 20);
    EXPECT_EQ(Rect.GetHeight(), 20);
}

TEST(FRect, GetSize)
{
    FRect Rect(10, 20, 30, 40);
    FVector2 Size = Rect.GetSize();
    EXPECT_EQ(Size.X, 20);
    EXPECT_EQ(Size.Y, 20);
}

TEST(FRect, Contains)
{
    FRect Rect(0, 0, 100, 100);

    EXPECT_TRUE(Rect.Contains(FVector2(50, 50)));
    EXPECT_TRUE(Rect.Contains(FVector2(0, 0)));
    EXPECT_TRUE(Rect.Contains(FVector2(100, 100)));
    EXPECT_FALSE(Rect.Contains(FVector2(-1, 50)));
    EXPECT_FALSE(Rect.Contains(FVector2(50, -1)));
}

TEST(FArrangedWidget, Construction)
{
    FArrangedWidget Arranged;
    EXPECT_FALSE(Arranged.IsValid());

    STestWidget Widget;
    FGeometry Geom;
    Geom.m_Position = FVector2(10, 20);
    Geom.m_Size = FVector2(100, 200);

    FArrangedWidget Arranged2(&Widget, Geom);
    EXPECT_TRUE(Arranged2.IsValid());
    EXPECT_EQ(Arranged2.m_pWidget, &Widget);
    EXPECT_EQ(Arranged2.m_Geometry.m_Position.X, 10);
    EXPECT_EQ(Arranged2.m_Geometry.m_Position.Y, 20);
}

TEST(FArrangedChildren, AddAndNum)
{
    FArrangedChildren Children;
    EXPECT_TRUE(Children.IsEmpty());
    EXPECT_EQ(Children.Num(), 0u);

    STestWidget Widget;
    FGeometry Geom;
    Children.Add(FArrangedWidget(&Widget, Geom));

    EXPECT_FALSE(Children.IsEmpty());
    EXPECT_EQ(Children.Num(), 1u);
}

TEST(FArrangedChildren, Clear)
{
    FArrangedChildren Children;
    STestWidget Widget;
    FGeometry Geom;
    Children.Add(FArrangedWidget(&Widget, Geom));

    Children.Clear();
    EXPECT_TRUE(Children.IsEmpty());
}

TEST(SWidget, Construction)
{
    STestWidget Widget;
    EXPECT_EQ(Widget.GetName(), "");
    EXPECT_EQ(Widget.GetParent(), nullptr);
    EXPECT_TRUE(Widget.IsVisible());
    EXPECT_EQ(Widget.GetWidgetState(), EWidgetState::Normal);
}

TEST(SWidget, SetName)
{
    STestWidget Widget;
    Widget.SetName("TestWidget");
    EXPECT_EQ(Widget.GetName(), "TestWidget");
}

TEST(SWidget, Visibility)
{
    STestWidget Widget;
    Widget.SetVisibility(false);
    EXPECT_FALSE(Widget.IsVisible());

    Widget.SetVisibility(true);
    EXPECT_TRUE(Widget.IsVisible());
}

TEST(SWidget, GetTypeName)
{
    SVerticalBox VBox;
    EXPECT_EQ(VBox.GetTypeName(), "VerticalBox");

    SHorizontalBox HBox;
    EXPECT_EQ(HBox.GetTypeName(), "HorizontalBox");

    SCanvas Canvas;
    EXPECT_EQ(Canvas.GetTypeName(), "Canvas");
}

TEST(SVerticalBox, Slots)
{
    SVerticalBox VBox;
    EXPECT_EQ(VBox.NumSlots(), 0);

    VBox.AddSlot();
    EXPECT_EQ(VBox.NumSlots(), 1);

    VBox.AddSlot();
    EXPECT_EQ(VBox.NumSlots(), 2);

    VBox.ClearSlots();
    EXPECT_EQ(VBox.NumSlots(), 0);
}

TEST(SHorizontalBox, Slots)
{
    SHorizontalBox HBox;
    EXPECT_EQ(HBox.NumSlots(), 0);

    HBox.AddSlot();
    EXPECT_EQ(HBox.NumSlots(), 1);

    HBox.ClearSlots();
    EXPECT_EQ(HBox.NumSlots(), 0);
}

TEST(SCanvas, Slots)
{
    SCanvas Canvas;
    EXPECT_EQ(Canvas.NumSlots(), 0);

    Canvas.AddSlot();
    EXPECT_EQ(Canvas.NumSlots(), 1);

    Canvas.ClearSlots();
    EXPECT_EQ(Canvas.NumSlots(), 0);
}
