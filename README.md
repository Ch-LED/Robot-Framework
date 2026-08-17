# Robot Framework — 嵌入式软件框架教学课件

一套给「刚接触 C 语言」队员的嵌入式软件框架课件：六节课，从空工程搭出一个**模块化 + 事件驱动**的小车框架（底盘 + 云台 + 炮塔）。**没有硬件**，全程在 Windows 控制台里跑、看日志输出。

## 你会学到

- 模块注册表（`module_t` + 函数指针）
- 事件总线（发布 / 订阅）
- 状态机（云台四态、炮塔三态）
- 分层架构（app / hw / config / core / utils）
- 调试方法（现象 → 日志 → 代码）

## 环境准备

1. 安装 **Visual Studio 2026**，勾选「使用 C++ 的桌面开发」工作负载
2. 安装 **git**

## 快速开始

```bash
git clone <仓库地址>
```

**方式 A：用 CMake（推荐，跨 IDE）**

1. VS 里「打开文件夹」，选这个仓库目录
2. 等 CMake 自动配置完成
3. 顶部选目标 `lesson6_base`，点编译、运行

**方式 B：用 VS 原生工程**

1. 直接打开 `Robot Framework.slnx`
2. 选 `Release | x64`，编译、运行

> 程序是 `while(1)` 死循环，启动后输入命令交互，`Ctrl+C` 退出。

## 跑起来玩一下

| 命令 | 效果 |
|------|------|
| `chassis set 0.5 0 0` | 底盘前进（vx / vy / wz 速度向量） |
| `gimbal found` / `gimbal lost` | 云台跟踪 / 丢失回中 |
| `shooter fire` / `jam` / `clear` | 炮塔发射 / 堵转 / 解除 |
| `estop` | 整车急停（底盘停 + 云台回中 + 炮塔待机） |
| `log hello` / `system ping` | 打印日志 / 打印 `pong` |

## 六节课

| 课 | 主题 |
|----|------|
| 1 | 从零到「会跑会改」：日志、配置、主循环 |
| 2 | 模块注册表与框架骨架 |
| 3 | 命令解析与事件总线（switch → 函数指针订阅/发布） |
| 4 | 事件驱动底盘与云台状态机 |
| 5 | 炮塔状态机与新增模块实战 |
| 6 | 调试与综合实战（整车急停） |

框架是**一课一课长出来的**：每课对应一段 git 提交。用下面命令看演进、切到某一课：

```bash
git log --oneline          # 看每课的提交
git checkout <提交号>       # 切到那一课的状态
```

## 作业怎么做

作业在 `src/homework/`，每个作业两个文件：

- `homework_N.c` —— **TODO 版**，要填的位置标了 `// TODO`
- `homework_N_answer.c` —— **答案版**，卡住时对照

做法：

1. 编译目标选 `hwN`（TODO 版），运行看看「现在的样子」
2. 打开 `homework_N.c`，找到 `// TODO` 补代码
3. 重新编译运行，验证效果
4. 对照 `hwN_answer`（答案）

## 目录结构

```
src/
├── app/      # 应用模块（被注册表调度）：chassis / gimbal / shooter / ...
├── hw/       # 硬件抽象（模拟电机）
├── config/   # 配置参数
├── core/     # 框架核心：module_registry / command / event
├── utils/    # 工具：log
└── main.c    # 主循环
docs/         # 六课教案 + 策划案 + 框架速查卡
```

## 想去哪改什么

| 想做什么 | 去哪 |
|---------|------|
| 加模块 | 复制 `app/template_module.c/h`，改名字，`core/module_registry.c` 数组加一行 |
| 加命令 | `core/command.c` 的 `command_poll` 加字符串匹配，发布事件 |
| 加事件 | `core/event.h` 枚举加一个，模块里 `event_subscribe` 订阅 |
| 改参数 | `config/` 下对应 `*_config.h` |

详见 `docs/框架速查卡.md`。
