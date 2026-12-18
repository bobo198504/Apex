# Apex 测试状态记录

## 2026-12-18 — Apex 1.13.14 / SystemStatus 1.7.3

本轮发布 Apex 1.13.14：修复系统状态在农历初十因越界读取日期名称表而导致的启动崩溃，并带上上一轮尚未发布的网速单位大小写修复。农历初一至三十改由完整的静态表提供，并逐一验证全部日名。

- release 模式 `apex/build.sh`：通过
- `check_feature_systemstatus`：通过（初一至三十全部匹配，`初十`、`二十`、`三十` 有明确文本，`0`、`31` 返回空字符串；真实 DLL 在当前农历初十正常启动并完成采样）
- `check_feature_chart`：通过
- `check_apex_docs`：通过
- `test/run_all.sh --assembly`：构建层全通过；37 扇中 33 扇通过。`check_apex_icons`、`check_apex_endtoend`、`check_apex_persist`、`check_apex_flyout` 是 `docs/rules/gates.md` 已记录的 4 项工具进程树环境性红（无托盘图标、注入滚轮未取得），独立 `Start-Process` 对照仍为同一症状；未修改任何门来迁就
- `check_apex_package`：通过；`build/Apex-1.13.14-portable.zip`，3,352,521 字节，SHA-256 `A20B3F912C0AAAF83C72595EA3F3A79DBF55ADDE365E393B308CE4F05FD29136`
- 已部署到 `D:\App protable\Apex`；`apex.exe`（`D844BD533820119B7932D0EF9412B4A753DF6657851812129368680E1891AADD`）与 `SystemStatus.dll`（`D975F4110DE6FA6FF7F81E7A259A0CCA21322CC67D26F6CD516F9745F64FFF23`）均与 release 构建产物 SHA-256 一致
- 部署日志确认 `System Status v1.7.3 enabled`、`tray icon added`、`wheel hook installed`、`features live: 8`；进程保持运行且响应正常，部署后未再出现 Apex 崩溃事件

## 2026-12-17 — SystemStatus 1.7.2

本轮检查系统状态网速显示：Windows 采样的字节/秒继续直接按字节速率显示，单位中的 `B` 固定大写。

- `apex/build.sh`：通过
- `check_feature_systemstatus`：通过（`1048576 B/s → 1.0 MB/s`，界面只使用 `B/s`、`KB/s`、`MB/s`、`GB/s`、`TB/s`）
- `check_feature_chart`：通过
- `check_apex_docs`：通过
- 已部署到 `D:\App protable\Apex`

网速在真实流量下的显示数值由用户验证。

## 2026-12-02 — Apex 1.13.13 / SystemStatus 1.7.1

本轮修改宿主任务栏宽度缓存和系统状态英文农历词表。

- `apex/build.sh`：通过
- `check_apex_taskbar_display`：通过（检测到界面语言变化时清空宽度缓存并重测）
- `check_feature_systemstatus`：通过（`Primon 1`、`Quinton 5`、`Interquarton 8`）
- `check_apex_language`：通过
- `check_apex_package`：通过（便携包包含全部 8 个公开功能，且不含设置或日志）
- `check_apex_deploy`：通过（替换程序、保留用户数据）
- `check_apex_docs`：通过
- 已部署到 `D:\App protable\Apex`；`apex.exe` 和 `SystemStatus.dll` 与构建产物 SHA-256 一致
- 部署日志确认 `System Status v1.7.1 enabled`
- 便携包：`build/Apex-1.13.13-portable.zip`

中英文来回切换后的实际任务栏占位由用户验证。

## 2026-12-02 — Apex 1.13.12 / ABI 36 / SystemStatus 1.7.0

本轮修改宿主 ABI、设置面板的状态卡多开关、AutoIME 的 ABI 副本和系统状态。

- `apex/build.sh`：通过；全部插件按 ABI 36 重建
- `check_feature_systemstatus`：通过（节气全角括号、无节气省略、宜忌追加、两个开关独立保存）
- `check_apex_panel`：通过（同一状态卡显示两个独立紧凑开关）
- `check_apex_modular`：通过（ABI 36，C 与 Rust 结构尺寸一致）
- `check_apex_docs`：通过
- 构建层：**26 / 27 通过**；唯一失败仍是工具会话中的媒体控制黑窗淡出计时（首帧读取为 -1 ms、恢复和销毁
  轮询超时）。MediaControl 源码本轮未改，ABI 加载和它其余检查均通过
- 已部署到 `D:\App protable\Apex`；主程序、设置面板和 SystemStatus.dll 与构建产物 SHA-256 一致
- 部署日志确认 `System Status v1.7.0 enabled`

