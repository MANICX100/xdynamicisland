<div align="center">

# xdynamicisland

**An ultra-fast, desktop-environment-independent Dynamic Island for Linux X11**

*Inspired by Apple's Dynamic Island and [linux_dynamic_island](https://github.com/basskibo/linux_dynamic_island) — built from scratch in pure C11 with zero DE, GTK, or Qt dependencies.*

[![CI Build & Tests](https://github.com/MANICX100/xdynamicisland/actions/workflows/ci.yml/badge.svg)](https://github.com/MANICX100/xdynamicisland/actions/workflows/ci.yml)
[![Release Pipeline](https://github.com/MANICX100/xdynamicisland/actions/workflows/release.yml/badge.svg)](https://github.com/MANICX100/xdynamicisland/actions/workflows/release.yml)
[![Latest Release](https://img.shields.io/github/v/release/MANICX100/xdynamicisland?include_prereleases&style=flat-square&color=FF6A00)](https://github.com/MANICX100/xdynamicisland/releases/latest)
[![GitHub Downloads](https://img.shields.io/github/downloads/MANICX100/xdynamicisland/total?style=flat-square&color=1DB954)](https://github.com/MANICX100/xdynamicisland/releases)
[![License: MIT](https://img.shields.io/github/license/MANICX100/xdynamicisland?style=flat-square&color=00D4FF)](LICENSE)

[![Language: C11](https://img.shields.io/badge/Language-C11-blue?style=flat-square&logo=c)](Makefile)
[![Platform: Linux X11](https://img.shields.io/badge/Platform-Linux%20X11-black?style=flat-square&logo=linux)](README.md)
[![Unit Tests](https://img.shields.io/badge/Unit%20Tests-16%2F16%20Passing-brightgreen?style=flat-square)](tests/test_all.c)
[![Sanitizers](https://img.shields.io/badge/ASan%20%2B%20UBSan-Verified-brightgreen?style=flat-square)](.github/workflows/ci.yml)
[![Static Analysis](https://img.shields.io/badge/Static%20Analysis-cppcheck-brightgreen?style=flat-square)](.github/workflows/ci.yml)
[![Binary Size](https://img.shields.io/badge/Stripped%20Binary-~217%20KB-blueviolet?style=flat-square)](#performance--footprint)
[![Private Memory](https://img.shields.io/badge/Private%20RAM-~4.0%20MB-informational?style=flat-square)](#performance--footprint)
[![DE Independent](https://img.shields.io/badge/DE%20Dependencies-None-success?style=flat-square)](#features)

</div>

---

## One-Line Install

Download the prebuilt portable `x86_64` binary directly to `/usr/local/bin/xdynamicisland` using **`doas`** *(default — see [how to install OpenDoas](https://github.com/Duncaen/OpenDoas#installation) or the [Arch Wiki `doas` guide](https://wiki.archlinux.org/title/Doas))* :

```bash
doas curl -fsSL https://github.com/MANICX100/xdynamicisland/releases/latest/download/xdynamicisland-linux-x86_64 -o /usr/local/bin/xdynamicisland && doas chmod +x /usr/local/bin/xdynamicisland
```

**Alternative using `sudo`:**

```bash
sudo curl -fsSL https://github.com/MANICX100/xdynamicisland/releases/latest/download/xdynamicisland-linux-x86_64 -o /usr/local/bin/xdynamicisland && sudo chmod +x /usr/local/bin/xdynamicisland
```

Or use the checksum-verifying installer script *(automatically uses `doas` if available, falling back to `sudo`)*:

```bash
curl -fsSL https://raw.githubusercontent.com/MANICX100/xdynamicisland/main/install.sh | sh
```

Then launch it anywhere (or add `xdynamicisland &` to your `~/.xinitrc`, IceWM startup, i3/bspwm/dwm/openbox autostart). Launching a new instance automatically kills and cleanly replaces any previously running instance:

```bash
xdynamicisland &
```

---

## Features

- **100% Desktop-Environment Independent** — Works on **IceWM, dwm, i3, bspwm, Openbox, AwesomeWM, Fluxbox, XFCE, MATE, KDE/X11, GNOME/X11**, or bare X.Org.
- **Automatic Single-Instance Replacement** — Launching `xdynamicisland` while another instance is already running cleanly terminates the existing process (`SIGTERM` with graceful wait, `SIGKILL` fallback) via an exclusive PID lock file (`$XDG_RUNTIME_DIR/xdynamicisland.pid`) and replaces it seamlessly (CLI queries like `--version` and `--help` never interrupt a running instance).
- **Compositor & Non-Compositor Support** — Automatically uses 32-bit ARGB transparency + soft multi-layered drop shadows when a compositor (`picom`, `xcompmgr`, etc.) is running, and seamlessly switches to cached `XShape` rounded-pill masking when **no compositor** is active (zero ugly black square corners!).
- **Fluid 60fps iOS Spring Physics** — Critically tuned damped harmonic springs ($\zeta = 0.78$, response $0.40\,\text{s}$) give authentic Apple Dynamic Island expansion, collapse, toast morphing, and position gliding.
- **Sexy Live Playback Waveforms (6 Styles)** — Real-time 256-point Radix-2 FFT audio spectrum captured live from PipeWire/PulseAudio (`@DEFAULT_MONITOR@` via optional `dlopen`), with automatic organic multi-harmonic animation for remote playback (such as phone audio via **KDE Connect**):
  - `wave` — Dual-layered glowing harmonic waveform with soft bloom & album-art-blended gradient *(default)*
  - `bars` — Classic iOS Dynamic Island dancing rounded pill equalizer
  - `ribbon` — Mirrored liquid audio ribbon
  - `spectrum` — High-resolution multi-band FFT analyzer
  - `segments` — Retro illuminated LED meter
  - `solid` — Smooth cosine-interpolated filled wave
- **Complete Media & Audio Control (`MPRIS2` + Native `mpv` + `KDE Connect` + `wpctl`)**:
  - Controls **Spotify, Chromium, Firefox, Vivaldi, mpv, VLC**, and **paired phones via KDE Connect** (automatically shows your paired phone's name and cover art!).
  - **Built-in Native `mpv` Support** — Works out-of-the-box with zero configuration on stock `mpv` windows (reads media title, tracks play/pause state, controls play/pause/next/prev), automatically upgrades to zero-poll **mpv JSON IPC** (`--input-ipc-server`, or add `input-ipc-server=/tmp/mpvsocket` to `~/.config/mpv/mpv.conf` for exact artist, album, duration, and scrubbing!), and cleanly yields if `mpv-mpris` is installed.
  - Click the source badge to switch between multiple active players (e.g., `mpv` ↔ browser ↔ KDE Connect phone).
  - Interactive **scrub/progress bar**, Play/Pause, Next, Previous, and async cached album art (PNG & JPEG) with optional vinyl spin and dominant-color ambient glow.
  - Native **WirePlumber / PipeWire (`wpctl`)** volume & mute control — scroll anywhere on the island or click the inline volume slider/mute button, with automatic iOS-style Volume OSD toasts!
- **Notification History & Interactive KDE Connect Actions**:
  - Non-invasively listens to `org.freedesktop.Notifications.Notify` over D-Bus (`BecomeMonitor`, compatible with both `dbus-broker` and `dbus-daemon`) — works right alongside `notification-daemon`, `dunst`, or `xfce4-notifyd` without replacing or conflicting with your existing daemon!
  - **KDE Connect Interactive Notification Actions** — Subscribes directly to `org.kde.kdeconnect.device.notifications` (reusing the existing D-Bus connection with zero extra FDs) to surface clickable **Reply**, **Dismiss**, and Android notification action pills (e.g., *Mark as read*, *Archive*, *Like*) right inside both live notification toasts (hovering pauses auto-dismiss!) and the scrollable **Notification History drawer**. Dismissing a KDE Connect notification also clears it on your phone!
  - Relative timestamps, unread badge, individual dismiss, Clear All, and persistent history across restarts.
- **Automatic positioning**
  - Configurable **Always On Top** setting so the island floats above all regular windows (or yields to normal windows when disabled).
  - **Auto reposition** is on by default. It moves the island clear of launchers such as `dmenu` and `rofi`, and below the active browser’s tabs, address bar and bookmarks when the window overlaps the island near the top of the monitor. Fullscreen browsers are exempt. **Respect Desktop Panels** works independently.
  - The island recognizes [WebBrowser desktop entries](https://specifications.freedesktop.org/menu/latest/additional-category-registry.html) by desktop ID, name or [StartupWMClass](https://specifications.freedesktop.org/desktop-entry/latest/recognized-keys.html). It also recognizes common browser classes including Vivaldi, Chrome and Firefox. Restart the island after installing a new browser to refresh the list.
  - Browser bars share a single X11 window. The island reserves 128 pixels at 96 DPI, scaled up with `Xft.dpi`, plus **Obstacle Gap**. Hidden bars can leave extra space. Increase the gap for taller browser layouts.
- **Free movement** is off by default. Enable it in Settings, then left-drag the island anywhere on the selected monitor. Releasing saves the position. Automatic adjustments are temporary. Disable free movement to return to the preset, or choose a new **Screen Position** to clear the saved point.
- **Built-in Native Settings Window** — Zero GTK/Qt bloat! Click the gear icon (`⚙`), right-click the island, or run `xdynamicisland --settings` for instant live-applied settings saved to `~/.config/xdynamicisland/config.ini`. Click to change on/off settings. The mouse wheel only cycles values.

---

## Performance & Footprint

Designed strictly in priority order: **1. Performance → 2. Memory Footprint → 3. Binary Size**, while preserving silky visual polish.

| Metric | Measured Result | How It's Achieved |
| :--- | :--- | :--- |
| **Idle CPU Usage** | **`~0.0%`** | Pure event-driven `poll()` multiplexing X11 + D-Bus + mpv IPC fds; audio thread stops automatically when paused/remote |
| **Active Animation** | **60 FPS Morphs** | Zero-GC C11 (`-O3 -flto`), double-buffered Cairo rendering, cached XShape masks, adaptive frame pacing |
| **Private RAM (`Private_Dirty`)** | **`~4.0 MB`** | No GTK, no Qt, no Electron, no Python/JS runtime; shared D-Bus connection for MPRIS + KDE Connect; art downscaled ≤160×160 |
| **Proportional Set Size (`PSS`)** | **`~5.2 MB`** | Direct `libX11` + `libcairo` + `libpangocairo` + `libdbus-1` |
| **Stripped Binary Size** | **`~217 KB`** | `-flto -ffunction-sections -fdata-sections -Wl,--gc-sections`, embedded `STBI_ONLY_JPEG/PNG`, optional `dlopen` for PulseAudio |

---

## Controls & Interactions

| Interaction | Action |
| :--- | :--- |
| **Hover over Island** | Smoothly expands into the Media Control Card (or Quick Actions when idle; pauses active notification toast auto-dismiss) |
| **Mouse Wheel Up / Down** | Adjusts system volume via `wpctl` (or scrolls the Notification History drawer when open) |
| **Left-Click Controls** | Play/Pause, Previous, Next, Seek Bar, Volume Bar, Mute Toggle, KDE Connect Action Pills (`Reply`, `Dismiss`, Android actions) |
| **Left-drag** | Move the island when **Free movement** is enabled |
| **Click Source Label (`1/2`)** | Cycles between active media players (e.g., `mpv` ↔ Chromium ↔ KDE Connect) |
| **Click Bell Icon (`🔔`)** | Opens the scrollable `notification-daemon` & KDE Connect Notification History drawer |
| **Click Gear Icon (`⚙`) / Right-Click** | Opens the live native Settings window (right-click also dismisses active toasts) |

---

## CLI Options

```text
Usage: xdynamicisland [OPTIONS]

Options:
  -c, --config <path>     Load/save config at custom path
  -s, --settings          Open settings window on startup
  -p, --position <pos>    top-center|top-left|top-right|bottom-center|bottom-left|bottom-right
  -e, --eq-style <style>  wave|bars|ribbon|spectrum|segments|solid
      --always-on-top     Keep island above all normal windows (default)
      --no-always-on-top  Allow normal windows to cover the island
      --avoid-dmenu       Avoid launchers and browser bars (default)
      --no-avoid-dmenu    Disable auto reposition
  -v, --version           Print version and exit
  -h, --help              Show this help message
```

---

## Configuration

Settings are automatically saved to `~/.config/xdynamicisland/config.ini`:

```ini
[island]
always_on_top = true
avoid_obstacles = true
avoid_panels = true
free_movement = false
free_x = -1
free_y = -1
hide_when_idle = false
spin_art = true
real_audio_viz = true
show_clock_idle = true
persist_notifications = true
position = top-center
eq_style = wave
art_shape = circle
monitor_index = -1
margin = 10
obstacle_gap = 8
toast_duration_ms = 4500
max_history = 64
volume_step = 5
accent_color = #FF6A00
opacity = 0.96
font_family = Sans
```

`free_x` and `free_y` store the island’s horizontal center and top edge in pixels relative to the selected monitor. A value of `-1` uses the preset. Existing `avoid_obstacles` settings and `--avoid-dmenu` flags control **Auto reposition**.

Notification history is persisted in `~/.local/share/xdynamicisland/notifications.tsv` and remote album artwork is cached in `~/.cache/xdynamicisland/art/`.

> **Tip for `mpv` power users:** Stock `mpv` works automatically with zero setup. To unlock exact track artist/album tags, duration, and interactive scrubbing in `mpv`, add one line to `~/.config/mpv/mpv.conf`:
> ```ini
> input-ipc-server=/tmp/mpvsocket
> ```

---

## Building from Source

### Runtime & Build Dependencies

Only standard Linux X11 desktop libraries are required *(replace `doas` with `sudo` if preferred)*:

```bash
# Debian / Ubuntu
doas apt install build-essential pkg-config libx11-dev libxext-dev libxrandr-dev \
                 libcairo2-dev libpango1.0-dev libglib2.0-dev libdbus-1-dev

# Fedora
doas dnf install gcc make pkg-config libX11-devel libXext-devel libXrandr-devel \
                 cairo-devel pango-devel glib2-devel dbus-devel

# Arch Linux
doas pacman -S base-devel pkgconf libx11 libxext libxrandr cairo pango glib2 dbus
```

Optional runtime tools automatically detected if present:
- `wpctl` (WirePlumber / PipeWire) for volume & mute controls
- `libpulse-simple.so.0` (PipeWire-Pulse / PulseAudio) for live FFT audio waveform capture
- `kdeconnectd` for remote phone media control, phone notifications & interactive notification actions
- `mpv` (stock X11, `--input-ipc-server`, or `mpv-mpris`) for native media info & playback controls
- `notification-daemon` (or any `org.freedesktop.Notifications` daemon) for notification history
- `curl` for downloading remote HTTPS album artwork

### Build, Test & Install

```bash
git clone --depth=2 https://github.com/MANICX100/xdynamicisland.git
cd xdynamicisland

make release       # Build -O3 -flto stripped binary (~217 KB)
make test          # Run 16-test unit test suite
make sanitize      # Run tests with ASan + UBSan (requires clang or libasan)
doas make install  # Install to /usr/local/bin/xdynamicisland (or: sudo make install)
```

---

## Architecture

```text
src/
├── main.c           # Single poll() event loop (X11 + MPRIS/KDEConnect D-Bus + Notif Monitor + mpv IPC)
├── instance.c       # Single-instance PID lock & automatic replacement of existing instances
├── ui.c             # Dynamic Island X11 window (ARGB + cached XShape), Cairo/Pango renderer, action pills
├── settings_ui.c    # Native lightweight X11 + Cairo Settings window
├── spring.c         # Sub-stepped damped harmonic spring physics engine
├── mpv.c            # Native mpv backend (event-driven JSON IPC + zero-config X11 fallback)
├── media.c          # MPRIS2 D-Bus client (Spotify/browsers/KDE Connect) + native mpv + wpctl volume
├── audio_viz.c      # 256-pt Radix-2 FFT + optional dlopen(libpulse-simple) + harmonic fallback
├── notifications.c  # Non-invasive D-Bus BecomeMonitor listener + KDE Connect actions + history store
├── browsers.c       # Browser identification from desktop entries and X11 classes
├── obstacles.c      # SubstructureNotify + EWMH obstacle solver (launchers, panels, browser bars)
├── art.c            # Background threaded album art fetcher/decoder (embedded stb_image) + color extractor
└── config.c         # INI configuration parser/writer + glossy accent gradient math
```

---

## Changelog & License

- See [CHANGELOG.md](CHANGELOG.md) for full release notes.
- Released under the [MIT License](LICENSE).
