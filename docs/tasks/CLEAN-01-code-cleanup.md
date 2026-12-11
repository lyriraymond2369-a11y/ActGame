# TASK CLEAN-01：代码清理（已关闭 / 已拆分）

- 状态：**已关闭**（2026.12.8，DeepSeek 核对后拆分）
- 原四项的处置如下，原包不再执行。

## 处置结论

| 原项 | 核对结果 | 处置 |
| --- | --- | --- |
| 1. AN_Cancel 空壳处理 | **不是空壳**：已接 `SetCancelWindow`，被 32 个 Montage 引用；audit 结论过期 | **划掉**，无需改动 |
| 2. ClearAttackData 补充 | 函数不存在；新建需增接口或降级为内部函数，与原约束冲突 | **移出本包**，降级为 P2 待确认需求（见下） |
| 3. PoiseDdamageRate 拼写 | 7 资产 + 4 文档引用；UDS 改名有数据丢失风险 | **拆为 `RENAME-01`**（编辑器手动 + 文档同步） |
| 4. Execute 状态检查 | 链路已核实（`GetActionState` 存在、`E_ActionState.Exec` 存在） | **拆为 `EXEC-01`**（逻辑小包） |

## 项 2 的处置说明（P2 待确认需求）

`ClearAttackData` 仅用于 `BPC_Combat` 攻击收尾时清理「当前攻击行 / 命中记录 / 窗口状态」，属内部职责，无外部调用需求。处置：

- **不新增接口**；若将来确认有「攻击数据残留导致下次攻击误用」的真实 bug，再在 `BPC_Combat` 内部加私有清理函数并单独立项。
- 在此之前不作为待办执行，仅在计划中记一笔。

## 配套：audit 文档需同步

`docs/12-audit.md` 遗留清单中的 AN_Cancel（原记「空壳」）应更新为「已实现 SetCancelWindow，非空壳，划掉」；ClearAttackData 注明「降级 P2」。由 DeepSeek 顺手更新（纯 Markdown）。
