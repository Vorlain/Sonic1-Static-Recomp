# Sonic the Hedgehog (1991) - Static Recompilation (Windows x64)

Native C++20 / SDL3 static recompilation of *Sonic the Hedgehog* (Sega Genesis / Mega Drive) with upscaled smoothing, interactive save states, and full Xbox/PlayStation/generic gamepad support.

## Quick Start (No CMake or Compiler Required)
1. Download and extract the release archive.
2. Run **Sonic1_AutoBuilder.exe** (or click **BUILD** inside **Sonic1_Launcher.exe**) and select your legally obtained uncompressed **sonic1.bin** ROM.
3. Launch **Sonic1_Launcher.exe** to configure Resolution, Graphics Filter, Fullscreen, and V-Sync, then click **PLAY**.

## Supported ROM (Required)

You must provide your own legally obtained, unheadered **REV00** ROM dump. Using REV01 (Rev A) or a headered/interleaved dump (such as `.smd`) will cause a black screen on launch.

* **No-Intro Title:** `Sonic The Hedgehog (USA, Europe)` *(also labeled `Sonic the Hedgehog (W) (REV00)`)*
* **Format:** Raw unheadered binary (`.bin` / `.md`, **512 KB / 524,288 bytes**)
* **CRC32:** `F9394E97`
* **MD5:** `1BC674BE034E43C96B86487AC69D9293`
* **SHA-1:** `6DDB7DE1E17E7F6CDB88927BD906352030DAA194`

You can verify your ROM hash on Windows in PowerShell before building:
```powershell
Get-FileHash .\sonic1.bin -Algorithm SHA1
```

## Controls & Hotkeys
- **Movement**: Arrow Keys / WASD / D-Pad / Left Analog Stick
- **Jump**: Z / X / C / Space / Gamepad A (Xbox) or Cross (PlayStation)
- **Start / Pause**: Enter / Gamepad Start / Options
- **F2**: Toggle Upscaled 2x Smooth vs. Native 320x224 Crisp
- **F5** (or Gamepad Back/Select): Open 5-Slot Save / Load Overlay Menu
- **F11** (or Alt+Enter): Toggle Fullscreen
