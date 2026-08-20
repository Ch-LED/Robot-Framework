# C++ 进阶版 — 同一框架的现代 C++ 实现

这是 Robot Framework 的 **C++ 进阶版**（`cpp-advanced` 分支）：用现代 C++ 重新实现 C 版框架，展示 C++ 在模块化、类型安全、资源管理和依赖管理上的优势。

> 这是**选学内容**，不替代主线 C 版教学。主线课堂仅在第 6 课末尾做 10–15 分钟展示。

## 与 C 版的关系

| 分支 | 内容 | 定位 |
|------|------|------|
| `main` | C 版六课框架 | 教学主线，保持不动 |
| `cpp-advanced`（本分支） | C++ 版 | 从 C 版第 6 课结束点拉出，逐步 C++ 化，不设作业 |

## 前置要求

- 熟悉 C 版框架（模块注册表、事件总线、状态机）。
- 了解基本 C++ 语法：类、继承、虚函数、模板（可边看边查）。

## 构建运行

- **CMake**：`cmake -S . -B build && cmake --build build --config Release --target cpp_advanced`
- **VS 原生工程**：打开 `Robot Framework.slnx`，选 `Release | x64` 编译
- 运行后输入命令（同 C 版）：`chassis set 0.5 0 0`、`gimbal found/lost`、`shooter fire/jam/clear`、`estop`、`system ping`

## 学习路径（8 步，每步一个提交）

用 `git log --oneline` 看提交，`git checkout <sha>` 逐步对照 C 版理解。

| 步骤 | 主题 | 关键文件 |
|------|------|---------|
| 1 | OOP 入门与模块自动注册 | `core/module.h`、`core/module_registry.cpp`、`app/chassis_module.cpp` |
| 2 | 继承事件 + 模板订阅 | `core/event.h`、`core/event_bus.h` |
| 3 | 状态类多态（云台） | `app/gimbal_states.h/cpp` |
| 4 | 状态类多态（炮塔） | `app/shooter_states.h/cpp` |
| 5 | RAII 计时日志 | `utils/scoped_timer.h` |
| 6 | `std::optional` 与 `std::string_view` | `core/command.cpp` |
| 7 | `std::chrono` 计时 | `app/shooter_states.cpp` |
| 8 | DI 容器 | `core/di_container.h`、`utils/logger.h`、`app/hello_module.cpp` |

## 核心改进一览

1. **模块自动注册**：定义全局对象即注册，构造函数副作用替代手动数组。
2. **类型安全事件**：事件是具体类（继承 `Event` 基类），订阅者收到强类型引用，无枚举、无 union、无 switch 分发。
3. **状态类多态**：每个状态一个类，自管理数据（如冷却计时在冷却状态内，离开即自动清理）。
4. **RAII 计时日志**：`ScopedTimer` 析构自动打印耗时，模块业务代码零日志代码。

## FAQ

**为什么状态机不用 CRTP？**
各状态的数据结构不同（冷却状态有时长、空闲状态无），CRTP 无法有效消除重复，只会增加语法复杂度。普通虚函数多态更简单直接。（CRTP 在插件系统等需要统一管理通用容器和流程的场景下更有用。）

**为什么事件不用 `std::variant`？**
`std::variant` 要枚举所有事件类型，加事件就得改定义。继承事件基类后，新事件 = 新类，符合开闭原则，且订阅者通过模板拿到强类型引用。

**为什么模块不动态创建、不用工厂模式？**
模块是全局单例（生命周期 = 程序生命周期），静态全局对象即可，无需动态创建。工厂模式适合"运行时决定创建哪种"，这里不需要。

**为什么不用异常处理错误？**
嵌入式环境常禁用异常（`-fno-exceptions`）且异常有运行时开销。沿用 C 版的返回值（`init` 返回 `int`）+ 日志，更可控。

**为什么用 `std::shared_ptr` 而不是裸指针？**
自动管理生命周期，避免悬空指针和内存泄漏。DI 容器里的服务用 `shared_ptr` 管理。

**C++ 特性这么多，哪些在嵌入式里要慎用？**
异常、RTTI（本框架演示用了 `typeid`，但真实嵌入式可能 `-fno-rtti`）、动态内存分配（实时系统要谨慎）、虚函数（有 vtable 开销但可接受）、STL 容器（注意内存分配）。本框架是教学演示，较宽松；真实嵌入式要逐项评估。

## 推荐阅读

- **C++ Primer**（第 7 章类、第 15 章 OOP、第 16 章模板）
- **cppreference.com**：`std::optional`、`std::string_view`、`std::chrono`、`std::shared_ptr`、`std::unique_ptr`
- **Effective Modern C++**（Item 18 智能指针、Item 21/22 `make_unique`/`make_shared`）
