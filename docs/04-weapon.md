# WeaponBase（武器基类）

> 本文件是模块文档。项目总导航、规范与历史见 [README.md](../README.md)。

## 4，WeaponBase（武器基类）

### 1）WeaponBase 类接口方法

#### （1）BPI_WeaponBase

| 方法名             | 输入  | 输出    | 作用             |
| --------------- | --- | ----- | -------------- |
| GetWeaponBonus  | /   | float | 获取武器的攻击力加成     |
| GetWeaponHitBox | /   | 盒体碰撞  | 获取武器碰撞箱        |

> **武器刀光（拖尾）已迁移到特效层**：原 `SetTrailActive` 已删除，改由 `BPI_Effect.SetEffectActive` 控制持续特效，见 [CharacterBase](01-character-base.md) 与 [动画通知](06-animation-notifies.md)。`BPI_WeaponBase` 现为 2 个函数。

---

