# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

# Robot Framework — 项目入口

## 项目概述
一个"文档先行"的**教学框架 + 六次培训课程**项目：为刚接触 C 语言的队员提供一套最小嵌入式软件框架（模块化 + 事件驱动），让他们能看懂架构、改参数、按模板新增模块。教学对象是即将参与全向轮小车（带云台 + 炮塔）开发的新队员。**无硬件**，全程通过 Windows 控制台 stdout 可视化。

## 关键技术决定（不可违反）
- **语言**：C 风格代码（按 C11 书写）。不强制编译器 C11，后续授课可引入 C++ 特性。代码/变量/注释全英文，文档中文。
- **构建**：**CMake 与 VS2026 原生工程并存**。CMake 作跨 IDE 兜底（供不用 VS 的同学用 VSCode/其他 IDE），每课一个独立编译目标。
- **平台**：Windows 控制台程序（Console），VS2026 工具链。
- **依赖**：仅 C 标准库。不引入 FreeRTOS / CAN / 第三方库。
- **Git**：以教案的 19 提交为教学主线，但基础设施阶段可多提交；提交小而聚焦，重要提交打 tag。

## 构建 / 运行命令

> `cmake` 与 `msbuild` 不在 PATH，需用 VS2026 绝对路径（先设变量）：

```bash
CMAKE="C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
MSBUILD="C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe"
```

- **CMake**（跨 IDE 兜底，多目标）：
  ```bash
  "$CMAKE" -S . -B build
  "$CMAKE" --build build --config Release --target lesson3_base   # 或 hw3 / hw3_answer
  # 产物 build/Release/<target>.exe
  ```
- **VS 原生工程**（仅构建 lesson1_base）：
  ```bash
  "$MSBUILD" "Robot Framework.slnx" -p:Configuration=Release -p:Platform=x64 -m
  # 产物 x64/Release/Robot Framework.exe
  ```
- 目标约定：`lessonN_base`（课堂框架）、`hwN`（作业 TODO 版）、`hwN_answer`（答案）。**作业目标仅存在于 CMake**——VS 原生工程是单 exe，容纳不下多个 `main()`。
- 经典 C 字符串函数（`strncpy`/`sscanf` 等）在 MSVC 下会触发 C4996，已统一加 `_CRT_SECURE_NO_WARNINGS`（CMakeLists + .vcxproj 四处），**不要移除**。
- 新增 `.c/.h` 时：框架文件同步 `CMakeLists.txt` + `.vcxproj` + `.vcxproj.filters`；作业文件只进 `CMakeLists.txt`。
- 停止：主循环（Phase 1 起）为 `while(1)`，`Ctrl+C` 退出。
- 无自动化测试；通过控制台输入命令观察日志验证（如 `chassis set 0.5 0 0`、`gimbal lost`、`shooter fire`、`estop`）。

## 架构大图

分层（自上而下依赖，禁止反向调用）：
```
app/      应用层模块（唯一注册进注册表的层）
hw/       硬件抽象层（模拟接口，如 chassis_hw_set_twist）
service/  跨模块服务（前五课不出现，预留）
config/   配置（全局 g_config + 各模块 *_config.h）
utils/    工具（log.h/c）
core/     框架核心（module.h / module_registry / command / event）
```

主循环（非阻塞）：
```
init all modules → while(1) {
    command_poll()      // 读命令、解析、发布事件
    event_process()     // 分发事件给订阅模块
    module_update_all() // 遍历调用各模块 update
    periodic delay      // 教学用 sleep 模拟周期
}
```

核心机制：
- **模块注册表**：`module_t { name, init, update }`；新增模块 = 写 init/update + 数组加一行。
- **事件总线**：模块间唯一通信枢纽；命令解析只发布事件，不直接调业务模块。分发用**函数指针订阅/发布**（`event_subscribe`/`event_publish`，单例 `event_bus_t`），不硬编码 switch。
- **状态机**：app 层模块内部用 `static` 状态；基于时间的状态用周期计数递减，禁止 sleep。
  - 云台四态 `GIMBAL_IDLE/TRACKING/LOST/RETURNING`；炮塔三态 `SHOOTER_IDLE/COOLING/JAM_PROTECT`。

## 文档索引
- [.claude/coding-standards.md](.claude/coding-standards.md) — 代码规范（命名/接口/状态机/事件/封装）
- [.claude/project-plan.md](.claude/project-plan.md) — 项目计划（Phase 0–6 阶段总控）
- [.claude/session-log.md](.claude/session-log.md) — 会话日志
- `docs/` — 策划案（总纲）+ 六课教案（第一～第六节课，逐提交细节以此为准）

## 当前阶段
**Phase 4：第 4 课 — 事件驱动底盘与云台状态机**（chassis / gimbal 状态机 + hw4）。

## 关键约定（速览）
- C 风格（按 C11 书写），全英文标识符；`g_` 前缀全局变量，`EVENT_*` 事件，`<MODULE>_*` 状态。
- 只有 app 层模块注册；模块私有状态 `static`，其他模块不得直改。
- `init` 返回非 0 → 打印错误并停机（不带病运行）。
- 状态机禁止 `sleep`，用周期计数。
