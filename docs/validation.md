# 验证、已知问题与证据

## 目录

- [发布包 PVF 占位（2026-12-07）](#发布包-pvf-占位2026-12-07)
- [内存权限缓存与 600 假人负载（2026-11-19）](#内存权限缓存与-600-假人负载2026-11-19)
- [GM 入口、客户端同步与实例密钥（2026-11-19）](#gm-入口客户端同步与实例密钥2026-11-19)
- [原版摆摊交易的双平台对照（2026-11-19）](#原版摆摊交易的双平台对照2026-11-19)
- [GM 独立桥接（2026-11-19）](#gm-独立桥接2026-11-19)
- [泡点点券入账与游戏缓存刷新（2026-11-19）](#泡点点券入账与游戏缓存刷新2026-11-19)
- [QP 在线通知与扩展数据存档（2026-11-19）](#qp-在线通知与扩展数据存档2026-11-19)
- [SP/TP 在线存档与 Robot XTEA（2026-11-19）](#sptp-在线存档与-robot-xtea2026-11-19)
- [补满疲劳的字段语义与在线存档（2026-11-19）](#补满疲劳的字段语义与在线存档2026-11-19)
- [GM 在线金币与混合存档（2026-11-19）](#gm-在线金币与混合存档2026-11-19)
- [TCP 预挂接收候选的取舍（2026-11-19）](#tcp-预挂接收候选的取舍2026-11-19)
- [x64 TLS 跳板并发分配（2026-11-18）](#x64-tls-跳板并发分配2026-11-18)
- [GM 在线保存与真实界面（2026-11-18）](#gm-在线保存与真实界面2026-11-18)
- [并发创建线程的槽竞争（2026-11-18）](#并发创建线程的槽竞争2026-11-18)
- [单次非阻塞收发与真实 LuaSQL（2026-11-18）](#单次非阻塞收发与真实-luasql2026-11-18)
- [errno 与线程清理 TLS 热路径（2026-11-18）](#errno-与线程清理-tls-热路径2026-11-18)
- [TCP 终止错误与线程 SIGPIPE（2026-11-18）](#tcp-终止错误与线程-sigpipe2026-11-18)
- [GS 间接调用性能对照（2026-11-18）](#gs-间接调用性能对照2026-11-18)
- [Windows 兼容层与 Robot 容量验收（2026-11-18）](#windows-兼容层与-robot-容量验收2026-11-18)
- [P49 标题栏采样与进程编号复用（2026-11-17）](#p49-标题栏采样与进程编号复用2026-11-17)
- [P48 大块清零与常驻控制台内存优化（2026-11-17）](#p48-大块清零与常驻控制台内存优化2026-11-17)
- [P46 控制台及全部子进程资源汇总（2026-11-17）](#p46-控制台及全部子进程资源汇总2026-11-17)
- [P45 本机时间与时区（2026-11-17）](#p45-本机时间与时区2026-11-17)
- [P44 插件开关间距（2026-11-17）](#p44-插件开关间距2026-11-17)
- [P43 横排运行设置与服务菜单精简（2026-11-17）](#p43-横排运行设置与服务菜单精简2026-11-17)
- [P42 服务提示文案（2026-11-17）](#p42-服务提示文案2026-11-17)
- [P41 统一运行设置与服务用途提示（2026-11-17）](#p41-统一运行设置与服务用途提示2026-11-17)
- [P40 功能窗口与无滚动条日志（2026-11-17）](#p40-功能窗口与无滚动条日志2026-11-17)
- [P39 GUI 绘制与实例记忆（2026-11-17）](#p39-gui-绘制与实例记忆2026-11-17)
- [P37 两次提交审阅、回归与最新交付（2026-11-17）](#p37-两次提交审阅回归与最新交付2026-11-17)
- [P36 隐藏控件清理与观测通道收口（2026-11-17）](#p36-隐藏控件清理与观测通道收口2026-11-17)
- [P35 GUI 细节收口（2026-11-17）](#p35-gui-细节收口2026-11-17)
- [P34 GUI 服务区与维护窗口重排（2026-11-17）](#p34-gui-服务区与维护窗口重排2026-11-17)
- [P33 GUI 视觉整理（2026-11-17）](#p33-gui-视觉整理2026-11-17)
- [P32 实际搜索与金币门槛（2026-11-17）](#p32-实际搜索与金币门槛2026-11-17)
- [P31 双拍卖维护（2026-11-17）](#p31-双拍卖维护2026-11-17)
- [P28 等级内存切换与月表维护（2026-11-16）](#p28-等级内存切换与月表维护2026-11-16)
- [P26 默认登录与 game 单独重启（2026-11-16）](#p26-默认登录与-game-单独重启2026-11-16)
- [3.0 发布包（2026-11-16）](#30-发布包2026-11-16)
- [3.0 独立登录器与默认配对（2026-11-16）](#30-独立登录器与默认配对2026-11-16)
- [P25 实际客户端、自动编码和 game 登录账号（2026-11-16）](#p25-实际客户端自动编码和-game-登录账号2026-11-16)
- [2.0 发布包（2026-11-16）](#20-发布包2026-11-16)
- [PVF 缺失模板按语义兼容（2026-11-16）](#pvf-缺失模板按语义兼容2026-11-16)
- [jbz69 PVF 启动修复（2026-11-16）](#jbz69-pvf-启动修复2026-11-16)
- [按指定参考重排 GUI（2026-11-16）](#按指定参考重排-gui2026-11-16)
- [GUI 应用初始化状态（2026-11-16）](#gui-应用初始化状态2026-11-16)
- [原版 relay 配置容量（2026-11-16）](#原版-relay-配置容量2026-11-16)
- [STUN 历史 TLS 站点与 ELF 清单（2026-11-16）](#stun-历史-tls-站点与-elf-清单2026-11-16)
- [GUI 键盘操作修复（2026-11-16）](#gui-键盘操作修复2026-11-16)
- [长路径实例修复（2026-11-16）](#长路径实例修复2026-11-16)
- [当前客户端实际启动（2026-11-16）](#当前客户端实际启动2026-11-16)
- [Frida 热加载与旧实例升级（2026-11-16）](#frida-热加载与旧实例升级2026-11-16)
- [原版安全组件诊断（2026-11-16）](#原版安全组件诊断2026-11-16)
- [game/Frida 信号与文件映射（2026-11-16）](#gamefrida-信号与文件映射2026-11-16)
- [DBMW/manager 停服修复（2026-11-16）](#dbmwmanager-停服修复2026-11-16)
- [robust mutex 退出恢复（2026-11-16）](#robust-mutex-退出恢复2026-11-16)
- [proc maps 生命周期（2026-11-16）](#proc-maps-生命周期2026-11-16)
- [P5/P6 交付链历史脚本结果（2026-11-16）](#p5p6-交付链历史脚本结果2026-11-16)
- [eventfd 与插件路径（2026-11-15）](#eventfd-与插件路径2026-11-15)
- [完整资源目录（2026-11-15）](#完整资源目录2026-11-15)
- [ELF 诊断实现进度（2026-11-15）](#elf-诊断实现进度2026-11-15)
- [当前 GUI 工作流阶段（2026-11-15）](#当前-gui-工作流阶段2026-11-15)
- [P1 GUI 布局阶段](#p1-gui-布局阶段)
- [仓库清理](#仓库清理)
- [上轮目录与构建整理](#上轮目录与构建整理)
- [当前回归入口](#当前回归入口)
- [历史实测范围](#历史实测范围)
- [未完成事项](#未完成事项)
- [P20 历史 jbz69 PVF 对比（2026-11-16，修复前）](#p20-历史-jbz69-pvf-对比2026-11-16修复前)
- [Windows 库函数替代实验（2026-11-16）](#windows-库函数替代实验2026-11-16)
- [历史路径与来源对应](#历史路径与来源对应)
- [relay 并发描述符故障定位（2026-11-16）](#relay-并发描述符故障定位2026-11-16)
- [本阶段回归（2026-11-17）](#本阶段回归2026-11-17)
- [原版 Linux 与 Windows 同机对照（2026-11-18）](#原版-linux-与-windows-同机对照2026-11-18)
- [Robot 摆摊位置、后台运行与 GM 随包（2026-11-18）](#robot-摆摊位置后台运行与-gm-随包2026-11-18)
- [glibc TLS 原子比较交换（2026-11-18）](#glibc-tls-原子比较交换2026-11-18)
- [大块清零后的权限缓存（2026-11-18）](#大块清零后的权限缓存2026-11-18)
- [MADV_DONTNEED 与线程栈隔离（2026-11-18）](#madv_dontneed-与线程栈隔离2026-11-18)
- [syscall 返回与日志写入开销（2026-11-18）](#syscall-返回与日志写入开销2026-11-18)
- [i386 查询直达与分解摊村庄规则（2026-11-18）](#i386-查询直达与分解摊村庄规则2026-11-18)
- [磁盘写入直达与断管信号（2026-11-18 至 19）](#磁盘写入直达与断管信号2026-11-18-至-19)
- [Robot 退出节流与 GM 在线名单（2026-11-19）](#robot-退出节流与-gm-在线名单2026-11-19)


按问题归纳的最终结论与重复实验边界见[实验知识](knowledge.md)。本文保留历史阶段，不应将中间计划或旧失败当作当前实现结论。

本文区分清理阶段、上轮目录整理和原项目历史实测。验证环境、源码/程序哈希及实际运行范围以对应 JSON 收据为准。用户已确认现有业务验证通过；下文保留各阶段的具体测试和历史故障记录。

## 发布包 PVF 占位（2026-12-07）

按用户要求，3.0.4 的 `native.zip` 保留 `home/neople/game/Script.pvf` 路径，内容为空，657 项清单及新建解压流程保持；逐成员核对其余 656 项与固定基底相同，清单及 ZIP 哈希匹配。原基底只用于构建/测试，未改写。收据位于工作区 `x/acceptance-fixes/no-default-pvf/`。

Windows 10 x64 19044 上严格构建通过。`test_gui_client.py --check-big5-repair` 的 16 项真实窗口检查通过，包含空 PVF 在启动数据库/服务前被拒绝、从客户端导入、原文件备份、冲突拒绝与回滚、直接从已验证客户端输入生成 BIG5 修复版、锁定重试、修复后置灰和独立 GM 打开；未启动测试数据库和游戏进程。最终收据为 `x/dnf-native-output/probes/20261207T033421390660Z/gui-client/receipt.json`。

`test_auction_catalog.py` 从原基底完整推导的分类关系与嵌入表一致；9562 PVF 的索引 SHA-256 为 `b4204f4721ab7003198f38278db2ec40c574f30030ddfb6e45afbab747c5295f`，与改动前逐字节相同，收据为 `no-default-pvf/catalog-test/receipt.json`。本轮未重跑完整数据库/原 ELF 生命周期，不将文件测试写成完整启停验证。

## 内存权限缓存与 600 假人负载（2026-11-19）

固定原 i386 game `da417c5e…b79979`、基底 PVF、MySQL 5.7.44，本机 Windows 10 x64
build 19044 与 WSL2 Linux 独立副本中，旧 Windows 宿主的 600 目标混合负载曾出现
30.656 秒游戏时钟滞后，Linux 对照为 1.039 秒。退出栈采样和独立诊断宿主定位为
临时 4 KiB／132 KiB 的 mmap、munmap 清空全部权限缓存，反复查询未变化的大私有内存池。
本轮将缓存失效限制到映射、保护、丢弃和 brk 实际涉及的重叠范围，保留原页权限与所有权检查，
不修改原游戏逻辑、异常展开、内存内容或缓存数量。

同一自有 x86 ELF 的 320 MiB 内存池、3000 次临时分配测试，交错三次旧宿主为
4.396–4.719 秒、新宿主为 0.048–0.050 秒；这是检查热路径的专项结果，不是整服提速比例。
双架构匿名映射／权限／空洞、并发映射、共享文件及 msync、TLS、零页清零回归通过。

未插桩正式候选的真实 600 目标测试稳定 120 秒，保持 596–600 在线，商品摊最多 33、
分解摊 38；game 工作集约 1399 MiB、Robot 全进程树约 270 MiB，稳定段 game 约 0.207 核。
正常退出排空，本轮最大游戏时钟滞后 0.574 秒，未重现此前长时间积压。
负载随机行为和 WSL 对照不代表所有机器或裸机 Linux 的性能比例。
证据为 `../x/dnf-gm-output/evidence/store-trade/cache-range-final-load-summary.json`、
`memory-cache-diagnosis.json` 与 `../x/dnf-native-output/memory-cache-range-benchmark-20261119/receipt.json`。

## GM 入口、客户端同步与实例密钥（2026-11-19）

Windows 10 x64 build 19044 实际 Win32 窗口回归覆盖主界面打开独立 GM、客户端文件夹选择、
导入 PVF 与非默认客户端私钥、缺失密钥补默认配对、旧 PVF 备份核验、重新同步、外部文件
变化后的指示灯、非法密钥拒绝、提交中途文件被锁后的逆序恢复，以及重开后记住目录。
源客户端保持只读；文件夹夹具不启动 game 或数据库。
当前与 125% DPI 布局检查通过，新增控件无重叠或溢出，后台核对期间关闭窗口正常。
证据为 `../x/dnf-native-output/probes/20261119T084009417311Z/gui-client/receipt.json` 与
`20261119T084009420270Z/gui-layout/receipt.json`。

另从固定 ZIP 实际创建新实例、初始化并正常停止 MySQL；未启用 Robot 前，game 已具备与
登录器逐字节相同的默认密钥对。初始测试驱动的期望中文被管道错误编码，完成日志与文件
另行核对并正常关闭窗口，记录在 `20261119T083042577598Z/initial-game-keys/verified-receipt.json`。
新实例冷副本上的完整 Robot GUI 回归通过：开关即时保存、密钥自动发现、资源详情、Web/API、
创建账号、原游戏登录／移动／退出、两个拍卖服务重建与重新接管、内存补丁回读、正常启停和
重新打开。源数据库哈希不变；证据为 `20261119T083304/gui-robot/receipt.json`。

## 原版摆摊交易的双平台对照（2026-11-19）

固定 i386 game `da417c5e…b79979`、固定基底 PVF、MySQL 5.7.44，Windows 10 x64 build
19044／Native x86，与 Ubuntu 22.04.5／WSL2 Linux 5.10.16.3 独立测试副本。
生产 Robot 负责卖家，外部独立协议买家实际进入摊位并购买；两端均完成买 3 个、超量拒绝、
购买余量 997 个、售罄后拒绝、正常退出与重登。商品数量、买家金币、卖家 4% 手续费和
持久化一致，目标账号相关行均从已验证快照恢复。
金币核对使用 `inventory.money`；早期探针误用 `coin` 及仅补齐 8 字节加密块的失败保留，
纠正探针后分别记录通过，没有据此修改产品。该结果不代替图形客户端点击购买验收。
证据为 `../x/dnf-gm-output/evidence/store-trade/windows-money-column/`、`linux-transaction/`。

## GM 独立桥接（2026-11-19）

桥接源码迁入独立 GM 项目，字节不变；Native 移除内置脚本和自动安装、读取 GM 资源的逻辑。
在 Windows 10 IoT Enterprise LTSC 2021 x64 build 19044 的独立副本中，
新版控制台在缺少 GM 脚本、配置及入口时正常初始化原 game，未创建或改写这些文件。
按 GM 简短指南部署导出脚本后，完成 13 项实际 GM 控件／生产数据入口检查，
包括能力失效／恢复、禁止在线 SQL 回退、在线原接口存档与离线修改；导出窗口另通过 6 项检查。
两项目均以告警即错误构建，GM 内置自检全部通过。本轮没有新增 Linux 或图形客户端验收，
具体范围见独立 GM 的 `docs/audit.md`。
证据位于 `../x/dnf-gm-output/evidence/gm-capabilities/`：
`windows-independent-final-v5.private.json`、`bridge-export-ui.json` 和 `native-independent-boundary/`。

## 泡点点券入账与游戏缓存刷新（2026-11-19）

沿用下节固定原 ELF、PVF、DP2、MySQL 5.7.44 及 Windows 10 x64 build 19044／
Ubuntu 22.04.5 原版 Linux 独立对照副本，Linux 仅作已授权的比较环境。
两端基线均复现：GM 泡点将账单余额从 12345/23456 增至 12446/23658，
等待 10 秒游戏原 getter 仍为旧值；原客户端余额请求能重新加载正确值。
这是两端共有的 GM 与游戏缓存同步缺陷，不能归为 Windows 字节差异。

新增 v6 只请求原游戏重新加载已提交账单，不再发放或直接写缓存。
两端均通过点券／赠送点券单独和组合奖励、同账号六并发无丢失增量、
入队失败整笔 SQL 回滚、回执失败后已入账但明确未确认且不重放、
故障移除后继续发放、退出重登及离线奖励下次登录加载；无关复活币保持。
原游戏缓存、SQL 与 Robot 实际收到的余额通知一致，四组通知的解密正文逐字节相同。

Windows 真实 GM 窗口通过泡点控件应用、实际入账及回执故障自动停用。
同时修正自动停用后复选框仍勾选的问题，保留未应用的编辑状态；
配置、复选框和实际停止均已核对，停止后没有重复发放。17 项既有泡点数据层回归通过。
两端测试账单行均由可验证备份精确恢复；独立诊断 Robot 和余额探针不进入交付。

证据、原接口反汇编、完整备份与测试收据位于
`../x/dnf-gm-output/evidence/online-cera/`，正文对照入口为 `packet-parity.json`，
生产回归为 `{windows,linux}-production.private.json`，窗口回归为
`windows-ui-final-gui.private.json`，脚本为输出根的 `test-gm-cera-production.py` 和
`test-gm-cera-gui.py`。本轮不涉及图形游戏客户端商城显示或消费验收；
角色表单直接编辑点券仍要求离线，没有将泡点刷新能力外推到其他修改入口。

## QP 在线通知与扩展数据存档（2026-11-19）

沿用下节同一固定原 ELF、PVF、DP2、MySQL 5.7.44 及 Windows Native／原版 Linux 独立副本。
QP 与 SP/TP 的字段宽度不同：原 `sendCharacQp` 使用 32 位 QP，随后发送 16 位重置次数和单字节模式。
Windows 原接口实验的 90000、123456、2147483647、零值均在内存、SQL 和实际通知中保持一致，
退出重登仍为 90000。因此保留原 GM“满 QP”90000 的目标，不套用 SP/TP 的 65535 上限。

GM 新增独立 v5 命令，原 `CUser::setQuestPoint` 标记扩展数据修改并通知客户端，
`UpdateData` 沿用原 QP 扩展模块保存路径；SQL 确认目标后才报告成功。
两端均通过原内存读回、实际解密通知、SQL、零／32 位上限、错误目标和越界拒绝、
十条跨 v1–v5 混合命令、重复 token、失效命令、重登及强制存档失败恢复。
非零重置次数与任务碎片保持；其余已购买属性列与备份一致。技能行和其他测试数值均恢复。

两端真实 Windows GM 窗口的“满 QP”按钮通过 17→90000、实际通知与完成回执；
Linux 为 Windows GM 连接原版 Linux。两端该通知的解密正文逐字节相同。
离线生产数据层在严格／非严格 SQL 模式下通过懒建、零值／上限、重复执行、
属性／重置次数／碎片保留、错误归属、删除角色和在线拒绝；v4 技能点回归也通过。

本阶段 Robot 生产代码与运行文件未改，真实协议测试使用上一阶段已修正加密的 Robot。
原 ELF 未修改；独立诊断和被动采集不进入交付。证据、备份和恢复收据为
`../x/dnf-gm-output/evidence/online-qp/`，可重跑脚本在同级输出根的
`test-qp-primitive.py`、`test-gm-online-qp.py` 和 `test-gm-online-qp-gui.py`。
报文与 GM 窗口验证不代替图形游戏客户端 QP 显示和实际购买属性的验收。

## SP/TP 在线存档与 Robot XTEA（2026-11-19）

沿用下节同一原 ELF、PVF、DP2、MySQL 5.7.44 和 Windows 10 x64 build 19044／
Ubuntu 22.04.5 原版 Linux 独立对照副本。原接口实验确认四组技能点在通知中均占 16 位：
90000 在内存与数据库保持原值，实际报文却为 24464；65535 和零值可以完整传输。
GM 一键改为 65535，新增独立 v4 队列。通过原可写技能访问器标记脏数据，
调用 `set_remain_sp/send_skill_info/UpdateData`，核对四组 SQL 后才完成；不修改 ELF。

两端通过四组不同值、零／上限、越界拒绝、错误归属与当前角色、八条跨 v1–v4 混合命令、
重复 token、过期与失去宿主、退出重登和已学技能／指令保留。
注入技能存档失败后，内存改变、SQL 未变，GM 明确报 `save_unconfirmed`；移除触发器后恢复成功。
两端真实 Windows GM 窗口的“满 SP/TP”按钮通过四组 17/18/19/20→65535 及完成回执；
Linux 测试是 Windows GM 连接原版 Linux。所有测试角色改动已精确恢复。

被动接收实际通知时发现 Robot 公共 XTEA 实现错误：加密轮次的 sum 更新顺序不对，
且 Go 中 `+` 与 `^` 同级，缺少括号改变了带密钥表达式。修复后，实际非零会话密钥的通知
可正确解码四组数值。原 ELF CTEA 接口在两端给出相同固定答案：零密钥／零块为
`dee9d4d8f7131ed9`，密钥字节 00..0f／明文 ABCDEFGH 为 `497df3d072612cb5`；
Robot Windows 与 Linux 编译的加密回归通过。算法修复为公共实现，不引入平台分支。

初始技能报文长度差异来自测试角色多学了一个技能；以备份恢复方式统一技能行后，
两端实际通知解密正文逐字节相同。该结论仅覆盖本次技能报文，未将其外推到所有协议，
也不代替图形游戏客户端技能界面的显示验收。
证据、备份、失败首轮和恢复收据位于 `../x/dnf-gm-output/evidence/online-skills/`；
同级输出根保留 `test-gm-online-skills.py`、`test-gm-online-skills-gui.py` 和
`test-skill-packet-parity.py`。早期测试器误读旧响应和过早查询心跳的问题已修正，失败记录保留。

## 补满疲劳的字段语义与在线存档（2026-11-19）

更正旧 GM 实现：本项目固定原 ELF 的 `charac_stat.fatigue` 表示剩余疲劳，
并非已消耗疲劳；清零会耗尽疲劳。独立原接口实验将基础疲劳设为原上限、清除 used，
实际 SQL 存为 156／0，退出重登仍为 156。早期实验收据因错误预期 SQL 为 0 而失败，
保留原结果，不以它证明旧判断正确。

生产实现新增独立 v3 命令，原游戏读取当前基础与额外上限、设置疲劳并清除 used，
调用原 `SendFatigue/_SaveCharacData` 后核对数据库三个字段才完成；与 v1／v2 按账号串行。
离线写入基础剩余疲劳为该角色上限，保留额外疲劳；拒绝错误归属、无效上限及缺失 stat，
不会仅改 `charac_info` 就声称补满。

沿用下节同一原 ELF（SHA-256 `da417c5e65918f655afcddb6edfdaf2fa1e77b2f208e5aa397f021fa23b79979`）、
PVF、DP2 与 MySQL 5.7.44，在 Windows 10 x64 build 19044 Native x86 宿主及
既有 Ubuntu 22.04.5／WSL2 5.10.16.3 对照副本中均通过：
在线基础疲劳 13→156、used 13→0、原接口内存读回、SQL 确认、重复补满、
疲劳／金币／复活币六条混合命令、错误当前角色与账号拒绝、重复 token 不重放、
过期与失去宿主的命令结束，以及退出重登保持。
两端注入原 stat 存档失败时，SQL 保持旧值、内存已改变，GM 明确报 `save_unconfirmed`；
移除触发器后再经原游戏接口保存成功。两端真实 Windows GM 窗口点击“补满疲劳”
通过基础 17→156、used 归零与完成回执；Linux 为 Windows GM 远程连接原服务，非 Linux GUI。

在线额外疲劳原上限在本次账号中为 0，仅验证这一在线组合；离线独立数据测试额外疲劳 7 保持不变。
本次未声称图形游戏客户端疲劳条或其他 PVF／会员额外疲劳组合已通过。
备份、测试恢复收据、失败首轮及原接口反汇编在仓库外
`../x/dnf-gm-output/evidence/online-scalars/`；可重跑脚本为同级输出根下
`test-gm-online-fatigue.py`、`test-gm-online-fatigue-gui.py` 和 `scalar_probe_io.py`。
首轮 GUI 测试框架返回值及回执等待问题、Linux 文件交换路径问题已修正，失败记录仍保留。

## GM 在线金币与混合存档（2026-11-19）

在 Windows 10 x64 build 19044 的 Native x86 宿主，以及已授权的独立 Linux 对照副本
（Ubuntu 22.04.5、WSL2 5.10.16.3）运行同一原版 game，SHA-256 为
`da417c5e65918f655afcddb6edfdaf2fa1e77b2f208e5aa397f021fa23b79979`。
两端使用相同 PVF、市场索引、DP2 和同一份 GM helper，MySQL 5.7.44；
GM 为 Zig 构建的 Windows x64 程序。Linux 仅供对照，不属于 Native 交付或性能外推依据。

两端通过原游戏实际登录、金币设置／清零／增量、六并发累加、金币与复活币交替保存，
并从命令回执中的内存原值、数据库及退出重登确认一致。超出有符号范围、原游戏金币上限、
错误账号或当前角色均拒绝，余额不变；重复 token 不重发，过期和失去宿主的命令明确结束。
强制原游戏存档失败时返回 unknown／save_unconfirmed；移除测试触发器后，通过原游戏接口
确认内存仍保留已应用值，再恢复并正常退出，没有伪造回滚。

两端真实 GM 窗口分别通过三次快速增加金币累计 3000 万、三次增加复活币累计 300、
输入框设回原值，以及零占位符切换焦点不误清余额。每端另通过 4 项针对性数据回归
（含两种 SQL 模式下的金币／复活币边界）和 2 项既有窗口回归；Linux 额外通过当前角色
复活币泡点与六并发增量。以上为真实 Robot 协议登录与原游戏接口验证，客户端图形界面的
余额显示仍列入后续人工路径。

最终组包另外使用包内 GUI、宿主、Robot 和 GM 实际启动并通过窗口回归，
核对 Robot 主进程及 Web 子进程均来自包内路径；未知 v2 操作明确拒绝且余额不变。
测试实例原有的 Robot 构建目录覆盖项已备份并移除，仅用于验证包内默认模块。

测试账号、触发器及临时记录均恢复，具体收据与脚本在仓库外
`../x/dnf-gm-output/evidence/online-money/`、`../x/dnf-gm-output/test-gm-online-money.py`
及 `test-gm-online-money-gui.py`；原 ELF API 反汇编摘录和构建哈希同目录留存。
`attempt1-windows.private.json` 是未等待 Robot 释放收尾的首轮测试，保留为失败现场；
最终结论取 `windows.private.json`、`linux.private.json` 和各 GUI 收据，不覆盖首轮结果。

## TCP 预挂接收候选的取舍（2026-11-19）

在 Windows 10 x64 build 19044、LLVM-MinGW 20261104 上，独立实现并构建了双架构
接收候选：每个 TCP socket 使用 64 KiB 有界缓冲、预挂 WSARecv、线程池通知，
统一向 read、poll、select 和 epoll 提供已接收数据。正常关闭前取消并排空接收，
避免将 FIN 错变为 RST；SO_ERROR 不消费缓冲中的有效载荷。

最终候选通过单次非阻塞收发、pipe/socket epoll、FIN/RST 及终止错误检查。
新增同一批 i386/x86_64 ELF 在 Native 与已授权 Linux 对照中，
分别检查延迟 250ms 读取的 4 KiB 复位数据、分三次发送的 48 KiB 复位数据、
256 KiB 正常关闭与缓冲回绕，以及 accept 后预挂接收；这些候选场景均通过。
但将接收选项设为 256 KiB、发送 128 KiB 后复位，候选仍仅保留 64 KiB，
Linux 保留完整数据。单次预挂接收的成功不能证明持续收包与缓冲满时的语义完整。

另用独立静态 ELF、600 条 TCP 连接、64 轮各 256 字节双向校验，对同源基线与候选
交错执行三轮。以下为每组中位数，CPU 为宿主进程 CPU 时间；这不是 game/Robot
负载或裸机 Linux 性能结果：

| 架构 | 基线/候选耗时（秒） | 基线/候选 CPU（秒） | 基线/候选私有内存（MiB） | 基线/候选句柄 |
| --- | ---: | ---: | ---: | ---: |
| i386 | 0.736 / 0.843 | 0.734 / 1.266 | 26.68 / 72.16 | 685 / 3296 |
| x86_64 | 0.448 / 0.560 | 0.438 / 0.969 | 26.91 / 68.15 | 668 / 3254 |

决定不采用此候选：未解决缓冲满后的复位数据丢失，且增加 CPU、内存和句柄成本。
候选源码、补丁、构建收据、双宿主结果和负载结果保存在仓库外
`../x/dnf-gm-output/evidence/receive-integration/`，其中 `decision.json`
记录来源哈希，`load-receipt.json` 保留逐轮数据。运行时源码已恢复到候选前的
`14ce7c8`；正式包没有替换成该候选，不宣称 TCP 缺口已修复。

保留 `tests/test_net_buffered.py` 作为回归入口：默认检查正常关闭的大包，
`--buffered-reset` 加测已知失败的延迟复位数据，`--probe-limits` 再加大包复位；
两项开关的失败均按真实结果报告，不变更期望值掩盖丢失。可用 `--linux-distro`
执行同一 ELF 对照。后续需先解决缓冲所有权与流控，再验证共享完成通知的成本，
不把当前线程池候选继续堆入服务热路径。

## x64 TLS 跳板并发分配（2026-11-18）

直接 FS 指令夹具最终定位到 `tls.c`：多个线程在 VirtualQuery 后抢同一空地址，
VirtualAlloc 失败的线程按过时的空闲区域长度前进，跳过整片仍可用的近地址空间，误报不支持 TLS。
现在仅对地址冲突前进一个分配粒度后重新查询；其他分配错误仍明确失败。
该错误的 fprintf 又触发 MSVCRT `_write` 内部按 Windows TEB 栈界限探测已切换的 guest 栈，
出现 0x80000001/0xc0000005，掩盖前一错误；TLS 失败分支改用已有的直接内核日志机制。
没有忽略异常、禁用栈探测或改写原 ELF。

Windows 10 x64 build 19044、LLVM-MinGW 20261104：相同 x64 FS 夹具旧宿主 12 轮中
8 轮通过、4 轮异常；新宿主连续 100 轮全部通过。修订的 `test_clone_parallel.py`
同时核对 ARCH_GET_FS 与直接 FS 读值，双架构 Native/Linux 各十轮通过；TLS/标志/跳转和 futex 回归通过。
新增未初始化 TLS 夹具在双架构明确记录原因并退出 126，不以宿主异常代替兼容缺口。
证据为外部 `tls-allocation-before-after.json`、`clone-parallel-fs-final.log`、
`tls-allocation-tls-with-missing.log` 和调试器的 `fs-diagnostic/failure-stack.json`。
最终包另通过原版 channel 挑战及分包/合包、relay 双向转发和未登录拒绝、x64 STUN 五个响应、
原 game 六并发增量/当前角色泡点/存档恢复，并完成整套正常停服；证据为同目录 `tls-allocation-*.log`。
此项修复此前记录的并发 FS 故障，不外推为任意 TLS 指令或所有 CRT 错误路径已验证。

## GM 在线保存与真实界面（2026-11-18）

固定原 game、stock PVF、MySQL 5.7.44、DP2，在 Windows 10 x64 build 19044 的 Native
与已授权 Linux 对照（WSL2 5.10.16.3 / Ubuntu 22.04.5，私有 glibc 2.17）上联调。
这不是裸机性能对照，也不代表任意 ELF 版本。Windows GM 使用 Zig 严格构建，连接两端独立数据库。

两端实际通过在线复活币 17→40→42、SQL 保存、正常退出重登、重复 token 不重放、
错误 CID 拒绝、六个并发增量全部累加、仅在线泡点只奖励当前角色、离线溢出及错误归属拒绝。
真实 GM 界面在两端原游戏在线时连续三次“+100”，实际累计 +300，再设回原值；
其他缓存数值保持置灰。该路径还发现并修复了搜索仅覆盖初始列表、编号被界面过滤、轮询覆盖搜索的问题。

两端原游戏的保存失败注入也通过：触发器拒绝原游戏 coin 存档，GM 报部分提交且结果不确定，
其他账号奖励如实保留，不伪称回滚；解除故障后用同一游戏接口恢复内存和存档。
在线账号的多角色范围与非当前角色在提交前拒绝，过期 pending、旧 owner 及丢失 worker 的命令不重放，
且后续新命令可执行。测试临时数据与触发器均恢复。

证据位于 `../x/dnf-gm-output/evidence/`：`gm-online-{windows,linux}.private.json`、
`gm-online-extra-{windows,linux}.private.json`、`gm-online-gui.private.json`、
`gm-online-save-failure.private.json`、`gm-online-save-failure-windows.private.json`、
`gm-online-boundaries-{linux,windows}-v3.private.json`。Linux 最终数据层 18 项通过，
包括多角色预检查、零增量和归属守卫；两端均正常停服。Linux 测试入口按原哈希恢复，测试队列表保留于已停独立库供诊断。
诊断和账号数据不提交。此节取代下文早期实验中“桥接仍在开发”的阶段性结论；
保留历史失败的实际范围，不将在线复活币通过扩展为所有缓存字段均支持在线修改。

## 并发创建线程的槽竞争（2026-11-18）

独立 game 的原版线程与 luv worker 同时创建线程时，两条进入日志出现相同 TLS，随后异常退出。原来的空槽检查与 CreateThread 写入句柄之间没有预留，可能被另一父线程选中。现以原子比较交换预留，失败时释放。

Windows 10 x64 build 19044、LLVM-MinGW 20261104：`tests/test_clone_parallel.py` 每轮由 24 个父线程同时创建 24 个子线程，检查 TLS 基址/内容、线程 ID 和 clear-tid 退出。修复前 32 位复现 TLS 不符；修复后双架构各十轮通过，同一 ELF 在 Linux 对照各十轮通过。x64 TLS 基址通过 ARCH_GET_FS 核对。既有双架构 TLS、futex 和原版 glibc robust mutex 回归通过。证据位于 `../x/dnf-native-output/clone-parallel-final.json` 及 `../x/dnf-gm-output/evidence/clone-*.log`。

使用 32 位修复宿主的独立整套服务正常启动，实际 GM 复活币修改完成内存读回、SQL 保存、退出重登、错误角色拒绝及重复 token 不重放检查。当时在线桥接仍在开发，最终接入结果见上节。扩展夹具中另行发现的 x64 并发 FS 异常现已定位并修复，见本文开头的 TLS 跳板分配记录；不把旧 ARCH_GET_FS 检查当作直接指令验证。

## 单次非阻塞收发与真实 LuaSQL（2026-11-18）

GM 在线桥接的实际准备实验发现，自带 LuaSQL MySQL 驱动的 `pvio_socket_read`
调用 recv(MSG_DONTWAIT)，宿主原先返回 ENOSYS，导致 MySQL 握手失败。库身份为
`fdcb3167ae382e07e93a4735bce4dfd1048746aa46df45f46ebeb8f6111fc39b`。
现保持 Winsock 非阻塞，由兼容层按 guest 调用模式等待真实就绪；原 ELF 和插件不变。

Windows 10 x64 build 19044、LLVM-MinGW 20261104，以下检查已通过：

- `tests/test_net_nowait.py --linux-distro DNF-Compare-20261118`：同一批双架构 ELF
  共八个场景在两端通过。同连接另一线程持续阻塞读取时连续 32 次 DONTWAIT 不干扰它；
  发送缓冲区满时返回 EAGAIN，实际接收字节数与成功发送总数完全相同；UDP 空收、
  单次发送和有数据接收正确；F_SETFL 切换后非阻塞空 accept 返回 EAGAIN，恢复阻塞后
  等待真实连接并完成双向收发。F_GETFL 核对 guest 模式及 accepted fd 的阻塞默认值。
- `tests/test_net.py` 的双架构四轮 TCP、部分读取、poll、100ms 超时及 linger 通过；
  `tests/test_net_closed.py` 原有 42 个场景在两端通过。双架构 epoll、poll、并发关闭
  select 与 TCP FIN/RST 就绪回归通过。
- 独立原 game 的 luv.new_work 后台线程使用实际 LuaSQL 建连，并逐字节核对十次
  1 MiB 查询结果，未使用替代数据库驱动。初次配置把游戏加密密码当作明文的失败保留；
  改用副本的有效数据库连接后通过，不把认证失败归为宿主网络缺口。
- 同一副本完成原 game 单角色协议登录、移动请求和退出后，整套正常停服。
  最新 17 份服务日志无未处理异常，manager 和三个 DBMW 均完成三个原网络线程的 join。
  未再出现 socket flags 缺口；保留 Frida 的两项 inotify 回退，以及 luv 工作线程
  初始化时 prlimit64(RLIMIT_STACK) 的 ENOSYS 后回退，不能据查询成功宣称全部 syscall 完整。

原异步提交后取消的实验已撤回：专门夹具发现发送字节数不符及并发读取失败，
失败证据保留为仓库外 `../x/dnf-gm-output/evidence/dontwait-cancel-failed.json`。
最终夹具证据见同目录 `dontwait-final-io.json`、`dontwait-final-net.json`、
`dontwait-final-closed.json`；真实驱动证据为 `dontwait-original-game.private.json`。
正常停服、脚本恢复和日志核对见 `dontwait-postcheck.private.json`。独立原 relay 的
双向转发、分片/合并、UDP 断开及三轮重连也通过，原版输入和 ZIP 基底未变。
在线 GM 队列和泡点产品接入仍在进行，实际 LuaSQL 通过不代表它们已交付。

## errno 与线程清理 TLS 热路径（2026-11-18）

排空积压时，实际忙碌线程位于原 game 离场广播、断线和日志链；采样还包括
`__errno_location`、pthread cleanup 及 TLS 跳板刷新。核对原基底 glibc 2.17
指令后，在既有 x86 直接 TLS 路径支持绝对 GS 的 ADD 读取与 MOV 写入，
不更换执行框架，不修改 ELF 输入。双架构 TLS、进程信号、真实 glibc robust
pthread 回归通过；新增检查覆盖写入、CF/ZF、无关 EDX 与 TLS 基址切换。

Windows 10 x64 build 19044、固定 i386 原 game、同一 Robot 和 600 目标混合配置，
相邻两轮观察如下。两轮摆摊概率均为 30%；后一轮稳态在线 596–600。

| 项目 | 网络修复首轮候选 | 增加 errno/cleanup 直接 TLS |
| --- | ---: | ---: |
| 首次达到 550 在线 | 60.05 秒 | 60.04 秒 |
| 120 秒稳态 game CPU 时间 | 46.03 秒 | 39.80 秒 |
| 稳态最大秒级时钟采样延迟 | 0.63 秒 | 1.01 秒 |
| 排空最大时钟积压 | 40.69 秒 | 25.06 秒 |
| 自动会话排空耗时 | 55.08 秒 | 40.06 秒 |
| 稳态摆摊成功/失败增量 | 58/19 | 61/13 |

后一轮移动成功 3274、失败 0；随机行为实际工作量并非逐项相同，不将一对本地
观察写成稳定提升保证或裸机 Linux 性能。剩余 25 秒积压和摆摊失败仍需处理。
同一 TLS 夹具交错执行 12 轮、各去前两轮的中位数为 0.3184→0.1665 秒，
该夹具耗时不等于服务吞吐。网络首轮候选与随后收尾版本的差别见下一节；
最终构建另有接口回归，发布和候选哈希分别保存。
证据为仓库外 `../x/dnf-gm-output/evidence/tls-errno-service-comparison.json`、
`tls-errno-comparison.json`、`tls-errno-final.json`、`tls-errno-robust.log`。

## TCP 终止错误与线程 SIGPIPE（2026-11-18）

Windows 10 x64 build 19044、LLVM-MinGW 20261104；同一批独立 i386/x86_64 ELF
在 Windows 宿主及已授权的 WSL2 Linux 对照中执行。修复前，Linux 消费一次
ECONNRESET 后写入返回 EPIPE；Windows 连续返回 ECONNRESET，且未产生 SIGPIPE。
现按 TCP 描述符保存终止状态，恢复 EPIPE、写端关闭和当前线程 SIGPIPE；
UDP 无目标写入单独返回 EDESTADDRREQ，不套用 TCP 规则。

`python -B tests/test_net_closed.py --linux-distro DNF-Compare-20261118` 的双架构
42 个场景两端均通过：read/write/SO_ERROR 消费错误、重复及零字节写入、
MSG_NOSIGNAL、忽略/处理/默认/阻塞信号、半关闭读端保留，以及另一线程不能
抢走已阻塞的 SIGPIPE。既有 TCP/poll/超时、进程信号、TLS 及原版 relay
双向转发、分片/合并、UDP 断开和三轮重连回归通过。
收据位于 `../x/dnf-gm-output/evidence/net-closed-final-core.json`，修复前对照为
`net-closed-baseline.json`。

增加 `--buffered-reset` 会另测对端发送数据后立即 RST 的两项场景；Linux 通过、
Windows 因 Winsock 丢弃未读取数据而失败，证据为 `net-closed-final.json`。
这仍是兼容缺口，没有以 EOF 或测试预期成功替代原生收到的数据。

独立原 game 的一次 600 目标混合负载，稳态 120 秒在线 592–600，game CPU
46.03 秒、时钟最大采样延迟 0.63 秒；期间移动成功 3473、失败 0，摆摊成功
58、失败 19。排空耗时 55.08 秒、最大时钟积压 40.69 秒，仍有明显卡顿。
该轮运行配置的摆摊概率为 30%，此前 TLS 对照为 20%，不据此计算性能增益；
它用于实际运行回归。负载程序使用本次网络语义的首轮候选；随后并发状态写入
及缓冲读边界收尾的最终宿主另以接口回归核对。原始采样为
`tls-call-load-net-closed.private.json`，不把本次网络修复写成排空性能问题已解决。
该轮全部正常停服，17 份最新服务日志未发现未处理异常；game 仍保留既有
Frida 的两项 inotify ENOSYS 回退记录，详见 `net-closed-postcheck.private.json`。

## GS 间接调用性能对照（2026-11-18）

Windows 10 x64 build 19044、LLVM-MinGW 20261104、固定 i386 原 game、基底 glibc 2.17、
DP2/Frida 和 MySQL 5.7.44。按实际线程 CPU 增量选取热点线程，读取到的重复 TLS
跳板为 glibc 的 GS 间接调用。现沿用加载阶段的直接 TLS 机制支持该指令，每次读取
当前线程基址与内存中的调用目标，避免每次异常解码、重写跳板和刷新指令缓存。
输入 ELF 不变；x64 和其他 TLS 指令继续走既有路径。

双架构 TLS 夹具、同步故障及进程信号、真实基底 glibc 的 robust pthread 回归通过。
新增夹具检查调用入口的 ECX、EDX、CF/ZF、一个返回字的栈布局，并交替改变 TLS
基址及函数指针，确认没有使用过时目标。同一夹具交错运行两版宿主 12 轮，去掉
各自前两轮后的中位数从 0.2181 秒降至 0.1671 秒；这是本地夹具观察。

同一独立实例、相同 Robot 二进制与配置，仅替换宿主，两轮均以 600 为自动行为目标：

| 观察项 | 原宿主 | 新宿主 |
| --- | ---: | ---: |
| 首次达到 550 在线 | 55.09 秒 | 60.07 秒 |
| 随后 120 秒在线范围 | 592–600 | 592–600 |
| 该 120 秒内 game 总 CPU 时间 | 61.97 秒 | 46.97 秒 |
| 稳态游戏时钟最大采样延迟 | 0.67 秒 | 0.58 秒 |
| 排空时最大采样延迟 | 50.70 秒 | 40.61 秒 |
| 自动会话全部排空 | 60.05 秒 | 50.04 秒 |

稳态 game CPU 按墙钟时间归一化后减少约 24.2%。两轮登录、移动失败计数增量均为零，
摆摊失败增量仍分别为 35、32；容量检查不代表摆摊全部通过。首次上线没有加快，
排空时仍有明显积压，不据此声称达到 Linux 原生性能或全部业务问题已解决。
原始采样、两版程序哈希及包差异记录位于仓库外
`../x/dnf-gm-output/evidence/tls-call-service-comparison.json`、
`tls-call-load-*.private.json`、`tls-benchmark-package.json`、`tls-call-comparison.json`。

## Windows 兼容层与 Robot 容量验收（2026-11-18）

追加压力测试复现了带 47 个活跃摊位重开后恢复过慢；同一原 game 退出全部自动会话后，600 个用户槽位释放、游戏时钟恢复，因此没有据此认定永久用户池泄漏。纯上线也出现积压，主分派线程 700 次 PC 采样中 468 次在 Windows 内存查询。只读现场确认旧 8 项缓存反复保存同一分配的不同尾段，代码页又持续直接查询。现在缓存合并同分配、同权限、同终点的重复尾段，扩至 32 项并覆盖私有代码读取；所有权、读写权限及 VM/brk/零页失效机制保留。16 个 16 MiB 已写入匿名区、30000 次交错 `clock_gettime` 输出的夹具，三轮中位数从 1.6263 秒降至 0.2027 秒。单一大区夹具没有明显收益，不能把交错夹具约 8 倍的改善外推到整服或相对 Linux 的性能。证据为 `load-550/stall-restart-stress.private.json`、`active-stall-drain.private.json`、`active-stall-manual-control.private.json`、`profile-dispatch.private.json`、`memory-query-hotspot.private.json` 及 `memory-cache-interleaved.json`。

另一次正常停服超过 180 秒的现场，实际栈为原 `cMyTrace` 持锁期间被停服信号打断，`signal_handler → arrange_users → DisConnSig → cMyTrace` 在同线程再次等待该日志锁。已保存栈和 minidump，再仅强制释放该失败的独立测试 game，其余服务和数据库正常停止；该次仍为失败。外部 SIGUSR2/SIGTERM 现优先交给未屏蔽该信号的 guest 初始线程，屏蔽时保留其他线程接收路径。忙碌 worker／阻塞 read 的原语夹具在旧宿主双架构均错误投递并退出 55，新宿主的初始线程及屏蔽回退两种路径均通过；同步故障、嵌套帧、原 glibc 和跨架构进程信号回归也通过。证据为 `load-550/memory-cache-before-stop-deep.private.json`、`memory-cache-before-stop-forced-cleanup.private.json`、`process-signal-leader-before.json` 和 `process-signal-checks.json`。

上述宿主实测约 48.4 秒确认全部 600 角色上线，连续 60 秒保持 600，采样时钟延迟 0.08–1.06 秒；600 个登出均确认，操作约 19.0 秒。随后 599 在线、47 个摊位直接从 GUI 整套正常停止约 94.6 秒，game 阶段约 50 秒，无强制清理，见 `load-550/signal-cache-active-stop.private.json`。同轮带摊位 Web 重开虽然 Robot 主 PID 不变，但 HTTP 请求被提前关闭，因此 `signal-cache-acceptance.private.json` 整体仍为失败。已定位 Web 子进程在 `ListenAndServe` 返回后未等待 `Shutdown` 排空活动响应；Robot 已补等待，实网 HTTP 回归修复前失败、修复后连续 10 轮通过，全仓 Go 测试、Web race 及 Linux amd64 交叉编译通过，见 `robot-http-regression.json`、`robot-http-full.log` 和 `robot-http-race.log`。完整带摊位重开另存收据，不能用单测覆盖这次真实失败。

最终组合保持同一个 game 和 Robot 主 PID，分别在 596／598／595 在线、42／63／75 个活跃摊位且两类摊位及忙碌 actor 均存在时执行三次 Web 重开。HTTP 每次正常应答，重建分别约 15.555／15.549／15.572 秒；每轮恢复后连续 120 秒保持至少 550 在线，采样范围 572–600。550+ 样本中 Robot 主进程工作集 185–252 MiB，game 约 1203–1468 MiB。随后自动退出约 62.4 秒，整套正常停服约 63.0 秒，无强制清理；本轮 17 份 stderr 没有未处理异常或停服失败，仍保留两项已有 Frida inotify 回退缺口。解锁桌面后的当前 GUI 实鼠标回归通过 20 项服务提示、24 次重复点击、标题统计和日志滚轮。证据为 `load-550/http-signal-cache-restarts.private.json`、`http-signal-cache-runtime.private.json` 和 `live-ui-http-signal-cache/receipt.json`。批量重连和退出阶段仍观察到游戏时钟最多落后约 50.8 秒；稳态会恢复，不将本轮通过写成瞬时恢复或已达到 Linux 原生性能。

桌面解锁后的追加验收发现并修复邮箱对象标量未初始化。修复前，600 个实际邮箱对象中有 62 个带非零起始编号；实际 SQL 使用 `postal_id > 71238656`、`letter_id > 67109920`，购买邮件已入库却被过滤。固定原 ELF 构造函数的独立反汇编确认缺失初始化，执行内存补齐后，启动时 600 个对象的起始编号均为零。70/85 级原版方法夹具使用非零填充的对象验证标量初始化、原链表、20 格附件池和析构；双架构同步故障、sigaction、跨进程信号及原版 Gadget 拍卖保护回归通过。证据为 `load-550/mailbox-uninitialized.private.json`、`mailbox-initialized.private.json`、`probes/20261118T020953862619Z/game-rules/receipt.json`、`20261118T021251182849Z/game-rules/receipt.json`、`process-signal-checks.json` 和 `auction-guard/receipt.json`。

实际客户端以订单 13724 购买 2000 个无色小晶块；修复后领取邮件 23，重新上架为订单 99059，公开关键字搜索可见，撤回后领取邮件 25。前轮金币寄售取消的退款邮件 22 也已领取。正常登出后 SQL 核对三封邮件均为已领取、两条测试订单均移除、背包保存 2000 个物品 3037、金币 8,226,000。操作使用独立副本，先备份目标行；没有用 SQL 修改制造交易结果。收据和截图位于 `client-ready/trade-fixed-receipt.private.json`。这补齐了下文早一轮未执行的物品交易及邮件领取范围；邮件发送者和正文中的问号另属当前种子/模板链路，不能据此宣称文字编码已全面解决。

追加服务故障测试在 550+ 自动在线时，逐个核对测试进程的路径、ELF 哈希和 PID 后模拟异常退出。拍卖/寄售分别约 13.6/14.5 秒由 Robot 拉起，GUI 接回新 PID；relay 原版双向转发和 monitor 对未登录测试账号的拒绝恢复。monitor 停止时世界喊话明确失败，重启后发送恢复；此项仅证明发送链路。game 在 567 在线时退出，约 125.9 秒清空摆摊等会话，重新初始化后实际角色登录、移动、登出通过，Robot 保持响应。耗时不作为快速恢复结论，relay 协议也不等同于真实玩家组队。证据为 `load-550/service-faults.private.json`。

最新 GUI 在活动实例上经真实鼠标检查 20 项悬停、24 次重复选择、实时标题统计及日志滚轮通过，见 `live-ui-ready/receipt.json`；桌面再次解锁后使用最终邮箱宿主复验同一路径通过，见 `live-ui-mailbox-final/receipt.json`。首个夹具未取得前台焦点的失败现场另存，未改写为通过。

延长混合负载后发现新摆摊与到期收摊的并发预算不一致，600 目标在约 4.5 分钟时回落至 546 运行、51 连接中。Robot 现让两者共用已有名额，名额不足的收摊保持原摊位并下轮重试，恢复上线等实际进城后才释放名额。全仓 Go 测试、相关 actor/scheduler race 和 Linux amd64 交叉编译通过，见 `robot-store-churn-fixed/checks.json`；首次 race 缺少编译器 PATH 的失败日志保留，配置已有工具链后重跑通过。

使用最终邮箱宿主及上述 Robot 从全新 game 进程启动，600 目标混合负载连续 900.0 秒、每 15 秒采样均保持 555–599 个实际运行角色，game PID 不变。Robot 工作集 225–334 MiB，game 1448.1–1462.2 MiB；观察段新增移动 20571 次、本地喊话 6137 次、世界喊话 6183 次、成功摆摊 234 次，累计到期收摊 172 次。最终登录、移动和喊话失败计数均为零，但仍有 99 次摆摊失败，不能称所有动作零失败。随后自动退出约 146.7 秒、整套正常停服约 43.1 秒，game 从发送停止到下一服务停止约 2 秒，没有强制结束进程。证据为 `load-550/soak-store-churn-cold.private.json`、`lifecycle-store-churn-cold.private.json`；这覆盖本次干净进程路径，不覆盖下一段先前热重开的失败。

同一轮测试还记录到热重开 Robot 后 10 分钟未达到 550 运行，以及 game 正常停服超过 180 秒；后者保留全部依赖服务及数据库，没有用强制退出冒充正常停服。线程采样、连接快照和日志保存在 `load-550/restart-runtime-state.private.json`、`shutdown-game-stack.private.json`、`soak-store-churn-fixed.private.json` 和 `coldstart-store-churn.private.json`。核对目标身份后仅强制结束该独立测试 game，随后其余服务和数据库正常停止，见 `game-hang-recovery.private.json`。这些失败不能由之前的短负载和重启成功记录覆盖，当前尚未定位其完整根因。

最终另起完整实例，在 599 个实际运行角色且有忙碌 actor 时执行 Web 热重启，约 15.6 秒重建运行环境；保持同一个 game PID，重新达到并连续 60.1 秒保持 586–598 运行，移动、喊话和摆摊继续执行。随后自动退出约 140.6 秒、整套正常停服约 36.5 秒，无强制结束，见 `load-550/restart-store-churn-final.private.json`。这次复测通过，未重现上一段旧测试进程中的积压和挂起；旧失败及其根因边界仍保留，不据此推断长时间运行均无问题。

环境为 Windows 10 IoT Enterprise LTSC 2021 x64、build 19044，12 个逻辑处理器、约 32 GiB 内存；原版 game ELF 为 i686，glibc 2.17、MySQL 5.7.44，Robot 使用 Go 1.26.4、Windows amd64、无 CGO。原实例 `3333` 停库后复制到独立 `load-550/instance`，1547 个数据库文件经 SHA-256 核对，冷备份单独保留。原实例、输入 ELF、固定 ZIP 和参考目录保持只读。以下证据路径相对仓库外 `../x/dnf-native-output/`。

实际瓶颈是大块已提交可写内存上的重复 `VirtualQuery`，单个小缓冲检查约 0.80 ms；使用 8 项查询缓存后，独立大区夹具为 i686 约 0.014 ms、x64 约 0.010 ms。guest 所有权仍逐次检查，VM、brk 和零页重置在同一锁内使缓存失效，代码和文件映射保留直接查询。1 ms 睡眠实测从约 15.7 ms 降至约 1.98 ms。这些是特定原语的前后对照，不能换算为整个游戏或相对 Linux 的性能提升百分比。证据为 `load-550/memory-check-comparison.json`、`sleep-comparison.json`。

本轮另补齐 `pread64` 的独立文件位置、epoll 就绪轮转及同步内存故障的 Linux SIGSEGV 投递。双架构文件、网络、epoll、VM、并发 VM、robust mutex、入口、加载器、TLS 和进程/信号回归通过；信号夹具实际触发未映射、只读和 PROT_NONE 访问，验证 handler 修复内存或修改 PC 后恢复，已屏蔽故障仍明确退出。备用信号栈、浮点扩展状态和其他异常不在新增支持范围。根目录对应 `*-checks.json` 保留程序、脚本哈希和逐项结果。

| 范围 | 实测结果 | 证据 |
| --- | --- | --- |
| 鼠标和布局 | 19 项服务实际悬停、空白区、重复选择、焦点提示、40 轮缩放、菜单、实例选择后重开恢复通过 | `probes/20261117T232958023687Z/gui-interactions/receipt.json` |
| 键盘 | 真实消息队列的焦点、方向键、弹窗取消、实例切换和数据库生命周期通过；测试独立保存历史 | `probes/20261117T182933180873Z/gui-keyboard/receipt.json` |
| 服务及日志 | 原版辅助协议、独立启停、哈希拒绝、重启及全停；滚轮、无滚动条、跟随/暂停、编码、轮转、原版应用和 MySQL 日志通过 | `probes/20261117T233110525003Z/gui-services/receipt.json`、`probes/20261117T233400617510Z/gui-logs/receipt.json` |
| game 初始化 | 两次实际启动均经历等待和本次初始化成功，约 57.9/54.7 秒；旧 init 日志未误判，monitor/guild 原始登记成功，正常退出 | `probes/20261117T233554471187Z/gui-readiness/receipt.json` |
| GUI 资源统计 | 全进程树与 Windows CPU/工作集对照、旧父 PID 过滤、停启和无关进程排除通过 | `probes/20261117T180405626937Z/gui-metrics/receipt.json`、`probes/20261117T180116000653Z/gui-metrics-sample/receipt.json` |
| 数据库维护 | 真实备份恢复、损坏输入拒绝、SQL 失败和激活回滚、三个重命名中断窗口、包装器退出清理 mysqld 通过 | `probes/20261117T180220059196Z/mysql-maintenance/receipt.json` |
| Native 双市场维护 | PVF/订单兼容检查、索引重建恢复、货币定义、均价键和清理通过；用 trigger 令第二库删除失败后实际恢复两库；85 级/锻造 10 订单经原市场两次加载 | `probes/20261117T185437590325Z/gui-auction/receipt.json` |
| Robot GUI 接入 | 首次密钥准备、开关立即保存与市场置灰、市场重启后接回、真实角色登录/移动/登出、Robot 停启和释放通过 | `probes/20261117T184727/gui-robot/receipt.json` |
| Robot 平台功能 | 最新候选包五项服务身份识别、组队/邮箱补丁开关和恢复、六项市场补丁回读、600/601 配置边界及 Linux 脚本明确禁用通过 | `load-550/basic-ready.private.json` |
| 拍卖搜索保护 | 旧 hook 对空 CItem 调用是已定位的崩溃路径；v7 使用已有孔记录，独立原版 Gadget 夹具覆盖空/无效地址、缺失物品、30 字节边界、递归和 count 101 | `robot-guard-runtime/receipt.json` |
| 手动容量 | 最终达到并连续保持 600 在线 60 秒；额外 5 个账号未突破 600；605 个账号登出全部确认，操作约 19.9 秒 | `load-550/capacity-ready.private.json` 的对应子项；该收据整体因后续 580 混合阶段失败而为 false |
| 混合容量 | 600 目标下自动移动、喊话及两类摊位工作，连续 180.3 秒保持至少 550 在线；Robot 工作集 256–366 MiB，game 约 1556.0–1556.9 MiB | `load-550/mixed600-ready.private.json` |
| SQL 断连恢复 | 按 Robot PID、客户端源端口及 PROCESSLIST 对应关系只关闭 Robot 连接，旧连接消失、同进程新连接及实际 SELECT 成功；未重启 MySQL | `load-550/database-fault-ready.private.json` |
| 高负载重启 | 596 在线、59 个忙碌 actor 时 Web 重启，在同一 PID 内约 18.3 秒建立新运行环境；重启后实际登录、移动、登出完成 | `load-550/restart-load-fixed.private.json`、`restart-load-recovery.private.json` |
| 上线中停服 | 600 人批量上线正在连接时，从 GUI 正常停止 Robot，约 1.42 秒退出 0；game 继续运行，重开后密钥可用 | `load-550/stop-ready.private.json` |
| 危险删除 | 独立创建账号后验证 CID、UID、范围删除、邻项保留及一次性口令；删除前序列化备份和 SHA-256 复核，恢复后全部捕获行精确一致 | `load-550/delete-ready.private.json` |
| 实际客户端 | 完整独立客户端副本，经默认登录器进入 85 级角色；搜索 3 条真实“流光星陨刀”订单并重复 10 次；金币寄售 100 万金币上架、搜到自己的订单、取消成功，SQL 核对测试订单移除 | `client-ready/business-receipt.private.json` 及四张操作截图 |

容量存在明确限制：手动上线操作的首次终态只确认 414 个，随后 actor 重试才达到 600；580 目标混合阶段在 10 分钟内未能连续保持 550+，保留失败，不能以 600 目标的成功覆盖。600 混合阶段仍出现摆摊失败和登录超时，180 秒观察不是长时间稳定性保证。

高负载重启最初因摆摊清理的离线等待和同 UID 重新登录休眠未响应关闭，超过 15 秒并退出 1。现将 manager 关闭传播至这些等待、选角存档和分解摊确认；关闭返回取消错误，阻止后续数据库写入，不把取消当成已经离线。正常运行的存档和同 UID 安全等待保持。修复后高负载重启完成，但首次同步登录仍先返回 pending，后续真实运行、移动和登出另存恢复收据；因此 `restart-load-fixed.private.json` 的整体失败状态保留，不改写为通过。相关竞态和全仓测试在 `robot/race-shutdown-fixed-windows.log`、`full-shutdown-ready-windows.log`。

拍卖保护夹具的 SQL 和原函数转发是测试回调，不能代替实际客户端交易。早一轮客户端通过实际鼠标完成上述搜索与金币寄售操作，物品购买、重新上架和邮件领取由本文顶部的追加测试补齐。测试前保存目标角色、背包、邮件和寄售行备份，客户端源目录关键文件哈希前后保持一致。DirectX 窗口使用 PrintWindow 会得到黑图，实际画面改从屏幕上游戏窗口范围采集；不把截图接口黑图误记为游戏黑屏。

本轮 Robot 全仓普通测试、全仓 race，以及批量操作修改后的相关 race 通过；Linux amd64 交叉编译通过，记录位于 `robot/`。Windows 市场、组队、邮箱、进程诊断现已有平台实现；本文末尾 2026-11-17 的 `/proc` 限制是当时状态。早期 Linux 对照曾因 WSL/VirtualMachinePlatform 等待重启而返回 `WSL_E_WSL_OPTIONAL_COMPONENT_REQUIRED`；后经用户授权重启，已完成原版 Linux 实际对照，结果见本文“原版 Linux 与 Windows 同机对照（2026-11-18）”。正式产品仍在 Windows 原生运行。

正式 `../DNF-Native-3.0/` 已再次更新，根层仅主 EXE 与 resources，9 个文件与外部 `release-accepted-20261118/` 逐项 SHA-256 一致；旧文件先备份并核验，异常恢复路径核对哈希，交付收据为 `delivery-20261118-accepted.json`。交付 Robot 的业务源码和内嵌资源已与 `feature/windows-host-adapter` 的 `51264a2` 逐项哈希核对；构建收据同时覆盖 Go 源码及实际嵌入的网页、默认配置、密钥和种子资源，防止静态资源改变后误用旧二进制。邮箱修复对应 Native `0dadb1b`，两个代码提交均已推送原远程。

## P49 标题栏采样与进程编号复用（2026-11-17）

用户当前控制台的标题持续显示 `CPU -- · 内存 --`。只读检查确认服务复用了 PID 5504，两天前创建的 csrss、winlogon 仍将该编号记录为旧父进程；仅按 PID 遍历使它们及其子进程进入统计，csrss 的工作集访问拒绝（Win32 5）随后将整组结果标为失败。定时器正常运行，缺少的是父子进程创建时间校验。原始诊断留在外部 `P49-metrics-pid-reuse/diagnosis.json`。

修正先以有限查询权限读取候选创建时间，拒绝早于当前父进程的记录，再读取已确认成员的 CPU 和内存；采样时再次核对创建时间，防止查询期间 PID 被复用。没有跳过实际成员的采样错误，也没有改成只统计 GUI。

Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT 构建通过。直接调用产品采样器对用户当前树只读检查时，正常快照和测试内注入的旧 csrss 父 PID 关联均连续返回数值；测试不修改目标进程及系统父子关系。收据为 `../x/dnf-native-output/probes/20261117T075300672527Z/gui-metrics-sample/receipt.json`。独立副本的完整 GUI 资源专项通过真实 MySQL、双架构服务负载、Windows CPU/工作集对照、退出、重启、无关进程排除及正常关闭，无强制清理或运行时异常；收据为 `probes/20261117T075406461421Z/gui-metrics/receipt.json`（同一输出根）。

正式 `../DNF-Native-3.0/` 仅更新 GUI，全部八个文件与本轮包一致；备份及交付收据保留在外部 `P49-metrics-pid-reuse/`。用户实例不作操作，正常停服后重开控制台生效。

## P48 大块清零与常驻控制台内存优化（2026-11-17）

P47 对用户正在运行的实例作只读采样，工作集总计 4859.2 MiB，bridge 1335.7、channel 1303.1、game 920.2 MiB；18 个隐藏 conhost 合计 187.3 MiB。完整采样与各进程大块分配保留在外部 `../x/dnf-native-output/P47-memory-profile/receipt.json`。固定原 ELF 反汇编确认 bridge、channel 的 `TMemoryPoolStatic<TCPUser,1000>::startup` 各分配 0x4e217704 字节并构造 1000 个对象；每个对象有两块 655360 字节的环形队列，构造时调用原 `memset` 清零。并非先前怀疑的匿名 mmap 分配器主动触碰所有页面。

本轮按 C 清零语义独立实现私有匿名零页重置，未缩小池容量、改变协议或修改输入 ELF。Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT、基底 glibc 2.17、MySQL 5.7.44 下，固定原 ELF 与相同配置的前后协议测试实测：

| 模块 | 原工作集 | 优化后工作集 | 减少 | 实际检查 |
| --- | ---: | ---: | ---: | --- |
| bridge | 1335.4 MiB | 92.5 MiB | 1242.9 MiB | 数据库版本差异/一致响应、分片及合并请求、四次脚本原文响应、自然退出 |
| channel | 1303.0 MiB | 59.8 MiB | 1243.2 MiB | 负握手、32 次正响应、分片及合并请求、自然退出 |

两项合计减少 2486.0 MiB（2.43 GiB）物理驻留；私有提交量基本保持原值。bridge 使用私有种子数据库副本 `127.0.0.2:3306`，channel 使用独立端口 47101，没有操作用户的 `127.0.0.1:3306` 或占用其服务端口。对比收据为外部 `P48-memory-optimize/bridge-baseline.json`、`bridge-optimized.json`、`bridge-comparison.json`、`channel-baseline.json` 及 `channel-optimized.json`。本轮未重启用户实例，不能把这两项相加推算记录为新版整套实例启动实测。

其他最终检查的收据路径相对 `../x/dnf-native-output/`：

| 检查 | 结果与范围 | 收据 |
| --- | --- | --- |
| 零页语义 | 双架构真实 glibc；48 MiB 脏匿名区减少 50327552 字节驻留，逐字节确认清零；未对齐边界、返回指针、低字节转换、重复及非零填充、可执行页回退、共享别名、文件 COW 与预加载拦截保留 | `probes/20261117T073739733495Z/zero-pages/receipt.json` |
| GUI 进程树与启停 | 真实 MySQL、x86/x64 自建负载；无常驻 conhost，CPU/内存与 Windows 计数器一致；停服、重启、正常退出及无关进程排除 | `probes/20261117T073225996214Z/gui-metrics/receipt.json` |
| 数据库 | 初始化、TLS、日志时间、读写、备份恢复及正常关闭，无强制清理 | `probes/20261117T073223300395Z/mysql-tools/receipt.json` |
| 原版 game/DP2 | 独立 Lua 时间脚本正常执行并按脚本退出 42，预加载路径保留；无 syscall/runtime 缺口 | `probes/20261117T073624850488Z/game-fixture/receipt.json` |
| 内存及文件接口 | 双架构匿名 VM、并发映射、文件映射/生命周期、rename、msync、ELF 入口/TLS 拒绝及原版 ld 加载器路径通过 | `P48-memory-optimize/` 下各专项收据 |
| GUI 布局 | 默认、最小及 125% 布局通过 | `probes/20261117T073433387080Z/gui-layout/receipt.json` |

初次零页夹具的 i686 `ftruncate` 调用遇到既有未支持 syscall 93，改用已支持的文件写入建立共享映射后完整重跑；原失败保留在 `probes/20261117T072956574488Z/zero-pages/receipt.json`。首次把短期 MySQL 客户端也设为分离进程时，其自动字符集探测产生 cp0 警告并污染 SQL 输出，GUI 专项明确失败，收据保留在 `probes/20261117T073031190713Z/gui-metrics/receipt.json`；最终仅让常驻 mysqld 分离，短期客户端保留隐藏控制台，完整专项重跑通过。

正式 3.0 目录随本轮更新；执行文件、原文件备份、包校验和交付记录在外部 `P48-memory-optimize/`，运行中的用户实例保持不动。重新启动控制台及服务使用新版。

## P46 控制台及全部子进程资源汇总（2026-11-17）

标题栏此前只采样 GUI 自身，现按用户最终要求包含当前控制台、全部服务宿主、MySQL 包装器、mysqld 及临时数据库工具。每 500ms 采样进程树，以 PID 加创建时间保留 CPU 基线，按整机逻辑处理器算力折算；内存为当前工作集之和，共享驻留页可能重复计入。退出进程移除，新进程第二次采样开始计算 CPU。其他控制台实例与无关进程不计入。

Windows 10 x64 10.0.19044、12 个逻辑处理器、LLVM-MinGW 20261104 MSVCRT、MySQL 5.7.44 下构建通过。`test_gui_metrics.py` 使用独立数据库副本与空闲端口、真实 GUI 及 i686／x86_64 自建 ELF 负载，对照 Windows 逐进程 CPU 时间及工作集，包含两层数据库进程、服务停止、重新拉起、无关进程和全部停服：

| 状态 | 标题栏 CPU / Windows 对照 | 标题栏内存 / Windows 对照 |
| --- | --- | --- |
| 仅 GUI | 0.0% / 0.0% | 10.0 / 10.0 MB |
| GUI 与数据库 | 0.0% / 0.0% | 213.1 / 213.1 MB |
| 加两项服务负载 | 16.62% / 16.61% | 354.2 / 354.2 MB |
| 停止一项服务 | 8.3% / 8.33% | 283.2 / 283.2 MB |
| 重新拉起 | 16.7% / 16.66% | 354.2 / 354.2 MB |
| 全部停服 | 0.0% / 0.0% | 10.8 / 10.8 MB |

专项收据为 `../x/dnf-native-output/probes/20261117T070000872186Z/gui-metrics/receipt.json`，全部检查通过、正常退出、无运行时异常或缺口。窗口布局及 DPI 回归通过，收据为 `probes/20261117T065851286725Z/gui-layout/receipt.json`（同一外部输出根）。初次专项等待的数据库状态文案不符，后续一次负载夹具的休眠使 CPU 未达到设定阈值；两次失败保留原收据，调整测试文案及负载为持续运算后完整重跑通过，未降低阈值。不将自建负载验证记录为原版游戏业务验收。

正式 3.0 目录仅更新主 EXE，完整八文件校验、旧程序备份及更新收据留在外部 `P46-total-metrics/`；用户运行实例保持不动，重开控制台使用新版。

## P45 本机时间与时区（2026-11-17）

原实现的 Unix 时钟已读取当前 Windows 实时时钟，但资源没有 `/etc/localtime` 或 zoneinfo，原版 glibc 默认按 UTC 格式化本地时间；MySQL 5.7 错误日志也默认 UTC。本轮为 ELF 默认注入 Windows 时区规则，MySQL 的 SQL 默认时区和日志统一指定 SYSTEM，GUI 继续使用原有本地时间。没有修改 Windows 时钟、原 ELF、资源 ZIP、历史日志或现存数据。更新后重开控制台并正常重启服务生效。

环境为 Windows 10 x64 10.0.19044（本机中国标准时间 UTC+08:00）、LLVM-MinGW 20261104 MSVCRT、基底 glibc 2.17、MySQL 5.7.44。以下收据路径相对 `../x/dnf-native-output/`，仅记录本轮实际范围：

| 检查 | 结果与范围 | 收据 |
| --- | --- | --- |
| 双架构时间 | i686／x86_64 原版 glibc 的 localtime/mktime 与 Windows API 对照；本机、太平洋、尼泊尔、豪勋爵岛及禁用夏令时；100 个固定时刻涵盖转换边界；当前实时时间戳、单调时钟、32 项显式环境保留 | `P45-system-time/timezone-final/receipt.json` |
| 数据库 | 新实例初始化、TLS、SQL 当前时间与日志本地偏移、字节读写、备份恢复及自然关闭 | `probes/20261117T063212240864Z/mysql-tools/receipt.json` |
| 实际原版输出与 GUI | 原版 game 启动日期、Lua os.time/os.date、DP2 日志；独立旧配置实例的 SQL、GUI 控制台和实际 MySQL 日志；正常停库退出 | `P45-system-time/clock-integration-receipt.json` |
| ELF 基础回归 | 两架构入口、syscall、TLS 拒绝及 x64 redzone | `P45-system-time/entry-checks.json` |

原版 game 实测输出 `2026-11-17T14:34:55+0800`，MySQL SQL 为 `2026-11-17T14:34:57`，日志为 `2026-11-17T14:34:56.788752+08:00`，均与 Windows 一致。转换规则仅限当前 Windows 周期规则，未提供跨年份历史时区表；显式 TZ 仍优先。测试不更改 Windows 系统时区。

首次时区测试修正了开发夹具所用枚举 API 的 SDK 版本声明；数据库时间断言改为直接从原日志字节读取 ASCII 时间戳，避免非 UTF-8 本地诊断触发解码错误，完整重跑通过。全服务日志专项因当前用户实例占用 3306，在身份检查阶段明确拒绝；保留 `probes/20261117T063236816226Z/gui-logs/receipt.json`，未停止或修改当前实例。随后在该专项自己的独立副本中使用空闲端口验证 GUI／MySQL 时间，并以独立 game/Lua 夹具核对原版输出，不把该结果记录为全服务回归通过。

正式目录仍为 `../DNF-Native-3.0/`，八个交付文件与本轮包逐项核对一致。更新记录见外部 `P45-system-time/delivery-receipt.json`；旧文件备份在该阶段的 `previous-delivery/`，完整构建及测试现场也保留在外部目录。未结束用户进程。

## P44 插件开关间距（2026-11-17）

DP2、Frida 控件宽度由 144 DIP 分别收紧为 80、84 DIP，使文字与开关靠近；各组起点及最右侧应用按钮位置不变。Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT 构建及布局回归通过，125% 截图确认标签完整、控件不重叠。收据为 `../x/dnf-native-output/probes/20261117T061910936836Z/gui-layout/receipt.json`；正式 3.0 目录已更新主 EXE，资源不变，校验记录位于外部 `P44-compact-switches/delivery-receipt.json`。

## P43 横排运行设置与服务菜单精简（2026-11-17）

运行设置改为一行，从左到右是等级上限、DP2、Frida，最右侧为统一的“应用并重启”。功能窗客户区由 880×580 DIP 收紧至 880×460 DIP，下方兼容设置和维护区同步上移。服务右键移除“查看日志”及对应命令，检查项缩短为“检查资源”，与“启动所选”“停止所选”三个四字动作对齐；选择服务仍直接切换日志。

Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT 构建通过。最终程序的布局回归通过默认、最小及 125% 主窗口布局、功能窗横排及按钮靠右对齐；交互回归通过真实原生菜单的三个命令与文案、检查写入主日志、19 服务悬停、缩放与实例记忆。测试只使用元数据副本和隔离用户配置，未启动服务或数据库。

收据为 `probes/20261117T061237477894Z/gui-layout/receipt.json` 和 `probes/20261117T061457957425Z/gui-interactions/receipt.json`，均相对 `../x/dnf-native-output/`。首轮布局断言补充 DPI 舍入的一像素容差；一次鼠标悬停超时已完整重跑。还修正了交互测试原有的空 AssertionError 被误判为通过问题：打开功能窗会生成派生脚本缓存，断言改为核对所有输入元数据原文，任何捕获的异常均判失败。旧收据保留原始 traceback，最终回归无 error 或 traceback。

正式目录 `../DNF-Native-3.0/` 仅更新主 EXE，八个文件与本轮打包收据一致；程序身份、旧程序副本及校验结果位于外部 `P43-service-menu/delivery-receipt.json`。

## P42 服务提示文案（2026-11-17）

服务卡片悬停提示仅显示功能说明，例如“游戏主服务”“拍卖行”“金币寄售”，去掉服务名称及括号。Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT 构建通过；真实鼠标交互回归通过 19 张卡片、空白区域、缩放及实例切换，使用元数据副本和隔离用户配置，未启动服务或数据库。

收据为 `../x/dnf-native-output/probes/20261117T060507345674Z/gui-interactions/receipt.json`，SHA-256 为 `8ae98ebc0497f6eb4f796d754b7b2087739bcc4123341822a24f6ce90dd0d619`。正式目录 `../DNF-Native-3.0/` 仅更新主 EXE，八个文件均与本轮打包收据一致；程序身份及发布记录保存在外部 `P42-service-tooltips/` 阶段。

## P41 统一运行设置与服务用途提示（2026-11-17）

功能窗的运行设置依次竖排为等级上限、DP2、Frida、应用并重启；移除独立插件保存按钮、运行说明及拍卖维护底部红字说明，危险动作仍使用红字按钮。等级与插件模式一次保存，运行中的 game 正常停止并重新拉起一次，其他服务保持运行；停服时保存供下次启动。原配置和需要修改的 Lua 模块备份到实例 `.mysql/runtime-settings-*`。19 张服务卡片悬停显示各自用途，空白处无提示，缩放与实例切换更新提示位置。

以下五项均使用最终交付程序通过，服务、数据库和配置变更限定独立测试副本，GUI 用户配置隔离。环境为 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT、MySQL 5.7.44；程序及收据身份见 [P41 汇总](evidence/p41-gui.json)，路径相对 `../x/dnf-native-output/probes/`。

| 专项 | 实际范围 | 收据目录 |
| --- | --- | --- |
| 布局 | 默认／最小／125% 布局、竖排及对齐、唯一应用按钮、删除的说明控件、维护两行四列 | `20261117T055633068826Z/gui-layout/` |
| 交互 | 19 卡片真实鼠标悬停、空白无提示、缩放与重开切换实例、重复点击、焦点及右键检查 | `20261117T055635116732Z/gui-interactions/` |
| 键盘 | Tab、方向键、回车、空格、取消与数据库启停 | `20261117T055649788261Z/gui-keyboard/` |
| 统一应用 | 等级 70→85→70 与 Frida→Lua→Frida 同时切换；每次仅一个新 game，其他服务 PID 不变；内存字节、插件映射、备份、三个 game 正常退出；异常 Lua 入口在停服和写配置前拒绝；月表迁移及回滚 | `20261117T055659299135Z/gui-gameplay/` |
| 插件 | 统一按钮停服保存及重开恢复、无变化禁用、Lua／Frida 实际映射、hook 与双向 RPC、DP2 关闭后 game 自然初始化、正常停服 | `20261117T055940946509Z/gui-plugins/` |

三个 game 的自然初始化等待分别为 35.348、33.114、34.252 秒；运行时异常为空，保留既有 inotify nr=291／332 缺口记录。首轮布局断言误将原生下拉框含边框后的高度等同标签高度，已改为检查顶边对齐及与下一行分离，完整重跑通过；失败收据保留在外部阶段。模拟 DPI 检查仅说明本机布局。

正式目录 `../DNF-Native-3.0/` 的八个文件与 `P41-unified-settings/package-receipt.json` 一致，本轮仅更新 `DNF-Native.exe`，旧主程序保存在外部阶段。构建、运行现场及发布记录均位于 `../x/dnf-native-output/`。

## P40 功能窗口与无滚动条日志（2026-11-17）

实例目录和服务 IP 分组留白，IP 标签在最小布局仍显示。服务工具条只保留“功能”按钮；等级下拉框、应用并重启、DP2／Frida、保存插件设置实际迁入功能窗，不保留隐藏主控件。原服务详情合并到“检查资源”，资源及所选服务信息统一写主日志；单项启停及日志仍可从右键菜单操作，启停命令与菜单共享依赖判定。功能窗保留两行摘要、兼容设置、两行四列维护操作，删除市场范围控件，固定同时处理两个拍卖库。

全部开关的轨道和圆形滑块使用 4 倍分辨率绘制后缩小，文字保持原生 DPI。日志无可见滚动条，支持鼠标悬停滚轮、高精度增量、系统滚动行数及整页设置；向上翻阅自动暂停跟随，追加日志保持阅读位置，重新开启跟随回到最新内容。

以下八项均使用最终交付 GUI 通过。环境为 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT、MySQL 5.7.44；服务与数据库测试仅修改独立副本。程序身份、检查项和收据哈希见 [P40 汇总](evidence/p40-gui.json)，路径相对 `../x/dnf-native-output/probes/`。

| 专项 | 实际范围 | 收据目录 |
| --- | --- | --- |
| 布局 | 默认／最小／125%、目录与 IP 间距、唯一功能按钮、弹窗控件及文字、无市场选择 | `20261117T052748351693Z/gui-layout/` |
| 交互 | 重复点击、缩放、鼠标及键盘焦点、Esc、真实右键检查写日志、跨重启实例记忆 | `20261117T052750444948Z/gui-interactions/` |
| 键盘 | Tab、方向键、回车、空格、取消与数据库启停 | `20261117T051721897856Z/gui-keyboard/` |
| 日志 | 无滚动条时上下滚轮、半格增量、悬停路由、暂停跟随、追加位置保持、编码／轮转及原版日志 | `20261117T051730043722Z/gui-logs/` |
| 双拍卖 | 两库同时清理／清空／重置、第二库失败后双库回滚、索引恢复、存量订单两轮原版加载 | `20261117T052127144228Z/gui-auction/` |
| 插件 | 功能窗保存及重开恢复、Lua／Frida 模块、真实 hook 与双向 RPC、DP2 关闭后自然启动和正常停服 | `20261117T052449562520Z/gui-plugins/` |
| 等级 | 功能窗 70→85→70，game 正常重启，其他服务 PID 保持，执行内存核对、磁盘 ELF 不变及月表迁移回滚 | `20261117T052754244376Z/gui-gameplay/` |
| 服务 | 真实右键启停、原版协议、哈希拒绝、在线计数、逆序停服及协调备份 | `20261117T053214078967Z/gui-services/` |

首轮拍卖的旧订单数量断言、等级专项的旧月表夹具初始化、服务专项的测试变量命名冲突均已修正并完整重跑；失败收据留在外部阶段，不改写为通过。初次布局测试写入的测试目录历史已移除，恢复当前真实实例，保留私有配置备份；布局脚本现自行隔离 `LOCALAPPDATA`。DPI 消息测试和截图仅说明本机布局，不外推到其他系统或实际多显示器。

正式目录 `../DNF-Native-3.0/` 的八个文件与 `P40-gui-functions/package-final-receipt.json` 一致，本轮仅更新主 EXE。当前运行的旧控制台未被关闭，其程序副本及替换时保留的文件位于外部阶段；重新打开正式目录程序即使用新界面。

## P39 GUI 绘制与实例记忆（2026-11-17）

重复点击服务卡片曾露出原生 LISTBOX 的选中条，现由 owner-draw 网格统一绘制，同项重复点击不再重新通知或扫描日志。缩放时批量定位控件，禁止中途重绘与旧像素拷贝，以主窗口合成绘制和同步刷新完成显示；保持原有最小尺寸和自适应布局。开关的鼠标操作隐藏焦点外框，Tab 导航保留键盘焦点提示。单服务启动依赖按用户要求保持现状。

双拍卖维护合并为一个面板，八个动作按两行四列排列，第二行全部红字；市场范围放在数据维护标题旁。顶部摘要固定两行，长路径省略并提供完整路径提示；移除底部关闭按钮，标题栏 × 和 Esc 均正常关闭，结果仍写主日志。

有效实例选择后立即将路径列表及最后选择保存到当前用户 `%LOCALAPPDATA%\DNF-Native\instances.ini`，不要求启动服务；重开恢复最后选择，其他目录仍留在实例菜单。该配置位于发布包和实例之外，测试使用隔离的用户配置目录。

环境为 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT、MySQL 5.7.44。实测及程序身份见 [P39 汇总](evidence/p39-gui.json)，收据路径相对 `../x/dnf-native-output/`。

| 专项 | 实际结果 | 收据 |
| --- | --- | --- |
| 最终交互 | 同项及交替点击无原生蓝条、鼠标与键盘焦点、Esc、只选目录后跨三轮启动保留实例 | `probes/20261117T045309403996Z/gui-interactions/receipt.json` |
| 最终布局 | 默认／最小／125% 布局、两行四列、独立范围、两行摘要、标题栏关闭 | `probes/20261117T045228622565Z/gui-layout/receipt.json` |
| 最终键盘 | Tab、方向键、回车、空格、Esc、默认取消与数据库生命周期 | `probes/20261117T045231025319Z/gui-keyboard/receipt.json` |
| 实例工作流 | ZIP 创建、默认账号、切换删除、实例锁、原版 peer 协议及 game 自然启停 | `probes/20261117T044051581355Z/instance-workflow/receipt.json` |
| 双拍卖维护 | 18 项范围隔离、索引恢复、备份回滚与存量订单两轮原版重放 | `probes/20261117T044443436802Z/gui-auction/receipt.json` |

工作流及双拍卖实测使用本轮增加合成样式与同步缩放刷新前的程序，最终交互、布局和键盘使用交付程序。实例工作流无运行时异常，保留既有 nr=291／332 诊断；game 初始化为 33.644 秒。首轮拍卖夹具使用锻造上限 8 的自带 PVF，未满足专项要求的 10；保留失败收据后，在独立副本中换为用户指定客户端 PVF 完整通过，原文件与源实例未改写。

最终程序连续缩放 80 次，对服务工具条从桌面 DC 采样 163 帧，仅出现两种完整稳定布局，未捕获交叠中间帧；脚本和收据为 `P39-gui-fixes/sample_resize.py`、`resize-screen-release.json`。此前长时间持有窗口 DC 会干扰合成刷新，已改为逐帧获取、释放桌面 DC；早期采样保留作诊断，不能当作最终呈现结论。该采样及 DPI 消息测试不外推到其他系统或实际多显示器。

正式目录 `../DNF-Native-3.0/` 的八个文件均与 `P39-gui-fixes/package-release-receipt.json` 一致，根层仅 EXE 与 `resources/`；旧版差异文件保存在同阶段 `previous-delivery/`。

## P37 两次提交审阅、回归与最新交付（2026-11-17）

审阅 `502b90c` 和 `8c2ec50` 后，恢复用户指定的拍卖维护两列四行布局；摘要只读框统一使用横条底色，维护结果只写一次主日志。在线数量改为每 500ms 查询服务 Job，并仅统计本控制器直接启动的宿主，排除 Windows 控制台辅助进程；绘制使用 UI 快照，消除后台关闭句柄时的并发读取。正常请求停服的固定原版模块返回 1 且记录 `Application Stop!` 时保持正常颜色，同时保留真实退出码；异常与超时继续标红。

用户确认现有业务验证均已通过。程序状态、详情、文档及报告中的旧业务验证标签已统一移除；界面显示实际运行和初始化状态。历史记录改为陈述具体测试范围，保留原始故障、测量及外部收据。

以下 11 类专项均通过。环境为 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT、官方 MySQL 5.7.44。收据路径相对 `../x/dnf-native-output/probes/`；每项实际使用的 GUI 哈希及结果见 [P37 汇总](evidence/p37-review.json)。完整回归在本轮修复过程中分批执行；最后的状态文字调整后，以交付程序重跑服务控制、两轮 game 初始化和布局，其他专项保留对应实测程序身份。

| 专项 | 结果与范围 | 收据目录 |
| --- | --- | --- |
| 实例工作流 | ZIP 创建双实例、默认账号、损坏拒绝、切换删除、原版 game／插件启停 | `20261117T032325249549Z/instance-workflow/` |
| 布局 | 正式目录程序；默认／最小／125% 布局，开关文字、两列四行、独立范围、主日志 | `20261117T040412275080Z/gui-layout/` |
| 服务控制 | 单项启停、真实 channel／relay／STUN 协议、哈希拒绝、停服计数、逆序停服和协调备份 | `20261117T035855993909Z/gui-services/` |
| game 就绪 | 两次初始化 36.675／35.544 秒，新日志判定、monitor／guild 注册、正常重启与停服 | `20261117T040135390179Z/gui-readiness/` |
| 键盘 | Tab、方向键、回车、空格、Esc、默认取消及数据库生命周期 | `20261117T035656590135Z/gui-keyboard/` |
| 日志 | 编码、轮转、刷新、筛选、跟随及滚动状态 | `20261117T033654589592Z/gui-logs/` |
| 数据库维护 | 协调停服、备份顺序与维护详情 | `20261117T034047609610Z/gui-maintenance/` |
| 线程停服 | manager／DBMW 网络线程创建期及稳定期停服、原版线程 join | `20261117T034146332343Z/service-shutdown/` |
| 双拍卖维护 | 18 项：范围隔离、PVF 冲突拒绝、索引来源、SQL／文件回滚、高等级和锻造存量两轮原版重放 | `20261117T034233491506Z/gui-auction/` |
| 插件 | 保存持久化、Lua／Frida 模块与双向 RPC、关闭 DP2 后自然启停 | `20261117T035443256381Z/gui-plugins/` |
| 长路径 | 创建、实例锁、原版初始化／协议、备份还原及 TLS 身份 | `20261117T034955697987Z/gui-long-path/` |

最终停服计数实际为 `15→14→13→12→11→5→4→3→2→1→0`，结束前已持续下降；正常停服截图无误红。服务专项无运行时异常或缺口；game 记录中保留既有 nr=291／332，当前 Gadget 的轮询回退路径已通过插件专项。

回归同步修正三个脚本问题：拍卖范围与结果仍读取已删除的控件，改为独立复选框和主日志；第二次停服等待可能匹配第一次的日志，增加当前卡片及控件状态条件；插件快速保存先完成、测试后取日志基线，改为点击前取基线。首次拍卖夹具缺少 auction／point、两次中止现场，以及插件等待超时的原收据均保留在外部阶段，随后分别完成完整夹具回归与插件重试。

最新运行目录为 `../DNF-Native-3.0/`，根层仅 `DNF-Native.exe` 和 `resources/`；全部八个文件与本轮打包收据逐项 SHA-256 一致。构建、回归汇总、旧程序副本和发布收据位于 `../x/dnf-native-output/P37-review-regression/`。清理旧测试输出时自动审批拒绝删除，改用可逆 NTFS 压缩，保守实测释放 35,616,489,384 字节（33.17 GiB）；原始资源、参考工程和用户实例保留原样。

## P36 隐藏控件清理与观测通道收口（2026-11-17）

主窗口最后 7 个只隐藏、从不显示的控件已删除：204 状态、218 资源文本、219 服务详情、272 服务元数据、273 就绪层级、274 维护摘要、240 日志源下拉。这些内容改存 `App` 成员（`resource_note`、`service_detail_text`、`service_meta_text`、`service_readiness_text`、`maintenance_detail_text`、`log_selected`），“服务详情”和“数据库与维护详情”两个弹窗直接由成员拼文本；日志视图的当前源由 `log_selected` 表示，日志文件菜单项仍是 `LOG_FILE_COMMAND + 序号`，窗口直接处理同一命令 id，弹窗与消息共用一套契约。

状态消息原先只写进隐藏的 204，用户实际看不到；现在统一经 `notice()`／`finish()` 追加到“控制台操作”日志，错误路径（如“该目录已有实例，请选择新的空文件夹”“服务 IP 必须是有效的 IPv4 地址”“该实例正在另一个窗口中使用”）第一次可见。服务退出时日志同时记录进程状态与就绪层级，因为二者是不同事实，而日志是唯一能回读两者的地方。

测试观测通道改为真实界面，不再依赖隐藏控件：状态与就绪层级读“控制台操作”日志（`log_text`、`status`、`ready` 以日志偏移为基线，避免把上一轮失败当成本轮失败）；服务身份、宿主元数据、就绪边界读“服务详情”消息框，维护结果读“数据库与维护详情”消息框；日志源按命令 id 选择，再按底部路径行（210）匹配。

顺带修正一处 1ed2747 引入的语义漂移：请求停服后服务卡片只显示“已停止”，把退出码吞掉了，而 5 个 GUI／停服脚本仍在等“已退出，代码 N”，实际会一直超时。现在卡片统一为“已停止，代码 N”／“已退出，代码 N”，请求停服与自行退出仍可区分，但退出码不再丢失；测试改用 `stopped_text` 与 `ready_stopped` 判定，不再依赖某一种措辞。`tests/test_gui_logs.py` 另修了两处竞态：应用在就绪标记后继续写日志时按“等待新行”判定；协调停服的卡片状态接受两种正常结果。

环境为 Windows 10 x64 10.0.19044，LLVM-MinGW 20261104 MSVCRT。构建目录 `../x/dnf-native-output/P36-gui-controls/gui/`，运行包为同阶段 `package-full/`（`tools/build_all.py` 生成的 v4 清单）。`tests/test_gui_layout.py` 三档 DPI PASS，收据 `../x/dnf-native-output/probes/20261117T024813123627Z/gui-layout/receipt.json`。`tests/test_instance_workflow.py` 全部 21 项 PASS，收据 `../x/dnf-native-output/probes/20261117T024821414105Z/instance-workflow/receipt.json`：资源缺失逐项命名、损坏 ZIP 与非空目录拒绝、两个实例新建、实例菜单删除确认、第二个窗口的实例锁拒绝、15 个原版 peer 协议、game 37.1 秒原生启动与 DP2/Frida 正常退出均通过，`runtime_faults` 为空，仅有既有的 nr=291／332 采集缺口。`tests/test_gui_logs.py` 全部 19 项 PASS，收据 `../x/dnf-native-output/probes/20261117T025131348303Z/gui-logs/receipt.json`。`tests/test_gui_services.py` 全部 24 项 PASS，收据 `../x/dnf-native-output/probes/20261117T025347464732Z/gui-services/receipt.json`，覆盖 15 个 peer 启动、单服务停止与重启、ELF 哈希拒绝、整序停服、协调备份与关闭，`runtime_faults` 与 `runtime_gaps` 均为空。`tests/test_gui_readiness.py` 两次原版 game 启动均 PASS（51.9 秒、51.1 秒到“应用已初始化”），收据 `../x/dnf-native-output/probes/20261117T024510638017Z/gui-readiness/receipt.json`：待就绪与已就绪都从日志读回，`channel` 只暴露运行时通道、不声称应用初始化，两次启动都正常退出。为让单个服务的启停同样可回读，启停结果现在除状态外还写一行“就绪层级：…”，逻辑与退出时一致。`test_gui_maintenance.py`、`test_gui_keyboard.py`、`test_gui_plugins.py`、`test_gui_auction.py`、`test_gui_long_path.py`、`test_service_shutdown.py` 已按新通道与措辞改写但本轮未执行，不能视为已回归。

## P35 GUI 细节收口（2026-11-17）

输入框底色与描边统一：路径、服务 IP、端口、日志过滤四处改由 `WM_SIZE` 记录矩形、`WM_PAINT` 复用绘制，不再各自算一遍坐标，路径框的淡蓝底与白色 EDIT、纵向 8/5 内缩不对称同时消除。服务控制行改为左侧固定簇、右侧贴右簇、中间弹性留白，`DP2` 与 `Frida` 开关按标签实测宽度加宽到 84／92（文字区 32／40 px），开关与按钮文字补 `DT_END_ELLIPSIS` 兜底。数据库卡片由 96 px 压到 60 px，删除底部说明横条与窗口底部 32 px 空白白条，日志卡片底边落到 `height-16`，日志可视高度增加 74 px；原说明文字移入“数据库与维护详情”首行。控件树删除 10 个隐藏遗留控件（全局控制、MySQL 状态、服务 IP 标签、停止 game 后修改、全部停止提示、原始日志、备份说明、日志目录、初始化、删除实例），实例菜单的可启用状态改由 `instance_initialized`／`instance_pending`／`instance_deletable` 判定，状态类文本改存成员变量。维护窗口重排为摘要、兼容设置、索引维护一行四键、数据维护一行四键、市场范围五段，双列改单行，关闭键移到右下，客户区 860×580 → 880×536；摘要与面板同底色、长路径换行、警示文字改为红色，“兼容设置”标题改用独立 id 322（原先与“索引维护”同为 320，字体循环落在错误控件上）。

环境为 Windows 10 x64 10.0.19044，LLVM-MinGW 20261104 MSVCRT。构建目录为 `../x/dnf-native-output/P35-20261117T-gui-refine/gui-final/`，运行包为同阶段 `package-final/`。`tests/test_gui_layout.py` 新增两项检查：230／231 控件宽度不小于实测标签宽度加绘制余量，维护窗口按“每组一行、标题在行上方、索引行在数据行之上”判定。收据为 `../x/dnf-native-output/probes/20261117T020552076968Z/gui-layout/receipt.json`，结果 PASS（96 DPI 1440×940、1180×760，120 DPI 1475×950），同目录保留三张截图；维护窗口截图为 `P35-20261117T-gui-refine/market-window.png`。`tests/test_instance_workflow.py` 的删除确认改为向实例菜单发送同一命令 id（261）再驱动真实确认框，因为该隐藏按钮已从控件树移除；该脚本本轮未执行（需要完整实例创建链路），不能视为已回归。本阶段覆盖 Win32 布局与控件行为。

## P34 GUI 服务区与维护窗口重排（2026-11-17）

服务卡片改为更紧凑的三行布局；实例路径与新建按钮留出独立间距；在线数量每 500 ms 按服务进程句柄刷新，停止过程中的瞬态状态不再直接按普通“失败/超时”染红。主日志编辑框移除水平、垂直滚动条，底部状态控件隐藏，状态消息追加到主日志。双拍卖维护窗口移除独立报告框，8 个动作按索引/数据两列四行排列，市场范围改为金币拍卖与点券拍卖两个默认勾选的复选框，操作结果统一写入主日志。

环境为 Windows 10 x64 10.0.19044，LLVM-MinGW 20261104 MSVCRT。构建目录为 `../x/dnf-native-output/P34-20261117T-gui-reflow/gui-final2/`，运行包为 `../x/dnf-native-output/P34-20261117T-gui-reflow/package-final3/`。`tests/test_gui_layout.py` 在 96 DPI（1440×940、1180×760）和 120 DPI（1475×950）下检查 19 个服务卡片的命中区域、主窗口控件边界、标题 CPU/内存、日志筛选，以及维护窗口两列四行按钮和两个默认选中的市场复选框；收据为 `../x/dnf-native-output/probes/20261117T012944011378Z/gui-layout/receipt.json`，结果 PASS。该检查覆盖 Win32 布局与控件行为。

## P33 GUI 视觉整理（2026-11-17）

主窗口标题栏已加入控制器自身 CPU 与工作集内存采样；主界面及双拍卖维护窗口的开关统一重绘，拍卖窗口按兼容设置、索引操作、数据操作和底部报告分区，危险数据按钮保持红色文字。维护窗口标题、按钮、开关和报告在 96 DPI、最小主窗口及 120 DPI 模拟尺寸下均未越界。

环境为 Windows 10 x64 10.0.19044，LLVM-MinGW 20261104 MSVCRT。`tests/test_gui_layout.py` 现在实际检查标题栏 CPU／内存、主界面 19 个服务卡片、DPI 布局、维护窗口全部控件边界、索引按钮同排、危险按钮同排和报告位于其下方；运行包为 `../x/dnf-native-output/P33-20261117T-gui-polish/package-final3/`，收据为同一阶段下最新 `probes/20261117T003818636226Z/gui-layout/receipt.json`。维护窗口截图为 `market-window.png`。检查覆盖 Win32 视觉和控件边界。

## P32 实际搜索与金币门槛（2026-11-17）

用户已实际验证金币寄售可以上架并搜索。普通物品搜索的真实请求为分类 11100、稀有度 6、强化 0～31、等级 0～0、锻造 0～10，服务返回成功但 0 条；这些筛选值在原函数中均合法。只读检查发现订单已在 Dictionary 和 Search 中，物品 12400 的文本索引分类为 11103，而服务内存分类为 0，中文名称还混入后续英文词。根因是原 `NextToken` 的双字节拆分规则破坏了部分 UTF-8 引号；仅复制编码回调不足以兼容 UTF-8。修复在 UTF-8 模式替换拆分入口，不更改搜索条件、订单或角色等级。

金币故障独立定位到原 game 的 `cmp eax,30` 操作数：实例脚本配置 10，实际 DPX setter 在完整启动中写成 90／93／94；单独首次传 70 也曾得到 8／10。独立实验确认传单字节字符串给原 `_DP.mem.hotfix` 可正确写入。控制台现在自动安装同名 Lua 接口，验证原指令，检查整数范围并回读，只调整原比较操作数；严格大于门槛和原错误返回继续生效。没有把 DPX 内部实现的全部错误机理视为已反解。

环境为 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT、原 i386 game／auction／point、glibc 2.17、固定 DP2/DPX、官方 MySQL 5.7.44。证据仍位于仓库外 `../x/dnf-native-output/`：

- `P32-20261116T164945Z-market-live/regression-before/auction-methods/receipt.json`：补入真实物品名称后，两个原 ELF 均在分类核对处失败，复现旧宿主问题；该失败保留。
- 同阶段 `regression-after/auction-methods/receipt.json`：两个原 ELF 的实际 loader、CNRD、注册、索引和查询路径均通过。验证奇数／偶数高位字节的中文名、含空格英文名、分类字段，并重放上述客户端分类请求，包含物品 12400；既有 85／100 级、锻造 8／10 和 352 档均价隔离继续通过，原 ELF 未改。该收据记录原函数夹具的执行。
- `probes/20261116T180849973352Z/game-compat/receipt.json`：生产安装函数验证原入口备份、重复安装、后续用户内容保留、自身旧段升级、DP2 关闭及未知 ELF／不完整段拒绝。生成的生产 Lua 在真实 game/DP2 中反复设置 70、10、30、0、127，非法参数不改值，luv 延迟回调再次设置 10；退出 42，无强制清理或运行时缺口。完整独立 game 另验证过延迟 Work_Reload 写入 10、完成原初始化、正常退出 0。
- 同阶段 `live-catalog-verification.json`：正常停服、更换宿主后，实际两个市场各 44429 项的名称、稀有度、11 个职业位、等级和分类逐项与现有索引一致，差异为 0；原物品订单保留，分类索引键已为 11103。原 game 再次完成初始化，日志门槛为 10，无宿主异常。此项记录服务内存验证；现有业务状态以上文用户确认及最新回归记录为准。

早期外部调试器采集曾遗漏单步异常处理，导致一次用户 game 退出 125；相关失败日志保留，采集器已全部撤除，没有让运行时吞掉单步来掩盖问题。随后正常恢复服务；临时只读请求日志脚本也已在最后一次停服时按备份哈希恢复，正式 Lua 修复及其原入口备份保留。

当前实际运行包为同阶段 `package-ready/`。`package-reviewed/` 使用相同修复宿主，GUI 另补齐原门槛分支尾部的指令核对，已通过安装与真实 DPX 回归；构建和 ZIP 基底身份校验通过。没有更新固定 ZIP、原客户端、历史包或正式发布目录；本阶段没有正式发版或推送。

## P31 双拍卖维护（2026-11-17）

新增“双拍卖维护…”窗口：四个兼容开关、检查／同步／恢复索引、市场范围选择、四个红字数据操作及应用重启。锻造兼容同时处理搜索、普通／ROI 均价容器和数据库键；索引更新前检查存量订单与均价，不自动删除冲突。实现及独立参考差异见[架构](architecture.md#双拍卖维护)与[来源](third-party.md#双拍卖功能的参考与独立实现)。

环境为 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT、x64 控制台、i686 宿主及固定原版 auction／point、glibc 2.17、原 Gadget／DP2 和官方 MySQL 5.7.44。下列证据均位于仓库外 `../x/dnf-native-output/`：

- `tests/test_auction_runtime.py`：两个原 ELF 均通过原 loader 与全局构造后执行原函数，分别退出 42。实际构造原 ServiceFactory、AuctionDictionary、Search 和 CNRD 子对象，注册 85／100 级、锻造 8／10 的物品，按物品及分类查询均返回正确订单 ID；超范围 11 仍拒绝。32 个普通强化 × 11 个锻造的 352 档均价分别读回且不串档，ROI 档独立，Add／Get、Update／析构／复用通过；原 CNRD 加载器经真实编码回调保留 UTF-8 中文金币名。收据 `auction-methods/receipt.json`。该夹具在原函数执行后退出；主循环和数据库路径由 GUI 维护专项覆盖。
- `tests/test_gui_auction.py` 已在真实 Win32 窗口及独立数据库副本验证冲突阻止同步、清理范围、两市场索引同步、未知／不同 PVF 索引恢复拒绝、同 PVF 恢复且保留之后修改的其他配置／用户脚本、孤立均价阻止同步且不被隐式删除、普通／ROI／人工均价的锻造键、所选市场清订单／清均价／重置。用第二个市场的 DELETE 触发器注入失败，第一个市场已实际删除后，两个库均从生产备份恢复；备份 SHA-256 一致、来源数据库未改。随后两个原市场各连续两次从库中回灌 85 级／锻造 10 的有效订单，本次应用工作循环统计更新，正常停服后核对初始化日志、无缺失物品错误、退出码 0，存量订单保留。最终收据 `probes/20261116T161713214445Z/gui-auction/receipt.json`。
- `tests/test_auction_guard.py`：原 Gadget 引擎执行新保护段，验证普通无记录、坏长度、空孔、有效 30 字节记录、重入、无元数据、非装备、SQL 失败等场景，正常退出 42，无越界覆盖。SQL 与元数据边界由夹具替身提供；不是实际客户端或真实搜索数据库验收。收据 `auction-guard/receipt.json`。
- `tests/test_gui_readiness.py`：原 game 两次实际初始化分别 48.095／47.548 秒，正常退出；原 monitor／guild 接受注册，来源数据库和 PVF 未改。两个拍卖原日志连接对应库成功并进入服务主循环，随后正常停止；该副本没有高锻造订单，不能用此项证明其回灌。收据 `probes/20261116T154054918664Z/gui-readiness/receipt.json`。
- GUI 入口在默认／最小尺寸及 120 DPI 模拟检查中无越界或同行重叠，19 项服务选择及日志过滤通过。收据 `probes/20261116T154026469805Z/gui-layout/receipt.json`。最新双架构入口、syscall、未支持 TLS 拒绝与 x64 redzone 通过，19 个原 ELF 映射与 6 项拒绝检查通过。

当前指定 jbz69 PVF（SHA-256 `b3272eb24a775fea590eb0bf9d22c4876e2cc44720d505b83227fb01a56156fe`）读取为 GBK、装备等级上限 85、锻造 10。主列表共有 116432 个定义，本轮可索引 44429，72003 个待处理；其中 60186 个缺乏无歧义分类依据、11811 个无名称，其余为未识别职业或原版名称格式限制。18 个金币条目保留。各定义原因保存在 GUI 检查报告；这些数字不等于所有条目均为可交易物品，也不能当作全 PVF 支持率。旧索引中的负 ID 派生条目未盲目继承；存量引用未支持定义时明确阻止同步。

固定 ZIP 自带 PVF（`c3dde22a8b19e5deff5c498533e0830d13fec5605e81adeda9373841e6e22dec`）补充通过当前控制台解析器：识别 Big5、等级 90、锻造 8，83454 个定义中 48447 个可索引、35007 个待处理，候选文件生成成功。原数据表尾附有 `[explain]` 说明，按表外元数据处理；不是截断的物品行。收据 `P31-auction-implementation/baseline-index/receipt.json`，该收据记录解析和候选生成。此前回灌夹具含 NULL 数值、以及把缓冲 stdout 当作实时信号的两次失败已修正，失败记录仍留在外部现场，未计作成功。

P27 的金币上架门槛异常值 93 在 P31 时尚未解决，后续修复见 P32；没有宣称该问题随双拍卖维护自动修复。首次同步缺少旧 PVF 定义身份时只能依据旧索引字段检查，无法证明同 ID 的全部脚本语义；自定义 DP2 hook 不会强制覆盖。

可运行测试包在 `P31-auction-implementation/package-ready/`，保留原正式目录布局。完整 GUI 操作收据对应 `package-reviewed/`；其后仅增加自带 PVF 表尾说明的解析分支，已用当前源码独立验证。原始资源 ZIP、用户运行实例与客户端均未原地更新，本阶段尚未正式发布或推送。

## P28 等级内存切换与月表维护（2026-11-16）

只读比较用户提供的 13 份等级 ELF，70 级版与固定基底有 76 个差异字节、35 组共同改动；其他 12 份再增加 15 个等级字节。仅按原指令语义独立实现这 15 处等级操作数，不引入整套替换 ELF。成长武器领取的原包读取分支 `0x081db4ea: 74 00` 使成功包也进入错误返回，依据原正常块地址计算并修正为 `74 26`。文件哈希和旧指令校验、地址及来源差异见[实现说明](architecture.md#等级规则与成长奖励)与[来源记录](third-party.md#用户提供的等级补丁)。

本轮环境为 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT、原 i386 game、glibc 2.17、原 DP2 2.9.0/Frida 和官方 MySQL 5.7.44。已完成：

- `tests/test_game_rules.py`：全部 13 个等级由实际原 ELF 方法执行 SP 查询、角色上下限和升级道具边界；合法成长选择包返回 0，截断选择和空包保持原错误 `0x4a5a/0x4a55`；101 级明确拒绝，磁盘 ELF 哈希不变。夹具在原程序启动前退出 42，属于原函数验证。收据：`probes/20261116T130930017074Z/game-rules/receipt.json`。
- `tests/test_gui_gameplay.py`：在已停止的实例独立副本中，经真实 GUI 依次以 70→85→70 初始化原 game，等待时间 47.254、46.509、46.142 秒；逐次读取实际内存字节与保存配置，只改变 game PID，monitor、guild、auction、point 的 PID 均不变。三个 game 均记录原 `main() exited OK`，最终正常整体停服；原 ELF 与来源数据库身份不变。收据：`probes/20261116T140449501301Z/gui-gameplay/receipt.json`。
- 同一独立副本补充验证停服选择 100 级不启动任何服务，关闭重开 GUI 保留 100；再实际启动原服务并于 47.200 秒完成 game 初始化，正常整体停服、磁盘 ELF 不变，最后停服保存回 70。收据：`P28-20261116T125315Z-level-monthly/level100-receipt.json`。
- 上述 GUI 回归使用真实 MySQL，向旧金币/点券历史、竞价历史和错结构响应日志表写入哨兵数据，再实际迁移当前月并创建次月。两个月、两个拍卖库均以原服务的 26/8 列清单实际 INSERT 成功，6 列响应日志写入成功；旧行保留，4 份官方 SQL 备份哈希可核对。实际执行生成的回滚 SQL 后旧结构和旧行均恢复；再次迁移成功，重复维护不再生成迁移备份。证据同 GUI 收据，SQL 及私人表数据保留在外部现场。
- `tests/test_gui_layout.py`：新增等级控件在默认 1440×940、最小 1180×760 及 125% 模拟 DPI 下无越界或相互重叠，19 项服务命中与日志过滤继续通过。收据：`probes/20261116T140135538585Z/gui-layout/receipt.json`。
- 双架构入口、syscall、未支持 TLS 拒绝及 x64 redzone 回归通过；19 项原 ELF 映射和 6 项拒绝检查通过。

阶段与差异报告为 `../x/dnf-native-output/P28-20261116T125315Z-level-monthly/`；以上其他收据路径均相对 `../x/dnf-native-output/`。交付使用该阶段 `package/` 的已验证程序，并按既有 `../DNF-Native-3.0/` 布局更新；旧程序、更新收据和校验保留在阶段目录。正式目录实际打开 GUI，13 个等级选项、资源核对和新建实例可用，正常关闭退出 0，收据为阶段内 `formal-smoke.json`。没有原地改写用户正在使用的数据库、角色等级/经验或客户端。

指定 jbz69 PVF 的 SP 表覆盖到 200、经验表含 99 项阈值；内容是否匹配仍取决于客户端、任务与数值路径。既有 inotify 291/332 缺口仍存在，回归无宿主异常。P27 另发现的金币上架门槛执行内存异常值 93 尚未确定写入来源，PVF 简体物品名与拍卖搜索索引繁体名称不一致也未在本轮修复；月表迁移不能替代这些修复。领取武器原包解析已通过。

## P26 默认登录与 game 单独重启（2026-11-16）

用户以仓库同级 `DNF-Native-3.0/`、指定 jbz69 客户端及实例 `../x/2222/` 测试。数据库原日志明确为 game 密码认证失败；原默认密码与该实例生成的密码不同。相同登录器在实例冷副本中改用其保存密码后可认证和查询，因此不是密钥导致数据库连接失败。后续用户明确要求统一公开默认值：`127.0.0.1:3306`、`game / uu5!^%jg`、`test / 123456`，新实例及登录器均按此配置，密码直接显示；自定义与维护凭据仍不公开。

现场另有独立兼容缺口：首次 game 完成初始化并稳定运行，单独正常停止后再启动，monitor／guild 留下旧 TCP 频道，返回重复注册，原 game 发送 SIGUSR2 并正常退出。原复制场景首次初始化 46.841 秒、第二次 46.686 秒，第二次在初始化后自行退出；不能把初始化标记当作重启成功。根因是 Windows WSAPoll 对 TCP FIN／RST 返回 HUP 或 ERR|HUP，而兼容层未补 Linux 的读就绪，原 monitor 只在 EPOLLIN 中 read EOF 并清除频道。修正保留 HUP，并补调用方请求的 POLLIN／POLLRDNORM；没有跳过原重复频道检查或改写原 ELF。只读行为来源、文件哈希与独立实现差异见 [来源记录](evidence/p26-network-reference.json)。

实测限 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT、MySQL 5.7.44、原 i386 game 与 glibc 2.17：

- 自写双架构 TCP FIN／RST 夹具修正前均缺读就绪（poll／epoll 分别 16／16、24／24），修正后为 17／17、25／25，实际 read 分别返回 EOF／ECONNRESET。已有 TCP 收发／超时／SO_LINGER、pipe poll／epoll 回归通过。
- 用户实例冷副本修正后两次 game 初始化 46.373／45.826 秒，每次继续观察 75 秒，无自行退出。第一次停止后 monitor／guild 原日志均记录注销，第二次重新注册成功，最终正常整体停服退出 0。默认登录器未改任何输入值即可认证并生成有效签名，独立模幂验签一致；其子进程是只记录启动参数的夹具。
- 新实例创建、切换、删除、game 默认密码和 test 四表、辅助协议、game／DP2／Frida 初始化及正常停服通过，原版初始化 34.110 秒；`tests/test_login.py` 验证默认值明文、错误数据库密码分类、密钥导出／外部密钥／无效密钥拒绝、四表注册及令牌配对。
- 对明确指定实例 2222 先制作完整冷备份并逐项验证；独立副本实际迁移并执行恢复 SQL，核对旧 game 密码与 test 状态恢复后，才同步目标的公开 game 密码及 test 账号。没有修改内部服务账号、维护凭据或其他玩家数据；备份和恢复 SQL 保存在外部阶段目录。
- 正式目录再次完成两次 game 初始化（47.229／46.239 秒），每次均从启动前记录的日志偏移读取 monitor／guild 的新注册确认，正常整体停服、退出 0，无强制清理。收据为 `probes/20261116T113739365741Z/gui-readiness/receipt.json`。
- 调整顶部 IP 外框与“应用”按钮为同高、独立边框和明确间距，MySQL 的“端口”标签垂直居中；最终 GUI 在默认 1440×940、最小 1180×760 和 125% 模拟 DPI 布局下，控件边界、19 项服务命中及日志过滤均通过。收据为 `probes/20261116T114504664249Z/gui-layout/receipt.json`，未扩展为物理多显示器实测。
- GUI 对齐更新前后分别以正式目录启动真实目标 `../x/2222/`，49.606／49.684 秒完成原版 game 初始化，两端频道注册成功；实际默认 game 连接、test 四表、自动 GBK 和默认公钥配对均通过。更换 GUI 前正常整体停服、退出 0；最终 GUI 与服务保留运行供用户继续测试。指定原客户端五个输入文件的哈希保持不变，其中私钥与仓库默认私钥一致；客户端原有旧登录器未替换。

阶段目录为 `../x/dnf-native-output/P26-20261116T112009Z-user-startup/`。新实例收据为 `probes/20261116T112803727879Z/instance-workflow/receipt.json`，登录器收据为 `probes/20261116T112813898575Z/login/receipt.json`，TCP 修正前后分别为 `probes/20261116T112615721311Z/tcp-disconnect/receipt.json` 与 `probes/20261116T112652373685Z/tcp-disconnect/receipt.json`（均相对默认外部输出根）。

正式目录按新规则只有主程序和 resources，登录器位于 `resources/DNFLogin.exe`。默认私钥已内置登录器，服务端 ZIP 的 `publickey.pem` 与其配对；导出即为 `private_key.pem`／`publickey.pem`，无需改名。发布程序身份与本轮实际验证摘要见 [P26 证据](evidence/p26-startup.json)。输入客户端保持只读。本轮保留既有 inotify 记录。下文 3.0 ZIP 与源码套件是先前发布快照，不代表本轮更新后的正式目录。

## 3.0 发布包（2026-11-16）

发布目录 `../x/DNF-Native-3.0/`，压缩包 `../x/DNF-Native-3.0.zip`，同目录附 `.zip.sha256`。包含服务端、独立登录器及可独立构建的对应源码，文档集中在 `docs/`。实现提交为 `802fe09`。发布 GUI 资源齐全、无预设实例、创建可用、正常关闭退出 0，运行前后发布目录内容不变；最终 ZIP 的 25 个文件逐项完整读取，CRC 与每项 SHA-256 通过。

包大小 280540097 字节，SHA-256 `31a122c6c7861f1cd8db198f58aabb5f2dcad9bb3a9062699edf14dfa3e963bd`。可公开的完整收据见 [发布记录](evidence/release-3.0.json)，本机阶段记录为 `../x/dnf-native-output/release-3.0-20261116/final-release-receipt.json`。本次发布不含运行实例或私人数据库，默认公开配对密钥按用户明确授权提供。

## 3.0 独立登录器与默认配对（2026-11-16）

本轮将用户提供的 C 简单登录器按授权导入 `src/login/`，保持独立、手动填写连接信息，不读取服务端实例。用户同时明确授权这套默认私钥／公钥公开随仓库和发布包提供。输入工程逐项复核哈希不变，来源及差异见 `evidence/login-source.json`。

实测环境为 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT、MySQL 5.7.44。`python -B tools/build_login.py` 通过原有四个 UID 令牌向量、MD5 和 CryptoAPI 公钥配对检查。登录器构建去除 PE 时间戳；发布源码套件在独立目录使用同一编译器重新构建，产物与当前登录器逐字节一致，见 `../x/dnf-native-output/release-3.0-20261116/source-kit-check.json`。

`tests/test_login.py` 的真实 Win32 操作验证了默认密钥对导出、已有文件不覆盖、独立临时 RSA 密钥导出（公钥指数 3，确认没有假定 65537）、无效外部私钥明确拒绝。数据库测试复制已停止的私有测试实例，在 13306 端口启动独立 MySQL，以 `game` 注册合成账号后核对四表各一行，实际登录令牌以默认服务端公钥进行独立模幂验签，UID 一致。中文及空格目录、不同启动工作目录和游戏地址子进程传递通过。这里的 `dnf.exe` 是只记录启动参数的自写夹具。收据：`../x/dnf-native-output/probes/20261116T103234975461Z/login/receipt.json`。

资源基底 v3 的 657 个成员逐项比较，仅 `home/neople/game/publickey.pem` 改为默认登录器匹配公钥，其余 656 个内容不变，MySQL ZIP 不变。旧资源和清单冷副本及差异收据位于 `../x/dnf-native-output/release-3.0-20261116/default-key-baseline-before/` 与 `default-key-baseline-check.json`。新实例默认配对，已有实例不自动更换密钥。

含新基底的包重新执行 `tests/test_instance_workflow.py`：资源损坏拒绝、两个实例创建／切换／删除、`game` 登录权限和四表读取、channel／relay／stun 协议、原版 game／DP2／Frida 初始化与正常停服通过。game 初始化 32.828 秒，退出 0，无异常或强制清理；仍记录既有 inotify 291／332 缺口。收据：`../x/dnf-native-output/probes/20261116T103034545736Z/instance-workflow/receipt.json`。登录器不会自动打开远端数据库监听；连接参数仍由管理员提供。

P25 的历史教程进入与后续图形初始化故障按下文保留。

## P25 实际客户端、自动编码和 game 登录账号（2026-11-16）

环境限 Windows 10 x64 10.0.19044、i386 原 game、原 glibc 2.17、LLVM-MinGW 20261104。客户端、登录器和数据库首先建立独立副本，合成账号仅写入测试副本。阶段目录为 `../x/dnf-native-output/P25-20261116-client-login/`。

- 实际 `DNFLogin.exe` 注册写入四张登录表成功；匹配的服务器公钥下，真实客户端完成频道认证、创建角色、读取角色并进入教程场景，实际操作了移动和普通攻击。角色已在数据库中核对。`town-path/` 保留界面截图、角色查询及观察收据。该轮使用 2.0、未指定脚本编码；角色名出现乱码，不能把初始化通过当作编码正确。观察达到 900 秒后脚本正常关闭客户端，退出 0、无强制清理。
- P25 当时登录器内置签名密钥与资源基底的服务器公钥不配对；当时用户实例已使用匹配公钥，固定 ZIP 未改。后续 3.0 的默认配对更新见上文。该客户端 DLL 原日志显示没有有效游戏地址，跳过 DNS hook；通过 `GAME_SERVER_IP=127.0.0.1` 启动的副本记录 hook 成功，并真实连接 game。登录器的数据库地址不设置游戏地址。令牌的旧时间字段虽是静态疑点，原服务实际接受了该令牌，不能列为本轮已证实的拒绝原因。
- 自动编码使用原 PackSet 解密后的字符串内容。自带 PVF 的 BIG5 评分 78171、GBK -109660；指定 jbz69 PVF 的 GBK 83152、BIG5 -13353。原版脚本编码对象分别返回 BIG5／GBK，无需环境配置。测试收据分别为 `probes/20261116T094914309141Z/pvf-templates/receipt.json` 和 `probes/20261116T092550970654Z/pvf-templates/receipt.json`。额外的独立文本、纯 ASCII、不可判定及坏偏移检查通过；既有装备模板语义检查继续通过。
- 指定 GBK PVF 在没有编码覆盖项的真实实例中 47.950 秒完成原版初始化，stdout／stderr 的 `iconv error` 均为 0，正常整体停服。自带 BIG5 PVF 两次初始化为 35.244、35.178 秒，两次均由本次日志确认编码选择和原版正常退出；收据 `probes/20261116T094057880299Z/gui-readiness/receipt.json`。候选包位于本阶段 `delivery/`，与 `package-final/` 的程序和固定资源一致。
- 新实例不再锁定 `game`，保留原版 DEFINER、应用库权限和实例密码，私有连接文件为 `login.private.cnf`。完整新建／切换／启停流程验证了 `game` 认证、四张登录表访问、辅助协议及 game／插件正常停服，无运行时异常；收据 `probes/20261116T095017879046Z/instance-workflow/receipt.json`。另用实际登录器以 `game` 注册成功，四表各有一行，见 `game-registration.json`。
- 用户随后明确要求现有数据库也不要锁定 `game`。先核对原实例此前未变，建立并验证完整冷数据备份，在副本实际执行账号恢复 SQL 后，修正目标实例 `../x/1111111111111111111/`。仅调整 `game` 身份、密码及应用库授权，不修改玩家数据；密码沿用该实例现有维护连接密码，写入其私有登录配置。目标认证和四表读取通过，正常停库。备份、原账号定义与恢复 SQL 位于 `game-repair-target/`，副本回滚实测见 `game-repair-copy/receipt.json`。公开记录不包含凭据。
- 目标实例随后用本阶段 `delivery/DNF-Native.exe` 恢复原有 16 项默认服务，48.504 秒由本次原日志确认 game 初始化，自动 GBK、无转换错误。`Start-Client.cmd`／`Start-Client.ps1` 在本阶段目录读取该实例的地址和私有连接配置，启动客户端副本中的原登录器，设置游戏地址并填入四项数据库字段；逐项核对通过，保留游戏账号输入给用户。最终状态与输入身份核对见 `restored-user-instance.json` 和 `final-checks.json`。

后续客户端重启出现“图表系统建立失败”，随后退出 `0xC0000005`，尚未连接 game。当前 RDP 桌面的 D3D9 窗口化设备创建成功、全屏创建返回 `0x8876086c`；仅这一对照不足以确定客户端内部失败调用。临时显示配置实验已逐字节还原。该次显示失败的根因未确定。输入客户端及原始 ZIP 保持不变；既有 inotify 缺口继续单独记录。

## 2.0 发布包（2026-11-16）

本次发布为 `../x/DNF-Native-2.0/` 与 `../x/DNF-Native-2.0.zip`，文档集中在包内 `docs/`，`release.json` 标记版本 2.0、运行源码提交 `9a5a7ae`、程序与固定资源身份。GUI、维护程序、双架构宿主、两个 ZIP 和 `resources.ini` 与 P24 最终实测交付逐字节一致，因此沿用下列 P24 运行结论。

Windows 10 x64 10.0.19044 上从新发布目录实际打开 GUI，资源识别通过，无预设实例，创建实例可用，正常关闭退出 0，发布目录前后身份相同。压缩包内全部 11 个文件逐项核对 SHA-256，并完整读取校验 CRC；包大小为 280408225 字节，SHA-256 为 `3ec9a03f0d57c00fb8cd452d1cf8a160d8c4d203ea11b3f33b0d9dbda890a632`，同目录提供 `.zip.sha256`。发布说明包括 GBK 设置、完整冷副本升级与回退、已验证范围及客户端和完整安全链的现有缺口。发布记录位于 `../x/dnf-native-output/release-2.0-20261116/`。

## PVF 缺失模板按语义兼容（2026-11-16）

P24 将 P23 仅限 `atswordman.lay` 的处理推广为与 PVF 身份、具体模板名称无关的规则。缺失模板时，装备明确给出正层号、职业为原版 0–11 且模式为 0–2，就保留原版层提交、层号和变体标识，省去缺失视觉路径的展开；仍需模板供层号或上下文未支持时退出 126。已存在模板保持原版处理，共享宠物编号和显式 GBK/BIG5 选择沿用 P23。固定 game ELF 哈希、地址及旧指令校验继续保留，不宣称兼容任意 ELF。

交替加载有效/缺失模板的测试发现原 `STEquipmentAniScript::clear()` 漏清最后的动作字符串 `+0x5c`，会残留上一层动作路径。缺失分支现在通过 guest 调用原字符串赋值将其清空，再返回原 epilogue，保留原 COW 所有权；其余动作字段及向量由原 clear 清理。没有补造模板或层号。原始失败和反汇编保留在外部阶段目录。

最终构建实测：

- `tests/test_pvf_templates.py` 使用原 loader/glibc、全局构造、模板解析与装备函数，覆盖 12 个职业 × 3 种模式的有效模板、两个无关缺失名称、恢复有效模板序列；原版提交的层号、变体、动作清理、嵌套向量与析构均通过。有效模板供默认层号与原模板值精确一致；缺失层号、负层号、超范围职业、超范围模式分别退出 126。收据：`probes/20261116T075701211547Z/pvf-templates/receipt.json`。这是原函数语义验证。
- 指定 jbz69 PVF、显式 GBK 两次原版初始化为 47.503 和 45.873 秒，各记录 101 处缺失视觉处理和 20 处共享脚本编号校正，无编码转换错误。收据：`probes/20261116T075752100277Z/gui-readiness/receipt.json`。
- 自带 PVF、默认编码两次原版初始化为 34.610 和 33.348 秒，正常模板路径无缺失处理。收据：`probes/20261116T080025568289Z/gui-readiness/receipt.json`。
- 两份真实 PVF 均两次记录原版 `main() exited OK`，GUI/数据库正常退出 0，无运行时异常或强制清理；仅有既有 inotify 291/332 缺口。原 PVF、来源数据库和包资源身份不变。双架构真实异常与重复 ENOSYS 诊断回归通过。

证据及最终交付为 `../x/dnf-native-output/P24-20261116-generic-pvf/` 的 `receipt.json` 与 `delivery/`；交付程序、ZIP 及资源清单与实际回归的 `package/` 一致。GUI 沿用 P19，宿主由本阶段源码构建。验证环境限 Windows 10 x64 10.0.19044、i386 game、原 glibc 2.17、LLVM-MinGW 20261104 MSVCRT。本阶段以两份真实 PVF 的完整初始化为验证范围。以下 P23 记录保留当时名称限制及未知模板拒绝的历史结果。

## jbz69 PVF 启动修复（2026-11-16）

P23 已解决指定 `opendnf-win-jbz69/clients/jbz69/Script.pvf`（SHA-256 `b3272eb24a775fea590eb0bf9d22c4876e2cc44720d505b83227fb01a56156fe`）在本宿主中的两个初始化阻塞，并提供显式 GBK 脚本编码选择。固定原 game ELF SHA-256 为 `da417c5e65918f655afcddb6edfdaf2fa1e77b2f208e5aa397f021fa23b79979`，继续使用原 Linux loader/glibc、原版全局构造及当前插件链；未切换 P21 Windows 库函数实验路线。

缺失的 `.lay` 是动作路径文本模板。原服务器未检查查找失败就解引用 end，随后把无效内容作为 snprintf 格式串。原 ELF 中 `getAniInfo` 的实际直接调用者仅有自身默认职业回退和装备数据库同步；后者使用层列表、变体数字及变体路径标识，不使用具体动作路径。局部适配保留原版必需元数据处理，仅省去已确认缺失的 atswordman 视觉动作展开。P22 在原全局构造和 Linux 用户库下重现故障；同一 PVF、同系列 swordman 模板装备正常解析，对照排除了数据库和插件是本次模板故障触发条件。

修复装备后，完整启动继续暴露宠物编号问题：指定 PVF 的 21 个不同编号共用 `chn_mechanic/01_to_04/mechanic03.cre`。原反查函数按路径返回第一个编号 47，导致重复注册，宠物初始化失败；随后 NPC 尚未建立，城镇初始化空指针异常。适配改为保留当前列表编号，原属性解析、装备绑定、数据库同步和重复检查继续执行，没有忽略宠物失败。中间失败现场保留在 `probes/20261116T072547036384Z/gui-readiness/receipt.json`。

最终构建实测：

- 46 件受影响装备全部由原函数解析、析构；101 组层号与变体名称逐项匹配独立读取 PVF 的结果，包含武器 `68,0`、层 `2150`、`at_clubb`。原有有效模板路径继续按原版展开。
- 指定 PVF 的全部 243 个宠物编号均由原加载器注册，原查询函数逐项命中 243 个不同对象，原 Destroy 完成。没有合并共享脚本的编号。
- GBK 原转换函数把测试文本“汉字”转换为精确 UTF-8 字节；未知模板、缺少必需层号分别退出 126，非法编码在 guest 执行前退出 1。
- 指定 PVF 配置 GBK，两次完整启动分别为 48.746 和 47.690 秒；日志有本次原版服务启动完成标记、无 `iconv error`，game 均记录 `main() exited OK`。GUI/数据库正常关闭，无强制清理、无运行时异常，只有既有 inotify 291/332 缺口。收据：`probes/20261116T073535770154Z/gui-readiness/receipt.json`。
- 自带 PVF、默认 BIG5 两次完整启动为 36.239 和 36.921 秒，原版自然退出、整体停服和来源数据/资源身份检查通过。收据：`probes/20261116T073915452353Z/gui-readiness/receipt.json`。双架构真实异常和重复 ENOSYS 诊断回归通过。

此前仅修复两个阻塞、未指定 GBK 的构建也完成两次启动（48.316、47.029 秒），但仍有编码转换错误；该中间构建不作为最终交付。所有测试使用独立实例/输入副本，原 PVF、原 ELF、来源数据库和 ZIP 不变。证据和可复现探针位于 `../x/dnf-native-output/P23-20261116-optional-layout/`，最终交付为其中 `delivery/`，GUI 沿用 P19，宿主为本阶段源码构建。

适配独立依据上述原 ELF 反汇编及实际解析行为实现；只读 `rednf` 的装备、同步及宠物函数作为定位线索，来源与差异记入外部阶段报告，未接入参考代码、补丁或产物。验证环境限 Windows 10 x64 10.0.19044、i386 game、原 glibc 2.17 和 LLVM-MinGW 20261104 MSVCRT。本阶段验证指定输入的完整应用初始化及自然停服；其他 PVF 和 Linux 行为差异按实际输入核对。

## 按指定参考重排 GUI（2026-11-16）

P19 按用户指定的 `Desktop/win32` 预览和交互说明独立重排界面：顶部实例下拉、IP 与整体启停，7 列 × 3 行的 19 项真实服务卡片，独立 MySQL 横条，底部日志标签、文件菜单与关键字过滤。实例下拉只列出本窗口实际打开过的实例；原模型、资源、进程所有权、数据库身份/TLS、停服维护与应用初始化检测继续由本项目实现。服务元数据和维护摘要移到“详情”与右键菜单；不采用参考的演示实例、模拟状态或日志，也未读取、复制或编译其 C 源码。

最终交付为 `../x/dnf-native-output/P19-20261116-reference-gui/delivery/`，GUI SHA-256 为 `c8db851f654fd2049c1d98faa0128a851035f124c4d7d3edc3558a6f663cef69`。宿主与数据库维护工具沿用 P16/P13，固定资源不变。最终构建实测：

- `probes/20261116T002259895022Z/gui-layout/receipt.json`：默认 1440×940、最小 1180×760，以及 125% 模拟 DPI 的全部可见控件无越界、同一工具条无重叠；19 张卡片的视觉矩形、命中选择与详情一致。关键字过滤、英文大小写匹配及清空恢复通过。模拟 DPI 暴露的逐行舍入 1 像素越界已修正，截图同目录保留。
- `probes/20261116T002251932739Z/gui-keyboard/receipt.json`：真实 Win32 消息队列验证 Tab、方向键、回车、空格、实例菜单与两个真实目录切换；删除/还原默认取消、回车和 Esc 保留冷数据；数据库启动经 UUID/TLS 核对后正常停止。未强制清理，来源数据不变。
- `probes/20261116T002316779146Z/gui-readiness/receipt.json`：两次原版 game 启动分别在 31.055 和 30.119 秒确认本次初始化；旧日志不误触发，切换服务不混淆就绪层级，两次 game 均正常退出、整体停服及 GUI 退出 0。仅有既有 inotify 291/332 记录。

本阶段较早构建还完成服务协议及日志集成回归，具体程序身份分别记录在收据中：`probes/20261116T001119910956Z/gui-services/receipt.json` 覆盖 channel、relay/monitor、STUN、单服重启、ELF 哈希拒绝、逆序停服和协调备份；`probes/20261116T001713083071Z/gui-logs/receipt.json` 覆盖原文、追加、GBK、轮转、截短、256 KiB 尾部、跟随/保留滚动位置、实际 game/stdout/stderr/MySQL 日志及正常退出。最终构建随后补全实例下拉交互和退出颜色，并执行上列最终回归；不把不同程序哈希的历史结果写成最终二进制的同次验证。

验证限 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT；未实测物理键鼠、多显示器切换及其他 Windows 系统。原始构建、参考身份、差异、截图与阶段收据保存在外部 P19 目录；

## GUI 应用初始化状态（2026-11-16）

P18 修复 game 已完成原版初始化后 GUI 仍停在“运行时通道已接入”的缺口。现在只读取本次宿主新建的 stdout，发现原版完成标记后更新为“应用已初始化”；每次启动清零读取位置和状态，不以旧 `.init` 或上次 stdout 判断。其他服务显示本次运行时通道状态；P37 已统一移除额外的业务验证标签。

`tests/test_gui_readiness.py` 使用已正常停服实例的独立副本，保留旧成功日志，连续完成两次真实 game 启停。界面分别在启动后 32.525 和 31.271 秒确认初始化；两次均先显示等待，重启后未继承旧就绪状态，切换到 channel 仍显示运行时层级，切回 game 保留当前初始化状态。两个原版 game 均记录 `main() exited OK`，整体停服及 GUI 退出 0，无异常或强制清理，来源数据库及包资源身份不变；仅有已知 inotify 291/332 缺口。

原始收据为 `probes/20261115T233437294364Z/gui-readiness/receipt.json`，四张状态截图及独立实例同目录保存。阶段交付为 `P18-20261116-readiness/delivery/`，GUI SHA-256 为 `c93738a02b00055e876e3dea32d04b2d4fc30b0451f45844fecfb2031e2d3b38`；宿主、维护工具、固定 ZIP 与 P16 相同。验证环境限 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT；该阶段覆盖上述就绪状态检查。

## 原版 relay 配置容量（2026-11-16）

P16 在固定原版 `relay_200.cfg` 的 `max_client=1000` 下实际复现：旧宿主完成 249 个连接注册，第 250 个被重置；已有连接仍可转发，释放后可恢复。共享描述符表只有 256 项，少于应用声明的容量。现将表扩为 `NR_FD_SLOTS=1024`，统一文件、socket、eventfd、文件映射、select/poll/epoll 和 `RLIMIT_NOFILE` 的边界；不修改原版 ELF 或配置。

双架构夹具在 fd 514 以上完成 8 线程、200 轮混合分配和事件隔离，覆盖高编号 socket/mixed select、1024 条 poll、耗尽后的 `EMFILE` 与 pipe 预留回滚。文件夹具预占 512 个描述符后，实际文件、procfs、目录、私有/共享映射及跨进程读写均通过。既有网络、超时/linger、select 并发关闭、poll、epoll、eventfd 和入口夹具也通过。

原版 relay 的并发协议验证分两组记录：持续组在 1000 个连接下转发 60.155 秒、核验 84,000 条消息；替换 100 个连接后，再完成 1000 条消息的完整转发环。该轮随后未等待原连接关闭确认就立即执行新连接恢复，因此整轮收据仍为失败。最终修正探针的批量心跳及关闭确认后，完整流程通过：1000 连接、1.450 秒负载和替换后的 3000 条消息，100 个连接的 EOF/替换，1000 个连接全部 EOF，再完成正常新连接、双向转发、拆/连包、定向断开与三轮重连。两组均无运行时异常或缺口，进程正常退出 0、无强制清理；不将短负载的最终通过写成重跑了 60 秒。

新包完整实例回归通过资源故障拒绝、中文/空格双实例、数据库读回、占用与删除保护、原版 channel/relay-monitor/STUN 协议及 game/DP2/Frida 自然启停，game 初始化 30.737 秒。GUI 退出 0、无运行时异常或强制清理，仅有已知 inotify 291/332 缺口，资源前后哈希不变。原始收据为 `probes/20261115T224727607898Z/instance-workflow/receipt.json`，当前交付为 `P16-20261116-relay-capacity/package/`；GUI/数据库工具沿用 P14，宿主为本阶段构建。

原始失败、各轮探针及最终收据保存在 `P16-20261116-relay-capacity/`，最终并发收据为 `concurrent-final.json`、持续组为 `concurrent-third.json`；私有实例路径由其中 `command` 标识。环境为 Windows 10 x64 10.0.19044、Python 3.14.6、LLVM-MinGW 20261104 MSVCRT。本阶段是固定原版 relay 的协议容量验证，未包含原版 monitor 认证、游戏玩家负载或长期运行验收。

## STUN 历史 TLS 站点与 ELF 清单（2026-11-16）

P15 将历史 `unimplemented guest TLS site pc=0x1a92c627dfb` 定位到固定 `libpthread.so.0`（SHA-256 `b3bf84a9c150a558b0fe4512ed20e18a346b6485ee0c5e770e55811678505abb`）的 `start_thread+0x1b`，ELF 地址 `0x7dfb`，原指令为 `movq %rdx,%fs:0x620`。这里 TLS 指线程局部存储。原版 `do_clone` 传入 `start_thread`，其入口在调用用户 worker 前必经该写入；STUN 的三个 worker 均由原版 `pthread_create` 创建。

使用 P14 交付的 x64 宿主和固定 ZIP 独立副本，原版 STUN 的 2311/2312 地址回应、跨端口回应及 2313 长度回应共 5 项全部通过。日志确认加载相同 pthread、进入三个 guest 线程，并经停止事件及 UDP 唤醒正常退出 0，保留原版 `STUN PROCESS IS TERMINATED`；无运行时缺口或强制清理，ELF、loader、pthread 和配置前后哈希不变。此结果结合原版控制流关闭该历史站点待办，没有增加补丁或运行时代码；该专项覆盖上述五项地址及长度回应。

同时修复 `tools/elf_manifest.py`：重复的 `DT_NEEDED` 字符串必须按当前条目的偏移解析，此前错误地按标签寻找第一项。全部 121 个 ELF（95 个 32 位、26 个 64 位）的 424 条动态字符串与 LLVM 23.1.5 `llvm-readelf --dynamic` 独立逐项一致；80 个文件的展示得到纠正，原有 `dt_needed` 依赖数组及其他清单字段不变。该工具仅生成离线清单，交付程序与资源无需重建。

环境为 Windows 10 x64 10.0.19044、Python 3.14.6；宿主沿用 LLVM-MinGW 20261104 MSVCRT 构建。原始收据、历史日志身份、原版反汇编及独立清单核对保存在 `P15-20261116-stun/`，本次 STUN 收据为 `verification/receipt.json`，清单核对为 `manifest-verification.json`。P15 沿用 `P14-20261116-keyboard/delivery/`。

## GUI 键盘操作修复（2026-11-16）

P14 在当前 P13 交付程序上验证焦点后投递键盘消息，实际复现回车不能打开“选择实例”；自绘按钮只返回 `DLGC_BUTTON`，没有按钮激活语义。进一步回归复现 Tab 停在只读多行日志框；原生删除/还原“是/否”框也无法用 Esc 取消。修复只涉及 GUI：补充自绘按钮键盘语义，保留其绘制类型，释放只读多行控件对 Tab 的捕获，并将两种维护确认框改为默认“取消”的确定/取消框。

`tests/test_gui_keyboard.py` 使用停库实例的独立副本，核对真实焦点后把按键投递到 GUI 消息队列，经产品消息循环、`IsDialogMessage` 和原生控件执行，没有直接伪造按钮通知。最终收据 `probes/20261115T220518540267Z/gui-keyboard/receipt.json` 通过以下路径：

- Tab 正向遍历全部 28 个当时可见且可用的 Tab 控件，包含只读日志及详情；方向键更新服务选择和详情、筛选结果；回车折叠和展开服务组。
- 回车打开实例选择器，Esc 取消且保留原路径；原生筛选下拉框的方向键/F4/Esc、开关的空格操作通过。
- 删除和还原确认框默认取消，分别以回车和 Esc 取消后，实例完整保留，冷数据身份不变，没有 `restore.pending`。
- 回车执行数据库启动，原 SQL 身份/TLS检查通过，再以回车正常停库；GUI 退出 0、无强制清理，复制来源的数据身份不变。
- 遍历和操作后全部按钮的自绘/开关类型保持不变，截图保留当前配色。中间实现曾被 Windows 默认按钮切换改回灰色普通按钮，已通过处理 `BM_SETSTYLE` 修复，未列为交付。

环境仍为 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT；这是队列键盘消息的真实 GUI 验证，未实测物理键盘、Shift+Tab 或其他操作系统。Esc 取消当前原生弹窗，不为控制台新增直接退出路径。诊断探针、失败收据和构建保留于外部 `P14-20261116-keyboard/`。

最终 GUI 的长路径完整回归也通过新建、同实例锁、channel/relay/monitor/STUN 协议、直接长名 CLI SQL、game 自然初始化（30.938 秒）、协调备份、确认后影子还原、UUID/TLS 和正常关闭；原始收据为 `probes/20261115T220539967264Z/gui-long-path/receipt.json`。无运行时异常或强制清理，只有已知 inotify 291/332 缺口。

普通中文/空格路径的完整实例回归通过资源故障拒绝、双实例、数据库读回、删除取消与实际删除、辅助协议及 game/DP2/Frida 自然启停（30.382 秒），资源前后哈希一致，GUI 退出 0、无异常或强制清理，仅有已知 inotify；收据为 `probes/20261115T220759965547Z/instance-workflow/receipt.json`。最终交付位于 `P14-20261116-keyboard/delivery/`，程序、资源和清单与实际回归的 `package5/` 字节一致，仅更新随包文档；宿主、数据库工具和固定 ZIP 均沿用 P13。

## 长路径实例修复（2026-11-16）

P13 复现普通 271 字符根目录无法加载服务清单；加扩展前缀后虽能加载 19 项，子进程仍因长工作目录报 Win32 267。官方 MySQL 5.7.44 使用显式应用路径、短工作目录及绝对配置后，仍拒绝本次长 `datadir`。同一目录已有的 NTFS 短名可正常完成数据库 SQL、身份和 TLS 检查，因此修复集中在共享路径入口与文件夹选择器，没有更换数据库或扩展运行时。

- `tests/test_gui_long_path.py` 在当前 NTFS 卷创建 274 字符目录，从固定 ZIP 新建完整实例；显示保留长名，长短名文件身份一致，两个窗口持有同一实例锁，19 项清单正常加载。
- 原版 game 自然初始化 31.148 秒，channel、relay/monitor、STUN 协议通过；直接向 `mysql-control` 传入原长名的 SQL 查询也通过。
- GUI 协调备份完成自然 game 退出、Frida dispose 与 DP2 unload；经实际确认框执行影子还原，提交后重新启动数据库核对 UUID/TLS，再正常停止。GUI 退出 0，无运行时异常或强制清理，仅有已知 inotify 291/332 缺口。最终脚本原始收据为 `probes/20261115T214400854554Z/gui-long-path/receipt.json`。
- 当前维护程序的 `test_mysql_maintenance.py` 通过全库逻辑备份、影子还原、损坏备份拒绝、导入失败保留、三种目录切换窗口恢复、账号/存储程序/事件/触发器往返及所属子进程退出；源数据身份不变。收据为 `probes/20261115T213925033826Z/mysql-maintenance/receipt.json`。其中中断恢复是构造的磁盘状态，所属进程实验是刻意终止 wrapper；不计作掉电实验或自然停服。
- 普通中文/空格路径的 `test_instance_workflow.py` 重新通过资源缺失/损坏拒绝、新建双实例、数据库保存读回、实例占用、删除取消与完整删除、辅助协议及 game/DP2/Frida 自然启停（30.332 秒）；GUI 退出 0，无运行时异常或强制清理，只有已知 inotify 缺口。收据为 `probes/20261115T214618299902Z/instance-workflow/receipt.json`，资源前后哈希一致。
- 对 345 字符、不存在且无法取得短名的目标，CLI 在写入前退出 1 并给出明确路径错误，没有创建目标。未测试禁用短名的卷、任意子目录深度或全部 UNC 场景，不修改系统短名设置。

原始失败与中间夹具错误继续保留于 `P13-20261116-long-path/`：首版文件夹选择器显示短名，已修复后重新跑完整流程；另有漏点还原确认框、快速探针等待错误状态文本的问题，均不作为产品通过依据。最终程序未修改原版 ELF、数据库程序和固定 ZIP；宿主沿用已验证的 P9/P11 程序。

最终交付为 `P13-20261116-long-path/delivery/`，GUI、维护程序、宿主、ZIP 与 `resources.ini` 均与上述实际回归使用的 `package2/` 字节一致，仅更新随包文档。阶段收据和源码/程序/验证记录哈希保存在该外部阶段目录。

## 当前客户端实际启动（2026-11-16）

P17 使用 P16 当前产品包与独立冷实例副本，在同一 Windows 10 x64 10.0.19044 上重试；32 位客户端可执行文件及原版 PVF 的哈希与 P12 副本相同。此时自写 D3D9 探针已能枚举一个适配器并创建窗口化设备，全屏设备仍返回 `0x8876086c`；这只说明探针结果变化。客户端副本保持 `mode=fixonly`、`simplified_pvf=false`，并将 `skip_script_hash_report` 设为 `false` 以保留校验。重新生成测试 RSA 配对，只在服务副本使用测试公钥及合成账号，没有修改原客户端、固定资源或认证逻辑。

本次历史尝试的实际结果如下：

- 首次普通启动创建了主窗口，后续无响应；正常关闭请求无效，确认副本进程路径后强制清理，保留的真实句柄记录退出 1。
- RDP 会话变为 Active 后再次普通启动，出现“公告”错误框，截图未呈现错误正文。该进程自行以 `0xC0000005` 退出；Windows Application Error 1000 的进程 ID 与副本路径一致，记录故障模块 `ntdll.dll` 版本 `10.0.19041.1288`、偏移 `0x5f583`。该模块位置不能独立证明堆、显卡、插件或运行时的具体根因。
- 另一次调试启动没有进入主窗口，超时后强制清理；没有得到可用于确定根因的崩溃现场，不将其作为普通启动结果。该次尝试在进入认证前结束。

服务自然初始化 31.151 秒；客户端尝试结束后经 GUI 正常整体停服并退出 0，无服务端运行时异常或强制清理，仅有已知 inotify 291/332 缺口。测试公钥已恢复，冷副本来源的数据身份不变。该阶段没有增加 ELF 补丁。

P17 证据位于 `P17-20261116-client-retry/`，普通启动异常为 `client-exit-5144.json`、`client-crash-5144.json`；服务原始收据为 `probes/20261115T225749761511Z/client-business/server-receipt.json`。该阶段 `delivery/` 只更新随包使用说明，程序、资源及 `resources.ini` 与实际使用的 P16 包字节一致。原客户端及 P12 来源副本的四个关键文件哈希均未改变；客户端、账号、密钥、截图和私有日志只保留在仓库外。以下 P12 记录保留为先前环境的历史事实。

P12 使用 P11 最终产品包、独立服务实例和用户客户端的完整副本。环境为 Windows 10 x64 10.0.19044；32 位 `DNF.exe` SHA-256 为 `246b838163fa7c71aa0445fa4aafde04e7ac72aa72855a4b2a7eaeed5eeae264`。客户端副本使用与固定服务匹配的原版 PVF，配置为 `mode=fixonly`、`simplified_pvf=false`，未将 jbz69 定制 PVF 的兼容计入本轮。

- 服务副本自然初始化 31.034 秒。测试只在副本库创建合成账号；客户端原有 gate 私钥与固定服务公钥不匹配，另用 Windows CAPI 生成新的测试用 RSA 配对，仅替换服务副本公钥并正常重启 game。token 采用原版字段布局和 RSA PKCS#1 type 1 运算，没有跳过认证，也没有使用历史私钥。
- 实际启动客户端后，在认证前弹出“图表系统建立失败”。同一会话的自写 32 位 D3D9 探针显示 `Direct3DCreate9` 成功、适配器列表为空，进程位于已断开的 RDP session 2。系统显卡型号存在不能代替当前进程可枚举适配器。该次故障发生在客户端认证之前。
- 通过客户端对话框实际按钮关闭，最终进程已不存在，未强制结束；未保留最终退出码，不记录为退出 0。服务正常逆序停止、GUI 退出 0，无运行时异常或强制清理，仅有已知 inotify 291/332 缺口。服务副本测试公钥在停服后恢复。
- 原客户端 `DNF.exe`、`ijl15.dll`、`Script.pvf` 与 `GameSettings.toml` 前后哈希一致，未运行或修改原目录。合成账号、测试私钥、客户端副本和私有日志全部保留于仓库外，未进入 Git。

原始服务收据：`probes/20261115T210911437839Z/client-business/server-receipt.json`；图形失败、独立 D3D9 实验、公钥恢复及原客户端身份记录位于 `P12-20261116-client-business/`。这是该阶段被图形环境阻塞的客户端历史尝试。

## Frida 热加载与旧实例升级（2026-11-16）

P11 使用 P9 最终交付的 GUI 与双架构宿主，未改运行时代码或固定资源。环境仍为 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT；不能外推到其他操作系统。

- 新增 `test_frida_reload.py`：从仓库 ZIP 释放独立副本，以自写 Lua/JS 夹具验证原版 Gadget `on_change=reload`。覆盖写入后 5.368 秒、临时文件原子替换后 5.014 秒，Lua 均收到新版 JS 的实际 RPC 返回值；正常按夹具预期退出 42，无异常或强制清理。只允许现存 inotify 291/332 缺口，其他运行时缺口使测试失败。收据：`probes/20261115T204835098486Z/frida-reload/receipt.json`。这是 game 自然启动前的接口验证；证明当前 Gadget 的轮询回退可用于这两种保存方式，没有实现通用 inotify。
- 旧 `i686/`、`x86_64/` 布局实例的独立副本完成 19 项列表、两轮 15-peer 协议、单服启停、哈希拒绝、逆序停服、协调备份及正常关闭；`runtime_faults/runtime_gaps` 均为空，无强制清理。收据：`probes/20261115T204801243691Z/gui-services/receipt.json`。该脚本未运行 game 或安全拓扑。
- 另一个旧布局副本完成 game 原生初始化（30.932 秒）、整体正常停服和插件释放，日志包含 `main() exited OK`、Frida dispose、DP2 unload；所有服务无运行时异常或强制清理，只剩 game 的 inotify 291/332 缺口。原生日志在本次运行前移开，避免以旧启动标记误判。收据：`probes/20261115T205212232098Z/legacy-startup/receipt.json`。
- 测试前后原实例的数据库及频道配置目录身份相同，原清单哈希与两轮副本收据一致；仅运行独立副本。身份记录、验证副本和源码哈希位于 `P11-20261116-reload-upgrade/`，升级与冷副本回退步骤见使用文档。该专项使用上述数据库版本及独立副本。

## 原版安全组件诊断（2026-11-16）

P10 用当前 x86 宿主和固定原版 zergsvr、gunnersvr、secagent 实际运行。三个组件均通过原版 loader、用户库及共享 mmap pipe 初始化，未出现 syscall 缺口、访问异常或强制清理；完整安全链仍失败，具体阻塞如下：

| 原始配置下的组件 | 实际结果 |
| --- | --- |
| zergsvr | 向配置服务取信息失败，`init_instance fail. ret=290010039`，退出 183 |
| gunnersvr | 连接 `127.0.0.1:9000` 的安全监控失败，`init_app fail. ret=5092`；尽管退出码为 0，初始化仍失败 |
| secagent | 原生日志记录游戏通道、游戏数据及 DPSDK 配置加载成功；缺少 `cfg/restrict.txt`，限制功能关闭 |

原始配置收据：`probes/20261115T203912478274Z/security/receipt.json`。只在新诊断副本将 zerg 模式由 `cfgsvr` 改成原版支持的 `cfgfile` 后，原程序拒绝 `svcid.xml` 重复条目（`ret=5016`，退出 152）；收据：`probes/20261115T204117221564Z/security/receipt.json`。再仅删除三条字节相同的重复条目后，三个进程进入循环并正常停止，但 `[31|570001]` 安全监控与 `[30|570011]` zerg 均指向 9000，形成自连；`[2|1]` 配置端点 9001 无实际对端，日志仍有未认证 peer 超时及通道发送失败。该轮 `connect monitor succ` 和进程退出 0 均不能作为安全协议通过，收据：`probes/20261115T204227444589Z/security/receipt.json`。

固定 ZIP 不含这套安全组件对应的独立配置中心/监控可执行资源；现有 DNF monitor 不能冒充其角色。没有修改仓库 ZIP、产品默认配置或引入参考工程组件。诊断脚本、配置差异、原版反汇编及收据汇总位于 `P10-20261116-security/`。下一步需要匹配的原版对端和拓扑，不能用扩大 syscall 实现、自连或默认成功替代。

## game/Frida 信号与文件映射（2026-11-16）

P9 修复来自实际原版路径的三个缺口：Frida 注册 `0x44000004`（SIGINFO/RESTORER/NODEFER）被拒；验证码字体 `/home/neople/game/captcha_font/SeoulHangangL.ttf` 的 9093120 字节只读私有映射被送进 ELF 加载器；连续内存的 munmap 横跨多条匿名记录被拒。触发收据为 `probes/20261115T202233188700Z/startup-compat/receipt.json`，保留原始诊断。运行环境为 Windows 10 x64 10.0.19044，工具链为 LLVM-MinGW 20261104 MSVCRT。

- 双架构信号夹具通过普通自动屏蔽、NODEFER 同信号嵌套、NODEFER 加显式 action mask 的延后投递和逐层掩码恢复；原版 glibc sigaction/raise/restorer 与四种跨进程架构组合继续通过。
- 双架构 VM 夹具通过跨两条真实相邻 Windows allocation 的部分/完整解除、两端保留页、重复空洞、非对齐及溢出拒绝；八线程 VM 并发继续通过。
- 双架构文件/maps 夹具通过只读 fd 的私有 COW、视图间写隔离、不回写文件、不移动 fd、4 KiB 偏移、EOF 页尾零填充、部分解除和关闭 fd 后的身份；普通文件执行映射、EOF 外整页及坏 fd 均明确拒绝。原有共享视图和跨进程可见性继续通过。
- 原版 game/DP2/Frida hook 与双向 Lua/JS RPC 正常退出 42，无强制清理；收据为 `probes/20261115T202814737760Z/game-fixture/receipt.json`。只剩 inotify 291/332 的 ENOSYS，signal 和 munmap 缺口消失。
- 独立副本的 GUI 整体启动、game 原生日志初始化和逆序自然停服通过，game 初始化 30.983 秒，保留 `main() exited OK`、Frida dispose、DP2 unload；所有服务无运行时异常或强制清理。收据为 `probes/20261115T202902393057Z/startup-compat/receipt.json`，仅剩 inotify 两项缺口，字体 mmap ENOSYS 消失。
- 最终宿主的 GUI 完整回归通过两轮 channel/relay/monitor/STUN 协议、单服启停、哈希拒绝、19 项分组/筛选、逆序停服及协调备份，正常关闭且无运行时异常/缺口或强制清理；收据为 `probes/20261115T203202599925Z/gui-services/receipt.json`。Frida item reset 与既有共享 msync 另行通过；这轮 GUI 专项没有运行 game 或完整安全拓扑。

阶段程序、源码哈希及验证副本位于仓库外 `P9-20261116-game-compat/`。开发中曾将数据文件的 EOF 长度检查误用于含 BSS 的 ELF 预留，造成 libstdc++ 加载失败；该中间失败保留在 `probes/20261115T202745817856Z/game-fixture/receipt.json`，最终实现将两条路径分开。没有修改原版 ELF 或资源 ZIP；当时同步异常信号转交、备用信号栈、通用 SIGBUS 和 inotify 另行跟踪。

## DBMW/manager 停服修复（2026-11-16）

在 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT 上，已从固定原版 ELF 确认 P7 停服访问异常的原因：原版 Free/析构没有 join 网络工作线程，TCP 的实际退出标志又与基础 stop 写入的字段不同。`service.c` 仅在两个已核验哈希的执行副本上补充停止、取消 DBMW 阻塞接收、等待自然退出和原版 guest join，再继续全部原有清理。身份、旧字节和恢复方法见[实现说明](architecture.md)，只读参考与独立实现边界见[来源记录](third-party.md)。

- 双架构宿主构建和固定资源打包通过。原始指令/虚表、构建收据及本轮结果保存在外部 `P8-20261116-service-stop/`。
- `test_service_shutdown.py` 的六轮通过：manager 和三个 DBMW 在三类网络线程刚创建时立即停止，另两轮等待稳定运行后停止；每轮均完成 accept/TCP/UDP 三个真实 join，保留原版 `Application Stop!` 和退出码 1。无运行时异常/缺口、无强制清理，磁盘 ELF 不变。收据：`probes/20261115T200717827812Z/service-shutdown/receipt.json`。
- `test_gui_services.py` 完整通过 19 项分组/筛选、两轮 channel/relay/monitor/STUN 协议、单服停止/重启、日志与 ELF 哈希拒绝、逆序整体停服、数据库协调备份和正常关闭；26 项检查完成，`runtime_faults/runtime_gaps` 为空，无强制清理。收据：`probes/20261115T200853543048Z/gui-services/receipt.json`。
- `test_instance_workflow.py` 完成新建双实例、数据库保存/恢复、资源拒绝和删除保护、15 个辅助服务协议，以及 game/DP2/Frida 自然启停；game 启动 30.264 秒，所有服务无访问异常和强制清理。game/Frida 仍有 `rt_sigaction`、文件 mmap、部分 munmap 与 inotify 的 ENOSYS，不能称为零兼容缺口。收据：`probes/20261115T201137905036Z/instance-workflow/receipt.json`。
- 回归现在精确读取退出码，避免将 126 误匹配为 1；停服适配明确失败也计入集成异常。首轮 UDP 关闭入口错误及随后诊断行交错造成的专项失败均保留原始现场，未写成通过。

这些结果证明上述原版服务的网络线程退出与对应 GUI 路径；完整客户端、安全链、生产负载和 Win7/11 仍不在本轮验收范围。

## robust mutex 退出恢复（2026-11-16）

双架构独立夹具通过 owner death 原子更新、真实等待者唤醒、负 futex_offset、链内/链外/已解锁 pending 节点，以及错误长度、坏指针、环形链表和 PI 拒绝诊断。进一步使用固定资源内原版 glibc 2.17/libpthread，真实 pthread 持有 robust mutex 后退出，另一线程得到 EOWNERDEAD，修复后可重新持锁；放弃修复后得到 ENOTRECOVERABLE。双架构 futex/TLS/VM 并发和诊断回归通过，原版 game/Frida hook 与双向 RPC 正常退出，无强制清理，robust list ENOSYS 消失。收据在外部 `P4-20261116/robust-receipt.json`。未将结果扩展到 PI 或跨进程 futex。

## proc maps 生命周期（2026-11-16）

双架构文件夹具验证了 PROT_NONE、逐页 r/w/x 变化、部分 munmap 的空洞、全部释放后消失，以及共享文件的偏移、中文路径和关闭描述符后的 inode。八个 guest 线程进行映射/权限/释放操作时，主线程反复读取 maps 快照；双架构 VM 与并发检查通过。原版 game/DP2/Frida hook 和双向 RPC 正常退出 42，无强制清理。环境仍为 Windows 10 x64 10.0.19044；收据及哈希保存于外部 `P4-20261116/maps-receipt.json`。该专项覆盖上述内存映射及并发行为。

## P5/P6 交付链历史脚本结果（2026-11-16）

最终源码宿主、GUI、数据库维护程序和统一资源包已在外部 `P6-20261116-madvise3/package/` 生成。新实例回归通过中文/空格路径双实例、资源缺失和损坏拒绝、存档保持、实例锁、取消删除与 reparse point 保护，15 个辅助服务的 channel/relay/STUN 协议，以及 game/DP2/Frida 自然启动和正常关闭。资源编码往返、19 项固定映射、eventfd、文件/maps、双架构 `SA_SIGINFO`/`rt_sigreturn`、TLS、VM 并发、匿名 `MADV_DONTNEED` 保留映射、诊断、robust mutex、Frida item reset 和 Lua/luv timer 均通过；未发生强制清理。

固定停库副本的 MySQL 维护回归通过完整逻辑备份、损坏备份拒绝、失败导入现场保留、影子还原字节核对、账号/例程/事件/触发器、冷快照和 rename 窗口恢复；源数据未改变。GUI 服务专项完成 19 项分组/筛选、15 个 peer 协议、单服停止/重启、真实日志、ELF 哈希拒绝、逆序停服、数据库身份和备份流程，全部正常关闭；最新收据的 `runtime_gaps` 为空，且未发生强制清理。最新专项收据为外部 `probes/20261115T165539418613Z/gui-services/receipt.json`；较早的 `probes/20261115T164114515975Z/gui-services/receipt.json` 保留了 `rt_sigaction` 缺口，不能继续代表当前源码。实例和数据库收据仍分别为外部 `probes/20261115T161134156596Z/instance-workflow/receipt.json` 和 `probes/20261115T161409615934Z/mysql-maintenance/receipt.json`。

## eventfd 与插件路径（2026-11-15）

固定 game/Frida 实际调用的 eventfd/eventfd2 已独立实现。双架构计数读写、溢出拒绝、信号量、阻塞跨线程通知及 poll/epoll/select 回归通过；原文件、网络及并发关闭回归保持通过。最终宿主运行原版 game、DP2 和 Frida hook/双向 RPC 夹具正常退出 42，无强制清理，未再出现 eventfd ENOSYS。

GUI 插件专项 `20261115T155020067625Z` 使用前一版 eventfd 宿主完成 Lua-only/Frida 开关、真实模块观测、双向 RPC、关闭插件后 game 自然启动（30.890 秒）、原版辅助协议、正常关闭及源数据库不变；最终 select/中断细节由原语与最终 game 夹具验证。12 次 relay 独立启动重连未复现旧崩溃，不能声明根治。inotify 和部分 signal/VM 语义仍有明确缺口；非 PI robust list 已由后续专项补齐。完整收据见外部 `P4-20261115/eventfd-receipt.json`。

## 完整资源目录（2026-11-15）

新资源基底 v4 清单与新建实例统一为 Linux 根目录树，取消顶层 i686/x86_64；657 个资源成员无路径冲突，全部 ELF、库、密钥、PVF、插件和种子原字节保持不变，仅服务模板 root 改为点号。父提交与外部 resource-layout-20261115/original 保存恢复来源；不移动已有实例。

当前新包在 Windows 10 x64 10.0.19044 上通过资源缺失/损坏拒绝、中文空格路径双实例创建、存档保持、锁与删除保护，15 个原版辅助服务的 channel/relay/STUN 协议，以及 game/DP2/Frida 自然启动（30.348 秒）和正常停服，无强制清理。实例事后核对确认 19 项共用根路径、游戏 ELF/PVF 和两种加载器完整。19 个映射与六种输入拒绝、12 种编码字节往返及 121 ELF manifest 生成通过。原始收据在外部 `resource-layout-20261115/` 与 `probes/20261115T153606931567Z/`；不扩展为客户端或完整安全链通过。

## ELF 诊断实现进度（2026-11-15）

当前双架构已通过真实 guest 访问异常、符号/寄存器/指令/栈帧诊断、重复 ENOSYS 计数夹具；19 个原版服务映射与六种错误拒绝、入口、TLS、八线程 VM 和 futex 回归通过。固定资源全部 121 个 ELF 的离线 manifest 已生成。线程退出使用单次内核日志写入，避免 CRT 日志与 exit_group 并发导致的退出故障。

带诊断宿主的 GUI 回归 `20261115T152941288208Z` 完成两轮 channel/relay/STUN 协议、逆序停止、协调备份和正常关闭；整轮最终因新暴露的 ENOSYS 记录而失败，不能写成零缺口通过。记录包括 glibc robust list 与 signal flags 等回退路径；这些以前存在但没有统一日志。旧 relay 崩溃本轮未复现，尚未证明修复。清单与收据见外部 `P3-20261115/`。任意缺失导入的寄存器现场及无帧指针的完整栈展开仍未完成；proc maps 页级生命周期已由后续专项补齐。

## 当前 GUI 工作流阶段（2026-11-15）

P2 实现四组折叠、状态/功能筛选、选择保留、服务元数据及分层就绪状态；维护摘要显示数据库身份、停服计划、目标和结果。Windows 10 x64 10.0.19044 上当前 GUI 编译通过，100/125/150% 模拟 DPI 的矩形检查和截图已核对；独立维护回归验证了 15 项服务按清单逆序停止、数据库正常停库后备份、结果与目标显示，没有强制清理。

较早的 P2 服务完整回归 `20261115T151140773105Z` 通过。最终 GUI 的两次协议复测分别复现原 relay `0x0805b91a` 访问异常，以及 channel TCP bind 失败；前者 GUI 正确显示退出，后者进程仍存活但接口不可用。这些失败说明进程状态不能代替协议验证，仍保留为 P3/P4 的实际问题。该阶段没有修改运行时。原始失败、维护和布局收据及二进制哈希见外部 `P2-20261115/p2-receipt.json`。

## P1 GUI 布局阶段

本阶段把 GUI 改为顶部实例上下文、左侧数据库/服务分组、右侧服务详情与日志的两栏布局。服务列表改为单列并显示四类分组标记，去除 `DrawFocusRect()` XOR 焦点框，加入 DPI 变更后的重新布局。源码构建和收据位于仓库外的 `../x/dnf-native-output/P1-20261115/`。

在 Windows 10 x64 10.0.19044、LLVM-MinGW 20261104 MSVCRT 上，P1 完成以下检查：

- GUI 使用 `-Wall -Wextra -Werror` 编译通过，构建收据记录程序和源文件哈希。
- 独立布局探针在 100%、125%、150% 模拟 DPI 和连续窗口尺寸下检查所有可见子控件矩形，`gui-layout-receipt.json` 中 3 组结果均无越界或非正尺寸，并保留截图。
- `test_gui_services.py` 使用新的 GUI 包完成 19 项服务加载、15 个原版服务协议、单服务停止/重启、真实日志显示、ELF 哈希拒绝、整体逆序停服、数据库协调备份和正常关闭；`runtime_gaps` 为空，未发生强制清理。

该阶段记录 GUI 布局和既有服务控制回归。

## 仓库清理

清理以 `fbb11f3` 为基线，撤除 23 个旧导入、CAB 重建、阶段诊断及已替代的测试程序，`tools/` 从 18 个脚本收敛为当前构建所需的 7 个。ELF 依赖读取并入基底核验；窗口、协议、目录身份和私有资源夹具从旧程序中提取。现有源码与两个资源 ZIP 未修改。

保留的加载器、channel、relay、bridge、Lua/Frida 专项直接使用固定 ZIP 中的资源；GUI 服务专项从停库实例建立副本，并按当前实现检查运行时可用的两项协调维护操作。旧 GUI/CAB 初始化程序不再充当当前交付验收。Python 子进程显式使用 `-B`，原有缓存已移到仓库外。

81 份历史证据合并为 `history.json`，逐份与清理前提交的 JSON 内容和原始 Git 文件哈希核对。当前文档链接及资源来源指针已同步更新，历史内容可按原文件名定位。

本轮在 Windows 10 x64 10.0.19044、Python 3.14、LLVM-MinGW 20261104 MSVCRT 上实际完成以下检查，脱敏摘要及源码/程序哈希见 [cleanup.json](evidence/cleanup.json)，私有原始日志与实例保存在仓库外：

- 完整构建与 `../x/dnf-native-output/package-cleanup/` 打包；39 个 Python 模块语法与导入检查、文档链接、7 个入口及公共夹具的仓库内输出拒绝；仓库没有 `build/`、缓存或其他生成输出。
- 精简后的依赖读取与旧实现逐一比对基底内 121 个 ELF；81 份历史证据的内容和 Git 原字节哈希一致。
- 15 项映射、入口、内存、线程、文件、网络、信号和真实动态加载器脚本回归；Lua timer、Frida hook、双向 RPC、缓存 reset 边界与恢复夹具，以及实际资源编码往返。
- 独立 channel 拆/连包与 relay 转发/断开及 3 轮重连；bridge 版本/脚本协议和真实 game channel proxy。
- 新包双实例创建、资源故障拒绝、数据保留、窗口占用、取消与完整删除；15 个辅助服务协议及 game/DP2/Frida 自然启停。本次 game 启动约 30.060 秒，正常停服，没有强制回收。
- GUI 单服正常停止/重启、真实日志、损坏 ELF 拒绝、两次整体启停与协调备份；官方 MySQL 初始化、TLS、影子还原、失败保留、冷快照、回滚、中断恢复，以及 GUI 从运行态停服再备份。

该阶段保留 GUI 插件模式与日志查看专项，并通过导入检查；两项专项在 P37 已重新执行通过。Win7/Win11 环境另行记录。

## 上轮目录与构建整理

本次把源码按 runtime/controller/database 功能归入 `src/`，测试与探针统一到 `tests/`，说明文档合并为四份。原独立许可证目录已撤除，必要声明保存在 [third-party.md](third-party.md)。

`resources/native.zip`、`mysql.zip` 和 `baseline.ini` 与 [p20 交付记录](evidence/history.json#/records/p20-instance-delivery.json)中的对应哈希一致。两个 ZIP 作为固定基底随仓库保存；当前宿主、维护工具和 GUI 从源码重新构建。正常打包的资源输入来自仓库基底，自研程序来自本轮外部构建输出，不再读取历史资源目录、原数据库或旧 CAB。

本轮在 Windows 10 x64 10.0.19044、Python 3.14 和固定 LLVM-MinGW 20261104 MSVCRT 上完成以下新检查，完整原始收据保存在仓库外的 `../x/dnf-native-output/`，脱敏摘要见[整理阶段证据](evidence/reorganization.json)：

- 外部输出路径的双架构宿主、数据库维护程序、GUI 完整构建与 ZIP 包生成；四个当前构建入口实际拒绝仓库内输出，仓库没有 `build/`。
- 基底全部 19 个服务的固定地址映射、四类错误输入拒绝，以及入口、VM、并发、TLS、futex、文件、同步、网络和信号等 13 项脚本回归。
- 资源内简繁中文、韩文与 UTF-8 的实际 12 项字节往返转换。
- 新包真实双实例生命周期、资源缺失/损坏拒绝、数据保留、窗口占用、取消与完整删除、15 个辅助服务协议；game/DP2/Frida 自然启动约 29.652 秒，正常停服，无强制回收。
- 实例内官方 MySQL 初始化、TLS 读写、备份还原；独立私有副本的影子还原、损坏拒绝、失败保留、冷快照、自动回滚和中断恢复；GUI 从运行状态逆序停服后备份，均正常完成。
- 迁移脚本的语法/导入检查、文档链接、13 份必要原始声明内容核对，以及最终包与实际测试包的程序、ZIP 和运行清单字节一致性核对。

最终审阅构建为 `../x/dnf-native-output/package-review/`。它与外部实际运行的 `package-clean/` 使用相同 GUI、双架构宿主、维护程序、两个 ZIP 和 `resources.ini`，仅附带说明文档更新。历史 `p20` 是迁移前版本；该阶段的 relay 故障按当时收据保留。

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
| 真实实例与 core | `python -B tests/test_instance_workflow.py --gui ../x/dnf-native-output/package/DNF-Native.exe` | 真实资源故障拒绝、双实例、占用、删除、15 个辅助服务协议及 game/DP2/Frida 启停 |
| 长路径实例 | `python -B tests/test_gui_long_path.py --gui ../x/dnf-native-output/package/DNF-Native.exe` | 274 字符根目录的新建、同目录锁、原版启动/协议、CLI 与 GUI 维护；要求文件系统已有可用短名 |
| GUI 布局 | `python -B tests/test_gui_layout.py --gui PACKAGE_EXE --instance PRIVATE_STOPPED_INSTANCE` | 仅读取停库夹具；网格命中、无重叠/越界、模拟 DPI、日志过滤与截图 |
| GUI 键盘 | `python -B tests/test_gui_keyboard.py --gui PACKAGE_EXE --instance PRIVATE_STOPPED_INSTANCE` | 独立副本的焦点/Tab、方向键/回车/空格、弹窗取消和数据库启停；投递队列键盘消息，未实测物理键盘 |
| 数据库维护 | `python -B tests/test_mysql_maintenance.py --exe ../x/dnf-native-output/package/resources/mysql-control.exe --database-source PRIVATE_STOPPED_INSTANCE` | 私有停库副本的备份、影子还原、失败保留与中断恢复 |
| GUI 停服维护 | `python -B tests/test_gui_maintenance.py --instance PRIVATE_INSTANCE --gui ../x/dnf-native-output/package/DNF-Native.exe` | GUI 从运行态逆序停服再备份 |

所有运行数据写入仓库外的 `../x/dnf-native-output/`，不在仓库内创建输出目录。GUI 测试需要可交互桌面，固定游戏端口应空闲；测试仅操作自己创建或明确传入的私有实例。现存测试已解除对原始安装包、原数据库、历史 sysroot 和旧布局交付包的依赖；动态用户库、协议和插件夹具从仓库 ZIP 解出到独立副本。

`gui_support.py` 集中窗口、列表和截图函数；`runtime_support.py` 集中基底解包、目录身份与停服事件；`probe_core_protocols.py` 集中 channel/relay/STUN 协议及独立探测入口；`game_fixture.py` 仅运行显式 Lua/Frida 夹具。专项结果由调用这些辅助文件的测试收据记录。

保留的专项入口还包括 `test_channel.py`、`test_relay.py --reconnect-rounds N`、`test_bridge.py --db-config PRIVATE_JSON [--game-proxy]`、`test_gui_services.py --instance PRIVATE_STOPPED_INSTANCE --gui PACKAGE_EXE`、`test_gui_logs.py` 和 `test_gui_plugins.py`。bridge 专项要求指定实例的数据库已在 3306 运行，使用明文 bridge 格式的私有连接文件及当前官方客户端；GUI 服务与插件专项从传入的停库实例创建私有副本。详细参数见各入口的 `--help`。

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

## P20 历史 jbz69 PVF 对比（2026-11-16，修复前）

指定文件为 `D:\cache\dnf-runtime\opendnf-win-jbz69\clients\jbz69\Script.pvf`，SHA-256 为 `b3272eb24a775fea590eb0bf9d22c4876e2cc44720d505b83227fb01a56156fe`。它与历史 p8 的 `dc444c34…` 文件不同；本轮重新使用独立副本验证，原件未改动，未启动客户端。

| 内容 | 自带 PVF | 当前指定 PVF |
| --- | --- | --- |
| 字节数 | 257,227,917 | 237,990,449 |
| 文件条目 | 411,295 | 439,215 |
| header version 字段 | 48984 | 66282 |
| 装备列表条目 | 72,779 | 88,716 |
| 对目录内未收录的 `atswordman.lay` 的装备引用 | 0 | 46 件装备、101 处引用 |

两份目录和脚本可用相同读取规则解析；尚未验证完整 PVF CRC 算法，不能仅以 version 字段认定容器不兼容。两份均注册相同的 10 个 layout，均没有 `equipment/character/atswordman.lay`。当前指定文件的 26 份语言表均能按 GBK 严格解码，中文可读；本宿主中观察到原程序请求 BIG5 → UTF-8。例如“格斗家”的 GBK 字节按 BIG5 会被读为“跡須模”。当前资源编码夹具的 GBK/BIG5 等往返通过，不等于游戏加载已兼容。

环境为 Windows 10 x64 10.0.19044，原 game ELF SHA-256 为 `da417c5e65918f655afcddb6edfdaf2fa1e77b2f208e5aa397f021fa23b79979`。同一私有实例的当前交付宿主下，自带 PVF 39.172 秒到达新日志 `Init DataManager Success` 并自然退出；指定 PVF 17.098 秒退出 125，未初始化。关闭 DP2/Lua/Frida，使用仅增加崩溃现场读取的私有诊断宿主后，16.047 秒仍在相同路径失败。

实际失败装备为 202204090「猫咪王国白猫咪猫爪 鬼剑士(女)」，其 `[usable job]` 为 `[creator mage]`。`setEquipmentAniScriptLay` 在 `0x089c1d1b` 查找上述模板时，实读 map 为 10 项、iterator 等于 end；原指令随后仍解引用，并在 `0x089c1eb4` 的 snprintf 调用中传入无效格式指针，最终在 glibc strchrnul 访问异常。这是本宿主中的失败现场，尚不能解释同一原 ELF 在 Linux 上为何可用，不能用模板别名、删装备或跳过检查代替兼容修复。

通用同步异常的 Linux 信号转交仍不完整，但原 ELF 默认 SIGSEGV handler 的 dump-core 路径直接调用 abort；没有证据证明仅补信号转交就能修复该 PVF。后续应对照实际正常 Linux 进程的模板来源、解析分支、编码调用、模块与配置，定位第一个行为分歧。本轮没有修改产品代码或二进制，也没有宣布修复。

当前对比、有效运行收据、排除的诊断实验及私有日志位于仓库外 `../x/dnf-native-output/P20-20261116-pvf/`；主要说明为 `PVF对比与兼容问题.md`，机器可读汇总为 `comparison.json`。用户反馈的 Linux 可用结果与本轮 Windows 实测范围分开记录。

## Windows 库函数替代实验（2026-11-16）

按用户提出的精简方向，在仓库外独立实现一个 i686 导入桥接实验，复用本项目 `elf.c` 的哈希校验和映射，依据实际 ELF 符号及 i386 重定位规则，将原 game 的部分库函数导入绑定到 Windows CRT。未使用 `win-port` 的源码、加载器、补丁、配置或编译产物；未加载 Linux 动态加载器、glibc、DP2 或其他插件，未改写 game 指令或输入文件。未实现的强导入在第一次调用时以 122 明确失败，未解析弱符号按 ELF 规则为零。

环境为 Windows 10 x64 10.0.19044，实验程序为 i686，使用固定 llvm-mingw 20261104 的 clang 23.1.5。目标原 game SHA-256 与上节相同。实验执行原 ELF 的 `PackSet` 构造、`open`、`get` 和析构；`open` 使用从原 `InitRDARScript` 指令核对的模式 1。两份 PVF 均成功读取目录和文件，抽取的 5 份文件与此前独立离线解析器的结果逐字节相同；另 3 项不存在检查一致。两份均未找到 `equipment/character/atswordman.lay`，指定 PVF 能读到此前失败装备的 462 字节脚本。实际调用 11 种导入接口，没有触发未实现接口。

这证明 Windows 库函数替代能够执行上述原版 PVF 包读取路径，该实验在包读取路径后结束；后续正式 PVF 修复及初始化记录见 P23／P24。实验 EXE 为 284,160 字节，不能与完整宿主的大小或初始化耗时直接比较。单个 game 有 287 个未定义动态符号；其余服务、Linux DSO 及两种位数的 ABI 仍需分别处理。固定 `native.zip` 的根部 `lib/`、`lib64/` 共 54 个文件，未压缩 19,758,783 字节、压缩数据 9,003,132 字节；这是这两个目录的当前占用，不能作为整个产品移除 Linux 依赖后的净收益。

本阶段决策：保留独立实验作为对照手段，当前产品继续使用原版 Linux 用户库；在证明完整原 game 初始化、当前 PVF 差异及实际插件需求之前，不作整体替换或删减固定资源基底。可复现入口为 `python -B ../x/dnf-native-output/P21-20261116-native-import-probe/run_probe.py`，源码、逐项重定位记录、构建身份及结果均在该外部目录；主要说明为 `原生导入替代实验与决策.md`，收据为 `receipt.json`。

## 历史路径与来源对应

原阶段 Markdown 已合并；原内容可从 Git 整理前提交 `f7d57f5` 复核，例如 `git show f7d57f5:docs/20-instance-delivery.md`。81 份历史 JSON 合并到 [history.json](evidence/history.json)，通过 `records` 下的原文件名定位，数据内容保持不变。`original_sha256` 记录合并前每份原文件的哈希，精确原字节可从其 `source_commit`（`fbb11f3`）恢复。原有路径、哈希、命令和本机 probe 位置都是当时的身份记录，不自动替换为新路径或实测结论。上轮整理收据仍单独保留为 `reorganization.json`。

| 历史路径 | 当前位置 |
| --- | --- |
| `runtime/` | `src/runtime/` |
| `delivery/controller_gui.cpp` 及 GUI 头文件 | `src/controller/` |
| `delivery/mysql_control.cpp`、`mysql_operations.h` | `src/database/` |
| `delivery/win32_files.h` | `src/win32_files.h` |
| `third_party/miniz/` | `src/third_party/miniz/` |
| 仍适用的测试、协议和插件夹具 | `tests/`；公共函数从历史阶段程序中提取 |
| 原始导入、CAB 重建及已替代的阶段测试 | 已撤除，原件见清理前提交 `fbb11f3` |
| 根 README、THIRD_PARTY、LICENSES、阶段 Markdown | 本目录四份文档；必要原始声明见 `third-party.md` |

资源来源和参考边界仍以原始输入身份、ELF 观察和独立实验为准。参考工程未接入本次构建和验收链，本次整理不改变历史失败或降低验收标准。


## relay 并发描述符故障定位（2026-11-16）

针对固定原版 `df_relay_r` 的偶发访问冲突，增加了默认关闭的 `DNF_NATIVE_EPOLL_TRACE=1` 定向日志，记录 epoll 创建、注册/修改/删除、等待结果和返回事件的 fd/data 关联。

目标环境为 Windows 10 x64 10.0.19044，guest 为 i686 relay ELF；SHA-256 为 `39c87b68408a82f840808c09c520b911c01176349af9eaa3bf071cce2295c3eb`。

- `python -B tests/test_relay.py --reconnect-rounds 3` 通过：TCP 双向转发、分片/合并请求、UDP 断开、无关连接保留和三轮重连均通过。
- 初期实例工作流脚本退出 0；收据为 `../x/dnf-native-output/probes/20261115T191758019436Z/instance-workflow/receipt.json`。当时脚本尚未汇总所有服务的未处理异常，不能据此证明全部服务正常退出。
- GUI 服务回归中的 channel、relay/monitor、STUN、ELF 哈希拒绝和 relay 重启通过；`dbmw_guild` 缺少 `Application Stop!`，其 stderr 实际保留了 `CTcpHandler::GetEventPtr()` 访问异常，因此该次完整 GUI 回归失败。收据为 `../x/dnf-native-output/probes/20261115T192119233108Z/gui-services/receipt.json`。
- 上述早期轮次未复现崩溃，不能单独证明故障修复。

随后使用诊断包 `P7-20261116-epoll-trace-final/package` 的实例回归再次失败，收据为 `probes/20261115T192913835376Z/instance-workflow/receipt.json`。失败发生在辅助协议和 game 启动前，GUI 正常退出、无强制清理。relay 原始诊断显示两个线程的 epoll 创建都返回 `epfd=3`，随后同一 epoll 内同时出现 listener data `0x4` 和 `0x5`；TCP 线程在 `TManager<RelayService>::getManager()+0x6`（PC `0x805b91a`）把 `0x5` 当作对象指针读取而崩溃。共享描述符分配未同步，使独立 reactor 的事件集混合，已具备具体根因证据。

修复统一了 epoll、socket、文件、管道和 procfs 的描述符预留；eventfd 保持在同一临界区分配。并发夹具还复现了 epoll 销毁与其他 fd 关闭时遍历监听表的竞争，已同步这两项操作。未修改原版 ELF、manager 逻辑或增加空指针兜底。

`test_descriptors.py` 使用双架构自建 ELF、8 个 guest 线程和每线程 200 轮混合分配，检查所有存活 fd 唯一、每组 epoll 只返回自己的 eventfd/data、关闭复用，以及文件打开失败和管道分配不足后的预留释放。修复前失败收据为 `probes/20261115T193434126279Z/descriptors/receipt.json`；修复后双架构通过收据为 `probes/20261115T193708425319Z/descriptors/receipt.json`。既有双架构 files、net、ipc、epoll、poll、select/concurrent-close 回归及原版 relay 三轮重连均通过。新包位于 `P7-20261116-descriptor-fix/package`。

新包的实例收据 `probes/20261115T193853281896Z/instance-workflow/receipt.json` 记录了实例/数据库生命周期、channel/relay/STUN 协议和 game/DP2/Frida 自然启停通过（game 启动约 30.525 秒），脚本退出 0、无强制清理。但事后读取全部 stderr，发现 dbmw_guild、dbmw_mnt 和 manager 在停服时仍有未处理访问异常；同时 game/Frida 路径留有明确 ENOSYS。该轮只能认定上述局部路径通过，不能认定完整实例工作流通过或零兼容缺口。原始收据不改写，补充证据见 `P7-20261116-descriptor-fix/integration-postcheck.json`。

GUI 专项收据 `probes/20261115T194156105324Z/gui-services/receipt.json` 再次记录 `dbmw_guild` 停止标记缺失，全部 stderr 同样记录上述三个服务的停服异常。DBMW 固定 ELF 的 SHA-256 为 `0979ef164615e5e3eae006fde74ca2a39a920367dae6a143847dbc0a8d49a967`，PC `0x8057daf` 位于 `CTcpHandler::GetEventPtr()+0x9`；manager 的 PC 为 `0x805494f`。固定 ELF 的 dispatch 指令读取到空 handler；P7 提交时尚未定位销毁与线程退出顺序，后续结论和修复见本文顶部 P8 记录。

两项集成脚本在最终清理后汇总所有服务的异常与缺口：实例脚本遇未处理异常必须失败，GUI 脚本提前失败时也保留 `runtime_faults/runtime_gaps`。P7 以保留现场复验汇总逻辑，两轮均检出三个服务异常，当时没有将现场复验写成整轮通过。P8 已修正停服并重新完成完整 GUI 流程；各专项及目标系统结果分别记录。

## 本阶段回归（2026-11-17）

| 范围 | 结果 | 证据 |
| --- | --- | --- |
| Native x86/x64 | 构建通过 | `../x/dnf-native-output/i686/`、`x86_64/` |
| Native GUI | 构建通过 | `../x/dnf-native-output/gui/` |
| Robot Windows | `GOOS=windows GOARCH=amd64 CGO_ENABLED=0` 构建通过；`go test ./...` 通过 | `../x/dnf-native-output/robot-release/` |
| Robot 参数入口 | `robot.exe --help` 退出成功并列出 `--config-dir`、`--stop-event` | 同上 |
| 发布包 | 包含 `DNF-Native.exe`、两个宿主、MySQL 工具、登录器、ZIP 基底和 `robot.exe`；资源哈希写入清单 | `../x/dnf-native-output/package-release/` |
| 默认密钥 | 登录器导出公钥与 `resources/native.zip` 中服务端公钥一致 | `tools/build_login.py` 收据 |

本阶段未改动固定 ZIP 基底；构建、收据和测试现场均在仓库外 `../x/`。当时 Robot 的 Windows 市场内存维护仍依赖 Linux `/proc`；后续已由 Robot 自己的平台层实现并完成实际回读，当前接口见 [Robot 模块](robot.md)。

## 原版 Linux 与 Windows 同机对照（2026-11-18）

测试机为 Windows 10 IoT Enterprise LTSC x64 19044.1288，12 逻辑处理器、约 32 GiB 内存；Linux 对照为 WSL2 5.10.16.3、Ubuntu 22.04.5、输入包 glibc 2.17，在独立 ext4/chroot 副本执行原 ELF。WSL 只用于对照，产品仍直接在 Windows 运行。Linux 完成后正常停服并终止测试发行版，再开始 Windows 测试；该结果不等同于裸机 Linux 性能。

两端采用同一 game ELF `da417c5e65918f655afcddb6edfdaf2fa1e77b2f208e5aa397f021fa23b79979`、仓库 stock PVF `c3dde22a8b19e5deff5c498533e0830d13fec5605e81adeda9373841e6e22dec`、MySQL 5.7.44 冷库、600 个新建 50–70 级角色和 DP2/Frida。数据库完成冷备份、逐文件还原和 SQL 启动验证后，才清理独立副本的两市场库并限定两张 Robot 元数据表；原用户数据库不变。Robot 为 Go 1.26.4 amd64、CGO 关闭，构建收据的 513 项源码/测试/内嵌资源哈希与 `1a17552` 一致；程序保留提交前构建的旧 VCS 元数据。

实际完成 600 手动在线持续 60 秒、600 批量登出、连续 300 秒保持 550+ 的混合移动/喊话/普通摊/分解摊，以及 Web 重启恢复后再连续 120 秒保持 550+。首段有效混合样本 Linux 为 590–600，Windows 为 589–600。

| 有效混合样本均值 | Linux | Windows |
| --- | ---: | ---: |
| game 驻留内存 | 1555.5 MiB RSS | 1441.6 MiB 工作集 |
| Robot 全进程树驻留内存 | 240.2 MiB RSS | 291.3 MiB 工作集 |
| 全部被测进程驻留之和 | 8354.4 MiB RSS | 2786.4 MiB 工作集 |
| game CPU，单核为 100% | 40.2% | 80.1% |
| 600 批量上线操作 | 30.09 秒 | 50.19 秒 |
| 600 批量登出操作 | 20.09 秒 | 20.13 秒 |
| 自动行为排空 | 30.24 秒 | 60.33 秒 |
| 随后整套正常停服 | 26.52 秒 | 41.83 秒 |

全部进程包括 16 个原服务、MySQL、Robot；Windows 还含 GUI、包装器，Robot 子树含 Web 及其 conhost。RSS/工作集可能重复统计共享页，不能与私有提交内存混用。Windows 混合阶段私有提交均值为全套 9665.9 MiB、game 1804.5 MiB；全零池优化减少驻留页，并没有等量消除提交额度。原 Linux 的 bridge/channel 等服务也有很大的预分配池。

game 秒级时钟最大积压为 Linux 6.02 秒、Windows 52.68 秒，主要出现在批量退出/重连；稳态随后恢复。该指标不是客户端 RTT，批量操作返回也不等于原服务已排空全部队列。不能据这组数据宣称已达到裸机 Linux 的全部实时性，或用空载 CPU 推导统一的兼容层损耗百分比。摆摊仍有失败计数，成功条件不是所有尝试零失败。

Linux 未新增 core dump；Windows 最终日志未发现未处理异常、停服失败或额外兼容缺口，正常停服后未残留本轮服务进程。Windows 记录到固定 Frida 的 `inotify_init1`（i386 nr332）及加载器路径的 `inotify_init`（nr291）ENOSYS；它们是[架构边界](architecture.md)已有的轮询回退路径，完整原始记录保留于 `windows-postcheck.private.json`，不能表述为所有 syscall 均兼容。原版部分辅助服务正常信号退出时仍返回 1，日志保留该返回值，不把它重写为 0。

当前用户 PVF `1c831d491f6e108bb80d8db095f121bd54796be699b5e68cedccbc2b3ca58699` 在修正后的原版 Linux 环境仍于 `setEquipmentAniScriptLay -> snprintf -> strchrnul` 崩溃，格式指针为 `0x28`；因此本次资源对照使用 stock PVF，当前用户 PVF 的 Windows 业务结果另见此前收据。不把此固定 ELF/插件/环境组合的失败外推到所有原服部署。

测试环境曾缺少 WSL 启动会话中的 proc/dev/run-shm 挂载、三个误排除的 DP2 core 模块、Linux 原重启脚本需要的 nohup，以及 Windows 手工副本的 log/pid 空目录。已分别修正并保留失败现场；Windows 常规实例创建原本会准备这些目录。Linux 原有 Web 重启的 TERM/KILL 脚本未改动，最终整套停服另用正常信号路径。

统计、冷库哈希、数据库备份、原始失败与修正后收据均位于仓库外 `../x/dnf-native-output/linux-comparison/`；主要入口为 `comparison-summary.json`、`Linux与Windows同机验收对照.md`、`benchmark-windows-stock.private.json` 和 `linux-evidence/measurements/benchmark-stock.private.json`。私有现场不进入 Git 或正式运行包。本轮没有修改产品二进制和 ZIP 基底，正式 `DNF-Native-3.0` 沿用已通过前序客户端业务及三轮热重启的交付。

## Robot 摆摊位置、后台运行与 GM 随包（2026-11-18）

本轮使用独立 stock PVF 实例、固定原 ELF、MySQL 5.7.44 和 Go 1.26.4；
Windows 为既有 Windows 10 x64 19044 测试机，GM 使用 Zig 0.17.0。
没有修改用户原数据库、参考工程或 ZIP 基底。

从 rednf 位置逻辑取得线索后，独立核对原 game 的两个摊位构造函数和矩形判断：
碰撞框均为 160×100，边界接触仍碰撞。Robot 原先横向只排斥到 119，普通摊同区域
换点重试也可能不移动。现修正占位距离，并在重试时调用已有坐标移动路径；仍依赖
原服务确认。两个回归用同一组测试、Git HEAD 生产源码 overlay 复现失败，当前源码通过。
原反汇编、参考文件哈希和实现差异见 `stall-position-source-study.json` 及
`stall-regression-before-after.json`，均在仓库外 `../x/dnf-gm-output/evidence/`。

Linux 首轮实际复现普通摊重试在新 CMD88 回包前读到旧拒绝：底层已重置，
调度层仍保留最多 2 秒的缓存。现补上成功发起后的缓存失效处理，与分解摊已有
行为一致；原 HEAD 源码 overlay 的同一回归失败，修复后通过。全仓 Go 测试与
Windows/Linux amd64 无 CGO 构建通过。

最终候选分别完成 600 目标、120 秒稳态混合负载，原服务创建与展示确认参与统计。
Linux 原 ELF 在已授权的独立 WSL 对照副本运行，不能等同于裸机性能。

| 最终样本 | Linux 原 ELF | Windows Native 原 ELF |
| --- | ---: | ---: |
| 稳态在线范围 | 597–600 | 593–600 |
| 普通摊／分解摊并发峰值 | 38／41 | 42／42 |
| 排空后累计摆摊成功／失败 | 79／3 | 84／3 |
| 排空后累计移动成功／失败 | 3340／0 | 3468／0 |
| 最后稳态样本至自动行为排空 | 30.03 秒 | 50.05 秒 |
| game 秒级时钟最大积压 | 6.01 秒 | 35.86 秒 |

Linux 日志实际出现普通摊、分解摊换点重试后成功。两端仍有位置拒绝和失败计数，
Windows 批量退出仍有较大积压，均列入后续工作。随机地图、已有位置缓存和动态
摆摊策略会改变负载，不能把两轮成功计数当作严格提升百分比，也不推导所有地图
零失败。停止时出现的选角清理超时保留原记录，最终正常排空并整套停服。

Windows 的 Web 与诊断子进程改为分离启动，Linux 保留原 exec.Command 行为。
连续三次实际诊断、Robot 正常重开后的三次诊断均无所属 conhost 或可见黑窗；
重开保持原 game PID，实际登录、移动、登出通过，随后整套正常停服且无候选进程残留。
测试实例曾显式指向旧 Robot，该轮及一次隐藏 conhost 的试验已保留并排除，
最终收据核对了实际运行程序路径。

`resources/DNF_GM.exe` 由独立 dnf-dm-c 源码构建，只将 EXE 随包交付；
打包核对其源码及输出哈希，不携带开发配置。自检零失败，SHA-256
`19089b14479d540294a19c01e1b5689ee257cb6c901a22b14d650c2aab8a63fb`
与前轮已完成真实在线联调的 GM 相同；本轮没有改动 GM 数据层或重新声称全部页面验收。

本轮主要收据为 `stall-cache-final-summary.json`、`stall-cache-linux-load.private.json`、
`tls-call-load-stall-cache-final-20261118.private.json`、`stall-cache-regression-before-after.json`、
`stall-cache-windows-console.json`、`stall-background-windows-restart.private.json`、
`stall-background-windows-restart-console.json`、`gm-bundled-selftest.txt` 和
`gm-bundled-package-check.json`，均留在上述仓库外目录。首轮 Linux 53 成功／13 失败、
Windows 63 成功／0 失败的中间候选记录保留，不混作最终二进制的结果。

## glibc TLS 原子比较交换（2026-11-18）

沿用上一节的 Windows 10 x64 19044、stock PVF、原 ELF、MySQL 5.7.44 和 Robot。
对实际批量离线热点线程采样，65 次 TLS 回退跳板样本中有 60 次为 libc/pthread
取消状态的 `LOCK CMPXCHG`，余下 5 次为 pthread_setspecific 的字节写入。
现场跳板字节与返回函数保留于 `perf-tls-fallback-20261118-threads.private.json`，
不是根据函数名或静态调用次数推断热点。

仅扩展已有 i386 GS 绝对地址直接路径以支持 32 位 CMPXCHG；保留 LOCK 前缀，
由 CPU 执行原子比较交换，每次重新取得当前 TLS 基址。未改变取消状态机、Linux
原库、原 ELF、Robot 或 GM 业务语义。x64 沿用原实现。

原语验证覆盖比较成功与失败、EAX/ECX/EDX 源寄存器、算术标志、无关寄存器和
TLS 基址切换；48 个 guest 线程共享 TLS 字段竞争递增，核对总数和 clear-tid 退出。
双架构各 10 轮 clone 通过，双架构入口、未初始化 TLS 明确失败、raw robust 与
原 glibc robust mutex 的 EOWNERDEAD/recovery/ENOTRECOVERABLE 均通过。
同一组 raw TLS 和 clone ELF 在授权的独立 Linux 对照中也返回预期结果。
首个竞争夹具因新增局部数组触发 SSE 对齐要求失败，已在汇编调用的 C 入口声明
栈重对齐，保留失败收据；没有修改宿主来掩盖夹具 ABI 问题。

相同 TLS 夹具、相同输入各运行五次，i386 本机进程耗时中位数由 0.296215 秒降至
0.151461 秒；x64 为 0.084669／0.084028 秒。它包括进程启动和其他 TLS 指令，
不能外推为整服提升百分比。真实 600 目标、120 秒混合测试稳态为 596–600 在线，
累计摆摊成功 71／失败 1、移动成功 3275／失败 0；自动行为约 55.02 秒排空，
最大 game 秒级时钟积压仍为 35.78 秒，随后连续三次采样恢复到 2 秒以内。
因此本轮证明原子路径的局部收益，未证明批量退出延迟已解决。

随后在同一原 game 中执行 GM 六并发在线增量、当前角色泡点、正常退出存档、
离线增量、溢出与归属拒绝，均通过并恢复原测试值。
本轮亦试过普通下线先返回选角再断开连接；实际 600 负载仍积压 35.92 秒且有选角
超时，已撤回该候选，未进入交付。失败日志和候选差异保留，避免将其作为优化结论。

主要收据位于 `../x/dnf-gm-output/evidence/`：`cancel-atomics-tls-before-after.json`、
`cancel-atomics-{tls,entry,clone,robust}-checks.json`、`cancel-atomics-linux-fixtures.json`、
`cancel-atomics-load-summary.json`、`tls-call-load-cancel-atomics-20261118.private.json`、
`gm-online-extra-cancel-atomics-windows.private.json` 及 `graceful-logout-candidate-rejection.json`。

## 大块清零后的权限缓存（2026-11-18）

沿用上述同机、同实例与原 ELF 基线。原子路径优化后的热态重登和退出采样中，
最热线程 893 个样本有 464 个落在 `ZwQueryVirtualMemory`；现场查询对象为私有
已提交页，主要属于同一大块池。根因是每次大块清零都清空整个权限缓存，导致
后续访问重新查询。没有据此扩大缓存或更改原 game 的连接池、异常与退出逻辑。

`zero.c` 在既有映射锁内核对并恢复相同私有可写页后保留权限缓存；映射、保护、
brk 等真正改变有效范围或权限的路径仍失效。双架构零填充、VM、TLS 检查通过；
新增实际 write 暖缓存、清零后访问、PROT_NONE 后拒绝及恢复权限后访问的验证。
原有精确零字节、边界、共享别名、文件 COW、非零填充、可执行页和预加载插桩
检查继续通过。两架构 48 MiB 清零检查各减少 50,327,552 驻留字节，提交量保持
不变。同一零填充 ELF 与原 glibc 在独立 Linux 对照中，普通与预加载两条路径
均返回预期结果；这里只核对语义，没有比较 Linux 常驻内存。

最终候选同时包含 TLS 原子路径和权限缓存修复，Robot、GM 保持上一轮版本。
600 目标、120 秒混合测试稳态为 596–600 在线，摆摊成功 83／失败 1，移动成功
3416／失败 0。排空约 30.01 秒，最大 game 时钟积压 15.73 秒，随后连续三次
采样恢复至 2 秒内。仅含原子路径的上一候选为 55.02 秒／35.78 秒。两轮随机
地图和摆摊行为不同，稳态 game CPU 分别为 36.48／31.73 秒，不能由此宣称
统一吞吐或 CPU 提升百分比，也不能宣称剩余积压已经解决。

同进程再次热态重登达到 600 在线，采样轮最大时钟积压为 12.03 秒并正常排空。
最热线程 919 个样本中权限查询为 2 个，多数样本已进入休眠；采样覆盖恢复过程，
且短暂停线程，样本比例不能作为精确性能基准。随后在最终候选实际执行 GM
六并发在线增量、当前角色泡点、退出存档、离线增量、溢出与归属拒绝，均通过
并恢复测试值。整套服务和数据库正常停止，候选与测试实例无进程残留。

收据位于 `../x/dnf-gm-output/evidence/`：`zero-cache-load-comparison.json`、
`zero-cache-profile-comparison.json`、`zero-cache-{zero-pages,vm,tls}-checks.json`、
`zero-cache-linux-fixtures.json`、`gm-online-extra-zero-cache-windows.private.json`、
`zero-cache-normal-stop.private.log`；原始负载和线程采样各有独立文件，未覆盖
前轮记录。本轮未改既有 `MADV_DONTNEED` 的 MEM_RESET 语义边界，该项仍需后续处理。

## MADV_DONTNEED 与线程栈隔离（2026-11-18）

沿用 Windows 10 x64 19044、LLVM-MinGW 20261104 MSVCRT、原 glibc 2.17、固定
原 game 与 stock PVF 的独立副本。收紧旧 VM 检查后，两种位数的旧宿主均在丢弃后
读到旧字节；相同的独立 DONTNEED ELF 在 Linux 返回预期结果。旧测试允许旧值或零，
只证明保留映射，没有证明 Linux 的下一次读取零页语义。

首次真正清零的候选暴露了 glibc 退出时主动丢弃自己旧栈的路径：Windows 的 syscall
处理帧也在这些页内，导致处理帧被清掉。将该调用移到原 Windows 栈后，又发现主线程
guest 栈原先通过同一 Windows 栈的 alloca 建立，切换仍会互相覆盖。最终将主线程
8 MiB guest 栈独立分配；MADVISE 在 VEH 返回后执行于原 Windows 栈，再恢复 guest
现场。线程退出也切回原 Windows 栈后再执行 robust、clear_tid 和 Windows 清理。
失败候选与原始调用记录保留，没有用保留旧字节、跳过栈清理或假返回成功代替修复。

最终候选按原页权限 decommit/recommit 已提交匿名页；未提交的 PROT_NONE 页继续
保留，并对恢复间隙中的合法并发访问作受限重试。双架构独立检查覆盖精确零字节、
混合权限、页向上取整、未选邻页保持、空洞返回 ENOMEM 且其余映射已丢弃、零长度
和初始 PROT_NONE；2000 次丢弃期间另一真实 guest 线程持续读取。原 glibc/libpthread
各完成 24 轮自栈丢弃、join、立即清零整个用户栈及解除映射。六个相同 ELF 及原库在
授权的独立 Linux 对照中也通过，哈希逐项相等；这不是对所有 VM syscall 的兼容声明。

双架构入口、TLS、各 10 轮 clone 竞争、raw 与原 glibc robust mutex、VM 及八线程
VM 并发、信号与四种跨进程位数组合均通过。同步故障检查新增了丢弃后只读页的非法
写入和 PROT_NONE 读取，仍正确投递 SIGSEGV，受限重试没有吞掉这些错误。原大块
memset 清零检查继续通过，双架构各减少 50,327,552 驻留字节，保留共享别名、COW
与预加载行为。原 ELF、资源 ZIP、Robot 和 GM 源码没有改变。

最终包的真实 600 目标混合负载持续 120 秒，稳态 597–600 在线，摆摊成功 72／失败 0，
移动成功 3471／失败 0；约 20.01 秒排空，最大 game 时钟积压 15.49 秒，随后连续
三次采样恢复至 2 秒内。game 稳态 CPU 为 34.63 秒。上一轮为 30.01 秒／15.73 秒
与 36.48 CPU 秒；地图和随机行为不同，不推算统一性能提升比例，也不宣称所有地图
摆摊零失败。GM 六并发在线增量、当前角色泡点、退出存档、离线增量与溢出/归属拒绝
通过且恢复原测试值；整套服务正常停服的结果另存原始日志。

主要收据保存在 `../x/dnf-gm-output/evidence/`：`madvise-before-semantics.json`、
`madvise-thread-exit-trace.log`、`madvise-regression-summary.json`、
`madvise-final-{semantics,entry,tls,signal,robust,clone,vm,vm-concurrent,zero-pages}.json`、
`madvise-linux-fixtures.json`、`madvise-load-comparison.json` 和
`gm-online-extra-madvise-windows.private.json`。文件/共享 DONTNEED、跨匿名记录范围、
其他 advice 以及其他 VM 边界继续按实现中的明确支持范围处理。

## syscall 返回与日志写入开销（2026-11-18）

沿用上一阶段的 Windows 10 x64 19044、LLVM-MinGW 20261104 MSVCRT 和独立原版
服务副本。此前采样在 autoStop 返回后才开始，错过退出最忙阶段；本轮改为请求发出
时采样。主线程前十秒 1564 个样本中，151 个位于每次 syscall 都执行的零超时信号
事件等待，34 个位于日志写入前的句柄类型查询；栈链分别指向 `nr_deliver_signal`
和 `output_handle`。转交已有宿主等待线程并移除重复查询后，对应 1558 个样本中
这两项均为零。采样会短暂停线程，仅用于定位，不能把样本比例当耗时或提升比例。
其余热点仍包括 syscall 异常往返、真实日志写入和原版 C++ 异常展开。

最终候选再加入无可投递信号时的直接返回。双架构的入口、write/writev、文件及
八线程描述符分配/复用、SA_SIGINFO、同步故障、原 glibc 信号、初始线程屏蔽与
未屏蔽时的投递检查通过。四种收发位数组合各执行 16 轮 SIGUSR2 屏蔽、跨进程
发送与解除屏蔽，同时核对 SIGTERM，未见丢失或重复。

Linux 对照首次暴露了旧 raw 信号夹具没有显式 restorer 的问题：x64 内核需要
返回入口，i386 的实时与旧式信号帧也不能混用。夹具改为显式 SA_SIGINFO/
SA_RESTORER 和 rt_sigreturn，并重试真实 EINTR；没有改动产品以绕过该检查。
最终两份接收 ELF 在授权的 Linux 5.10.16.3 WSL2 独立对照中各通过 16 轮，
与 Windows 所运行文件哈希逐项一致。这是信号语义对照，不是裸机性能对比。

另用相同独立 ELF 交错运行上一发布、移交事件后和最终候选，各四次。300000 次
GETPID 的进程 CPU 时间中位数，x86 从 1.4297 秒变为 1.2578 秒，x64 从
0.3906 秒变为 0.2969 秒；30000 次 64 字节实际文件写入，分别从 0.2031 秒变为
0.1797 秒、从 0.0938 秒变为 0.0781 秒。输出逐字节一致，受本机调度与进程计时
粒度影响；这些是局部开销测量，不能外推整体游戏提升百分比。

最终包的 600 目标混合负载持续 120 秒，稳态 591–600 在线；摆摊成功 71／失败 0，
移动成功 3330／失败 0。约 30.03 秒排空，最大 game 时钟积压 15.17 秒，随后
连续三次采样恢复至 2 秒内；稳态 game CPU 为 35.45 秒。仅转交事件和移除查询的
中间候选为 595–600 在线，摆摊 82／1、移动 3484／0、排空 30.07 秒、最大积压
15.91 秒。中间候选那次分解摊失败的日志为两处位置收到 `disjoint_err_0xbe`，
原因尚需继续定位。负载随机行为不同，不能证明整体游戏提速；批量退出的主要
停顿仍在，下一步优先处理 syscall 异常往返及原业务中的大量失败日志/异常路径。

最终候选的 GM 六并发在线增量、当前角色泡点、退出存档、离线增量、溢出与
归属拒绝均通过，测试值已恢复。整套 GUI 正常停服完成，服务、Robot、数据库
和控制台无进程残留；Linux 对照已关闭。Robot、GM、原 ELF 和资源 ZIP 未修改。

收据位于 `../x/dnf-gm-output/evidence/`：`signal-fast-regression-summary.json`、
`signal-fast-{signals,entry,files,descriptors}.json`、`signal-wait-linux-fixtures.json`、
`signal-wait-benchmark.json`、`signal-wait-profile-comparison.json` 和
`signal-fast-load-comparison.json`、`gm-online-extra-signal-fast-windows.private.json`、
`signal-fast-normal-stop.private.log`。采样、原始负载和上一阶段记录独立保留。

## i386 查询直达与分解摊村庄规则（2026-11-18）

继续使用 Windows 10 x64 19044、LLVM-MinGW 20261104 MSVCRT 和独立原版服务
副本。退出时原 loader 网关入口样本中，最多的 syscall 是 `time(NULL)` 和写日志。
新增的直接路径仅覆盖固定 loader 的三种无输出指针查询；不改磁盘 ELF、loader
指令或 TLS 内容。改变 TLS 回调或原入口被 detour 后，仍执行实际目标。

新夹具在 1000 轮原查询/直接查询比较中核对 GPR、ESP、算术标志和 DF，以及
x87、XMM、MXCSR 的完整 FXSAVE 区。测试包含静态 ELF 的任意 GS:16 回调、
动态回调替换、固定原 loader 的临时 detour 与六字节/页权限恢复、非空时间指针、
EFAULT、屏蔽信号、仅查询循环中的外部 SIGUSR2、pthread 身份及开启 trace 后
的回退。两种 trace 模式通过；既有双架构 TLS、入口、文件、信号、robust mutex、
各十轮并发 clone 和原 glibc MADVISE/线程栈回收检查通过。

相同查询夹具与原 glibc 在授权的 Linux 5.10.16.3 WSL2 对照中通过，哈希一致。
Linux 通常使用内核 vDSO，因此未进入只针对固定 loader 入口的 detour 测试分支；
不把该分支的 Windows 结果外推到 Linux。没有据此声称 AVX 扩展状态或全部
syscall 已经直接执行。

独立 ELF 每类执行 300000 次 GS:16 查询，前后版本交错各四次。`time(NULL)`
进程 CPU 中位数从 1.3203 秒降至 0.0859 秒，`getpid` 从 1.3125 秒降至
0.0938 秒，`gettid` 从 1.3281 秒降至 0.0938 秒。其余 syscall 保留原处理路径，
这些局部结果不能解释为整体游戏倍数提升或裸机 Linux 性能比例。

联调发现自动分解摊仍选择村庄 7。只读参考 `ExpertJobLink4/OnCreateDisjointStore.inc`
后，独立核对固定原 game 的 `CDisjointer::OnCreateDisjointStore`：`0x085d2d68`
读取村庄，`0x085d2d6d` 比较 7，`0x085d2d76` 返回 `0xbe`，早于坐标检查。
Robot 在公共自动分解摊选点中排除此村庄，保留普通移动、普通摊及已有公会规则；
没有修改原 ELF 或搬运参考实现。Windows 的 shared/scheduler/store 测试、Linux
的 shared/scheduler 测试通过；来源与差异另存 `disjoint-village7-source-study.json`。

仅新宿主配旧 Robot 的 600 目标/120 秒负载为 594–600 在线，摆摊 94／2、移动
3440／0，最大积压 11.02 秒；两次摆摊失败也包含排空阶段，不能全部归因于村庄 7。
最终新宿主与新 Robot 同跑，595–600 在线，摆摊 81／0、移动 3442／0，最大
积压 10.32 秒，约 30.02 秒排空并连续三次恢复到 2 秒内；稳态 game CPU 为
29.22 秒。该轮 44 条分解摊尝试/成功日志没有村庄 7。上一发布同类随机负载的
最大积压 15.17 秒、game CPU 35.45 秒；此对照说明已观察到改善，不能建立统一
吞吐比例，也不能宣称剩余十秒积压、所有位置拒绝或 Linux 完整业务复测已完成。

本阶段收据位于 `../x/dnf-gm-output/evidence/`：`sysinfo-final-summary.json`、
`sysinfo-query-state.json`、`sysinfo-linux-query-state.json`、`sysinfo-benchmark.json`、
`sysinfo-{tls,signals,madvise,robust,clone,entry,files}.json`、两轮原始负载及
`sysinfo-robot-running-processes.json`。原始二进制、资源 ZIP 与 GM 源码没有改变。

最终组合再次执行 GM 六并发在线增量、当前角色泡点、退出存档、离线增量及
溢出/归属拒绝，全部通过并恢复测试值。整套服务、Robot、数据库与控制台正常
停止，无相关进程残留；Linux 对照已关闭。证据为
`gm-online-extra-sysinfo-robot-windows.private.json` 和 `sysinfo-robot-normal-stop.private.log`。

## 磁盘写入直达与断管信号（2026-11-18 至 19）

沿用 Windows 10 x64 19044、LLVM-MinGW 20261104 MSVCRT 和独立原版服务副本。
查询直达后的批量退出采样中，原网关入口的 74 个样本有 68 个为 `write`，未再出现
时间查询。采样会暂停线程，仅用于定位。原 i386 跳板新增磁盘文件写入候选，继续
调用共用的完整写入检查；句柄类型只在打开或接管时查询，关闭、复用时清除。
管道、网络和其他描述符保留原分发路径及信号返回边界。

扩展夹具复现了一个旧差异：关闭匿名管道读端后，Windows `WriteFile` 返回
`ERROR_NO_DATA`（232），原实现将其映射为 EIO。现与 `ERROR_BROKEN_PIPE`
一并返回 EPIPE，并向当前写线程排入 SIGPIPE。双架构分别验证实际 handler、
写线程身份、屏蔽期间合并、解除屏蔽、忽略、默认终止及 `writev`；没有只核对错误码。
默认 SIGPIPE 在宿主表现为退出码 141，在 Linux 表现为进程被信号 13 终止。

扩充的原 glibc 查询/写入夹具核对完整 GPR/ESP/flags/FXSAVE 状态、真实文件和
管道字节、EFAULT、零长度、关闭/只读描述符、复用及 trace 回退。双架构入口、
文件/映射、八线程描述符分配和既有信号检查通过。相同 ELF 在授权的 Linux
5.10.16.3 WSL2 独立对照中通过，夹具及原 loader 的哈希逐项对应。

相同独立 ELF 交错运行前后版本各四次，每次执行 100000 次实际磁盘写入。
进程 CPU 时间中位数从 0.640625 秒降至 0.21875 秒，每次输出均逐字节核对。
这是局部写入路径的开销测量，不能解释为整体游戏倍数或裸机 Linux 性能比例。

Windows 候选的 600 目标混合负载持续 120 秒，稳态 596–600 在线，摆摊成功
82／失败 0，移动成功 3431／失败 0，最大 game 时钟积压 10.60 秒，随后恢复。
该轮 game 稳态 CPU 为 32.83 秒；上一阶段为 29.22 秒。随机行为与位置不同，
不能据写入原语提速声称整体负载已提速，剩余批量退出停顿仍需定位。

独立 Linux 对照使用最新版 Robot `e407d7f` 的 amd64 构建；重新核验 119 份
原 ELF 输入，当前 PVF 和两套市场索引与 Windows 夹具的哈希完全一致。
600 目标/120 秒稳态为 596–600 在线，摆摊 62／0、移动 3308／0，排空后时钟
恢复，最大积压 5.96 秒，game 稳态 CPU 为 40.33 秒。该对照运行于授权的
Linux 5.10.16.3 WSL2，随机负载及测试配置并非
裸机性能基准；原服务执行文件没有替换成源码重建版本。

GM 分别连接两套服务，通过六并发在线增量、当前角色泡点、退出存档、离线增量、
溢出及归属拒绝，测试值均恢复。Linux 首次在线请求因旧实验已还原入口、移除
桥接而被拒绝；在停服副本备份后按文档安装与 Windows 相同字节的 helper，再
重启通过上述检查。没有放宽就绪检查或改为直接覆盖在线角色数据库。

本阶段收据保存于 `../x/dnf-gm-output/evidence/`：`file-gateway-final-summary.json`、
`file-gateway-{state,signals,files,entry,descriptors}.json`、
`file-gateway-linux-fixtures.json`、`file-gateway-benchmark.json`、两端原始负载、
`gm-online-extra-file-gateway-windows.private.json` 和
`gm-online-extra-file-gateway-linux-ready.private.json`。早期失败日志独立保留。
两套服务、Robot、数据库及 Windows 控制台均正常停止，无测试进程残留。

## Robot 退出节流与 GM 在线名单（2026-11-19）

沿用上节 Windows 10 x64 19044、原版 i386 ELF、MySQL 5.7.44 和独立副本；
Linux 对照为授权的 Linux 5.10.16.3 WSL2/Ubuntu 22.04.5，使用私有 glibc 2.17。
两端重新核对 119 份原 ELF，当前 PVF 和两套市场索引哈希一致。
本轮没有修改 Native 运行时、原 ELF 指令或其异常处理表。

批量停止自动行为原来会同时关闭所有 actor 连接。只限制本地退出为 32 或 16 并发，
仍分别出现 10.09、23.52 秒最大时钟积压。原 ELF 的缺失场景分支会抛出并捕获
整数异常，静态 unwind 表缺少二级查询索引；这是定位结果，不是已证明的兼容层错误。
更直接的日志证据是连接已关闭、服务端用户仍在清理，继续广播引发失效发送：
16 并发混合负载退出约 70158 条发送错误，约 24 MB 日志。

Robot 的公共流程现在让全部 actor 正常退出共用 16 个并发名额，保留原 500 ms
本地关闭确认，再每 100 ms 查询服务端账号状态，最多等 5 秒；离线后才失效角色缓存、
释放名额。失败明确记录，不确认成功，不放宽既有存档稳定期和数据库写入边界。
内部正常关闭期限由 15 秒改为 25 秒，末尾 2 秒仍用于原强制清理，GUI 等待仍为 30 秒。

额外的“混合负载中直接停止 Robot 进程”暴露出上述账号确认仍不足：Windows
积压 17.67 秒、退出码 1，25 秒期限仍有 49 个 actor 未完成，失败现场保留。
最终候选对支持返回选角、运行中且未组队的角色，先沿用已有 CMD 7 保存和卸载角色，
收到原服务确认才断开连接；关闭期间只允许完成该保存，不授权数据库写入。
保存失败保留原有明确失败及强制关闭，未更改原游戏协议或延长 GUI 等待。

最终候选重新运行 600 目标/120 秒混合负载并直接停止 Robot：Windows 23.56 秒、
Linux 22.89 秒退出，最大时钟积压分别 1.01、1.05 秒。Windows 在既有期限末尾
清理了最后 1 个连接，退出码 0；没有把它记录为全部连接优雅退出。两端原 game
保持运行，Windows 独立 SQL 核对账号全离线，Linux 连续 15 秒独立确认全离线。
Linux 停止时有 82 个活动摊位、移动 3350/0、摆摊 82/0。账号确认候选的下述
负载和静止退出数字作为前一轮结果保留，不冒充最终 CMD 7 组合的实测。

新候选的 Windows 600 目标/120 秒混合负载稳态为 595–600 在线，移动 3430/0，
摆摊 77/0，最大退出时钟积压 1.09 秒；发送错误降至 4810 条，退出日志约 2.2 MB。
Linux 同类负载为 596–600 在线，移动 3389/0，摆摊 69/0，最大退出积压 1.05 秒。
两端 game 稳态 CPU 分别为 26.19、38.19 秒；随机负载和 WSL 不能用于推导
整体原生性能比例。600 人静止时正常停止 Robot，Windows 约 19.53 秒、Linux
约 19.24 秒退出，最大积压分别为 1.19、1.10 秒，原 game 保持运行。

Linux 混合负载连接排空后，登录表有 5 个残留在线标记，游戏端已无当前角色。
GM 首轮当前角色泡点因此拒绝整批，测试数据已恢复；没有把它报告为通过。
GM 现在只对只读 inspect 的该明确结果跳过账号及其角色，实际写入、其他错误和
不确定结果仍失败。保留残留标记时重测泡点通过，对无当前角色账号的直接增量
仍拒绝且余额不变。Windows 与 Linux 均再次通过六并发在线增量、当前角色泡点、
退出存档、离线增量、溢出及归属检查，测试值恢复。Linux 后续正常上线/退出
600 人清除了残留标记，独立 SQL 连续 15 秒确认全离线，未直接重置登录状态。

证据保留在 `../x/dnf-gm-output/evidence/`：
`robot-server-logout-all-tests.log`、`server-logout-linux-tests.log`、
两端 `server-logout` 原始负载与高频观察、`server-logout-log-volume.json`、
`robot-shutdown-server-logout-static-{windows,linux}.private.json`、
`gm-online-extra-server-logout-linux.private.json`（首轮失败）及带 `active-fix`
的两端复测记录。已知摆摊交易区域拒绝、其他 GM 缓存字段和客户端检查继续跟进；
本轮随机位置成功不表示所有位置都支持。

最终组合证据补充为 `graceful-save-active-windows.private.json`、
`robot-shutdown-graceful-save-active-linux.private.json`、
`robot-graceful-save-all-tests.log`、`graceful-save-linux-tests.log`、
`graceful-save-linux-sql-offline.json` 及 `gm-live-inactive-targets-windows.log`。
最终 Robot 提交为 `4cf110f`，GM 为 `d919c07`；两个最终运行文件的实际进程映像
再次核对构建哈希。最终组合的 GM 六并发增量、泡点、退出存档及离线守卫分别记录于
`gm-online-extra-graceful-save-final-{windows,linux}.private.json`，均通过且恢复测试值。
两端真实桥接的无当前角色回归为 `gm-live-inactive-targets-{windows,linux}.log`。

### 摆摊区域规则定点对照（2026-11-19）

Native 宿主未修改。Robot 补齐 PVF `[use private store]` 区域权限，旧导出自动
升级为版本 8；普通自动摊与分解摊共用村庄 7 限制。手动摆摊明确拒绝后立即
结束确认等待并保留服务端错误码。来源哈希与固定原 ELF 独立核对见仓库外
`x/dnf-gm-output/evidence/store-permission-source-study.json`，没有引入参考产物。

Windows 10 x64 19044 Native 与授权 Linux 5.10.16.3 WSL2 原 ELF 独立副本
分开完成同一组 8 个坐标：两处受限区域返回 `0x3e`，其余六处展示确认成功。
使用满级、无公会测试角色，避免混入地图等级门槛；不代表所有位置零失败，
也不替代已有 600 人负载证据。Go 全仓测试及双平台构建通过。

两端原始业务记录为 `store-permission-{windows,linux}-actual-final.private.json`。
Windows 辅助清理与停服重叠的失败记录保留，随后停 game、恢复并逐表复核测试
快照，见 `store-permission-windows-cleanup-recovery.json`；Linux 自动恢复快照。
Robot 对应提交为 `aa648bd`；正式包仅更新 Robot 及其资源校验清单。

### 手动批量摆摊与登录时机（2026-11-19）

沿用上节双宿主基线，重新核对 Linux 119 份原 ELF、与 Windows 相同的 PVF
及两套市场索引。原 ELF、Native 运行时和 GM 源码均无变更。

Robot 手动摆摊改用既有并发设置，保留请求顺序和逐人结果。手动分配只保留
角色所有权，由具体命令登录，避免全部预先上线后又退出重登；切回自动模式
仍正常接管。失败清理后立即刷新状态，消除短暂的假摆摊显示。停机时未开始
的操作明确返回取消，没有绕过服务端限制或数据库离线写入边界。

相同 8 人坐标：Windows 原串行实现 44.51 秒，最终候选 Windows 7.10 秒、
Linux 7.14 秒，两端均为 6 个展示确认、2 个 `0x3e` 拒绝。另各执行 600 人
村庄 7 受限点批量请求，Windows 193.11 秒、Linux 181.98 秒，全部逐人
返回原 `0x3e`，顺序正确，返回后无残留摆摊类型；随后全部正常下线、释放
手动角色并逐表恢复快照。该专项验证大量拒绝和清理，不代表 600 个摊位成功、
账号保护等所有会话状态或新一轮混合负载性能。首个并发候选仍会提前登录，
触发采集端 180 秒超时；失败及恢复记录保留，不计入通过结果。

Go 全仓测试、双平台构建、Linux Actor/Scheduler 定向回归及旧代码 overlay
对照通过。两端再次通过 GM 六并发在线复活币增量、当前角色泡点、退出存档、
离线增量、溢出及归属拒绝，测试值恢复。全部测试服务正常停止。
证据为 `../x/dnf-gm-output/evidence/store-batch-final-summary.json`、
`store-batch-before-after.json`、两端 `store-permission-batch-final-*`、
`store-permission-batch-denials-final-*` 和 `gm-online-extra-store-batch-final-*`。

### 摆摊会话权限与交易保护对照（2026-11-19）

沿用上述原 ELF、PVF、MySQL 5.7.44 和双宿主独立副本。外部探针使用 Robot
真实登录、CMD 88 创建和 CMD 7 保存/下线协议，跳过调度器的摆摊授权准备，
分别构造无权限、有权限、交易处罚三种账号状态；修改前备份指定账号相关行，
先验证恢复，再确认实际登录状态进入同一数据库，离线后逐表恢复并核对。

Windows Native 与原版 Linux 各三项结果相同：缺少摆摊权限返回 `0x3f`，
有权限在固定合法坐标创建成功，启用交易处罚后返回 `0x72`。全部收到实际
创建确认或拒绝，随后正常下线、恢复快照。Robot 的既有分类无需生产修改；
增加回归确认 `0x3f`/`0x72` 不触发换点，也不污染持久化选点数据，另一个账号
仍能取得该点。Windows 和 Linux 的 store 包回归通过。此次不扩展为所有账号
保护方式、物品展示、地图或新一轮 600 人负载的验收。

首次同时启动两端时，WSL 回环转发将 Windows 协议探针接到 Linux，而夹具
SQL 仍在 Windows，形成无效的表面差异。最终分开运行，并加入监听归属与
同库在线确认；先前串连结果明确剔除，不能解释为兼容层缺陷。汇总、来源
哈希和原始证据索引为 `../x/dnf-gm-output/evidence/store-session-final-summary.json`。
两端测试服务均正常停止，正式包运行文件不变。

### TCP 未读数据复位的异步接收原语（2026-11-19）

上文 `--buffered-reset` 缺口仍在生产运行时中。本轮仅在仓库外编写独立 Winsock
实验：对端发送 4096 字节后立即 RST，接收者延迟 100 ms 才取结果。i686 和
x86_64 各 24 次同步接收均丢失数据，各 24 次预先挂起 WSARecv 均保留完整字节，
后续读取仍返回真实复位错误；没有吞掉错误或修改正式宿主来满足测试。

这是接收原语证据，尚未完成 Native 的 poll/select/epoll 就绪、取消关闭、
缓冲区边界、accept 前已复位及吞吐验证，不能写成生产兼容缺口已修复。
源码、构建与 96 次原始结果保留于仓库外
`../x/dnf-gm-output/reset-overlapped-primitive.c` 和
`../x/dnf-gm-output/evidence/reset-overlapped-primitive/receipt.json`。

### TCP 共享完成通知候选与边界（2026-11-19）

继续在独立源码副本中实现共享 IOCP 接收和共享网络事件，每个进程使用一个接收完成线程，
不再给每个套接字建立独立接收等待。接收容量跟随显式 SO_RCVBUF 设置，消除旧候选固定
64 KiB 对 128 KiB 复位场景的截断。候选尚未进入生产源码或正式包。

Windows 10 x64 build 19044、LLVM-MinGW 20261104，i686/x86_64 与 Linux 对相同 ELF
执行：既有五种缓冲场景全部通过，包括 128 KiB 分段复位、256 KiB 正常关闭、poll/select/epoll
连续就绪；44 项关闭/错误/SIGPIPE、8 项非阻塞/共享读、双架构 select 并发关闭回归通过。
Linux 对照使用既有授权的 Ubuntu 22.04.5 / WSL2 Linux 5.10.16.3 x86_64，仅作独立测试。
新增场景在 listen 后等待对端发送 4096 字节、关闭并通过管道确认，再延迟 250 ms 才 accept：Linux 通过，
稳定宿主和候选均失败。另一个跳过 SO_ERROR 查询的只读诊断同样显示候选失败、Linux 通过。

相同 ELF 的 600 连接、64 轮 × 256 字节校验回显，三轮交错运行的中位数：

| 架构/宿主 | 耗时（秒） | CPU（秒） | 私有内存（MiB） | 句柄 |
| --- | ---: | ---: | ---: | ---: |
| i686 稳定 | 0.740 | 0.734 | 26.69 | 685 |
| i686 候选 | 0.691 | 0.797 | 64.70 | 692 |
| x86_64 稳定 | 0.443 | 0.438 | 26.91 | 668 |
| x86_64 候选 | 0.414 | 0.531 | 64.79 | 675 |

耗时略降，但 CPU 与内存增加；这不是原 game/Robot 的性能增益。独立原语实验进一步将完成线程
首次取结果延迟 300 ms：即使接收容量 256 KiB，128 KiB 分段复位仍只保留首个 16 KiB，
两种架构各八轮均如此；单次大块发送与正常 FIN 则保留完整数据。不能以扩容和小包成功宣称
缺口已修复。MSG_WAITALL 又不能用于现有非阻塞套接字，也不能作为及时读取的替代。

`tests/test_net_buffered.py --probe-limits` 已纳入 accept 前复位，默认正常关闭检查保持不变。
该诊断选项在稳定宿主上仍明确失败。候选源码、哈希、逐轮结果和结论位于仓库外
`../x/dnf-gm-output/evidence/receive-shared-integration/`；独立原语分别位于
`reset-waitall-primitive/`、`reset-iocp-primitive/`、`reset-iocp-delayed-pump/`。
后续应先解决 accept 队列和完成调度间隙的数据所有权，再决定是否承担异步接收成本。

### 非阻塞接收网关（2026-11-19）

仅将 i386 固定原 glibc 2.17 的 `GS:16` 网关扩展到非阻塞 socket read/recv/recvfrom，
复用原收发实现及同一份参数快照。发送在汇编入口直接保留原路径；首个收发候选会让不符合
条件的广播先尝试再回退，其同进程交错 CPU 较高，未发布。最终实现不新增线程、连接缓冲区
或依赖，不修改原版 ELF，也未解决上节 TCP 复位/accept 的数据所有权缺口。

Windows 10 x64 build 19044、LLVM-MinGW 20261104：原 glibc 动态 i386 ELF 验证 GPR、
ESP、标志（含 DF）、x87/XMM/MXCSR、UDP/TCP 实际字节、EAGAIN/EFAULT/EBADF、复位后
错误与 EOF、SIGPIPE、接收循环中的外部信号及 trace 回退；同一 ELF 在既有授权 Linux
5.10.16.3 / Ubuntu 22.04.5 对照通过，Linux 仅作测试。双架构 42 项关闭/错误/SIGPIPE、
8 项非阻塞/共享读取及 select 并发关闭通过；前两组包含相同 ELF 的 Linux 对照。

600 连接、64 轮 × 256 字节校验回显，两轮交错运行中位数如下。这是宿主夹具数据：

| 宿主 | 耗时（秒） | CPU（秒） | 私有内存（MiB） |
| --- | ---: | ---: | ---: |
| 既有实现 | 0.743 | 0.734 | 28.80 |
| 仅接收快速入口 | 0.576 | 0.570 | 28.79 |

独立实例使用固定原 game（SHA-256 `da417c5e65918f655afcddb6edfdaf2fa1e77b2f208e5aa397f021fa23b79979`）
与发布版 Robot。600 目标负载中，只临时切换本项目宿主内的接收资格比较，按关/开/开/关/
开/关/关/开执行八个 20 秒阶段；事先核对目标宿主哈希、地址和原字节，保留备份，每次恢复
页面权限，最终核对全部原字节。原版 ELF、磁盘文件及其他快速调用没有改变。

| 接收快速入口 | 采样时长（秒） | game CPU（秒） | 移动成功 | 本地喊话成功 | 世界喊话成功 |
| --- | ---: | ---: | ---: | ---: | ---: |
| 关 | 80.02 | 20.19 | 2015 | 553 | 559 |
| 开 | 80.00 | 21.50 | 2070 | 596 | 578 |

两组动作强度不同，游戏 CPU 数据未显示可确认的整体提速，不能以夹具下降约 22% 代表游戏
收益或原生性能比例。采样在线数最低 596，移动/喊话失败均为 0，
采样时钟差最大 0.29 秒；随后正常排空，SQL 在线账号数为 0。
最终宿主还通过 GM 六并发复活币增量、当前角色泡点、退出存档、离线增量/溢出/归属守卫，
以及实际“满 QP”按钮、游戏线程读回回执和重登存档，测试值均已恢复。测试服务正常停止。

本阶段汇总、逐轮数据、原始失败候选和恢复记录位于仓库外
`../x/dnf-gm-output/evidence/fast-socket-gateway/`，入口为 `final-summary.json`，
当前宿主 GM 窗口回执另见 `online-qp/fast-recv-final-windows-gui.private.json`。

### TCP 接收取消与 AcceptEx 的排除实验（2026-11-19）

在上述同一 Windows 10 x64 build 19044 与 LLVM-MinGW 20261104 环境，继续使用仓库外独立
Winsock 程序核查数据所有权，没有修改生产宿主或正式包。i686/x86_64 共 96 组受控取消：
先排队后续接收、再用 `CancelIoEx(socket, &old_overlapped)` 取消旧接收的 48 组，后续接收均以
995 取消；取消完成后才提交后续接收的 48 组均读到正确字节。普通接收／MSG_WAITALL、旧请求
是否已有部分数据、是否切换非阻塞模式、socket／WSASocket 和是否再排队尾部请求不改变这个结果。
因此“先挂好下一组接收，再取消当前 WAITALL”在本机不能消除接收所有权间隙。

另有双架构 72 组预先提交 AcceptEx、延迟 300 ms 处理完成结果的实验：接收容量为 1 字节、
64 KiB 或 256 KiB，对端发送后立即 RST。足够容量能保留单次发送的 4096 字节；但 48/128 KiB
按 16 KiB 分段发送时，即使容量足够仍只保留首段，其余读取返回真实复位错误。不能把
AcceptEx 单包成功、扩大容量或及时调度当作 accept 前复位的完整解决方案。

全部长度仅取成功的 `WSAGetOverlappedResult`；失败时该 API 不更新输出长度，未使用缓冲区
内容或 OVERLAPPED 内部值推算有效字节。本轮结论限定于本机复现，没有外推到其他 Windows
版本，也没有把候选方案写成已经修复的兼容层能力。

原语源码与逐组原始结果位于仓库外 `../x/dnf-gm-output/cancel-receive-isolate.{c,py}`、
`reset-acceptex-ownership.{c,py}` 及对应 `evidence/` 目录；阶段入口为
`evidence/tcp-ownership-decision.json`。API 约定来源为 Microsoft
[WSAGetOverlappedResult](https://learn.microsoft.com/en-us/windows/win32/api/winsock2/nf-winsock2-wsagetoverlappedresult)。

### 邮件附件与 GM 删除的内存态对照（2026-11-19）

沿用 Windows 10 x64 build 19044、原 i386 game（SHA-256
`da417c5e65918f655afcddb6edfdaf2fa1e77b2f208e5aa397f021fa23b79979`）、
MySQL 5.7.44 及授权的 Ubuntu 22.04.5／WSL2 Linux 5.10.16.3 独立副本。
两端 game、PVF 和 `cfg/siroco11.cfg` 哈希相同。Native 与 Robot 生产代码没有修改。
外部 Robot 协议探针使用正常登录、加密及发送路径，经 CMD 99 打开邮箱、CMD 98
领取附件；测试 Lua 只读取邮箱状态，Linux 的空邮箱初始化实验另行标记。

Windows 材料 3037、时装 1970031、宠物 63000 的 GM 发放、通知、原邮箱加载、
真实领取和下线保存通过。原版 Linux 首轮加载失败：未初始化的已加载 postal 游标
使 SQL 过滤新邮件，并非物品字段或 Windows 字节布局差异。仅在确认邮箱为空后，
调用原 `SetLoadState`／`Init` 清除游标，三类附件随后正常领取、保存。原始失败与
诊断后结果分开保留。Native 的原构造器标量初始化修复早已随 `0dadb1b` 提交，
见 architecture.md 的邮箱构造说明；本轮没有新增二进制补丁。

又在原版 Linux 复现 GM 在线软删邮件后仍可领取缓存附件并保存。GM 现在在事务内
锁定邮件与收件账号状态，在线或退出中拒绝删除，避免只改 SQL 却报告附件已撤销。
候选在 Windows 和 Linux 均完成缓存附件、拒绝删除、正常领取及下线保存；Linux
沿用上面的初始化诊断条件，不将其记为未修改原版邮箱基线通过。单条、角色批量、
全服删除和扫描邮件附件清理复用同一数据入口；两端各 7 项定向数据回归覆盖单条／
批量的在线与退出状态、离线删除、附件归属及故障回滚，未单独操作全服清理按钮。

测试相关整表数据、表结构、自增计数及触发器核对恢复；配置和探针在正常停服后恢复。
早期外部探针将空 C 指针误作非 nil，触发原 GetLetterId 空指针退出，已修正探针并
保留现场，不计作生产缺陷或成功结果。测试二进制、探针及私有收据不进入发布包。
证据入口为 `../x/dnf-gm-output/evidence/online-mail/final-summary.json`；
本轮证明原协议领取与存档，不外推为图形客户端全部展示、宠物技能或装备业务验收。

### 装备栏与装备等级的在线内存态（2026-11-19）

沿用上述 Windows 10 x64 build 19044、LLVM-MinGW 20261104、原 i386 game、
MySQL 5.7.44，以及授权的 Ubuntu 22.04.5／WSL2 Linux 5.10.16.3 独立副本；
两端 game、PVF、游戏配置哈希相同。GM 旧入口只改 SQL，在线角色仍使用旧缓存。
现在两个操作共用 v7 队列，在游戏线程调用原装备设置、通知及存档接口，确认 SQL 才成功。
没有新增原版指令补丁、直接写内存字段或修改 Robot 生产代码。

两端生产 GM 数据入口通过装备栏 1→3、装备等级 70／85／255、内存读回、实际通知、
正常退出重登、六条跨 v1/v7 混合命令、越界／错误角色／过期拒绝，以及注入统计存档
失败后的 unknown／save_unconfirmed、解除故障后显式重试。两个实际 GM 窗口按钮也在
两端完成内存、通知、SQL 和退出保存。每端 5 项定向数据回归覆盖离线幂等、归属、
删除状态、缺记录、管理行懒建和支援兵字段保留、退出状态，以及共用夹具的邮件保护。
相关整表数据、表结构、自增计数与触发器核对恢复；在线测试的四张角色表目标行恢复。

Robot 的外部被动探针沿用正常加密连接，只记录两个原通知，不作为游戏请求的实现。
装备等级通知 438 的有效值是前两字节，两端依次为 `4600`、`5500`、`ff00`；
其后的加密填充不属于业务字段。基本信息通知 2 需先 zlib 解压；同一会话内 1→3
在两端均只改变正文偏移 96。两副本的背包、装备及部分角色字段本来不同，解压正文长度
分别为 1177／1181，没有据此声称完整基本信息报文相同。此次验证不等于图形客户端
装备显示、穿戴或支援兵业务全覆盖。

初期外部探针的 userdata／指针参数及缺省行处理、Linux 测试副本遗留 PID 文件、
首轮故障提示文字断言均单独记录，修正后完成上述验证，不计作生产兼容缺陷。
最终候选整包另以未插桩的正式 Robot 完成真实登录、两项生产 GM 命令、内存／SQL
确认及正常退出保存；全部目标行恢复。测试服务正常停止，入口、Robot 配置及诊断探针
清理恢复，Windows 保留 GUI 正常升级安装的生产 helper。严格构建和 GM 内部自检通过。
源码、构建和运行证据入口为 `../x/dnf-gm-output/evidence/online-equipment/final-summary.json`。

### 负重上限的在线内存态（2026-11-19）

沿用上一节的 Windows 10 x64 build 19044／Native x86 和授权的 Ubuntu 22.04.5／
WSL2 Linux 5.10.16.3 比较副本、同一原 i386 game、PVF、游戏配置及 MySQL 5.7.44。
原 GM 界面要求离线，本次增加在线负重操作，并补上离线数据入口的归属与删除状态检查；
容量仍是原按钮的 99999999，并非无限。

原 ELF 的数据库装载、角色设置与属性访问器独立核对字段布局；生产 helper 使用原
`getCurCharacAddInfoW` 标记角色属性修改，只写 packed 属性块 `0x3a` 的一个 int32，
发送原基本信息通知，再通过原 `_SaveCharacData` 保存。v8 队列确认
`charac_info.inven_weight` 等于目标才完成。未修改原指令、内存布局或 Robot 生产代码。

两端均完成原访问器实验、生产 GM 数据入口、实际 GM “取消负重”按钮、正常退出重登，
以及六条跨 v1/v7/v8 混合命令、重复请求、错误归属／角色、非法目标和过期请求拒绝。
强制角色信息存档失败时，两端均为内存 99999999、SQL 35000，回执
`unknown/save_unconfirmed` 且 GM 报失败；解除故障后显式重试保存成功。
属性块 82 字节中仅 58..61 改变。原通知 2 经 zlib 解压后，同一会话内仅正文
71..74 改变，35000→99999999 的字节两端均为 `b8880000`→`ffe0f505`。
完整正文分别为 Linux 1177／Windows 1181 字节，其他角色及背包数据原本不同，
没有据此宣称完整基本信息报文一致。未进行图形客户端负重显示与超重拾取验收。

每端 6 项定向数据回归覆盖离线幂等、只改目标字段、归属／删除／退出状态，及共用
夹具的装备和邮件回归；相关整表、结构、自增计数和触发器与测试前一致。
在线测试四张角色表目标行恢复。Linux 首轮请求早于 Robot 接口就绪，未修改角色，
备份恢复核对通过；保留首轮收据，待接口就绪后的完整测试另记通过。
定点反汇编、构建、测试与恢复记录位于 `../x/dnf-gm-output/evidence/online-weight/`。
最终候选整包使用未插桩的正式 Robot 完成真实登录、生产 GM 负重命令、内存与 SQL
确认、正常退出保存及目标行恢复。严格构建和 GM 内部自检通过；宿主重建仅改变
PE build ID，代码与上一阶段一致。测试服务正常停止并恢复入口、配置和诊断探针，
Windows 保留 GUI 正常安装的生产 helper。汇总入口为该目录的 `final-summary.json`。

### 角色等级与累计经验的在线内存态（2026-11-19）

原 GM 界面要求离线，原数据入口还缺少归属、删除和登录状态的写入保护。本轮增加 v9
在线等级命令，实际输入框和“+10”经游戏线程执行原等级规则；离线两张经验表与处罚清除
合并为受保护的事务，读回不符、缺统计行或任一步失败均回滚。

基线为同一原 i386 game `da417c5e…b79979`、固定 ZIP 的 PVF `c3dde22a…22dec`
及相同游戏配置。环境为 Windows 10 x64 build 19044 的 Native x86 宿主，以及仅用于
对照的 Ubuntu 22.04.5／WSL2 Linux 5.10.16.3；两端 MySQL 5.7.44。没有修改原 ELF
输入、原指令或 Robot 生产源码，也没有将参考逆向工程接入启动链。

两端独立原函数实验的 69→70→60→61→61 五步中，等级、累计经验、四组技能点和全部
82 字节角色属性一致；重登保存正确。原在线存档更新 `charac_stat.exp`，不保证同步
`charac_info.exp`，不能仅凭后者旧值认定经验丢失。原 setter 实测可将 SP 65535 加成
65715，且降级可能把 TP 扣负；生产桥接在修改前按原逐级规则预演并拒绝这两类结果。

最终生产候选每端完成十一轮切换，覆盖 49／50／51、60／61、69／70、85 和重复目标，
以及六条跨 v1/v8/v9 混合命令、错误归属／角色、非法等级／曲线和过期命令拒绝。
实际 GM 窗口每端完成 69→79（+10）→70→70，核对游戏内存、SQL、通知和重登。
十一轮的等级、经验、四组技能点及 82 字节属性均一致。

通知审阅发现单发属性包不足以刷新客户端等级。最终实现沿用原城镇路径，向本人发送
等级经验通知 37、完整属性通知 2 和技能通知 19，并广播公开基本信息。37 正文前 21
字节的等级、经验、奖金经验及四组技能点两端一致；69 级为
`45e471d11100000000000000001e041e040b000b00`，70 级为
`46c2771f130000000000000000d204d2040c000c00`。
技能通知按其可变长列表解析后，四组 16 位数值与内存一致。夹具中已学技能列表不同
（每棵 13／12 项），完整属性通知分别为 1181／1177 字节；不据此宣称完整报文相等，
也不把这些全包差异直接归因于兼容层。

等级、经验统计、技能表分别注入保存失败，两端均明确返回未确认。原保存清除了部分
脏标记，已通过原 setter／可写访问器补上同等级重试；三类重试均完成保存，内存未再
变化，也未重复升级邮件。每端八项离线数据回归通过，覆盖归属、删除、登录中／退出中、
缺行、幂等、处罚失败、第二表失败和异常读回；相关整表、结构、自增计数与触发器均还原。

证据、失败现场及后续整包发布收据位于 `../x/dnf-gm-output/evidence/online-level/`，
入口为 `final-summary.json`。上述覆盖原游戏内存、实际 GM 窗口、协议、存档和重登；
不作为图形游戏客户端等级显示、升级奖励领取或其他 PVF／操作系统的验收结论。

严格构建与 GM 内部自检通过。最终整包使用未插桩的正式 Robot、恢复的 DP2 入口且无
等级探针，完成真实登录、69→70 生产 GM 命令、存档回执及重登。两套服务正常停止，
Windows 3103 个、Linux 1580 个冷备份数据库及控制文件逐文件哈希恢复，修改后现场保留；
入口、配置与诊断组件恢复，Windows 保留正常 GUI 安装的生产 helper。

### GM 私有属性通知的接收范围（2026-11-19）

沿用上一节固定原 ELF、PVF、游戏配置、MySQL 5.7.44 和 Windows 10 x64 build 19044／
Native x86、Ubuntu 22.04.5／WSL2 Linux 5.10.16.3 独立比较副本。原 `CUser::SendPacket`
的目标 0 会将可见角色报文交给 `GameWorld::send_all`，目标 1 直接发送给本人。
旧负重和装备栏入口使用目标 0；两端修改前均由不同城镇的两个真实登录账号收到同一份
完整私有属性。修复只将这两处改为目标 1，没有修改原指令、角色字段或存档路径。

两端修改后，生产 GM 负重和装备栏命令的私有通知只到本人，数值确认、保存和重登通过。
等级对照仍向两人发送公开基本信息，等级经验、技能和完整属性仅到本人。
本人 82 字节属性块及装备槽标志在修改前后、Windows／Linux 之间一致；负重字节为
`ffe0f505`，槽标志从 0 到 3。完整正文为 1181／1177 字节，夹具背包等内容本来不同，
不宣称全包相等。原金币、账单余额和装备等级通知静态核对为直接发给本人，未扩大修改范围。

测试使用 Robot 外部被动探针记录实际接收者和解密正文，Robot 生产源码未变；不替代图形
游戏客户端显示验收。Linux 首轮早于 Robot 接口就绪，另一次重试早于退出完成，均未执行
GM 数值命令，失败记录保留；测试器补上接口就绪等待，完整回归单独记录。
严格构建通过；最终整包使用未插桩的正式 Robot、未改的 DP2 入口和生产 helper，完成双账号
登录、三类 GM 命令、存档及重登。测试服务正常停止，诊断组件恢复；Windows 3103 个、
Linux 1580 个冷备份数据库及控制文件逐文件哈希恢复，测试后现场另存。
证据与恢复入口为 `../x/dnf-gm-output/evidence/gm-notify-recipients/final-summary.json`。
