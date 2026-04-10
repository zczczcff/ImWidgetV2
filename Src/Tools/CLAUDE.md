# 工具层 (Tools)

> 🔗 导航：[根目录](../../CLAUDE.md)

调试与性能分析工具模块。

## 模块列表

| 模块 | 路径 | 描述 |
|------|------|------|
| **Debug** | [Debug/](Debug/CLAUDE.md) | Widget Reflector、样式编辑器 |
| **Performance** | [Performance/](Performance/CLAUDE.md) | 性能面板、ImGui 度量 |

## 工具定位

```
┌─────────────────────────────────────────┐
│           ImWidgetV2 Application          │
├─────────────────────────────────────────┤
│              业务代码                     │
├─────────────────────────────────────────┤
│    ┌───────────────┬───────────────┐   │
│    │  Debug Tools  │ Perf Tools    │   │
│    └───────────────┴───────────────┘   │
├─────────────────────────────────────────┤
│              核心框架                      │
└─────────────────────────────────────────┘
```

## 启用方式

```cpp
// 应用初始化时配置
FAppConfig Config;
Config.bEnableDebugTools = true;   // 开发模式启用
Config.bEnablePerformanceProfiler = true;
```
