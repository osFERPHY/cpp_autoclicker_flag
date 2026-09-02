#include <windows.h>
#include <iostream>
#include <thread>
#include <atomic>

std::atomic<bool> flag(false);


void keyListener() {

    while (true) {
        if (GetAsyncKeyState(VK_NUMPAD5) & 0x8000) {
            flag = !flag;
            if (flag) {

                std::cout << "\rflag: True              " << std::flush;
            }
            else {
                std::cout << "\rflag: false             " << std::flush;
            }

            Sleep(300);
        }

        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
            exit(0);
        }
    }

}

int main() {

    std::cout << "flag: false";

    std::thread t(keyListener);
    t.detach();


    while (true) {
        if (flag == true) {
            SetCursorPos(250, 467);
            Sleep(250);
            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);

            Sleep(250);
            SetCursorPos(280, 605);
            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);

            Sleep(250);
            SetCursorPos(1100, 615);
            mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
            mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);


            Sleep(500);
        }


        Sleep(3);
    }














    return 0;
}