节气与宜忌的实际任务栏视觉由用户验证。

## 2026-12-02 — SystemStatus 1.6.0

本轮只修改系统状态：日期卡新增默认关闭的「显示星期」开关。

- `apex/build.sh`：通过
- `check_feature_systemstatus`：通过（默认关闭、独立保存、开启后任务栏日期包含 `星期X`）
- `check_feature_chart`：通过（控件文档仍是有效 JSON）
- `check_apex_docs`：通过
- 部署脚本自动选择 `feature:SystemStatus` 专项门，两项通过
- 已部署到 `D:\App protable\Apex`；构建 DLL 与部署 DLL 的 SHA-256 一致

用户验证：部署文件正确；旧宿主重开后，日期“显示星期”开关正常生效。

## 2026-11-28 — Apex 1.13.11

用户验证：最大化消失已修复。熄屏时文字仍会周期性闪一下。原因是 1 秒 `Refresh()` 仍先提升并更新文字窗，
随后 200 毫秒 Z 序保护再把它压回黑影后。修复为熄屏覆盖层存在时暂停常规刷新、只维护黑影优先的 Z 序；
覆盖层结束后恢复一次正常刷新。

- `check_apex_taskbar_display`：通过
- `test/run_all.sh` 构建层：27 项通过
- `apex/build.sh`：通过
- 本地部署：Apex 1.13.11 已部署到 `D:\App protable\Apex`
- 熄屏期间无闪动：由用户验证

## 2026-11-28 — Apex 1.13.10

最大化现场取证：ChatGPT 窗口 `Zoom=True`、矩形 `0,0,3840,2128`，任务栏仍为 `0,2128,3840,2160`，
`QUNS=5`，没有全屏误判。Apex 两个文字窗为 `Visible=True`、`Topmost=True`，但 `GetWindow` 显示
`Shell_TrayWnd` 位于它们上方，截图任务栏区域没有文字。根因是任务栏透明时文字可透出，最大化使任务栏变成
不透明后文字被盖住。修复为持续把文字窗重新置顶；熄屏覆盖层存在时仍明确把文字窗放到黑影之后。

- `check_apex_taskbar_display`：通过
- `test/run_all.sh` 构建层：27 项通过
- `apex/build.sh`：通过
- 本地部署：Apex 1.13.10 已部署到 `D:\App protable\Apex`
- 最大化现场复核：`EnumWindows` 中两个 `ApexTaskbarDisplayWnd` 已排在 `Shell_TrayWnd` 之前；部署后截图确认
  任务栏文字重新显示
- 熄屏 Z 序：需在最终部署上复测

## 2026-11-28 — Apex 1.13.9

用户验证：视频全屏与媒体控制熄屏已经正常；随后窗口最大化时文字仍被盖住。日志中没有新的全屏隐藏记录，
因此不是全屏判断误杀。定位到 `HideSide` 隐藏文字窗后仍保留 `g_topmostInitialized=true`，恢复时使用
`SWP_NOZORDER` 跳过重新置顶，普通最大化窗口于是可以盖住文字。修复为隐藏时清除置顶记忆。

- `check_apex_taskbar_display`：通过
- `test/run_all.sh` 构建层：27 项通过
- `apex/build.sh`：通过
- 本地部署：Apex 1.13.9 已部署到 `D:\App protable\Apex`
- 视频全屏退出后最大化窗口：由用户验证

## 2026-11-28 — Apex 1.13.8

用户复现视频全屏后读取真实桌面状态：Firefox 前台窗口覆盖 `0,0,3840,2160`，`Shell_TrayWnd` 仍
`Visible=True`、矩形仍为 `0,2128,3840,2160`，DWM 未遮盖；但 `SHQueryUserNotificationState` 返回
`QUNS_BUSY=2`。正常桌面此前返回 `QUNS_ACCEPTS_NOTIFICATIONS=5`。因此视频全屏必须按“覆盖本屏 +
`QUNS_BUSY`”识别，不能只依赖任务栏窗口矩形。按用户要求，判断已收敛为只跟系统 `QUNS` 状态走，并把
“前台窗口是否覆盖任务栏所在屏”作为唯一几何范围限制；不再检查 DWM、任务栏窗口厚度或鼠标命中。

- `check_apex_taskbar_display`：通过
- `test/run_all.sh` 构建层：27 项通过
- `apex/build.sh`：通过
- 本地部署：Apex 1.13.8 已部署到 `D:\App protable\Apex`
- 浏览器视频全屏：由用户验证
- 普通无边框全屏：由用户验证
- 媒体控制熄屏黑窗：新增 Z 序保护；覆盖层存在时任务栏文字窗明确放到黑影之后，覆盖层消失后恢复

