# DNF Native 使用与构建

DNF Native 用 Windows x86/x64 宿主运行原版台服 Linux ELF。发布目录 `../DNF-Native-3.0.4/` 包含主程序和 `resources/`，可整目录复制。目标系统为 Windows 7/10/11 x64，已有实测覆盖 Windows 10 x64 build 19044。

## 产品使用

1. 打开 `DNF-Native.exe`，点“+”并选择空目录。每个实例独占自己的配置、资源、数据库及日志。原版 bridge 要求数据库端口 3306。
2. 停服时打开“功能 → 选择客户端”，选择含 `Script.pvf` 的客户端根目录，导入 PVF 和配对密钥。**3.0.4 随包 PVF 为零字节，占位文件会阻止整体启动。** 服务运行时可以关联目录和核对文件，停服后点“重新同步”写入。冲突会中止，旧文件保存在实例 `.mysql/client-sync-*`。
3. 点“整体启动”启动数据库和默认 16 个服务。game 显示“应用已初始化”后可登录。将 `resources/DNFLogin.exe` 复制到客户端 `dnf.exe` 旁，注册游戏账号。数据库连接、旧实例设置及自有密钥见[登录器说明](login.md)。
4. 双击服务卡片看日志，按来源、文件、关键字和编码筛选。标题栏显示本控制台及全部子进程的 CPU 和工作集。修改服务 IP 前先停止所有服务和数据库。

PVF 编码默认自动识别 GBK／BIG5。原装 BIG5 客户端遇鬼剑士通关后重进闪退时，退出游戏，点“修复客户端 PVF”。按钮仅对已识别的受影响文件启用，原件备份为 `Script.pvf.before-*`。再停服并重新同步到实例。[修复生成器](../tools/big5_training_ui.py)

### 实例设置与维护

