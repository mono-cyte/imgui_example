#ifndef WNDPROC_H
#define WNDPROC_H

#include <Windows.h>

// 窗口过程函数声明
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

#endif // WNDPROC_H