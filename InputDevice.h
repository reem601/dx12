#pragma once
#include <windows.h>
#include <unordered_set>

// جهاز الإدخال: يخزّن حالة الكيبورد والماوس
class InputDevice
{
public:
    // --- الكيبورد ---
    void AddPressedKey(WPARAM key)    { keys.insert(key); }
    void RemovePressedKey(WPARAM key) { keys.erase(key); }
    bool IsKeyDown(WPARAM key) const  { return keys.count(key) > 0; }

    void OnKeyDown(WPARAM key) { AddPressedKey(key); }
    void OnKeyUp(WPARAM key)   { RemovePressedKey(key); }

    // --- الماوس ---
    void OnMouseMove(int x, int y)
    {
        MouseOffsetX = x - MousePositionX;
        MouseOffsetY = y - MousePositionY;
        MousePositionX = x;
        MousePositionY = y;
    }
    void OnMouseWheel(int delta) { MouseWheelDelta = delta; }

    int MousePositionX = 0, MousePositionY = 0;
    int MouseOffsetX = 0, MouseOffsetY = 0;
    int MouseWheelDelta = 0;

private:
    std::unordered_set<WPARAM> keys;
};
