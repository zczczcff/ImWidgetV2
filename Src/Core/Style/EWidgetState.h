// EWidgetState.h - 控件状态枚举
#pragma once

namespace ImWidgetV2
{

// ============================================================================
// 控件状态
// ============================================================================
enum class EWidgetState
{
    Normal,     // 默认状态
    Hovered,    // 鼠标悬停
    Pressed,    // 鼠标按下
    Disabled,   // 禁用状态
    Focused     // 获得焦点
};

// ============================================================================
// 状态组合
// ============================================================================
enum class EWidgetStateFlags
{
    None     = 0,
    Normal   = 1 << 0,
    Hovered  = 1 << 1,
    Pressed  = 1 << 2,
    Disabled = 1 << 3,
    Focused  = 1 << 4
};

inline EWidgetStateFlags operator|(EWidgetStateFlags A, EWidgetStateFlags B)
{
    return static_cast<EWidgetStateFlags>(static_cast<int>(A) | static_cast<int>(B));
}

inline bool HasFlag(EWidgetStateFlags Flags, EWidgetStateFlags Flag)
{
    return (static_cast<int>(Flags) & static_cast<int>(Flag)) != 0;
}

} // namespace ImWidgetV2
