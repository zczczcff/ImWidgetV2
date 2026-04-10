// Event.cpp - 事件实现
#include "Event.h"

namespace ImWidgetV2
{

// ============================================================================
// 事件类型查询实现
// ============================================================================
template<>
bool FInputEvent::Is<FPointerEvent>() const
{
    return dynamic_cast<const FPointerEvent*>(this) != nullptr;
}

template<>
bool FInputEvent::Is<FKeyEvent>() const
{
    return dynamic_cast<const FKeyEvent*>(this) != nullptr;
}

} // namespace ImWidgetV2
