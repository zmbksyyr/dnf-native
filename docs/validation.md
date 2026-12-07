# 验证、已知问题与证据

按测试目标选回归入口。以下结果标明当时使用的版本与环境，完整时间线和原始收据分别见[历史全文](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md)和[证据索引](evidence/history.json)。

## 发布包 PVF 占位（2026-12-07）

3.0.4 发布包保留空 `Script.pvf`，其余 656 项与固定基底一致。Windows 10 x64 19044 上完成严格构建及 `test_gui_client.py --check-big5-repair` 的 16 项真实窗口检查，覆盖空 PVF 拒绝、导入修复、备份回滚及独立 GM。分类表及 9562 索引与原结果一致。本轮未重跑完整数据库和原 ELF 生命周期。[收据路径与哈希](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L93)

## 当前回归入口

| 范围 | 命令 | 能证明的边界 |
| --- | --- | --- |
| 完整构建 | `python -B tools/build_all.py` | 当前双架构宿主、GUI/维护程序可编译和打包，基底/依赖身份核对 |
| ELF 映射 | `python -B tests/test_elf.py` | 固定基底中的服务映射和错误输入拒绝 |
| 入口与基础 syscall | `python -B tests/test_entry.py` | 双架构独立夹具 |
| 内存与并发 | `python -B tests/test_vm.py`、`tests/test_vm_concurrent.py` | 双架构映射语义及八线程并发路径 |
| TLS/线程 | `python -B tests/test_tls.py`、`tests/test_futex.py` | 已实现 TLS 和 futex 路径 |
| 文件、同步、网络原语 | `tests/test_files.py`、`tests/test_file_sync.py`、`tests/test_net.py`、`tests/test_poll.py`、`tests/test_epoll.py`、`tests/test_select_close.py`、`tests/test_process_signal.py` | 对应夹具，均以 `python -B` 执行 |
| relay 并发容量 | `python -B tests/test_relay.py --host HOST_X86_EXE --concurrent-clients 1000 --load-seconds 60 --reconnect-rounds 3` | 固定 1000-client 配置的注册、转发环、10% 连接替换、EOF 确认和恢复；持续时间可指定，不含 monitor/game/client 验收 |
| Frida 热加载 | `python -B tests/test_frida_reload.py [--host HOST_X86_EXE]` | 固定原版 Gadget 的覆盖写入/原子替换、实际新版 RPC 结果 |
| 编码 | `python -B tests/test_resource_encodings.py --package ../x/dnf-native-output/package` | ZIP 内实际 GBK、GB18030、BIG5、BIG5-HKSCS、EUC-KR、UHC 与 UTF-8 字节往返 |
| 真实实例与 core | `python -B tests/test_instance_workflow.py --gui ../x/dnf-native-output/package/DNF-Native.exe --pvf <测试用PVF路径>` | 真实资源故障拒绝、双实例、占用、删除、15 个辅助服务协议及 game/DP2/Frida 启停 |
| 长路径实例 | `python -B tests/test_gui_long_path.py --gui ../x/dnf-native-output/package/DNF-Native.exe` | 274 字符根目录的新建、同目录锁、原版启动/协议、CLI 与 GUI 维护；要求文件系统已有可用短名 |
| GUI 布局 | `python -B tests/test_gui_layout.py --gui PACKAGE_EXE --instance PRIVATE_STOPPED_INSTANCE` | 仅读取停库夹具；网格命中、无重叠/越界、模拟 DPI、日志过滤与截图 |
| GUI 键盘 | `python -B tests/test_gui_keyboard.py --gui PACKAGE_EXE --instance PRIVATE_STOPPED_INSTANCE` | 独立副本的焦点/Tab、方向键/回车/空格、弹窗取消和数据库启停；投递队列键盘消息，未实测物理键盘 |
| 数据库维护 | `python -B tests/test_mysql_maintenance.py --exe ../x/dnf-native-output/package/resources/mysql-control.exe --database-source PRIVATE_STOPPED_INSTANCE` | 私有停库副本的备份、影子还原、失败保留与中断恢复 |
| GUI 停服维护 | `python -B tests/test_gui_maintenance.py --instance PRIVATE_INSTANCE --gui ../x/dnf-native-output/package/DNF-Native.exe` | GUI 从运行态逆序停服再备份 |

GUI 回归需要可交互桌面、空闲游戏端口及测试专用实例。各脚本 `--help` 给出所需输入，`python -B tools/test_all.py --list` 列出当前分组。

## 历史实测范围

以下均是此前在 Windows 10 x64 10.0.19044 上完成的记录，并非本次重新执行：

