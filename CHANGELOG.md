# 变更记录

格式参考 [Keep a Changelog](https://keepachangelog.com/zh-CN/1.1.0/)，版本号遵循语义化版本。
历史逐条验证记录保留在 git log 与各仓库原有文档中；需要追溯时以提交历史为准。

## [Unreleased]

### Added

- 治理基线：新增 `CONTRIBUTING.md`、`.editorconfig`，建立 `governance/cleanup` 分支与提交约定。
- `src/elf_identity.h`：所有固定二进制/客户端 PVF 的 SHA-256 单一来源。
- `src/pvf_encoding_table.h`：GBK/Big5 判定样本与阈值，供 host 与 controller 共用。
- `tools/test_all.py`：63 个测试脚本按前置分组的运行入口；CI workflow。
- 发布 tag `v3.0.4`。
<!-- governance-wave -->

### Changed

- CI checkout 启用 Git LFS；host/GUI 构建回执纳入 ELF 身份与 PVF 编码共享头文件。
- 测试入口区分布尔开关和值参数；显式选择 `db` 组时按各脚本前置条件执行。
- 日志页签分类统一为 `log_tab_of()`，绘制与点击共用同一判定；删除不可达的 FOLDER/LOGS 分支。
- `docs/validation.md`、`docs/third-party.md` 增加目录索引；登录器/架构文档不再声称新实例自带 test 账号。
- 资源基线遇到 Git LFS 指针时直接说明原因；源码归档排除 `resources/*.zip`。
- 测试入口在缺少必填参数时明确 SKIP，并改为 ASCII 输出。
