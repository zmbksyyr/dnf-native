# Robot 模块

Robot 是独立的可选 Windows 模块。Native GUI 只负责开关、实例生命周期、密钥准备、服务列表、日志和资源统计，不复制 Robot 的拍卖、机器人或数据库业务。

`python -B tools/build_robot.py` 默认从同级 `dnf-robot` 构建，支持 `--source` 指定源码。产物为 `../x/dnf-native-output/robot/robot.exe`，随包放在 `resources/robot.exe`。

## GUI 接口

在“功能”窗口启用 Robot 后，开关立即写入当前实例 `services.ini`，Robot 出现在服务列表末尾；整体启动会按正常服务顺序启动它，停止、日志和资源统计沿用同一套服务控制。启用期间 Native 的拍卖维护按钮全部置灰，拍卖索引、数据库和内存维护由 Robot 负责。关闭 Robot 后 Native 维护恢复。

Native 在实例初始化时即于 game 目录准备默认配对密钥；启用和启动 Robot 时复用本项目登录器的 RSA 实现补齐、校验，不再启动 Robot 做前置密钥检查。已有配对密钥保留，冲突明确失败；不会写入 Robot 自己的 `robot/keys`。Robot 启动后按自己的规则同步和校验公钥。Robot 的配置、日志和状态均位于实例 `robot/` 目录。

## 宿主配置契约

Native 每次启动 Robot 前生成 `robot/conf/host-profile.json`。它只描述宿主事实：game、auction、point、monitor、relay 的 Windows host 可执行文件、原始 ELF 路径和 SHA-256、PID 标记、工作目录、完整启动参数和命名停止事件，以及 `market_owner=robot`、`memory_model=refine-banks-31`。Robot 的业务代码不依赖 Native 的进程名或 GUI 控件。

Robot Windows 平台层通过 PID 标记、host 路径、原始 ELF 映射头和 profile 哈希核对身份；停止使用命名事件并等待原始服务退出，启动使用 profile 的完整参数。Robot 重启市场服务后，Native 根据 PID 标记和 Job Object 重新接回句柄，所以 GUI 的单服务控制和总数统计仍然有效。

Robot 平台层负责市场兼容、索引编码、资源统计与业务作业。Windows 用已核对的宿主身份控制服务，Web 内重启 Robot 保留进程与停止事件。依赖 Linux `/root/run`、`/root/stop` 的入口在 Windows 禁用。批量上线、退出与摊位的调度见[Robot 文档](https://github.com/zmbksyyr/dnf-robot/blob/main/doc/windows.md)。

## 独立运行与 Linux 边界

Linux 可独立运行，使用原有进程和文件接口。Windows 缺少完整 profile 或目标身份不匹配时记录错误并停止操作。两端的 Web/API、数据库及机器人业务由 Robot 维护。

## 构建和验证

Windows 构建固定为 `GOOS=windows GOARCH=amd64 CGO_ENABLED=0`；Linux 交叉编译使用 `GOOS=linux GOARCH=amd64 CGO_ENABLED=0`。完整 Go 单测、Windows 宿主身份和内存原语测试、PVF/索引编码测试均在仓库外收据记录。Native 真实 GUI 回归使用 Windows 10 IoT Enterprise LTSC x64 10.0.19044、Go 1.26.4 和独立数据库副本；只有实际完成的服务初始化、角色上线、移动和停服结果才列为通过。
