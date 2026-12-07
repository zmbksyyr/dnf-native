# 贡献指南

治理与重构在 `governance/cleanup` 分批提交，评审通过后合并到 `main`。每个提交只处理一个改动。

提交标题用 `type(scope): subject`。type 可选 `feat`、`fix`、`refactor`、`style`、`perf`、`test`、`docs`、`build`、`ci`、`chore`。正文写明原因、范围和验证结果；无自动化覆盖时写 `无自动化覆盖，验证方式=...`。

复用标准库和已有依赖。删除代码前检查全库引用、构建和测试。结构调整保持原行为。合并文档时在文首标注来源，原文存入 `docs/archive/`。

## 提交前检查

```powershell
python -B tools\bootstrap.py
python -B tools\build_all.py
python -B tools\test_all.py      # 按前置条件运行测试
```

GUI 用例单独跑（`tests\test_gui_*.py`），需要可交互桌面。缺工具链或 `../x` 产物时**不得声称通过**。

## 不动的区域

- ELF 加载/内存/信号/线程：`src/runtime/{elf,run,adapt,vm,signal,thread,tls,ipc}.c`
- `src/third_party/miniz/`（vendored zlib）
- 事务边界：`auction_maintenance.h`、`monthly_tables.h`、`mysql_control.cpp`
- GUI 消息循环与 `window_proc` 的分支顺序
- `resources/*.zip` 与其哈希（交付契约，LFS 跟踪）
