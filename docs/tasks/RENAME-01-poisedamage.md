# TASK RENAME-01：PoiseDdamageRate 拼写修正（编辑器手动 + 文档同步）

- 编辑器步骤执行者：**用户手动**（5 分钟，编辑器内右键改名）
- 文档同步执行者：DeepSeek（纯 Markdown）
- 前置：**改名前先备份**（见下）
- 接口计数：不变

## 风险（必须先读）

`ST_AttackData` 是**蓝图结构体（UDS）**，不是 C++ 结构体。数据表行数据按属性名序列化，**UDS 成员改名后，`DT_Attacks` / `DT_EnemyAttacks` 里该列可能变成默认值 0**。所以「编译通过」只是门槛，真正验收是「抽查行数据没丢」。

## 操作清单

### 0. 备份（关键）

二选一，改名前完成：

- **推荐**：用户自己 `git commit` 当前巡航/巡逻批次（作为回滚点），或
- 在编辑器中复制 `DT_Attacks`、`DT_EnemyAttacks` 为临时备份资产。

### 1. 用户手动改名（编辑器内）

1. 打开 `Content/Code/Structure/ST_AttackData`
2. 变量列表 → 右键 `PoiseDdamageRate` → Rename → 改为 `PoiseDamageRate`
3. Compile
4. 打开 `DT_Attacks`、`DT_EnemyAttacks`，**各抽查 3 行**该列值：与改名前一致（非 0、数值合理）
5. 若数据归零 → `Ctrl+Z` 撤销改名 或 用备份恢复，回报「失败，数据丢失」
6. 打开 3 个读取点确认无红色引脚：`BPC_Combat`、`BPC_AttackTrace`、`BPC_Attribute`、`BTT_EnemyAttack`（有 Break Struct 引用则重新连线）

### 2. 文档同步（DeepSeek，纯 Markdown）

搜索并修正：

- `docs/01`（结构体变量表；注释里「资产里就是两个 d，别改」需改成已修正）
- `docs/07`、`docs/09`、`docs/12`
- `README.md` 若有引用
- 全文搜索 `PoiseDdamageRate` / `Ddamage`，确保无残留

## 验收标准

| 项 | 预期 |
| --- | --- |
| 结构体 | 变量名为 `PoiseDamageRate` |
| 数据表 | 两张表 3 行抽查值不变 |
| 读取点 | 4 个资产无编译错误、无断线 |
| 文档 | 无 `Ddamage` 残留 |

## 失败即停

任一步数据异常，立即停止、撤销、回报，不要继续改文档。

## 回报格式

用户回报编辑器步骤结果；DeepSeek 回报文档同步结果（按通用格式）。
