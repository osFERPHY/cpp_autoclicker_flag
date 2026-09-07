# 🖱 Point Autoclicker

A minimal console autoclicker for Windows: record a sequence of screen positions,
then loop through them and click each one. No dependencies, no installer, single `.exe`.

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Platform](https://img.shields.io/badge/platform-Windows-0078D6?logo=windows&logoColor=white)
![Dependencies](https://img.shields.io/badge/dependencies-none-brightgreen)

> **Need full mouse recording instead?**
> This tool only stores *click positions*. If you need drags, held keys, actual cursor
> movement and a GUI, use its bigger sibling: **[autoclicker-replay](https://github.com/osFERPHY/autoclicker-replay)**.

---

## 🎮 Controls

| Key | Action |
| --- | --- |
| `NUM 8` | Toggle **record mode**. Every left click is saved as a point. Turning record mode on clears the previous list. |
| `NUM 5` | Toggle **playback**. Cycles through the saved points, clicking each one with a 200 ms delay. |
| `ESC` | Exit the program. |

Hotkeys work globally, so the target application can stay focused the whole time.

---

## 🚀 Usage

1. Run the executable — a console window opens and prints the controls.
2. Press `NUM 8` to start recording, then left click every position you want, in order.
3. Press `NUM 8` again to stop recording.
4. Press `NUM 5` to start clicking through the recorded sequence on repeat.
5. Press `NUM 5` again to stop, or `ESC` to quit.

---

## 🔧 How it works

Three threads, no external libraries:

- **Hotkey listener** — polls `GetAsyncKeyState` to detect the control keys globally.
- **Recorder** — while record mode is on, captures `GetCursorPos()` on every left click
  and appends it to the point list.
- **Player** — walks the list, calls `SetCursorPos` and fires `mouse_event`
  down/up pairs for each point.

The shared point list is guarded by a `std::mutex`, and the mode flags are
`std::atomic<bool>`. The player takes a local copy of the list under the lock,
so recording and playback never touch the same vector at the same time.

---

## ⚙️ Build

**MinGW-w64 / g++:**

```bash
g++ -std=c++17 -O2 main.cpp -o autoclicker-points.exe
```

**MSVC:**

```bash
cl /std:c++17 /O2 /EHsc main.cpp /Fe:autoclicker-points.exe
```

**CMake:**

```bash
cmake -S . -B build
cmake --build build --config Release
```

Only the Windows SDK is required — no third-party libraries.

---

## ⚠️ Antivirus note

The program reads the keyboard globally via `GetAsyncKeyState` and synthesizes mouse
input, so some antivirus engines flag it as suspicious. Nothing is stored on disk,
logged or sent anywhere — the entire source is in this repository and it is a
single file you can read in a few minutes.

---

## 🚧 Limitations

- Clicks only, at fixed positions — no cursor paths, no drags, no key presses.
- Playback delay is hardcoded at 200 ms.
- Left mouse button only.
- The click used *while recording* is also delivered to the application underneath.
- The point list is not saved between runs.

---

## 🗺 Roadmap

- [ ] Configurable delay between clicks
- [ ] Save / load point lists to a file
- [ ] Right and middle mouse button support
- [ ] Repeat count instead of infinite looping
- [ ] Replace `mouse_event` with `SendInput`

---

## 📄 License

MIT
