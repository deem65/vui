#include "vui.h"

#pragma once

static LRESULT __stdcall window_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (nk_d3d11_handle_event(hwnd, msg, wp, lp))
        return 0;

    switch (msg) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wp, lp);
}

bool VWindow::init() {
    return init_class() && init_window();
}

HWND VWindow::get_handle() const noexcept {
    return h;
}

void VWindow::show() const {
    ShowWindow(h, SW_SHOW);
}

bool VWindow::valid() const noexcept {
    return static_cast<bool>(h);
}

bool VWindow::init_window() {
    constexpr float width_ratio = 0.70f;
    constexpr float height_ratio = 0.70f;
    constexpr DWORD style = WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    constexpr DWORD ex_style = 0;

    h = CreateWindowExW(ex_style, wc.lpszClassName, L"Vimure", style, CW_USEDEFAULT,
        CW_USEDEFAULT, 800, 600, nullptr, nullptr, instance, nullptr);

    if (!h)
        return false;

    HMONITOR monitor = MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST);

    MONITORINFO mi{ sizeof(mi) };
    if (!GetMonitorInfoW(monitor, &mi))
        return false;

    int monitor_width = mi.rcMonitor.right - mi.rcMonitor.left;
    int monitor_height = mi.rcMonitor.bottom - mi.rcMonitor.top;

    int width = static_cast<int>(monitor_width * width_ratio);
    int height = static_cast<int>(monitor_height * height_ratio);

    RECT rect{ 0, 0, width, height };

    if (!AdjustWindowRectExForDpi(&rect, style, FALSE, ex_style, GetDpiForWindow(h)))
        return false;

    int outer_width = rect.right - rect.left;
    int outer_height = rect.bottom - rect.top;

    int x = mi.rcMonitor.left + (monitor_width - outer_width) / 2;
    int y = mi.rcMonitor.top + (monitor_height - outer_height) / 2;

    return SetWindowPos(h, nullptr, x, y, outer_width, outer_height, SWP_NOZORDER | SWP_NOACTIVATE) != 0;
}

bool VWindow::init_class() {
    wc.lpfnWndProc = window_proc;
    wc.hInstance = instance;
    wc.lpszClassName = L"Vimure";

    if (!RegisterClassW(&wc))
        return false;

    return true;
}