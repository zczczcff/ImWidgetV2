# 测试模块 (Tests)

> 🔗 导航：[根目录](../../CLAUDE.md)

使用 Google Test (gtest) 作为单元测试框架。

## 测试模块结构

```
Tests/
├── Core/
│   ├── EventSystem/    # 事件系统测试
│   ├── Layout/         # 布局系统测试
│   └── Style/          # 样式系统测试
└── CLAUDE.md           # 本文件
```

## 运行测试

```bash
# 在 Build 目录中
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Debug
ctest -C Debug --output-on-failure

# 或直接运行测试
./bin/ImWidgetV2Tests.exe
```

## 测试规范

| 规范 | 说明 |
|------|------|
| 命名 | `TEST(模块名, 测试项)` |
| 断言 | 使用 `EXPECT_*` 而非 `ASSERT_*`（允许继续执行） |
| 覆盖 | 每个子系统至少包含基础功能测试 |

## CI/CD

测试在每次 `git push` 时自动运行，详见项目 CI 配置。
