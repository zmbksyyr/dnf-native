# 贡献指南

## 分支

- `main` 只接受评审通过的合并，**不直接提交**。
- 治理与重构在 `governance/cleanup` 上进行，按批次提交，一批一个原子提交。

## 提交信息

Conventional Commits：`type(scope): subject`

- type：`feat` / `fix` / `refactor` / `style` / `perf` / `test` / `docs` / `build` / `ci` / `chore`
- scope：受影响的包或文件域
- body 写三件事：**为什么改、影响范围、怎么验证**
- 无自动化覆盖的改动必须写：`无自动化覆盖，验证方式=...`

## 通用规则

- 不新增第三方依赖；标准库或已有依赖能解决的，不引入新包。
- 删除代码前先确认无引用（grep 全库 + 构建 + 测试）。
- 结构调整只搬代码、不改行为；每批改动后跑对应验证。
- 文档合并时在文首标注「合并自 xxx」，原文进 `docs/archive/`。

## 提交前检查

```powershell
python -B tools\bootstrap.py
python -B tools\build_all.py
python -B tools\test_all.py      # W0 新增的聚合入口
```

GUI 用例单独跑（`tests\test_gui_*.py`），需要可交互桌面。缺工具链或 `../x` 产物时**不得声称通过**。

## 不动的区域

- ELF 加载/内存/信号/线程：`src/runtime/{elf,run,adapt,vm,signal,thread,tls,ipc}.c`
- `src/third_party/miniz/`（vendored zlib）
- 事务边界：`auction_maintenance.h`、`monthly_tables.h`、`mysql_control.cpp`
- GUI 消息循环与 `window_proc` 的分支顺序
- `resources/*.zip` 与其哈希（交付契约，LFS 跟踪）
