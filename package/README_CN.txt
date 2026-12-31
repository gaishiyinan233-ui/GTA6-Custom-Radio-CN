GTA6 自定义电台 · 国内音乐平台增强版 (v2.1.0-cn.1)
====================================================

基于开源项目 GTA6 Custom Radio v2.1.0 (https://github.com/kunaiss/GTA-6-Custom-Radio-Station, GPLv3)
制作的第三方独立增强版。

核心特性
--------
1. 纯单插件原生集成（零额外插件/零外挂脚本）：
   所有功能均直接编译进 plugins\gta6-custom-radio.asi 本体，无需任何第三方辅助程序、
   无需额外的 .luau 脚本或外部进程，解压即可在游戏内直接使用。
2. 原生支持三大国内桌面音乐平台：
   - 网易云音乐 (NetEase Cloud Music)
   - QQ 音乐 (QQ Music)
   - 酷狗音乐 (KuGou Music)
   通过 Windows 系统媒体控制 (SMTC) + WASAPI 进程音频捕获，直接将音乐接入游戏原生
   3D 音响系统（车内音响、下车车外渐弱、空间方向感、关门隔音、夜店灯光律动），并支持：
   - 车内/轮盘直接切歌（上一首/下一首）、暂停/继续、调节音量、单曲循环、进度条快进快退
   - 歌曲标题/歌手显示、正在播放卡片封面图、电台轮盘歌曲封面、同步歌词（LRCLIB）
   - 自动检测本机是否已安装客户端（hide_uninstalled=1 时自动隐藏未安装的平台）
   - 选择音源时可选自动静默启动对应客户端（netease_launch / qqmusic_launch / kugou_launch）
   - 每个平台独立的增益调节滑块（-12 dB 至 +18 dB，高级设置中实时生效）
   - 完整兼容「多电台模式」（separate_stations=1），可将网易云/QQ音乐/酷狗各自设为独立电台
3. 简体中文 / 英文双语自由切换：
   - 游戏内打开 暂停菜单 -> 自定义电台设置 (Custom Radio Settings) -> 外观 (Appearance) -> 界面语言 (Language)
   - 可选：跟随系统 (Automatic) / 简体中文 / English，保存后重启游戏生效。
   - 也可直接修改 plugins\gta6-custom-radio\radio.ini 中的 language=auto / zh-CN / en。
4. 完整保留官方 v2.1.0 全部功能：
   本地音乐、YouTube / SoundCloud 链接、网络直播流、Plex、Subsonic、Spotify、Apple Music、
   TIDAL、通用媒体应用、电台时钟、原生广告插播、多电台分组、自定义台标等。

安装方法（支持 Tequila 龙舌兰 / VODKA / Larp 等 VISE 启动器）
------------------------------------------------------------
方式一（直接覆盖，推荐已有 VISE 的玩家）：
1. 关闭游戏。
2. 将压缩包内的 plugins 文件夹解压到你的启动器根目录（例如 tequila-win64\），
   确保结构如下：
     <启动器目录>\plugins\gta6-custom-radio.asi
     <启动器目录>\plugins\gta6-custom-radio\radio.ini
     <启动器目录>\plugins\gta6-custom-radio\lang\zh-CN.ini
     ...
   （如果之前装过旧版且已有自己的 radio.ini / music 歌曲，更新时只需替换
   gta6-custom-radio.asi 和 lang\zh-CN.ini，不必覆盖你已修改的 radio.ini。）

方式二（交互式安装器）：
1. 将整个压缩包解压到游戏和启动器目录之外的任意文件夹。
2. 双击运行 Install-GTA6-Custom-Radio.cmd，按提示选择启动器目录即可。
   （若你的启动器已有正常工作的 VISE，在 VISE 提示处选择保留现有 VISE。）

使用国内音乐平台步骤
--------------------
1. 在电脑上正常登录网易云音乐、QQ 音乐或酷狗音乐客户端，选好歌单。
   （本 Mod 不收集、不接触任何账号密码或会员信息。）
2. 客户端设置检查（非常重要）：
   - 请确保客户端开启了「Windows 系统媒体控制 / SMTC」（网易云/QQ音乐/酷狗新版默认开启）。
   - 请关闭音频「独占模式」（WASAPI 独占 / ASIO），使用普通共享输出，否则游戏无法捕获音频。
3. 进游戏上车，打开电台轮盘选择「自定义电台」（Custom），按键盘 Page Down / Page Up
   （或手柄 X / 方块键）切换到「网易云音乐」、「QQ 音乐」或「酷狗音乐」。
   - 如需在电台轮盘上把它们各自显示为独立电台，请在 暂停菜单 -> 自定义电台设置 -> 电台
     中开启「多电台」并重启游戏。
4. 如需单独开关某平台、开关自动启动或调整增益音量，请在游戏内打开：
   暂停菜单 -> 自定义电台设置 -> 音源 / 高级。

常用默认快捷键
--------------
- 切换音源：Page Down（下一个）/ Page Up（上一个） | 手柄轮盘：X / 方块
- 切歌：End（下一首）/ Home（上一首）             | 手柄轮盘：十字键 上 / 下
- 暂停/继续：Pause
- 调整自定义电台音量：主键盘 = / -                  | 手柄轮盘：Y / B（或 三角 / 圆圈）
- 快进/快退（打开轮盘时）：O / U                    | 手柄轮盘：RT / LT（或 R2 / L2）
- 单曲循环（打开轮盘时）：长按 R3

常见问题排查
------------
- 切到某国内平台但没声音：
  1. 确认该音乐软件未开启「WASAPI 独占」或「ASIO 输出」。
  2. 先在客户端里点一下播放（确认桌面能出声且 Windows 系统媒体浮窗能显示当前歌曲），再回到游戏。
  3. 切换音量增益可在 高级 -> 对应平台 -> 增益 (dB) 中微调。
- 客户端已安装但在游戏内看不到该音源：
  若使用绿色便携版未写入注册表，请先启动客户端再进游戏，或在「音源」中关闭「隐藏未安装的播放器」
  （radio.ini 中 hide_uninstalled=0）。
- 完整英文原版说明请参阅同目录下的 README.txt。

开源与许可
----------
本 Mod 遵循 GNU General Public License v3.0 (GPLv3) 协议开源。
上游原项目：kunaiss/GTA-6-Custom-Radio-Station (v2.1.0)
本增强版源码：https://github.com/gaishiyinan233-ui/GTA6-Custom-Radio-CN
