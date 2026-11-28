#include <windows.h>
#include "DisplayWin32.h"
#include "InputDevice.h"

int main()
{
    InputDevice input;
    DisplayWin32 display(L"Game", 800, 800, &input);

    // Message loop خاصتنا
    MSG msg = {};
    bool isRunning = true;
    while (isRunning)
    {
        // اقرأ كل الرسائل الموجودة
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            if (msg.message == WM_QUIT) isRunning = false;
        }

        // هون لاحقاً: Update() و Draw()

        // اختبار الـ InputDevice: ESC بيسكّر البرنامج
        if (input.IsKeyDown(VK_ESCAPE)) PostQuitMessage(0);
    }
    return 0;
}
