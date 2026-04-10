// ImWidgetV2.h - 主头文件
#pragma once

#include "Types.h"
#include "Config.h"

// Core
#include "Core/EventSystem/Event.h"
#include "Core/EventSystem/EventDispatcher.h"
#include "Core/EventSystem/Delegate.h"
#include "Core/Rendering/Render.h"
#include "Core/Style/Style.h"
#include "Core/Layout/Layout.h"
#include "Core/Animation/Animation.h"
#include "Core/Resource/ResourceManager.h"
#include "Core/Input/InputManager.h"
#include "Core/UISnapshot/FUISnapshotManager.h"

// Platform
#include "Platform/Window/Window.h"
#include "Platform/Viewport/Viewport.h"
#include "Platform/RenderBackend/RenderBackend.h"

// Tools
#include "Tools/Debug/WidgetReflector.h"
#include "Tools/Performance/PerformanceProfiler.h"

// 版本信息
#define IMWIDGETV2_VERSION_MAJOR 0
#define IMWIDGETV2_VERSION_MINOR 1
#define IMWIDGETV2_VERSION_PATCH 0
