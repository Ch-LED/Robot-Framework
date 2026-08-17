# 会话日志 — Robot Framework

## 2026-08-17 Session 1
- 阶段: Phase 0（文档体系）
- 完成内容: 通读 docs/ 七份文档并确认需求；建立 .claude/ 文档体系（coding-standards / project-plan / session-log）+ 根 CLAUDE.md。
- 决策记录:
  - 构建系统：CMake 与 VS2026 原生工程并存（CMake 作跨 IDE 兜底，供不用 VS 的同学）。
  - 语言标准：C 风格代码（按 C11 书写），不强制编译器 C11，后续可引入 C++ 特性。
  - Git 策略：以教案 19 提交为教学主线，但不求不多不少；基础设施阶段可多提交；提交小而聚焦，重要提交打 tag。
  - 文档入口：根 CLAUDE.md 作为唯一入口，.claude/ 放三份支撑文档。
- 下一步: Phase 0 工程骨架 —— git init + 目录分层 + CMakeLists.txt + VS 工程 + 空主循环。
