// Config.h - 配置文件
#pragma once

#include "Types.h"

namespace ImWidgetV2
{

// ============================================================================
// 编译配置
// ============================================================================
#ifdef _MSC_VER
    #define IMWIDGETV2_PLATFORM_WINDOWS
#elif defined(__linux__)
    #define IMWIDGETV2_PLATFORM_LINUX
#elif defined(__APPLE__)
    #define IMWIDGETV2_PLATFORM_MACOS
#endif

// ============================================================================
// 调试配置
// ============================================================================
#ifdef _DEBUG
    #define IMWIDGETV2_DEBUG 1
#else
    #define IMWIDGETV2_DEBUG 0
#endif

// ============================================================================
// 应用配置
// ============================================================================
struct FAppConfig
{
    // 窗口配置
    FString WindowTitle = "ImWidgetV2";
    int32 WindowWidth = 1280;
    int32 WindowHeight = 720;
    bool bWindowResizable = true;
    bool bWindowDecorated = true;

    // 调试工具
    bool bEnableDebugTools = IMWIDGETV2_DEBUG;
    bool bEnablePerformanceProfiler = IMWIDGETV2_DEBUG;
    bool bEnableWidgetReflector = false;

    // 渲染配置
    bool bVSync = true;
    int32 MSAA = 4;

    // 样式配置
    FString DefaultStyleSet = "Default";

    // 资源路径
    FString ResourcePath = "./Resources";
};

// ============================================================================
// 日志配置
// ============================================================================
enum class ELogLevel
{
    Verbose,
    Info,
    Warning,
    Error,
    Fatal
};

#define IMWIDGETV2_LOG(Level, Format, ...) \
    ImWidgetV2::FLog::Get().Log(ELogLevel::Level, Format, ##__VA_ARGS__)

// ============================================================================
// 断言配置
// ============================================================================
#ifdef IMWIDGETV2_DEBUG
    #define IMWIDGETV2_CHECK(expr) \
        do { if (!(expr)) { IMWIDGETV2_LOG(Fatal, "Check failed: %s", #expr); } } while(0)
#else
    #define IMWIDGETV2_CHECK(expr) ((void)0)
#endif

} // namespace ImWidgetV2
