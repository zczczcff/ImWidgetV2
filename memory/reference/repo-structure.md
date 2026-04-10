---
name: reference_repo_structure
description: 项目目录结构参考
type: reference
---

# ImWidgetV2 目录结构

```
ImWidgetV2/
├── CLAUDE.md              # 根级文档
├── CMakeLists.txt         # 构建配置
├── MEMORY.md              # 记忆索引
├── .gitignore
│
├── Include/ImWidgetV2/     # 公共头文件
│   ├── ImWidgetV2.h
│   ├── Types.h
│   └── Config.h
│
├── Src/
│   ├── Core/              # 核心子系统
│   │   ├── EventSystem/
│   │   ├── Rendering/
│   │   ├── Style/
│   │   ├── Layout/
│   │   ├── Animation/
│   │   ├── Resource/
│   │   └── Input/
│   │
│   ├── Platform/          # 平台抽象层
│   │   ├── Window/
│   │   ├── Viewport/
│   │   └── RenderBackend/
│   │
│   └── Tools/             # 调试工具
│       ├── Debug/
│       └── Performance/
│
├── Examples/Demo/          # 示例程序
│   └── main.cpp
│
├── ThirdParty/            # 第三方库
│   ├── imgui/
│   └── glfw/
│
└── Build/                  # 构建输出
```
