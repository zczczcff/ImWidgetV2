// FSlateFontInfo.h - 字体信息
#pragma once

#include "../../../Include/ImWidgetV2/Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 字体信息
// ============================================================================
struct FSlateFontInfo
{
    // 字体句柄
    uint32_t m_FontHandle;

    // 字体大小
    float m_Size;

    // 字重 (100-900)
    int32 m_Weight;

    // 行高
    float m_LineHeight;

    FSlateFontInfo()
        : m_FontHandle(0)
        , m_Size(14.0f)
        , m_Weight(400)
        , m_LineHeight(0.0f)
    {}

    FSlateFontInfo(uint32_t FontHandle, float Size)
        : m_FontHandle(FontHandle)
        , m_Size(Size)
        , m_Weight(400)
        , m_LineHeight(0.0f)
    {}
};

} // namespace ImWidgetV2
