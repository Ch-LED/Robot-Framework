# 代码规范 — Robot Framework

## 语言与标准
- 语言：**C 风格代码，按 C11 标准书写**。不强制编译器标准为 C11，保留后续引入 C++ 特性的余地。
- 代码、变量名、函数名、注释一律**英文**（文档可以用中文）。
- 只依赖 C 标准库（`stdio.h`、`string.h`、`stdlib.h` 等），不引入第三方库。

## 命名约定
- 模块按层加后缀：`xxx_app` / `xxx_hw` / `xxx_config` / `xxx_service` / `xxx_utils`。
- 全局变量用 `g_` 前缀（如 `g_config`）。
- 模块私有状态用 `static`（文件作用域），跨 update 调用保持。
- 事件类型枚举前缀 `EVENT_*`（如 `EVENT_CHASSIS_SET_TWIST`）。
- 状态枚举前缀 `<MODULE>_*`（如 `GIMBAL_TRACKING`、`SHOOTER_COOLING`）。
- 文件名与模块名一致，蛇形命名（如 `chassis_app.c`、`module_registry.c`）。

## 模块接口约定
- 唯一被注册表认识的接口是 `module_t`：

  ```c
  typedef struct {
      const char *name;
      int (*init)(void);    // 0 成功，非 0 失败
      void (*update)(void);
  } module_t;
  ```

- `xxx_init()` 返回 `int`，0 表示成功；失败返回非 0，框架打印错误并停机。
- `xxx_update()` 返回 `void`，只做周期行为，**不允许阻塞**（不允许 sleep）。
- 事件处理函数 `xxx_handle_event(event_t *evt)`。
- 只有 **app 层**模块注册进注册表；hw/service/config/utils 不注册。

## 状态机约定
- 当前状态用模块内 `static` 变量保存。
- 事件处理函数里"看事件类型 + 看当前状态"决定转移；`update` 执行周期行为（如计时）。
- 基于时间的状态（如炮塔冷却）用主循环周期计数递减，**禁止 sleep**。
- 示例：`cooldown_remaining` 计数器，每个 tick 减 1，到 0 转移状态。

## 事件总线约定
- 事件结构体：`type` + 数据字段（教学初期用固定字段，**不用 union**）。
- 命令解析只发布事件，不直接调用业务模块。
- 模块间通信唯一走事件总线，不直接调用对方内部函数。
- 分发用 `switch`（进阶才考虑函数指针数组）。

## 封装约定
- 模块私有状态 `static`，其他模块**不能直接改**，只能通过事件或接口函数。
- 对外只暴露事件与接口函数；内部实现细节私有。

## 注释规则
- 仅复杂逻辑、待办事项（`// TODO`）、模块概述需要注释。
- 不写显而易见的注释；变量/函数名自解释。

## 错误处理约定
- C 无异常，用返回值 + 错误码 + 日志 + 断言。
- `init` 返回非 0 → 打印 `init failed: <name>, code=<ret>` 并停止（不执行 update）。
- 原则：初始化失败宁可停机，不带病运行。

## 日志约定
- `log_info` / `log_error`，带 `[INFO]` / `[ERROR]` 前缀与模块名。
