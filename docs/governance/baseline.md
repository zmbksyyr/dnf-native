# 治理基线（W0）

- 日期：2026-12-07（首次记录）／2026-12-07（工具链就绪后复查）
- 分支：`governance/cleanup`
- 环境：Windows 10 x64 19044 · Python 3.14.6 · LLVM-MinGW 20261104（MSVCRT）· Go 1.26.4
- 记录人：治理执行（提交身份沿用仓库既有 `Codex <codex@openai.com>`）

## 检查结果

| 检查 | 命令 | 结果 | 备注 |
|---|---|---|---|
| 工具链 | `python -B tools/bootstrap.py` | **通过** | 下载并校验 LLVM-MinGW 20261104 与 zydis 4.1.1（commit 固定） |
| 宿主 | `python -B tools/build.py` | **通过** | `i686/dnf-host.exe`、`x86_64/dnf-host.exe` |
| MySQL 工具 | `python -B tools/build_mysql.py` | **通过** | 114 个文件 |
| Robot 模块 | `python -B tools/build_robot.py` | **通过**（离线） | 需预置模块缓存并以 `GOPROXY=off` 构建；本机访问 proxy.golang.org 超时 |
| GM | `python -B tools/build_gm.py` | **通过** | 复用兄弟仓库 `dnf-gm` 的 `tools\build.bat` |
| GUI | `python -B tools/build_gui.py` | **通过** | `DNF-Native.exe` 2,301,952 B |
| 登录器 | `python -B tools/build_login.py` | **通过** | RSA/令牌向量 `ALL OK` |
| 发布包 | `python -B tools/build_instance_package.py` | **通过** | 657 个原生文件 + 主程序，共 10 个条目 |
| build 组测试 | `python -B tools/test_all.py` | **18 通过 / 1 跳过** | 跳过项 `test_gui_metrics_sample.py`（缺 `--gui-build-dir`） |
| host 组测试 | `python -B tools/test_all.py --group host` | **18 通过 / 1 跳过** | 跳过项 `test_timezone.py`（缺 `--output`） |
| gui 组测试 | `python -B tools/test_all.py --group gui --arg gui=<exe> --arg instance=<实例>` | 未运行 | 需要可交互桌面与已初始化的停服实例 |
| package/db 组 | 见 `tools/test_all.py --list` | 未运行 | db 组需要真实数据库/客户端 |

## 结论

构建链在本机已完整可用，build/host 两组共 36 个用例通过，是可用的回归网。
**GUI 组与 db 组仍无覆盖**：涉及真实窗口、实例生命周期或数据库，属于方案定义的高风险区，
相关改动必须先补最小测试，或在提交信息中写明验证方式与未覆盖范围。

`tools/test_all.py` 是统一入口：前置不满足时输出 SKIP 与原因，SKIP 不代表通过。
