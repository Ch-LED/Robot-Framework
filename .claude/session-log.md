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

## 2026-08-17 Session 1（续）— Phase 2 完成
- 完成内容:
  - 第2课四提交：module_t 结构体 + heartbeat 模块 → hello 模块 → 抽取 module_registry + 分层目录（app/core/utils/config）+ 错误处理。
  - 分层 include 用层级前缀（#include "utils/log.h"），src/ 加入 include path（CMake + .vcxproj 四处配置）。
  - 模块模板 template_module.c/h（参考，不编译）；作业 hw2/hw2_answer（homework_module + 注册表数组）。
  - CMake 目标随课改名：lesson1_base→lesson2_base、hw1→hw2；删除旧作业文件。
  - 双通道编译验证通过。
- 决策记录:
  - 目标"当前课"约定：lessonN_base/hwN 随课推进改名，旧课靠 git 历史回溯。
  - 分层 include 用层级前缀而非相对路径。
  - 作业结构：homework_module.c（补 update）+ homework_2.c（补注册表行 + 补 init/update 遍历循环），复用框架 heartbeat 作基座；TODO 只标目标不亮答案。
  - init 不自打日志，由 module_init_all 统一打 "init ok: %s"。
- 下一步: Phase 3 —— 第3课 命令解析与事件总线（command / event + hw3）。

## 2026-08-17 Session 1（续）— Phase 3 完成
- 完成内容:
  - 第3课五提交：命令解析 → switch 事件总线 → system ping → 函数指针订阅/发布事件总线（单例 event_bus_t + event_subscribe）→ 作业。
  - event_t 用 char data[64] 拷贝（避免输入缓冲悬空指针）。
  - 作业 hw3/hw3_answer（自包含，无队列同步简化版，3 处 TODO 三步法）。
  - 双通道编译验证通过。
- 遇到的问题:
  - VS 原生工程 SDLCheck(/sdl) 把 strncpy 报 C4996，已加 _CRT_SECURE_NO_WARNINGS 到 CMake + .vcxproj 四处。
  - fgets 阻塞导致 tick 不再连续（教案简化设计，已确认接受）。
- 决策记录:
  - event_t 数据用固定数组拷贝而非指针，避免悬空。
  - 事件总线最终用函数指针订阅/发布（单例），不再硬编码 switch；教案先教 switch 再教函数指针，后续开发统一函数指针版。
  - 作业自包含（同步简化版），输出用 log_info、枚举加 HW_ 前缀避冲突。
- 下一步: Phase 4 —— 第4课 事件驱动底盘与云台状态机（chassis / gimbal 状态机 + hw4）。

## 2026-08-17 Session 1（续）— Phase 4 完成
- 完成内容:
  - 第4课四提交：底盘模块（EVENT_CHASSIS_SET_TWIST + vx/vy/wz + 订阅）→ 云台四态状态机 → app/hw/config 分层（chassis_hw/gimbal_hw + chassis_config/gimbal_config）。
  - event_t 加 float 字段 vx/vy/wz（固定字段，不用 union）。
  - 作业 hw4/hw4_answer（补全 GIMBAL_LOST 分支）。
  - 双通道编译验证通过。
- 决策记录:
  - 事件分发用函数指针订阅/发布（承接第三课），底盘/云台在 init 里 event_subscribe，不碰 event.c。
  - 分层：app 管业务（状态机/订阅）、hw 管硬件（模拟电机）、config 管参数（MAX_SPEED 钳制）。
  - 作业循环用 while(1)+sleep（非 EOF break），保证 update 发布的 RETURN_DONE 能被下一轮 event_process 处理。
- 下一步: Phase 5 —— 第5课 炮塔状态机与新增模块实战（shooter 状态机 + 模块模板 + hw5）。

## 2026-08-17 Session 1（续）— Phase 5 完成
- 完成内容:
  - 第5课四提交：炮塔冷却状态机（IDLE/COOLING + cooldown_remaining 周期计数）→ 堵转保护（JAM_PROTECT + jam/clear）→ 模块模板更新 + LED 演示模块。
  - event_t 新增 EVENT_SHOOTER_FIRE/JAM/CLEAR + EVENT_CHASSIS_STOP。
  - 作业 hw5/hw5_answer（堵转保护自动恢复）。
  - 双通道编译验证通过。
- 决策记录:
  - 炮塔是事件+时间混合状态机：冷却用主循环周期计数（非 sleep）。
  - 模板更新支持可选事件订阅（event_subscribe）。
  - LED 演示模块展示一对多广播（chassis set 同时触发 chassis_hw + led_indicator）。
- 下一步: Phase 6 —— 第6课 调试与综合实战（estop 整车急停 + 调试 + hw6）。

## 2026-08-17 Session 1（续）— Phase 6 完成（全部六课完成）
- 完成内容:
  - 第6课四提交：整车急停（EVENT_ESTOP + estop 命令 + 底盘/云台/炮塔各自响应）→ 植入调试 bug → 修复 + 速查卡 → 作业 hw6。
  - 新增 docs/框架速查卡.md（目录结构/常见操作/事件/命令/调试三步法）。
  - 作业 hw6/hw6_answer（底盘限速）。
  - 双通道编译验证通过。
- 决策记录:
  - estop 是"一对多广播"的最终演示：一个事件触发三个模块独立处理。
  - 调试 bug 用 git 提交（debug 提交 + fix 提交）作为教学素材。
  - 作业循环：无延迟事件的用 break-on-EOF，有延迟事件的用 while(1)+sleep。
- 项目状态: 六课框架 + 作业全部交付完成。
