# Sonic the Hedgehog (1991) - Static Recompilation (Windows x64)

Native C++20 / SDL3 static recompilation of *Sonic the Hedgehog* (Sega Genesis / Mega Drive) with upscaled smoothing, interactive save states, and full Xbox/PlayStation/generic gamepad support.

## Quick Start (No CMake or Compiler Required)
1. Download and extract the release archive.
2. Run **Sonic1_AutoBuilder.exe** (or click **BUILD** inside **Sonic1_Launcher.exe**) and select your legally obtained uncompressed **sonic1.bin** ROM.
3. Launch **Sonic1_Launcher.exe** to configure Resolution, Graphics Filter, Fullscreen, and V-Sync, then click **PLAY**.

## Supported ROM (Required)

The prebuilt `Sonic1_Recomp.exe` binary is currently lifted against the **Sonic Genesis (Release 2)** (`S1GenGen2.BIN`) dump. Supplying an unpatched retail revision with the prebuilt binary will cause an instruction offset mismatch and black screen on launch.

* **Internal Header Title:** `SONIC GENESIS (GENESIS) (RELEASE 2)`
* **Format:** Raw unheadered binary (`.bin` / `.md`, **512 KB / 524,288 bytes**)
* **CRC32:** `A6D1D3C7`
* **MD5:** `DF0C2F64D4F55D5C5EE9267F9DFDD42D`
* **SHA-1:** `BF4B6ACD1D8937C37C70341DB80105CDA5B6B987`

You can verify your ROM hash on Windows in PowerShell before launching:
```powershell
Get-FileHash .\sonic1.bin -Algorithm SHA1
```

> **Notes:**
> * If you own a standard **REV00** dump, you will need to apply the **Gen2 (Sonic Genesis Release 2)** patch to it so the hash matches above.
> * Native support for base retail **REV00** and **REV01 (Rev A)** versions will come at a later date.
## Controls & Hotkeys
- **Movement**: Arrow Keys / WASD / D-Pad / Left Analog Stick
- **Jump**: Z / X / C / Space / Gamepad A (Xbox) or Cross (PlayStation)
- **Start / Pause**: Enter / Gamepad Start / Options
- **F2**: Toggle Upscaled 2x Smooth vs. Native 320x224 Crisp
- **F5** (or Gamepad Back/Select): Open 5-Slot Save / Load Overlay Menu
- **F11** (or Alt+Enter): Toggle Fullscreen