## 2026-11-28 — Apex 1.13.5

用户验证反馈：1.13.4 只认 D3D/演示模式，浏览器视频全屏没有触发隐藏。现在恢复窗口覆盖与任务栏实际可见性
组合判断，但不使用会被全屏窗口干扰的 `WindowFromPoint`：任务栏窗口有正常可见厚度时保留文字，任务栏确实
收起时隐藏；普通全屏和视频全屏由此区分。媒体控制熄屏黑窗仍保持“不触发隐藏、按 Z 序覆盖”的例外。

- `check_apex_taskbar_display`：通过
- `test/run_all.sh` 构建层：27 项通过
- `apex/build.sh`：通过
- 本地部署：Apex 1.13.5 已部署到 `D:\App protable\Apex`
- 普通无边框全屏 + TranslucentTB：由用户验证
- 浏览器/播放器视频全屏：由用户验证

## 2026-11-27 — Apex 1.13.4

复现确认：普通无边框全屏窗口覆盖显示器后，旧逻辑把窗口矩形当成视频/游戏全屏，又因全屏窗口干扰任务栏鼠标
命中而误判任务栏被盖住，于是主动隐藏 Apex 文字。现在只用 Windows 报告的独占 D3D 全屏/演示模式触发隐藏，
普通全屏窗口不再参与判断。

- `check_apex_taskbar_display`：通过（普通覆盖屏幕的窗口不触发隐藏，仅 D3D/演示模式触发）
- `test/run_all.sh` 构建层：27 项通过
- `apex/build.sh`：通过
- 装配层：`check_apex_icons`、`check_apex_endtoend`、`check_apex_persist`、`check_apex_flyout` 仍受当前工具
  会话无法取得桌面托盘/输入上下文影响而红；退出码、日志和症状均与 `docs/rules/gates.md` 记录的已知环境性红一致
- 本地部署：Apex 1.13.4 已部署，构建产物与 `D:\App protable\Apex\apex.exe` 的 SHA-256 一致
- 普通无边框全屏 + TranslucentTB 不透明/透明切换：由用户验证

## 2026-11-27 — Apex 1.13.2

本轮只修改宿主任务栏全屏判断和共享布局测试辅助：窗口覆盖显示器但 Windows 任务栏仍在该屏实际可见时，
不再把普通最大化误判为全屏；只有任务栏在该显示器上确实被盖住，或 Windows 报告 D3D 全屏/演示模式时才隐藏。
同一轮的 MediaControl 1.1.2 给熄屏黑窗增加通用覆盖层属性；宿主识别后不再隐藏任务栏文字，由黑窗按 Z 序
覆盖，熄屏取消时不需要重新加载文字。

- `check_apex_taskbar_display`：通过（含“任务栏可见时最大化不算全屏”的纯规则）
- `check_feature_mediacontrol`：通过（真实黑窗覆盖标记、淡入淡出、一次性恢复和清理）
- `apex/build.sh`：通过

TranslucentTB 最大化切换和熄屏/恢复时的实际视觉效果由用户验证。

## 2026-11-25 — Apex 1.13.1 / Wallpaper 1.3.1

本轮只修改 Wallpaper：显示器身份缓存从“EDID 型号码”改为“完整硬件设备路径 + EDID”，
修复同型号显示器重接或更换后命中旧身份的问题；单台坏路径改为不阻塞其它屏幕；新屏无原图时补用
`Transcoded_*` / `CachedFiles` 缓存合成；正常桌面路径改为原生
`IDesktopWallpaper::SetWallpaper(monitorID, path)`，真实 monitorID 与显示槽位别名分离。
逐屏调用后记录 monitorID、目标路径和 `GetWallpaper` 回读路径，防止误用旧的合成图路径。
锁定检测把插件自己写入的来源/目标路径加入白名单，只恢复外部修改。
增加 Windows 会话解锁监听，解锁后强制重新应用所有已配置显示器。
旧图片副本只要仍被显示器或锁屏配置引用就不删除，避免锁屏恢复时引用失效而黑屏。
合成提交后恢复原有系统显示位置，避免把“适应”改成“跨区”；原位置写入 `Wallpaper.ini` 的
`system_position`，旧配置默认按“适应”恢复。

- `apex/build.sh`：通过
- `check_feature_wallpaper`：通过（ABI 35 / 结构 144；真实 DLL、插件图片副本、缩略图、锁屏和隐藏切换控件）

多屏热插拔和实际换屏后的视觉结果由用户验证。

## 2026-11-23 — Apex 1.13.1 / ABI 35 / SystemStatus 1.5.4

