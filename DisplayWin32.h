#pragma once
#include <windows.h>
#include "InputDevice.h"

// يغلّف كل شغل Win32 الخاص بالنافذة
class DisplayWin32
{
public:
    DisplayWin32(LPCWSTR name, int width, int height, InputDevice* input);
    ~DisplayWin32();

    int     ClientWidth  = 0;
    int     ClientHeight = 0;
    HWND      hWnd      = nullptr;
    HINSTANCE hInstance = nullptr;

private:
    // Window procedure ثابتة (static) لأن Win32 ما بيعرف على الـ class
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    // الدالة الفعلية اللي بتعالج الرسائل
    LRESULT HandleMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    LPCWSTR      className;
    InputDevice* inputDevice;
};
