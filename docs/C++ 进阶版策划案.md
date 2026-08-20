## 1. 定位与目标

C++ 进阶版是主线 C 版框架的平行分支，面向少数愿意深入的同学。它不替代 C 版教学，也不要求主线学生掌握。其核心目标是：**用 C++ 语言重新实现同一套框架，展示现代 C++ 在模块化、类型安全、资源管理和依赖管理上的优势。**

该分支与主线课程的关系：

- `main` 分支保持 C 版六课历史完全不动。
- `cpp-advanced` 分支从 C 版第 6 课结束点拉出，逐步 C++ 化。
- 主线课堂仅在第 6 课末尾进行 10-15 分钟的展示性演示。
- 该分支不设作业，学习完全靠自觉，可后续线下一对一交流。

---

## 2. 仓库与分支策略

### 2.1 分支创建

```bash
git checkout -b cpp-advanced <C版第6课结束提交SHA>
```

### 2.2 提交原则

- 每个 C++ 特性一个提交，提交信息清晰描述改造内容。
- 每个提交可编译运行。
- 学生可 `git log --oneline` 按提交学习，也可 `git checkout <sha>` 逐步对照 C 版理解。
- `main` 分支保持纯净，不合并 C++ 内容。

### 2.3 提交序列

```
1. refactor: 模块注册表改为 C++ 类自动注册
2. refactor: 事件总线改为继承事件 + 模板订阅
3. refactor: 云台状态机改为状态类多态
4. refactor: 炮塔状态机改为状态类多态
5. feat: 添加 RAII 计时日志（AOP）
6. refactor: 命令解析使用 optional + string_view
7. refactor: 状态计时使用 std::chrono
8. feat: 添加 DI 容器与依赖注入
```

---

## 3. 文件结构

沿用 C 版的 `app / hw / config / core / utils` 分层，学生迁移时心智负担最小。

```
src/
├── app/
│   ├── chassis_module.h/cpp
│   ├── gimbal_module.h/cpp
│   ├── gimbal_states.h/cpp
│   └── shooter_module.h/cpp
├── core/
│   ├── module.h               # Module 基类
│   ├── module_registry.h/cpp  # 自动注册表
│   ├── event.h                # Event 基类
│   ├── event_bus.h            # EventBus 模板类
│   ├── di_container.h         # 极简 DI 容器
│   └── command_parser.h/cpp   # optional + string_view
├── utils/
│   ├── log.h/cpp
│   └── scoped_timer.h         # RAII 计时器
├── config/
│   └── robot_config.h/cpp
└── main.cpp
```

---

## 4. 核心架构设计

### 4.1 模块注册表：类 + 构造函数自动注册

**设计目标**：替代 C 版手动数组注册，实现“定义全局对象即注册”。

```cpp
class Module {
public:
    const char* name;

    Module(const char* n) : name(n) {
        ModuleRegistry::instance().register_module(this);
    }

    virtual ~Module() = default;
    virtual int init() = 0;
    virtual void update() = 0;
};
```

```cpp
class ChassisModule : public Module {
public:
    ChassisModule() : Module("chassis") {}
    int init() override { ... }
    void update() override { ... }
};

static ChassisModule chassis_instance;
```

**要点**：
- 构造函数副作用：创建全局对象时自动注册进 `ModuleRegistry`。
- 注册表内部使用 `std::vector<Module*>` 存储。
- 主循环遍历注册表，调用 `init` 和 `update`。
- 模块初始化错误处理：`init` 返回 `int`，主循环统一处理。

---

### 4.2 事件总线：继承事件基类 + 模板订阅

**设计目标**：替代 C 版 union + switch 分发，实现类型安全的事件系统。

**事件基类**：

```cpp
class Event {
public:
    virtual ~Event() = default;
    virtual const char* type_name() const = 0;   // 辅助调试
};
```

**具体事件数据**：

```cpp
class ChassisSetTwistEvent : public Event {
public:
    float vx, vy, wz;
    const char* type_name() const override { return "chassis_set_twist"; }
};

class SystemTickEvent : public Event {
public:
    const char* type_name() const override { return "system_tick"; }
};
```

**事件总线**（模板实现）：

```cpp
class EventBus {
public:
    template<typename T>
    void subscribe(std::function<void(const T&)> handler) {
        handlers_by_type[TypeIndex::get<T>()].push_back(
            [handler](const Event* base) {
                handler(*static_cast<const T*>(base));
            }
        );
    }

    template<typename T>
    void publish(const T& event) {
        auto it = handlers_by_type.find(TypeIndex::get<T>());
        if (it != handlers_by_type.end()) {
            for (auto& h : it->second) {
                h(&event);
            }
        }
    }

private:
    std::unordered_map<TypeIndex, std::vector<std::function<void(const Event*)>>> handlers_by_type;
};
```

