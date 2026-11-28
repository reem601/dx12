#include "DisplayWin32.h"
#include <windowsx.h> // GET_X_LPARAM, GET_Y_LPARAM

DisplayWin32::DisplayWin32(LPCWSTR name, int width, int height, InputDevice* input)
    : ClientWidth(width), ClientHeight(height), className(name), inputDevice(input)
{
    hInstance = GetModuleHandleW(nullptr);

    // 1) سجّل نوع النافذة (window class)
    WNDCLASSEXW wc = {};
    wc.cbSize        = sizeof(wc);
    wc.style         = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH); // خلفية سودا
    wc.lpszClassName = className;
    RegisterClassExW(&wc);

    // 2) احسب حجم النافذة بحيث المنطقة الداخلية = width x height
    RECT rect = { 0, 0, width, height };
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

    // 3) اعمل النافذة. آخر وسيط (this) بنمرره عشان نرجّع له الـ object داخل WndProc
    hWnd = CreateWindowExW(
        WS_EX_APPWINDOW, className, className, WS_OVERLAPPEDWINDOW,
        100, 100, rect.right - rect.left, rect.bottom - rect.top,
        nullptr, nullptr, hInstance, this);

    ShowWindow(hWnd, SW_SHOW);
    SetForegroundWindow(hWnd);
    SetFocus(hWnd);
}

DisplayWin32::~DisplayWin32()
{
    if (hWnd) DestroyWindow(hWnd);
    UnregisterClassW(className, hInstance);
}

LRESULT CALLBACK DisplayWin32::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    DisplayWin32* self = nullptr;

    if (msg == WM_NCCREATE)
    {
        // أول رسالة: خزّن مؤشر الـ object داخل النافذة
        auto cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        self = static_cast<DisplayWin32*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    else
    {
        self = reinterpret_cast<DisplayWin32*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }

    if (self) return self->HandleMessage(hwnd, msg, wParam, lParam);
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT DisplayWin32::HandleMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_DESTROY:
        PostQuitMessage(0); // بيطلّع WM_QUIT وبيوقف الـ loop
        return 0;

    case WM_SIZE:
        ClientWidth  = LOWORD(lParam);
        ClientHeight = HIWORD(lParam);
        return 0;

    case WM_KEYDOWN:
        inputDevice->OnKeyDown(wParam);
        return 0;

    case WM_KEYUP:
        inputDevice->OnKeyUp(wParam);
        return 0;

    case WM_MOUSEMOVE:
        inputDevice->OnMouseMove(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));
        return 0;

    case WM_MOUSEWHEEL:
        inputDevice->OnMouseWheel(GET_WHEEL_DELTA_WPARAM(wParam));
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}
