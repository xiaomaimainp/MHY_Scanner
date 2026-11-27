# MHY_Scanner

### **版本 - 2026.11.28（按发布日期命名，无迭代版本号）**

## 说明
本项目为免费开源项目，用于学习和研究，禁止商业化用途。

## 功能和特性
- 从屏幕自动获取二维码登录，适用于大部分登录情景，不适用于在竞争激烈时抢码。
- 从直播流获取二维码登录，适用于抢码登录情景。
- 可选启动后自动开始识别屏幕和识别完成后自动退出，无需登录后手动切窗口关闭。
- 表格化管理多账号，方便切换游戏账号。
 
## 目前可用的平台

| 渠道 \\ 游戏 | 崩坏3 | 原神 | 星穹铁道 | 绝区零 |
| :---------: | :---: | :---: | :-----: | :---: |
|    官服     |  ✅   |  ✅   |   ✅    |  ✅   |
|  Bilibili   |  ✅   |       |         |       |

> 说明：上表为各游戏已支持的**登录渠道**。除崩坏3 额外支持 Bilibili 服外，原神 / 星穹铁道 / 绝区零 目前仅支持官服。
> 注意：以上渠道为代码层面已支持的范围，**仅原神经过实际测试**，其余游戏/渠道尚未充分验证，欢迎提 Issues 反馈。

**直播流监控平台**（监视直播间时支持的来源）：

| 平台 | 直播间链接示例 |
| :--- | :--- |
| B 站 | `https://live.bilibili.com/<RID>` |
| 抖音 | `https://live.douyin.com/<RID>` |

> 直播流监控与「游戏登录渠道」相互独立：上述任意平台直播间的二维码均可用于登录上表中的任意游戏官服 / 崩坏3 Bilibili 服。
> 注意：直播流监控**仅 B 站经过实际测试**，抖音直播流尚未充分验证，欢迎提 Issues 反馈。

## 使用说明

> ⚠️ **本 fork 不提供打包后的程序（Release 资源）**。为避免被少数人拿去二次打包盈利/商业化，本仓库**不发布任何预编译好的可执行文件或安装包**。
> 如果你确实需要可用的程序，有以下途径：
> 1. **自行编译运行**：按下方「编译」一节，自行安装 Visual Studio、配置好依赖环境，手动编译、运行与调试（本 fork 采用手动依赖方式，详见「编译」）。
> 2. **联系我**：通过邮箱 `<xiaomaimainp@qq.com>` 或其他渠道联系我获取帮助。

> 本仓库**不提供**可直接下载运行的包，也不内置自动更新；如需程序请自行编译或联系维护者。

