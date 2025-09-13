#include "Renderer.h"
#include "WndProc.h"
#include "imgui.h"

// imgui全局变量: 消息处理函数
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
	HWND hWnd,
	UINT msg,
	WPARAM wParam,
	LPARAM lParam);

// Win32 消息处理程序
// 您可以读取 io.WantCaptureMouse、io.WantCaptureKeyboard 标志来判断 Dear ImGui
// 是否想使用您的输入。
// - 当 io.WantCaptureMouse 为 true
// 时，不要将鼠标输入数据分派到您的主应用程序，或者清除/覆盖您的鼠标数据副本。
// - 当 io.WantCaptureKeyboard 为 true
// 时，不要将键盘输入数据分派到您的主应用程序，或者清除/覆盖您的键盘数据副本。
// 通常，您可以始终将所有输入传递给 Dear
// ImGui，并根据这两个标志从您的应用程序中隐藏它们。
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
		return true;

	switch (msg) {
	case WM_SIZE:
		if (wParam == SIZE_MINIMIZED)
			return 0;
		g_ResizeWidth  = (UINT)LOWORD(lParam); // 队列调整大小
		g_ResizeHeight = (UINT)HIWORD(lParam);
		return 0;
	case WM_SYSCOMMAND:
		if ((wParam & 0xfff0) == SC_KEYMENU) // 禁用 ALT 应用程序菜单
			return 0;
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProc(hWnd, msg, wParam, lParam);
}