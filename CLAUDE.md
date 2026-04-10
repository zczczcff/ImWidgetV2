# ImWidgetV2 - UE 风格控件库

## 项目概述

基于 Dear ImGui 的静态编译控件库，风格参考虚幻引擎（UE）Slate 框架。采用保留模式（Retained Mode）架构，封装 ImGui 即时模式行为，形成清晰可维护的子系统结构。

**核心目标**：构建高性能、可扩展的 C++ UI 控件库

## 技术选型

| 组件 | 选择 | 理由 |
|------|------|------|
| 图形 API | OpenGL 3.x / DirectX 11 | 主流渲染后端支持 |
| 窗口库 | GLFW | 跨平台窗口管理 |
| 构建系统 | CMake | 静态编译、跨平台支持 |
| 框架风格 | UE Slate | 事件隧道/冒泡、样式集、测量-排列布局 |

## 架构总览

```mermaid
graph TB
    subgraph 应用层["应用层"]
        App[应用入口]
        Window[窗口管理]
        Viewport[视口管理]
    end

    subgraph 渲染后端["渲染层"]
        OpenGL[OpenGL Backend]
        D3D11[D3D11 Backend]
        Vulkan[Vulkan Backend]
    end

    subgraph 核心子系统["核心层"]
        Event[事件分发]
        Render[绘图系统]
        Style[样式系统]
        Layout[布局系统]
        Animation[动画系统]
        Resource[资源管理]
        Input[输入系统]
        UISnapshot[UI快照]
    end

    subgraph 工具层["工具层"]
        Debug[调试工具]
        Perf[性能分析]
    end

    App --> Window
    App --> Viewport
    Window --> Event
    Viewport --> Render
    Event --> Input
    Render --> Style
    Render --> Resource
    Layout --> Style
    Animation --> Style
```

## 模块索引

| 模块 | 路径 | 职责 |
|------|------|------|
| **事件分发** | [Src/Core/EventSystem/](Src/Core/EventSystem/) | 隧道/冒泡两阶段路由 |
| **绘图系统** | [Src/Core/Rendering/](Src/Core/Rendering/) | ImDrawList API 封装 |
| **样式系统** | [Src/Core/Style/](Src/Core/Style/) | FStyleSet 样式集 |
| **布局系统** | [Src/Core/Layout/](Src/Core/Layout/) | 测量-排列两阶段 |
| **动画系统** | [Src/Core/Animation/](Src/Core/Animation/) | 可动画属性、插值器 |
| **资源管理** | [Src/Core/Resource/](Src/Core/Resource/) | 纹理、字体句柄 |
| **输入系统** | [Src/Core/Input/](Src/Core/Input/) | ImGuiIO 封装 |
| **UI 快照** | [Src/Core/UISnapshot/](Src/Core/UISnapshot/) | UI 截图、Agent 评审 |
| **窗口管理** | [Src/Platform/Window/](Src/Platform/Window/) | SWindow 封装 |
| **视口管理** | [Src/Platform/Viewport/](Src/Platform/Viewport/) | SViewport 管理 |
| **渲染后端** | [Src/Platform/RenderBackend/](Src/Platform/RenderBackend/) | IRenderBackend 接口 |
| **调试工具** | [Src/Tools/Debug/](Src/Tools/Debug/) | Widget Reflector |
| **性能分析** | [Src/Tools/Performance/](Src/Tools/Performance/) | 帧耗时、绘制调用 |

## 开发阶段

### Phase 1: 基础设施（当前阶段）
- [x] 项目初始化
- [ ] CMake 构建配置
- [ ] 渲染后端适配层
- [ ] 窗口与主循环

### Phase 2: 核心框架
- [ ] 事件分发系统
- [ ] 样式系统
- [ ] 布局系统基础容器

### Phase 3: 控件实现
- [ ] SButton、SSlider 等基础控件
- [ ] SVerticalBox、SHorizontalBox
- [ ] 动画系统集成

### Phase 4: 工具与调试
- [ ] Widget Reflector
- [ ] 性能分析面板
- [ ] 样式编辑器

## 开发流程

### TDD 流程（测试驱动开发）

```
功能开发流程：
┌─────────────────────────────────────────────────────────────┐
│  1. 编写测试  →  2. 运行测试（失败）  →  3. 实现功能        │
│         ↓                                      ↓           │
│  5. 提交代码  ←  4. 运行测试（通过）  ←────────┘           │
└─────────────────────────────────────────────────────────────┘
```

**规则**：
- 每完成一个功能，编写对应测试
- 测试通过后，立即进行 `git commit`
- 提交信息使用 [conventional commits](https://www.conventionalcommits.org/) 格式

### 提交规范

| 类型 | 说明 | 示例 |
|------|------|------|
| `feat:` | 新功能 | `feat(layout): add SVerticalBox` |
| `fix:` | 修复 | `fix(event): correct route order` |
| `test:` | 测试 | `test(style): add FStyleSet tests` |
| `docs:` | 文档 | `docs: update CLAUDE.md` |
| `refactor:` | 重构 | `refactor: simplify geometry` |

### 测试规范

| 规范 | 说明 |
|------|------|
| 框架 | Google Test (gtest) |
| 命名 | `TEST(模块名, 测试项)` |
| 断言 | 使用 `EXPECT_*` 而非 `ASSERT_*` |
| 运行 | `ctest --output-on-failure` |

**测试覆盖要求**：
- 核心子系统：事件、布局、样式、动画必须编写测试
- 平台层：渲染后端必须编写测试
- 工具层：按需编写测试

### 构建与测试

```bash
# 配置（Debug）
cmake -B Build -G "Visual Studio 17 2022" -A x64

# 构建
cmake --build Build --config Debug

# 运行测试
ctest -C Debug --output-on-failure

# 运行特定测试
./Build/bin/ImWidgetV2Tests.exe --gtest_filter=EventTest.*
```

## 全局规范

### 命名约定
- 类型：`F` 前缀（e.g., `FEvent`, `FStyleSet`）
- 接口：`I` 前缀（e.g., `IRenderBackend`）
- 控件：`S` 前缀（e.g., `SButton`, `SWindow`）
- 变量：驼峰命名

### 代码风格
- 头文件：`#pragma once`
- 命名空间：`ImWidgetV2`
- 成员变量：`m_` 前缀

### 依赖管理
- Dear ImGui: submodule 或 fetchcontent
- GLFW: submodule 或 fetchcontent
- 静态编译：无运行时依赖
