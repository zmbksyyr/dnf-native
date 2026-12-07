# 治理基线（W0）

2026-12-07 · `governance/cleanup` · Windows 10 x64 19044 · Python 3.14.6 · LLVM-MinGW 20261104（MSVCRT）· Go 1.26.4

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

该轮 build/host 合计 36 项通过。改动涉及 GUI 或数据库时补专项验证，并报告跳过原因和未覆盖范围。
