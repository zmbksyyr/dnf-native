# 治理基线（W0）

- 日期：2026-12-07
- 分支：`governance/cleanup`
- 环境：Windows 10 x64 19044 · Python 3.14.6 · Go 1.26.4 · zig 0.17.0
- 记录人：治理执行（提交身份沿用仓库既有 `Codex <codex@openai.com>`）

## 检查结果

| 检查 | 命令 | 结果 | 备注 |
|---|---|---|---|
| 构建 | `python -B tools\bootstrap.py` + `tools\build_all.py` | 未运行 | bootstrap 需下载固定 LLVM-MinGW/zydis 工具链与本机 `../x` 产物，本环境未准备 |
| 测试 | 见 `docs/README.md` §验证入口 | 未运行 | 依赖上述构建产物；其中 GUI 组还需可交互桌面与已停止的测试实例 |

## 结论

**本仓库在本环境无法执行构建与测试**，基线仅确认工作树干净、源码可读。
新建的 `governance/cleanup` 分支改动必须由维护者在具备工具链的机器上跑
`tools\build_all.py` 与对应测试后才能合并；在此之前只允许文档、注释与纯数据类改动。
