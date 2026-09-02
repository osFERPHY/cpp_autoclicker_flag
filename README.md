# 🖱️ C++ Macro Route Recorder

A multi-threaded Windows macro tool written in C++ designed to record custom sequences of mouse clicks and replay them in an infinite loop.

Built directly with the Windows API, this application utilizes `std::thread`, `std::atomic`, and `std::mutex` to ensure safe, concurrent execution without freezing the user interface.

## 🎮 Controls

* **NumPad 8** — Toggle Record Mode
* **NumPad 5** — Toggle Playback Mode (Replays recorded click sequences)
* **Left Click** — Record a coordinate point (Active only when Record Mode is ON)
* **ESC** — Exit application

## 🛠 Tech Stack

* **Language:** C++17
* **Concurrency:** `std::thread`, `std::mutex`, `std::atomic`
* **OS Interfacing:** Windows API (Low-level mouse input and event simulation)
* **Build System:** CMake

## ⚙️ How to Build

Clone the repository and compile using CMake:

```bash
git clone [https://github.com/osFERPHY/cpp_autoclicker_flag.git](https://github.com/osFERPHY/cpp_autoclicker_flag.git)
cd cpp_autoclicker_flag
mkdir build
cd build
cmake ..
cmake --build . --config Release
