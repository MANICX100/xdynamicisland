# Changelog

All notable changes to `xdynamicisland` are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.2.1] - 2026-12-28

### Fixed
- Scrolling over the Settings window no longer flips on/off settings. Each wheel notch counted as a click, so **Auto reposition** could be turned off and saved without notice. Toggles now respond only to left and right clicks. The wheel still cycles values such as margins and waveform styles.

## [1.2.0] - 2026-12-20

### Added
- **Free movement** lets you left-drag the island and remembers the drop point across restarts. It defaults to off.
- **Auto reposition** now clears the active browser’s tabs, navigation and bookmarks. It recognizes installed browsers through desktop entries and includes fallbacks for Chrome, Firefox, Vivaldi and others.

### Changed
- Renamed **Auto-Reposition Below dmenu** to **Auto reposition**. Existing launcher settings and command-line options still work.

## [1.1.1] - 2026-12-05

### Fixed
- **Critical X11 XID exhaustion (`src/ui.c`)**: Fixed a severe resource leak in `apply_non_composited_shape()` where `XCreatePixmap()` and `XCreateGC()` were allocated *before* the early-return shape cache check (`w == ui->shape_w && h == ui->shape_h && r == ui->shape_r`). On non-composited X11 desktops, every cached frame leaked one `Pixmap` and one `GC` XID, eventually exhausting the client's 21-bit XID table and spiking Xorg CPU/memory usage. Added a `GC` allocation failure guard and moved the cache check ahead of all X11 allocations.
- **Custom X11 `Colormap` & RandR cleanup (`src/ui.c`, `include/ui.h`)**: Added `free_custom_colormap()` to release custom 32-bit ARGB colormaps when recreating the island window, on `XCreateWindow()` failure, or during shutdown; ensured `XRRFreeMonitors()` is called whenever `XRRGetMonitors()` returns a non-`NULL` pointer (even when `nmon == 0`).
- **Unjoined `pthread` leak & spawn storm (`src/audio_viz.c`, `include/audio_viz.h`)**: Tracked thread joinability (`thread_joinable`) and added retry backoff (`retry_after_ms`) so failed `libpulse-simple` capture threads are always joined before respawning (eliminating ~8 MB/thread virtual stack leaks and rapid respawn loops when PulseAudio/PipeWire monitor capture is unavailable) and closing the stop/join race in `stop_capture_if_running()`.
- **Xlib property/query leaks (`src/obstacles.c`, `src/mpv.c`)**: Ensured `XFree()` is always called on non-`NULL` buffers returned by `XGetWindowProperty()` and `XQueryTree()` even on short reads (`nitems < 4`) or empty child lists (`nchildren == 0`).
- **Stale artwork & Cairo status guards (`src/art.c`)**: Discarded async-decoded artwork if the requested URL was cleared mid-load, bounded decoded dimensions (`<= 4096x4096`), and verified `cairo_surface_status()` / pixel buffer pointers before swapping surfaces.
- **Settings window destruction safety (`src/settings_ui.c`)**: Guarded against `XCreateSimpleWindow()` failure (`win == None`) and handled `DestroyNotify` so Cairo surfaces are cleanly freed if the window manager destroys the settings dialog.
- **D-Bus connection & filter cleanup (`src/notifications.c`, `src/media.c`)**: Closed/unreferenced D-Bus connections if an error occurs after acquisition and explicitly removed the KDE Connect message filter during `xdi_notif_destroy()`.

### Performance
- **Zero-regression X11 atom caching (`src/ui.c`, `src/obstacles.c`)**: Cached EWMH atoms (`_NET_WM_WINDOW_TYPE_DOCK`, `_NET_WM_WINDOW_TYPE_UTILITY`, `_NET_WM_WINDOW_TYPE`, `_NET_WM_STRUT_PARTIAL`, `_NET_WM_STRUT`, `_NET_WM_NAME`) per `Display *`, eliminating repeated synchronous `XInternAtom()` round-trips during obstacle scans and config updates.
- Verified zero XID growth (`PIXMAP`, `GC`, `COLORMAP`, `WINDOW`) via `libXRes` during continuous active playback, with ~7.4% active playback CPU, ~0.3% idle CPU, ~4.0 MB `Private_Dirty` RAM, and 208 KB stripped binary size.

### Tests
- Added `test_audio_viz_retry_backoff_and_cleanup` to `tests/test_all.c` (13/13 unit tests passing across GCC, Clang, and Clang ASan + UBSan).

---

## [1.1.0] - 2026-11-25

### Added
- **Automatic single-instance replacement (`src/instance.c`)**: Launching a new `xdynamicisland` instance cleanly stops and replaces any previously running instance via an exclusive PID lock file (`$XDG_RUNTIME_DIR/xdynamicisland.pid`).
- **KDE Connect interactive notification actions (`src/notifications.c`, `src/ui.c`)**: Subscribed to `org.kde.kdeconnect.device.notifications` on the shared D-Bus connection to expose clickable `Reply`, `Dismiss`, and Android action pills in live notification toasts and the Notification History drawer.
- **Native `mpv` media backend (`src/mpv.c`, `src/media.c`)**: Added zero-config `mpv` support with play/pause/next/prev controls, automatic upgrade to event-driven `mpv` JSON IPC (`--input-ipc-server` / `/tmp/mpvsocket`) for exact metadata and scrubbing, and automatic yielding when `mpv-mpris` is active.

### Changed
- Updated `README.md` one-line installer to use `doas` by default with `sudo` as an alternative.

---

## [1.0.0] - 2026-11-25

### Added
- Initial standalone Linux X11 Dynamic Island release in pure C11 with zero DE/GTK/Qt dependencies.
- 60 FPS damped harmonic spring physics, 6 live FFT / harmonic audio waveform styles, MPRIS2 + KDE Connect media control, `wpctl` volume/mute OSD, non-invasive `org.freedesktop.Notifications` history drawer, event-driven `dmenu`/`rofi` obstacle avoidance, and native X11+Cairo Settings window.