本轮修改宿主、ABI、AutoIME 的 ABI 副本和系统状态；其它功能的行为未改。

- `apex/build.sh`：通过；全部插件按 ABI 35 重新构建
- 构建层：**27 / 27 通过**
- `check_apex_hostconfig`：通过（任务栏显示位在原位置改名，位置和左右侧不变）
- `check_apex_taskbar_display`：通过
- `check_feature_systemstatus`：通过（显卡稳定键、旧开关/单位迁移、任务栏旧键别名）
- `check_apex_modular`：通过（C 与 Rust 两侧均为 `ApexHost=104 ApexFeature=144`，ABI 35）
- 装配层：**33 / 37 通过**；未通过的仍是 `check_apex_icons`、`check_apex_endtoend`、
  `check_apex_persist`、`check_apex_flyout` 四项已知工具会话环境性失败
- 已部署到 `D:\App protable\Apex`
- 部署后只读核对：`SystemStatus.ini` 已写入稳定 GPU 键和 `.legacy` 别名；已启用的显卡项在
  `apex.ini` 的 `taskbarorder` 中已原位改成稳定键，左右侧仍为原来的 `left`

Windows 重启后的实际持久化由用户验证。

## 2026-11-22 — Apex 1.13.0

本轮只修改宿主、任务栏显示层和通用设置面板；其它功能未改，沿用 1.12.18 的通过记录。

- `check_apex_hostconfig`：通过（新设置写入、读取和默认值正确）
- `check_apex_taskbar_display`：通过（全屏检测、200 ms 隐藏轮询和任务栏绘制）
- `check_apex_panel`：通过（「全屏时隐藏」开关渲染并发送设置）
- `apex/build.sh`：通过
- 已部署到 `D:\App protable\Apex`

实际全屏视频和全屏游戏的视觉验证由用户完成。

## 2026-11-22 — Apex 1.12.18 / ABI 34

本次完整验收在 Windows 工具进程树之外运行，避免当前工具会话的 `0xc0000142` /
`ERROR_DLL_INIT_FAILED` 环境干扰。

### 构建层

**27 / 27 通过。**

- 宿主边界、语言、配置、调色板、模块化、文档长度、共享模型同步全部通过。
- AutoIME：44 个 Rust 测试全部通过，并成功生成 `AutoIME.dll`。
- Compute Manager、Wallpaper、System Status、Volume Guard、Media Control 的真实 DLL 探针全部通过。
- 任务栏统一排版、面板 DOM、部署脚本、便携包白名单全部通过。
- 便携包确认包含：AutoIME、KeepAwake、MediaControl、SmoothWheel、VolumeLock、
  ComputeManager、Wallpaper、SystemStatus。

### 装配层

**33 / 37 通过。**

已通过：

- `check_feature_edit`
- `check_reaper_note`
- `check_reaper_live`
- `check_apex_shutdown`
- `check_apex_flash`
- `check_apex_single`

其余装配门也通过；下方四项失败是项目既有文档记录的本机环境性红：

| 门 | 现象 | 结论 |
|---|---|---|
| `check_apex_icons` | 工具会话无法让 `Shell_NotifyIcon` 完成托盘状态探测 | 非代码回归；用户运行日志中托盘正常 |
| `check_apex_endtoend` | 工具会话收不到注入滚轮事件 | 非代码回归；输入会话隔离 |
| `check_apex_persist` | 强制终止后的探测进程未完成落盘观察 | 非代码回归；构建层配置门通过 |
| `check_apex_flyout` | 工具会话中的分层窗口预览不完整 | 非代码回归；快速面板绘制门通过 |

这四扇门在 `docs/rules/gates.md` 的“已知的环境性红”中已有同样记录。

### 本轮额外验证

- `SystemStatus.dll` 编译产物中不含 `ApexSystemStatusTaskbar` / `PaintTaskbar` 旧符号。
- Compute Manager 的旧任务栏窗口、几何、遮挡扫描和自绘代码已移除。
- Volume Guard 源码、探针、门和发布包均已公开，不再受 `.gitignore` 限制。
- `git diff --check` 无空白错误。

## 以后怎么用这份记录

1. 下一批改动前，先看本文件和 `git diff --name-only`。
2. 只改了某个功能目录，就只跑该功能的构建门；其它模块保持上一次通过状态。
3. 改了宿主、ABI、公共头、面板、打包脚本或多个模块时，扩大到对应宿主/装配门。
4. 任何模块只要源码或依赖发生变化，就把它的状态视为“待验证”，不得继续沿用旧结论。
5. 新结果覆盖本节顶部日期和版本；旧版本无需长期堆积。