前往 [GitHub 仓库](https://github.com/xiaomaimainp/MHY_Scanner) 查看更新（手动，无自动下载）。

[点击下载安装Visual C++ 运行时库](https://aka.ms/vs/17/release/vc_redist.x64.exe)，  详细解释查看[Microsoft官方文档](https://learn.microsoft.com/zh-cn/cpp/windows/latest-supported-vc-redist?view=msvc-170)。

运行 MHY_Scanner.exe

点击菜单栏 **账号管理->添加账号**，添加你的账号。

双击账号对应的备注单元格可以添加自定义备注。

> 🔒 **账号与 cookie 安全提示**
> - 软件会在本地保存账号信息（含 cookie / 登录态），**请勿将自己的账号信息（cookie、stoken 等）通过软件打包、压缩或其他任何途径发送给他人**。
> - 若不慎泄露，请立即登录[米哈游通行证](https://user.mihoyo.com/?lang=zh-cn#/login) **修改密码**，随后重新登录以作废旧登录态。
> - 请妥善保管个人财产与账号，避免因信息泄露造成损失。

登陆后点击 **监视屏幕** 就可以自动识别任意显示在屏幕上的二维码并自动登录。

选择你需要的直播平台,在当前直播间输入框输入`RID`，点击 **监视直播间** 就可以自动识别该直播间显示的二维码并自动登录。

正在执行的任务的按钮会高亮显示，再次点击会停止。

`RID`是纯数字，一般从直播间链接中获得。

|                平台                |           `<RID>` 位置            |
| :--------------------------------: | :-------------------------------: |
| [B 站](https://live.bilibili.com/) | `https://live.bilibili.com/<RID>` |
|  [抖音](https://live.douyin.com/)  |  `https://live.douyin.com/<RID>`  |

<span style="color:red">**目前没有进行大量测试，如果有任何建议和问题欢迎提 Issues。**</span>

## 编译
本仓库提供两种编译方式：

1. **源作者方式（vcpkg）**：仓库中的 `CMakeLists.txt` 与 `vcpkg.json` 保持源作者原始配置（vcpkg manifest 模式），按 CI/CD 工作流使用 vcpkg 自动拉取依赖即可。
2. **本 fork 维护者方式（手动依赖）**：**未使用 vcpkg**。所有依赖库（OpenCV、FFmpeg、Qt、nlohmann/json、libcurl 等）均**手动下载并固定本地路径**完成编译；相关本地路径属于个人构建环境，不提交到仓库（第三方库目录与构建产物已由 `.gitignore` 忽略）。如需自行编译，可沿用源作者的 vcpkg 流程，或参照上述手动方式配置本地库路径。

## 变更记录（2026.11.28 发布）

本次为抖音直播流容错升级，参考同类项目 ErYouScanner v2.0.2 的成熟实现（`src/Core/LiveStreamLink.cpp`）：

- **ttwid 自动抓取**：新增 `FetchDouyinTtwid` / `GetOrRefreshDouyinTtwid`，从直播页响应头自动抓取 ttwid 并带缓存；移除原来的硬编码 Cookie（含过期的 `odin_tt` / `ttwid` 等字段）
- **失败自动重试**：抖音 API 首次请求失败（风控/空响应）时，强制刷新 ttwid 重试一次
- **流地址解析升级**：从原来只认 `origin.main.flv` 的 2 条路径，扩到 4 种策略——画质阶梯 `origin→uhd→hd→sd→ld→md` 的 FLV → 任意画质 FLV → HLS → `pull_datas`（双屏）/ `flv_pull_url` / `hls_pull_url_map`
- **健壮性**：JSON 解析改用 `parse(..., nullptr, false)` 防异常，取值改 `.value()`，补充数组边界检查

> 注意：本次改动**未经过编译验证**（本机 cmake 不在 PATH），仅做了静态检查（括号配对、头文件 `<mutex>`/`<vector>` 补齐、函数结构完整）。请在 VS 环境编译确认后再发布。抖音容错逻辑因本地不常用抖音，建议实际直播场景验证一次。

## 变更记录（2026.11.26 发布）

本次是针对 `check stoken: retcode=-464` 的修复版本。问题**不是账号失效**，而是 `getCookieAccountInfoBySToken` 这个开扫前的预检接口在 2026-11 之后策略变更；真正用于登录的 `passport scanQRLogin` / `confirmQRLogin` 仍然正常。同类项目 ErYouScanner v2.0.3 已用 `account_precheck=disabled` 绕过该预检，本版本采用相同策略。

### 一、问题现象与排查日志

最早 C++ 日志（2026-10-22）完整跑通：

```text
[2026-10-22 03:52:14.454][API] check stoken: retcode=0
[2026-10-22 03:52:54.363][API] panda scan: app_id=4 retcode=0 message=OK has_passport_url=1
[2026-10-22 03:52:54.779][API] passport scan: retcode=0 message=OK
[2026-10-22 03:52:55.166][API] passport confirm: retcode=0 message=OK
```

同一账号在 2026-11-26 变为（日志：`F:\py\MHY_Scanner\out\build\x64-Release\Config\scanner.log`）：

```text
[2026-11-26 01:02:35.918][API] check stoken: retcode=-464
[2026-11-26 04:31:43.938][API] check stoken: retcode=-464
```

旧版原版 ErYouScanner v2.0.2（日志：`F:\saoma\ErYouScanner_v2.0.2_win64\Config\scanner.log`）同样中招，且重新登录后仍失败：

```text
[2026-10-20 23:39:12] check stoken: retcode=0
[2026-10-20 23:39:13] passport scan: retcode=0 message=OK
[2026-10-20 23:39:13] passport confirm: retcode=0 message=OK
[2026-11-26 04:38:07] check stoken: retcode=-464
[2026-11-26 04:38:30] account-reauth: credentials updated
[2026-11-26 04:38:36] check stoken: retcode=-464
```

新版 ErYouScanner v2.0.3（日志：`C:\Users\xiaomaimai\Downloads\ErYouScanner_v2.0.3_win64\Config\log_20261126044737.txt`）关闭预检后全部正常：

```text
[2026-11-26 04:47:37] startup: account_precheck=disabled
[2026-11-26 04:47:37] account-check: disabled; no preflight requests
[2026-11-26 04:47:56] screen: account precheck disabled; starting capture directly
[2026-11-26 04:49:27] panda scan: app_id=4 retcode=0 has_passport_url=1
[2026-11-26 04:49:29] passport scan: retcode=0
[2026-11-26 04:49:30] passport confirm: retcode=0
```

> 上游源码仓库 HEAD 相对 v2.0.2 只更新了 README，`CMakeLists.txt` 仍为 2.0.2 且源码里仍调用 `CheckStokenValid`；但 v2.0.3 的发布包二进制已包含 `account_precheck=disabled`，日志与二进制字符串均可证实。

### 二、本次改动

- **`src/UI/WindowMain.cpp`**：新增 `kAccountPreCheckEnabled = false`（默认关闭预检，保留 `CheckStokenValid` 供日后恢复）；启动写入 `startup: account precheck disabled`；账号自检状态改为“未预检”，不再把 `-464` 当作失效；`pBtstartScreen` / `pBtStream` 两处硬拦截改为受开关控制，默认不拦截。
- **`src/Core/MhyApi.hpp`**：`PassportQRCodeLogin` 增加 `stoken=` → `stoken_v2=` 的 Cookie 回退，任一返回 `retcode=0` 即成功，日志格式保持原样。
- **`CMakeLists.txt`**：版本号更新为 `2026.11.26`；移除部署清单中本机不存在且非运行依赖的 `z.dll`。
- **`src/Resources/MHY_Scanner.rc`**：版本资源更新为 `2026,11,26,0` / `2026.11.26`。
- **`.vscode/c_cpp_properties.json`**：IDE 版本宏同步为 `2026.11.26`（该文件被 `.gitignore` 忽略，不入库）。
- **Python 端 `MHY_Scanner_py`**：同步把账号预检改为默认关闭（`ACCOUNT_PRECHECK_ENABLED = False`），详见其 README 的 2026-11-26 更新日志。

### 三、关于 `AttributeError: 'NoneType' object has no attribute 'append'`

该异常来自使用原作者代码的 Python 端，不是本 C++ 项目产生。日志中 `getLTokenByStoken retcode=1002`、`getCookieAccountInfoBySToken retcode=-464`、`getCookieTokenByStoken 响应非 JSON` 连续失败后，某个 `get_cookie_info` 类函数返回 `None`，调用方直接 `.append()` 导致崩溃。修复需拿到该函数源码与完整 traceback；通用规避是失败时返回空列表并在 `append` 前判空。

### 改动文件清单（2026.11.26）

| 文件 | 主要改动 |
| :--- | :--- |
| `CMakeLists.txt` | 版本号 2026.11.26；移除 `z.dll` 部署项 |
| `src/UI/WindowMain.cpp` | 预检开关、启动日志、3 处预检调用改为非拦截 |
| `src/Core/MhyApi.hpp` | passport 扫码/确认 Cookie 回退 |
| `src/Resources/MHY_Scanner.rc` | 版本资源更新 |
| `.vscode/c_cpp_properties.json` | 版本宏同步（不入库） |

## 历史变更记录（2026.10.22 发布）

本次更新为一次综合重构，涵盖米游社登录/扫码接口升级、直播流链接获取增强、扫码性能优化（核心改动）；构建方面本 fork 保持源作者 `CMakeLists.txt` / `vcpkg.json` 不变，采用手动依赖方式编译（详见下文「四、构建说明」）。

### 一、扫码核心优化（本次重点）
- **`src/Core/QRScanner.cpp` / `QRScanner.h`**：`decodeSingle` 新增经典 `cv::QRCodeDetector` 作为**快速优先路径**（纯 CV、无神经网络，单帧约 1~5ms），仅在快速路径失败时回退到 `WeChatQRCode`（深度学习，更鲁棒但慢）。大幅提升清晰、正向二维码的解码速度。
- **`src/UI/QRCodeForStream.cpp` / `QRCodeForStream.h`**：
  1. **背压模型（改动二）**：直播流从原来的"线程池 `tryStart`（线程满静默丢帧）"改为"**最新帧单槽位 + 独立解码线程**"。读帧循环只把最新一帧写入单槽位（旧帧被覆盖），解码线程持续解最新帧，保证二维码所在帧一定被解到、不会因帧洪流丢帧。
  2. **① 低延迟拉流参数**：`setUrl` 增加 `fflags=nobuffer`、`analyzeduration=500000`、`tcp_nodelay=1`；`init` 解码器开启前加 `AV_CODEC_FLAG_LOW_DELAY`，减少启动缓冲与解码延迟。
  3. **② 启动缓冲排空**：新增 `drainStartupBuffer()`，连上直播后先用独立的 `AVPacket`/`AVFrame` 快速丢弃 CDN 灌下的积压旧帧（最多 2s），追上直播点后再启动解码线程，避免从几秒前的旧画面开始扫。
- 以上扫码优化均为无调试日志的"干净形态"。

### 二、米游社登录与扫码 API 升级
- **`src/Core/MhyApi.hpp`**：二维码登录接口从旧的 `hk4e::qrcode_fetch/query` 迁移到米游社 passport 新版 `createQRLogin` / `queryQRLoginStatus` / `scanQRLogin` / `confirmQRLogin`，并携带 `x-rpc-app_id` / `x-rpc-device_id` 请求头；`GetLoginQrcodeUrl` / `GetQRCodeState` 返回值扩展（新增 `ticket`）；新增 `WriteScannerLog` 写入 `Config/scanner.log`；默认登录游戏改为星穹铁道。
- **`src/Core/ApiDefs.hpp`**：新增 `passport` 命名空间下各二维码接口，以及 `hkrpg` / `nap` / `takumi` 的补充接口。
- **`src/Core/ScannerBase.hpp`**：游戏类型识别从旧的 magic key（`8F3`/`9E&`/`8F%`/`%BA`）改为米游社 biz_key（`bh3_cn`/`hk4e_cn`/`hkrpg_cn`/`nap_cn`），新增 `setGameTypeByAppId`；新增 `lastQrCode`、`mid` 字段；屏幕与直播扫码统一走 `parseOfficialQRCode` 解析 `ticket`。
- **`src/Core/UrlQuery.hpp`（新增）**：URL 参数解析工具类，被 `MhyApi` / `ScannerBase` 引用。

### 三、直播流链接获取增强（`src/Core/LiveStreamLink.cpp`）
- 新增 B 站直播间 RID 解析：`NormalizeBiliRoomID` 支持纯数字、`live.bilibili.com/<RID>`、`blanc/` 子路径、`?room_id=` 等多种形式。
- 新增 `BiliHeaders`（带 `User-Agent`/`Referer`/`Origin`）与 `BuildBiliStreamUrl`（从 codec 信息拼装真实流地址），提升直播间地址获取的鲁棒性。

### 四、构建说明（保持源作者构建文件不变）
- **`CMakeLists.txt` / `vcpkg.json`**：本 fork **保持源作者原始文件不变**（vcpkg manifest 模式），未做修改、未删除。
- **本 fork 实际编译方式**：维护者**未使用 vcpkg**，而是手动下载全部依赖库（OpenCV、FFmpeg、Qt、nlohmann/json、libcurl 等）并固定本地路径完成编译；相关本地路径属于个人构建环境，不提交到仓库。构建产物与第三方库目录已由 `.gitignore` 忽略（如 `/3rdparty/ffmpeg-*`、`/3rdparty/nlohmann/`、`/3rdparty/libcurl-*` 等）。
- **`cmake/install_ffmpeg.cmake`**：FFmpeg 安装/构建脚本调整（仅在需要自动拉取 FFmpeg 时用到）。
- **`.gitignore`**：忽略项调整，适配手动依赖目录与构建输出。

### 五、UI 与交互
- **`src/UI/WindowMain.cpp` / `WindowMain.ui` / `WindowMain.h`**：账号管理表格新增"状态"列（5 列 → 6 列）；界面布局调整（复选框均分、列宽等）；Issues 链接改到 fork 仓库 `xiaomaimainp/MHY_Scanner`。
- **`src/UI/QRCodeForScreen.cpp` / `QRCodeForScreen.h`**：屏幕扫码适配新版 `QRScanner` 与 passport 登录流程（`parseOfficialQRCode` + `PandaScanQRCode`/`scanCheck` + `continueLastLogin`），去掉旧的按字符串偏移截取游戏类型的写法；新增 `setLoginInfo1`（带 `stoken`/`mid`）。
- **`src/UI/WindowAbout.cpp` / `WindowLogin.cpp`**：配套适配与交互微调。
- **`src/Resources/MHY_Scanner.rc`**：版本资源号更新。

### 六、其他清理
- 去除多个源文件的 UTF-8 BOM 头（统一为无 BOM），并做配套头文件依赖调整（`CookieParser.hpp`、`CreateUUID.hpp`、`CryptoKit.cpp/.h`、`ScreenScan.cpp/.h`、`ScreenShotDXGI.hpp`、`TimeStamp.hpp`、`UtilString.hpp`、`compile_string.hpp`、`UtilMat.hpp`、`WindowGeeTest.cpp/.h`、`BSGameSDK.hpp`、`ConfigDate.cpp/.h` 等）。
- `src/UI/main.cpp`、`src/UI/WindowGeeTest.*` 等做相应适配。

### 改动文件清单（对比原版本始文件）
| 文件 | 主要改动 |
| :--- | :--- |
| `CMakeLists.txt` / `vcpkg.json` | **保持源作者原始文件不变**（未修改、未删除） |
| `cmake/install_ffmpeg.cmake` | FFmpeg 脚本调整 |
| `.gitignore` | 忽略项调整（适配手动依赖目录与构建输出） |
| `src/Core/MhyApi.hpp` | passport 新版二维码登录 API + 日志文件 |
| `src/Core/ApiDefs.hpp` | 新增 passport / hkrpg / nap 接口 |
| `src/Core/ScannerBase.hpp` | biz_key 游戏类型识别 + `setGameTypeByAppId` |
| `src/Core/UrlQuery.hpp` | 新增：URL 参数解析工具 |
| `src/Core/QRScanner.cpp` / `.h` | 快速解码器优先路径（改动一） |
| `src/Core/LiveStreamLink.cpp` / `.h` | B 站直播间 RID/流地址解析增强 |
| `src/UI/QRCodeForStream.cpp` / `.h` | 背压模型 + 低延迟参数 + 启动排空（改动二/①/②） |
| `src/UI/QRCodeForScreen.cpp` / `.h` | 适配新版扫码与登录流程 |
| `src/UI/WindowMain.cpp` / `.h` / `.ui` | 账号表"状态"列、布局、Issues 链接 |
| `src/UI/WindowAbout.cpp` | 配套微调 |
| `src/UI/WindowLogin.cpp` | 登录交互微调 |
| `src/Resources/MHY_Scanner.rc` | 版本资源更新 |
| 其余 `src/Core/*`、`src/UI/*` 小文件 | BOM 清理与依赖头配套调整 |
## 近期更新（稳定性与登录修复）

### 手机号登录修复
- `src/Core/MhyApi.hpp`：`CreateLoginCaptcha` 修正为正确的发码接口端点（`ma-cn-verifier/verifier/createLoginCaptcha`）；新增对 `retcode == -3101` 人机验证要求的解析，并从 `X-Rpc-Aigis` 响应头提取极验参数（`session_id` / `mmt_type` / `gt` / `challenge`）；`login_by_sms` 支持附带 `X-Rpc-Aigis` 请求头，并区分“传输层异常（结果未知）”与“响应结构异常”，避免缺字段时崩溃或误判失败。
- `src/Core/ApiDefs.hpp`：新增正确的发码接口常量。
- `src/UI/WindowGeeTest.cpp` / `.h`：极验验证改用本地 HTTPS 虚拟主机方案，解决 WebView2 加载导致的白屏问题。

### 配置原子保存与日志
- `src/Core/ConfigDate.cpp` / `.h`：配置保存改用 `QSaveFile`（临时文件写完后原子替换）并加互斥锁，避免并发保存或中途崩溃损坏 `userinfo.json`。
- `src/Core/ScannerLog.cpp` / `.h`：新增带时间戳、按大小滚动的日志模块。

### 扫码异常护栏
- `src/Core/ConfigDate.cpp`：`getConfig()` 加锁，后台线程读取配置不再与保存产生竞态。
- `src/UI/QRCodeForScreen.cpp`：屏幕扫码两个任务整体包异常捕获，异常时安全解锁并干净停止，不再让单个异常击垮程序。
- `src/UI/QRCodeForStream.cpp`：直播流解码任务每帧处理包异常捕获，网络/解析异常被记录并停止，避免工作线程未捕获异常导致进程终止。

### HDR 桌面捕获支持
- `src/Core/ScreenShotDXGI.hpp`：`InitDupl` 记录桌面像素格式；`copyFrameToBuffer` 新增 HDR/浮点桌面（`R16G16B16A16_FLOAT`）分支，将半精度浮点线性颜色转换为 sRGB BGRA8 供扫码器使用；未知像素格式安全失败，不再写出错误数据。

## 相关项目
- [KuRo_Scanner](https://github.com/Theresa-0328/KuRo_Scanner) – 鸣潮扫码器
  
- [xiaomaimainp/MHY_Scanner_py](https://github.com/xiaomaimainp/MHY_Scanner_py) — 本项目的 Python 版，功能相仿但实现有差异（如 GDI 抓屏、单线程逐帧检测）
  
## 参考和感谢
- [MR-LIYA/MHY_Scanner](https://gitcode.com/MR-LIYA/MHY_Scanner)（GitHub 原仓库已 404，现可在 GitCode 查看）

- [loqwe/ErYouScanner](https://github.com/loqwe/ErYouScanner) — 同类 C++ 扫码器，本项目部分实现与之相仿（如选流、直播容错），二游扫码 v2.0.2（原 `loqwe/MHY_Scanner2`）

- [DSVVA/MHY_Scanner](https://github.com/DSVVA/MHY_Scanner) — 原始项目（原 `Theresa-0328/MHY_Scanner`）