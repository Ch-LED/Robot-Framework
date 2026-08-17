# 项目计划 — Robot Framework

## 总览
- 目标：交付"最小嵌入式软件框架 + 六次教学课程"，供刚接触 C 语言的队员学习模块化 + 事件驱动架构。
- 教学对象：即将参与全向轮小车（带云台 + 炮塔）开发的新队员。
- 技术决定（已拍板）：
  - 构建系统：**CMake 与 VS2026 原生工程并存**。
  - 语言标准：**C 风格（按 C11 书写）**，不强制编译器 C11，后续可引入 C++ 特性。
  - 运行形态：Windows 控制台程序，无硬件，全程 stdout 可视化。
  - 依赖：仅 C 标准库，不引入 FreeRTOS / CAN / C++ 特性。

## Git 提交策略
- 教案的 19 提交是教学主线（每课对应一段 commit 区间），但**不追求不多不少**。
- 搭建基础设施（Phase 0）时可多提交几次。
- 提交内容明确、易读、小而聚焦（一次提交做一件事）。
- 重要提交打 tag，方便课堂回放。

## 阶段划分

### Phase 0: 文档体系 + 工程骨架  ✅ 完成（2026-08-17）
- 目标：建立可编译、可运行、可加模块的空框架 + 双构建体系 + git。
- 输入：docs/ 策划案 + 六课教案。
- 输出：CMakeLists.txt（多目标）、VS 工程、目录分层（app/hw/config/utils/core）、空主循环、git 仓库初始化。
- 完成标准：CMake 与 VS 均能编译运行，打印 `[INFO]` 日志。

### Phase 1: 第 1 课 — 从零到"会跑会改"  ✅ 完成（2026-08-17）
- 对应教案 commit 1–4；覆盖：工程骨架 / 日志 / 配置 / 主循环。
- 产出：log、config（robot_name / tick_interval_ms）、主循环、hw1。
- 完成标准：改 robot_name / tick_interval_ms 能观察到变化。

### Phase 2: 第 2 课 — 模块注册表与框架骨架  ✅ 完成（2026-08-17）
- commit 5–7；覆盖：module_t、注册表、错误处理、分层目录。
- 产出：module_registry、heartbeat / hello 模块、hw2。
- 完成标准：新增模块 = 写 init/update + 注册表加一行。

### Phase 3: 第 3 课 — 命令解析与事件总线  ✅ 完成（2026-08-17）
- commit 8–10；覆盖：command 解析、event 队列、发布-订阅。
- 产出：command、event、EVENT_LOG_MESSAGE / EVENT_SYSTEM_PING、hw3。
- 完成标准：`system ping` → 日志打印 `pong`。

### Phase 4: 第 4 课 — 事件驱动底盘与云台状态机  ✅ 完成（2026-08-17）
- commit 11–13；覆盖：速度向量、云台四态状态机、app/hw/config 分工。
- 产出：chassis、gimbal、chassis_hw / gimbal_hw、hw4。
- 完成标准：`gimbal found/lost` 走完 IDLE→TRACKING→LOST→RETURNING→IDLE。

### Phase 5: 第 5 课 — 炮塔状态机与新增模块实战  ✅ 完成（2026-08-17）
- commit 14–16；覆盖：时间驱动状态、堵转保护、模块模板。
- 产出：shooter、template_module、hw5。
- 完成标准：`shooter fire/jam/clear` 正确转移，冷却不 sleep。

### Phase 6: 第 6 课 — 调试与综合实战  ✅ 完成（2026-08-17）
- commit 17–19；覆盖：调试方法论、整车急停、数据流图。
- 产出：EVENT_ESTOP、estop 命令、hw6、（可选）DirectX 可视化。
- 完成标准：一条 `estop` 让底盘归零、云台回中、炮塔清冷却回 IDLE。

## 依赖关系
- Phase 严格顺序推进；每 Phase 达到完成标准 + 教案提交落地后进入下一 Phase。
- 细节以 docs/ 对应教案为准，本文档只做阶段总控。
