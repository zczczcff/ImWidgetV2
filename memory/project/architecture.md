---
name: project_architecture
description: ImWidgetV2 项目架构设计
type: project
---

# ImWidgetV2 项目架构

## 项目目标
基于 Dear ImGui 构建 UE Slate 风格的控件库，采用保留模式架构。

## 核心子系统
1. **事件分发** - 隧道/冒泡两阶段路由
2. **绘图系统** - ImDrawList API 封装
3. **样式系统** - FStyleSet 样式集
4. **布局系统** - 测量-排列两阶段
5. **动画系统** - 可动画属性
6. **资源管理** - 纹理/字体句柄
7. **输入系统** - ImGuiIO 封装

## 平台层
- 窗口管理 (SWindow)
- 视口管理 (SViewport)
- 渲染后端 (IRenderBackend)

## 开发阶段
- Phase 1: 基础设施（当前）
- Phase 2: 核心框架
- Phase 3: 控件实现
- Phase 4: 工具与调试