**关键点**：
- 事件类型本身就是具体类，无需枚举。
- 订阅者用模板指定事件类型，收到强类型引用。
- `TypeIndex` 是轻量类型索引，不依赖 RTTI（可自行实现或用 `std::type_index`）。
- 事件可携带参数，也可不携带，由具体事件类决定。
- 没有 `std::variant`，没有 switch 分发，新增事件 = 新建一个继承类。

---

### 4.3 状态机：普通虚函数状态类

**设计目标**：替代 C 版枚举 + switch 状态机，让每个状态独立管理自己的数据和行为。

```cpp
class GimbalContext;

class GimbalState {
public:
    virtual ~GimbalState() = default;
    virtual void handle_event(GimbalContext& ctx, const Event& event) = 0;
    virtual void update(GimbalContext& ctx) = 0;
};
```

```cpp
class GimbalIdleState : public GimbalState {
    int idle_counter = 0;   // 状态自管理数据
public:
    void handle_event(GimbalContext& ctx, const Event& event) override { ... }
    void update(GimbalContext& ctx) override { ... }
};
```

**设计选择**：
- 使用普通虚函数多态，不使用 CRTP。
- 理由：各状态的数据结构不同，CRTP 无法有效消除重复，只会增加语法复杂度。
- 状态转移通过 `GimbalContext` 持有 `std::unique_ptr<GimbalState>` 实现。

**关于 CRTP**：仅在 README 中作为扩展提一句，说明在插件系统等基类需统一管理通用容器和流程的场景下，CRTP 更有用。框架代码中不实际使用。

---

### 4.4 日志系统：AOP 范式 + RAII 工具

**设计目标**：统一处理日志横切关注点，让业务代码不直接写日志。

**AOP 是目标**：日志逻辑不应该散落在每个模块的业务代码里。

**实现工具一：RAII 计时器**

```cpp
class ScopedTimer {
    const char* name;
    std::chrono::steady_clock::time_point start;
public:
    ScopedTimer(const char* n) : name(n), start(std::chrono::steady_clock::now()) {}
    ~ScopedTimer() {
        auto end = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        log_info("%s took %lld ms", name, ms);
    }
};
```

**使用位置**：框架核心统一包裹，模块内部不写耗时日志。

```cpp
void module_update_all() {
    for (auto* m : ModuleRegistry::instance().modules()) {
        ScopedTimer timer(m->name);
        m->update();
    }
}
```

**实现工具二：宏包装**

```cpp
#define LOG_CALL(func) \
    do { \
        log_info("call %s", #func); \
        func(); \
    } while(0)
```

用于框架核心在关键切点统一打日志。

**要点**：
- AOP 是范式，RAII 和宏是实现工具。
- 模块业务代码保持干净，不写日志。
- 框架核心统一处理：初始化、更新、事件发布与分发。

---

### 4.5 命令解析：`std::optional` + `std::string_view`

**设计目标**：替代 C 版裸 `sscanf` 的脆弱解析，优雅处理“有值/无值”。

```cpp
std::optional<Event> parse_command(std::string_view line) {
    if (line.starts_with("chassis set")) {
        float vx, vy, wz;
        if (sscanf(line.data(), "chassis set %f %f %f", &vx, &vy, &wz) == 3) {
            return ChassisSetTwistEvent{vx, vy, wz};
        }
        return std::nullopt;
    }
    return std::nullopt;
}
```

**要点**：
- `std::string_view` 不拷贝字符串。
- `std::optional` 表达“解析失败/没有事件”。
- 命令解析函数可拆成多个小函数，每个返回 `std::optional<Event>`。
- 后续可扩展为完整的 tokenizer 替代 `sscanf`。

---

### 4.6 时间处理：`std::chrono::steady_clock`

**设计目标**：替代 C 版周期计数，用物理时间表达冷却等计时状态。

```cpp
class ShooterModule : public Module {
    std::chrono::steady_clock::time_point cooldown_end;
    static constexpr auto cooldown_duration = std::chrono::milliseconds(3000);

    void update() override {
        if (current_state == SHOOTER_COOLING) {
            if (std::chrono::steady_clock::now() >= cooldown_end) {
                current_state = SHOOTER_IDLE;
                log_info("shooter cooldown done");
            }
        }
    }
};
```

**要点**：
- 时间单位明确，不需要猜周期。
- 与真实系统接轨：以后接硬件 tick 或 FreeRTOS 定时器思路一致。
- 状态计时和 RAII 计时器共用 `std::chrono`。

