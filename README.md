C++ Macro Route Recorder 🖱️
A multi-threaded Windows macro tool written in C++. It allows users to record custom sequences of mouse clicks and replay them in an infinite loop.

Built with the Windows API, this tool uses std::thread, std::atomic, and std::mutex to ensure safe execution without UI freezing.

Controls
NumPad 8 - Toggle Record Mode

NumPad 5 - Toggle Playback Mode (Replays recorded clicks)

Left Click - Record a point (Only when Record Mode is ON)

ESC - Exit
