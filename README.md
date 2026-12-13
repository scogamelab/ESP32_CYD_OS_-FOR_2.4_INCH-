# 🖥️ ESP32 CYD OS v6.0 (For 2.4" Cheap Yellow Display)

A feature-packed, custom mini operating system built from scratch for the **ESP32-2432S024R (CYD 2.4-inch resistive touchscreen)**. Designed with a sleek **Windows 11-inspired UI**, full touch & single-button (`BOOT`) navigation, a built-in C++ code interpreter, AI Assistant, wireless PC/TV/Phone remote, and a 9-game arcade hub.

<img width="1280" height="720" alt="Photo from 2026-12-13 13-53-08 552609" src="https://github.com/user-attachments/assets/b906802a-9980-452c-802c-0d36bdd90eb8" />

---

## ✨ Key Features

### 🎨 Windows 11 Desktop Experience
* **Centered Taskbar & Floating Start Menu:** Quick access to pinned apps, system tray clock (NTP synced), Wi-Fi status, and instant screen lock.
* **4-Way Screen Rotation:** Supports Landscape, Inverted Landscape, Portrait, and Inverted Portrait with automatic touch calibration.
* **Customizable Cursor:** Choose from 4 cursor skins (*Arrow, Crosshair, Hand, Spaceship*), 6 colors, and radar spin controls.

<img width="1280" height="720" alt="Photo from 2026-12-13 13-58-32 395518" src="https://github.com/user-attachments/assets/92d96f27-391f-4024-93cf-74fd47adab8d" />

### 🎮 CYD Game Hub (9 Built-in Games)
1. **Geometry Dash v2.5:** 10 official levels with custom difficulty emojis, Demon counter, Bossfight stage, Noclip mode, detailed Icon Kit, 10 unlockable Achievements, a **3-Tab Level Editor** (`BUILD / EDIT / DELETE` with `0.5x–4x` Speed Portals, Color Triggers, Traps, Pads, Deco, StartPos & Playtest), and a secret unlockable **Shark Feeding** mini-game.
2. **Tap Tap Dash v2.0:** 8-directional paths with 3 dynamic speed tiers (`1x` -> `2x` -> `4x`).
3. **Caro (Gomoku 10x10):** 5-in-a-row against smart AI or 2-player local mode.
4. **Ludo (Cờ Cá Ngựa):** Classic board game with dice rolls and piece capturing.
5. **Square Platformer:** Multi-stage platformer with customizable cube skins.
6. **Flappy Bird**, **Snake Classic**, **Breakout**, and **Space Shooter**.

### 🛠️ Productivity & Pro Utilities
* **Mini C++ Runner & Editor (`FileC++`):** Write, edit, save, and execute C++ snippets (`iostream` / `ncurses` style) directly on the ESP32 or SD card.




<img width="1280" height="720" alt="Photo from 2026-12-13 16-06-58 719529" src="https://github.com/user-attachments/assets/41f814e6-7ac5-4fda-8b94-97b8c33e6136" />




<img width="1280" height="720" alt="Photo from 2026-12-13 16-07-30 935689" src="https://github.com/user-attachments/assets/8a7c5c23-f166-453c-ab1c-6208f267be3c" />

  
* **AI Assistant & Wireless Hub (`cyd_hub.py`):** Ask questions via Gemini AI, use the CYD as a wireless trackpad/media remote for Linux/Windows PCs, control Android TV/Phones via ADB, or stream a **Second Monitor** (`320x240`) over Wi-Fi.
* **Online Music Player:** Background audio streaming via the onboard speaker (`GPIO 26`).
* **World Clock, Scientific Calculator, Paint Mini, Task Manager & 100% Brightness Screen Flashlight.**

---

## 🕹️ Single-Button (`BOOT` / GPIO 0) Controls

No stylus? Navigate the entire OS using just the physical **`BOOT`** button:

| Action | Function |
| :--- | :--- |
| **Touch Screen** | Direct touch input (auto-hides cursor) |
| **Hold `BOOT`** | Move cursor (or move Left/Right in platformers) |
| **1x Click** | Left-click / Jump / Turn in games |
| **1x Click + Hold** | Fast clockwise radar direction spin |
| **2x Click + Hold** | Fast counter-clockwise radar direction spin |
| **2x / 3x Click** | Step-rotate cursor direction 45° CW / CCW |
| **4x Click** | Toggle Windows 11 Start Menu |
| **5x Click** | Quick launch **Geometry Dash** |
| **6x Click** | Quick launch **Game Hub** |
| **7x Click** | Toggle **100% White Screen Flashlight** |
| **8x Click** | Instant Panic Lock Screen |
| **10x Click** | Rotate Screen (4 orientations) |
| **15x Click** | secret config |


<img width="1280" height="720" alt="Photo from 2026-12-13 16-09-37 800868" src="https://github.com/user-attachments/assets/42f62ea2-99ef-49fa-80f2-708715028ea2" />


*(Hint: Try clicking `BOOT` **15 times** to uncover a hidden customization menu... 🤫)*

---

## 🚀 Compilation & Flashing (`arduino-cli`)

Because of the rich feature set, compile using the **`huge_app`** partition scheme (3MB App space):

```bash
arduino-cli compile --upload -p /dev/ttyUSB0 --fqbn esp32:esp32:esp32:PartitionScheme=huge_app ~/CYD_OS
```

### Hardware Pinout (`ESP32-2432S024R`)
* **Display (ILI9341):** `MOSI: 13`, `MISO: 12`, `SCLK: 14`, `CS: 15`, `DC: 2`, `BL: 27`
* **Touch (XPT2046):** `CS: 33`, `CLK: 25`, `MISO: 39`, `MOSI: 32`
* **Speaker / Audio:** `GPIO 26`
* **SD Card CS:** `GPIO 5`