---

### 4.7 依赖注入：极简 DI 容器

**设计目标**：模块通过抽象接口获取依赖，不直接依赖具体模块或全局变量。

```cpp
class DIContainer {
public:
    template<typename T>
    void register_service(std::shared_ptr<T> service) {
        services[TypeIndex::get<T>()] = std::static_pointer_cast<void>(service);
    }

    template<typename T>
    std::shared_ptr<T> resolve() {
        auto it = services.find(TypeIndex::get<T>());
        if (it != services.end()) {
            return std::static_pointer_cast<T>(it->second);
        }
        return nullptr;
    }

private:
    std::unordered_map<TypeIndex, std::shared_ptr<void>> services;
};
```

**使用示例**：定义 `ILogger` 接口，`LogModule` 实现它，注入到需要日志的模块中。模块只依赖 `ILogger` 接口，不依赖 `LogModule` 具体类。

**要点**：
- 自实现极简 DI 容器，不引入第三方库。
- 用 `shared_ptr` 管理服务生命周期。
- 模块在构造函数或初始化时从容器 `resolve` 依赖。
- 当前框架中可能用到 DI 的地方：日志服务、事件总线服务、配置服务。

---

## 5. 第 6 课展示方案

### 5.1 展示时机

第 6 课框架全景走读之后，留 10-15 分钟展示 C++ 分支。

### 5.2 展示内容

现场切换 `cpp-advanced` 分支，快速展示四个核心改进：

1. **模块自动注册**：定义一个全局对象，构造函数自动注册，无需手动加数组。
2. **类型安全事件**：事件数据继承基类，订阅者收到强类型引用，无 union 和 switch。
3. **状态类多态**：每个状态独立类，自管理数据，替代枚举 + switch。
4. **RAII 计时日志**：`ScopedTimer` 自动打印模块执行耗时，模块内部零日志代码。

每个改进展示 2-3 分钟，只演示效果，不讲语法。

### 5.3 兜底方案

提前准备一个保证可编译运行的提交，如果网络或环境出问题，用录屏或静态代码展示代替。

### 5.4 收尾

告诉学生：
- 这是选学内容，不要求掌握。
- 感兴趣者看 `cpp-advanced` 分支 README 路线图。
- 想深究者可以单独约时间线下一对一。

---

## 6. README 路线图

### 6.1 前置要求

- 熟悉 C 版框架（模块注册表、事件总线、状态机）。
- 了解基本 C++ 语法：类、继承、虚函数（可边看边查）。

### 6.2 学习路径

1. **OOP 入门与模块自动注册**：看 `module.h`、`module_registry.cpp`、`chassis_module.cpp`。
2. **继承事件与模板订阅**：看 `event.h`、`event_bus.h` 和具体事件类。
3. **状态类多态**：看 `gimbal_state.h` 和具体状态类，对比 C 版枚举 + switch。
4. **RAII 计时日志**：看 `scoped_timer.h`，理解析构函数自动执行。
5. **`std::optional` 与 `std::string_view`**：看 `command_parser.cpp`。
6. **`std::chrono` 计时**：看 `shooter_module.cpp`。
7. **DI 容器**：看 `di_container.h` 和模块注入示例。

每个步骤对应一个提交 SHA，可单独 `git checkout`。

### 6.3 推荐阅读清单

精简列出 3-5 个高质量资源，如 C++ Primer 相关章节、cppreference 链接、Effective Modern C++ 相关条目。避免过多。

### 6.4 FAQ

建议包含以下问题：

- 为什么不用 CRTP 做状态机？
- 为什么事件不用 `std::variant`？
- 为什么模块不动态创建、不用工厂模式？
- 为什么不用异常处理错误？
- 为什么用 `std::shared_ptr` 而不是裸指针？
- C++ 特性这么多，哪些在嵌入式里其实要慎用？

每个回答简短，指向具体设计决策或提交。

---

## 7. 确认清单

- [ ] 仓库分支：`cpp-advanced` 从 C 版终点拉出，每特性一提交
- [ ] 模块注册：类 + 构造函数自动注册
- [ ] 事件总线：继承事件基类 + 模板订阅，不用 variant
- [ ] 状态机：普通虚函数多态，CRTP 仅 README 提一句
- [ ] 日志：AOP 范式，RAII 计时器 + 宏包装作为实现工具
- [ ] 命令解析：`std::optional` + `std::string_view`
- [ ] 时间处理：`std::chrono::steady_clock`
- [ ] DI 容器：自实现极简版
- [ ] 保留 hw/config 分层
- [ ] 无作业，课外拓展
- [ ] 第 6 课现场展示，备兜底方案