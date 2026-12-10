# boxart-nx

A complete, non-destructive game icon manager for the Nintendo Switch Home Menu (`qlaunch`).

`boxart-nx` intercepts Horizon OS `ns` system service IPC requests that provide application metadata and icons (`GetApplicationControlData`), seamlessly substituting custom box art on the fly without ever modifying NAND system saves or touching Horizon OS partitions.

---

## Features

- **Non-Destructive & Safe:** Never writes to NAND or official `ns` system save files. If an override icon is deleted or missing, Horizon automatically falls back to official game icons without any risk of system freeze or corruption.
- **Ultra-Lightweight Atmosphere MitM Sysmodule:**
  - Written in C++20 with `libstratosphere`.
  - Static memory heap strictly capped at **128 KB** (well within Atmosphere's $\le 2\text{ MB}$ sysmodule constraint).
  - Zero dynamic heap allocations in critical IPC dispatch loops.
  - Intercepts `ns:am2` and `ns:ro` (commands 0, 5, 6, 18, 19, 20, 21, 22), supporting all Horizon OS firmware versions from FW 1.0.0 through 21.0.0+.
- **Native Horizon OS Frontend (.nro):**
  - Powered by **xfangfang/borealis** for a 100% native Nintendo Switch UI look and feel (D-Pad, analog sticks, touchscreen, native sound cues, and signature cyan glow highlight).
  - Virtualized list using `brls::RecyclerFrame` with instant reuse: textures are loaded on demand and freed offscreen, guaranteeing zero VRAM starvation or memory leaks.
  - Background asynchronous inventory loading with a smooth Horizon progress spinner (`brls::ProgressSpinner`), eliminating initial black screens.
  - Native Switch button layout (`Ⓐ` Confirm / Select, `Ⓑ` Back / Quit, `Ⓧ` Restore original icon).
  - Native software keyboard integration (`SwitchImeManager`) for SteamGridDB searches and API key entry.
  - Header with dynamic status badge monitoring Atmosphere MitM sysmodule status (Active PID / Inactive).
- **Strict JPEG Normalization Pipeline:**
  - Decodes PNG, JPEG, BMP (`stb_image`) and WebP (`libwebp`).
  - Center-crops square aspect ratio and resizes to standard **256×256 pixels** (`stb_image_resize2`).
  - Encodes strictly compliant **Baseline JPEG 4:2:0** without unnecessary EXIF/ICC metadata using `libjpeg-turbo`.
  - Dynamic size enforcement loop: compresses starting at quality 90 and steps down until the file strictly fits within $131\,072$ bytes ($0\text{x}20000$ / 128 KB).
- **Direct SteamGridDB Integration:**
  - In-app game search using the SteamGridDB REST API (`libcurl` + `nlohmann/json`).
  - Browse and download official square grid covers ($600\times 600$ and $1024\times 1024$) with image thumbnails.
  - Configurable API key stored in `sdmc:/config/boxart-nx/config.ini` or set directly from the UI.
- **Local Import Folder:**
  - Drop your custom `.png`, `.jpg`, or `.webp` files into `sdmc:/config/boxart-nx/import/`.
  - Automatic title matching by TitleID filename (e.g., `0100000000010000.png`) or visual gallery picker.
- **One-Click Revert:** Instant restoration of official icons with automatic cleanup of override files.

---

## SD Card Layout

Extract the release archive directly to the root of the microSD card. The archive installs the frontend and Atmosphère sysmodule; the app creates the configuration folders as needed.

```
sdmc:/
├── atmosphere/
│   └── contents/
│       └── 010000000000B0A7/
│           ├── exefs.nsp
│           ├── toolbox.json
│           └── flags/
│               └── boot2.flag
├── switch/
│   └── boxart-nx/
│       └── boxart-nx.nro
├── config/                      # Created by boxart-nx at runtime
│   └── boxart-nx/
│       ├── boot.log             # Frontend startup diagnostics
│       ├── config.ini           # Optional SteamGridDB API key
│       ├── cache/
│       ├── covers/              # Normalized custom covers (<TitleID>.jpg)
│       └── import/              # Source images to import
```

---

## Installation

1. Download `dist/boxart-nx-v2.0.0.zip` from the v2.0.0 release and extract it to the root of the microSD card.
2. Reboot the console so Atmosphère loads the sysmodule.
3. To launch the Homebrew Menu in Title Override mode, hold **R** while launching a game from the HOME Menu, then select `boxart-nx` from hbmenu. Copy source images into `sdmc:/config/boxart-nx/import/`; the app normalizes saved covers into `sdmc:/config/boxart-nx/covers/`.
4. If startup fails, inspect `sdmc:/config/boxart-nx/boot.log` on the SD card. The `startup: createWindow complete` entry confirms that the Borealis rendering window and graphics context were initialized.

---

## SteamGridDB Setup (Optional)

To search and download covers directly from SteamGridDB on your console:

1. Obtain a free API key at [steamgriddb.com/profile/preferences/api](https://www.steamgriddb.com/profile/preferences/api).
2. Either enter it inside the `boxart-nx` frontend application, or create `sdmc:/config/boxart-nx/config.ini`:

```ini
[steamgriddb]
api_key = YOUR_STEAMGRIDDB_API_KEY
```

---

## Controller Controls

| Button | Action |
|---|---|
| **D-Pad / Left Stick** | Scroll games carousel / navigate modal menus |
| **L / R (Bumpers)** | Jump ±5 games in the carousel |
| **A** | Manage cover / Confirm / Activate |
| **B** | Back / Close modal dialog |
| **X** | Quick search SteamGridDB for selected game |
| **Y** | Quick restore official NAND icon |
| **- (Minus)** | Settings (Configure SteamGridDB API key) |
| **+ (Plus)** | Safely exit application |
| **Touchscreen** | Tap any game card to select or open management menu |

---

## Building from Source

### Prerequisites
- [devkitPro](https://devkitpro.org/) with `devkitA64` and `libnx`.
- A current `libnx` build and an Atmosphere source checkout for `libstratosphere` (the sysmodule Makefile builds the library from `ATMOSPHERE_DIR`).
- Nintendo Switch portlibs:
  - `switch-sdl2`
  - `switch-libjpeg-turbo`
  - `switch-libwebp`
  - `switch-curl`
  - `switch-zlib`
- For the sysmodule, set `ATMOSPHERE_DIR` to an Atmosphere source checkout unless `sysmodule/lib/ams/libraries` is populated.

### Compile
```bash
make
```

To clean and recompile:
```bash
make clean && make
```

Compiled deliverables will be automatically placed in the `out/` directory. Run `./package_release.sh` or `make dist` to build both components and create the versioned release archive at `dist/boxart-nx-v2.0.0.zip`. The GitHub Actions release workflow performs the same build and uploads the archive to the matching GitHub Release.

---

## License

This project is licensed under the terms of the GNU General Public License v2 (GPL-2.0).