“功能”窗口可设置等级上限（默认 70）、DP2 和 Frida。Frida 依赖 DP2。点“应用并重启”后，运行中的 game 正常重启一次，停服时设置在下次启动生效。[等级规则](architecture.md#等级规则与成长奖励)

拍卖维护要求本控制台持有数据库。先检查当前 PVF、金币与点券两个市场的订单和索引。自动检查每 15 分钟执行，冲突写入 `.mysql/market-check-*.private.txt`。写入维护前备份两个拍卖库和相关文件，失败时回滚并保留停服现场。红字按钮直接执行，删除订单不会返还物品或货币。启用 Robot 时由 Robot 接管市场维护。[双拍卖维护](architecture.md#双拍卖维护) · [Robot 接入](robot.md)

备份及还原会先逆序停服，完成后保持停止。备份保存在实例外。删除实例会永久删除目录及其中的自定义文件。[影子还原与失败恢复](architecture.md#数据库维护)

### 升级与回退

1. 用旧版正常停服、停库并关闭窗口，保留旧产品包和整个实例的冷副本。
2. 将新版放入独立目录，用“选择实例”打开测试副本。按原清单读取旧布局，逐项核对日志、数据库、客户端和插件。
3. 回退时先关闭新版，再用旧包打开升级前的完整冷副本。升级后写入的数据需另行处理。

## GM 在线命令

主界面“打开 GM”启动随包的 `resources/DNF_GM.exe`。GM 使用自己的连接配置。在线写入由 GM 导出和管理的桥接负责，依频道心跳与分项能力执行。若界面报告部分完成或保存未确认，先核对队列、角色存档或账单，再决定下一步。[GM 桥接与回执](https://github.com/zmbksyyr/dnf-gm-c/blob/main/docs/bridge.md)

## 开发构建

在 Windows x64 准备 Python 3.11+、Git 和 Git LFS。完整打包还需要同级 `dnf-robot`、`dnf-gm` 源码及 Go、Zig。`bootstrap.py` 准备固定版本 LLVM-MinGW 20261104 MSVCRT 和 Zydis 4.1.1 / Zycore。

```powershell
git lfs install
git lfs pull
python -B tools/bootstrap.py
python -B tools/build_all.py
```

默认输出在 `../x/dnf-native-output/`。`DNF_NATIVE_LOCAL` 可指定已有工具链缓存，`DNF_NATIVE_OUTPUT_ROOT` 可指定仓库外的产物根目录。单独打包时给 `--output` 指定新目录。

### 资源基底

| 文件 | 内容 |
| --- | --- |
| `resources/native.zip` | 657 个原生服务、Linux 用户库、PVF、DP2/Lua/Frida、配置模板及应用建库种子 |
| `resources/mysql.zip` | 114 个官方 MySQL 5.7.44 程序、本地依赖及上游许可文件 |
| `resources/baseline.ini` | 统一目录的 v4 清单，含原生逐文件哈希和种子哈希 |
| `resources/login/` | 用户授权公开的默认登录器密钥对 |
| `resources/baseline.json` | 上述三个文件的大小、SHA-256、来源和验证边界 |
| `resources/elf-profiles.ini` | 固定二进制与客户端 PVF 的身份、用途和能力声明；与 `src/elf_identity.h` 由 `tools/check_elf_profiles.py` 校验一致 |

### 源码入口

| 路径 | 内容 |
| --- | --- |
| `src/runtime/` | ELF 加载、指令适配和 Linux ABI 到 Windows 的兼容实现 |
| `src/linux/` | 独立 Linux i386 PVF 语义适配模块，不参与 Windows 宿主构建 |
| `src/controller/` | Win32 GUI、实例生命周期、服务控制、日志、IP 和插件设置 |
| `src/login/` | 用户提供的独立 C 登录器、签名和 MySQL 原生协议，含密钥对导出 |
| `src/database/` | 官方 MySQL 工具调用、初始化、备份、影子还原与恢复 |
| `src/win32_files.h` | 控制台和维护程序共用的 Win32 文件接口 |
| `src/third_party/miniz/` | 内置 ZIP 解压所需的上游代码 |
| `resources/` | 随仓库管理的固定 ZIP 基底及校验清单 |
| `tools/` | 当前开发准备、资源/ELF 核验、编译与打包脚本 |
| `tests/` | 当前回归、C/汇编/Lua/JS 夹具，以及共用的窗口、协议和资源辅助函数 |
| `docs/` | 本文、[实现说明](architecture.md)、[验证记录](validation.md)、[第三方声明](third-party.md)与历史 JSON 证据 |

## Linux PVF 对照模块

Linux 原服务环境可独立构建 `python -B tools/build_linux_pvf.py --cc <Zig路径>`，
输出在 `../x/dnf-native-output/linux-pvf/`。它不管理服务、数据库或 Robot，不改变 Windows 包。
在原有库路径和预加载设置下，将 `dnf-pvf-i386.so` 的绝对路径加在 `LD_PRELOAD` 最前，
并显式设置 `DNF_NATIVE_SCRIPT_ENCODING=GBK` 或 `BIG5`，直接执行原 `df_game_r`。
模块核对固定 game SHA-256 及四处原指令后，仅修改执行内存；保留层号、变体、原字符串赋值和当前宠物列表编号。
未知 ELF、编码未指定、原指令不符或内存权限修改失败均在进入原 main 前退出 126。
停服后移除该预加载路径即可恢复原行为，ELF/PVF 文件不改；已有 DP2 预加载须保留。
原函数与拒绝路径专项为 `tests/test_linux_pvf.py`，需先将 `tests/linux_pvf.c` 编为同架构测试共享库；
它只作测试，不随产品交付。完整启动及客户端业务另行验证。

## 验证入口

```powershell
python -B tools/test_all.py --list
python -B tools/test_all.py --group build
python -B tests/test_resource_encodings.py --package ../x/dnf-native-output/package
python -B tests/test_instance_workflow.py --gui ../x/dnf-native-output/package/DNF-Native.exe --pvf <测试用PVF路径>
```

默认执行 build 组。`--list` 列出 build、host、gui、package、db 的当前脚本，`--arg NAME=VALUE` 转发外部路径。GUI 需要可交互桌面、空闲端口及对应测试输入。缺少前置条件会记录 SKIP。按症状查[实验知识](knowledge.md)，按测试范围查[回归与历史证据](validation.md)。
