// Event.h - 事件定义
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 事件基类
// ============================================================================
class FInputEvent
{
public:
    FInputEvent()
        : m_bAlt(false)
        , m_bCtrl(false)
        , m_bShift(false)
        , m_bMeta(false)
        , m_bIsHandled(false)
    {}

    virtual ~FInputEvent() = default;

    // 事件类型查询
    virtual bool IsPointerEvent() const { return false; }
    virtual bool IsKeyEvent() const { return false; }

    // 修饰键
    bool m_bAlt : 1;
    bool m_bCtrl : 1;
    bool m_bShift : 1;
    bool m_bMeta : 1;  // Command (Mac) / Windows (Win)

    // 处理状态
    bool m_bIsHandled;

    bool IsAltDown() const { return m_bAlt; }
    bool IsCtrlDown() const { return m_bCtrl; }
    bool IsShiftDown() const { return m_bShift; }
    bool IsMetaDown() const { return m_bMeta; }

    void SetHandled(bool bHandled = true) { m_bIsHandled = bHandled; }
    bool IsHandled() const { return m_bIsHandled; }
};

// ============================================================================
// 指针事件（鼠标/触控）
// ============================================================================
class FPointerEvent : public FInputEvent
{
public:
    FPointerEvent()
        : FInputEvent()
        , m_Position(0, 0)
        , m_Delta(0, 0)
        , m_Button(0)
        , m_Wheel(0)
        , m_ClickCount(0)
    {}

    // 事件类型查询
    virtual bool IsPointerEvent() const override { return true; }

    FVector2 m_Position;      // 当前坐标
    FVector2 m_Delta;         // 移动增量
    int32 m_Button;           // 按钮 (0=left, 1=right, 2=middle)
    float m_Wheel;            // 滚轮增量
    int32 m_ClickCount;       // 点击次数

    bool IsLeftButtonPressed() const { return m_Button == 0; }
    bool IsRightButtonPressed() const { return m_Button == 1; }
    bool IsMiddleButtonPressed() const { return m_Button == 2; }
};

// ============================================================================
// 键盘事件
// ============================================================================
class FKeyEvent : public FInputEvent
{
public:
    FKeyEvent()
        : FInputEvent()
        , m_KeyCode(0)
        , m_ScanCode(0)
        , m_bIsRepeat(false)
    {}

    // 事件类型查询
    virtual bool IsKeyEvent() const override { return true; }

    int32 m_KeyCode;          // ImGuiKey_* 码
    int32 m_ScanCode;         // 扫描码
    bool m_bIsRepeat : 1;

    bool IsKeyPressed() const { return !m_bIsRepeat; }
    bool IsRepeat() const { return m_bIsRepeat; }
};

// ============================================================================
// 字符输入事件
// ============================================================================
class FCharEvent : public FInputEvent
{
public:
    FCharEvent()
        : FInputEvent()
        , m_Char(0)
    {}

    uint32 m_Char;  // Unicode 字符
};

// ============================================================================
// 尺寸变化事件
// ============================================================================
class FGeometryChangedEvent : public FInputEvent
{
public:
    FGeometryChangedEvent(const FVector2& OldSize, const FVector2& NewSize)
        : m_OldSize(OldSize)
        , m_NewSize(NewSize)
    {}

    FVector2 m_OldSize;
    FVector2 m_NewSize;

    float GetWidthChange() const { return m_NewSize.X - m_OldSize.X; }
    float GetHeightChange() const { return m_NewSize.Y - m_OldSize.Y; }
};

} // namespace ImWidgetV2
