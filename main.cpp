#include <windows.h>
#include <thread>
#include <iostream>
#include <atomic>
#include <vector>
#include <mutex>

std::atomic<bool> flag(false);


std::atomic<bool> isMapModeRunning(false);

bool iskeypressed( int vKey) {
    return (GetAsyncKeyState(vKey) & 0x8000) != 0;
}





/////////////////////////////////////////////////



struct Position {
    int x = 0;
    int y = 0;
};

std::vector<Position> recordedClicks;
std::mutex mtx;


Position getCursorPosition() {
    POINT pt;
    GetCursorPos(&pt);
    return {pt.x, pt.y};
}


/////////////////////////////////////////////////


void mapmode() {
    while (true) {
        if (isMapModeRunning) {
            if (iskeypressed(VK_LBUTTON)) {
                Position currentPos = getCursorPosition();

                {
                    std::lock_guard<std::mutex> lock(mtx);
                    recordedClicks.push_back(currentPos);
                }


                while (iskeypressed(VK_LBUTTON)) {
                    Sleep(10);
                }
            }
        }

        Sleep(10);
    }
}






void keylistener() {
    while (true) {


        if (iskeypressed(VK_NUMPAD5)) {
            flag = !flag;
            Sleep(150);
        }

        if (iskeypressed( VK_ESCAPE)) {
            exit(0);
        }

        if (iskeypressed(VK_NUMPAD8)) {
            isMapModeRunning = !isMapModeRunning;

            if (isMapModeRunning == true) {
                {
                    std::lock_guard<std::mutex> lock(mtx);
                    recordedClicks.clear();
                }
            }
            Sleep(150);
        }

        Sleep(10);
    }


}

int main() {
    std::cout << "=== Point Autoclicker ===\n";
    std::cout << "  NUM 8  - record mode on/off (turning it on clears old points)\n";
    std::cout << "  NUM 5  - playback on/off\n";
    std::cout << "  ESC    - exit\n\n";

    std::thread t(keylistener);
    t.detach();


    std::thread p(mapmode);
    p.detach();

    while (true) {
        if (flag) {

            std::vector<Position> localCopy;

            {
                std::lock_guard<std::mutex> lock(mtx);
                localCopy = recordedClicks;
            }

            if (!localCopy.empty()) {
                for (const auto& pos : localCopy) {
                    if (!flag) break;

                    SetCursorPos(pos.x, pos.y);
                    mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
                    mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);

                    Sleep(200);
                }
                Sleep(100);
            } else {
                Sleep(100);
            }
        }

        else {
            Sleep(50);
        }
    }

    return 0;
}