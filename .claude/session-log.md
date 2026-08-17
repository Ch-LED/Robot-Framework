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

## 2026-08-17 Session 1（续）— Phase 0 完成
- 完成内容:
  - git init（分支 main，身份 Ch-LED）+ .gitignore（排除 build/、x64/、.vs/、.obsidian/、*.user）。
  - 分层目录 src/{app,hw,service,config,utils,core}（.gitkeep 占位）。
  - src/main.c 最小骨架；CMakeLists.txt（单目标 robot_framework）；.vcxproj/.filters 指向 ../src/main.c。
  - 双通道编译验证通过：CMake → build/Release/robot_framework.exe；MSBuild → x64/Release/Robot Framework.exe，均输出 "Robot Framework skeleton booting..."。
  - 初始提交 3d5bff7 + tag v0.0-skeleton。
- 遇到的问题: cmake / msbuild 不在 PATH，需用 VS 绝对路径（已写入 CLAUDE.md 构建命令）。
- 决策记录:
  - 不强制编译器 C11，按 C11 风格书写，后续可引入 C++ 特性。
  - CMake 定位为跨 IDE 兜底。
- 下一步: Phase 1 —— 第1课 从零到"会跑会改"（日志 / 配置 / 主循环 + hw1）。

## 2026-08-17 Session 1（续）— Phase 1 完成
- 完成内容:
  - 第1课四提交：日志模块（log_info/log_error + [INFO]/[ERROR] 前缀）→ 非阻塞主循环（while(1)+tick+sleep_ms）→ 配置模块（robot_config_t + g_config）。
  - 作业 hw1（TODO 版）/ hw1_answer（答案版），自包含于 src/homework/。
  - CMake 三目标（lesson1_base / hw1 / hw1_answer）；.vcxproj 只构建 lesson1_base。
  - 双通道编译验证通过（CMake + MSBuild）。
- 遇到的问题: VS 原生工程是单 exe，无法容纳多个 main()，故作业目标仅放 CMake。
- 决策记录:
  - 作业组织：自包含作业文件（homework_1.c 自带 main + 配置，学生只改一个文件，框架 main.c/config.c 不动）。
  - 提交信息用中文（匹配教案 git log 展示），type 前缀（feat/init）。
- 下一步: Phase 2 —— 第2课 模块注册表与框架骨架（module_t / 注册表 / 分层目录 + hw2）。
