# CleanDesktopFade

A lightweight Windows 10/11 utility built with **[Blood](https://github.com/anomalyco/blood) v0.0.26** and native Win32 FFI that smoothly fades out your desktop icons and taskbar **only when no application window is visible** (windowed or fullscreen).

## Features

- **Smooth alpha fading** (`255 -> 0 -> 255`) with configurable curves: `linear`, `ease-in`, `ease-out`, `ease-in-out`.
- **Smart desktop detection**: only fades when no real application window is visible (skips DWM-cloaked UWP/shell windows). Optional **`Allow fade with windowed apps`** mode fades with normal windowed apps open and only pauses for **maximized or fullscreen** windows.
- **Independent wake-on-click**: choose separately whether **desktop icons** and the **taskbar** wake on mouse move or only on click.
- **Primary & secondary taskbars** supported (`Shell_TrayWnd`, `Shell_SecondaryTrayWnd`).
- **Safe restore**: never uses `SW_HIDE` during fade; always restores opacity to `255`, strips `WS_EX_LAYERED`, and forces redraw on exit or shutdown.
- **16 built-in languages** with instant live switching: English, Español, Français, Deutsch, Português, Italiano, Nederlands, Polski, Русский, Türkçe, Svenska, 中文, 日本語, 한국어, Bahasa Indonesia, العربية.
- **Auto-saving Settings GUI** with system tray icon, single-instance lock, and one-click **Start with Windows** toggle (`--minimized`).
- **Eco runtime optimizations**: lazy UI creation when started minimized, `SetProcessWorkingSetSize` trimming on hide, cached HWNDs, adaptive polling (`250 ms` when an app is open, `50 ms` waiting for click, `16 ms` during fade), and `BELOW_NORMAL_PRIORITY_CLASS`.

## Benchmarks (Windows 11 x64)

| State | RAM (Working Set) | Private Memory | Handles | Threads |
|---|---:|---:|---:|---:|
| Minimized to tray (`--minimized`) | **~0.72 MB** | ~4.13 MB | **176** | 5 |
| Settings window open | ~19.99 MB | ~4.94 MB | 250 | 5 |

## Configuration (`config.json`)

Changes made in the Settings window are saved automatically to `config.json` right next to the executable (working directory is resolved from the executable path so Windows startup always loads the same file).

```json
{
  "idle_seconds": 3.0,
  "fade_out_ms": 600,
  "fade_in_ms": 250,
  "curve": "ease-in-out",
  "fade_icons": true,
  "fade_taskbar": true,
  "poll_ms": 50,
  "start_minimized": true,
  "wake_icons_on_click": true,
  "wake_taskbar_on_click": true,
  "fade_with_windowed_apps": false,
  "language": "en"
}
```

## Build from source

Requirements:
- **Blood v0.0.26** (`x86_64-pc-windows-msvc`)
- **LLVM / Clang 16+** (`clang.exe` and `lld-link.exe`)
- **Visual Studio 2022 Build Tools** (C++ desktop workload + Windows SDK)

```powershell
blood check
blood test
blood build clean_desktop_fade.main -o CleanDesktopFade.exe --release --opt 3 --lto full
```

## License

[MIT](LICENSE)
