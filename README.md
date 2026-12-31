# GTA6 Custom Radio — CN Enhanced Edition (v2.1.0-cn.1)

**简体中文** | **English**

> Third-party enhanced edition built on top of [kunaiss/GTA-6-Custom-Radio-Station](https://github.com/kunaiss/GTA-6-Custom-Radio-Station) **v2.1.0** (GPLv3).

---

## 简介 / Overview

本 Mod 在官方 **GTA6 Custom Radio v2.1.0** 的基础上，将国内三大桌面音乐平台原生编译进单个插件 `gta6-custom-radio.asi` 中，**无需任何额外插件、无需外部辅助脚本**，解压即可在 GTA VI（Tequila / VODKA / Larp 等 VISE 启动器）内直接使用，并支持**简体中文 / 英文双语界面自由切换**。

This third-party enhanced edition adds native support for **NetEase Cloud Music (网易云音乐)**, **QQ Music (QQ 音乐)**, and **KuGou Music (酷狗音乐)** directly inside `gta6-custom-radio.asi` — zero extra plugins or companion scripts — with built-in selectable **English / Simplified Chinese** UI.

### 新增增强特性 / What's Added on Top of v2.1.0
- **原生接入三大国内音乐平台 / Native CN Desktop Music Platforms**:
  - **网易云音乐 (NetEase Cloud Music)** — `netease`, `netease_launch`, `netease_boost`
  - **QQ 音乐 (QQ Music)** — `qqmusic`, `qqmusic_launch`, `qqmusic_boost`
  - **酷狗音乐 (KuGou Music)** — `kugou`, `kugou_launch`, `kugou_boost`
- **零额外插件 / Single Self-Contained `.asi` Plugin**:
  - Powered directly by Windows SMTC (System Media Transport Controls) and WASAPI Process Loopback inside `gta6-custom-radio.asi`, routing audio natively through the game's 3D sound engine (car speakers, directional audio, distance attenuation, closed-door muffling, club lights).
  - Smart process-tree tracking for multi-process desktop clients (`cloudmusic.exe`, `QQMusic.exe` / `QQMusicExternal.exe`, `KuGou.exe` / `KuGou_1.exe`).
  - Automatic desktop install discovery (URL protocols, App Paths, Uninstall registry, standard install directories, Store packages, and running portable clients) with silent auto-launch (`SW_SHOWMINNOACTIVE`).
- **完整双语支持 / Selectable Chinese & English UI**:
  - Switch in-game: **Pause → Custom Radio Settings → Appearance → Language** (`Automatic` / `English` / `简体中文`), or set `language=auto|en|zh-CN` in `radio.ini`.
  - Localized settings, source names on the HUD (`网易云音乐` / `QQ 音乐` / `酷狗音乐` vs `NetEase Cloud Music` / `QQ Music` / `KuGou Music`), waiting prompts, and bilingual guides (`README_CN.txt` + `README.txt`).
- **完整兼容 v2.1.0 全部原有功能 / Full v2.1.0 Feature Parity**:
  - Local music, YouTube / SoundCloud playlists, live radio streams, Plex, Subsonic, Spotify, Apple Music, TIDAL, generic Media app, Multiple Stations (`separate_stations=1`), cover art on the radio wheel & Now Playing card, synced lyrics, ad breaks, club lights, and VISE 0.4–1.2 compatibility.

## 快速使用 / Quick Start

1. Download `GTA6-Custom-Radio.zip` from [Releases](https://github.com/gaishiyinan233-ui/GTA6-Custom-Radio-CN/releases).
2. Extract `plugins/` into your VISE runner folder (e.g. `tequila-win64\`), or run `Install-GTA6-Custom-Radio.cmd`.
3. In NetEase Cloud Music / QQ Music / KuGou Music desktop app, ensure **Windows System Media Controls (SMTC)** is enabled and **WASAPI Exclusive / ASIO mode** is disabled.
4. In-game, select **Custom** on the radio wheel and switch sources with **Page Down / Page Up** (or controller **X / Square**), or enable **Multiple stations** to give each platform its own wheel station.

## License

Licensed under the **GNU General Public License v3.0 (GPLv3)** — see [LICENSE](LICENSE).
Upstream project: [kunaiss/GTA-6-Custom-Radio-Station](https://github.com/kunaiss/GTA-6-Custom-Radio-Station).
