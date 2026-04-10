// ImWidgetV2.h - 主头文件
#pragma once

#include "Types.h"
#include "Config.h"

// Core - EventSystem
#include "Core/EventSystem/Event.h"
#include "Core/EventSystem/EventDispatcher.h"
#include "Core/EventSystem/Delegate.h"

// Core - Style
#include "Core/Style/Style.h"
#include "Core/Style/FStyleSet.h"
#include "Core/Style/FSlateBrush.h"
#include "Core/Style/FSlateColor.h"
#include "Core/Style/FSlateFontInfo.h"
#include "Core/Style/EWidgetState.h"

// Core - Layout
#include "Core/Layout/Layout.h"
#include "Core/Layout/FGeometry.h"
#include "Core/Layout/FArrangedWidget.h"
#include "Core/Layout/SWidget.h"
#include "Core/Layout/SVerticalBox.h"
#include "Core/Layout/SHorizontalBox.h"
#include "Core/Layout/SCanvas.h"

// Core - UISnapshot
#include "Core/UISnapshot/FUISnapshotManager.h"
#include "Core/UISnapshot/FImage.h"
#include "Core/UISnapshot/FSnapshotSettings.h"
#include "Core/UISnapshot/EImageFormat.h"

// 版本信息
#define IMWIDGETV2_VERSION_MAJOR 0
#define IMWIDGETV2_VERSION_MINOR 1
#define IMWIDGETV2_VERSION_PATCH 0
