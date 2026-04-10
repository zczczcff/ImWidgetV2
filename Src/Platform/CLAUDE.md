# 平台层 (Platform)

> 🔗 导航：[根目录](../../CLAUDE.md)

平台抽象层，处理窗口、视口和图形 API 后端。

## 模块列表

| 模块 | 路径 | 描述 |
|------|------|------|
| **Window** | [Window/](Window/CLAUDE.md) | SWindow 窗口控件 |
| **Viewport** | [Viewport/](Viewport/CLAUDE.md) | SViewport 3D 视口 |
| **RenderBackend** | [RenderBackend/](RenderBackend/CLAUDE.md) | IRenderBackend 接口 |

## 平台抽象设计

```mermaid
graph TB
    subgraph 应用层
        App[应用入口]
    end

    subgraph 平台层
        Window[Window] --> RenderBackend[RenderBackend]
        Viewport[Viewport] --> RenderBackend
    end

    subgraph 图形API
        OpenGL[OpenGL 3.x]
        D3D11[DirectX 11]
        Vulkan[Vulkan]
    end

    RenderBackend --> OpenGL
    RenderBackend --> D3D11
    RenderBackend --> Vulkan
```

## 设计原则

1. **接口与实现分离**：定义 `IRenderBackend` 接口，具体实现解耦
2. **窗口与渲染解耦**：窗口管理不依赖具体图形 API
3. **跨平台支持**：抽象层隐藏平台差异