| 阶段 | 已记录结果 | 证据 |
| --- | --- | --- |
| 原版 ELF 与用户库 | 双架构固定地址加载、动态加载器进入、部分启动 syscall | [p1 映射](evidence/history.json#/records/p1-map-checks.json)、[用户库](evidence/history.json#/records/p1-user-libraries.json) |
| core 协议 | channel 拆/连包、relay 双向转发、真实 monitor 拒绝未登录账号、STUN UDP 往返 | [p3 core](evidence/history.json#/records/p3-core-protocols.json)、[p20](evidence/history.json#/records/p20-instance-delivery.json) |
| MySQL | 官方程序身份、安全初始化、原种子往返、应用库联动、维护备份/还原及恢复 | [p4 集成](evidence/history.json#/records/p4-mysql-core-integration.json)、[p5 维护](evidence/history.json#/records/p5-mysql-native-maintenance.json)、[p20](evidence/history.json#/records/p20-instance-delivery.json) |
| GUI 与插件 | 初始化、服务控制、原生日志、DP2/Lua/Frida 开关与 hook/双向调用 | [p6 插件](evidence/history.json#/records/p6-gui-plugin-switches.json)、[p8 日志](evidence/history.json#/records/p8-gui-original-logs.json)、[p11 GUI](evidence/history.json#/records/p11-gui-reference.json) |
| 游戏业务 | 原服务 PVF 下认证、建角、洛兰多房间战斗、Boss、结算回城；冷重启存档读回 | [p12 游戏](evidence/history.json#/records/p12-gameplay-and-cache.json) |
| 并发与性能 | 映射槽竞态复现与锁修复、TLS 快路径、只读 ELF 视图及缓存 reset 局部实验 | [p7 性能](evidence/history.json#/records/p7-runtime-performance.json)、[p12](evidence/history.json#/records/p12-gameplay-and-cache.json)、[p13 并发](evidence/history.json#/records/p13-runtime-concurrency.json) |
| ZIP 实例交付 | 中文/空格路径双实例创建选择、数据保留、损坏拒绝、占用互斥、完整删除、编码和自然启停；桌面备份还原读回 | [p20](evidence/history.json#/records/p20-instance-delivery.json) |

历史 p20 game 自然启动约 30.167 秒，正常停服到达 Frida dispose 和 DP2 unload；这只是该版本、该配置的一次观察。历史游戏验证使用带客户端功能的 `full` 模式；相关配置与图形初始化故障按阶段收据保留。

## 未完成事项

- **长期运行与容量**：P7 已修复 relay 描述符重复分配；P16 已补齐固定配置的 1000 连接容量并验证持续转发、替换和恢复。负载配置及观察时长以该阶段收据为准。
- **Frida 文件监视接口**：i386 `inotify_init` / `inotify_init1`（syscall 291/332）仍未实现；P11 已实测当前 Gadget 轮询回退可完成覆盖写入及原子替换后的热加载与新版 RPC。该需求已有可复现路径，通用 inotify 及所有脚本/编辑器组合仍未支持。
- **其他 PVF 与 Linux 行为对照**：P23 已解决指定 jbz69 PVF 的启动阻塞，并通过 GBK 完整启停。其他 PVF 及用户正常 Linux 环境的全部行为差异仍需按实际输入验证，不能把本次修复外推为任意版本兼容。历史模板别名、临时 iconv 映射和 `.str` 重编码实验不作为交付实现。
- **安全与负载**：P10 已验证原版安全组件加载，完整拓扑被缺失的配置中心/安全监控对端及现有配置冲突阻塞。1024 描述符及 64 线程槽等限制见[实现说明](architecture.md)。
- **操作系统**：干净 Windows 7/11、跨机器迁移及所有离线依赖组合未完成矩阵验证。

## 内存权限缓存与 600 假人负载（2026-11-19）

原宿主在小块映射变化后清空全部权限缓存。限制失效范围后，Windows 10 x64 19044 的 600 目标测试在 120 秒内保持 596–600 在线，本轮最大游戏时钟滞后 0.574 秒。该结果限固定 ELF、PVF、硬件和负载。[同机对照、时间序列与收据](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L101)

## GM 在线保存与真实界面（2026-11-18）

在 Native 和 Linux 独立副本对照原游戏存档、界面反馈及失败行为。[实验记录](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L351)

## PVF 缺失模板按语义兼容（2026-11-16）

固定 game 在可推导层号时兼容缺失视觉模板。仍依赖该模板提供层号的装备会被拒绝。[实验记录](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L900)

## 原版安全组件诊断（2026-11-16）

三个原版组件完成加载。完整链路仍缺配置中心与安全监控对端。[实验记录](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L1044)

## Windows 库函数替代实验（2026-11-16）

原版 `PackSet` 在两份 PVF 上读出相同的对照样本。实验只覆盖包读取。[实验记录](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L1241)

## relay 并发描述符故障定位（2026-11-16）

relay 并发分配描述符时曾重复占用同一槽位。修复后复测转发、断开与重连，容量和观察时长见对应收据。[实验记录](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L1269)

## 其他实验

- [GM 队列、泡点、疲劳和技能点](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L121) · [装备、负重和等级存档](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L1876)
- [TCP 接收对照](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L297) · [线程与 TLS](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L332) · [内存映射与零页](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L1426)
- [GUI、服务资源与日志](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L567) · [双拍卖与月表](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L786) · [登录器与实例交付](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L840)
- [Windows／Linux 同机对照](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L1305) · [Robot 摆摊与退出](https://github.com/zmbksyyr/dnf-native/blob/507979f00faa79c2db988bd6058a0cbe1f9314ed/docs/validation.md?plain=1#L1642)
